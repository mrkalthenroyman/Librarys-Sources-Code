#define _GNU_SOURCE
#include <unistd.h>
#include "miniaudio.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

static int fails = 0;
#define CHECK(c) do{ if(!(c)){ printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } }while(0)

int main(void)
{
    /* 1. Context + null-backend device lifecycle */
    ma_backend backends[] = { ma_backend_null };
    ma_context ctx;
    CHECK(ma_context_init(backends, 1, NULL, &ctx) == MA_SUCCESS);
    ma_device_config cfg = ma_device_config_init(ma_device_type_playback);
    cfg.playback.format = ma_format_f32; cfg.playback.channels = 2; cfg.sampleRate = 48000;
    ma_device dev;
    CHECK(ma_device_init(&ctx, &cfg, &dev) == MA_SUCCESS);
    CHECK(ma_device_start(&dev) == MA_SUCCESS);
    usleep(100000);
    CHECK(ma_device_stop(&dev) == MA_SUCCESS);
    ma_device_uninit(&dev);
    ma_context_uninit(&ctx);

    /* 2. Waveform -> WAV encode -> decode round trip */
    ma_waveform wf; ma_waveform_config wc = ma_waveform_config_init(ma_format_s16, 1, 44100, ma_waveform_type_sine, 0.5, 440);
    CHECK(ma_waveform_init(&wc, &wf) == MA_SUCCESS);
    ma_int16 samples[4410]; ma_uint64 got;
    CHECK(ma_waveform_read_pcm_frames(&wf, samples, 4410, &got) == MA_SUCCESS && got == 4410);

    ma_encoder_config ec = ma_encoder_config_init(ma_encoding_format_wav, ma_format_s16, 1, 44100);
    ma_encoder enc;
    CHECK(ma_encoder_init_file("/tmp/t.wav", &ec, &enc) == MA_SUCCESS);
    ma_uint64 written;
    CHECK(ma_encoder_write_pcm_frames(&enc, samples, 4410, &written) == MA_SUCCESS && written == 4410);
    ma_encoder_uninit(&enc);

    ma_decoder_config dc = ma_decoder_config_init(ma_format_s16, 1, 44100);
    ma_decoder dec;
    CHECK(ma_decoder_init_file("/tmp/t.wav", &dc, &dec) == MA_SUCCESS);
    ma_uint64 len; CHECK(ma_decoder_get_length_in_pcm_frames(&dec, &len) == MA_SUCCESS && len == 4410);
    ma_int16 back[4410]; ma_uint64 rd;
    CHECK(ma_decoder_read_pcm_frames(&dec, back, 4410, &rd) == MA_SUCCESS && rd == 4410);
    CHECK(memcmp(samples, back, sizeof(samples)) == 0);
    /* seek */
    CHECK(ma_decoder_seek_to_pcm_frame(&dec, 1000) == MA_SUCCESS);
    ma_decoder_uninit(&dec);

    /* 3. Resampler / converter */
    ma_data_converter_config cc = ma_data_converter_config_init(ma_format_s16, ma_format_f32, 1, 2, 44100, 48000);
    ma_data_converter conv; CHECK(ma_data_converter_init(&cc, NULL, &conv) == MA_SUCCESS);
    ma_uint64 inF = 4410, outF = 0;
    ma_data_converter_get_expected_output_frame_count(&conv, inF, &outF);
    float out[10000]; ma_uint64 o = outF, i = inF;
    CHECK(ma_data_converter_process_pcm_frames(&conv, samples, &i, out, &o) == MA_SUCCESS);
    ma_data_converter_uninit(&conv, NULL);

    /* 4. Ring buffers / fifo */
    ma_pcm_rb rb; CHECK(ma_pcm_rb_init(ma_format_f32, 2, 1024, NULL, NULL, &rb) == MA_SUCCESS);
    ma_pcm_rb_uninit(&rb);

    /* 5. Engine (no device) + node graph */
    ma_engine_config ecfg = ma_engine_config_init(); ecfg.noDevice = MA_TRUE; ecfg.channels = 2; ecfg.sampleRate = 48000;
    ma_engine eng; CHECK(ma_engine_init(&ecfg, &eng) == MA_SUCCESS);
    ma_sound snd; CHECK(ma_sound_init_from_file(&eng, "/tmp/t.wav", MA_SOUND_FLAG_DECODE, NULL, NULL, &snd) == MA_SUCCESS);
    CHECK(ma_sound_start(&snd) == MA_SUCCESS);
    float buf[2*480]; ma_uint64 fr;
    CHECK(ma_engine_read_pcm_frames(&eng, buf, 480, &fr) == MA_SUCCESS);
    ma_sound_uninit(&snd); ma_engine_uninit(&eng);

    /* 6. Misc API */
    CHECK(strcmp(ma_version_string(), "0.11.26") == 0);
    CHECK(ma_result_description(MA_SUCCESS) != NULL);

    printf(fails ? "\n%d FAILURES\n" : "\nALL PASSED\n", fails);
    return fails != 0;
}
