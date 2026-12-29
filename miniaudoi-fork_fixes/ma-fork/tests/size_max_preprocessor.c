/*
Regression for preprocessor-safe MA_SIZE_MAX width detection.

Force SIZE_MAX to ((size_t)-1). In a #if expression, the preprocessor can
replace the non-macro identifier size_t with zero, misclassifying a 64-bit
size_t as 32-bit. The header must use MA_SIZEOF_PTR for this decision.
*/
#include <stddef.h>
#include <stdint.h> /* Include first so the forced SIZE_MAX override remains in effect. */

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
