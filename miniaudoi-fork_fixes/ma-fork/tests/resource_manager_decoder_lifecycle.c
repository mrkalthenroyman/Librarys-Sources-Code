#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_WAV
#define MA_NO_FLAC
#define MA_NO_MP3
#define MA_NO_VORBIS
#define MA_NO_ENCODING
#define MA_NO_ENGINE
#include "miniaudio.h"

#include <stdio.h>
#include <stdlib.h>

typedef struct test_allocator
{
    ma_uint32 allocationCalls;
    ma_uint32 successfulAllocations;
    ma_uint32 freeCalls;
    ma_uint32 failAtCall;
} test_allocator;

typedef struct test_vfs
{
    ma_vfs_callbacks callbacks;
    ma_uint32 openCalls;
    ma_uint32 closeCalls;
} test_vfs;

typedef struct test_decoder_state test_decoder_state;

typedef struct test_backend_source
{
    ma_data_source_base base;
    test_decoder_state* pState;
} test_backend_source;

struct test_decoder_state
{
    ma_result lengthResult;
    ma_uint64 lengthInFrames;
    test_allocator* pAllocator;
    ma_uint32 allocationCallsAtLength;
    ma_uint32 lengthCalls;
    ma_uint32 backendInitCalls;
    ma_uint32 backendUninitCalls;
    test_backend_source source;
};

typedef struct test_context
{
    ma_resource_manager resourceManager;
    ma_resource_manager_data_buffer dataBuffer;
    ma_resource_manager_data_source_config dataSourceConfig;
    test_allocator allocator;
    test_vfs vfs;
    test_decoder_state decoder;
    ma_bool32 resourceManagerInitialized;
    ma_bool32 dataBufferInitialized;
} test_context;

static void* test_allocator_malloc(size_t size, void* pUserData)
{
    test_allocator* pAllocator = (test_allocator*)pUserData;
    void* pMemory;

    pAllocator->allocationCalls += 1;
    if (pAllocator->failAtCall != 0 && pAllocator->allocationCalls == pAllocator->failAtCall) {
        return NULL;
    }

    pMemory = malloc(size);
    if (pMemory != NULL) {
        pAllocator->successfulAllocations += 1;
    }
    return pMemory;
}

static void* test_allocator_realloc(void* pMemory, size_t size, void* pUserData)
{
    test_allocator* pAllocator = (test_allocator*)pUserData;
    void* pNewMemory;

    pAllocator->allocationCalls += 1;
    if (pAllocator->failAtCall != 0 && pAllocator->allocationCalls == pAllocator->failAtCall) {
        return NULL;
    }

    pNewMemory = realloc(pMemory, size);
    if (pNewMemory != NULL && pMemory == NULL) {
        pAllocator->successfulAllocations += 1;
    }
    return pNewMemory;
}

static void test_allocator_free(void* pMemory, void* pUserData)
{
    test_allocator* pAllocator = (test_allocator*)pUserData;
    if (pMemory != NULL) {
        pAllocator->freeCalls += 1;
    }
    free(pMemory);
}

static ma_result test_vfs_open(ma_vfs* pVFS, const char* pFilePath, ma_uint32 openMode, ma_vfs_file* pFile)
{
    test_vfs* pTestVFS = (test_vfs*)pVFS;

    if (pFilePath == NULL || pFile == NULL || openMode != MA_OPEN_MODE_READ) {
        return MA_INVALID_ARGS;
    }

    pTestVFS->openCalls += 1;
    *pFile = (ma_vfs_file)pVFS;
    return MA_SUCCESS;
}

static ma_result test_vfs_close(ma_vfs* pVFS, ma_vfs_file file)
{
    test_vfs* pTestVFS = (test_vfs*)pVFS;
    if (file != (ma_vfs_file)pVFS) {
        return MA_INVALID_ARGS;
    }
    pTestVFS->closeCalls += 1;
    return MA_SUCCESS;
}

static ma_result test_vfs_read(ma_vfs* pVFS, ma_vfs_file file, void* pDst, size_t sizeInBytes, size_t* pBytesRead)
{
    (void)pVFS;
    (void)file;
    (void)pDst;
    (void)sizeInBytes;
    if (pBytesRead != NULL) {
        *pBytesRead = 0;
    }
    return MA_AT_END;
}

static ma_result test_vfs_write(ma_vfs* pVFS, ma_vfs_file file, const void* pSrc, size_t sizeInBytes, size_t* pBytesWritten)
{
    (void)pVFS;
    (void)file;
    (void)pSrc;
    (void)sizeInBytes;
    if (pBytesWritten != NULL) {
        *pBytesWritten = 0;
    }
    return MA_INVALID_OPERATION;
}

static ma_result test_vfs_seek(ma_vfs* pVFS, ma_vfs_file file, ma_int64 offset, ma_seek_origin origin)
{
    (void)pVFS;
    (void)file;
    (void)offset;
    (void)origin;
    return MA_SUCCESS;
}

static ma_result test_vfs_tell(ma_vfs* pVFS, ma_vfs_file file, ma_int64* pCursor)
{
    (void)pVFS;
    (void)file;
    if (pCursor == NULL) {
        return MA_INVALID_ARGS;
    }
    *pCursor = 0;
    return MA_SUCCESS;
}

static ma_result test_vfs_info(ma_vfs* pVFS, ma_vfs_file file, ma_file_info* pInfo)
{
    (void)pVFS;
    (void)file;
    if (pInfo == NULL) {
        return MA_INVALID_ARGS;
    }
    pInfo->sizeInBytes = 0;
    return MA_SUCCESS;
}

static ma_result test_backend_source_read(ma_data_source* pDataSource, void* pFramesOut, ma_uint64 frameCount, ma_uint64* pFramesRead)
{
    (void)pDataSource;
    (void)pFramesOut;
    (void)frameCount;
    if (pFramesRead != NULL) {
        *pFramesRead = 0;
    }
    return MA_AT_END;
}

static ma_result test_backend_source_seek(ma_data_source* pDataSource, ma_uint64 frameIndex)
{
    (void)pDataSource;
    (void)frameIndex;
    return MA_SUCCESS;
}

static ma_result test_backend_source_get_format(ma_data_source* pDataSource, ma_format* pFormat, ma_uint32* pChannels, ma_uint32* pSampleRate, ma_channel* pChannelMap, size_t channelMapCap)
{
    (void)pDataSource;
    if (pFormat != NULL) *pFormat = ma_format_f32;
    if (pChannels != NULL) *pChannels = 1;
    if (pSampleRate != NULL) *pSampleRate = 48000;
    if (pChannelMap != NULL && channelMapCap > 0) pChannelMap[0] = MA_CHANNEL_MONO;
    return MA_SUCCESS;
}

static ma_result test_backend_source_get_cursor(ma_data_source* pDataSource, ma_uint64* pCursor)
{
    (void)pDataSource;
    if (pCursor == NULL) {
        return MA_INVALID_ARGS;
    }
    *pCursor = 0;
    return MA_SUCCESS;
}

static ma_result test_backend_source_get_length(ma_data_source* pDataSource, ma_uint64* pLength)
{
    test_decoder_state* pState = ((test_backend_source*)pDataSource)->pState;

    pState->lengthCalls += 1;
    if (pState->pAllocator != NULL) {
        pState->allocationCallsAtLength = pState->pAllocator->allocationCalls;
    }
    if (pState->lengthResult != MA_SUCCESS) {
        return pState->lengthResult;
    }
    if (pLength == NULL) {
        return MA_INVALID_ARGS;
    }
    *pLength = pState->lengthInFrames;
    return MA_SUCCESS;
}

static const ma_data_source_vtable g_testBackendSourceVTable = {
    test_backend_source_read,
    test_backend_source_seek,
    test_backend_source_get_format,
    test_backend_source_get_cursor,
    test_backend_source_get_length,
    NULL,
    0
};

static ma_result test_decoder_backend_init(
    void* pUserData,
    ma_read_proc onRead,
    ma_seek_proc onSeek,
    ma_tell_proc onTell,
    void* pReadSeekTellUserData,
    const ma_decoding_backend_config* pConfig,
    const ma_allocation_callbacks* pAllocationCallbacks,
    ma_data_source** ppBackend)
{
    test_decoder_state* pState = (test_decoder_state*)pUserData;
    ma_data_source_config sourceConfig;
    ma_result result;

    (void)onRead;
    (void)onSeek;
    (void)onTell;
    (void)pReadSeekTellUserData;
    (void)pConfig;
    (void)pAllocationCallbacks;

    if (ppBackend == NULL) {
        return MA_INVALID_ARGS;
    }
    *ppBackend = NULL;

    pState->backendInitCalls += 1;
    pState->source.pState = pState;
    sourceConfig = ma_data_source_config_init();
    sourceConfig.vtable = &g_testBackendSourceVTable;
    result = ma_data_source_init(&sourceConfig, (ma_data_source*)&pState->source);
    if (result != MA_SUCCESS) {
        return result;
    }

    *ppBackend = (ma_data_source*)&pState->source;
    return MA_SUCCESS;
}

static void test_decoder_backend_uninit(void* pUserData, ma_data_source* pBackend, const ma_allocation_callbacks* pAllocationCallbacks)
{
    test_decoder_state* pState = (test_decoder_state*)pUserData;

    (void)pAllocationCallbacks;
    pState->backendUninitCalls += 1;
    ma_data_source_uninit(pBackend);
}

static ma_decoding_backend_vtable g_testDecoderBackendVTable = {
    test_decoder_backend_init,
    NULL,
    NULL,
    NULL,
    test_decoder_backend_uninit
};
static ma_decoding_backend_vtable* g_testDecoderBackendVTables[] = {
    &g_testDecoderBackendVTable
};

static ma_result test_context_init(test_context* pContext, ma_result lengthResult, ma_uint64 lengthInFrames, ma_uint32 decodedChannels)
{
    ma_resource_manager_config config;
    ma_result result;

    MA_ZERO_OBJECT(pContext);

    pContext->decoder.lengthResult = lengthResult;
    pContext->decoder.lengthInFrames = lengthInFrames;
    pContext->decoder.pAllocator = &pContext->allocator;

    pContext->vfs.callbacks.onOpen = test_vfs_open;
    pContext->vfs.callbacks.onClose = test_vfs_close;
    pContext->vfs.callbacks.onRead = test_vfs_read;
    pContext->vfs.callbacks.onWrite = test_vfs_write;
    pContext->vfs.callbacks.onSeek = test_vfs_seek;
    pContext->vfs.callbacks.onTell = test_vfs_tell;
    pContext->vfs.callbacks.onInfo = test_vfs_info;

    config = ma_resource_manager_config_init();
    config.flags = MA_RESOURCE_MANAGER_FLAG_NO_THREADING;
    config.jobThreadCount = 0;
    config.decodedChannels = decodedChannels;
    config.pVFS = (ma_vfs*)&pContext->vfs.callbacks;
    config.ppCustomDecodingBackendVTables = g_testDecoderBackendVTables;
    config.customDecodingBackendCount = 1;
    config.pCustomDecodingBackendUserData = &pContext->decoder;
    config.allocationCallbacks.pUserData = &pContext->allocator;
    config.allocationCallbacks.onMalloc = test_allocator_malloc;
    config.allocationCallbacks.onRealloc = test_allocator_realloc;
    config.allocationCallbacks.onFree = test_allocator_free;

    result = ma_resource_manager_init(&config, &pContext->resourceManager);
    if (result != MA_SUCCESS) {
        return result;
    }
    pContext->resourceManagerInitialized = MA_TRUE;

    pContext->dataSourceConfig = ma_resource_manager_data_source_config_init();
    pContext->dataSourceConfig.pFilePath = "virtual.resource-manager-test";
    pContext->dataSourceConfig.flags = MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_DECODE;
    return MA_SUCCESS;
}

static void test_context_uninit(test_context* pContext)
{
    if (pContext->dataBufferInitialized) {
        ma_resource_manager_data_buffer_uninit(&pContext->dataBuffer);
        pContext->dataBufferInitialized = MA_FALSE;
    }
    if (pContext->resourceManagerInitialized) {
        ma_resource_manager_uninit(&pContext->resourceManager);
        pContext->resourceManagerInitialized = MA_FALSE;
    }
}

static int test_length_query_failure_cleans_decoder_and_node(void)
{
    test_context context;
    ma_result result;
    ma_uint32 allocationsBefore;
    ma_uint32 freesBefore;

    result = test_context_init(&context, MA_IO_ERROR, 32, 0);
    if (result != MA_SUCCESS) return 1;

    allocationsBefore = context.allocator.successfulAllocations;
    freesBefore = context.allocator.freeCalls;

    result = ma_resource_manager_data_buffer_init_ex(
        &context.resourceManager,
        &context.dataSourceConfig,
        &context.dataBuffer
    );

    if (result != MA_IO_ERROR ||
        context.decoder.backendInitCalls != 1 ||
        context.decoder.backendUninitCalls != 1 ||
        context.decoder.lengthCalls != 1 ||
        context.vfs.openCalls != 1 ||
        context.vfs.closeCalls != 1 ||
        context.resourceManager.pRootDataBufferNode != NULL ||
        context.allocator.successfulAllocations - allocationsBefore != context.allocator.freeCalls - freesBefore) {
        printf("LENGTH_FAILURE result=%d init=%u uninit=%u length=%u open=%u close=%u rootNull=%d alloc=%u free=%u\\n",
            (int)result, (unsigned)context.decoder.backendInitCalls, (unsigned)context.decoder.backendUninitCalls,
            (unsigned)context.decoder.lengthCalls, (unsigned)context.vfs.openCalls, (unsigned)context.vfs.closeCalls,
            context.resourceManager.pRootDataBufferNode == NULL,
            (unsigned)(context.allocator.successfulAllocations - allocationsBefore),
            (unsigned)(context.allocator.freeCalls - freesBefore));
        test_context_uninit(&context);
        return 2;
    }

    test_context_uninit(&context);
    return 0;
}

static int test_decoder_postinit_failure_closes_vfs_once(void)
{
    test_context context;
    ma_result result;

    result = test_context_init(&context, MA_SUCCESS, 32, MA_MAX_CHANNELS + 1);
    if (result != MA_SUCCESS) return 1;

    result = ma_resource_manager_data_buffer_init_ex(
        &context.resourceManager,
        &context.dataSourceConfig,
        &context.dataBuffer
    );

    if (result != MA_INVALID_ARGS ||
        context.decoder.backendInitCalls != 1 ||
        context.decoder.backendUninitCalls != 1 ||
        context.decoder.lengthCalls != 0 ||
        context.vfs.openCalls != 1 ||
        context.vfs.closeCalls != 1 ||
        context.resourceManager.pRootDataBufferNode != NULL) {
        printf("POSTINIT_FAILURE result=%d expected=%d init=%u uninit=%u length=%u open=%u close=%u rootNull=%d\\n",
            (int)result, (int)MA_INVALID_ARGS, (unsigned)context.decoder.backendInitCalls,
            (unsigned)context.decoder.backendUninitCalls, (unsigned)context.decoder.lengthCalls,
            (unsigned)context.vfs.openCalls, (unsigned)context.vfs.closeCalls,
            context.resourceManager.pRootDataBufferNode == NULL);
        test_context_uninit(&context);
        return 2;
    }

    test_context_uninit(&context);
    return 0;
}

static int test_decoded_buffer_allocation_failure_cleans_decoder(void)
{
    test_context context;
    ma_result result;
    ma_uint32 allocationsBefore;
    ma_uint32 successfulAllocationsBefore;
    ma_uint32 freesBefore;

    result = test_context_init(&context, MA_SUCCESS, 64, 0);
    if (result != MA_SUCCESS) return 1;

    allocationsBefore = context.allocator.allocationCalls;
    successfulAllocationsBefore = context.allocator.successfulAllocations;
    freesBefore = context.allocator.freeCalls;
    context.allocator.failAtCall = allocationsBefore + 4; /* Fail the decoded PCM allocation after the length query. */

    result = ma_resource_manager_data_buffer_init_ex(
        &context.resourceManager,
        &context.dataSourceConfig,
        &context.dataBuffer
    );

    if (result != MA_OUT_OF_MEMORY ||
        context.decoder.backendInitCalls != 1 ||
        context.decoder.backendUninitCalls != 1 ||
        context.decoder.lengthCalls != 1 ||
        context.vfs.openCalls != 1 ||
        context.vfs.closeCalls != 1 ||
        context.resourceManager.pRootDataBufferNode != NULL ||
        context.allocator.successfulAllocations - successfulAllocationsBefore != context.allocator.freeCalls - freesBefore) {
        printf("ALLOCATION_FAILURE result=%d expected=%d init=%u uninit=%u length=%u allocAtLength=%u open=%u close=%u rootNull=%d alloc=%u successAlloc=%u free=%u\\n",
            (int)result, (int)MA_OUT_OF_MEMORY, (unsigned)context.decoder.backendInitCalls,
            (unsigned)context.decoder.backendUninitCalls, (unsigned)context.decoder.lengthCalls,
            (unsigned)context.decoder.allocationCallsAtLength,
            (unsigned)context.vfs.openCalls, (unsigned)context.vfs.closeCalls,
            context.resourceManager.pRootDataBufferNode == NULL,
            (unsigned)(context.allocator.allocationCalls - allocationsBefore),
            (unsigned)(context.allocator.successfulAllocations - successfulAllocationsBefore),
            (unsigned)(context.allocator.freeCalls - freesBefore));
        test_context_uninit(&context);
        return 2;
    }

    test_context_uninit(&context);
    return 0;
}

static int test_unknown_length_bypasses_length_query(void)
{
    test_context context;
    ma_result result;

    result = test_context_init(&context, MA_IO_ERROR, 32, 0);
    if (result != MA_SUCCESS) return 1;

    context.dataSourceConfig.flags |= MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_UNKNOWN_LENGTH;
    result = ma_resource_manager_data_buffer_init_ex(
        &context.resourceManager,
        &context.dataSourceConfig,
        &context.dataBuffer
    );

    if (result != MA_SUCCESS ||
        context.decoder.backendInitCalls != 1 ||
        context.decoder.backendUninitCalls != 1 ||
        context.decoder.lengthCalls != 0 ||
        context.vfs.openCalls != 1 ||
        context.vfs.closeCalls != 1 ||
        context.resourceManager.pRootDataBufferNode == NULL ||
        ma_resource_manager_data_buffer_node_get_data_supply_type(context.dataBuffer.pNode) != ma_resource_manager_data_supply_type_decoded_paged) {
        printf("UNKNOWN_LENGTH result=%d init=%u uninit=%u length=%u open=%u close=%u rootNull=%d\\n",
            (int)result, (unsigned)context.decoder.backendInitCalls, (unsigned)context.decoder.backendUninitCalls,
            (unsigned)context.decoder.lengthCalls, (unsigned)context.vfs.openCalls, (unsigned)context.vfs.closeCalls,
            context.resourceManager.pRootDataBufferNode == NULL);
        test_context_uninit(&context);
        return 2;
    }

    context.dataBufferInitialized = MA_TRUE;
    test_context_uninit(&context);
    if (context.resourceManager.pRootDataBufferNode != NULL) {
        return 3;
    }
    return 0;
}

int main(void)
{
    int result;

    result = test_length_query_failure_cleans_decoder_and_node();
    if (result == 0) result = test_decoder_postinit_failure_closes_vfs_once();
    if (result == 0) result = test_decoded_buffer_allocation_failure_cleans_decoder();
    if (result == 0) result = test_unknown_length_bypasses_length_query();

    if (result != 0) {
        printf("RESOURCE_MANAGER_DECODER_LIFECYCLE=FAIL (%d)\n", result);
        return 1;
    }

    puts("RESOURCE_MANAGER_DECODER_LIFECYCLE=PASS");
    return 0;
}
