/*
Structure-aware FLAC fuzzer. Walks the metadata block list and mutates block headers, STREAMINFO, SEEKTABLE, VORBIS_COMMENT, PICTURE,
CUESHEET and the first audio frame header with boundary values. Each iteration runs in a forked child.

usage: fuzz_flac_structured <file> <iterations> <target 0=ma_decoder 1=dr_flac with metadata> <seed>
Compile as one unit: -DMINIAUDIO_IMPLEMENTATION -fsanitize=address,undefined -fno-sanitize-recover=all, ASAN_OPTIONS=abort_on_error=1.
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

typedef struct { size_t off; int type; unsigned len; } block_t;

static int parse_blocks(const unsigned char* d, size_t n, block_t* out, int max, size_t* pAudioStart)
{
    size_t pos = 4; int c = 0, last = 0;
    if (n < 8 || memcmp(d, "fLaC", 4) != 0) { *pAudioStart = n; return 0; }
    while (!last && pos + 4 <= n && c < max) {
        unsigned len = ((unsigned)d[pos+1] << 16) | ((unsigned)d[pos+2] << 8) | d[pos+3];
        last = d[pos] >> 7; out[c].off = pos; out[c].type = d[pos] & 0x7F; out[c].len = len; c++;
        pos += 4 + len;
    }
    *pAudioStart = (pos < n) ? pos : n;
    return c;
}

static unsigned special(unsigned ref)
{
    static const unsigned v[] = { 0, 1, 2, 3, 4, 8, 0x7F, 0x80, 0xFF, 0x100, 0xFFFF, 0x10000, 0xFFFFFF, 0x1000000, 0x7FFFFFFF, 0x80000000u, 0xFFFFFFFFu, 0xFFFFFFFEu, 0x55555555 };
    unsigned k = rnd() % (sizeof(v)/sizeof(v[0]) + 3);
    if (k < sizeof(v)/sizeof(v[0])) return v[k];
    return (k == sizeof(v)/sizeof(v[0])) ? ref - 1 : (k == sizeof(v)/sizeof(v[0]) + 1) ? ref + 1 : ref*2;
}
static void put32(unsigned char* d, size_t n, size_t off, unsigned v, int be)
{
    if (off + 4 > n) return;
    if (be) { d[off] = (v >> 24) & 255; d[off+1] = (v >> 16) & 255; d[off+2] = (v >> 8) & 255; d[off+3] = v & 255; }
    else    { d[off] = v & 255; d[off+1] = (v >> 8) & 255; d[off+2] = (v >> 16) & 255; d[off+3] = (v >> 24) & 255; }
}

static void mutate(unsigned char* d, size_t* pn, const block_t* b, int nb, size_t audioStart)
{
    int muts = 1 + (int)(rnd() % 4), m;
    for (m = 0; m < muts; m++) {
        size_t n = *pn; const block_t* bl = (nb > 0) ? &b[rnd() % (unsigned)nb] : NULL;
        switch (rnd() % 8) {
            case 0: if (bl && bl->off + 4 <= n) { unsigned v = special(bl->len) & 0xFFFFFF; d[bl->off+1] = (v >> 16) & 255; d[bl->off+2] = (v >> 8) & 255; d[bl->off+3] = v & 255; } break;   /* block length */
            case 1: if (bl && bl->off < n) { d[bl->off] ^= (unsigned char)(1u << (rnd() % 8)); } break;                                                                                       /* type / last-block flag */
            case 2: if (bl && bl->len >= 4) { size_t o = bl->off + 4 + (rnd() % (bl->len - 3)); put32(d, n, o, special(bl->len), (int)(rnd() & 1)); } break;                              /* a 32 bit field anywhere in the block, either endianness */
            case 3: if (bl && bl->len >= 1) { size_t o = bl->off + 4 + (rnd() % bl->len); if (o < n) d[o] = (unsigned char)rnd(); } break;                                                /* a random byte in the block */
            case 4: { size_t o = 4 + (rnd() % 40); if (o < n) d[o] = (unsigned char)rnd(); break; }                                                                                         /* STREAMINFO area */
            case 5: if (audioStart + 16 < n) { size_t o = audioStart + (rnd() % 16); d[o] = (unsigned char)rnd(); } break;                                                                 /* first frame header */
            case 6: if (bl && bl->off + 8 < n) { *pn = bl->off + 4 + (rnd() % (bl->len + 1)); if (*pn > n) *pn = n; } break;                                                                 /* truncate inside a block */
            case 7: if (audioStart + 16 < n && (rnd() & 1)) { *pn = audioStart + (rnd() % 12); } else if (bl && bl->len >= 8) { size_t o = bl->off + 4 + (rnd() % (bl->len - 7)); int k; for (k = 0; k < 8 && o + (size_t)k < n; k++) d[o + k] = (rnd() & 1) ? 0xFF : 0x00; } break;
        }
    }
}

static volatile unsigned g_sink;
static void on_meta(void* pUser, ma_dr_flac_metadata* m)
{
    ma_uint32 i; (void)pUser; g_sink += (unsigned)m->type;
    switch (m->type) {
        case MA_DR_FLAC_METADATA_BLOCK_TYPE_VORBIS_COMMENT: {
            ma_dr_flac_vorbis_comment_iterator it; ma_uint32 len; const char* s; ma_uint32 count = m->data.vorbis_comment.commentCount;
            ma_dr_flac_init_vorbis_comment_iterator(&it, count, m->data.vorbis_comment.pComments);
            for (i = 0; i < count; i++) { s = ma_dr_flac_next_vorbis_comment(&it, &len); if (s == NULL) break; { ma_uint32 k; for (k = 0; k < len; k++) g_sink += (unsigned char)s[k]; } }
            for (i = 0; i < m->data.vorbis_comment.vendorLength; i++) g_sink += (unsigned char)m->data.vorbis_comment.vendor[i];
        } break;
        case MA_DR_FLAC_METADATA_BLOCK_TYPE_CUESHEET: {
            ma_dr_flac_cuesheet_track_iterator it; ma_dr_flac_cuesheet_track t; ma_uint32 count = m->data.cuesheet.trackCount;
            ma_dr_flac_init_cuesheet_track_iterator(&it, count, m->data.cuesheet.pTrackData);
            for (i = 0; i < count; i++) { ma_uint32 k; if (!ma_dr_flac_next_cuesheet_track(&it, &t)) break; g_sink += t.offset; for (k = 0; k < t.indexCount; k++) g_sink += t.pIndexPoints[k].offset; }
        } break;
        case MA_DR_FLAC_METADATA_BLOCK_TYPE_PICTURE: {
            ma_uint32 k; for (k = 0; k < m->data.picture.mimeLength; k++) g_sink += (unsigned char)m->data.picture.mime[k];
            for (k = 0; k < m->data.picture.descriptionLength; k++) g_sink += (unsigned char)m->data.picture.description[k];
            if (m->data.picture.pictureDataSize) { g_sink += m->data.picture.pPictureData[0]; g_sink += m->data.picture.pPictureData[m->data.picture.pictureDataSize - 1]; }
        } break;
        case MA_DR_FLAC_METADATA_BLOCK_TYPE_SEEKTABLE: {
            ma_uint32 k; for (k = 0; k < m->data.seektable.seekpointCount; k++) g_sink += (unsigned)m->data.seektable.pSeekpoints[k].firstPCMFrame;
        } break;
        case MA_DR_FLAC_METADATA_BLOCK_TYPE_APPLICATION: { ma_uint32 k; for (k = 0; k < m->rawDataSize && k < m->rawDataSize; k++) g_sink += ((const unsigned char*)m->pRawData)[k]; } break;
        default: break;
    }
}

static void run_target(const unsigned char* d, size_t n, int target)
{
    static float fbuf[4096*8];
    if (target == 0) {
        ma_decoder_config cfg = ma_decoder_config_init(ma_format_f32, 0, 0); ma_decoder dec; ma_uint64 got; int g = 0;
        cfg.encodingFormat = ma_encoding_format_flac;
        if (ma_decoder_init_memory(d, n, &cfg, &dec) != MA_SUCCESS) return;
        while (g++ < 200 && ma_decoder_read_pcm_frames(&dec, fbuf, 2048 / (dec.outputChannels ? dec.outputChannels : 1), &got) == MA_SUCCESS && got > 0) {}
        ma_decoder_seek_to_pcm_frame(&dec, 0); ma_decoder_seek_to_pcm_frame(&dec, (ma_uint64)(rnd() % 80000)); ma_decoder_read_pcm_frames(&dec, fbuf, 64, &got);
        ma_decoder_uninit(&dec);
    } else {
        ma_dr_flac* f = ma_dr_flac_open_memory_with_metadata(d, n, on_meta, NULL, NULL); int g = 0;
        if (f == NULL) return;
        while (g++ < 200 && ma_dr_flac_read_pcm_frames_f32(f, 2048 / (f->channels ? f->channels : 1), fbuf) > 0) {}
        ma_dr_flac_seek_to_pcm_frame(f, 0); ma_dr_flac_seek_to_pcm_frame(f, rnd() % 80000); ma_dr_flac_read_pcm_frames_s16(f, 64, (ma_int16*)fbuf);
        ma_dr_flac_close(f);
    }
}

int main(int argc, char** argv)
{
    FILE* f; unsigned char* orig; size_t n, audioStart; int iters, target, it, crashes = 0, hangs = 0, nb; unsigned seed0; block_t blocks[64];
    if (argc < 5) { fprintf(stderr, "usage\n"); return 2; }
    f = fopen(argv[1], "rb"); if (!f) return 2; fseek(f, 0, SEEK_END); n = (size_t)ftell(f); rewind(f); orig = (unsigned char*)malloc(n); if (fread(orig, 1, n, f) != n) return 2; fclose(f);
    iters = atoi(argv[2]); target = atoi(argv[3]); seed0 = (unsigned)atoi(argv[4]);
    nb = parse_blocks(orig, n, blocks, 64, &audioStart);
    for (it = 0; it < iters; it++) {
        pid_t pid = fork();
        if (pid == 0) {
            unsigned char* d = (unsigned char*)malloc(n + 64); size_t len = n;
            g_rng = seed0*7919u + (unsigned)it*104729u + 17u;
            memcpy(d, orig, n); mutate(d, &len, blocks, nb, audioStart);
            alarm(10); run_target(d, len, target); _exit(0);
        }
        { int st; waitpid(pid, &st, 0);
          if (WIFSIGNALED(st) && WTERMSIG(st) == SIGALRM) hangs++;
          else if (!(WIFEXITED(st) && WEXITSTATUS(st) == 0)) crashes++; }
    }
    printf("%-18s target=%d iters=%d crashes=%d hangs=%d\n", argv[1], target, iters, crashes, hangs);
    return 0;
}
