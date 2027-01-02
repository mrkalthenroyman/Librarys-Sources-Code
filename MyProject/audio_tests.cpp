// audio_tests.cpp
// Comprehensive unit & integration tests for audio::Engine.

#ifndef AUDIO_EXTERNAL_BACKEND
#define AUDIO_EXTERNAL_BACKEND
#endif
#ifndef MAX_CHANNEL
#define MAX_CHANNEL 17
#endif
#ifndef MAX_RADIUS
#define MAX_RADIUS 1700
#endif
#ifndef MIN_RADIUS
#define MIN_RADIUS 170
#endif
#if MAX_CHANNEL != 17
    #error "audio.h must not override an application MAX_CHANNEL macro"
#endif
#if MAX_RADIUS != 1700
    #error "audio.h must not override an application MAX_RADIUS macro"
#endif
#if MIN_RADIUS != 170
    #error "audio.h must not override an application MIN_RADIUS macro"
#endif
#include "audio_internal.h"

static_assert(MAX_CHANNEL == 17, "audio.h must not override an application MAX_CHANNEL macro");
static_assert(MAX_RADIUS == 1700, "audio.h must not override an application MAX_RADIUS macro");
static_assert(MIN_RADIUS == 170, "audio.h must not override an application MIN_RADIUS macro");

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <mutex>
#include <thread>
#include <type_traits>
#include <vector>

using namespace audio;
using namespace audio::detail;

static_assert(!std::is_copy_constructible<Engine>::value, "Engine must remain non-copyable");
static_assert(!std::is_move_constructible<Engine>::value, "Engine must remain non-movable");
static_assert(!std::is_move_assignable<Engine>::value, "Engine must remain non-move-assignable");

namespace {

int g_tests = 0, g_failures = 0;

#define CHECK(cond) do { \
    ++g_tests; \
    if (!(cond)) { \
        std::printf("FAIL: %s (line %d)\n", #cond, __LINE__); \
        ++g_failures; \
    } \
} while (0)

#define CHECK_NEAR(a, b, eps) do { \
    ++g_tests; \
    double _a = (a), _b = (b); \
    if (std::fabs(_a - _b) > (eps)) { \
        std::printf("FAIL: %s (line %d): %.9f vs %.9f (eps=%.2e)\n", \
                    #a, __LINE__, _a, _b, (double)(eps)); \
        ++g_failures; \
    } \
} while (0)

std::vector<std::int16_t> makeSine(double freqHz, std::uint32_t sampleRate,
                                   std::size_t frames, double amp = 0.5) {
    std::vector<std::int16_t> out(frames, 0);
    for (std::size_t i = 0; i < frames; ++i) {
        const double phase = 2.0 * double(kPi) * freqHz * double(i) / double(sampleRate);
        const double v = std::clamp(std::sin(phase) * amp, -1.0, 1.0);
        out[i] = static_cast<std::int16_t>(std::lround(v * 32767.0));
    }
    return out;
}

double rmsChannel(const std::vector<float>& interleaved,
                  std::size_t startFrame, std::size_t frameCount, std::size_t ch) {
    double sumSq = 0.0;
    for (std::size_t i = 0; i < frameCount; ++i) {
        const double s = double(interleaved[(startFrame + i) * 2 + ch]);
        sumSq += s * s;
    }
    return std::sqrt(sumSq / double(frameCount));
}

void testBounded() {
    CHECK(bounded(0.0f, -1.0f, 1.0f) == 0.0f);
    CHECK(bounded(2.5f, -1.0f, 1.0f) == 1.0f);
    CHECK(bounded(-2.5f, -1.0f, 1.0f) == -1.0f);
    CHECK(bounded(0.5f, 0.0f, 1.0f) == 0.5f);

    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float inf = std::numeric_limits<float>::infinity();
    CHECK(bounded(nan, -1.0f, 1.0f) == 0.0f);
    CHECK(bounded(inf, -1.0f, 1.0f) == 0.0f);
    CHECK(bounded(-inf, -1.0f, 1.0f) == 0.0f);
}

void testFinite() {
    CHECK(finite({0.0f, 0.0f, 0.0f}));
    CHECK(finite({1.5f, -2.5f, 3.5f}));

    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float inf = std::numeric_limits<float>::infinity();
    CHECK(!finite({nan, 0.0f, 0.0f}));
    CHECK(!finite({0.0f, inf, 0.0f}));
    CHECK(!finite({0.0f, 0.0f, -inf}));
}

void testConversions() {
    CHECK(toFloat(-32768) == -1.0f);
    CHECK(toFloat(0) == 0.0f);
    CHECK_NEAR(double(toFloat(32767)), 32767.0 / 32768.0, 1e-6);

    CHECK(toInt16(-1.0f) == -32768);
    CHECK(toInt16(0.0f) == 0);
    CHECK(toInt16(1.0f) == 32767);
    CHECK(toInt16(2.0f) == 32767);
    CHECK(toInt16(-2.0f) == -32768);

    for (int v : {-32768, -16384, -1, 0, 1, 16384, 32766})
        CHECK(toInt16(toFloat(static_cast<std::int16_t>(v))) == v);
}


void testSoundBufferValidation() {
    const std::int16_t sample = 1234;
    CHECK(!SoundBuffer::create(nullptr, 1, 22050, 1));
    CHECK(!SoundBuffer::create(&sample, 0, 22050, 1));
    CHECK(!SoundBuffer::create(&sample, 1, 0, 1));
    CHECK(!SoundBuffer::create(&sample, 1, kMaxSourceSampleRate + 1, 1));
    CHECK(!SoundBuffer::create(&sample, 1, 22050, 3));
    CHECK(!SoundBuffer::create(&sample, 1, 22050, 2));
    CHECK(!SoundBuffer::create(&sample, SIZE_MAX, 22050, 1));

    CHECK((!SoundBufferView{nullptr, 1, 22050, 1}.valid()));
    CHECK((!SoundBufferView{&sample, 1, 22050, 2}.valid()));
    CHECK((SoundBufferView{&sample, 1, 22050, 1}.valid()));

    const std::size_t vectorMax = std::vector<std::int16_t>{}.max_size();
    const std::size_t ptrdiffMax = static_cast<std::size_t>(
        std::numeric_limits<std::ptrdiff_t>::max() - 32);
    if (vectorMax < ptrdiffMax) {
        const std::size_t tooMany = vectorMax + 1u;
        CHECK((!SoundBufferView{&sample, tooMany, 22050, 1}.valid()));
        CHECK(!SoundBuffer::create(&sample, tooMany, 22050, 1));
    }
}

void testSincTable() {
    std::vector<float> table;
    buildSincTable(table);
    CHECK(table.size() == kSincSize);

    for (int band = 0; band < kSincBands; ++band) {
        for (int phase = 0; phase <= kSincPhases; ++phase) {
            const float* k = table.data() +
                (std::size_t(band) * (kSincPhases + 1) + std::size_t(phase)) * kSincTaps;
            double sum = 0;
            for (int t = 0; t < kSincTaps; ++t) sum += double(k[t]);
            CHECK_NEAR(sum, 1.0, 1e-4);
        }
    }

    const float* k0 = table.data();
    CHECK_NEAR(double(k0[15]), 1.0, 1e-5);
    for (int t = 0; t < kSincTaps; ++t)
        if (t != 15) CHECK_NEAR(double(k0[t]), 0.0, 1e-5);
}

void testResampling() {
    std::int16_t linData[] = {0, 8000, 16000, 24000, 32000};
    auto linBuf = SoundBuffer::create(linData, 5, 22050, 1);
    double mid = double(sampleChannel(*linBuf, 2.5, 0, false, ResampleQuality::Linear));
    double expected = 0.5 * (double(toFloat(16000)) + double(toFloat(24000)));
    CHECK_NEAR(mid, expected, 1e-6);

    std::int16_t hermData[] = {0, 8000, 16000, 24000, 32000, 24000, 16000, 8000, 0};
    auto hermBuf = SoundBuffer::create(hermData, 9, 22050, 1);
    CHECK_NEAR(double(sampleChannel(*hermBuf, 4.0, 0, false, ResampleQuality::CubicHermite)),
               double(toFloat(32000)), 1e-6);
    CHECK_NEAR(double(sampleChannel(*hermBuf, 2.0, 0, false, ResampleQuality::CubicHermite)),
               double(toFloat(16000)), 1e-6);
    CHECK_NEAR(double(sampleChannel(*hermBuf, 4.5, 0, false, ResampleQuality::CubicHermite)),
               0.885009765625, 1e-6);

    std::int16_t sincData[32];
    for (int i = 0; i < 32; ++i) sincData[i] = static_cast<std::int16_t>(i * 1000);
    auto sincBuf = SoundBuffer::create(sincData, 32, 22050, 1);
    std::vector<float> table;
    buildSincTable(table);
    CHECK_NEAR(double(sampleSincChannel(*sincBuf, 15.0, 0, false, table.data())),
               double(toFloat(sincData[15])), 1e-5);
}

void testSpatialGains() {
    ListenerState l;
    l.position = {0, 0, 0};
    l.yawRadians = 0;
    float left, right;

    computeSpatialGains(l, {0, 0, 0}, 1.0f, false, left, right);
    CHECK_NEAR(double(left), 180.0 / 256.0, 1e-6);
    CHECK_NEAR(double(right), 180.0 / 256.0, 1e-6);

    computeSpatialGains(l, {0, 0, 1000}, 1.0f, true, left, right);
    CHECK_NEAR(double(left), 0.390990, 1e-5);
    CHECK_NEAR(double(right), 0.390990, 1e-5);

    computeSpatialGains(l, {1000, 0, 0}, 1.0f, true, left, right);
    CHECK_NEAR(double(left), 0.055874, 1e-4);
    CHECK_NEAR(double(right), 0.558557, 1e-5);

    float fL, fR, bL, bR;
    computeSpatialGains(l, {0, 0, 1000}, 1.0f, true, fL, fR, SpatialMode::TrueForwardBack);
    computeSpatialGains(l, {0, 0, -1000}, 1.0f, true, bL, bR, SpatialMode::TrueForwardBack);
    CHECK(bL < fL && bR < fR);
}

void testStereoBuffers() {
    constexpr std::size_t kFrames = 4800;
    std::vector<std::int16_t> mono = makeSine(440.0, 48000, kFrames, 0.5);
    std::vector<std::int16_t> leftOnlyStereo(kFrames * 2, 0);
    for (std::size_t i = 0; i < kFrames; ++i) leftOnlyStereo[i * 2] = mono[i];

    // Odd sample count for 2-channel buffer must fail validation.
    CHECK(!SoundBuffer::create(leftOnlyStereo.data(), 101, 48000, 2));
    CHECK(!SoundBuffer::create(leftOnlyStereo.data(), 100, 48000, 3));

    auto sBuf = SoundBuffer::create(leftOnlyStereo.data(), leftOnlyStereo.size(), 48000, 2);
    CHECK(sBuf && sBuf->valid() && sBuf->channels() == 2 && sBuf->frameCount() == kFrames);

    Engine eng;
    AudioConfig cfg;
    cfg.useOsBackend = false;
    cfg.outputSampleRate = 48000;
    cfg.airAbsorption = false;
    CHECK(eng.initialize(cfg));

    // 2D stereo playback preserves channel separation.
    VoiceHandle h2 = eng.play2D(sBuf, 1.0f, 1.0f, false);
    CHECK(static_cast<bool>(h2));
    std::vector<float> out(1024 * 2, 0.0f);
    eng.renderFramesFloat(out.data(), 1024);
    const double l2d = rmsChannel(out, 256, 768, 0);
    const double r2d = rmsChannel(out, 256, 768, 1);
    CHECK(l2d > 0.1);
    CHECK(r2d < 1e-6);

    eng.stopAll(true);
    eng.renderFramesFloat(out.data(), 256);

    // 3D playback downmixes stereo to mono before spatial panning.
    VoiceHandle h3 = eng.play3D(sBuf, {0.0f, 0.0f, 1000.0f}, 1.0f, 1.0f, false);
    CHECK(static_cast<bool>(h3));
    eng.renderFramesFloat(out.data(), 1024);
    const double l3d = rmsChannel(out, 256, 768, 0);
    const double r3d = rmsChannel(out, 256, 768, 1);
    CHECK(l3d > 0.05 && r3d > 0.05);
    CHECK_NEAR(l3d, r3d, 1e-5);

    eng.shutdown();
}

void testListenerPitchAndSpatialParams() {
    // Looking straight UP (+pi/2): +Y is in front, -Y is behind.
    ListenerState l;
    l.position = {0.0f, 0.0f, 0.0f};
    l.yawRadians = 0.0f;
    l.pitchRadians = kPi * 0.5f;

    float upL = 0, upR = 0, dnL = 0, dnR = 0;
    computeSpatialGains(l, {0.0f, 1000.0f, 0.0f}, 1.0f, true, upL, upR, SpatialMode::TrueForwardBack);
    computeSpatialGains(l, {0.0f, -1000.0f, 0.0f}, 1.0f, true, dnL, dnR, SpatialMode::TrueForwardBack);
    CHECK(dnL < upL && dnR < upR);

    // Invalid spatial config must be rejected cleanly.
    Engine eng;
    AudioConfig badCfg;
    badCfg.useOsBackend = false;
    badCfg.fadeRange = 0.0f;
    CHECK(!eng.initialize(badCfg));
    CHECK(eng.getBackendError().stage == BackendStage::Configuration);

    // Custom small world scale (e.g. meters).
    AudioConfig meterCfg;
    meterCfg.useOsBackend = false;
    meterCfg.outputSampleRate = 48000;
    meterCfg.minRadius = 2.0f;
    meterCfg.fadeStartDistance = 20.0f;
    meterCfg.fadeRange = 10.0f;
    meterCfg.attenuationRef = 5.0f;
    CHECK(eng.initialize(meterCfg));

    eng.setListener(0.0f, 0.0f, 0.0f, 0.0f, kPi * 0.5f);
    auto tone = makeSine(440.0, 48000, 4800, 0.5);
    auto buf = SoundBuffer::create(tone.data(), tone.size(), 48000, 1);

    // Beyond minRadius + fadeStartDistance + fadeRange = 32 units -> silent.
    CHECK(static_cast<bool>(eng.play3D(buf, {0.0f, 40.0f, 0.0f}, 1.0f, 1.0f, false)));
    std::vector<float> out(512 * 2, 0.0f);
    eng.renderFramesFloat(out.data(), 512);
    CHECK(rmsChannel(out, 0, 512, 0) < 1e-6);
    CHECK(rmsChannel(out, 0, 512, 1) < 1e-6);

    eng.shutdown();
}

void testAirAbsorptionAndEnvironmentLowPass() {
    Engine eng;
    AudioConfig cfg;
    cfg.useOsBackend = false;
    cfg.outputSampleRate = 48000;
    cfg.airAbsorption = false;
    CHECK(eng.initialize(cfg));

    auto hiData = makeSine(6000.0, 48000, 9600, 0.6);
    auto loData = makeSine(200.0, 48000, 9600, 0.6);
    auto hiBuf = SoundBuffer::create(hiData.data(), hiData.size(), 48000, 1);
    auto loBuf = SoundBuffer::create(loData.data(), loData.size(), 48000, 1);

    // Environment low-pass (underwater effect) strongly attenuates 6 kHz tone.
    VoiceHandle h2 = eng.play2D(hiBuf, 1.0f, 1.0f, true);
    CHECK(static_cast<bool>(h2));
    std::vector<float> dry(1024 * 2, 0.0f);
    eng.renderFramesFloat(dry.data(), 1024);
    const double rmsDry = rmsChannel(dry, 256, 768, 0);
eng.setEnvironmentLowPass(500.0f);
    std::vector<float> wet(4800 * 2, 0.0f);
    eng.renderFramesFloat(wet.data(), 4800);
    const double rmsWet = rmsChannel(wet, 3840, 960, 0);
    CHECK(rmsDry > 0.1);
    CHECK(rmsWet < rmsDry * 0.25);

    eng.setEnvironmentLowPass(0.0f);
    eng.stopAll(true);
    eng.renderFramesFloat(wet.data(), 4800);

    // Distance air absorption attenuates 6 kHz far more than 200 Hz.
    auto measureFar = [&](const SoundBufferPtr& b, bool air) -> double {
        eng.setAirAbsorption(air);
        VoiceHandle vh = eng.play3D(b, {0.0f, 0.0f, 7000.0f}, 1.0f, 1.0f, true);
        CHECK(static_cast<bool>(vh));
        std::vector<float> tmp(2048 * 2, 0.0f);
        eng.renderFramesFloat(tmp.data(), 2048);
        const double r = rmsChannel(tmp, 1024, 1024, 0);
        CHECK(eng.tryStopVoice(vh, true));
        eng.renderFramesFloat(tmp.data(), 256);
        return r;
    };

    const double rms200Off = measureFar(loBuf, false);
    const double rms200On  = measureFar(loBuf, true);
    const double rms6kOff  = measureFar(hiBuf, false);
    const double rms6kOn   = measureFar(hiBuf, true);

    const double ratio200 = rms200On / rms200Off;
    const double ratio6k  = rms6kOn / rms6kOff;
    CHECK(ratio200 > 0.90);
    CHECK(ratio6k < 0.70);
    CHECK(ratio6k < ratio200 * 0.75);

    eng.shutdown();
}

void testSoftLimit() {
    CHECK(softLimitSample(0.0f) == 0.0f);
    CHECK(softLimitSample(0.5f) == 0.5f);
    CHECK(softLimitSample(0.8f) == 0.8f);
    CHECK(softLimitSample(-0.8f) == -0.8f);
    CHECK(softLimitSample(0.9f) > 0.8f && softLimitSample(0.9f) < 1.0f);
    CHECK(softLimitSample(-0.9f) < -0.8f && softLimitSample(-0.9f) > -1.0f);
    CHECK(softLimitSample(10.0f) <= 1.0f && softLimitSample(10.0f) > 0.99f);
    CHECK(softLimitSample(-10.0f) >= -1.0f && softLimitSample(-10.0f) < -0.99f);

    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float inf = std::numeric_limits<float>::infinity();
    CHECK(softLimitSample(nan) == 0.0f);
    CHECK(softLimitSample(inf) <= 1.0f && softLimitSample(inf) >= 0.0f);
    CHECK(softLimitSample(-inf) >= -1.0f && softLimitSample(-inf) <= 0.0f);
}


void testRecoveryFlushWithoutQueuedCommands() {
    /* Regression: a recovery flush must not be stranded by drain()'s idle fast path. */
    EngineTestAccess::Impl impl;
    impl.initialized.store(1u, std::memory_order_release);
    impl.voices.resize(2);
    impl.voices[0].active = true;
    impl.voices[0].loop = false;
    impl.voices[0].target = 1.0f;
    impl.voices[1].active = true;
    impl.voices[1].loop = true;
    impl.voices[1].target = 1.0f;

    impl.markRecoveryFlush();
    impl.drain();

    CHECK(impl.voices[0].target == 0.0f);
    CHECK(impl.voices[1].target == 1.0f);
    CHECK(impl.flushOneShotsPending.load(std::memory_order_acquire) == 0u);
}

void testAmbientNullOwnerClearsSafely() {
    EngineTestAccess::Impl impl;
    std::int16_t pcm[] = {1000, 2000, 3000, 4000};
    auto owner = SoundBuffer::create(pcm, 4, 22050, 1);
    CHECK(static_cast<bool>(owner));

    auto ownerCopy = owner;
    OwnerToken token{};
    {
        std::lock_guard<std::mutex> lock(impl.commandMutex);
        token = impl.allocateOwner(ownerCopy);
    }
    CHECK(static_cast<bool>(token));
    CHECK(!ownerCopy);

    auto& voice = impl.ambient2[0];
    voice.owner = token;
    voice.active = true;
    voice.identity = reinterpret_cast<std::uintptr_t>(pcm);
    voice.target = 1.0f;

    Command clear;
    clear.type = Type::Ambient2;
    clear.identity = reinterpret_cast<std::uintptr_t>(pcm);
    impl.setAmbient(impl.ambient2, clear, false);

    CHECK(voice.active);
    CHECK(voice.target == 0.0f);
    CHECK(voice.owner == token);
    CHECK(impl.ownerData(voice.owner) == owner.get());

    impl.reset(voice);
    CHECK(impl.pendingReclaims.load(std::memory_order_relaxed) == 1);
    CHECK(impl.collect() == 1);
    CHECK(impl.pendingReclaims.load(std::memory_order_relaxed) == 0);
}

void testOwnerGenerationReuse() {
    EngineTestAccess::Impl impl;
    std::int16_t pcm[] = {111, 222, 333, 444};
    auto owner = SoundBuffer::create(pcm, 4, 22050, 1);
    CHECK(static_cast<bool>(owner));

    auto firstOwner = owner;
    OwnerToken first{};
    {
        std::lock_guard<std::mutex> lock(impl.commandMutex);
        first = impl.allocateOwner(firstOwner);
    }
    CHECK(static_cast<bool>(first));
    CHECK(!firstOwner);
    const OwnerToken stale = first;

    impl.retire(first);
    CHECK(!first);
    CHECK(impl.pendingReclaims.load(std::memory_order_relaxed) == 1);
    CHECK(impl.collect() == 1);
    CHECK(impl.ownerData(stale) == nullptr);

    auto secondOwner = owner;
    OwnerToken second{};
    {
        std::lock_guard<std::mutex> lock(impl.commandMutex);
        second = impl.allocateOwner(secondOwner);
    }
    CHECK(static_cast<bool>(second));
    CHECK(second.slot == stale.slot);
    CHECK(second.generation == stale.generation + 1);
    CHECK(impl.ownerData(second) == owner.get());

    impl.retire(second);
    CHECK(impl.collect() == 1);
    CHECK(impl.pendingReclaims.load(std::memory_order_relaxed) == 0);
}

void testHandleGenerationReuse() {
    EngineTestAccess::Impl impl;
    HandleToken first{};
    {
        std::lock_guard<std::mutex> lock(impl.commandMutex);
        first = impl.allocateHandle();
    }
    CHECK(static_cast<bool>(first));
    const HandleToken stale = first;
    impl.releaseHandle(first);
    CHECK(impl.handleStatus(stale) == static_cast<std::uint32_t>(HandleSlotStatus::Free));

    HandleToken second{};
    {
        std::lock_guard<std::mutex> lock(impl.commandMutex);
        impl.nextHandleHint = stale.slot;
        second = impl.allocateHandle();
    }
    CHECK(static_cast<bool>(second));
    CHECK(second.slot == stale.slot);
    CHECK(second.generation == stale.generation + 1);
    CHECK(!impl.requestStop(stale, true));
    CHECK(impl.requestStop(second, false));
    CHECK(impl.handleStatus(second) == static_cast<std::uint32_t>(HandleSlotStatus::StopRequested));
    CHECK(impl.requestStop(second, true));
    CHECK(impl.handleStatus(second) == static_cast<std::uint32_t>(HandleSlotStatus::ImmediateStop));

    impl.releaseHandle(second);
    CHECK(impl.handleStatus(second) == static_cast<std::uint32_t>(HandleSlotStatus::Free));
}


void testRealtimeCounterPrimitives() {
    FrameCounter frames;
    frames.reset();
    frames.add(0xfffffff0ull);
    frames.add(0x40ull);
    CHECK(frames.load() == 0x100000030ull);
    frames.add(std::numeric_limits<std::uint64_t>::max());
    CHECK(frames.load() == std::numeric_limits<std::uint64_t>::max());

    std::atomic<std::uint32_t> saturated{std::numeric_limits<std::uint32_t>::max() - 1u};
    saturatingIncrement(saturated);
    saturatingIncrement(saturated);
    CHECK(saturated.load(std::memory_order_relaxed) == std::numeric_limits<std::uint32_t>::max());

    const float original = 0.375f;
    CHECK(floatFromBits(floatToBits(original)) == original);
}


void testDroppedCommandCounterSaturates() {
    EngineTestAccess::Impl impl;
    impl.initialized.store(1u, std::memory_order_release);

    for (std::size_t i = 0; i < kCommands; ++i) {
        Command command;
        command.type = Type::Spatial;
        command.mode = SpatialMode::LegacySymmetric;
        CHECK(impl.submit(std::move(command)));
    }
    CHECK(impl.commandCount == kCommands);

    impl.dropped.store(std::numeric_limits<std::uint32_t>::max() - 1u,
                       std::memory_order_relaxed);
    Command rejected;
    rejected.type = Type::Spatial;
    rejected.mode = SpatialMode::TrueForwardBack;
    CHECK(!impl.submit(std::move(rejected)));
    CHECK(impl.dropped.load(std::memory_order_relaxed) ==
          std::numeric_limits<std::uint32_t>::max());

    Command rejectedAgain;
    rejectedAgain.type = Type::Spatial;
    rejectedAgain.mode = SpatialMode::LegacySymmetric;
    CHECK(!impl.submit(std::move(rejectedAgain)));
    CHECK(impl.dropped.load(std::memory_order_relaxed) ==
          std::numeric_limits<std::uint32_t>::max());
}

void testBackendErrorSnapshot() {
    BackendErrorState state;
    state.record(BackendStage::Device, -17);
    state.record(BackendStage::Wait, -23);
    const auto snapshot = state.snapshot();
    CHECK(snapshot.stage == BackendStage::Wait);
    CHECK(snapshot.nativeCode == -23);
    CHECK(snapshot.occurrences == 2);

    state.lock();
    state.value.occurrences = std::numeric_limits<std::uint64_t>::max();
    state.unlock();
    state.record(BackendStage::Start, -31);
    CHECK(state.snapshot().occurrences == std::numeric_limits<std::uint64_t>::max());
}


void testFrameCounterConcurrentSnapshots() {
    FrameCounter frames;
    frames.reset();
    constexpr std::uint64_t kUpdates = 200000;
    std::atomic<bool> done{false};
    std::atomic<bool> invalidSnapshot{false};

    std::thread writer([&] {
        for (std::uint64_t i = 0; i < kUpdates; ++i) frames.add(1);
        done.store(true, std::memory_order_release);
    });

    std::uint64_t prior = 0;
    while (!done.load(std::memory_order_acquire)) {
        const auto current = frames.load();
        if (current < prior || current > kUpdates) {
            invalidSnapshot.store(true, std::memory_order_relaxed);
            break;
        }
        prior = current;
    }
    writer.join();

    CHECK(!invalidSnapshot.load(std::memory_order_relaxed));
    CHECK(frames.load() == kUpdates);
}

void testBackendErrorConcurrentWritersAndReader() {
    BackendErrorState state;
    constexpr std::uint32_t kWriters = 4;
    constexpr std::uint32_t kRecordsPerWriter = 10000;
    std::atomic<bool> done{false};
    std::atomic<bool> invalidSnapshot{false};

    std::thread reader([&] {
        std::uint64_t previousOccurrences = 0;
        while (!done.load(std::memory_order_acquire)) {
            const auto snapshot = state.snapshot();
            if (snapshot.occurrences < previousOccurrences) {
                invalidSnapshot.store(true, std::memory_order_relaxed);
                break;
            }
            previousOccurrences = snapshot.occurrences;
            if (snapshot.occurrences != 0) {
                const auto stageNumber = static_cast<std::int32_t>(snapshot.stage);
                if (stageNumber <= 0 || snapshot.nativeCode / 100000 != stageNumber) {
                    invalidSnapshot.store(true, std::memory_order_relaxed);
                    break;
                }
            }
        }
    });

    std::array<std::thread, kWriters> writers;
    const std::array<BackendStage, kWriters> stages = {
        BackendStage::Device, BackendStage::Wait, BackendStage::Start, BackendStage::Padding
    };
    for (std::uint32_t writer = 0; writer < kWriters; ++writer) {
        writers[writer] = std::thread([&, writer] {
            const auto stage = stages[writer];
            const auto base = static_cast<std::int32_t>(stage) * 100000;
            for (std::uint32_t i = 0; i < kRecordsPerWriter; ++i) {
                state.record(stage, base + static_cast<std::int32_t>(i));
            }
        });
    }
    for (auto& writer : writers) writer.join();
    done.store(true, std::memory_order_release);
    reader.join();

    CHECK(!invalidSnapshot.load(std::memory_order_relaxed));
    CHECK(state.snapshot().occurrences ==
          static_cast<std::uint64_t>(kWriters) * kRecordsPerWriter);
}


void testAmbientStatsSeparateFromRegularVoices() {
    Engine engine;
    AudioConfig config;
    config.useOsBackend = false;
    config.outputSampleRate = 48000;
    config.maxVoices = 1;
    CHECK(engine.initialize(config));

    const std::int16_t pcm[] = {1000, -1000, 2000, -2000, 3000, -3000, 4000, -4000};
    auto buffer = SoundBuffer::create(pcm, sizeof(pcm) / sizeof(pcm[0]), 48000, 1);
    CHECK(static_cast<bool>(buffer));

    std::array<float, 256> output{};

    /* Ambient-only: the legacy activeVoices count excludes these channels. */
    CHECK(engine.trySetAmbient2D(buffer, 0.5f));
    CHECK(engine.trySetAmbient3D(buffer, {10.0f, 0.0f, 0.0f}, 0.5f));
    engine.renderFramesFloat(output.data(), 32);

    auto stats = engine.getStats();
    CHECK(stats.activeVoices == 0);
    CHECK(stats.activeAmbient2D == 1);
    CHECK(stats.activeAmbient3D == 1);
    CHECK(stats.activeAmbientVoices == 2);
    CHECK(stats.activeTotalVoices == 2);

    /* Give the first regular voice a non-zero envelope before stealing it into a tail. */
    const auto first = engine.play2D(buffer, 0.5f, 1.0f, true);
    CHECK(static_cast<bool>(first));
    engine.renderFramesFloat(output.data(), 32);
    CHECK(engine.getStats().activeVoices == 1);

    const auto second = engine.play2D(buffer, 0.5f, 1.0f, true);
    CHECK(static_cast<bool>(second));
    engine.renderFramesFloat(output.data(), 32);

    stats = engine.getStats();
    CHECK(stats.activeVoices >= 2); /* Main voice plus its fading stolen tail. */
    CHECK(stats.activeAmbient2D == 1);
    CHECK(stats.activeAmbient3D == 1);
    CHECK(stats.activeAmbientVoices == stats.activeAmbient2D + stats.activeAmbient3D);
    CHECK(stats.activeTotalVoices == stats.activeVoices + stats.activeAmbientVoices);

    /* A regular stop begins fade-out; counters remain post-block activity telemetry. */
    engine.stopAll(false);
    engine.renderFramesFloat(output.data(), 32);
    stats = engine.getStats();
    CHECK(stats.activeAmbientVoices == stats.activeAmbient2D + stats.activeAmbient3D);
    CHECK(stats.activeTotalVoices == stats.activeVoices + stats.activeAmbientVoices);

    engine.stopAll(true);
    engine.renderFramesFloat(output.data(), 32);
    stats = engine.getStats();
    CHECK(stats.activeVoices == 0);
    CHECK(stats.activeAmbient2D == 0);
    CHECK(stats.activeAmbient3D == 0);
    CHECK(stats.activeAmbientVoices == 0);
    CHECK(stats.activeTotalVoices == 0);
    engine.shutdown();
}

void testTryApiAcceptanceAndValidation() {
    Engine engine;
    AudioConfig config;
    config.useOsBackend = false;
    CHECK(engine.initialize(config));

    CHECK(engine.trySetResampleQuality(ResampleQuality::Bandlimited));
    CHECK(!engine.trySetResampleQuality(static_cast<ResampleQuality>(255)));
    CHECK(engine.trySetSpatialMode(SpatialMode::TrueForwardBack));
    CHECK(!engine.trySetSpatialMode(static_cast<SpatialMode>(255)));
    CHECK(engine.trySetAirAbsorption(false));
    CHECK(engine.trySetListener(1.0f, 2.0f, 3.0f, 0.25f));
    const float nan = std::numeric_limits<float>::quiet_NaN();
    CHECK(!engine.trySetListener(nan, 0.0f, 0.0f, 0.0f));
    CHECK(engine.tryStopAll(true));

    std::array<float, 128> output{};
    engine.renderFramesFloat(output.data(), output.size() / 2);
    engine.shutdown();
}


void testPlayViewRejectsInvalidRequestBeforeAcceptance() {
    Engine engine;
    AudioConfig config;
    config.useOsBackend = false;
    CHECK(engine.initialize(config));

    const std::int16_t pcm[] = {1000, -1000, 2000, -2000};
    auto buffer = SoundBuffer::create(pcm, 4, 48000, 1);
    CHECK(static_cast<bool>(buffer));
    const auto validView = buffer->view();

    Engine uninitialized;
    CHECK(!uninitialized.trySetAmbient2D(validView, 0.5f));
    CHECK(!uninitialized.trySetAmbient3D(validView, {10.0f, 0.0f, 0.0f}, 0.5f));
    CHECK(uninitialized.getStats().activeAmbientVoices == 0);

    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float infinity = std::numeric_limits<float>::infinity();

    CHECK(!static_cast<bool>(engine.play2D(SoundBufferView{}, 1.0f, 1.0f, false)));
    CHECK(!static_cast<bool>(engine.play2D(validView, nan, 1.0f, false)));
    CHECK(!static_cast<bool>(engine.play2D(validView, 1.0f, infinity, false)));
    CHECK(!static_cast<bool>(engine.play2D(validView, 0.0f, 1.0f, false)));
    CHECK(!static_cast<bool>(engine.play3D(validView,
        {nan, 0.0f, 0.0f}, 1.0f, 1.0f, false)));
    CHECK(!static_cast<bool>(engine.play3D(validView,
        {0.0f, 0.0f, 0.0f}, 1.0f, 0.0f, false)));

    /* A silent looping voice remains valid by contract. */
    const auto loopingSilent = engine.play2D(validView, 0.0f, 1.0f, true);
    CHECK(static_cast<bool>(loopingSilent));
    CHECK(engine.tryStopVoice(loopingSilent, true));

    std::array<float, 128> output{};
    engine.renderFramesFloat(output.data(), output.size() / 2);
    CHECK(engine.getStats().activeVoices == 0);
    engine.shutdown();

    Engine uninitialized;
    CHECK(!static_cast<bool>(uninitialized.play2D(validView)));
    CHECK(!static_cast<bool>(uninitialized.play3D(validView, {0.0f, 0.0f, 0.0f})));
}

void testInvalidAmbientDoesNotClearExistingVoice() {
    Engine engine;
    AudioConfig config;
    config.useOsBackend = false;
    CHECK(engine.initialize(config));

    const std::int16_t pcm[] = {1000, -1000, 2000, -2000};
    auto buffer = SoundBuffer::create(pcm, 4, 48000, 1);
    CHECK(static_cast<bool>(buffer));
    CHECK(engine.trySetAmbient2D(buffer, 0.5f));

    std::array<float, 128> output{};
    engine.renderFramesFloat(output.data(), output.size() / 2);
    CHECK(engine.getStats().activeAmbient2D == 1);

    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float infinity = std::numeric_limits<float>::infinity();
    const auto validView = buffer->view();
    SoundBufferView invalid{};
    CHECK(!engine.trySetAmbient2D(invalid, 1.0f));
    CHECK(!engine.trySetAmbient2D(SoundBufferPtr{}, 1.0f));
    CHECK(!engine.trySetAmbient2D(validView, nan));
    CHECK(!engine.trySetAmbient2D(validView, infinity));
    CHECK(!engine.trySetAmbient3D(buffer,
        {std::numeric_limits<float>::quiet_NaN(), 0.0f, 0.0f}, 1.0f));

    engine.renderFramesFloat(output.data(), output.size() / 2);
    CHECK(engine.getStats().activeAmbient2D == 1);

    CHECK(engine.tryClearAmbient2D());
    CHECK(engine.tryStopAll(true));
    engine.renderFramesFloat(output.data(), output.size() / 2);
    CHECK(engine.getStats().activeAmbient2D == 0);

    /* trySet(nullptr) rejects and preserves, while the legacy void API clears. */
    CHECK(engine.trySetAmbient2D(buffer, 0.5f));
    engine.renderFramesFloat(output.data(), output.size() / 2);
    CHECK(engine.getStats().activeAmbient2D == 1);
    CHECK(!engine.trySetAmbient2D(SoundBufferPtr{}, 1.0f));
    engine.renderFramesFloat(output.data(), output.size() / 2);
    CHECK(engine.getStats().activeAmbient2D == 1);

    CHECK(engine.trySetAmbient3D(buffer, {10.0f, 0.0f, 0.0f}, 0.5f));
    engine.renderFramesFloat(output.data(), output.size() / 2);
    CHECK(engine.getStats().activeAmbient3D == 1);
    CHECK(!engine.trySetAmbient3D(SoundBufferPtr{}, {10.0f, 0.0f, 0.0f}, 1.0f));
    CHECK(!engine.trySetAmbient3D(validView, {10.0f, 0.0f, 0.0f}, nan));
    CHECK(!engine.trySetAmbient3D(validView, {10.0f, 0.0f, 0.0f}, infinity));
    engine.renderFramesFloat(output.data(), output.size() / 2);
    CHECK(engine.getStats().activeAmbient3D == 1);

    engine.setAmbient2D(SoundBufferPtr{}, 1.0f);
    engine.setAmbient3D(SoundBufferPtr{}, {10.0f, 0.0f, 0.0f}, 1.0f);
    std::vector<float> fadeOut(75000u * 2u);
    engine.renderFramesFloat(fadeOut.data(), fadeOut.size() / 2);
    CHECK(engine.getStats().activeAmbient2D == 0);
    CHECK(engine.getStats().activeAmbient3D == 0);
    engine.shutdown();
}

void testEmergencyCommandAcceptance() {
    Engine engine;
    AudioConfig config;
    config.useOsBackend = false;
    CHECK(engine.initialize(config));

    for (std::size_t i = 0; i < kCommands; ++i) {
        CHECK(engine.trySetSpatialMode((i & 1u) ? SpatialMode::LegacySymmetric : SpatialMode::TrueForwardBack));
    }
    CHECK(!engine.trySetSpatialMode(SpatialMode::LegacySymmetric));
    CHECK(engine.tryStopAll(true));
    CHECK(engine.tryClearAmbient2D());

    std::array<float, 128> output{};
    engine.renderFramesFloat(output.data(), output.size() / 2);
    CHECK(engine.getStats().activeVoices == 0);
    engine.shutdown();
}


void testOwnerInvariantCounterSaturates() {
    EngineTestAccess::Impl impl;
    impl.ownerInvariantFailures.store(std::numeric_limits<std::uint32_t>::max() - 1u,
                                      std::memory_order_relaxed);
    const OwnerToken invalid{60000u, 1u};
    CHECK(impl.ownerData(invalid) == nullptr);
    CHECK(impl.ownerInvariantFailures.load(std::memory_order_relaxed) ==
          std::numeric_limits<std::uint32_t>::max());
    CHECK(impl.ownerData(invalid) == nullptr);
    CHECK(impl.ownerInvariantFailures.load(std::memory_order_relaxed) ==
          std::numeric_limits<std::uint32_t>::max());
}


void testOwnerPoolFullAndRetiredScan() {
    EngineTestAccess::Impl impl;
    const std::int16_t pcm[] = {100, -100, 200, -200};
    auto buffer = SoundBuffer::create(pcm, 4, 22050, 1);
    CHECK(static_cast<bool>(buffer));

    std::vector<OwnerToken> tokens;
    tokens.reserve(kOwners);
    {
        std::lock_guard<std::mutex> lock(impl.commandMutex);
        for (std::size_t i = 0; i < kOwners; ++i) {
            auto copy = buffer;
            const auto token = impl.allocateOwner(copy);
            CHECK(static_cast<bool>(token));
            CHECK(!copy);
            tokens.push_back(token);
        }
        auto extra = buffer;
        const auto rejected = impl.allocateOwner(extra);
        CHECK(!rejected);
        CHECK(extra == buffer);
        CHECK(impl.ownerFreeCount == 0);
    }

    for (auto& token : tokens) impl.retire(token);
    CHECK(impl.pendingReclaims.load(std::memory_order_relaxed) ==
          static_cast<std::uint32_t>(kOwners));
    CHECK(impl.collect() == kOwners);
    CHECK(impl.pendingReclaims.load(std::memory_order_relaxed) == 0);
    CHECK(impl.ownerFreeCount == kOwners);

    /* Exercise the collector's defensive scan path without fabricating ring entries. */
    auto scanOwner = buffer;
    OwnerToken scanToken{};
    {
        std::lock_guard<std::mutex> lock(impl.commandMutex);
        scanToken = impl.allocateOwner(scanOwner);
    }
    CHECK(static_cast<bool>(scanToken));
    auto& slot = impl.ownerSlots[scanToken.slot];
    slot.state.store(makeSlotWord(scanToken.generation,
                                  static_cast<std::uint32_t>(OwnerSlotStatus::RetiredScan)),
                     std::memory_order_release);
    impl.pendingReclaims.store(1u, std::memory_order_relaxed);
    impl.scanPending.store(1u, std::memory_order_release);

    CHECK(impl.collect() == 1);
    CHECK(impl.pendingReclaims.load(std::memory_order_relaxed) == 0);
    CHECK(impl.scanPending.load(std::memory_order_acquire) == 0u);
    CHECK(impl.ownerData(scanToken) == nullptr);
}

void testSlotGenerationExhaustion() {
    EngineTestAccess::Impl impl;

    HandleToken handle{};
    {
        std::lock_guard<std::mutex> lock(impl.commandMutex);
        impl.handles[0].store(
            makeSlotWord(kMaxSlotGeneration, static_cast<std::uint32_t>(HandleSlotStatus::Free)),
            std::memory_order_relaxed);
        impl.nextHandleHint = 0;
        handle = impl.allocateHandle();
    }
    CHECK(static_cast<bool>(handle));
    CHECK(handle.slot != 0);
    CHECK(slotStatus(impl.handles[0].load(std::memory_order_relaxed)) ==
          static_cast<std::uint32_t>(HandleSlotStatus::Exhausted));
    impl.releaseHandle(handle);

    const std::int16_t pcm[] = {1, 2, 3, 4};
    auto buffer = SoundBuffer::create(pcm, 4, 22050, 1);
    CHECK(static_cast<bool>(buffer));
    auto owner = buffer;
    impl.ownerFreeCount = 1;
    impl.ownerFreeStack[0] = 0;
    impl.ownerSlots[0].state.store(
        makeSlotWord(kMaxSlotGeneration, static_cast<std::uint32_t>(OwnerSlotStatus::Free)),
        std::memory_order_relaxed);
    const auto exhausted = impl.allocateOwner(owner);
    CHECK(!exhausted);
    CHECK(owner == buffer);
    CHECK(slotStatus(impl.ownerSlots[0].state.load(std::memory_order_relaxed)) ==
          static_cast<std::uint32_t>(OwnerSlotStatus::Exhausted));
}


void testAudioConfigTargetDefaultsAndLimits() {
    const AudioConfig defaults{};
    CHECK(defaults.useOsBackend == kDefaultUseOsBackend);
#if defined(_WIN32) && !defined(AUDIO_EXTERNAL_BACKEND)
    CHECK(kDefaultUseOsBackend);
#else
    CHECK(!kDefaultUseOsBackend);
#endif
    CHECK(defaults.outputSampleRate == kDefaultOutputSampleRate);
    CHECK(defaults.maxVoices == kMaxVoices);

    Engine engine;
    AudioConfig config{};
    config.useOsBackend = false;

    config.outputSampleRate = kMinOutputSampleRate - 1u;
    CHECK(!engine.initialize(config));
    config.outputSampleRate = kMaxOutputSampleRate + 1u;
    CHECK(!engine.initialize(config));

    config.outputSampleRate = kDefaultOutputSampleRate;
    config.maxVoices = kMinConfiguredVoices - 1u;
    CHECK(!engine.initialize(config));
    config.maxVoices = kMaxConfiguredVoices + 1u;
    CHECK(!engine.initialize(config));

    config.maxVoices = kMaxVoices;
    config.masterVolume = std::numeric_limits<float>::quiet_NaN();
    CHECK(!engine.initialize(config));
    config.masterVolume = 1.0f;
    config.resampleQuality = static_cast<ResampleQuality>(255);
    CHECK(!engine.initialize(config));
    config.resampleQuality = ResampleQuality::CubicHermite;
    config.spatialMode = static_cast<SpatialMode>(255);
    CHECK(!engine.initialize(config));

    config.spatialMode = SpatialMode::LegacySymmetric;

    /* Each geometry parameter must reject non-finite or out-of-domain values. */
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float infinity = std::numeric_limits<float>::infinity();
    config.minRadius = nan;
    CHECK(!engine.initialize(config));
    config.minRadius = -1.0f;
    CHECK(!engine.initialize(config));
    config.minRadius = kMinRadius;

    config.fadeStartDistance = nan;
    CHECK(!engine.initialize(config));
    config.fadeStartDistance = -1.0f;
    CHECK(!engine.initialize(config));
    config.fadeStartDistance = kFadeStartDistance;

    config.fadeRange = 0.0f;
    CHECK(!engine.initialize(config));
    config.fadeRange = nan;
    CHECK(!engine.initialize(config));
    config.fadeRange = kFadeRange;

    config.attenuationRef = 0.0f;
    CHECK(!engine.initialize(config));
    config.attenuationRef = -1.0f;
    CHECK(!engine.initialize(config));
    config.attenuationRef = infinity;
    CHECK(!engine.initialize(config));
    config.attenuationRef = kAttenuationRef;

    config.masterVolume = infinity;
    CHECK(!engine.initialize(config));
    config.masterVolume = kMaxAudioGain + 1.0f;
    CHECK(engine.initialize(config));
    CHECK(engine.getMasterVolume() == kMaxAudioGain);
    engine.shutdown();
    config.masterVolume = -1.0f;
    CHECK(engine.initialize(config));
    CHECK(engine.getMasterVolume() == 0.0f);
    engine.shutdown();

#if !defined(_WIN32) || defined(AUDIO_EXTERNAL_BACKEND)
    config.useOsBackend = true;
    CHECK(!engine.initialize(config));
    config.useOsBackend = false;
#endif

    config.outputSampleRate = kMinOutputSampleRate;
    config.maxVoices = kMinConfiguredVoices;
    CHECK(engine.initialize(config));
    engine.shutdown();

    config.outputSampleRate = kMaxOutputSampleRate;
    config.maxVoices = kMaxConfiguredVoices;
    CHECK(engine.initialize(config));
    engine.shutdown();
}


void testEngineImplFootprintMetric() {
    const auto bytes = sizeof(EngineTestAccess::Impl);
    std::printf("sizeof(Engine::Impl) = %zu bytes\n", bytes);
    CHECK(bytes > 0);
}


void testHandleStopReleaseRace() {
    EngineTestAccess::Impl impl;
    HandleToken token{};
    {
        std::lock_guard<std::mutex> lock(impl.commandMutex);
        token = impl.allocateHandle();
    }
    CHECK(static_cast<bool>(token));

    std::atomic<bool> start{false};
    std::atomic<std::uint32_t> accepted{0};
    std::atomic<std::uint32_t> rejected{0};
    std::thread stopper([&] {
        while (!start.load(std::memory_order_acquire)) std::this_thread::yield();
        for (std::uint32_t i = 0; i < 50000; ++i) {
            if (impl.requestStop(token, (i & 1u) != 0)) {
                accepted.fetch_add(1, std::memory_order_relaxed);
            } else {
                rejected.fetch_add(1, std::memory_order_relaxed);
            }
        }
    });
    std::thread releaser([&] {
        start.store(true, std::memory_order_release);
        for (std::uint32_t i = 0; i < 50000; ++i) {
            impl.releaseHandle(token);
        }
    });

    stopper.join();
    releaser.join();
    CHECK(impl.handleStatus(token) == static_cast<std::uint32_t>(HandleSlotStatus::Free));
    CHECK(!impl.requestStop(token, true));
    CHECK(accepted.load(std::memory_order_relaxed) +
          rejected.load(std::memory_order_relaxed) == 50000u);
}

void testOwnerPoolConcurrentSpscRetireCollect() {
    EngineTestAccess::Impl impl;
    const std::int16_t pcm[] = {100, -100, 200, -200};
    auto buffer = SoundBuffer::create(pcm, 4, 22050, 1);
    CHECK(static_cast<bool>(buffer));

    std::vector<OwnerToken> tokens;
    tokens.reserve(kOwners);
    {
        std::lock_guard<std::mutex> lock(impl.commandMutex);
        for (std::size_t i = 0; i < kOwners; ++i) {
            auto owner = buffer;
            const auto token = impl.allocateOwner(owner);
            CHECK(static_cast<bool>(token));
            CHECK(!owner);
            tokens.push_back(token);
        }
    }

    std::atomic<bool> producerDone{false};
    std::atomic<std::uint32_t> retiredCount{0};
    std::thread producer([&] {
        for (auto& token : tokens) {
            impl.retire(token);
            retiredCount.fetch_add(1, std::memory_order_relaxed);
        }
        producerDone.store(true, std::memory_order_release);
    });
    std::thread collector([&] {
        while (!producerDone.load(std::memory_order_acquire) ||
               impl.pendingReclaims.load(std::memory_order_relaxed) != 0) {
            if (impl.collect() == 0) std::this_thread::yield();
        }
    });

    producer.join();
    collector.join();
    CHECK(retiredCount.load(std::memory_order_relaxed) == kOwners);
    CHECK(impl.pendingReclaims.load(std::memory_order_relaxed) == 0);
    CHECK(impl.collect() == 0);
    CHECK(impl.ownerFreeCount == kOwners);
}

void testManualRenderLeaseRejectsOverlappingConsumers() {
    std::atomic_flag flag = ATOMIC_FLAG_INIT;
    {
        ManualRenderLease first(flag);
        CHECK(first.acquired());
        {
            ManualRenderLease second(flag);
            CHECK(!second.acquired());
        }
        ManualRenderLease third(flag);
        CHECK(!third.acquired());
    }
    ManualRenderLease afterRelease(flag);
    CHECK(afterRelease.acquired());
}

void testEngineLifecycleAndPlayback() {
    Engine eng;
    AudioConfig cfg;
    cfg.useOsBackend = false;
    cfg.outputSampleRate = 48000;
    cfg.maxVoices = 4;
    CHECK(eng.initialize(cfg));
    CHECK(eng.isInitialized());

    std::vector<std::int16_t> tone(4800, 12000);
    auto buf = SoundBuffer::create(tone.data(), tone.size(), 48000, 1);
    CHECK(buf && buf->valid());

    VoiceHandle h = eng.play2D(buf, 1.0f, 1.0f, false);
    CHECK(static_cast<bool>(h));

    Engine otherEngine;
    CHECK(otherEngine.initialize(cfg));
    CHECK(!otherEngine.tryStopVoice(h, true));
    CHECK(!otherEngine.updateVoice(h, {1.0f, 2.0f, 3.0f}, 0.5f, 1.0f));
    otherEngine.shutdown();

    std::vector<float> out(512 * 2, 0.0f);
    eng.renderFramesFloat(out.data(), 512);
    float peak = 0.0f;
    for (float s : out) peak = std::max(peak, std::fabs(s));
    CHECK(peak > 0.05f);
    const auto regularOnly = eng.getStats();
    CHECK(regularOnly.activeVoices > 0);
    CHECK(regularOnly.activeAmbientVoices == 0);
    CHECK(regularOnly.activeTotalVoices == regularOnly.activeVoices);

    CHECK(eng.updateVoice(h, {100.0f, 0.0f, 0.0f}, 0.5f, 1.2f));
    CHECK(eng.tryStopVoice(h, true));
    eng.renderFramesFloat(out.data(), 256);
    CHECK(eng.getStats().activeVoices == 0);

    for (int i = 0; i < 6; ++i) {
        CHECK(static_cast<bool>(eng.play2D(buf, 0.5f, 1.0f, true)));
    }
    eng.renderFramesFloat(out.data(), 256);
    CHECK(eng.getStats().stolenVoices >= 2);

    eng.setEnvironmentLowPass(650.0f);
    eng.setAmbient2D(buf, 0.8f);
    eng.setAmbient3D(buf, {500.0f, 0.0f, 500.0f}, 0.8f);
    eng.renderFramesFloat(out.data(), 512);
    eng.clearAmbient2D();
    eng.clearAmbient3D();

    eng.stopAll(true);
    eng.renderFramesFloat(out.data(), 128);
    CHECK(eng.getStats().activeVoices == 0);
    CHECK(eng.collectGarbage() > 0);
    CHECK(eng.getStats().droppedCommands == 0);

    eng.shutdown();
    CHECK(!eng.isInitialized());
    CHECK(!eng.tryStopVoice(h, true));
    CHECK(eng.initialize(cfg));
    CHECK(!eng.tryStopVoice(h, true));
    CHECK(!eng.updateVoice(h, {0.0f, 0.0f, 0.0f}, 1.0f, 1.0f));
    eng.shutdown();
}

void testLegacyApi() {
    CHECK(InitDirectSound(nullptr) == 1);
    std::vector<short> pcm(1024, 8000);
    std::vector<short> ambA(512, 4000);
    std::vector<short> ambB(512, 5000);
    CHECK(AddVoice(int(pcm.size() * sizeof(short)), pcm.data()) == 1);
    SetAmbient(int(pcm.size() * sizeof(short)), pcm.data(), 200);
    SetAmbient3d(int(ambA.size() * sizeof(short)), ambA.data(), 400.0f, 0.0f, 400.0f, 180);
    SetAmbient3d(int(ambB.size() * sizeof(short)), ambB.data(), -400.0f, 0.0f, 400.0f, 180);
    std::vector<short> out(256 * 2, 0);
    Audio_RenderFrames(out.data(), 256);
    int maxAbs = 0;
    for (short s : out) maxAbs = std::max(maxAbs, std::abs(int(s)));
    CHECK(maxAbs > 100);
    AudioStop();
    ShutdownAudioSystem();
}

} // namespace

int main() {
    std::printf("Running full audio engine tests...\n");
    testBounded();
    testFinite();
    testConversions();
    testSoundBufferValidation();
    testSincTable();
    testResampling();
    testSpatialGains();
    testStereoBuffers();
    testListenerPitchAndSpatialParams();
    testAirAbsorptionAndEnvironmentLowPass();
    testSoftLimit();
    testRecoveryFlushWithoutQueuedCommands();
    testAmbientNullOwnerClearsSafely();
    testOwnerGenerationReuse();
    testHandleGenerationReuse();
    testRealtimeCounterPrimitives();
    testDroppedCommandCounterSaturates();
    testBackendErrorSnapshot();
    testOwnerInvariantCounterSaturates();
    testOwnerPoolFullAndRetiredScan();
    testSlotGenerationExhaustion();
    testHandleStopReleaseRace();
    testOwnerPoolConcurrentSpscRetireCollect();
    testFrameCounterConcurrentSnapshots();
    testBackendErrorConcurrentWritersAndReader();
    testManualRenderLeaseRejectsOverlappingConsumers();
    testAmbientStatsSeparateFromRegularVoices();
    testEngineImplFootprintMetric();
    testTryApiAcceptanceAndValidation();
    testPlayViewRejectsInvalidRequestBeforeAcceptance();
    testInvalidAmbientDoesNotClearExistingVoice();
    testEmergencyCommandAcceptance();
    testAudioConfigTargetDefaultsAndLimits();
    testEngineLifecycleAndPlayback();
    testLegacyApi();

    std::printf("Tests: %d, Failures: %d\n", g_tests, g_failures);
    return g_failures ? 1 : 0;
}