#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <limits>
#include <type_traits>
#include <vector>

namespace audio {
namespace detail { struct EngineTestAccess; }
constexpr std::uint32_t kDefaultSourceSampleRate = 22050;
constexpr std::uint32_t kDefaultOutputSampleRate = 48000;
constexpr std::uint32_t kMaxSourceSampleRate = 384000;
constexpr std::uint32_t kMinOutputSampleRate = 8000;
constexpr std::uint32_t kMaxOutputSampleRate = 192000;
constexpr std::size_t kOutputChannels = 2;
constexpr std::size_t kMaxVoices = 64;       /* Default voice count. */
constexpr std::size_t kMinConfiguredVoices = 1;
constexpr std::size_t kMaxConfiguredVoices = 256;
constexpr float kMaxAudioGain = 4.0f;
constexpr float kMinVoicePitch = 0.01f;
constexpr float kMaxVoicePitch = 16.0f;
constexpr float kLowPassBypassNyquistRatio = 0.45f;
#if defined(_WIN32) && !defined(AUDIO_EXTERNAL_BACKEND)
constexpr bool kDefaultUseOsBackend = true;
#else
constexpr bool kDefaultUseOsBackend = false;
#endif
constexpr std::size_t kMaxAmbientFadeOuts = 3;
constexpr float kMinRadius = 512.0f;
constexpr float kFadeStartDistance = 6000.0f;
constexpr float kFadeRange = 4000.0f;
constexpr float kAttenuationRef = 1224.0f;
constexpr float kLegacy3DGainScale = 200.0f / 256.0f;
constexpr float kLegacy2DGainScale = 180.0f / 256.0f;

enum class ResampleQuality : std::uint8_t { Linear, CubicHermite, Bandlimited };
enum class SpatialMode : std::uint8_t { LegacySymmetric, TrueForwardBack };
constexpr bool isValidResampleQuality(ResampleQuality value) noexcept {
    return value == ResampleQuality::Linear ||
           value == ResampleQuality::CubicHermite ||
           value == ResampleQuality::Bandlimited;
}
constexpr bool isValidSpatialMode(SpatialMode value) noexcept {
    return value == SpatialMode::LegacySymmetric ||
           value == SpatialMode::TrueForwardBack;
}
struct Vec3 { float x = 0, y = 0, z = 0; };
struct ListenerState {
    Vec3 position{};
    float yawRadians = 0;
    float pitchRadians = 0;
};
struct VoiceHandle {
    std::uint64_t engineCookie = 0;
    std::uint16_t slot = std::numeric_limits<std::uint16_t>::max();
    std::uint32_t generation = 0;
    explicit operator bool() const noexcept {
        return engineCookie != 0 &&
               slot != std::numeric_limits<std::uint16_t>::max() &&
               generation != 0;
    }
};

// View overloads copy PCM on the calling thread before returning.
// sampleCount is total int16_t elements (frames * channels).
class SoundBuffer;
using SoundBufferPtr = std::shared_ptr<const SoundBuffer>;

struct SoundBufferView {
    const std::int16_t* samples = nullptr;
    std::size_t sampleCount = 0;
    std::uint32_t sampleRate = kDefaultSourceSampleRate;
    std::uint8_t channels = 1;
    std::size_t frameCount() const noexcept { return valid() ? sampleCount / channels : 0; }
    bool valid() const noexcept {
        return samples && sampleCount && (channels == 1 || channels == 2) &&
               (sampleCount % channels == 0) && sampleRate && sampleRate <= kMaxSourceSampleRate &&
               sampleCount <= static_cast<std::size_t>(
                   std::numeric_limits<std::ptrdiff_t>::max() - 32) &&
               sampleCount <= std::vector<std::int16_t>().max_size();
    }
};

class SoundBuffer final {
public:
    ~SoundBuffer() = default;
    SoundBuffer(const SoundBuffer&) = delete;
    SoundBuffer& operator=(const SoundBuffer&) = delete;
    SoundBuffer(SoundBuffer&&) = delete;
    SoundBuffer& operator=(SoundBuffer&&) = delete;

    const std::int16_t* data() const noexcept { return samples_.data(); }
    std::size_t sampleCount() const noexcept { return samples_.size(); }
    std::uint32_t sampleRate() const noexcept { return sampleRate_; }
    std::uint8_t channels() const noexcept { return channels_; }
    const std::vector<std::int16_t>& samples() const noexcept { return samples_; }
    std::size_t frameCount() const noexcept { return valid() ? samples_.size() / channels_ : 0; }
    SoundBufferView view() const noexcept {
        return {samples_.data(), samples_.size(), sampleRate_, channels_};
    }
    bool valid() const noexcept {
        return !samples_.empty() && (channels_ == 1 || channels_ == 2) &&
               (samples_.size() % channels_ == 0) && sampleRate_ != 0 &&
               sampleRate_ <= kMaxSourceSampleRate &&
               samples_.size() <= static_cast<std::size_t>(
                   std::numeric_limits<std::ptrdiff_t>::max() - 32);
    }
    [[nodiscard]] static SoundBufferPtr create(const std::int16_t*, std::size_t sampleCount,
        std::uint32_t rate = kDefaultSourceSampleRate, std::uint8_t channels = 1);

private:
    SoundBuffer() = default;
    std::vector<std::int16_t> samples_;
    std::uint32_t sampleRate_ = kDefaultSourceSampleRate;
    std::uint8_t channels_ = 1;
};
struct AudioConfig {
    // Requested/offline range is [kMinOutputSampleRate, kMaxOutputSampleRate].
    // Native WASAPI may adopt the endpoint mix rate (up to 384000 Hz); getStats() reports the effective rate.
    std::uint32_t outputSampleRate = kDefaultOutputSampleRate;
    // Defaults to kMaxVoices; configurable range is [kMinConfiguredVoices, kMaxConfiguredVoices].
    std::size_t maxVoices = kMaxVoices;
    // Must be finite; values are clamped to [0, kMaxAudioGain] during initialization.
    float masterVolume = 1;
    bool softLimiter = true;
    ResampleQuality resampleQuality = ResampleQuality::CubicHermite;
    SpatialMode spatialMode = SpatialMode::LegacySymmetric;
    // Native backend defaults on only for a Windows build that has not selected the external/headless backend.
    // When true, the backend owns the render consumer; the manual render entrypoints below must not be used.
    bool useOsBackend = kDefaultUseOsBackend;
    bool airAbsorption = true;
    float minRadius = kMinRadius;
    float fadeStartDistance = kFadeStartDistance;
    float fadeRange = kFadeRange;
    float attenuationRef = kAttenuationRef;
};
struct EngineStats {
    // Relaxed telemetry snapshot; independently updated counters may reflect adjacent render blocks.
    // Activity counts are sampled after a render block and include slots still fading out.
    // activeVoices counts regular voices and their tails, but excludes ambient channels.
    // activeAmbientVoices is the combined ambient count; activeTotalVoices is their sum with activeVoices.
    std::size_t activeVoices = 0, stolenVoices = 0, pendingReclaims = 0;
    std::uint64_t renderedFrames = 0;
    std::uint32_t outputSampleRate = kDefaultOutputSampleRate, deviceRecoveries = 0;
    bool initialized = false, backendRunning = false;
    std::uint64_t droppedCommands = 0;
    std::size_t activeAmbient2D = 0, activeAmbient3D = 0;
    std::size_t activeAmbientVoices = 0, activeTotalVoices = 0;
};

enum class BackendStage : std::uint8_t {
    None, Configuration, Resource, Unavailable, Thread, ComInit, Enumerator, Device,
    Activate, MixFormat, UnsupportedFormat, Event, Initialize, SetEvent,
    BufferSize, RenderService, Prime, Start, Wait, Padding, GetBuffer, ReleaseBuffer
};
struct BackendError {
    BackendStage stage = BackendStage::None;
    std::int32_t nativeCode = 0;
    std::uint64_t occurrences = 0;
};

// Lifecycle operations must be externally serialized with all other calls.
// One render caller at a time. With an OS backend, do not call renderFrames*.
class Engine {
public:
    Engine();
    ~Engine();
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;
    Engine(Engine&&) = delete;
    Engine& operator=(Engine&&) = delete;
    [[nodiscard]] bool initialize(const AudioConfig& = {});
    void shutdown();
    bool isInitialized() const noexcept;
    void stopAll(bool immediate = false);
    // true means the request was accepted by the command queue or its emergency path.
    [[nodiscard]] bool tryStopAll(bool immediate = false);
    void setMasterVolume(float);
    float getMasterVolume() const noexcept;
    void setResampleQuality(ResampleQuality);
    [[nodiscard]] bool trySetResampleQuality(ResampleQuality);
    void setSpatialMode(SpatialMode);
    [[nodiscard]] bool trySetSpatialMode(SpatialMode);
    void setAirAbsorption(bool enabled);
    [[nodiscard]] bool trySetAirAbsorption(bool enabled);
    // Pass <= 0 or >= 0.45 * the current output sample rate to bypass; e.g. 650.0f for underwater muffling.
    void setEnvironmentLowPass(float cutoffHz);
    // Call regularly on a game/control thread. Owners are released here.
    [[nodiscard]] std::size_t collectGarbage();
    // Listener and voice updates retain only the latest value per render block.
    void setListener(float x, float y, float z, float yawRadians);
    void setListener(float x, float y, float z, float yawRadians, float pitchRadians);
    [[nodiscard]] bool trySetListener(float x, float y, float z, float yawRadians);
    [[nodiscard]] bool trySetListener(float x, float y, float z, float yawRadians, float pitchRadians);
    [[nodiscard]] VoiceHandle play2D(const SoundBufferView&, float volume = 1, float pitch = 1, bool loop = false);
    [[nodiscard]] VoiceHandle play3D(const SoundBufferView&, const Vec3&, float volume = 1, float pitch = 1, bool loop = false);
    [[nodiscard]] VoiceHandle play2D(const SoundBufferPtr&, float volume = 1, float pitch = 1, bool loop = false);
    [[nodiscard]] VoiceHandle play3D(const SoundBufferPtr&, const Vec3&, float volume = 1, float pitch = 1, bool loop = false);
    void stopVoice(VoiceHandle, bool immediate = false);
    // true means this generation matched and the requested stop state was recorded (or already stronger).
    [[nodiscard]] bool tryStopVoice(VoiceHandle, bool immediate = false) noexcept;
    // Returns false if the handle is no longer live or the values are invalid.
    [[nodiscard]] bool updateVoice(VoiceHandle, const Vec3&, float volume, float pitch = 1);
    // Optional cache for legacy PCM. Unregister before reusing the source address.
    [[nodiscard]] bool registerLegacySound(const SoundBufferView&);
    void unregisterLegacySound(const SoundBufferView&);
    void clearLegacySounds();
    BackendError getBackendError() const noexcept;
    // Note: View overloads match active ambient identity using the source pointer
    // (plus size/rate/channels). Avoid reusing a temporary buffer address for
    // distinct sounds; prefer SoundBufferPtr when buffers are dynamically replaced.
    // trySet* returns true when the asynchronous command is accepted, not when it is rendered.
    // Invalid/null inputs to trySet* return false and leave the current ambient voice unchanged.
    // The legacy void SoundBufferPtr setters retain their historical null-as-clear behavior.
    void setAmbient2D(const SoundBufferView&, float targetVolume = 1);
    void setAmbient2D(const SoundBufferPtr&, float targetVolume = 1);
    [[nodiscard]] bool trySetAmbient2D(const SoundBufferView&, float targetVolume = 1);
    [[nodiscard]] bool trySetAmbient2D(const SoundBufferPtr&, float targetVolume = 1);
    void clearAmbient2D();
    [[nodiscard]] bool tryClearAmbient2D();
    void setAmbient3D(const SoundBufferView&, const Vec3&, float volume = 1);
    void setAmbient3D(const SoundBufferPtr&, const Vec3&, float volume = 1);
    [[nodiscard]] bool trySetAmbient3D(const SoundBufferView&, const Vec3&, float volume = 1);
    [[nodiscard]] bool trySetAmbient3D(const SoundBufferPtr&, const Vec3&, float volume = 1);
    void clearAmbient3D();
    [[nodiscard]] bool tryClearAmbient3D();
    /*
    Offline/manual rendering contract:
    - Use only when initialized with AudioConfig::useOsBackend == false.
    - Exactly one thread may call these render entrypoints at a time.
    - A non-blocking guard rejects overlapping manual calls.
    - Calls are rejected while the native backend owns the render consumer.
    - Rejected calls leave the supplied output buffer unchanged.
    The command drain and owner-retirement pipeline use a single render consumer.
    */
    void renderFramesFloat(float* interleavedStereo, std::size_t frames);
    void renderFramesInt16(std::int16_t* interleavedStereo, std::size_t frames);
    EngineStats getStats() const noexcept;
    static Engine& instance();
private:
    struct Impl;
    friend struct detail::EngineTestAccess;
    std::unique_ptr<Impl> impl_;
};
void computeSpatialGains(const ListenerState&, const Vec3&, float, bool,
                         float& left, float& right, SpatialMode = SpatialMode::LegacySymmetric) noexcept;
float softLimitSample(float) noexcept;
} // namespace audio

#ifndef MAX_CHANNEL
#define MAX_CHANNEL 64
#endif
#ifndef MAX_RADIUS
#define MAX_RADIUS 6000
#endif
#ifndef MIN_RADIUS
#define MIN_RADIUS 512
#endif
#ifdef _WIN32
struct HWND__;
void InitAudioSystem(HWND__*);
int InitDirectSound(HWND__*);
#else
void InitAudioSystem(void* = nullptr);
int InitDirectSound(void* = nullptr);
#endif
void ShutdownAudioSystem();
void AudioStop();
void AudioSetCameraPos(float, float, float, float);
void AudioSetCameraPosition(float, float, float, float);
/*
Legacy PCM compatibility contract:
- lengthBytes is a positive even byte count; input is signed 16-bit mono PCM at
  kDefaultSourceSampleRate (22050 Hz).
- The legacy short* signatures require short to be the same type as std::int16_t on the target ABI (checked below); matching size alone is not sufficient for the pointer reinterpretations.
- AddVoice* copies PCM during the call; the source must remain readable until return.
- SetAmbient* caches an owned PCM copy using source address and byte count as identity.
  Do not mutate or reuse that address for different PCM until ShutdownAudioSystem()
  clears the legacy cache; prefer SoundBufferPtr in new code.
- Audio_RenderFrames writes signed 16-bit stereo interleaved output.
*/
static_assert(sizeof(short) == sizeof(std::int16_t) &&
              std::is_same<short, std::int16_t>::value,
              "Legacy audio PCM APIs require short to be the same 16-bit type as std::int16_t");
void SetAmbient(int lengthBytes, const short*, int volume);
void SetAmbient3d(int lengthBytes, const short*, float, float, float);
void SetAmbient3d(int lengthBytes, const short*, float, float, float, int volume);
int AddVoice(int lengthBytes, const short*);
int AddVoicev(int lengthBytes, const short*, int volume);
int AddVoice3d(int lengthBytes, const short*, float, float, float);
int AddVoice3dv(int lengthBytes, const short*, float, float, float, int volume);
void Audio_RenderFrames(short*, std::size_t frames);