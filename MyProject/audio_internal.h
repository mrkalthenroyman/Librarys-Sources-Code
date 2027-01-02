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
#include <limits>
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
struct ListenerBasis {
    float cosYaw = 1.0f, sinYaw = 0.0f;
    float cosPitch = 1.0f, sinPitch = 0.0f;
};
void computeSpatialInternal(const ListenerState& l, const ListenerBasis& basis,
                            const Vec3& p, float volume, bool spatial,
                            float& left, float& right, float& outDistance, const AudioConfig& cfg) noexcept;

enum class Type { Play, StopAll, Listener, Quality, Spatial, AirAbsorption, Ambient2, Ambient3, Clear2, Clear3 };
enum class OwnerSlotStatus : std::uint32_t {
    Free = 0, Live = 1, RetiredQueued = 2, RetiredScan = 3, Exhausted = 4
};
enum class HandleSlotStatus : std::uint32_t {
    Free = 0, Live = 1, StopRequested = 2, ImmediateStop = 3, Exhausted = 4
};
constexpr std::uint32_t kSlotStateBits = 3;
constexpr std::uint32_t kSlotStateMask = (1u << kSlotStateBits) - 1u;
constexpr std::uint32_t kMaxSlotGeneration =
    std::numeric_limits<std::uint32_t>::max() >> kSlotStateBits;
constexpr std::uint32_t makeSlotWord(std::uint32_t generation, std::uint32_t status) noexcept {
    return (generation << kSlotStateBits) | status;
}
constexpr std::uint32_t slotGeneration(std::uint32_t word) noexcept {
    return word >> kSlotStateBits;
}
constexpr std::uint32_t slotStatus(std::uint32_t word) noexcept {
    return word & kSlotStateMask;
}
static_assert(std::atomic<std::uint32_t>::is_always_lock_free,
              "RP-01 requires lock-free 32-bit atomics on supported real-time ABIs");
static_assert(kOwners <= std::numeric_limits<std::uint16_t>::max(),
              "Owner and handle tokens must address every configured slot");
static_assert(kRingSize <= std::numeric_limits<std::uint32_t>::max(),
              "The owner retirement ring must fit its 32-bit indices");

struct OwnerToken {
    std::uint16_t slot = std::numeric_limits<std::uint16_t>::max();
    std::uint32_t generation = 0;
    explicit operator bool() const noexcept {
        return slot != std::numeric_limits<std::uint16_t>::max() && generation != 0;
    }
    friend bool operator==(OwnerToken a, OwnerToken b) noexcept {
        return a.slot == b.slot && a.generation == b.generation;
    }
    friend bool operator!=(OwnerToken a, OwnerToken b) noexcept { return !(a == b); }
};
struct HandleToken {
    std::uint16_t slot = std::numeric_limits<std::uint16_t>::max();
    std::uint32_t generation = 0;
    explicit operator bool() const noexcept {
        return slot != std::numeric_limits<std::uint16_t>::max() && generation != 0;
    }
    friend bool operator==(HandleToken a, HandleToken b) noexcept {
        return a.slot == b.slot && a.generation == b.generation;
    }
    friend bool operator!=(HandleToken a, HandleToken b) noexcept { return !(a == b); }
};
struct OwnerSlot {
    SoundBufferPtr owner;
    const SoundBuffer* data = nullptr;
    std::atomic<std::uint32_t> state{
        makeSlotWord(0, static_cast<std::uint32_t>(OwnerSlotStatus::Free))};
};

struct Command {
    Type type = Type::StopAll;
    OwnerToken owner{};
    HandleToken handle{};
    ListenerBasis listenerBasis{};
    Vec3 pos{};
    float volume = 1, pitch = 1, yaw = 0, viewPitch = 0;
    std::uintptr_t identity = 0;
    bool spatial = false, loop = false, immediate = false, flag = true;
    ResampleQuality quality = ResampleQuality::CubicHermite;
    SpatialMode mode = SpatialMode::LegacySymmetric;
};
struct Voice {
    OwnerToken owner{};
    HandleToken handle{};
    Vec3 pos{};
    double cursor = 0;
    std::uint64_t sequence = 0;
    std::uintptr_t identity = 0;
    float volume = 1, pitch = 1, envelope = 0, target = 1;
    float fadeSeconds = 0.005f;
    float left = 0, right = 0;
    float lpState = 0;
    bool spatial = false, loop = false, active = false, panInitialized = false;
};
struct VoiceUpdate {
    HandleToken handle{};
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
    const std::uint64_t engineCookie;
    std::size_t nextHandleHint = 0;
    detail::ListenerBasis pendingListenerBasis{};
    std::array<std::atomic<std::uint32_t>, detail::kOwners> handles{};
    std::array<detail::OwnerSlot, detail::kOwners> ownerSlots{};
    std::array<std::uint16_t, detail::kOwners> ownerFreeStack{};
    std::size_t ownerFreeCount = detail::kOwners;
    Impl();
    std::array<detail::OwnerToken, detail::kRingSize> retired{};
    std::atomic<std::uint32_t> readIndex{0}, writeIndex{0};
    std::atomic<std::uint32_t> pendingReclaims{0}, scanPending{0};
    mutable std::atomic<std::uint32_t> ownerInvariantFailures{0};
    std::mutex collectMutex;
    std::mutex assetMutex;
    std::unordered_map<detail::SoundKey, SoundBufferPtr, detail::SoundKeyHash> assets;
    std::atomic<bool> initialized{false}, running{false}, flushOneShotsPending{false};
    std::atomic<float> master{1}, envCutoffHz{0};
    std::atomic<std::uint32_t> rate{kDefaultOutputSampleRate}, recoveries{0};
    std::atomic<std::size_t> active{0}, stolen{0};
    std::atomic<std::uint64_t> frames{0}, dropped{0};
    std::atomic<std::uint64_t> errorInfo{0}, errorCount{0};

    AudioConfig config{};
    ListenerState listener{};
    detail::ListenerBasis listenerBasis{};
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
    detail::OwnerToken allocateOwner(SoundBufferPtr& owner) noexcept;
    const SoundBuffer* ownerData(detail::OwnerToken token) const noexcept;
    bool reclaimOwner(detail::OwnerToken token, SoundBufferPtr& out) noexcept;
    detail::HandleToken allocateHandle() noexcept;
    std::uint32_t handleStatus(detail::HandleToken token) const noexcept;
    void publishListener(const Vec3& pos, float yaw, float pitch);
    void releaseHandle(detail::HandleToken token) noexcept;
    bool requestStop(detail::HandleToken token, bool immediate) noexcept;
    bool requestStop(VoiceHandle handle, bool immediate) noexcept;
    bool publishUpdate(VoiceHandle handle, const Vec3& pos, float volume, float pitch);
    bool submit(detail::Command c, const SoundBufferPtr& owner = SoundBufferPtr{},
                VoiceHandle* assigned = nullptr);
    void retire(detail::OwnerToken& token) noexcept;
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
