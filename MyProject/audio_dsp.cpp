#include "audio_internal.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <new>
#include <stdexcept>

namespace audio {
namespace detail {
namespace {
std::int16_t sampleInt16At(const SoundBuffer& b, std::ptrdiff_t frame, int ch, bool loop) noexcept {
    const auto n = static_cast<std::ptrdiff_t>(b.frameCount());
    if (loop) {
        frame %= n;
        if (frame < 0) frame += n;
    } else {
        frame = std::clamp(frame, std::ptrdiff_t(0), n - 1);
    }
    return b.samples()[static_cast<std::size_t>(frame) * b.channels() + static_cast<std::size_t>(ch)];
}
float sampleAt(const SoundBuffer& b, std::ptrdiff_t frame, int ch, bool loop) noexcept {
    return toFloat(sampleInt16At(b, frame, ch, loop));
}
} // namespace

void buildSincTable(std::vector<float>& table) {
    if (!table.empty()) return;
    std::vector<float> built(kSincSize);
    constexpr double pi = 3.14159265358979323846;
    for (int band = 0; band < kSincBands; ++band) {
        const double cutoff = std::pow(2.0, -double(band) / 4.0);
        for (int phase = 0; phase <= kSincPhases; ++phase) {
            auto* dst = &built[(std::size_t(band) * (kSincPhases + 1) + std::size_t(phase)) * kSincTaps];
            double sum = 0;
            for (int tap = 0; tap < kSincTaps; ++tap) {
                const double x = double(tap - 15) - double(phase) / kSincPhases;
                const double w = std::abs(x) >= 16 ? 0 :
                    0.42 + 0.5 * std::cos(pi * x / 16) + 0.08 * std::cos(2 * pi * x / 16);
                const double y = cutoff * x;
                const double c = cutoff * (std::abs(y) < 1e-12 ? 1 : std::sin(pi * y) / (pi * y)) * w;
                dst[tap] = static_cast<float>(c);
                sum += c;
            }
            for (int tap = 0; tap < kSincTaps; ++tap) dst[tap] = static_cast<float>(double(dst[tap]) / sum);
        }
    }
    table.swap(built);
}

float sampleChannel(const SoundBuffer& b, double p, int ch, bool loop, ResampleQuality quality) noexcept {
    const auto i = static_cast<std::ptrdiff_t>(p);
    const float t = static_cast<float>(p - static_cast<double>(i));
    const float a = sampleAt(b, i, ch, loop);
    const float c = sampleAt(b, i + 1, ch, loop);
    if (quality == ResampleQuality::Linear) return a + (c - a) * t;
    const float before = sampleAt(b, i - 1, ch, loop);
    const float after = sampleAt(b, i + 2, ch, loop);
    const float c1 = 0.5f * (c - before);
    const float c2 = before - 2.5f * a + 2.0f * c - 0.5f * after;
    const float c3 = 0.5f * (after - before) + 1.5f * (a - c);
    return ((c3 * t + c2) * t + c1) * t + a;
}

float sampleSincChannel(const SoundBuffer& b, double p, int ch, bool loop, const float* band) noexcept {
    const auto i = static_cast<std::ptrdiff_t>(p);
    const int phase = std::clamp(int((p - double(i)) * kSincPhases + 0.5), 0, kSincPhases);
    const float* kernel = band + phase * kSincTaps;
    float result = 0;
    const auto frames = static_cast<std::ptrdiff_t>(b.frameCount());
    if (i >= 15 && i + 16 < frames) {
        if (b.channels() == 1) {
            const auto* s = b.samples().data() + i - 15;
            for (int t = 0; t < kSincTaps; ++t) result += float(s[t]) * kernel[t];
        } else {
            const auto* s = b.samples().data() + (i - 15) * 2 + ch;
            for (int t = 0; t < kSincTaps; ++t) result += float(s[t * 2]) * kernel[t];
        }
    } else {
        for (int t = 0; t < kSincTaps; ++t) {
            result += float(sampleInt16At(b, i + t - 15, ch, loop)) * kernel[t];
        }
    }
    return result / 32768.0f;
}

void computeSpatialInternal(const ListenerState& l, const ListenerBasis& basis,
                            const Vec3& p, float volume, bool spatial,
                            float& left, float& right, float& outDistance, const AudioConfig& cfg) noexcept {
    left = right = 0;
    outDistance = 0;
    const float v = bounded(volume, 0.0f, kMaxAudioGain);
    if (!spatial) { left = right = v * kLegacy2DGainScale; return; }
    if (!finite(p) || !finite(l.position) || !std::isfinite(basis.cosYaw) ||
        !std::isfinite(basis.sinYaw) || !std::isfinite(basis.cosPitch) ||
        !std::isfinite(basis.sinPitch)) return;
    const double dx = double(p.x) - double(l.position.x);
    const double dy = double(p.y) - double(l.position.y);
    const double dz = double(p.z) - double(l.position.z);
    const double cosYaw = double(basis.cosYaw), sinYaw = double(basis.sinYaw);
    const double cosPitch = double(basis.cosPitch), sinPitch = double(basis.sinPitch);
    const double x = dx * cosYaw + dz * sinYaw;
    const double zYaw = dz * cosYaw - dx * sinYaw;
    const double y = dy * cosPitch - zYaw * sinPitch;
    const double z = zYaw * cosPitch + dy * sinPitch;
    const double distance = std::sqrt(x * x + y * y + z * z) - double(cfg.minRadius);
    outDistance = static_cast<float>(std::max(0.0, distance));
    double attenuation = distance > 0 ? double(cfg.attenuationRef) / (double(cfg.attenuationRef) + distance) : 1.0;
    if (distance > double(cfg.fadeStartDistance)) {
        attenuation *= std::clamp(1.0 - (distance - double(cfg.fadeStartDistance)) / double(cfg.fadeRange), 0.0, 1.0);
    }
    if (cfg.spatialMode == SpatialMode::TrueForwardBack && z < 0) {
        const double xz = std::hypot(x, z);
        if (xz > 1e-4) attenuation *= 1.0 - 0.22 * (-z / xz);
    }
    const double pan = std::atan2(std::fabs(x), std::fabs(z)) / (double(kPi) * 0.5);
    const float nearGain = static_cast<float>(0.7 + 0.3 * pan);
    const float farGain = static_cast<float>(0.7 - 0.6 * pan);
    const float gain = static_cast<float>(double(v * kLegacy3DGainScale) * attenuation);
    left = gain * (x > 0 ? farGain : nearGain);
    right = gain * (x > 0 ? nearGain : farGain);
}
} // namespace detail

SoundBufferPtr SoundBuffer::create(const std::int16_t* data, std::size_t count,
                                   std::uint32_t rate, std::uint8_t channels) {
    if (!data || !count || (channels != 1 && channels != 2) || (count % channels != 0) ||
        !rate || rate > kMaxSourceSampleRate || count > static_cast<std::size_t>(PTRDIFF_MAX - 32)) return {};
    if (count > std::vector<std::int16_t>().max_size()) return {};

    try {
        auto b = std::shared_ptr<SoundBuffer>(new SoundBuffer());
        b->samples_.assign(data, data + count);
        b->sampleRate_ = rate;
        b->channels_ = channels;
        return b;
    } catch (const std::bad_alloc&) {
        return {};
    } catch (const std::length_error&) {
        return {};
    }
}

float softLimitSample(float x) noexcept {
    if (!std::isfinite(x)) return 0;
    const float a = std::fabs(x);
    if (a <= 0.8f) return x;
    return std::copysign(0.8f + 0.2f * std::tanh((a - 0.8f) * 5.0f), x);
}

void computeSpatialGains(const ListenerState& l, const Vec3& p, float volume, bool spatial,
                         float& left, float& right, SpatialMode mode) noexcept {
    AudioConfig defaults{};
    defaults.spatialMode = mode;
    detail::ListenerBasis basis;
    if (std::isfinite(l.yawRadians) && std::isfinite(l.pitchRadians)) {
        basis.cosYaw = std::cos(l.yawRadians);
        basis.sinYaw = std::sin(l.yawRadians);
        basis.cosPitch = std::cos(l.pitchRadians);
        basis.sinPitch = std::sin(l.pitchRadians);
    } else {
        basis.cosYaw = basis.sinYaw = basis.cosPitch = basis.sinPitch =
            std::numeric_limits<float>::quiet_NaN();
    }
    float unusedDistance = 0;
    detail::computeSpatialInternal(l, basis, p, volume, spatial, left, right, unusedDistance, defaults);
}
} // namespace audio