#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"

#include <stdio.h>

static int test_array_size_helper(void)
{
    size_t sizeInBytes;
    ma_uint64 maxElementCount;
    ma_result result;

    sizeInBytes = 0;
    result = ma_get_array_size_in_bytes(3, sizeof(ma_uint64), &sizeInBytes);
    if (result != MA_SUCCESS || sizeInBytes != 3 * sizeof(ma_uint64)) return 1;

    sizeInBytes = (size_t)0x12345678;
    result = ma_get_array_size_in_bytes((ma_uint64)-1, sizeof(ma_uint64), &sizeInBytes);
    if (result != MA_TOO_BIG || sizeInBytes != (size_t)0x12345678) return 2;

    maxElementCount = (ma_uint64)MA_SIZE_MAX / (ma_uint64)sizeof(ma_uint64);
    sizeInBytes = 0;
    result = ma_get_array_size_in_bytes(maxElementCount, sizeof(ma_uint64), &sizeInBytes);
    if (result != MA_SUCCESS || (ma_uint64)sizeInBytes != maxElementCount * (ma_uint64)sizeof(ma_uint64)) return 3;

    sizeInBytes = (size_t)0x12345678;
    result = ma_get_array_size_in_bytes(maxElementCount + 1, sizeof(ma_uint64), &sizeInBytes);
    if (result != MA_TOO_BIG || sizeInBytes != (size_t)0x12345678) return 4;

    sizeInBytes = (size_t)0x12345678;
    result = ma_get_array_size_in_bytes(0, sizeof(ma_uint64), &sizeInBytes);
    if (result != MA_SUCCESS || sizeInBytes != 0) return 5;

    if (ma_get_array_size_in_bytes(1, 0, &sizeInBytes) != MA_INVALID_ARGS) return 6;
    if (ma_get_array_size_in_bytes(1, sizeof(ma_uint64), NULL) != MA_INVALID_ARGS) return 7;

    return 0;
}

static int test_pcm_cache_size_helper(void)
{
    ma_uint64 sizeInBytes;
    ma_uint64 maxFrameCount;
    ma_result result;

    sizeInBytes = 0;
    result = ma_get_pcm_frame_range_size(ma_format_s16, 2, 256, &sizeInBytes);
    if (result != MA_SUCCESS || sizeInBytes != 1024) return 8;

    sizeInBytes = (ma_uint64)0x12345678U;
    result = ma_get_pcm_frame_range_size(ma_format_f32, 2, (ma_uint64)-1, &sizeInBytes);
    if (result != MA_TOO_BIG || sizeInBytes != (ma_uint64)0x12345678U) return 9;

    maxFrameCount = (ma_uint64)MA_SIZE_MAX / ma_get_bytes_per_frame(ma_format_f32, 2);
    sizeInBytes = (ma_uint64)0x12345678U;
    result = ma_get_pcm_frame_range_size(ma_format_f32, 2, maxFrameCount + 1, &sizeInBytes);
    if (result != MA_TOO_BIG || sizeInBytes != (ma_uint64)0x12345678U) return 10;

    return 0;
}

int main(void)
{
    int result;

    result = test_array_size_helper();
    if (result != 0) return result;

    result = test_pcm_cache_size_helper();
    if (result != 0) return result;

    puts("DEVICE_CACHE_SIZE_GUARD_RESULT=PASS checks=10");
    return 0;
}
