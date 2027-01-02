/* Many threads open and decode FLAC at the same instant in a fresh process, so dr_flac's one-time CPU detection runs concurrently.
   Run under ThreadSanitizer; repeat the process many times because the race window is narrow (tools in the Makefile: flac-race). */
#define _GNU_SOURCE
#include "miniaudio.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define THREADS 8
static unsigned char* g_data; static size_t g_size; static int g_go = 0, g_bad = 0;

static void* worker(void* a)
{
    float buf[2048*2]; ma_decoder_config cfg = ma_decoder_config_init(ma_format_f32, 0, 0); ma_decoder dec; ma_uint64 got; (void)a;
    while (!__atomic_load_n(&g_go, __ATOMIC_ACQUIRE)) { }
    cfg.encodingFormat = ma_encoding_format_flac;
    if (ma_decoder_init_memory(g_data, g_size, &cfg, &dec) != MA_SUCCESS) { __atomic_add_fetch(&g_bad, 1, __ATOMIC_RELAXED); return NULL; }
    ma_decoder_read_pcm_frames(&dec, buf, 2048, &got);
    if (got == 0) __atomic_add_fetch(&g_bad, 1, __ATOMIC_RELAXED);
    ma_decoder_uninit(&dec);
    return NULL;
}

int main(int argc, char** argv)
{
    FILE* f; pthread_t t[THREADS]; int i;
    if (argc < 2 || !(f = fopen(argv[1], "rb"))) return 2;
    fseek(f, 0, SEEK_END); g_size = (size_t)ftell(f); rewind(f); g_data = (unsigned char*)malloc(g_size); if (fread(g_data, 1, g_size, f) != g_size) return 2; fclose(f);
    for (i = 0; i < THREADS; i++) pthread_create(&t[i], NULL, worker, NULL);
    __atomic_store_n(&g_go, 1, __ATOMIC_RELEASE);
    for (i = 0; i < THREADS; i++) pthread_join(t[i], NULL);
    return g_bad != 0;
}
