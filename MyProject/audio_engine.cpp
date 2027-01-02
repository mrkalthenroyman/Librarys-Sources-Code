#include "audio_internal.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <exception>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>

namespace audio {
using namespace detail;

SoundBufferPtr Engine::Impl::resolve(const SoundBufferView& v) {
    if (!v.valid()) return {};
    {
        std::lock_guard<std::mutex> lock(assetMutex);
        const auto it = assets.find(keyOf(v));
        if (it != assets.end()) return it->second;
    }
    return SoundBuffer::create(v.samples, v.sampleCount, v.sampleRate, v.channels);
}

namespace {
bool validPlayParameters(float volume, float pitch, bool loop) noexcept {
    return std::isfinite(volume) && std::isfinite(pitch) &&
           pitch >= kMinVoicePitch && pitch <= kMaxVoicePitch &&
           !(volume <= 0.0f && !loop);
}

std::atomic<std::uint64_t> gNextEngineCookie{1};

std::uint64_t allocateEngineCookie() noexcept {
    auto current = gNextEngineCookie.load(std::memory_order_relaxed);
    while (current != 0) {
        const auto next = current == std::numeric_limits<std::uint64_t>::max() ? 0 : current + 1;
        if (gNextEngineCookie.compare_exchange_weak(
                current, next, std::memory_order_relaxed, std::memory_order_relaxed)) {
            return current;
        }
    }
    return 0;
}
} // namespace

Engine::Impl::Impl() : engineCookie(allocateEngineCookie()) {
    for (std::size_t i = 0; i < kOwners; ++i) {
        ownerFreeStack[i] = static_cast<std::uint16_t>(i);
        handles[i].store(makeSlotWord(0, static_cast<std::uint32_t>(HandleSlotStatus::Free)),
                         std::memory_order_relaxed);
    }
}

detail::OwnerToken Engine::Impl::allocateOwner(SoundBufferPtr& owner) noexcept {
    if (!owner) return {};
    while (ownerFreeCount != 0) {
        const auto index = ownerFreeStack[--ownerFreeCount];
        auto& slot = ownerSlots[index];
        const auto word = slot.state.load(std::memory_order_relaxed);
        const auto generation = slotGeneration(word);
        if (slotStatus(word) != static_cast<std::uint32_t>(OwnerSlotStatus::Free)) {
            detail::saturatingIncrement(ownerInvariantFailures);
            continue;
        }
        if (slot.owner || slot.data || generation == kMaxSlotGeneration) {
            slot.state.store(makeSlotWord(generation, static_cast<std::uint32_t>(OwnerSlotStatus::Exhausted)),
                             std::memory_order_release);
            detail::saturatingIncrement(ownerInvariantFailures);
            continue;
        }

        const auto nextGeneration = generation + 1;
        slot.owner = std::move(owner);
        slot.data = slot.owner.get();
        slot.state.store(makeSlotWord(nextGeneration, static_cast<std::uint32_t>(OwnerSlotStatus::Live)),
                         std::memory_order_release);
        return {index, nextGeneration};
    }
    return {};
}

const SoundBuffer* Engine::Impl::ownerData(detail::OwnerToken token) const noexcept {
    if (!token) return nullptr;
    if (token.slot >= kOwners) {
        detail::saturatingIncrement(ownerInvariantFailures);
        return nullptr;
    }
    const auto& slot = ownerSlots[token.slot];
    const auto word = slot.state.load(std::memory_order_acquire);
    if (slotGeneration(word) != token.generation ||
        slotStatus(word) != static_cast<std::uint32_t>(OwnerSlotStatus::Live) || !slot.data) {
        detail::saturatingIncrement(ownerInvariantFailures);
        return nullptr;
    }
    return slot.data;
}

bool Engine::Impl::reclaimOwner(detail::OwnerToken token, SoundBufferPtr& out) noexcept {
    if (!token || token.slot >= kOwners) {
        detail::saturatingIncrement(ownerInvariantFailures);
        return false;
    }
    auto& slot = ownerSlots[token.slot];
    const auto word = slot.state.load(std::memory_order_acquire);
    const auto status = slotStatus(word);
    if (slotGeneration(word) != token.generation ||
        (status != static_cast<std::uint32_t>(OwnerSlotStatus::RetiredQueued) &&
         status != static_cast<std::uint32_t>(OwnerSlotStatus::RetiredScan)) || out) {
        detail::saturatingIncrement(ownerInvariantFailures);
        return false;
    }
    if (!slot.owner || slot.data != slot.owner.get()) {
        detail::saturatingIncrement(ownerInvariantFailures);
    }

    out = std::move(slot.owner);
    slot.data = nullptr;
    if (slotGeneration(word) == kMaxSlotGeneration || ownerFreeCount >= kOwners) {
        slot.state.store(makeSlotWord(token.generation, static_cast<std::uint32_t>(OwnerSlotStatus::Exhausted)),
                         std::memory_order_release);
        if (ownerFreeCount >= kOwners && slotGeneration(word) != kMaxSlotGeneration) {
            detail::saturatingIncrement(ownerInvariantFailures);
        }
    } else {
        slot.state.store(makeSlotWord(token.generation, static_cast<std::uint32_t>(OwnerSlotStatus::Free)),
                         std::memory_order_release);
        ownerFreeStack[ownerFreeCount++] = token.slot;
    }
    pendingReclaims.fetch_sub(1, std::memory_order_relaxed);
    return true;
}

detail::HandleToken Engine::Impl::allocateHandle() noexcept {
    for (std::size_t i = 0; i < kOwners; ++i) {
        const auto index = (nextHandleHint + i) % kOwners;
        auto& slot = handles[index];
        auto current = slot.load(std::memory_order_acquire);
        if (slotStatus(current) != static_cast<std::uint32_t>(HandleSlotStatus::Free)) continue;

        const auto generation = slotGeneration(current);
        if (generation == kMaxSlotGeneration) {
            const auto exhausted = makeSlotWord(generation, static_cast<std::uint32_t>(HandleSlotStatus::Exhausted));
            slot.compare_exchange_strong(current, exhausted,
                                         std::memory_order_acq_rel, std::memory_order_acquire);
            continue;
        }

        const auto nextGeneration = generation + 1;
        const auto desired = makeSlotWord(nextGeneration, static_cast<std::uint32_t>(HandleSlotStatus::Live));
        if (slot.compare_exchange_strong(current, desired,
                                         std::memory_order_acq_rel, std::memory_order_acquire)) {
            nextHandleHint = (index + 1) % kOwners;
            return {static_cast<std::uint16_t>(index), nextGeneration};
        }
    }
    return {};
}

std::uint32_t Engine::Impl::handleStatus(detail::HandleToken token) const noexcept {
    if (!token || token.slot >= kOwners) return static_cast<std::uint32_t>(HandleSlotStatus::Free);
    const auto word = handles[token.slot].load(std::memory_order_acquire);
    if (slotGeneration(word) != token.generation) return static_cast<std::uint32_t>(HandleSlotStatus::Free);
    return slotStatus(word);
}

bool Engine::Impl::publishListener(const Vec3& pos, float yaw, float pitch) {
    if (!finite(pos) || !std::isfinite(yaw) || !std::isfinite(pitch)) return false;
    std::lock_guard<std::mutex> lock(commandMutex);
    if (!initialized.load(std::memory_order_acquire)) return false;
    pendingListenerPos = pos;
    pendingListenerYaw = yaw;
    pendingListenerPitch = pitch;
    pendingListenerBasis.cosYaw = std::cos(yaw);
    pendingListenerBasis.sinYaw = std::sin(yaw);
    pendingListenerBasis.cosPitch = std::cos(pitch);
    pendingListenerBasis.sinPitch = std::sin(pitch);
    listenerPending = true;
    return true;
}

void Engine::Impl::releaseHandle(detail::HandleToken token) noexcept {
    if (!token || token.slot >= kOwners) return;
    auto& slot = handles[token.slot];
    auto state = slot.load(std::memory_order_acquire);
    while (slotGeneration(state) == token.generation) {
        const auto status = slotStatus(state);
        if (status == static_cast<std::uint32_t>(HandleSlotStatus::Free) ||
            status == static_cast<std::uint32_t>(HandleSlotStatus::Exhausted)) return;
        if (status > static_cast<std::uint32_t>(HandleSlotStatus::Exhausted)) return;
        const auto nextStatus = token.generation == kMaxSlotGeneration
            ? static_cast<std::uint32_t>(HandleSlotStatus::Exhausted)
            : static_cast<std::uint32_t>(HandleSlotStatus::Free);
        const auto desired = makeSlotWord(token.generation, nextStatus);
        if (slot.compare_exchange_weak(state, desired,
                                        std::memory_order_acq_rel, std::memory_order_acquire)) return;
    }
}

bool Engine::Impl::requestStop(detail::HandleToken token, bool immediate) noexcept {
    if (!token || token.slot >= kOwners) return false;
    auto& slot = handles[token.slot];
    auto state = slot.load(std::memory_order_acquire);
    for (;;) {
        if (slotGeneration(state) != token.generation) return false;
        const auto status = slotStatus(state);
        if (status == static_cast<std::uint32_t>(HandleSlotStatus::Free) ||
            status == static_cast<std::uint32_t>(HandleSlotStatus::Exhausted)) return false;
        if (status == static_cast<std::uint32_t>(HandleSlotStatus::ImmediateStop) ||
            (status == static_cast<std::uint32_t>(HandleSlotStatus::StopRequested) && !immediate)) return true;
        if (status != static_cast<std::uint32_t>(HandleSlotStatus::Live) &&
            status != static_cast<std::uint32_t>(HandleSlotStatus::StopRequested)) return false;

        const auto nextStatus = immediate
            ? static_cast<std::uint32_t>(HandleSlotStatus::ImmediateStop)
            : static_cast<std::uint32_t>(HandleSlotStatus::StopRequested);
        const auto desired = makeSlotWord(token.generation, nextStatus);
        if (slot.compare_exchange_weak(state, desired,
                                        std::memory_order_acq_rel, std::memory_order_acquire)) return true;
    }
}

bool Engine::Impl::requestStop(VoiceHandle handle, bool immediate) noexcept {
    if (!handle || handle.engineCookie != engineCookie) return false;
    return requestStop(detail::HandleToken{handle.slot, handle.generation}, immediate);
}

bool Engine::Impl::publishUpdate(VoiceHandle handle, const Vec3& pos, float volume, float pitch) {
    if (!handle || handle.engineCookie != engineCookie) return false;
    const detail::HandleToken token{handle.slot, handle.generation};
    std::lock_guard<std::mutex> lock(commandMutex);
    if (!initialized.load(std::memory_order_acquire) ||
        handleStatus(token) != static_cast<std::uint32_t>(HandleSlotStatus::Live)) return false;
    auto& bank = updates[writeBank];
    auto& value = bank.values[token.slot];
    if (!value.handle) bank.dirty[bank.count++] = token.slot;
    value = VoiceUpdate{token, pos, volume, pitch};
    return true;
}

bool Engine::Impl::submit(Command c, const SoundBufferPtr& owner, VoiceHandle* assigned) {
    if (assigned) *assigned = {};
    const bool needsOwner = c.type == Type::Play || c.type == Type::Ambient2 || c.type == Type::Ambient3;
    if (needsOwner && !owner) return false;

    SoundBufferPtr ownerCopy = owner;
    for (unsigned attempt = 0; attempt < 2; ++attempt) {
        std::unique_lock<std::mutex> lock(commandMutex);
        if (!initialized.load(std::memory_order_acquire)) return false;
        if (commandCount == kCommands) {
            if (c.type == Type::StopAll) {
                emergencyStop = std::max(emergencyStop, c.immediate ? 2 : 1);
                return true;
            }
            if (c.type == Type::Clear2 || c.type == Type::Clear3) {
                emergencyClear |= c.type == Type::Clear2 ? 1u : 2u;
                return true;
            }
            detail::saturatingIncrement(dropped);
            return false;
        }

        detail::HandleToken handle{};
        if (c.type == Type::Play) {
            handle = allocateHandle();
            if (!handle) {
                detail::saturatingIncrement(dropped);
                return false;
            }
        }

        detail::OwnerToken ownerToken{};
        if (ownerCopy) {
            ownerToken = allocateOwner(ownerCopy);
            if (!ownerToken) {
                releaseHandle(handle);
                lock.unlock();
                if (attempt == 0) {
                    collect();
                    continue;
                }
                detail::saturatingIncrement(dropped);
                return false;
            }
        }

        c.handle = handle;
        c.owner = ownerToken;
        commands[writeBank][commandCount++] = std::move(c);
        if (assigned && handle) {
            *assigned = VoiceHandle{engineCookie, handle.slot, handle.generation};
        }
        return true;
    }
    return false;
}

void Engine::Impl::retire(detail::OwnerToken& token) noexcept {
    if (!token) return;
    if (token.slot >= kOwners) {
        detail::saturatingIncrement(ownerInvariantFailures);
        token = {};
        return;
    }

    const auto retiring = token;
    token = {};
    const auto write = writeIndex.load(std::memory_order_relaxed);
    const auto read = readIndex.load(std::memory_order_acquire);
    const auto ringSize = static_cast<std::uint32_t>(kRingSize);
    const auto nextWrite = (write + 1u) % ringSize;
    const bool useScan = nextWrite == read;

    pendingReclaims.fetch_add(1, std::memory_order_relaxed);
    auto& slot = ownerSlots[retiring.slot];
    auto expected = makeSlotWord(retiring.generation, static_cast<std::uint32_t>(OwnerSlotStatus::Live));
    const auto desiredStatus = useScan
        ? static_cast<std::uint32_t>(OwnerSlotStatus::RetiredScan)
        : static_cast<std::uint32_t>(OwnerSlotStatus::RetiredQueued);
    const auto desired = makeSlotWord(retiring.generation, desiredStatus);
    if (!slot.state.compare_exchange_strong(expected, desired,
                                            std::memory_order_acq_rel, std::memory_order_acquire)) {
        pendingReclaims.fetch_sub(1, std::memory_order_relaxed);
        detail::saturatingIncrement(ownerInvariantFailures);
        return;
    }

    if (useScan) {
        scanPending.store(1, std::memory_order_release);
    } else {
        retired[write] = retiring;
        writeIndex.store(nextWrite, std::memory_order_release);
    }
}

void Engine::Impl::reset(Voice& v) noexcept {
    releaseHandle(v.handle);
    retire(v.owner);
    v = Voice{};
}

std::size_t Engine::Impl::collect() {
    std::size_t total = 0;
    std::lock_guard<std::mutex> collectorLock(collectMutex);
    while (total < kOwners) {
        std::array<SoundBufferPtr, 64> batch{};
        std::size_t count = 0;
        {
            std::lock_guard<std::mutex> lock(commandMutex);
            auto read = readIndex.load(std::memory_order_relaxed);
            const auto write = writeIndex.load(std::memory_order_acquire);
            const auto ringSize = static_cast<std::uint32_t>(kRingSize);
            while (read != write && count < batch.size()) {
                const auto token = retired[read];
                retired[read] = {};
                read = (read + 1u) % ringSize;
                if (reclaimOwner(token, batch[count])) ++count;
            }
            readIndex.store(read, std::memory_order_release);

            if (count < batch.size() && scanPending.exchange(0, std::memory_order_acq_rel) != 0) {
                for (std::size_t i = 0; i < kOwners; ++i) {
                    const auto word = ownerSlots[i].state.load(std::memory_order_acquire);
                    if (slotStatus(word) != static_cast<std::uint32_t>(OwnerSlotStatus::RetiredScan)) continue;
                    const detail::OwnerToken token{static_cast<std::uint16_t>(i), slotGeneration(word)};
                    if (reclaimOwner(token, batch[count])) ++count;
                    if (count == batch.size()) {
                        scanPending.store(1, std::memory_order_release);
                        break;
                    }
                }
            }
        }

        for (std::size_t i = 0; i < count; ++i) batch[i].reset();
        total += count;
        if (count == 0) break;
    }
    return total;
}

void Engine::Impl::beginVoice(Voice& v, Command& c, bool loop, bool spatial) noexcept {
    v.owner = c.owner;
    c.owner = {};
    v.handle = c.handle;
    c.handle = {};
    v.pos = c.pos; v.volume = c.volume; v.pitch = c.pitch;
    v.loop = loop; v.spatial = spatial; v.active = true;
    v.panInitialized = false;
    v.lpState = 0;
    v.identity = c.identity;
    v.sequence = ++sequence;
    v.target = 1;
}

template<std::size_t N>
void Engine::Impl::setAmbient(std::array<Voice, N>& slots, Command& c, bool spatial) noexcept {
    if (!c.owner) {
        for (auto& v : slots) if (v.active) v.target = 0;
        return;
    }
    const auto* incoming = ownerData(c.owner);
    if (!incoming) {
        retire(c.owner);
        return;
    }

    for (auto& v : slots) {
        const auto* existing = ownerData(v.owner);
        const bool sameOwner = existing && v.owner == c.owner;
        const bool sameIdentity = existing && v.identity && v.identity == c.identity &&
                                  existing->sampleCount() == incoming->sampleCount() &&
                                  existing->sampleRate() == incoming->sampleRate() &&
                                  existing->channels() == incoming->channels();
        if (v.active && (sameOwner || sameIdentity)) {
            v.pos = c.pos; v.volume = c.volume; v.target = 1;
            for (auto& other : slots) if (&other != &v && other.active) other.target = 0;
            retire(c.owner);
            return;
        }
    }

    std::size_t chosen = N;
    for (std::size_t i = 0; i < N; ++i) {
        if (!slots[i].active) { chosen = i; break; }
    }
    if (chosen == N) {
        chosen = 0;
        for (std::size_t i = 1; i < N; ++i) {
            if (slots[i].envelope < slots[chosen].envelope) chosen = i;
        }
    }
    for (auto& v : slots) if (v.active) v.target = 0;
    reset(slots[chosen]);
    beginVoice(slots[chosen], c, true, spatial);
    slots[chosen].fadeSeconds = 1.49f;
}

void Engine::Impl::apply(Command& c) noexcept {
    switch (c.type) {
    case Type::Play: {
        if (handleStatus(c.handle) != static_cast<std::uint32_t>(HandleSlotStatus::Live) ||
            !ownerData(c.owner)) {
            releaseHandle(c.handle);
            break;
        }
        const std::size_t n = config.maxVoices;
        std::size_t i = 0;
        while (i < n && voices[i].active) ++i;
        if (i == n) {
            i = 0;
            for (std::size_t j = 1; j < n; ++j) {
                const auto& a = voices[j]; const auto& b = voices[i];
                if ((a.target == 0 && b.target != 0) ||
                    (a.target == b.target && !a.loop && b.loop) ||
                    (a.target == b.target && a.loop == b.loop && a.sequence < b.sequence)) i = j;
            }
            std::size_t tail = n;
            while (tail < voices.size() && voices[tail].active) ++tail;
            if (tail == voices.size()) {
                tail = n;
                for (std::size_t j = n + 1; j < voices.size(); ++j)
                    if (voices[j].envelope < voices[tail].envelope) tail = j;
                reset(voices[tail]);
            }
            voices[tail] = std::move(voices[i]);
            voices[tail].target = 0;
            voices[i] = Voice{};
            detail::saturatingIncrement(stolen);
        }
        beginVoice(voices[i], c, c.loop, c.spatial);
        break;
    }
    case Type::StopAll:
        for (auto& v : voices) if (v.active) { if (c.immediate) reset(v); else v.target = 0; }
        for (auto& v : ambient2) if (v.active) { if (c.immediate) reset(v); else v.target = 0; }
        for (auto& v : ambient3) if (v.active) { if (c.immediate) reset(v); else v.target = 0; }
        break;
    case Type::Listener:
        if (finite(c.pos) && std::isfinite(c.yaw) && std::isfinite(c.viewPitch)) {
            listener.position = c.pos;
            listener.yawRadians = c.yaw;
            listener.pitchRadians = c.viewPitch;
            listenerBasis = c.listenerBasis;
        }
        break;
    case Type::Quality: config.resampleQuality = c.quality; break;
    case Type::Spatial: config.spatialMode = c.mode; break;
    case Type::AirAbsorption: config.airAbsorption = c.flag; break;
    case Type::Ambient2: setAmbient(ambient2, c, false); break;
    case Type::Ambient3: setAmbient(ambient3, c, true); break;
    case Type::Clear2: for (auto& v : ambient2) if (v.active) v.target = 0; break;
    case Type::Clear3: for (auto& v : ambient3) if (v.active) v.target = 0; break;
    }
}

void Engine::Impl::drain() noexcept {
    std::size_t bank, count;
    int stop;
    unsigned clear;
    bool hasListener;
    Vec3 listenerPos{};
    float listenerYaw = 0, listenerPitch = 0;
    ListenerBasis listenerBasis{};
    {
        std::unique_lock<std::mutex> lock(commandMutex, std::try_to_lock);
        if (!lock.owns_lock()) return;
        stop = emergencyStop; emergencyStop = 0;
        clear = emergencyClear; emergencyClear = 0;
        hasListener = listenerPending;
        if (hasListener) {
            listenerPos = pendingListenerPos;
            listenerYaw = pendingListenerYaw;
            listenerPitch = pendingListenerPitch;
            listenerBasis = pendingListenerBasis;
            listenerPending = false;
        }
        if (!commandCount && !stop && !clear && !hasListener && !updates[writeBank].count &&
            !flushOneShotsPending.load(std::memory_order_acquire)) return;
        bank = writeBank; count = commandCount;
        writeBank = 1 - writeBank; commandCount = 0;
    }
    const bool flushOneShots = flushOneShotsPending.exchange(0u, std::memory_order_acq_rel) != 0;
    if (flushOneShots) {
        for (auto& v : voices) if (v.active && !v.loop) v.target = 0;
    }
    for (std::size_t i = 0; i < count; ++i) {
        auto& c = commands[bank][i];
        if (flushOneShots && c.type == Type::Play && !c.loop) {
            releaseHandle(c.handle);
        } else {
            apply(c);
        }
        retire(c.owner);
        c = Command{};
    }
    if (stop) {
        Command c; c.type = Type::StopAll; c.immediate = stop == 2;
        apply(c);
    }
    if (clear & 1u) { Command c; c.type = Type::Clear2; apply(c); }
    if (clear & 2u) { Command c; c.type = Type::Clear3; apply(c); }
    if (hasListener) {
        Command c; c.type = Type::Listener; c.pos = listenerPos;
        c.yaw = listenerYaw; c.viewPitch = listenerPitch;
        c.listenerBasis = listenerBasis;
        apply(c);
    }
    auto& pending = updates[bank];
    if (pending.count) {
        for (auto& v : voices) if (v.active && v.handle && v.target != 0) {
            const auto& update = pending.values[v.handle.slot];
            if (update.handle == v.handle &&
                handleStatus(v.handle) == static_cast<std::uint32_t>(HandleSlotStatus::Live)) {
                v.pos = update.pos;
                v.volume = update.volume;
                v.pitch = update.pitch;
            }
        }
        for (std::size_t i = 0; i < pending.count; ++i) {
            pending.values[pending.dirty[i]].handle = {};
        }
        pending.count = 0;
    }
}

void Engine::Impl::mixVoice(Voice& v, float* out, std::size_t count, double hz) noexcept {
    if (!v.active) return;
    if (v.handle) {
        const auto status = handleStatus(v.handle);
        if (status == static_cast<std::uint32_t>(HandleSlotStatus::ImmediateStop) ||
            status == static_cast<std::uint32_t>(HandleSlotStatus::Free) ||
            status == static_cast<std::uint32_t>(HandleSlotStatus::Exhausted)) {
            reset(v);
            return;
        }
        if (status == static_cast<std::uint32_t>(HandleSlotStatus::StopRequested)) v.target = 0;
    }
    const auto* owner = ownerData(v.owner);
    if (!owner) {
        reset(v);
        return;
    }
    const auto& b = *owner;
    float l, r, distance = 0;
    computeSpatialInternal(listener, listenerBasis, v.pos, v.volume, v.spatial, l, r, distance, config);
    if (!v.panInitialized) {
        v.left = l; v.right = r; v.panInitialized = true;
    }
    float lpAlpha = 1.0f;
    if (v.spatial && config.airAbsorption && distance > 0.0f) {
        const float maxAirDist = std::max(1.0f, config.fadeStartDistance + config.fadeRange);
        const float distNorm = std::clamp(distance / maxAirDist, 0.0f, 1.0f);
        const float fc = 18000.0f * std::pow(1200.0f / 18000.0f, distNorm);
        lpAlpha = std::clamp(1.0f - std::exp(-2.0f * kPi * fc / static_cast<float>(hz)), 0.01f, 1.0f);
    }
    const double step = double(b.sampleRate()) * double(v.pitch) / hz;
    const double length = static_cast<double>(b.frameCount());
    const float* sincBand = nullptr;
    if (config.resampleQuality == ResampleQuality::Bandlimited) {
        const int band = std::clamp(int(std::ceil(std::log2(std::max(1.0, step)) * 4)), 0, kSincBands - 1);
        sincBand = sincTable.data() + std::size_t(band) * (kSincPhases + 1) * kSincTaps;
    }
    const float ramp = static_cast<float>(std::min(1.0, 1.0 / (hz * 0.005)));
    const float fade = static_cast<float>(std::min(1.0, 1.0 / (hz * double(v.fadeSeconds))));
    const bool stereoSource = (b.channels() == 2);
    for (std::size_t i = 0; i < count; ++i) {
        if (v.cursor >= length) {
            if (!v.loop) { reset(v); break; }
            v.cursor = std::fmod(v.cursor, length);
        }
        if (v.envelope < v.target) v.envelope = std::min(v.target, v.envelope + fade);
        else if (v.envelope > v.target) v.envelope = std::max(v.target, v.envelope - fade);
        if (v.target == 0 && v.envelope <= 0) { reset(v); break; }
        v.left += (l - v.left) * ramp; v.right += (r - v.right) * ramp;
        float end = 1;
        if (!v.loop) end = static_cast<float>(std::min(1.0, (length - v.cursor) / (step * hz * 0.005)));
        const float gainEnv = v.envelope * end;
        const float raw0 = sincBand ? sampleSincChannel(b, v.cursor, 0, v.loop, sincBand)
                                    : sampleChannel(b, v.cursor, 0, v.loop, config.resampleQuality);
        if (!stereoSource || v.spatial) {
            float mono = raw0;
            if (stereoSource) {
                const float raw1 = sincBand ? sampleSincChannel(b, v.cursor, 1, v.loop, sincBand)
                                            : sampleChannel(b, v.cursor, 1, v.loop, config.resampleQuality);
                mono = 0.5f * (raw0 + raw1);
            }
            if (lpAlpha < 0.9999f) {
                v.lpState += lpAlpha * (mono - v.lpState);
                mono = v.lpState;
            } else {
                v.lpState = mono;
            }
            const float s = mono * gainEnv;
            out[2 * i] += s * v.left; out[2 * i + 1] += s * v.right;
        } else {
            const float raw1 = sincBand ? sampleSincChannel(b, v.cursor, 1, v.loop, sincBand)
                                        : sampleChannel(b, v.cursor, 1, v.loop, config.resampleQuality);
            out[2 * i] += raw0 * gainEnv * v.left;
            out[2 * i + 1] += raw1 * gainEnv * v.right;
        }
        v.cursor += step;
        if (v.loop && v.cursor >= length) v.cursor = std::fmod(v.cursor, length);
    }
}

void Engine::Impl::mix(float* out, std::size_t count) noexcept {
    std::fill_n(out, count * 2, 0.0f);
    if (!initialized.load(std::memory_order_acquire)) return;
    drain();
    const double hz = rate.load(std::memory_order_relaxed);
    for (auto& v : voices) mixVoice(v, out, count, hz);
    for (auto& v : ambient2) mixVoice(v, out, count, hz);
    for (auto& v : ambient3) mixVoice(v, out, count, hz);
    const float cutoff = detail::floatFromBits(envCutoffBits.load(std::memory_order_relaxed));
    float targetAlpha = 1.0f;
    if (cutoff > 0.0f && cutoff < static_cast<float>(hz) * kLowPassBypassNyquistRatio) {
        targetAlpha = std::clamp(1.0f - std::exp(-2.0f * kPi * cutoff / static_cast<float>(hz)), 0.005f, 1.0f);
    }
    const float alphaRamp = static_cast<float>(std::min(1.0, 1.0 / (hz * 0.02)));
    const float m = detail::floatFromBits(masterBits.load(std::memory_order_relaxed));
    for (std::size_t i = 0; i < count; ++i) {
        envAlpha += (targetAlpha - envAlpha) * alphaRamp;
        float l = out[2 * i] * m;
        float r = out[2 * i + 1] * m;
        if (envAlpha < 0.9995f) {
            envStateL += envAlpha * (l - envStateL);
            envStateR += envAlpha * (r - envStateR);
            l = envStateL; r = envStateR;
        } else {
            envStateL = l; envStateR = r;
        }
        out[2 * i]     = config.softLimiter ? softLimitSample(l) : bounded(l, -1, 1);
        out[2 * i + 1] = config.softLimiter ? softLimitSample(r) : bounded(r, -1, 1);
    }
    std::size_t n = 0, nAmbient2D = 0, nAmbient3D = 0;
    for (const auto& v : voices) n += v.active;
    for (const auto& v : ambient2) nAmbient2D += v.active;
    for (const auto& v : ambient3) nAmbient3D += v.active;
    const auto nAmbient = nAmbient2D + nAmbient3D;
    active.store(static_cast<std::uint32_t>(n), std::memory_order_relaxed);
    activeAmbient2D.store(static_cast<std::uint32_t>(nAmbient2D), std::memory_order_relaxed);
    activeAmbient3D.store(static_cast<std::uint32_t>(nAmbient3D), std::memory_order_relaxed);
    activeAmbientVoices.store(static_cast<std::uint32_t>(nAmbient), std::memory_order_relaxed);
    activeTotalVoices.store(static_cast<std::uint32_t>(n + nAmbient), std::memory_order_relaxed);
    frames.add(static_cast<std::uint64_t>(count));
}

VoiceHandle Engine::Impl::play(const SoundBufferPtr& b, Vec3 pos, float volume, float pitch, bool spatial, bool loop) {
    if (!b || !b->valid() || !finite(pos) || !validPlayParameters(volume, pitch, loop)) return {};
    Command c; c.type = Type::Play; c.pos = pos;
    c.volume = bounded(volume, 0.0f, kMaxAudioGain); c.pitch = pitch; c.spatial = spatial; c.loop = loop;
    VoiceHandle handle{};
    return submit(std::move(c), b, &handle) ? handle : VoiceHandle{};
}

bool Engine::Impl::ambient(Type type, const SoundBufferPtr& b, Vec3 pos, float volume, const void* identity) {
    if (!b || !b->valid() || !finite(pos) || !std::isfinite(volume)) return false;
    Command c; c.type = type; c.pos = pos; c.volume = bounded(volume, 0.0f, kMaxAudioGain);
    c.identity = reinterpret_cast<std::uintptr_t>(identity);
    return submit(std::move(c), b);
}

Engine::Engine() : impl_(std::make_unique<Impl>()) {}
Engine::~Engine() { shutdown(); }

bool Engine::initialize(const AudioConfig& config) {
    shutdown();
    impl_->backendError.reset();
    if (!impl_->engineCookie) {
        impl_->recordError(BackendStage::Resource);
        return false;
    }
    if (config.outputSampleRate < kMinOutputSampleRate || config.outputSampleRate > kMaxOutputSampleRate ||
        config.maxVoices < kMinConfiguredVoices || config.maxVoices > kMaxConfiguredVoices ||
        !isValidResampleQuality(config.resampleQuality) ||
        !isValidSpatialMode(config.spatialMode) ||
        !std::isfinite(config.masterVolume) ||
        !std::isfinite(config.minRadius) || config.minRadius < 0.0f ||
        !std::isfinite(config.fadeStartDistance) || config.fadeStartDistance < 0.0f ||
        !std::isfinite(config.fadeRange) || config.fadeRange <= 0.0f ||
        !std::isfinite(config.attenuationRef) || config.attenuationRef <= 0.0f) {
        impl_->recordError(BackendStage::Configuration);
        return false;
    }
#if !defined(_WIN32) || defined(AUDIO_EXTERNAL_BACKEND)
    if (config.useOsBackend) { impl_->recordError(BackendStage::Unavailable); return false; }
#endif
    impl_->config = config;
    try {
        impl_->voices.assign(config.maxVoices + kTails, Voice{});
        buildSincTable(impl_->sincTable);
    } catch (const std::bad_alloc&) {
        impl_->recordError(BackendStage::Resource);
        return false;
    }
    impl_->listener = {};
    impl_->listenerBasis = {};
    impl_->pendingListenerBasis = {};
    impl_->sequence = 0;
    impl_->envCutoffBits.store(0u, std::memory_order_relaxed);
    impl_->envAlpha = 1.0f; impl_->envStateL = 0.0f; impl_->envStateR = 0.0f;
    impl_->flushOneShotsPending.store(0u, std::memory_order_relaxed);
    impl_->rate.store(config.outputSampleRate);
    impl_->masterBits.store(detail::floatToBits(bounded(config.masterVolume, 0.0f, kMaxAudioGain)), std::memory_order_relaxed);
    impl_->active.store(0u);
    impl_->activeAmbient2D.store(0u);
    impl_->activeAmbient3D.store(0u);
    impl_->activeAmbientVoices.store(0u);
    impl_->activeTotalVoices.store(0u);
    impl_->stolen.store(0u);
    impl_->frames.reset();
    impl_->dropped.store(0u); impl_->recoveries.store(0u);
    impl_->initialized.store(1u, std::memory_order_release);
    if (config.useOsBackend) {
        impl_->osBackend = createOsBackend(*impl_);
        if (!impl_->osBackend || !impl_->osBackend->start()) {
            shutdown();
            return false;
        }
    }
    return true;
}

void Engine::shutdown() {
    impl_->initialized.store(0u, std::memory_order_release);
    if (impl_->osBackend) {
        impl_->osBackend->stop();
        impl_->osBackend.reset();
    }
    for (auto& bank : impl_->commands)
        for (auto& c : bank) { impl_->releaseHandle(c.handle); impl_->retire(c.owner); c = Command{}; }
    impl_->commandCount = 0; impl_->writeBank = 0; impl_->emergencyStop = 0; impl_->emergencyClear = 0;
    impl_->listenerPending = false;
    for (auto& bank : impl_->updates) {
        for (std::size_t i = 0; i < bank.count; ++i) bank.values[bank.dirty[i]].handle = {};
        bank.count = 0;
    }
    for (auto& v : impl_->voices) impl_->reset(v);
    for (auto& v : impl_->ambient2) impl_->reset(v);
    for (auto& v : impl_->ambient3) impl_->reset(v);
    impl_->voices.clear();
    impl_->collect();
    clearLegacySounds();
    impl_->active.store(0u);
    impl_->activeAmbient2D.store(0u);
    impl_->activeAmbient3D.store(0u);
    impl_->activeAmbientVoices.store(0u);
    impl_->activeTotalVoices.store(0u);
    impl_->envCutoffBits.store(0u, std::memory_order_relaxed);
    impl_->envAlpha = 1.0f; impl_->envStateL = 0.0f; impl_->envStateR = 0.0f;
    impl_->flushOneShotsPending.store(0u, std::memory_order_relaxed);
}

bool Engine::isInitialized() const noexcept { return impl_->initialized.load(std::memory_order_acquire) != 0; }
void Engine::stopAll(bool immediate) { (void)tryStopAll(immediate); }
bool Engine::tryStopAll(bool immediate) {
    Command c; c.type = Type::StopAll; c.immediate = immediate;
    return impl_->submit(std::move(c));
}
void Engine::setMasterVolume(float v) {
    impl_->masterBits.store(detail::floatToBits(bounded(v, 0.0f, kMaxAudioGain)), std::memory_order_relaxed);
}
float Engine::getMasterVolume() const noexcept {
    return detail::floatFromBits(impl_->masterBits.load(std::memory_order_relaxed));
}
void Engine::setResampleQuality(ResampleQuality q) { (void)trySetResampleQuality(q); }
bool Engine::trySetResampleQuality(ResampleQuality q) {
    if (!isValidResampleQuality(q)) return false;
    Command c; c.type = Type::Quality; c.quality = q;
    return impl_->submit(std::move(c));
}
void Engine::setSpatialMode(SpatialMode m) { (void)trySetSpatialMode(m); }
bool Engine::trySetSpatialMode(SpatialMode m) {
    if (!isValidSpatialMode(m)) return false;
    Command c; c.type = Type::Spatial; c.mode = m;
    return impl_->submit(std::move(c));
}
void Engine::setAirAbsorption(bool enabled) { (void)trySetAirAbsorption(enabled); }
bool Engine::trySetAirAbsorption(bool enabled) {
    Command c; c.type = Type::AirAbsorption; c.flag = enabled;
    return impl_->submit(std::move(c));
}
void Engine::setEnvironmentLowPass(float cutoffHz) {
    const float value = std::isfinite(cutoffHz) && cutoffHz > 0.0f ? cutoffHz : 0.0f;
    impl_->envCutoffBits.store(detail::floatToBits(value), std::memory_order_relaxed);
}
std::size_t Engine::collectGarbage() { return impl_->collect(); }
void Engine::setListener(float x, float y, float z, float yaw) {
    (void)trySetListener(x, y, z, yaw);
}
void Engine::setListener(float x, float y, float z, float yaw, float pitch) {
    (void)trySetListener(x, y, z, yaw, pitch);
}
bool Engine::trySetListener(float x, float y, float z, float yaw) {
    return impl_->publishListener({x, y, z}, yaw, 0.0f);
}
bool Engine::trySetListener(float x, float y, float z, float yaw, float pitch) {
    return impl_->publishListener({x, y, z}, yaw, pitch);
}
VoiceHandle Engine::play2D(const SoundBufferView& b, float v, float p, bool loop) {
    if (!impl_->initialized.load(std::memory_order_acquire) ||
        !b.valid() || !validPlayParameters(v, p, loop)) return {};
    return play2D(impl_->resolve(b), v, p, loop);
}
VoiceHandle Engine::play3D(const SoundBufferView& b, const Vec3& pos, float v, float p, bool loop) {
    if (!impl_->initialized.load(std::memory_order_acquire) ||
        !b.valid() || !finite(pos) || !validPlayParameters(v, p, loop)) return {};
    return play3D(impl_->resolve(b), pos, v, p, loop);
}
VoiceHandle Engine::play2D(const SoundBufferPtr& b, float v, float p, bool loop) {
    return impl_->play(b, {}, v, p, false, loop);
}
VoiceHandle Engine::play3D(const SoundBufferPtr& b, const Vec3& pos, float v, float p, bool loop) {
    return impl_->play(b, pos, v, p, true, loop);
}
void Engine::stopVoice(VoiceHandle h, bool immediate) { impl_->requestStop(h, immediate); }
bool Engine::tryStopVoice(VoiceHandle h, bool immediate) noexcept { return impl_->requestStop(h, immediate); }
bool Engine::updateVoice(VoiceHandle h, const Vec3& pos, float volume, float pitch) {
    if (!h || !finite(pos) || !std::isfinite(volume) || !std::isfinite(pitch) || pitch < kMinVoicePitch || pitch > kMaxVoicePitch) return false;
    return impl_->publishUpdate(h, pos, bounded(volume, 0.0f, kMaxAudioGain), pitch);
}
bool Engine::registerLegacySound(const SoundBufferView& v) {
    if (!v.valid()) return false;
    auto b = SoundBuffer::create(v.samples, v.sampleCount, v.sampleRate, v.channels);
    if (!b) return false;

    try {
        std::lock_guard<std::mutex> lock(impl_->assetMutex);
        impl_->assets[keyOf(v)] = std::move(b);
        return true;
    } catch (const std::bad_alloc&) {
        return false;
    } catch (const std::length_error&) {
        return false;
    }
}
void Engine::unregisterLegacySound(const SoundBufferView& v) {
    std::lock_guard<std::mutex> lock(impl_->assetMutex);
    impl_->assets.erase(keyOf(v));
}
void Engine::clearLegacySounds() {
    std::lock_guard<std::mutex> lock(impl_->assetMutex);
    impl_->assets.clear();
}
void Engine::setAmbient2D(const SoundBufferView& b, float v) {
    (void)trySetAmbient2D(b, v);
}
void Engine::setAmbient2D(const SoundBufferPtr& b, float v) {
    /* Preserve the legacy null-owner sentinel: the void API treats it as an explicit clear. */
    if (!b) { clearAmbient2D(); return; }
    (void)trySetAmbient2D(b, v);
}
bool Engine::trySetAmbient2D(const SoundBufferView& b, float v) {
    if (!impl_->initialized.load(std::memory_order_acquire) ||
        !b.valid() || !std::isfinite(v)) return false;
    auto owner = impl_->resolve(b);
    if (!owner) return false;
    return impl_->ambient(Type::Ambient2, owner, {}, v, b.samples);
}
bool Engine::trySetAmbient2D(const SoundBufferPtr& b, float v) {
    if (!b) return false;
    return impl_->ambient(Type::Ambient2, b, {}, v, b->data());
}
void Engine::clearAmbient2D() { (void)tryClearAmbient2D(); }
bool Engine::tryClearAmbient2D() {
    Command c; c.type = Type::Clear2;
    return impl_->submit(std::move(c));
}
void Engine::setAmbient3D(const SoundBufferView& b, const Vec3& pos, float v) {
    (void)trySetAmbient3D(b, pos, v);
}
void Engine::setAmbient3D(const SoundBufferPtr& b, const Vec3& pos, float v) {
    /* Preserve the legacy null-owner sentinel: the void API treats it as an explicit clear. */
    if (!b) { clearAmbient3D(); return; }
    (void)trySetAmbient3D(b, pos, v);
}
bool Engine::trySetAmbient3D(const SoundBufferView& b, const Vec3& pos, float v) {
    if (!impl_->initialized.load(std::memory_order_acquire) ||
        !b.valid() || !finite(pos) || !std::isfinite(v)) return false;
    auto owner = impl_->resolve(b);
    if (!owner) return false;
    return impl_->ambient(Type::Ambient3, owner, pos, v, b.samples);
}
bool Engine::trySetAmbient3D(const SoundBufferPtr& b, const Vec3& pos, float v) {
    if (!b) return false;
    return impl_->ambient(Type::Ambient3, b, pos, v, b->data());
}
void Engine::clearAmbient3D() { (void)tryClearAmbient3D(); }
bool Engine::tryClearAmbient3D() {
    Command c; c.type = Type::Clear3;
    return impl_->submit(std::move(c));
}
void Engine::renderFramesFloat(float* out, std::size_t count) {
    if (!out || !count || count > SIZE_MAX / 2 || impl_->config.useOsBackend) return;
    detail::ManualRenderLease renderLease(impl_->manualRenderInProgress);
    if (!renderLease.acquired()) return;
    impl_->mix(out, count);
}
void Engine::renderFramesInt16(std::int16_t* out, std::size_t count) {
    if (!out || !count || count > SIZE_MAX / 2 || impl_->config.useOsBackend) return;
    detail::ManualRenderLease renderLease(impl_->manualRenderInProgress);
    if (!renderLease.acquired()) return;
    std::array<float, 1024> scratch{};
    while (count) {
        const auto n = std::min(count, scratch.size() / 2);
        impl_->mix(scratch.data(), n);
        for (std::size_t i = 0; i < n * 2; ++i) out[i] = toInt16(scratch[i]);
        out += n * 2; count -= n;
    }
}
EngineStats Engine::getStats() const noexcept {
    EngineStats s;
    s.activeVoices = static_cast<std::size_t>(impl_->active.load(std::memory_order_relaxed));
    s.stolenVoices = static_cast<std::size_t>(impl_->stolen.load(std::memory_order_relaxed));
    s.pendingReclaims = impl_->pendingReclaims.load(std::memory_order_relaxed);
    s.renderedFrames = impl_->frames.load(); s.outputSampleRate = impl_->rate.load(std::memory_order_relaxed);
    s.deviceRecoveries = impl_->recoveries.load(std::memory_order_relaxed); s.initialized = isInitialized();
    s.backendRunning = impl_->running.load(std::memory_order_relaxed) != 0;
    s.droppedCommands = static_cast<std::uint64_t>(impl_->dropped.load(std::memory_order_relaxed));
    s.activeAmbient2D = static_cast<std::size_t>(impl_->activeAmbient2D.load(std::memory_order_relaxed));
    s.activeAmbient3D = static_cast<std::size_t>(impl_->activeAmbient3D.load(std::memory_order_relaxed));
    s.activeAmbientVoices = static_cast<std::size_t>(impl_->activeAmbientVoices.load(std::memory_order_relaxed));
    s.activeTotalVoices = static_cast<std::size_t>(impl_->activeTotalVoices.load(std::memory_order_relaxed));
    return s;
}
BackendError Engine::getBackendError() const noexcept {
    return impl_->backendError.snapshot();
}
Engine& Engine::instance() { static Engine engine; return engine; }
} // namespace audio
