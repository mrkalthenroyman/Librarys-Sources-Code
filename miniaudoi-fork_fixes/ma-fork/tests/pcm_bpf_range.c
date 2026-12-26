#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int test_bytes_per_frame(void)
{
    ma_uint64 expected;
    ma_uint64 actual;

    expected = (ma_uint64)4 * (ma_uint64)(ma_uint32)-1;
    actual = ma_get_bytes_per_frame(ma_format_f32, (ma_uint32)-1);
    if (actual != expected) {
        fprintf(stderr, "f32 UINT32_MAX channels: got %llu expected %llu\n", (unsigned long long)actual, (unsigned long long)expected);
        return 1;
    }
    if (ma_get_bytes_per_frame(ma_format_u8, 255) != 255) return 2;
    if (ma_get_bytes_per_frame(ma_format_s16, 255) != 510) return 3;
    if (ma_get_bytes_per_frame(ma_format_s24, 255) != 765) return 4;
    if (ma_get_bytes_per_frame(ma_format_s32, 255) != 1020) return 5;
    if (ma_get_bytes_per_frame(ma_format_u8, (ma_uint32)-1) != (ma_uint64)(ma_uint32)-1) return 8;
    if (ma_get_bytes_per_frame(ma_format_s16, (ma_uint32)-1) != ((ma_uint64)(ma_uint32)-1 * 2)) return 9;
    if (ma_get_bytes_per_frame(ma_format_s24, (ma_uint32)-1) != ((ma_uint64)(ma_uint32)-1 * 3)) return 10;
    if (ma_get_bytes_per_frame(ma_format_unknown, 2) != 0) return 6;
    if (ma_get_bytes_per_frame(ma_format_f32, 0) != 0) return 7;
    return 0;
}

static int test_checked_pcm_frame_range_helper(void)
{
    ma_uint64 sizeInBytes;
    ma_result result;

    sizeInBytes = 0;
    result = ma_get_pcm_frame_range_size(ma_format_f32, 2, 4, &sizeInBytes);
    if (result != MA_SUCCESS || sizeInBytes != 32) return 70;

    sizeInBytes = (ma_uint64)0x12345678U;
    result = ma_get_pcm_frame_range_size(ma_format_f32, 2, (ma_uint64)-1, &sizeInBytes);
    if (result != MA_TOO_BIG || sizeInBytes != (ma_uint64)0x12345678U) return 71;

    if (sizeof(size_t) < sizeof(ma_uint64)) {
        sizeInBytes = (ma_uint64)0x12345678U;
        result = ma_get_pcm_frame_range_size(ma_format_f32, 2,
            ((ma_uint64)MA_SIZE_MAX / 8) + 1, &sizeInBytes);
        if (result != MA_TOO_BIG || sizeInBytes != (ma_uint64)0x12345678U) return 72;
    }

    return 0;
}

static int test_pcm_rb_wide_bpf_getters(void)
{
    ma_pcm_rb rb;
    ma_uint32 frameCount;
    void* pBuffer = NULL;
    float* pSamples;
    ma_result result;
    ma_uint32 i;

    result = ma_pcm_rb_init(ma_format_f32, 255, 4, NULL, NULL, &rb);
    if (result != MA_SUCCESS) return 80;
    if (ma_pcm_rb_get_bpf(&rb) != (ma_uint64)1020) {
        ma_pcm_rb_uninit(&rb);
        return 81;
    }
    if (ma_pcm_rb_get_subbuffer_size(&rb) != 4 ||
        ma_pcm_rb_available_read(&rb) != 0 ||
        ma_pcm_rb_available_write(&rb) != 4 ||
        ma_pcm_rb_pointer_distance(&rb) != 0) {
        ma_pcm_rb_uninit(&rb);
        return 82;
    }

    frameCount = 1;
    result = ma_pcm_rb_acquire_write(&rb, &frameCount, &pBuffer);
    if (result != MA_SUCCESS || frameCount != 1 || pBuffer == NULL) {
        ma_pcm_rb_uninit(&rb);
        return 83;
    }
    pSamples = (float*)pBuffer;
    for (i = 0; i < 255; ++i) pSamples[i] = (float)i;
    result = ma_pcm_rb_commit_write(&rb, 1);
    if (result != MA_SUCCESS ||
        ma_pcm_rb_available_read(&rb) != 1 ||
        ma_pcm_rb_available_write(&rb) != 3 ||
        ma_pcm_rb_pointer_distance(&rb) != 1) {
        ma_pcm_rb_uninit(&rb);
        return 84;
    }

    ma_pcm_rb_uninit(&rb);
    return 0;
}

static int test_pcm_rb_overflow(void)
{
    ma_pcm_rb rb;
    ma_result result;
    ma_uint32 frameCount;
    void* pBuffer;

    result = ma_pcm_rb_init(ma_format_f32, 2, 8, NULL, NULL, &rb);
    if (result != MA_SUCCESS) return 10;

    /* 0x20000008 frames * 8 bytes/frame = 0x100000040, not 0x40. */
    frameCount = 0x20000008U;
    pBuffer = NULL;
    result = ma_pcm_rb_acquire_write(&rb, &frameCount, &pBuffer);
    if (result != MA_SUCCESS || frameCount != 8 || pBuffer == NULL) {
        ma_pcm_rb_uninit(&rb);
        return 11;
    }

    result = ma_pcm_rb_commit_write(&rb, 0x20000008U);
    if (result != MA_INVALID_ARGS) {
        ma_pcm_rb_uninit(&rb);
        return 12;
    }

    result = ma_pcm_rb_commit_write(&rb, 8);
    if (result != MA_SUCCESS || ma_pcm_rb_available_read(&rb) != 8) {
        ma_pcm_rb_uninit(&rb);
        return 13;
    }

    result = ma_pcm_rb_seek_read(&rb, 0x20000008U);
    if (result != MA_INVALID_ARGS) {
        ma_pcm_rb_uninit(&rb);
        return 14;
    }

    frameCount = 0x20000008U;
    pBuffer = NULL;
    result = ma_pcm_rb_acquire_read(&rb, &frameCount, &pBuffer);
    if (result != MA_SUCCESS || frameCount != 8 || pBuffer == NULL) {
        ma_pcm_rb_uninit(&rb);
        return 15;
    }
    result = ma_pcm_rb_commit_read(&rb, frameCount);
    if (result != MA_SUCCESS || ma_pcm_rb_available_read(&rb) != 0) {
        ma_pcm_rb_uninit(&rb);
        return 16;
    }

    ma_pcm_rb_uninit(&rb);
    return 0;
}

static int test_delay_255_channels(void)
{
    ma_delay_config config = ma_delay_config_init(255, 48000, 4, 0.5f);
    ma_delay delay;
    float in[255 * 5];
    float out[255 * 5];
    ma_uint32 i;
    ma_result result;

    for (i = 0; i < 255 * 5; ++i) in[i] = (float)i / (255.0f * 5.0f);
    result = ma_delay_init(&config, NULL, &delay);
    if (result != MA_SUCCESS) return 20;

    result = ma_delay_process_pcm_frames(&delay, out, in, 5);
    ma_delay_uninit(&delay, NULL);
    if (result != MA_SUCCESS) return 21;

    /* Processing must reject an unaddressable external input/output range before dereferencing it. */
    MA_ZERO_OBJECT(&delay);
    delay.config.channels = (ma_uint32)-1;
    delay.bufferSizeInFrames = 1;
    delay.pBuffer = (float*)1;
    result = ma_delay_process_pcm_frames(&delay, out, in, (ma_uint32)-1);
    if (result != MA_TOO_BIG) return 23;

    /* Extreme configuration must fail its byte-size check before attempting a huge allocation. */
    config = ma_delay_config_init((ma_uint32)-1, 48000, (ma_uint32)-1, 0.5f);
    result = ma_delay_init(&config, NULL, &delay);
    if (result != MA_OUT_OF_MEMORY) return 22;
    return 0;
}


static int test_generic_frame_byte_overflow(void)
{
    ma_uint8 src[16];
    ma_uint8 dst[16];
    ma_uint8 before[16];
    void* pOffset;
    ma_uint64 i;

    for (i = 0; i < sizeof(src); ++i) {
        src[i] = (ma_uint8)(i + 1);
        dst[i] = (ma_uint8)(0xA0 + i);
    }
    MA_COPY_MEMORY(before, dst, sizeof(dst));

    /* 2^64-1 frames * 8 bytes/frame cannot fit in ma_uint64. */
    ma_copy_pcm_frames(dst, src, (ma_uint64)-1, ma_format_f32, 2);
    if (memcmp(dst, before, sizeof(dst)) != 0) return 30;

    ma_silence_pcm_frames(dst, (ma_uint64)-1, ma_format_f32, 2);
    if (memcmp(dst, before, sizeof(dst)) != 0) return 31;

    /* The u8 path multiplies frame count by channel count separately. */
    ma_silence_pcm_frames(dst, (ma_uint64)-1, ma_format_u8, 2);
    if (memcmp(dst, before, sizeof(dst)) != 0) return 32;

    pOffset = ma_offset_pcm_frames_ptr(src, (ma_uint64)-1, ma_format_f32, 2);
    if (pOffset != NULL) return 33;

    return 0;
}


static int test_waveform_and_noise_output_ranges(void)
{
    ma_waveform waveform;
    ma_waveform_config waveformConfig;
    ma_noise noise;
    ma_noise_config noiseConfig;
    ma_pulsewave pulsewave;
    ma_pulsewave_config pulsewaveConfig;
    ma_uint8 output[8];
    ma_uint64 framesRead;
    ma_result result;
    ma_uint32 i;

    waveformConfig = ma_waveform_config_init(ma_format_u8, 2, 48000, ma_waveform_type_sine, 0.5, 440.0);
    result = ma_waveform_init(&waveformConfig, &waveform);
    if (result != MA_SUCCESS) return 40;
    for (i = 0; i < sizeof(output); ++i) output[i] = 0xA5;
    framesRead = 99;
    result = ma_waveform_read_pcm_frames(&waveform, output, 4, &framesRead);
    if (result != MA_SUCCESS || framesRead != 4) {
        ma_waveform_uninit(&waveform);
        return 41;
    }
    for (i = 0; i < sizeof(output); ++i) output[i] = 0xA5;
    framesRead = 99;
    result = ma_waveform_read_pcm_frames(&waveform, output, (ma_uint64)-1, &framesRead);
    if (result != MA_TOO_BIG || framesRead != 0) {
        ma_waveform_uninit(&waveform);
        return 42;
    }
    ma_waveform_uninit(&waveform);

    pulsewaveConfig = ma_pulsewave_config_init(ma_format_u8, 2, 48000, 0.5, 0.5, 440.0);
    result = ma_pulsewave_init(&pulsewaveConfig, &pulsewave);
    if (result != MA_SUCCESS) return 43;
    framesRead = 99;
    result = ma_pulsewave_read_pcm_frames(&pulsewave, output, (ma_uint64)-1, &framesRead);
    if (result != MA_TOO_BIG || framesRead != 0) {
        ma_pulsewave_uninit(&pulsewave);
        return 44;
    }
    ma_pulsewave_uninit(&pulsewave);

    noiseConfig = ma_noise_config_init(ma_format_u8, 2, ma_noise_type_white, 1, 0.5);
    result = ma_noise_init(&noiseConfig, NULL, &noise);
    if (result != MA_SUCCESS) return 45;
    framesRead = 99;
    result = ma_noise_read_pcm_frames(&noise, output, 4, &framesRead);
    if (result != MA_SUCCESS || framesRead != 4) {
        ma_noise_uninit(&noise, NULL);
        return 46;
    }
    framesRead = 99;
    result = ma_noise_read_pcm_frames(&noise, output, (ma_uint64)-1, &framesRead);
    if (result != MA_TOO_BIG || framesRead != 0) {
        ma_noise_uninit(&noise, NULL);
        return 47;
    }
    ma_noise_uninit(&noise, NULL);
    return 0;
}


static int test_converter_output_ranges(void)
{
    ma_channel_converter channelConverter;
    ma_channel_converter_config channelConfig;
    ma_data_converter dataConverter;
    ma_data_converter_config dataConfig;
    ma_float input[4] = {0, 0, 0, 0};
    ma_float output[4] = {0, 0, 0, 0};
    ma_uint64 frameCountIn;
    ma_uint64 frameCountOut;
    ma_result result;

    channelConfig = ma_channel_converter_config_init(ma_format_f32, 2, NULL, 2, NULL, ma_channel_mix_mode_rectangular);
    result = ma_channel_converter_init(&channelConfig, NULL, &channelConverter);
    if (result != MA_SUCCESS) return 50;
    result = ma_channel_converter_process_pcm_frames(&channelConverter, output, input, (ma_uint64)-1);
    if (result != MA_TOO_BIG) {
        ma_channel_converter_uninit(&channelConverter, NULL);
        return 51;
    }
    result = ma_channel_converter_process_pcm_frames(&channelConverter, output, input, 2);
    ma_channel_converter_uninit(&channelConverter, NULL);
    if (result != MA_SUCCESS) return 52;

    dataConfig = ma_data_converter_config_init(ma_format_f32, ma_format_f32, 2, 2, 48000, 48000);
    result = ma_data_converter_init(&dataConfig, NULL, &dataConverter);
    if (result != MA_SUCCESS) return 53;
    frameCountIn = (ma_uint64)-1;
    frameCountOut = (ma_uint64)-1;
    result = ma_data_converter_process_pcm_frames(&dataConverter, input, &frameCountIn, output, &frameCountOut);
    if (result != MA_TOO_BIG || frameCountIn != (ma_uint64)-1 || frameCountOut != (ma_uint64)-1) {
        ma_data_converter_uninit(&dataConverter, NULL);
        return 54;
    }
    frameCountIn = 2;
    frameCountOut = 2;
    result = ma_data_converter_process_pcm_frames(&dataConverter, input, &frameCountIn, output, &frameCountOut);
    ma_data_converter_uninit(&dataConverter, NULL);
    if (result != MA_SUCCESS || frameCountIn != 2 || frameCountOut != 2) return 55;

    return 0;
}


static int test_panner_and_fader_output_ranges(void)
{
    ma_panner panner;
    ma_panner_config pannerConfig;
    ma_fader fader;
    ma_fader_config faderConfig;
    float input[2] = {0.25f, -0.25f};
    float output[2] = {0, 0};
    ma_result result;

    pannerConfig = ma_panner_config_init(ma_format_f32, 2);
    result = ma_panner_init(&pannerConfig, &panner);
    if (result != MA_SUCCESS) return 60;
    result = ma_panner_process_pcm_frames(&panner, output, input, (ma_uint64)-1);
    if (result != MA_TOO_BIG) return 61;
    result = ma_panner_process_pcm_frames(&panner, output, input, 1);
    if (result != MA_SUCCESS) return 62;

    faderConfig = ma_fader_config_init(ma_format_f32, 2, 48000);
    result = ma_fader_init(&faderConfig, &fader);
    if (result != MA_SUCCESS) return 63;
    result = ma_fader_process_pcm_frames(&fader, output, input, (ma_uint64)-1);
    if (result != MA_TOO_BIG) return 64;
    result = ma_fader_process_pcm_frames(&fader, output, input, 1);
    if (result != MA_SUCCESS) return 65;

    return 0;
}

int main(void)
{
    int result;
    result = test_bytes_per_frame(); if (result != 0) return result;
    result = test_checked_pcm_frame_range_helper(); if (result != 0) return result;
    result = test_pcm_rb_wide_bpf_getters(); if (result != 0) return result;
    result = test_pcm_rb_overflow(); if (result != 0) return result;
    result = test_delay_255_channels(); if (result != 0) return result;
    result = test_generic_frame_byte_overflow(); if (result != 0) return result;
    result = test_waveform_and_noise_output_ranges(); if (result != 0) return result;
    result = test_converter_output_ranges(); if (result != 0) return result;
    result = test_panner_and_fader_output_ranges(); if (result != 0) return result;
    puts("BPF_REPAIR_TEST=PASS");
    return 0;
}
