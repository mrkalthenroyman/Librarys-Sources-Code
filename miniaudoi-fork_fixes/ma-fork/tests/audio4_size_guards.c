#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"
#include <stdio.h>

static int test_limited_pcm_range_size(void)
{
    ma_uint64 sizeInBytes;
    ma_result result;

    sizeInBytes = 0;
    result = ma_get_pcm_frame_range_size_with_limits(ma_format_f32, 2, 64, 16, 0xFFFFFFFFU, &sizeInBytes);
    if (result != MA_SUCCESS || sizeInBytes != 512) return 1;

    sizeInBytes = 0;
    result = ma_get_pcm_frame_range_size_with_limits(ma_format_u8, 1, 1, 16, 0xFFFFFFFFU, &sizeInBytes);
    if (result != MA_SUCCESS || sizeInBytes != 16) return 2;

    sizeInBytes = (ma_uint64)0x12345678U;
    result = ma_get_pcm_frame_range_size_with_limits(ma_format_f32, 1, (ma_uint64)0x40000000U, 0, 0xFFFFFFFFU, &sizeInBytes);
    if (result != MA_TOO_BIG || sizeInBytes != (ma_uint64)0x12345678U) return 3;

    sizeInBytes = (ma_uint64)0x12345678U;
    result = ma_get_pcm_frame_range_size_with_limits(ma_format_u8, 1, 1, 16, 8, &sizeInBytes);
    if (result != MA_INVALID_ARGS || sizeInBytes != (ma_uint64)0x12345678U) return 4;

    return 0;
}

static int test_byte_count_to_frame_count(void)
{
    ma_uint32 frameCount;
    ma_result result;

    frameCount = 0;
    result = ma_get_pcm_frame_count_from_byte_count(ma_format_s16, 2, 512, &frameCount);
    if (result != MA_SUCCESS || frameCount != 128) return 5;

    frameCount = 0;
    result = ma_get_pcm_frame_count_from_byte_count(ma_format_s16, 2, 510, &frameCount);
    if (result != MA_SUCCESS || frameCount != 127) return 6;

    frameCount = 0x13572468U;
    result = ma_get_pcm_frame_count_from_byte_count(ma_format_u8, 1, (ma_uint64)0x100000000ULL, &frameCount);
    if (result != MA_TOO_BIG || frameCount != 0x13572468U) return 7;

    frameCount = 0x13572468U;
    result = ma_get_pcm_frame_count_from_byte_count(ma_format_s16, 0, 512, &frameCount);
    if (result != MA_INVALID_ARGS || frameCount != 0x13572468U) return 8;

    frameCount = 0x13572468U;
    result = ma_get_pcm_frame_count_from_byte_count(ma_format_unknown, 2, 512, &frameCount);
    if (result != MA_INVALID_ARGS || frameCount != 0x13572468U) return 9;

    result = ma_get_pcm_frame_count_from_byte_count(ma_format_s16, 2, 512, NULL);
    if (result != MA_INVALID_ARGS) return 10;

    return 0;
}

int main(void)
{
    int result;

    result = test_limited_pcm_range_size();
    if (result != 0) return result;
    result = test_byte_count_to_frame_count();
    if (result != 0) return result;

    printf("AUDIO4_SIZE_GUARD_RESULT=PASS checks=10\n");
    return 0;
}