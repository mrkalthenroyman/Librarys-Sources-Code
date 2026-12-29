#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"

static int test_linear_range_validation(void)
{
    ma_linear_resampler resampler;
    ma_uint64 inputCount = ~(ma_uint64)0;
    ma_uint64 outputCount = ~(ma_uint64)0;
    void* invalid = (void*)(size_t)1;
    ma_result result;

    MA_ZERO_OBJECT(&resampler);
    resampler.config.format = ma_format_f32;
    resampler.config.channels = 2;

    result = ma_linear_resampler_process_pcm_frames(&resampler, invalid, &inputCount, invalid, &outputCount);
    if (result != MA_TOO_BIG) return 1;
    if (inputCount != ~(ma_uint64)0 || outputCount != ~(ma_uint64)0) return 2;

    inputCount = 2;
    outputCount = ~(ma_uint64)0;
    result = ma_linear_resampler_process_pcm_frames(&resampler, NULL, &inputCount, invalid, &outputCount);
    if (result != MA_TOO_BIG) return 3;
    if (inputCount != 2 || outputCount != ~(ma_uint64)0) return 4;

    if (ma_linear_resampler_process_pcm_frames(&resampler, NULL, NULL, invalid, NULL) != MA_INVALID_ARGS) return 5;
    inputCount = 2;
    result = ma_linear_resampler_process_pcm_frames(&resampler, invalid, &inputCount, NULL, NULL);
    if (result != MA_SUCCESS || inputCount != 0) return 6;

    /* Zero output capacity means the invalid input/output pointers are never accessed. */
    inputCount = ~(ma_uint64)0;
    outputCount = 0;
    result = ma_linear_resampler_process_pcm_frames(&resampler, invalid, &inputCount, invalid, &outputCount);
    if (result != MA_SUCCESS || inputCount != 0 || outputCount != 0) return 7;
    return 0;
}

static int test_initialized_null_buffer_semantics(void)
{
    ma_linear_resampler resampler;
    ma_linear_resampler_config config;
    ma_result result;
    ma_uint64 inputCount;
    ma_uint64 outputCount;
    float output[2] = {1.0f, 1.0f};
    float input[8] = {0.0f};

    config = ma_linear_resampler_config_init(ma_format_f32, 2, 96000, 48000);
    config.lpfOrder = 0;
    result = ma_linear_resampler_init(&config, NULL, &resampler);
    if (result != MA_SUCCESS) return 8;

    /* NULL input is an infinite zero source. */
    inputCount = ~(ma_uint64)0;
    outputCount = 1;
    result = ma_linear_resampler_process_pcm_frames(&resampler, NULL, &inputCount, output, &outputCount);
    if (result != MA_SUCCESS || outputCount != 1 || inputCount > 3) {
        ma_linear_resampler_uninit(&resampler, NULL);
        return 9;
    }
    if (output[0] != 0.0f || output[1] != 0.0f) {
        ma_linear_resampler_uninit(&resampler, NULL);
        return 10;
    }

    result = ma_linear_resampler_reset(&resampler);
    if (result != MA_SUCCESS) {
        ma_linear_resampler_uninit(&resampler, NULL);
        return 11;
    }

    /* NULL output is seek: input consumption and resampler state still advance. */
    inputCount = 4;
    outputCount = 1;
    result = ma_linear_resampler_process_pcm_frames(&resampler, input, &inputCount, NULL, &outputCount);
    if (result != MA_SUCCESS || outputCount != 1 || inputCount > 4) {
        ma_linear_resampler_uninit(&resampler, NULL);
        return 12;
    }

    ma_linear_resampler_uninit(&resampler, NULL);
    return 0;
}

int main(void)
{
    int r = test_linear_range_validation();
    if (r != 0) return r;
    return test_initialized_null_buffer_semantics();
}
