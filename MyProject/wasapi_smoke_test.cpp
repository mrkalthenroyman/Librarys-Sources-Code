// wasapi_smoke_test.cpp
// Live Windows WASAPI playback & hot-swap smoke test (no AUDIO_EXTERNAL_BACKEND).

#include "audio.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <thread>
#include <vector>

namespace {

audio::SoundBufferPtr makeStereoPingPong(std::uint32_t rate, std::size_t frames) {
    if (rate == 0 || frames < 2 || frames > SIZE_MAX / 2) return {};
    constexpr double kPi = 3.14159265358979323846;
    std::vector<std::int16_t> data(frames * 2, 0);
    const std::size_t half = frames / 2;
    for (std::size_t i = 0; i < frames; ++i) {
        const double t = double(i) / double(rate);
        const double env = std::sin(kPi * double(i % half) / double(half));
        if (i < half) {
            const double s = std::sin(2.0 * kPi * 440.0 * t) * 0.35 * env;
            data[i * 2] = static_cast<std::int16_t>(std::lround(s * 32767.0));
        } else {
            const double s = std::sin(2.0 * kPi * 660.0 * t) * 0.35 * env;
            data[i * 2 + 1] = static_cast<std::int16_t>(std::lround(s * 32767.0));
        }
    }
    return audio::SoundBuffer::create(data.data(), data.size(), rate, 2);
}

audio::SoundBufferPtr makeMonoPulse(std::uint32_t rate, std::size_t frames) {
    if (rate == 0 || frames == 0) return {};
    constexpr double kPi = 3.14159265358979323846;
    std::vector<std::int16_t> data(frames, 0);
    for (std::size_t i = 0; i < frames; ++i) {
        const double t = double(i) / double(rate);
        const double mod = 0.5 + 0.5 * std::sin(2.0 * kPi * 2.5 * t);
        const double tone = std::sin(2.0 * kPi * 220.0 * t) + 0.4 * std::sin(2.0 * kPi * 440.0 * t);
        const double v = std::clamp(tone * 0.25 * mod, -1.0, 1.0);
        data[i] = static_cast<std::int16_t>(std::lround(v * 32767.0));
    }
    return audio::SoundBuffer::create(data.data(), data.size(), rate, 1);
}

} // namespace

int main() {
    audio::AudioConfig cfg;
    cfg.useOsBackend = true;
    cfg.masterVolume = 0.8f;
    cfg.resampleQuality = audio::ResampleQuality::Bandlimited;
    cfg.spatialMode = audio::SpatialMode::TrueForwardBack;
    cfg.airAbsorption = true;

    audio::Engine eng;
    if (!eng.initialize(cfg)) {
        const auto err = eng.getBackendError();
        std::printf("WASAPI initialize failed: stage=%u nativeCode=0x%08x\n",
                    unsigned(err.stage), unsigned(err.nativeCode));
        return 1;
    }

    const auto initStats = eng.getStats();
    std::printf("WASAPI started: outputRate=%u Hz, backendRunning=%d\n",
                unsigned(initStats.outputSampleRate), int(initStats.backendRunning));

    // 1. Stereo 2D check: 440 Hz on Left (0.75s), then 660 Hz on Right (0.75s).
    std::printf("[1/3] Playing 2D stereo test (Left then Right)...\n");
    auto stereo = makeStereoPingPong(48000, 72000);
    if (!stereo) {
        std::printf("FAIL: could not construct stereo test buffer.\n");
        eng.shutdown();
        return 1;
    }
    const auto stereoHandle = eng.play2D(stereo, 1.0f, 1.0f, false);
    if (!stereoHandle) {
        std::printf("FAIL: could not queue stereo test voice.\n");
        eng.shutdown();
        return 1;
    }
    for (int i = 0; i < 80; ++i) {
        eng.collectGarbage();
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }

    // 2. 3D orbit + Underwater low-pass filter toggle.
    std::printf("[2/3] Playing 3D orbiting voice + underwater low-pass toggle...\n");
    auto pulse = makeMonoPulse(22050, 22050);
    if (!pulse) {
        std::printf("FAIL: could not construct mono test buffer.\n");
        eng.shutdown();
        return 1;
    }
    eng.setListener(0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    auto h = eng.play3D(pulse, {0.0f, 0.0f, 1200.0f}, 1.0f, 1.0f, true);
    if (!h) {
        std::printf("FAIL: could not queue 3D test voice.\n");
        eng.shutdown();
        return 1;
    }

    constexpr double kTwoPi = 6.28318530717958647692;
    for (int step = 0; step < 150; ++step) {
        if (step == 50) {
            std::printf("      -> Underwater low-pass ON (650 Hz)\n");
            eng.setEnvironmentLowPass(650.0f);
        } else if (step == 100) {
            std::printf("      -> Underwater low-pass OFF\n");
            eng.setEnvironmentLowPass(0.0f);
        }
        const double angle = kTwoPi * double(step) / 150.0;
        const float px = static_cast<float>(std::sin(angle) * 1800.0);
        const float pz = static_cast<float>(std::cos(angle) * 1800.0);
        if (!eng.updateVoice(h, {px, 0.0f, pz}, 1.0f, 1.0f)) {
            std::printf("FAIL: 3D test voice became unavailable at step %d.\n", step);
            eng.shutdown();
            return 1;
        }
        eng.collectGarbage();
        std::this_thread::sleep_for(std::chrono::milliseconds(25));
    }

    // 3. Hot-swap window (optional manual Windows default audio device switch).
    std::printf("[3/3] Holding 2.5s (try switching Windows default audio device now)...\n");
    for (int i = 0; i < 100; ++i) {
        eng.collectGarbage();
        std::this_thread::sleep_for(std::chrono::milliseconds(25));
    }

    eng.stopAll(false);
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    eng.collectGarbage();

    const auto stats = eng.getStats();
    const auto err = eng.getBackendError();
    std::printf("Done. renderedFrames=%llu active=%zu dropped=%llu recoveries=%u errors=%llu\n",
                static_cast<unsigned long long>(stats.renderedFrames),
                stats.activeVoices,
                static_cast<unsigned long long>(stats.droppedCommands),
                unsigned(stats.deviceRecoveries),
                static_cast<unsigned long long>(err.occurrences));

    eng.shutdown();

    if (stats.renderedFrames == 0 || stats.droppedCommands != 0) {
        std::printf("FAIL: unexpected stats!\n");
        return 1;
    }
    return 0;
}