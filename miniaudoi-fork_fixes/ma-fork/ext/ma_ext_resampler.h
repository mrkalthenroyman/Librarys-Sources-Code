/*
ma_ext_resampler - high quality resampling backend for miniaudio, built only on the public ma_resampling_backend_vtable.
Choice of public domain or MIT-0, same as miniaudio.

Windowed-sinc (Kaiser) polyphase interpolation with the kernel evaluated from a shared lookup table, so the rate can
change at any time (pitch shifting, doppler) without recomputing anything or allocating. The timeline is tracked with
exact integer arithmetic (input position = integer + numerator/outputRate), so there is no drift however long it runs.

Use it anywhere miniaudio takes a ma_resampler_config:

    ma_ext_resampler_config ext = ma_ext_resampler_config_init(ma_ext_resampler_quality_good);   // must outlive the resampler

    ma_resampler_config rc = ma_resampler_config_init(ma_format_f32, channels, rateIn, rateOut, ma_resample_algorithm_custom);
    rc.pBackendVTable   = ma_ext_resampler_get_vtable();
    rc.pBackendUserData = &ext;

    // Engine (pitch + doppler):  engineConfig.pitchResampling = rc-style config with the same three fields set.
    // Device:                    deviceConfig.resampling.algorithm = ma_resample_algorithm_custom; ...pBackendVTable / ...pBackendUserData
    // Data converter:            converterConfig.resampling.algorithm = ma_resample_algorithm_custom; ...

In exactly one .c file:   #define MA_EXT_RESAMPLER_IMPLEMENTATION  then include this header (after miniaudio.h).

Properties
    * Formats: ma_format_f32 and ma_format_s16 (miniaudio's requirement for resampling backends), any channel count.
    * Zero phase: output sample k corresponds to input time k*in/out. The look-ahead is reported as input latency.
    * Equal input and output rates is an exact bit-for-bit pass-through with zero latency.
    * DC gain is exactly 1 for every fractional phase (weights are normalized per output sample).
    * Supported ratio is in/out <= maxRatio (default 8, raised automatically to cover the initial rate). Larger ratios
      make onSetRate fail with MA_INVALID_OPERATION; ratios below 1 (upsampling) are unlimited.
    * Real-time: no allocation, locks or blocking in process / set_rate / reset. The shared kernel tables are built on
      first use inside init (a control-thread operation) and kept for the life of the process.
    * Passing pFramesIn == NULL feeds silence; passing pFramesOut == NULL counts output without writing it.
*/
#ifndef ma_ext_resampler_h
#define ma_ext_resampler_h

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    ma_ext_resampler_quality_fast = 0,   /* 16 taps per output at unity ratio. Lowest CPU. */
    ma_ext_resampler_quality_good = 1,   /* 32 taps. Default. */
    ma_ext_resampler_quality_best = 2    /* 64 taps. Highest quality, about 2x the cost of "good". */
} ma_ext_resampler_quality;

typedef struct
{
    ma_ext_resampler_quality quality;
    float maxRatio;     /* Largest in/out ratio that onSetRate must accept (downsampling / pitch up). Default 8. */
} ma_ext_resampler_config;

MA_API ma_ext_resampler_config ma_ext_resampler_config_init(ma_ext_resampler_quality quality);
MA_API ma_resampling_backend_vtable* ma_ext_resampler_get_vtable(void);

/* Optional: frees the shared kernel tables. Only call when no ma_ext resampler exists and no other thread can create one. */
MA_API void ma_ext_resampler_free_shared_tables(void);

#ifdef __cplusplus
}
#endif
#endif  /* ma_ext_resampler_h */


/* ============================================================================================================ */
#if defined(MA_EXT_RESAMPLER_IMPLEMENTATION)
#ifndef ma_ext_resampler_c
#define ma_ext_resampler_c

#include <math.h>
#include <string.h>
#if defined(_MSC_VER)
    #include <intrin.h>
#endif

typedef struct { ma_uint32 hw; ma_uint32 L; double beta; double rolloff; } ma_ext_resampler_quality_params;

static const ma_ext_resampler_quality_params g_ma_ext_resampler_quality[3] =
{
    {  8,  512,  6.5, 0.90 },
    { 16,  512,  9.0, 0.94 },
    { 32, 1024, 12.0, 0.96 }
};

/* ---- tiny atomics for the lazily built shared tables ---- */
static MA_INLINE ma_uint32 ma_ext_resampler__load_u32(volatile ma_uint32* p)
{
#if defined(_MSC_VER)
    return (ma_uint32)_InterlockedCompareExchange((volatile long*)p, 0, 0);
#elif defined(__GNUC__) || defined(__clang__)
    return __atomic_load_n(p, __ATOMIC_ACQUIRE);
#else
    return *p;
#endif
}
static MA_INLINE void ma_ext_resampler__store_u32(volatile ma_uint32* p, ma_uint32 v)
{
#if defined(_MSC_VER)
    _InterlockedExchange((volatile long*)p, (long)v);
#elif defined(__GNUC__) || defined(__clang__)
    __atomic_store_n(p, v, __ATOMIC_RELEASE);
#else
    *p = v;
#endif
}
static MA_INLINE ma_bool32 ma_ext_resampler__cas_u32(volatile ma_uint32* p, ma_uint32 expected, ma_uint32 desired)
{
#if defined(_MSC_VER)
    return (ma_uint32)_InterlockedCompareExchange((volatile long*)p, (long)desired, (long)expected) == expected;
#elif defined(__GNUC__) || defined(__clang__)
    return __atomic_compare_exchange_n(p, &expected, desired, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE);
#else
    if (*p == expected) { *p = desired; return MA_TRUE; } return MA_FALSE;
#endif
}

/* ---- shared kernel tables ---- */
static volatile ma_uint32 g_ma_ext_resampler_table_state[3];   /* 0 = not built, 1 = building, 2 = ready */
static float* g_ma_ext_resampler_table[3];

static double ma_ext_resampler__bessel_i0(double x)
{
    double sum = 1.0, term = 1.0, q = x*x*0.25; int k;
    for (k = 1; k < 200; k += 1) { term *= q / ((double)k*(double)k); sum += term; if (term < sum*1e-17) { break; } }
    return sum;
}

static const float* ma_ext_resampler__get_table(int quality)
{
    const ma_ext_resampler_quality_params* q = &g_ma_ext_resampler_quality[quality];
    if (ma_ext_resampler__load_u32(&g_ma_ext_resampler_table_state[quality]) == 2) { return g_ma_ext_resampler_table[quality]; }

    if (ma_ext_resampler__cas_u32(&g_ma_ext_resampler_table_state[quality], 0, 1)) {
        ma_uint32 n = q->hw*q->L + 2, i;
        float* pTab = (float*)ma_malloc(sizeof(float)*n, NULL);
        double i0beta = ma_ext_resampler__bessel_i0(q->beta);
        if (pTab == NULL) { ma_ext_resampler__store_u32(&g_ma_ext_resampler_table_state[quality], 0); return NULL; }
        for (i = 0; i < n; i += 1) {
            double u = (double)i / (double)q->L;            /* In zero crossings. */
            double x = u / (double)q->hw;
            double v;
            if (u >= (double)q->hw) { v = 0.0; }
            else {
                double s = (u < 1e-12) ? 1.0 : sin(3.14159265358979323846*u) / (3.14159265358979323846*u);
                double w = ma_ext_resampler__bessel_i0(q->beta * sqrt(1.0 - x*x)) / i0beta;
                v = s*w;
            }
            pTab[i] = (float)v;
        }
        g_ma_ext_resampler_table[quality] = pTab;
        ma_ext_resampler__store_u32(&g_ma_ext_resampler_table_state[quality], 2);
        return pTab;
    }
    while (ma_ext_resampler__load_u32(&g_ma_ext_resampler_table_state[quality]) == 1) { /* Another thread is building it. */ }
    return (ma_ext_resampler__load_u32(&g_ma_ext_resampler_table_state[quality]) == 2) ? g_ma_ext_resampler_table[quality] : NULL;
}

MA_API void ma_ext_resampler_free_shared_tables(void)
{
    int i;
    for (i = 0; i < 3; i += 1) {
        if (g_ma_ext_resampler_table[i] != NULL) { ma_free(g_ma_ext_resampler_table[i], NULL); g_ma_ext_resampler_table[i] = NULL; }
        ma_ext_resampler__store_u32(&g_ma_ext_resampler_table_state[i], 0);
    }
}

MA_API ma_ext_resampler_config ma_ext_resampler_config_init(ma_ext_resampler_quality quality)
{
    ma_ext_resampler_config c;
    c.quality  = quality;
    c.maxRatio = 8.0f;
    return c;
}

/* ---- backend ---- */
typedef struct
{
    ma_format format;
    ma_uint32 channels;
    ma_uint32 inRate, outRate;
    int quality;
    ma_uint32 hw, L;
    double rolloff, scale;      /* scale: kernel cutoff relative to the input rate. */
    const float* pTable;
    ma_uint32 H;                /* Taps on each side of the current position, in input frames. 0 means exact pass-through. */
    ma_uint32 Hmax;
    float* pRing;               /* ringSize frames, interleaved. */
    ma_uint32 ringSize, ringMask;
    float* pWeights;            /* 2*Hmax */
    ma_uint64 inCount;          /* Absolute index of the next input frame to push. */
    ma_int64  floorT;           /* floor of the next output's time, in input frames. */
    ma_uint64 frac;             /* Fractional part numerator over outRate. */
    ma_uint32 stepInt;
    ma_uint64 stepNum;
    double maxRatio;
} ma_ext_resampler_backend;

static ma_uint32 ma_ext_resampler__ceil_pow2(ma_uint32 v) { ma_uint32 p = 16; while (p < v) { p <<= 1; } return p; }

static void ma_ext_resampler__compute_geometry(const ma_ext_resampler_backend* b, ma_uint32 inRate, ma_uint32 outRate, double* pScale, ma_uint32* pH)
{
    double ratio = (double)outRate / (double)inRate;
    double scale = ((ratio < 1.0) ? ratio : 1.0) * b->rolloff;
    *pScale = scale;
    *pH = (inRate == outRate) ? 0 : (ma_uint32)ceil((double)b->hw / scale);
}

static ma_result ma_ext_resampler__params(void* pUserData, const ma_resampler_config* pConfig, int* pQuality, double* pMaxRatio, ma_uint32* pHmax, ma_uint32* pRingSize)
{
    const ma_ext_resampler_config* pExt = (const ma_ext_resampler_config*)pUserData;
    int quality = (pExt != NULL) ? (int)pExt->quality : (int)ma_ext_resampler_quality_good;
    double maxRatio = (pExt != NULL && pExt->maxRatio >= 1.0f) ? (double)pExt->maxRatio : 8.0;
    double initialRatio, minScale;
    ma_uint32 Hmax;

    if (pConfig == NULL || pConfig->channels == 0 || pConfig->channels > MA_MAX_CHANNELS || pConfig->sampleRateIn == 0 || pConfig->sampleRateOut == 0) { return MA_INVALID_ARGS; }
    if (pConfig->format != ma_format_f32 && pConfig->format != ma_format_s16) { return MA_INVALID_ARGS; }
    if (quality < 0 || quality > 2) { return MA_INVALID_ARGS; }
    if (maxRatio > 256.0) { maxRatio = 256.0; }

    initialRatio = (double)pConfig->sampleRateIn / (double)pConfig->sampleRateOut;
    if (initialRatio > maxRatio) { maxRatio = initialRatio; }
    minScale = ((maxRatio > 1.0) ? (1.0 / maxRatio) : 1.0) * g_ma_ext_resampler_quality[quality].rolloff;
    Hmax = (ma_uint32)ceil((double)g_ma_ext_resampler_quality[quality].hw / minScale);

    *pQuality = quality; *pMaxRatio = maxRatio; *pHmax = Hmax;
    *pRingSize = ma_ext_resampler__ceil_pow2(2*Hmax + 4);
    return MA_SUCCESS;
}

static size_t ma_ext_resampler__struct_bytes(void) { return (sizeof(ma_ext_resampler_backend) + 15) & ~(size_t)15; }

static ma_result ma_ext_resampler_on_get_heap_size(void* pUserData, const ma_resampler_config* pConfig, size_t* pHeapSizeInBytes)
{
    int quality; double maxRatio; ma_uint32 Hmax, ringSize; ma_result r;
    if (pHeapSizeInBytes == NULL) { return MA_INVALID_ARGS; }
    *pHeapSizeInBytes = 0;
    r = ma_ext_resampler__params(pUserData, pConfig, &quality, &maxRatio, &Hmax, &ringSize);
    if (r != MA_SUCCESS) { return r; }
    *pHeapSizeInBytes = ma_ext_resampler__struct_bytes() + (size_t)ringSize*pConfig->channels*sizeof(float) + (size_t)(2*Hmax + 2)*sizeof(float);
    return MA_SUCCESS;
}

static void ma_ext_resampler__apply_rate(ma_ext_resampler_backend* b, ma_uint32 inRate, ma_uint32 outRate)
{
    b->inRate = inRate; b->outRate = outRate;
    ma_ext_resampler__compute_geometry(b, inRate, outRate, &b->scale, &b->H);
    b->stepInt = inRate / outRate;
    b->stepNum = inRate % outRate;
}

static ma_result ma_ext_resampler_on_init(void* pUserData, const ma_resampler_config* pConfig, void* pHeap, ma_resampling_backend** ppBackend)
{
    int quality; double maxRatio; ma_uint32 Hmax, ringSize; ma_result r;
    ma_ext_resampler_backend* b; char* pCursor;
    if (ppBackend == NULL) { return MA_INVALID_ARGS; }
    *ppBackend = NULL;
    r = ma_ext_resampler__params(pUserData, pConfig, &quality, &maxRatio, &Hmax, &ringSize);
    if (r != MA_SUCCESS) { return r; }
    if (pHeap == NULL) { return MA_INVALID_ARGS; }

    b = (ma_ext_resampler_backend*)pHeap;
    memset(b, 0, sizeof(*b));
    pCursor = (char*)pHeap + ma_ext_resampler__struct_bytes();
    b->pRing = (float*)pCursor;     pCursor += (size_t)ringSize*pConfig->channels*sizeof(float);
    b->pWeights = (float*)pCursor;
    memset(b->pRing, 0, (size_t)ringSize*pConfig->channels*sizeof(float));

    b->pTable = ma_ext_resampler__get_table(quality);
    if (b->pTable == NULL) { return MA_OUT_OF_MEMORY; }

    b->format = pConfig->format; b->channels = pConfig->channels; b->quality = quality;
    b->hw = g_ma_ext_resampler_quality[quality].hw; b->L = g_ma_ext_resampler_quality[quality].L; b->rolloff = g_ma_ext_resampler_quality[quality].rolloff;
    b->Hmax = Hmax; b->ringSize = ringSize; b->ringMask = ringSize - 1; b->maxRatio = maxRatio;
    ma_ext_resampler__apply_rate(b, pConfig->sampleRateIn, pConfig->sampleRateOut);
    *ppBackend = b;
    return MA_SUCCESS;
}

static void ma_ext_resampler_on_uninit(void* pUserData, ma_resampling_backend* pBackend, const ma_allocation_callbacks* pAllocationCallbacks)
{
    (void)pUserData; (void)pBackend; (void)pAllocationCallbacks;   /* The heap is owned by miniaudio. The shared tables live for the process. */
}

static ma_result ma_ext_resampler_on_reset(void* pUserData, ma_resampling_backend* pBackend)
{
    ma_ext_resampler_backend* b = (ma_ext_resampler_backend*)pBackend;
    (void)pUserData;
    if (b == NULL) { return MA_INVALID_ARGS; }
    memset(b->pRing, 0, (size_t)b->ringSize*b->channels*sizeof(float));
    b->inCount = 0; b->floorT = 0; b->frac = 0;
    return MA_SUCCESS;
}

static ma_result ma_ext_resampler_on_set_rate(void* pUserData, ma_resampling_backend* pBackend, ma_uint32 sampleRateIn, ma_uint32 sampleRateOut)
{
    ma_ext_resampler_backend* b = (ma_ext_resampler_backend*)pBackend;
    ma_uint32 oldOut;
    (void)pUserData;
    if (b == NULL || sampleRateIn == 0 || sampleRateOut == 0) { return MA_INVALID_ARGS; }
    if ((double)sampleRateIn / (double)sampleRateOut > b->maxRatio * 1.0000001) { return MA_INVALID_OPERATION; }

    oldOut = b->outRate;
    if (oldOut != sampleRateOut) {
        /* Re-express the fractional position over the new denominator, rounding to nearest (error <= 0.5/newOut input frames). */
        ma_uint64 f = (b->frac * (ma_uint64)sampleRateOut + (ma_uint64)(oldOut/2)) / (ma_uint64)oldOut;
        if (f >= sampleRateOut) { f -= sampleRateOut; b->floorT += 1; }
        b->frac = f;
    }
    ma_ext_resampler__apply_rate(b, sampleRateIn, sampleRateOut);
    return MA_SUCCESS;
}

static MA_INLINE ma_int64 ma_ext_resampler__floor_t_after(const ma_ext_resampler_backend* b, ma_uint64 k)
{
    /* floor of the time of the output that is k steps ahead of the next one. */
    return b->floorT + (ma_int64)(k*(ma_uint64)b->stepInt) + (ma_int64)((b->frac + k*b->stepNum) / (ma_uint64)b->outRate);
}

static ma_result ma_ext_resampler_on_get_required_input_frame_count(void* pUserData, const ma_resampling_backend* pBackend, ma_uint64 outputFrameCount, ma_uint64* pInputFrameCount)
{
    const ma_ext_resampler_backend* b = (const ma_ext_resampler_backend*)pBackend;
    ma_int64 need;
    (void)pUserData;
    if (b == NULL || pInputFrameCount == NULL) { return MA_INVALID_ARGS; }
    *pInputFrameCount = 0;
    if (outputFrameCount == 0) { return MA_SUCCESS; }
    need = ma_ext_resampler__floor_t_after(b, outputFrameCount - 1) + (ma_int64)b->H + 1 - (ma_int64)b->inCount;
    *pInputFrameCount = (need > 0) ? (ma_uint64)need : 0;
    return MA_SUCCESS;
}

static ma_result ma_ext_resampler_on_get_expected_output_frame_count(void* pUserData, const ma_resampling_backend* pBackend, ma_uint64 inputFrameCount, ma_uint64* pOutputFrameCount)
{
    const ma_ext_resampler_backend* b = (const ma_ext_resampler_backend*)pBackend;
    ma_uint64 lo = 0, hi;
    ma_int64 available;
    (void)pUserData;
    if (b == NULL || pOutputFrameCount == NULL) { return MA_INVALID_ARGS; }
    available = (ma_int64)(b->inCount + inputFrameCount);
    hi = inputFrameCount*(ma_uint64)b->outRate/(ma_uint64)b->inRate + (ma_uint64)b->H*2 + 4;
    /* Largest K such that K == 0 or the K-th output's last needed input frame is available. Monotonic, so binary search. */
    while (lo < hi) {
        ma_uint64 mid = lo + (hi - lo + 1)/2;
        if (ma_ext_resampler__floor_t_after(b, mid - 1) + (ma_int64)b->H + 1 <= available) { lo = mid; } else { hi = mid - 1; }
    }
    *pOutputFrameCount = lo;
    return MA_SUCCESS;
}

static ma_uint64 ma_ext_resampler_on_get_input_latency(void* pUserData, const ma_resampling_backend* pBackend)
{
    const ma_ext_resampler_backend* b = (const ma_ext_resampler_backend*)pBackend; (void)pUserData;
    return (b == NULL) ? 0 : b->H;
}

static ma_uint64 ma_ext_resampler_on_get_output_latency(void* pUserData, const ma_resampling_backend* pBackend)
{
    const ma_ext_resampler_backend* b = (const ma_ext_resampler_backend*)pBackend; (void)pUserData;
    return (b == NULL) ? 0 : ((ma_uint64)b->H*b->outRate + b->inRate - 1) / b->inRate;
}

static MA_INLINE void ma_ext_resampler__push(ma_ext_resampler_backend* b, const void* pIn, ma_uint64 index)
{
    float* d = b->pRing + (size_t)(b->inCount & b->ringMask)*b->channels;
    ma_uint32 c;
    if (pIn == NULL) { for (c = 0; c < b->channels; c += 1) { d[c] = 0.0f; } }
    else if (b->format == ma_format_f32) { const float* s = (const float*)pIn + (size_t)index*b->channels; for (c = 0; c < b->channels; c += 1) { d[c] = s[c]; } }
    else { const ma_int16* s = (const ma_int16*)pIn + (size_t)index*b->channels; for (c = 0; c < b->channels; c += 1) { d[c] = (float)s[c] * (1.0f/32768.0f); } }
    b->inCount += 1;
}

static ma_result ma_ext_resampler_on_process(void* pUserData, ma_resampling_backend* pBackend, const void* pFramesIn, ma_uint64* pFrameCountIn, void* pFramesOut, ma_uint64* pFrameCountOut)
{
    ma_ext_resampler_backend* b = (ma_ext_resampler_backend*)pBackend;
    ma_uint32 ch;
    ma_uint64 inAvail, outCap, consumed = 0, produced = 0;
    double acc[MA_MAX_CHANNELS];
    (void)pUserData;

    if (b == NULL || pFrameCountIn == NULL || pFrameCountOut == NULL) { return MA_INVALID_ARGS; }
    ch = b->channels;
    inAvail = *pFrameCountIn; outCap = *pFrameCountOut;

    while (produced < outCap) {
        const ma_int64 need = b->floorT + (ma_int64)b->H + 1;
        ma_uint32 c;

        while ((ma_int64)b->inCount < need) {
            if (consumed >= inAvail) { goto done; }
            ma_ext_resampler__push(b, pFramesIn, consumed);
            consumed += 1;
        }

        if (pFramesOut != NULL) {
            if (b->H == 0) {
                const float* s = b->pRing + (size_t)((ma_uint64)b->floorT & b->ringMask)*ch;
                for (c = 0; c < ch; c += 1) { acc[c] = (double)s[c]; }
            } else {
                const double frac01 = (double)b->frac / (double)b->outRate;
                const ma_int64 jlo = b->floorT - (ma_int64)b->H + 1;
                const ma_uint32 taps = 2*b->H;
                const double L = (double)b->L, hw = (double)b->hw;
                double sumW = 0.0, inv;
                ma_uint32 n;
                for (n = 0; n < taps; n += 1) {
                    double d = (double)(b->floorT - (jlo + (ma_int64)n)) + frac01;      /* t - j */
                    double u = (d < 0 ? -d : d) * b->scale;
                    float w = 0.0f;
                    if (u < hw) {
                        double idx = u*L; ma_uint32 i0 = (ma_uint32)idx; float f = (float)(idx - (double)i0);
                        w = b->pTable[i0] + f*(b->pTable[i0 + 1] - b->pTable[i0]);
                    }
                    b->pWeights[n] = w; sumW += (double)w;
                }
                for (c = 0; c < ch; c += 1) { acc[c] = 0.0; }
                for (n = 0; n < taps; n += 1) {
                    const float w = b->pWeights[n];
                    if (w != 0.0f) {
                        const float* s = b->pRing + (size_t)((ma_uint64)(jlo + (ma_int64)n) & b->ringMask)*ch;
                        for (c = 0; c < ch; c += 1) { acc[c] += (double)w * (double)s[c]; }
                    }
                }
                inv = (sumW > 1e-12) ? (1.0 / sumW) : 0.0;
                for (c = 0; c < ch; c += 1) { acc[c] *= inv; }
            }

            if (b->format == ma_format_f32) {
                float* o = (float*)pFramesOut + (size_t)produced*ch;
                for (c = 0; c < ch; c += 1) { o[c] = (float)acc[c]; }
            } else {
                ma_int16* o = (ma_int16*)pFramesOut + (size_t)produced*ch;
                for (c = 0; c < ch; c += 1) {
                    double v = acc[c]*32768.0;
                    v = (v >= 0.0) ? floor(v + 0.5) : -floor(-v + 0.5);
                    if (v > 32767.0) { v = 32767.0; } else if (v < -32768.0) { v = -32768.0; }
                    o[c] = (ma_int16)v;
                }
            }
        }

        produced += 1;
        b->frac += b->stepNum;
        b->floorT += (ma_int64)b->stepInt;
        if (b->frac >= b->outRate) { b->frac -= b->outRate; b->floorT += 1; }
    }

done:
    *pFrameCountIn = consumed;
    *pFrameCountOut = produced;
    return MA_SUCCESS;
}

static ma_resampling_backend_vtable g_ma_ext_resampler_vtable =
{
    ma_ext_resampler_on_get_heap_size,
    ma_ext_resampler_on_init,
    ma_ext_resampler_on_uninit,
    ma_ext_resampler_on_process,
    ma_ext_resampler_on_set_rate,
    ma_ext_resampler_on_get_input_latency,
    ma_ext_resampler_on_get_output_latency,
    ma_ext_resampler_on_get_required_input_frame_count,
    ma_ext_resampler_on_get_expected_output_frame_count,
    ma_ext_resampler_on_reset
};

MA_API ma_resampling_backend_vtable* ma_ext_resampler_get_vtable(void) { return &g_ma_ext_resampler_vtable; }

#endif  /* ma_ext_resampler_c */
#endif  /* MA_EXT_RESAMPLER_IMPLEMENTATION */
