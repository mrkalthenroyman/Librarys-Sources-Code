/* Tests for ext/ma_ext_resampler.h. Run with MEASURE=1 to print the tables without asserting thresholds. */
#define _GNU_SOURCE
#include "miniaudio.h"
#include "ma_ext_resampler.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int g_fails = 0, g_checks = 0;
#define CHECK(cond, ...) do { g_checks++; if (!(cond)) { g_fails++; printf("  FAIL (line %d): ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
#define PI 3.14159265358979323846

static ma_ext_resampler_config g_ext[3];
static const char* kQ[4] = { "fast", "good", "best", "linear(stock)" };

static void make_config(ma_resampler_config* rc, ma_format fmt, ma_uint32 ch, ma_uint32 rin, ma_uint32 rout, int q)
{
    if (q < 0) { *rc = ma_resampler_config_init(fmt, ch, rin, rout, ma_resample_algorithm_linear); return; }
    *rc = ma_resampler_config_init(fmt, ch, rin, rout, ma_resample_algorithm_custom);
    rc->pBackendVTable = ma_ext_resampler_get_vtable();
    rc->pBackendUserData = &g_ext[q];
}

/* Resample the whole buffer, feeding/draining in the given chunk patterns. Returns output frames produced. */
static ma_uint64 run(const float* in, ma_uint64 nIn, ma_uint32 ch, ma_uint32 rin, ma_uint32 rout, int q, const ma_uint32* inChunks, int ni, const ma_uint32* outChunks, int no, float* out, ma_uint64 outCap)
{
    ma_resampler rs; ma_resampler_config rc; ma_uint64 consumed = 0, produced = 0; int a = 0, b = 0;
    make_config(&rc, ma_format_f32, ch, rin, rout, q);
    if (ma_resampler_init(&rc, NULL, &rs) != MA_SUCCESS) { printf("  resampler init failed\n"); exit(2); }
    for (;;) {
        ma_uint64 ci = inChunks[a++ % ni], co = outChunks[b++ % no], ri, ro;
        if (ci > nIn - consumed) ci = nIn - consumed;
        if (co > outCap - produced) co = outCap - produced;
        ri = ci; ro = co;
        ma_resampler_process_pcm_frames(&rs, in + consumed*ch, &ri, out + produced*ch, &ro);
        consumed += ri; produced += ro;
        if (ri == 0 && ro == 0 && (consumed >= nIn || produced >= outCap)) break;
        if (ri == 0 && ro == 0 && ci == 0) break;
        if (a > 100000000) break;
    }
    ma_resampler_uninit(&rs, NULL);
    return produced;
}

static const ma_uint32 BIG[] = { 100000000u };

/* Least-squares sine fit at frequency f. Returns amplitude; *pResidualRms receives rms of (y - fit). */
static double fit_sine(const float* y, ma_uint32 ch, ma_uint64 k0, ma_uint64 k1, double f, double rate, double* pResidualRms)
{
    double Sss = 0, Scc = 0, Ssc = 0, Sys = 0, Syc = 0, A, B, det, res = 0; ma_uint64 k;
    for (k = k0; k < k1; k++) { double ph = 2*PI*f*(double)k/rate, s = sin(ph), c = cos(ph), v = y[k*ch];
        Sss += s*s; Scc += c*c; Ssc += s*c; Sys += v*s; Syc += v*c; }
    det = Sss*Scc - Ssc*Ssc; A = (Sys*Scc - Syc*Ssc)/det; B = (Syc*Sss - Sys*Ssc)/det;
    if (pResidualRms) { for (k = k0; k < k1; k++) { double ph = 2*PI*f*(double)k/rate, v = y[k*ch] - (A*sin(ph) + B*cos(ph)); res += v*v; } *pResidualRms = sqrt(res/(double)(k1 - k0)); }
    return sqrt(A*A + B*B);
}

static void gen_sine(float* x, ma_uint64 n, ma_uint32 ch, double f, double rate, double amp)
{ ma_uint64 i; ma_uint32 c; for (i = 0; i < n; i++) for (c = 0; c < ch; c++) x[i*ch + c] = (float)(amp*sin(2*PI*f*(double)i/rate)); }

static double db(double x) { return 20.0*log10(x > 1e-30 ? x : 1e-30); }
static int g_measure = 0;

static void test_quality(void)
{
    struct { ma_uint32 rin, rout; } pairs[] = { { 44100, 48000 }, { 48000, 44100 }, { 96000, 48000 }, { 22050, 48000 }, { 48000, 8000 } };
    int pi, q;
    printf("[passband: gain error (dB) and signal-to-distortion (dB) of a tone]\n");
    for (pi = 0; pi < 5; pi++) {
        ma_uint32 rin = pairs[pi].rin, rout = pairs[pi].rout; double nyq = (double)(rin < rout ? rin : rout)/2.0;
        double fr[] = { 0.02, 0.2, 0.5, 0.7, 0.8, 0.9 }; int fi;
        printf("  %u -> %u Hz (limiting Nyquist %.0f Hz)\n", rin, rout, nyq);
        for (q = 2; q >= -1; q--) {
            printf("    %-14s", kQ[q < 0 ? 3 : q]);
            for (fi = 0; fi < 6; fi++) {
                double f = fr[fi]*nyq; ma_uint64 nIn = rin*2, cap = (ma_uint64)((double)nIn*rout/rin) + 64, produced; float* x = (float*)malloc(sizeof(float)*nIn); float* y = (float*)malloc(sizeof(float)*cap);
                double resid, amp, nfrom = 0.1;
                gen_sine(x, nIn, 1, f, rin, 0.5);
                produced = run(x, nIn, 1, rin, rout, q, BIG, 1, BIG, 1, y, cap);
                amp = fit_sine(y, 1, (ma_uint64)(nfrom*rout), produced - (ma_uint64)(nfrom*rout), f, rout, &resid);
                printf("  %.0f%%: %+.4f/%5.1f", fr[fi]*100, db(amp/0.5), db(0.5/sqrt(2.0)/ (resid > 1e-12 ? resid : 1e-12)));
                if (!g_measure && q >= 0) {
                    /* Flat range and distortion floor per quality (measured: see README), with margin. */
                    double flatTo = (q == 0) ? 0.5 : (q == 1) ? 0.7 : 0.8;
                    double sdrMin = (q == 0) ? 65.0 : (q == 1) ? 90.0 : 115.0;
                    double sdr = db(0.5/sqrt(2.0)/(resid > 1e-12 ? resid : 1e-12));
                    if (fr[fi] <= flatTo + 1e-9) {
                        CHECK(fabs(db(amp/0.5)) < 0.01 + (q == 0 ? 0.04 : 0.0), "%s %u->%u f=%.0f: gain error %.4f dB", kQ[q], rin, rout, f, db(amp/0.5));
                        CHECK(sdr > sdrMin, "%s %u->%u f=%.0f: signal-to-distortion %.1f dB (need > %.0f)", kQ[q], rin, rout, f, sdr, sdrMin);
                    }
                }
                free(x); free(y);
            }
            printf("\n");
        }
    }
}

static void test_alias(void)
{
    /* Tones above the output Nyquist must be rejected, not folded back into the audible band. */
    struct { ma_uint32 rin, rout; double f; } cases[] = { { 48000, 44100, 23000 }, { 96000, 44100, 30000 }, { 96000, 48000, 28000 }, { 48000, 8000, 5000 } };
    int ci, q;
    printf("[alias rejection: folded tone level relative to the input tone (dB, lower is better)]\n");
    for (ci = 0; ci < 4; ci++) {
        ma_uint32 rin = cases[ci].rin, rout = cases[ci].rout; double f = cases[ci].f, fold = fabs(f - rout*floor(f/rout + 0.5));
        printf("  %u -> %u, tone %.0f Hz (folds to %.0f Hz)\n", rin, rout, f, fold);
        for (q = 2; q >= -1; q--) {
            ma_uint64 nIn = rin*2, cap = (ma_uint64)((double)nIn*rout/rin) + 64, produced; float* x = (float*)malloc(sizeof(float)*nIn); float* y = (float*)malloc(sizeof(float)*cap);
            double a; gen_sine(x, nIn, 1, f, rin, 0.5);
            produced = run(x, nIn, 1, rin, rout, q, BIG, 1, BIG, 1, y, cap);
            a = fit_sine(y, 1, (ma_uint64)(0.1*rout), produced - (ma_uint64)(0.1*rout), fold, rout, NULL);
            printf("    %-14s %7.1f dB\n", kQ[q < 0 ? 3 : q], db(a/0.5));
            if (!g_measure && q >= 0) {
                if (ci == 0) { if (q == 2) CHECK(db(a/0.5) < -45, "best near-Nyquist alias %.1f dB", db(a/0.5)); }   /* Tone only 4%% above Nyquist: inside the transition band, informational for fast/good. */
                else { double need = (q == 0) ? -60 : (q == 1) ? -90 : -100; CHECK(db(a/0.5) < need, "%s %u->%u alias at %.0f Hz: %.1f dB (need < %.0f)", kQ[q], rin, rout, fold, db(a/0.5), need); }
            }
            free(x); free(y);
        }
    }
    {   /* Imaging when upsampling: 10 kHz at 44.1k -> 48k. The first image (34.1 kHz) folds to 13.9 kHz at 48k. */
        ma_uint32 rin = 44100, rout = 48000; ma_uint64 nIn = rin*2, cap = nIn*rout/rin + 64, produced; float* x = (float*)malloc(sizeof(float)*nIn); float* y = (float*)malloc(sizeof(float)*cap);
        double img = 48000.0 - 34100.0, a; gen_sine(x, nIn, 1, 10000, rin, 0.5);
        printf("  imaging, 10 kHz tone 44.1k -> 48k (image folds to %.0f Hz)\n", img);
        for (q = 2; q >= -1; q--) { produced = run(x, nIn, 1, rin, rout, q, BIG, 1, BIG, 1, y, cap);
            a = fit_sine(y, 1, 4800, produced - 4800, img, rout, NULL); printf("    %-14s %7.1f dB\n", kQ[q < 0 ? 3 : q], db(a/0.5));
            if (!g_measure && q >= 0) { double need = (q == 0) ? -70 : (q == 1) ? -80 : -90; CHECK(db(a/0.5) < need, "%s imaging %.1f dB", kQ[q], db(a/0.5)); } }
        free(x); free(y);
    }
}

static void test_exactness(void)
{
    int q; printf("[exact timeline, counts, chunking, pass-through]\n");
    for (q = 0; q < 3; q++) {
        /* Output count equals the prediction and matches ratio with no drift over a long run. */
        ma_resampler rs; ma_resampler_config rc; ma_uint64 N = 10000000ULL, expected = 0, need = 0; float* dummy = NULL;
        make_config(&rc, ma_format_f32, 1, 44100, 48000, q);
        ma_resampler_init(&rc, NULL, &rs);
        ma_resampler_get_expected_output_frame_count(&rs, N, &expected);
        ma_resampler_get_required_input_frame_count(&rs, expected, &need);
        { ma_uint64 ideal = N*48000/44100, lat = ma_resampler_get_input_latency(&rs);
          printf("  %-6s 10M frames 44100->48000: expected out=%llu (ideal %llu, lookahead %llu in), required in for that=%llu\n", kQ[q], (unsigned long long)expected, (unsigned long long)ideal, (unsigned long long)lat, (unsigned long long)need);
          CHECK(expected <= ideal && ideal - expected <= lat*48000/44100 + 2, "%s: count drifts (%llu vs %llu)", kQ[q], (unsigned long long)expected, (unsigned long long)ideal);
          CHECK(need <= N && need + 2 >= N - lat, "%s: required/expected inconsistent (%llu for %llu)", kQ[q], (unsigned long long)need, (unsigned long long)expected); }
        ma_resampler_uninit(&rs, NULL); (void)dummy;
    }
    {   /* Actually run 20 M frames in odd chunks and compare the produced count with the closed form. */
        #ifdef EXT_TEST_QUICK
        const ma_uint64 N = 2000000ULL;      /* Emulated architectures are 20x slower. */
#else
        const ma_uint64 N = 20000000ULL;
#endif
        ma_resampler rs; ma_resampler_config rc; ma_uint64 consumed = 0, produced = 0, predicted = 0; static float in[4096], out[8192]; unsigned seed = 7;
        make_config(&rc, ma_format_f32, 1, 44100, 48000, 1); ma_resampler_init(&rc, NULL, &rs);
        ma_resampler_get_expected_output_frame_count(&rs, N, &predicted);
        while (consumed < N) { seed = seed*1664525u + 1013904223u; { ma_uint64 ci = 1 + (seed >> 8) % 4096, co = 1 + (seed >> 12) % 8192, ri, ro; if (ci > N - consumed) ci = N - consumed; ri = ci; ro = co; memset(in, 0, sizeof(in));
            ma_resampler_process_pcm_frames(&rs, in, &ri, out, &ro); consumed += ri; produced += ro; if (ri == 0 && ro == 0) break; } }
        printf("  %llu frames in random chunks: produced %llu, predicted %llu\n", (unsigned long long)N, (unsigned long long)produced, (unsigned long long)predicted);
        CHECK(produced == predicted, "chunked run disagrees with prediction (%llu vs %llu)", (unsigned long long)produced, (unsigned long long)predicted);
        ma_resampler_uninit(&rs, NULL);
    }
    {   /* Chunk independence: bit-identical output for arbitrary input/output chunking. */
        ma_uint64 nIn = 96000, cap = 120000, a, b; float* x = (float*)malloc(sizeof(float)*nIn*2); float* y1 = (float*)calloc(cap*2, sizeof(float)); float* y2 = (float*)calloc(cap*2, sizeof(float));
        const ma_uint32 ci[] = { 1, 7, 480, 3, 1000, 64, 2, 5000 }, co[] = { 480, 1, 33, 1024, 2, 7, 100 };
        ma_uint64 i; unsigned s = 3; for (i = 0; i < nIn*2; i++) { s = s*1664525u + 1013904223u; x[i] = ((float)((s >> 8) & 0xFFFF)/32768.0f - 1.0f)*0.7f; }
        for (q = 0; q < 3; q++) {
            a = run(x, nIn, 2, 44100, 48000, q, BIG, 1, BIG, 1, y1, cap); b = run(x, nIn, 2, 44100, 48000, q, ci, 8, co, 7, y2, cap);
            CHECK(a == b && memcmp(y1, y2, a*2*sizeof(float)) == 0, "%s: output depends on chunking (%llu vs %llu frames)", kQ[q], (unsigned long long)a, (unsigned long long)b);
        }
        free(x); free(y1); free(y2);
    }
    {   /* Equal rates: exact pass-through, zero latency. */
        ma_uint64 n = 10000, i, got; float x[10000*2], y[10000*2]; unsigned s = 9; ma_resampler rs; ma_resampler_config rc;
        for (i = 0; i < n*2; i++) { s = s*1664525u + 1013904223u; x[i] = (float)((s >> 8) & 0xFFFF)/32768.0f - 1.0f; }
        got = run(x, n, 2, 48000, 48000, 1, BIG, 1, BIG, 1, y, n);
        make_config(&rc, ma_format_f32, 2, 48000, 48000, 1); ma_resampler_init(&rc, NULL, &rs);
        CHECK(got == n && memcmp(x, y, n*2*sizeof(float)) == 0, "equal rates are not a bit-exact pass-through");
        CHECK(ma_resampler_get_input_latency(&rs) == 0 && ma_resampler_get_output_latency(&rs) == 0, "equal rates should report zero latency");
        ma_resampler_uninit(&rs, NULL);
    }
    {   /* Zero phase: an impulse stays at the same point in time. */
        ma_uint64 nIn = 4000, cap = 5000, produced, i, peak = 0; float* x = (float*)calloc(nIn, sizeof(float)); float* y = (float*)calloc(cap, sizeof(float)); float m = 0;
        x[1000] = 1.0f;
        for (q = 0; q < 3; q++) { produced = run(x, nIn, 1, 44100, 48000, q, BIG, 1, BIG, 1, y, cap); m = 0; for (i = 0; i < produced; i++) if (fabsf(y[i]) > m) { m = fabsf(y[i]); peak = i; }
            printf("  %-6s impulse at 1000 @44.1k -> peak at %llu @48k (ideal %.2f)\n", kQ[q], (unsigned long long)peak, 1000*48000.0/44100.0);
            CHECK(fabs((double)peak - 1000*48000.0/44100.0) <= 1.0, "%s: impulse moved to %llu", kQ[q], (unsigned long long)peak); }
        free(x); free(y);
    }
    {   /* s16 path agrees with f32 path and clamps instead of wrapping. */
        ma_resampler rs; ma_resampler_config rc; ma_uint64 n = 8000, ri, ro, i; ma_int16* xs = (ma_int16*)malloc(n*sizeof(ma_int16)); float* xf = (float*)malloc(n*sizeof(float)); ma_int16* ys = (ma_int16*)malloc(10000*sizeof(ma_int16)); float* yf = (float*)malloc(10000*sizeof(float)); int worst = 0, clampOk = 1;
        for (i = 0; i < n; i++) { xs[i] = (ma_int16)(20000*sin(2*PI*1000*(double)i/44100)); xf[i] = (float)xs[i]/32768.0f; }
        make_config(&rc, ma_format_s16, 1, 44100, 48000, 1); ma_resampler_init(&rc, NULL, &rs); ri = n; ro = 10000; ma_resampler_process_pcm_frames(&rs, xs, &ri, ys, &ro); ma_resampler_uninit(&rs, NULL);
        { ma_uint64 got = run(xf, n, 1, 44100, 48000, 1, BIG, 1, BIG, 1, yf, 10000); CHECK(got == ro, "s16/f32 output counts differ"); for (i = 0; i < ro; i++) { int d = abs((int)ys[i] - (int)lrintf(yf[i]*32768.0f)); if (d > worst) worst = d; } }
        printf("  s16 vs f32 path: worst difference %d LSB\n", worst); CHECK(worst <= 1, "s16 path differs from f32 by %d LSB", worst);
        for (i = 0; i < n; i++) xs[i] = (i/20 % 2) ? 32767 : -32768;
        make_config(&rc, ma_format_s16, 1, 48000, 44100, 1); ma_resampler_init(&rc, NULL, &rs); ri = n; ro = 10000; ma_resampler_process_pcm_frames(&rs, xs, &ri, ys, &ro); ma_resampler_uninit(&rs, NULL);
        { int mx = -40000, mn = 40000; for (i = 0; i < ro; i++) { if (ys[i] > mx) mx = ys[i]; if (ys[i] < mn) mn = ys[i]; } clampOk = (mx <= 32767 && mn >= -32768 && mx > 30000 && mn < -30000); printf("  full-scale square wave overshoot test: out range [%d, %d]\n", mn, mx); }
        CHECK(clampOk, "s16 overshoot not clamped or signal lost");
        free(xs); free(xf); free(ys); free(yf);
    }
}

static void test_rate_changes(void)
{
    /* Continuously glide the ratio 0.5 -> 2.0 -> 0.5 while resampling a tone; a click shows up as a sample-to-sample jump. */
    int q; printf("[dynamic rate glide: no clicks, no state corruption]\n");
    for (q = 0; q < 3; q++) {
        ma_resampler rs; ma_resampler_config rc; ma_uint64 inPos = 0, nIn = 48000*40ULL; float* x = (float*)malloc(sizeof(float)*nIn); float blockOut[480]; float prev = 0, maxJump = 0, peak = 0; int blk, started = 0; ma_uint64 produced = 0; int nonfinite = 0;
        double amp = 0.5, f = 1000.0, maxRatioSeen = 0;
        gen_sine(x, nIn, 1, f, 48000, amp);
        make_config(&rc, ma_format_f32, 1, 48000, 48000, q); ma_resampler_init(&rc, NULL, &rs);
        for (blk = 0; blk < 3000; blk++) {
            double ph = (double)blk/1500.0*PI, ratio = exp(log(2.0)*cos(ph)*-1.0);   /* 0.5 .. 2.0 */
            ma_uint32 n = (ma_uint32)(ratio*1000000.0 + 0.5); ma_uint64 ri = nIn - inPos, ro = 480; ma_uint64 i;
            if (ratio > maxRatioSeen) maxRatioSeen = ratio;
            ma_resampler_set_rate(&rs, n, 1000000);
            ma_resampler_process_pcm_frames(&rs, x + inPos, &ri, blockOut, &ro); inPos += ri;
            for (i = 0; i < ro; i++) { float v = blockOut[i]; if (!isfinite(v)) nonfinite++; if (blk > 4) { float j = fabsf(v - prev); if (started && j > maxJump) maxJump = j; started = 1; } prev = v; if (fabsf(v) > peak) peak = fabsf(v); }
            produced += ro;
        }
        { double bound = amp*2*PI*f*maxRatioSeen/48000.0;
          printf("  %-6s produced %llu frames, max sample jump %.4f (smooth-signal bound %.4f), peak %.3f\n", kQ[q], (unsigned long long)produced, maxJump, bound, peak);
          CHECK(nonfinite == 0, "%s: non-finite output during glide", kQ[q]);
          CHECK(maxJump <= bound*1.05, "%s: click during glide (jump %.4f > %.4f)", kQ[q], maxJump, bound*1.05);
          CHECK(peak < 0.55, "%s: amplitude changed during glide (peak %.3f)", kQ[q], peak); }
        ma_resampler_uninit(&rs, NULL); free(x);
    }
    {   /* Ratios above the configured maximum are rejected cleanly, not applied. */
        ma_resampler rs; ma_resampler_config rc; make_config(&rc, ma_format_f32, 1, 48000, 48000, 1); ma_resampler_init(&rc, NULL, &rs);
        CHECK(ma_resampler_set_rate(&rs, 48000*9, 48000) != MA_SUCCESS, "ratio above maxRatio was accepted");
        CHECK(ma_resampler_set_rate(&rs, 48000*8, 48000) == MA_SUCCESS, "ratio equal to maxRatio was rejected");
        ma_resampler_uninit(&rs, NULL);
    }
}

static void test_denominator_change(void)
{
    /* Changing the rate to an equivalent ratio over a different denominator must not move the stream position. */
    int q; printf("[position is preserved when the rate denominator changes]\n");
    for (q = 0; q < 3; q++) {
        ma_uint64 nIn = 60000, cap = 80000; float* x = (float*)malloc(sizeof(float)*nIn); float* a = (float*)calloc(cap, sizeof(float)); float* b = (float*)calloc(cap, sizeof(float)); float* c = (float*)calloc(cap, sizeof(float));
        ma_uint64 i, pa = 0, pb = 0, pc = 0, ia = 0, ib = 0, ic = 0; ma_resampler ra, rb, rc2; ma_resampler_config cfg; int blk; double worst2x = 0, worstOdd = 0; unsigned s = 5;
        for (i = 0; i < nIn; i++) { s = s*1664525u + 1013904223u; x[i] = 0.6f*((float)((s >> 8) & 0xFFFF)/32768.0f - 1.0f); }
        make_config(&cfg, ma_format_f32, 1, 48000, 44100, q);
        ma_resampler_init(&cfg, NULL, &ra); ma_resampler_init(&cfg, NULL, &rb); ma_resampler_init(&cfg, NULL, &rc2);
        for (blk = 0; blk < 200 && (ia < nIn || ib < nIn || ic < nIn); blk++) {
            ma_uint64 ri, ro;
            ri = nIn - ia; ro = 333; ma_resampler_process_pcm_frames(&ra, x + ia, &ri, a + pa, &ro); ia += ri; pa += ro;
            if (blk & 1) ma_resampler_set_rate(&rb, 96000, 88200); else ma_resampler_set_rate(&rb, 48000, 44100);              /* exact 2x denominator */
            ri = nIn - ib; ro = 333; ma_resampler_process_pcm_frames(&rb, x + ib, &ri, b + pb, &ro); ib += ri; pb += ro;
            if (blk & 1) ma_resampler_set_rate(&rc2, 160000, 147000); else ma_resampler_set_rate(&rc2, 48000, 44100);          /* same ratio, rounding needed */
            ri = nIn - ic; ro = 333; ma_resampler_process_pcm_frames(&rc2, x + ic, &ri, c + pc, &ro); ic += ri; pc += ro;
        }
        { ma_uint64 n = pa < pb ? pa : pb; if (pc < n) n = pc; for (i = 0; i < n; i++) { double d1 = fabs((double)a[i] - b[i]), d2 = fabs((double)a[i] - c[i]); if (d1 > worst2x) worst2x = d1; if (d2 > worstOdd) worstOdd = d2; }
          printf("  %-6s compared %llu frames: 2x denominator max diff %.2e, odd denominator max diff %.2e\n", kQ[q], (unsigned long long)n, worst2x, worstOdd);
          CHECK(pa == pb && pa == pc, "%s: output counts differ after denominator changes (%llu %llu %llu)", kQ[q], (unsigned long long)pa, (unsigned long long)pb, (unsigned long long)pc);
          CHECK(worst2x == 0.0, "%s: exact 2x denominator change moved the stream (max diff %.2e)", kQ[q], worst2x);
          CHECK(worstOdd < 2e-3, "%s: denominator change with rounding moved the stream (max diff %.2e)", kQ[q], worstOdd); }
        ma_resampler_uninit(&ra, NULL); ma_resampler_uninit(&rb, NULL); ma_resampler_uninit(&rc2, NULL); free(x); free(a); free(b); free(c);
    }
}

static void test_rate_ratio_precision(void)
{
    /* ma_resampler_set_rate_ratio (used by the engine for pitch and doppler) must not quantize the ratio to 1/1000. */
    ma_resampler rs; ma_resampler_config rc; ma_uint64 N = 1000000, out = 0; double ratio = 1.0004;
    printf("[ma_resampler_set_rate_ratio precision (stock linear resampler)]\n");
    rc = ma_resampler_config_init(ma_format_f32, 1, 48000, 48000, ma_resample_algorithm_linear); ma_resampler_init(&rc, NULL, &rs);
    ma_resampler_set_rate_ratio(&rs, (float)ratio);
    ma_resampler_get_expected_output_frame_count(&rs, N, &out);
    printf("  ratio %.4f over %llu input frames: expected output %llu (ideal %.1f)\n", ratio, (unsigned long long)N, (unsigned long long)out, (double)N/ratio);
    CHECK(fabs((double)out - (double)N/ratio) < 20.0, "pitch ratio was quantized: output %llu vs ideal %.1f", (unsigned long long)out, (double)N/ratio);
    CHECK(ma_resampler_set_rate_ratio(&rs, 1.0e7f) != MA_SUCCESS, "absurdly large ratio was accepted");   /* Used to be float->uint overflow (undefined behavior). */
    CHECK(ma_resampler_set_rate_ratio(&rs, 1.0e-9f) != MA_SUCCESS, "absurdly small ratio was accepted");
    CHECK(ma_resampler_set_rate_ratio(&rs, 1.0f) == MA_SUCCESS, "ratio 1.0 rejected");
    ma_resampler_uninit(&rs, NULL);
}

static int g_backendCalls = 0;
static ma_resampling_backend_vtable g_counting;
static ma_result counting_process(void* u, ma_resampling_backend* b, const void* in, ma_uint64* ci, void* out, ma_uint64* co) { g_backendCalls++; return ma_ext_resampler_get_vtable()->onProcess(u, b, in, ci, out, co); }

static void test_integration(void)
{
    printf("[integration: ma_data_converter and the engine's pitch/doppler path]\n");
    g_counting = *ma_ext_resampler_get_vtable(); g_counting.onProcess = counting_process;
    {   /* Data converter: s16 stereo 44.1k -> f32 mono 48k. */
        ma_data_converter_config dc = ma_data_converter_config_init(ma_format_s16, ma_format_f32, 2, 1, 44100, 48000); ma_data_converter conv; ma_uint64 n = 44100, i, ri, ro, k0; ma_int16* x = (ma_int16*)malloc(n*2*sizeof(ma_int16)); float* y = (float*)malloc(60000*sizeof(float)); double res, amp;
        dc.resampling.algorithm = ma_resample_algorithm_custom; dc.resampling.pBackendVTable = ma_ext_resampler_get_vtable(); dc.resampling.pBackendUserData = &g_ext[1];
        for (i = 0; i < n; i++) { ma_int16 v = (ma_int16)(16000*sin(2*PI*2000*(double)i/44100)); x[2*i] = v; x[2*i+1] = v; }
        CHECK(ma_data_converter_init(&dc, NULL, &conv) == MA_SUCCESS, "converter init");
        ri = n; ro = 60000; CHECK(ma_data_converter_process_pcm_frames(&conv, x, &ri, y, &ro) == MA_SUCCESS, "converter process");
        k0 = 4800; amp = fit_sine(y, 1, k0, ro - k0, 2000, 48000, &res);
        printf("  data converter s16/2ch/44.1k -> f32/1ch/48k: %llu frames out, tone amplitude %.4f (expect %.4f), residual %.2e\n", (unsigned long long)ro, amp, 16000/32768.0, res);
        CHECK(fabs(amp - 16000/32768.0) < 0.001 && res < 2e-4, "converter output wrong (amp %.4f res %.2e)", amp, res);
        ma_data_converter_uninit(&conv, NULL); free(x); free(y);
    }
    {   /* Engine: pitch and doppler go through ma_resampler, which the engine builds from pitchResampling. */
        ma_engine_config ec = ma_engine_config_init(); ma_engine eng; ma_sound snd; float buf[480*2]; int k, nonfinite = 0; double e = 0;
        ec.noDevice = MA_TRUE; ec.channels = 2; ec.sampleRate = 48000;
        ec.pitchResampling.algorithm = ma_resample_algorithm_custom; ec.pitchResampling.pBackendVTable = &g_counting; ec.pitchResampling.pBackendUserData = &g_ext[1];
        CHECK(ma_engine_init(&ec, &eng) == MA_SUCCESS, "engine init");
        CHECK(ma_sound_init_from_file(&eng, "/tmp/rt/tone.wav", MA_SOUND_FLAG_DECODE | MA_SOUND_FLAG_NO_SPATIALIZATION, NULL, NULL, &snd) == MA_SUCCESS, "sound init");
        ma_sound_set_looping(&snd, MA_TRUE); ma_sound_start(&snd);
        for (k = 0; k < 300; k++) { ma_uint64 got; size_t i; ma_sound_set_pitch(&snd, 1.0f + 0.5f*sinf((float)k*0.05f)); ma_engine_read_pcm_frames(&eng, buf, 480, &got);
            for (i = 0; i < 960; i++) { if (!isfinite(buf[i])) nonfinite++; e += (double)buf[i]*buf[i]; } }
        printf("  engine: 300 blocks with pitch sweeping 0.5-1.5 -> backend process calls %d, output rms %.3f, non-finite %d\n", g_backendCalls, sqrt(e/(300*960)), nonfinite);
        CHECK(g_backendCalls > 0, "engine did not use the custom resampler");
        CHECK(nonfinite == 0 && e > 1.0, "engine output invalid");
        ma_sound_uninit(&snd); ma_engine_uninit(&eng);
    }
}

static void test_speed(void)
{
    int q; ma_uint64 nIn = 44100*20ULL, cap = nIn*48000/44100 + 64; float* x = (float*)malloc(sizeof(float)*nIn*2); float* y = (float*)malloc(sizeof(float)*cap*2);
    printf("[speed: stereo 44.1k -> 48k, 20 s of audio, single thread]\n");
    gen_sine(x, nIn, 2, 1000, 44100, 0.5);
    for (q = 2; q >= -1; q--) { struct timespec a, b; double s; ma_uint64 produced; clock_gettime(CLOCK_MONOTONIC, &a); produced = run(x, nIn, 2, 44100, 48000, q, BIG, 1, BIG, 1, y, cap); clock_gettime(CLOCK_MONOTONIC, &b);
        s = (double)(b.tv_sec - a.tv_sec) + (double)(b.tv_nsec - a.tv_nsec)*1e-9; printf("  %-14s %7.1f x realtime (%llu frames in %.3f s)\n", kQ[q < 0 ? 3 : q], 20.0/s, (unsigned long long)produced, s); }
    free(x); free(y);
}

int main(int argc, char** argv)
{
    int i; g_measure = getenv("MEASURE") != NULL; (void)argc; (void)argv;
    for (i = 0; i < 3; i++) g_ext[i] = ma_ext_resampler_config_init((ma_ext_resampler_quality)i);
    test_quality(); test_alias(); test_exactness(); test_rate_changes(); test_denominator_change(); test_rate_ratio_precision(); test_integration();
    if (getenv("SPEED")) test_speed();
    printf("\n%d checks, %d failed: %s\n", g_checks, g_fails, g_fails ? "FAIL" : "PASS");
    return g_fails != 0;
}
