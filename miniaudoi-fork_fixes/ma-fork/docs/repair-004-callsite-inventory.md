# REPAIR-004 — Full-header ma_get_bytes_per_frame() consumer inventory

**Audit date:** 2026-12-29  
**Repository:** mrkalthenroyman/Librarys-Sources-Code  
**Review branch:** review/ma-fork-fixed-v17-reconciliation  
**Immutable source:** ma-fork/upstream/miniaudio.h  
**Upstream version:** miniaudio 0.11.26  
**Upstream header blob:** b8f61372d97c88b54b97227a5d1d60902726b8e4  
**Header size:** 4161918 bytes; 1 physical lines.

## 1. Scope and count

A source-level inventory of the pinned complete header found **132 textual occurrences** of ma_get_bytes_per_frame(: one function definition and **131 call sites**. The definition is at upstream line 6,171. The call-site count excludes that definition.

This document is an inventory and initial risk classification. It does **not** claim that every call site has already received a complete semantic/overflow audit, and it does not authorize changing the helper's return type until each consumer's destination type and native API contract has been handled.

## 2. Consumer groups
### 1. Device core: callbacks, caches and common setup

**Call sites:** 20  
**Upstream line range:** 20,447–21,393; 42,834; 44,071–44,097

Common callback loops, client/device-format conversion, temporary buffers, frame offsets and intermediary-cache sizing. These require separate capture/playback input/output capacity checks.

| Function | Count | Upstream lines |
|---|---:|---|
| ma_device__handle_data_callback() | 2 | 20447, 20448 |
| ma_device__read_frames_from_client() | 3 | 20534, 20552, 20584 |
| ma_device__send_frames_to_client() | 2 | 20606, 20628 |
| ma_device__handle_duplex_callback_capture() | 2 | 20656, 20687 |
| ma_device__handle_duplex_callback_playback() | 2 | 20731, 20751 |
| ma_device_audio_thread__default_read_write() | 5 | 20830, 20838, 20874, 20875, 20878 |
| ma_device_read__null() | 1 | 21393 |
| ma_device__post_init_setup() | 1 | 42834 |
| ma_device_init() | 2 | 44071, 44097 |

### 2. Windows: DirectSound, WinMM and period-size helper

**Call sites:** 13  
**Upstream line range:** 26,302–28,051; 27,231

Native buffer lengths and heap offsets feed Windows APIs with fixed-width byte-size fields. Validate before narrowing and before multiplying period size × count × bytes per frame.

| Function | Count | Upstream lines |
|---|---:|---|
| ma_device_init__dsound() | 3 | 26302, 26303, 26470 |
| ma_device_data_loop__dsound() | 4 | 26491, 26492, 26583, 26585 |
| ma_get_period_size_in_bytes() | 1 | 27231 |
| ma_device_init__winmm() | 3 | 27744, 27747, 27795 |
| ma_device_write__winmm() | 1 | 27962 |
| ma_device_read__winmm() | 1 | 28051 |

### 3. PulseAudio and JACK

**Call sites:** 8  
**Upstream line range:** 31,809–33,372

PulseAudio buffer attributes use a 32-bit byte-length field; JACK allocates intermediary memory. These need different policies rather than one shared cast.

| Function | Count | Upstream lines |
|---|---:|---|
| ma_device__pa_buffer_attr_new() | 1 | 31809 |
| ma_device_on_read__pulse() | 1 | 31856 |
| ma_device_write_to_stream__pulse() | 1 | 31906 |
| ma_device_on_write__pulse() | 1 | 31975 |
| ma_device_init__pulse() | 2 | 32286, 32451 |
| ma_device_init__jack() | 2 | 33320, 33372 |

### 4. CoreAudio

**Call sites:** 5  
**Upstream line range:** 35,169–35,405

AudioBufferList allocation and per-buffer byte-size/frame-count fields are separate constraints; CoreAudio byte-size fields must be checked before assignment.

| Function | Count | Upstream lines |
|---|---:|---|
| ma_allocate_AudioBufferList__coreaudio() | 1 | 35169 |
| ma_on_output__coreaudio() | 2 | 35242, 35277 |
| ma_on_input__coreaudio() | 2 | 35377, 35405 |

### 5. Unix backends: sndio, audio(4), OSS

**Call sites:** 16  
**Upstream line range:** 37,588–39,156

sndio read/write byte counts, audio(4) block sizes and signed syscall results, and OSS period rounding/byte counts have distinct signedness and range limits.

| Function | Count | Upstream lines |
|---|---:|---|
| ma_device_write__sndio() | 1 | 37588 |
| ma_device_read__sndio() | 1 | 37609 |
| ma_device_init_fd__audio4() | 4 | 38292, 38314, 38345, 38370 |
| ma_device_write__audio4() | 2 | 38523, 38530 |
| ma_device_read__audio4() | 2 | 38544, 38551 |
| ma_device_init_fd__oss() | 2 | 38995, 39027 |
| ma_device_write__oss() | 2 | 39121, 39128 |
| ma_device_read__oss() | 2 | 39149, 39156 |

### 6. Android OpenSL ES

**Call sites:** 7  
**Upstream line range:** 40,877–41,376

SLuint32 per-buffer sizes coexist with size_t aggregate allocation and runtime queue offsets. All must be checked before native state is changed.

| Function | Count | Upstream lines |
|---|---:|---|
| ma_buffer_queue_callback_capture__opensl_android() | 1 | 40877 |
| ma_buffer_queue_callback_playback__opensl_android() | 1 | 40911 |
| ma_device_init__opensl() | 2 | 41192, 41315 |
| ma_device_start__opensl() | 3 | 41351, 41371, 41376 |

### 7. Generic PCM, DSP and conversion

**Call sites:** 37  
**Upstream line range:** 44,789–57,000

This includes public frame-copy/pointer helpers, LPF/HPF/BPF, Delay, Fader, Panner, Channel Converter and all Data Converter execution paths. Entry points must validate caller ranges before nested loops, copies and pointer offsets.

| Function | Count | Upstream lines |
|---|---:|---|
| ma_copy_pcm_frames() | 1 | 44789 |
| ma_silence_pcm_frames() | 1 | 44801 |
| ma_offset_pcm_frames_ptr() | 1 | 44807 |
| ma_offset_pcm_frames_const_ptr() | 1 | 44812 |
| ma_lpf_process_pcm_frame_f32() | 1 | 48459 |
| ma_lpf_process_pcm_frame_s16() | 1 | 48477 |
| ma_hpf_process_pcm_frames() | 2 | 49329, 49347 |
| ma_bpf_process_pcm_frames() | 2 | 49823, 49837 |
| ma_delay_init() | 1 | 50600 |
| ma_fader_process_pcm_frames() | 2 | 51541, 51542 |
| ma_channel_converter_process_pcm_frames__passthrough() | 1 | 55734 |
| ma_channel_converter_process_pcm_frames__weights() | 1 | 55954 |
| ma_channel_converter_process_pcm_frames() | 1 | 56058 |
| ma_data_converter_process_pcm_frames__passthrough() | 2 | 56483, 56485 |
| ma_data_converter_process_pcm_frames__format_only() | 1 | 56523 |
| ma_data_converter_process_pcm_frames__resample_with_format_conversion() | 4 | 56563, 56570, 56576, 56584 |
| ma_data_converter_process_pcm_frames__channels_only() | 4 | 56710, 56716, 56722, 56730 |
| ma_data_converter_process_pcm_frames__resample_first() | 5 | 56828, 56829, 56830, 56841, 56844 |
| ma_data_converter_process_pcm_frames__channels_first() | 5 | 56984, 56985, 56986, 56997, 57000 |

### 8. Ring buffer, data source and audio buffers

**Call sites:** 10  
**Upstream line range:** 58,847–60,807

Ring-buffer byte storage has private 32-bit offset constraints; data-source discard/offset paths and AudioBuffer/AudioBufferRef/page allocations use frame-count × bytes-per-frame arithmetic.

| Function | Count | Upstream lines |
|---|---:|---|
| ma_pcm_rb_get_bpf() | 1 | 58847 |
| ma_pcm_rb_init_ex() | 1 | 58861 |
| ma_data_source_read_pcm_frames_from_backend() | 1 | 59433 |
| ma_data_source_read_pcm_frames() | 1 | 59663 |
| ma_audio_buffer_ref_read_pcm_frames() | 2 | 60317, 60317 |
| ma_audio_buffer_ref_map() | 1 | 60375 |
| ma_audio_buffer_init_ex() | 1 | 60517 |
| ma_audio_buffer_alloc_and_init() | 1 | 60590 |
| ma_paged_audio_buffer_data_allocate_page() | 1 | 60807 |

### 9. Decoder, Resource Manager and Engine

**Call sites:** 15  
**Upstream line range:** 63,212–78,740

Decoder stack-buffer capacities and pointer advances, full decode allocation, Resource Manager decoded pages/streams, node cache heap layout and Sound processing-cache allocation need checked byte ranges.

| Function | Count | Upstream lines |
|---|---:|---|
| ma_decoder__init_data_converter() | 2 | 63212, 63215 |
| ma_decoder_read_pcm_frames() | 3 | 67666, 67688, 67734 |
| ma_decoder__full_decode_and_uninit() | 1 | 67922 |
| ma_resource_manager_data_buffer_node_init_supply_decoded() | 1 | 70719 |
| ma_resource_manager_data_buffer_node_decode_next_page() | 1 | 70802 |
| ma_resource_manager_data_stream_get_page_data_pointer() | 1 | 72309 |
| ma_job_process__resource_manager__load_data_stream() | 1 | 73503 |
| ma_node_get_heap_layout() | 2 | 74801, 74805 |
| ma_engine_node_process_pcm_frames__sound() | 2 | 77199, 77225 |
| ma_sound_init_from_data_source_internal() | 1 | 78740 |

## 3. Reconciliation with patches 0009–0020

| Existing patch | Call-site coverage confirmed | Remaining boundary |

|---|---|---|
| 0009 — checked PCM ring-buffer frame-to-byte conversion | Adds checked conversion for acquire/commit/seek read/write and checks the generic ring buffer's 32-bit byte-size/stride limits. | ma_pcm_rb_get_bpf() remains ma_uint32 intentionally because the generic ring-buffer representation has 32-bit byte offsets; ma_pcm_rb_init_ex() must reject an unrepresentable BPF before narrowing. |
| 0010 — widened PCM BPF and Delay arithmetic | Calculates PCM ring-buffer BPF in ma_uint64 before validating/narrowing; checks Delay allocation multiplication against ma_uint64 and MA_SIZE_MAX; checks Delay process range and uses size_t for its channel/sample index. | Does not cover the other 129 occurrences outside those ring-buffer/Delay paths. |
| 0011 — checked common PCM frame ranges | Adds ma_get_pcm_frame_range_size() and routes ma_copy_pcm_frames(), ma_silence_pcm_frames(), and mutable/const PCM frame-offset helpers through it. | Does not automatically protect filters, Fader/Panner, converters, device paths, AudioBuffer/Decoder/Resource Manager or engine caches. |
| 0012 — checked DSP heap-layout arithmetic | Covers selected DSP and conversion heap layouts, but not all processing-time frame ranges. | ma_node_get_heap_layout() has its own input/output cache-size accumulation and alignment path; it is not included in patch 0012's documented covered-function list and needs a separate check. |
| 0013 — checked DSP processing frame ranges | Adds range validation to Biquad, LPF1/HPF1, composite LPF/HPF/BPF, Panner and Fader processing entry points. Widens frame counters to `ma_uint64`; replaces `ma_get_bytes_per_frame()`-based per-frame copy sizes in covered LPF/HPF/BPF paths with `size_t` expressions after validation; checks Fader's negative-cursor offset before mutating the cursor. | Does not yet cover `ma_channel_converter_process_pcm_frames()`, the six `ma_data_converter` execution paths, or the Linear Resampler's direct calls to the LPF per-frame helpers. It also does not cover decoder/device/backend consumers. |
| 0014 — checked Channel Converter frame ranges | Validates output frame ranges always and input ranges when `pFramesIn != NULL`, preserving NULL input as silence. Replaces the three channel-converter output byte-size calculations that used the 32-bit BPF helper (passthrough copy, weights clear, public NULL-input silence) with checked `size_t` sizes. Widens the weights frame index and the weights loop in `ma_channel_map_apply_f32`; adds frame-range guards to that shared helper because it is also called directly by Spatializer/Engine. | The six Data Converter execution paths still contain internal BPF divisions/offsets and nullable input/output semantics to audit. Linear Resampler caller ranges and other data-source/device/backend consumers remain open. |
| 0015 — checked Data Converter frame ranges and stack capacities | Adds checked span validation at the public boundary for actual non-NULL input/output buffers. Preserves NULL input as an unbounded zero source and NULL output as seek. Replaces frame-byte products and pointer advances in passthrough, format-only, resample-with-format-conversion, channels-only, resample-first and channels-first paths with checked range/offset helpers. Adds checked stack-buffer capacity calculation to prevent divide-by-zero and zero-capacity loops, and checks the fallback resampler-rate multiplication against `ma_uint64` overflow. | Direct Data Source/AudioBuffer/Decoder/Resource Manager/Engine, common Device and native backend consumers remain open. |
| 0016 — checked Linear Resampler ranges and zero-frame paths | The built-in Linear Resampler validates input and output spans through `ma_get_pcm_frame_range_size()` before processing. `NULL` input still means an infinite zero source; `NULL` output still means seek. If only one frame-count pointer is omitted, a local zero counter is used to preserve the public Resampler contract; both omitted remains invalid. Zero output capacity consumes no input and bypasses span checks. The same patch adds zero-output/no-common-frame early returns to Data Converter paths before stack-capacity calculations. | Direct Linear Resampler calls are now covered at the public entry point. Remaining consumer work is Data Source/AudioBuffer, Decoder/Resource Manager/Engine, common Device and native backend fields. |
| 0017 — checked Data Source and AudioBuffer ranges | Validates writable output span in the generic data-source chaining helper before it can consume frames; recomputes per-iteration output pointers with `ma_offset_pcm_frames_ptr()`. In the backend discard path, obtains bytes-per-frame from the checked range helper and rejects a zero-frame stack-buffer capacity. AudioBufferRef read/map guard cursor bounds and use checked PCM frame offsets; read APIs return 0 before cursor mutation when an actual output span or backing buffer is not representable. AudioBuffer and paged page allocations use checked frame-to-byte conversion and check header+data addition against `SIZE_MAX`. | Decoder/Resource Manager/Engine, common Device and native backend size consumers remain open. |
| 0018 — Data Converter partial-progress error handling | When a resampler returns an error after reporting valid input consumption/output production, the resample/format path now performs the required post-format conversion and counts that partial work before propagating the error. The channels-only path reports its actual completed frame count instead of unconditionally reporting the requested minimum. Resample-first and channels-first paths publish accurate input/output progress on error; channel-converter errors also preserve counts from earlier completed iterations. Existing 0015–0016 range checks, stack-capacity checks, zero-frame fast paths and NULL-buffer semantics are retained. | Device callback/cache helpers that consume Data Converter results remain open for a separate pass; patch 0018 does not claim to propagate errors through native backends. |
| 0019 — custom Resampler backend count validation | `ma_resampler_process_pcm_frames()` snapshots the caller's requested input/output frame capacities before dispatching to a custom backend. If the backend over-reports either count, both non-NULL count outputs are reset to zero and `MA_INVALID_DATA` is returned. Valid smaller partial counts, including partial progress paired with a backend error, remain unchanged. This prevents a faulty third-party backend from feeding oversized counts into higher-level pointer offsets, cache accounting and loop bounds. | Regression target `resampler-custom-backend-count-guard` covers input and output over-reporting, one omitted count pointer at a time, the both-counts-omitted public error, and valid partial progress with `MA_IO_ERROR`. Test is wired to `make check`; it has not been compiled or run. |
| 0020 — Decoder cache/progress/seek safety | Uses `ma_data_converter_get_stack_buffer_capacity()` and `ma_get_pcm_frame_range_size()` for persistent input-cache allocation; validates the full caller output span before consuming source data; rejects Decoder cursor overflow, invalid cache cursor/capacity states and backend data-format changes relative to the initialized converter. In both heap-cache and stack-intermediary paths, source-returned frames are converted even when the source returns an error, and Data Converter partial counts are accounted before propagating converter errors. Buffered resampler output is drained with zero new input before the source status is returned. A successful logical seek always repositions the backend even if its read-ahead cursor happens to equal the target, then clears input-cache counters and resets the converter. | `tests/decoder_cache_progress_seek.c` covers partial converter errors, source errors with valid/empty data on both paths, normal read/EOF, invalid cache state, output-span/cursor overflow, format mismatch and cache read-ahead seek invalidation. Target `decoder-cache-progress-seek` is in `make check`; it has not been compiled or run. |

No global return-type change has been made: ma_get_bytes_per_frame() still returns ma_uint32 in immutable upstream. Several call sites assign it to narrow locals or pass the result to native structures. Widening the helper without simultaneously fixing those consumers could merely move truncation to a later assignment or create unsafe implicit narrowing.

## 4. Specific issues to carry forward

1. **DSP and converters:** LPF1/HPF1 and biquad-backed filters advance typed pointers by channel count; LPF/HPF/BPF copy one frame at a time; Fader calculates byte offsets; Channel Converter has direct copy/zero paths; Data Converter has six execution-path helpers that calculate internal buffer capacities and offsets; patch 0015 now covers those paths. Add range checks at the public/lowest common entry points, including both input and output ranges, before nested loops or pointer arithmetic.
2. **Decoder and buffer allocation:** Decoder conversion caches divide a fixed stack-buffer size by BPF and multiply cache capacity by BPF. AudioBuffer, AudioBufferRef, paged buffers and Resource Manager data streams use BPF in offsets and allocation sizes. Guard zero BPF, multiplication overflow, MA_SIZE_MAX, and cursor additions.
3. **Device core:** Common callback/caching paths hold BPF in ma_uint32 locals and use the values for divisions, copies and pointer advances. These need a distinct input/output audit; the callback's partial-progress contract must be preserved.
4. **Native backends:** each native field has its own width/signedness. Do not use one global saturation policy: reject invalid device configurations where the backend cannot represent a valid request; use a documented backend sentinel only where the API defines one; check signed syscall results before converting to frame counts.
5. **Node/Sound cache layout:** ma_node_get_heap_layout() sums per-bus cache sizes into size_t and aligns the total; ma_sound_init_from_data_source_internal() allocates a processing cache using a capacity × BPF expression. These are adjacent heap-size consumers and should be reviewed along with the frame-range work.

## 5. First DSP processing-range batch (patch 0013)

The first DSP portion of REPAIR-004 is rebased as `patches/0013-checked-dsp-processing-frame-ranges.patch`.

Covered processing entry points:
- `ma_biquad_process_pcm_frames()`
- `ma_lpf1_process_pcm_frames()` and `ma_hpf1_process_pcm_frames()`
- `ma_lpf_process_pcm_frames()`, `ma_hpf_process_pcm_frames()` and `ma_bpf_process_pcm_frames()`
- `ma_panner_process_pcm_frames()`
- `ma_fader_process_pcm_frames()`

Additional changes in the same patch:
- Frame loop counters in Biquad, LPF1 and HPF1 are widened from `ma_uint32` to `ma_uint64`, matching their public `ma_uint64 frameCount` argument.
- Composite filter iteration counters are widened to `ma_uint64`; filter-instance indices remain `ma_uint32`.
- The covered filter and panner entry points call `ma_get_pcm_frame_range_size()` before pointer advancement, copying or sample processing.
- Per-frame byte lengths in the covered LPF/HPF/BPF paths no longer rely on the `ma_uint32` result of `ma_get_bytes_per_frame()`.
- Fader validates the requested frame range before cursor changes and uses a checked byte offset for its negative-cursor prefix.

The focused regression source `tests/dsp_frame_range.c` is wired to the `dsp-frame-range` Make target and the aggregate `make check` target.

**Important remaining DSP gap:** the static `ma_lpf_process_pcm_frame_f32/s16()` helpers are also called from Linear Resampler processing paths. Patch 0013 changes their per-frame copy byte width but does not independently validate each resampler caller's external frame ranges. Audit these call sites separately; do not describe the whole Linear Resampler as covered.

Still open within REPAIR-004: direct Linear Resampler LPF-helper caller ranges, Data Source/AudioBuffer/Decoder/Resource Manager/Engine, common Device callback/caches and native backend sizes.

## 6. Channel Converter batch (patch 0014)

Patch `0014-checked-channel-converter-frame-ranges.patch` addresses the Channel Converter portion of REPAIR-004.

Covered paths and decisions:
- `ma_channel_converter_process_pcm_frames()` always validates the output byte range and validates the input byte range only when `pFramesIn` is non-NULL. This preserves the established contract that a NULL input buffer represents silence; the public function still rejects a NULL output buffer.
- The public NULL-input silence path now zeroes exactly the checked output size rather than multiplying frame count by the 32-bit `ma_get_bytes_per_frame()` result.
- The passthrough copy and weighted conversion clear paths now obtain a checked `size_t` byte count.
- `ma_channel_converter_process_pcm_frames__weights()` widens its frame loop index to `ma_uint64` to match the frame count type.
- `ma_channel_map_apply_f32()` also receives range guards and a widened frame loop index because it is called directly from Spatializer/Engine paths, not only through the Channel Converter object.

`tests/channel_converter_range.c` covers rejection of unrepresentable ranges before dereferencing caller pointers, NULL-input silence, and an ordinary weighted stereo conversion. It is wired to `channel-converter-range` and aggregate `make check`.

## 7. Data Converter batch (patch 0015)

Patch `0015-checked-data-converter-frame-ranges-and-stack-capacities.patch` covers the Data Converter frame-range and temporary-buffer portion of REPAIR-004.

The patch adds `ma_data_converter_get_stack_buffer_capacity()`, which gets the checked one-frame byte size, divides the fixed stack-buffer budget by that size, and returns `MA_TOO_BIG` if one frame cannot fit. This prevents BPF-zero division and zero-capacity processing loops.

The public `ma_data_converter_process_pcm_frames()` validates complete memory spans only when the corresponding pointer and frame-count pointer are both present. This preserves the documented semantics:
- `pFramesIn == NULL`: unbounded zero source; no input memory span exists to validate.
- `pFramesOut == NULL`: seek/discard; no output memory span exists to validate.
- Missing count pointers still mean zero frames in that direction.

Covered execution paths:
- Passthrough and format-only byte-copy/zero paths.
- Resample-with-format-conversion helper.
- Channels-only conversion, including a NULL-output seek fast path because channel-only conversion has no time-dependent state.
- Resample-first and channels-first paths, including checked stack-buffer capacities and checked pointer offsets.
- The direct resample-only path continues to delegate to the Resampler API.

The fallback estimate `(outputFrames * sampleRateIn) / sampleRateOut` now checks the multiplication before evaluating it.

`tests/data_converter_frame_range.c` is wired to `data-converter-range` and aggregate `make check`. It covers oversized caller spans, count preservation on early rejection, passthrough, NULL-input silence, format-only silence, stack-capacity limits and channel-only NULL-output seek. It has not been compiled or executed.

### 7.1. Partial-progress error handling (patch 0018)

A separately preserved repair diff identified a contract gap in the four Data Converter paths that combine resampling with format/channel conversion. The pinned upstream code could return an error while omitting frames already consumed/produced by the failing resampler call. In the resample/format helper it could also skip the post-format conversion for output frames that the backend had actually produced. The channels-only helper additionally reported the requested common frame count even when its processing path had failed.

Patch `0018-preserve-data-converter-partial-progress-on-errors.patch` rebases those behaviors onto the result of patches 0001–0017. It deliberately keeps the checked capacity calculations and frame-offset helpers from 0015, and the zero-frame/seek fast paths from 0016. `tests/data_converter_partial_progress.c` uses a custom backend that succeeds for one iteration and then returns `MA_IO_ERROR` with non-zero input/output progress. It covers the direct resampler control plus the resample/format, resample-first and channels-first Data Converter paths. The test is wired into `make check`; it has not yet been compiled or run.

This patch does not yet port the related Device read/send/duplex callback changes. Those functions and their generic/DirectSound/OpenSL call sites form a separate batch because they must be reconciled against the current public Data Converter range guards and the device callback error/notification contract.

### 7.2. Custom Resampler backend count validation (patch 0019)

The pinned upstream wrapper forwards `pFrameCountIn` and `pFrameCountOut` to `onProcess()` and immediately returns the backend result. It does not retain the original supplied capacities or verify that the backend's returned counts fit within them. A custom backend that over-reports can therefore make the caller believe more input was consumed or more output was written than the buffers actually contain.

Patch `0019-reject-custom-resampler-overreported-frame-counts.patch` adds a guard at the custom-backend boundary. It snapshots the two capacities before the callback. If either returned count exceeds its original capacity, all available count outputs are reset to zero and `MA_INVALID_DATA` is returned. Smaller partial counts are retained, even when the backend returns an error; this is required for compatibility with patch 0018's partial-progress behavior. The patch does not change public structs or signatures.

`tests/resampler_custom_backend_count_guard.c` covers both over-report directions, each optional count-pointer form, the both-counts-omitted invalid-argument case, and valid partial counts accompanying `MA_IO_ERROR`. The Makefile target is `resampler-custom-backend-count-guard` and is part of `make check`. It has not been compiled or run.

Still open: Linear Resampler LPF-helper caller ranges outside Data Converter; Data Source/AudioBuffer/Decoder/Resource Manager/Engine; common Device callbacks and native backends.

## 8. Linear Resampler and zero-frame batch (patch 0016)

Patch `0016-checked-linear-resampler-ranges-and-zero-frame-fast-paths.patch` closes the direct Linear Resampler LPF-helper caller-range gap and avoids unnecessary temporary-buffer capacity work for zero-frame requests.

`ma_linear_resampler_process_pcm_frames()` validates real input/output spans through `ma_get_pcm_frame_range_size()` before invoking its processing loops. `NULL` input remains an infinite zero source; `NULL` output remains seek. Either frame-count pointer may be omitted: the missing side receives a local zero counter, matching the generic `ma_resampler_process_pcm_frames()` wrapper's contract. Both count pointers omitted remains invalid because no operation extent can be determined.

When output capacity is zero, the Linear Resampler consumes no input and returns before validating unused spans or touching filter/resampler state.

The Data Converter public wrapper now does the same when output count is zero or the output-count pointer is omitted. Its stateless channels-only path also returns early when the common input/output frame count is zero, avoiding stack-capacity rejection when no conversion will occur.

`tests/linear_resampler_frame_range.c` covers oversized spans, preservation of caller counts on rejection, the one-missing-counter contract, zero-output fast return, initialized NULL-input zero-source and NULL-output seek behavior. `tests/data_converter_frame_range.c` now also covers zero-output and zero-common-frame requests. The new test target is `linear-resampler-frame-range`; both sources are wired into `make check`, but neither has been compiled or run.

Still open within REPAIR-004: Data Source/AudioBuffer, Decoder/Resource Manager/Engine, common Device callbacks/caches and native backend size fields.

## 9. Data Source and AudioBuffer batch (patch 0017)

Patch `0017-checked-data-source-and-audio-buffer-frame-ranges.patch` covers the remaining Data Source/AudioBuffer portion of the original REPAIR-004 call-site inventory.

The generic Data Source chaining helper validates the full destination frame span before starting a chained read when `pFramesOut` is non-NULL. Each subsequent partial destination pointer is derived from the original base pointer and the total frames already processed via `ma_offset_pcm_frames_ptr()`, replacing the prior multiplication of `framesProcessed * ma_get_bytes_per_frame()`.

For `pFramesOut == NULL`, the backend uses a fixed 4096-byte discard buffer. Patch 0017 obtains the one-frame byte size with `ma_get_pcm_frame_range_size()`, computes the capacity only after successful validation, and returns `MA_TOO_BIG` if no complete frame fits. This prevents a zero-capacity discard loop.

AudioBufferRef read/map paths now reject a cursor beyond `sizeInFrames`, check the full output/backing-buffer range before copying, and use checked frame-offset helpers rather than `cursor * ma_get_bytes_per_frame()`. The read function returns 0 without advancing the cursor when an unrepresentable range is supplied; map returns the relevant error and leaves its output pointer/count in the initialized empty state.

Owned AudioBuffer and paged-page allocation paths calculate frame data bytes through the checked range helper and validate structure-prefix plus data-size addition before calling the allocator. Existing error mapping for unrepresentably large allocations remains `MA_OUT_OF_MEMORY`.

`tests/data_source_audio_buffer_range.c` covers oversized reads without cursor mutation, ordinary/partial reads, invalid map cursors, discard-buffer capacity rejection, normal AudioBuffer copying and oversized AudioBuffer/paged-page allocations. The target is `data-source-audio-buffer-range` and is part of `make check`; it has not been compiled or executed.

Still open within REPAIR-004: Resource Manager/Engine consumers, remaining Decoder integration checks, common Device callbacks/caches and native backend fields.
## 10. Decoder cache/progress/seek batch (patch 0020)

The Decoder portion of REPAIR-004 was reviewed against the immutable 0.11.26 implementation. Patch 0020 changes only three internal/public function bodies and does not change public structure layout or API signatures.

`ma_decoder__init_data_converter()` now derives the optional heap input-cache capacity through the checked stack-buffer capacity helper and sizes its allocation with checked frame-to-byte conversion. This removes the original unchecked divide/multiply chain and rejects a configuration where one complete internal PCM frame cannot fit in the fixed buffer.

`ma_decoder_read_pcm_frames()` validates the requested output span and logical cursor addition before source reads. It validates cache cursor state before computing input pointers, uses checked PCM-frame pointer offsets for both cache and output buffers, and ensures a backend's internal format/rate continues to match the Data Converter configuration. In heap-cache and stack-intermediary modes it accounts input/output counts even when the Data Converter returns an error (required by patch 0018). Frames returned by a source together with `MA_IO_ERROR` or `MA_AT_END` are still offered to the converter. After available input is consumed, the resampler gets zero-input calls to drain buffered output before the original source status is propagated. Converter errors are not overwritten by the source error.

`ma_decoder_seek_to_pcm_frame()` now compares the requested frame with the Decoder's logical cursor rather than a backend cursor that may be ahead due to cache read-ahead. When the logical position changes, it always seeks the backend, then on success clears cache consumed/remaining state and resets the converter. A failed backend seek leaves the old converter/cache state intact.

`tests/decoder_cache_progress_seek.c` exercises cache and stack paths for partial converter errors, source errors accompanied by data, empty-source error draining, normal read/EOF, invalid cache state, backend format mismatch, oversized output spans, cursor overflow, and seek cache invalidation/read-ahead. The target is `decoder-cache-progress-seek` and is part of `make check`; no compiler or runtime result is claimed.

This is the Decoder core batch only. Resource Manager page/stream cursor arithmetic, Engine cached-node paths, and common Device callback/cache handling remain separate review targets.

## 11. Recommended transfer order

1. Public DSP and converter processing paths (filters, Fader/Panner, Channel Converter and Data Converter).
2. Data Source, AudioBuffer, Decoder and Resource Manager ranges/cursor/cache sizes.
3. Common Device callback and intermediary-cache paths, preserving partial progress and silence behavior.
4. Native backends one family at a time: Windows; PulseAudio/JACK; CoreAudio; sndio/audio(4)/OSS; OpenSL ES.
5. Revisit the ma_get_bytes_per_frame() return type only after every call site's arithmetic width, local destination type, pointer offset and native field constraint has an explicit disposition.

## 12. Validation boundary

This inventory was generated from the immutable upstream header blob above, not a modified generated header. The 131-call count records the original upstream call sites before numbered patches; patches 0013, 0014 and 0015 remove/rewrite several BPF expressions in their covered functions. The new range helper is a separate helper. Patches 0018–0020 add progress/error/cache guards without changing the original call-site count. The complete 0001–0019 stack has been checked for static hunk applicability (167 hunks); patch 0020's three old-side Decoder contexts were matched in a focused replay after 0001. The combined 0001–0020 replay, compilation, runtime tests, sanitizer run, native SDK build and 32-bit runtime remain unverified.

**Inventory consistency:** 131 call sites across 9 consumer groups; 74 enclosing functions were identified.
