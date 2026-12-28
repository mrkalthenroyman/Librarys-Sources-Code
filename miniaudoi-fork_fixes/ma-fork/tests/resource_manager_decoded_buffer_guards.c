#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#include "miniaudio.h"

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    ma_uint32 backendUninitCount;
    ma_uint32 cacheFreeCount;
    ma_uint32 objectFreeCount;
} test_state;

typedef struct
{
    ma_data_source_base base;
} test_source;

static ma_uint32 g_checkCount = 0;

#define CHECK(id, condition) do { \
    g_checkCount += 1; \
    if (!(condition)) { \
        printf("FAIL: check %u at line %d\n", (unsigned int)(id), __LINE__); \
        return (id); \
    } \
} while (0)

static void* test_malloc(size_t size, void* pUserData)
{
    (void)pUserData;
    return malloc(size);
}

static void* test_realloc(void* p, size_t size, void* pUserData)
{
    (void)pUserData;
    return realloc(p, size);
}

static void test_free(void* p, void* pUserData)
{
    test_state* pState = (test_state*)pUserData;
    if (p != NULL) pState->objectFreeCount += 1;
    free(p);
}

static ma_result test_source_get_length(ma_data_source* pDataSource, ma_uint64* pLength)
{
    (void)pDataSource;
    *pLength = 0;
    return MA_ERROR;
}

static const ma_data_source_vtable g_testSourceVTable =
{
    NULL, NULL, NULL, NULL, test_source_get_length, NULL, 0
};

static void test_decoder_backend_uninit(void* pUserData, ma_data_source* pBackend, const ma_allocation_callbacks* pAllocationCallbacks)
{
    test_state* pState = (test_state*)pUserData;
    (void)pAllocationCallbacks;
    pState->backendUninitCount += 1;
    ma_data_source_uninit(pBackend);
    free(pBackend);
}

static const ma_decoding_backend_vtable g_testDecoderBackendVTable =
{
    NULL, NULL, NULL, NULL, test_decoder_backend_uninit
};

static void test_decoder_cache_free(void* p, void* pUserData)
{
    test_state* pState = (test_state*)pUserData;
    if (p != NULL) pState->cacheFreeCount += 1;
    free(p);
}

static ma_result test_init_heap_decoder(ma_resource_manager* pResourceManager, ma_decoder** ppDecoder, test_state* pState)
{
    ma_decoder* pDecoder;
    test_source* pBackend;
    ma_data_source_config dsConfig;
    ma_allocation_callbacks decoderCallbacks;
    ma_result result;

    pDecoder = (ma_decoder*)ma_malloc(sizeof(*pDecoder), &pResourceManager->config.allocationCallbacks);
    if (pDecoder == NULL) return MA_OUT_OF_MEMORY;
    MA_ZERO_OBJECT(pDecoder);

    pBackend = (test_source*)malloc(sizeof(*pBackend));
    if (pBackend == NULL) {
        ma_free(pDecoder, &pResourceManager->config.allocationCallbacks);
        return MA_OUT_OF_MEMORY;
    }
    MA_ZERO_OBJECT(pBackend);
    dsConfig = ma_data_source_config_init();
    dsConfig.vtable = &g_testSourceVTable;
    result = ma_data_source_init(&dsConfig, (ma_data_source*)pBackend);
    if (result != MA_SUCCESS) {
        free(pBackend);
        ma_free(pDecoder, &pResourceManager->config.allocationCallbacks);
        return result;
    }

    result = ma_data_source_init(&dsConfig, (ma_data_source*)&pDecoder->ds);
    if (result != MA_SUCCESS) {
        ma_data_source_uninit((ma_data_source*)pBackend);
        free(pBackend);
        ma_free(pDecoder, &pResourceManager->config.allocationCallbacks);
        return result;
    }

    MA_ZERO_OBJECT(&decoderCallbacks);
    decoderCallbacks.pUserData = pState;
    decoderCallbacks.onFree = test_decoder_cache_free;
    pDecoder->allocationCallbacks = decoderCallbacks;
    pDecoder->pBackend = (ma_data_source*)pBackend;
    pDecoder->pBackendVTable = &g_testDecoderBackendVTable;
    pDecoder->pBackendUserData = pState;
    pDecoder->outputFormat = ma_format_s16;
    pDecoder->outputChannels = 2;
    pDecoder->outputSampleRate = 44100;
    pDecoder->pInputCache = malloc(8);
    if (pDecoder->pInputCache == NULL) {
        ma_decoder_uninit(pDecoder);
        ma_free(pDecoder, &pResourceManager->config.allocationCallbacks);
        return MA_OUT_OF_MEMORY;
    }

    *ppDecoder = pDecoder;
    return MA_SUCCESS;
}

static int test_page_allocation_size(void)
{
    size_t sizeInBytes;
    ma_result result;

    sizeInBytes = 0;
    result = ma_paged_audio_buffer_data_get_page_allocation_size(48000, 4, 32, &sizeInBytes);
    CHECK(1, result == MA_SUCCESS && sizeInBytes == (size_t)192032);

    sizeInBytes = (size_t)0x12345678;
    result = ma_paged_audio_buffer_data_get_page_allocation_size(1, 0, 32, &sizeInBytes);
    CHECK(2, result == MA_INVALID_DATA && sizeInBytes == (size_t)0x12345678);

    result = ma_paged_audio_buffer_data_get_page_allocation_size((ma_uint64)-1, 4, 32, &sizeInBytes);
    CHECK(3, result == MA_TOO_BIG && sizeInBytes == (size_t)0x12345678);

    result = ma_paged_audio_buffer_data_get_page_allocation_size(1, (ma_uint64)MA_SIZE_MAX, 32, &sizeInBytes);
    CHECK(4, result == MA_TOO_BIG && sizeInBytes == (size_t)0x12345678);
    return 0;
}

static int test_paged_allocator_rejects_overflow(void)
{
    ma_paged_audio_buffer_data data;
    ma_paged_audio_buffer_page* pPage;
    ma_paged_audio_buffer_page sentinelPage;
    ma_result result;

    result = ma_paged_audio_buffer_data_init(ma_format_s16, 2, &data);
    CHECK(5, result == MA_SUCCESS);

    pPage = &sentinelPage;
    result = ma_paged_audio_buffer_data_allocate_page(&data, (ma_uint64)-1, NULL, NULL, &pPage);
    CHECK(6, result == MA_TOO_BIG && pPage == NULL);

    ma_paged_audio_buffer_data_uninit(&data, NULL);
    return 0;
}

static int test_resource_manager_size_helpers(void)
{
    size_t dataSize;
    ma_uint64 pageFrames;
    ma_result result;

    dataSize = 0;
    result = ma_resource_manager_data_buffer_node_get_decoded_buffer_size(44100, 4, &dataSize);
    CHECK(7, result == MA_SUCCESS && dataSize == (size_t)176400);

    dataSize = (size_t)0x12345678;
    result = ma_resource_manager_data_buffer_node_get_decoded_buffer_size((ma_uint64)-1, 4, &dataSize);
    CHECK(8, result == MA_TOO_BIG && dataSize == (size_t)0x12345678);

    result = ma_resource_manager_data_buffer_node_get_decoded_buffer_size(100, 0, &dataSize);
    CHECK(9, result == MA_INVALID_DATA && dataSize == (size_t)0x12345678);

    result = ma_resource_manager_data_buffer_node_get_page_size_in_frames(1000, 44100, &pageFrames);
    CHECK(10, result == MA_SUCCESS && pageFrames == 44000);

    pageFrames = 0x12345678;
    result = ma_resource_manager_data_buffer_node_get_page_size_in_frames(0, 44100, &pageFrames);
    CHECK(11, result == MA_INVALID_DATA && pageFrames == 0x12345678);

    result = ma_resource_manager_data_buffer_node_get_page_size_in_frames(1000, 999, &pageFrames);
    CHECK(12, result == MA_INVALID_DATA && pageFrames == 0x12345678);

    result = ma_resource_manager_data_buffer_node_get_page_size_in_frames((ma_uint64)-1, 44100, &pageFrames);
    CHECK(13, result == MA_TOO_BIG && pageFrames == 0x12345678);

    result = ma_resource_manager_data_buffer_node_get_page_size_in_frames(1000, (ma_uint32)-1, &pageFrames);
    CHECK(14, result == MA_SUCCESS && pageFrames == (ma_uint64)4294967000ULL);
    return 0;
}

static int test_decoder_length_failure_cleanup(void)
{
    ma_resource_manager resourceManager;
    ma_decoder* pDecoder;
    test_state state;
    ma_uint64 length;
    ma_result result;

    MA_ZERO_OBJECT(&state);
    MA_ZERO_OBJECT(&resourceManager);
    resourceManager.config.allocationCallbacks.pUserData = &state;
    resourceManager.config.allocationCallbacks.onMalloc = test_malloc;
    resourceManager.config.allocationCallbacks.onRealloc = test_realloc;
    resourceManager.config.allocationCallbacks.onFree = test_free;

    result = test_init_heap_decoder(&resourceManager, &pDecoder, &state);
    CHECK(15, result == MA_SUCCESS);

    length = 123;
    result = ma_resource_manager__get_decoder_length_or_cleanup(&resourceManager, pDecoder, &length);
    CHECK(16, result == MA_ERROR && state.backendUninitCount == 1 && state.cacheFreeCount == 1 && state.objectFreeCount == 1);
    return 0;
}

static int test_node_free_releases_partial_flat_data(void)
{
    ma_resource_manager resourceManager;
    ma_resource_manager_data_buffer_node* pNode;
    test_state state;

    MA_ZERO_OBJECT(&state);
    MA_ZERO_OBJECT(&resourceManager);
    resourceManager.config.allocationCallbacks.pUserData = &state;
    resourceManager.config.allocationCallbacks.onMalloc = test_malloc;
    resourceManager.config.allocationCallbacks.onRealloc = test_realloc;
    resourceManager.config.allocationCallbacks.onFree = test_free;

    pNode = (ma_resource_manager_data_buffer_node*)ma_malloc(sizeof(*pNode), &resourceManager.config.allocationCallbacks);
    CHECK(17, pNode != NULL);
    MA_ZERO_OBJECT(pNode);
    pNode->isDataOwnedByResourceManager = MA_TRUE;
    pNode->data.backend.decoded.pData = ma_malloc(64, &resourceManager.config.allocationCallbacks);
    CHECK(18, pNode->data.backend.decoded.pData != NULL);
    pNode->data.type = ma_resource_manager_data_supply_type_decoded;

    ma_resource_manager_data_buffer_node_free(&resourceManager, pNode);
    CHECK(19, state.objectFreeCount == 2);
    return 0;
}

static int test_node_free_releases_partial_paged_data(void)
{
    ma_resource_manager resourceManager;
    ma_resource_manager_data_buffer_node* pNode;
    ma_paged_audio_buffer_page* pPage;
    test_state state;
    ma_result result;

    MA_ZERO_OBJECT(&state);
    MA_ZERO_OBJECT(&resourceManager);
    resourceManager.config.allocationCallbacks.pUserData = &state;
    resourceManager.config.allocationCallbacks.onMalloc = test_malloc;
    resourceManager.config.allocationCallbacks.onRealloc = test_realloc;
    resourceManager.config.allocationCallbacks.onFree = test_free;

    pNode = (ma_resource_manager_data_buffer_node*)ma_malloc(sizeof(*pNode), &resourceManager.config.allocationCallbacks);
    CHECK(20, pNode != NULL);
    MA_ZERO_OBJECT(pNode);
    pNode->isDataOwnedByResourceManager = MA_TRUE;
    result = ma_paged_audio_buffer_data_init(ma_format_s16, 2, &pNode->data.backend.decodedPaged.data);
    CHECK(21, result == MA_SUCCESS);
    pNode->data.backend.decodedPaged.decodedFrameCount = 0;
    pNode->data.type = ma_resource_manager_data_supply_type_decoded_paged;

    result = ma_paged_audio_buffer_data_allocate_page(&pNode->data.backend.decodedPaged.data, 100, NULL, &resourceManager.config.allocationCallbacks, &pPage);
    CHECK(22, result == MA_SUCCESS && pPage != NULL);
    result = ma_paged_audio_buffer_data_append_page(&pNode->data.backend.decodedPaged.data, pPage);
    CHECK(23, result == MA_SUCCESS);
    result = ma_paged_audio_buffer_data_allocate_page(&pNode->data.backend.decodedPaged.data, 200, NULL, &resourceManager.config.allocationCallbacks, &pPage);
    CHECK(24, result == MA_SUCCESS && pPage != NULL);
    result = ma_paged_audio_buffer_data_append_page(&pNode->data.backend.decodedPaged.data, pPage);
    CHECK(25, result == MA_SUCCESS);

    ma_resource_manager_data_buffer_node_free(&resourceManager, pNode);
    CHECK(26, state.objectFreeCount == 3);
    return 0;
}

int main(void)
{
    int result;
    result = test_page_allocation_size();
    if (result != 0) return result;
    result = test_paged_allocator_rejects_overflow();
    if (result != 0) return result;
    result = test_resource_manager_size_helpers();
    if (result != 0) return result;
    result = test_decoder_length_failure_cleanup();
    if (result != 0) return result;
    result = test_node_free_releases_partial_flat_data();
    if (result != 0) return result;
    result = test_node_free_releases_partial_paged_data();
    if (result != 0) return result;

    printf("RESOURCE_MANAGER_DECODED_BUFFER_GUARDS_RESULT=PASS checks=%u\n", (unsigned int)g_checkCount);
    return 0;
}
