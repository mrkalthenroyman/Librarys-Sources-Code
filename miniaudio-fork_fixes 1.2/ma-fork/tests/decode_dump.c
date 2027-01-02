/* Decode a file with miniaudio at its native channels/rate into raw little-endian s16, for comparison with reference decoders. */
#include "miniaudio.h"
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char** argv)
{
    ma_decoder_config c = ma_decoder_config_init(ma_format_s16, 0, 0); ma_decoder d; FILE* f; static ma_int16 buf[4096*8]; ma_uint64 got, total = 0;
    if (argc < 3) return 2;
    if (ma_decoder_init_file(argv[1], &c, &d) != MA_SUCCESS) { printf("DECODE-FAIL\n"); return 1; }
    f = fopen(argv[2], "wb");
    for (;;) { ma_result r = ma_decoder_read_pcm_frames(&d, buf, 4096, &got); if (got > 0) { ma_uint64 i; for (i = 0; i < got*d.outputChannels; i++) { unsigned char b[2]; b[0] = (unsigned char)(buf[i] & 255); b[1] = (unsigned char)((buf[i] >> 8) & 255); fwrite(b, 1, 2, f); } total += got; } if (r != MA_SUCCESS || got == 0) break; }
    fclose(f); printf("%llu frames, %u ch, %u Hz\n", (unsigned long long)total, d.outputChannels, d.outputSampleRate); ma_decoder_uninit(&d); return 0;
}
