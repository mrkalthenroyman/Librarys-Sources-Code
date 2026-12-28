#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#include "miniaudio.h"

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    ma_uint32 freeCount;
    ma_uint32 backendUninitCount;
    ma_uint32 pageAllocationCount;
} test_state;

typedef struct
{
    ma_data_source_base base;
} test_data_source;

static ma_uint32 g_checkCount = 0;

#define CHECK(id, condition) do { \
    g_checkCount += 1; \
    if (!(condition)) { \
        printf("FAIL: check %u at line %d\n", (unsigned int)(id), __LINE__); \
        return (id); \
    } \
} while (0)

static ma_result test_data_source_get_length(ma_data_source* pDataSource, ma_uint64* pLength)
{
    (void)pDataSource;
    *pLength = 0;
    return MA_ERROR;
}

static const ma_data_source_vtable g_testDataSourceVTable =
{
    NULL, NULL, NULL, NULL, test_data_source_get_length, NULL, 0
};

static void test_tracked_free(void* p, void* pUserData)
{
    test_state* pState = (test_state*)pUserData;
    pState->freeCount += 1;
    free(p);
}

static void test_backend_uninit(void* pUserData, ma_data_source* pBackend, const ma_allocation_callbacks* pAllocationCallbacks)
{
    test_state* pState = (test_state*)pUserData;
    (void)pBackend;
    (void)pAllocationCallbacks;
    pState->backendUninitCount += 1;
}

static const ma_decoding_backend_vtable g_testDecoderBackendVTable =
{
    NULL, NULL, NULL, NULL, test_backend_uninit
};

static void* test_page_allocation_failure(size_t size, void* pUserData)
{
    test_state* pState = (test_state*)pUserData;
    (void)size;
    pState->pageAllocationCount += 1;
    return NULL;
}

static ma_result test_init_decoder(ma_resource_manager_data_stream* pDataStream, test_data_source* pBackend, test_state* pState)
{
    ma_data_source_config dataSourceConfig;
    ma_allocation_callbacks decoderCallbacks;
    ma_result result;

    MA_ZERO_OBJECT(pDataStream);
    MA_ZERO_OBJECT(pBackend);
    MA_ZERO_OBJECT(&decoderCallbacks);

    dataSourceConfig = ma_data_source_config_init();
    dataSourceConfig.vtable = &g_testDataSourceVTable;
    result = ma_data_source_init(&dataSourceConfig, (ma_data_source*)pBackend);
    if (result != MA_SUCCESS) return result;

    result = ma_data_source_init(&dataSourceConfig, &pDataStream->decoder.ds);
    if (result != MA_SUCCESS) {
        ma_data_source_uninit((ma_data_source*)pBackend);
        return result;
    }

    decoderCallbacks.pUserData = pState;
    decoderCallbacks.onFree = test_tracked_free;
    pDataStream->decoder.allocationCallbacks = decoderCallbacks;
    pDataStream->decoder.pBackend = (ma_data_source*)pBackend;
    pDataStream->decoder.pBackendVTable = &g_testDecoderBackendVTable;
    pDataStream->decoder.pBackendUserData = pState;
    pDataStream->decoder.outputFormat = ma_format_s16;
    pDataStream->decoder.outputChannels = 2;
    pDataStream->decoder.outputSampleRate = 44100;
    pDataStream->decoder.pInputCache = malloc(16);
    if (pDataStream->decoder.pInputCache == NULL) {
        ma_data_source_uninit(&pDataStream->decoder.ds);
        ma_data_source_uninit((ma_data_source*)pBackend);
        return MA_OUT_OF_MEMORY;
    }

    return MA_SUCCESS;
}

static int test_page_buffer_size(void)
{
    ma_uint32 frames;
    size_t bytes;
    ma_result result;

    frames = 0;
    bytes = 0;
    result = ma_resource_manager_data_stream_get_page_buffer_size(1000, 44100, 4, &frames, &bytes);
    CHECK(1, result == MA_SUCCESS && frames == 44000 && bytes == (size_t)352000);
    result = ma_resource_manager_data_stream_get_page_buffer_size(1000, 48000, 8, &frames, &bytes);
    CHECK(2, result == MA_SUCCESS && frames == 48000 && bytes == (size_t)768000);

    frames = 0x12345678;
    bytes = (size_t)0x12345678;
    result = ma_resource_manager_data_stream_get_page_buffer_size(0, 44100, 4, &frames, &bytes);
    CHECK(3, result == MA_INVALID_DATA && frames == 0x12345678 && bytes == (size_t)0x12345678);
    result = ma_resource_manager_data_stream_get_page_buffer_size(1000, 999, 4, &frames, &bytes);
    CHECK(4, result == MA_INVALID_DATA && frames == 0x12345678 && bytes == (size_t)0x12345678);
    result = ma_resource_manager_data_stream_get_page_buffer_size(1000, 44100, 0, &frames, &bytes);
    CHECK(5, result == MA_INVALID_DATA && frames == 0x12345678 && bytes == (size_t)0x12345678);
    result = ma_resource_manager_data_stream_get_page_buffer_size((ma_uint64)-1, 44100, 4, &frames, &bytes);
    CHECK(6, result == MA_TOO_BIG && frames == 0x12345678 && bytes == (size_t)0x12345678);
    result = ma_resource_manager_data_stream_get_page_buffer_size((ma_uint64)0x100000000ULL, 1000, 1, &frames, &bytes);
    CHECK(7, result == MA_TOO_BIG && frames == 0x12345678 && bytes == (size_t)0x12345678);

    result = ma_resource_manager_data_stream_get_page_buffer_size((ma_uint64)0xFFFFFFFFULL, 1000, 1, &frames, &bytes);
    if (sizeof(size_t) > sizeof(ma_uint32)) {
        CHECK(8, result == MA_SUCCESS && frames == (ma_uint32)-1 && bytes == (size_t)8589934590ULL);
    } else {
        CHECK(8, result == MA_TOO_BIG && frames == 0x12345678 && bytes == (size_t)0x12345678);
    }

    frames = 0x12345678;
    bytes = (size_t)0x12345678;
    result = ma_resource_manager_data_stream_get_page_buffer_size(1000, 44100, (ma_uint64)MA_SIZE_MAX, &frames, &bytes);
    CHECK(9, result == MA_TOO_BIG && frames == 0x12345678 && bytes == (size_t)0x12345678);
    return 0;
}

static int test_page_offsets(void)
{
    size_t offset;
    ma_result result;

    offset = (size_t)0x12345678;
    result = ma_resource_manager_data_stream_get_page_offset_in_bytes(44000, 0, 0, 4, &offset);
    CHECK(10, result == MA_SUCCESS && offset == 0);
    result = ma_resource_manager_data_stream_get_page_offset_in_bytes(44000, 0, 44000, 4, &offset);
    CHECK(11, result == MA_SUCCESS && offset == (size_t)176000);
    result = ma_resource_manager_data_stream_get_page_offset_in_bytes(44000, 1, 0, 4, &offset);
    CHECK(12, result == MA_SUCCESS && offset == (size_t)176000);
    result = ma_resource_manager_data_stream_get_page_offset_in_bytes(44000, 1, 44000, 4, &offset);
    CHECK(13, result == MA_SUCCESS && offset == (size_t)352000);
    result = ma_resource_manager_data_stream_get_page_offset_in_bytes(44000, 2, 0, 4, &offset);
    CHECK(14, result == MA_INVALID_ARGS && offset == (size_t)352000);
    result = ma_resource_manager_data_stream_get_page_offset_in_bytes(44000, 1, 44001, 4, &offset);
    CHECK(15, result == MA_INVALID_ARGS && offset == (size_t)352000);
    result = ma_resource_manager_data_stream_get_page_offset_in_bytes((ma_uint32)-1, 1, (ma_uint32)-1, (ma_uint64)-1, &offset);
    CHECK(16, result == MA_TOO_BIG && offset == (size_t)352000);

    result = ma_resource_manager_data_stream_get_page_offset_in_bytes((ma_uint32)-1, 1, (ma_uint32)-1, 1, &offset);
    if (sizeof(size_t) > sizeof(ma_uint32)) {
        CHECK(17, result == MA_SUCCESS && offset == (size_t)8589934590ULL);
    } else {
        CHECK(17, result == MA_TOO_BIG && offset == (size_t)352000);
    }
    return 0;
}

static int test_decoder_length_failure_cleanup(void)
{
    ma_resource_manager_data_stream stream;
    test_data_source backend;
    test_state state;
    ma_uint64 length;
    ma_result result;

    MA_ZERO_OBJECT(&state);
    result = test_init_decoder(&stream, &backend, &state);
    CHECK(18, result == MA_SUCCESS);
    stream.isDecoderInitialized = MA_FALSE;
    length = 0x12345678;
    result = ma_resource_manager_data_stream_get_decoder_length(&stream, &length);
    CHECK(19, result == MA_ERROR && state.freeCount == 1 && state.backendUninitCount == 1 && stream.isDecoderInitialized == MA_FALSE);

    /* The free job must skip a decoder already released by the load job. */
    if (stream.isDecoderInitialized) ma_decoder_uninit(&stream.decoder);
    CHECK(20, state.freeCount == 1);

    ma_data_source_uninit((ma_data_source*)&backend);
    return 0;
}

static int test_page_allocation_failure_cleanup(void)
{
    ma_resource_manager resourceManager;
    ma_resource_manager_data_stream stream;
    test_data_source backend;
    test_state state;
    ma_result result;

    MA_ZERO_OBJECT(&state);
    MA_ZERO_OBJECT(&resourceManager);
    resourceManager.config.allocationCallbacks.pUserData = &state;
    resourceManager.config.allocationCallbacks.onMalloc = test_page_allocation_failure;

    result = test_init_decoder(&stream, &backend, &state);
    CHECK(21, result == MA_SUCCESS);
    stream.pResourceManager = &resourceManager;
    result = ma_resource_manager_data_stream_init_page_buffer(&stream);
    CHECK(22, result == MA_OUT_OF_MEMORY && state.pageAllocationCount == 1 && state.freeCount == 1 && state.backendUninitCount == 1);
    CHECK(23, stream.pPageData == NULL && stream.isDecoderInitialized == MA_FALSE);

    /* The free job must skip the decoder already released by the load job. */
    if (stream.isDecoderInitialized) ma_decoder_uninit(&stream.decoder);
    CHECK(24, state.freeCount == 1);

    ma_data_source_uninit((ma_data_source*)&backend);
    return 0;
}

int main(void)
{
    int result;
    result = test_page_buffer_size();
    if (result != 0) return result;
    result = test_page_offsets();
    if (result != 0) return result;
    result = test_decoder_length_failure_cleanup();
    if (result != 0) return result;
    result = test_page_allocation_failure_cleanup();
    if (result != 0) return result;

    printf("RESOURCE_MANAGER_STREAM_PAGE_BUFFER_RESULT=PASS checks=%u\n", (unsigned int)g_checkCount);
    return 0;
}
