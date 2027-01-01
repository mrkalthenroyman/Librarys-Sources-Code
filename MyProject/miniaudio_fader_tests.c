/* Focused regression tests for the patched miniaudio fader cursor arithmetic. */
#define MA_NO_DEVICE_IO
#define MA_NO_ENGINE
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

static int gFailures;
#define CHECK(x) do { if (!(x)) { \
    printf("FAIL: %s (line %d)\n", #x, __LINE__); ++gFailures; \
} } while (0)

static void initFader(ma_fader* fader)
{
    ma_fader_config config = ma_fader_config_init(ma_format_f32, 1, 48000);
    CHECK(ma_fader_init(&config, fader) == MA_SUCCESS);
}

static void testFutureFadeStart(void)
{
    ma_fader fader;
    float input[15];
    float output[15];
    ma_uint32 i;

    initFader(&fader);
    for (i = 0; i < 15; ++i) input[i] = 0.5f;
    ma_fader_set_fade_ex(&fader, 0.0f, 1.0f, 100, 10);
    CHECK(fader.cursorInFrames == -10);
    CHECK(ma_fader_process_pcm_frames(&fader, output, input, 15) == MA_SUCCESS);
    for (i = 0; i < 10; ++i) CHECK(output[i] == input[i]);
    CHECK(output[10] == 0.0f);
    CHECK(fader.cursorInFrames == 5);
}

static void testAlreadyStartedFade(void)
{
    ma_fader fader;
    float input[4] = {1, 1, 1, 1};
    float output[4] = {0, 0, 0, 0};

    initFader(&fader);
    ma_fader_set_fade_ex(&fader, 0.0f, 1.0f, 100, -10);
    CHECK(fader.cursorInFrames == 10);
    CHECK(ma_fader_process_pcm_frames(&fader, output, input, 4) == MA_SUCCESS);
    CHECK(output[0] > 0.09f && output[0] < 0.11f);
    CHECK(output[3] > 0.12f && output[3] < 0.14f);
    CHECK(fader.cursorInFrames == 14);
}

static void testExtremeOffsets(void)
{
    ma_fader fader;
    float input[4] = {0.25f, 0.5f, 0.75f, 1.0f};
    float output[4] = {0, 0, 0, 0};

    initFader(&fader);
    ma_fader_set_fade_ex(&fader, 0.0f, 0.75f, 100, INT64_MIN);
    CHECK(fader.cursorInFrames == INT_MAX);
    CHECK(ma_fader_process_pcm_frames(&fader, output, input, 4) == MA_SUCCESS);
    for (int i = 0; i < 4; ++i) CHECK(output[i] == input[i] * 0.75f);
    CHECK(fader.cursorInFrames == (ma_int64)INT_MAX + 4);

    initFader(&fader);
    ma_fader_set_fade_ex(&fader, 0.0f, 1.0f, 100, INT64_MAX);
    CHECK(fader.cursorInFrames == -(ma_int64)INT_MAX);
    CHECK(ma_fader_process_pcm_frames(&fader, output, input, 4) == MA_SUCCESS);
    for (int i = 0; i < 4; ++i) CHECK(output[i] == input[i]);
    CHECK(fader.cursorInFrames == -(ma_int64)INT_MAX + 4);
}

int main(void)
{
    testFutureFadeStart();
    testAlreadyStartedFade();
    testExtremeOffsets();
    printf("miniaudio fader checks: %s (%d failures)\n", gFailures ? "FAIL" : "PASS", gFailures);
    return gFailures ? 1 : 0;
}
