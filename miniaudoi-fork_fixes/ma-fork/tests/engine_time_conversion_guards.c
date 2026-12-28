#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_RESOURCE_MANAGER
#include "miniaudio.h"

#include <stdio.h>
#include <math.h>

static ma_uint32 g_checkCount = 0;

#define CHECK(id, condition) do { \
    g_checkCount += 1; \
    if (!(condition)) { \
        printf("FAIL: check %u at line %d\n", (unsigned int)(id), __LINE__); \
        return (id); \
    } \
} while (0)

static int test_milliseconds_to_frames(void)
{
    ma_uint64 value;
    ma_result result;
    ma_uint64 maxValue = ~(ma_uint64)0;

    value = 0;
    result = ma_engine_time_milliseconds_to_pcm_frames(1000, 48000, &value);
    CHECK(1, result == MA_SUCCESS && value == 48000);

    result = ma_engine_time_milliseconds_to_pcm_frames(1, 44100, &value);
    CHECK(2, result == MA_SUCCESS && value == 44);

    result = ma_engine_time_milliseconds_to_pcm_frames(0, 48000, &value);
    CHECK(3, result == MA_SUCCESS && value == 0);

    value = 0x12345678;
    result = ma_engine_time_milliseconds_to_pcm_frames(maxValue, 48000, &value);
    CHECK(4, result == MA_TOO_BIG && value == 0x12345678);

    result = ma_engine_time_milliseconds_to_pcm_frames(maxValue, 1, &value);
    CHECK(5, result == MA_SUCCESS && value == maxValue / 1000 + ((maxValue % 1000) / 1000));

    value = 0x12345678;
    result = ma_engine_time_milliseconds_to_pcm_frames(1, 0, &value);
    CHECK(6, result == MA_INVALID_ARGS && value == 0x12345678);

    return 0;
}

static int test_frames_to_milliseconds(void)
{
    ma_uint64 value;
    ma_uint64 maxValue = ~(ma_uint64)0;
    ma_result result;

    value = 0;
    result = ma_engine_time_pcm_frames_to_milliseconds(48000, 48000, &value);
    CHECK(7, result == MA_SUCCESS && value == 1000);

    result = ma_engine_time_pcm_frames_to_milliseconds(44100, 44100, &value);
    CHECK(8, result == MA_SUCCESS && value == 1000);

    result = ma_engine_time_pcm_frames_to_milliseconds(maxValue, 48000, &value);
    CHECK(9, result == MA_SUCCESS && value == (maxValue / 48000) * 1000 + ((maxValue % 48000) * 1000) / 48000);

    value = 0x12345678;
    result = ma_engine_time_pcm_frames_to_milliseconds(maxValue, 1, &value);
    CHECK(10, result == MA_TOO_BIG && value == 0x12345678);

    result = ma_engine_time_pcm_frames_to_milliseconds(0, 0, &value);
    CHECK(11, result == MA_INVALID_ARGS && value == 0x12345678);

    return 0;
}

static int test_seconds_to_frames(void)
{
    ma_uint64 value;
    ma_result result;

    value = 0;
    result = ma_engine_time_seconds_to_pcm_frames(1.5f, 48000, &value);
    CHECK(12, result == MA_SUCCESS && value == 72000);

    value = 0x12345678;
    result = ma_engine_time_seconds_to_pcm_frames(-1.0f, 48000, &value);
    CHECK(13, result == MA_INVALID_ARGS && value == 0x12345678);

    result = ma_engine_time_seconds_to_pcm_frames((float)NAN, 48000, &value);
    CHECK(14, result == MA_INVALID_ARGS && value == 0x12345678);

    result = ma_engine_time_seconds_to_pcm_frames((float)INFINITY, 48000, &value);
    CHECK(15, result == MA_TOO_BIG && value == 0x12345678);

    result = ma_engine_time_seconds_to_pcm_frames(1.0f, 0, &value);
    CHECK(16, result == MA_INVALID_ARGS && value == 0x12345678);

    return 0;
}

static int test_gain_smoothing_conversion(void)
{
    ma_uint32 value;
    ma_result result;

    value = 0;
    result = ma_engine_get_gain_smooth_time_in_frames(0, 8, 48000, &value);
    CHECK(17, result == MA_SUCCESS && value == 384);

    result = ma_engine_get_gain_smooth_time_in_frames(12, (ma_uint32)-1, 48000, &value);
    CHECK(18, result == MA_SUCCESS && value == 12);

    value = 0x12345678;
    result = ma_engine_get_gain_smooth_time_in_frames(0, (ma_uint32)-1, 48000, &value);
    CHECK(19, result == MA_TOO_BIG && value == 0x12345678);

    result = ma_engine_get_gain_smooth_time_in_frames(0, 8, 0, &value);
    CHECK(20, result == MA_INVALID_ARGS && value == 0x12345678);

    return 0;
}

static int test_engine_init_and_time_apis(void)
{
    ma_engine_config config;
    ma_engine engine;
    ma_result result;
    ma_uint64 maxValue = ~(ma_uint64)0;

    config = ma_engine_config_init();
    config.channels = 2;
    config.sampleRate = 48000;
    config.noAutoStart = MA_TRUE;
    config.gainSmoothTimeInMilliseconds = 8;

    result = ma_engine_init(&config, &engine);
    CHECK(21, result == MA_SUCCESS && engine.gainSmoothTimeInFrames == 384);

    result = ma_engine_set_time_in_milliseconds(&engine, 250);
    CHECK(22, result == MA_SUCCESS && ma_engine_get_time_in_pcm_frames(&engine) == 12000);

    CHECK(23, ma_engine_get_time_in_milliseconds(&engine) == 250);

    ma_engine_uninit(&engine);

    config.gainSmoothTimeInMilliseconds = (ma_uint32)-1;
    result = ma_engine_init(&config, &engine);
    CHECK(24, result == MA_TOO_BIG);

    result = ma_engine_set_time_in_milliseconds(NULL, 1);
    CHECK(25, result == MA_INVALID_ARGS);

    CHECK(26, ma_engine_get_time_in_pcm_frames(NULL) == 0);
    CHECK(27, ma_engine_get_time_in_milliseconds(NULL) == 0);

    MA_ZERO_OBJECT(&engine);
    engine.sampleRate = 48000;
    result = ma_engine_set_time_in_milliseconds(&engine, maxValue);
    CHECK(28, result == MA_TOO_BIG);

    return 0;
}

static int test_sound_time_apis(void)
{
    ma_engine engine;
    ma_sound sound;
    ma_uint64 maxValue = ~(ma_uint64)0;
    ma_result result;

    MA_ZERO_OBJECT(&engine);
    engine.sampleRate = 48000;
    MA_ZERO_OBJECT(&sound);
    sound.engineNode.pEngine = &engine;
    sound.engineNode.fader.config.sampleRate = 48000;

    sound.engineNode.baseNode.stateTimes[ma_node_state_started] = 123;
    ma_sound_set_start_time_in_milliseconds(&sound, maxValue);
    CHECK(29, sound.engineNode.baseNode.stateTimes[ma_node_state_started] == 123);

    sound.engineNode.baseNode.stateTimes[ma_node_state_stopped] = 456;
    ma_sound_set_stop_time_in_milliseconds(&sound, maxValue);
    CHECK(30, sound.engineNode.baseNode.stateTimes[ma_node_state_stopped] == 456);

    ma_atomic_uint64_set(&sound.engineNode.fadeSettings.fadeLengthInFrames, 77);
    ma_sound_set_fade_in_milliseconds(&sound, 0, 1, maxValue);
    CHECK(31, ma_atomic_uint64_get(&sound.engineNode.fadeSettings.fadeLengthInFrames) == 77);

    ma_atomic_uint64_set(&sound.engineNode.fadeSettings.fadeLengthInFrames, 88);
    ma_atomic_uint64_set(&sound.engineNode.fadeSettings.absoluteGlobalTimeInFrames, 99);
    ma_sound_set_fade_start_in_milliseconds(&sound, 0, 1, 1, maxValue);
    CHECK(32, ma_atomic_uint64_get(&sound.engineNode.fadeSettings.fadeLengthInFrames) == 88);
    CHECK(33, ma_atomic_uint64_get(&sound.engineNode.fadeSettings.absoluteGlobalTimeInFrames) == 99);

    sound.engineNode.baseNode.stateTimes[ma_node_state_stopped] = 789;
    ma_sound_set_stop_time_with_fade_in_milliseconds(&sound, maxValue, 1);
    CHECK(34, sound.engineNode.baseNode.stateTimes[ma_node_state_stopped] == 789);

    result = ma_sound_stop_with_fade_in_milliseconds(&sound, maxValue);
    CHECK(35, result == MA_TOO_BIG);

    result = ma_sound_stop_with_fade_in_pcm_frames(&sound, 10);
    CHECK(36, result == MA_SUCCESS);

    ma_node_set_time((ma_node*)&engine.nodeGraph.endpoint, maxValue - 4);
    result = ma_sound_stop_with_fade_in_pcm_frames(&sound, 8);
    CHECK(37, result == MA_TOO_BIG);

    ma_node_set_time((ma_node*)&sound, maxValue);
    engine.sampleRate = 1;
    CHECK(38, ma_sound_get_time_in_milliseconds(&sound) == maxValue);

    CHECK(39, ma_sound_get_time_in_milliseconds(NULL) == 0);

    return 0;
}

int main(void)
{
    int result;

    result = test_milliseconds_to_frames();
    if (result != 0) return result;
    result = test_frames_to_milliseconds();
    if (result != 0) return result;
    result = test_seconds_to_frames();
    if (result != 0) return result;
    result = test_gain_smoothing_conversion();
    if (result != 0) return result;
    result = test_engine_init_and_time_apis();
    if (result != 0) return result;
    result = test_sound_time_apis();
    if (result != 0) return result;

    printf("ENGINE_TIME_CONVERSION_GUARDS_RESULT=PASS checks=%u\n", (unsigned int)g_checkCount);
    return 0;
}
