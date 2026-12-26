/*
Focused regression for PCM ring-buffer frame-to-byte arithmetic.
Builds the complete implementation and tests all six public PCM RB
operations plus the generic RB commit boundary checks.
*/
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <stdio.h>
#include <string.h>

#define CHECK(cond, code, message) do { \
    if (!(cond)) { \
        printf("FAIL %s (code=%d)\\n", message, (int)(code)); \
        return (code); \
    } \
} while (0)

int main(void)
{
    ma_pcm_rb rb;
    ma_result result;
    ma_uint32 frameCount;
    ma_uint32 hugeFrameCount;
    void* pFrames;
    size_t byteCount;
    size_t hugeByteCount;
    float* pSamples;
    ma_uint32 i;
    ma_result expectedTooLarge;

    hugeFrameCount = (ma_uint32)0x20000008U;
    expectedTooLarge = (sizeof(size_t) < sizeof(ma_uint64)) ? MA_TOO_BIG : MA_INVALID_ARGS;

    result = ma_pcm_rb_init(ma_format_f32, 2, 8, NULL, NULL, &rb);
    CHECK(result == MA_SUCCESS, 1, "PCM RB initialization");

    /* The shared helper must calculate the full mathematical byte count. */
    byteCount = (size_t)17;
    result = ma_pcm_rb_get_size_in_bytes(&rb, 8, &byteCount);
    CHECK(result == MA_SUCCESS && byteCount == 64, 2, "normal helper result");

    hugeByteCount = (size_t)17;
    result = ma_pcm_rb_get_size_in_bytes(&rb, hugeFrameCount, &hugeByteCount);
    if (sizeof(size_t) >= sizeof(ma_uint64)) {
        CHECK(result == MA_SUCCESS && (ma_uint64)hugeByteCount == 0x100000040ULL,
              3, "64-bit helper preserves 4 GiB plus 64 bytes");
    } else {
        CHECK(result == MA_TOO_BIG && hugeByteCount == (size_t)17,
              4, "narrow size_t rejects unrepresentable byte count without writing output");
    }

    /* Normal acquire requests remain clamped to the available ring capacity. */
    frameCount = 16;
    pFrames = NULL;
    result = ma_pcm_rb_acquire_write(&rb, &frameCount, &pFrames);
    CHECK(result == MA_SUCCESS && frameCount == 8 && pFrames != NULL,
          5, "acquire_write clamps representable oversized request");
    pSamples = (float*)pFrames;
    for (i = 0; i < 16; ++i) {
        pSamples[i] = (float)(i + 1);
    }
    result = ma_pcm_rb_commit_write(&rb, 8);
    CHECK(result == MA_SUCCESS, 6, "normal commit_write");

    frameCount = 16;
    pFrames = NULL;
    result = ma_pcm_rb_acquire_read(&rb, &frameCount, &pFrames);
    CHECK(result == MA_SUCCESS && frameCount == 8 && pFrames != NULL,
          7, "acquire_read clamps representable oversized request");
    pSamples = (float*)pFrames;
    for (i = 0; i < 16; ++i) {
        CHECK(pSamples[i] == (float)(i + 1), 8, "normal PCM data remains intact");
    }
    result = ma_pcm_rb_commit_read(&rb, 8);
    CHECK(result == MA_SUCCESS && ma_pcm_rb_pointer_distance(&rb) == 0,
          9, "normal commit_read restores empty ring");

    /* Every count-to-byte wrapper must reject the same huge request safely. */
    result = ma_pcm_rb_commit_write(&rb, hugeFrameCount);
    CHECK(result == expectedTooLarge && ma_pcm_rb_pointer_distance(&rb) == 0,
          20, "oversized commit_write rejected without moving pointer");

    result = ma_pcm_rb_commit_read(&rb, hugeFrameCount);
    CHECK(result == expectedTooLarge && ma_pcm_rb_pointer_distance(&rb) == 0,
          21, "oversized commit_read rejected without moving pointer");

    result = ma_pcm_rb_seek_write(&rb, hugeFrameCount);
    CHECK(result == expectedTooLarge && ma_pcm_rb_pointer_distance(&rb) == 0,
          22, "oversized seek_write rejected without moving pointer");

    result = ma_pcm_rb_seek_read(&rb, hugeFrameCount);
    CHECK(result == expectedTooLarge && ma_pcm_rb_pointer_distance(&rb) == 0,
          23, "oversized seek_read rejected without moving pointer");

    /* Oversized acquire requests preserve clamping when size_t can represent them. */
    frameCount = hugeFrameCount;
    pFrames = NULL;
    result = ma_pcm_rb_acquire_write(&rb, &frameCount, &pFrames);
    if (sizeof(size_t) >= sizeof(ma_uint64)) {
        CHECK(result == MA_SUCCESS && frameCount == 8 && pFrames != NULL,
              14, "large acquire_write request is clamped after checked conversion");
        result = ma_pcm_rb_commit_write(&rb, 8);
        CHECK(result == MA_SUCCESS, 15, "commit clamped large acquire_write");
        frameCount = hugeFrameCount;
        pFrames = NULL;
        result = ma_pcm_rb_acquire_read(&rb, &frameCount, &pFrames);
        CHECK(result == MA_SUCCESS && frameCount == 8 && pFrames != NULL,
              16, "large acquire_read request is clamped after checked conversion");
        result = ma_pcm_rb_commit_read(&rb, 8);
        CHECK(result == MA_SUCCESS, 17, "commit clamped large acquire_read");
    } else {
        CHECK(result == MA_TOO_BIG && frameCount == hugeFrameCount && pFrames == NULL,
              18, "unrepresentable acquire_write request is rejected without mutation");
        frameCount = hugeFrameCount;
        pFrames = NULL;
        result = ma_pcm_rb_acquire_read(&rb, &frameCount, &pFrames);
        CHECK(result == MA_TOO_BIG && frameCount == hugeFrameCount && pFrames == NULL,
              19, "unrepresentable acquire_read request is rejected without mutation");
    }

    /* On 64-bit, the exact >4 GiB value reaches the generic RB boundary guard. */
    if (sizeof(size_t) >= sizeof(ma_uint64)) {
        result = ma_rb_commit_write(&rb.rb, (size_t)0x100000040ULL);
        CHECK(result == MA_INVALID_ARGS, 14, "generic commit_write rejects non-wrapping >capacity byte count");

        result = ma_rb_commit_read(&rb.rb, (size_t)0x100000040ULL);
        CHECK(result == MA_INVALID_ARGS, 15, "generic commit_read rejects non-wrapping >capacity byte count");
    }

    /* The write-acquire API must reject a missing frame-count pointer safely. */
    result = ma_pcm_rb_acquire_write(&rb, NULL, &pFrames);
    CHECK(result == MA_INVALID_ARGS, 16, "acquire_write validates frame-count pointer");

    ma_pcm_rb_uninit(&rb);
    printf("PCM_RB_OVERFLOW_CHECKS=26\\n");
    printf("PCM_RB_OVERFLOW_RESULT=PASS\\n");
    return 0;
}
