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
#include <string.h>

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
    ma_uint8 data[8];
    size_t dataSize;
    size_t dataCursor;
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
    test_vfs* pTestVFS = (test_vfs*)pVFS;
    size_t bytesToRead;

    if (file != (ma_vfs_file)pVFS || (pDst == NULL && sizeInBytes > 0)) {
        return MA_INVALID_ARGS;
    }

    bytesToRead = pTestVFS->dataSize - pTestVFS->dataCursor;
    if (bytesToRead > sizeInBytes) {
        bytesToRead = sizeInBytes;
    }

    if (bytesToRead > 0) {
        memcpy(pDst, pTestVFS->data + pTestVFS->dataCursor, bytesToRead);
        pTestVFS->dataCursor += bytesToRead;
    }

    if (pBytesRead != NULL) {
        *pBytesRead = bytesToRead;
    }

    return bytesToRead > 0 ? MA_SUCCESS : MA_AT_END;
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
    test_vfs* pTestVFS = (test_vfs*)pVFS;
    ma_int64 base;
    ma_int64 target;

    if (file != (ma_vfs_file)pVFS) {
        return MA_INVALID_ARGS;
    }

    base = origin == ma_seek_origin_start ? 0 :
           origin == ma_seek_origin_current ? (ma_int64)pTestVFS->dataCursor :
           (ma_int64)pTestVFS->dataSize;
    target = base + offset;
    if (target < 0 || (ma_uint64)target > pTestVFS->dataSize) {
        return MA_BAD_SEEK;
    }

    pTestVFS->dataCursor = (size_t)target;
    return MA_SUCCESS;
}

static ma_result test_vfs_tell(ma_vfs* pVFS, ma_vfs_file file, ma_int64* pCursor)
{
    test_vfs* pTestVFS = (test_vfs*)pVFS;
    if (file != (ma_vfs_file)pVFS || pCursor == NULL) {
        return MA_INVALID_ARGS;
    }
    *pCursor = (ma_int64)pTestVFS->dataCursor;
    return MA_SUCCESS;
}

static ma_result test_vfs_info(ma_vfs* pVFS, ma_vfs_file file, ma_file_info* pInfo)
{
    test_vfs* pTestVFS = (test_vfs*)pVFS;
    if (file != (ma_vfs_file)pVFS || pInfo == NULL) {
        return MA_INVALID_ARGS;
    }
    pInfo->sizeInBytes = pTestVFS->dataSize;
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

static ma_result test_context_init(test_context* pContext, ma_uint32 resourceManagerFlags, ma_uint32 jobQueueCapacity, ma_result lengthResult, ma_uint64 lengthInFrames, ma_uint32 decodedChannels)
{
    ma_resource_manager_config config;
    ma_result result;

    MA_ZERO_OBJECT(pContext);

    pContext->decoder.lengthResult = lengthResult;
    pContext->decoder.lengthInFrames = lengthInFrames;
    pContext->decoder.pAllocator = &pContext->allocator;
    pContext->vfs.data[0] = 0x52;
    pContext->vfs.data[1] = 0x4D;
    pContext->vfs.data[2] = 0x54;
    pContext->vfs.data[3] = 0x31;
    pContext->vfs.dataSize = 4;

    pContext->vfs.callbacks.onOpen = test_vfs_open;
    pContext->vfs.callbacks.onClose = test_vfs_close;
    pContext->vfs.callbacks.onRead = test_vfs_read;
    pContext->vfs.callbacks.onWrite = test_vfs_write;
    pContext->vfs.callbacks.onSeek = test_vfs_seek;
    pContext->vfs.callbacks.onTell = test_vfs_tell;
    pContext->vfs.callbacks.onInfo = test_vfs_info;

    config = ma_resource_manager_config_init();
    config.flags = resourceManagerFlags;
    config.jobThreadCount = 0;
    if (jobQueueCapacity > 0) {
        config.jobQueueCapacity = jobQueueCapacity;
    }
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

    result = test_context_init(&context, MA_RESOURCE_MANAGER_FLAG_NO_THREADING, 0, MA_IO_ERROR, 32, 0);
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

    result = test_context_init(&context, MA_RESOURCE_MANAGER_FLAG_NO_THREADING, 0, MA_SUCCESS, 32, MA_MAX_CHANNELS + 1);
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

    result = test_context_init(&context, MA_RESOURCE_MANAGER_FLAG_NO_THREADING, 0, MA_SUCCESS, 64, 0);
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

    result = test_context_init(&context, MA_RESOURCE_MANAGER_FLAG_NO_THREADING, 0, MA_IO_ERROR, 32, 0);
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


static int test_connector_failure_releases_encoded_node_and_source(void)
{
    test_context context;
    ma_result result;
    ma_bool32 rootWasCleared;
    ma_bool32 dataBufferWasCleared;
    ma_uint32 allocationsBefore;
    ma_uint32 freesBefore;

    result = test_context_init(&context, MA_RESOURCE_MANAGER_FLAG_NO_THREADING, 0, MA_SUCCESS, 32, 0);
    if (result != MA_SUCCESS) return 1;

    /* The file load succeeds, but no built-in or custom memory decoder is available. */
    context.dataSourceConfig.flags = 0;
    g_testDecoderBackendVTable.onInit = NULL;

    allocationsBefore = context.allocator.successfulAllocations;
    freesBefore = context.allocator.freeCalls;

    result = ma_resource_manager_data_buffer_init_ex(
        &context.resourceManager,
        &context.dataSourceConfig,
        &context.dataBuffer
    );

    rootWasCleared = (context.resourceManager.pRootDataBufferNode == NULL);
    dataBufferWasCleared = (context.dataBuffer.pNode == NULL &&
                            context.dataBuffer.pResourceManager == NULL);

    /* Clean up the still-owned reference on the unfixed implementation to keep this test leak-free. */
    if (context.dataBuffer.pNode != NULL) {
        ma_resource_manager_data_buffer_node_unacquire(
            &context.resourceManager,
            context.dataBuffer.pNode,
            NULL,
            NULL
        );
        ma_data_source_uninit(&context.dataBuffer.ds);
        MA_ZERO_OBJECT(&context.dataBuffer);
    }

    g_testDecoderBackendVTable.onInit = test_decoder_backend_init;

    if (result == MA_SUCCESS ||
        context.vfs.openCalls != 1 ||
        context.vfs.closeCalls != 1 ||
        !rootWasCleared ||
        !dataBufferWasCleared ||
        context.allocator.successfulAllocations - allocationsBefore !=
            context.allocator.freeCalls - freesBefore) {
        printf("CONNECTOR_FAILURE result=%d open=%u close=%u rootCleared=%u bufferCleared=%u alloc=%u free=%u\\n",
            (int)result,
            (unsigned)context.vfs.openCalls,
            (unsigned)context.vfs.closeCalls,
            (unsigned)rootWasCleared,
            (unsigned)dataBufferWasCleared,
            (unsigned)(context.allocator.successfulAllocations - allocationsBefore),
            (unsigned)(context.allocator.freeCalls - freesBefore));
        test_context_uninit(&context);
        return 2;
    }

    test_context_uninit(&context);
    return 0;
}

static int test_async_regular_path_drains_jobs_in_order(void)
{
    test_context context;
    ma_resource_manager_data_buffer_node* pNode;
    ma_result result;
    ma_uint32 jobsProcessed = 0;

    result = test_context_init(
        &context,
        MA_RESOURCE_MANAGER_FLAG_NON_BLOCKING,
        16,
        MA_SUCCESS,
        0,
        0
    );
    if (result != MA_SUCCESS) return 1;

    context.dataSourceConfig.flags =
        MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_DECODE |
        MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_ASYNC |
        MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_UNKNOWN_LENGTH;

    result = ma_resource_manager_data_buffer_init_ex(
        &context.resourceManager,
        &context.dataSourceConfig,
        &context.dataBuffer
    );
    if (result != MA_SUCCESS) {
        printf("ASYNC_INIT result=%d\\n", (int)result);
        test_context_uninit(&context);
        return 2;
    }
    context.dataBufferInitialized = MA_TRUE;
    pNode = context.dataBuffer.pNode;

    if (ma_resource_manager_data_buffer_has_connector(&context.dataBuffer) != MA_FALSE) {
        printf("ASYNC_INIT unexpectedly initialized connector before queued jobs\\n");
        test_context_uninit(&context);
        return 3;
    }

    for (;;) {
        result = ma_resource_manager_process_next_job(&context.resourceManager);
        if (result == MA_NO_DATA_AVAILABLE) {
            break;
        }
        if (result != MA_SUCCESS && result != MA_BUSY) {
            printf("ASYNC_PUMP result=%d after=%u jobs\\n", (int)result, (unsigned)jobsProcessed);
            test_context_uninit(&context);
            return 4;
        }
        jobsProcessed += 1;
        if (jobsProcessed > 16) {
            printf("ASYNC_PUMP exceeded expected job budget\\n");
            test_context_uninit(&context);
            return 5;
        }
    }

    if (jobsProcessed < 3 ||
        ma_resource_manager_data_buffer_result(&context.dataBuffer) != MA_SUCCESS ||
        ma_resource_manager_data_buffer_node_result(pNode) != MA_SUCCESS ||
        ma_resource_manager_data_buffer_has_connector(&context.dataBuffer) == MA_FALSE ||
        ma_atomic_load_32(&pNode->executionPointer) != ma_atomic_load_32(&pNode->executionCounter) ||
        ma_atomic_load_32(&context.dataBuffer.executionPointer) != ma_atomic_load_32(&context.dataBuffer.executionCounter)) {
        printf("ASYNC_ORDER jobs=%u buffer=%d node=%d nodeExec=%u/%u bufferExec=%u/%u connector=%u\\n",
            (unsigned)jobsProcessed,
            (int)ma_resource_manager_data_buffer_result(&context.dataBuffer),
            (int)ma_resource_manager_data_buffer_node_result(pNode),
            (unsigned)ma_atomic_load_32(&pNode->executionPointer),
            (unsigned)ma_atomic_load_32(&pNode->executionCounter),
            (unsigned)ma_atomic_load_32(&context.dataBuffer.executionPointer),
            (unsigned)ma_atomic_load_32(&context.dataBuffer.executionCounter),
            (unsigned)ma_resource_manager_data_buffer_has_connector(&context.dataBuffer));
        test_context_uninit(&context);
        return 6;
    }

    test_context_uninit(&context);
    return 0;
}

static int test_async_wait_init_initializes_connector_and_drains_jobs(void)
{
    test_context context;
    ma_resource_manager_data_buffer_node* pNode;
    ma_result result;
    ma_uint32 jobsProcessed = 0;

    result = test_context_init(
        &context,
        MA_RESOURCE_MANAGER_FLAG_NON_BLOCKING,
        16,
        MA_SUCCESS,
        0,
        0
    );
    if (result != MA_SUCCESS) return 1;

    context.dataSourceConfig.flags =
        MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_DECODE |
        MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_ASYNC |
        MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_WAIT_INIT |
        MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_UNKNOWN_LENGTH;

    result = ma_resource_manager_data_buffer_init_ex(
        &context.resourceManager,
        &context.dataSourceConfig,
        &context.dataBuffer
    );
    if (result != MA_SUCCESS) {
        printf("WAIT_INIT result=%d\\n", (int)result);
        test_context_uninit(&context);
        return 2;
    }
    context.dataBufferInitialized = MA_TRUE;
    pNode = context.dataBuffer.pNode;

    /* WAIT_INIT must return after the connector is ready, even while page decoding is queued. */
    if (ma_resource_manager_data_buffer_has_connector(&context.dataBuffer) == MA_FALSE ||
        ma_resource_manager_data_buffer_node_result(pNode) != MA_BUSY) {
        printf("WAIT_INIT state connector=%u node=%d\\n",
            (unsigned)ma_resource_manager_data_buffer_has_connector(&context.dataBuffer),
            (int)ma_resource_manager_data_buffer_node_result(pNode));
        test_context_uninit(&context);
        return 3;
    }

    for (;;) {
        result = ma_resource_manager_process_next_job(&context.resourceManager);
        if (result == MA_NO_DATA_AVAILABLE) {
            break;
        }
        if (result != MA_SUCCESS && result != MA_BUSY) {
            printf("WAIT_INIT_PUMP result=%d after=%u jobs\\n", (int)result, (unsigned)jobsProcessed);
            test_context_uninit(&context);
            return 4;
        }
        jobsProcessed += 1;
        if (jobsProcessed > 16) {
            printf("WAIT_INIT_PUMP exceeded expected job budget\\n");
            test_context_uninit(&context);
            return 5;
        }
    }

    if (jobsProcessed < 2 ||
        ma_resource_manager_data_buffer_result(&context.dataBuffer) != MA_SUCCESS ||
        ma_resource_manager_data_buffer_node_result(pNode) != MA_SUCCESS ||
        ma_resource_manager_data_buffer_has_connector(&context.dataBuffer) == MA_FALSE ||
        ma_atomic_load_32(&pNode->executionPointer) != ma_atomic_load_32(&pNode->executionCounter) ||
        ma_atomic_load_32(&context.dataBuffer.executionPointer) != ma_atomic_load_32(&context.dataBuffer.executionCounter)) {
        printf("WAIT_INIT_ORDER jobs=%u buffer=%d node=%d nodeExec=%u/%u bufferExec=%u/%u\\n",
            (unsigned)jobsProcessed,
            (int)ma_resource_manager_data_buffer_result(&context.dataBuffer),
            (int)ma_resource_manager_data_buffer_node_result(pNode),
            (unsigned)ma_atomic_load_32(&pNode->executionPointer),
            (unsigned)ma_atomic_load_32(&pNode->executionCounter),
            (unsigned)ma_atomic_load_32(&context.dataBuffer.executionPointer),
            (unsigned)ma_atomic_load_32(&context.dataBuffer.executionCounter));
        test_context_uninit(&context);
        return 6;
    }

    test_context_uninit(&context);
    return 0;
}


/*
This is an intentional baseline reproducer for the queue-full node cleanup
gap. Once patch 0023 fixes the path, invert the expected result to require
QUEUE_NODE_FREE_SATURATION=RESOLVED.
*/
static int test_queue_full_reproduces_missing_node_free_job(void)
{
    test_context context;
    ma_result result;
    ma_result pumpResult;
    ma_result emptyResult;
    ma_uint32 allocationsBefore;
    ma_uint32 freesBefore;
    ma_uint32 allocationDelta;
    ma_uint32 freeDelta;

    result = test_context_init(
        &context,
        MA_RESOURCE_MANAGER_FLAG_NON_BLOCKING,
        2,      /* One usable queued-job slot after the queue's dummy head. */
        MA_SUCCESS,
        0,
        0
    );
    if (result != MA_SUCCESS) {
        return 1;
    }

    context.dataSourceConfig.flags =
        MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_DECODE |
        MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_ASYNC |
        MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_UNKNOWN_LENGTH;

    /*
    test_context_init() zeroes the allocator counters before initializing the
    Resource Manager. Keep the baseline at zero so Resource Manager teardown
    frees (whose allocations happened during setup) are included symmetrically.
    */
    allocationsBefore = 0;
    freesBefore = 0;

    /*
    Node acquisition posts LOAD_DATA_BUFFER_NODE into the only usable slot.
    Posting LOAD_DATA_BUFFER then fails because the queue is full. Patch 0022
    enters node_unacquire() for cleanup; its FREE_DATA_BUFFER_NODE post also
    fails because the original node-load job still occupies that slot.
    */
    result = ma_resource_manager_data_buffer_init_ex(
        &context.resourceManager,
        &context.dataSourceConfig,
        &context.dataBuffer
    );

    if (result != MA_OUT_OF_MEMORY ||
        context.dataBuffer.pNode != NULL ||
        context.dataBuffer.pResourceManager != NULL ||
        context.resourceManager.pRootDataBufferNode != NULL) {
        printf("QUEUE_NODE_FREE_SETUP result=%d rootNull=%u bufferCleared=%u\n",
            (int)result,
            (unsigned)(context.resourceManager.pRootDataBufferNode == NULL),
            (unsigned)(context.dataBuffer.pNode == NULL &&
                       context.dataBuffer.pResourceManager == NULL));
        test_context_uninit(&context);
        return 2;
    }

    /*
    The only queued job is the earlier node-load job. It observes
    MA_UNAVAILABLE and retires order 0. The free-node order reserved by
    node_unacquire() has no queued job to retire it.
    */
    pumpResult = ma_resource_manager_process_next_job(&context.resourceManager);
    emptyResult = ma_resource_manager_process_next_job(&context.resourceManager);

    test_context_uninit(&context);

    allocationDelta = context.allocator.successfulAllocations - allocationsBefore;
    freeDelta = context.allocator.freeCalls - freesBefore;

    if (pumpResult != MA_UNAVAILABLE ||
        emptyResult != MA_NO_DATA_AVAILABLE ||
        allocationDelta <= freeDelta) {
        printf("QUEUE_NODE_FREE_NOT_REPRODUCED loadJob=%d empty=%d alloc=%u free=%u\n",
            (int)pumpResult,
            (int)emptyResult,
            (unsigned)allocationDelta,
            (unsigned)freeDelta);
        return 3;
    }

    printf("QUEUE_NODE_FREE_SATURATION=REPRODUCED loadJob=%d empty=%d alloc=%u free=%u leakedAllocations=%u\n",
        (int)pumpResult,
        (int)emptyResult,
        (unsigned)allocationDelta,
        (unsigned)freeDelta,
        (unsigned)(allocationDelta - freeDelta));
    return 0;
}

int main(void)
{
    int result;

    result = test_length_query_failure_cleans_decoder_and_node();
    if (result == 0) result = test_decoder_postinit_failure_closes_vfs_once();
    if (result == 0) result = test_decoded_buffer_allocation_failure_cleans_decoder();
    if (result == 0) result = test_unknown_length_bypasses_length_query();
    if (result == 0) result = test_connector_failure_releases_encoded_node_and_source();
    if (result == 0) result = test_async_regular_path_drains_jobs_in_order();
    if (result == 0) result = test_async_wait_init_initializes_connector_and_drains_jobs();
    if (result == 0) result = test_queue_full_reproduces_missing_node_free_job();

    if (result != 0) {
        printf("RESOURCE_MANAGER_DECODER_LIFECYCLE=FAIL (%d)\n", result);
        return 1;
    }

    puts("RESOURCE_MANAGER_DECODER_LIFECYCLE=PASS");
    return 0;
}
