#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"
#include <stdio.h>

static int test_interleaved_layout(void)
{
    size_t dataOffset;
    size_t allocationSize;
    ma_uint32 dataSizePerBuffer;
    ma_uint32 bufferCount;
    ma_result result;
    dataOffset = 0; allocationSize = 0; dataSizePerBuffer = 0; bufferCount = 0;
    result = ma_get_audio_buffer_list_allocation_info(64, ma_format_f32, 2, MA_TRUE, 64, 32,
        &dataOffset, &allocationSize, &dataSizePerBuffer, &bufferCount);
    if (result != MA_SUCCESS || dataOffset != 96 || allocationSize != 608 || dataSizePerBuffer != 512 || bufferCount != 1) return 1;
    return 0;
}
static int test_planar_layout(void)
{
    size_t dataOffset;
    size_t allocationSize;
    ma_uint32 dataSizePerBuffer;
    ma_uint32 bufferCount;
    ma_result result;
    dataOffset = 0; allocationSize = 0; dataSizePerBuffer = 0; bufferCount = 0;
    result = ma_get_audio_buffer_list_allocation_info(64, ma_format_f32, 2, MA_FALSE, 64, 32,
        &dataOffset, &allocationSize, &dataSizePerBuffer, &bufferCount);
    if (result != MA_SUCCESS || dataOffset != 128 || allocationSize != 640 || dataSizePerBuffer != 256 || bufferCount != 2) return 2;
    return 0;
}
static int test_audio_buffer_uint32_limit(void)
{
    size_t dataOffset = (size_t)0x1234;
    size_t allocationSize = (size_t)0x5678;
    ma_uint32 dataSizePerBuffer = 0x11111111U;
    ma_uint32 bufferCount = 0x22222222U;
    ma_result result;
    result = ma_get_audio_buffer_list_allocation_info(0x40000000U, ma_format_f32, 1, MA_TRUE, 64, 32,
        &dataOffset, &allocationSize, &dataSizePerBuffer, &bufferCount);
    if (result != MA_TOO_BIG || dataOffset != (size_t)0x1234 || allocationSize != (size_t)0x5678 ||
        dataSizePerBuffer != 0x11111111U || bufferCount != 0x22222222U) return 3;
    return 0;
}
static int test_audio_buffer_product_overflow(void)
{
    size_t dataOffset = (size_t)0x12;
    size_t allocationSize = (size_t)0x34;
    ma_uint32 dataSizePerBuffer = 0x55U;
    ma_uint32 bufferCount = 0x66U;
    ma_result result;
    result = ma_get_audio_buffer_list_allocation_info((ma_uint32)-1, ma_format_f32, (ma_uint32)-1,
        MA_FALSE, 64, 32, &dataOffset, &allocationSize, &dataSizePerBuffer, &bufferCount);
    if (result != MA_TOO_BIG || dataOffset != (size_t)0x12 || allocationSize != (size_t)0x34 ||
        dataSizePerBuffer != 0x55U || bufferCount != 0x66U) return 4;
    return 0;
}
static int test_audio_buffer_array_overflow(void)
{
    size_t dataOffset = (size_t)0x12;
    size_t allocationSize = (size_t)0x34;
    ma_uint32 dataSizePerBuffer = 0x55U;
    ma_uint32 bufferCount = 0x66U;
    ma_result result;
    result = ma_get_audio_buffer_list_allocation_info(1, ma_format_f32, 2, MA_FALSE, 64,
        (size_t)MA_SIZE_MAX, &dataOffset, &allocationSize, &dataSizePerBuffer, &bufferCount);
    if (result != MA_TOO_BIG || dataOffset != (size_t)0x12 || allocationSize != (size_t)0x34 ||
        dataSizePerBuffer != 0x55U || bufferCount != 0x66U) return 5;
    return 0;
}
static int test_invalid_layout_arguments(void)
{
    size_t dataOffset;
    size_t allocationSize;
    ma_uint32 dataSizePerBuffer;
    ma_uint32 bufferCount;
    if (ma_get_audio_buffer_list_allocation_info(0, ma_format_f32, 2, MA_TRUE, 64, 32,
        &dataOffset, &allocationSize, &dataSizePerBuffer, &bufferCount) != MA_INVALID_ARGS) return 6;
    if (ma_get_audio_buffer_list_allocation_info(64, ma_format_f32, 0, MA_TRUE, 64, 32,
        &dataOffset, &allocationSize, &dataSizePerBuffer, &bufferCount) != MA_INVALID_ARGS) return 7;
    if (ma_get_audio_buffer_list_allocation_info(64, ma_format_unknown, 2, MA_TRUE, 64, 32,
        &dataOffset, &allocationSize, &dataSizePerBuffer, &bufferCount) != MA_INVALID_ARGS) return 8;
    return 0;
}
int main(void)
{
    int result;
    result = test_interleaved_layout(); if (result != 0) return result;
    result = test_planar_layout(); if (result != 0) return result;
    result = test_audio_buffer_uint32_limit(); if (result != 0) return result;
    result = test_audio_buffer_product_overflow(); if (result != 0) return result;
    result = test_audio_buffer_array_overflow(); if (result != 0) return result;
    result = test_invalid_layout_arguments(); if (result != 0) return result;
    printf("BACKEND_LAYOUT_SIZE_GUARD_RESULT=PASS checks=8\n");
    return 0;
}
