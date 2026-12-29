#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"

static int test_public_range_validation(void)
{
    ma_data_converter dc;
    ma_uint64 inputCount = ~(ma_uint64)0;
    ma_uint64 outputCount = ~(ma_uint64)0;
    void* invalid = (void*)(size_t)1;

    MA_ZERO_OBJECT(&dc);
    dc.formatIn = ma_format_f32;
    dc.formatOut = ma_format_f32;
    dc.channelsIn = 2;
    dc.channelsOut = 2;
    dc.executionPath = ma_data_converter_execution_path_passthrough;

    if (ma_data_converter_process_pcm_frames(&dc, invalid, &inputCount, invalid, &outputCount) != MA_TOO_BIG) return 1;
    if (inputCount != ~(ma_uint64)0 || outputCount != ~(ma_uint64)0) return 2;

    inputCount = 2;
    outputCount = ~(ma_uint64)0;
    if (ma_data_converter_process_pcm_frames(&dc, NULL, &inputCount, invalid, &outputCount) != MA_TOO_BIG) return 3;
    if (inputCount != 2 || outputCount != ~(ma_uint64)0) return 4;
    return 0;
}

static int test_passthrough_and_format_only_silence(void)
{
    ma_data_converter dc;
    ma_uint64 inputCount = 2, outputCount = 2;
    const float input[4] = {0.25f, -0.5f, 0.75f, -1.0f};
    float output[4] = {0, 0, 0, 0};
    ma_result result;
    size_t i;

    MA_ZERO_OBJECT(&dc);
    dc.formatIn = ma_format_f32; dc.formatOut = ma_format_f32;
    dc.channelsIn = 2; dc.channelsOut = 2;
    dc.executionPath = ma_data_converter_execution_path_passthrough;
    result = ma_data_converter_process_pcm_frames(&dc, input, &inputCount, output, &outputCount);
    if (result != MA_SUCCESS || inputCount != 2 || outputCount != 2) return 5;
    for (i = 0; i < 4; ++i) if (output[i] != input[i]) return 6;

    inputCount = outputCount = 2;
    output[0] = output[1] = output[2] = output[3] = 9.0f;
    result = ma_data_converter_process_pcm_frames(&dc, NULL, &inputCount, output, &outputCount);
    if (result != MA_SUCCESS || inputCount != 2 || outputCount != 2) return 7;
    for (i = 0; i < 4; ++i) if (output[i] != 0.0f) return 8;

    MA_ZERO_OBJECT(&dc);
    dc.formatIn = ma_format_s16; dc.formatOut = ma_format_f32;
    dc.channelsIn = 2; dc.channelsOut = 2;
    dc.executionPath = ma_data_converter_execution_path_format_only;
    inputCount = outputCount = 2;
    output[0] = output[1] = output[2] = output[3] = 9.0f;
    result = ma_data_converter_process_pcm_frames(&dc, NULL, &inputCount, output, &outputCount);
    if (result != MA_SUCCESS || inputCount != 2 || outputCount != 2) return 9;
    for (i = 0; i < 4; ++i) if (output[i] != 0.0f) return 10;
    return 0;
}

static int test_capacity_and_channel_seek(void)
{
    ma_uint64 capacity = 0;
    ma_data_converter dc;
    ma_uint64 inputCount = 4, outputCount = 4;

    if (ma_data_converter_get_stack_buffer_capacity(ma_format_f32, 2, 4096, &capacity) != MA_SUCCESS) return 11;
    if (capacity != 512) return 12;
    if (ma_data_converter_get_stack_buffer_capacity(ma_format_f32, 0x40000001, 4096, &capacity) != MA_TOO_BIG) return 13;
    if (ma_data_converter_get_stack_buffer_capacity(ma_format_unknown, 2, 4096, &capacity) != MA_INVALID_ARGS) return 14;

    MA_ZERO_OBJECT(&dc);
    dc.formatIn = ma_format_s16; dc.formatOut = ma_format_f32;
    dc.channelsIn = 2; dc.channelsOut = 2;
    dc.executionPath = ma_data_converter_execution_path_channels_only;
    dc.hasPreFormatConversion = MA_TRUE;
    if (ma_data_converter_process_pcm_frames(&dc, NULL, &inputCount, NULL, &outputCount) != MA_SUCCESS) return 15;
    if (inputCount != 4 || outputCount != 4) return 16;
    return 0;
}

static int test_zero_frame_requests_skip_capacity(void)
{
    ma_data_converter dc;
    ma_uint64 inputCount;
    ma_uint64 outputCount;
    void* invalid = (void*)(size_t)1;

    /* With no output capacity, neither an advertised input span nor the output
       pointer is used, so no BPF or pointer arithmetic should be evaluated. */
    MA_ZERO_OBJECT(&dc);
    dc.formatIn = ma_format_f32;
    dc.formatOut = ma_format_f32;
    dc.channelsIn = 2;
    dc.channelsOut = 2;
    dc.executionPath = ma_data_converter_execution_path_passthrough;
    inputCount = ~(ma_uint64)0;
    outputCount = 0;
    if (ma_data_converter_process_pcm_frames(&dc, invalid, &inputCount, invalid, &outputCount) != MA_SUCCESS) return 17;
    if (inputCount != 0 || outputCount != 0) return 18;

    /* With no common frames, the channels-only path must not reject a frame
       larger than the fixed stack buffer because no conversion is performed. */
    MA_ZERO_OBJECT(&dc);
    dc.formatIn = ma_format_f32;
    dc.formatOut = ma_format_f32;
    dc.channelsIn = 2048;
    dc.channelsOut = 2048;
    dc.channelConverter.format = ma_format_f32;
    dc.channelConverter.channelsIn = 2048;
    dc.channelConverter.channelsOut = 2048;
    dc.executionPath = ma_data_converter_execution_path_channels_only;
    dc.hasPreFormatConversion = MA_TRUE;
    dc.hasPostFormatConversion = MA_TRUE;
    inputCount = 0;
    outputCount = 4;
    if (ma_data_converter_process_pcm_frames(&dc, NULL, &inputCount, invalid, &outputCount) != MA_SUCCESS) return 19;
    if (inputCount != 0 || outputCount != 0) return 20;

    return 0;
}

int main(void)
{
    int r = test_public_range_validation();
    if (r != 0) return r;
    r = test_passthrough_and_format_only_silence();
    if (r != 0) return r;
    r = test_capacity_and_channel_seek();
    if (r != 0) return r;
    return test_zero_frame_requests_skip_capacity();
}
