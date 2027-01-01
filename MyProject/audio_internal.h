#pragma once

#include "audio.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace audio {
namespace detail {
constexpr std::size_t kCommands = 1024, kOwners = 4096, kTails = 8;
constexpr std::size_t kRingSize = kOwners + 1;
constexpr std::size_t kAmbientSlots = kMaxAmbientFadeOuts + 1;
constexpr float kPi = 3.14159265358979323846f;
constexpr int kSincBands = 41, kSincPhases = 256, kSincTaps = 32;
constexpr std::size_t kSincSize = std::size_t(kSincBands) * (kSincPhases + 1) * kSincTaps;

inline float bounded(float x, float lo, float hi) noexcept {
    return std::isfinite(x) ? std::clamp(x, lo, hi) : 0.0f;
}
inline bool finite(const Vec3& p) noexcept {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}
inline float toFloat(std::int16_t s) noexcept { return static_cast<float>(s) / 32768.0f; }
inline std::int16_t toInt16(float x) noexcept {
    x = bounded(x, -1.0f, 1.0f);
    return static_cast<std::int16_t>(std::clamp<long>(std::lround(x * 32768.0f), -32768L, 32767L));
}

void buildSincTable(std::vector<float>& table);
float sampleChannel(const SoundBuffer& b, double p, int ch, bool loop, ResampleQuality quality) noexcept;
float sampleSincChannel(const SoundBuffer& b, double p, int ch, bool loop, const float* band) noexcept;
void computeSpatialInternal(const ListenerState& l, const Vec3& p, float volume, bool spatial,
                            float& left, float& right, float& outDistance, const AudioConfig& cfg) noexcept;

enum class Type { Play, StopAll, Listener, Quality, Spatial, AirAbsorption, Ambient2, Ambient3, Clear2, Clear3 };
struct Command {
    Type type = Type::StopAll;
    SoundBufferPtr owner;
    Vec3 pos{};
    float volume = 1, pitch = 1, yaw = 0, viewPitch = 0;
    std::uint32_t id = 0;
    std::uintptr_t identity = 0;
    bool spatial = false, loop = false, immediate = false, flag = true;
    ResampleQuality quality = ResampleQuality::CubicHermite;
    SpatialMode mode = SpatialMode::LegacySymmetric;
};
struct Voice {
    SoundBufferPtr owner;
    Vec3 pos{};
    double cursor = 0;
    std::uint64_t sequence = 0;
    std::uint32_t id = 0;
    std::uintptr_t identity = 0;
    float volume = 1, pitch = 1, envelope = 0, target = 1;
    float fadeSeconds = 0.005f;
    float left = 0, right = 0;
    float lpState = 0;
    bool spatial = false, loop = false, active = false, panInitialized = false;
};
struct VoiceUpdate {
    std::uint32_t id = 0;
    Vec3 pos{};
    float volume = 1, pitch = 1;
};
struct UpdateBank {
    std::array<VoiceUpdate, kOwners> values{};
    std::array<std::uint16_t, kOwners> dirty{};
    std::size_t count = 0;
};
struct SoundKey {
    const std::int16_t* data;
    std::size_t count;
    std::uint32_t rate;
    std::uint8_t channels;
    bool operator==(const SoundKey& b) const noexcept {
        return data == b.data && count == b.count && rate == b.rate && channels == b.channels;
    }
};
struct SoundKeyHash {
    std::size_t operator()(const SoundKey& k) const noexcept {
        auto h = std::hash<const void*>{}(k.data);
        h ^= std::hash<std::size_t>{}(k.count) + (h << 6) + (h >> 2);
        h ^= std::hash<std::uint32_t>{}(k.rate) + (h << 6) + (h >> 2);
        return h ^ (std::hash<std::uint8_t>{}(k.channels) + (h << 6) + (h >> 2));
    }
};
inline SoundKey keyOf(const SoundBufferView& v) noexcept {
    return {v.samples, v.sampleCount, v.sampleRate, v.channels};
}

struct BackendHost {
    virtual ~BackendHost() = default;
    virtual bool start() = 0;
    virtual void stop() = 0;
};
std::unique_ptr<BackendHost> createOsBackend(Engine::Impl& impl);
} // namespace detail

struct Engine::Impl {
    std::mutex commandMutex;
    std::array<std::array<detail::Command, detail::kCommands>, 2> commands{};
    std::size_t writeBank = 0, commandCount = 0;
    std::array<detail::UpdateBank, 2> updates{};
    bool listenerPending = false;
    Vec3 pendingListenerPos{};
    float pendingListenerYaw = 0, pendingListenerPitch = 0;
    int emergencyStop = 0;
    unsigned emergencyClear = 0;
    std::array<std::atomic<std::uint64_t>, detail::kOwners> handles;
    Impl() {
        for (auto& h : handles) h.store(0, std::memory_order_relaxed);
    }
    std::array<SoundBufferPtr, detail::kRingSize> retired{};
    std::atomic<std::size_t> readIndex{0}, writeIndex{0}, outstanding{0};
    std::mutex collectMutex;
    std::mutex assetMutex;
    std::unordered_map<detail::SoundKey, SoundBufferPtr, detail::SoundKeyHash> assets;
    std::atomic<bool> initialized{false}, running{false}, flushOneShotsPending{false};
    std::atomic<float> master{1}, envCutoffHz{0};
    std::atomic<std::uint32_t> nextId{1}, rate{kDefaultOutputSampleRate}, recoveries{0};
    std::atomic<std::size_t> active{0}, stolen{0};
    std::atomic<std::uint64_t> frames{0}, dropped{0};
    std::atomic<std::uint64_t> errorInfo{0}, errorCount{0};

    AudioConfig config{};
    ListenerState listener{};
    std::vector<detail::Voice> voices;
    std::vector<float> sincTable;
    std::array<detail::Voice, detail::kAmbientSlots> ambient2{};
    std::array<detail::Voice, detail::kAmbientSlots> ambient3{};
    std::uint64_t sequence = 0;
    float envAlpha = 1.0f, envStateL = 0.0f, envStateR = 0.0f;
    std::unique_ptr<detail::BackendHost> osBackend;

    void recordError(BackendStage stage, std::int32_t code = 0) noexcept {
        const auto packed = (std::uint64_t(static_cast<std::uint32_t>(code)) << 8) |
                            static_cast<std::uint8_t>(stage);
        errorInfo.store(packed, std::memory_order_release);
        errorCount.fetch_add(1, std::memory_order_relaxed);
    }
    void setOutputSampleRate(std::uint32_t hz) noexcept { rate.store(hz, std::memory_order_relaxed); }
    void setBackendRunning(bool r) noexcept { running.store(r, std::memory_order_relaxed); }
    void incrementRecoveries() noexcept { recoveries.fetch_add(1, std::memory_order_relaxed); }
    void markRecoveryFlush() noexcept { flushOneShotsPending.store(true, std::memory_order_release); }
    void abortInitialization() noexcept { initialized.store(false, std::memory_order_release); }

    SoundBufferPtr resolve(const SoundBufferView& v);
    std::uint64_t handleState(std::uint32_t id) const noexcept;
    bool publishUpdate(std::uint32_t id, const Vec3& pos, float volume, float pitch);
    void publishListener(const Vec3& pos, float yaw, float pitch);
    void releaseHandle(std::uint32_t id) noexcept;
    bool requestStop(std::uint32_t id, bool immediate) noexcept;
    bool submit(detail::Command c, std::uint32_t* assigned = nullptr);
    void retire(SoundBufferPtr& p) noexcept;
    void reset(detail::Voice& v) noexcept;
    std::size_t collect();
    void beginVoice(detail::Voice& v, detail::Command& c, bool loop, bool spatial) noexcept;
    template<std::size_t N>
    void setAmbient(std::array<detail::Voice, N>& slots, detail::Command& c, bool spatial) noexcept;
    void apply(detail::Command& c) noexcept;
    void drain() noexcept;
    void mixVoice(detail::Voice& v, float* out, std::size_t count, double hz) noexcept;
    void mix(float* out, std::size_t count) noexcept;
    VoiceHandle play(const SoundBufferPtr& b, Vec3 pos, float volume, float pitch, bool spatial, bool loop);
    void ambient(detail::Type type, const SoundBufferPtr& b, Vec3 pos, float volume, const void* identity);
};
} // namespace audio
