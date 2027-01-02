/* Many threads create and use resamplers at the same moment in a fresh process: exercises the lazy shared-table build. */
#define _GNU_SOURCE
#include "miniaudio.h"
#include "ma_ext_resampler.h"
#include <pthread.h>
#include <stdio.h>
#include <math.h>

#define THREADS 8
static ma_ext_resampler_config g_cfg;
static int g_go = 0;
static int g_bad = 0;

static void* worker(void* a)
{
    int id = (int)(size_t)a, iter;
    while (!__atomic_load_n(&g_go, __ATOMIC_ACQUIRE)) { }
    for (iter = 0; iter < 20; iter++) {
        ma_resampler_config rc = ma_resampler_config_init(ma_format_f32, 2, 44100, 48000, ma_resample_algorithm_custom);
        ma_resampler rs; static __thread float in[4410*2], out[6000*2]; ma_uint64 ri = 4410, ro = 6000, i; double e = 0;
        rc.pBackendVTable = ma_ext_resampler_get_vtable(); rc.pBackendUserData = &g_cfg;
        if (ma_resampler_init(&rc, NULL, &rs) != MA_SUCCESS) { __atomic_add_fetch(&g_bad, 1, __ATOMIC_RELAXED); return NULL; }
        for (i = 0; i < 4410; i++) { in[2*i] = in[2*i+1] = 0.5f*sinf(6.2831853f*1000.0f*(float)i/44100.0f + (float)id); }
        ma_resampler_process_pcm_frames(&rs, in, &ri, out, &ro);
        for (i = 200; i < ro; i++) e += (double)out[2*i]*out[2*i];
        if (!(e > 1.0) || !isfinite(e)) { __atomic_add_fetch(&g_bad, 1, __ATOMIC_RELAXED); }
        ma_resampler_uninit(&rs, NULL);
    }
    return NULL;
}

int main(void)
{
    pthread_t t[THREADS]; int i;
    g_cfg = ma_ext_resampler_config_init(ma_ext_resampler_quality_best);   /* The 128 KB table is built by whichever thread gets there first. */
    for (i = 0; i < THREADS; i++) pthread_create(&t[i], NULL, worker, (void*)(size_t)i);
    __atomic_store_n(&g_go, 1, __ATOMIC_RELEASE);
    for (i = 0; i < THREADS; i++) pthread_join(t[i], NULL);
    printf("%d threads x 20 resamplers, bad results: %d -> %s\n", THREADS, g_bad, g_bad ? "FAIL" : "PASS");
    return g_bad != 0;
}
