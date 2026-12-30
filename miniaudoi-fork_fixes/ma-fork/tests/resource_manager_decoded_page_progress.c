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
    ma_uint32 freeCalls;
    ma_bool32 failNextAllocation;
} test_allocator;

typedef struct test_source
{
    ma_data_source_base base;
    ma_uint64 framesRemaining;
    ma_uint64 cursor;
    ma_result readResult;
    ma_uint32 sampleRate;
    ma_bool32 overreport;
} test_source;

typedef struct test_context
{
    ma_resource_manager resourceManager;
    ma_resource_manager_data_buffer_node node;
    test_source source;
    ma_decoder decoder;
    test_allocator allocator;
    ma_bool32 sourceInitialized;
    ma_bool32 decoderInitialized;
    ma_bool32 pageDataInitialized;
} test_context;

static void* test_rm_malloc(size_t size, void* pUserData)
{
    test_allocator* pAllocator = (test_allocator*)pUserData;
    pAllocator->allocationCalls += 1;
    if (pAllocator->failNextAllocation) {
        pAllocator->failNextAllocation = MA_FALSE;
        return NULL;
    }
    return malloc(size);
}

static void* test_rm_realloc(void* pMemory, size_t size, void* pUserData)
{
    test_allocator* pAllocator = (test_allocator*)pUserData;
    pAllocator->allocationCalls += 1;
    if (pAllocator->failNextAllocation) {
        pAllocator->failNextAllocation = MA_FALSE;
        return NULL;
    }
    return realloc(pMemory, size);
}

static void test_rm_free(void* pMemory, void* pUserData)
{
    test_allocator* pAllocator = (test_allocator*)pUserData;
    if (pMemory != NULL) pAllocator->freeCalls += 1;
    free(pMemory);
}

static ma_result test_source_read(ma_data_source* pDataSource, void* pFramesOut, ma_uint64 frameCount, ma_uint64* pFramesRead)
{
    test_source* pSource = (test_source*)pDataSource;
    ma_uint64 framesToRead = pSource->framesRemaining < frameCount ? pSource->framesRemaining : frameCount;
    ma_uint64 i;

    if (pFramesRead != NULL) {
        *pFramesRead = pSource->overreport ? frameCount + 1 : framesToRead;
    }
    if (pFramesOut != NULL) {
        float* pOutput = (float*)pFramesOut;
        for (i = 0; i < framesToRead; ++i) {
            pOutput[i] = (float)(pSource->cursor + i + 1);
        }
    }

    pSource->cursor += framesToRead;
    pSource->framesRemaining -= framesToRead;
    if (framesToRead > 0) return pSource->readResult;
    return pSource->readResult == MA_SUCCESS ? MA_AT_END : pSource->readResult;
}

static ma_result test_source_seek(ma_data_source* pDataSource, ma_uint64 frameIndex)
{
    ((test_source*)pDataSource)->cursor = frameIndex;
    return MA_SUCCESS;
}

static ma_result test_source_get_format(ma_data_source* pDataSource, ma_format* pFormat, ma_uint32* pChannels, ma_uint32* pSampleRate, ma_channel* pChannelMap, size_t channelMapCap)
{
    test_source* pSource = (test_source*)pDataSource;
    if (pFormat != NULL) *pFormat = ma_format_f32;
    if (pChannels != NULL) *pChannels = 1;
    if (pSampleRate != NULL) *pSampleRate = pSource->sampleRate;
    if (pChannelMap != NULL && channelMapCap > 0) pChannelMap[0] = MA_CHANNEL_MONO;
    return MA_SUCCESS;
}

static ma_result test_source_get_cursor(ma_data_source* pDataSource, ma_uint64* pCursor)
{
    if (pCursor == NULL) return MA_INVALID_ARGS;
    *pCursor = ((test_source*)pDataSource)->cursor;
    return MA_SUCCESS;
}

static ma_result test_source_get_length(ma_data_source* pDataSource, ma_uint64* pLength)
{
    (void)pDataSource;
    if (pLength == NULL) return MA_INVALID_ARGS;
    *pLength = 96000;
    return MA_SUCCESS;
}

static const ma_data_source_vtable g_testSourceVTable = {
    test_source_read,
    test_source_seek,
    test_source_get_format,
    test_source_get_cursor,
    test_source_get_length,
    NULL,
    0
};

static void* test_decoder_malloc(size_t size, void* pUserData)
{
    (void)pUserData;
    return malloc(size);
}

static void* test_decoder_realloc(void* pMemory, size_t size, void* pUserData)
{
    (void)pUserData;
    return realloc(pMemory, size);
}

static void test_decoder_free(void* pMemory, void* pUserData)
{
    (void)pUserData;
    free(pMemory);
}

static ma_result test_context_init(test_context* pContext, ma_result readResult, ma_uint64 framesAvailable)
{
    ma_data_source_config sourceConfig;
    ma_decoder_config decoderConfig;
    ma_result result;

    MA_ZERO_OBJECT(pContext);
    pContext->resourceManager.config.allocationCallbacks.pUserData = &pContext->allocator;
    pContext->resourceManager.config.allocationCallbacks.onMalloc = test_rm_malloc;
    pContext->resourceManager.config.allocationCallbacks.onRealloc = test_rm_realloc;
    pContext->resourceManager.config.allocationCallbacks.onFree = test_rm_free;

    result = ma_paged_audio_buffer_data_init(ma_format_f32, 1, &pContext->node.data.backend.decodedPaged.data);
    if (result != MA_SUCCESS) {
        printf("INIT paged data failed: %d\n", result);
        return result;
    }
    pContext->pageDataInitialized = MA_TRUE;
    pContext->node.data.backend.decodedPaged.sampleRate = 48000;
    ma_resource_manager_data_buffer_node_set_data_supply_type(
        &pContext->node,
        ma_resource_manager_data_supply_type_decoded_paged
    );

    pContext->source.framesRemaining = framesAvailable;
    pContext->source.readResult = readResult;
    pContext->source.sampleRate = 48000;

    sourceConfig = ma_data_source_config_init();
    sourceConfig.vtable = &g_testSourceVTable;
    result = ma_data_source_init(&sourceConfig, (ma_data_source*)&pContext->source);
    if (result != MA_SUCCESS) {
        printf("INIT data source failed: %d\n", result);
        return result;
    }
    pContext->sourceInitialized = MA_TRUE;

    MA_ZERO_OBJECT(&pContext->decoder);
    pContext->decoder.pBackend = (ma_data_source*)&pContext->source;
    pContext->decoder.allocationCallbacks.onMalloc = test_decoder_malloc;
    pContext->decoder.allocationCallbacks.onRealloc = test_decoder_realloc;
    pContext->decoder.allocationCallbacks.onFree = test_decoder_free;
    decoderConfig = ma_decoder_config_init(ma_format_f32, 1, 48000);
    result = ma_decoder__init_data_converter(&pContext->decoder, &decoderConfig);
    if (result != MA_SUCCESS) {
        printf("INIT decoder converter failed: %d\n", result);
        return result;
    }
    pContext->decoderInitialized = MA_TRUE;

    return MA_SUCCESS;
}

static void test_context_uninit(test_context* pContext)
{
    if (pContext->decoderInitialized) ma_decoder_uninit(&pContext->decoder);
    if (pContext->sourceInitialized) ma_data_source_uninit((ma_data_source*)&pContext->source);
    if (pContext->pageDataInitialized) {
        ma_paged_audio_buffer_data_uninit(
            &pContext->node.data.backend.decodedPaged.data,
            &pContext->resourceManager.config.allocationCallbacks
        );
    }
}

static int test_decode_page(
    ma_result decoderResult,
    ma_uint64 availableFrames,
    ma_bool32 overreport,
    ma_uint64 initialDecodedCount,
    ma_bool32 failAllocation,
    ma_result expectedResult,
    ma_uint64 expectedPageLength,
    ma_uint64 expectedDecodedCount,
    ma_uint32 expectedFreeCallsBeforeUninit,
    ma_uint32 expectedFreeCallsAfterUninit)
{
    test_context context;
    ma_result result;
    ma_result lengthResult;
    ma_uint64 pageLength = 999;
    ma_paged_audio_buffer_page* pHead;
    ma_paged_audio_buffer_page* pFirstPage;

    result = test_context_init(&context, decoderResult, availableFrames);
    if (result != MA_SUCCESS) {
        test_context_uninit(&context);
        return 1;
    }

    context.source.overreport = overreport;
    context.node.data.backend.decodedPaged.decodedFrameCount = initialDecodedCount;
    context.allocator.failNextAllocation = failAllocation;

    result = ma_resource_manager_data_buffer_node_decode_next_page(
        &context.resourceManager,
        &context.node,
        &context.decoder
    );
    lengthResult = ma_paged_audio_buffer_data_get_length_in_pcm_frames(
        &context.node.data.backend.decodedPaged.data,
        &pageLength
    );

    if (result != expectedResult ||
        lengthResult != MA_SUCCESS ||
        pageLength != expectedPageLength ||
        context.node.data.backend.decodedPaged.decodedFrameCount != expectedDecodedCount ||
        context.allocator.allocationCalls != 1 ||
        context.allocator.freeCalls != expectedFreeCallsBeforeUninit) {
        printf("MISMATCH result=%d expected=%d lengthResult=%d pageLength=%llu expectedLength=%llu decoded=%llu expectedDecoded=%llu alloc=%u free=%u expectedFree=%u\\n",
            (int)result, (int)expectedResult, (int)lengthResult,
            (unsigned long long)pageLength, (unsigned long long)expectedPageLength,
            (unsigned long long)context.node.data.backend.decodedPaged.decodedFrameCount,
            (unsigned long long)expectedDecodedCount,
            (unsigned)context.allocator.allocationCalls, (unsigned)context.allocator.freeCalls,
            (unsigned)expectedFreeCallsBeforeUninit);
        test_context_uninit(&context);
        return 2;
    }

    if (expectedPageLength > 0) {
        pHead = ma_paged_audio_buffer_data_get_head(&context.node.data.backend.decodedPaged.data);
        pFirstPage = (ma_paged_audio_buffer_page*)ma_atomic_load_ptr(&pHead->pNext);
        if (pFirstPage == NULL ||
            pFirstPage->sizeInFrames != expectedPageLength ||
            ((float*)pFirstPage->pAudioData)[0] != 1.0f) {
            test_context_uninit(&context);
            return 3;
        }
    }

    test_context_uninit(&context);
    if (context.allocator.freeCalls != expectedFreeCallsAfterUninit) return 4;
    return 0;
}

static int test_partial_success(void)
{
    return test_decode_page(MA_SUCCESS, 3, MA_FALSE, 0, MA_FALSE, MA_SUCCESS, 3, 3, 0, 1);
}

static int test_partial_at_end(void)
{
    return test_decode_page(MA_AT_END, 3, MA_FALSE, 0, MA_FALSE, MA_SUCCESS, 3, 3, 0, 1);
}

static int test_partial_error(void)
{
    return test_decode_page(MA_IO_ERROR, 3, MA_FALSE, 0, MA_FALSE, MA_IO_ERROR, 3, 3, 0, 1);
}

static int test_empty_success_page_is_freed(void)
{
    return test_decode_page(MA_SUCCESS, 0, MA_FALSE, 0, MA_FALSE, MA_AT_END, 0, 0, 1, 1);
}

static int test_overreported_frames_are_rejected(void)
{
    return test_decode_page(MA_SUCCESS, 2, MA_TRUE, 0, MA_FALSE, MA_INVALID_DATA, 0, 0, 1, 1);
}

static int test_decoded_counter_overflow_is_rejected(void)
{
    return test_decode_page(MA_SUCCESS, 2, MA_FALSE, (ma_uint64)-1 - 1, MA_FALSE, MA_INVALID_DATA, 0, (ma_uint64)-1 - 1, 1, 1);
}

static int test_page_allocation_failure(void)
{
    return test_decode_page(MA_SUCCESS, 2, MA_FALSE, 0, MA_TRUE, MA_OUT_OF_MEMORY, 0, 0, 0, 0);
}

int main(void)
{
    int result = test_partial_success();
    if (result == 0) result = test_partial_at_end();
    if (result == 0) result = test_partial_error();
    if (result == 0) result = test_empty_success_page_is_freed();
    if (result == 0) result = test_overreported_frames_are_rejected();
    if (result == 0) result = test_decoded_counter_overflow_is_rejected();
    if (result == 0) result = test_page_allocation_failure();

    if (result != 0) {
        printf("RESOURCE_MANAGER_DECODED_PAGE_PROGRESS=FAIL (%d)\n", result);
        return 1;
    }
    puts("RESOURCE_MANAGER_DECODED_PAGE_PROGRESS=PASS");
    return 0;
}
