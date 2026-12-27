/*
CoreAudio default-device tracker capacity and allocator-policy regression.

This test exercises the platform-independent checked capacity helper and the
library-default allocation route used by the process-global tracker. It does
not compile MA_APPLE_DESKTOP or validate AudioUnit/listener lifecycle behavior.
*/
#include <stddef.h>
#include <stdlib.h>

typedef struct
{
    size_t reallocCount;
    size_t freeCount;
} test_context_allocator;

static size_t g_GlobalReallocCount;
static size_t g_GlobalFreeCount;
static size_t g_ContextReallocCount;
static size_t g_ContextFreeCount;
static int g_FailNextGlobalRealloc;

static void* test_global_realloc(void* p, size_t sizeInBytes)
{
    g_GlobalReallocCount += 1;
    if (g_FailNextGlobalRealloc) {
        g_FailNextGlobalRealloc = 0;
        return NULL;
    }
    return realloc(p, sizeInBytes);
}

static void test_global_free(void* p)
{
    g_GlobalFreeCount += 1;
    free(p);
}

static void* test_context_realloc(void* p, size_t sizeInBytes, void* pUserData)
{
    test_context_allocator* pAllocator = (test_context_allocator*)pUserData;
    pAllocator->reallocCount += 1;
    g_ContextReallocCount += 1;
    return realloc(p, sizeInBytes);
}

static void test_context_free(void* p, void* pUserData)
{
    test_context_allocator* pAllocator = (test_context_allocator*)pUserData;
    pAllocator->freeCount += 1;
    g_ContextFreeCount += 1;
    free(p);
}

#define MA_REALLOC(p, sz) test_global_realloc((p), (sz))
#define MA_FREE(p)        test_global_free((p))
#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#define MA_NO_WASAPI
#define MA_NO_DSOUND
#define MA_NO_WINMM
#define MA_NO_COREAUDIO
#define MA_NO_SNDIO
#define MA_NO_AUDIO4
#define MA_NO_OSS
#define MA_NO_PULSEAUDIO
#define MA_NO_ALSA
#define MA_NO_JACK
#define MA_NO_AAUDIO
#define MA_NO_OPENSL
#define MA_NO_WEBAUDIO
#define MA_NO_CUSTOM
#include "miniaudio.h"
#include <stdio.h>
#include <string.h>

static int test_capacity_basic(void)
{
    ma_uint32 newCapacity;
    size_t newSizeInBytes;
    ma_result result;

    newCapacity = 99;
    newSizeInBytes = (size_t)0x12345678;
    result = ma_device__coreaudio_get_new_tracked_device_capacity(0, 0, sizeof(void*), &newCapacity, &newSizeInBytes);
    if (result != MA_SUCCESS || newCapacity != 1 || newSizeInBytes != sizeof(void*)) return 1;

    result = ma_device__coreaudio_get_new_tracked_device_capacity(1, 1, sizeof(void*), &newCapacity, &newSizeInBytes);
    if (result != MA_SUCCESS || newCapacity != 2 || newSizeInBytes != (size_t)2 * sizeof(void*)) return 2;

    result = ma_device__coreaudio_get_new_tracked_device_capacity(63, 64, sizeof(void*), &newCapacity, &newSizeInBytes);
    if (result != MA_SUCCESS || newCapacity != 128 || newSizeInBytes != (size_t)128 * sizeof(void*)) return 3;

    result = ma_device__coreaudio_get_new_tracked_device_capacity(6, 0, sizeof(void*), &newCapacity, &newSizeInBytes);
    if (result != MA_SUCCESS || newCapacity != 7 || newSizeInBytes != (size_t)7 * sizeof(void*)) return 4;

    return 0;
}

static int test_capacity_uint32_boundaries(void)
{
    ma_uint32 maxCount;
    ma_uint32 newCapacity;
    size_t newSizeInBytes;
    ma_uint64 expectedBytes;
    ma_result result;

    maxCount = (ma_uint32)-1;
    newCapacity = 71;
    newSizeInBytes = (size_t)0x12345678;
    result = ma_device__coreaudio_get_new_tracked_device_capacity((ma_uint32)0x80000000U, (ma_uint32)0x80000000U, sizeof(void*), &newCapacity, &newSizeInBytes);
    expectedBytes = (ma_uint64)maxCount * (ma_uint64)sizeof(void*);
    if (expectedBytes > (ma_uint64)MA_SIZE_MAX) {
        if (result != MA_TOO_BIG || newCapacity != 71 || newSizeInBytes != (size_t)0x12345678) return 10;
    } else {
        if (result != MA_SUCCESS || newCapacity != maxCount || (ma_uint64)newSizeInBytes != expectedBytes) return 11;
    }

    newCapacity = 72;
    newSizeInBytes = (size_t)0x23456789;
    result = ma_device__coreaudio_get_new_tracked_device_capacity(maxCount - 1, maxCount - 1, sizeof(void*), &newCapacity, &newSizeInBytes);
    if (expectedBytes > (ma_uint64)MA_SIZE_MAX) {
        if (result != MA_TOO_BIG || newCapacity != 72 || newSizeInBytes != (size_t)0x23456789) return 12;
    } else {
        if (result != MA_SUCCESS || newCapacity != maxCount || (ma_uint64)newSizeInBytes != expectedBytes) return 13;
    }

    newCapacity = 73;
    newSizeInBytes = (size_t)0x3456789A;
    result = ma_device__coreaudio_get_new_tracked_device_capacity(maxCount, maxCount, sizeof(void*), &newCapacity, &newSizeInBytes);
    if (result != MA_TOO_BIG || newCapacity != 73 || newSizeInBytes != (size_t)0x3456789A) return 14;

    newCapacity = 74;
    newSizeInBytes = (size_t)0x456789AB;
    result = ma_device__coreaudio_get_new_tracked_device_capacity(maxCount, 0, sizeof(void*), &newCapacity, &newSizeInBytes);
    if (result != MA_TOO_BIG || newCapacity != 74 || newSizeInBytes != (size_t)0x456789AB) return 15;

    return 0;
}

static int test_invalid_arguments_and_transactionality(void)
{
    ma_uint32 newCapacity;
    size_t newSizeInBytes;
    ma_result result;

    newCapacity = 81;
    newSizeInBytes = (size_t)0x56789ABC;
    result = ma_device__coreaudio_get_new_tracked_device_capacity(0, 0, 0, &newCapacity, &newSizeInBytes);
    if (result != MA_INVALID_ARGS || newCapacity != 81 || newSizeInBytes != (size_t)0x56789ABC) return 20;

    result = ma_device__coreaudio_get_new_tracked_device_capacity(0, 0, sizeof(void*), NULL, &newSizeInBytes);
    if (result != MA_INVALID_ARGS || newSizeInBytes != (size_t)0x56789ABC) return 21;

    result = ma_device__coreaudio_get_new_tracked_device_capacity(0, 0, sizeof(void*), &newCapacity, NULL);
    if (result != MA_INVALID_ARGS || newCapacity != 81) return 22;

    result = ma_device__coreaudio_get_new_tracked_device_capacity(0, 0, sizeof(void*), &newCapacity, &newSizeInBytes);
    if (result != MA_SUCCESS || newCapacity != 1 || newSizeInBytes != sizeof(void*)) return 23;

    return 0;
}

static int test_reservation_failure_is_transactional(void)
{
    ma_device** pTrackedDevices;
    ma_device** pOriginalDevices;
    ma_uint32 trackedDeviceCap;
    size_t reallocCount;
    ma_result result;

    pTrackedDevices = NULL;
    trackedDeviceCap = 0;
    g_GlobalReallocCount = 0;
    g_GlobalFreeCount = 0;

    /* Initial-allocation failure must leave both pointer and capacity unchanged. */
    g_FailNextGlobalRealloc = 1;
    result = ma_device__coreaudio_reserve_tracked_device_array(&pTrackedDevices, &trackedDeviceCap, 0, sizeof(void*));
    if (result != MA_OUT_OF_MEMORY || pTrackedDevices != NULL || trackedDeviceCap != 0) return 40;

    result = ma_device__coreaudio_reserve_tracked_device_array(&pTrackedDevices, &trackedDeviceCap, 0, sizeof(void*));
    if (result != MA_SUCCESS || pTrackedDevices == NULL || trackedDeviceCap != 1) return 41;
    pOriginalDevices = pTrackedDevices;

    /* A byte-count overflow must be rejected before realloc and leave the live state untouched. */
    reallocCount = g_GlobalReallocCount;
    result = ma_device__coreaudio_reserve_tracked_device_array(&pTrackedDevices, &trackedDeviceCap, 1, MA_SIZE_MAX);
    if (result != MA_TOO_BIG || pTrackedDevices != pOriginalDevices || trackedDeviceCap != 1 || g_GlobalReallocCount != reallocCount) return 47;

    /* Failed growth must preserve the live allocation and its old capacity. */
    g_FailNextGlobalRealloc = 1;
    result = ma_device__coreaudio_reserve_tracked_device_array(&pTrackedDevices, &trackedDeviceCap, 1, sizeof(void*));
    if (result != MA_OUT_OF_MEMORY || pTrackedDevices != pOriginalDevices || trackedDeviceCap != 1) return 42;

    result = ma_device__coreaudio_reserve_tracked_device_array(&pTrackedDevices, &trackedDeviceCap, 1, sizeof(void*));
    if (result != MA_SUCCESS || pTrackedDevices == NULL || trackedDeviceCap != 2) return 43;

    reallocCount = g_GlobalReallocCount;
    result = ma_device__coreaudio_reserve_tracked_device_array(&pTrackedDevices, &trackedDeviceCap, 0, sizeof(void*));
    if (result != MA_SUCCESS || trackedDeviceCap != 2 || g_GlobalReallocCount != reallocCount) return 44;

    result = ma_device__coreaudio_reserve_tracked_device_array(&pTrackedDevices, &trackedDeviceCap, (ma_uint32)-1, sizeof(void*));
    if (result != MA_TOO_BIG || trackedDeviceCap != 2 || g_GlobalReallocCount != reallocCount) return 45;

    ma_free(pTrackedDevices, NULL);
    if (g_GlobalFreeCount != 1) return 46;
    return 0;
}

static int test_global_allocator_is_context_independent(void)
{
    test_context_allocator allocatorA;
    test_context_allocator allocatorB;
    ma_allocation_callbacks callbacksA;
    ma_allocation_callbacks callbacksB;
    void* p;

    memset(&allocatorA, 0, sizeof(allocatorA));
    memset(&allocatorB, 0, sizeof(allocatorB));
    memset(&callbacksA, 0, sizeof(callbacksA));
    memset(&callbacksB, 0, sizeof(callbacksB));

    callbacksA.onRealloc = test_context_realloc;
    callbacksA.onFree = test_context_free;
    callbacksA.pUserData = &allocatorA;
    callbacksB.onRealloc = test_context_realloc;
    callbacksB.onFree = test_context_free;
    callbacksB.pUserData = &allocatorB;

    g_GlobalReallocCount = 0;
    g_GlobalFreeCount = 0;
    g_ContextReallocCount = 0;
    g_ContextFreeCount = 0;

    /* This is the exact allocator form used by the process-global tracker. */
    p = ma_realloc(NULL, sizeof(void*) * 4, NULL);
    if (p == NULL || g_GlobalReallocCount != 1) return 30;
    ma_free(p, NULL);
    if (g_GlobalFreeCount != 1) return 31;

    /* Two distinct context callback sets remain untouched by those global operations. */
    if (allocatorA.reallocCount != 0 || allocatorA.freeCount != 0) return 32;
    if (allocatorB.reallocCount != 0 || allocatorB.freeCount != 0) return 33;
    if (g_ContextReallocCount != 0 || g_ContextFreeCount != 0) return 34;

    /* Prove the callback counters themselves are live, without allocating any tracker memory through them. */
    p = ma_realloc(NULL, sizeof(void*), &callbacksA);
    if (p == NULL || allocatorA.reallocCount != 1) return 35;
    ma_free(p, &callbacksA);
    if (allocatorA.freeCount != 1) return 36;

    p = ma_realloc(NULL, sizeof(void*), &callbacksB);
    if (p == NULL || allocatorB.reallocCount != 1) return 37;
    ma_free(p, &callbacksB);
    if (allocatorB.freeCount != 1) return 38;

    return 0;
}

int main(void)
{
    int result;

    result = test_capacity_basic();
    if (result != 0) return result;
    result = test_capacity_uint32_boundaries();
    if (result != 0) return result;
    result = test_invalid_arguments_and_transactionality();
    if (result != 0) return result;
    result = test_reservation_failure_is_transactional();
    if (result != 0) return result;
    result = test_global_allocator_is_context_independent();
    if (result != 0) return result;

    puts("COREAUDIO_TRACKING_SIZE_GUARDS_RESULT=PASS checks=29");
    return 0;
}
