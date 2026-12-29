#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"

#include <string.h>

static int test_large_range_rejected(void)
{
    ma_channel_converter cc;
    float w0[2] = {1.0f, 0.0f};
    float w1[2] = {0.0f, 1.0f};
    float* weights[2] = {w0, w1};
    void* invalid = (void*)(size_t)1;
    const ma_uint64 huge = ~(ma_uint64)0;

    MA_ZERO_OBJECT(&cc);
    cc.format = ma_format_f32;
    cc.channelsIn = 2;
    cc.channelsOut = 2;
    cc.conversionPath = ma_channel_conversion_path_weights;
    cc.weights.f32 = weights;

    if (ma_channel_converter_process_pcm_frames(&cc, invalid, invalid, huge) != MA_TOO_BIG) return 1;
    if (ma_channel_converter_process_pcm_frames(&cc, invalid, NULL, huge) != MA_TOO_BIG) return 2;

    /* Direct spatializer/engine helper: an invalid span must be rejected as a no-op. */
    ma_channel_map_apply_f32((float*)invalid, NULL, 2, (const float*)invalid, NULL, 2,
                             huge, ma_channel_mix_mode_simple, ma_mono_expansion_mode_default);
    return 0;
}

static int test_weights_and_silence(void)
{
    ma_channel_converter cc;
    float w0[2] = {1.0f, 0.0f};
    float w1[2] = {0.0f, 1.0f};
    float* weights[2] = {w0, w1};
    const float input[4] = {0.25f, -0.5f, 0.75f, -1.0f};
    float output[4] = {9, 9, 9, 9};
    ma_result result;
    size_t i;

    MA_ZERO_OBJECT(&cc);
    cc.format = ma_format_f32;
    cc.channelsIn = 2;
    cc.channelsOut = 2;
    cc.conversionPath = ma_channel_conversion_path_weights;
    cc.weights.f32 = weights;

    result = ma_channel_converter_process_pcm_frames(&cc, output, input, 2);
    if (result != MA_SUCCESS) return 3;
    for (i = 0; i < 4; ++i) if (output[i] != input[i]) return 4;

    output[0] = output[1] = output[2] = output[3] = 9.0f;
    result = ma_channel_converter_process_pcm_frames(&cc, output, NULL, 2);
    if (result != MA_SUCCESS) return 5;
    for (i = 0; i < 4; ++i) if (output[i] != 0.0f) return 6;

    return 0;
}

int main(void)
{
    int r = test_large_range_rejected();
    if (r != 0) return r;
    return test_weights_and_silence();
}
