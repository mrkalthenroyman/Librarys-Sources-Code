// Interactive Windows WASAPI diagnostic test.
// Writes timestamped snapshots to a caller-supplied TXT file while allowing
// manual default-device switching and endpoint disconnect/reconnect tests.

#include "audio.h"

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

class Logger {
public:
    explicit Logger(const std::string& path) : file_(path, std::ios::out | std::ios::trunc) {}

    bool isOpen() const { return file_.is_open(); }

    void line(const std::string& message) {
        const std::string rendered = timestamp() + " | " + message;
        std::cout << rendered << '\n' << std::flush;
        if (file_) {
            file_ << rendered << '\n';
            file_.flush();
        }
    }

private:
    static std::string timestamp() {
        using namespace std::chrono;
        const auto now = system_clock::now();
        const auto time = system_clock::to_time_t(now);
        const auto ms = duration_cast<milliseconds>(now.time_since_epoch()).count() % 1000;
        std::tm local{};
#ifdef _WIN32
        localtime_s(&local, &time);
#else
        localtime_r(&time, &local);
#endif
        std::ostringstream out;
        out << std::put_time(&local, "%Y-%m-%d %H:%M:%S")
            << '.' << std::setw(3) << std::setfill('0') << ms;
        return out.str();
    }

    std::ofstream file_;
};

#ifdef _WIN32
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

std::string hexCode(std::int32_t code) {
    std::ostringstream out;
    out << "0x" << std::uppercase << std::hex
        << static_cast<std::uint32_t>(code);
    return out.str();
}

void logSnapshot(Logger& log, audio::Engine& engine, const char* label) {
    const audio::EngineStats stats = engine.getStats();
    const audio::BackendError error = engine.getBackendError();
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
        << " backendErrorCode=" << hexCode(error.nativeCode)
        << " backendErrorOccurrences=" << error.occurrences;
    log.line(out.str());
}

void monitor(Logger& log, audio::Engine& engine, const char* phase, int seconds) {
    log.line(std::string("MONITOR_BEGIN phase=") + phase + " durationSeconds=" + std::to_string(seconds));
    for (int i = 0; i < seconds; ++i) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        engine.collectGarbage();
        logSnapshot(log, engine, phase);
    }
    log.line(std::string("MONITOR_END phase=") + phase);
}

bool waitForEnter(Logger& log, const std::string& instruction) {
    log.line("USER_READY_REQUIRED | " + instruction);
    std::cout << "\n" << instruction << "\nPress ENTER when ready... " << std::flush;
    std::string ignored;
    if (!std::getline(std::cin, ignored)) {
        log.line("INPUT_ERROR | Could not read ENTER from console stdin.");
        return false;
    }
    log.line("USER_READY | " + instruction);
    return true;
}

enum class UserAction { Completed, Skipped, InputError };

UserAction waitForAction(Logger& log, const char* phase, const std::string& instruction) {
    log.line(std::string("USER_ACTION_REQUIRED phase=") + phase + " | " + instruction);
    for (;;) {
        std::cout << "\n" << instruction
                  << "\nType D then ENTER after completing the action, or S then ENTER to skip: "
                  << std::flush;
        std::string answer;
        if (!std::getline(std::cin, answer)) {
            log.line(std::string("INPUT_ERROR phase=") + phase);
            return UserAction::InputError;
        }
        if (answer == "D" || answer == "d" || answer == "done" || answer == "DONE") {
            log.line(std::string("USER_ACTION_COMPLETED phase=") + phase);
            return UserAction::Completed;
        }
        if (answer == "S" || answer == "s" || answer == "skip" || answer == "SKIP") {
            log.line(std::string("USER_ACTION_SKIPPED phase=") + phase);
            return UserAction::Skipped;
        }
        std::cout << "Please type D or S.\n";
    }
}

audio::SoundBufferPtr makeTone(std::uint32_t rate, std::size_t frames, double frequency, double amplitude) {
    if (rate == 0 || frames == 0 || frames > (static_cast<std::size_t>(-1) / sizeof(std::int16_t)) ||
        !std::isfinite(frequency) || frequency <= 0.0 || frequency >= static_cast<double>(rate) * 0.5 ||
        !std::isfinite(amplitude) || amplitude <= 0.0 || amplitude > 0.8) return {};
    constexpr double pi = 3.14159265358979323846;
    std::vector<std::int16_t> pcm(frames);
    for (std::size_t i = 0; i < frames; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(rate);
        const double value = std::sin(2.0 * pi * frequency * t) * amplitude;
        pcm[i] = static_cast<std::int16_t>(std::lround(value * 32767.0));
    }
    return audio::SoundBuffer::create(pcm.data(), pcm.size(), rate, 1);
}

void logRecoveryDelta(Logger& log, const char* phase, std::uint32_t before, std::uint32_t after) {
    std::ostringstream out;
    out << phase << "_RECOVERY_DELTA=" << (after - before)
        << " before=" << before << " after=" << after;
    log.line(out.str());
}
#endif // _WIN32

void logBuildInfo(Logger& log) {
    log.line("TEST_FORMAT=WASAPI_DIAGNOSTIC_V1");
#ifdef _WIN32
    log.line("COMPILED_FOR=_WIN32");
#else
    log.line("COMPILED_FOR=NON_WINDOWS (this test must only run on Windows)");
#endif
#if defined(__MINGW32__)
    log.line("COMPILER=MinGW");
#elif defined(_MSC_VER)
    log.line(std::string("COMPILER=MSVC version=") + std::to_string(_MSC_VER));
#elif defined(__GNUC__)
    log.line(std::string("COMPILER=GCC version=") + std::to_string(__GNUC__) + "." + std::to_string(__GNUC_MINOR__));
#endif
#ifdef _WIN32
    SYSTEM_INFO info{};
    GetNativeSystemInfo(&info);
    log.line(std::string("PROCESSOR_ARCHITECTURE=" ) + std::to_string(info.wProcessorArchitecture));
#endif
}

} // namespace

int main(int argc, char** argv) {
    const std::string logPath = argc > 1 ? argv[1] : "wasapi_runtime_log.txt";
    Logger log(logPath);
    if (!log.isOpen()) {
        std::cerr << "ERROR: cannot create log file: " << logPath << '\n';
        return 2;
    }

    logBuildInfo(log);
    log.line("LOG_FILE=" + logPath);
    log.line("INSTRUCTIONS=Keep this console open. Do not run another instance of this test at the same time.");

#ifndef _WIN32
    log.line("FATAL=This test requires the native Windows WASAPI backend.");
    return 3;
#else
    audio::AudioConfig config;
    config.useOsBackend = true;
    config.outputSampleRate = 48000;
    config.masterVolume = 0.35f;
    config.resampleQuality = audio::ResampleQuality::Bandlimited;
    config.spatialMode = audio::SpatialMode::TrueForwardBack;
    config.airAbsorption = true;

    audio::Engine engine;
    log.line("INITIALIZE_BEGIN | useOsBackend=1 requestedRate=48000 masterVolume=0.35");
    if (!engine.initialize(config)) {
        const auto error = engine.getBackendError();
        log.line(std::string("INITIALIZE_FAIL | stage=") + backendStageName(error.stage) +
                 " nativeCode=" + hexCode(error.nativeCode) +
                 " occurrences=" + std::to_string(error.occurrences));
        return 10;
    }
    log.line("INITIALIZE_OK");
    logSnapshot(log, engine, "AFTER_INITIALIZE");

    auto tone = makeTone(48000, 48000, 440.0, 0.18);
    if (!tone) {
        log.line("FAIL | Could not allocate 1-second 440Hz mono test sound.");
        engine.shutdown();
        return 11;
    }
    const auto loopVoice = engine.play2D(tone, 0.7f, 1.0f, true);
    if (!loopVoice) {
        log.line("FAIL | play2D did not return a valid looping voice handle.");
        engine.shutdown();
        return 12;
    }
    log.line("PLAYBACK_STARTED | tone=440Hz channels=mono duration=1s loop=1 volume=0.7");
    monitor(log, engine, "BASELINE", 8);

    const std::uint32_t beforeSwitchRecoveries = engine.getStats().deviceRecoveries;
    const UserAction switchAction = waitForAction(log, "PHASE_1_DEFAULT_SWITCH",
        "While the tone is playing, change Windows Settings > System > Sound > Output to a DIFFERENT playback device. If only one output device is available, choose S to skip.");
    if (switchAction == UserAction::InputError) {
        engine.shutdown();
        return 13;
    }
    monitor(log, engine, switchAction == UserAction::Completed ? "AFTER_DEFAULT_DEVICE_SWITCH" : "PHASE_1_SWITCH_SKIPPED", 15);
    const std::uint32_t afterSwitchRecoveries = engine.getStats().deviceRecoveries;
    logRecoveryDelta(log, "PHASE_1_DEFAULT_SWITCH", beforeSwitchRecoveries, afterSwitchRecoveries);

    if (!waitForEnter(log,
        "PHASE_2_PREP: Press ENTER when ready. The test will then start a quiet 30-second one-shot tone before asking you to disconnect the current output.")) {
        engine.shutdown();
        return 14;
    }
    auto oneShotProbe = makeTone(48000, 48000u * 60u, 523.25, 0.10);
    if (!oneShotProbe) {
        log.line("FAIL | Could not allocate the 60-second one-shot recovery probe.");
        engine.shutdown();
        return 16;
    }
    const auto oneShotHandle = engine.play2D(oneShotProbe, 0.45f, 1.0f, false);
    if (!oneShotHandle) {
        log.line("FAIL | Could not queue the one-shot recovery probe.");
        engine.shutdown();
        return 17;
    }
    log.line("ONE_SHOT_PROBE_STARTED | frequency=523.25Hz duration=60s loop=0 volume=0.45");
    logSnapshot(log, engine, "AFTER_ONE_SHOT_QUEUED");
    const std::uint32_t beforeDisconnectRecoveries = engine.getStats().deviceRecoveries;
    const UserAction disconnectAction = waitForAction(log, "PHASE_2_ENDPOINT_DISCONNECT",
        "NOW disconnect/disable the CURRENT default output endpoint (USB/Bluetooth if possible). Keep it disconnected. If there is no safe removable endpoint, choose S to skip.");
    if (disconnectAction == UserAction::InputError) {
        engine.shutdown();
        return 18;
    }
    if (disconnectAction == UserAction::Skipped) {
        engine.tryStopVoice(oneShotHandle, true);
        log.line("ONE_SHOT_PROBE_CANCELLED | disconnect phase skipped");
    }
    monitor(log, engine, disconnectAction == UserAction::Completed ? "AFTER_ENDPOINT_DISCONNECT" : "PHASE_2_DISCONNECT_SKIPPED",
            disconnectAction == UserAction::Completed ? 15 : 5);
    const std::uint32_t afterDisconnectRecoveries = engine.getStats().deviceRecoveries;
    logRecoveryDelta(log, "PHASE_2_ENDPOINT_DISCONNECT", beforeDisconnectRecoveries, afterDisconnectRecoveries);
    logSnapshot(log, engine, "AFTER_DISCONNECT_ONE_SHOT_CHECK");

    const std::uint32_t beforeReconnectRecoveries = engine.getStats().deviceRecoveries;
    const UserAction reconnectAction = waitForAction(log, "PHASE_3_ENDPOINT_RECONNECT",
        "Reconnect/enable that same endpoint. If Windows does not automatically make it the default output, select it again under Settings > System > Sound > Output. If you skipped disconnect, choose S here too.");
    if (reconnectAction == UserAction::InputError) {
        engine.shutdown();
        return 15;
    }
    monitor(log, engine, reconnectAction == UserAction::Completed ? "AFTER_ENDPOINT_RECONNECT" : "PHASE_3_RECONNECT_SKIPPED",
            reconnectAction == UserAction::Completed ? 20 : 5);
    const std::uint32_t afterReconnectRecoveries = engine.getStats().deviceRecoveries;
    logRecoveryDelta(log, "PHASE_3_ENDPOINT_RECONNECT", beforeReconnectRecoveries, afterReconnectRecoveries);

    log.line("STOP_BEGIN");
    engine.stopAll(false);
    std::this_thread::sleep_for(std::chrono::seconds(1));
    engine.collectGarbage();
    logSnapshot(log, engine, "BEFORE_SHUTDOWN");

    const audio::EngineStats finalStats = engine.getStats();
    const audio::BackendError finalError = engine.getBackendError();
    const bool basicPass = finalStats.initialized && finalStats.backendRunning &&
                           finalStats.renderedFrames > 0 && finalStats.droppedCommands == 0;
    log.line(std::string("BASIC_RESULT=") + (basicPass ? "PASS" : "FAIL"));
    const bool recoveryObserved = finalStats.deviceRecoveries > 0;
    log.line(std::string("RECOVERY_OBSERVED=") + (recoveryObserved ? "1" : "0"));
    log.line(std::string("HOTSWAP_RESULT=") +
             ((basicPass && recoveryObserved) ? "RECOVERY_OBSERVED_CHECK_PHASE_DELTAS" :
              (basicPass ? "INCONCLUSIVE_NO_RECOVERY_COUNTER" : "FAIL_BACKEND_NOT_HEALTHY")));
    log.line(std::string("RECOVERY_COUNT=") + std::to_string(finalStats.deviceRecoveries));
    log.line(std::string("FINAL_BACKEND_RUNNING=") + (finalStats.backendRunning ? "1" : "0"));
    log.line(std::string("FINAL_BACKEND_ERROR_STAGE=") + backendStageName(finalError.stage));
    log.line(std::string("FINAL_BACKEND_ERROR_CODE=") + hexCode(finalError.nativeCode));
    log.line(std::string("FINAL_BACKEND_ERROR_OCCURRENCES=") + std::to_string(finalError.occurrences));

    log.line("SHUTDOWN_BEGIN");
    engine.shutdown();
    log.line("SHUTDOWN_COMPLETE");
    log.line("TEST_COMPLETE");
    return basicPass ? 0 : 20;
#endif
}
