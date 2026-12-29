#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_WAV
#define MA_NO_FLAC
#define MA_NO_MP3
#define MA_NO_VORBIS
#define MA_NO_ENCODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct test_source
{
    ma_data_source_base base;
    ma_uint64 cursor;
    ma_uint64 remaining;
    ma_result readResult;
    ma_uint32 sampleRate;
    ma_uint32 readCalls;
    ma_uint32 seekCalls;
} test_source;

typedef struct test_resampler
{
    ma_uint32 calls;
    ma_uint32 resetCalls;
    ma_uint64 consume;
    ma_uint64 produce;
    ma_result result;
} test_resampler;

static ma_result test_source_read(ma_data_source* pDataSource, void* pFramesOut, ma_uint64 frameCount, ma_uint64* pFramesRead)
{
    test_source* pSource = (test_source*)pDataSource;
    ma_uint64 framesToRead = (pSource->remaining < frameCount) ? pSource->remaining : frameCount;
    ma_uint64 i;

    pSource->readCalls += 1;
    if (pFramesRead != NULL) {
        *pFramesRead = framesToRead;
    }

    if (pFramesOut != NULL) {
        float* pOutput = (float*)pFramesOut;
        for (i = 0; i < framesToRead; ++i) {
            pOutput[i] = (float)(pSource->cursor + i + 1);
        }
    }

    pSource->cursor += framesToRead;
    pSource->remaining -= framesToRead;

    if (framesToRead > 0) {
        return pSource->readResult;
    }

    return (pSource->readResult == MA_SUCCESS) ? MA_AT_END : pSource->readResult;
}

static ma_result test_source_seek(ma_data_source* pDataSource, ma_uint64 frameIndex)
{
    test_source* pSource = (test_source*)pDataSource;
    pSource->cursor = frameIndex;
    pSource->remaining = 16;
    pSource->seekCalls += 1;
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
    *pCursor = ((test_source*)pDataSource)->cursor;
    return MA_SUCCESS;
}

static ma_result test_source_get_length(ma_data_source* pDataSource, ma_uint64* pLength)
{
    (void)pDataSource;
    *pLength = 64;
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

static ma_result test_resampler_get_heap_size(void* pUserData, const ma_resampler_config* pConfig, size_t* pHeapSize)
{
    (void)pUserData;
    (void)pConfig;
    *pHeapSize = 0;
    return MA_SUCCESS;
}

static ma_result test_resampler_init(void* pUserData, const ma_resampler_config* pConfig, void* pHeap, ma_resampling_backend** ppBackend)
{
    (void)pConfig;
    (void)pHeap;
    *ppBackend = (ma_resampling_backend*)pUserData;
    return MA_SUCCESS;
}

static void test_resampler_uninit(void* pUserData, ma_resampling_backend* pBackend, const ma_allocation_callbacks* pAllocationCallbacks)
{
    (void)pUserData;
    (void)pBackend;
    (void)pAllocationCallbacks;
}

static ma_result test_resampler_process(void* pUserData, ma_resampling_backend* pBackend, const void* pFramesIn, ma_uint64* pFrameCountIn, void* pFramesOut, ma_uint64* pFrameCountOut)
{
    test_resampler* pState = (test_resampler*)pBackend;
    ma_uint64 inputCount = (pFrameCountIn != NULL) ? *pFrameCountIn : 0;
    ma_uint64 outputCount = (pFrameCountOut != NULL) ? *pFrameCountOut : 0;
    const float* pInput = (const float*)pFramesIn;
    float* pOutput = (float*)pFramesOut;
    ma_uint64 i;

    (void)pUserData;
    pState->calls += 1;

    if (inputCount > pState->consume) inputCount = pState->consume;
    if (outputCount > pState->produce) outputCount = pState->produce;
    if (inputCount == 0 && pState->calls > 1) outputCount = 0;

    if (pOutput != NULL) {
        for (i = 0; i < outputCount; ++i) {
            pOutput[i] = (pInput != NULL && i < inputCount) ? pInput[i] : 0.0f;
        }
    }

    if (pFrameCountIn != NULL) *pFrameCountIn = inputCount;
    if (pFrameCountOut != NULL) *pFrameCountOut = outputCount;
    return pState->result;
}

static ma_result test_resampler_get_required_input(void* pUserData, const ma_resampling_backend* pBackend, ma_uint64 outputCount, ma_uint64* pInputCount)
{
    (void)pUserData;
    (void)pBackend;
    *pInputCount = outputCount;
    return MA_SUCCESS;
}

static ma_result test_resampler_reset(void* pUserData, ma_resampling_backend* pBackend)
{
    test_resampler* pState = (test_resampler*)pBackend;
    (void)pUserData;
    pState->calls = 0;
    pState->resetCalls += 1;
    return MA_SUCCESS;
}

static ma_resampling_backend_vtable g_testResamplerVTableCache = {
    test_resampler_get_heap_size,
    test_resampler_init,
    test_resampler_uninit,
    test_resampler_process,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    test_resampler_reset
};

static ma_resampling_backend_vtable g_testResamplerVTableStack = {
    test_resampler_get_heap_size,
    test_resampler_init,
    test_resampler_uninit,
    test_resampler_process,
    NULL,
    NULL,
    NULL,
    test_resampler_get_required_input,
    NULL,
    test_resampler_reset
};

static void* test_malloc(size_t size, void* pUserData)
{
    (void)pUserData;
    return malloc(size);
}

static void* test_realloc(void* pMemory, size_t size, void* pUserData)
{
    (void)pUserData;
    return realloc(pMemory, size);
}

static void test_free(void* pMemory, void* pUserData)
{
    (void)pUserData;
    free(pMemory);
}

static ma_result init_test_decoder(test_source* pSource, test_resampler* pBackend, ma_decoder* pDecoder, ma_bool32 useStackPath)
{
    ma_data_source_config sourceConfig = ma_data_source_config_init();
    ma_decoder_config decoderConfig = ma_decoder_config_init(ma_format_f32, 1, 44100);
    ma_result result;

    memset(pSource, 0, sizeof(*pSource));
    pSource->remaining = 4;
    pSource->readResult = MA_SUCCESS;
    pSource->sampleRate = 48000;

    sourceConfig.vtable = &g_testSourceVTable;
    result = ma_data_source_init(&sourceConfig, (ma_data_source*)pSource);
    if (result != MA_SUCCESS) return result;

    memset(pDecoder, 0, sizeof(*pDecoder));
    pDecoder->allocationCallbacks.onMalloc = test_malloc;
    pDecoder->allocationCallbacks.onRealloc = test_realloc;
    pDecoder->allocationCallbacks.onFree = test_free;

    memset(pBackend, 0, sizeof(*pBackend));
    pBackend->consume = 4;
    pBackend->produce = 4;
    pBackend->result = MA_SUCCESS;

    pDecoder->pBackend = (ma_data_source*)pSource;
    decoderConfig.resampling.format = ma_format_f32;
    decoderConfig.resampling.channels = 1;
    decoderConfig.resampling.sampleRateIn = pSource->sampleRate;
    decoderConfig.resampling.sampleRateOut = decoderConfig.sampleRate;
    decoderConfig.resampling.algorithm = ma_resample_algorithm_custom;
    decoderConfig.resampling.pBackendVTable = useStackPath ? &g_testResamplerVTableStack : &g_testResamplerVTableCache;
    decoderConfig.resampling.pBackendUserData = pBackend;

    return ma_decoder__init_data_converter(pDecoder, &decoderConfig);
}

static void uninit_test_decoder(test_source* pSource, ma_decoder* pDecoder)
{
    ma_decoder_uninit(pDecoder);
    ma_data_source_uninit((ma_data_source*)pSource);
}

static int test_converter_partial_error(ma_bool32 useStackPath)
{
    test_source source;
    test_resampler backend;
    ma_decoder decoder;
    ma_uint64 framesRead = 0;
    float output[8] = {0};
    ma_result result;

    result = init_test_decoder(&source, &backend, &decoder, useStackPath);
    if (result != MA_SUCCESS) return 1;
    backend.consume = 3;
    backend.produce = 2;
    backend.result = MA_IO_ERROR;

    result = ma_decoder_read_pcm_frames(&decoder, output, 4, &framesRead);
    if (result != MA_IO_ERROR || framesRead != 2 || decoder.readPointerInPCMFrames != 2) {
        uninit_test_decoder(&source, &decoder);
        return 2;
    }
    if (output[0] != 1.0f || output[1] != 2.0f) {
        uninit_test_decoder(&source, &decoder);
        return 3;
    }
    if (!useStackPath && (decoder.inputCacheConsumed != 3 || decoder.inputCacheRemaining != 1)) {
        uninit_test_decoder(&source, &decoder);
        return 4;
    }

    uninit_test_decoder(&source, &decoder);
    return 0;
}

static int test_source_error_with_available_frames(ma_bool32 useStackPath)
{
    test_source source;
    test_resampler backend;
    ma_decoder decoder;
    ma_uint64 framesRead = 0;
    float output[8] = {0};
    ma_result result;

    result = init_test_decoder(&source, &backend, &decoder, useStackPath);
    if (result != MA_SUCCESS) return 1;
    source.remaining = 3;
    source.readResult = MA_IO_ERROR;
    backend.consume = 3;
    backend.produce = 3;

    result = ma_decoder_read_pcm_frames(&decoder, output, 4, &framesRead);
    if (result != MA_IO_ERROR || framesRead != 3 || decoder.readPointerInPCMFrames != 3) {
        uninit_test_decoder(&source, &decoder);
        return 2;
    }
    if (output[0] != 1.0f || output[1] != 2.0f || output[2] != 3.0f) {
        uninit_test_decoder(&source, &decoder);
        return 3;
    }
    if (!useStackPath && (decoder.inputCacheConsumed != 3 || decoder.inputCacheRemaining != 0)) {
        uninit_test_decoder(&source, &decoder);
        return 4;
    }

    uninit_test_decoder(&source, &decoder);
    return 0;
}

static int test_empty_source_error_drains_buffered_output(ma_bool32 useStackPath)
{
    test_source source;
    test_resampler backend;
    ma_decoder decoder;
    ma_uint64 framesRead = 0;
    float output[8] = {0};
    ma_result result;

    result = init_test_decoder(&source, &backend, &decoder, useStackPath);
    if (result != MA_SUCCESS) return 1;
    source.remaining = 0;
    source.readResult = MA_IO_ERROR;
    backend.consume = 0;
    backend.produce = 1;

    result = ma_decoder_read_pcm_frames(&decoder, output, 4, &framesRead);
    if (result != MA_IO_ERROR || framesRead != 1 || decoder.readPointerInPCMFrames != 1 || output[0] != 0.0f) {
        uninit_test_decoder(&source, &decoder);
        return 2;
    }

    uninit_test_decoder(&source, &decoder);
    return 0;
}

static int test_format_mismatch_is_rejected(void)
{
    test_source source;
    test_resampler backend;
    ma_decoder decoder;
    ma_uint64 framesRead = 99;
    float output[8] = {0};
    ma_result result;

    result = init_test_decoder(&source, &backend, &decoder, MA_TRUE);
    if (result != MA_SUCCESS) return 1;
    source.sampleRate = 32000;

    result = ma_decoder_read_pcm_frames(&decoder, output, 4, &framesRead);
    if (result != MA_INVALID_DATA || framesRead != 0 || decoder.readPointerInPCMFrames != 0 || source.readCalls != 0) {
        uninit_test_decoder(&source, &decoder);
        return 2;
    }

    uninit_test_decoder(&source, &decoder);
    return 0;
}

static int test_seek_flushes_read_ahead_cache(void)
{
    test_source source;
    test_resampler backend;
    ma_decoder decoder;
    ma_result result;
    ma_uint64 expectedInternalFrame;

    result = init_test_decoder(&source, &backend, &decoder, MA_FALSE);
    if (result != MA_SUCCESS || decoder.pInputCache == NULL) return 1;

    source.cursor = 1; /* Backend cursor can already equal the target because its cache was read ahead. */
    decoder.readPointerInPCMFrames = 0;
    decoder.inputCacheConsumed = 2;
    decoder.inputCacheRemaining = 2;

    expectedInternalFrame = ma_calculate_frame_count_after_resampling(source.sampleRate, decoder.outputSampleRate, 1);
    result = ma_decoder_seek_to_pcm_frame(&decoder, 1);
    if (result != MA_SUCCESS || source.seekCalls != 1 || source.cursor != expectedInternalFrame) {
        uninit_test_decoder(&source, &decoder);
        return 2;
    }
    if (decoder.readPointerInPCMFrames != 1 || decoder.inputCacheConsumed != 0 || decoder.inputCacheRemaining != 0 || backend.resetCalls != 1) {
        uninit_test_decoder(&source, &decoder);
        return 3;
    }

    source.cursor = 77;
    decoder.inputCacheConsumed = 1;
    decoder.inputCacheRemaining = 2;
    result = ma_decoder_seek_to_pcm_frame(&decoder, 1);
    if (result != MA_SUCCESS || source.seekCalls != 1 || source.cursor != 77 || decoder.inputCacheConsumed != 1 || decoder.inputCacheRemaining != 2 || backend.resetCalls != 1) {
        uninit_test_decoder(&source, &decoder);
        return 4;
    }

    uninit_test_decoder(&source, &decoder);
    return 0;
}

static int test_normal_read_and_eof(ma_bool32 useStackPath)
{
    test_source source;
    test_resampler backend;
    ma_decoder decoder;
    ma_uint64 framesRead = 0;
    float output[8] = {0};
    ma_result result;

    result = init_test_decoder(&source, &backend, &decoder, useStackPath);
    if (result != MA_SUCCESS) return 1;
    backend.consume = 4;
    backend.produce = 4;
    backend.result = MA_SUCCESS;

    result = ma_decoder_read_pcm_frames(&decoder, output, 4, &framesRead);
    if (result != MA_SUCCESS || framesRead != 4 || decoder.readPointerInPCMFrames != 4 ||
        output[0] != 1.0f || output[3] != 4.0f) {
        uninit_test_decoder(&source, &decoder);
        return 2;
    }

    framesRead = 99;
    result = ma_decoder_read_pcm_frames(&decoder, output, 4, &framesRead);
    if (result != MA_AT_END || framesRead != 0 || decoder.readPointerInPCMFrames != 4) {
        uninit_test_decoder(&source, &decoder);
        return 3;
    }

    uninit_test_decoder(&source, &decoder);
    return 0;
}

static int test_invalid_cache_state_is_rejected(void)
{
    test_source source;
    test_resampler backend;
    ma_decoder decoder;
    ma_uint64 framesRead = 99;
    float output[8] = {0};
    ma_result result;

    result = init_test_decoder(&source, &backend, &decoder, MA_FALSE);
    if (result != MA_SUCCESS || decoder.pInputCache == NULL) return 1;
    decoder.inputCacheConsumed = decoder.inputCacheCap + 1;

    result = ma_decoder_read_pcm_frames(&decoder, output, 4, &framesRead);
    if (result != MA_INVALID_DATA || framesRead != 0 || source.readCalls != 0 || decoder.readPointerInPCMFrames != 0) {
        uninit_test_decoder(&source, &decoder);
        return 2;
    }

    uninit_test_decoder(&source, &decoder);
    return 0;
}

static int test_output_span_overflow_is_rejected(void)
{
    test_source source;
    test_resampler backend;
    ma_decoder decoder;
    ma_uint64 framesRead = 99;
    float output[8] = {0};
    ma_result result;

    result = init_test_decoder(&source, &backend, &decoder, MA_TRUE);
    if (result != MA_SUCCESS) return 1;

    result = ma_decoder_read_pcm_frames(&decoder, output, (ma_uint64)-1, &framesRead);
    if (result != MA_TOO_BIG || framesRead != 0 || source.readCalls != 0 || decoder.readPointerInPCMFrames != 0) {
        uninit_test_decoder(&source, &decoder);
        return 2;
    }

    uninit_test_decoder(&source, &decoder);
    return 0;
}

static int test_cursor_overflow_is_rejected(void)
{
    test_source source;
    test_resampler backend;
    ma_decoder decoder;
    ma_uint64 framesRead = 99;
    float output[2] = {0};
    ma_result result;

    result = init_test_decoder(&source, &backend, &decoder, MA_TRUE);
    if (result != MA_SUCCESS) return 1;

    decoder.readPointerInPCMFrames = (ma_uint64)-1;
    result = ma_decoder_read_pcm_frames(&decoder, output, 1, &framesRead);
    if (result != MA_TOO_BIG || framesRead != 0 || source.readCalls != 0) {
        uninit_test_decoder(&source, &decoder);
        return 2;
    }

    uninit_test_decoder(&source, &decoder);
    return 0;
}

int main(void)
{
    int result;

    result = test_converter_partial_error(MA_FALSE);
    if (result == 0) result = test_converter_partial_error(MA_TRUE);
    if (result == 0) result = test_source_error_with_available_frames(MA_FALSE);
    if (result == 0) result = test_source_error_with_available_frames(MA_TRUE);
    if (result == 0) result = test_empty_source_error_drains_buffered_output(MA_FALSE);
    if (result == 0) result = test_empty_source_error_drains_buffered_output(MA_TRUE);
    if (result == 0) result = test_format_mismatch_is_rejected();
    if (result == 0) result = test_seek_flushes_read_ahead_cache();
    if (result == 0) result = test_invalid_cache_state_is_rejected();
    if (result == 0) result = test_normal_read_and_eof(MA_FALSE);
    if (result == 0) result = test_normal_read_and_eof(MA_TRUE);
    if (result == 0) result = test_output_span_overflow_is_rejected();
    if (result == 0) result = test_cursor_overflow_is_rejected();

    if (result != 0) {
        printf("DECODER_CACHE_PROGRESS_SEEK=FAIL (%d)\n", result);
        return 1;
    }

    puts("DECODER_CACHE_PROGRESS_SEEK=PASS");
    return 0;
}
