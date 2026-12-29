#include "miniaudio.h"

int main(void)
{
    unsigned char dst[16];
    unsigned char src[16];
    const void* pConst;
    void* pMutable;
    size_t i;

    for (i = 0; i < sizeof(dst); ++i) {
        dst[i] = 0xA5;
        src[i] = (unsigned char)i;
    }

    /* Invalid/empty frame descriptions must not produce a non-NULL offset. */
    if (ma_offset_pcm_frames_ptr(dst, 1, ma_format_f32, 0) != NULL) {
        return 1;
    }
    if (ma_offset_pcm_frames_ptr(dst, 1, (ma_format)99, 2) != NULL) {
        return 2;
    }

    /* A 64-bit frame count whose byte range exceeds size_t is rejected on 32-bit. */
    pMutable = ma_offset_pcm_frames_ptr(dst, ~(ma_uint64)0, ma_format_f32, 2);
    pConst = ma_offset_pcm_frames_const_ptr(src, ~(ma_uint64)0, ma_format_f32, 2);
    if (sizeof(size_t) < 8) {
        if (pMutable != NULL || pConst != NULL) {
            return 3;
        }

        /* Void-returning helpers cannot report an error, so they must not touch memory. */
        ma_copy_pcm_frames(dst, (const void*)(size_t)1, ~(ma_uint64)0, ma_format_f32, 2);
        ma_silence_pcm_frames(dst, ~(ma_uint64)0, ma_format_f32, 2);
    }

    /* U8 sample-count arithmetic must also reject a uint64 overflow. */
    ma_silence_pcm_frames(NULL, ~(ma_uint64)0, ma_format_u8, 2);

    /* A normal copy, silence and offset should retain the ordinary behavior. */
    ma_copy_pcm_frames(dst, src, 4, ma_format_u8, 1);
    for (i = 0; i < 4; ++i) {
        if (dst[i] != src[i]) {
            return 4;
        }
    }

    ma_silence_pcm_frames(dst, 4, ma_format_u8, 1);
    for (i = 0; i < 4; ++i) {
        if (dst[i] != 128) {
            return 5;
        }
    }

    pMutable = ma_offset_pcm_frames_ptr(dst, 2, ma_format_u8, 1);
    pConst = ma_offset_pcm_frames_const_ptr(src, 2, ma_format_u8, 1);
    if (pMutable != (void*)(dst + 2) || pConst != (const void*)(src + 2)) {
        return 6;
    }

    return 0;
}
