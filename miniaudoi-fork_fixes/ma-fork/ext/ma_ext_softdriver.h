/*
ma_ext_softdriver - a software "audio driver" implemented as a custom miniaudio backend (ma_backend_custom).
Choice of public domain or MIT-0, same as miniaudio.

Why it exists
    1. It behaves like callback based audio APIs (ASIO, PortAudio's callback mode, SDL audio callbacks, cubeb): the driver owns
       a thread and calls ma_device_handle_backend_data_callback() once per period. That is the exact shape needed to wrap those
       libraries as miniaudio backends, so this file doubles as a working template (see "Wrapping a real API" below).
    2. It lets the whole stack (device, converters, resampler, engine, nodes) run in tests with no sound hardware, either paced in
       real time or as fast as possible with an exact frame budget, and it records everything the application plays.

Use
    ma_ext_softdriver_config cfg = ma_ext_softdriver_config_init();   // realtime pacing, 1 kHz capture tone, no recording
    ma_ext_softdriver drv;  ma_ext_softdriver_init(&cfg, &drv);
    ma_context_config cc = ma_context_config_init();  ma_ext_softdriver_setup_context_config(&drv, &cc);
    ma_backend backends[] = { ma_backend_custom };    ma_context_init(backends, 1, &cc, &ctx);
    ... ma_device_init(&ctx, &deviceConfig, &device) / ma_engine_init with engineConfig.pContext = &ctx ...
    ma_ext_softdriver_uninit(&drv);                    // after the context and devices are gone

In exactly one .c file:   #define MA_EXT_SOFTDRIVER_IMPLEMENTATION  then include this header (after miniaudio.h).
On POSIX define _POSIX_C_SOURCE 200809L (or compile with a gnu standard) before any system header.

Behavior
    * Native format is always f32; miniaudio converts to and from the application's format, channels and sample rate.
    * Playback, capture and duplex are supported. Capture delivers a sine (config.captureToneHz) on every channel.
    * Fixed period: descriptor values are honored; if unset, 10 ms and 2 periods.
    * realtime == MA_FALSE renders as fast as possible, optionally limited by stopAfterFrames, so tests are deterministic.
    * Faults: ma_ext_softdriver_simulate_disconnect() stops data delivery and posts a `stopped` notification from the driver thread,
      ma_ext_softdriver_simulate_reroute() posts `rerouted`. (Requires patch 0005: ma_device_post_notification_*.)

Wrapping a real API (ASIO, PortAudio, SDL3, cubeb, ...), by analogy with the functions below
    onContextInit        open the library / driver list, store its handle in your own context struct reachable from pContext->pUserData
    onContextEnumerate.. report devices; onContextGetDeviceInfo report supported formats and rates
    onDeviceInit         open the stream, fill the descriptors with what the driver ACTUALLY granted (format, channels, rate, period)
    onDeviceStart/Stop   start/stop the stream, and make sure no more callbacks arrive once Stop returns
    the library callback call ma_device_handle_backend_data_callback(pDevice, out, in, frames), never block, never allocate
    driver reset request post ma_device_post_notification_rerouted(), then reinitialize on the application's request
*/
#ifndef ma_ext_softdriver_h
#define ma_ext_softdriver_h

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32)
    #define MA_EXT_SOFTDRIVER_WINDOWS
#endif

#define MA_EXT_SOFTDRIVER_MAX_DEVICES 8

typedef struct
{
    ma_bool32 realtime;        /* Pace callbacks at the device's real period. Default true. */
    float captureToneHz;       /* Sine delivered to capture devices. 0 = silence. Default 1000. */
    float captureAmplitude;    /* Default 0.5. */
    ma_uint32 recordFrames;    /* Frames of playback output to keep from the first playback device started (per channel set). Default 0. */
    ma_uint64 stopAfterFrames; /* Non-realtime/offline budget per device start: stop calling back after this many frames (0 = unlimited). */
    ma_uint32 grantedSampleRate; /* If non-zero the driver runs at this rate whatever the application asked for (like hardware with a fixed clock). */
    ma_uint32 grantedChannels;   /* Same for the channel count. */
    ma_bool32 deliverBeforeStarted; /* Default false: callbacks wait until miniaudio marks the device started. Hardware APIs may call back earlier, set true to reproduce that. */
    float outputPrefill;         /* Value the driver's output buffer holds before each callback (stale data left in a hardware buffer). Default 0. */
} ma_ext_softdriver_config;

MA_API ma_ext_softdriver_config ma_ext_softdriver_config_init(void);

typedef struct
{
    ma_uint64 callbacks;       /* Data callbacks made. */
    ma_uint64 frames;
    double meanIntervalMs;     /* Time between the starts of consecutive callbacks (real time mode). */
    double minIntervalMs, maxIntervalMs;
    ma_uint64 lateCallbacks;   /* Callbacks that started more than one period late. */
    double maxCallbackMs;      /* Longest time spent inside ma_device_handle_backend_data_callback(). */
} ma_ext_softdriver_stats;

typedef struct
{
    ma_device* pDevice;
    ma_device_type type;
    ma_bool32 inUse;
    ma_uint32 playChannels, capChannels, sampleRate, periodFrames;
    float* pOut;
    float* pIn;
    volatile ma_uint32 stopFlag;
    volatile ma_uint32 disconnectFlag;
    volatile ma_uint32 rerouteFlag;
    ma_bool32 threadStarted;
#if defined(MA_EXT_SOFTDRIVER_WINDOWS)
    void* hThread;
#else
    ma_uint64 threadStorage[8];   /* Holds a pthread_t (size checked at compile time in the implementation). */
#endif
    double capturePhase;
    ma_ext_softdriver_stats stats;
    double intervalSum;
    ma_uint64 intervalCount;
    ma_bool32 recordsPlayback;
} ma_ext_softdriver_device;

typedef struct ma_ext_softdriver
{
    ma_ext_softdriver_config config;
    ma_mutex lock;
    ma_bool32 lockInitialized;
    ma_ext_softdriver_device devices[MA_EXT_SOFTDRIVER_MAX_DEVICES];
    float* pRecord;
    ma_uint64 recordCapacityFrames;
    ma_uint64 recordWrittenFrames;
    ma_uint32 recordChannels, recordSampleRate;
    ma_bool32 recordClaimed;
} ma_ext_softdriver;

MA_API ma_result ma_ext_softdriver_init(const ma_ext_softdriver_config* pConfig, ma_ext_softdriver* pDriver);
MA_API void      ma_ext_softdriver_uninit(ma_ext_softdriver* pDriver);
MA_API void      ma_ext_softdriver_setup_context_config(ma_ext_softdriver* pDriver, ma_context_config* pContextConfig);

/* deviceIndex counts devices in the order they were initialized (0..MAX-1). */
MA_API ma_result ma_ext_softdriver_get_stats(ma_ext_softdriver* pDriver, ma_uint32 deviceIndex, ma_ext_softdriver_stats* pStats);
/* Copies up to maxFrames recorded frames (interleaved f32). Call after the device has stopped. Returns frames copied. */
MA_API ma_uint64 ma_ext_softdriver_read_recording(ma_ext_softdriver* pDriver, float* pFrames, ma_uint64 maxFrames, ma_uint32* pChannels, ma_uint32* pSampleRate);
MA_API ma_result ma_ext_softdriver_simulate_disconnect(ma_ext_softdriver* pDriver, ma_uint32 deviceIndex);
MA_API ma_result ma_ext_softdriver_simulate_reroute(ma_ext_softdriver* pDriver, ma_uint32 deviceIndex);

#ifdef __cplusplus
}
#endif
#endif  /* ma_ext_softdriver_h */


/* ============================================================================================================ */
#if defined(MA_EXT_SOFTDRIVER_IMPLEMENTATION)
#ifndef ma_ext_softdriver_c
#define ma_ext_softdriver_c

#include <math.h>
#include <string.h>
#if defined(MA_EXT_SOFTDRIVER_WINDOWS)
    #include <windows.h>
#else
    #include <pthread.h>
    #include <time.h>
    #include <errno.h>
#endif

#if !defined(MA_EXT_SOFTDRIVER_WINDOWS)
typedef char ma_ext_softdriver_pthread_size_check[(sizeof(pthread_t) <= sizeof(((ma_ext_softdriver_device*)0)->threadStorage)) ? 1 : -1];
#endif

static MA_INLINE ma_uint32 ma_ext_sd__load(volatile ma_uint32* p)
{
#if defined(_MSC_VER)
    return (ma_uint32)_InterlockedCompareExchange((volatile long*)p, 0, 0);
#elif defined(__GNUC__) || defined(__clang__)
    return __atomic_load_n(p, __ATOMIC_ACQUIRE);
#else
    return *p;
#endif
}
static MA_INLINE void ma_ext_sd__store(volatile ma_uint32* p, ma_uint32 v)
{
#if defined(_MSC_VER)
    _InterlockedExchange((volatile long*)p, (long)v);
#elif defined(__GNUC__) || defined(__clang__)
    __atomic_store_n(p, v, __ATOMIC_RELEASE);
#else
    *p = v;
#endif
}

static double ma_ext_sd__now(void)
{
#if defined(MA_EXT_SOFTDRIVER_WINDOWS)
    LARGE_INTEGER f, c; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
#else
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec*1e-9;
#endif
}

static void ma_ext_sd__sleep_seconds(double s)
{
    if (s <= 0) { return; }
#if defined(MA_EXT_SOFTDRIVER_WINDOWS)
    Sleep((DWORD)(s*1000.0));
#else
    { struct timespec ts; ts.tv_sec = (time_t)s; ts.tv_nsec = (long)((s - (double)ts.tv_sec)*1e9); nanosleep(&ts, NULL); }
#endif
}

static void ma_ext_sd__sleep_until(double target)
{
    for (;;) {
        double remaining = target - ma_ext_sd__now();
        if (remaining <= 0) { return; }
        ma_ext_sd__sleep_seconds((remaining > 0.0015) ? remaining - 0.001 : 0.0002);
    }
}

MA_API ma_ext_softdriver_config ma_ext_softdriver_config_init(void)
{
    ma_ext_softdriver_config c;
    memset(&c, 0, sizeof(c));
    c.realtime = MA_TRUE; c.captureToneHz = 1000.0f; c.captureAmplitude = 0.5f; c.recordFrames = 0; c.stopAfterFrames = 0;
    return c;
}

/* ---------------------------------------- driver thread ---------------------------------------- */
static void ma_ext_sd__record_locked(ma_ext_softdriver* pDriver, ma_ext_softdriver_device* d)
{
    if (d->recordsPlayback && d->pOut != NULL && pDriver->pRecord != NULL && pDriver->recordWrittenFrames < pDriver->recordCapacityFrames) {
        ma_uint64 room = pDriver->recordCapacityFrames - pDriver->recordWrittenFrames, n = (room < d->periodFrames) ? room : d->periodFrames;
        memcpy(pDriver->pRecord + (size_t)pDriver->recordWrittenFrames*d->playChannels, d->pOut, (size_t)n*d->playChannels*sizeof(float));
        pDriver->recordWrittenFrames += n;
    }
}

static void ma_ext_sd__thread_main(ma_ext_softdriver_device* d)
{
    ma_ext_softdriver* pDriver = (ma_ext_softdriver*)d->pDevice->pContext->pUserData;
    const double period = (double)d->periodFrames / (double)d->sampleRate;
    const ma_bool32 realtime = pDriver->config.realtime;
    double t0 = ma_ext_sd__now(), lastStart = 0.0;
    ma_uint64 k = 0, framesDone = 0;
    ma_bool32 haveLast = MA_FALSE, announcedStop = MA_FALSE;
    const double twoPiF = 2.0*3.14159265358979323846*(double)pDriver->config.captureToneHz/(double)d->sampleRate;

    while (!ma_ext_sd__load(&d->stopFlag)) {
        double startTime, endTime;
        ma_uint32 i, c;

        if (ma_ext_sd__load(&d->disconnectFlag)) {
            if (!announcedStop) { announcedStop = MA_TRUE; ma_device_post_notification_stopped(d->pDevice); }
            ma_ext_sd__sleep_seconds(0.002); continue;   /* Idle until the application stops the device. */
        }
        if (ma_ext_sd__load(&d->rerouteFlag)) { ma_ext_sd__store(&d->rerouteFlag, 0); ma_device_post_notification_rerouted(d->pDevice); }
        if (pDriver->config.stopAfterFrames != 0 && framesDone >= pDriver->config.stopAfterFrames) { ma_ext_sd__sleep_seconds(0.001); continue; }

        if (!pDriver->config.deliverBeforeStarted && !ma_device_is_started(d->pDevice)) { ma_ext_sd__sleep_seconds(0.0002); t0 = ma_ext_sd__now(); continue; }
        if (realtime) { ma_ext_sd__sleep_until(t0 + (double)k*period); }
        startTime = ma_ext_sd__now();
        if (realtime && startTime - (t0 + (double)k*period) > period) {          /* Fell behind: count it and resynchronize instead of bursting. */
            ma_ext_softdriver_device* dd = d; ma_mutex_lock(&pDriver->lock); dd->stats.lateCallbacks += 1; ma_mutex_unlock(&pDriver->lock);
            t0 = startTime - (double)k*period;
        }

        if (d->pIn != NULL) {
            for (i = 0; i < d->periodFrames; i += 1) {
                float v = (pDriver->config.captureToneHz > 0.0f) ? (float)(pDriver->config.captureAmplitude * sin(d->capturePhase)) : 0.0f;
                d->capturePhase += twoPiF; if (d->capturePhase > 6.283185307179586) { d->capturePhase -= 6.283185307179586; }
                for (c = 0; c < d->capChannels; c += 1) { d->pIn[i*d->capChannels + c] = v; }
            }
        }
        if (d->pOut != NULL) { for (i = 0; i < d->periodFrames*d->playChannels; i += 1) { d->pOut[i] = pDriver->config.outputPrefill; } }
        ma_device_handle_backend_data_callback(d->pDevice, d->pOut, d->pIn, d->periodFrames);
        endTime = ma_ext_sd__now();

        ma_mutex_lock(&pDriver->lock);
        ma_ext_sd__record_locked(pDriver, d);
        d->stats.callbacks += 1; d->stats.frames += d->periodFrames;
        if (endTime - startTime > d->stats.maxCallbackMs/1000.0) { d->stats.maxCallbackMs = (endTime - startTime)*1000.0; }
        if (haveLast) {
            double iv = (startTime - lastStart)*1000.0;
            d->intervalSum += iv; d->intervalCount += 1;
            if (d->intervalCount == 1 || iv < d->stats.minIntervalMs) { d->stats.minIntervalMs = iv; }
            if (iv > d->stats.maxIntervalMs) { d->stats.maxIntervalMs = iv; }
            d->stats.meanIntervalMs = d->intervalSum / (double)d->intervalCount;
        }
        ma_mutex_unlock(&pDriver->lock);
        lastStart = startTime; haveLast = MA_TRUE;
        framesDone += d->periodFrames; k += 1;
    }
}

#if defined(MA_EXT_SOFTDRIVER_WINDOWS)
static DWORD WINAPI ma_ext_sd__thread_entry(LPVOID p) { ma_ext_sd__thread_main((ma_ext_softdriver_device*)p); return 0; }
#else
static void* ma_ext_sd__thread_entry(void* p) { ma_ext_sd__thread_main((ma_ext_softdriver_device*)p); return NULL; }
#endif

/* ---------------------------------------- backend callbacks ---------------------------------------- */
static ma_ext_softdriver* ma_ext_sd__get(ma_context* pContext) { return (ma_ext_softdriver*)pContext->pUserData; }

static ma_ext_softdriver_device* ma_ext_sd__find(ma_ext_softdriver* pDriver, ma_device* pDevice)
{
    ma_uint32 i;
    for (i = 0; i < MA_EXT_SOFTDRIVER_MAX_DEVICES; i += 1) { if (pDriver->devices[i].inUse && pDriver->devices[i].pDevice == pDevice) { return &pDriver->devices[i]; } }
    return NULL;
}

static ma_result ma_ext_sd__on_context_uninit(ma_context* pContext) { (void)pContext; return MA_SUCCESS; }

static ma_result ma_ext_sd__on_enumerate(ma_context* pContext, ma_enum_devices_callback_proc callback, void* pUserData)
{
    ma_device_info info; ma_bool32 cont = MA_TRUE;
    memset(&info, 0, sizeof(info)); info.id.custom.i = 1; info.isDefault = MA_TRUE;
    memcpy(info.name, "Soft Driver Playback", sizeof("Soft Driver Playback"));
    cont = callback(pContext, ma_device_type_playback, &info, pUserData);
    if (cont) {
        memset(&info, 0, sizeof(info)); info.id.custom.i = 1; info.isDefault = MA_TRUE;
        memcpy(info.name, "Soft Driver Capture", sizeof("Soft Driver Capture"));
        callback(pContext, ma_device_type_capture, &info, pUserData);
    }
    return MA_SUCCESS;
}

static ma_result ma_ext_sd__on_get_info(ma_context* pContext, ma_device_type deviceType, const ma_device_id* pDeviceID, ma_device_info* pInfo)
{
    (void)pContext;
    if (pDeviceID != NULL && pDeviceID->custom.i != 1) { return MA_NO_DEVICE; }
    if (deviceType != ma_device_type_playback && deviceType != ma_device_type_capture) { return MA_DEVICE_TYPE_NOT_SUPPORTED; }
    memset(pInfo->name, 0, sizeof(pInfo->name));
    if (deviceType == ma_device_type_playback) { memcpy(pInfo->name, "Soft Driver Playback", sizeof("Soft Driver Playback")); }
    else                                       { memcpy(pInfo->name, "Soft Driver Capture",  sizeof("Soft Driver Capture")); }
    pInfo->isDefault = MA_TRUE;
    pInfo->nativeDataFormatCount = 1;
    pInfo->nativeDataFormats[0].format = ma_format_f32; pInfo->nativeDataFormats[0].channels = 0; pInfo->nativeDataFormats[0].sampleRate = 0; pInfo->nativeDataFormats[0].flags = 0;
    return MA_SUCCESS;
}

static void ma_ext_sd__fill_descriptor(ma_device_descriptor* pD, ma_uint32 rate, ma_uint32 periodFrames, ma_uint32 grantedChannels)
{
    pD->format = ma_format_f32;
    if (grantedChannels != 0 && grantedChannels != pD->channels) { pD->channels = grantedChannels; pD->channelMap[0] = MA_CHANNEL_NONE; }
    pD->channels = (pD->channels != 0) ? pD->channels : 2;
    if (pD->channels > MA_MAX_CHANNELS) { pD->channels = MA_MAX_CHANNELS; }
    pD->sampleRate = rate;
    if (pD->channelMap[0] == MA_CHANNEL_NONE) { ma_channel_map_init_standard(ma_standard_channel_map_default, pD->channelMap, MA_MAX_CHANNELS, pD->channels); }
    pD->periodSizeInFrames = periodFrames;
    pD->periodCount = (pD->periodCount != 0) ? pD->periodCount : 2;
}

static ma_result ma_ext_sd__on_device_init(ma_device* pDevice, const ma_device_config* pConfig, ma_device_descriptor* pPlay, ma_device_descriptor* pCap)
{
    ma_ext_softdriver* pDriver = ma_ext_sd__get(pDevice->pContext);
    ma_ext_softdriver_device* d = NULL;
    ma_uint32 i, rate, periodFrames, ms;
    ma_bool32 wantPlay = (pConfig->deviceType == ma_device_type_playback || pConfig->deviceType == ma_device_type_duplex);
    ma_bool32 wantCap  = (pConfig->deviceType == ma_device_type_capture  || pConfig->deviceType == ma_device_type_duplex);

    if (pConfig->deviceType == ma_device_type_loopback) { return MA_DEVICE_TYPE_NOT_SUPPORTED; }
    if (pDriver == NULL) { return MA_INVALID_ARGS; }

    ma_mutex_lock(&pDriver->lock);
    for (i = 0; i < MA_EXT_SOFTDRIVER_MAX_DEVICES; i += 1) { if (!pDriver->devices[i].inUse) { d = &pDriver->devices[i]; break; } }
    if (d == NULL) { ma_mutex_unlock(&pDriver->lock); return MA_OUT_OF_MEMORY; }
    memset(d, 0, sizeof(*d)); d->inUse = MA_TRUE; d->pDevice = pDevice; d->type = pConfig->deviceType;

    rate = wantPlay ? pPlay->sampleRate : pCap->sampleRate; if (pDriver->config.grantedSampleRate != 0) { rate = pDriver->config.grantedSampleRate; } if (rate == 0) { rate = 48000; }
    ms = wantPlay ? pPlay->periodSizeInMilliseconds : pCap->periodSizeInMilliseconds; if (ms == 0) { ms = 10; }
    periodFrames = wantPlay ? pPlay->periodSizeInFrames : pCap->periodSizeInFrames;
    if (periodFrames == 0) { periodFrames = ma_calculate_buffer_size_in_frames_from_milliseconds(ms, rate); }
    if (periodFrames == 0) { periodFrames = 1; }

    if (wantPlay) { ma_ext_sd__fill_descriptor(pPlay, rate, periodFrames, pDriver->config.grantedChannels); d->playChannels = pPlay->channels; }
    if (wantCap)  { ma_ext_sd__fill_descriptor(pCap,  rate, periodFrames, pDriver->config.grantedChannels); d->capChannels  = pCap->channels; }
    d->sampleRate = rate; d->periodFrames = periodFrames;

    if (wantPlay) { d->pOut = (float*)ma_malloc(sizeof(float)*periodFrames*d->playChannels, &pDevice->pContext->allocationCallbacks); }
    if (wantCap)  { d->pIn  = (float*)ma_malloc(sizeof(float)*periodFrames*d->capChannels,  &pDevice->pContext->allocationCallbacks); }
    if ((wantPlay && d->pOut == NULL) || (wantCap && d->pIn == NULL)) {
        ma_free(d->pOut, &pDevice->pContext->allocationCallbacks); ma_free(d->pIn, &pDevice->pContext->allocationCallbacks); memset(d, 0, sizeof(*d));
        ma_mutex_unlock(&pDriver->lock); return MA_OUT_OF_MEMORY;
    }

    if (wantPlay && pDriver->config.recordFrames > 0 && !pDriver->recordClaimed) {
        pDriver->pRecord = (float*)ma_malloc(sizeof(float)*(size_t)pDriver->config.recordFrames*d->playChannels, &pDevice->pContext->allocationCallbacks);
        if (pDriver->pRecord != NULL) {
            memset(pDriver->pRecord, 0, sizeof(float)*(size_t)pDriver->config.recordFrames*d->playChannels);
            pDriver->recordCapacityFrames = pDriver->config.recordFrames; pDriver->recordWrittenFrames = 0;
            pDriver->recordChannels = d->playChannels; pDriver->recordSampleRate = rate; pDriver->recordClaimed = MA_TRUE; d->recordsPlayback = MA_TRUE;
        }
    }
    ma_mutex_unlock(&pDriver->lock);
    return MA_SUCCESS;
}

static void ma_ext_sd__join(ma_ext_softdriver_device* d)
{
    if (!d->threadStarted) { return; }
    ma_ext_sd__store(&d->stopFlag, 1);
#if defined(MA_EXT_SOFTDRIVER_WINDOWS)
    WaitForSingleObject((HANDLE)d->hThread, INFINITE); CloseHandle((HANDLE)d->hThread); d->hThread = NULL;
#else
    { pthread_t t; memcpy(&t, d->threadStorage, sizeof(t)); pthread_join(t, NULL); }
#endif
    d->threadStarted = MA_FALSE;
    ma_ext_sd__store(&d->stopFlag, 0);
}

static ma_result ma_ext_sd__on_device_uninit(ma_device* pDevice)
{
    ma_ext_softdriver* pDriver = ma_ext_sd__get(pDevice->pContext);
    ma_ext_softdriver_device* d = ma_ext_sd__find(pDriver, pDevice);
    if (d == NULL) { return MA_SUCCESS; }
    ma_ext_sd__join(d);
    ma_free(d->pOut, &pDevice->pContext->allocationCallbacks); ma_free(d->pIn, &pDevice->pContext->allocationCallbacks);
    d->pOut = NULL; d->pIn = NULL;
    ma_mutex_lock(&pDriver->lock); d->inUse = MA_FALSE; d->pDevice = NULL; ma_mutex_unlock(&pDriver->lock);   /* Stats stay readable until the slot is reused. */
    return MA_SUCCESS;
}

static ma_result ma_ext_sd__on_device_start(ma_device* pDevice)
{
    ma_ext_softdriver* pDriver = ma_ext_sd__get(pDevice->pContext);
    ma_ext_softdriver_device* d = ma_ext_sd__find(pDriver, pDevice);
    if (d == NULL) { return MA_INVALID_ARGS; }
    if (d->threadStarted) { return MA_SUCCESS; }
    ma_ext_sd__store(&d->stopFlag, 0); ma_ext_sd__store(&d->disconnectFlag, 0); ma_ext_sd__store(&d->rerouteFlag, 0);
    if (pDriver->config.deliverBeforeStarted) {
        /* Like drivers that deliver their first buffer from inside start(): the device state is still `starting` here. */
        ma_uint32 i;
        if (d->pIn != NULL) { memset(d->pIn, 0, sizeof(float)*d->periodFrames*d->capChannels); }
        if (d->pOut != NULL) { for (i = 0; i < d->periodFrames*d->playChannels; i += 1) { d->pOut[i] = pDriver->config.outputPrefill; } }
        ma_device_handle_backend_data_callback(d->pDevice, d->pOut, d->pIn, d->periodFrames);
        ma_mutex_lock(&pDriver->lock); ma_ext_sd__record_locked(pDriver, d); d->stats.callbacks += 1; d->stats.frames += d->periodFrames; ma_mutex_unlock(&pDriver->lock);
    }
#if defined(MA_EXT_SOFTDRIVER_WINDOWS)
    d->hThread = CreateThread(NULL, 0, ma_ext_sd__thread_entry, d, 0, NULL);
    if (d->hThread == NULL) { return MA_FAILED_TO_START_BACKEND_DEVICE; }
#else
    { pthread_t t; if (pthread_create(&t, NULL, ma_ext_sd__thread_entry, d) != 0) { return MA_FAILED_TO_START_BACKEND_DEVICE; } memcpy(d->threadStorage, &t, sizeof(t)); }
#endif
    d->threadStarted = MA_TRUE;
    return MA_SUCCESS;
}

static ma_result ma_ext_sd__on_device_stop(ma_device* pDevice)
{
    ma_ext_softdriver* pDriver = ma_ext_sd__get(pDevice->pContext);
    ma_ext_softdriver_device* d = ma_ext_sd__find(pDriver, pDevice);
    if (d == NULL) { return MA_INVALID_ARGS; }
    ma_ext_sd__join(d);     /* No callbacks may arrive after stop returns. */
    return MA_SUCCESS;
}

static ma_result ma_ext_sd__on_context_init(ma_context* pContext, const ma_context_config* pConfig, ma_backend_callbacks* pCallbacks)
{
    (void)pConfig;
    if (pContext->pUserData == NULL) { return MA_INVALID_ARGS; }   /* Use ma_ext_softdriver_setup_context_config(). */
    pCallbacks->onContextInit             = ma_ext_sd__on_context_init;
    pCallbacks->onContextUninit           = ma_ext_sd__on_context_uninit;
    pCallbacks->onContextEnumerateDevices = ma_ext_sd__on_enumerate;
    pCallbacks->onContextGetDeviceInfo    = ma_ext_sd__on_get_info;
    pCallbacks->onDeviceInit              = ma_ext_sd__on_device_init;
    pCallbacks->onDeviceUninit            = ma_ext_sd__on_device_uninit;
    pCallbacks->onDeviceStart             = ma_ext_sd__on_device_start;
    pCallbacks->onDeviceStop              = ma_ext_sd__on_device_stop;
    pCallbacks->onDeviceRead              = NULL;    /* Asynchronous backend: the driver thread calls back into miniaudio. */
    pCallbacks->onDeviceWrite             = NULL;
    pCallbacks->onDeviceDataLoop          = NULL;
    pCallbacks->onDeviceDataLoopWakeup    = NULL;
    pCallbacks->onDeviceGetInfo           = NULL;
    return MA_SUCCESS;
}

/* ---------------------------------------- public API ---------------------------------------- */
MA_API ma_result ma_ext_softdriver_init(const ma_ext_softdriver_config* pConfig, ma_ext_softdriver* pDriver)
{
    ma_result r;
    if (pDriver == NULL) { return MA_INVALID_ARGS; }
    memset(pDriver, 0, sizeof(*pDriver));
    pDriver->config = (pConfig != NULL) ? *pConfig : ma_ext_softdriver_config_init();
    r = ma_mutex_init(&pDriver->lock);
    if (r != MA_SUCCESS) { return r; }
    pDriver->lockInitialized = MA_TRUE;
    return MA_SUCCESS;
}

MA_API void ma_ext_softdriver_uninit(ma_ext_softdriver* pDriver)
{
    ma_uint32 i;
    if (pDriver == NULL) { return; }
    for (i = 0; i < MA_EXT_SOFTDRIVER_MAX_DEVICES; i += 1) { if (pDriver->devices[i].inUse) { ma_ext_sd__join(&pDriver->devices[i]); } }
    if (pDriver->pRecord != NULL) { ma_free(pDriver->pRecord, NULL); pDriver->pRecord = NULL; }
    if (pDriver->lockInitialized) { ma_mutex_uninit(&pDriver->lock); pDriver->lockInitialized = MA_FALSE; }
}

MA_API void ma_ext_softdriver_setup_context_config(ma_ext_softdriver* pDriver, ma_context_config* pContextConfig)
{
    if (pDriver == NULL || pContextConfig == NULL) { return; }
    memset(&pContextConfig->custom, 0, sizeof(pContextConfig->custom));
    pContextConfig->custom.onContextInit = ma_ext_sd__on_context_init;
    pContextConfig->pUserData = pDriver;
}

MA_API ma_result ma_ext_softdriver_get_stats(ma_ext_softdriver* pDriver, ma_uint32 deviceIndex, ma_ext_softdriver_stats* pStats)
{
    if (pDriver == NULL || pStats == NULL || deviceIndex >= MA_EXT_SOFTDRIVER_MAX_DEVICES) { return MA_INVALID_ARGS; }
    ma_mutex_lock(&pDriver->lock); *pStats = pDriver->devices[deviceIndex].stats; ma_mutex_unlock(&pDriver->lock);
    return MA_SUCCESS;
}

MA_API ma_uint64 ma_ext_softdriver_read_recording(ma_ext_softdriver* pDriver, float* pFrames, ma_uint64 maxFrames, ma_uint32* pChannels, ma_uint32* pSampleRate)
{
    ma_uint64 n;
    if (pDriver == NULL || pDriver->pRecord == NULL) { return 0; }
    ma_mutex_lock(&pDriver->lock);
    n = (pDriver->recordWrittenFrames < maxFrames) ? pDriver->recordWrittenFrames : maxFrames;
    if (pFrames != NULL) { memcpy(pFrames, pDriver->pRecord, (size_t)n*pDriver->recordChannels*sizeof(float)); }
    if (pChannels != NULL) { *pChannels = pDriver->recordChannels; }
    if (pSampleRate != NULL) { *pSampleRate = pDriver->recordSampleRate; }
    ma_mutex_unlock(&pDriver->lock);
    return n;
}

MA_API ma_result ma_ext_softdriver_simulate_disconnect(ma_ext_softdriver* pDriver, ma_uint32 deviceIndex)
{
    if (pDriver == NULL || deviceIndex >= MA_EXT_SOFTDRIVER_MAX_DEVICES || !pDriver->devices[deviceIndex].inUse) { return MA_INVALID_ARGS; }
    ma_ext_sd__store(&pDriver->devices[deviceIndex].disconnectFlag, 1);
    return MA_SUCCESS;
}

MA_API ma_result ma_ext_softdriver_simulate_reroute(ma_ext_softdriver* pDriver, ma_uint32 deviceIndex)
{
    if (pDriver == NULL || deviceIndex >= MA_EXT_SOFTDRIVER_MAX_DEVICES || !pDriver->devices[deviceIndex].inUse) { return MA_INVALID_ARGS; }
    ma_ext_sd__store(&pDriver->devices[deviceIndex].rerouteFlag, 1);
    return MA_SUCCESS;
}

#endif  /* ma_ext_softdriver_c */
#endif  /* MA_EXT_SOFTDRIVER_IMPLEMENTATION */
