/* Compiles the extension modules. Link together with miniaudio.c. */
#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
    #define _POSIX_C_SOURCE 200809L
#endif
#include "miniaudio.h"
#define MA_EXT_NODES_IMPLEMENTATION
#include "ma_ext_nodes.h"
#define MA_EXT_RESAMPLER_IMPLEMENTATION
#include "ma_ext_resampler.h"
#define MA_EXT_SOFTDRIVER_IMPLEMENTATION
#include "ma_ext_softdriver.h"
