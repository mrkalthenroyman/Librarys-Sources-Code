/*
Structure-aware MP3 fuzzer: ID3v2 header and frames, MPEG frame headers, and the Xing/Info/LAME tag (flags, frame count, byte count, TOC,
delay/padding). usage: fuzz_mp3_structured <file> <iterations> <target 0=ma_decoder 1=dr_mp3 incl. seek table> <seed>
Compile as one unit with -DMINIAUDIO_IMPLEMENTATION and sanitizers (see fuzz_wav_structured.c).
*/
#define _GNU_SOURCE
#include "miniaudio.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static unsigned g_rng;
static unsigned rnd(void) { g_rng = g_rng*1664525u + 1013904223u; return g_rng >> 8; }

static unsigned special(unsigned ref)
{
    static const unsigned v[] = { 0, 1, 2, 3, 4, 0x7F, 0x80, 0xFF, 0x100, 0xFFFF, 0x10000, 0x7FFFFFFF, 0x80000000u, 0xFFFFFFFFu, 0xFFFFFFFEu, 0x0FFFFFFF, 0x7F7F7F7F };
    unsigned k = rnd() % (sizeof(v)/sizeof(v[0]) + 3);
    if (k < sizeof(v)/sizeof(v[0])) return v[k];
    return (k == sizeof(v)/sizeof(v[0])) ? ref - 1 : (k == sizeof(v)/sizeof(v[0]) + 1) ? ref + 1 : ref*2;
}
static void put32be(unsigned char* d, size_t n, size_t off, unsigned v) { if (off + 4 <= n) { d[off] = (v >> 24) & 255; d[off+1] = (v >> 16) & 255; d[off+2] = (v >> 8) & 255; d[off+3] = v & 255; } }

/* Locate the Xing/Info tag (searching the first few KB after any ID3v2 tag) and the first sync word. */
static void find_layout(const unsigned char* d, size_t n, size_t* pAudio, size_t* pXing)
{
    size_t pos = 0, i;
    *pXing = (size_t)-1;
    if (n > 10 && !memcmp(d, "ID3", 3)) pos = 10 + (((size_t)d[6] & 0x7F) << 21 | ((size_t)d[7] & 0x7F) << 14 | ((size_t)d[8] & 0x7F) << 7 | ((size_t)d[9] & 0x7F));
    if (pos >= n) pos = 0;
    for (i = pos; i + 4 < n && i < pos + 4096; i++) if (d[i] == 0xFF && (d[i+1] & 0xE0) == 0xE0) break;
    *pAudio = (i + 4 < n) ? i : 0;
    for (i = *pAudio; i + 8 < n && i < *pAudio + 200; i++) if (!memcmp(d + i, "Xing", 4) || !memcmp(d + i, "Info", 4)) { *pXing = i; break; }
}

static void mutate(unsigned char* d, size_t* pn, size_t audio, size_t xing)
{
    int muts = 1 + (int)(rnd() % 4), m;
    for (m = 0; m < muts; m++) {
        size_t n = *pn;
        switch (rnd() % 9) {
            case 0: if (n > 10 && !memcmp(d, "ID3", 3)) { size_t o = 3 + (rnd() % 7); d[o] = (unsigned char)((rnd() & 3) ? (rnd() & 0xFF) : 0xFF); } break;                      /* ID3 version/flags/size bytes */
            case 1: if (audio + 4 < n) { size_t o = audio + (rnd() % 4); d[o] ^= (unsigned char)(1u << (rnd() % 8)); } break;                                                   /* first frame header bit flip */
            case 2: if (xing != (size_t)-1 && xing + 12 < n) { put32be(d, n, xing + 4 + 4*(rnd() % 3), special(0)); } break;                                                  /* flags / frame count / byte count */
            case 3: if (xing != (size_t)-1 && xing + 120 < n) { size_t o = xing + 16 + (rnd() % 100); d[o] = (unsigned char)rnd(); } break;                                   /* TOC byte */
            case 4: if (xing != (size_t)-1 && xing + 160 < n) { size_t o = xing + 100 + (rnd() % 80); d[o] = (unsigned char)rnd(); } break;                                  /* LAME tag fields */
            case 5: { size_t o = rnd() % (n < 4000 ? n : 4000); d[o] = (unsigned char)rnd(); break; }                                                                           /* random byte near the start */
            case 6: { size_t o = rnd() % n; d[o] ^= (unsigned char)(1u << (rnd() % 8)); break; }                                                                               /* random bit anywhere */
            case 7: if (n > 64) { *pn = 8 + (rnd() % (n - 8)); } break;                                                                                                        /* truncate anywhere */
            case 8: if (audio + 8 < n) { size_t o = audio + 4 + (rnd() % 4); put32be(d, n, o, special(0)); } break;                                                           /* side info / CRC area */
        }
    }
}

static void run_target(const unsigned char* d, size_t n, int target)
{
    static float fbuf[1152*2*4];
    if (target == 0) {
        ma_decoder_config cfg = ma_decoder_config_init(ma_format_f32, 0, 0); ma_decoder dec; ma_uint64 got, len; int g = 0;
        cfg.encodingFormat = ma_encoding_format_mp3;
        if (ma_decoder_init_memory(d, n, &cfg, &dec) != MA_SUCCESS) return;
        ma_decoder_get_length_in_pcm_frames(&dec, &len);
        while (g++ < 200 && ma_decoder_read_pcm_frames(&dec, fbuf, 1152, &got) == MA_SUCCESS && got > 0) {}
        ma_decoder_seek_to_pcm_frame(&dec, 0); ma_decoder_seek_to_pcm_frame(&dec, (ma_uint64)(rnd() % 100000)); ma_decoder_read_pcm_frames(&dec, fbuf, 64, &got);
        ma_decoder_uninit(&dec);
    } else {
        ma_dr_mp3 mp3; int g = 0; ma_uint64 cnt;
        if (!ma_dr_mp3_init_memory(&mp3, d, n, NULL)) return;
        ma_dr_mp3_get_pcm_frame_count(&mp3);
        {   static ma_dr_mp3_seek_point sp[32];     /* ma_dr_mp3_bind_seek_table() keeps the pointer, so this must outlive the decoder. */
            ma_uint32 count = 32; if (ma_dr_mp3_calculate_seek_points(&mp3, &count, sp)) { ma_dr_mp3_bind_seek_table(&mp3, count, sp); } }
        while (g++ < 200 && (cnt = ma_dr_mp3_read_pcm_frames_f32(&mp3, 1152, fbuf)) > 0) {}
        ma_dr_mp3_seek_to_pcm_frame(&mp3, 0); ma_dr_mp3_seek_to_pcm_frame(&mp3, rnd() % 100000); ma_dr_mp3_read_pcm_frames_s16(&mp3, 64, (ma_int16*)fbuf);
        ma_dr_mp3_uninit(&mp3);
    }
}

int main(int argc, char** argv)
{
    FILE* f; unsigned char* orig; size_t n, audio, xing; int iters, target, it, crashes = 0, hangs = 0; unsigned seed0;
    if (argc < 5) { fprintf(stderr, "usage\n"); return 2; }
    f = fopen(argv[1], "rb"); if (!f) return 2; fseek(f, 0, SEEK_END); n = (size_t)ftell(f); rewind(f); orig = (unsigned char*)malloc(n); if (fread(orig, 1, n, f) != n) return 2; fclose(f);
    iters = atoi(argv[2]); target = atoi(argv[3]); seed0 = (unsigned)atoi(argv[4]);
    find_layout(orig, n, &audio, &xing);
    for (it = 0; it < iters; it++) {
        pid_t pid = fork();
        if (pid == 0) {
            unsigned char* d = (unsigned char*)malloc(n + 64); size_t len = n;
            g_rng = seed0*7919u + (unsigned)it*104729u + 17u;
            memcpy(d, orig, n); mutate(d, &len, audio, xing);
            alarm(10); run_target(d, len, target); _exit(0);
        }
        { int st; waitpid(pid, &st, 0);
          if (WIFSIGNALED(st) && WTERMSIG(st) == SIGALRM) hangs++;
          else if (!(WIFEXITED(st) && WEXITSTATUS(st) == 0)) crashes++; }
    }
    printf("%-18s target=%d iters=%d crashes=%d hangs=%d\n", argv[1], target, iters, crashes, hangs);
    return 0;
}
