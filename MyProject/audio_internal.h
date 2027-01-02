#pragma once

#include "audio.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <mutex>
#include <limits>
#include <unordered_map>
#include <vector>

namespace audio {
namespace detail {
struct EngineTestAccess { using Impl = Engine::Impl; };
constexpr std::size_t kCommands = 1024, kOwners = 4096, kTails = 8;
constexpr std::size_t kRingSize = kOwners + 1;
constexpr std::size_t kAmbientSlots = kMaxAmbientFadeOuts + 1;
constexpr float kPi = 3.14159265358979323846f;
constexpr int kSincBands = 41, kSincPhases = 256, kSincTaps = 32;
constexpr std::size_t kSincSize = std::size_t(kSincBands) * (kSincPhases + 1) * kSincTaps;
/* Native WASAPI accepts the endpoint mix format independently of AudioConfig's requested/offline ceiling. */
constexpr std::uint32_t kMaxWasapiMixSampleRate = 384000;
static_assert(kMaxWasapiMixSampleRate >= kMaxOutputSampleRate, "WASAPI mix ceiling must cover requested output rates");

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


static_assert(sizeof(float) == sizeof(std::uint32_t) && std::numeric_limits<float>::is_iec559,
              "RT float settings require IEEE-754 binary32 storage");
static_assert(sizeof(std::size_t) <= sizeof(std::uint64_t),
              "FrameCounter requires size_t no wider than 64 bits");

inline std::uint32_t floatToBits(float value) noexcept {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}
inline float floatFromBits(std::uint32_t bits) noexcept {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}
inline void saturatingIncrement(std::atomic<std::uint32_t>& counter) noexcept {
    auto current = counter.load(std::memory_order_relaxed);
    while (current != std::numeric_limits<std::uint32_t>::max()) {
        if (counter.compare_exchange_weak(current, current + 1u,
                                          std::memory_order_relaxed,
                                          std::memory_order_relaxed)) return;
    }
}

class ManualRenderLease {
public:
    explicit ManualRenderLease(std::atomic_flag& flag) noexcept
        : flag_(flag), acquired_(!flag_.test_and_set(std::memory_order_acquire)) {}
    ~ManualRenderLease() {
        if (acquired_) flag_.clear(std::memory_order_release);
    }
    ManualRenderLease(const ManualRenderLease&) = delete;
    ManualRenderLease& operator=(const ManualRenderLease&) = delete;
    bool acquired() const noexcept { return acquired_; }
private:
    std::atomic_flag& flag_;
    bool acquired_;
};

// Single render-thread writer. All shared payload fields are atomic.
// The version protocol assumes fewer than 2^31 complete publications in one read attempt.
struct FrameCounter {
    std::uint64_t writerValue = 0;
    std::atomic<std::uint32_t> version{0}, low{0}, high{0};

    void publish() noexcept {
        const auto odd = version.load(std::memory_order_relaxed) + 1u;
        version.store(odd, std::memory_order_seq_cst);
        low.store(static_cast<std::uint32_t>(writerValue), std::memory_order_seq_cst);
        high.store(static_cast<std::uint32_t>(writerValue >> 32), std::memory_order_seq_cst);
        version.store(odd + 1u, std::memory_order_seq_cst);
    }
    void reset() noexcept {
        writerValue = 0;
        publish();
    }
    void add(std::uint64_t amount) noexcept {
        const auto maximum = std::numeric_limits<std::uint64_t>::max();
        writerValue = amount > maximum - writerValue ? maximum : writerValue + amount;
        publish();
    }
    std::uint64_t load() const noexcept {
        for (;;) {
            const auto before = version.load(std::memory_order_seq_cst);
            if ((before & 1u) != 0) continue;
            const auto lo = low.load(std::memory_order_seq_cst);
            const auto hi = high.load(std::memory_order_seq_cst);
            const auto after = version.load(std::memory_order_seq_cst);
            if (before == after && (after & 1u) == 0) {
                return (std::uint64_t(hi) << 32) | lo;
            }
        }
    }
};

// Diagnostics only: never call record/reset/snapshot from mix(), mixVoice(), or a callback.
struct BackendErrorState {
    mutable std::atomic_flag guard = ATOMIC_FLAG_INIT;
    BackendError value{};

    void lock() const noexcept {
        while (guard.test_and_set(std::memory_order_acquire)) {}
    }
    void unlock() const noexcept {
        guard.clear(std::memory_order_release);
    }
    void reset() noexcept {
        lock();
        value = BackendError{};
        unlock();
    }
    void record(BackendStage stage, std::int32_t nativeCode) noexcept {
        lock();
        value.stage = stage;
        value.nativeCode = nativeCode;
        if (value.occurrences != std::numeric_limits<std::uint64_t>::max()) {
            ++value.occurrences;
        }
        unlock();
    }
    BackendError snapshot() const noexcept {
        lock();
        const auto result = value;
        unlock();
        return result;
    }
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
std::unique_ptr<BackendHost> createOsBackend(EngineTestAccess::Impl& impl);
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
    std::atomic<std::uint32_t> initialized{0}, running{0}, flushOneShotsPending{0};
    std::atomic<std::uint32_t> masterBits{0x3f800000u}, envCutoffBits{0};
    std::atomic<std::uint32_t> rate{kDefaultOutputSampleRate}, recoveries{0};
    std::atomic<std::uint32_t> active{0}, activeAmbient2D{0}, activeAmbient3D{0};
    std::atomic<std::uint32_t> activeAmbientVoices{0}, activeTotalVoices{0}, stolen{0};
    detail::FrameCounter frames{};
    std::atomic<std::uint32_t> dropped{0};
    detail::BackendErrorState backendError{};
    std::atomic_flag manualRenderInProgress = ATOMIC_FLAG_INIT;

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
        backendError.record(stage, code);
    }
    void setOutputSampleRate(std::uint32_t hz) noexcept { rate.store(hz, std::memory_order_relaxed); }
    void setBackendRunning(bool r) noexcept { running.store(r ? 1u : 0u, std::memory_order_relaxed); }
    void incrementRecoveries() noexcept { detail::saturatingIncrement(recoveries); }
    void markRecoveryFlush() noexcept { flushOneShotsPending.store(1u, std::memory_order_release); }
    void abortInitialization() noexcept { initialized.store(0u, std::memory_order_release); }

    SoundBufferPtr resolve(const SoundBufferView& v);
    detail::OwnerToken allocateOwner(SoundBufferPtr& owner) noexcept;
    const SoundBuffer* ownerData(detail::OwnerToken token) const noexcept;
    bool reclaimOwner(detail::OwnerToken token, SoundBufferPtr& out) noexcept;
    detail::HandleToken allocateHandle() noexcept;
    std::uint32_t handleStatus(detail::HandleToken token) const noexcept;
    bool publishListener(const Vec3& pos, float yaw, float pitch);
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
    bool ambient(detail::Type type, const SoundBufferPtr& b, Vec3 pos, float volume, const void* identity);
};
} // namespace audio
