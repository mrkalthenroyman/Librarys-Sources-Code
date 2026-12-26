/*
Real-time safety audit for miniaudio's engine render path.

How it works: this program links against miniaudio with the libc symbols below wrapped (-Wl,--wrap=...).
A thread-local flag (g_rt) is set only while *this* thread is inside ma_engine_read_pcm_frames(), which is
the same code a device's audio callback runs. Any wrapped call made while the flag is set is recorded with
its call stack. Calls made by other threads (control thread, resource manager threads) are ignored.

Usage: rt_audit <scenario-bitmask> <results-file>
  1 decoded sounds, no spatialization     2 spatialized sounds     4 streamed sounds
  8 pitch / resampling                   16 effect node chain     32 concurrent control-thread changes
 64 extension nodes: group -> ma_ext reverb -> ma_ext limiter -> endpoint
128 binaural node: group -> ma_ext binaural -> endpoint, direction moved from the control thread
256 ext resampler used for the engine's pitch/doppler path (combine with 8 and 32)
*/
#define _GNU_SOURCE
#include "miniaudio.h"
#include "ma_ext_nodes.h"
#include "ma_ext_resampler.h"
#include <execinfo.h>
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

enum { K_MALLOC, K_FREE, K_CALLOC, K_REALLOC, K_MUTEX, K_COND, K_SLEEP, K_READ, K_COUNT };
static const char* kNames[K_COUNT] = { "malloc", "free", "calloc", "realloc", "mutex_lock", "cond_wait", "sleep", "file_read" };

static __thread int g_rt = 0;
static __thread int g_busy = 0;
static unsigned long g_count[K_COUNT];

#define MAX_SITES 64
typedef struct { int kind; void* frames[8]; int depth; unsigned long hits; } site_t;
static site_t g_sites[MAX_SITES];
static int g_siteCount = 0;

static void record(int kind)
{
    void* f[10]; int n, i, s;
    if (!g_rt || g_busy) return;
    g_busy = 1;
    g_count[kind]++;
    n = backtrace(f, 10);
    for (s = 0; s < g_siteCount; s++) {
        if (g_sites[s].kind == kind && n > 4 && g_sites[s].depth > 2 && g_sites[s].frames[0] == f[2] && g_sites[s].frames[1] == f[3] && g_sites[s].frames[2] == f[4]) {
            g_sites[s].hits++; g_busy = 0; return;
        }
    }
    if (g_siteCount < MAX_SITES && n > 4) {
        site_t* st = &g_sites[g_siteCount++];
        st->kind = kind; st->hits = 1; st->depth = 0;
        for (i = 2; i < n && st->depth < 8; i++) st->frames[st->depth++] = f[i];
    }
    g_busy = 0;
}

void* __real_malloc(size_t);   void* __wrap_malloc(size_t n)            { void* p = __real_malloc(n); record(K_MALLOC); return p; }
void* __real_calloc(size_t, size_t); void* __wrap_calloc(size_t a, size_t b) { void* p = __real_calloc(a, b); record(K_CALLOC); return p; }
void* __real_realloc(void*, size_t); void* __wrap_realloc(void* q, size_t n) { void* p = __real_realloc(q, n); record(K_REALLOC); return p; }
void  __real_free(void*);      void  __wrap_free(void* p)               { if (p != NULL) record(K_FREE); __real_free(p); }
int __real_pthread_mutex_lock(pthread_mutex_t*);  int __wrap_pthread_mutex_lock(pthread_mutex_t* m)  { record(K_MUTEX); return __real_pthread_mutex_lock(m); }
int __real_pthread_cond_wait(pthread_cond_t*, pthread_mutex_t*);
int __wrap_pthread_cond_wait(pthread_cond_t* c, pthread_mutex_t* m) { record(K_COND); return __real_pthread_cond_wait(c, m); }
int __real_nanosleep(const struct timespec*, struct timespec*);
int __wrap_nanosleep(const struct timespec* a, struct timespec* b) { record(K_SLEEP); return __real_nanosleep(a, b); }
int __real_usleep(useconds_t);  int __wrap_usleep(useconds_t u)        { record(K_SLEEP); return __real_usleep(u); }
ssize_t __real_read(int, void*, size_t); ssize_t __wrap_read(int fd, void* b, size_t n) { record(K_READ); return __real_read(fd, b, n); }
size_t __real_fread(void*, size_t, size_t, FILE*); size_t __wrap_fread(void* b, size_t s, size_t n, FILE* f) { record(K_READ); return __real_fread(b, s, n, f); }

/* ------------------------------------------------------------------------------------------------ */

#define NUM_DECODED 8
#define NUM_STREAM  4
static ma_engine g_engine;
static ma_sound  g_sounds[NUM_DECODED + NUM_STREAM + 2];
static int       g_soundCount = 0;
static ma_sound_group g_group;
static ma_lpf_node g_lpf; static ma_delay_node g_delay;
static ma_ext_reverb_node g_reverb; static ma_ext_limiter_node g_limiter; static ma_ext_binaural_node g_binaural;
static ma_ext_resampler_config g_rsExt;
static volatile int g_stopControl = 0;
static unsigned long g_endCallbacks = 0;

static void on_end(void* pUser, ma_sound* pSound) { (void)pUser; (void)pSound; g_endCallbacks++; }

static void* control_thread(void* arg)
{
    float t = 0; int i = 0; (void)arg;
    while (!g_stopControl) {
        int k;
        t += 0.05f; i++;
        ma_engine_listener_set_position(&g_engine, 0, 0.0f, 0.0f, 0.0f);
        for (k = 0; k < g_soundCount; k++) {
            ma_sound* s = &g_sounds[k];
            ma_sound_set_position(s, (float)(k - 4) + 3.0f * sinf(t + k), 0.0f, 2.0f * cosf(t + k));
            ma_sound_set_velocity(s, 1.0f, 0.0f, 0.0f);
            ma_sound_set_pitch(s, 1.0f + 0.3f * sinf(t * 0.7f + k));
            ma_sound_set_volume(s, 0.6f + 0.3f * sinf(t * 0.3f + k));
            ma_sound_set_pan(s, sinf(t + k));
            if ((i % 40) == 5 && k == 1) ma_sound_set_fade_in_milliseconds(s, 0.0f, 1.0f, 50);
            if ((i % 60) == 7 && k == 2) ma_sound_seek_to_pcm_frame(s, 1000 * (ma_uint64)(i % 50));
            if ((i % 80) == 9 && k == 3) { ma_sound_stop(s); ma_sound_start(s); }
        }
        if (g_reverb._pHeap != NULL) { ma_ext_reverb_node_set_room_size(&g_reverb, 0.5f + 0.4f*sinf(t)); ma_ext_reverb_node_set_wet(&g_reverb, 0.3f + 0.2f*cosf(t)); }
        if (g_binaural._pHeap != NULL) { ma_ext_binaural_node_set_direction(&g_binaural, 3.0f*sinf(t*0.3f), 0.5f*sinf(t*0.11f)); }
        if (g_limiter._pHeap != NULL) { ma_ext_limiter_node_set_threshold(&g_limiter, 0.8f + 0.1f*sinf(t*0.5f)); }
        { struct timespec ts = { 0, 10 * 1000 * 1000 }; __real_nanosleep(&ts, NULL); }
    }
    return NULL;
}

int main(int argc, char** argv)
{
    int scenarios = (argc > 1) ? atoi(argv[1]) : 3;
    const char* outPath = (argc > 2) ? argv[2] : "rt_results.txt";
    ma_engine_config cfg; ma_result r; int k, blocks, phase;
    pthread_t ctl; int ctlStarted = 0;
    float* buf; ma_uint32 flags;
    void* warm[4];

    backtrace(warm, 4);   /* Warm up the unwinder so its own lazy allocations don't pollute the results. */

    cfg = ma_engine_config_init();
    cfg.noDevice = MA_TRUE; cfg.channels = 2; cfg.sampleRate = 48000;
    if (scenarios & 256) {
        g_rsExt = ma_ext_resampler_config_init(ma_ext_resampler_quality_good);
        cfg.pitchResampling.algorithm = ma_resample_algorithm_custom; cfg.pitchResampling.pBackendVTable = ma_ext_resampler_get_vtable(); cfg.pitchResampling.pBackendUserData = &g_rsExt;
    }
    r = ma_engine_init(&cfg, &g_engine);
    if (r != MA_SUCCESS) { printf("engine init failed: %s\n", ma_result_description(r)); return 2; }
    ma_sound_group_init(&g_engine, 0, NULL, &g_group);

    flags = MA_SOUND_FLAG_DECODE;
    if (!(scenarios & 2)) flags |= MA_SOUND_FLAG_NO_SPATIALIZATION;
    if (scenarios & (1 | 2 | 8 | 16 | 32 | 64 | 128)) {
        for (k = 0; k < NUM_DECODED; k++) {
            ma_sound_group* pGroup = (scenarios & (16 | 64 | 128)) ? &g_group : NULL;
            r = ma_sound_init_from_file(&g_engine, "/tmp/rt/tone.wav", flags, pGroup, NULL, &g_sounds[g_soundCount]);
            if (r != MA_SUCCESS) { printf("sound init failed: %s\n", ma_result_description(r)); return 2; }
            ma_sound_set_looping(&g_sounds[g_soundCount], MA_TRUE);
            ma_sound_set_end_callback(&g_sounds[g_soundCount], on_end, NULL);
            if (scenarios & 8) ma_sound_set_pitch(&g_sounds[g_soundCount], 0.6f + 0.15f * (float)k);
            ma_sound_start(&g_sounds[g_soundCount]);
            g_soundCount++;
        }
    }
    if (scenarios & 4) {
        const char* files[NUM_STREAM] = { "/tmp/rt/tone.wav", "/tmp/rt/tone.flac", "/tmp/rt/tone.mp3", "/tmp/rt/tone.wav" };
        for (k = 0; k < NUM_STREAM; k++) {
            ma_uint32 sf = MA_SOUND_FLAG_STREAM | ((scenarios & 2) ? 0 : MA_SOUND_FLAG_NO_SPATIALIZATION);
            r = ma_sound_init_from_file(&g_engine, files[k], sf, NULL, NULL, &g_sounds[g_soundCount]);
            if (r != MA_SUCCESS) { printf("stream init failed: %s\n", ma_result_description(r)); return 2; }
            ma_sound_set_looping(&g_sounds[g_soundCount], MA_TRUE);
            ma_sound_start(&g_sounds[g_soundCount]);
            g_soundCount++;
        }
    }
    if (scenarios & 16) {
        ma_lpf_node_config lc = ma_lpf_node_config_init(2, 48000, 4000.0, 2);
        ma_delay_node_config dc = ma_delay_node_config_init(2, 48000, 12000, 0.4f);
        ma_lpf_node_init(ma_engine_get_node_graph(&g_engine), &lc, NULL, &g_lpf);
        ma_delay_node_init(ma_engine_get_node_graph(&g_engine), &dc, NULL, &g_delay);
        ma_node_attach_output_bus(&g_group, 0, &g_lpf, 0);
        ma_node_attach_output_bus(&g_lpf, 0, &g_delay, 0);
        ma_node_attach_output_bus(&g_delay, 0, ma_engine_get_endpoint(&g_engine), 0);
    }
    if (scenarios & 64) {
        ma_ext_reverb_node_config rc = ma_ext_reverb_node_config_init(2, 48000);
        ma_ext_limiter_node_config lc = ma_ext_limiter_node_config_init(2, 48000);
        if (ma_ext_reverb_node_init(ma_engine_get_node_graph(&g_engine), &rc, NULL, &g_reverb) != MA_SUCCESS ||
            ma_ext_limiter_node_init(ma_engine_get_node_graph(&g_engine), &lc, NULL, &g_limiter) != MA_SUCCESS) { printf("ext node init failed\n"); return 2; }
        ma_node_attach_output_bus(&g_group, 0, &g_reverb, 0);
        ma_node_attach_output_bus(&g_reverb, 0, &g_limiter, 0);
        ma_node_attach_output_bus(&g_limiter, 0, ma_engine_get_endpoint(&g_engine), 0);
    }
    if (scenarios & 128) {
        ma_ext_binaural_node_config bc = ma_ext_binaural_node_config_init(2, 48000);
        if (ma_ext_binaural_node_init(ma_engine_get_node_graph(&g_engine), &bc, NULL, &g_binaural) != MA_SUCCESS) { printf("binaural init failed\n"); return 2; }
        ma_node_attach_output_bus(&g_group, 0, &g_binaural, 0);
        ma_node_attach_output_bus(&g_binaural, 0, ma_engine_get_endpoint(&g_engine), 0);
    }
    if (scenarios & 32) { pthread_create(&ctl, NULL, control_thread, NULL); ctlStarted = 1; }

    buf = (float*)__real_malloc(sizeof(float) * 2 * 480);
    __real_usleep(300 * 1000);   /* Let streams fill their first pages. */

    /* Phase 0: paced like a real device (480 frames / 10ms). Phase 1: unpaced, to stress it. */
    for (phase = 0; phase < 2; phase++) {
        blocks = phase == 0 ? 400 : 3000;
        for (k = 0; k < blocks; k++) {
            ma_uint64 got = 0;
            g_rt = 1;
            ma_engine_read_pcm_frames(&g_engine, buf, 480, &got);
            if (k == 0 && phase == 0 && getenv("RT_POSITIVE_CONTROL")) { void* volatile pc = malloc(16); *(volatile char*)pc = 1; free(pc); usleep(1); }
            g_rt = 0;
            if (phase == 0) { struct timespec ts = { 0, 10 * 1000 * 1000 }; __real_nanosleep(&ts, NULL); }
        }
    }

    g_stopControl = 1;
    if (ctlStarted) pthread_join(ctl, NULL);
    if (scenarios & 64) { ma_ext_limiter_node_uninit(&g_limiter, NULL); ma_ext_reverb_node_uninit(&g_reverb, NULL); }
    if (scenarios & 128) { ma_ext_binaural_node_uninit(&g_binaural, NULL); }
    ma_engine_uninit(&g_engine);

    {
        FILE* f = fopen(outPath, "w"); int s, i;
        fprintf(f, "SUMMARY scenarios=%d blocks=%d", scenarios, 3400);
        for (i = 0; i < K_COUNT; i++) fprintf(f, " %s=%lu", kNames[i], g_count[i]);
        fprintf(f, " end_callbacks=%lu\n", g_endCallbacks);
        for (s = 0; s < g_siteCount; s++) {
            fprintf(f, "SITE %s hits=%lu", kNames[g_sites[s].kind], g_sites[s].hits);
            for (i = 0; i < g_sites[s].depth; i++) fprintf(f, " %p", g_sites[s].frames[i]);
            fprintf(f, "\n");
        }
        fclose(f);
    }
    return 0;
}
