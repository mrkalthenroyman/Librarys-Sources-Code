#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#define MA_NO_ENCODING
#define MA_NO_WAV
#include "miniaudio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct test_backend_state {
    ma_uint32 calls;
} test_backend_state;

static ma_result test_backend_heap_size(void* pUserData, const ma_resampler_config* pConfig, size_t* pHeapSize)
{
    (void)pUserData;
    (void)pConfig;
    *pHeapSize = 0;
    return MA_SUCCESS;
}

static ma_result test_backend_init(void* pUserData, const ma_resampler_config* pConfig, void* pHeap, ma_resampling_backend** ppBackend)
{
    (void)pConfig;
    (void)pHeap;
    *ppBackend = (ma_resampling_backend*)pUserData;
    return MA_SUCCESS;
}

static void test_backend_uninit(void* pUserData, ma_resampling_backend* pBackend, const ma_allocation_callbacks* pAllocationCallbacks)
{
    (void)pUserData;
    (void)pBackend;
    (void)pAllocationCallbacks;
}

static ma_result test_backend_process(void* pUserData, ma_resampling_backend* pBackend, const void* pFramesIn, ma_uint64* pFrameCountIn, void* pFramesOut, ma_uint64* pFrameCountOut)
{
    test_backend_state* pState = (test_backend_state*)pBackend;
    ma_uint64 inputCapacity = (pFrameCountIn != NULL) ? *pFrameCountIn : 0;
    ma_uint64 outputCapacity = (pFrameCountOut != NULL) ? *pFrameCountOut : 0;
    const float* pInput = (const float*)pFramesIn;
    float* pOutput = (float*)pFramesOut;
    ma_uint64 i;

    (void)pUserData;
    pState->calls += 1;

    if (pState->calls == 1) {
        if (pFrameCountIn != NULL) {
            *pFrameCountIn = (inputCapacity > 0) ? 1 : 0;
        }
        if (pFrameCountOut != NULL) {
            *pFrameCountOut = (outputCapacity > 0) ? 1 : 0;
        }
        if (pInput != NULL && pOutput != NULL && inputCapacity > 0 && outputCapacity > 0) {
            pOutput[0] = pInput[0];
        }
        return MA_SUCCESS;
    }

    if (pFrameCountIn != NULL) {
        *pFrameCountIn = (inputCapacity > 3) ? 3 : inputCapacity;
    }
    if (pFrameCountOut != NULL) {
        *pFrameCountOut = (outputCapacity > 2) ? 2 : outputCapacity;
    }

    if (pInput != NULL && pOutput != NULL) {
        ma_uint64 outputCount = (pFrameCountOut != NULL) ? *pFrameCountOut : 0;
        ma_uint64 inputCount = (pFrameCountIn != NULL) ? *pFrameCountIn : 0;
        for (i = 0; i < outputCount; ++i) {
            pOutput[i] = pInput[(i < inputCount) ? i : 0];
        }
    }

    return MA_IO_ERROR;
}

static ma_result test_backend_reset(void* pUserData, ma_resampling_backend* pBackend)
{
    (void)pUserData;
    ((test_backend_state*)pBackend)->calls = 0;
    return MA_SUCCESS;
}

static const ma_resampling_backend_vtable g_testBackendVTable = {
    test_backend_heap_size,
    test_backend_init,
    test_backend_uninit,
    test_backend_process,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    test_backend_reset
};

static int test_direct_resampler_control(void)
{
    ma_data_converter_config config = ma_data_converter_config_init(ma_format_f32, ma_format_f32, 1, 1, 48000, 24000);
    ma_data_converter converter;
    test_backend_state state;
    ma_result result;
    ma_uint64 inputCount = 2048;
    ma_uint64 outputCount = 2048;
    float input[2048] = {0};
    float output[2048] = {0};

    MA_ZERO_OBJECT(&state);
    config.resampling.algorithm = ma_resample_algorithm_custom;
    config.resampling.pBackendVTable = &g_testBackendVTable;
    config.resampling.pBackendUserData = &state;

    result = ma_data_converter_init(&config, NULL, &converter);
    if (result != MA_SUCCESS) {
        return 1;
    }

    result = ma_data_converter_process_pcm_frames(&converter, input, &inputCount, output, &outputCount);
    if (result != MA_SUCCESS || inputCount != 1 || outputCount != 1) {
        ma_data_converter_uninit(&converter, NULL);
        return 2;
    }

    inputCount = 2047;
    outputCount = 2047;
    result = ma_data_converter_process_pcm_frames(&converter, input + 1, &inputCount, output + 1, &outputCount);
    ma_data_converter_uninit(&converter, NULL);

    if (result != MA_IO_ERROR || inputCount != 3 || outputCount != 2 || state.calls != 2) {
        return 3;
    }

    return 0;
}

static int test_converter_path(ma_uint32 channelsIn, ma_uint32 channelsOut)
{
    ma_data_converter_config config = ma_data_converter_config_init(ma_format_s16, ma_format_s24, channelsIn, channelsOut, 48000, 24000);
    ma_data_converter converter;
    test_backend_state state;
    ma_result result;
    ma_uint64 inputCount = 2048;
    ma_uint64 outputCount = 2048;
    size_t inputBytes = (size_t)2048 * channelsIn * sizeof(ma_int16);
    size_t outputBytes = (size_t)2048 * channelsOut * 3;
    ma_int16* pInput = (ma_int16*)malloc(inputBytes);
    ma_uint8* pOutput = (ma_uint8*)malloc(outputBytes);

    if (pInput == NULL || pOutput == NULL) {
        free(pInput);
        free(pOutput);
        return 1;
    }

    memset(pInput, 0, inputBytes);
    memset(pOutput, 0xCD, outputBytes);
    MA_ZERO_OBJECT(&state);

    config.resampling.algorithm = ma_resample_algorithm_custom;
    config.resampling.pBackendVTable = &g_testBackendVTable;
    config.resampling.pBackendUserData = &state;

    result = ma_data_converter_init(&config, NULL, &converter);
    if (result != MA_SUCCESS) {
        free(pInput);
        free(pOutput);
        return 2;
    }

    result = ma_data_converter_process_pcm_frames(&converter, pInput, &inputCount, pOutput, &outputCount);
    ma_data_converter_uninit(&converter, NULL);
    free(pInput);
    free(pOutput);

    if (result != MA_IO_ERROR) {
        return 3;
    }
    if (inputCount != 4 || outputCount != 3) {
        return 4;
    }
    if (state.calls != 2) {
        return 5;
    }

    return 0;
}

int main(void)
{
    int result;

    result = test_direct_resampler_control();
    if (result != 0) {
        printf("FAIL: direct resampler control (%d)\n", result);
        return 1;
    }

    result = test_converter_path(1, 1); /* resampling with format conversion */
    if (result != 0) {
        printf("FAIL: resample/format path (%d)\n", result);
        return 1;
    }

    result = test_converter_path(1, 2); /* resampler before channel conversion */
    if (result != 0) {
        printf("FAIL: resample-first path (%d)\n", result);
        return 1;
    }

    result = test_converter_path(2, 1); /* channel conversion before resampling */
    if (result != 0) {
        printf("FAIL: channels-first path (%d)\n", result);
        return 1;
    }

    puts("DATA_CONVERTER_PARTIAL_PROGRESS=PASS");
    return 0;
}
