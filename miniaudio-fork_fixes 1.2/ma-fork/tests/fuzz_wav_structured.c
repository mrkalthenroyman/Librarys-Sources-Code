/*
Structure-aware WAV fuzzer. Parses the RIFF chunk list of a seed file and mutates chunk sizes, fmt fields, metadata chunk fields and
the chunk list itself with boundary values. Each iteration runs in a forked child so a crash is counted and the next one runs.

usage: fuzz_wav_structured <file> <iterations> <target 0=ma_decoder 1=dr_wav with metadata> <seed> [dump-dir]
Build with -fsanitize=address,undefined -fno-sanitize-recover=all and ASAN_OPTIONS=abort_on_error=1.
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

typedef struct { size_t off; char id[5]; unsigned size; } chunk_t;

static int parse_chunks(const unsigned char* d, size_t n, chunk_t* out, int max)
{
    size_t pos = 12; int c = 0;
    if (n < 12) return 0;
    while (pos + 8 <= n && c < max) {
        unsigned sz = (unsigned)d[pos+4] | ((unsigned)d[pos+5] << 8) | ((unsigned)d[pos+6] << 16) | ((unsigned)d[pos+7] << 24);
        memcpy(out[c].id, d + pos, 4); out[c].id[4] = 0; out[c].off = pos; out[c].size = sz; c++;
        if ((size_t)sz > n || pos + 8 + (size_t)sz > n) break;
        pos += 8 + (size_t)sz + (sz & 1);
    }
    return c;
}

static void put32(unsigned char* d, size_t n, size_t off, unsigned v) { if (off + 4 <= n) { d[off] = v & 255; d[off+1] = (v >> 8) & 255; d[off+2] = (v >> 16) & 255; d[off+3] = (v >> 24) & 255; } }
static void put16(unsigned char* d, size_t n, size_t off, unsigned v) { if (off + 2 <= n) { d[off] = v & 255; d[off+1] = (v >> 8) & 255; } }

static unsigned interesting32(unsigned size)
{
    static const unsigned v[] = { 0, 1, 2, 3, 4, 7, 8, 0x7F, 0x80, 0xFF, 0x100, 0xFFFF, 0x10000, 0x7FFFFFFF, 0x80000000u, 0xFFFFFFFFu, 0xFFFFFFFEu, 0x01000000, 0x55555555 };
    unsigned k = rnd() % (sizeof(v)/sizeof(v[0]) + 3);
    if (k < sizeof(v)/sizeof(v[0])) return v[k];
    return (k == sizeof(v)/sizeof(v[0])) ? size - 1 : (k == sizeof(v)/sizeof(v[0]) + 1) ? size + 1 : size*2;
}

static void mutate(unsigned char* d, size_t* pn, const chunk_t* ch, int nch)
{
    int muts = 1 + (int)(rnd() % 4), m;
    for (m = 0; m < muts && nch > 0; m++) {
        const chunk_t* c = &ch[rnd() % (unsigned)nch]; size_t n = *pn;
        switch (rnd() % 7) {
            case 0: put32(d, n, c->off + 4, interesting32(c->size)); break;                                   /* a chunk size */
            case 1: { size_t b = c->off + 8; if (!memcmp(c->id, "fmt ", 4)) { static const unsigned offs[] = { 0, 2, 4, 8, 12, 14, 16, 18, 20, 24 }; size_t o = offs[rnd() % 10]; if (rnd() & 1) put16(d, n, b + o, interesting32(0) & 0xFFFF); else put32(d, n, b + o, interesting32(0)); } else { size_t o = (rnd() % (c->size ? c->size : 1)); put32(d, n, b + (o & ~3u), interesting32(c->size)); } break; }   /* a field inside the chunk */
            case 2: { size_t b = c->off + 8, o = (c->size ? rnd() % c->size : 0); if (b + o < n) d[b + o] = (unsigned char)rnd(); break; }      /* random byte inside a chunk */
            case 3: { size_t o = c->off + (rnd() % 8); if (o < n) d[o] ^= (unsigned char)(1u << (rnd() % 8)); break; }                            /* flip in a chunk header */
            case 4: { size_t cut = c->off + (rnd() % 12); if (cut > 12 && cut < n) *pn = cut; break; }                                          /* truncate at/inside a chunk header */
            case 5: { size_t b = c->off + 8; unsigned o; for (o = 0; o < 4; o++) { size_t p = b + (rnd() % (c->size ? c->size : 1)); if (p < n) d[p] = (unsigned char)(rnd() & 1 ? 0xFF : 0x00); } break; }
            case 6: put32(d, n, 4, interesting32((unsigned)n)); break;                                                                          /* the RIFF size */
        }
    }
}

static void run_target(const unsigned char* d, size_t n, int target)
{
    static float buf[4096*8];
    if (target == 0) {
        ma_decoder_config cfg = ma_decoder_config_init(ma_format_f32, 0, 0); ma_decoder dec; ma_uint64 got; int g = 0;
        cfg.encodingFormat = ma_encoding_format_wav;
        if (ma_decoder_init_memory(d, n, &cfg, &dec) != MA_SUCCESS) return;
        while (g++ < 300 && ma_decoder_read_pcm_frames(&dec, buf, 4096/ (dec.outputChannels ? dec.outputChannels : 1), &got) == MA_SUCCESS && got > 0) {}
        ma_decoder_seek_to_pcm_frame(&dec, 0); ma_decoder_seek_to_pcm_frame(&dec, (ma_uint64)(rnd() % 50000)); ma_decoder_read_pcm_frames(&dec, buf, 64, &got);
        ma_decoder_uninit(&dec);
    } else {
        ma_dr_wav w; ma_uint64 got; int g = 0;
        if (!ma_dr_wav_init_memory_with_metadata(&w, d, n, 0, NULL)) return;
        {   /* Touch every metadata entry the parser produced. */
            ma_uint32 i, j; volatile unsigned sink = 0;
            for (i = 0; i < w.metadataCount; i++) { const ma_dr_wav_metadata* m = &w.pMetadata[i]; sink += (unsigned)m->type;
                if (m->type == ma_dr_wav_metadata_type_smpl) { for (j = 0; j < m->data.smpl.sampleLoopCount; j++) sink += m->data.smpl.pLoops[j].firstSampleOffset; sink += m->data.smpl.samplerSpecificDataSizeInBytes ? m->data.smpl.pSamplerSpecificData[0] : 0; }
                if (m->type == ma_dr_wav_metadata_type_cue) { for (j = 0; j < m->data.cue.cuePointCount; j++) sink += m->data.cue.pCuePoints[j].id; }
                if (m->type == ma_dr_wav_metadata_type_list_label || m->type == ma_dr_wav_metadata_type_list_note) { for (j = 0; j < m->data.labelOrNote.stringLength; j++) sink += (unsigned char)m->data.labelOrNote.pString[j]; }
                if (m->type == ma_dr_wav_metadata_type_bext) { sink += m->data.bext.codingHistorySize ? (unsigned char)m->data.bext.pCodingHistory[m->data.bext.codingHistorySize - 1] : 0; }
                if (m->type == ma_dr_wav_metadata_type_unknown) { for (j = 0; j < m->data.unknown.dataSizeInBytes; j++) sink += m->data.unknown.pData[j]; }
            }
        }
        while (g++ < 300 && ma_dr_wav_read_pcm_frames_f32(&w, 1024 / (w.channels ? w.channels : 1), buf) > 0) {}
        ma_dr_wav_seek_to_pcm_frame(&w, 0); ma_dr_wav_seek_to_pcm_frame(&w, rnd() % 50000); got = ma_dr_wav_read_pcm_frames_s16(&w, 64, (ma_int16*)buf); (void)got;
        ma_dr_wav_uninit(&w);
    }
}

int main(int argc, char** argv)
{
    FILE* f; unsigned char* orig; size_t n; int iters, target, it, crashes = 0, hangs = 0; unsigned seed0; chunk_t ch[64]; int nch;
    if (argc < 5) { fprintf(stderr, "usage\n"); return 2; }
    f = fopen(argv[1], "rb"); if (!f) return 2; fseek(f, 0, SEEK_END); n = (size_t)ftell(f); rewind(f); orig = (unsigned char*)malloc(n); if (fread(orig, 1, n, f) != n) return 2; fclose(f);
    iters = atoi(argv[2]); target = atoi(argv[3]); seed0 = (unsigned)atoi(argv[4]);
    nch = parse_chunks(orig, n, ch, 64);
    for (it = 0; it < iters; it++) {
        pid_t pid = fork();
        if (pid == 0) {
            unsigned char* d = (unsigned char*)malloc(n + 64); size_t len = n;
            g_rng = seed0*7919u + (unsigned)it*104729u + 17u;
            memcpy(d, orig, n); mutate(d, &len, ch, nch);
            alarm(10); run_target(d, len, target); _exit(0);
        }
        { int st; waitpid(pid, &st, 0);
          if (WIFSIGNALED(st) && WTERMSIG(st) == SIGALRM) hangs++;
          else if (!(WIFEXITED(st) && WEXITSTATUS(st) == 0)) crashes++; }
    }
    printf("%-18s target=%d iters=%d crashes=%d hangs=%d\n", argv[1], target, iters, crashes, hangs);
    return 0;
}
