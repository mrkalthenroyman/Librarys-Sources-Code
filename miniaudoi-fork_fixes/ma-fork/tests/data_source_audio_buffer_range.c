#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"

#include <string.h>

static int test_audio_buffer_ref_ranges(void)
{
    float source[4] = {0.25f, -0.5f, 0.75f, -1.0f};
    float output[4] = {0, 0, 0, 0};
    ma_audio_buffer_ref ref;
    ma_uint64 got;
    void* invalid = (void*)(size_t)1;
    void* mapped = invalid;
    ma_uint64 mapCount;

    if (ma_audio_buffer_ref_init(ma_format_f32, 2, source, 2, &ref) != MA_SUCCESS) return 1;
    got = ma_audio_buffer_ref_read_pcm_frames(&ref, invalid, ~(ma_uint64)0, MA_FALSE);
    if (got != 0 || ref.cursor != 0) return 2;

    got = ma_audio_buffer_ref_read_pcm_frames(&ref, output, 3, MA_FALSE);
    if (got != 2 || ref.cursor != 2) return 3;
    if (memcmp(output, source, sizeof(source)) != 0) return 4;

    ref.sizeInFrames = ~(ma_uint64)0;
    ref.cursor = ~(ma_uint64)0 - 1;
    mapCount = 1;
    if (ma_audio_buffer_ref_map(&ref, &mapped, &mapCount) != MA_TOO_BIG) return 5;
    if (mapped != NULL || mapCount != 0) return 6;

    ref.sizeInFrames = 2;
    ref.cursor = 3;
    mapCount = 1;
    if (ma_audio_buffer_ref_map(&ref, &mapped, &mapCount) != MA_INVALID_ARGS) return 7;
    return 0;
}

static int test_data_source_ranges_and_discard_capacity(void)
{
    float source[4] = {0.125f, -0.25f, 0.5f, -1.0f};
    float output[4] = {0, 0, 0, 0};
    ma_audio_buffer_ref ref;
    ma_uint64 framesRead;
    void* invalid = (void*)(size_t)1;
    ma_result result;

    if (ma_audio_buffer_ref_init(ma_format_f32, 2, source, 2, &ref) != MA_SUCCESS) return 8;
    framesRead = 99;
    result = ma_data_source_read_pcm_frames((ma_data_source*)&ref, invalid, ~(ma_uint64)0, &framesRead);
    if (result != MA_TOO_BIG || framesRead != 0 || ref.cursor != 0) return 9;

    result = ma_data_source_read_pcm_frames((ma_data_source*)&ref, output, 2, &framesRead);
    if (result != MA_SUCCESS || framesRead != 2) return 10;
    if (memcmp(output, source, sizeof(source)) != 0) return 11;

    if (ma_audio_buffer_ref_init(ma_format_f32, 0xFFFFFFFFu, source, 1, &ref) != MA_SUCCESS) return 12;
    framesRead = 99;
    result = ma_data_source_read_pcm_frames((ma_data_source*)&ref, NULL, 1, &framesRead);
    if (result != MA_TOO_BIG || framesRead != 0) return 13;
    return 0;
}

static int test_audio_buffer_allocation_ranges(void)
{
    ma_audio_buffer_config config;
    ma_audio_buffer* pBuffer = (ma_audio_buffer*)1;
    ma_audio_buffer* pNormal = NULL;
    ma_paged_audio_buffer_data paged;
    ma_paged_audio_buffer_page* pPage = (ma_paged_audio_buffer_page*)1;
    float source[4] = {1.0f, 0.5f, -0.5f, -1.0f};
    float output[4] = {0, 0, 0, 0};

    MA_ZERO_OBJECT(&config);
    config.format = ma_format_f32;
    config.channels = 2;
    config.sampleRate = 48000;
    config.sizeInFrames = ~(ma_uint64)0;
    config.pData = NULL;
    if (ma_audio_buffer_alloc_and_init(&config, &pBuffer) != MA_OUT_OF_MEMORY) return 14;
    if (pBuffer != NULL) return 15;

    config.sizeInFrames = 2;
    config.pData = source;
    if (ma_audio_buffer_alloc_and_init(&config, &pNormal) != MA_SUCCESS || pNormal == NULL) return 16;
    if (ma_audio_buffer_read_pcm_frames(pNormal, output, 2, MA_FALSE) != 2) {
        ma_audio_buffer_uninit_and_free(pNormal);
        return 17;
    }
    if (memcmp(output, source, sizeof(source)) != 0) {
        ma_audio_buffer_uninit_and_free(pNormal);
        return 18;
    }
    ma_audio_buffer_uninit_and_free(pNormal);

    if (ma_paged_audio_buffer_data_init(ma_format_f32, 2, &paged) != MA_SUCCESS) return 19;
    if (ma_paged_audio_buffer_data_allocate_page(&paged, ~(ma_uint64)0, NULL, NULL, &pPage) != MA_OUT_OF_MEMORY) return 20;
    if (pPage != NULL) return 21;

    if (ma_paged_audio_buffer_data_allocate_page(&paged, 2, source, NULL, &pPage) != MA_SUCCESS || pPage == NULL) return 22;
    if (pPage->sizeInFrames != 2 || memcmp(pPage->pAudioData, source, sizeof(source)) != 0) {
        ma_paged_audio_buffer_data_free_page(&paged, pPage, NULL);
        return 23;
    }
    ma_paged_audio_buffer_data_free_page(&paged, pPage, NULL);
    return 0;
}

int main(void)
{
    int r = test_audio_buffer_ref_ranges();
    if (r != 0) return r;
    r = test_data_source_ranges_and_discard_capacity();
    if (r != 0) return r;
    return test_audio_buffer_allocation_ranges();
}
