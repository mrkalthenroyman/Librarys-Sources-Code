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

std::uint64_t Engine::Impl::handleState(std::uint32_t id) const noexcept {
    return id ? handles[id % kOwners].load(std::memory_order_acquire) : 0;
}

bool Engine::Impl::publishUpdate(std::uint32_t id, const Vec3& pos, float volume, float pitch) {
    std::lock_guard<std::mutex> lock(commandMutex);
    if (!initialized.load(std::memory_order_acquire) ||
        handleState(id) != ((std::uint64_t(id) << 2) | 1u)) return false;
    auto& bank = updates[writeBank];
    const auto slot = id % kOwners;
    auto& value = bank.values[slot];
    if (!value.id) bank.dirty[bank.count++] = static_cast<std::uint16_t>(slot);
    value = VoiceUpdate{id, pos, volume, pitch};
    return true;
}

void Engine::Impl::publishListener(const Vec3& pos, float yaw, float pitch) {
    if (!finite(pos) || !std::isfinite(yaw) || !std::isfinite(pitch)) return;
    std::lock_guard<std::mutex> lock(commandMutex);
    if (!initialized.load(std::memory_order_acquire)) return;
    pendingListenerPos = pos;
    pendingListenerYaw = yaw;
    pendingListenerPitch = pitch;
    listenerPending = true;
}

void Engine::Impl::releaseHandle(std::uint32_t id) noexcept {
    if (!id) return;
    auto& slot = handles[id % kOwners];
    auto state = slot.load(std::memory_order_acquire);
    while ((state >> 2) == id &&
           !slot.compare_exchange_weak(state, 0, std::memory_order_acq_rel)) {}
}

bool Engine::Impl::requestStop(std::uint32_t id, bool immediate) noexcept {
    if (!id) return false;
    auto& slot = handles[id % kOwners];
    auto state = slot.load(std::memory_order_acquire);
    while ((state >> 2) == id) {
        const auto desired = (std::uint64_t(id) << 2) | (immediate ? 3u : 2u);
        if ((state & 3u) >= (desired & 3u) ||
            slot.compare_exchange_weak(state, desired, std::memory_order_acq_rel)) return true;
    }
    return false;
}

bool Engine::Impl::submit(Command c, std::uint32_t* assigned) {
    if (outstanding.load(std::memory_order_acquire) >= 64 &&
        readIndex.load(std::memory_order_acquire) != writeIndex.load(std::memory_order_acquire)) collect();
    std::lock_guard<std::mutex> lock(commandMutex);
    if (!initialized.load(std::memory_order_acquire)) return false;
    if (commandCount == kCommands || (c.owner && outstanding.load(std::memory_order_acquire) >= kOwners)) {
        if (c.type == Type::StopAll) { emergencyStop = std::max(emergencyStop, c.immediate ? 2 : 1); return true; }
        if (c.type == Type::Clear2 || c.type == Type::Clear3) {
            emergencyClear |= c.type == Type::Clear2 ? 1u : 2u;
            return true;
        }
        dropped.fetch_add(1, std::memory_order_relaxed);
        return false;
    }
    if (c.type == Type::Play) {
        bool found = false;
        for (std::size_t i = 0; i < kOwners; ++i) {
            auto id = nextId.fetch_add(1, std::memory_order_relaxed);
            if (!id) continue;
            std::uint64_t empty = 0;
            if (handles[id % kOwners].compare_exchange_strong(empty, (std::uint64_t(id) << 2) | 1u,
                    std::memory_order_acq_rel)) {
                c.id = id;
                if (assigned) *assigned = id;
                found = true;
                break;
            }
        }
        if (!found) { dropped.fetch_add(1, std::memory_order_relaxed); return false; }
    }
    if (c.owner) outstanding.fetch_add(1, std::memory_order_relaxed);
    commands[writeBank][commandCount++] = std::move(c);
    return true;
}

void Engine::Impl::retire(SoundBufferPtr& p) noexcept {
    if (!p) return;
    const auto w = writeIndex.load(std::memory_order_relaxed);
    if ((w + 1) % kRingSize == readIndex.load(std::memory_order_acquire)) {
        // Fallback when ring is unexpectedly full to avoid terminating the process.
        dropped.fetch_add(1, std::memory_order_relaxed);
        p.reset();
        return;
    }
    retired[w] = std::move(p);
    writeIndex.store((w + 1) % kRingSize, std::memory_order_release);
}

void Engine::Impl::reset(Voice& v) noexcept {
    releaseHandle(v.id);
    retire(v.owner);
    v = Voice{};
}

std::size_t Engine::Impl::collect() {
    std::size_t count = 0;
    while (count < kOwners) {
        std::array<SoundBufferPtr, 64> batch{};
        std::size_t n = 0;
        {
            std::lock_guard<std::mutex> lock(collectMutex);
            auto r = readIndex.load(std::memory_order_relaxed);
            const auto w = writeIndex.load(std::memory_order_acquire);
            while (r != w && n < batch.size() && count + n < kOwners) {
                batch[n++] = std::move(retired[r]);
                r = (r + 1) % kRingSize;
            }
            readIndex.store(r, std::memory_order_release);
            if (n) outstanding.fetch_sub(n, std::memory_order_release);
        }
        for (std::size_t i = 0; i < n; ++i) batch[i].reset();
        count += n;
        if (!n) break;
    }
    return count;
}

void Engine::Impl::beginVoice(Voice& v, Command& c, bool loop, bool spatial) noexcept {
    v.owner = std::move(c.owner);
    v.pos = c.pos; v.id = c.id; v.volume = c.volume; v.pitch = c.pitch;
    v.loop = loop; v.spatial = spatial; v.active = true;
    v.panInitialized = false;
    v.lpState = 0;
    v.identity = c.identity;
    v.sequence = ++sequence;
    v.target = 1;
}

template<std::size_t N>
void Engine::Impl::setAmbient(std::array<Voice, N>& slots, Command& c, bool spatial) noexcept {
    /* A null owner is a clear request. Do not inspect identity metadata without both owners. */
    if (!c.owner) {
        for (auto& v : slots) if (v.active) v.target = 0;
        return;
    }

    for (auto& v : slots) {
        const bool sameOwner = v.owner && v.owner == c.owner;
        const bool sameIdentity = v.owner && v.identity && v.identity == c.identity &&
                                  v.owner->samples.size() == c.owner->samples.size() &&
                                  v.owner->sampleRate == c.owner->sampleRate &&
                                  v.owner->channels == c.owner->channels;
        if (v.active && c.owner && (sameOwner || sameIdentity)) {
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
        for (std::size_t i = 1; i < N; ++i)
            if (slots[i].envelope < slots[chosen].envelope) chosen = i;
    }
    for (auto& v : slots) if (v.active) v.target = 0;
    reset(slots[chosen]);
    if (c.owner) {
        beginVoice(slots[chosen], c, true, spatial);
        slots[chosen].fadeSeconds = 1.49f;
    }
}

void Engine::Impl::apply(Command& c) noexcept {
    switch (c.type) {
    case Type::Play: {
        if (handleState(c.id) != ((std::uint64_t(c.id) << 2) | 1u)) { releaseHandle(c.id); break; }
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
            stolen.fetch_add(1, std::memory_order_relaxed);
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
            listener.cosYaw = std::cos(c.yaw);
            listener.sinYaw = std::sin(c.yaw);
            listener.pitchRadians = c.viewPitch;
            listener.cosPitch = std::cos(c.viewPitch);
            listener.sinPitch = std::sin(c.viewPitch);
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
            listenerPending = false;
        }
        if (!commandCount && !stop && !clear && !hasListener && !updates[writeBank].count &&
            !flushOneShotsPending.load(std::memory_order_acquire)) return;
        bank = writeBank; count = commandCount;
        writeBank = 1 - writeBank; commandCount = 0;
    }
    const bool flushOneShots = flushOneShotsPending.exchange(false, std::memory_order_acq_rel);
    if (flushOneShots) {
        for (auto& v : voices) if (v.active && !v.loop) v.target = 0;
    }
    for (std::size_t i = 0; i < count; ++i) {
        auto& c = commands[bank][i];
        if (flushOneShots && c.type == Type::Play && !c.loop) {
            releaseHandle(c.id);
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
        apply(c);
    }
    auto& pending = updates[bank];
    if (pending.count) {
        for (auto& v : voices) if (v.active && v.id && v.target != 0) {
            const auto& u = pending.values[v.id % kOwners];
            if (u.id == v.id && handleState(v.id) == ((std::uint64_t(v.id) << 2) | 1u)) {
                v.pos = u.pos; v.volume = u.volume; v.pitch = u.pitch;
            }
        }
        for (std::size_t i = 0; i < pending.count; ++i) pending.values[pending.dirty[i]].id = 0;
        pending.count = 0;
    }
}

void Engine::Impl::mixVoice(Voice& v, float* out, std::size_t count, double hz) noexcept {
    if (!v.active) return;
    if (v.id) {
        const auto status = handleState(v.id) & 3u;
        if (status == 3u || !status) { reset(v); return; }
        if (status == 2u) v.target = 0;
    }
    const auto& b = *v.owner;
    float l, r, distance = 0;
    computeSpatialInternal(listener, v.pos, v.volume, v.spatial, l, r, distance, config);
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
    const double step = double(b.sampleRate) * double(v.pitch) / hz;
    const double length = static_cast<double>(b.frameCount());
    const float* sincBand = nullptr;
    if (config.resampleQuality == ResampleQuality::Bandlimited) {
        const int band = std::clamp(int(std::ceil(std::log2(std::max(1.0, step)) * 4)), 0, kSincBands - 1);
        sincBand = sincTable.data() + std::size_t(band) * (kSincPhases + 1) * kSincTaps;
    }
    const float ramp = static_cast<float>(std::min(1.0, 1.0 / (hz * 0.005)));
    const float fade = static_cast<float>(std::min(1.0, 1.0 / (hz * double(v.fadeSeconds))));
    const bool stereoSource = (b.channels == 2);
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
    const float cutoff = envCutoffHz.load(std::memory_order_relaxed);
    float targetAlpha = 1.0f;
    if (cutoff > 0.0f && cutoff < static_cast<float>(hz) * 0.45f) {
        targetAlpha = std::clamp(1.0f - std::exp(-2.0f * kPi * cutoff / static_cast<float>(hz)), 0.005f, 1.0f);
    }
    const float alphaRamp = static_cast<float>(std::min(1.0, 1.0 / (hz * 0.02)));
    const float m = master.load(std::memory_order_relaxed);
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
    std::size_t n = 0;
    for (const auto& v : voices) n += v.active;
    active.store(n, std::memory_order_relaxed);
    frames.fetch_add(count, std::memory_order_relaxed);
}

VoiceHandle Engine::Impl::play(const SoundBufferPtr& b, Vec3 pos, float volume, float pitch, bool spatial, bool loop) {
    if (!b || !b->valid() || !finite(pos) || !std::isfinite(volume) ||
        !std::isfinite(pitch) || pitch < 0.01f || pitch > 16 || (volume <= 0 && !loop)) return {};
    Command c; c.type = Type::Play; c.owner = b; c.pos = pos;
    c.volume = bounded(volume, 0, 4); c.pitch = pitch; c.spatial = spatial; c.loop = loop;
    std::uint32_t id = 0;
    return submit(std::move(c), &id) ? VoiceHandle{id} : VoiceHandle{};
}

void Engine::Impl::ambient(Type type, const SoundBufferPtr& b, Vec3 pos, float volume, const void* identity) {
    if (b && (!b->valid() || !finite(pos))) return;
    Command c; c.type = type; c.owner = b; c.pos = pos; c.volume = bounded(volume, 0, 4);
    c.identity = reinterpret_cast<std::uintptr_t>(identity);
    submit(std::move(c));
}

Engine::Engine() : impl_(std::make_unique<Impl>()) {}
Engine::~Engine() { shutdown(); }

bool Engine::initialize(const AudioConfig& config) {
    shutdown();
    impl_->errorInfo.store(0); impl_->errorCount.store(0);
    if (config.outputSampleRate < 8000 || config.outputSampleRate > 192000 ||
        config.maxVoices < 1 || config.maxVoices > 256 ||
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
    impl_->sequence = 0;
    impl_->envCutoffHz.store(0);
    impl_->envAlpha = 1.0f; impl_->envStateL = 0.0f; impl_->envStateR = 0.0f;
    impl_->flushOneShotsPending.store(false, std::memory_order_relaxed);
    impl_->rate.store(config.outputSampleRate);
    impl_->master.store(bounded(config.masterVolume, 0, 4));
    impl_->active.store(0); impl_->stolen.store(0); impl_->frames.store(0);
    impl_->dropped.store(0); impl_->recoveries.store(0);
    impl_->initialized.store(true, std::memory_order_release);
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
    impl_->initialized.store(false, std::memory_order_release);
    if (impl_->osBackend) {
        impl_->osBackend->stop();
        impl_->osBackend.reset();
    }
    for (auto& bank : impl_->commands)
        for (auto& c : bank) { impl_->releaseHandle(c.id); impl_->retire(c.owner); c = Command{}; }
    impl_->commandCount = 0; impl_->writeBank = 0; impl_->emergencyStop = 0; impl_->emergencyClear = 0;
    impl_->listenerPending = false;
    for (auto& bank : impl_->updates) {
        for (std::size_t i = 0; i < bank.count; ++i) bank.values[bank.dirty[i]].id = 0;
        bank.count = 0;
    }
    for (auto& v : impl_->voices) impl_->reset(v);
    for (auto& v : impl_->ambient2) impl_->reset(v);
    for (auto& v : impl_->ambient3) impl_->reset(v);
    impl_->voices.clear();
    impl_->collect();
    clearLegacySounds();
    impl_->active.store(0);
    impl_->envCutoffHz.store(0);
    impl_->envAlpha = 1.0f; impl_->envStateL = 0.0f; impl_->envStateR = 0.0f;
    impl_->flushOneShotsPending.store(false, std::memory_order_relaxed);
}

bool Engine::isInitialized() const noexcept { return impl_->initialized.load(std::memory_order_acquire); }
void Engine::stopAll(bool immediate) {
    Command c; c.type = Type::StopAll; c.immediate = immediate; impl_->submit(std::move(c));
}
void Engine::setMasterVolume(float v) { impl_->master.store(bounded(v, 0, 4)); }
float Engine::getMasterVolume() const noexcept { return impl_->master.load(); }
void Engine::setResampleQuality(ResampleQuality q) {
    Command c; c.type = Type::Quality; c.quality = q; impl_->submit(std::move(c));
}
void Engine::setSpatialMode(SpatialMode m) {
    Command c; c.type = Type::Spatial; c.mode = m; impl_->submit(std::move(c));
}
void Engine::setAirAbsorption(bool enabled) {
    Command c; c.type = Type::AirAbsorption; c.flag = enabled; impl_->submit(std::move(c));
}
void Engine::setEnvironmentLowPass(float cutoffHz) {
    impl_->envCutoffHz.store(std::isfinite(cutoffHz) && cutoffHz > 0.0f ? cutoffHz : 0.0f, std::memory_order_relaxed);
}
std::size_t Engine::collectGarbage() { return impl_->collect(); }
void Engine::setListener(float x, float y, float z, float yaw) {
    impl_->publishListener({x, y, z}, yaw, 0.0f);
}
void Engine::setListener(float x, float y, float z, float yaw, float pitch) {
    impl_->publishListener({x, y, z}, yaw, pitch);
}
VoiceHandle Engine::play2D(const SoundBufferView& b, float v, float p, bool loop) {
    return play2D(impl_->resolve(b), v, p, loop);
}
VoiceHandle Engine::play3D(const SoundBufferView& b, const Vec3& pos, float v, float p, bool loop) {
    return play3D(impl_->resolve(b), pos, v, p, loop);
}
VoiceHandle Engine::play2D(const SoundBufferPtr& b, float v, float p, bool loop) {
    return impl_->play(b, {}, v, p, false, loop);
}
VoiceHandle Engine::play3D(const SoundBufferPtr& b, const Vec3& pos, float v, float p, bool loop) {
    return impl_->play(b, pos, v, p, true, loop);
}
void Engine::stopVoice(VoiceHandle h, bool immediate) { impl_->requestStop(h.id, immediate); }
bool Engine::tryStopVoice(VoiceHandle h, bool immediate) noexcept { return impl_->requestStop(h.id, immediate); }
bool Engine::updateVoice(VoiceHandle h, const Vec3& pos, float volume, float pitch) {
    if (!h || !finite(pos) || !std::isfinite(volume) || !std::isfinite(pitch) || pitch < 0.01f || pitch > 16) return false;
    return impl_->publishUpdate(h.id, pos, bounded(volume, 0, 4), pitch);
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
    if (!b.valid()) { clearAmbient2D(); return; }
    auto owner = impl_->resolve(b);
    if (!owner) return;
    impl_->ambient(Type::Ambient2, owner, {}, v, b.samples);
}
void Engine::setAmbient2D(const SoundBufferPtr& b, float v) {
    if (!b) { clearAmbient2D(); return; }
    impl_->ambient(Type::Ambient2, b, {}, v, b->samples.data());
}
void Engine::clearAmbient2D() {
    Command c; c.type = Type::Clear2; impl_->submit(std::move(c));
}
void Engine::setAmbient3D(const SoundBufferView& b, const Vec3& pos, float v) {
    if (!b.valid()) { clearAmbient3D(); return; }
    auto owner = impl_->resolve(b);
    if (!owner) return;
    impl_->ambient(Type::Ambient3, owner, pos, v, b.samples);
}
void Engine::setAmbient3D(const SoundBufferPtr& b, const Vec3& pos, float v) {
    if (!b) { clearAmbient3D(); return; }
    impl_->ambient(Type::Ambient3, b, pos, v, b->samples.data());
}
void Engine::clearAmbient3D() {
    Command c; c.type = Type::Clear3; impl_->submit(std::move(c));
}
void Engine::renderFramesFloat(float* out, std::size_t count) {
    if (!out || !count || count > SIZE_MAX / 2) return;
    impl_->mix(out, count);
}
void Engine::renderFramesInt16(std::int16_t* out, std::size_t count) {
    if (!out || !count || count > SIZE_MAX / 2) return;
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
    s.activeVoices = impl_->active.load(); s.stolenVoices = impl_->stolen.load();
    const auto r = impl_->readIndex.load(), w = impl_->writeIndex.load();
    s.pendingReclaims = (w + kRingSize - r) % kRingSize;
    s.renderedFrames = impl_->frames.load(); s.outputSampleRate = impl_->rate.load();
    s.deviceRecoveries = impl_->recoveries.load(); s.initialized = isInitialized();
    s.backendRunning = impl_->running.load(); s.droppedCommands = impl_->dropped.load();
    return s;
}
BackendError Engine::getBackendError() const noexcept {
    const auto info = impl_->errorInfo.load(std::memory_order_acquire);
    BackendError e;
    e.stage = static_cast<BackendStage>(info & 0xffu);
    const auto bits = static_cast<std::uint32_t>(info >> 8);
    std::memcpy(&e.nativeCode, &bits, sizeof(bits));
    e.occurrences = impl_->errorCount.load(std::memory_order_relaxed);
    return e;
}
Engine& Engine::instance() { static Engine engine; return engine; }
} // namespace audio
