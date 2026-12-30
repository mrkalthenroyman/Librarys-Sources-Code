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
| 0001 | Upstream `dev` fixes not in 0.11.26: WASAPI reroute/leak/NULL-client fixes, AAudio performance profile kept on reroute, resource-manager job-order races, decoder VFS handle leak, engine init leak, seek resampler reset, dr_wav/dr_flac/dr_mp3 hardening, JACK error silencing | read from the upstream diff | Linux build and tests; **compiles for Windows (MinGW, not executed)**. The WASAPI/AAudio/JACK logic itself is untested. |
| 0002 | dr_flac: 32-bit LPC prediction in unsigned arithmetic (signed overflow is UB on corrupt streams) | fuzzing: 87-114 failures per 700 mutated FLACs -> 0 of 4200 | Linux ASan+UBSan; valid-file output bit-identical |
| 0003 | Linux: `ma_semaphore` uses `sem_t` (futex) so the audio thread takes no user-space lock when a streamed sound posts a job | rt-audit: 131 -> 0 mutex locks on the audio thread (streamed), 135 -> 0 (everything) | Linux, TSan stress (600k posts/waits exact), 64 concurrent async loads |
| 0004 | `ma_resampler_set_rate_ratio` used a denominator of 1000 (pitch/doppler quantized to 0.1%, ratio 1.0004 became exactly 1.0; the linear resampler already used 1,000,000). Also guards a float-to-uint overflow (UB) for huge ratios in both functions | before: 1,000,000 vs ideal 999,600 output frames; UBSan caught `1e+10 outside unsigned int` | Linux, ASan+UBSan+float-cast-overflow |
| 0005 | Public `ma_device_post_notification_{started,stopped,rerouted,interruption_began,interruption_ended}`. Custom backends had no way to tell the application about a disconnect or driver reset | soft driver test: reroute and disconnect notifications delivered, data stops | Linux |
| 0006 | Duplex playback: whatever could not be produced (device not yet started, capture underrun) is now silence. It used to leave the backend's output buffer untouched, i.e. stale audio or uninitialized memory went to the speakers | deterministic repro: 960 stale samples reached the output before, 0 after | Linux, ASan+UBSan+TSan |
| 0007 | f32 -> integer conversions: NaN becomes 0 (was UB), and the SSE2 f32->s16 path now clips before scaling. Before, any |x| above about 65536 (and NaN) came out as **-32768**, so a huge positive sample was a full-scale negative click | 1e30 and 3.4e38 gave -32768; 3 UBSan reports -> 0; 1059 converter checks | Linux (SSE2 path). The NEON path was not changed and not run. |
| 0008 | Preprocessor-safe `size_t` width selection: when `SIZE_MAX` expands to `((size_t)-1)`, the preprocessor can treat `size_t` as 0 and select the wrong path; uses `MA_SIZEOF_PTR` for the two 64-bit copy/zero fast paths | regression source `tests/size_max_preprocessor.c` forces the cast-style definition and is wired into `make check` | Added on review branch; patch hunk replayed against the full upstream header; compile/runtime test pending. |
| 0009 | PCM ring-buffer frame-to-byte conversion: checks `ma_uint32` frame counts, `size_t` conversion and multiplication before all six acquire/commit/seek operations; guards the generic ring buffer's 32-bit byte-size/stride limits during initialization | regression source `tests/pcm_rb_checked_bytes.c` is wired into `make check`; includes the `0x20000008 × 8` overflow/boundary case | Added on review branch; patch hunk replayed against the full upstream header; build/runtime test pending. |
| 0010 | Widen PCM bytes-per-frame arithmetic before narrowing in `ma_pcm_rb_init_ex`; compute and validate the full `ma_delay` allocation size in `ma_uint64`; use `size_t` for Delay's per-frame sample index and reject unaddressable frame ranges. Keeps dynamic channel counts; no `MA_MAX_CHANNELS` cap added. | `tests/delay_bpf_size.c` checks 255-channel PCM/Delay operation, the `0x40000001` channel BPF overflow, and the exact 4,294,967,300-byte allocation request; `make check` also runs it with `MA_MAX_CHANNELS=32`. | Added on review branch; patch hunk replayed against the full upstream header; build/runtime test pending. |
| 0011 | Common PCM frame-range validation for `ma_copy_pcm_frames`, `ma_silence_pcm_frames`, and mutable/const frame-offset helpers. Validates format, channel count, frame-count conversion and multiplication before memory operations; void-returning helpers leave memory unchanged for invalid/unrepresentable ranges, pointer helpers return `NULL`. | `tests/pcm_frame_range.c` checks invalid formats/channels, `UINT64_MAX` ranges, U8 silence, and ordinary copy/offset behavior. | Added on review branch; patch applies to the full-header stack in the patch-replay check; runtime test pending. |
| 0012 | Checked multiplication, addition and 8-byte alignment for internal DSP heap layouts: slot allocator, job queue, biquad/LPF/HPF/BPF, gainer, spatializer/listener, linear resampler, channel converter, data converter and noise. Pink Noise's pointer table is separated from its double arrays by an explicit aligned `binDataOffset`, fixing odd-channel pointer-table misalignment on 32-bit ABIs requiring 8-byte `double` alignment. | `tests/heap_layout_checked.c` exercises checked primitives, normal-size compatibility, dynamic channel count 255, Pink Noise initialization/alignment, and nested custom-backend `SIZE_MAX` overflow; `make check` also runs with `MA_MAX_CHANNELS=32`. | Added on review branch; 16 patch hunks replay uniquely over patches 0008–0011; runtime test pending. |
| 0013 | Checked PCM frame ranges at the Biquad, LPF1/HPF1, composite LPF/HPF/BPF, Panner and Fader processing entry points. Widens frame-loop counters to `ma_uint64`, replaces narrow per-frame byte counts with `size_t` expressions after validation, and checks Fader's negative-cursor pointer offset before changing state. | `tests/dsp_frame_range.c` covers unrepresentable `UINT64_MAX` frame ranges, no state mutation on rejection, and ordinary DSP passthrough behavior; `dsp-frame-range` is part of `make check`. | Added on review branch; 10 patch hunks replayed after 0001–0012; compile/runtime test pending. |
| 0014 | Checked `ma_channel_converter_process_pcm_frames` input/output ranges while preserving `NULL` input as silence; replaces 32-bit BPF byte counts in passthrough, weights and silence paths with checked `size_t` sizes; widens the weights frame index. Also validates the shared `ma_channel_map_apply_f32` path used by Spatializer/Engine and widens its weights-loop index. | `tests/channel_converter_range.c` checks huge-range rejection, `NULL`-input silence and normal weighted conversion; `channel-converter-range` is part of `make check`. | Added on review branch; 4 patch hunks replayed after 0001–0013; compile/runtime test pending. |
| 0015 | Checks actual input/output memory spans at the public Data Converter boundary while preserving `NULL` input as an unbounded zero source and `NULL` output as seek. Replaces BPF-based byte sizes and pointer offsets across passthrough, format-only, resample/format, channels-only, resample-first and channels-first paths; adds checked stack-buffer frame-capacity calculation and guards the resampler fallback rate multiplication. | `tests/data_converter_frame_range.c` covers huge-span rejection without count mutation, passthrough, NULL-input silence, format-only silence, stack capacity bounds and channel-only seek; `data-converter-range` is part of `make check`. | Added on review branch; 8 patch hunks replayed after 0001–0014; compile/runtime test pending. |
| 0016 | Validates Linear Resampler input/output spans before processing and preserves the generic Resampler contract for optional count pointers by substituting local zero counters when only one is omitted. Zero output capacity returns without reading input or changing resampler state. Also makes Data Converter zero-output requests and zero-common-frame channel-only conversions return before temporary-buffer capacity calculations. | `tests/linear_resampler_frame_range.c` covers huge-range rejection, optional counter behavior, zero output, NULL-input zero-source and NULL-output seek; `tests/data_converter_frame_range.c` adds zero-frame regressions. `linear-resampler-frame-range` is part of `make check`. | Added on review branch; 3 patch hunks replay after 0001–0015; compile/runtime test pending. |
| 0017 | Checks Data Source output spans before chained reads, guards the 4096-byte discard buffer capacity, and replaces AudioBufferRef cursor/output pointer products with checked frame offsets. AudioBufferRef map/read reject invalid cursors or unrepresentable spans before pointer movement. AudioBuffer and paged-buffer allocations now check frame-to-byte multiplication and header-plus-data addition before allocation. | `tests/data_source_audio_buffer_range.c` covers oversized reads without cursor mutation, normal/partial read, invalid map cursor, discard-buffer capacity rejection and AudioBuffer/page allocation boundaries; `data-source-audio-buffer-range` is wired into `make check`. | Added on review branch; 7 patch hunks replayed after 0001–0016; compile/runtime test pending. |
| 0018 | Preserves Data Converter partial progress when a resampler reports an error after consuming or producing frames. The resample/format path now runs valid partial output through post-format conversion before reporting the error; channels-only reports only frames actually processed; resample-first and channels-first publish accurate processed input/output counts while propagating the original error. | `tests/data_converter_partial_progress.c` injects a custom backend that succeeds once and then returns `MA_IO_ERROR` with non-zero progress across resample/format, resample-first and channels-first paths; `data-converter-partial-progress` is part of `make check`. | Static in-memory replay: 14 hunks matched after 0001–0017. Compile/runtime/sanitizer test pending. |
| 0019 | Guards the custom `ma_resampling_backend_vtable.onProcess` boundary against input/output frame counts larger than the original caller capacities. If either count is over-reported, both returned counts are cleared and `MA_INVALID_DATA` is returned; valid partial progress and backend errors are preserved unchanged. | `tests/resampler_custom_backend_count_guard.c` checks over-reported input and output, optional count-pointer forms, both-null rejection, and valid partial progress returned with `MA_IO_ERROR`; `resampler-custom-backend-count-guard` is part of `make check`. | Added on review branch; one focused patch hunk; compile/runtime/sanitizer test pending. |
| 0020 | Hardens Decoder cache allocation, read progress, and seek state. Uses checked stack-buffer/frame-byte sizing; validates the full caller output span, backend format stability, cache cursor invariants and decoder cursor addition; accounts Data Converter partial progress even when it reports an error; processes frames returned alongside source errors and drains buffered resampler output before propagating source status; flushes read-ahead cache and resets converter state after a successful logical seek. | `tests/decoder_cache_progress_seek.c` covers partial converter errors, source errors with available/empty input in heap and stack paths, normal EOF, invalid cache state, format mismatch, output-span and cursor overflow, and seek read-ahead invalidation; `decoder-cache-progress-seek` is wired into `make check`. | Three hunk contexts matched against pinned upstream after patch 0001; full 0001–0020 replay and compile/runtime/sanitizer test pending. |

| 0021 | Hardens paged audio-buffer total-length accumulation, read spans, empty-page traversal, absolute-cursor overflow and transactional seek. Resource Manager decoded-page loading now checks decoder frame counts and cumulative counters, retains valid partial frames alongside decoder errors, frees discarded pages, and releases the Decoder if the length query or subsequent decoded allocation/init fails. Preserves 64-bit page sizes and cursors. | `tests/paged_audio_buffer_cursor.c` and `tests/resource_manager_decoded_page_progress.c`; covers >`UINT32_MAX` cursors, page-length overflow, failed-seek state preservation, partial/empty-page reads, partial decoder progress, over-reports, counter overflow and page ownership. | Full ordered replay 0001–0022; focused tests pass with ASan/UBSan; GCC library/extension warning build passes with no compiler warnings (Ubuntu 24.04 CI, run 52778598096). |
| 0022 | Cleans up a partially initialized `ma_resource_manager_data_buffer` when connector initialization fails. Both synchronous connector failure and asynchronous/job failure now release the acquired node reference, uninitialize the data-source base and zero the public buffer object before returning the error. No public struct or API change. | `tests/resource_manager_decoder_lifecycle.c` exercises decoder length-query failure, Decoder post-init failure/VFS close, decoded PCM allocation failure, unknown-length bypass, and encoded-file load success followed by connector decoder failure; verifies backend/VFS ownership, node removal, zeroed object and allocation/free balance. | Reproduced the connector-failure leak before the fix; after patch 0022 the complete 0001–0022 replay, all three focused regression executables and `make warnings CC=gcc` pass (Ubuntu 24.04 CI, run 52778598096). |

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


## Fixed-v17 reconciliation (2026-12-29)

The current review found that both incremental fixed-v17 repairs are already represented in the existing patch stack:

- REPAIR-018 (resampler ratio precision) is covered by patch 0004.
- REPAIR-019 (successful custom decoder initialization and VFS cleanup) is covered by patch 0001.

The review branch now contains patches 0008–0020 for REPAIR-001–005, checked PCM/DSP/converter/Data Source/AudioBuffer ranges, Data Converter partial-progress handling, custom-Resampler backend count validation, and the Decoder cache/read/seek batch. Focused regression sources are wired into `make check`. The complete stack 0001–0019 was replayed against immutable upstream: all 167 hunks applied in order. Patch 0020 contains three Decoder function hunks; all three old-side contexts matched after patch 0001 in a focused replay. A complete combined replay of 0001–0020 remains pending. This is static source validation only; no compile, runtime, sanitizer, 32-bit execution or backend SDK test has yet been run for patches 0008–0020.

## Data Converter partial-progress correction (patch 0018)

This patch was reconciled from the previously preserved partial-error repair diff against the immutable full miniaudio 0.11.26 header. It intentionally ports only the Data Converter core behavior. The older Device helper/cache changes are not included: they need a separate review against the current device callback call graph and the newer range guards.

The current test target exercises four relevant paths through a custom resampling backend. The source is committed and wired into `make check`, but it has **not** been compiled or run here. Static patch replay does not replace build, sanitizer or runtime validation.

## Custom resampler backend contract (patch 0019)

The generic Resampler wrapper now snapshots caller-supplied input/output capacities before invoking a custom backend. If the backend reports either count above its corresponding supplied capacity, the wrapper clears the available count outputs and returns `MA_INVALID_DATA` before invalid values can reach decoder/device/cache pointer arithmetic. A backend may still report a smaller partial count, including when returning an error; patch 0019 preserves that result and progress. This change does not alter the public API or struct layout.

## Decoder cache, partial-progress and seek corrections (patch 0020)

The pinned Decoder read path contained several issues that became more important after patch 0018: converter errors could discard reported progress; source errors accompanying valid frames could stop processing before those frames reached the output; the heap-cache and stack-buffer paths did not consistently drain buffered resampler output; and seek compared the requested logical Decoder position with the backend read-ahead cursor. Patch 0020 addresses these cases while retaining 0015's checked capacity helpers and 0018's partial-progress accounting.

The patch also checks the requested output span before reading, validates cache cursor/capacity invariants and the backend format against the initialized converter, prevents Decoder cursor overflow, and invalidates cache/resampler state after a successful logical seek. It does not change public structures or signatures.

The regression source is wired to `make check` but is not yet compiled or run. Static focused patch-context matching is not a full stack replay; run the combined patch application, generated-header build, targeted tests and sanitizer checks before treating this batch as validated.


## Paged audio buffer and Resource Manager cursor safety (patch 0021)

Patch 0021 adds overflow-checked paged-buffer length accumulation, guarded
reads, empty-page traversal, transactional seek state updates, checked decoded
buffer sizing, Decoder cleanup when a length query fails, and preservation of
valid partial frames decoded alongside a non-success result.

A static review against the immutable 0.11.26 declarations caught and corrected
two unintended 64-bit-to-32-bit conversions:
- `ma_paged_audio_buffer.relativeCursor` and
  `ma_paged_audio_buffer_page.sizeInFrames` are both `ma_uint64`.
- Read updates add the full `ma_uint64` frame count.
- Seek uses a `ma_uint64 foundRelativeCursor` and stores the full page-relative
  offset without narrowing.

Focused tests now pass:
- `paged-audio-buffer-cursor`: >`UINT32_MAX` seek, cumulative page-length
  overflow, failed-seek state preservation, short reads and empty-page skip.
- `resource-manager-decoded-page-progress`: retained partial frames for
  success/error statuses, normalized partial EOF, zero-frame page freeing,
  over-reported count rejection, decoded counter overflow and page allocation
  failure/ownership.

## Resource Manager failed-connector cleanup (patch 0022)

A new end-to-end test using a fake VFS and custom decoder backend reproduced a
real lifecycle defect in `ma_resource_manager_data_buffer_init_ex_internal()`.
When file loading succeeded but `ma_resource_manager_data_buffer_init_connector()`
failed, the synchronous branch signalled the notification and jumped to
`done`, skipping the shared error path. The acquired node reference and
initialized data-source base remained owned by the failed public object.

Patch 0022 now releases the node reference, uninitializes the data-source base,
and zeroes `ma_resource_manager_data_buffer` on synchronous connector failure.
The shared asynchronous error path performs the same source cleanup and
zeroing after releasing the node. The patch does not alter public layouts or
signatures.

`tests/resource_manager_decoder_lifecycle.c` covers:
- Decoder length-query failure: backend and VFS handles are closed, node removed,
  all successful allocations balanced by frees.
- Decoder converter/post-init failure: VFS file is closed exactly once.
- Decoded PCM allocation failure after the length query: Decoder is uninitialized
  and all resources are freed.
- `UNKNOWN_LENGTH`: length query is bypassed and paged decoding initializes.
- Encoded data loads successfully but connector Decoder initialization fails:
  the node is removed, the data-source base and public buffer are reset, and
  allocation/free counts balance.

## Final focused CI validation (2026-12-30)

GitHub Actions run
[52778598096](https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52778598096)
passed on Ubuntu 24.04 / GCC:
- SHA256 verification and complete ordered patch replay, 0001–0022.
- `PAGED_AUDIO_BUFFER_CURSOR=PASS`
- `RESOURCE_MANAGER_DECODED_PAGE_PROGRESS=PASS`
- `RESOURCE_MANAGER_DECODER_LIFECYCLE=PASS`
- `make warnings CC=gcc` with no compiler warnings in the captured log.

This was a focused suite plus the library/extension warning build, not the
entire broader `make check` suite. Real hardware/backends, other OSes, 32-bit
and ARM targets remain unvalidated. The defensive `append_page` failure-only
branch is still not dynamically exercised: valid Resource Manager inputs cannot
cause the append function's NULL-argument checks to fail.


## Resource Manager asynchronous lifecycle and WAIT_INIT review

The lifecycle regression now also runs two controlled asynchronous cases using
`MA_RESOURCE_MANAGER_FLAG_NON_BLOCKING`, zero Resource Manager worker threads,
and an explicitly pumped job queue (`ma_resource_manager_process_next_job()`).
This mode exercises the actual ASYNC job path without device I/O or timing
assumptions about a background worker.

- **Ordinary ASYNC:** the initial node-load job, data-buffer connector job and
  paged decode/re-post sequence are pumped until the queue is empty. The test
  checks that both node and data-buffer execution pointers catch their
  execution counters, both results become `MA_SUCCESS`, and the connector is
  initialized.
- **ASYNC | WAIT_INIT:** the initial node-load job executes inline while the
  BST lock is held; the page job is queued, then the data-buffer load job
  initializes the connector inline and waits only for connector initialization.
  The test confirms that the call returns with the connector ready while the
  node is still `MA_BUSY`, then pumps the remaining jobs and checks that both
  lifecycle results and execution counters converge.

Both cases pass in GitHub Actions run
[52789159749](https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52789159749).
This validates the single-node/manual-pump execution paths, not real concurrent
worker scheduling or concurrent public uninitialization while a page job is
active.

### Queue-saturation cleanup gap found by source review

The job queue's slot allocator can return `MA_OUT_OF_MEMORY` when all queue
slots are occupied. Patch 0001's page-post helper correctly rolls back the
node execution-counter reservation when a page job cannot be posted. However,
the cleanup paths do not yet provide the same guarantee:

- `ma_resource_manager_data_buffer_node_unacquire()` removes the node from the
  BST, marks it `MA_UNAVAILABLE`, reserves the free-node execution order, and
  then posts `FREE_DATA_BUFFER_NODE`. If that post fails, the function returns
  without rolling back the reserved order or arranging a fallback free. The
  node has already been detached from the BST, so it can become an orphan.
- `ma_resource_manager_data_buffer_uninit()` marks the data buffer
  `MA_UNAVAILABLE`, reserves an execution order for `FREE_DATA_BUFFER`, and
  then posts the job. If posting fails, it returns after uninitializing its
  notification, but the reserved order is still outstanding and the object
  remains unavailable.
- Several out-of-order job handlers re-post their existing job directly. If
  that re-post itself fails, the job can be lost while its execution order is
  still outstanding.

These are source-confirmed failure paths based on the queue-capacity contract;
they have **not** been dynamically reproduced in this CI run and are not
claimed as fixed. A follow-up patch needs a deliberate retry/helping or safe
fallback design. A blind `fetch_sub` is not sufficient: it must preserve the
ordering guarantees when another worker is already retiring a node job.

The current async tests also do not yet cover simultaneous worker threads,
queue saturation, failure while re-posting an out-of-order job, or
`data_buffer_uninit()` racing an active page decode. Keep those as explicit
validation gaps until the queue-full behavior is corrected and stress-tested.


## Resource Manager queue-saturation baseline reproducer

The lifecycle regression includes a deterministic, pre-fix reproducer for the
last-reference node cleanup path. With `NON_BLOCKING`, zero workers, and queue
capacity 2 (one usable job slot), node acquisition fills the queue; connector
job submission fails; and the cleanup's free-node submission also fails.
After the earlier load job retires, the queue is empty and the test allocator
shows one orphan allocation (4 successful allocations, 3 frees). This is a
confirmed baseline defect, not a fixed behavior.

CI run [52851851113](https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52851851113) passed while intentionally asserting
`QUEUE_NODE_FREE_SATURATION=REPRODUCED`. Patch replay 0001–0022, the paged
buffer cursor and decoded-page tests, the lifecycle suite, and the GCC warning
build all passed. Once the implementation is corrected, invert the reproducer
so it requires a balanced allocation/free count and no missing free job.


## Resource Manager node cleanup under queue saturation — Patch 0023

Patch 0023 fixes the confirmed last-reference node leak when posting
`FREE_DATA_BUFFER_NODE` fails because the Resource Manager job queue is full.
Instead of trying to consume unrelated jobs or waiting on the queue's blocking
pop API, it rolls back the unqueued free order under the BST lock and lets the
last earlier node job retire the node. The completion and final-free paths are
serialized with that lock, including the synchronous already-loaded path and
the inline `WAIT_INIT` case.

The regression now requires balanced allocation/free accounting and reports:

`QUEUE_NODE_FREE_SATURATION=RESOLVED loadJob=-22 empty=-32 alloc=4 free=4`

GitHub Actions run
[52859173641](https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52859173641)
passed immutable upstream verification, ordered patch replay 0001–0023,
`PAGED_AUDIO_BUFFER_CURSOR=PASS`,
`RESOURCE_MANAGER_DECODED_PAGE_PROGRESS=PASS`,
`RESOURCE_MANAGER_DECODER_LIFECYCLE=PASS`, and the GCC warning build.

The earlier "baseline reproducer" sections above describe the pre-0023
behavior and are retained as historical evidence. Patch 0023 is intentionally
limited to node freeing: queue-full handling for `FREE_DATA_BUFFER` and
`FREE_DATA_STREAM`, plus failed re-posts of out-of-order jobs, remains open.
