// Fully automatic WASAPI/endpoint diagnostic. It does not prompt for input,
// modify Windows default-device policy, or disable hardware endpoints.
// It observes Windows endpoint notifications, samples the default render
// endpoint meter, and records the engine state once per second.

#include "audio.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <devicetopology.h>
#include <propsys.h>
#include <functiondiscoverykeys_devpkey.h>
#include <propvarutil.h>

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <new>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

// MinGW-w64 currently ships endpointvolume.h with only a forward declaration
// for IAudioMeterInformation. The Windows SDK provides the full interface,
// but MinGW users need this ABI-compatible declaration to call its vtable.
// Keep the shim MinGW-only to avoid redeclaring the SDK interface on MSVC.
#if defined(__MINGW32__)
struct IAudioMeterInformation : public IUnknown {
public:
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* channelCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32 channelCount, float* peakValues) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* hardwareSupportMask) = 0;
};
#endif

namespace {
constexpr IID kAudioMeterInformationIid = {
    0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}
};

// KSJACK_DESCRIPTION2 capability flags from the Windows audio topology API.
// Some MinGW header revisions provide the interface/structure without the symbolic macros.
constexpr DWORD kJackPresenceDetectCapability = 0x00000001u;
constexpr DWORD kJackDynamicFormatChangeCapability = 0x00000002u;


class Logger {
public:
    explicit Logger(const std::string& path) : file_(path, std::ios::out | std::ios::trunc) {}
    bool isOpen() const { return file_.is_open(); }
    void line(const std::string& message) {
        std::lock_guard<std::mutex> lock(mutex_);
        const std::string value = timestamp() + " | " + message;
        std::cout << value << '\n' << std::flush;
        if (file_) { file_ << value << '\n'; file_.flush(); }
    }
private:
    static std::string timestamp() {
        using namespace std::chrono;
        const auto now = system_clock::now();
        const auto time = system_clock::to_time_t(now);
        const auto ms = duration_cast<milliseconds>(now.time_since_epoch()).count() % 1000;
        std::tm local{};
        localtime_s(&local, &time);
        std::ostringstream out;
        out << std::put_time(&local, "%Y-%m-%d %H:%M:%S")
            << '.' << std::setw(3) << std::setfill('0') << ms;
        return out.str();
    }
    std::ofstream file_;
    std::mutex mutex_;
};

template<class T> class ComPtr {
public:
    ComPtr() = default;
    ~ComPtr() { reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    T** put() { reset(); return &p_; }
    T* get() const { return p_; }
    T* operator->() const { return p_; }
    explicit operator bool() const { return p_ != nullptr; }
    void reset() { if (p_) { p_->Release(); p_ = nullptr; } }
private:
    T* p_ = nullptr;
};

std::string narrow(const std::wstring& value) {
    if (value.empty()) return {};
    const int needed = WideCharToMultiByte(CP_UTF8, 0, value.data(),
        static_cast<int>(value.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return "<utf16-conversion-failed>";
    std::string result(static_cast<std::size_t>(needed), '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()),
        result.data(), needed, nullptr, nullptr);
    return result;
}

std::string narrow(LPCWSTR value) {
    return value ? narrow(std::wstring(value)) : std::string();
}

std::string hexHr(HRESULT hr) {
    std::ostringstream out;
    out << "0x" << std::uppercase << std::hex << static_cast<std::uint32_t>(hr);
    return out.str();
}

const char* stateName(DWORD state) {
    if (state == DEVICE_STATE_ACTIVE) return "ACTIVE";
    if (state == DEVICE_STATE_DISABLED) return "DISABLED";
    if (state == DEVICE_STATE_NOTPRESENT) return "NOTPRESENT";
    if (state == DEVICE_STATE_UNPLUGGED) return "UNPLUGGED";
    return "UNKNOWN";
}

const char* roleName(ERole role) {
    switch (role) {
        case eConsole: return "CONSOLE";
        case eMultimedia: return "MULTIMEDIA";
        case eCommunications: return "COMMUNICATIONS";
        default: return "UNKNOWN";
    }
}

const char* flowName(EDataFlow flow) {
    switch (flow) {
        case eRender: return "RENDER";
        case eCapture: return "CAPTURE";
        case eAll: return "ALL";
        default: return "UNKNOWN";
    }
}

std::string getDeviceId(IMMDevice* device) {
    if (!device) return {};
    LPWSTR raw = nullptr;
    if (FAILED(device->GetId(&raw)) || !raw) return {};
    std::wstring value(raw);
    CoTaskMemFree(raw);
    return narrow(value);
}

std::string getFriendlyName(IMMDevice* device) {
    if (!device) return {};
    ComPtr<IPropertyStore> store;
    if (FAILED(device->OpenPropertyStore(STGM_READ, store.put()))) return {};
    PROPVARIANT value;
    PropVariantInit(&value);
    std::string result;
    if (SUCCEEDED(store->GetValue(PKEY_Device_FriendlyName, &value)) && value.vt == VT_LPWSTR && value.pwszVal) {
        result = narrow(value.pwszVal);
    }
    PropVariantClear(&value);
    return result;
}

class EndpointObserver final : public IMMNotificationClient {
public:
    explicit EndpointObserver(Logger& logger) : log_(logger) {}
    ULONG STDMETHODCALLTYPE AddRef() override { return refs_.fetch_add(1, std::memory_order_relaxed) + 1; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG n = refs_.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (!n) delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (!out) return E_POINTER;
        if (IsEqualIID(iid, IID_IUnknown) || IsEqualIID(iid, __uuidof(IMMNotificationClient))) {
            *out = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR id, DWORD state) override {
        stateChanges_.fetch_add(1, std::memory_order_relaxed);
        log_.line("OS_NOTIFY_DEVICE_STATE_CHANGED | id=" + narrow(id) + " state=" + stateName(state));
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR id) override {
        added_.fetch_add(1, std::memory_order_relaxed);
        log_.line("OS_NOTIFY_DEVICE_ADDED | id=" + narrow(id));
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR id) override {
        removed_.fetch_add(1, std::memory_order_relaxed);
        log_.line("OS_NOTIFY_DEVICE_REMOVED | id=" + narrow(id));
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR id) override {
        defaults_.fetch_add(1, std::memory_order_relaxed);
        log_.line(std::string("OS_NOTIFY_DEFAULT_DEVICE_CHANGED | flow=") + flowName(flow) +
            " role=" + roleName(role) + " id=" + narrow(id));
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR id, const PROPERTYKEY key) override {
        properties_.fetch_add(1, std::memory_order_relaxed);
        std::ostringstream out;
        out << "OS_NOTIFY_PROPERTY_CHANGED | id=" << narrow(id)
            << " propertyFmtid=" << std::hex << key.fmtid.Data1 << '-'
            << key.fmtid.Data2 << '-' << key.fmtid.Data3
            << " propertyPid=" << std::dec << key.pid;
        log_.line(out.str());
        return S_OK;
    }
    std::uint32_t stateChanges() const { return stateChanges_.load(); }
    std::uint32_t added() const { return added_.load(); }
    std::uint32_t removed() const { return removed_.load(); }
    std::uint32_t defaults() const { return defaults_.load(); }
    std::uint32_t properties() const { return properties_.load(); }
private:
    std::atomic<ULONG> refs_{1};
    std::atomic<std::uint32_t> stateChanges_{0}, added_{0}, removed_{0}, defaults_{0}, properties_{0};
    Logger& log_;
};

struct EndpointSnapshot {
    std::vector<std::string> activeIds;
    std::string consoleId;
    std::string multimediaId;
    std::string communicationsId;
};

EndpointSnapshot logEndpoints(Logger& log, IMMDeviceEnumerator* enumerator, const char* label) {
    EndpointSnapshot snapshot;
    log.line(std::string("ENDPOINT_SNAPSHOT_BEGIN | label=") + label);
    ComPtr<IMMDeviceCollection> collection;
    HRESULT hr = enumerator->EnumAudioEndpoints(eRender, DEVICE_STATEMASK_ALL, collection.put());
    if (FAILED(hr)) {
        log.line(std::string("ENDPOINT_ENUM_FAILED | hr=") + hexHr(hr));
    } else {
        UINT count = 0;
        hr = collection->GetCount(&count);
        log.line(std::string("RENDER_ENDPOINT_COUNT=") + std::to_string(SUCCEEDED(hr) ? count : 0));
        if (SUCCEEDED(hr)) {
            for (UINT i = 0; i < count; ++i) {
                ComPtr<IMMDevice> device;
                if (FAILED(collection->Item(i, device.put()))) continue;
                DWORD state = 0;
                if (FAILED(device->GetState(&state))) continue;
                const std::string id = getDeviceId(device.get());
                const std::string name = getFriendlyName(device.get());
                log.line(std::string("RENDER_ENDPOINT | index=") + std::to_string(i) +
                    " state=" + stateName(state) + " name=" + name + " id=" + id);
                if (state == DEVICE_STATE_ACTIVE) snapshot.activeIds.push_back(id);
            }
        }
    }
    const ERole roles[] = {eConsole, eMultimedia, eCommunications};
    for (ERole role : roles) {
        ComPtr<IMMDevice> device;
        hr = enumerator->GetDefaultAudioEndpoint(eRender, role, device.put());
        const std::string id = SUCCEEDED(hr) ? getDeviceId(device.get()) : std::string();
        const std::string name = SUCCEEDED(hr) ? getFriendlyName(device.get()) : std::string();
        log.line(std::string("DEFAULT_RENDER_ENDPOINT | role=") + roleName(role) +
            " hr=" + hexHr(hr) + " name=" + name + " id=" + id);
        if (role == eConsole) snapshot.consoleId = id;
        if (role == eMultimedia) snapshot.multimediaId = id;
        if (role == eCommunications) snapshot.communicationsId = id;
    }
    log.line(std::string("ENDPOINT_SNAPSHOT_END | label=") + label);
    return snapshot;
}

std::string getJackTelemetry(IMMDevice* device) {
    if (!device) return "jack=NO_ENDPOINT";
    ComPtr<IDeviceTopology> topology;
    HRESULT hr = device->Activate(__uuidof(IDeviceTopology), CLSCTX_ALL, nullptr,
        reinterpret_cast<void**>(topology.put()));
    if (FAILED(hr)) return "jackTopologyHr=" + hexHr(hr);
    ComPtr<IConnector> endpointConnector;
    hr = topology->GetConnector(0, endpointConnector.put());
    if (FAILED(hr)) return "jackGetConnectorHr=" + hexHr(hr);
    ComPtr<IConnector> adapterConnector;
    hr = endpointConnector->GetConnectedTo(adapterConnector.put());
    if (FAILED(hr)) return "jackGetConnectedToHr=" + hexHr(hr);
    ComPtr<IPart> adapterPart;
    hr = adapterConnector->QueryInterface(__uuidof(IPart), reinterpret_cast<void**>(adapterPart.put()));
    if (FAILED(hr)) return "jackQueryPartHr=" + hexHr(hr);
    ComPtr<IKsJackDescription> jackDescription;
    hr = adapterPart->Activate(CLSCTX_INPROC_SERVER, __uuidof(IKsJackDescription),
        reinterpret_cast<void**>(jackDescription.put()));
    if (FAILED(hr)) return "jackDescriptionUnavailableHr=" + hexHr(hr);
    UINT jackCount = 0;
    hr = jackDescription->GetJackCount(&jackCount);
    if (FAILED(hr)) return "jackGetCountHr=" + hexHr(hr);

    // IsConnected is ambiguous unless the driver advertises jack-presence detection.
    // Query IKsJackDescription2 on this bridge-pin part before interpreting it.
    ComPtr<IKsJackDescription2> jackDescription2;
    const HRESULT desc2ActivateHr = adapterPart->Activate(
        CLSCTX_INPROC_SERVER, __uuidof(IKsJackDescription2),
        reinterpret_cast<void**>(jackDescription2.put()));
    UINT jackCount2 = 0;
    HRESULT desc2CountHr = desc2ActivateHr;
    if (SUCCEEDED(desc2ActivateHr)) {
        desc2CountHr = jackDescription2->GetJackCount(&jackCount2);
    }
    const char* desc2Status = FAILED(desc2ActivateHr) ? "UNAVAILABLE" :
        (FAILED(desc2CountHr) ? "COUNT_FAILED" : "AVAILABLE");

    std::ostringstream out;
    out << "jackCount=" << jackCount
        << " jackDesc2ActivateHr=" << hexHr(desc2ActivateHr)
        << " jackDesc2GetCountHr=" << hexHr(desc2CountHr)
        << " jackDesc2Status=" << desc2Status
        << " jackDesc2Count=" << (SUCCEEDED(desc2CountHr) ? jackCount2 : 0)
        << " jackCountsMatch="
        << (FAILED(desc2CountHr) ? "UNKNOWN" : (jackCount == jackCount2 ? "YES" : "NO"));

    for (UINT index = 0; index < jackCount; ++index) {
        KSJACK_DESCRIPTION description{};
        const HRESULT descriptionHr = jackDescription->GetJackDescription(index, &description);
        const bool desc2IndexAvailable = SUCCEEDED(desc2CountHr) && index < jackCount2;
        KSJACK_DESCRIPTION2 description2{};
        HRESULT description2Hr = E_NOINTERFACE;
        bool hasDescription2 = false;
        if (desc2IndexAvailable) {
            description2Hr = jackDescription2->GetJackDescription2(index, &description2);
            hasDescription2 = SUCCEEDED(description2Hr);
        }

        const bool presenceDetectionSupported = hasDescription2 &&
            ((description2.JackCapabilities & kJackPresenceDetectCapability) != 0);
        const char* presenceDetectionText = !hasDescription2 ? "UNKNOWN" :
            (presenceDetectionSupported ? "YES" : "NO");
        const char* physicalPresenceText = "UNKNOWN";
        if (FAILED(descriptionHr)) {
            physicalPresenceText = "UNKNOWN_JACK_DESCRIPTION_QUERY_FAILED";
        } else if (!hasDescription2) {
            physicalPresenceText = "UNKNOWN_CAPABILITY_QUERY_UNAVAILABLE";
        } else if (!presenceDetectionSupported) {
            physicalPresenceText = "UNRELIABLE_NO_PRESENCE_DETECTION";
        } else {
            physicalPresenceText = description.IsConnected ? "PRESENT" : "NOT_PRESENT";
        }

        out << " jack" << index << "Hr=" << hexHr(descriptionHr)
            << " jack" << index << "Desc2IndexAvailable=" << (desc2IndexAvailable ? 1 : 0);
        if (desc2IndexAvailable) out << " jack" << index << "Desc2Hr=" << hexHr(description2Hr);
        out << " jack" << index << "PresenceDetectionSupported=" << presenceDetectionText
            << " jack" << index << "PhysicalPresence=" << physicalPresenceText;
        if (hasDescription2) {
            out << " jack" << index << "JackCapabilities=0x"
                << std::uppercase << std::hex << description2.JackCapabilities
                << std::dec << std::nouppercase
                << " jack" << index << "DynamicFormatChangeSupported="
                << ((description2.JackCapabilities & kJackDynamicFormatChangeCapability) ? 1 : 0);
        }
        if (SUCCEEDED(descriptionHr)) {
            out << " jack" << index << "IsConnected=" << (description.IsConnected ? 1 : 0)
                << " jack" << index << "ConnectionType=" << static_cast<unsigned>(description.ConnectionType)
                << " jack" << index << "GeoLocation=" << static_cast<unsigned>(description.GeoLocation)
                << " jack" << index << "PortConnection=" << static_cast<unsigned>(description.PortConnection);
        }
    }
    return out.str();
}

float getDefaultEndpointPeak(IMMDeviceEnumerator* enumerator, std::string& endpointId,
                             HRESULT& result, std::string& jackTelemetry) {
    ComPtr<IMMDevice> device;
    result = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, device.put());
    if (FAILED(result)) { endpointId.clear(); jackTelemetry = "jack=NO_DEFAULT_ENDPOINT"; return -1.0f; }
    endpointId = getDeviceId(device.get());
    jackTelemetry = getJackTelemetry(device.get());
    ComPtr<IAudioMeterInformation> meter;
    result = device->Activate(kAudioMeterInformationIid, CLSCTX_ALL, nullptr,
        reinterpret_cast<void**>(meter.put()));
    if (FAILED(result)) return -1.0f;
    float peak = 0.0f;
    result = meter->GetPeakValue(&peak);
    return SUCCEEDED(result) ? peak : -1.0f;
}

std::shared_ptr<const audio::SoundBuffer> makeTone(double frequency, std::size_t frames, double amplitude) {
    constexpr std::uint32_t rate = 48000;
    constexpr double pi = 3.14159265358979323846;
    if (!frames || !std::isfinite(frequency) || frequency <= 0.0 || frequency >= rate * 0.5 ||
        !std::isfinite(amplitude) || amplitude <= 0.0 || amplitude > 0.8) return {};
    std::vector<std::int16_t> pcm(frames);
    for (std::size_t i = 0; i < frames; ++i) {
        const double value = std::sin(2.0 * pi * frequency * static_cast<double>(i) / rate) * amplitude;
        pcm[i] = static_cast<std::int16_t>(std::lround(value * 32767.0));
    }
    return audio::SoundBuffer::create(pcm.data(), pcm.size(), rate, 1);
}

const char* backendStageName(audio::BackendStage stage) {
    using audio::BackendStage;
    switch (stage) {
        case BackendStage::None: return "None";
        case BackendStage::Configuration: return "Configuration";
        case BackendStage::Resource: return "Resource";
        case BackendStage::Unavailable: return "Unavailable";
        case BackendStage::Thread: return "Thread";
        case BackendStage::ComInit: return "ComInit";
        case BackendStage::Enumerator: return "Enumerator";
        case BackendStage::Device: return "Device";
        case BackendStage::Activate: return "Activate";
        case BackendStage::MixFormat: return "MixFormat";
        case BackendStage::UnsupportedFormat: return "UnsupportedFormat";
        case BackendStage::Event: return "Event";
        case BackendStage::Initialize: return "Initialize";
        case BackendStage::SetEvent: return "SetEvent";
        case BackendStage::BufferSize: return "BufferSize";
        case BackendStage::RenderService: return "RenderService";
        case BackendStage::Prime: return "Prime";
        case BackendStage::Start: return "Start";
        case BackendStage::Wait: return "Wait";
        case BackendStage::Padding: return "Padding";
        case BackendStage::GetBuffer: return "GetBuffer";
        case BackendStage::ReleaseBuffer: return "ReleaseBuffer";
    }
    return "Unknown";
}

float logEngine(Logger& log, audio::Engine& engine, const char* label,
                IMMDeviceEnumerator* enumerator) {
    const auto stats = engine.getStats();
    const auto error = engine.getBackendError();
    std::string endpointId;
    HRESULT meterHr = E_FAIL;
    std::string jackTelemetry;
    const float peak = getDefaultEndpointPeak(enumerator, endpointId, meterHr, jackTelemetry);
    std::ostringstream out;
    out << label
        << " | initialized=" << (stats.initialized ? 1 : 0)
        << " backendRunning=" << (stats.backendRunning ? 1 : 0)
        << " outputRate=" << stats.outputSampleRate
        << " renderedFrames=" << stats.renderedFrames
        << " activeVoices=" << stats.activeVoices
        << " deviceRecoveries=" << stats.deviceRecoveries
        << " droppedCommands=" << stats.droppedCommands
        << " backendErrorStage=" << backendStageName(error.stage)
        << " backendErrorCode=" << hexHr(static_cast<HRESULT>(error.nativeCode))
        << " backendErrorOccurrences=" << error.occurrences
        << " defaultConsoleEndpointId=" << endpointId
        << " endpointPeak=" << std::fixed << std::setprecision(5) << peak
        << " endpointMeterHr=" << hexHr(meterHr)
        << " " << jackTelemetry;
    log.line(out.str());
    return peak;
}

} // namespace

int main(int argc, char** argv) {
    const int durationSeconds = (argc > 2) ? std::max(10, std::atoi(argv[2])) : 120;
    const std::string logPath = (argc > 1) ? argv[1] : "wasapi_auto_runtime.txt";
    Logger log(logPath);
    if (!log.isOpen()) {
        std::cerr << "Cannot open log file: " << logPath << '\n';
        return 2;
    }
    log.line("TEST_FORMAT=WASAPI_AUTO_DIAGNOSTIC_V3");
    log.line(std::string("DURATION_SECONDS=") + std::to_string(durationSeconds));
    log.line("AUTOMATION_MODE=NO_USER_PROMPTS_NO_DEVICE_DISABLE_NO_DEFAULT_POLICY_MUTATION");
    log.line("NOTE=Physical unplug/replug cannot be initiated safely by software; any OS-reported events are captured automatically.");
    log.line("NOTE=IsConnected_is_trustworthy_only_when_JACKDESC2_PRESENCE_DETECT_CAPABILITY_is_set; otherwise_physical_presence_is_not_inferred.");

    const HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(comHr)) {
        log.line(std::string("FATAL_COM_INITIALIZE | hr=") + hexHr(comHr));
        return 3;
    }
    struct CoScope { ~CoScope() { CoUninitialize(); } } coScope;

    ComPtr<IMMDeviceEnumerator> enumerator;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
        __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(enumerator.put()));
    if (FAILED(hr)) {
        log.line(std::string("FATAL_ENUMERATOR_CREATE | hr=") + hexHr(hr));
        return 4;
    }

    const auto before = logEndpoints(log, enumerator.get(), "BEFORE");
    EndpointObserver* observer = new (std::nothrow) EndpointObserver(log);
    if (!observer) {
        log.line("FATAL_OBSERVER_ALLOCATION");
        return 5;
    }
    hr = enumerator->RegisterEndpointNotificationCallback(observer);
    if (FAILED(hr)) {
        observer->Release();
        log.line(std::string("FATAL_REGISTER_NOTIFICATION | hr=") + hexHr(hr));
        return 6;
    }
    log.line("OS_NOTIFICATION_OBSERVER_REGISTERED=1");
    if (before.activeIds.size() >= 2) {
        log.line("ACTIVE_RENDER_ENDPOINTS_AT_START=" + std::to_string(before.activeIds.size()));
        log.line("AUTO_DEFAULT_SWITCH=NOT_PERFORMED_TO_AVOID_UNDOCUMENTED_GLOBAL_POLICY_CHANGES");
    } else {
        log.line("AUTO_DEFAULT_SWITCH=SKIPPED_NO_SECOND_ACTIVE_RENDER_ENDPOINT");
    }

    audio::AudioConfig config;
    config.useOsBackend = true;
    config.outputSampleRate = 48000;
    config.masterVolume = 0.20f;
    config.resampleQuality = audio::ResampleQuality::Bandlimited;
    config.spatialMode = audio::SpatialMode::TrueForwardBack;
    config.airAbsorption = true;

    audio::Engine engine;
    log.line("ENGINE_INITIALIZE_BEGIN");
    if (!engine.initialize(config)) {
        const auto error = engine.getBackendError();
        log.line(std::string("ENGINE_INITIALIZE_FAILED | stage=") + backendStageName(error.stage) +
            " code=" + hexHr(static_cast<HRESULT>(error.nativeCode)));
        enumerator->UnregisterEndpointNotificationCallback(observer);
        observer->Release();
        return 7;
    }
    log.line("ENGINE_INITIALIZE_OK");

    auto tone = makeTone(440.0, 48000, 0.12);
    if (!tone || !engine.play2D(tone, 0.35f, 1.0f, true)) {
        log.line("ENGINE_TEST_TONE_FAILED");
        engine.shutdown();
        enumerator->UnregisterEndpointNotificationCallback(observer);
        observer->Release();
        return 8;
    }
    log.line("TEST_TONE_STARTED | frequency=440Hz pcmAmplitude=0.12 voiceVolume=0.35 masterVolume=0.20 looping=1");
    float maximumEndpointPeak = logEngine(log, engine, "T0_BASELINE", enumerator.get());
    bool oneShotStarted = false;
    std::string previousConsole = before.consoleId;
    for (int second = 1; second <= durationSeconds; ++second) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        engine.collectGarbage();
        if (second == 20) {
            auto oneShot = makeTone(523.25, static_cast<std::size_t>(48000) * 60u, 0.08);
            if (oneShot) {
                const auto oneShotHandle = engine.play2D(oneShot, 0.30f, 1.0f, false);
                oneShotStarted = static_cast<bool>(oneShotHandle);
            }
            log.line(std::string("ONE_SHOT_PROBE_STARTED_AT_SECOND_20=") + (oneShotStarted ? "1" : "0") +
                " frequency=523.25Hz durationSeconds=60 loop=0");
        }
        const float peak = logEngine(log, engine, (std::string("SAMPLE_") + std::to_string(second)).c_str(), enumerator.get());
        if (peak > maximumEndpointPeak) maximumEndpointPeak = peak;
        if ((second % 5) == 0) {
            const auto now = logEndpoints(log, enumerator.get(), (std::string("POLL_") + std::to_string(second)).c_str());
            if (now.consoleId != previousConsole) {
                log.line("POLL_DETECTED_DEFAULT_CONSOLE_ID_CHANGE | before=" + previousConsole + " after=" + now.consoleId);
                previousConsole = now.consoleId;
            }
        }
    }

    const auto after = logEndpoints(log, enumerator.get(), "AFTER");
    const auto stats = engine.getStats();
    const auto error = engine.getBackendError();
    log.line(std::string("OS_NOTIFICATION_COUNTS | stateChanged=") + std::to_string(observer->stateChanges()) +
        " added=" + std::to_string(observer->added()) +
        " removed=" + std::to_string(observer->removed()) +
        " defaultChanged=" + std::to_string(observer->defaults()) +
        " propertyChanged=" + std::to_string(observer->properties()));
    log.line(std::string("ENDPOINT_COUNTS | activeBefore=") + std::to_string(before.activeIds.size()) +
        " activeAfter=" + std::to_string(after.activeIds.size()));
    log.line(std::string("DEFAULT_CONSOLE_ID_CHANGED=") + (before.consoleId != after.consoleId ? "1" : "0"));
    log.line(std::string("FINAL_DEVICE_RECOVERIES=") + std::to_string(stats.deviceRecoveries));
    log.line(std::string("ONE_SHOT_PROBE_WAS_QUEUED=") + (oneShotStarted ? "1" : "0"));
    log.line(std::string("MAX_ENDPOINT_PEAK_OBSERVED=") + std::to_string(maximumEndpointPeak));
    log.line(std::string("WINDOWS_ENDPOINT_SIGNAL_OBSERVED=") + (maximumEndpointPeak > 0.0001f ? "1" : "0"));
    log.line(std::string("FINAL_BACKEND_RUNNING=") + (stats.backendRunning ? "1" : "0"));
    log.line(std::string("FINAL_BACKEND_ERROR_STAGE=") + backendStageName(error.stage));
    log.line(std::string("FINAL_BACKEND_ERROR_CODE=") + hexHr(static_cast<HRESULT>(error.nativeCode)));
    log.line(std::string("FINAL_BACKEND_ERROR_OCCURRENCES=") + std::to_string(error.occurrences));

    const bool anyOsTransition = observer->stateChanges() || observer->added() || observer->removed() ||
        observer->defaults() || observer->properties();
    const bool healthy = stats.initialized && stats.backendRunning && stats.renderedFrames > 0 && stats.droppedCommands == 0;
    log.line(std::string("BASIC_RESULT=") + (healthy ? "PASS" : "FAIL"));
    log.line(std::string("OS_ENDPOINT_NOTIFICATION_OBSERVED=") + (anyOsTransition ? "1" : "0"));
    const bool recoveredAfterEvent = anyOsTransition && stats.deviceRecoveries > 0 && healthy;
    log.line(std::string("AUTOMATIC_RESULT=") + (recoveredAfterEvent ? "PASS_TRANSITION_AND_RECOVERY_OBSERVED" :
        (healthy && anyOsTransition ? "OS_TRANSITION_OBSERVED_RECOVERY_NOT_CONFIRMED" :
         (healthy ? "INCONCLUSIVE_NO_OS_TRANSITION_OBSERVED_DURING_WINDOW" : "FAIL_BACKEND_UNHEALTHY"))));

    engine.stopAll(false);
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    engine.shutdown();
    log.line("ENGINE_SHUTDOWN_COMPLETE");
    enumerator->UnregisterEndpointNotificationCallback(observer);
    observer->Release();
    log.line("OS_NOTIFICATION_OBSERVER_UNREGISTERED=1");
    log.line("TEST_COMPLETE");
    return healthy ? 0 : 20;
}
