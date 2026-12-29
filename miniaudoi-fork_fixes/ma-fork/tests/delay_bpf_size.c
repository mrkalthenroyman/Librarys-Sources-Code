#include "miniaudio.h"

typedef struct
{
    size_t requestedSize;
    ma_uint32 allocationCount;
} allocation_probe;

static void* probe_malloc(size_t size, void* pUserData)
{
    allocation_probe* probe = (allocation_probe*)pUserData;
    probe->requestedSize = size;
    probe->allocationCount += 1;
    return NULL;
}

static void* probe_realloc(void* p, size_t size, void* pUserData)
{
    allocation_probe* probe = (allocation_probe*)pUserData;
    (void)p;
    probe->requestedSize = size;
    probe->allocationCount += 1;
    return NULL;
}

static void probe_free(void* p, void* pUserData)
{
    (void)p;
    (void)pUserData;
}

int main(void)
{
    ma_pcm_rb rb;
    ma_delay_config delayConfig;
    ma_delay delay;
    ma_result result;
    ma_uint32 i;
    float input[255 * 2];
    float output[255 * 2];
    allocation_probe probe;
    ma_allocation_callbacks callbacks;

    /* Dynamic-channel APIs remain independent of MA_MAX_CHANNELS. */
    result = ma_pcm_rb_init(ma_format_f32, 255, 8, NULL, NULL, &rb);
    if (result != MA_SUCCESS) {
        return 1;
    }
    ma_pcm_rb_uninit(&rb);

    delayConfig = ma_delay_config_init(255, 48000, 4, 0.5f);
    result = ma_delay_init(&delayConfig, NULL, &delay);
    if (result != MA_SUCCESS) {
        return 2;
    }

    for (i = 0; i < (ma_uint32)(sizeof(input) / sizeof(input[0])); ++i) {
        input[i] = (float)i / 510.0f;
        output[i] = 0;
    }

    result = ma_delay_process_pcm_frames(&delay, output, input, 2);
    ma_delay_uninit(&delay, NULL);
    if (result != MA_SUCCESS) {
        return 3;
    }

    /* A mathematical BPF larger than ma_pcm_rb's stored ma_uint32 must reject before narrowing. */
    result = ma_pcm_rb_init(ma_format_f32, 0x40000001U, 1, NULL, NULL, &rb);
    if (result != MA_TOO_BIG) {
        if (result == MA_SUCCESS) {
            ma_pcm_rb_uninit(&rb);
        }
        return 4;
    }

    /* Probe the true delay allocation size without attempting a multi-gigabyte allocation. */
    probe.requestedSize = 0;
    probe.allocationCount = 0;
    callbacks.pUserData = &probe;
    callbacks.onMalloc = probe_malloc;
    callbacks.onRealloc = probe_realloc;
    callbacks.onFree = probe_free;

    delayConfig = ma_delay_config_init(0x40000001U, 48000, 1, 0.5f);
    result = ma_delay_init(&delayConfig, &callbacks, &delay);
    if (sizeof(size_t) < 8) {
        if (result != MA_TOO_BIG || probe.allocationCount != 0) {
            return 5;
        }
    } else {
        if (result != MA_OUT_OF_MEMORY ||
            probe.allocationCount != 1 ||
            probe.requestedSize != (size_t)4294967300ULL) {
            return 6;
        }
    }

    return 0;
}
