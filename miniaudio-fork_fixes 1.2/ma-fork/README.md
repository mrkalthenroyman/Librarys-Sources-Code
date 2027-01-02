# miniaudio fork (patch stack + extensions)

`upstream/miniaudio.h` is the **unmodified** upstream header (0.11.26, SHA-256 in `upstream/SHA256SUMS`).
Everything we change in the library is a numbered patch in `patches/`, applied in order by `tools/apply-patches.sh` into `build/miniaudio.h`.
New functionality lives in `ext/` and only uses miniaudio's public API, so it survives upstream updates unchanged. Never edit `upstream/`.

    make header                    # build/miniaudio.h = upstream + patches
    make check check-tsan          # every gate that runs on a POSIX host (a few minutes with sanitizers)
    make rt-audit                  # Linux/glibc only
    tools/update-upstream.sh <tag> # per patch: APPLIES / ALREADY UPSTREAM (delete it) / CONFLICT (rebase by hand)

## Library patches
| # | What | Evidence | Verified on |
|---|------|----------|-------------|
| 0001 | Upstream `dev` fixes not in 0.11.26: WASAPI reroute/leak/NULL-client fixes, AAudio performance profile kept on reroute, resource-manager job-order races, decoder VFS handle leak, engine init leak, seek resampler reset, dr_wav/dr_flac/dr_mp3 hardening, JACK error silencing | **measured by structure-aware fuzzing:** `ma_dr_wav_init_memory_with_metadata` let a ~1 KB file request an allocation of about 4.27 GB (80 crashes in 24,000 mutations of the three metadata-bearing seed files, 0 after the patch); FLAC integer-overflow/shift UB: hundreds of reports, 0 after the patch | Linux build and tests; **compiles for Windows (MinGW, not executed)**. The WASAPI/AAudio/JACK logic itself is untested. |
| 0002 | dr_flac: 32-bit LPC prediction in unsigned arithmetic (signed overflow is UB on corrupt streams) | fuzzing: 87-114 failures per 700 mutated FLACs -> 0 of 4200 | Linux ASan+UBSan; valid-file output bit-identical |
| 0003 | Linux: `ma_semaphore` uses `sem_t` (futex) so the audio thread takes no user-space lock when a streamed sound posts a job | rt-audit: 131 -> 0 mutex locks on the audio thread (streamed), 135 -> 0 (everything) | Linux, TSan stress (600k posts/waits exact), 64 concurrent async loads |
| 0004 | `ma_resampler_set_rate_ratio` used a denominator of 1000 (pitch/doppler quantized to 0.1%, ratio 1.0004 became exactly 1.0; the linear resampler already used 1,000,000). Also guards a float-to-uint overflow (UB) for huge ratios in both functions | before: 1,000,000 vs ideal 999,600 output frames; UBSan caught `1e+10 outside unsigned int` | Linux, ASan+UBSan+float-cast-overflow |
| 0005 | Public `ma_device_post_notification_{started,stopped,rerouted,interruption_began,interruption_ended}`. Custom backends had no way to tell the application about a disconnect or driver reset | soft driver test: reroute and disconnect notifications delivered, data stops | Linux |
| 0006 | Duplex playback: whatever could not be produced (device not yet started, capture underrun) is now silence. It used to leave the backend's output buffer untouched, i.e. stale audio or uninitialized memory went to the speakers | deterministic repro: 960 stale samples reached the output before, 0 after | Linux, ASan+UBSan+TSan |
| 0007 | f32 -> integer conversions: NaN becomes 0 (was UB), and the SSE2 f32->s16 path now clips before scaling. Before, any |x| above about 65536 (and NaN) came out as **-32768**, so a huge positive sample was a full-scale negative click | 1e30 and 3.4e38 gave -32768; 3 UBSan reports -> 0; 1059 converter checks | Linux (SSE2 path). The NEON path was not changed and not run. |
| 0008 | dr_flac CPU-capability flags (SSE2/SSE4.1/LZCNT/NEON) and their init guard use relaxed atomics (all 26 uses, checked mechanically). They were plain globals written by the first thread to open a decoder and read by all others: a data race TSan reports on every multi-threaded FLAC start | `make flac-race`: 120 reports in 60 of 60 fresh processes before, 0 in 40 after; the earlier semaphore stress no longer reports (0 in 8 runs). **A first version of this patch missed 26 reads** (a regex excluded uses preceded by `(`) and was caught by a TSan run that happened to hit it; the race test alone cannot tell the incomplete version from the complete one, the mechanical check can | Linux TSan; decoded output unchanged (17/17 fingerprints); compiles for ARM64 and Windows |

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
* **MP3 without a LAME/Info tag:** the decoder's own 529-frame delay is not removed (files with the tag are trimmed exactly). After alignment the audio matches `lame --decode` to 0.57 LSB rms.
* **dr_flac `*_64_s64` predictors** still use signed arithmetic. 15,000 structured mutations of 24- and 32-bit FLAC (which use those paths) produced no report, so there is no evidence to justify a patch.
* **`ma_dr_*` APIs are only visible in the translation unit that defines `MINIAUDIO_IMPLEMENTATION`**, so applications cannot reach dr_wav's metadata parser from other files.
* **x87 floating point (32-bit x86 without SSE2):** intermediate values are kept at 80 bits, so any stateful float DSP, including our nodes, is no longer bit-identical across block sizes (we measured 1 ULP, 1.19e-7). Build 32-bit x86 with `-msse2 -mfpmath=sse` (MinGW i686 defaults to x87).

## Verification beyond x86-64 Linux (`make cross`, `tools/cross-test.sh`)
Smoke, converter (1059 checks), reverb/limiter (59) and binaural (143) suites pass on **ARM64 (NEON executed), ARM32 with NEON, s390x (big-endian), RISC-V 64 and x86 32-bit**. The resampler suite (182) passes on ARM64, s390x and i386 and produces the identical frame count as x86-64. Decoded output of WAV (16/24-bit, metadata chunks) and FLAC is bit-identical on all of them including big-endian; MP3 differs only by floating-point rounding (-114 to -115 dB). NaN/Inf/huge values convert identically on the NEON and the (patched) SSE2 paths. Reference decoders agree with miniaudio: MS-ADPCM, IMA-ADPCM, A-law, mu-law and every FLAC variant match sox/flac with 0 LSB difference.

## Fuzzing (`tools/fuzz-structured.sh`)
Structure-aware mutators for WAV, FLAC and MP3 (chunk/block sizes, fmt fields, metadata fields, Xing/LAME tags, ID3v2, truncations) against `ma_decoder` and the `ma_dr_*` metadata APIs, upstream vs patched, same seeds, under ASan+UBSan with an allocation cap of 256 MB. `ma_decoder` on WAV and MP3: no report in either version (about 66,500 mutations: 56,000 WAV, 10,500 MP3). FLAC and the dr_wav metadata API: see patches 0001/0002. No memory-corruption bug (ASan) was found in any parser.

## Not done, and why
* **ASIO / WDM-KS backends.** Not written blind: the ASIO interface comes from Steinberg's SDK, whose licence you must review first, and there is no way to run it here. What is ready: `ma_ext_softdriver.h` (the exact callback-driven shape), patch 0005 (driver reset requests can reach the application), and the notes at the top of that file on how each backend callback maps. WASAPI exclusive mode and IAudioClient3 low-latency are already in miniaudio.
* **Measured HRTF datasets** (licence decision) and **echo cancellation / noise suppression**.
* **Platforms not run:** WASAPI, CoreAudio, AAudio, OpenSL, JACK, ALSA/Pulse hardware, macOS, Android. Windows is compile-checked only (`make win-compile`). Other CPU architectures run the portable test suites under qemu (see above), not real hardware.

## Windows / MSYS2
`warnings`, `sanitize`-style targets should work under MSYS2 (MinGW-w64, winpthreads) but have not been run there. `rt-audit` (ld `--wrap`, glibc `backtrace`) and `fuzz` (`fork`) are Linux-only: use WSL or CI. `ma_ext_softdriver.h` has a Windows thread/timer branch that is compile-checked only.

## Maintenance notes
* Small atomic helpers are duplicated across the ext headers to keep each header standalone; consolidate if you prefer.
* Keep a backup before scripted edits: while building this, a bad search pattern once clobbered `ma_ext_nodes.h` (recovered from the last delivered copy).
