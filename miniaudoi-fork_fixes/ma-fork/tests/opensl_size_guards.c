#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"
#include <stdio.h>

static int test_opensl_buffer_sizes(void)
{
    ma_uint32 periodSizeInBytes;
    ma_uint32 totalFrameCount;
    size_t totalBufferSizeInBytes;
    ma_result result;

    periodSizeInBytes = 0;
    totalFrameCount = 0;
    totalBufferSizeInBytes = 0;
    result = ma_get_opensl_buffer_sizes(ma_format_s16, 2, 256, 4,
        &periodSizeInBytes, &totalFrameCount, &totalBufferSizeInBytes);
    if (result != MA_SUCCESS || periodSizeInBytes != 1024 || totalFrameCount != 1024 || totalBufferSizeInBytes != 4096) return 1;

    /* A single Enqueue byte count must fit in SLuint32. */
    periodSizeInBytes = 0x13572468;
    totalFrameCount = 0x24681357;
    totalBufferSizeInBytes = (size_t)0x11223344;
    result = ma_get_opensl_buffer_sizes(ma_format_s32, 0x40000000U, 1, 1,
        &periodSizeInBytes, &totalFrameCount, &totalBufferSizeInBytes);
    if (result != MA_TOO_BIG || periodSizeInBytes != 0x13572468 || totalFrameCount != 0x24681357 || totalBufferSizeInBytes != (size_t)0x11223344) return 2;

    /* The complete frame count is passed to ma_device__read_frames_from_client(). */
    result = ma_get_opensl_buffer_sizes(ma_format_u8, 1, 0x80000000U, 3,
        &periodSizeInBytes, &totalFrameCount, &totalBufferSizeInBytes);
    if (result != MA_TOO_BIG || periodSizeInBytes != 0x13572468 || totalFrameCount != 0x24681357 || totalBufferSizeInBytes != (size_t)0x11223344) return 3;

    /* 4 GiB aggregate: valid on a 64-bit size_t, rejected on a 32-bit size_t. */
    result = ma_get_opensl_buffer_sizes(ma_format_s16, 1, 0x40000000U, 2,
        &periodSizeInBytes, &totalFrameCount, &totalBufferSizeInBytes);
#if MA_SIZE_MAX_IS_64BIT
    if (result != MA_SUCCESS || periodSizeInBytes != 0x80000000U || totalFrameCount != 0x80000000U || totalBufferSizeInBytes != (size_t)0x100000000ULL) return 4;
#else
    if (result != MA_TOO_BIG || periodSizeInBytes != 0x13572468 || totalFrameCount != 0x24681357 || totalBufferSizeInBytes != (size_t)0x11223344) return 4;
#endif

    if (ma_get_opensl_buffer_sizes(ma_format_s16, 2, 0, 4,
        &periodSizeInBytes, &totalFrameCount, &totalBufferSizeInBytes) != MA_INVALID_ARGS) return 5;
    if (ma_get_opensl_buffer_sizes(ma_format_s16, 2, 256, 0,
        &periodSizeInBytes, &totalFrameCount, &totalBufferSizeInBytes) != MA_INVALID_ARGS) return 6;
    if (ma_get_opensl_buffer_sizes(ma_format_s16, 2, 256, 4,
        NULL, &totalFrameCount, &totalBufferSizeInBytes) != MA_INVALID_ARGS) return 7;

    return 0;
}

static int test_opensl_buffer_offsets(void)
{
    size_t offsetInBytes;
    ma_result result;

    offsetInBytes = 0;
    result = ma_get_opensl_buffer_offset(1024, 4, 0, 4096, &offsetInBytes);
    if (result != MA_SUCCESS || offsetInBytes != 0) return 8;

    offsetInBytes = 0;
    result = ma_get_opensl_buffer_offset(1024, 4, 3, 4096, &offsetInBytes);
    if (result != MA_SUCCESS || offsetInBytes != 3072) return 9;

    offsetInBytes = (size_t)0x12345678;
    result = ma_get_opensl_buffer_offset(1024, 4, 4, 4096, &offsetInBytes);
    if (result != MA_INVALID_ARGS || offsetInBytes != (size_t)0x12345678) return 10;

    offsetInBytes = (size_t)0x12345678;
    result = ma_get_opensl_buffer_offset(1024, 4, 3, 4095, &offsetInBytes);
    if (result != MA_INVALID_DATA || offsetInBytes != (size_t)0x12345678) return 11;

    result = ma_get_opensl_buffer_offset(1024, 4, 0, 4096, NULL);
    if (result != MA_INVALID_ARGS) return 12;

    return 0;
}

int main(void)
{
    int result;

    result = test_opensl_buffer_sizes();
    if (result != 0) return result;

    result = test_opensl_buffer_offsets();
    if (result != 0) return result;

    printf("OPENSL_SIZE_GUARD_RESULT=PASS checks=12\n");
    return 0;
}
