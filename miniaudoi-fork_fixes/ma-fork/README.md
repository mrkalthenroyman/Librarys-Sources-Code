# miniaudio fork (patch stack + extensions)

`upstream/miniaudio.h` is the **unmodified** upstream header (0.11.26, SHA-256 in `upstream/SHA256SUMS`).
Everything we change in the library is a numbered patch in `patches/`, applied in order by `tools/apply-patches.sh` into `build/miniaudio.h`.
New functionality lives in `ext/` and only uses miniaudio's public API, so it survives upstream updates unchanged. Never edit `upstream/`.

    make header                    # build/miniaudio.h = upstream + patches
    make check check-tsan          # every gate that runs on a POSIX host (a few minutes with sanitizers)
    make pcm-rb-overflow          # focused PCM ring-buffer arithmetic regression
    make pcm-dynamic-channels     # wide BPF arithmetic and dynamic channel-count regression
    make pcm-bpf-range            # widened BPF and checked PCM frame-range regression
    make backend-size-guards      # PulseAudio/JACK allocation-size regression
    make audio4-size-guards       # NetBSD/OpenBSD audio(4) size regression
    make oss-size-guards          # OSS fragment and I/O size regression
    make opensl-size-guards       # OpenSL per-period and aggregate size regression
    make rt-audit                  # Linux/glibc only
    tools/update-upstream.sh <tag> # per patch: APPLIES / ALREADY UPSTREAM (delete it) / CONFLICT (rebase by hand)

## Library patches

Patch 0008 adds make size-max, patch 0009 adds make pcm-rb-overflow, patch 0010 adds make pcm-dynamic-channels, and patches 0011-0017 add widened BPF/frame-range and device-backend size guards; these focused targets are included in make check. Full-header CI run #65 passed on Ubuntu 24.04 x86_64/GCC with the ordered patch stack 0001-0017. MinGW is a compile-only Windows check, not a Windows runtime test.
| # | What | Evidence | Verified on |
|---|------|----------|-------------|
| 0001 | Upstream `dev` fixes not in 0.11.26: WASAPI reroute/leak/NULL-client fixes, AAudio performance profile kept on reroute, resource-manager job-order races, decoder VFS handle leak, engine init leak, seek resampler reset, dr_wav/dr_flac/dr_mp3 hardening, JACK error silencing | read from the upstream diff | Linux build and tests; **compiles for Windows (MinGW, not executed)**. The WASAPI/AAudio/JACK logic itself is untested. |
| 0002 | dr_flac: 32-bit LPC prediction in unsigned arithmetic (signed overflow is UB on corrupt streams) | fuzzing: 87-114 failures per 700 mutated FLACs -> 0 of 4200 | Linux ASan+UBSan; valid-file output bit-identical |
| 0003 | Linux: `ma_semaphore` uses `sem_t` (futex) so the audio thread takes no user-space lock when a streamed sound posts a job | rt-audit: 131 -> 0 mutex locks on the audio thread (streamed), 135 -> 0 (everything) | Linux, TSan stress (600k posts/waits exact), 64 concurrent async loads |
| 0004 | `ma_resampler_set_rate_ratio` used a denominator of 1000 (pitch/doppler quantized to 0.1%, ratio 1.0004 became exactly 1.0; the linear resampler already used 1,000,000). Also guards a float-to-uint overflow (UB) for huge ratios in both functions | before: 1,000,000 vs ideal 999,600 output frames; UBSan caught `1e+10 outside unsigned int` | Linux, ASan+UBSan+float-cast-overflow |
| 0005 | Public `ma_device_post_notification_{started,stopped,rerouted,interruption_began,interruption_ended}`. Custom backends had no way to tell the application about a disconnect or driver reset | soft driver test: reroute and disconnect notifications delivered, data stops | Linux |
| 0006 | Duplex playback: whatever could not be produced (device not yet started, capture underrun) is now silence. It used to leave the backend's output buffer untouched, i.e. stale audio or uninitialized memory went to the speakers | deterministic repro: 960 stale samples reached the output before, 0 after | Linux, ASan+UBSan+TSan |
| 0007 | f32 -> integer conversions: NaN becomes 0 (was UB), and the SSE2 f32->s16 path now clips before scaling. Before, any |x| above about 65536 (and NaN) came out as **-32768**, so a huge positive sample was a full-scale negative click | 1e30 and 3.4e38 gave -32768; 3 UBSan reports -> 0; 1059 converter checks | Linux (SSE2 path). The NEON path was not changed and not run. |
| 0008 | Preserve the full 64-bit `size_t` fallback when `SIZE_MAX` is unavailable; replace both preprocessor comparisons against typed `MA_SIZE_MAX` with `MA_SIZE_MAX_IS_64BIT` | Full generated-header regression verifies width flag, `MA_SIZE_MAX == (size_t)-1`, `ma_copy_memory_64()` and `ma_zero_memory_64()` | Ubuntu 24.04 x86_64/GCC: complete patch stack 0001-0008 applies; `make size-max` passes in normal and `MA_NO_STDINT` configurations under ASan/UBSan/float-cast-overflow. 32-bit and native platform builds remain pending. |
| 0009 | Check PCM frame-to-byte conversions for all six `ma_pcm_rb_*` acquire/commit/seek APIs; preserve generic `ma_rb_commit_read/write` overflow guards and `ma_rb_seek_write` offset bound | `tests/pcm_rb_size_overflow.c`; `make pcm-rb-overflow` covers representable >4 GiB requests, size_t rejection, capacity clamping, all six wrappers and generic commit/seek bounds | Ubuntu 24.04 x86_64/GCC: full stack 0001-0009 applies; `make size-max pcm-rb-overflow` passes. PCM RB suite: 34 checks in default and 34 in `MA_NO_STDINT`, ASan/UBSan/float-cast-overflow. 32-bit runtime and native platform builds remain pending. |
| 0010 | Widen BPF before narrowing in `ma_pcm_rb_init_ex()`, validate `ma_format`, preserve dynamic channel counts, check `ma_delay` allocation arithmetic in `ma_uint64` and use `size_t` for sample indexing | `tests/pcm_dynamic_channels.c`; `make pcm-dynamic-channels` covers 255 channels, BPF above `UINT32_MAX`, exact oversized delay allocation requests, `ma_uint64` product overflow, invalid formats/channels and operation with `MA_MAX_CHANNELS=32` | Ubuntu 24.04 x86_64/GCC: full stack 0001-0010 applies; `make size-max pcm-rb-overflow pcm-dynamic-channels` passes. Dynamic channel suite: 14 checks in default and 14 with `MA_MAX_CHANNELS=32`, ASan/UBSan/float-cast-overflow. 32-bit runtime and native platform builds remain pending. | 
| 0011 | Widen public bytes-per-frame to ma_uint64 and guard PCM frame-to-byte ranges across core helpers | tests/pcm_bpf_range.c; make pcm-bpf-range covers normal ranges and overflow rejection in default, MA_NO_STDINT and MA_MAX_CHANNELS=32 builds | Ubuntu 24.04 x86_64/GCC: full stack 0001-0011 applies; all three BPF range variants passed. Device I/O is disabled in this focused test, so it does not validate native backends. |
| 0012 | Guard DirectSound DWORD buffer sizes and two-period silent padding; check WinMM period, heap, WAVEHDR and pointer-offset arithmetic | Full-header CI includes warnings, smoke, win-compile and existing PCM tests | Ubuntu 24.04 x86_64/GCC: run #32 passed. MinGW is compile-only; no Windows runtime/audio device tested. One non-fatal C89 -Wlong-long warning remains tracked. |
| 0013 | Guard PulseAudio uint32 buffer attributes with server-default sentinels; widen Pulse BPF; check JACK initial/dynamic intermediary buffers and port arrays | tests/backend_size_guards.c; make backend-size-guards calls the actual internal helpers without opening a sound device | Ubuntu 24.04 x86_64/GCC: run #33 passed and BACKEND_SIZE_GUARD_RESULT=PASS. No real PulseAudio/JACK device was opened. 32-bit, ARM, macOS/CoreAudio, Android/OpenSL and BSD runtime matrices remain pending. |
| 0014 | Check CoreAudio variable-length AudioBufferList descriptor/data layout and UInt32 per-buffer byte limits; use checked PCM byte ranges for sndio read/write and retain the size_t result type | tests/backend_layout_size_guards.c; make backend-layout-size-guards exercises the actual layout helper in interleaved/planar, overflow and invalid-argument cases | Ubuntu 24.04 x86_64/GCC: full-header run #36 passed; 8 checks in default and 8 with MA_NO_STDINT. No native CoreAudio SDK/device or BSD sndio runtime was run; sndio short-I/O semantics remain unchanged and need separate review. |
| 0015 | Guard audio(4) NetBSD/OpenBSD period-size calculations and POSIX read/write byte ranges; use ssize_t/SSIZE_MAX and wide byte-to-frame conversion | tests/audio4_size_guards.c; make audio4-size-guards validates size bounds, transactional failures and s16 stereo frame counts | Ubuntu 24.04 x86_64/GCC: full-header CI run #43 passed; 10 checks in default and 10 with MA_NO_STDINT. No native BSD audio(4) headers/device runtime; MinGW is compile-only. |
| 0016 | Check OSS fragment request bounds, issue SETFRAGMENT immediately after open, query actual buffer geometry, and guard ssize_t read/write byte ranges | tests/oss_size_guards.c; make oss-size-guards (15 focused checks) | Full-header CI run #56 passed on Ubuntu 24.04 x86_64/GCC; 15 checks passed in default and MA_NO_STDINT. Test is MA_NO_DEVICE_IO; no native OSS device/runtime. |
| 0017 | OpenSL ES: check each Simple Buffer Queue period against the Enqueue `SLuint32` limit; validate aggregate frame/byte counts and period offsets; integrate guards into capture/playback init, callbacks and start without changing public device layout | `tests/opensl_size_guards.c`; `make opensl-size-guards` runs 12 focused checks in default and `MA_NO_STDINT` configurations; included in `make check` | Ubuntu 24.04 x86_64/GCC: full-header run #65 passed; `OPENSL_SIZE_GUARD_RESULT=PASS checks=12` in both configurations. Uses `MA_NO_DEVICE_IO`; does not compile the `MA_ANDROID` backend or constitute Android NDK/device runtime validation. |

## Extensions (`ext/`, additive)
| File | Provides | Verified |
|------|----------|----------|
| `ma_ext_nodes.h` | `ma_ext_reverb_node` (Freeverb-style), `ma_ext_limiter_node` (look-ahead, hard ceiling guarantee), `ma_ext_binaural_node` | 59 + 143 checks, ASan/UBSan/TSan, mutation-tested |
| `ma_ext_resampler.h` | High quality windowed-sinc `ma_resampling_backend` (fast/good/best), exact drift-free timeline, usable by `ma_resampler`, `ma_data_converter`, devices and the engine's pitch/doppler path | 182 checks, ASan/UBSan/TSan, mutation-tested |
| `ma_ext_softdriver.h` | A callback-driven custom backend that behaves like ASIO/PortAudio/SDL callbacks, with a recorder and fault simulation. Template for wrapping real APIs. | 65 checks incl. engine output bit-identical to direct rendering; ASan/UBSan/TSan |

### Measured behavior (see the tests for the exact numbers)
* **Reverb / limiter:** decay, room size, damping, bit-exact dry path, bit-identical output for any block size, 60 s stability, NaN/Inf immunity, ceiling held under signals 50x over threshold. Limiter latency = lookahead-1 frames. No listening evaluation was done: judge the reverb's sound yourself.
* **Binaural:** parametric spherical-head model, **not a measured HRTF**. Interaural time difference matches the Woodworth model to 0.00001 frame (0.656 ms at 90 deg); level difference matches the head-shadow filter theory within 0.01 dB. Elevation and front/back cues are heuristics and weak. Frontal sources are not spectrally flat (about -4 dB at 4 kHz, a property of the model). Latency 1 frame.
* **Resampler vs the stock linear one (stereo 44.1k -> 48k):** passband flat to 70% (good) / 80% (best) of Nyquist at 97-137 dB signal-to-distortion, versus the stock resampler which is already 0.29 dB down at 20% of Nyquist and -6 dB at 90%. Tones far above Nyquist are rejected by 90-130 dB (stock: ~21 dB). **Limitation:** a tone within ~4% above the output Nyquist is rejected by only ~31 dB (good) / ~49 dB (best), about the same as stock for `good`: this is the transition band of any finite filter. **Cost:** `good` runs ~90x real time per stereo stream (about 1.1% of a core), `best` ~46x, `fast` ~160x, against ~1500x for the stock linear resampler. Use it where quality matters, not on hundreds of simultaneous pitched voices.
* **Soft driver:** 10.002 ms mean callback interval, 0 late callbacks in 1.2 s, recorded output transparent (residual -156 dB), conversion chain s16/mono/44.1k -> f32/stereo/48k at -92 dB distortion with the extension resampler (-62 dB with the stock one).

### Real-time audit (`make rt-audit`)
Counts malloc/free/mutex/cond-wait/sleep/file-read on the thread that renders the engine, 3400 blocks per scenario, 12 scenarios: decoded and streamed sounds, spatialization, pitch/resampling, lpf+delay chain, concurrent control-thread changes, reverb+limiter, binaural, the extension resampler for pitch, all combined. **Zero of every kind in every scenario.** The auditor is validated by a positive control (a deliberate malloc/usleep in the window is detected at -O2).

## Findings that are NOT patched (decisions for you)
* **s16 -> f32 -> s16 is not transparent:** every non-zero sample loses exactly 1 LSB (upstream divides by 32768 on the way in and multiplies by 32767 with truncation on the way out; u8 has the same issue for 47 of 256 values). Making the pair exact changes the output of every user bit for bit, so it should be a deliberate, listened-to decision.
* **Duplex start-up latency:** miniaudio inserts 3 silent periods (1440 frames at 480) before a duplex echo starts.
* **dr_flac CPU-capability detection:** 3 data races reported by TSan (global flags written with identical values by concurrent decoder inits). Upstream, harmless in practice, not patched.
* **dr_flac `*_64_s64` predictors** still use signed arithmetic (need ~2^63 values to overflow; never hit by fuzzing).
* **WAV and MP3 fuzzing found no crash** in either version (700 mutations each), so the dr_wav/dr_mp3 hardening in 0001 is unproven by us.

## Not done, and why
* **ASIO / WDM-KS backends.** Not written blind: the ASIO interface comes from Steinberg's SDK, whose licence you must review first, and there is no way to run it here. What is ready: `ma_ext_softdriver.h` (the exact callback-driven shape), patch 0005 (driver reset requests can reach the application), and the notes at the top of that file on how each backend callback maps. WASAPI exclusive mode and IAudioClient3 low-latency are already in miniaudio.
* **Measured HRTF datasets** (licence decision) and **echo cancellation / noise suppression**.
* **Platforms not run:** WASAPI, CoreAudio, AAudio, OpenSL, JACK, ALSA/Pulse hardware, macOS, Android, 32-bit, ARM/NEON. Windows is compile-checked only (`make win-compile`).

## Windows / MSYS2
`warnings`, `sanitize`-style targets should work under MSYS2 (MinGW-w64, winpthreads) but have not been run there. `rt-audit` (ld `--wrap`, glibc `backtrace`) and `fuzz` (`fork`) are Linux-only: use WSL or CI. `ma_ext_softdriver.h` has a Windows thread/timer branch that is compile-checked only.

## Maintenance notes
* Small atomic helpers are duplicated across the ext headers to keep each header standalone; consolidate if you prefer.
* Keep a backup before scripted edits: while building this, a bad search pattern once clobbered `ma_ext_nodes.h` (recovered from the last delivered copy).
