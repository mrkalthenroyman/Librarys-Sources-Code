/* Tests for ext/ma_ext_softdriver.h (a callback-driven custom backend) and the whole device path on top of it. */
#define _GNU_SOURCE
#include "miniaudio.h"
#include "ma_ext_softdriver.h"
#include "ma_ext_resampler.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

static int g_fails = 0, g_checks = 0;
#define CHECK(cond, ...) do { g_checks++; if (!(cond)) { g_fails++; printf("  FAIL (line %d): ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
#define PI 3.14159265358979323846
#define LD(x) __atomic_load_n(&(x), __ATOMIC_ACQUIRE)

static void on_alarm(int s) { (void)s; printf("  TIMEOUT: a call hung\n"); _exit(3); }

static int make_context(ma_ext_softdriver* d, const ma_ext_softdriver_config* cfg, ma_context* ctx)
{
    ma_context_config cc = ma_context_config_init(); ma_backend backends[1]; backends[0] = ma_backend_custom;
    if (ma_ext_softdriver_init(cfg, d) != MA_SUCCESS) return 0;
    ma_ext_softdriver_setup_context_config(d, &cc);
    return ma_context_init(backends, 1, &cc, ctx) == MA_SUCCESS;
}

typedef struct { double phase, step; float amp; int channels; ma_uint64 calls; } tone_state;
static void play_tone(ma_device* dev, void* out, const void* in, ma_uint32 n)
{
    tone_state* t = (tone_state*)dev->pUserData; float* o = (float*)out; ma_uint32 i; int c; (void)in;
    for (i = 0; i < n; i++) { float v = (float)(t->amp*sin(t->phase)); t->phase += t->step; if (t->phase > 2*PI) t->phase -= 2*PI; for (c = 0; c < t->channels; c++) o[i*t->channels + c] = v; }
    __atomic_add_fetch(&t->calls, 1, __ATOMIC_RELEASE);
}
static void play_tone_s16(ma_device* dev, void* out, const void* in, ma_uint32 n)
{
    tone_state* t = (tone_state*)dev->pUserData; ma_int16* o = (ma_int16*)out; ma_uint32 i; int c; (void)in;
    for (i = 0; i < n; i++) { float v = (float)(t->amp*sin(t->phase)); t->phase += t->step; if (t->phase > 2*PI) t->phase -= 2*PI; for (c = 0; c < t->channels; c++) o[i*t->channels + c] = (ma_int16)lrintf(v*32767.0f); }
    __atomic_add_fetch(&t->calls, 1, __ATOMIC_RELEASE);
}

static double fit_sine(const float* y, ma_uint32 stride, ma_uint32 chan, ma_uint64 k0, ma_uint64 k1, double f, double rate, double* resid)
{
    double Sss = 0, Scc = 0, Ssc = 0, Sys = 0, Syc = 0, A, B, det, res = 0; ma_uint64 k;
    for (k = k0; k < k1; k++) { double ph = 2*PI*f*(double)k/rate, s = sin(ph), c = cos(ph), v = y[k*stride + chan]; Sss += s*s; Scc += c*c; Ssc += s*c; Sys += v*s; Syc += v*c; }
    det = Sss*Scc - Ssc*Ssc; A = (Sys*Scc - Syc*Ssc)/det; B = (Syc*Sss - Sys*Ssc)/det;
    if (resid) { for (k = k0; k < k1; k++) { double ph = 2*PI*f*(double)k/rate, v = y[k*stride + chan] - (A*sin(ph) + B*cos(ph)); res += v*v; } *resid = sqrt(res/(double)(k1 - k0)); }
    return sqrt(A*A + B*B);
}
static double db(double x) { return 20.0*log10(x > 1e-30 ? x : 1e-30); }

static void test_enumeration(void)
{
    ma_ext_softdriver d; ma_context ctx; ma_ext_softdriver_config cfg = ma_ext_softdriver_config_init(); ma_device_info* pPlay; ma_uint32 nPlay, nCap; ma_device_info* pCap; ma_device_info info;
    printf("[context, enumeration, device info]\n");
    CHECK(make_context(&d, &cfg, &ctx), "context init with the custom backend");
    CHECK(ma_context_get_devices(&ctx, &pPlay, &nPlay, &pCap, &nCap) == MA_SUCCESS && nPlay == 1 && nCap == 1, "expected one playback and one capture device (got %u/%u)", nPlay, nCap);
    CHECK(strcmp(pPlay[0].name, "Soft Driver Playback") == 0 && strcmp(pCap[0].name, "Soft Driver Capture") == 0, "device names");
    CHECK(ma_context_get_device_info(&ctx, ma_device_type_playback, NULL, &info) == MA_SUCCESS && info.nativeDataFormatCount == 1 && info.nativeDataFormats[0].format == ma_format_f32, "device info");
    { ma_device_id bad; memset(&bad, 0, sizeof(bad)); bad.custom.i = 99; CHECK(ma_context_get_device_info(&ctx, ma_device_type_playback, &bad, &info) != MA_SUCCESS, "unknown device id accepted"); }
    ma_context_uninit(&ctx); ma_ext_softdriver_uninit(&d);
    {   /* A context without the driver state must fail cleanly. */
        ma_context c2; ma_context_config cc = ma_context_config_init(); ma_backend b[1]; b[0] = ma_backend_custom; cc.custom.onContextInit = NULL;
        CHECK(ma_context_init(b, 1, &cc, &c2) != MA_SUCCESS, "custom backend without callbacks must not initialize");
    }
}

static void test_realtime_playback(void)
{
    ma_ext_softdriver d; ma_context ctx; ma_device dev; ma_device_config dc; ma_ext_softdriver_config cfg = ma_ext_softdriver_config_init(); tone_state t; static float rec[48000*3*2]; ma_uint64 n; ma_uint32 ch, sr; ma_ext_softdriver_stats st; double resid, amp;
    printf("[real-time playback: pacing, continuity, recording]\n");
    cfg.recordFrames = 48000*3;
    CHECK(make_context(&d, &cfg, &ctx), "ctx");
    t.phase = 0; t.step = 2*PI*440.0/48000.0; t.amp = 0.25f; t.channels = 2; t.calls = 0;
    dc = ma_device_config_init(ma_device_type_playback); dc.playback.format = ma_format_f32; dc.playback.channels = 2; dc.sampleRate = 48000; dc.periodSizeInFrames = 480; dc.dataCallback = play_tone; dc.pUserData = &t;
    CHECK(ma_device_init(&ctx, &dc, &dev) == MA_SUCCESS, "device init");
    CHECK(strcmp(ma_get_backend_name(dev.pContext->backend), "Custom") == 0, "backend name");
    CHECK(ma_device_start(&dev) == MA_SUCCESS, "start");
    usleep(1200*1000);
    CHECK(ma_device_stop(&dev) == MA_SUCCESS, "stop");
    ma_device_uninit(&dev);
    ma_ext_softdriver_get_stats(&d, 0, &st);
    printf("  1.2 s: %llu callbacks, interval mean %.3f ms (min %.3f max %.3f), late %llu, longest callback %.3f ms\n", (unsigned long long)st.callbacks, st.meanIntervalMs, st.minIntervalMs, st.maxIntervalMs, (unsigned long long)st.lateCallbacks, st.maxCallbackMs);
    CHECK(st.callbacks >= 112 && st.callbacks <= 124, "callback count %llu not near 120", (unsigned long long)st.callbacks);
    CHECK(fabs(st.meanIntervalMs - 10.0) < 0.5, "mean interval %.3f ms", st.meanIntervalMs);
    CHECK(st.lateCallbacks <= 3, "too many late callbacks: %llu", (unsigned long long)st.lateCallbacks);
    n = ma_ext_softdriver_read_recording(&d, rec, 48000*3, &ch, &sr);
    CHECK(n >= 112*480 && ch == 2 && sr == 48000, "recording: %llu frames, %u ch, %u Hz", (unsigned long long)n, ch, sr);
    amp = fit_sine(rec, 2, 0, 480, n - 480, 440.0, 48000.0, &resid);
    printf("  recorded tone: amplitude %.6f (expect 0.25), residual %.2e (%.1f dB below), %llu frames\n", amp, resid, db(resid/0.25), (unsigned long long)n);
    CHECK(fabs(amp - 0.25) < 1e-4 && resid < 1e-5, "output path is not transparent (amp %.6f resid %.2e): a period was dropped or repeated", amp, resid);
    ma_context_uninit(&ctx); ma_ext_softdriver_uninit(&d);
}

static void test_conversion_chain(void)
{
    /* The application asks for s16 mono 44.1 kHz, the driver runs f32 stereo 48 kHz: miniaudio must convert, resample and upmix. */
    int useExt;
    printf("[conversion chain: app s16/mono/44.1k  ->  driver f32/stereo/48k]\n");
    for (useExt = 0; useExt < 2; useExt++) {
        ma_ext_softdriver d; ma_context ctx; ma_device dev; ma_device_config dc; ma_ext_softdriver_config cfg = ma_ext_softdriver_config_init(); tone_state t; static float rec[48000*3*2]; ma_ext_resampler_config rs = ma_ext_resampler_config_init(ma_ext_resampler_quality_good);
        ma_uint64 n; ma_uint32 ch, sr; double resid, amp; ma_uint32 pc = 0;
        cfg.realtime = MA_FALSE; cfg.stopAfterFrames = 96000; cfg.recordFrames = 96000; cfg.grantedSampleRate = 48000; cfg.grantedChannels = 2;
        CHECK(make_context(&d, &cfg, &ctx), "ctx");
        t.phase = 0; t.step = 2*PI*1000.0/44100.0; t.amp = 0.5f; t.channels = 1; t.calls = 0;
        dc = ma_device_config_init(ma_device_type_playback); dc.playback.format = ma_format_s16; dc.playback.channels = 1; dc.sampleRate = 44100; dc.dataCallback = play_tone_s16; dc.pUserData = &t; dc.periodSizeInFrames = 441;
        if (useExt) { dc.resampling.algorithm = ma_resample_algorithm_custom; dc.resampling.pBackendVTable = ma_ext_resampler_get_vtable(); dc.resampling.pBackendUserData = &rs; }
        CHECK(ma_device_init(&ctx, &dc, &dev) == MA_SUCCESS, "device init (ext resampler: %d)", useExt);
        CHECK(dev.playback.internalChannels == 2 && dev.playback.internalSampleRate == 48000 && dev.playback.internalFormat == ma_format_f32, "driver did not grant f32/2/48000 (%d/%u/%u)", (int)dev.playback.internalFormat, dev.playback.internalChannels, dev.playback.internalSampleRate);
        ma_device_start(&dev);
        for (pc = 0; pc < 400; pc++) { ma_ext_softdriver_stats st; ma_ext_softdriver_get_stats(&d, 0, &st); if (st.frames >= 96000) break; usleep(5000); }
        ma_device_stop(&dev); ma_device_uninit(&dev);
        n = ma_ext_softdriver_read_recording(&d, rec, 96000, &ch, &sr);
        amp = fit_sine(rec, 2, 0, 4000, n - 2000, 1000.0, 48000.0, &resid);
        {   double amp1 = fit_sine(rec, 2, 1, 4000, n - 2000, 1000.0, 48000.0, NULL), ref = 0.5*32767.0/32768.0;
            printf("  %-14s recorded %llu frames: 1 kHz amplitude L %.5f R %.5f (expect %.5f), distortion+noise %.1f dB below the tone\n", useExt ? "ext resampler" : "stock linear", (unsigned long long)n, amp, amp1, ref, db(resid/(ref/sqrt(2.0))));
            CHECK(n >= 90000 && ch == 2 && sr == 48000, "recording shape");
            CHECK(fabs(amp - amp1) < 1e-6, "mono to stereo upmix is not identical on both channels");
            if (useExt) { CHECK(fabs(amp - ref) < 0.002, "amplitude %.5f vs %.5f", amp, ref); CHECK(db(resid/(ref/sqrt(2.0))) < -70.0, "distortion too high: %.1f dB", db(resid/(ref/sqrt(2.0)))); } }
        ma_context_uninit(&ctx); ma_ext_softdriver_uninit(&d);
    }
}

typedef struct { ma_uint64 frames; double phaseSum; double sumSq; float* pCopy; ma_uint64 cap; } cap_state;
static void capture_cb(ma_device* dev, void* out, const void* in, ma_uint32 n)
{
    cap_state* c = (cap_state*)dev->pUserData; const float* f = (const float*)in; ma_uint32 i; ma_uint64 base = LD(c->frames); (void)out;
    for (i = 0; i < n && base + i < c->cap; i++) { c->pCopy[base + i] = f[i]; }
    __atomic_store_n(&c->frames, base + n, __ATOMIC_RELEASE);
}
static void echo_cb(ma_device* dev, void* out, const void* in, ma_uint32 n) { (void)dev; memcpy(out, in, sizeof(float)*n*2); }

static void test_capture_and_duplex(void)
{
    ma_ext_softdriver d; ma_context ctx; ma_device dev; ma_device_config dc; ma_ext_softdriver_config cfg = ma_ext_softdriver_config_init(); cap_state cs; double resid, amp; static float rec[48000*2*2]; ma_uint64 n; ma_uint32 pc;
    printf("[capture and duplex]\n");
    cfg.realtime = MA_FALSE; cfg.stopAfterFrames = 48000; cfg.recordFrames = 48000; cfg.captureToneHz = 1000.0f; cfg.captureAmplitude = 0.5f;
    CHECK(make_context(&d, &cfg, &ctx), "ctx");
    cs.frames = 0; cs.cap = 48000; cs.pCopy = (float*)calloc(48000, sizeof(float));
    dc = ma_device_config_init(ma_device_type_capture); dc.capture.format = ma_format_f32; dc.capture.channels = 1; dc.sampleRate = 48000; dc.dataCallback = capture_cb; dc.pUserData = &cs;
    CHECK(ma_device_init(&ctx, &dc, &dev) == MA_SUCCESS, "capture init");
    ma_device_start(&dev); for (pc = 0; pc < 400 && LD(cs.frames) < 48000; pc++) usleep(5000); ma_device_stop(&dev); ma_device_uninit(&dev);
    amp = fit_sine(cs.pCopy, 1, 0, 480, 47000, 1000.0, 48000.0, &resid);
    printf("  capture: %llu frames, tone amplitude %.5f (expect 0.5), residual %.2e\n", (unsigned long long)LD(cs.frames), amp, resid);
    CHECK(LD(cs.frames) >= 48000 && fabs(amp - 0.5) < 1e-4 && resid < 1e-5, "capture signal wrong");
    free(cs.pCopy);
    ma_context_uninit(&ctx); ma_ext_softdriver_uninit(&d);

    /* Duplex echo: what is captured is played, so the recording contains the capture tone. */
    CHECK(make_context(&d, &cfg, &ctx), "ctx2");
    dc = ma_device_config_init(ma_device_type_duplex); dc.capture.format = ma_format_f32; dc.capture.channels = 2; dc.playback.format = ma_format_f32; dc.playback.channels = 2; dc.sampleRate = 48000; dc.dataCallback = echo_cb;
    CHECK(ma_device_init(&ctx, &dc, &dev) == MA_SUCCESS, "duplex init");
    ma_device_start(&dev); for (pc = 0; pc < 400; pc++) { ma_ext_softdriver_stats st; ma_ext_softdriver_get_stats(&d, 0, &st); if (st.frames >= 48000) break; usleep(5000); } ma_device_stop(&dev); ma_device_uninit(&dev);
    n = ma_ext_softdriver_read_recording(&d, rec, 48000, NULL, NULL);
    {   /* miniaudio pre-fills the duplex buffer, so the echo starts after a few periods of silence. Measure that latency, then require a clean tone. */
        ma_uint64 first = 0; while (first < n && fabsf(rec[first*2 + 1]) < 1e-6f) first++;
        amp = fit_sine(rec, 2, 1, first + 480, n - 480, 1000.0, 48000.0, &resid);
        printf("  duplex echo: %llu frames, silent for the first %llu frames (%.1f periods of 480), then tone amplitude %.5f, residual %.2e\n", (unsigned long long)n, (unsigned long long)first, (double)first/480.0, amp, resid);
        CHECK(n >= 47000 && first <= 4*480, "duplex start-up latency %llu frames is larger than expected (4 periods)", (unsigned long long)first);
        CHECK(fabs(amp - 0.5) < 1e-4 && resid < 1e-5, "duplex echo is not a clean copy of the capture signal (amp %.5f resid %.2e)", amp, resid);
    }
    ma_context_uninit(&ctx); ma_ext_softdriver_uninit(&d);
}

static void test_stale_output_buffer(void)
{
    /* A hardware driver may call back before the device is marked started and may hand over a buffer that still holds old data.
       miniaudio must not play that stale data: the output must be silence until real audio is available. */
    ma_ext_softdriver d; ma_context ctx; ma_device dev; ma_device_config dc; ma_ext_softdriver_config cfg = ma_ext_softdriver_config_init(); static float rec[48000*2]; ma_uint64 n, i, stale = 0, nonzero = 0; ma_uint32 pc; int attempt, worstAttempt = 0;
    printf("[stale output buffer handed over before the device is started (duplex)]\n");
    cfg.realtime = MA_FALSE; cfg.stopAfterFrames = 48000; cfg.recordFrames = 48000; cfg.deliverBeforeStarted = MA_TRUE; cfg.outputPrefill = 0.77f;
    for (attempt = 0; attempt < 5; attempt++) {
        ma_uint64 s = 0;
        CHECK(make_context(&d, &cfg, &ctx), "ctx");
        dc = ma_device_config_init(ma_device_type_duplex); dc.capture.format = ma_format_f32; dc.capture.channels = 2; dc.playback.format = ma_format_f32; dc.playback.channels = 2; dc.sampleRate = 48000; dc.dataCallback = echo_cb; dc.periodSizeInFrames = 480;
        CHECK(ma_device_init(&ctx, &dc, &dev) == MA_SUCCESS, "duplex init");
        ma_device_start(&dev); for (pc = 0; pc < 400; pc++) { ma_ext_softdriver_stats st; ma_ext_softdriver_get_stats(&d, 0, &st); if (st.frames >= 48000) break; usleep(2000); } ma_device_stop(&dev); ma_device_uninit(&dev);
        n = ma_ext_softdriver_read_recording(&d, rec, 48000, NULL, NULL);
        for (i = 0; i < n*2; i++) { if (fabsf(rec[i] - 0.77f) < 1e-6f) s++; }
        if (s > stale) { stale = s; worstAttempt = attempt; } for (i = 0; i < n*2; i++) if (rec[i] != 0.0f) nonzero++;
        ma_context_uninit(&ctx); ma_ext_softdriver_uninit(&d);
    }
    printf("  5 runs: worst run played %llu samples of stale data (attempt %d)\n", (unsigned long long)stale, worstAttempt);
    CHECK(stale == 0, "%llu samples of stale buffer contents were sent to the output", (unsigned long long)stale);
    (void)nonzero;
}

static void test_restart_stress(void)
{
    ma_ext_softdriver d; ma_context ctx; ma_device dev; ma_device_config dc; ma_ext_softdriver_config cfg = ma_ext_softdriver_config_init(); tone_state t; int i, bad = 0; ma_uint64 last = 0;
    printf("[start/stop stress: 60 cycles, uninit while running]\n");
    cfg.realtime = MA_FALSE;
    CHECK(make_context(&d, &cfg, &ctx), "ctx");
    t.phase = 0; t.step = 0.1; t.amp = 0.1f; t.channels = 2; t.calls = 0;
    dc = ma_device_config_init(ma_device_type_playback); dc.playback.format = ma_format_f32; dc.playback.channels = 2; dc.sampleRate = 48000; dc.periodSizeInFrames = 96; dc.dataCallback = play_tone; dc.pUserData = &t;
    CHECK(ma_device_init(&ctx, &dc, &dev) == MA_SUCCESS, "init");
    for (i = 0; i < 60; i++) {
        ma_uint64 before = LD(t.calls); int k;
        if (ma_device_start(&dev) != MA_SUCCESS) { bad++; break; }
        for (k = 0; k < 200 && LD(t.calls) == before; k++) usleep(500);
        if (LD(t.calls) == before) bad++;
        if (ma_device_stop(&dev) != MA_SUCCESS) { bad++; break; }
        { ma_uint64 after = LD(t.calls); usleep(2000); if (LD(t.calls) != after) bad++; }     /* No callbacks may arrive after stop returns. */
        last = LD(t.calls);
    }
    CHECK(bad == 0, "%d cycles misbehaved (no data after start, or data after stop)", bad);
    printf("  60 cycles completed, %llu callbacks in total\n", (unsigned long long)last);
    ma_device_start(&dev); usleep(20000); ma_device_uninit(&dev);   /* Uninit while running. */
    ma_context_uninit(&ctx); ma_ext_softdriver_uninit(&d);
}

static int g_stopped = 0, g_rerouted = 0, g_started = 0;
static void on_note(const ma_device_notification* n)
{
    if (n->type == ma_device_notification_type_stopped)  __atomic_add_fetch(&g_stopped, 1, __ATOMIC_SEQ_CST);
    if (n->type == ma_device_notification_type_rerouted) __atomic_add_fetch(&g_rerouted, 1, __ATOMIC_SEQ_CST);
    if (n->type == ma_device_notification_type_started)  __atomic_add_fetch(&g_started, 1, __ATOMIC_SEQ_CST);
}

static void test_faults(void)
{
    ma_ext_softdriver d; ma_context ctx; ma_device dev; ma_device_config dc; ma_ext_softdriver_config cfg = ma_ext_softdriver_config_init(); tone_state t; int k; ma_uint64 c0, c1;
    printf("[faults: notifications from a custom backend (patch 0005)]\n");
    CHECK(make_context(&d, &cfg, &ctx), "ctx");
    t.phase = 0; t.step = 0.1; t.amp = 0.1f; t.channels = 2; t.calls = 0;
    dc = ma_device_config_init(ma_device_type_playback); dc.playback.format = ma_format_f32; dc.playback.channels = 2; dc.sampleRate = 48000; dc.dataCallback = play_tone; dc.pUserData = &t; dc.notificationCallback = on_note;
    CHECK(ma_device_init(&ctx, &dc, &dev) == MA_SUCCESS, "init");
    ma_device_start(&dev); usleep(100000);
    CHECK(__atomic_load_n(&g_started, __ATOMIC_SEQ_CST) == 1, "miniaudio did not post `started` (%d)", g_started);
    ma_ext_softdriver_simulate_reroute(&d, 0);
    for (k = 0; k < 100 && !__atomic_load_n(&g_rerouted, __ATOMIC_SEQ_CST); k++) usleep(5000);
    CHECK(LD(g_rerouted) == 1, "reroute notification not delivered (%d)", LD(g_rerouted));
    c0 = LD(t.calls); usleep(60000); c1 = LD(t.calls); CHECK(c1 > c0, "data stopped flowing after a reroute notification");
    ma_ext_softdriver_simulate_disconnect(&d, 0);
    for (k = 0; k < 100 && !__atomic_load_n(&g_stopped, __ATOMIC_SEQ_CST); k++) usleep(5000);
    CHECK(LD(g_stopped) == 1, "disconnect did not produce a stopped notification (%d)", LD(g_stopped));
    c0 = LD(t.calls); usleep(60000); c1 = LD(t.calls); CHECK(c0 == c1, "data kept flowing after the device disconnected (%llu -> %llu)", (unsigned long long)c0, (unsigned long long)c1);
    printf("  started %d, rerouted %d, stopped %d (device later stopped by the application is allowed to add one more)\n", LD(g_started), LD(g_rerouted), LD(g_stopped));
    ma_device_stop(&dev); ma_device_uninit(&dev);
    ma_context_uninit(&ctx); ma_ext_softdriver_uninit(&d);
}

static void test_engine_end_to_end(void)
{
    /* The same engine renders the same frames through the device path and through a direct read. They must match bit for bit. */
    ma_ext_softdriver d; ma_context ctx; ma_engine eng, ref; ma_engine_config ec; ma_sound s1, s2; ma_ext_softdriver_config cfg = ma_ext_softdriver_config_init(); static float rec[48000*2], dir[48000*2]; ma_uint64 n, i; ma_uint32 pc;
    printf("[engine on the soft driver vs. direct rendering]\n");
    cfg.realtime = MA_FALSE; cfg.stopAfterFrames = 48000; cfg.recordFrames = 48000;
    CHECK(make_context(&d, &cfg, &ctx), "ctx");
    ec = ma_engine_config_init(); ec.pContext = &ctx; ec.channels = 2; ec.sampleRate = 48000; ec.periodSizeInFrames = 480; ec.noAutoStart = MA_TRUE;
    CHECK(ma_engine_init(&ec, &eng) == MA_SUCCESS, "engine init on the custom backend");
    CHECK(ma_sound_init_from_file(&eng, "/tmp/rt/tone.wav", MA_SOUND_FLAG_DECODE | MA_SOUND_FLAG_NO_SPATIALIZATION, NULL, NULL, &s1) == MA_SUCCESS, "sound");
    ma_sound_set_looping(&s1, MA_TRUE); ma_sound_set_pitch(&s1, 1.25f); ma_sound_set_volume(&s1, 0.7f); ma_sound_set_pan(&s1, -0.3f); ma_sound_start(&s1);
    CHECK(ma_engine_start(&eng) == MA_SUCCESS, "engine start");
    for (pc = 0; pc < 600; pc++) { ma_ext_softdriver_stats st; ma_ext_softdriver_get_stats(&d, 0, &st); if (st.frames >= 48000) break; usleep(5000); }
    ma_engine_stop(&eng);
    n = ma_ext_softdriver_read_recording(&d, rec, 48000, NULL, NULL);
    ma_sound_uninit(&s1); ma_engine_uninit(&eng);

    ec = ma_engine_config_init(); ec.noDevice = MA_TRUE; ec.channels = 2; ec.sampleRate = 48000;
    CHECK(ma_engine_init(&ec, &ref) == MA_SUCCESS, "reference engine");
    CHECK(ma_sound_init_from_file(&ref, "/tmp/rt/tone.wav", MA_SOUND_FLAG_DECODE | MA_SOUND_FLAG_NO_SPATIALIZATION, NULL, NULL, &s2) == MA_SUCCESS, "ref sound");
    ma_sound_set_looping(&s2, MA_TRUE); ma_sound_set_pitch(&s2, 1.25f); ma_sound_set_volume(&s2, 0.7f); ma_sound_set_pan(&s2, -0.3f); ma_sound_start(&s2);
    for (i = 0; i < 48000; i += 480) { ma_uint64 got; ma_engine_read_pcm_frames(&ref, dir + i*2, 480, &got); }
    ma_sound_uninit(&s2); ma_engine_uninit(&ref);
    { ma_uint64 diffs = 0, first = 0; double maxd = 0, rms = 0; for (i = 0; i < n*2; i++) { double dd = fabs((double)rec[i] - dir[i]); if (dd > 0) { if (!diffs) first = i/2; diffs++; if (dd > maxd) maxd = dd; } rms += (double)rec[i]*rec[i]; }
      printf("  %llu frames via the device vs direct: %llu differing samples (first at frame %llu), max difference %.3e, signal rms %.3f\n", (unsigned long long)n, (unsigned long long)diffs, (unsigned long long)first, maxd, sqrt(rms/(double)(n*2)));
      CHECK(n == 48000, "recorded %llu frames", (unsigned long long)n);
      CHECK(rms > 1.0, "output is silent");
      CHECK(diffs == 0, "device path differs from direct rendering in %llu samples", (unsigned long long)diffs); }
    ma_context_uninit(&ctx); ma_ext_softdriver_uninit(&d);
}

int main(void)
{
    signal(SIGALRM, on_alarm); alarm(240);
    test_enumeration(); test_realtime_playback(); test_conversion_chain(); test_capture_and_duplex(); test_stale_output_buffer(); test_restart_stress(); test_faults(); test_engine_end_to_end();
    printf("\n%d checks, %d failed: %s\n", g_checks, g_fails, g_fails ? "FAIL" : "PASS");
    return g_fails != 0;
}
