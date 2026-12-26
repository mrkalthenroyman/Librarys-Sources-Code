/* Property tests for miniaudio's format and channel converters. Build with -fsanitize=undefined,float-cast-overflow to catch UB on special float values. */
#define _GNU_SOURCE
#include "miniaudio.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_fails = 0, g_checks = 0;
#define CHECK(cond, ...) do { g_checks++; if (!(cond)) { g_fails++; printf("  FAIL (line %d): ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static ma_int32 s24_get(const ma_uint8* p) { ma_int32 v = (ma_int32)p[0] | ((ma_int32)p[1] << 8) | ((ma_int32)p[2] << 16); if (v & 0x800000) v |= ~0xFFFFFF; return v; }

static void test_round_trips(void)
{
    ma_uint32 i; ma_int16* s16 = (ma_int16*)malloc(65536*2); float* f = (float*)malloc(65536*4); ma_int16* back = (ma_int16*)malloc(65536*2); ma_uint8 u8[256], u8b[256]; float fu[256]; int bad = 0;
    printf("[format round trips]\n");
    for (i = 0; i < 65536; i++) s16[i] = (ma_int16)(i - 32768);
    ma_pcm_convert(f, ma_format_f32, s16, ma_format_s16, 65536, ma_dither_mode_none); ma_pcm_convert(back, ma_format_s16, f, ma_format_f32, 65536, ma_dither_mode_none);
    for (i = 0; i < 65536; i++) if (back[i] != s16[i]) bad++;
    {   int maxd = 0; double sum = 0; for (i = 0; i < 65536; i++) { int d = abs((int)back[i] - (int)s16[i]); if (d > maxd) maxd = d; sum += d; }
        printf("  s16 -> f32 -> s16: %d of 65536 values change, max difference %d LSB, mean %.4f LSB (upstream scales by 32768 in, 32767 out)\n", bad, maxd, sum/65536.0);
        CHECK(maxd <= 1, "s16 round trip error exceeds 1 LSB (%d)", maxd); }
    { float lo = f[0], hi = f[65535]; printf("  s16 -> f32 range: [%.8f, %.8f]\n", lo, hi); CHECK(lo >= -1.0f && hi <= 1.0f, "f32 range exceeded"); }
    for (i = 0; i < 256; i++) u8[i] = (ma_uint8)i;
    ma_pcm_convert(fu, ma_format_f32, u8, ma_format_u8, 256, ma_dither_mode_none); ma_pcm_convert(u8b, ma_format_u8, fu, ma_format_f32, 256, ma_dither_mode_none);
    { int maxd = 0; bad = 0; for (i = 0; i < 256; i++) { int d = abs((int)u8b[i] - (int)u8[i]); if (d) bad++; if (d > maxd) maxd = d; } printf("  u8 -> f32 -> u8: %d of 256 values change, max difference %d LSB\n", bad, maxd); CHECK(maxd <= 1, "u8 round trip error exceeds 1 LSB (%d)", maxd); }
    {   /* s24: every 4097th value of the full range. */
        ma_uint32 n = 0, k; static ma_uint8 s24[3*4096]; static float f24[4096]; static ma_uint8 s24b[3*4096]; bad = 0;
        for (k = 0; k < 4096; k++) { ma_int32 v = -8388608 + (ma_int32)(k*4097); if (v > 8388607) v = 8388607; s24[3*k] = (ma_uint8)v; s24[3*k+1] = (ma_uint8)(v >> 8); s24[3*k+2] = (ma_uint8)(v >> 16); n++; }
        ma_pcm_convert(f24, ma_format_f32, s24, ma_format_s24, n, ma_dither_mode_none); ma_pcm_convert(s24b, ma_format_s24, f24, ma_format_f32, n, ma_dither_mode_none);
        for (k = 0; k < n; k++) { ma_int32 a = s24_get(s24 + 3*k), b = s24_get(s24b + 3*k); if (abs(a - b) > 1) bad++; }
        CHECK(bad == 0, "s24 -> f32 -> s24 differs by more than 1 LSB for %d values (f32 has 24 bits of mantissa)", bad);
    }
    {   /* s32 -> f32 -> s32: f32 cannot hold 32 bits, error must stay below 2^-23 relative. */
        ma_int32 v[7] = { 0, 1, -1, 2147483647, -2147483647 - 1, 1073741824, -123456789 }, b[7]; float t[7]; int k; double worst = 0;
        ma_pcm_convert(t, ma_format_f32, v, ma_format_s32, 7, ma_dither_mode_none); ma_pcm_convert(b, ma_format_s32, t, ma_format_f32, 7, ma_dither_mode_none);
        for (k = 0; k < 7; k++) { double e = fabs((double)v[k] - (double)b[k]); if (e > worst) worst = e; }
        printf("  s32 -> f32 -> s32 worst absolute error %.0f (of 2^31)\n", worst); CHECK(worst <= 256.0, "s32 round trip error too large: %.0f", worst);
    }
    free(s16); free(f); free(back);
}

static void test_special_float_values(void)
{
    float in[] = { NAN, INFINITY, -INFINITY, 1e30f, -1e30f, 1.0f, -1.0f, 1.0000001f, -1.0000001f, 0.0f, -0.0f, 3e-10f, 2.0f, -2.0f, 3.4e38f, -3.4e38f };
    const int N = (int)(sizeof(in)/sizeof(in[0])); ma_int16 o16[16]; ma_int32 o32[16]; ma_uint8 o8[16]; ma_uint8 o24[16*3]; int i, f;
    ma_format fmts[4] = { ma_format_s16, ma_format_s24, ma_format_s32, ma_format_u8 }; const char* names[4] = { "s16", "s24", "s32", "u8" };
    printf("[f32 -> integer with NaN, Inf, huge and out-of-range values (run under float-cast-overflow)]\n");
    for (f = 0; f < 4; f++) {
        ma_dither_mode dm; for (dm = ma_dither_mode_none; dm <= ma_dither_mode_triangle; dm = (ma_dither_mode)(dm + 1)) {
            void* out = (f == 0) ? (void*)o16 : (f == 1) ? (void*)o24 : (f == 2) ? (void*)o32 : (void*)o8;
            ma_pcm_convert(out, fmts[f], in, ma_format_f32, (ma_uint64)N, dm);
            if (dm == ma_dither_mode_none) {
                /* Finite out-of-range values must clamp, never wrap. */
                for (i = 3; i < N; i++) {
                    if (!isfinite(in[i])) continue;
                    if (f == 0) { ma_int16 v = o16[i]; if (in[i] > 1.0f) CHECK(v >= 32766, "s16: %g -> %d", in[i], v); if (in[i] < -1.0f) CHECK(v <= -32767, "s16: %g -> %d", in[i], v); }
                    if (f == 2) { ma_int32 v = o32[i]; if (in[i] > 1.0f) CHECK(v >= 2147483000, "s32: %g -> %d", in[i], v); if (in[i] < -1.0f) CHECK(v <= -2147483000, "s32: %g -> %d", in[i], v); }
                    if (f == 3) { ma_uint8 v = o8[i]; if (in[i] > 1.0f) CHECK(v >= 254, "u8: %g -> %u", in[i], v); if (in[i] < -1.0f) CHECK(v <= 1, "u8: %g -> %u", in[i], v); }
                    if (f == 1) { ma_int32 v = s24_get(o24 + 3*i); if (in[i] > 1.0f) CHECK(v >= 8388606, "s24: %g -> %d", in[i], v); if (in[i] < -1.0f) CHECK(v <= -8388607, "s24: %g -> %d", in[i], v); }
                }
            }
        }
        printf("  %s: converted without trapping\n", names[f]);
    }
}

static void test_channels(void)
{
    ma_channel mapM[1], mapS[2], map51[6]; ma_channel_converter_config cc; ma_channel_converter conv; float in[2000], out[4000], back[2000]; int i; double worst;
    printf("[channel conversion]\n");
    ma_channel_map_init_standard(ma_standard_channel_map_default, mapM, 1, 1); ma_channel_map_init_standard(ma_standard_channel_map_default, mapS, 2, 2); ma_channel_map_init_standard(ma_standard_channel_map_default, map51, 6, 6);
    for (i = 0; i < 2000; i++) in[i] = sinf((float)i*0.01f);
    cc = ma_channel_converter_config_init(ma_format_f32, 1, mapM, 2, mapS, ma_channel_mix_mode_default);
    CHECK(ma_channel_converter_init(&cc, NULL, &conv) == MA_SUCCESS, "mono->stereo init");
    ma_channel_converter_process_pcm_frames(&conv, out, in, 2000); worst = 0; for (i = 0; i < 2000; i++) { worst = fmax(worst, fabs(out[2*i] - in[i])); worst = fmax(worst, fabs(out[2*i+1] - in[i])); }
    CHECK(worst < 1e-6, "mono->stereo is not a plain duplicate (%.2e)", worst); ma_channel_converter_uninit(&conv, NULL);
    cc = ma_channel_converter_config_init(ma_format_f32, 2, mapS, 1, mapM, ma_channel_mix_mode_default); ma_channel_converter_init(&cc, NULL, &conv);
    ma_channel_converter_process_pcm_frames(&conv, back, out, 2000); worst = 0; for (i = 0; i < 2000; i++) worst = fmax(worst, fabs(back[i] - in[i]));
    printf("  mono -> stereo -> mono worst error %.2e\n", worst); CHECK(worst < 1e-5, "mono->stereo->mono not identity (%.2e)", worst); ma_channel_converter_uninit(&conv, NULL);
    {   /* 5.1 -> stereo: a full-scale signal on all channels must not clip wildly, and silence stays silent. */
        static float in6[6*500], o2[2*500]; double peak = 0; int k;
        for (k = 0; k < 6*500; k++) in6[k] = 0.5f;
        cc = ma_channel_converter_config_init(ma_format_f32, 6, map51, 2, mapS, ma_channel_mix_mode_default); CHECK(ma_channel_converter_init(&cc, NULL, &conv) == MA_SUCCESS, "5.1->stereo init");
        ma_channel_converter_process_pcm_frames(&conv, o2, in6, 500); for (k = 0; k < 1000; k++) peak = fmax(peak, fabs(o2[k]));
        printf("  5.1 (all channels 0.5) -> stereo peak %.3f\n", peak); CHECK(isfinite(peak) && peak > 0.2 && peak < 3.0, "5.1 downmix level implausible: %.3f", peak);
        memset(in6, 0, sizeof(in6)); ma_channel_converter_process_pcm_frames(&conv, o2, in6, 500); for (k = 0; k < 1000; k++) CHECK(o2[k] == 0.0f, "silence became non-silence"); ma_channel_converter_uninit(&conv, NULL);
    }
}

static void test_misc(void)
{
    float a[8], b[8]; ma_int16 s[8]; int i; printf("[interleave, volume, clip helpers]\n");
    { float L[4] = { 1, 2, 3, 4 }, R[4] = { 5, 6, 7, 8 }; const void* planar[2]; float inter[8], d0[4], d1[4]; void* outp[2]; planar[0] = L; planar[1] = R; outp[0] = d0; outp[1] = d1;
      ma_interleave_pcm_frames(ma_format_f32, 2, 4, planar, inter); ma_deinterleave_pcm_frames(ma_format_f32, 2, 4, inter, outp);
      CHECK(memcmp(d0, L, sizeof(L)) == 0 && memcmp(d1, R, sizeof(R)) == 0 && inter[0] == 1 && inter[1] == 5 && inter[6] == 4 && inter[7] == 8, "interleave/deinterleave"); }
    for (i = 0; i < 8; i++) a[i] = (float)(i - 4)*0.4f;
    ma_copy_and_apply_volume_factor_f32(b, a, 8, 0.5f); for (i = 0; i < 8; i++) CHECK(fabsf(b[i] - a[i]*0.5f) < 1e-7f, "volume factor");
    {   ma_int32 src[8]; for (i = 0; i < 8; i++) src[i] = (ma_int32)((i - 4)*7000);      /* The source of the s16 variant is the wider, not-yet-clipped ma_int32 form. */
        ma_copy_and_apply_volume_and_clip_pcm_frames(s, src, 4, ma_format_s16, 2, 2.0f);       /* frames, format, channels, volume */
        for (i = 0; i < 8; i++) { int e = src[i]*2; if (e > 32767) e = 32767; if (e < -32768) e = -32768; CHECK(abs((int)s[i] - e) <= 1, "volume+clip at %d: %d vs %d", i, s[i], e); } }
}

int main(void) { test_round_trips(); test_special_float_values(); test_channels(); test_misc(); printf("\n%d checks, %d failed: %s\n", g_checks, g_fails, g_fails ? "FAIL" : "PASS"); return g_fails != 0; }
