#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include <stdio.h>

#if defined(__linux__) && (!defined(MA_HAS_PULSEAUDIO) || !defined(MA_HAS_JACK))
#error "Linux backend size guards require PulseAudio and JACK backend code to be enabled."
#endif

static int test_pulse_buffer_attributes(void)
{
#if defined(MA_HAS_PULSEAUDIO)
    ma_pa_sample_spec ss;
    ma_pa_buffer_attr attr;

    ss.format = ma_format_to_pulse(ma_format_f32);
    ss.rate = 48000;
    ss.channels = 2;

    attr = ma_device__pa_buffer_attr_new(256, 4, &ss);
    if (attr.maxlength != 8192 || attr.tlength != 2048 || attr.fragsize != 2048) {
        fprintf(stderr, "Pulse normal attr: max=%u target=%u fragment=%u\n", attr.maxlength, attr.tlength, attr.fragsize);
        return 1;
    }

    attr = ma_device__pa_buffer_attr_new((ma_uint32)-1, 4, &ss);
    if (attr.maxlength != (ma_uint32)-1 || attr.tlength != (ma_uint32)-1 || attr.fragsize != (ma_uint32)-1) return 2;

    attr = ma_device__pa_buffer_attr_new(256, 0, &ss);
    if (attr.maxlength != (ma_uint32)-1 || attr.tlength != (ma_uint32)-1 || attr.fragsize != (ma_uint32)-1) return 3;

    ss.format = MA_PA_SAMPLE_INVALID;
    attr = ma_device__pa_buffer_attr_new(256, 4, &ss);
    if (attr.maxlength != (ma_uint32)-1 || attr.tlength != (ma_uint32)-1 || attr.fragsize != (ma_uint32)-1) return 4;
#endif
    return 0;
}

static int test_jack_allocation_sizes(void)
{
#if defined(MA_HAS_JACK)
    size_t sizeInBytes;
    ma_result result;

    sizeInBytes = 0;
    result = ma_jack_get_pcm_buffer_size(256, ma_format_f32, 2, &sizeInBytes);
    if (result != MA_SUCCESS || sizeInBytes != 2048) return 10;

    sizeInBytes = (size_t)0x1234;
    result = ma_jack_get_pcm_buffer_size((ma_jack_nframes_t)-1, ma_format_f32, (ma_uint32)-1, &sizeInBytes);
    if (result != MA_TOO_BIG || sizeInBytes != (size_t)0x1234) return 11;

    sizeInBytes = 0;
    result = ma_jack_get_port_array_size(3, sizeof(void*), &sizeInBytes);
    if (result != MA_SUCCESS || sizeInBytes != 3 * sizeof(void*)) return 12;

    sizeInBytes = (size_t)0x5678;
    result = ma_jack_get_port_array_size(2, (size_t)MA_SIZE_MAX, &sizeInBytes);
    if (result != MA_TOO_BIG || sizeInBytes != (size_t)0x5678) return 13;

    result = ma_jack_get_port_array_size(0, sizeof(void*), &sizeInBytes);
    if (result != MA_INVALID_ARGS) return 14;
#endif
    return 0;
}

int main(void)
{
    int result;

    result = test_pulse_buffer_attributes();
    if (result != 0) {
        fprintf(stderr, "PULSE_SIZE_GUARD_TEST=FAIL code=%d\n", result);
        return result;
    }

    result = test_jack_allocation_sizes();
    if (result != 0) {
        fprintf(stderr, "JACK_SIZE_GUARD_TEST=FAIL code=%d\n", result);
        return result;
    }

    printf("BACKEND_SIZE_GUARD_RESULT=PASS\n");
    return 0;
}
