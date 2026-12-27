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
#include <stdlib.h>
#include <string.h>

typedef struct
{
    ma_uint32 reallocCallCount;
    ma_uint32 failOnReallocCall;
} test_allocator_state;

typedef struct
{
    ma_device_type deviceTypes[8];
    char deviceNames[8][64];
    ma_uint32 deviceCount;
    ma_uint32 callbackCallCount;
    ma_bool32 seedCounts;
    ma_uint32 seededPlaybackCount;
    ma_uint32 seededCaptureCount;
    ma_bool32 ignoreCallbackStop;
} test_enumeration_state;

static void* test_realloc(void* p, size_t sizeInBytes, void* pUserData)
{
    test_allocator_state* pState = (test_allocator_state*)pUserData;

    pState->reallocCallCount += 1;
    if (pState->failOnReallocCall != 0 && pState->reallocCallCount >= pState->failOnReallocCall) {
        return NULL;
    }

    return realloc(p, sizeInBytes);
}

static ma_result test_enumerate_devices(ma_context* pContext, ma_enum_devices_callback_proc callback, void* pUserData)
{
    test_enumeration_state* pState = (test_enumeration_state*)pContext->pUserData;
    ma_uint32 i;

    if (pState->seedCounts) {
        pContext->playbackDeviceInfoCount = pState->seededPlaybackCount;
        pContext->captureDeviceInfoCount = pState->seededCaptureCount;
    }

    for (i = 0; i < pState->deviceCount; ++i) {
        ma_device_info deviceInfo;
        ma_bool32 shouldContinue;

        MA_ZERO_OBJECT(&deviceInfo);
        ma_strncpy_s(deviceInfo.name, sizeof(deviceInfo.name), pState->deviceNames[i], (size_t)-1);
        shouldContinue = callback(pContext, pState->deviceTypes[i], &deviceInfo, pUserData);
        pState->callbackCallCount += 1;

        if (!shouldContinue && !pState->ignoreCallbackStop) {
            break;
        }
    }

    return MA_SUCCESS;
}

static ma_result init_test_context(ma_context* pContext, test_enumeration_state* pEnumerationState, test_allocator_state* pAllocatorState)
{
    ma_backend backend;
    ma_result result;

    backend = ma_backend_null;
    result = ma_context_init(&backend, 1, NULL, pContext);
    if (result != MA_SUCCESS) {
        return result;
    }

    pContext->pUserData = pEnumerationState;
    pContext->callbacks.onContextEnumerateDevices = test_enumerate_devices;
    pContext->allocationCallbacks.onRealloc = test_realloc;
    pContext->allocationCallbacks.pUserData = pAllocatorState;
    return MA_SUCCESS;
}

static int test_capacity_planning_boundaries(void)
{
    ma_uint64 maxCount;
    ma_uint64 expectedBytes;
    ma_uint32 newCapacity;
    size_t newSizeInBytes;
    ma_result result;

    maxCount = (ma_uint64)((ma_uint32)-1);
    newCapacity = 17;
    newSizeInBytes = (size_t)0x12345678;
    result = ma_context_get_devices__get_new_buffer_capacity(8, 0, &newCapacity, &newSizeInBytes);
    if (result != MA_SUCCESS || newCapacity != 9 || newSizeInBytes != (size_t)9 * sizeof(ma_device_info)) return 1;

    newCapacity = 17;
    newSizeInBytes = (size_t)0x12345678;
    result = ma_context_get_devices__get_new_buffer_capacity(maxCount - 1, (ma_uint32)(maxCount - 1), &newCapacity, &newSizeInBytes);
    expectedBytes = maxCount * (ma_uint64)sizeof(ma_device_info);
    if (expectedBytes > (ma_uint64)MA_SIZE_MAX) {
        if (result != MA_TOO_BIG || newCapacity != 17 || newSizeInBytes != (size_t)0x12345678) return 2;
    } else {
        if (result != MA_SUCCESS || newCapacity != (ma_uint32)maxCount || (ma_uint64)newSizeInBytes != expectedBytes) return 3;
    }

    newCapacity = 17;
    newSizeInBytes = (size_t)0x12345678;
    result = ma_context_get_devices__get_new_buffer_capacity(maxCount, (ma_uint32)maxCount, &newCapacity, &newSizeInBytes);
    if (result != MA_TOO_BIG || newCapacity != 17 || newSizeInBytes != (size_t)0x12345678) return 4;

    newCapacity = 17;
    newSizeInBytes = (size_t)0x12345678;
    result = ma_context_get_devices__get_new_buffer_capacity(maxCount + 1, (ma_uint32)maxCount, &newCapacity, &newSizeInBytes);
    if (result != MA_TOO_BIG || newCapacity != 17 || newSizeInBytes != (size_t)0x12345678) return 5;

    return 0;
}

static int test_interleaved_enumeration_and_reuse(void)
{
    ma_context context;
    test_enumeration_state enumerationState;
    test_allocator_state allocatorState;
    ma_device_info* pPlaybackInfos;
    ma_device_info* pCaptureInfos;
    ma_uint32 playbackCount;
    ma_uint32 captureCount;
    ma_uint32 reallocCount;
    ma_result result;

    MA_ZERO_OBJECT(&enumerationState);
    MA_ZERO_OBJECT(&allocatorState);
    enumerationState.deviceCount = 4;
    enumerationState.deviceTypes[0] = ma_device_type_capture;
    enumerationState.deviceTypes[1] = ma_device_type_playback;
    enumerationState.deviceTypes[2] = ma_device_type_capture;
    enumerationState.deviceTypes[3] = ma_device_type_playback;
    ma_strcpy_s(enumerationState.deviceNames[0], sizeof(enumerationState.deviceNames[0]), "Capture A");
    ma_strcpy_s(enumerationState.deviceNames[1], sizeof(enumerationState.deviceNames[1]), "Playback A");
    ma_strcpy_s(enumerationState.deviceNames[2], sizeof(enumerationState.deviceNames[2]), "Capture B");
    ma_strcpy_s(enumerationState.deviceNames[3], sizeof(enumerationState.deviceNames[3]), "Playback B");

    result = init_test_context(&context, &enumerationState, &allocatorState);
    if (result != MA_SUCCESS) return 10;

    pPlaybackInfos = NULL;
    pCaptureInfos = NULL;
    playbackCount = 0;
    captureCount = 0;
    result = ma_context_get_devices(&context, &pPlaybackInfos, &playbackCount, &pCaptureInfos, &captureCount);
    if (result != MA_SUCCESS || playbackCount != 2 || captureCount != 2) { ma_context_uninit(&context); return 11; }
    if (pPlaybackInfos == NULL || pCaptureInfos == NULL) { ma_context_uninit(&context); return 12; }
    if (strcmp(pPlaybackInfos[0].name, "Playback A") != 0 || strcmp(pPlaybackInfos[1].name, "Playback B") != 0) { ma_context_uninit(&context); return 13; }
    if (strcmp(pCaptureInfos[0].name, "Capture A") != 0 || strcmp(pCaptureInfos[1].name, "Capture B") != 0) { ma_context_uninit(&context); return 14; }
    if (context.deviceInfoCapacity != 4 || allocatorState.reallocCallCount != 2) { ma_context_uninit(&context); return 15; }

    reallocCount = allocatorState.reallocCallCount;
    enumerationState.deviceCount = 1;
    enumerationState.deviceTypes[0] = ma_device_type_capture;
    ma_strcpy_s(enumerationState.deviceNames[0], sizeof(enumerationState.deviceNames[0]), "Capture Reused");
    enumerationState.callbackCallCount = 0;
    result = ma_context_get_devices(&context, &pPlaybackInfos, &playbackCount, &pCaptureInfos, &captureCount);
    if (result != MA_SUCCESS || playbackCount != 0 || captureCount != 1) { ma_context_uninit(&context); return 16; }
    if (pCaptureInfos == NULL || strcmp(pCaptureInfos[0].name, "Capture Reused") != 0) { ma_context_uninit(&context); return 17; }
    if (allocatorState.reallocCallCount != reallocCount) { ma_context_uninit(&context); return 18; }

    ma_context_uninit(&context);
    return 0;
}

static int test_combined_count_overflow_propagation(void)
{
    ma_context context;
    test_enumeration_state enumerationState;
    test_allocator_state allocatorState;
    ma_device_info* pPlaybackInfos;
    ma_device_info* pCaptureInfos;
    ma_uint32 playbackCount;
    ma_uint32 captureCount;
    ma_result result;
    ma_uint64 maxCount;

    MA_ZERO_OBJECT(&enumerationState);
    MA_ZERO_OBJECT(&allocatorState);
    enumerationState.deviceCount = 1;
    enumerationState.deviceTypes[0] = ma_device_type_playback;
    enumerationState.seedCounts = MA_TRUE;
    enumerationState.seededPlaybackCount = (ma_uint32)((ma_uint64)((ma_uint32)-1) - 1);
    enumerationState.seededCaptureCount = 2;
    maxCount = (ma_uint64)((ma_uint32)-1);

    result = init_test_context(&context, &enumerationState, &allocatorState);
    if (result != MA_SUCCESS) return 20;

    pPlaybackInfos = (ma_device_info*)1;
    pCaptureInfos = (ma_device_info*)1;
    playbackCount = 99;
    captureCount = 99;
    result = ma_context_get_devices(&context, &pPlaybackInfos, &playbackCount, &pCaptureInfos, &captureCount);
    if (result != MA_TOO_BIG) { ma_context_uninit(&context); return 21; }
    if (pPlaybackInfos != NULL || pCaptureInfos != NULL || playbackCount != 0 || captureCount != 0) { ma_context_uninit(&context); return 22; }
    if (allocatorState.reallocCallCount != 0 || enumerationState.callbackCallCount != 1) { ma_context_uninit(&context); return 23; }
    if ((ma_uint64)context.playbackDeviceInfoCount + context.captureDeviceInfoCount <= maxCount) { ma_context_uninit(&context); return 24; }

    ma_context_uninit(&context);
    return 0;
}

static int test_realloc_failure_propagation_and_short_circuit(void)
{
    ma_context context;
    test_enumeration_state enumerationState;
    test_allocator_state allocatorState;
    ma_device_info* pPlaybackInfos;
    ma_device_info* pCaptureInfos;
    ma_uint32 playbackCount;
    ma_uint32 captureCount;
    ma_result result;

    MA_ZERO_OBJECT(&enumerationState);
    MA_ZERO_OBJECT(&allocatorState);
    enumerationState.deviceCount = 4;
    enumerationState.deviceTypes[0] = ma_device_type_playback;
    enumerationState.deviceTypes[1] = ma_device_type_capture;
    enumerationState.deviceTypes[2] = ma_device_type_playback;
    enumerationState.deviceTypes[3] = ma_device_type_capture;
    enumerationState.ignoreCallbackStop = MA_TRUE;
    ma_strcpy_s(enumerationState.deviceNames[0], sizeof(enumerationState.deviceNames[0]), "Playback Before OOM");
    ma_strcpy_s(enumerationState.deviceNames[1], sizeof(enumerationState.deviceNames[1]), "Capture Before OOM");
    ma_strcpy_s(enumerationState.deviceNames[2], sizeof(enumerationState.deviceNames[2]), "Playback Fails");
    ma_strcpy_s(enumerationState.deviceNames[3], sizeof(enumerationState.deviceNames[3]), "Must Not Be Added");
    allocatorState.failOnReallocCall = 2;

    result = init_test_context(&context, &enumerationState, &allocatorState);
    if (result != MA_SUCCESS) return 30;

    pPlaybackInfos = (ma_device_info*)1;
    pCaptureInfos = (ma_device_info*)1;
    playbackCount = 99;
    captureCount = 99;
    result = ma_context_get_devices(&context, &pPlaybackInfos, &playbackCount, &pCaptureInfos, &captureCount);
    if (result != MA_OUT_OF_MEMORY) { ma_context_uninit(&context); return 31; }
    if (pPlaybackInfos != NULL || pCaptureInfos != NULL || playbackCount != 0 || captureCount != 0) { ma_context_uninit(&context); return 32; }
    if (allocatorState.reallocCallCount != 2 || enumerationState.callbackCallCount != 4) { ma_context_uninit(&context); return 33; }
    if (context.deviceInfoCapacity != 2 || context.pDeviceInfos == NULL) { ma_context_uninit(&context); return 34; }
    if (context.playbackDeviceInfoCount != 1 || context.captureDeviceInfoCount != 1) { ma_context_uninit(&context); return 35; }
    if (strcmp(context.pDeviceInfos[0].name, "Playback Before OOM") != 0 || strcmp(context.pDeviceInfos[1].name, "Capture Before OOM") != 0) { ma_context_uninit(&context); return 36; }

    ma_context_uninit(&context);
    return 0;
}

int main(void)
{
    int result;

    result = test_capacity_planning_boundaries();
    if (result != 0) return result;
    result = test_interleaved_enumeration_and_reuse();
    if (result != 0) return result;
    result = test_combined_count_overflow_propagation();
    if (result != 0) return result;
    result = test_realloc_failure_propagation_and_short_circuit();
    if (result != 0) return result;

    puts("DEVICE_ENUM_CAPACITY_RESULT=PASS checks=24");
    return 0;
}
