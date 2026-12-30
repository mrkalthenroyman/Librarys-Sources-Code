#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_ENCODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"

#include <stdio.h>
#include <string.h>

static int test_seek_preserves_64bit_relative_cursor(void)
{
    ma_paged_audio_buffer_data data;
    ma_paged_audio_buffer buffer;
    ma_paged_audio_buffer_config config;
    ma_paged_audio_buffer_page page;
    ma_uint64 firstFrameAbove32 = (ma_uint64)0xFFFFFFFFU + 1;
    ma_uint64 targetFrame = firstFrameAbove32 + 17;
    ma_result result;

    result = ma_paged_audio_buffer_data_init(ma_format_u8, 1, &data);
    if (result != MA_SUCCESS) return 1;

    memset(&page, 0, sizeof(page));
    page.sizeInFrames = firstFrameAbove32 + 64;
    result = ma_paged_audio_buffer_data_append_page(&data, &page);
    if (result != MA_SUCCESS) return 2;

    config = ma_paged_audio_buffer_config_init(&data);
    result = ma_paged_audio_buffer_init(&config, &buffer);
    if (result != MA_SUCCESS) return 3;

    result = ma_paged_audio_buffer_seek_to_pcm_frame(&buffer, targetFrame);
    if (result != MA_SUCCESS) return 4;
    if (buffer.relativeCursor != targetFrame || buffer.absoluteCursor != targetFrame) return 5;

    ma_paged_audio_buffer_uninit(&buffer);
    return 0;
}

static int test_length_overflow_is_reported_without_partial_output(void)
{
    ma_paged_audio_buffer_data data;
    ma_paged_audio_buffer_page first;
    ma_paged_audio_buffer_page second;
    ma_uint64 length = 123;
    ma_result result;

    result = ma_paged_audio_buffer_data_init(ma_format_u8, 1, &data);
    if (result != MA_SUCCESS) return 1;

    memset(&first, 0, sizeof(first));
    memset(&second, 0, sizeof(second));
    first.sizeInFrames = (ma_uint64)-1;
    second.sizeInFrames = 1;

    result = ma_paged_audio_buffer_data_append_page(&data, &first);
    if (result != MA_SUCCESS) return 2;
    result = ma_paged_audio_buffer_data_append_page(&data, &second);
    if (result != MA_SUCCESS) return 3;

    result = ma_paged_audio_buffer_data_get_length_in_pcm_frames(&data, &length);
    if (result != MA_TOO_BIG || length != 0) return 4;

    return 0;
}

static int test_failed_seek_preserves_live_cursor(void)
{
    ma_paged_audio_buffer_data data;
    ma_paged_audio_buffer buffer;
    ma_paged_audio_buffer_config config;
    ma_paged_audio_buffer_page page;
    ma_paged_audio_buffer_page* pOriginalPage;
    ma_result result;

    result = ma_paged_audio_buffer_data_init(ma_format_u8, 1, &data);
    if (result != MA_SUCCESS) return 1;

    memset(&page, 0, sizeof(page));
    page.sizeInFrames = 16;
    result = ma_paged_audio_buffer_data_append_page(&data, &page);
    if (result != MA_SUCCESS) return 2;

    config = ma_paged_audio_buffer_config_init(&data);
    result = ma_paged_audio_buffer_init(&config, &buffer);
    if (result != MA_SUCCESS) return 3;

    result = ma_paged_audio_buffer_seek_to_pcm_frame(&buffer, 7);
    if (result != MA_SUCCESS) return 4;

    pOriginalPage = buffer.pCurrent;
    result = ma_paged_audio_buffer_seek_to_pcm_frame(&buffer, 17);
    if (result != MA_BAD_SEEK) return 5;
    if (buffer.pCurrent != pOriginalPage ||
        buffer.relativeCursor != 7 ||
        buffer.absoluteCursor != 7) return 6;

    ma_paged_audio_buffer_uninit(&buffer);
    return 0;
}

static int test_short_read_preserves_count_and_data(void)
{
    ma_paged_audio_buffer_data data;
    ma_paged_audio_buffer buffer;
    ma_paged_audio_buffer_config config;
    ma_paged_audio_buffer_page* pPage = NULL;
    const ma_uint8 source[2] = {0x11, 0x22};
    ma_uint8 output[4] = {0, 0, 0, 0};
    ma_uint64 framesRead = 99;
    ma_result result;

    result = ma_paged_audio_buffer_data_init(ma_format_u8, 1, &data);
    if (result != MA_SUCCESS) return 1;

    result = ma_paged_audio_buffer_data_allocate_page(&data, 2, source, NULL, &pPage);
    if (result != MA_SUCCESS) return 2;

    result = ma_paged_audio_buffer_data_append_page(&data, pPage);
    if (result != MA_SUCCESS) {
        ma_paged_audio_buffer_data_free_page(&data, pPage, NULL);
        return 3;
    }

    config = ma_paged_audio_buffer_config_init(&data);
    result = ma_paged_audio_buffer_init(&config, &buffer);
    if (result != MA_SUCCESS) {
        ma_paged_audio_buffer_data_uninit(&data, NULL);
        return 4;
    }

    result = ma_paged_audio_buffer_read_pcm_frames(&buffer, output, 4, &framesRead);
    if (result != MA_AT_END || framesRead != 2 ||
        output[0] != source[0] || output[1] != source[1] ||
        buffer.relativeCursor != 2 || buffer.absoluteCursor != 2) {
        ma_paged_audio_buffer_uninit(&buffer);
        ma_paged_audio_buffer_data_uninit(&data, NULL);
        return 5;
    }

    ma_paged_audio_buffer_uninit(&buffer);
    ma_paged_audio_buffer_data_uninit(&data, NULL);
    return 0;
}


static int test_read_skips_empty_page(void)
{
    ma_paged_audio_buffer_data data;
    ma_paged_audio_buffer buffer;
    ma_paged_audio_buffer_config config;
    ma_paged_audio_buffer_page* pEmptyPage = NULL;
    ma_paged_audio_buffer_page* pAudioPage = NULL;
    const ma_uint8 source[1] = {0x5A};
    ma_uint8 output[1] = {0};
    ma_uint64 framesRead = 99;
    ma_result result;

    result = ma_paged_audio_buffer_data_init(ma_format_u8, 1, &data);
    if (result != MA_SUCCESS) return 1;

    result = ma_paged_audio_buffer_data_allocate_page(&data, 0, NULL, NULL, &pEmptyPage);
    if (result != MA_SUCCESS) return 2;
    result = ma_paged_audio_buffer_data_append_page(&data, pEmptyPage);
    if (result != MA_SUCCESS) {
        ma_paged_audio_buffer_data_free_page(&data, pEmptyPage, NULL);
        return 3;
    }

    result = ma_paged_audio_buffer_data_allocate_page(&data, 1, source, NULL, &pAudioPage);
    if (result != MA_SUCCESS) {
        ma_paged_audio_buffer_data_uninit(&data, NULL);
        return 4;
    }
    result = ma_paged_audio_buffer_data_append_page(&data, pAudioPage);
    if (result != MA_SUCCESS) {
        ma_paged_audio_buffer_data_free_page(&data, pAudioPage, NULL);
        ma_paged_audio_buffer_data_uninit(&data, NULL);
        return 5;
    }

    config = ma_paged_audio_buffer_config_init(&data);
    result = ma_paged_audio_buffer_init(&config, &buffer);
    if (result != MA_SUCCESS) {
        ma_paged_audio_buffer_data_uninit(&data, NULL);
        return 6;
    }

    result = ma_paged_audio_buffer_read_pcm_frames(&buffer, output, 1, &framesRead);
    if (result != MA_AT_END || framesRead != 1 ||
        output[0] != source[0] || buffer.pCurrent != pAudioPage ||
        buffer.relativeCursor != 1 || buffer.absoluteCursor != 1) {
        ma_paged_audio_buffer_uninit(&buffer);
        ma_paged_audio_buffer_data_uninit(&data, NULL);
        return 7;
    }

    ma_paged_audio_buffer_uninit(&buffer);
    ma_paged_audio_buffer_data_uninit(&data, NULL);
    return 0;
}

int main(void)
{
    int result;

    result = test_seek_preserves_64bit_relative_cursor();
    if (result != 0) {
        printf("PAGED_AUDIO_BUFFER_CURSOR=FAIL test=seek-64bit code=%d\n", result);
        return 1;
    }

    result = test_length_overflow_is_reported_without_partial_output();
    if (result != 0) {
        printf("PAGED_AUDIO_BUFFER_CURSOR=FAIL test=length-overflow code=%d\n", result);
        return 1;
    }

    result = test_failed_seek_preserves_live_cursor();
    if (result != 0) {
        printf("PAGED_AUDIO_BUFFER_CURSOR=FAIL test=failed-seek-state code=%d\n", result);
        return 1;
    }

    result = test_short_read_preserves_count_and_data();
    if (result != 0) {
        printf("PAGED_AUDIO_BUFFER_CURSOR=FAIL test=short-read code=%d\n", result);
        return 1;
    }

    result = test_read_skips_empty_page();
    if (result != 0) {
        printf("PAGED_AUDIO_BUFFER_CURSOR=FAIL test=empty-page code=%d\\n", result);
        return 1;
    }

    puts("PAGED_AUDIO_BUFFER_CURSOR=PASS");
    return 0;
}
