#include "miniaudio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned long long fnv_le(const void* p, size_t sampleCount, ma_format fmt)
{
    unsigned long long h = 1469598103934665603ULL; size_t i; int k, w = (fmt == ma_format_s16) ? 2 : 4;
    for (i = 0; i < sampleCount; i++) {
        unsigned int v = 0;
        if (fmt == ma_format_s16) { v = (unsigned int)((const ma_uint16*)p)[i]; } else { memcpy(&v, (const unsigned char*)p + i*4, 4); }   /* s32 and f32: the 32 bit pattern */
        for (k = 0; k < w; k++) { h ^= (v >> (8*k)) & 0xFF; h *= 1099511628211ULL; }
    }
    return h;
}
static void run(const char* path, ma_format fmt, ma_uint32 ch, ma_uint32 sr, void** out, size_t* bytes){
    ma_decoder_config c=ma_decoder_config_init(fmt,ch,sr); ma_decoder d;
    if(ma_decoder_init_file(path,&c,&d)!=MA_SUCCESS){printf("init fail %s\n",path);exit(2);}
    ma_uint64 total=0; size_t fs=ma_get_bytes_per_frame(fmt,ch); size_t cap=fs*2000000; unsigned char*buf=malloc(cap);
    for(;;){ma_uint64 got=0; ma_result r=ma_decoder_read_pcm_frames(&d,buf+total*fs,4096,&got); total+=got; if(r!=MA_SUCCESS||got==0)break;}
    /* seek then re-read tail to check seek paths */
    ma_decoder_seek_to_pcm_frame(&d,30000); ma_uint64 g2; static unsigned char tmp[8192*8]; ma_decoder_read_pcm_frames(&d,tmp,4096,&g2);
    printf("%-14s fmt=%d ch=%u sr=%u frames=%llu hash=%016llx seekhash=%016llx\n",path,(int)fmt,ch,sr,(unsigned long long)total,fnv_le(buf,total*ch,fmt),fnv_le(tmp,g2*ch,fmt));
    if (fmt == ma_format_f32 && getenv("DUMP") != NULL) { char name[512]; FILE* f; size_t i; snprintf(name, sizeof(name), "%s/%s.f32", getenv("DUMP"), path); f = fopen(name, "wb");
        if (f) { for (i = 0; i < total*ch; i++) { unsigned int v; unsigned char b[4]; memcpy(&v, (float*)buf + i, 4); b[0] = v & 255; b[1] = (v >> 8) & 255; b[2] = (v >> 16) & 255; b[3] = (v >> 24) & 255; fwrite(b, 1, 4, f); } fclose(f); } }
    *out=buf;*bytes=total*fs; ma_decoder_uninit(&d);
}
int main(void){
    const char* files[]={"base.wav","base24.wav","meta.wav","base.flac","base.mp3"};
    ma_format fmts[]={ma_format_s16,ma_format_f32,ma_format_s32};
    for(int f=0;f<5;f++)for(int k=0;k<3;k++){void*o;size_t n;run(files[f],fmts[k],2,44100,&o,&n);free(o);}
    /* lossless check: FLAC(s16) == WAV(s16) */
    void*a,*b;size_t na,nb; run("base.wav",ma_format_s16,2,44100,&a,&na); run("base.flac",ma_format_s16,2,44100,&b,&nb);
    printf("FLAC vs source WAV lossless identical: %s (%zu vs %zu bytes)\n",(na==nb&&memcmp(a,b,na)==0)?"YES":"NO",na,nb);
    return 0;}
