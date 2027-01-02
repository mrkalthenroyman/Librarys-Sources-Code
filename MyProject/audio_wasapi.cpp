#include "audio_internal.h"

#if defined(_WIN32) && !defined(AUDIO_EXTERNAL_BACKEND)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <mmreg.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <new>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace audio::detail {
namespace {
template<class T> struct ComRef {
    T* p = nullptr;
    ~ComRef() { if (p) p->Release(); }
    ComRef() = default;
    ComRef(const ComRef&) = delete;
    ComRef& operator=(const ComRef&) = delete;
};

class DeviceNotifier final : public IMMNotificationClient {
    std::atomic<ULONG> refCount_{1};
    std::mutex mutex_;
    HANDLE event_ = nullptr;
    std::wstring currentId_;
public:
    DeviceNotifier(HANDLE event, std::wstring currentId)
        : event_(event), currentId_(std::move(currentId)) {}
    void detach() noexcept {
        std::lock_guard<std::mutex> lock(mutex_);
        event_ = nullptr;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return refCount_.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG n = refCount_.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (n == 0) delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualGUID(riid, __uuidof(IUnknown)) || IsEqualGUID(riid, __uuidof(IMMNotificationClient))) {
            *ppv = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    void signalIfCurrent(LPCWSTR deviceId) noexcept {
        if (!deviceId) return;
        std::lock_guard<std::mutex> lock(mutex_);
        if (event_ && !currentId_.empty() && currentId_ == deviceId) {
            SetEvent(event_);
        }
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR deviceId, DWORD) override {
        // A disabled, unplugged, or re-enabled current endpoint may require
        // the render client to be torn down and opened again. Do not wait for
        // a later GetBuffer/Wait failure to discover that transition.
        signalIfCurrent(deviceId);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR deviceId) override {
        signalIfCurrent(deviceId);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR deviceId) override {
        if (flow == eRender && role == eConsole) {
            std::lock_guard<std::mutex> lock(mutex_);
            if (event_) {
                const bool same = deviceId && !currentId_.empty() && currentId_ == deviceId;
                if (!same) SetEvent(event_);
            }
        }
        return S_OK;
    }
};

struct Stream {
    ComRef<IMMDeviceEnumerator> enumerator;
    ComRef<IMMDevice> device;
    ComRef<IAudioClient> client;
    ComRef<IAudioRenderClient> render;
    WAVEFORMATEX* format = nullptr;
    HANDLE event = nullptr;
    HANDLE deviceChangeEvent = nullptr;
    DeviceNotifier* notifier = nullptr;
    UINT32 capacity = 0;
    bool started = false;
    ~Stream() {
        if (started) client.p->Stop();
        if (notifier) {
            if (enumerator.p) enumerator.p->UnregisterEndpointNotificationCallback(notifier);
            notifier->detach();
            notifier->Release();
        }
        if (deviceChangeEvent) CloseHandle(deviceChangeEvent);
        if (format) CoTaskMemFree(format);
        if (event) CloseHandle(event);
    }
};

struct OutputFormat {
    bool floating = false;
    unsigned bits = 0, valid = 0, channels = 0, left = 0, right = 1;
};

struct AudioScheduling {
    HMODULE module = nullptr;
    HANDLE task = nullptr;
    using Revert = BOOL (WINAPI*)(HANDLE);
    Revert revert = nullptr;
    AudioScheduling() {
        module = LoadLibraryExW(L"avrt.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!module) return;
        using Set = HANDLE (WINAPI*)(LPCWSTR, LPDWORD);
        Set set = nullptr;
        const FARPROC rawSet = GetProcAddress(module, "AvSetMmThreadCharacteristicsW");
        const FARPROC rawRevert = GetProcAddress(module, "AvRevertMmThreadCharacteristics");
        static_assert(sizeof(set) == sizeof(rawSet) && sizeof(revert) == sizeof(rawRevert));
        if (rawSet) std::memcpy(&set, &rawSet, sizeof(set));
        if (rawRevert) std::memcpy(&revert, &rawRevert, sizeof(revert));
        if (set && revert) { DWORD index = 0; task = set(L"Pro Audio", &index); }
    }
    ~AudioScheduling() {
        if (task && revert) revert(task);
        if (module) FreeLibrary(module);
    }
};

bool parseFormat(const WAVEFORMATEX* f, OutputFormat& o) {
    if (!f || !f->nChannels || f->nSamplesPerSec < kMinOutputSampleRate ||
        f->nSamplesPerSec > kMaxWasapiMixSampleRate) return false;
    unsigned tag = f->wFormatTag, mask = 0;
    o.bits = f->wBitsPerSample; o.valid = o.bits; o.channels = f->nChannels;
    if (tag == WAVE_FORMAT_EXTENSIBLE) {
        if (f->cbSize < sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX)) return false;
        const auto* ext = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(f);
        const GUID& g = ext->SubFormat;
        const GUID pcm = {1, 0, 0x0010, {0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
        const GUID ieee = {3, 0, 0x0010, {0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
        if (IsEqualGUID(g, pcm)) tag = WAVE_FORMAT_PCM;
        else if (IsEqualGUID(g, ieee)) tag = WAVE_FORMAT_IEEE_FLOAT;
        else return false;
        if (ext->Samples.wValidBitsPerSample) o.valid = ext->Samples.wValidBitsPerSample;
        mask = ext->dwChannelMask;
    }
    o.floating = tag == WAVE_FORMAT_IEEE_FLOAT;
    if (o.floating) {
        if (o.bits != 32 || o.valid != 32) return false;
    } else if (tag != WAVE_FORMAT_PCM || (o.bits != 16 && o.bits != 24 && o.bits != 32) ||
               o.valid < 2 || o.valid > o.bits) return false;
    if (f->nBlockAlign != o.channels * (o.bits / 8)) return false;
    if (o.channels > 1 && mask) {
        bool foundL = false, foundR = false;
        unsigned index = 0;
        for (unsigned bit = 0; bit < 32; ++bit) if (mask & (1u << bit)) {
            if (bit == 0) { o.left = index; foundL = true; }
            if (bit == 1) { o.right = index; foundR = true; }
            ++index;
        }
        if (!foundL || !foundR || index != o.channels) return false;
    }
    return true;
}

void writeSample(BYTE* dst, float x, const OutputFormat& f) noexcept {
    x = bounded(x, -1, 1);
    if (f.floating) { std::memcpy(dst, &x, sizeof(x)); return; }
    const std::int64_t scale = std::int64_t(1) << (f.valid - 1);
    auto q = static_cast<std::int64_t>(std::llround(double(x) * double(scale)));
    q = std::clamp(q, -scale, scale - 1);
    q *= std::int64_t(1) << (f.bits - f.valid);
    const auto u = static_cast<std::uint32_t>(q);
    for (unsigned b = 0; b < f.bits / 8; ++b) dst[b] = static_cast<BYTE>(u >> (8 * b));
}

void writeStereo(BYTE* dst, const float* src, UINT32 n, const OutputFormat& f) noexcept {
    const unsigned bytes = f.bits / 8, stride = bytes * f.channels;
    std::memset(dst, 0, std::size_t(n) * stride);
    for (UINT32 i = 0; i < n; ++i, dst += stride) {
        const float l = src[2 * std::size_t(i)], r = src[2 * std::size_t(i) + 1];
        if (f.channels == 1) writeSample(dst, (l + r) * 0.5f, f);
        else {
            writeSample(dst + f.left * bytes, l, f);
            writeSample(dst + f.right * bytes, r, f);
        }
    }
}

bool streamFailure(BackendError& e, BackendStage stage, HRESULT hr) {
    e.stage = stage; e.nativeCode = static_cast<std::int32_t>(hr); return false;
}

bool openStream(Stream& s, OutputFormat& f, BackendError& e) {
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
            __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&s.enumerator.p));
    if (FAILED(hr)) return streamFailure(e, BackendStage::Enumerator, hr);
    hr = s.enumerator.p->GetDefaultAudioEndpoint(eRender, eConsole, &s.device.p);
    if (FAILED(hr)) return streamFailure(e, BackendStage::Device, hr);
    LPWSTR devId = nullptr;
    std::wstring idStr;
    if (SUCCEEDED(s.device.p->GetId(&devId)) && devId) {
        idStr = devId;
        CoTaskMemFree(devId);
    }
    s.deviceChangeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (s.deviceChangeEvent) {
        s.notifier = new (std::nothrow) DeviceNotifier(s.deviceChangeEvent, std::move(idStr));
        if (s.notifier && FAILED(s.enumerator.p->RegisterEndpointNotificationCallback(s.notifier))) {
            s.notifier->Release();
            s.notifier = nullptr;
        }
    }
    hr = s.device.p->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
            reinterpret_cast<void**>(&s.client.p));
    if (FAILED(hr)) return streamFailure(e, BackendStage::Activate, hr);
    hr = s.client.p->GetMixFormat(&s.format);
    if (FAILED(hr)) return streamFailure(e, BackendStage::MixFormat, hr);
    if (!parseFormat(s.format, f)) return streamFailure(e, BackendStage::UnsupportedFormat, AUDCLNT_E_UNSUPPORTED_FORMAT);
    s.event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!s.event) return streamFailure(e, BackendStage::Event, HRESULT_FROM_WIN32(GetLastError()));
    hr = s.client.p->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_EVENTCALLBACK, 0, 0, s.format, nullptr);
    if (FAILED(hr)) return streamFailure(e, BackendStage::Initialize, hr);
    hr = s.client.p->SetEventHandle(s.event);
    if (FAILED(hr)) return streamFailure(e, BackendStage::SetEvent, hr);
    hr = s.client.p->GetBufferSize(&s.capacity);
    if (FAILED(hr) || !s.capacity) return streamFailure(e, BackendStage::BufferSize, FAILED(hr) ? hr : E_FAIL);
    hr = s.client.p->GetService(__uuidof(IAudioRenderClient), reinterpret_cast<void**>(&s.render.p));
    if (FAILED(hr)) return streamFailure(e, BackendStage::RenderService, hr);
    return true;
}

class WasapiBackend final : public BackendHost {
    EngineTestAccess::Impl& impl_;
    std::thread backend_;
    HANDLE stopEvent_ = nullptr;
    std::mutex startMutex_;
    std::condition_variable startCv_;
    bool startDone_ = false, startOk_ = false;

    void signalStart(bool ok) {
        {
            std::lock_guard<std::mutex> lock(startMutex_);
            if (startDone_) return;
            startDone_ = true; startOk_ = ok;
        }
        startCv_.notify_all();
    }

    void backendMain() {
        const HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        if (FAILED(hr)) { impl_.recordError(BackendStage::ComInit, hr); signalStart(false); return; }
        struct ComScope { ~ComScope() { CoUninitialize(); } } scope;
        AudioScheduling scheduling;
        bool startedOnce = false;
        bool lastIterationWasDeviceSwitch = false;
        while (WaitForSingleObject(stopEvent_, 0) == WAIT_TIMEOUT) {
            bool deviceSwitched = false;
            {
                Stream s;
                OutputFormat format;
                BackendError failure;
                if (openStream(s, format, failure)) {
                    std::vector<float> scratch(std::size_t(s.capacity) * 2);
                    BYTE* initial = nullptr;
                    HRESULT result = s.render.p->GetBuffer(s.capacity, &initial);
                    if (SUCCEEDED(result)) result = s.render.p->ReleaseBuffer(s.capacity, AUDCLNT_BUFFERFLAGS_SILENT);
                    if (FAILED(result)) impl_.recordError(BackendStage::Prime, result);
                    else if (FAILED(result = s.client.p->Start())) impl_.recordError(BackendStage::Start, result);
                    else {
                        s.started = true;
                        impl_.setOutputSampleRate(s.format->nSamplesPerSec);
                        if (startedOnce && !lastIterationWasDeviceSwitch) {
                            impl_.markRecoveryFlush();
                        }
                        impl_.setBackendRunning(true);
                        if (!startedOnce) { startedOnce = true; signalStart(true); }
                        else impl_.incrementRecoveries();
                        HANDLE events[3] = {stopEvent_, s.event, s.deviceChangeEvent};
                        const DWORD eventCount = s.deviceChangeEvent ? 3 : 2;
                        while (true) {
                            const DWORD wait = WaitForMultipleObjects(eventCount, events, FALSE, 200);
                            if (wait == WAIT_OBJECT_0) break;
                            if (s.deviceChangeEvent && wait == WAIT_OBJECT_0 + 2) {
                                deviceSwitched = true;
                                break;
                            }
                            if (wait != WAIT_OBJECT_0 + 1 && wait != WAIT_TIMEOUT) {
                                impl_.recordError(BackendStage::Wait, wait == WAIT_FAILED ? HRESULT_FROM_WIN32(GetLastError()) : E_FAIL);
                                break;
                            }
                            UINT32 padding = 0;
                            result = s.client.p->GetCurrentPadding(&padding);
                            if (FAILED(result) || padding > s.capacity) {
                                impl_.recordError(BackendStage::Padding, FAILED(result) ? result : E_FAIL);
                                break;
                            }
                            const UINT32 n = s.capacity - padding;
                            if (!n) continue;
                            BYTE* dst = nullptr;
                            result = s.render.p->GetBuffer(n, &dst);
                            if (FAILED(result)) { impl_.recordError(BackendStage::GetBuffer, result); break; }
                            impl_.mix(scratch.data(), n);
                            writeStereo(dst, scratch.data(), n, format);
                            result = s.render.p->ReleaseBuffer(n, 0);
                            if (FAILED(result)) { impl_.recordError(BackendStage::ReleaseBuffer, result); break; }
                        }
                    }
                } else impl_.recordError(failure.stage, failure.nativeCode);
                impl_.setBackendRunning(false);
            }
            if (!startedOnce) { signalStart(false); return; }
            lastIterationWasDeviceSwitch = deviceSwitched;
            if (WaitForSingleObject(stopEvent_, deviceSwitched ? 50 : 250) != WAIT_TIMEOUT) break;
        }
        if (!startedOnce) signalStart(false);
    }

public:
    explicit WasapiBackend(EngineTestAccess::Impl& impl) : impl_(impl) {}
    ~WasapiBackend() override { stop(); }

    bool start() override {
        stopEvent_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!stopEvent_) { impl_.recordError(BackendStage::Event, HRESULT_FROM_WIN32(GetLastError())); return false; }
        startDone_ = false; startOk_ = false;
        try {
            backend_ = std::thread([this] {
                try { backendMain(); }
                catch (const std::bad_alloc&) {
                    impl_.recordError(BackendStage::Resource);
                    impl_.setBackendRunning(false);
                    impl_.abortInitialization();
                    signalStart(false);
                }
                catch (...) {
                    impl_.recordError(BackendStage::Thread, -1);
                    impl_.setBackendRunning(false);
                    impl_.abortInitialization();
                    signalStart(false);
                }
            });
        } catch (...) {
            impl_.recordError(BackendStage::Thread, -1);
            CloseHandle(stopEvent_);
            stopEvent_ = nullptr;
            return false;
        }
        std::unique_lock<std::mutex> lock(startMutex_);
        startCv_.wait(lock, [this] { return startDone_; });
        const bool ok = startOk_;
        lock.unlock();
        if (!ok) stop();
        return ok;
    }

    void stop() override {
        if (stopEvent_) SetEvent(stopEvent_);
        if (backend_.joinable()) backend_.join();
        if (stopEvent_) { CloseHandle(stopEvent_); stopEvent_ = nullptr; }
        impl_.setBackendRunning(false);
    }
};
} // namespace

std::unique_ptr<BackendHost> createOsBackend(EngineTestAccess::Impl& impl) {
    return std::make_unique<WasapiBackend>(impl);
}
} // namespace audio::detail

#else
namespace audio::detail {
std::unique_ptr<BackendHost> createOsBackend(EngineTestAccess::Impl&) { return nullptr; }
} // namespace audio::detail
#endif