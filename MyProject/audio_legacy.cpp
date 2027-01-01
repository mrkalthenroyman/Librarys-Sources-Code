#include "audio.h"
#include <array>
#include <cstdint>
#include <mutex>

namespace {
bool initializeLegacy() {
    audio::AudioConfig config;
#if defined(AUDIO_EXTERNAL_BACKEND)
    config.useOsBackend = false;
#endif
    return audio::Engine::instance().initialize(config);
}
audio::SoundBufferView legacyView(int bytes, const short* p) noexcept {
    static_assert(sizeof(short) == sizeof(std::int16_t), "16-bit short required");
    if (!p || bytes < 2 || bytes % 2) return {};
    return {reinterpret_cast<const std::int16_t*>(p), std::size_t(bytes / 2), audio::kDefaultSourceSampleRate, 1};
}
struct AmbientCache {
    std::mutex mutex;
    struct Entry {
        const short* source = nullptr;
        int bytes = 0;
        std::uint64_t stamp = 0;
        audio::SoundBufferPtr buffer;
    };
    Entry slot2D{};
    std::array<Entry, 8> slots3D{};
    std::uint64_t clock = 0;
    audio::SoundBufferPtr build(int bytes, const short* p) {
        auto v = legacyView(bytes, p);
        return v.valid() ? audio::SoundBuffer::create(v.samples, v.sampleCount, v.sampleRate, 1) : nullptr;
    }
    audio::SoundBufferPtr get2D(int bytes, const short* p) {
        std::lock_guard<std::mutex> lock(mutex);
        if (slot2D.source != p || slot2D.bytes != bytes || !slot2D.buffer) {
            slot2D.buffer = build(bytes, p);
            slot2D.source = p; slot2D.bytes = bytes;
        }
        return slot2D.buffer;
    }
    audio::SoundBufferPtr get3D(int bytes, const short* p) {
        std::lock_guard<std::mutex> lock(mutex);
        Entry* oldest = &slots3D[0];
        for (auto& e : slots3D) {
            if (e.source == p && e.bytes == bytes && e.buffer) {
                e.stamp = ++clock;
                return e.buffer;
            }
            if (!e.buffer || e.stamp < oldest->stamp) oldest = &e;
        }
        oldest->buffer = build(bytes, p);
        oldest->source = p; oldest->bytes = bytes; oldest->stamp = ++clock;
        return oldest->buffer;
    }
    void clear() {
        std::lock_guard<std::mutex> lock(mutex);
        slot2D = {};
        slots3D = {};
        clock = 0;
    }
};
AmbientCache& ambientCache() { static AmbientCache cache; return cache; }
} // namespace

#ifdef _WIN32
void InitAudioSystem(HWND__*) { initializeLegacy(); }
int InitDirectSound(HWND__*) { return initializeLegacy() ? 1 : 0; }
#else
void InitAudioSystem(void*) { initializeLegacy(); }
int InitDirectSound(void*) { return initializeLegacy() ? 1 : 0; }
#endif
void ShutdownAudioSystem() { audio::Engine::instance().shutdown(); ambientCache().clear(); }
void AudioStop() { audio::Engine::instance().stopAll(); }
void AudioSetCameraPos(float x, float y, float z, float a) { audio::Engine::instance().setListener(x, y, z, a); }
void AudioSetCameraPosition(float x, float y, float z, float a) { AudioSetCameraPos(x, y, z, a); }
void SetAmbient(int n, const short* p, int v) {
    audio::Engine::instance().setAmbient2D(ambientCache().get2D(n, p), float(v) / 256);
}
void SetAmbient3d(int n, const short* p, float x, float y, float z) {
    audio::Engine::instance().setAmbient3D(ambientCache().get3D(n, p), {x, y, z});
}
void SetAmbient3d(int n, const short* p, float x, float y, float z, int v) {
    audio::Engine::instance().setAmbient3D(ambientCache().get3D(n, p), {x, y, z}, float(v) / 256);
}
int AddVoice(int n, const short* p) { return bool(audio::Engine::instance().play2D(legacyView(n, p))); }
int AddVoicev(int n, const short* p, int v) {
    return bool(audio::Engine::instance().play2D(legacyView(n, p), float(v) / 256));
}
int AddVoice3d(int n, const short* p, float x, float y, float z) {
    return bool(audio::Engine::instance().play3D(legacyView(n, p), {x, y, z}));
}
int AddVoice3dv(int n, const short* p, float x, float y, float z, int v) {
    return bool(audio::Engine::instance().play3D(legacyView(n, p), {x, y, z}, float(v) / 256));
}
void Audio_RenderFrames(short* p, std::size_t n) {
    audio::Engine::instance().renderFramesInt16(reinterpret_cast<std::int16_t*>(p), n);
}