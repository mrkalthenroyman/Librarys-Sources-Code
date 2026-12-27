#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"
#include <stdio.h>

static int test_oss_fragment_request(void)
{
    int request;
    ma_result result;

    request = -1;
    result = ma_get_oss_fragment_request(2, 1, &request);
    if (result != MA_SUCCESS || request != 0x00020004) return 1;

    request = -1;
    result = ma_get_oss_fragment_request(2, 512, &request);
    if (result != MA_SUCCESS || request != 0x00020009) return 2;

    request = -1;
    result = ma_get_oss_fragment_request(2, 700, &request);
    if (result != MA_SUCCESS || request != 0x00020009) return 3;

    request = -1;
    result = ma_get_oss_fragment_request(2, 800, &request);
    if (result != MA_SUCCESS || request != 0x0002000A) return 4;

    request = -1;
    result = ma_get_oss_fragment_request(0, 256, &request);
    if (result != MA_SUCCESS || request != 0x00000008) return 5;

    request = -1;
    result = ma_get_oss_fragment_request(0x7FFFU, 16, &request);
    if (result != MA_SUCCESS || request != 0x7FFF0004) return 6;

    request = -1;
    result = ma_get_oss_fragment_request(2, (ma_uint64)0x40000000U, &request);
    if (result != MA_SUCCESS || request != 0x0002001E) return 7;

    request = 0x13572468;
    result = ma_get_oss_fragment_request(1, 256, &request);
    if (result != MA_INVALID_ARGS || request != 0x13572468) return 8;

    request = 0x13572468;
    result = ma_get_oss_fragment_request(0x8000U, 256, &request);
    if (result != MA_INVALID_ARGS || request != 0x13572468) return 9;

    request = 0x13572468;
    result = ma_get_oss_fragment_request(2, (ma_uint64)0x40000001U, &request);
    if (result != MA_TOO_BIG || request != 0x13572468) return 10;

    request = 0x13572468;
    result = ma_get_oss_fragment_request(2, 0, &request);
    if (result != MA_INVALID_ARGS || request != 0x13572468) return 11;

    result = ma_get_oss_fragment_request(2, 256, NULL);
    if (result != MA_INVALID_ARGS) return 12;

    return 0;
}

static int test_oss_pcm_frame_ranges(void)
{
    ma_uint64 sizeInBytes;
    ma_uint32 frameCount;
    ma_result result;

    sizeInBytes = 0;
    result = ma_get_pcm_frame_range_size_with_limits(ma_format_s16, 2, 128, 0, ((ma_uint64)MA_SIZE_MAX >> 1), &sizeInBytes);
    if (result != MA_SUCCESS || sizeInBytes != 512) return 13;

    frameCount = 0;
    result = ma_get_pcm_frame_count_from_byte_count(ma_format_s16, 2, 512, &frameCount);
    if (result != MA_SUCCESS || frameCount != 128) return 14;

    frameCount = 0;
    result = ma_get_pcm_frame_count_from_byte_count(ma_format_s16, 2, 510, &frameCount);
    if (result != MA_SUCCESS || frameCount != 127) return 15;

    return 0;
}

int main(void)
{
    int result;

    result = test_oss_fragment_request();
    if (result != 0) return result;

    result = test_oss_pcm_frame_ranges();
    if (result != 0) return result;

    printf("OSS_SIZE_GUARD_RESULT=PASS checks=15\n");
    return 0;
}