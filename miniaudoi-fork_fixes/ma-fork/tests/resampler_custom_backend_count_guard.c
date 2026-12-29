#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_ENCODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"

#include <stdio.h>

typedef enum
{
    TEST_BACKEND_OVERREPORT_INPUT,
    TEST_BACKEND_OVERREPORT_OUTPUT,
    TEST_BACKEND_PARTIAL_ERROR,
    TEST_BACKEND_VALID_PARTIAL
} test_backend_mode;

typedef struct
{
    test_backend_mode mode;
    ma_uint32 processCalls;
} test_backend_state;

static ma_result test_backend_get_heap_size(void* pUserData, const ma_resampler_config* pConfig, size_t* pHeapSize)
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
    ma_uint64 requestedIn = (pFrameCountIn != NULL) ? *pFrameCountIn : 0;
    ma_uint64 requestedOut = (pFrameCountOut != NULL) ? *pFrameCountOut : 0;

    (void)pUserData;
    (void)pFramesIn;
    (void)pFramesOut;
    pState->processCalls += 1;

    switch (pState->mode) {
        case TEST_BACKEND_OVERREPORT_INPUT:
            if (pFrameCountIn != NULL) {
                *pFrameCountIn = requestedIn + 1;
            }
            if (pFrameCountOut != NULL) {
                *pFrameCountOut = requestedOut;
            }
            return MA_SUCCESS;

        case TEST_BACKEND_OVERREPORT_OUTPUT:
            if (pFrameCountIn != NULL) {
                *pFrameCountIn = requestedIn;
            }
            if (pFrameCountOut != NULL) {
                *pFrameCountOut = requestedOut + 1;
            }
            return MA_SUCCESS;

        case TEST_BACKEND_PARTIAL_ERROR:
            if (pFrameCountIn != NULL) {
                *pFrameCountIn = (requestedIn > 3) ? 3 : requestedIn;
            }
            if (pFrameCountOut != NULL) {
                *pFrameCountOut = (requestedOut > 2) ? 2 : requestedOut;
            }
            return MA_IO_ERROR;

        case TEST_BACKEND_VALID_PARTIAL:
        default:
            if (pFrameCountIn != NULL) {
                *pFrameCountIn = (requestedIn > 4) ? 4 : requestedIn;
            }
            if (pFrameCountOut != NULL) {
                *pFrameCountOut = (requestedOut > 4) ? 4 : requestedOut;
            }
            return MA_SUCCESS;
    }
}

static ma_resampling_backend_vtable g_testBackendVTable = {
    test_backend_get_heap_size,
    test_backend_init,
    test_backend_uninit,
    test_backend_process,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL
};

static ma_result init_test_resampler(test_backend_state* pState, ma_resampler* pResampler)
{
    ma_resampler_config config = ma_resampler_config_init(ma_format_f32, 1, 48000, 24000, ma_resample_algorithm_custom);
    config.pBackendVTable = &g_testBackendVTable;
    config.pBackendUserData = pState;
    return ma_resampler_init(&config, NULL, pResampler);
}

static int test_overreported_input_count(void)
{
    test_backend_state state = { TEST_BACKEND_OVERREPORT_INPUT, 0 };
    ma_resampler resampler;
    float input[8] = {0};
    float output[8] = {0};
    ma_uint64 inputCount = 8;
    ma_uint64 outputCount = 8;
    ma_result result = init_test_resampler(&state, &resampler);
    if (result != MA_SUCCESS) return 1;

    result = ma_resampler_process_pcm_frames(&resampler, input, &inputCount, output, &outputCount);
    ma_resampler_uninit(&resampler, NULL);

    if (result != MA_INVALID_DATA) return 2;
    if (inputCount != 0 || outputCount != 0) return 3;
    if (state.processCalls != 1) return 4;
    return 0;
}

static int test_overreported_output_count(void)
{
    test_backend_state state = { TEST_BACKEND_OVERREPORT_OUTPUT, 0 };
    ma_resampler resampler;
    float input[8] = {0};
    float output[8] = {0};
    ma_uint64 inputCount = 8;
    ma_uint64 outputCount = 8;
    ma_result result = init_test_resampler(&state, &resampler);
    if (result != MA_SUCCESS) return 1;

    result = ma_resampler_process_pcm_frames(&resampler, input, &inputCount, output, &outputCount);
    ma_resampler_uninit(&resampler, NULL);

    if (result != MA_INVALID_DATA) return 2;
    if (inputCount != 0 || outputCount != 0) return 3;
    if (state.processCalls != 1) return 4;
    return 0;
}

static int test_optional_count_pointers(void)
{
    test_backend_state state = { TEST_BACKEND_OVERREPORT_INPUT, 0 };
    ma_resampler resampler;
    float input[8] = {0};
    ma_uint64 inputCount = 8;
    ma_result result = init_test_resampler(&state, &resampler);
    if (result != MA_SUCCESS) return 1;

    result = ma_resampler_process_pcm_frames(&resampler, input, &inputCount, NULL, NULL);
    ma_resampler_uninit(&resampler, NULL);
    if (result != MA_INVALID_DATA || inputCount != 0) return 2;

    state.mode = TEST_BACKEND_OVERREPORT_OUTPUT;
    state.processCalls = 0;
    result = init_test_resampler(&state, &resampler);
    if (result != MA_SUCCESS) return 3;
    {
        float output[8] = {0};
        ma_uint64 outputCount = 8;
        result = ma_resampler_process_pcm_frames(&resampler, NULL, NULL, output, &outputCount);
        ma_resampler_uninit(&resampler, NULL);
        if (result != MA_INVALID_DATA || outputCount != 0) return 4;
    }

    state.processCalls = 0;
    result = init_test_resampler(&state, &resampler);
    if (result != MA_SUCCESS) return 5;
    result = ma_resampler_process_pcm_frames(&resampler, NULL, NULL, NULL, NULL);
    ma_resampler_uninit(&resampler, NULL);
    if (result != MA_INVALID_ARGS || state.processCalls != 0) return 6;

    return 0;
}

static int test_valid_partial_success_is_preserved(void)
{
    test_backend_state state = { TEST_BACKEND_VALID_PARTIAL, 0 };
    ma_resampler resampler;
    float input[8] = {0};
    float output[8] = {0};
    ma_uint64 inputCount = 8;
    ma_uint64 outputCount = 8;
    ma_result result = init_test_resampler(&state, &resampler);
    if (result != MA_SUCCESS) return 1;

    result = ma_resampler_process_pcm_frames(&resampler, input, &inputCount, output, &outputCount);
    ma_resampler_uninit(&resampler, NULL);

    if (result != MA_SUCCESS) return 2;
    if (inputCount != 4 || outputCount != 4) return 3;
    return 0;
}

static int test_valid_partial_progress_is_preserved(void)
{
    test_backend_state state = { TEST_BACKEND_PARTIAL_ERROR, 0 };
    ma_resampler resampler;
    float input[8] = {0};
    float output[8] = {0};
    ma_uint64 inputCount = 8;
    ma_uint64 outputCount = 8;
    ma_result result = init_test_resampler(&state, &resampler);
    if (result != MA_SUCCESS) return 1;

    result = ma_resampler_process_pcm_frames(&resampler, input, &inputCount, output, &outputCount);
    ma_resampler_uninit(&resampler, NULL);

    if (result != MA_IO_ERROR) return 2;
    if (inputCount != 3 || outputCount != 2) return 3;
    return 0;
}

int main(void)
{
    int result;

    result = test_overreported_input_count();
    if (result != 0) {
        printf("FAIL: overreported input count (%d)\n", result);
        return 1;
    }
    result = test_overreported_output_count();
    if (result != 0) {
        printf("FAIL: overreported output count (%d)\n", result);
        return 1;
    }
    result = test_optional_count_pointers();
    if (result != 0) {
        printf("FAIL: optional count pointers (%d)\n", result);
        return 1;
    }
    result = test_valid_partial_success_is_preserved();
    if (result != 0) {
        printf("FAIL: valid partial success (%d)\n", result);
        return 1;
    }
    result = test_valid_partial_progress_is_preserved();
    if (result != 0) {
        printf("FAIL: valid partial progress (%d)\n", result);
        return 1;
    }

    puts("RESAMPLER_CUSTOM_BACKEND_COUNT_GUARD=PASS");
    return 0;
}
