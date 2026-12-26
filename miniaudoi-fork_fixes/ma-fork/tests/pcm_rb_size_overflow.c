/*
Focused regression for PCM ring-buffer frame-to-byte arithmetic.
Builds the complete implementation and tests all six public PCM RB
operations plus the generic RB commit boundary checks.
*/
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <stdio.h>

#define CHECK(condition, message) do { \
    checks += 1; \
    if (!(condition)) { \
        printf("FAIL: %s (check=%u)\n", message, checks); \
        return (int)checks; \
    } \
} while (0)

int main(void)
{
    ma_pcm_rb rb;
    ma_result result;
    ma_result expectedTooLarge;
    ma_uint32 frameCount;
    ma_uint32 hugeFrameCount;
    ma_uint32 i;
    void* pFrames;
    size_t byteCount;
    size_t hugeByteCount;
    float* pSamples;
    ma_uint32 checks = 0;

    hugeFrameCount = (ma_uint32)0x20000008U;
    expectedTooLarge = (sizeof(size_t) < sizeof(ma_uint64)) ? MA_TOO_BIG : MA_INVALID_ARGS;

    result = ma_pcm_rb_init(ma_format_f32, 2, 8, NULL, NULL, &rb);
    CHECK(result == MA_SUCCESS, "PCM RB initialization");

    /* The shared helper must calculate the full mathematical byte count. */
    byteCount = (size_t)17;
    result = ma_pcm_rb_get_size_in_bytes(&rb, 8, &byteCount);
    CHECK(result == MA_SUCCESS && byteCount == 64, "normal helper result");

    hugeByteCount = (size_t)17;
    result = ma_pcm_rb_get_size_in_bytes(&rb, hugeFrameCount, &hugeByteCount);
    if (sizeof(size_t) >= sizeof(ma_uint64)) {
        CHECK(result == MA_SUCCESS && (ma_uint64)hugeByteCount == 0x100000040ULL,
              "64-bit helper preserves 4 GiB plus 64 bytes");
    } else {
        CHECK(result == MA_TOO_BIG && hugeByteCount == (size_t)17,
              "narrow size_t rejects unrepresentable byte count without writing output");
    }

    /* Normal acquire requests remain clamped to the available ring capacity. */
    frameCount = 16;
    pFrames = NULL;
    result = ma_pcm_rb_acquire_write(&rb, &frameCount, &pFrames);
    CHECK(result == MA_SUCCESS && frameCount == 8 && pFrames != NULL,
          "acquire_write clamps representable oversized request");
    pSamples = (float*)pFrames;
    for (i = 0; i < 16; ++i) {
        pSamples[i] = (float)(i + 1);
    }
    result = ma_pcm_rb_commit_write(&rb, 8);
    CHECK(result == MA_SUCCESS, "normal commit_write");

    frameCount = 16;
    pFrames = NULL;
    result = ma_pcm_rb_acquire_read(&rb, &frameCount, &pFrames);
    CHECK(result == MA_SUCCESS && frameCount == 8 && pFrames != NULL,
          "acquire_read clamps representable oversized request");
    pSamples = (float*)pFrames;
    for (i = 0; i < 16; ++i) {
        CHECK(pSamples[i] == (float)(i + 1), "normal PCM data remains intact");
    }
    result = ma_pcm_rb_commit_read(&rb, 8);
    CHECK(result == MA_SUCCESS && ma_pcm_rb_pointer_distance(&rb) == 0,
          "normal commit_read restores empty ring");

    /* All six wrappers must reject byte counts that cannot be represented. */
    result = ma_pcm_rb_commit_write(&rb, hugeFrameCount);
    CHECK(result == expectedTooLarge && ma_pcm_rb_pointer_distance(&rb) == 0,
          "oversized commit_write rejected without moving pointer");

    result = ma_pcm_rb_commit_read(&rb, hugeFrameCount);
    CHECK(result == expectedTooLarge && ma_pcm_rb_pointer_distance(&rb) == 0,
          "oversized commit_read rejected without moving pointer");

    result = ma_pcm_rb_seek_write(&rb, hugeFrameCount);
    CHECK(result == expectedTooLarge && ma_pcm_rb_pointer_distance(&rb) == 0,
          "oversized seek_write rejected without moving pointer");

    result = ma_pcm_rb_seek_read(&rb, hugeFrameCount);
    CHECK(result == expectedTooLarge && ma_pcm_rb_pointer_distance(&rb) == 0,
          "oversized seek_read rejected without moving pointer");

    /* Oversized acquire requests retain clamping on wide size_t targets. */
    frameCount = hugeFrameCount;
    pFrames = NULL;
    result = ma_pcm_rb_acquire_write(&rb, &frameCount, &pFrames);
    if (sizeof(size_t) >= sizeof(ma_uint64)) {
        CHECK(result == MA_SUCCESS && frameCount == 8 && pFrames != NULL,
              "large acquire_write request is clamped after checked conversion");
        result = ma_pcm_rb_commit_write(&rb, 8);
        CHECK(result == MA_SUCCESS, "commit clamped large acquire_write");

        frameCount = hugeFrameCount;
        pFrames = NULL;
        result = ma_pcm_rb_acquire_read(&rb, &frameCount, &pFrames);
        CHECK(result == MA_SUCCESS && frameCount == 8 && pFrames != NULL,
              "large acquire_read request is clamped after checked conversion");
        result = ma_pcm_rb_commit_read(&rb, 8);
        CHECK(result == MA_SUCCESS, "commit clamped large acquire_read");
    } else {
        CHECK(result == MA_TOO_BIG && frameCount == hugeFrameCount && pFrames == NULL,
              "unrepresentable acquire_write request is rejected without mutation");
        frameCount = hugeFrameCount;
        pFrames = NULL;
        result = ma_pcm_rb_acquire_read(&rb, &frameCount, &pFrames);
        CHECK(result == MA_TOO_BIG && frameCount == hugeFrameCount && pFrames == NULL,
              "unrepresentable acquire_read request is rejected without mutation");
    }

    /* On 64-bit, test the generic boundary guard without PCM multiplication. */
    if (sizeof(size_t) >= sizeof(ma_uint64)) {
        result = ma_rb_commit_write(&rb.rb, (size_t)0x100000040ULL);
        CHECK(result == MA_INVALID_ARGS,
              "generic commit_write rejects non-wrapping >capacity byte count");

        result = ma_rb_commit_read(&rb.rb, (size_t)0x100000040ULL);
        CHECK(result == MA_INVALID_ARGS,
              "generic commit_read rejects non-wrapping >capacity byte count");
    }

    result = ma_pcm_rb_acquire_write(&rb, NULL, &pFrames);
    CHECK(result == MA_INVALID_ARGS, "acquire_write validates frame-count pointer");

    ma_pcm_rb_uninit(&rb);
    printf("PCM_RB_OVERFLOW_CHECKS=%u\n", checks);
    printf("PCM_RB_OVERFLOW_RESULT=PASS\n");
    return 0;
}
