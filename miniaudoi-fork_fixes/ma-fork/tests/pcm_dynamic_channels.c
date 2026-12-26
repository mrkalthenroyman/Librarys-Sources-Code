/*
Focused regression for dynamic channel counts and safe bytes-per-frame sizing.
Builds against the complete patched miniaudio header.
*/
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <stdio.h>

#define CHECK(condition, message) do { \
    checks += 1; \
    if (!(condition)) { \
        printf("FAIL: %s (check=%u)\\n", message, checks); \
        return (int)checks; \
    } \
} while (0)

typedef struct
{
    size_t requestedSize;
    ma_uint32 allocationCount;
} allocation_probe;

static void* probe_malloc(size_t sz, void* pUserData)
{
    allocation_probe* pProbe = (allocation_probe*)pUserData;
    pProbe->requestedSize = sz;
    pProbe->allocationCount += 1;
    return NULL; /* Record the request but refuse enormous allocations. */
}

static void* probe_realloc(void* p, size_t sz, void* pUserData)
{
    (void)p;
    return probe_malloc(sz, pUserData);
}

static void probe_free(void* p, void* pUserData)
{
    (void)p;
    (void)pUserData;
}

int main(void)
{
    const ma_uint32 channelsAboveDefaultCap = 255;
    const ma_uint32 largeChannels = 0x40000001U;
    const ma_uint32 maxChannels = 0xFFFFFFFFU;
    ma_pcm_rb rb;
    ma_delay delay;
    ma_delay_config delayConfig;
    ma_allocation_callbacks callbacks;
    allocation_probe probe;
    ma_result result;
    float input[510];
    float output[510];
    ma_uint32 i;
    ma_uint32 checks = 0;

    /* Dynamic channel APIs must not inherit the fixed channel-map limit. */
    result = ma_pcm_rb_init(ma_format_f32, channelsAboveDefaultCap, 1, NULL, NULL, &rb);
    CHECK(result == MA_SUCCESS && rb.channels == channelsAboveDefaultCap,
          "PCM ring buffer accepts 255 dynamic channels");
    CHECK(ma_pcm_rb_get_bpf(&rb) == 1020, "PCM ring buffer stores the full 255-channel BPF");
    ma_pcm_rb_uninit(&rb);

    delayConfig = ma_delay_config_init(channelsAboveDefaultCap, 48000, 2, 0.5f);
    result = ma_delay_init(&delayConfig, NULL, &delay);
    CHECK(result == MA_SUCCESS && delay.config.channels == channelsAboveDefaultCap && delay.pBuffer != NULL,
          "delay accepts 255 dynamic channels");
    for (i = 0; i < 510; ++i) {
        input[i] = (float)i;
        output[i] = -1.0f;
    }
    result = ma_delay_process_pcm_frames(&delay, output, input, 2);
    CHECK(result == MA_SUCCESS && output[0] == input[0] && output[254] == input[254] &&
          output[255] == input[255] && output[509] == input[509],
          "delay processes every sample in two 255-channel frames");
    ma_delay_uninit(&delay, NULL);

    /* The true f32 BPF is 4,294,967,300, which cannot fit ma_uint32. */
    result = ma_pcm_rb_init(ma_format_f32, largeChannels, 1, NULL, NULL, &rb);
    CHECK(result == MA_TOO_BIG && rb.channels == 0 && rb.format == ma_format_unknown,
          "PCM ring buffer rejects BPF above UINT32_MAX before narrowing");

    /* Delay has no ma_uint32 BPF field: it must preserve the true size until size_t validation. */
    probe.requestedSize = 0;
    probe.allocationCount = 0;
    callbacks.pUserData = &probe;
    callbacks.onMalloc = probe_malloc;
    callbacks.onRealloc = probe_realloc;
    callbacks.onFree = probe_free;
    delayConfig = ma_delay_config_init(largeChannels, 48000, 1, 0.5f);
    result = ma_delay_init(&delayConfig, &callbacks, &delay);
    CHECK(result == MA_OUT_OF_MEMORY, "large delay allocation is rejected by the refusing allocator or size_t guard");
    if (sizeof(size_t) > sizeof(ma_uint32)) {
        CHECK(probe.allocationCount == 1 && probe.requestedSize == (size_t)4294967300ULL,
              "64-bit allocator receives the full 4,294,967,300-byte request");
    } else {
        CHECK(probe.allocationCount == 0,
              "32-bit size_t rejects the delay allocation before calling the allocator");
    }

    /* Multiplication beyond ma_uint64 must be rejected before any allocator call. */
    probe.requestedSize = 0;
    probe.allocationCount = 0;
    delayConfig = ma_delay_config_init(maxChannels, 48000, maxChannels, 0.5f);
    result = ma_delay_init(&delayConfig, &callbacks, &delay);
    CHECK(result == MA_OUT_OF_MEMORY && probe.allocationCount == 0,
          "delay frame-count multiplication overflow is rejected before allocation");

    /* Invalid format values must be rejected before ma_get_bytes_per_sample indexes its table. */
    result = ma_pcm_rb_init((ma_format)-1, 2, 1, NULL, NULL, &rb);
    CHECK(result == MA_INVALID_ARGS, "negative sample format is rejected safely");
    result = ma_pcm_rb_init(ma_format_count, 2, 1, NULL, NULL, &rb);
    CHECK(result == MA_INVALID_ARGS, "out-of-range sample format is rejected safely");
    result = ma_pcm_rb_init(ma_format_unknown, 2, 1, NULL, NULL, &rb);
    CHECK(result == MA_INVALID_ARGS, "unknown sample format remains invalid");

    result = ma_pcm_rb_init(ma_format_f32, 0, 1, NULL, NULL, &rb);
    CHECK(result == MA_INVALID_ARGS, "zero PCM channel count is invalid");
    delayConfig = ma_delay_config_init(0, 48000, 1, 0.5f);
    result = ma_delay_init(&delayConfig, NULL, &delay);
    CHECK(result == MA_INVALID_ARGS, "zero delay channel count is invalid");
    delayConfig = ma_delay_config_init(2, 48000, 0, 0.5f);
    result = ma_delay_init(&delayConfig, NULL, &delay);
    CHECK(result == MA_INVALID_ARGS, "zero delay frame count is invalid");

    printf("PCM_DYNAMIC_CHANNEL_CHECKS=%u\n", checks);
    printf("PCM_DYNAMIC_CHANNEL_RESULT=PASS\n");
    return 0;
}
