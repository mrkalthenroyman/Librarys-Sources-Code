#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_RESOURCE_MANAGER
#include "miniaudio.h"

#include <stdio.h>
#include <limits.h>
#include <stdint.h>

static ma_uint32 g_checkCount = 0;

#define CHECK(id, condition) do { \
    g_checkCount += 1; \
    if (!(condition)) { \
        printf("FAIL: check %u at line %d\n", (unsigned int)(id), __LINE__); \
        return (id); \
    } \
} while (0)

static int test_engine_node_fade_offset_conversion(void)
{
    ma_uint64 maxValue = ~(ma_uint64)0;

    CHECK(1, ma_engine_node_get_fade_start_offset_in_frames(500, 400) == 100);
    CHECK(2, ma_engine_node_get_fade_start_offset_in_frames(400, 500) == -100);
    CHECK(3, ma_engine_node_get_fade_start_offset_in_frames(maxValue, 500) == 0);
    CHECK(4, ma_engine_node_get_fade_start_offset_in_frames(maxValue - 1, 0) == INT_MAX);
    CHECK(5, ma_engine_node_get_fade_start_offset_in_frames(0, maxValue) == -(ma_int64)INT_MAX);
    CHECK(6, ma_engine_node_get_fade_start_offset_in_frames(777, 777) == 0);

    return 0;
}

static int test_fader_set_fade_offset_bounds(void)
{
    ma_fader_config config;
    ma_fader fader;
    ma_result result;
    ma_uint64 maxValue = ~(ma_uint64)0;

    config = ma_fader_config_init(ma_format_f32, 1, 48000);
    result = ma_fader_init(&config, &fader);
    CHECK(7, result == MA_SUCCESS);

    ma_fader_set_fade_ex(&fader, 0, 1, maxValue, (ma_int64)INT64_MIN);
    CHECK(8, fader.cursorInFrames == INT_MAX);
    CHECK(9, fader.lengthInFrames == (ma_uint64)UINT_MAX);

    ma_fader_set_fade_ex(&fader, 0, 1, 100, (ma_int64)INT64_MAX);
    CHECK(10, fader.cursorInFrames == -(ma_int64)INT_MAX);

    ma_fader_set_fade_ex(&fader, 0, 1, 100, (ma_int64)INT_MIN);
    CHECK(11, fader.cursorInFrames == (ma_int64)INT_MAX);

    ma_fader_set_fade_ex(&fader, 0, 1, 100, (ma_int64)INT_MAX);
    CHECK(12, fader.cursorInFrames == -(ma_int64)INT_MAX);

    return 0;
}

static int test_fader_process_cursor_upper_bound(void)
{
    ma_fader_config config;
    ma_fader fader;
    float framesIn[5] = {1, 1, 1, 1, 1};
    float framesOut[5];
    ma_result result;

    config = ma_fader_config_init(ma_format_f32, 1, 48000);
    result = ma_fader_init(&config, &fader);
    CHECK(13, result == MA_SUCCESS);

    fader.volumeBeg = 0;
    fader.volumeEnd = 1;
    fader.lengthInFrames = (ma_uint64)UINT_MAX;
    fader.cursorInFrames = (ma_int64)UINT_MAX - 2;
    framesOut[0] = -10;
    framesOut[1] = -10;
    framesOut[2] = -10;
    framesOut[3] = -10;
    framesOut[4] = -10;

    result = ma_fader_process_pcm_frames(&fader, framesOut, framesIn, 5);
    CHECK(14, result == MA_SUCCESS && fader.cursorInFrames == (ma_int64)UINT_MAX);
    CHECK(15, framesOut[0] != -10 && framesOut[1] != -10);
    CHECK(16, framesOut[2] == -10 && framesOut[3] == -10 && framesOut[4] == -10);

    framesOut[0] = -15;
    framesOut[1] = -15;
    framesOut[2] = -15;
    framesOut[3] = -15;
    framesOut[4] = -15;
    result = ma_fader_process_pcm_frames(&fader, framesOut, framesIn, 5);
    CHECK(17, result == MA_SUCCESS && fader.cursorInFrames == (ma_int64)UINT_MAX);
    CHECK(18, framesOut[0] == -15 && framesOut[1] == -15 && framesOut[2] == -15 && framesOut[3] == -15 && framesOut[4] == -15);

    fader.cursorInFrames = (ma_int64)UINT_MAX + 1;
    framesOut[0] = -20;
    framesOut[1] = -20;
    framesOut[2] = -20;
    framesOut[3] = -20;
    framesOut[4] = -20;

    result = ma_fader_process_pcm_frames(&fader, framesOut, framesIn, 5);
    CHECK(19, result == MA_SUCCESS && fader.cursorInFrames == (ma_int64)UINT_MAX + 1);
    CHECK(20, framesOut[0] == -20 && framesOut[1] == -20 && framesOut[2] == -20 && framesOut[3] == -20 && framesOut[4] == -20);

    return 0;
}

static int test_fader_process_int64_min_preroll(void)
{
    ma_fader_config config;
    ma_fader fader;
    float framesIn[3] = {1, 2, 3};
    float framesOut[3] = {-1, -1, -1};
    ma_result result;

    config = ma_fader_config_init(ma_format_f32, 1, 48000);
    result = ma_fader_init(&config, &fader);
    CHECK(21, result == MA_SUCCESS);

    fader.cursorInFrames = (ma_int64)INT64_MIN;
    result = ma_fader_process_pcm_frames(&fader, framesOut, framesIn, 3);
    CHECK(22, result == MA_SUCCESS && fader.cursorInFrames == (ma_int64)INT64_MIN + 3);
    CHECK(23, framesOut[0] == 1 && framesOut[1] == 2 && framesOut[2] == 3);

    fader.cursorInFrames = -3;
    framesOut[0] = -1;
    framesOut[1] = -1;
    framesOut[2] = -1;
    result = ma_fader_process_pcm_frames(&fader, framesOut, framesIn, 3);
    CHECK(24, result == MA_SUCCESS && fader.cursorInFrames == 0);
    CHECK(25, framesOut[0] == 1 && framesOut[1] == 2 && framesOut[2] == 3);

    return 0;
}

static int test_fader_process_frame_range_size_guard(void)
{
    ma_fader_config config;
    ma_fader fader;
    float framesIn[2] = {1, 1};
    float framesOut[2] = {-10, -10};
    ma_uint64 frameCount;
    ma_uint64 bytesPerFrame;
    ma_result result;

    config = ma_fader_config_init(ma_format_f32, 2, 48000);
    result = ma_fader_init(&config, &fader);
    CHECK(26, result == MA_SUCCESS);

    fader.cursorInFrames = 123;
    bytesPerFrame = ma_get_bytes_per_frame(ma_format_f32, 2);
    frameCount = (ma_uint64)MA_SIZE_MAX / bytesPerFrame + 1;

    result = ma_fader_process_pcm_frames(&fader, framesOut, framesIn, frameCount);
    CHECK(27, result == MA_TOO_BIG && fader.cursorInFrames == 123 && framesOut[0] == -10 && framesOut[1] == -10);

    return 0;
}

int main(void)
{
    int result;

    result = test_engine_node_fade_offset_conversion();
    if (result != 0) return result;
    result = test_fader_set_fade_offset_bounds();
    if (result != 0) return result;
    result = test_fader_process_cursor_upper_bound();
    if (result != 0) return result;
    result = test_fader_process_int64_min_preroll();
    if (result != 0) return result;
    result = test_fader_process_frame_range_size_guard();
    if (result != 0) return result;

    printf("FADER_CURSOR_OVERFLOW_RESULT=PASS checks=%u\n", (unsigned int)g_checkCount);
    return 0;
}
