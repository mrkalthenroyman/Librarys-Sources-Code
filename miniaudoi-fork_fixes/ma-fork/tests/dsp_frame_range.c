#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_DEVICE_IO
#define MA_NO_DECODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_ENGINE
#include "miniaudio.h"

#include <stdint.h>
#include <string.h>

static int same_floats(const float* a, const float* b, size_t count)
{
    size_t i;
    for (i = 0; i < count; ++i) if (a[i] != b[i]) return 0;
    return 1;
}

static int test_rejects_unrepresentable_ranges(void)
{
    void* bad = (void*)(size_t)1;
    const ma_uint64 huge = ~(ma_uint64)0;
    ma_result r;
    ma_biquad bq;
    ma_lpf1 lpf1;
    ma_hpf1 hpf1;
    ma_lpf lpf;
    ma_hpf hpf;
    ma_bpf bpf;
    ma_panner panner;
    ma_fader fader;

    MA_ZERO_OBJECT(&bq); bq.format = ma_format_f32; bq.channels = 2;
    r = ma_biquad_process_pcm_frames(&bq, bad, bad, huge); if (r != MA_TOO_BIG) return 1;

    MA_ZERO_OBJECT(&lpf1); lpf1.format = ma_format_f32; lpf1.channels = 2;
    r = ma_lpf1_process_pcm_frames(&lpf1, bad, bad, huge); if (r != MA_TOO_BIG) return 2;

    MA_ZERO_OBJECT(&hpf1); hpf1.format = ma_format_s16; hpf1.channels = 2;
    r = ma_hpf1_process_pcm_frames(&hpf1, bad, bad, huge); if (r != MA_TOO_BIG) return 3;

    MA_ZERO_OBJECT(&lpf); lpf.format = ma_format_f32; lpf.channels = 2;
    r = ma_lpf_process_pcm_frames(&lpf, bad, bad, huge); if (r != MA_TOO_BIG) return 4;

    MA_ZERO_OBJECT(&hpf); hpf.format = ma_format_s16; hpf.channels = 2;
    r = ma_hpf_process_pcm_frames(&hpf, bad, bad, huge); if (r != MA_TOO_BIG) return 5;

    MA_ZERO_OBJECT(&bpf); bpf.format = ma_format_f32; bpf.channels = 2;
    r = ma_bpf_process_pcm_frames(&bpf, bad, bad, huge); if (r != MA_TOO_BIG) return 6;

    MA_ZERO_OBJECT(&panner); panner.format = ma_format_f32; panner.channels = 2;
    r = ma_panner_process_pcm_frames(&panner, bad, bad, huge); if (r != MA_TOO_BIG) return 7;

    MA_ZERO_OBJECT(&fader); fader.config.format = ma_format_f32; fader.config.channels = 2;
    fader.cursorInFrames = -12;
    r = ma_fader_process_pcm_frames(&fader, bad, bad, huge); if (r != MA_TOO_BIG) return 8;
    if (fader.cursorInFrames != -12) return 9;

    return 0;
}

static int test_normal_dsp_processing(void)
{
    float input[4] = {0.25f, -0.5f, 0.75f, -1.0f};
    float output[4] = {0, 0, 0, 0};
    ma_result r;
    ma_biquad bq;
    ma_biquad_coefficient r1[2], r2[2];
    ma_lpf1 lpf1;
    ma_hpf1 hpf1;
    ma_biquad_coefficient lpfState[2], hpfState[2];
    ma_lpf lpf;
    ma_hpf hpf;
    ma_bpf bpf;
    ma_panner panner;
    ma_fader fader;

    MA_ZERO_OBJECT(&bq); memset(r1, 0, sizeof(r1)); memset(r2, 0, sizeof(r2));
    bq.format = ma_format_f32; bq.channels = 2; bq.b0.f32 = 1.0f; bq.pR1 = r1; bq.pR2 = r2;
    r = ma_biquad_process_pcm_frames(&bq, output, input, 2);
    if (r != MA_SUCCESS || !same_floats(output, input, 4)) return 10;

    MA_ZERO_OBJECT(&lpf1); memset(lpfState, 0, sizeof(lpfState));
    lpf1.format = ma_format_f32; lpf1.channels = 2; lpf1.a.f32 = 0.0f; lpf1.pR1 = lpfState;
    memset(output, 0, sizeof(output));
    r = ma_lpf1_process_pcm_frames(&lpf1, output, input, 2);
    if (r != MA_SUCCESS || !same_floats(output, input, 4)) return 11;

    MA_ZERO_OBJECT(&hpf1); memset(hpfState, 0, sizeof(hpfState));
    hpf1.format = ma_format_f32; hpf1.channels = 2; hpf1.a.f32 = 1.0f; hpf1.pR1 = hpfState;
    memset(output, 0, sizeof(output));
    r = ma_hpf1_process_pcm_frames(&hpf1, output, input, 2);
    if (r != MA_SUCCESS || !same_floats(output, input, 4)) return 12;

    MA_ZERO_OBJECT(&lpf); lpf.format = ma_format_f32; lpf.channels = 2;
    memset(output, 0, sizeof(output));
    r = ma_lpf_process_pcm_frames(&lpf, output, input, 2);
    if (r != MA_SUCCESS || !same_floats(output, input, 4)) return 13;

    MA_ZERO_OBJECT(&hpf); hpf.format = ma_format_f32; hpf.channels = 2;
    memset(output, 0, sizeof(output));
    r = ma_hpf_process_pcm_frames(&hpf, output, input, 2);
    if (r != MA_SUCCESS || !same_floats(output, input, 4)) return 14;

    MA_ZERO_OBJECT(&bpf); bpf.format = ma_format_f32; bpf.channels = 2;
    memset(output, 0, sizeof(output));
    r = ma_bpf_process_pcm_frames(&bpf, output, input, 2);
    if (r != MA_SUCCESS || !same_floats(output, input, 4)) return 15;

    MA_ZERO_OBJECT(&panner); panner.format = ma_format_f32; panner.channels = 2;
    panner.mode = ma_pan_mode_balance; panner.pan = 0;
    memset(output, 0, sizeof(output));
    r = ma_panner_process_pcm_frames(&panner, output, input, 2);
    if (r != MA_SUCCESS || !same_floats(output, input, 4)) return 16;

    MA_ZERO_OBJECT(&fader); fader.config.format = ma_format_f32; fader.config.channels = 2;
    fader.volumeBeg = 1.0f; fader.volumeEnd = 1.0f;
    memset(output, 0, sizeof(output));
    r = ma_fader_process_pcm_frames(&fader, output, input, 2);
    if (r != MA_SUCCESS || !same_floats(output, input, 4)) return 17;

    return 0;
}

int main(void)
{
    int r = test_rejects_unrepresentable_ranges();
    if (r != 0) return r;
    return test_normal_dsp_processing();
}
