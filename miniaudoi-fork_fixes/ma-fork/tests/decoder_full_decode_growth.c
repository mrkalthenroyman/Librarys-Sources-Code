#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#include "miniaudio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    ma_uint32 backendUninitCount;
    ma_uint32 cacheFreeCount;
    ma_uint32 pcmBufferFreeCount;
    ma_uint32 reallocCallCount;
    ma_uint32 initialAllocCallCount;
    ma_uint32 growthAllocCallCount;
    ma_bool32 failInitialAllocation;
    ma_bool32 failGrowthAllocation;
    ma_bool32 failRead;
    void* pInputCache;
} test_state;

typedef struct
{
    ma_data_source_base base;
    test_state* pState;
    ma_uint64 remainingFrames;
    ma_uint32 readCallCount;
} test_source;

static ma_uint32 g_checkCount = 0;

#define CHECK(id, condition) do { \
    g_checkCount += 1; \
    if (!(condition)) { \
        printf("FAIL: check %u at line %d\n", (unsigned int)(id), __LINE__); \
        return (id); \
    } \
} while (0)

static ma_result test_source_read(ma_data_source* pDataSource, void* pFramesOut, ma_uint64 frameCount, ma_uint64* pFramesRead)
{
    test_source* pSource = (test_source*)pDataSource;
    ma_uint64 framesToRead;

    pSource->readCallCount += 1;
    if (pFramesRead != NULL) {
        *pFramesRead = 0;
    }

    if (pSource->pState->failRead) {
        return MA_ERROR;
    }

    framesToRead = pSource->remainingFrames;
    if (framesToRead > frameCount) {
        framesToRead = frameCount;
    }

    if (framesToRead == 0) {
        return MA_AT_END;
    }

    if (pFramesOut != NULL) {
        memset(pFramesOut, 0, (size_t)framesToRead * 4);
    }

    pSource->remainingFrames -= framesToRead;
    if (pFramesRead != NULL) {
        *pFramesRead = framesToRead;
    }

    return MA_SUCCESS;
}

static ma_result test_source_get_data_format(ma_data_source* pDataSource, ma_format* pFormat, ma_uint32* pChannels, ma_uint32* pSampleRate, ma_channel* pChannelMap, size_t channelMapCap)
{
    (void)pDataSource;
    (void)pChannelMap;
    (void)channelMapCap;

    if (pFormat != NULL) {
        *pFormat = ma_format_s16;
    }
    if (pChannels != NULL) {
        *pChannels = 2;
    }
    if (pSampleRate != NULL) {
        *pSampleRate = 44100;
    }

    return MA_SUCCESS;
}

static const ma_data_source_vtable g_testSourceVTable =
{
    test_source_read,
    NULL,
    test_source_get_data_format,
    NULL,
    NULL,
    NULL,
    MA_DATA_SOURCE_SELF_MANAGED_RANGE_AND_LOOP_POINT
};

static const ma_data_source_vtable g_testDecoderDataSourceVTable =
{
    NULL, NULL, NULL, NULL, NULL, NULL, 0
};

static void test_decoder_backend_uninit(void* pUserData, ma_data_source* pBackend, const ma_allocation_callbacks* pAllocationCallbacks)
{
    test_state* pState = (test_state*)pUserData;
    (void)pBackend;
    (void)pAllocationCallbacks;
    pState->backendUninitCount += 1;
}

static const ma_decoding_backend_vtable g_testDecoderBackendVTable =
{
    NULL, NULL, NULL, NULL, test_decoder_backend_uninit
};

static void* test_realloc(void* p, size_t size, void* pUserData)
{
    test_state* pState = (test_state*)pUserData;
    pState->reallocCallCount += 1;

    if (p == NULL) {
        pState->initialAllocCallCount += 1;
        if (pState->failInitialAllocation) {
            return NULL;
        }
        return malloc(size);
    }

    pState->growthAllocCallCount += 1;
    if (pState->failGrowthAllocation) {
        return NULL;
    }

    return realloc(p, size);
}

static void* test_malloc(size_t size, void* pUserData)
{
    (void)pUserData;
    return malloc(size);
}

static void test_free(void* p, void* pUserData)
{
    test_state* pState = (test_state*)pUserData;

    if (p == pState->pInputCache) {
        pState->cacheFreeCount += 1;
        pState->pInputCache = NULL;
    } else {
        pState->pcmBufferFreeCount += 1;
    }

    free(p);
}

static ma_result test_init_decoder(ma_decoder* pDecoder, test_source* pSource, test_state* pState, ma_uint64 remainingFrames)
{
    ma_data_source_config sourceConfig;
    ma_data_source_config decoderDataSourceConfig;
    ma_result result;

    MA_ZERO_OBJECT(pDecoder);
    MA_ZERO_OBJECT(pSource);

    sourceConfig = ma_data_source_config_init();
    sourceConfig.vtable = &g_testSourceVTable;
    result = ma_data_source_init(&sourceConfig, (ma_data_source*)pSource);
    if (result != MA_SUCCESS) {
        return result;
    }

    decoderDataSourceConfig = ma_data_source_config_init();
    decoderDataSourceConfig.vtable = &g_testDecoderDataSourceVTable;
    result = ma_data_source_init(&decoderDataSourceConfig, (ma_data_source*)&pDecoder->ds);
    if (result != MA_SUCCESS) {
        ma_data_source_uninit((ma_data_source*)pSource);
        return result;
    }

    pSource->pState = pState;
    pSource->remainingFrames = remainingFrames;

    pDecoder->pBackend = (ma_data_source*)pSource;
    pDecoder->pBackendVTable = &g_testDecoderBackendVTable;
    pDecoder->pBackendUserData = pState;
    pDecoder->outputFormat = ma_format_s16;
    pDecoder->outputChannels = 2;
    pDecoder->outputSampleRate = 44100;
    pDecoder->converter.isPassthrough = MA_TRUE;

    pDecoder->allocationCallbacks.pUserData = pState;
    pDecoder->allocationCallbacks.onMalloc = test_malloc;
    pDecoder->allocationCallbacks.onRealloc = test_realloc;
    pDecoder->allocationCallbacks.onFree = test_free;

    pDecoder->pInputCache = malloc(16);
    if (pDecoder->pInputCache == NULL) {
        ma_data_source_uninit((ma_data_source*)pSource);
        ma_data_source_uninit((ma_data_source*)&pDecoder->ds);
        return MA_OUT_OF_MEMORY;
    }
    pState->pInputCache = pDecoder->pInputCache;

    return MA_SUCCESS;
}

static int test_capacity_helper(void)
{
    ma_uint64 newCapacity;
    size_t newBytes;
    ma_result result;

    newCapacity = 0;
    newBytes = 0;
    result = ma_decoder_get_full_decode_buffer_capacity(0, 4, &newCapacity, &newBytes);
    CHECK(1, result == MA_SUCCESS && newCapacity == 4096 && newBytes == (size_t)16384);

    result = ma_decoder_get_full_decode_buffer_capacity(4096, 4, &newCapacity, &newBytes);
    CHECK(2, result == MA_SUCCESS && newCapacity == 8192 && newBytes == (size_t)32768);

    newCapacity = 0x12345678;
    newBytes = (size_t)0x12345678;
    result = ma_decoder_get_full_decode_buffer_capacity(0, 0, &newCapacity, &newBytes);
    CHECK(3, result == MA_INVALID_DATA && newCapacity == 0x12345678 && newBytes == (size_t)0x12345678);

    result = ma_decoder_get_full_decode_buffer_capacity((ma_uint64)-1 / 2 + 1, 1, &newCapacity, &newBytes);
    CHECK(4, result == MA_TOO_BIG && newCapacity == 0x12345678 && newBytes == (size_t)0x12345678);

    result = ma_decoder_get_full_decode_buffer_capacity(1, (ma_uint64)MA_SIZE_MAX / 2, &newCapacity, &newBytes);
    CHECK(5, result == MA_SUCCESS && newCapacity == 2 && newBytes == ((size_t)MA_SIZE_MAX - 1));

    newCapacity = 0x12345678;
    newBytes = (size_t)0x12345678;
    result = ma_decoder_get_full_decode_buffer_capacity(1, (ma_uint64)MA_SIZE_MAX / 2 + 1, &newCapacity, &newBytes);
    CHECK(6, result == MA_TOO_BIG && newCapacity == 0x12345678 && newBytes == (size_t)0x12345678);

    result = ma_decoder_get_full_decode_buffer_capacity(0, (ma_uint64)-1, &newCapacity, &newBytes);
    CHECK(7, result == MA_TOO_BIG && newCapacity == 0x12345678 && newBytes == (size_t)0x12345678);

    if (sizeof(size_t) < sizeof(ma_uint64)) {
        result = ma_decoder_get_full_decode_buffer_capacity(1, (ma_uint64)MA_SIZE_MAX + 1, &newCapacity, &newBytes);
        CHECK(8, result == MA_TOO_BIG && newCapacity == 0x12345678 && newBytes == (size_t)0x12345678);
    } else {
        result = ma_decoder_get_full_decode_buffer_capacity((ma_uint64)-1, 1, &newCapacity, &newBytes);
        CHECK(8, result == MA_TOO_BIG && newCapacity == 0x12345678 && newBytes == (size_t)0x12345678);
    }

    return 0;
}

static int test_initial_allocation_failure_cleanup(void)
{
    ma_decoder decoder;
    test_source source;
    test_state state;
    ma_uint64 frameCount;
    void* pPCMFrames;
    ma_result result;

    MA_ZERO_OBJECT(&state);
    state.failInitialAllocation = MA_TRUE;

    result = test_init_decoder(&decoder, &source, &state, 8);
    CHECK(9, result == MA_SUCCESS);

    frameCount = 123;
    pPCMFrames = (void*)1;
    result = ma_decoder__full_decode_and_uninit(&decoder, NULL, &frameCount, &pPCMFrames);
    CHECK(10, result == MA_OUT_OF_MEMORY);
    CHECK(11, frameCount == 0 && pPCMFrames == NULL);
    CHECK(12, state.initialAllocCallCount == 1 && state.pcmBufferFreeCount == 0);
    CHECK(13, state.backendUninitCount == 1 && state.cacheFreeCount == 1);

    ma_data_source_uninit((ma_data_source*)&source);
    return 0;
}

static int test_growth_allocation_failure_cleanup(void)
{
    ma_decoder decoder;
    test_source source;
    test_state state;
    ma_uint64 frameCount;
    void* pPCMFrames;
    ma_result result;

    MA_ZERO_OBJECT(&state);
    state.failGrowthAllocation = MA_TRUE;

    result = test_init_decoder(&decoder, &source, &state, 4097);
    CHECK(14, result == MA_SUCCESS);

    frameCount = 123;
    pPCMFrames = (void*)1;
    result = ma_decoder__full_decode_and_uninit(&decoder, NULL, &frameCount, &pPCMFrames);
    CHECK(15, result == MA_OUT_OF_MEMORY);
    CHECK(16, frameCount == 0 && pPCMFrames == NULL);
    CHECK(17, state.initialAllocCallCount == 1 && state.growthAllocCallCount == 1 && source.readCallCount == 1);
    CHECK(18, state.pcmBufferFreeCount == 1 && state.backendUninitCount == 1 && state.cacheFreeCount == 1);

    ma_data_source_uninit((ma_data_source*)&source);
    return 0;
}

static int test_read_error_cleanup(void)
{
    ma_decoder decoder;
    test_source source;
    test_state state;
    ma_uint64 frameCount;
    void* pPCMFrames;
    ma_result result;

    MA_ZERO_OBJECT(&state);
    state.failRead = MA_TRUE;

    result = test_init_decoder(&decoder, &source, &state, 32);
    CHECK(19, result == MA_SUCCESS);

    frameCount = 123;
    pPCMFrames = (void*)1;
    result = ma_decoder__full_decode_and_uninit(&decoder, NULL, &frameCount, &pPCMFrames);
    CHECK(20, result == MA_ERROR);
    CHECK(21, frameCount == 0 && pPCMFrames == NULL);
    CHECK(22, state.pcmBufferFreeCount == 1 && state.backendUninitCount == 1 && state.cacheFreeCount == 1);

    ma_data_source_uninit((ma_data_source*)&source);
    return 0;
}

static int test_successful_full_decode(void)
{
    ma_decoder decoder;
    test_source source;
    test_state state;
    ma_uint64 frameCount;
    void* pPCMFrames;
    ma_result result;

    MA_ZERO_OBJECT(&state);
    result = test_init_decoder(&decoder, &source, &state, 5);
    CHECK(23, result == MA_SUCCESS);

    frameCount = 123;
    pPCMFrames = NULL;
    result = ma_decoder__full_decode_and_uninit(&decoder, NULL, &frameCount, &pPCMFrames);
    CHECK(24, result == MA_SUCCESS && frameCount == 5 && pPCMFrames != NULL);
    CHECK(25, state.backendUninitCount == 1 && state.cacheFreeCount == 1 && state.pcmBufferFreeCount == 0);

    ma_free(pPCMFrames, &decoder.allocationCallbacks);
    CHECK(26, state.pcmBufferFreeCount == 1);
    ma_data_source_uninit((ma_data_source*)&source);
    return 0;
}

int main(void)
{
    int result;

    result = test_capacity_helper();
    if (result != 0) return result;
    result = test_initial_allocation_failure_cleanup();
    if (result != 0) return result;
    result = test_growth_allocation_failure_cleanup();
    if (result != 0) return result;
    result = test_read_error_cleanup();
    if (result != 0) return result;
    result = test_successful_full_decode();
    if (result != 0) return result;

    printf("DECODER_FULL_DECODE_GROWTH_RESULT=PASS checks=%u\n", (unsigned int)g_checkCount);
    return 0;
}
