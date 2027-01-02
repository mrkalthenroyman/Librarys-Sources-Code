/* Tests for ma_ext_binaural_node. Time and level differences are checked against the model's own theory computed independently here. */
#define _GNU_SOURCE
#include "miniaudio.h"
#include "ma_ext_nodes.h"
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int g_fails = 0, g_checks = 0;
#define CHECK(cond, ...) do { g_checks++; if (!(cond)) { g_fails++; printf("  FAIL (line %d): ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
#define PI 3.14159265358979323846
#define DEG (PI/180.0)
#define SR 48000

typedef struct { float az, el; ma_bool32 shadow, elev, back; ma_uint32 inCh; float smoothMs; } cfg_t;
typedef void (*block_cb)(ma_ext_binaural_node* n, int block, void* user);

static cfg_t cfg_default(float az, float el) { cfg_t c; c.az = az; c.el = el; c.shadow = c.elev = c.back = MA_TRUE; c.inCh = 1; c.smoothMs = 20.0f; return c; }
static cfg_t cfg_pure_itd(float az) { cfg_t c = cfg_default(az, 0); c.shadow = c.elev = c.back = MA_FALSE; return c; }

/* in: inCh-interleaved. out: stereo interleaved. Blocks follow the pattern; cb (optional) runs before each block. */
static int render(const cfg_t* c, const float* in, ma_uint64 frames, const ma_uint32* blocks, int nblocks, float* out, block_cb cb, void* user)
{
    ma_node_graph_config gc = ma_node_graph_config_init(2); ma_node_graph graph; ma_audio_buffer buf; ma_data_source_node src; ma_ext_binaural_node bn;
    ma_ext_binaural_node_config bc; ma_uint64 done = 0; int b = 0;
    if (ma_node_graph_init(&gc, NULL, &graph) != MA_SUCCESS) return 0;
    { ma_audio_buffer_config ac = ma_audio_buffer_config_init(ma_format_f32, c->inCh, frames, in, NULL); if (ma_audio_buffer_init(&ac, &buf) != MA_SUCCESS) return 0; }
    { ma_data_source_node_config sc = ma_data_source_node_config_init(&buf); if (ma_data_source_node_init(&graph, &sc, NULL, &src) != MA_SUCCESS) return 0; }
    bc = ma_ext_binaural_node_config_init(c->inCh, SR); bc.azimuth = c->az; bc.elevation = c->el; bc.enableHeadShadow = c->shadow; bc.enableElevationCue = c->elev; bc.enableBackCue = c->back; bc.smoothingMs = c->smoothMs;
    if (ma_ext_binaural_node_init(&graph, &bc, NULL, &bn) != MA_SUCCESS) { printf("  node init failed\n"); return 0; }
    ma_node_attach_output_bus(&src, 0, &bn, 0); ma_node_attach_output_bus(&bn, 0, ma_node_graph_get_endpoint(&graph), 0);
    while (done < frames) {
        ma_uint64 want = blocks[b % nblocks], got = 0; if (want > frames - done) want = frames - done;
        if (cb) cb(&bn, b, user);
        b++;
        if (ma_node_graph_read_pcm_frames(&graph, out + done*2, want, &got) != MA_SUCCESS || got != want) { printf("  graph read failed\n"); return 0; }
        done += got;
    }
    ma_ext_binaural_node_uninit(&bn, NULL); ma_data_source_node_uninit(&src, NULL); ma_audio_buffer_uninit(&buf); ma_node_graph_uninit(&graph, NULL);
    return 1;
}

static const ma_uint32 B480[] = { 480 };
static const ma_uint32 BODD[] = { 1, 7, 64, 1000, 3, 513, 17, 2048, 31 };

static double fit_sine(const float* y, ma_uint32 stride, ma_uint32 chan, ma_uint64 k0, ma_uint64 k1, double f)
{
    double Sss = 0, Scc = 0, Ssc = 0, Sys = 0, Syc = 0, A, B, det; ma_uint64 k;
    for (k = k0; k < k1; k++) { double ph = 2*PI*f*(double)k/SR, s = sin(ph), c = cos(ph), v = y[k*stride + chan]; Sss += s*s; Scc += c*c; Ssc += s*c; Sys += v*s; Syc += v*c; }
    det = Sss*Scc - Ssc*Ssc; A = (Sys*Scc - Syc*Ssc)/det; B = (Syc*Sss - Sys*Ssc)/det; return sqrt(A*A + B*B);
}
static double db(double x) { return 20.0*log10(x > 1e-30 ? x : 1e-30); }
static int all_finite(const float* p, size_t n) { size_t i; for (i = 0; i < n; i++) if (!isfinite(p[i])) return 0; return 1; }

/* ---- independent theory ---- */
static double woodworth_frames(double az_rad, double el_rad)
{
    double x = sin(az_rad)*cos(el_rad), th = asin(x < -1 ? -1 : (x > 1 ? 1 : x)), a = fabs(th);
    return (0.0875/343.0)*(a + sin(a))*SR;
}
static double shadow_alpha(double dirx, double dirz, int ear)
{
    double earAz = 100.0*DEG, ax = ear ? sin(earAz) : -sin(earAz), az = cos(earAz), c = dirx*ax + dirz*az, g;
    c = c > 1 ? 1 : (c < -1 ? -1 : c); g = acos(c)*180.0/PI;
    return 1.05 + 0.95*cos(g/150.0*PI);
}
static double analog_gain(double alpha, double f) { double w = 2*PI*f, tau = 0.0875/343.0*0.5, t = tau*w; return sqrt((1 + alpha*alpha*t*t)/(1 + t*t)); }
static double digital_gain(double alpha, double f)
{
    double tau = 0.0875/343.0*0.5, K = 2.0*SR, tk = tau*K, a0 = 1 + tk, b0 = (1 + alpha*tk)/a0, b1 = (1 - alpha*tk)/a0, a1 = (1 - tk)/a0, w = 2*PI*f/SR;
    double nr = b0 + b1*cos(w), ni = -b1*sin(w), dr = 1 + a1*cos(w), di = -a1*sin(w);
    return sqrt((nr*nr + ni*ni)/(dr*dr + di*di));
}

static void test_itd(void)
{
    double azs[] = { 0, 15, 30, 45, 60, 75, 90, 120, 150, 180, -30, -90 }; unsigned k; ma_uint64 N = 3000, i0 = 1000;
    float* in = (float*)calloc(N, sizeof(float)); float* out = (float*)calloc(N*2, sizeof(float)); double worst = 0;
    printf("[interaural time difference vs. Woodworth model (cues other than delay disabled)]\n");
    in[i0] = 1.0f;
    for (k = 0; k < sizeof(azs)/sizeof(azs[0]); k++) {
        cfg_t c = cfg_pure_itd((float)(azs[k]*DEG)); double m[2], s0[2] = { 0, 0 }, s1[2] = { 0, 0 }, itd, exp_itd; ma_uint64 i; int e;
        CHECK(render(&c, in, N, B480, 1, out, NULL, NULL), "render");
        for (e = 0; e < 2; e++) { for (i = 0; i < N; i++) { double v = out[i*2 + e]; s0[e] += v; s1[e] += (double)i*v; } m[e] = s1[e]/s0[e] - (double)i0; }
        itd = m[0] - m[1];   /* Left later than right means the source is on the right: positive. */
        exp_itd = ((azs[k] > 0 && azs[k] < 180) ? 1.0 : (azs[k] < 0 ? -1.0 : 0.0)) * woodworth_frames(azs[k]*DEG, 0);
        if (azs[k] == 180) exp_itd = 0;
        printf("  az %+5.0f deg: left %.4f right %.4f frames, ITD %+.4f (model %+.4f)\n", azs[k], m[0], m[1], itd, exp_itd);
        if (fabs(itd - exp_itd) > worst) worst = fabs(itd - exp_itd);
        CHECK(fabs(itd - exp_itd) < 0.01, "az %.0f: ITD %.4f vs model %.4f", azs[k], itd, exp_itd);
        CHECK(fabs(fmin(m[0], m[1]) - ma_ext_binaural_node_get_latency_frames(NULL)) < 0.01, "az %.0f: near ear delay %.4f, expected the fixed base latency", azs[k], fmin(m[0], m[1]));
        CHECK(fabs(s0[0] - 1.0) < 1e-6 && fabs(s0[1] - 1.0) < 1e-6, "az %.0f: DC gain of delay path not unity", azs[k]);
    }
    printf("  max |measured - model| = %.5f frames. Max ITD at 90 deg = %.2f frames = %.3f ms\n", worst, woodworth_frames(PI/2, 0), 1000*woodworth_frames(PI/2, 0)/SR);
    free(in); free(out);
}

static void test_ild(void)
{
    ma_uint64 N = SR*2; float* in = (float*)malloc(N*sizeof(float)); float* out = (float*)malloc(N*2*sizeof(float)); double azs[] = { 90, 45, 0, -60 }, fs[] = { 150, 1000, 4000 }; unsigned k, j; ma_uint64 i;
    printf("[interaural level difference vs. head-shadow filter theory (delay-only cues disabled: shadow on, elevation and back off)]\n");
    for (k = 0; k < 4; k++) for (j = 0; j < 3; j++) {
        cfg_t c = cfg_default((float)(azs[k]*DEG), 0); double f = fs[j], dx = sin(azs[k]*DEG), dz = cos(azs[k]*DEG), g[2], dg[2], ag[2]; int e;
        c.elev = c.back = MA_FALSE;
        for (i = 0; i < N; i++) in[i] = (float)(0.5*sin(2*PI*f*(double)i/SR));
        CHECK(render(&c, in, N, B480, 1, out, NULL, NULL), "render");
        for (e = 0; e < 2; e++) { g[e] = fit_sine(out, 2, (ma_uint32)e, SR/4, N - SR/4, f)/0.5; dg[e] = digital_gain(shadow_alpha(dx, dz, e), f); ag[e] = analog_gain(shadow_alpha(dx, dz, e), f); }
        printf("  az %+4.0f, %5.0f Hz: L %+6.2f dB (digital theory %+6.2f, analog %+6.2f)  R %+6.2f dB (%+6.2f, %+6.2f)  ILD(R-L) %+.2f dB\n", azs[k], f, db(g[0]), db(dg[0]), db(ag[0]), db(g[1]), db(dg[1]), db(ag[1]), db(g[1]) - db(g[0]));
        for (e = 0; e < 2; e++) {
            CHECK(fabs(db(g[e]) - db(dg[e])) < 0.03, "az %.0f %.0f Hz ear %d: %.3f dB vs digital filter theory %.3f dB", azs[k], f, e, db(g[e]), db(dg[e]));
            if (f <= 1000) CHECK(fabs(db(g[e]) - db(ag[e])) < 0.35, "az %.0f %.0f Hz ear %d: %.3f dB vs analog Brown-Duda %.3f dB", azs[k], f, e, db(g[e]), db(ag[e]));
        }
    }
    free(in); free(out);
}

static void test_symmetry_and_center(void)
{
    ma_uint64 N = 20000, i; float* in = (float*)malloc(N*sizeof(float)); float* a = (float*)malloc(N*2*sizeof(float)); float* b = (float*)malloc(N*2*sizeof(float)); unsigned s = 3; double azs[] = { 10, 45, 120, 170 }, els[] = { 0, 30, -40 }; unsigned k, j;
    printf("[left/right symmetry, centered source]\n");
    for (i = 0; i < N; i++) { s = s*1664525u + 1013904223u; in[i] = 0.6f*((float)((s >> 8) & 0xFFFF)/32768.0f - 1.0f); }
    for (k = 0; k < 4; k++) for (j = 0; j < 3; j++) {
        cfg_t p = cfg_default((float)(azs[k]*DEG), (float)(els[j]*DEG)), m = cfg_default((float)(-azs[k]*DEG), (float)(els[j]*DEG)); double worst = 0;
        render(&p, in, N, B480, 1, a, NULL, NULL); render(&m, in, N, B480, 1, b, NULL, NULL);
        for (i = 0; i < N; i++) { double d1 = fabs((double)a[2*i] - b[2*i+1]), d2 = fabs((double)a[2*i+1] - b[2*i]); if (d1 > worst) worst = d1; if (d2 > worst) worst = d2; }
        CHECK(worst < 1e-6, "az +-%.0f el %.0f: mirrored directions are not mirrored outputs (max diff %.2e)", azs[k], els[j], worst);
    }
    { double ds[] = { 0, 180 }; for (k = 0; k < 2; k++) for (j = 0; j < 3; j++) { cfg_t c = cfg_default((float)(ds[k]*DEG), (float)(els[j]*DEG)); double worst = 0; render(&c, in, N, B480, 1, a, NULL, NULL);
        for (i = 0; i < N; i++) { double d = fabs((double)a[2*i] - a[2*i+1]); if (d > worst) worst = d; }
        CHECK(worst < 2e-5, "az %.0f el %.0f: median plane source differs between ears (%.2e)", ds[k], els[j], worst); } }   /* 180 degrees is not exactly representable: sinf(pi) is -8.7e-8, not 0. */
    free(in); free(a); free(b);
}

static void test_block_independence_and_channels(void)
{
    ma_uint64 N = 30000, i; float* in = (float*)malloc(N*sizeof(float)); float* in2 = (float*)malloc(N*2*sizeof(float)); float* a = (float*)malloc(N*2*sizeof(float)); float* b = (float*)malloc(N*2*sizeof(float)); unsigned s = 11;
    printf("[block-size independence, channel handling]\n");
    for (i = 0; i < N; i++) { s = s*1664525u + 1013904223u; in[i] = 0.7f*((float)((s >> 8) & 0xFFFF)/32768.0f - 1.0f); in2[2*i] = in[i]; in2[2*i+1] = in[i]; }
    { cfg_t c = cfg_default((float)(63*DEG), (float)(25*DEG)); render(&c, in, N, B480, 1, a, NULL, NULL); render(&c, in, N, BODD, 9, b, NULL, NULL);
      CHECK(memcmp(a, b, N*2*sizeof(float)) == 0, "output depends on block size"); }
    { cfg_t c = cfg_default((float)(63*DEG), (float)(25*DEG)), c2 = c; c2.inCh = 2; render(&c, in, N, B480, 1, a, NULL, NULL); render(&c2, in2, N, BODD, 9, b, NULL, NULL);
      CHECK(memcmp(a, b, N*2*sizeof(float)) == 0, "dual-mono stereo input differs from mono input"); }
    { ma_uint32 cc = 6; float* in6 = (float*)malloc(N*cc*sizeof(float)); cfg_t c = cfg_default(0.3f, 0.1f); c.inCh = cc; for (i = 0; i < N*cc; i++) in6[i] = in[i/cc]; render(&c, in6, N, B480, 1, a, NULL, NULL);
      CHECK(all_finite(a, N*2), "6 input channels: non-finite output"); free(in6); }
    free(in); free(in2); free(a); free(b);
}

static void test_cues_are_alive(void)
{
    ma_uint64 N = SR; float* in = (float*)malloc(N*sizeof(float)); float* a = (float*)malloc(N*2*sizeof(float)); float* b = (float*)malloc(N*2*sizeof(float)); ma_uint64 i;
    printf("[elevation and front/back cues (heuristic, only checked for presence and direction)]\n");
    {   /* Elevation notch: tone at the notch centre for el=+50 deg, relative to el=0. Shadow off so only the notch matters. */
        double el = 50*DEG, fn = 8000.0*pow(2.0, 0.4*el/(PI/2)); cfg_t c0 = cfg_default(0, 0), c1 = cfg_default(0, (float)el);
        c0.shadow = c1.shadow = MA_FALSE; c0.back = c1.back = MA_FALSE;
        for (i = 0; i < N; i++) in[i] = (float)(0.5*sin(2*PI*fn*(double)i/SR));
        render(&c0, in, N, B480, 1, a, NULL, NULL); render(&c1, in, N, B480, 1, b, NULL, NULL);
        { double g = db(fit_sine(b, 2, 0, SR/4, N - SR/4, fn)/fit_sine(a, 2, 0, SR/4, N - SR/4, fn)); printf("  elevation +50 deg, tone at its notch (%.0f Hz): %+.2f dB vs level source\n", fn, g); CHECK(g < -5.5 && g > -9.5, "elevation notch depth %.2f dB", g); } }
    {   /* Elevation cue off: bit-identical to the level source. */
        cfg_t c0 = cfg_default(0, 0), c1 = cfg_default(0, (float)(50*DEG)); c0.shadow = c1.shadow = MA_FALSE; c0.back = c1.back = MA_FALSE; c1.elev = MA_FALSE;
        for (i = 0; i < N; i++) in[i] = (float)(0.5*sin(2*PI*9000.0*(double)i/SR));
        render(&c0, in, N, B480, 1, a, NULL, NULL); render(&c1, in, N, B480, 1, b, NULL, NULL); CHECK(memcmp(a, b, N*2*sizeof(float)) == 0, "disabled elevation cue still changes the signal"); }
    {   /* Rear roll-off: 10 kHz tone behind vs ahead (other cues disabled). */
        cfg_t c0 = cfg_default(0, 0), c1 = cfg_default((float)PI, 0); c0.shadow = c1.shadow = MA_FALSE; c0.elev = c1.elev = MA_FALSE;
        for (i = 0; i < N; i++) in[i] = (float)(0.5*sin(2*PI*10000.0*(double)i/SR));
        render(&c0, in, N, B480, 1, a, NULL, NULL); render(&c1, in, N, B480, 1, b, NULL, NULL);
        {   /* Theory: y = x - 0.4 (x - lp(x)), lp = digital one-pole with g = 1 - exp(-2 pi 4500 / fs). */
            double g1 = 1.0 - exp(-2*PI*4500.0/SR), w = 2*PI*10000.0/SR, dr = 1 - (1 - g1)*cos(w), di = (1 - g1)*sin(w), hr = g1*dr/(dr*dr + di*di), hi = -g1*di/(dr*dr + di*di);
            double yr = 0.6 + 0.4*hr, yi = 0.4*hi, theory = db(sqrt(yr*yr + yi*yi)), g = db(fit_sine(b, 2, 0, SR/4, N - SR/4, 10000)/fit_sine(a, 2, 0, SR/4, N - SR/4, 10000));
            printf("  10 kHz behind vs ahead: %+.2f dB (theory of the implemented filter %+.2f dB)\n", g, theory); CHECK(fabs(g - theory) < 0.05, "rear roll-off %.2f dB vs theory %.2f dB", g, theory); } }
    free(in); free(a); free(b);
}

static void dir_sweep(ma_ext_binaural_node* n, int block, void* u) { (void)u; ma_ext_binaural_node_set_direction(n, (float)(2*PI*(double)block/400.0), 0.0f); }
static void dir_flip(ma_ext_binaural_node* n, int block, void* u) { (void)u; ma_ext_binaural_node_set_direction(n, (block < 100) ? (float)(PI/2) : (float)(-PI/2), 0.0f); }

static void test_motion(void)
{
    ma_uint64 N = SR*4, i; float* in = (float*)malloc(N*sizeof(float)); float* out = (float*)malloc(N*2*sizeof(float)); int t;
    printf("[moving sources: no clicks]\n");
    for (i = 0; i < N; i++) in[i] = (float)(0.5*sin(2*PI*1000.0*(double)i/SR));
    for (t = 0; t < 2; t++) {
        cfg_t c = cfg_default(0, 0); float peak = 0, maxJump = 0; int e; double bound;
        render(&c, in, N, B480, 1, out, t == 0 ? dir_sweep : dir_flip, NULL);
        CHECK(all_finite(out, N*2), "non-finite output while moving");
        for (e = 0; e < 2; e++) { for (i = 1; i < N; i++) { float v = fabsf(out[2*i + e]); float j = fabsf(out[2*i + e] - out[2*(i-1) + e]); if (v > peak) peak = v; if (i > 2000 && j > maxJump) maxJump = j; } }
        bound = (double)peak*2*PI*1000.0/SR*1.06;
        printf("  %-26s peak %.3f, max sample jump %.4f (smooth-signal bound %.4f)\n", t == 0 ? "full circle in 4 s" : "instant +90 -> -90 flip", peak, maxJump, bound);
        CHECK(maxJump <= bound, "%s: click (jump %.4f > %.4f)", t == 0 ? "sweep" : "flip", maxJump, bound);
    }
    free(in); free(out);
}

static void test_robustness(void)
{
    ma_uint64 N = SR, i; float* in = (float*)malloc(N*sizeof(float)); float* out = (float*)malloc(N*2*sizeof(float)); unsigned s = 2;
    printf("[robustness]\n");
    for (i = 0; i < N; i++) { s = s*1664525u + 1013904223u; in[i] = 0.5f*((float)((s >> 8) & 0xFFFF)/32768.0f - 1.0f); }
    in[1000] = NAN; in[1001] = INFINITY; in[5000] = -INFINITY;
    { cfg_t c = cfg_default((float)(70*DEG), (float)(20*DEG)); render(&c, in, N, B480, 1, out, NULL, NULL); CHECK(all_finite(out, N*2), "NaN/Inf input leaked into the output or poisoned filter state"); }
    { ma_node_graph_config gc = ma_node_graph_config_init(2); ma_node_graph g; ma_ext_binaural_node n; ma_ext_binaural_node_config bc = ma_ext_binaural_node_config_init(1, SR); float badv[3][3] = { { NAN, 0, 1 }, { 0, 0, 0 }, { INFINITY, 1, 1 } }; int k;
      ma_node_graph_init(&gc, NULL, &g); ma_ext_binaural_node_init(&g, &bc, NULL, &n);
      for (k = 0; k < 3; k++) ma_ext_binaural_node_set_direction_vector(&n, badv[k][0], badv[k][1], badv[k][2]);
      CHECK(n.dirSeq == 0, "invalid direction vectors must be ignored entirely (seq %u)", n.dirSeq);
      ma_ext_binaural_node_uninit(&n, NULL); ma_node_graph_uninit(&g, NULL); }
    { ma_node_graph_config gc = ma_node_graph_config_init(2); ma_node_graph g; ma_ext_binaural_node n; ma_ext_binaural_node_config bc = ma_ext_binaural_node_config_init(0, SR);
      ma_node_graph_init(&gc, NULL, &g); CHECK(ma_ext_binaural_node_init(&g, &bc, NULL, &n) != MA_SUCCESS, "zero input channels accepted"); ma_node_graph_uninit(&g, NULL); }
    free(in); free(out);
}

static void test_direction_from_positions(void)
{
    float L[3] = { 0, 0, 0 }, F[3] = { 0, 0, -1 }, U[3] = { 0, 1, 0 }; float az, el, d; struct { float s[3]; double az, el, d; } cases[] = {
        { {  1, 0,  0 },  PI/2, 0, 1 }, { { 0, 0, -1 }, 0, 0, 1 }, { { -2, 0, 0 }, -PI/2, 0, 2 }, { { 0, 0, 1 }, PI, 0, 1 }, { { 0, 1, -1 }, 0, PI/4, sqrt(2.0) }, { { 1, 0, -1 }, PI/4, 0, sqrt(2.0) } };
    unsigned k; printf("[listener-relative direction helper]\n");
    for (k = 0; k < sizeof(cases)/sizeof(cases[0]); k++) {
        ma_ext_binaural_direction_from_positions(L, F, U, cases[k].s, &az, &el, &d);
        CHECK((fabs(az - cases[k].az) < 1e-5 || fabs(fabs(az) - PI) < 1e-5) && fabs(el - cases[k].el) < 1e-5 && fabs(d - cases[k].d) < 1e-5, "case %u: az %.4f el %.4f d %.4f, expected %.4f %.4f %.4f", k, az, el, d, cases[k].az, cases[k].el, cases[k].d);
    }
    { float F2[3] = { 1, 0, 0 }, S[3] = { 0, 0, 1 }, L2[3] = { 5, 5, 5 }, S2[3] = { 5, 5, 6 }; (void)S; ma_ext_binaural_direction_from_positions(L2, F2, U, S2, &az, &el, &d);
      CHECK(fabs(az - PI/2) < 1e-5 && fabs(el) < 1e-5, "rotated listener: az %.4f el %.4f", az, el); }
    { float F3[3] = { 0, 0, -1 }, U3[3] = { 0, 0, -1 }; ma_ext_binaural_direction_from_positions(L, F3, U3, cases[0].s, &az, &el, &d); CHECK(az == 0.0f && el == 0.0f, "degenerate up vector must not produce NaN"); }
}

/* Concurrent direction updates: a torn read would make the audio thread see a vector that no writer ever published. */
static int g_stop = 0; static ma_ext_binaural_node* g_node;
static const float kA[3] = { 0.6f, 0.0f, 0.8f }, kB[3] = { -0.8f, 0.0f, 0.6f };
static void* writer(void* a) { unsigned i = 0; (void)a; while (!__atomic_load_n(&g_stop, __ATOMIC_RELAXED)) { const float* v = (i++ & 1) ? kA : kB; ma_ext_binaural_node_set_direction_vector(g_node, v[0], v[1], v[2]); } return NULL; }
static void test_concurrent_direction(void)
{
    ma_node_graph_config gc = ma_node_graph_config_init(2); ma_node_graph graph; ma_noise noise; ma_noise_config nc = ma_noise_config_init(ma_format_f32, 1, ma_noise_type_white, 9, 0.5);
    ma_data_source_node src; ma_ext_binaural_node bn; ma_ext_binaural_node_config bc = ma_ext_binaural_node_config_init(1, SR); float buf[480*2]; int k, torn = 0, finite = 1; pthread_t th;
    printf("[concurrent direction updates (sequence lock)]\n");
    ma_node_graph_init(&gc, NULL, &graph); ma_noise_init(&nc, NULL, &noise); { ma_data_source_node_config sc = ma_data_source_node_config_init(&noise); ma_data_source_node_init(&graph, &sc, NULL, &src); }
    ma_ext_binaural_node_init(&graph, &bc, NULL, &bn); ma_node_attach_output_bus(&src, 0, &bn, 0); ma_node_attach_output_bus(&bn, 0, ma_node_graph_get_endpoint(&graph), 0);
    {   /* Deterministic: while a write is in progress (odd sequence number) the new values must be ignored, and adopted once it is stable. */
        float half = 0.6f, ahead = 0.8f; ma_uint64 got; float tmp[480*2];
        memcpy((void*)&bn.dirX.bits, &half, 4); memcpy((void*)&bn.dirZ.bits, &ahead, 4); bn.dirSeq = 1;
        ma_node_graph_read_pcm_frames(&graph, tmp, 480, &got);
        CHECK(bn.targetX == 0.0f && bn.targetZ == 1.0f, "a direction that was still being written (odd sequence) was adopted: (%.2f, %.2f)", bn.targetX, bn.targetZ);
        bn.dirSeq = 2;
        ma_node_graph_read_pcm_frames(&graph, tmp, 480, &got);
        CHECK(bn.targetX == 0.6f && bn.targetZ == 0.8f, "a stable direction was not adopted: (%.2f, %.2f)", bn.targetX, bn.targetZ);
    }
    g_node = &bn; __atomic_store_n(&g_stop, 0, __ATOMIC_RELAXED); pthread_create(&th, NULL, writer, NULL);
    for (k = 0; k < 4000; k++) { ma_uint64 got; size_t i; ma_node_graph_read_pcm_frames(&graph, buf, 480, &got);
        { float x = bn.targetX, y = bn.targetY, z = bn.targetZ; int isA = (x == kA[0] && y == kA[1] && z == kA[2]), isB = (x == kB[0] && y == kB[1] && z == kB[2]), isInit = (x == 0.0f && y == 0.0f && z == 1.0f); if (!(isA || isB || isInit)) torn++; }
        for (i = 0; i < 960; i++) if (!isfinite(buf[i])) finite = 0; }
    __atomic_store_n(&g_stop, 1, __ATOMIC_RELAXED); pthread_join(th, NULL);
    printf("  4000 blocks while another thread republishes two directions in a tight loop: torn reads %d, finite %d\n", torn, finite);
    CHECK(torn == 0, "audio thread observed %d directions that were never published", torn); CHECK(finite, "non-finite output");
    ma_ext_binaural_node_uninit(&bn, NULL); ma_data_source_node_uninit(&src, NULL); ma_noise_uninit(&noise, NULL); ma_node_graph_uninit(&graph, NULL);
}

int main(void)
{
    test_itd(); test_ild(); test_symmetry_and_center(); test_block_independence_and_channels(); test_cues_are_alive(); test_motion(); test_robustness(); test_direction_from_positions(); test_concurrent_direction();
    printf("\n%d checks, %d failed: %s\n", g_checks, g_fails, g_fails ? "FAIL" : "PASS");
    return g_fails != 0;
}
