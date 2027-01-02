/* Tests for ext/ma_ext_nodes.h. Every test runs the node inside a real ma_node_graph. */
#define _GNU_SOURCE
#include "miniaudio.h"
#include "ma_ext_nodes.h"
#include <float.h>
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifdef EXT_TEST_QUICK
    #define STABILITY_SECONDS 6    /* Under TSan (about 15x slower). */
#else
    #define STABILITY_SECONDS 60
#endif

static int g_fails = 0, g_checks = 0;
#define CHECK(cond, ...) do { g_checks++; if (!(cond)) { g_fails++; printf("  FAIL (line %d): ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

typedef enum { NODE_REVERB, NODE_LIMITER } node_kind;
typedef struct { node_kind kind; ma_uint32 channels; ma_uint32 sampleRate;
                 float roomSize, damping, wet, dry, width;          /* reverb */
                 float threshold, lookaheadMs, releaseMs;           /* limiter */ } cfg_t;

/* Input: either a caller buffer (interleaved float) or seeded white noise when pInput == NULL. */
static int render(const cfg_t* c, const float* pInput, ma_uint64 totalFrames, const ma_uint32* blocks, int blockCount, float* pOut, ma_uint32* pLatency)
{
    ma_node_graph_config gc = ma_node_graph_config_init(c->channels);
    ma_node_graph graph; ma_audio_buffer buffer; ma_noise noise; ma_data_source* pSrc;
    ma_data_source_node srcNode; ma_ext_reverb_node rv; ma_ext_limiter_node lm; ma_node* pFx;
    ma_uint64 done = 0; int b = 0; ma_result r;

    if (ma_node_graph_init(&gc, NULL, &graph) != MA_SUCCESS) return 0;
    if (pInput != NULL) {
        ma_audio_buffer_config bc = ma_audio_buffer_config_init(ma_format_f32, c->channels, totalFrames, pInput, NULL);
        if (ma_audio_buffer_init(&bc, &buffer) != MA_SUCCESS) return 0;
        pSrc = &buffer;
    } else {
        ma_noise_config nc = ma_noise_config_init(ma_format_f32, c->channels, ma_noise_type_white, 1234, 0.5);
        if (ma_noise_init(&nc, NULL, &noise) != MA_SUCCESS) return 0;
        pSrc = &noise;
    }
    { ma_data_source_node_config sc = ma_data_source_node_config_init(pSrc);
      if (ma_data_source_node_init(&graph, &sc, NULL, &srcNode) != MA_SUCCESS) return 0; }

    if (c->kind == NODE_REVERB) {
        ma_ext_reverb_node_config rc = ma_ext_reverb_node_config_init(c->channels, c->sampleRate);
        rc.roomSize = c->roomSize; rc.damping = c->damping; rc.wet = c->wet; rc.dry = c->dry; rc.width = c->width;
        r = ma_ext_reverb_node_init(&graph, &rc, NULL, &rv); pFx = (ma_node*)&rv;
        if (pLatency) *pLatency = 0;
    } else {
        ma_ext_limiter_node_config lc = ma_ext_limiter_node_config_init(c->channels, c->sampleRate);
        lc.threshold = c->threshold; lc.lookaheadMs = c->lookaheadMs; lc.releaseMs = c->releaseMs;
        r = ma_ext_limiter_node_init(&graph, &lc, NULL, &lm); pFx = (ma_node*)&lm;
        if (pLatency) *pLatency = ma_ext_limiter_node_get_latency_frames(&lm);
    }
    if (r != MA_SUCCESS) { printf("  node init failed: %s\n", ma_result_description(r)); return 0; }
    ma_node_attach_output_bus(&srcNode, 0, pFx, 0);
    ma_node_attach_output_bus(pFx, 0, ma_node_graph_get_endpoint(&graph), 0);

    while (done < totalFrames) {
        ma_uint64 want = blocks[b % blockCount], got = 0; b++;
        if (want > totalFrames - done) want = totalFrames - done;
        if (ma_node_graph_read_pcm_frames(&graph, pOut + done*c->channels, want, &got) != MA_SUCCESS || got != want) { printf("  graph read failed (%llu/%llu)\n", (unsigned long long)got, (unsigned long long)want); return 0; }
        done += got;
    }

    if (c->kind == NODE_REVERB) ma_ext_reverb_node_uninit(&rv, NULL); else ma_ext_limiter_node_uninit(&lm, NULL);
    ma_data_source_node_uninit(&srcNode, NULL);
    if (pInput != NULL) ma_audio_buffer_uninit(&buffer); else ma_noise_uninit(&noise, NULL);
    ma_node_graph_uninit(&graph, NULL);
    return 1;
}

static double energy(const float* p, ma_uint32 ch, ma_uint64 a, ma_uint64 b) { double e = 0; ma_uint64 i; for (i = a*ch; i < b*ch; i++) e += (double)p[i]*p[i]; return e; }
static double hf_ratio(const float* p, ma_uint32 ch, ma_uint64 a, ma_uint64 b) { double d = 0, t = 1e-300; ma_uint64 i; for (i = a*ch + ch; i < b*ch; i++) { double x = p[i] - p[i-ch]; d += x*x; t += (double)p[i]*p[i]; } return d / t; }
static int all_finite(const float* p, size_t n) { size_t i; for (i = 0; i < n; i++) if (!isfinite(p[i])) return 0; return 1; }
static float maxabs(const float* p, size_t a, size_t b) { float m = 0; size_t i; for (i = a; i < b; i++) if (fabsf(p[i]) > m) m = fabsf(p[i]); return m; }
static unsigned g_seed = 12345;
static float frand(void) { g_seed = g_seed*1664525u + 1013904223u; return (float)((g_seed >> 8) & 0xFFFF) / 32768.0f - 1.0f; }

static const ma_uint32 B480[] = { 480 };
static const ma_uint32 BODD[] = { 1, 7, 64, 1000, 3, 513, 17, 2048, 31 };

static void test_reverb(void)
{
    const ma_uint32 sr = 48000, ch = 2; const ma_uint64 N = sr*10;
    float* in  = (float*)calloc((size_t)N*ch, sizeof(float));
    float* out = (float*)calloc((size_t)N*ch, sizeof(float));
    float* out2 = (float*)calloc((size_t)N*ch, sizeof(float));
    cfg_t c; memset(&c, 0, sizeof(c)); c.kind = NODE_REVERB; c.channels = ch; c.sampleRate = sr;
    c.roomSize = 0.5f; c.damping = 0.5f; c.wet = 1.0f; c.dry = 0.0f; c.width = 1.0f;
    in[0] = 1.0f; in[1] = 1.0f;   /* Stereo impulse. */
    printf("[reverb]\n");

    CHECK(render(&c, in, N, B480, 1, out, NULL), "render");
    CHECK(all_finite(out, (size_t)N*ch), "impulse response contains NaN/Inf");
    { double early = energy(out, ch, 0, sr/2), late = energy(out, ch, sr*8, N);
      printf("  impulse response: energy 0-0.5s=%.3e, 8-10s=%.3e\n", early, late);
      CHECK(early > 1e-6, "no reverb output at all");
      CHECK(early / (late + 1e-30) > 1e4, "tail does not decay (ratio %.2f)", early/(late+1e-30));
      CHECK(energy(out, ch, sr/4, sr) > 0, "no tail after the input ended"); }

    /* Room size: bigger room => more energy remaining at 2-3 s. */
    { float* a = (float*)calloc((size_t)N*ch, sizeof(float)); double eSmall, eBig;
      c.roomSize = 0.3f; render(&c, in, N, B480, 1, a, NULL); eSmall = energy(a, ch, sr*2, sr*3);
      c.roomSize = 0.9f; render(&c, in, N, B480, 1, a, NULL); eBig   = energy(a, ch, sr*2, sr*3);
      printf("  room size: energy at 2-3s  0.3 -> %.3e   0.9 -> %.3e\n", eSmall, eBig);
      CHECK(eBig > eSmall*1e3, "room size has no clear effect on decay");
      /* Damping: high damping => less high-frequency content in the tail. */
      c.roomSize = 0.8f; c.damping = 0.0f; render(&c, in, N, B480, 1, a, NULL); { double h0 = hf_ratio(a, ch, sr/5, sr);
      c.damping = 1.0f; render(&c, in, N, B480, 1, a, NULL); { double h1 = hf_ratio(a, ch, sr/5, sr);
      printf("  damping: HF ratio  0.0 -> %.4f   1.0 -> %.4f\n", h0, h1);
      CHECK(h1 < h0*0.8, "damping does not reduce high frequencies"); } }
      free(a); c.roomSize = 0.5f; c.damping = 0.5f; }

    /* Dry only is transparent and bit exact. */
    { float* noiseIn = (float*)malloc((size_t)sr*ch*sizeof(float)); size_t i; float* o = (float*)malloc((size_t)sr*ch*sizeof(float)); cfg_t d = c;
      for (i = 0; i < (size_t)sr*ch; i++) noiseIn[i] = frand()*0.8f;
      d.wet = 0.0f; d.dry = 1.0f;
      CHECK(render(&d, noiseIn, sr, B480, 1, o, NULL), "render dry");
      CHECK(memcmp(o, noiseIn, (size_t)sr*ch*sizeof(float)) == 0, "wet=0 dry=1 is not bit exact");
      free(noiseIn); free(o); }

    /* Block size independence: identical output for any chunking (proves state is carried correctly). */
    { cfg_t d = c; d.wet = 0.5f; d.dry = 0.7f;
      CHECK(render(&d, NULL, sr*3, B480, 1, out, NULL) && render(&d, NULL, sr*3, BODD, 9, out2, NULL), "render noise");
#if defined(FLT_EVAL_METHOD) && FLT_EVAL_METHOD != 0
      /* x87 math keeps 80 bit intermediates, and which values get rounded to float depends on how the compiler schedules the loop, so bit
         identity across block sizes is not guaranteed. Use SSE2 math (-msse2 -mfpmath=sse) on 32 bit x86 for bit-exact behavior. */
      { double worst = 0; size_t i; for (i = 0; i < (size_t)sr*3*ch; i++) { double d = fabs((double)out[i] - out2[i]); if (d > worst) worst = d; }
        printf("  (FLT_EVAL_METHOD=%d: bit identity not required, max difference between block sizes %.2e)\n", (int)FLT_EVAL_METHOD, worst);
        CHECK(worst < 1e-5, "output depends on block size beyond rounding (%.2e)", worst); }
#else
      CHECK(memcmp(out, out2, (size_t)sr*3*ch*sizeof(float)) == 0, "output depends on block size");
#endif
    }

    /* Stability: 60 s of loud noise at the most resonant setting. */
    { cfg_t d = c; float* big = (float*)malloc((size_t)sr*STABILITY_SECONDS*ch*sizeof(float)); d.roomSize = 1.0f; d.damping = 0.0f; d.wet = 1.0f; d.dry = 1.0f;
      if (render(&d, NULL, (ma_uint64)sr*STABILITY_SECONDS, B480, 1, big, NULL)) {
          float m = maxabs(big, 0, (size_t)sr*STABILITY_SECONDS*ch);
          printf("  stability: %d s white noise (amp 0.5), room=1 damping=0 -> peak |y| = %.2f\n", STABILITY_SECONDS, m);
          CHECK(all_finite(big, (size_t)sr*STABILITY_SECONDS*ch), "non-finite output");
          CHECK(m < 8.0f, "output grew without bound (%.2f)", m);
      } else CHECK(0, "render stability");
      free(big); }

    /* Robustness: NaN and Inf in the input must not poison the tail. */
    { size_t n = (size_t)sr*4*ch, i; float* bad = (float*)calloc(n, sizeof(float)); float* o = (float*)calloc(n, sizeof(float)); cfg_t d = c; d.dry = 0.0f;
      for (i = 0; i < 2000; i++) bad[i] = 0.3f*frand();
      bad[500] = NAN; bad[501] = INFINITY; bad[900] = -INFINITY;
      CHECK(render(&d, bad, sr*4, B480, 1, o, NULL), "render nan");
      CHECK(all_finite(o, n), "NaN/Inf input poisoned the reverb");
      free(bad); free(o); }

    /* Channel counts. */
    { ma_uint32 chs[] = { 1, 2, 3, 6, 8 }; int k;
      for (k = 0; k < 5; k++) { cfg_t d = c; ma_uint32 cc = chs[k]; size_t n = (size_t)sr*cc; float* inn = (float*)calloc(n, sizeof(float)); float* o = (float*)calloc(n, sizeof(float)); d.channels = cc;
        inn[0] = 1.0f;
        CHECK(render(&d, inn, sr, B480, 1, o, NULL), "render %u ch", cc);
        CHECK(all_finite(o, n) && energy(o, cc, 0, sr) > 1e-9, "%u channels: silent or non-finite", cc);
        free(inn); free(o); } }

    free(in); free(out); free(out2);
}

static void test_limiter(void)
{
    const ma_uint32 sr = 48000; const float thr = 0.9f;
    cfg_t c; memset(&c, 0, sizeof(c)); c.kind = NODE_LIMITER; c.channels = 2; c.sampleRate = sr; c.threshold = thr; c.lookaheadMs = 5.0f; c.releaseMs = 100.0f;
    printf("[limiter]\n");

    /* Loud sine: ceiling holds. */
    { ma_uint64 N = sr*3; size_t n = (size_t)N*2, i; float* in = (float*)malloc(n*sizeof(float)); float* o = (float*)malloc(n*sizeof(float)); ma_uint32 lat;
      for (i = 0; i < N; i++) { float s = 2.0f*sinf(6.2831853f*1000.0f*(float)i/(float)sr); in[2*i] = s; in[2*i+1] = 0.5f*s; }
      CHECK(render(&c, in, N, B480, 1, o, &lat), "render sine");
      { float m = maxabs(o, 0, n), steady = maxabs(o, (size_t)sr*2, n);
        printf("  amp 2.0 sine, threshold %.2f: peak out %.6f (steady-state %.6f), latency %u frames\n", thr, m, steady, lat);
        CHECK(m <= thr, "ceiling exceeded: %.6f", m);
        CHECK(steady > thr*0.9f, "over-limiting: steady peak only %.4f", steady); }
      free(in); free(o); }

    /* Below threshold: transparent, exactly delayed by the reported latency. */
    { ma_uint64 N = sr; size_t n = (size_t)N*2, i; float* in = (float*)malloc(n*sizeof(float)); float* o = (float*)malloc(n*sizeof(float)); ma_uint32 lat; int same = 1;
      for (i = 0; i < n; i++) in[i] = 0.5f*frand();
      CHECK(render(&c, in, N, B480, 1, o, &lat), "render quiet");
      for (i = (size_t)lat*2; i < n; i++) if (o[i] != in[i - (size_t)lat*2]) { same = 0; break; }
      CHECK(same, "signal below threshold is altered or latency is wrong (reported %u)", lat);
      free(in); free(o); }

    /* Hostile program material: random bursts, clicks, DC steps, many channels. The ceiling must always hold. */
    { ma_uint32 chs[] = { 1, 2, 6 }; int k; unsigned trial;
      for (k = 0; k < 3; k++) { ma_uint32 cc = chs[k]; ma_uint64 N = sr*4; size_t n = (size_t)N*cc, i; float* in = (float*)calloc(n, sizeof(float)); float* o = (float*)malloc(n*sizeof(float)); float worst = 0; cfg_t d = c; d.channels = cc;
        for (trial = 0; trial < 6; trial++) {
          float amp = 0.1f; size_t nextChange = 0; g_seed = 777u + trial*131u + cc;
          for (i = 0; i < N; i++) {
              if (i >= nextChange) { amp = (frand() > 0.5f) ? 20.0f*fabsf(frand()) : 0.05f; nextChange = i + (size_t)(sr/200 + (fabsf(frand())*sr/10)); }
              { ma_uint32 ci; for (ci = 0; ci < cc; ci++) { float v = amp*frand(); if ((i % 9973) == 0) v = 50.0f*((ci & 1) ? -1.0f : 1.0f); in[i*cc + ci] = v; } }
          }
          CHECK(render(&d, in, N, trial % 2 ? BODD : B480, trial % 2 ? 9 : 1, o, NULL), "render hostile");
          { float m = maxabs(o, 0, n); if (m > worst) worst = m; }
        }
        printf("  %u ch, 6 hostile signals (peaks up to 50x threshold): worst output peak %.6f\n", cc, worst);
        CHECK(worst <= thr, "%u ch: ceiling exceeded: %.6f", cc, worst);
        free(in); free(o); } }

    /* Block size independence. */
    { ma_uint64 N = sr*2; size_t n = (size_t)N*2, i; float* in = (float*)malloc(n*sizeof(float)); float* a = (float*)malloc(n*sizeof(float)); float* b = (float*)malloc(n*sizeof(float));
      for (i = 0; i < n; i++) in[i] = (((i/4000) % 3) == 0 ? 3.0f : 0.3f) * frand();
      CHECK(render(&c, in, N, B480, 1, a, NULL) && render(&c, in, N, BODD, 9, b, NULL), "render blocks");
      CHECK(memcmp(a, b, n*sizeof(float)) == 0, "limiter output depends on block size");
      free(in); free(a); free(b); }

    /* Release: after a loud burst the gain recovers to unity. */
    { ma_uint64 N = sr*2; size_t n = (size_t)N*2, i; float* in = (float*)malloc(n*sizeof(float)); float* o = (float*)malloc(n*sizeof(float)); float tailPeak;
      for (i = 0; i < N; i++) { float s = (i < sr/10) ? 4.0f : 0.5f; float v = s*sinf(6.2831853f*440.0f*(float)i/(float)sr); in[2*i] = v; in[2*i+1] = v; }
      CHECK(render(&c, in, N, B480, 1, o, NULL), "render release");
      tailPeak = maxabs(o, (size_t)sr*2*2 - (size_t)sr/4*2, n);   /* Last 0.25 s of the 2 s render. */
      printf("  release: last 0.25 s peak = %.4f (input 0.5, full recovery expected)\n", tailPeak);
      CHECK(tailPeak > 0.49f && tailPeak <= 0.5001f, "gain did not recover to unity (%.4f)", tailPeak);
      free(in); free(o); }

    /* NaN/Inf. */
    { ma_uint64 N = sr; size_t n = (size_t)N*2, i; float* in = (float*)calloc(n, sizeof(float)); float* o = (float*)malloc(n*sizeof(float));
      for (i = 0; i < n; i++) in[i] = 0.4f*frand();
      in[1000] = NAN; in[1001] = INFINITY; in[3000] = -INFINITY;
      CHECK(render(&c, in, N, B480, 1, o, NULL), "render nan");
      CHECK(all_finite(o, n) && maxabs(o, 0, n) <= thr, "NaN/Inf input produced non-finite or over-ceiling output");
      free(in); free(o); }
}

/* Parameters can be changed from another thread while rendering (run under TSan to check). */
static int g_stop = 0;
static ma_ext_reverb_node* g_rv; static ma_ext_limiter_node* g_lm;
static void* hammer(void* a) { float t = 0; (void)a; while (!__atomic_load_n(&g_stop, __ATOMIC_RELAXED)) { t += 0.01f;
    ma_ext_reverb_node_set_room_size(g_rv, 0.5f + 0.5f*sinf(t)); ma_ext_reverb_node_set_damping(g_rv, 0.5f + 0.5f*cosf(t)); ma_ext_reverb_node_set_wet(g_rv, 0.5f + 0.5f*sinf(t*0.3f));
    ma_ext_limiter_node_set_threshold(g_lm, 0.7f + 0.2f*sinf(t)); ma_ext_limiter_node_set_release_ms(g_lm, 50.0f + 40.0f*cosf(t)); usleep(200); } return NULL; }

static void test_concurrent_parameters(void)
{
    ma_node_graph_config gc = ma_node_graph_config_init(2); ma_node_graph graph; ma_noise noise; ma_noise_config nc = ma_noise_config_init(ma_format_f32, 2, ma_noise_type_white, 5, 0.6);
    ma_data_source_node_config sc; ma_data_source_node src; ma_ext_reverb_node rv; ma_ext_limiter_node lm;
    ma_ext_reverb_node_config rc = ma_ext_reverb_node_config_init(2, 48000); ma_ext_limiter_node_config lc = ma_ext_limiter_node_config_init(2, 48000);
    float buf[480*2]; int k; pthread_t th; float worst = 0; int finite = 1;
    printf("[concurrent parameter changes]\n");
    ma_node_graph_init(&gc, NULL, &graph); ma_noise_init(&nc, NULL, &noise); sc = ma_data_source_node_config_init(&noise);
    ma_data_source_node_init(&graph, &sc, NULL, &src); ma_ext_reverb_node_init(&graph, &rc, NULL, &rv); ma_ext_limiter_node_init(&graph, &lc, NULL, &lm);
    ma_node_attach_output_bus(&src, 0, &rv, 0); ma_node_attach_output_bus(&rv, 0, &lm, 0); ma_node_attach_output_bus(&lm, 0, ma_node_graph_get_endpoint(&graph), 0);
    g_rv = &rv; g_lm = &lm; __atomic_store_n(&g_stop, 0, __ATOMIC_RELAXED); pthread_create(&th, NULL, hammer, NULL);
    for (k = 0; k < 1500; k++) { ma_uint64 got; size_t i; ma_node_graph_read_pcm_frames(&graph, buf, 480, &got);
        for (i = 0; i < 960; i++) { if (!isfinite(buf[i])) finite = 0; if (k > 20 && fabsf(buf[i]) > worst) worst = fabsf(buf[i]); } }
    __atomic_store_n(&g_stop, 1, __ATOMIC_RELAXED); pthread_join(th, NULL);
    printf("  1500 blocks with parameters changing every 200us: finite=%d, worst peak %.4f (threshold range 0.5-0.9)\n", finite, worst);
    CHECK(finite, "non-finite output while parameters change");
    CHECK(worst <= 0.9f, "limiter ceiling exceeded while threshold changes: %.4f", worst);
    ma_ext_limiter_node_uninit(&lm, NULL); ma_ext_reverb_node_uninit(&rv, NULL); ma_data_source_node_uninit(&src, NULL); ma_noise_uninit(&noise, NULL); ma_node_graph_uninit(&graph, NULL);
}

int main(void)
{
    test_reverb();
    test_limiter();
    test_concurrent_parameters();
    printf("\n%d checks, %d failed: %s\n", g_checks, g_fails, g_fails ? "FAIL" : "PASS");
    return g_fails != 0;
}
