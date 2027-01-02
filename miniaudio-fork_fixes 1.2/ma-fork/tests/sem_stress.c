/* Stress test for ma_semaphore and the resource manager job queue (which is built on it). */
#define _GNU_SOURCE
#include "miniaudio.h"
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define PRODUCERS 4
#define CONSUMERS 3
#define POSTS_PER_PRODUCER 150000
static ma_semaphore g_sem;
static volatile int g_consumed[CONSUMERS];
static const int g_total = PRODUCERS * POSTS_PER_PRODUCER;

static void* producer(void* a) { int i; (void)a; for (i = 0; i < POSTS_PER_PRODUCER; i++) ma_semaphore_release(&g_sem); return NULL; }
static void* consumer(void* a) {
    int id = (int)(size_t)a; int share = g_total / CONSUMERS + ((id < g_total % CONSUMERS) ? 1 : 0), i;
    for (i = 0; i < share; i++) { ma_semaphore_wait(&g_sem); g_consumed[id]++; }
    return NULL;
}

int main(void)
{
    pthread_t p[PRODUCERS], c[CONSUMERS]; int i, sum = 0, fails = 0;
    if (ma_semaphore_init(0, &g_sem) != MA_SUCCESS) { puts("FAIL init"); return 1; }
    for (i = 0; i < CONSUMERS; i++) pthread_create(&c[i], NULL, consumer, (void*)(size_t)i);
    for (i = 0; i < PRODUCERS; i++) pthread_create(&p[i], NULL, producer, NULL);
    for (i = 0; i < PRODUCERS; i++) pthread_join(p[i], NULL);
    for (i = 0; i < CONSUMERS; i++) pthread_join(c[i], NULL);
    for (i = 0; i < CONSUMERS; i++) sum += g_consumed[i];
    printf("semaphore: posted=%d consumed=%d  %s\n", g_total, sum, sum == g_total ? "OK" : "LOST/EXTRA WAKEUPS");
    if (sum != g_total) fails++;
    ma_semaphore_uninit(&g_sem);

    /* Resource manager: many concurrent async loads through the job queue, waited on via fences. */
    {
        ma_resource_manager_config rc = ma_resource_manager_config_init();
        ma_resource_manager rm; ma_fence fence; ma_resource_manager_data_source ds[64]; int k, ok = 0;
        rc.decodedFormat = ma_format_f32; rc.decodedChannels = 2; rc.decodedSampleRate = 48000; rc.jobThreadCount = 4;
        if (ma_resource_manager_init(&rc, &rm) != MA_SUCCESS) { puts("FAIL rm init"); return 1; }
        ma_fence_init(&fence);
        for (k = 0; k < 64; k++) {
            ma_uint32 f = MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_ASYNC | ((k % 2) ? MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_STREAM : MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_DECODE);
            const char* path = (k % 3 == 0) ? "/tmp/rt/tone.flac" : (k % 3 == 1) ? "/tmp/rt/tone.mp3" : "/tmp/rt/tone.wav";
            ma_resource_manager_pipeline_notifications n = ma_resource_manager_pipeline_notifications_init();
            n.init.pFence = &fence;
            if (ma_resource_manager_data_source_init(&rm, path, f, &n, &ds[k]) == MA_SUCCESS) ok++;
        }
        ma_fence_wait(&fence);
        for (k = 0; k < 64; k++) ma_resource_manager_data_source_uninit(&ds[k]);
        ma_fence_uninit(&fence);
        ma_resource_manager_uninit(&rm);
        printf("resource manager: %d/64 async loads completed and torn down  %s\n", ok, ok == 64 ? "OK" : "FAIL");
        if (ok != 64) fails++;
    }
    puts(fails ? "RESULT: FAIL" : "RESULT: PASS");
    return fails != 0;
}
