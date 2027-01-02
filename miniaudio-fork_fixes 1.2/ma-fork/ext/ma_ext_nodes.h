/*
ma_ext_nodes - extra node graph effects for miniaudio, built only on miniaudio's public node API.
Choice of public domain or MIT-0, same as miniaudio.

To use: include this header after miniaudio.h. In exactly one .c file:

    #define MA_EXT_NODES_IMPLEMENTATION
    #include "ma_ext_nodes.h"

Nodes:
    ma_ext_reverb_node    Freeverb-style algorithmic reverb. Any channel count. Zero latency.
    ma_ext_limiter_node   Look-ahead peak limiter with a hard ceiling guarantee. Latency = lookahead - 1 frames.
    ma_ext_binaural_node  Parametric binaural panner (spherical head model). Mono/multichannel in, stereo out. Latency 1 frame.
                          This is NOT a measured HRTF: it renders interaural time and level differences plus approximate
                          front/back and elevation cues. See the notes at the node declaration.

Real-time behavior: all memory is allocated in *_init() and released in *_uninit(). The process callbacks never
allocate, lock, or block. Parameters can be changed from any thread while the node is processing (atomic floats).
Both nodes keep processing after their input ends (MA_NODE_FLAG_CONTINUOUS_PROCESSING) so tails are not cut off.
Non-finite input samples (NaN/Inf) are replaced with silence so they can never poison the reverb feedback loops.
*/
#ifndef ma_ext_nodes_h
#define ma_ext_nodes_h

#ifdef __cplusplus
extern "C" {
#endif

/* Minimal lock-free float used for parameters. (miniaudio's own atomic float helpers are internal, so we do not rely on them.) */
typedef struct { volatile ma_uint32 bits; } ma_ext_atomic_float;

/* ------------------------------------------------------------------------------------------------------------ */
/* Reverb                                                                                                       */
/* ------------------------------------------------------------------------------------------------------------ */
typedef struct
{
    ma_node_config nodeConfig;
    ma_uint32 channels;
    ma_uint32 sampleRate;
    float roomSize;     /* 0..1. Longer tail as it approaches 1. Default 0.5. */
    float damping;      /* 0..1. High frequency absorption in the tail. Default 0.5. */
    float wet;          /* >= 0. Linear gain of the reverberated signal. 1.0 is the classic Freeverb default level. Default 0.3. */
    float dry;          /* >= 0. Linear gain of the unprocessed signal. Default 1.0. */
    float width;        /* 0..1. Stereo spread of the wet signal (channel pairs 0/1, 2/3, ...). Default 1.0. */
} ma_ext_reverb_node_config;

MA_API ma_ext_reverb_node_config ma_ext_reverb_node_config_init(ma_uint32 channels, ma_uint32 sampleRate);

typedef struct { float* pBuffer; ma_uint32 length; ma_uint32 index; float store; } ma_ext_reverb_comb;
typedef struct { float* pBuffer; ma_uint32 length; ma_uint32 index; }              ma_ext_reverb_allpass;

typedef struct
{
    ma_node_base baseNode;
    ma_uint32 channels;
    ma_uint32 sampleRate;
    ma_ext_atomic_float roomSize;
    ma_ext_atomic_float damping;
    ma_ext_atomic_float wet;
    ma_ext_atomic_float dry;
    ma_ext_atomic_float width;
    ma_ext_reverb_comb*    pCombs;       /* channels * 8 */
    ma_ext_reverb_allpass* pAllpasses;   /* channels * 4 */
    void* _pHeap;
} ma_ext_reverb_node;

MA_API ma_result ma_ext_reverb_node_init(ma_node_graph* pNodeGraph, const ma_ext_reverb_node_config* pConfig, const ma_allocation_callbacks* pAllocationCallbacks, ma_ext_reverb_node* pNode);
MA_API void      ma_ext_reverb_node_uninit(ma_ext_reverb_node* pNode, const ma_allocation_callbacks* pAllocationCallbacks);
MA_API void      ma_ext_reverb_node_set_room_size(ma_ext_reverb_node* pNode, float roomSize);
MA_API void      ma_ext_reverb_node_set_damping(ma_ext_reverb_node* pNode, float damping);
MA_API void      ma_ext_reverb_node_set_wet(ma_ext_reverb_node* pNode, float wet);
MA_API void      ma_ext_reverb_node_set_dry(ma_ext_reverb_node* pNode, float dry);
MA_API void      ma_ext_reverb_node_set_width(ma_ext_reverb_node* pNode, float width);

/* ------------------------------------------------------------------------------------------------------------ */
/* Limiter                                                                                                      */
/* ------------------------------------------------------------------------------------------------------------ */
typedef struct
{
    ma_node_config nodeConfig;
    ma_uint32 channels;
    ma_uint32 sampleRate;
    float threshold;     /* Linear peak ceiling, > 0. Output never exceeds this (see guarantee below). Default 0.95. */
    float lookaheadMs;   /* Attack/look-ahead time. Fixed at init. Default 5. */
    float releaseMs;     /* Time for the gain to recover from full reduction back to unity. Default 100. */
} ma_ext_limiter_node_config;

MA_API ma_ext_limiter_node_config ma_ext_limiter_node_config_init(ma_uint32 channels, ma_uint32 sampleRate);

typedef struct
{
    ma_node_base baseNode;
    ma_uint32 channels;
    ma_uint32 sampleRate;
    ma_uint32 lookaheadFrames;
    ma_ext_atomic_float threshold;
    ma_ext_atomic_float releaseMs;
    /* State (touched only by the processing thread). */
    float* pDelay;        /* channels * lookaheadFrames */
    float* pGainRing;     /* lookaheadFrames: window-minimum gains for the box smoother */
    float* pDequeVal;     /* lookaheadFrames + 1 */
    ma_uint32* pDequePos; /* lookaheadFrames + 1 */
    ma_uint32 dequeHead;
    ma_uint32 dequeCount;
    ma_uint32 delayIndex;
    ma_uint32 gainIndex;
    ma_uint32 counter;
    double gainSum;
    float gain;
    void* _pHeap;
} ma_ext_limiter_node;

/*
Guarantee: for a constant threshold, finite input, and after the first lookahead window, |output| <= threshold for
every channel and every frame. Channels are linked (one shared gain) so the stereo image is preserved.
Changing the threshold while processing is allowed, but the guarantee only holds for the new value once the
look-ahead window has passed.
*/
MA_API ma_result ma_ext_limiter_node_init(ma_node_graph* pNodeGraph, const ma_ext_limiter_node_config* pConfig, const ma_allocation_callbacks* pAllocationCallbacks, ma_ext_limiter_node* pNode);
MA_API void      ma_ext_limiter_node_uninit(ma_ext_limiter_node* pNode, const ma_allocation_callbacks* pAllocationCallbacks);
MA_API void      ma_ext_limiter_node_set_threshold(ma_ext_limiter_node* pNode, float threshold);
MA_API void      ma_ext_limiter_node_set_release_ms(ma_ext_limiter_node* pNode, float releaseMs);
MA_API ma_uint32 ma_ext_limiter_node_get_latency_frames(const ma_ext_limiter_node* pNode);

/* ------------------------------------------------------------------------------------------------------------ */
/* Binaural panner                                                                                              */
/* ------------------------------------------------------------------------------------------------------------ */
/*
Parametric model, not measured data:
  * Interaural time difference: Woodworth spherical head, delaying the far ear by (a/c)(|t| + sin|t|), t = lateral angle,
    with 3rd order Lagrange fractional delay. About 0.66 ms (31.5 frames at 48 kHz) for a source at 90 degrees.
  * Interaural level difference: per-ear head-shadow filter H(s) = (1 + alpha(g) s/(2 w0)) / (1 + s/(2 w0)), w0 = c/a, with
    alpha depending on the angle g between the source and that ear's axis (Brown and Duda, 1998). Unity gain at DC.
  * Elevation and front/back: a gentle pinna-notch whose frequency follows elevation and a high-frequency roll-off for sources
    behind the listener. These two cues are heuristics and much weaker than a measured HRTF.
Listener space: +x right, +y up, +z forward. Azimuth 0 = straight ahead, positive = towards the right ear.
Direction changes are smoothed (default 20 ms) so moving sources do not click. Distance attenuation is not part of this node
(use the engine's attenuation or a gain node). Input channels are averaged to mono before spatialization.
*/
typedef struct
{
    ma_node_config nodeConfig;
    ma_uint32 inputChannels;   /* >= 1. Averaged to mono. */
    ma_uint32 sampleRate;
    float azimuth;             /* Radians. Default 0. */
    float elevation;           /* Radians, -pi/2..pi/2. Default 0. */
    float headRadius;          /* Meters. Default 0.0875. */
    float smoothingMs;         /* Direction smoothing time constant. 0 disables. Default 20. */
    ma_bool32 enableHeadShadow;      /* Default true. */
    ma_bool32 enableElevationCue;    /* Default true. */
    ma_bool32 enableBackCue;         /* Default true. */
} ma_ext_binaural_node_config;

MA_API ma_ext_binaural_node_config ma_ext_binaural_node_config_init(ma_uint32 inputChannels, ma_uint32 sampleRate);

typedef struct { float b0, b1, a1, z; } ma_ext_binaural_shadow;
typedef struct { float b0, b1, b2, a1, a2, z1, z2; } ma_ext_binaural_biquad;

typedef struct
{
    ma_node_base baseNode;
    ma_uint32 inputChannels;
    ma_uint32 sampleRate;
    ma_bool32 enableHeadShadow, enableElevationCue, enableBackCue;
    float headRadius;
    float smoothAlpha;                 /* Per 16-frame control step. */
    /* Written by any thread (sequence-locked), read by the audio thread. */
    ma_ext_atomic_float dirX, dirY, dirZ;
    volatile ma_uint32 dirSeq;
    /* Audio thread state. */
    float targetX, targetY, targetZ;
    float smoothX, smoothY, smoothZ;
    ma_uint32 ctrlCounter;
    float delayNow[2], delayStep[2], delayTarget[2];   /* In frames, 0 = left, 1 = right. */
    float* pRing; ma_uint32 ringLen, ringPos;
    ma_ext_binaural_shadow shadow[2];
    ma_ext_binaural_biquad notch;
    float backZ, backK, backG;
    void* _pHeap;
} ma_ext_binaural_node;

MA_API ma_result ma_ext_binaural_node_init(ma_node_graph* pNodeGraph, const ma_ext_binaural_node_config* pConfig, const ma_allocation_callbacks* pAllocationCallbacks, ma_ext_binaural_node* pNode);
MA_API void      ma_ext_binaural_node_uninit(ma_ext_binaural_node* pNode, const ma_allocation_callbacks* pAllocationCallbacks);
MA_API void      ma_ext_binaural_node_set_direction(ma_ext_binaural_node* pNode, float azimuthRadians, float elevationRadians);
MA_API void      ma_ext_binaural_node_set_direction_vector(ma_ext_binaural_node* pNode, float x, float y, float z);   /* Need not be normalized; (0,0,0) is ignored. */
MA_API ma_uint32 ma_ext_binaural_node_get_latency_frames(const ma_ext_binaural_node* pNode);

/* Convenience: direction (and distance) of a source relative to a listener, ready for set_direction(). Vectors have 3 floats.
Assumes a right-handed world like miniaudio's (forward = -z, up = +y by default): right = forward x up. */
MA_API void ma_ext_binaural_direction_from_positions(const float* pListenerPos, const float* pListenerForward, const float* pListenerUp, const float* pSourcePos, float* pAzimuth, float* pElevation, float* pDistance);

#ifdef __cplusplus
}
#endif
#endif  /* ma_ext_nodes_h */


/* ============================================================================================================ */
#if defined(MA_EXT_NODES_IMPLEMENTATION)
#ifndef ma_ext_nodes_c
#define ma_ext_nodes_c

#include <math.h>
#include <string.h>
#if defined(_MSC_VER)
    #include <intrin.h>
#endif

static MA_INLINE void ma_ext_atomic_float_set(ma_ext_atomic_float* p, float v)
{
    ma_uint32 u; memcpy(&u, &v, sizeof(u));
#if defined(_MSC_VER)
    _InterlockedExchange((volatile long*)&p->bits, (long)u);
#elif defined(__GNUC__) || defined(__clang__)
    __atomic_store_n(&p->bits, u, __ATOMIC_RELAXED);
#else
    p->bits = u;
#endif
}

static MA_INLINE float ma_ext_atomic_float_get(ma_ext_atomic_float* p)
{
    ma_uint32 u; float v;
#if defined(_MSC_VER)
    u = (ma_uint32)_InterlockedCompareExchange((volatile long*)&p->bits, 0, 0);
#elif defined(__GNUC__) || defined(__clang__)
    u = __atomic_load_n(&p->bits, __ATOMIC_RELAXED);
#else
    u = p->bits;
#endif
    memcpy(&v, &u, sizeof(v));
    return v;
}

static float ma_ext__clampf(float x, float lo, float hi) { return (x < lo) ? lo : ((x > hi) ? hi : x); }

/* ---------------------------------------- Reverb ---------------------------------------- */
#define MA_EXT_REVERB_COMBS     8
#define MA_EXT_REVERB_ALLPASSES 4
#define MA_EXT_REVERB_SPREAD    23      /* Per-channel-parity offset (in frames at 44.1kHz) that decorrelates left from right. */

static const ma_uint32 g_ma_ext_reverb_comb_tunings[MA_EXT_REVERB_COMBS]         = { 1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617 };
static const ma_uint32 g_ma_ext_reverb_allpass_tunings[MA_EXT_REVERB_ALLPASSES]  = { 556, 441, 341, 225 };

static ma_uint32 ma_ext_reverb_scaled_length(ma_uint32 tuning, ma_uint32 channel, ma_uint32 sampleRate)
{
    ma_uint32 t = tuning + ((channel & 1) ? MA_EXT_REVERB_SPREAD : 0);
    ma_uint32 len = (ma_uint32)(((double)t * (double)sampleRate / 44100.0) + 0.5);
    return (len < 1) ? 1 : len;
}

MA_API ma_ext_reverb_node_config ma_ext_reverb_node_config_init(ma_uint32 channels, ma_uint32 sampleRate)
{
    ma_ext_reverb_node_config config;
    memset(&config, 0, sizeof(config));
    config.nodeConfig = ma_node_config_init();
    config.channels   = channels;
    config.sampleRate = sampleRate;
    config.roomSize   = 0.5f;
    config.damping    = 0.5f;
    config.wet        = 0.3f;
    config.dry        = 1.0f;
    config.width      = 1.0f;
    return config;
}

static void ma_ext_reverb_node_process(ma_node* pNode, const float** ppFramesIn, ma_uint32* pFrameCountIn, float** ppFramesOut, ma_uint32* pFrameCountOut)
{
    ma_ext_reverb_node* p = (ma_ext_reverb_node*)pNode;
    const ma_uint32 ch = p->channels;
    const ma_uint32 frames = *pFrameCountOut;
    const float* pIn = ppFramesIn[0];
    float* pOut = ppFramesOut[0];
    float feedback, damp1, damp2, wet, dry, wet1, wet2, width, inGain;
    float rev[MA_MAX_CHANNELS];
    float dryIn[MA_MAX_CHANNELS];
    ma_uint32 pairedChannels = ch & ~(ma_uint32)1;
    ma_uint32 i, c, k;

    (void)pFrameCountIn;

    feedback = ma_ext__clampf(ma_ext_atomic_float_get(&p->roomSize), 0.0f, 1.0f) * 0.28f + 0.7f;
    damp1    = ma_ext__clampf(ma_ext_atomic_float_get(&p->damping),  0.0f, 1.0f) * 0.4f;
    damp2    = 1.0f - damp1;
    wet      = ma_ext__clampf(ma_ext_atomic_float_get(&p->wet), 0.0f, 4.0f);
    dry      = ma_ext__clampf(ma_ext_atomic_float_get(&p->dry), 0.0f, 4.0f);
    width    = ma_ext__clampf(ma_ext_atomic_float_get(&p->width), 0.0f, 1.0f);
    wet1     = wet * (width * 0.5f + 0.5f);
    wet2     = wet * ((1.0f - width) * 0.5f);
    inGain   = 0.03f / (float)ch;   /* For stereo this is the classic (L+R) * 0.015. */

    for (i = 0; i < frames; i += 1) {
        float in = 0.0f;
        for (c = 0; c < ch; c += 1) {
            float x = pIn[i*ch + c];
            if (!(fabsf(x) < 1e18f)) { x = 0.0f; }   /* Also catches NaN. */
            dryIn[c] = x;
            in += x;
        }
        in *= inGain;

        for (c = 0; c < ch; c += 1) {
            ma_ext_reverb_comb*    pCombs = p->pCombs + c*MA_EXT_REVERB_COMBS;
            ma_ext_reverb_allpass* pAps   = p->pAllpasses + c*MA_EXT_REVERB_ALLPASSES;
            float acc = 0.0f;

            for (k = 0; k < MA_EXT_REVERB_COMBS; k += 1) {
                ma_ext_reverb_comb* pC = &pCombs[k];
                float out = pC->pBuffer[pC->index];
                float store = out*damp2 + pC->store*damp1;
                if (fabsf(store) < 1e-18f) { store = 0.0f; }   /* Flush denormals. */
                pC->store = store;
                pC->pBuffer[pC->index] = in + store*feedback;
                pC->index += 1; if (pC->index >= pC->length) { pC->index = 0; }
                acc += out;
            }
            for (k = 0; k < MA_EXT_REVERB_ALLPASSES; k += 1) {
                ma_ext_reverb_allpass* pA = &pAps[k];
                float bufout = pA->pBuffer[pA->index];
                float w = acc + bufout*0.5f;
                if (fabsf(w) < 1e-18f) { w = 0.0f; }
                pA->pBuffer[pA->index] = w;
                pA->index += 1; if (pA->index >= pA->length) { pA->index = 0; }
                acc = bufout - acc;
            }
            rev[c] = acc;
        }

        for (c = 0; c < ch; c += 1) {
            float w;
            if (c < pairedChannels) { w = rev[c]*wet1 + rev[c ^ 1]*wet2; }
            else                    { w = rev[c]*wet;  }   /* Unpaired channel: wet1 + wet2 == wet. */
            pOut[i*ch + c] = dryIn[c]*dry + w;
        }
    }
}

static ma_node_vtable g_ma_ext_reverb_node_vtable =
{
    ma_ext_reverb_node_process,
    NULL,
    1, 1,
    MA_NODE_FLAG_CONTINUOUS_PROCESSING
};

MA_API ma_result ma_ext_reverb_node_init(ma_node_graph* pNodeGraph, const ma_ext_reverb_node_config* pConfig, const ma_allocation_callbacks* pAllocationCallbacks, ma_ext_reverb_node* pNode)
{
    ma_result result;
    ma_node_config baseConfig;
    size_t structBytes, floatCount = 0, total;
    ma_uint32 c, k;
    float* pFloats;
    ma_uint32 channels;

    if (pNode == NULL) { return MA_INVALID_ARGS; }
    memset(pNode, 0, sizeof(*pNode));
    if (pConfig == NULL || pConfig->channels == 0 || pConfig->channels > MA_MAX_CHANNELS || pConfig->sampleRate == 0) { return MA_INVALID_ARGS; }
    channels = pConfig->channels;

    structBytes = sizeof(ma_ext_reverb_comb)*MA_EXT_REVERB_COMBS*channels + sizeof(ma_ext_reverb_allpass)*MA_EXT_REVERB_ALLPASSES*channels;
    structBytes = (structBytes + 15) & ~(size_t)15;
    for (c = 0; c < channels; c += 1) {
        for (k = 0; k < MA_EXT_REVERB_COMBS; k += 1)     { floatCount += ma_ext_reverb_scaled_length(g_ma_ext_reverb_comb_tunings[k], c, pConfig->sampleRate); }
        for (k = 0; k < MA_EXT_REVERB_ALLPASSES; k += 1) { floatCount += ma_ext_reverb_scaled_length(g_ma_ext_reverb_allpass_tunings[k], c, pConfig->sampleRate); }
    }
    total = structBytes + floatCount*sizeof(float);

    pNode->_pHeap = ma_malloc(total, pAllocationCallbacks);
    if (pNode->_pHeap == NULL) { return MA_OUT_OF_MEMORY; }
    memset(pNode->_pHeap, 0, total);

    pNode->pCombs     = (ma_ext_reverb_comb*)pNode->_pHeap;
    pNode->pAllpasses = (ma_ext_reverb_allpass*)(pNode->pCombs + MA_EXT_REVERB_COMBS*channels);
    pFloats = (float*)((char*)pNode->_pHeap + structBytes);
    for (c = 0; c < channels; c += 1) {
        for (k = 0; k < MA_EXT_REVERB_COMBS; k += 1) {
            ma_ext_reverb_comb* pC = &pNode->pCombs[c*MA_EXT_REVERB_COMBS + k];
            pC->length = ma_ext_reverb_scaled_length(g_ma_ext_reverb_comb_tunings[k], c, pConfig->sampleRate);
            pC->pBuffer = pFloats; pFloats += pC->length;
        }
        for (k = 0; k < MA_EXT_REVERB_ALLPASSES; k += 1) {
            ma_ext_reverb_allpass* pA = &pNode->pAllpasses[c*MA_EXT_REVERB_ALLPASSES + k];
            pA->length = ma_ext_reverb_scaled_length(g_ma_ext_reverb_allpass_tunings[k], c, pConfig->sampleRate);
            pA->pBuffer = pFloats; pFloats += pA->length;
        }
    }

    pNode->channels   = channels;
    pNode->sampleRate = pConfig->sampleRate;
    ma_ext_atomic_float_set(&pNode->roomSize, pConfig->roomSize);
    ma_ext_atomic_float_set(&pNode->damping,  pConfig->damping);
    ma_ext_atomic_float_set(&pNode->wet,      pConfig->wet);
    ma_ext_atomic_float_set(&pNode->dry,      pConfig->dry);
    ma_ext_atomic_float_set(&pNode->width,    pConfig->width);

    baseConfig = pConfig->nodeConfig;
    baseConfig.vtable          = &g_ma_ext_reverb_node_vtable;
    baseConfig.pInputChannels  = &pConfig->channels;
    baseConfig.pOutputChannels = &pConfig->channels;

    result = ma_node_init(pNodeGraph, &baseConfig, pAllocationCallbacks, &pNode->baseNode);
    if (result != MA_SUCCESS) {
        ma_free(pNode->_pHeap, pAllocationCallbacks);
        pNode->_pHeap = NULL;
        return result;
    }
    return MA_SUCCESS;
}

MA_API void ma_ext_reverb_node_uninit(ma_ext_reverb_node* pNode, const ma_allocation_callbacks* pAllocationCallbacks)
{
    if (pNode == NULL) { return; }
    ma_node_uninit(pNode, pAllocationCallbacks);   /* The base node is always uninitialized first. */
    ma_free(pNode->_pHeap, pAllocationCallbacks);
    pNode->_pHeap = NULL;
}

MA_API void ma_ext_reverb_node_set_room_size(ma_ext_reverb_node* pNode, float v) { if (pNode != NULL) { ma_ext_atomic_float_set(&pNode->roomSize, v); } }
MA_API void ma_ext_reverb_node_set_damping(ma_ext_reverb_node* pNode, float v)   { if (pNode != NULL) { ma_ext_atomic_float_set(&pNode->damping,  v); } }
MA_API void ma_ext_reverb_node_set_wet(ma_ext_reverb_node* pNode, float v)       { if (pNode != NULL) { ma_ext_atomic_float_set(&pNode->wet,      v); } }
MA_API void ma_ext_reverb_node_set_dry(ma_ext_reverb_node* pNode, float v)       { if (pNode != NULL) { ma_ext_atomic_float_set(&pNode->dry,      v); } }
MA_API void ma_ext_reverb_node_set_width(ma_ext_reverb_node* pNode, float v)     { if (pNode != NULL) { ma_ext_atomic_float_set(&pNode->width,    v); } }

/* ---------------------------------------- Limiter ---------------------------------------- */
MA_API ma_ext_limiter_node_config ma_ext_limiter_node_config_init(ma_uint32 channels, ma_uint32 sampleRate)
{
    ma_ext_limiter_node_config config;
    memset(&config, 0, sizeof(config));
    config.nodeConfig  = ma_node_config_init();
    config.channels    = channels;
    config.sampleRate  = sampleRate;
    config.threshold   = 0.95f;
    config.lookaheadMs = 5.0f;
    config.releaseMs   = 100.0f;
    return config;
}

/*
Algorithm. g_req[n] = min(1, threshold / max_c|x_c[n]|). m[n] = minimum of g_req over the last L frames (monotonic
deque, O(1) amortized). The applied gain is the average of m over the last L frames (box smoother, a ramp of L frames).
The output at time n is x[n-L+1] * gain[n]. Every m[j] with j in [n-L+1, n] covers frame d = n-L+1 in its window, so
the smoothed gain is <= g_req[d], hence |output| <= threshold. Release is then slowed by capping how fast the gain may
rise; capping can only lower the gain, so the guarantee is preserved.
*/
static void ma_ext_limiter_node_process(ma_node* pNode, const float** ppFramesIn, ma_uint32* pFrameCountIn, float** ppFramesOut, ma_uint32* pFrameCountOut)
{
    ma_ext_limiter_node* p = (ma_ext_limiter_node*)pNode;
    const ma_uint32 ch = p->channels;
    const ma_uint32 L = p->lookaheadFrames;
    const ma_uint32 cap = L + 1;
    const ma_uint32 frames = *pFrameCountOut;
    const float* pIn = ppFramesIn[0];
    float* pOut = ppFramesOut[0];
    float thr = ma_ext__clampf(ma_ext_atomic_float_get(&p->threshold), 1e-6f, 1e6f) * 0.99999f;
    float releaseMs = ma_ext__clampf(ma_ext_atomic_float_get(&p->releaseMs), 0.1f, 60000.0f);
    float relStep = 1.0f / (releaseMs * 0.001f * (float)p->sampleRate);
    float tmp[MA_MAX_CHANNELS];
    ma_uint32 i, c;

    (void)pFrameCountIn;

    for (i = 0; i < frames; i += 1) {
        float peak = 0.0f, greq, m, s, g;
        ma_uint32 readIndex;

        for (c = 0; c < ch; c += 1) {
            float x = pIn[i*ch + c];
            float ax;
            if (!(fabsf(x) < 1e18f)) { x = 0.0f; }
            tmp[c] = x;
            ax = fabsf(x);
            if (ax > peak) { peak = ax; }
        }
        greq = (peak > thr) ? (thr / peak) : 1.0f;

        /* Sliding window minimum over the last L frames. */
        while (p->dequeCount > 0 && p->pDequeVal[(p->dequeHead + p->dequeCount - 1) % cap] >= greq) { p->dequeCount -= 1; }
        {
            ma_uint32 back = (p->dequeHead + p->dequeCount) % cap;
            p->pDequeVal[back] = greq;
            p->pDequePos[back] = p->counter;
            p->dequeCount += 1;
        }
        while ((ma_uint32)(p->counter - p->pDequePos[p->dequeHead]) >= L) { p->dequeHead = (p->dequeHead + 1) % cap; p->dequeCount -= 1; }
        m = p->pDequeVal[p->dequeHead];

        /* Box smoother over the last L window-minimums. */
        p->gainSum += (double)m - (double)p->pGainRing[p->gainIndex];
        p->pGainRing[p->gainIndex] = m;
        p->gainIndex += 1; if (p->gainIndex >= L) { p->gainIndex = 0; }
        if ((p->counter & 0xFFFF) == 0xFFFF) {   /* Periodically resynchronize to stop floating point drift from accumulating. */
            double sum = 0; ma_uint32 j;
            for (j = 0; j < L; j += 1) { sum += (double)p->pGainRing[j]; }
            p->gainSum = sum;
        }
        s = (float)(p->gainSum / (double)L);
        if (s > 1.0f) { s = 1.0f; }

        g = p->gain + relStep;          /* Release: the gain may only rise this fast. Never raises it above s. */
        if (s < g) { g = s; }
        p->gain = g;

        /* Delay line: write the newest frame, read the oldest (L-1 frames old). */
        for (c = 0; c < ch; c += 1) { p->pDelay[c*L + p->delayIndex] = tmp[c]; }
        readIndex = p->delayIndex + 1; if (readIndex >= L) { readIndex = 0; }
        for (c = 0; c < ch; c += 1) { pOut[i*ch + c] = p->pDelay[c*L + readIndex] * g; }
        p->delayIndex = readIndex;

        p->counter += 1;
    }
}

static ma_node_vtable g_ma_ext_limiter_node_vtable =
{
    ma_ext_limiter_node_process,
    NULL,
    1, 1,
    MA_NODE_FLAG_CONTINUOUS_PROCESSING
};

MA_API ma_result ma_ext_limiter_node_init(ma_node_graph* pNodeGraph, const ma_ext_limiter_node_config* pConfig, const ma_allocation_callbacks* pAllocationCallbacks, ma_ext_limiter_node* pNode)
{
    ma_result result;
    ma_node_config baseConfig;
    ma_uint32 L, channels, j;
    size_t floatCount, u32Count, total;
    char* pCursor;

    if (pNode == NULL) { return MA_INVALID_ARGS; }
    memset(pNode, 0, sizeof(*pNode));
    if (pConfig == NULL || pConfig->channels == 0 || pConfig->channels > MA_MAX_CHANNELS || pConfig->sampleRate == 0 || !(pConfig->threshold > 0.0f)) { return MA_INVALID_ARGS; }
    channels = pConfig->channels;

    L = (ma_uint32)(((double)ma_ext__clampf(pConfig->lookaheadMs, 0.0f, 1000.0f) * (double)pConfig->sampleRate / 1000.0) + 0.5);
    if (L < 1) { L = 1; }

    floatCount = (size_t)channels*L + L + (L + 1);
    u32Count   = (size_t)L + 1;
    total      = floatCount*sizeof(float) + u32Count*sizeof(ma_uint32);

    pNode->_pHeap = ma_malloc(total, pAllocationCallbacks);
    if (pNode->_pHeap == NULL) { return MA_OUT_OF_MEMORY; }
    memset(pNode->_pHeap, 0, total);

    pCursor = (char*)pNode->_pHeap;
    pNode->pDelay    = (float*)pCursor;      pCursor += (size_t)channels*L*sizeof(float);
    pNode->pGainRing = (float*)pCursor;      pCursor += (size_t)L*sizeof(float);
    pNode->pDequeVal = (float*)pCursor;      pCursor += (size_t)(L + 1)*sizeof(float);
    pNode->pDequePos = (ma_uint32*)pCursor;

    for (j = 0; j < L; j += 1) { pNode->pGainRing[j] = 1.0f; }
    pNode->gainSum = (double)L;
    pNode->gain    = 1.0f;

    pNode->channels = channels;
    pNode->sampleRate = pConfig->sampleRate;
    pNode->lookaheadFrames = L;
    ma_ext_atomic_float_set(&pNode->threshold, pConfig->threshold);
    ma_ext_atomic_float_set(&pNode->releaseMs, pConfig->releaseMs);

    baseConfig = pConfig->nodeConfig;
    baseConfig.vtable          = &g_ma_ext_limiter_node_vtable;
    baseConfig.pInputChannels  = &pConfig->channels;
    baseConfig.pOutputChannels = &pConfig->channels;

    result = ma_node_init(pNodeGraph, &baseConfig, pAllocationCallbacks, &pNode->baseNode);
    if (result != MA_SUCCESS) {
        ma_free(pNode->_pHeap, pAllocationCallbacks);
        pNode->_pHeap = NULL;
        return result;
    }
    return MA_SUCCESS;
}

MA_API void ma_ext_limiter_node_uninit(ma_ext_limiter_node* pNode, const ma_allocation_callbacks* pAllocationCallbacks)
{
    if (pNode == NULL) { return; }
    ma_node_uninit(pNode, pAllocationCallbacks);
    ma_free(pNode->_pHeap, pAllocationCallbacks);
    pNode->_pHeap = NULL;
}

MA_API void ma_ext_limiter_node_set_threshold(ma_ext_limiter_node* pNode, float v)  { if (pNode != NULL) { ma_ext_atomic_float_set(&pNode->threshold, v); } }
MA_API void ma_ext_limiter_node_set_release_ms(ma_ext_limiter_node* pNode, float v) { if (pNode != NULL) { ma_ext_atomic_float_set(&pNode->releaseMs, v); } }
MA_API ma_uint32 ma_ext_limiter_node_get_latency_frames(const ma_ext_limiter_node* pNode) { return (pNode == NULL) ? 0 : pNode->lookaheadFrames - 1; }

/* ---------------------------------------- Binaural ---------------------------------------- */
#define MA_EXT_BINAURAL_CTRL 16          /* Control-rate update interval in frames. */
#define MA_EXT_BINAURAL_BASE_DELAY 2.0f  /* Smallest delay the 4-tap interpolator can render. A delay of N counts the newest frame as 1, so this is 1 frame of latency. */
#define MA_EXT_PI 3.14159265358979323846

static MA_INLINE ma_uint32 ma_ext_nodes__load_u32(volatile ma_uint32* p)
{
#if defined(_MSC_VER)
    return (ma_uint32)_InterlockedCompareExchange((volatile long*)p, 0, 0);
#elif defined(__GNUC__) || defined(__clang__)
    return __atomic_load_n(p, __ATOMIC_ACQUIRE);
#else
    return *p;
#endif
}
static MA_INLINE void ma_ext_nodes__store_u32(volatile ma_uint32* p, ma_uint32 v)
{
#if defined(_MSC_VER)
    _InterlockedExchange((volatile long*)p, (long)v);
#elif defined(__GNUC__) || defined(__clang__)
    __atomic_store_n(p, v, __ATOMIC_RELEASE);
#else
    *p = v;
#endif
}

MA_API ma_ext_binaural_node_config ma_ext_binaural_node_config_init(ma_uint32 inputChannels, ma_uint32 sampleRate)
{
    ma_ext_binaural_node_config c;
    memset(&c, 0, sizeof(c));
    c.nodeConfig = ma_node_config_init();
    c.inputChannels = inputChannels; c.sampleRate = sampleRate;
    c.azimuth = 0.0f; c.elevation = 0.0f; c.headRadius = 0.0875f; c.smoothingMs = 20.0f;
    c.enableHeadShadow = MA_TRUE; c.enableElevationCue = MA_TRUE; c.enableBackCue = MA_TRUE;
    return c;
}

static void ma_ext_binaural__publish(ma_ext_binaural_node* p, float x, float y, float z)
{
    ma_uint32 seq = p->dirSeq;
    ma_ext_nodes__store_u32(&p->dirSeq, seq + 1);          /* Odd: write in progress. */
    ma_ext_atomic_float_set(&p->dirX, x); ma_ext_atomic_float_set(&p->dirY, y); ma_ext_atomic_float_set(&p->dirZ, z);
    ma_ext_nodes__store_u32(&p->dirSeq, seq + 2);          /* Even: stable. */
}

MA_API void ma_ext_binaural_node_set_direction_vector(ma_ext_binaural_node* pNode, float x, float y, float z)
{
    double len;
    if (pNode == NULL) { return; }
    if (!(fabsf(x) < 1e18f && fabsf(y) < 1e18f && fabsf(z) < 1e18f)) { return; }
    len = sqrt((double)x*x + (double)y*y + (double)z*z);
    if (len < 1e-9) { return; }
    ma_ext_binaural__publish(pNode, (float)(x/len), (float)(y/len), (float)(z/len));
}

MA_API void ma_ext_binaural_node_set_direction(ma_ext_binaural_node* pNode, float az, float el)
{
    ma_ext_binaural_node_set_direction_vector(pNode, sinf(az)*cosf(el), sinf(el), cosf(az)*cosf(el));
}

MA_API void ma_ext_binaural_direction_from_positions(const float* pL, const float* pF, const float* pU, const float* pS, float* pAz, float* pEl, float* pDist)
{
    /* Right-handed world (miniaudio's convention: a listener looks down -z by default): right = forward x up. */
    double d[3], f[3], u[3], r[3], fl, ul, dl, dot, x, y, z;
    int i;
    for (i = 0; i < 3; i++) { d[i] = (double)pS[i] - (double)pL[i]; f[i] = pF[i]; u[i] = pU[i]; }
    dl = sqrt(d[0]*d[0] + d[1]*d[1] + d[2]*d[2]);
    if (pDist != NULL) { *pDist = (float)dl; }
    fl = sqrt(f[0]*f[0] + f[1]*f[1] + f[2]*f[2]);
    if (fl < 1e-9 || dl < 1e-9) { if (pAz) *pAz = 0.0f; if (pEl) *pEl = 0.0f; return; }
    for (i = 0; i < 3; i++) { f[i] /= fl; }
    dot = u[0]*f[0] + u[1]*f[1] + u[2]*f[2];
    for (i = 0; i < 3; i++) { u[i] -= dot*f[i]; }                 /* Make up perpendicular to forward. */
    ul = sqrt(u[0]*u[0] + u[1]*u[1] + u[2]*u[2]);
    if (ul < 1e-9) { if (pAz) *pAz = 0.0f; if (pEl) *pEl = 0.0f; return; }
    for (i = 0; i < 3; i++) { u[i] /= ul; }
    r[0] = f[1]*u[2] - f[2]*u[1]; r[1] = f[2]*u[0] - f[0]*u[2]; r[2] = f[0]*u[1] - f[1]*u[0];
    x = (d[0]*r[0] + d[1]*r[1] + d[2]*r[2]) / dl; y = (d[0]*u[0] + d[1]*u[1] + d[2]*u[2]) / dl; z = (d[0]*f[0] + d[1]*f[1] + d[2]*f[2]) / dl;
    if (pAz) { *pAz = (float)atan2(x, z); }
    if (pEl) { *pEl = (float)asin(y > 1.0 ? 1.0 : (y < -1.0 ? -1.0 : y)); }
}

static void ma_ext_binaural__control_update(ma_ext_binaural_node* p)
{
    const float sr = (float)p->sampleRate;
    float sx, sy, sz, len, ey;
    int ear;

    /* Pick up a new target direction if a consistent one is available. */
    {
        ma_uint32 s1 = ma_ext_nodes__load_u32(&p->dirSeq);
        if ((s1 & 1) == 0) {
            float x = ma_ext_atomic_float_get(&p->dirX), y = ma_ext_atomic_float_get(&p->dirY), z = ma_ext_atomic_float_get(&p->dirZ);
            if (ma_ext_nodes__load_u32(&p->dirSeq) == s1) { p->targetX = x; p->targetY = y; p->targetZ = z; }
        }
    }

    /*
    Smooth along the great circle (slerp) so the direction always moves at a bounded angular speed. Linearly interpolating
    the vector instead passes through zero when the source jumps to the opposite side, and normalizing a near-zero vector
    makes the direction snap, which was audible as a click. For exactly opposite directions the path is chosen to rotate
    about the vertical axis.
    */
    {
        const float a = p->smoothAlpha;
        float dot = p->smoothX*p->targetX + p->smoothY*p->targetY + p->smoothZ*p->targetZ;
        dot = ma_ext__clampf(dot, -1.0f, 1.0f);
        if (a >= 1.0f || dot > 0.999999f) {
            p->smoothX = p->targetX; p->smoothY = p->targetY; p->smoothZ = p->targetZ;
        } else if (dot < -0.999999f) {
            float ax = 0.0f, ay = 1.0f, az = 0.0f, px, py, pz, pl, phi = a * (float)MA_EXT_PI, c, sn;
            if (fabsf(p->smoothY) > 0.99f) { ax = 1.0f; ay = 0.0f; }
            px = ay*p->smoothZ - az*p->smoothY; py = az*p->smoothX - ax*p->smoothZ; pz = ax*p->smoothY - ay*p->smoothX;
            pl = sqrtf(px*px + py*py + pz*pz); px /= pl; py /= pl; pz /= pl;
            c = cosf(phi); sn = sinf(phi);
            p->smoothX = c*p->smoothX + sn*px; p->smoothY = c*p->smoothY + sn*py; p->smoothZ = c*p->smoothZ + sn*pz;
        } else {
            float theta = acosf(dot), st = sinf(theta), w0 = sinf((1.0f - a)*theta)/st, w1 = sinf(a*theta)/st;
            p->smoothX = w0*p->smoothX + w1*p->targetX; p->smoothY = w0*p->smoothY + w1*p->targetY; p->smoothZ = w0*p->smoothZ + w1*p->targetZ;
        }
        sx = p->smoothX; sy = p->smoothY; sz = p->smoothZ;
        len = sqrtf(sx*sx + sy*sy + sz*sz);
        if (len > 1e-6f) { sx /= len; sy /= len; sz /= len; } else { sx = 0.0f; sy = 0.0f; sz = 1.0f; }
        p->smoothX = sx; p->smoothY = sy; p->smoothZ = sz;   /* Keep the state exactly unit length. */
    }

    /* Interaural time difference (Woodworth). Only the far ear is delayed. */
    {
        float theta = asinf(ma_ext__clampf(sx, -1.0f, 1.0f)), at = fabsf(theta);
        float itdFrames = (p->headRadius / 343.0f) * (at + sinf(at)) * sr;
        p->delayTarget[0] = MA_EXT_BINAURAL_BASE_DELAY + ((sx > 0.0f) ? itdFrames : 0.0f);
        p->delayTarget[1] = MA_EXT_BINAURAL_BASE_DELAY + ((sx < 0.0f) ? itdFrames : 0.0f);
        for (ear = 0; ear < 2; ear++) { p->delayStep[ear] = (p->delayTarget[ear] - p->delayNow[ear]) / (float)MA_EXT_BINAURAL_CTRL; }
    }

    /* Head shadow: ear axes at +-100 degrees azimuth. */
    {
        const float earAz = (float)(100.0*MA_EXT_PI/180.0);
        const float tau = p->headRadius / 343.0f * 0.5f;            /* 1/(2 w0), w0 = c/a. */
        const float K = 2.0f * sr, tauK = tau * K;
        float axisX[2], axisZ[2];
        axisX[0] = -sinf(earAz); axisX[1] = sinf(earAz); axisZ[0] = cosf(earAz); axisZ[1] = cosf(earAz);
        for (ear = 0; ear < 2; ear++) {
            float alpha = 1.0f;
            if (p->enableHeadShadow) {
                float g = acosf(ma_ext__clampf(sx*axisX[ear] + sz*axisZ[ear], -1.0f, 1.0f)) * (float)(180.0/MA_EXT_PI);
                alpha = 1.05f + 0.95f * cosf(g / 150.0f * (float)MA_EXT_PI);   /* alpha_min = 0.1, theta_min = 150 degrees. */
            }
            {
                float a0 = 1.0f + tauK;
                p->shadow[ear].b0 = (1.0f + alpha*tauK) / a0;
                p->shadow[ear].b1 = (1.0f - alpha*tauK) / a0;
                p->shadow[ear].a1 = (1.0f - tauK) / a0;
            }
        }
    }

    /* Rear high-frequency roll-off: blend towards a one-pole low-pass (about 4.5 kHz) behind the listener. */
    ey = asinf(ma_ext__clampf(sy, -1.0f, 1.0f));
    p->backK = p->enableBackCue ? 0.4f * ma_ext__clampf(-sz, 0.0f, 1.0f) : 0.0f;
    p->backG = 1.0f - expf(-2.0f*(float)MA_EXT_PI*4500.0f/sr);

    /* Elevation: peaking notch whose centre follows elevation, strongest for frontal, elevated or lowered sources. */
    {
        float depthDb = p->enableElevationCue ? -9.0f * ma_ext__clampf(fabsf(ey)/(float)(MA_EXT_PI/3.0), 0.0f, 1.0f) * ma_ext__clampf(sz*0.5f + 0.5f, 0.0f, 1.0f) : 0.0f;
        float fn = 8000.0f * powf(2.0f, 0.4f*ey/(float)(MA_EXT_PI/2.0));
        float A = powf(10.0f, depthDb/40.0f), w0, al, c, a0;
        if (fn > 0.45f*sr) { fn = 0.45f*sr; }
        w0 = 2.0f*(float)MA_EXT_PI*fn/sr; al = sinf(w0)/(2.0f*2.5f); c = cosf(w0);
        a0 = 1.0f + al/A;
        p->notch.b0 = (1.0f + al*A)/a0; p->notch.b1 = (-2.0f*c)/a0; p->notch.b2 = (1.0f - al*A)/a0;
        p->notch.a1 = (-2.0f*c)/a0;     p->notch.a2 = (1.0f - al/A)/a0;
    }
}

static MA_INLINE float ma_ext_binaural__read_delayed(const ma_ext_binaural_node* p, float delay)
{
    /* The newest written frame is at ringPos - 1 (delay 1 would return it). Position of the wanted sample = (ringPos-1) - (delay-1). */
    float pos = (float)p->ringPos - delay;
    ma_int32 i0 = (ma_int32)floorf(pos);
    float t = pos - (float)i0;
    const ma_uint32 N = p->ringLen;
    float ym1 = p->pRing[(ma_uint32)((i0 - 1) + (ma_int32)(4*N)) % N];
    float y0  = p->pRing[(ma_uint32)((i0    ) + (ma_int32)(4*N)) % N];
    float y1  = p->pRing[(ma_uint32)((i0 + 1) + (ma_int32)(4*N)) % N];
    float y2  = p->pRing[(ma_uint32)((i0 + 2) + (ma_int32)(4*N)) % N];
    float cm1 = -t*(t - 1.0f)*(t - 2.0f) * (1.0f/6.0f);
    float c0  = (t + 1.0f)*(t - 1.0f)*(t - 2.0f) * 0.5f;
    float c1  = -(t + 1.0f)*t*(t - 2.0f) * 0.5f;
    float c2  = (t + 1.0f)*t*(t - 1.0f) * (1.0f/6.0f);
    return cm1*ym1 + c0*y0 + c1*y1 + c2*y2;
}

static void ma_ext_binaural_node_process(ma_node* pNode, const float** ppFramesIn, ma_uint32* pFrameCountIn, float** ppFramesOut, ma_uint32* pFrameCountOut)
{
    ma_ext_binaural_node* p = (ma_ext_binaural_node*)pNode;
    const ma_uint32 inCh = p->inputChannels;
    const ma_uint32 frames = *pFrameCountOut;
    const float* pIn = ppFramesIn[0];
    float* pOut = ppFramesOut[0];
    const float invCh = 1.0f / (float)inCh;
    ma_uint32 i, c;
    (void)pFrameCountIn;

    for (i = 0; i < frames; i += 1) {
        float x = 0.0f, v, out[2];
        int ear;

        if (p->ctrlCounter == 0) { ma_ext_binaural__control_update(p); p->ctrlCounter = MA_EXT_BINAURAL_CTRL; }
        p->ctrlCounter -= 1;

        for (c = 0; c < inCh; c += 1) { float s = pIn[i*inCh + c]; if (!(fabsf(s) < 1e18f)) { s = 0.0f; } x += s; }
        x *= invCh;

        /* Shared pre-filters: rear roll-off, then elevation notch. */
        p->backZ += p->backG * (x - p->backZ);
        if (fabsf(p->backZ) < 1e-18f) { p->backZ = 0.0f; }
        v = x - p->backK * (x - p->backZ);
        {
            ma_ext_binaural_biquad* n = &p->notch;
            float y = n->b0*v + n->z1;
            n->z1 = n->b1*v - n->a1*y + n->z2;
            n->z2 = n->b2*v - n->a2*y;
            if (fabsf(n->z1) < 1e-18f) { n->z1 = 0.0f; } if (fabsf(n->z2) < 1e-18f) { n->z2 = 0.0f; }
            v = y;
        }
        p->pRing[p->ringPos] = v;
        p->ringPos += 1; if (p->ringPos >= p->ringLen) { p->ringPos = 0; }

        for (ear = 0; ear < 2; ear += 1) {
            float d, y;
            ma_ext_binaural_shadow* sh = &p->shadow[ear];
            p->delayNow[ear] += p->delayStep[ear];
            d = p->delayNow[ear];
            y = ma_ext_binaural__read_delayed(p, d);
            { float o = sh->b0*y + sh->z; sh->z = sh->b1*y - sh->a1*o; if (fabsf(sh->z) < 1e-18f) { sh->z = 0.0f; } out[ear] = o; }
        }
        pOut[i*2 + 0] = out[0];
        pOut[i*2 + 1] = out[1];
    }
}

static ma_node_vtable g_ma_ext_binaural_node_vtable =
{
    ma_ext_binaural_node_process,
    NULL,
    1, 1,
    MA_NODE_FLAG_CONTINUOUS_PROCESSING
};

MA_API ma_result ma_ext_binaural_node_init(ma_node_graph* pNodeGraph, const ma_ext_binaural_node_config* pConfig, const ma_allocation_callbacks* pAllocationCallbacks, ma_ext_binaural_node* pNode)
{
    ma_result result;
    ma_node_config baseConfig;
    ma_uint32 outChannels = 2, ringLen, ear;
    float ax, ay, az, len;

    if (pNode == NULL) { return MA_INVALID_ARGS; }
    memset(pNode, 0, sizeof(*pNode));
    if (pConfig == NULL || pConfig->inputChannels == 0 || pConfig->inputChannels > MA_MAX_CHANNELS || pConfig->sampleRate == 0 || !(pConfig->headRadius > 0.0f)) { return MA_INVALID_ARGS; }

    ringLen = (ma_uint32)ceil(0.0016 * (double)pConfig->sampleRate * (double)(pConfig->headRadius/0.0875f)) + 16;
    pNode->_pHeap = ma_malloc(sizeof(float)*ringLen, pAllocationCallbacks);
    if (pNode->_pHeap == NULL) { return MA_OUT_OF_MEMORY; }
    memset(pNode->_pHeap, 0, sizeof(float)*ringLen);
    pNode->pRing = (float*)pNode->_pHeap; pNode->ringLen = ringLen;

    pNode->inputChannels = pConfig->inputChannels; pNode->sampleRate = pConfig->sampleRate; pNode->headRadius = pConfig->headRadius;
    pNode->enableHeadShadow = pConfig->enableHeadShadow; pNode->enableElevationCue = pConfig->enableElevationCue; pNode->enableBackCue = pConfig->enableBackCue;
    pNode->smoothAlpha = (pConfig->smoothingMs > 0.0f) ? (1.0f - expf(-(float)MA_EXT_BINAURAL_CTRL / (pConfig->smoothingMs*0.001f*(float)pConfig->sampleRate))) : 1.0f;

    ax = sinf(pConfig->azimuth)*cosf(pConfig->elevation); ay = sinf(pConfig->elevation); az = cosf(pConfig->azimuth)*cosf(pConfig->elevation);
    len = sqrtf(ax*ax + ay*ay + az*az); if (len < 1e-6f) { ax = 0; ay = 0; az = 1; len = 1; }
    ax /= len; ay /= len; az /= len;
    ma_ext_atomic_float_set(&pNode->dirX, ax); ma_ext_atomic_float_set(&pNode->dirY, ay); ma_ext_atomic_float_set(&pNode->dirZ, az);
    pNode->targetX = pNode->smoothX = ax; pNode->targetY = pNode->smoothY = ay; pNode->targetZ = pNode->smoothZ = az;

    /* Start settled: compute the coefficients once and make the delays equal to their targets (no ramp from zero). */
    pNode->delayNow[0] = pNode->delayNow[1] = MA_EXT_BINAURAL_BASE_DELAY;
    pNode->notch.b0 = 1.0f;
    ma_ext_binaural__control_update(pNode);
    for (ear = 0; ear < 2; ear++) { pNode->delayNow[ear] = pNode->delayTarget[ear]; pNode->delayStep[ear] = 0.0f; }
    pNode->ctrlCounter = MA_EXT_BINAURAL_CTRL;

    baseConfig = pConfig->nodeConfig;
    baseConfig.vtable          = &g_ma_ext_binaural_node_vtable;
    baseConfig.pInputChannels  = &pConfig->inputChannels;
    baseConfig.pOutputChannels = &outChannels;

    result = ma_node_init(pNodeGraph, &baseConfig, pAllocationCallbacks, &pNode->baseNode);
    if (result != MA_SUCCESS) { ma_free(pNode->_pHeap, pAllocationCallbacks); pNode->_pHeap = NULL; return result; }
    return MA_SUCCESS;
}

MA_API void ma_ext_binaural_node_uninit(ma_ext_binaural_node* pNode, const ma_allocation_callbacks* pAllocationCallbacks)
{
    if (pNode == NULL) { return; }
    ma_node_uninit(pNode, pAllocationCallbacks);
    ma_free(pNode->_pHeap, pAllocationCallbacks);
    pNode->_pHeap = NULL;
}

MA_API ma_uint32 ma_ext_binaural_node_get_latency_frames(const ma_ext_binaural_node* pNode) { (void)pNode; return (ma_uint32)MA_EXT_BINAURAL_BASE_DELAY - 1; }

#endif  /* ma_ext_nodes_c */
#endif  /* MA_EXT_NODES_IMPLEMENTATION */
