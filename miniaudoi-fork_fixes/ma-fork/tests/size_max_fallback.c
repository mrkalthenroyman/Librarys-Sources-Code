/*
Focused regression for the MA_SIZE_MAX fallback and preprocessor-width flag.
Builds the complete implementation so ma_copy_memory_64() and
ma_zero_memory_64() are parsed with both the normal and MA_NO_STDINT paths.
*/
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    size_t actualSizeMax;
    ma_uint64 declaredSizeMax;
    ma_bool32 expected64;
    ma_uint8 source[8];
    ma_uint8 destination[8];
    ma_uint32 i;

    actualSizeMax = (size_t)-1;
    declaredSizeMax = (ma_uint64)MA_SIZE_MAX;
    expected64 = (sizeof(size_t) > sizeof(ma_uint32)) ? MA_TRUE : MA_FALSE;

    if ((ma_bool32)MA_SIZE_MAX_IS_64BIT != expected64) {
        printf("FAIL: MA_SIZE_MAX_IS_64BIT does not match size_t width.\n");
        return 1;
    }

    if (declaredSizeMax != (ma_uint64)actualSizeMax) {
        printf("FAIL: MA_SIZE_MAX does not represent the complete size_t range.\n");
        return 2;
    }

    for (i = 0; i < (ma_uint32)sizeof(source); i += 1) {
        source[i] = (ma_uint8)(i + 1);
        destination[i] = 0;
    }

    ma_copy_memory_64(destination, source, sizeof(source));
    if (memcmp(destination, source, sizeof(source)) != 0) {
        printf("FAIL: ma_copy_memory_64() regression.\n");
        return 3;
    }

    ma_zero_memory_64(destination, sizeof(destination));
    for (i = 0; i < (ma_uint32)sizeof(destination); i += 1) {
        if (destination[i] != 0) {
            printf("FAIL: ma_zero_memory_64() regression.\n");
            return 4;
        }
    }

    printf("PASS: ptr_bytes=%lu size_t_bytes=%lu MA_SIZE_MAX_IS_64BIT=%u MA_NO_STDINT=%u\n",
        (unsigned long)MA_SIZEOF_PTR,
        (unsigned long)sizeof(size_t),
        (unsigned int)MA_SIZE_MAX_IS_64BIT,
#if defined(MA_NO_STDINT)
        1U
#else
        0U
#endif
    );
    return 0;
}
