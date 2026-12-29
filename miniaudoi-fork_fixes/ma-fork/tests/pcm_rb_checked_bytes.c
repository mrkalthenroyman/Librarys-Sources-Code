#include "miniaudio.h"

int main(void)
{
    ma_pcm_rb rb;
    ma_result result;
    ma_uint32 frameCount;
    void* pBuffer;

    result = ma_pcm_rb_init(ma_format_f32, 2, 8, NULL, NULL, &rb);
    if (result != MA_SUCCESS) {
        return 1;
    }

    /*
    0x20000008 frames * 8 bytes/frame = 0x100000040 bytes.
    On 32-bit size_t this must be rejected before multiplication.
    On 64-bit size_t the acquire is representable and is clamped to the
    eight frames actually available in the ring buffer.
    */
    frameCount = 0x20000008U;
    pBuffer = NULL;
    result = ma_pcm_rb_acquire_write(&rb, &frameCount, &pBuffer);
    if (sizeof(size_t) < 8) {
        if (result != MA_TOO_BIG || frameCount != 0x20000008U || pBuffer != NULL) {
            ma_pcm_rb_uninit(&rb);
            return 2;
        }
    } else {
        if (result != MA_SUCCESS || frameCount != 8 || pBuffer == NULL) {
            ma_pcm_rb_uninit(&rb);
            return 3;
        }

        result = ma_pcm_rb_commit_write(&rb, 0x20000008U);
        if (result != MA_INVALID_ARGS) {
            ma_pcm_rb_uninit(&rb);
            return 4;
        }
    }

    frameCount = 8;
    pBuffer = NULL;
    result = ma_pcm_rb_acquire_write(&rb, &frameCount, &pBuffer);
    if (result != MA_SUCCESS || frameCount != 8 || pBuffer == NULL) {
        ma_pcm_rb_uninit(&rb);
        return 5;
    }

    result = ma_pcm_rb_commit_write(&rb, 8);
    if (result != MA_SUCCESS || ma_pcm_rb_available_read(&rb) != 8) {
        ma_pcm_rb_uninit(&rb);
        return 6;
    }

    if (ma_pcm_rb_seek_read(&rb, 0x20000008U) != (sizeof(size_t) < 8 ? MA_TOO_BIG : MA_INVALID_ARGS)) {
        ma_pcm_rb_uninit(&rb);
        return 7;
    }
    if (ma_pcm_rb_seek_write(&rb, 0x20000008U) != (sizeof(size_t) < 8 ? MA_TOO_BIG : MA_INVALID_ARGS)) {
        ma_pcm_rb_uninit(&rb);
        return 8;
    }

    frameCount = 8;
    pBuffer = NULL;
    result = ma_pcm_rb_acquire_read(&rb, &frameCount, &pBuffer);
    if (result != MA_SUCCESS || frameCount != 8 || pBuffer == NULL) {
        ma_pcm_rb_uninit(&rb);
        return 9;
    }

    result = ma_pcm_rb_commit_read(&rb, 8);
    if (result != MA_SUCCESS || ma_pcm_rb_available_read(&rb) != 0) {
        ma_pcm_rb_uninit(&rb);
        return 10;
    }

    /* The generic ring-buffer offset fields cannot represent these sizes. */
    if (ma_pcm_rb_init(ma_format_f32, 2, 0x10000000U, NULL, NULL, &rb) != MA_INVALID_ARGS) {
        ma_pcm_rb_uninit(&rb);
        return 11;
    }

    if (ma_pcm_rb_init_ex(ma_format_f32, 2, 8, 2, 0x20000000U, NULL, NULL, &rb) != MA_INVALID_ARGS) {
        ma_pcm_rb_uninit(&rb);
        return 12;
    }

    ma_pcm_rb_uninit(&rb);
    return 0;
}
