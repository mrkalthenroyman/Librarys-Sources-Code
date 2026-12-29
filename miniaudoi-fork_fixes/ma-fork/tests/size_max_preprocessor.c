/*
Regression for preprocessor-safe MA_SIZE_MAX width detection.

Force SIZE_MAX to a valid C expression which is not a valid #if operand.
The header must select the 32/64-bit path from MA_SIZEOF_PTR instead.
*/
#include <stddef.h>

#ifdef SIZE_MAX
    #undef SIZE_MAX
#endif
#define SIZE_MAX ((size_t)-1)

#include "miniaudio.h"

#if MA_SIZEOF_PTR == 8
    #if MA_SIZE_MAX_IS_64BIT != 1
        #error "64-bit pointer target must select the 64-bit size path"
    #endif
#else
    #if MA_SIZE_MAX_IS_64BIT != 0
        #error "32-bit pointer target must select the 32-bit size path"
    #endif
#endif

int main(void)
{
    return 0;
}
