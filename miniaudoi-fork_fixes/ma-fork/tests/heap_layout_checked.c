#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"

#include <stdio.h>
#include <stdint.h>

static size_t align8_test(size_t x)
{
    return (x + 7) & ~(size_t)7;
}

static int test_checked_layout_primitives(void)
{
    size_t value;
    size_t expected;

    value = (size_t)-1;
    if (ma_heap_layout_add_size_checked(&value, 1) != MA_FALSE || value != (size_t)-1) return 1;

    value = 0;
    if (ma_heap_layout_add_array_checked(&value, 8, ((size_t)-1 / 8) + 1) != MA_FALSE || value != 0) return 2;

    value = 0;
    if (ma_heap_layout_add_array2_checked(&value, 4, (size_t)-1, 2) != MA_FALSE || value != 0) return 3;

    value = (size_t)-4;
    expected = value;
    if (ma_heap_layout_align_64_checked(&value) != MA_FALSE || value != expected) return 4;

    value = (size_t)-8;
    if (ma_heap_layout_align_64_checked(&value) != MA_TRUE || value != (size_t)-8) return 5;

    value = (size_t)-1 - 7;
    if (ma_heap_layout_add_aligned_array_checked(&value, 1, 8) != MA_FALSE) return 6;

    value = 0;
    if (ma_heap_layout_add_aligned_array_checked(&value, 3, 3) != MA_TRUE || value != 16) return 7;

    value = 0;
    if (ma_heap_layout_add_aligned_size_checked(&value, 9) != MA_TRUE || value != 16) return 8;

    value = (size_t)-8;
    if (ma_heap_layout_add_aligned_size_checked(&value, 8) != MA_FALSE || value != (size_t)-8) return 9;

    return 0;
}

static int test_filter_layouts(void)
{
    ma_result r;
    size_t actual;
    size_t expected;
    ma_biquad_config bq;
    ma_lpf1_config lpf1;
    ma_lpf2_config lpf2;
    ma_lpf_config lpf;
    ma_hpf1_config hpf1;
    ma_hpf2_config hpf2;
    ma_hpf_config hpf;
    ma_bpf2_config bpf2;
    ma_bpf_config bpf;
    size_t lpf1Size;
    size_t lpf2Size;
    size_t hpf1Size;
    size_t hpf2Size;
    size_t bpf2Size;
    ma_uint32 channels = 3;

    bq = ma_biquad_config_init(ma_format_f32, channels, 1, 0, 0, 1, 0, 0);
    r = ma_biquad_get_heap_size(&bq, &actual);
    expected = align8_test(2 * sizeof(ma_biquad_coefficient) * channels);
    if (r != MA_SUCCESS || actual != expected) return 10;

    /* Dynamic DSP channel counts remain independent of MA_MAX_CHANNELS. */
    bq.channels = 255;
    r = ma_biquad_get_heap_size(&bq, &actual);
    expected = align8_test(2 * sizeof(ma_biquad_coefficient) * 255);
    if (r != MA_SUCCESS || actual != expected) return 19;

    lpf1 = ma_lpf1_config_init(ma_format_f32, channels, 48000, 1000);
    r = ma_lpf1_get_heap_size(&lpf1, &lpf1Size);
    expected = align8_test(sizeof(ma_biquad_coefficient) * channels);
    if (r != MA_SUCCESS || lpf1Size != expected) return 11;

    lpf2 = ma_lpf2_config_init(ma_format_f32, channels, 48000, 1000, 0.707107);
    r = ma_lpf2_get_heap_size(&lpf2, &lpf2Size);
    bq = ma_biquad_config_init(ma_format_f32, channels, 1, 0, 0, 1, 0, 0);
    r = ma_biquad_get_heap_size(&bq, &expected);
    if (r != MA_SUCCESS || lpf2Size != expected) return 12;

    lpf = ma_lpf_config_init(ma_format_f32, channels, 48000, 1000, 3);
    r = ma_lpf_get_heap_size(&lpf, &actual);
    expected = align8_test(sizeof(ma_lpf1) + lpf1Size + sizeof(ma_lpf2) + lpf2Size);
    if (r != MA_SUCCESS || actual != expected) return 13;

    hpf1 = ma_hpf1_config_init(ma_format_f32, channels, 48000, 1000);
    r = ma_hpf1_get_heap_size(&hpf1, &hpf1Size);
    if (r != MA_SUCCESS || hpf1Size != lpf1Size) return 14;

    hpf2 = ma_hpf2_config_init(ma_format_f32, channels, 48000, 1000, 0.707107);
    r = ma_hpf2_get_heap_size(&hpf2, &hpf2Size);
    if (r != MA_SUCCESS || hpf2Size != lpf2Size) return 15;

    hpf = ma_hpf_config_init(ma_format_f32, channels, 48000, 1000, 3);
    r = ma_hpf_get_heap_size(&hpf, &actual);
    expected = align8_test(sizeof(ma_hpf1) + hpf1Size + sizeof(ma_hpf2) + hpf2Size);
    if (r != MA_SUCCESS || actual != expected) return 16;

    bpf2 = ma_bpf2_config_init(ma_format_f32, channels, 48000, 1000, 0.707107);
    r = ma_bpf2_get_heap_size(&bpf2, &bpf2Size);
    if (r != MA_SUCCESS || bpf2Size != lpf2Size) return 17;

    bpf = ma_bpf_config_init(ma_format_f32, channels, 48000, 1000, 4);
    r = ma_bpf_get_heap_size(&bpf, &actual);
    expected = align8_test(2 * (sizeof(ma_bpf2) + bpf2Size));
    if (r != MA_SUCCESS || actual != expected) return 18;

    return 0;
}

static int test_other_heap_layouts(void)
{
    ma_result r;
    size_t actual;
    size_t expected;
    size_t childSize;
    ma_gainer_config gainer;
    ma_spatializer_listener_config listener;
    ma_spatializer_config spatializer;
    ma_linear_resampler_config linear;
    ma_channel_converter_config channel;
    ma_data_converter_config data;
    ma_noise_config noise;
    ma_slot_allocator_config slot;
    ma_job_queue_config queue;
    ma_noise pinkNoise;
    ma_uint32 i;

    gainer = ma_gainer_config_init(7, 100);
    r = ma_gainer_get_heap_size(&gainer, &actual);
    expected = align8_test(2 * sizeof(float) * 7);
    if (r != MA_SUCCESS || actual != expected) return 20;

    gainer = ma_gainer_config_init(255, 100);
    r = ma_gainer_get_heap_size(&gainer, &actual);
    expected = align8_test(2 * sizeof(float) * 255);
    if (r != MA_SUCCESS || actual != expected) return 37;

    listener = ma_spatializer_listener_config_init(7);
    r = ma_spatializer_listener_get_heap_size(&listener, &actual);
    expected = align8_test(sizeof(ma_channel) * 7);
    if (r != MA_SUCCESS || actual != expected) return 21;

    spatializer = ma_spatializer_config_init(3, 2);
    r = ma_spatializer_get_heap_size(&spatializer, &actual);
    gainer = ma_gainer_config_init(2, spatializer.gainSmoothTimeInFrames);
    if (ma_gainer_get_heap_size(&gainer, &childSize) != MA_SUCCESS) return 22;
    expected = align8_test(sizeof(float) * 2) + align8_test(childSize);
    if (r != MA_SUCCESS || actual != expected) return 23;

    linear = ma_linear_resampler_config_init(ma_format_f32, 3, 48000, 44100);
    linear.lpfOrder = 2;
    r = ma_linear_resampler_get_heap_size(&linear, &actual);
    {
        ma_lpf_config lpfConfig = ma_lpf_config_init(ma_format_f32, 3, 1, 1, 2);
        size_t lpfBytes;
        if (ma_lpf_get_heap_size(&lpfConfig, &lpfBytes) != MA_SUCCESS) return 24;
        expected = align8_test(2 * sizeof(float) * 3);
        expected = align8_test(expected + lpfBytes);
    }
    if (r != MA_SUCCESS || actual != expected) return 25;

    /* Simple 2->2 maps must calculate a representable heap. */
    channel = ma_channel_converter_config_init(ma_format_f32, 2, NULL, 2, NULL, ma_channel_mix_mode_rectangular);
    r = ma_channel_converter_get_heap_size(&channel, &actual);
    if (r != MA_SUCCESS) return 26;

    data = ma_data_converter_config_init(ma_format_f32, ma_format_f32, 2, 2, 48000, 48000);
    r = ma_data_converter_get_heap_size(&data, &actual);
    if (r != MA_SUCCESS) return 27;

    noise = ma_noise_config_init(ma_format_f32, 3, ma_noise_type_pink, 1, 0.1);
    r = ma_noise_get_heap_size(&noise, &actual);
    expected = sizeof(double*) * 3;
    expected = align8_test(expected); /* New alignment boundary before double arrays. */
    expected += sizeof(double) * 3 * MA_PINK_NOISE_BIN_SIZE;
    expected += sizeof(double) * 3;
    expected += sizeof(ma_uint32) * 3;
    expected = align8_test(expected);
    if (r != MA_SUCCESS || actual != expected) return 28;

    r = ma_noise_init(&noise, NULL, &pinkNoise);
    if (r != MA_SUCCESS) return 29;
    if (((ma_uintptr)pinkNoise.state.pink.bin[0] % 8) != 0) { ma_noise_uninit(&pinkNoise, NULL); return 30; }
    if (((ma_uintptr)pinkNoise.state.pink.bin[1] % 8) != 0) { ma_noise_uninit(&pinkNoise, NULL); return 31; }
    if (((ma_uintptr)pinkNoise.state.pink.accumulation % 8) != 0) { ma_noise_uninit(&pinkNoise, NULL); return 32; }
    for (i = 0; i < noise.channels; ++i) {
        if (((ma_uintptr)pinkNoise.state.pink.bin[i] % 8) != 0) { ma_noise_uninit(&pinkNoise, NULL); return 33; }
    }
    ma_noise_uninit(&pinkNoise, NULL);

    slot = ma_slot_allocator_config_init(33);
    r = ma_slot_allocator_get_heap_size(&slot, &actual);
    expected = align8_test(2 * sizeof(ma_slot_allocator_group)) + align8_test(33 * sizeof(ma_uint32));
    if (r != MA_SUCCESS || actual != expected) return 34;

    queue = ma_job_queue_config_init(MA_JOB_QUEUE_FLAG_NON_BLOCKING, 33);
    r = ma_job_queue_get_heap_size(&queue, &actual);
    if (r != MA_SUCCESS) return 35;
    r = ma_slot_allocator_get_heap_size(&slot, &childSize);
    expected = childSize + align8_test(33 * sizeof(ma_job));
    if (r != MA_SUCCESS || actual != expected) return 36;

    return 0;
}

static ma_result custom_heap_size_max(void* pUserData, const ma_resampler_config* pConfig, size_t* pHeapSizeInBytes)
{
    (void)pUserData;
    (void)pConfig;
    if (pHeapSizeInBytes == NULL) return MA_INVALID_ARGS;
    *pHeapSizeInBytes = (size_t)-1;
    return MA_SUCCESS;
}

static int test_nested_size_overflow(void)
{
    ma_resampling_backend_vtable vtable;
    ma_data_converter_config config;
    size_t heapSize;
    ma_result r;

    MA_ZERO_OBJECT(&vtable);
    vtable.onGetHeapSize = custom_heap_size_max;

    config = ma_data_converter_config_init(ma_format_f32, ma_format_f32, 2, 2, 48000, 44100);
    config.resampling.algorithm = ma_resample_algorithm_custom;
    config.resampling.pBackendVTable = &vtable;

    r = ma_data_converter_get_heap_size(&config, &heapSize);
    if (r != MA_TOO_BIG || heapSize != 0) return 40;

    return 0;
}

int main(void)
{
    int r;

    r = test_checked_layout_primitives(); if (r != 0) return r;
    r = test_filter_layouts(); if (r != 0) return r;
    r = test_other_heap_layouts(); if (r != 0) return r;
    r = test_nested_size_overflow(); if (r != 0) return r;

    puts("CORE_AUDIT_004_HEAP_LAYOUT_TEST=PASS");
    return 0;
}