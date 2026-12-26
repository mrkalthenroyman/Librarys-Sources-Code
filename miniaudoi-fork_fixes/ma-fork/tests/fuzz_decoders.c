#define _GNU_SOURCE
#include "miniaudio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

static unsigned char* slurp(const char* p, size_t* n){FILE*f=fopen(p,"rb");fseek(f,0,SEEK_END);*n=ftell(f);rewind(f);unsigned char*b=malloc(*n);fread(b,1,*n,f);fclose(f);return b;}
static unsigned rng_state;
static unsigned rnd(void){rng_state=rng_state*1664525u+1013904223u;return rng_state>>8;}

static void decode(const unsigned char* d, size_t n, int mode)
{
    ma_decoder_config cfg = ma_decoder_config_init(ma_format_f32, 2, 48000);
    if (mode==1) cfg.encodingFormat = ma_encoding_format_wav;
    if (mode==2) cfg.encodingFormat = ma_encoding_format_flac;
    if (mode==3) cfg.encodingFormat = ma_encoding_format_mp3;
    ma_decoder dec;
    if (ma_decoder_init_memory(d, n, &cfg, &dec) != MA_SUCCESS) return;
    static float buf[4096*2]; ma_uint64 got; int guard=0;
    ma_uint64 len; ma_decoder_get_length_in_pcm_frames(&dec,&len);
    while (guard++ < 400 && ma_decoder_read_pcm_frames(&dec, buf, 4096, &got) == MA_SUCCESS && got > 0) {}
    ma_decoder_seek_to_pcm_frame(&dec, 0);
    ma_decoder_seek_to_pcm_frame(&dec, (ma_uint64)(rnd() % 100000));
    ma_decoder_read_pcm_frames(&dec, buf, 1024, &got);
    ma_decoder_uninit(&dec);
}

int main(int argc, char** argv)
{
    size_t n; unsigned char* orig = slurp(argv[1], &n);
    int iters = atoi(argv[2]); int mode = atoi(argv[3]); unsigned seed0 = (unsigned)atoi(argv[4]);
    int crashes=0, firstShown=0;
    for (int it=0; it<iters; it++) {
        pid_t pid = fork();
        if (pid==0) {
            rng_state = seed0*7919u + it;
            unsigned char* d = malloc(n); memcpy(d, orig, n);
            size_t len = n;
            int muts = 1 + rnd()%6;
            for (int m=0;m<muts;m++){
                size_t region = (rnd()%4==0) ? n : (n<600?n:600);   /* bias to headers */
                size_t pos = rnd()%region;
                switch(rnd()%4){
                    case 0: d[pos]=(unsigned char)rnd(); break;
                    case 1: d[pos]^=(unsigned char)(1u<<(rnd()%8)); break;
                    case 2: d[pos]=(rnd()&1)?0xFF:0x00; break;
                    case 3: if (len>pos+4) len = pos + (rnd()%4); if (len<16) len=16; break;
                }
            }
            alarm(10);
            decode(d, len, mode);
            _exit(0);
        }
        int st; waitpid(pid,&st,0);
        if (!(WIFEXITED(st)&&WEXITSTATUS(st)==0)) { crashes++; if(!firstShown && WIFSIGNALED(st)){ } }
    }
    printf("%s mode=%d iters=%d crashes=%d\n", argv[1], mode, iters, crashes);
    return 0;
}
