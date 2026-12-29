# Reconciliation: fixed_v17 (S1-S45) vs ma-fork

Status: REPAIR-001 through REPAIR-003 are accepted for the tested Ubuntu 24.04 x86_64/GCC target. REPAIR-004 is partially implemented and validated through patches 0011-0018; acceptance is limited to the corresponding full-header and focused CI checks. Other unreviewed allocation paths and native platform/runtime matrices remain pending.

## Immutable references

- Repository: mrkalthenroyman/Librarys-Sources-Code
- Base branch HEAD: edd533c86660621c68a84304e83dcc5e7abaa950
- Reconciliation branch: reconcile/fixed-v17-s1-s45
- fixed_v17 source: miniaudio_batch_s1_to_s45_fixed_v17.c
- fixed_v17 SHA-256: f3608c4702817cd818a2e24757fbf287c9b6f6b9224fef0093b99ec3bed2cd5a
- Original S1-S45 SHA-256: 64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- ma-fork upstream Git blob: b8f61372d97c88b54b97227a5d1d60902726b8e4
- ma-fork upstream SHA-256 in upstream/SHA256SUMS: 6b376c7fbb1352ba1e0e432ab66069b335ea9405e45cb6c30b97ef0f3c9c3e0e

The correct comparison target is the generated ma-fork header (upstream + patches in order), not the separate top-level miniaudio.h file. The ma-fork build output is generated and is not committed in the repository. The full ordered patch stack (0001-0018) has now been applied in GitHub Actions against the exact immutable upstream SHA. `make size-max`, `make pcm-rb-overflow` and `make pcm-dynamic-channels` passed on Ubuntu 24.04 x86_64/GCC. The PCM RB suite passed 34 checks in both default and `MA_NO_STDINT` configurations; the dynamic-channel suite passed 14 checks in both the default and `MA_MAX_CHANNELS=32` builds. This validates REPAIR-001, REPAIR-002 and REPAIR-003 on that target only; it does not constitute a 32-bit runtime, native Windows/macOS/Android backend tests, hardware testing, the full `make check` matrix, or Engine integration.

## Existing ma-fork patch stack

| Patch | Blob SHA | Relevance to fixed_v17 |
|---|---|---|
| 0001 upstream dev fixes | 88c5b46f04ee6028b2c271e22a46beb02f9111cb | WASAPI, AAudio, Resource Manager, Decoder VFS, Engine init, seek/resampler and embedded codec changes. Several function areas need overlap review. |
| 0002 dr_flac unsigned prediction | ef0043c87d8c9084be2bb65c40221e882e9268df | Separate embedded FLAC predictor hardening; predictor implementation is not present in S1-S45 fixed_v17. Keep. |
| 0003 Linux native semaphore | 884b16abd2830123338a9e8b52dd479f3ad68950 | Additive Linux real-time optimization. Not part of fixed_v17 repairs; keep separate pending strict storage/ABI/alignment review. |
| 0004 Resampler ratio precision | 69d94c96068cd5e8617ad5881ee8cb057278e7a8 | Directly overlaps REPAIR-018. Both raise ma_resampler ratio precision to 1e-6; fixed_v17 uses the shared checked conversion helper from its earlier DSP repair. |
| 0005 public device notifications | 516732264e1fde11f52b11f53e5fa94e50d74815 | Additive API needed by the Soft Driver/custom callback backend. Not a duplicate repair; preserve as an opt-in extension dependency. |
| 0006 duplex unproduced-output silence | 6a18b9685fc865bcf7eb07dfdacdf81a2ec14689 | Exact tail-silence block is already present in the REPAIR-014 implementation inspected in fixed_v12 and carried forward by the repair log; retain 0006 as the current ma-fork baseline, but do not import that same block again with REPAIR-014. |
| 0007 f32-to-integer NaN/large-value handling | a3b24c2aa5863df7f6182e3a32f30e0c22d311e3 | Core shared PCM f32-to-integer conversion paths overlap REPAIR-008 and should not be duplicated; retain the distinct private dr_mp3 SIMD conversion hunk when REPAIR-008 is ported. |
| 0008 MA_SIZE_MAX 64-bit fallback | 7b4388882e282d1885f116169170dbaade2da72c | Port of REPAIR-001; full-header validation passed on Ubuntu 24.04 x86_64/GCC for normal and `MA_NO_STDINT`. |
| 0009 PCM RB checked frame-to-byte conversion | 38da44ef2d4d2afa393272effbedf906788cfbc7 | Port of REPAIR-002; checked `size_t` conversion for all six PCM RB APIs plus generic commit/seek-write bounds required to preserve fixed_v17 semantics. Full-header CI passed: 34 checks in default and 34 in `MA_NO_STDINT` under ASan/UBSan/float-cast-overflow. |
| 0010 dynamic-channel BPF and delay-size safety | d9f16851fe2c9434686e84914af2ad12d8df87df | Port of REPAIR-003; widens `ma_pcm_rb_init_ex()` BPF calculation before the `ma_uint32` representability check, validates delay allocation arithmetic in `ma_uint64`/`size_t`, clears the checked byte range, and widens delay sample indexing. Full-header CI passed 14 checks in default and `MA_MAX_CHANNELS=32` configurations. |
| 0011-0014 | PCM frame-range guards; DirectSound/WinMM; PulseAudio/JACK; CoreAudio AudioBufferList and sndio sizing | Individual patch notes below; full-header runs #31-#33 and #36 passed on Ubuntu 24.04 x86_64/GCC. CoreAudio layout helper: 8 checks in default and `MA_NO_STDINT`; no native CoreAudio/sndio runtime. |
| 0015-0018 | NetBSD/OpenBSD audio(4), OSS, OpenSL ES, device-cache/intermediary allocation guards | Individual patch notes below; full-header runs #43, #56, #65 and #69 passed on Ubuntu 24.04 x86_64/GCC. Each new helper suite passed in default and `MA_NO_STDINT`; native platform/device runtime limits are recorded per patch. |

## Preliminary REPAIR mapping

| fixed_v17 repair | ma-fork status | Next action |
|---|---|---|
| REPAIR-001 MA_SIZE_MAX portability | Not present in patches 0001-0007; upstream fallback remains 32-bit if SIZE_MAX is unavailable | Ported as patch 0008 on this reconciliation branch. It preserves the 64-bit `size_t` fallback and makes both preprocessor width tests cast-free. Full generated-header `make size-max` passed on 64-bit Ubuntu 24.04/GCC in normal and `MA_NO_STDINT` configurations. |
| REPAIR-002 PCM ring-buffer frame/byte arithmetic | ACCEPTED as patch 0009 after full-header CI run #22 | `ma_pcm_rb_get_size_in_bytes()` checks BPF/size_t conversion/multiplication; all six frame-based APIs use it. Two generic `ma_rb_commit_*` guards and the missing `ma_rb_seek_write()` offset bound are included to prevent checked oversized byte counts from wrapping or being reduced inside the generic layer. |
| REPAIR-003 BPF width and dynamic channel counts | ACCEPTED as patch 0010 after full-header CI run #27 | `ma_pcm_rb_init_ex()` computes bytes-per-frame in `ma_uint64` before narrowing and returns `MA_TOO_BIG` when the value cannot fit its `ma_uint32` BPF field. Delay allocation size uses checked `ma_uint64` arithmetic and `MA_SIZE_MAX`; delay sample indexing uses `size_t`. Dynamic APIs intentionally remain uncapped by `MA_MAX_CHANNELS`. |
| REPAIR-004 widened frame size and PCM range guards | PARTIALLY IMPLEMENTED as patches 0011-0018; focused/full-header CI checks passed on Ubuntu 24.04 x86_64/GCC | Continue auditing the remaining unreviewed allocations and perform native backend builds/runtime tests. Patch 0017's focused helper test does not compile the MA_ANDROID OpenSL backend; patch 0018's test does not compile Emscripten/WebAudio branches. |
| REPAIR-005 checked heap layouts and Pink Noise alignment | No equivalent identified | Port candidate; retain checked-layout helpers and their dependent changes together. |
| REPAIR-006 heap-backed lifecycle safety | No same-function overlap found with 0001 | Keep the slot allocator, job queue, object failure-cleanup and custom-resampler teardown changes; 0001 Resource Manager page-job ordering and Engine cleanup are separate layers. |
| REPAIR-007 DSP numerical parameter validation | No equivalent identified | Port candidate; includes shared finite/range helpers used by REPAIR-018. |
| REPAIR-008 defined PCM arithmetic and conversion safety | Partial direct overlap with 0007 | Use REPAIR-008's shared PCM sanitizer and range/volume/arithmetic fixes as canonical core implementation; retain only 0007's distinct dr_mp3 private conversion hunk. |
| REPAIR-009 typed PCM conversion/interleave APIs | No equivalent identified | Port candidate. |
| REPAIR-010 pointer offsets, generic buffers and PCM ring buffer | No equivalent identified | Port candidate; cross-check REPAIR-002/004 helper dependencies. |
| REPAIR-011 data source/decoder/resampler counts and ranges | No same-function overlap found with 0001 | Keep Data Source relative-range, callback-count, resampler arithmetic and Decoder cursor guards; 0001's ma_sound seek reset and VFS-init cleanup act on different paths. |
| REPAIR-012 custom resampler counts and stale cache invalidation | No same-function overlap found with 0001 | Keep custom callback count validation and Decoder cache/logical-seek state; 0001's ma_sound processing-cache/resampler reset is a separate sound-node path. |
| REPAIR-013 partial converter progress/error propagation | No equivalent identified | Port candidate. |
| REPAIR-014 device fixed-size buffers/backend error handling | Partial exact overlap with 0006; 0001 backend-specific changes are additive | Its duplex playback tail-silence block matches 0006 exactly; avoid duplication. Keep REPAIR-014's additional early-return silence, cache/count/capacity guards and backend error propagation, while retaining separate WASAPI/AAudio fixes from 0001. |
| REPAIR-015 decoder intermediary/cache safety | No same-function overlap found with 0001 | Keep partial-progress/error/drain and stack-buffer guards; 0001's VFS handle cleanup concerns Decoder initialization ownership, not read-time cache progression. |
| REPAIR-016 DSP filter ranges and WAV Encoder callback errors | 0001 contains dr_wav parser updates, not necessarily the public WAV Encoder adapter | Keep the encoder callback repair unless exact same writer/adapter logic is found. |
| REPAIR-017 waveform and FLAC/MP3/Vorbis wrapper budgets | Wrapper layer is separate from 0001/0002 embedded codec internals | Preserve Waveform and codec-wrapper validation; keep compatible private codec hardening from 0001/0002, then validate with exact codec revisions and real-media tests. |
| REPAIR-018 Resampler ratio precision | Direct same-API overlap with 0004 | Both raise generic resampler ratio precision to 1e-6; REPAIR-007's shared `ma_rate_ratio_to_uint32()` helper is stronger than 0004's local upper-bound-only guard. Refactor the generated ma-fork implementation to call the shared helper; do not add a second ratio conversion path. |
| REPAIR-019 custom Decoder success status | Exact same three checks are fixed by 0001 | No duplicate patch; retain 0001's conditional error handling and close-on-real-failure behavior. |

## Rules for the merge

1. Never replace the full ma-fork header with fixed_v17; fixed_v17 is only the S1-S45 fragment.
2. Keep upstream immutable and treat the ordered patch stack as the source of truth.
3. Import one repair or one tightly related group at a time, starting with the earliest unrepresented REPAIR.
4. Before each import, compare the exact function body and its dependencies against the generated ma-fork source. Compare semantics, not source line numbers.
5. If both implementations solve the same defect, select the implementation with stronger validation, wider architecture coverage and fewer duplicated checks.
6. Keep additive extensions and platform-specific improvements that do not conflict with fixed_v17.
7. Every imported patch must have a focused baseline reproducer, regression test, configuration/sanitizer results where applicable, and an entry in ReadmeForUs.txt.
8. Keep native platform/hardware and full Audio Engine integration claims separate from syntax or stub-based tests. Full Audio Engine integration remains deferred until milestone 1.0v.

## Immediate next steps

- REPAIR-004 remains open after patches 0011-0018: audit the remaining allocations (device enumeration capacity, CoreAudio tracked-device growth, Resource Manager page buffers, Node Graph and Engine processing caches, and Decoder full-decode growth), review the separate OpenSL sample-rate conversion, then validate platform-specific branches with their native SDKs and hardware where available. REPAIR-005 stays deferred until this work is complete.
- Keep the public `ma_get_bytes_per_frame()` helper out of patch 0010; its consumers require a separate audit before any global width change.
- Patch 0009 already includes generic `ma_rb_commit_read/write` and `ma_rb_seek_write` bounds required to preserve fixed_v17 behavior. When REPAIR-010 is imported, skip these exact guards and retain its remaining pointer-offset/subbuffer-layout improvements.
- The 32-bit runtime matrix and native Windows/Apple/Android builds remain future work; the focused test's narrow-size_t branch is present but current CI was x86_64.


## REPAIR-001 import status (patch 0008)

- Patch file: patches/0008-size-max-64-bit-fallback-and-preprocessor-safe-width.patch
- Patch blob SHA: 7b4388882e282d1885f116169170dbaade2da72c
- Test: tests/size_max_fallback.c
- Test blob SHA: 956c2bc89bd594c7b806f21ce321f8d9fd862f9f
- Makefile blob SHA: 07c3751f7f81ef8018e1642edee162cd920fe8d7

Validation actually performed in this review:
- 64-bit Linux/GCC, against the fixed_v17 S1-S45 fragment with the later,
  intentionally omitted Resource Manager job handlers stubbed:
  default and MA_NO_STDINT both compiled, linked and ran successfully.
- Both variants passed AddressSanitizer, UndefinedBehaviorSanitizer,
  float-cast-overflow and leak detection.
- Both variants passed strict ISO C89 syntax-only compilation with no
  diagnostics.
- The patch's three unified-diff hunks applied to a fixture containing the
  exact upstream 0.11.26 source context; PASS.
- Baseline policy reproduced: the upstream 32-bit fallback does not equal
  the 64-bit size_t maximum when SIZE_MAX is absent.

Not yet performed:
- Full `make check`, 32-bit build/runtime, and native Windows/Apple/Android builds/backends remain untested.
- Full `make check`, 32-bit build/runtime, native Windows/Apple/Android
  builds, and device/hardware testing.

The local partial-source test used temporary stubs only for declarations
whose definitions fall outside S1-S45. The committed ma-fork regression
test intentionally has no such stubs because it is built against the
complete generated header.


## Full-header validation result — 2026-12-26

- GitHub Actions run: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51945044795
- Runner: Ubuntu 24.04 x86_64, GCC, GNU C99 test target.
- Verified immutable upstream SHA-256:
  `6b376c7fbb1352ba1e0e432ab66069b335ea9405e45cb6c30b97ef0f3c9c3e0e`.
- All patches 0001-0008 applied in order. Verbose patch output confirmed all three hunks in patch 0008 succeeded, including the previously missed `ma_zero_memory_64()` condition.
- Generated header SHA-256:
  `48c7ec0f9a63453fcc1bf217c8e4b5dbcc89053dde0dfdcf0239df0c4f5a0e72`.
- `make size-max` passed in both configurations:
  - Normal: `PASS: ptr_bytes=8 size_t_bytes=8 MA_SIZE_MAX_IS_64BIT=1 MA_NO_STDINT=0`.
  - `MA_NO_STDINT`: `PASS: ptr_bytes=8 size_t_bytes=8 MA_SIZE_MAX_IS_64BIT=1 MA_NO_STDINT=1`.
- Both builds used AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow instrumentation with sanitizer recovery disabled. The target sets `ASAN_OPTIONS=detect_leaks=0`; therefore this run does not claim leak-sanitizer coverage.
- The test covers the full size_t maximum, the 64-bit selector, and runtime copy/zero helper behavior against the complete generated header.
- Root cause found during validation: the copy-helper hunk header in patch 0008 declared 3 old/new lines although the hunk had 4. GNU patch accepted only the first two hunks, leaving the zero-helper preprocessor condition unchanged. Correcting the hunk count to 4/4 made all three hunks apply. This is fixed in the current patch blob above.
- The Makefile header recipe now invokes the patch script through `sh`, avoiding dependence on the executable bit of the committed script.
- Not covered: 32-bit targets, Windows/macOS/iOS/Android, ARM/NEON, native audio backends, full `make check`, real hardware, and Audio Engine integration.

Decision: REPAIR-001 is accepted into the reconciliation branch as patch 0008 for the verified 64-bit target. Keep the upstream file untouched and retain the platform/test caveats above.



## Fixed_v17 overlap audit — 2026-12-26

This pass resolves the requested overlap questions at function/behavior level. Evidence was separated deliberately:
- The ma-fork patch contents were fetched from the active reconciliation branch and reviewed directly (patch blobs listed above).
- The available source artifact was reconstructed as fixed_v12 from the original S1-S45 source plus its recorded cumulative diff. Its SHA-256 is `77d18b472dd0cf1726afd3231a3bdbff5e8caa2867596e00aa199f7af5032803`.
- The exact fixed_v17 source file itself was not retrievable from the Library in this session. The fixed_v17 repair log identifies the sequential changes from fixed_v12 through fixed_v17. Conclusions about paths not altered by later repair entries are therefore based on fixed_v12 source plus the repair log, not a fresh byte-for-byte comparison of the fixed_v17 file. This is not being represented as a full generated-header/source diff.

### Findings and merge decisions

1. **REPAIR-006 vs patch 0001 — complementary, not duplicate.**
   REPAIR-006 changes specific heap-backed lifecycle APIs and objects: slot allocator/job queue teardown, job queue initialization failure handling, child-object cleanup after failed preallocated initialization, custom resampler onUninit idempotence, and channel-converter custom-weight validation. Patch 0001's Resource Manager hunk introduces synchronized page-job posting/execution-order handling; its Engine initialization and ma_sound changes are separate call paths. Keep both sets. Do not treat the Resource Manager job-order patch as a replacement for job-queue/slot-allocator cleanup.

2. **REPAIR-008 vs patch 0007 — shared core behavior, plus one distinct codec hunk.**
   REPAIR-008 introduces the shared PCM-specific float sanitizer `ma_clip_f32_for_pcm_conversion()`, which maps NaN to zero and bounds infinities/out-of-range values before scalar conversion. Its inspected SSE2 and NEON paths also sanitize unordered values and clamp before integer conversion. This covers the shared public PCM conversion behavior addressed by the core hunks of 0007. REPAIR-008 additionally addresses signed-shift UB, fixed-point gain overflow, U8 silence-midpoint semantics, S24 sign extension and checked sample/frame byte ranges; these are not supplied by 0007. Patch 0007 also contains a separate private dr_mp3 float-to-S16/SIMD hunk; that code is outside the shared PCM wrapper and must be preserved as a distinct codec-level improvement. Decision: one shared PCM sanitizer in the core; preserve REPAIR-008's other arithmetic/range fixes and retain the private dr_mp3 hunk from 0007.

3. **REPAIR-011 vs patch 0001 — separate paths.**
   REPAIR-011 addresses Data Source callback count contracts, range-relative seek and loop invariants, linear/generic resampler frame-count arithmetic, Decoder cursor/range checks and seconds/frame representability. Patch 0001's sound seek change resets a sound node's processing cache and resampler after successful seek; its Decoder VFS changes address initialization status/file ownership. These are not replacements for the REPAIR-011 read/range/count guards. Keep both.

4. **REPAIR-012 vs patch 0001 — separate cache owners.**
   REPAIR-012 validates custom-resampler callback counts and repairs Decoder logical-cursor, input-cache invalidation, read-ahead seek decisions and cache bounds. Patch 0001 resets `ma_sound` processing cache and its engine-node resampler after a successful sound seek. The similar cache-reset intent belongs to a different object/pipeline. Keep both; do not transplant sound-node reset logic in place of Decoder cache invariants.

5. **REPAIR-014 vs patch 0006 — exact tail-block duplication; rest is additive.**
   The tail of `ma_device__handle_duplex_callback_playback()` in the available fixed_v12 source contains the same `totalFramesReadOut < frameCount` silence operation as patch 0006. REPAIR-014 also adds earlier invalid-state/cache/range early-return silence paths, converter/callback count checks, stack-capacity validation and backend-error propagation. Decision: when porting REPAIR-014, keep the behavior once and omit its duplicate tail hunk; preserve its additional guards. Patch 0001's WASAPI/AAudio-specific handling remains separate. This code comparison uses fixed_v12 plus the later repair log; it is not a newly retrieved fixed_v17 file comparison.

6. **REPAIR-015 vs patch 0001 — initialization ownership vs streaming progress.**
   REPAIR-015 preserves partial input/output progress across Data Converter and Decoder errors, drains buffered resampler output when the source ends/errors, validates intermediary/cache counts and protects stack-buffer capacity calculations. Patch 0001's VFS changes close a file handle only on genuine Decoder initialization failure. The latter does not solve read-time partial progress or buffered-output drainage. Keep both.

7. **REPAIR-017 vs patches 0001/0002 — wrapper checks vs embedded codec internals.**
   REPAIR-017 validates Waveform phase/cursor conversions and the public Vorbis/MP3/FLAC wrapper read/skip/count contracts. Patches 0001/0002 update embedded dr_wav/dr_flac/dr_mp3 internals, metadata/SIMD/platform handling and FLAC prediction arithmetic. These are different layers. Preserve wrapper validation and non-conflicting codec internals; validate them later against the exact embedded codec revisions and real media. The REPAIR-017 tests used controlled codec stubs, not real media integration.

8. **REPAIR-018 vs patch 0004 — same generic resampler API; helper implementation differs.**
   Both change `ma_resampler_set_rate_ratio()` from denominator 1000 to 1,000,000. Patch 0004 adds a local comparison against `4294967040.0`; fixed_v17's REPAIR-007 introduced the shared `ma_rate_ratio_to_uint32()` helper, validating null output/zero denominator, finite positive input, scaled finiteness and uint32 range before conversion. Use the shared helper for both generic and linear resampler paths. The final ma-fork reconciliation should replace the local 0004 guard with this helper rather than retaining duplicate validation logic.

9. **REPAIR-019 vs patch 0001 — already the same three fixes.**
   Patch 0001 includes the conditional `result != MA_SUCCESS` checks in generic, narrow-VFS and wide-VFS Decoder initialization, and closes the VFS handle only on the actual failure path. REPAIR-019 documents the same behavior and its focused regression. Keep patch 0001; do not port a duplicate repair.

### Current disposition

- **No patch 0009 was created in this overlap pass.** The audit itself did not require code changes; it establishes the deduplication rules for subsequent imports.
- Keep 0006 and 0007 in the current patch stack for now. They are active ma-fork fixes; deduplication is applied when the corresponding fixed_v17 repairs are ported, not by removing current behavior prematurely.
- Preserve patch 0001, including REPAIR-019's matching Decoder status fix. Continue to review its JACK process-wide no-op error callback separately; it remains excluded from automatic adoption because it suppresses host diagnostics.
- Next import work should resume at REPAIR-002, the earliest unrepresented item in the repair inventory. REPAIR-014/008 should later be integrated without duplicating 0006/0007. REPAIR-018 should use the shared helper rather than duplicate patch 0004's local guards.
- No changes to upstream or main. No native platform, live backend, real media decode or Audio Engine integration result is inferred from this static/source review.



## REPAIR-002 import status (patch 0009) — 2026-12-26

Patch:
- `patches/0009-pcm-ring-buffer-checked-frame-byte-conversion.patch`
- Git blob SHA: `38da44ef2d4d2afa393272effbedf906788cfbc7`
- Test: `tests/pcm_rb_size_overflow.c`
- Test blob SHA: `7b9b8955ceea6c66ef5959545fcda5cf5266307c`
- Makefile blob SHA after adding `pcm-rb-overflow`: `7987afb2b26a522d7948313c2517884302273cfd`
- Workflow blob SHA after enabling both test targets: `b0266dda122821b585d36f9cc41ca27fdc75a4ab`
- README blob SHA: `11e622f4252e51bd87b201dc78dcde3e7202a9e5`

Source identity and scope:
- Patch applies to the pinned immutable upstream header:
  blob `b8f61372d97c88b54b97227a5d1d60902726b8e4`.
- It does not modify `ma_pcm_rb_get_bpf()`, `ma_pcm_rb_init_ex()`, or the public `ma_get_bytes_per_frame()` helper. Those belong to the later REPAIR-003/related BPF-width work.
- It adds `ma_pcm_rb_get_size_in_bytes()` and routes all six public PCM ring-buffer frame-based operations through it: acquire_read, acquire_write, commit_read, commit_write, seek_read and seek_write.
- Acquire functions preserve their existing clamping behavior for representable large requests. If a request cannot fit size_t, the helper returns `MA_TOO_BIG` before changing the caller's frame count or output byte count.
- Commit/seek pass the complete checked `size_t` byte count to the generic ring buffer. Arithmetic overflow and a valid but out-of-capacity operation therefore remain distinct.
- `ma_pcm_rb_acquire_write()` also gains the missing null frame-count pointer check already present in the fixed_v17 S1-S45 source.

Why patch 0009 also changes generic RB bounds:
- The S1-S45 source used subtraction-based bounds in `ma_rb_commit_read()` and `ma_rb_commit_write()` before narrowing to ma_uint32; pinned upstream narrowed first, allowing a large byte count to wrap before comparison.
- The S1-S45 source also rejected `offsetInBytes > subbufferSizeInBytes` in `ma_rb_seek_write()`. Upstream checked only for a NULL pointer in this function, while `ma_rb_seek_read()` already had the size bound.
- The first full-header regression run reproduced this missing guard: all preceding checks and both MA_SIZE_MAX configurations passed, but the oversized `ma_pcm_rb_seek_write()` assertion failed.
- Patch 0009 was extended with the matching generic seek-write bound from S1-S45. The current patch therefore preserves all three generic guards needed to keep checked large frame-to-byte values from wrapping or being reduced inside the generic layer.


Focused regression:
- `tests/pcm_rb_size_overflow.c` initializes a real f32 stereo 8-frame ring buffer.
- It verifies the helper's normal 64-byte calculation and, on 64-bit size_t, the exact `0x100000040` (4 GiB + 64) byte result for `0x20000008` frames.
- It exercises normal acquire/commit/read data parity, all six wrapper overflow paths, unchanged state on rejected operations, representable oversized acquire clamping, the generic commit bounds and the missing-size-pointer guard.
- Make target `pcm-rb-overflow` builds and runs the complete implementation in default and `MA_NO_STDINT` configurations with AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow instrumentation. Leak detection is disabled in this target, consistent with the existing size-max target.
- The current GitHub Actions workflow now runs `make size-max pcm-rb-overflow CC=gcc` after applying all patches 0001-0009 to the verified upstream snapshot. The first regression pass caught the missing generic seek-write bound; that guard is now present in the updated patch blob above, and a fresh full-header CI run is in progress.

Full-header validation — GitHub Actions run #22:
- URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51949855250
- Runner: Ubuntu 24.04 x86_64, GCC.
- Verified immutable upstream snapshot and applied patches 0001-0009 in order.
- Generated header SHA-256:
  `7b47dfc32c747d99197b285113683f50b06ee63ca332646c6ac8974ae6ee9a09`.
- `make size-max` passed in default and `MA_NO_STDINT` configurations.
- `make pcm-rb-overflow` passed:
  - Default: `PCM_RB_OVERFLOW_CHECKS=34`, `PCM_RB_OVERFLOW_RESULT=PASS`.
  - `MA_NO_STDINT`: `PCM_RB_OVERFLOW_CHECKS=34`, `PCM_RB_OVERFLOW_RESULT=PASS`.
- Both targets used AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow with sanitizer recovery disabled. `ASAN_OPTIONS=detect_leaks=0` was used; this run does not claim leak-sanitizer coverage.
- The first updated full-header run caught the missing generic `ma_rb_seek_write()` bound. After that guard was added to patch 0009, run #22 passed.
- Not covered: 32-bit runtime, Windows/macOS/iOS/Android native SDKs, ARM/NEON, physical audio backends or Audio Engine integration.

Decision:
- Patch 0009 is **ACCEPTED** as the ma-fork import of REPAIR-002 for the tested Ubuntu 24.04 x86_64/GCC target.
- Proceed to REPAIR-003, keeping BPF-width/`ma_pcm_rb_init_ex()` changes separate.
- When importing REPAIR-010, do not duplicate the generic commit/seek-write bounds already included in patch 0009; retain its other pointer-offset and subbuffer-layout fixes.
- Neither `main` nor `upstream/miniaudio.h` has been modified.


## REPAIR-003 import status (patch 0010) — 2026-12-26

Patch:
- `patches/0010-dynamic-channel-bpf-and-delay-size-safety.patch`
- Git blob SHA: `d9f16851fe2c9434686e84914af2ad12d8df87df`
- Test: `tests/pcm_dynamic_channels.c`
- Test Git blob SHA validated by full-header run #27: `2f682e98e0c8d118781f9645d3f70497cc07876d`
- Makefile blob SHA: `fa133f03f055c1fc995e0ed862dd1690a6cbc592`
- Workflow blob SHA: `3b8c3087d53ada6253ebe0d4e0f179c01b865d1e`

Scope and arithmetic:
- `ma_pcm_rb_init_ex()` now validates channels and the `ma_format` enum before consulting the sample-size table. It computes `bytesPerSample * channels` in `ma_uint64`, returns `MA_TOO_BIG` if the mathematical BPF exceeds `UINT32_MAX`, and only then narrows to the `ma_uint32` BPF stored by `ma_pcm_rb`.
- The PCM ring-buffer initializer checks both subbuffer frame-to-byte products against `MA_SIZE_MAX` before converting them to `size_t` and calling `ma_rb_init_ex()`. This is separate from patch 0009's six runtime frame/byte wrappers.
- `ma_delay_init()` calculates the f32 BPF directly in `ma_uint64`, checks multiplication by `delayInFrames` for `ma_uint64` overflow, and verifies the result is representable by `size_t` before allocation. The zero-initialization uses `ma_zero_memory_64()` with the exact validated byte count rather than recomputing the size through the narrow BPF helper.
- `ma_delay_process_pcm_frames()` computes the internal sample index in `size_t`, so `cursor * channels` is not evaluated in `ma_uint32`.
- No `MA_MAX_CHANNELS` cap was added to the dynamic-channel PCM ring-buffer or delay APIs. The public `ma_get_bytes_per_frame()` helper was deliberately left unchanged; its other call sites are outside this repair and need their own compatibility audit.
- Public API and structure layout are unchanged.

Regression:
- A 255-channel f32 PCM ring buffer and a 255-channel delay both initialize successfully.
- A two-frame, 255-channel delay processes all 510 samples and preserves the expected sample values.
- f32 BPF for `channels=0x40000001` is exactly 4,294,967,300 bytes. The PCM ring buffer rejects it with `MA_TOO_BIG` before narrowing; the delay path preserves the full value for allocator/size validation.
- On the 64-bit runner, the refusing custom allocator observed the full 4,294,967,300-byte delay request. The test also exercises `ma_uint64` multiplication overflow, zero channels/frames, unknown sample format, and negative/out-of-range enum values.
- The test has no stubs and compiles against the complete generated header. Target `make pcm-dynamic-channels` builds and runs it both normally and with `-DMA_MAX_CHANNELS=32`, proving the dynamic APIs do not inherit the fixed channel-map limit.

Full-header validation — GitHub Actions run #27:
- URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51953833039
- Runner: Ubuntu 24.04 x86_64 / GCC.
- The immutable upstream SHA-256 was verified and patches 0001-0010 all applied in order. Patch 0010's three hunks applied successfully; there were no reject files.
- Generated header SHA-256: `4afb3e886322928c9ad1fd91b696e13a3837c765995caa9682fb4dfecdd3d3af`.
- `make size-max`: PASS in default and `MA_NO_STDINT` configurations.
- `make pcm-rb-overflow`: 34 checks PASS in default and 34 checks PASS in `MA_NO_STDINT`.
- `make pcm-dynamic-channels`: 14 checks PASS in default and 14 checks PASS with `MA_MAX_CHANNELS=32`.
- All test builds used AddressSanitizer, UndefinedBehaviorSanitizer, float-cast-overflow and `-fno-sanitize-recover=all`. `ASAN_OPTIONS=detect_leaks=0` was used; LeakSanitizer coverage is not claimed.
- The runner was 64-bit x86_64. The 32-bit `size_t` code path is present but was not executed. No native Windows/macOS/iOS/Android/ARM backend, real audio device or full Engine integration was tested.

Decision:
- REPAIR-003 is **ACCEPTED** as patch 0010 for the verified Ubuntu 24.04 x86_64/GCC target.
- REPAIR-004, widened frame sizes and PCM range guards, is the next unrepresented repair.
- Neither `main` nor `upstream/miniaudio.h` was modified.


## REPAIR-004 import status — patches 0011, 0012 and 0013 (2026-12-26)

REPAIR-004 is split by responsibility so the public PCM arithmetic and each device family can be independently reviewed.

### Patch 0011 — widened BPF and public PCM frame-range guards
- Patch blob: 129ef238d490740296cfca24e9af0f1167b15ffc.
- Test: tests/pcm_bpf_range.c.
- Widened ma_get_bytes_per_frame() to ma_uint64, introduced checked ma_uint64 multiplication and ma_get_pcm_frame_range_size(), and guarded affected PCM helpers before byte-range use.
- Full-header CI run #31: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51959379259
- BPF regression passed in default, MA_NO_STDINT and MA_MAX_CHANNELS=32 builds. The focused target excludes device I/O and does not validate backend paths.
- Generated header SHA-256: de2bb51fc051630950abcf44fa9a858474654e493eab42bdc4af3d85301ba117.

### Patch 0012 — DirectSound and WinMM buffer-size guards
- Patch blob: f079a0c4efd8e22c4f4ce362f118ae579fc85efc.
- DirectSound checks per-period, aggregate-buffer and two-period silent-padding ranges before narrowing to DWORD. The data loop widens BPF and the left-most multiplication operands.
- WinMM period-size and aggregate heap calculations use checked ma_uint64 arithmetic. Per-period sizes are bounded before WAVEHDR.dwBufferLength assignment; header arrays, heap offsets, and read/write pointer offsets are checked before conversion to size_t.
- Full-header CI run #32: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51970290864
- The run passed patch application, C89/C11/C++17 warning builds, smoke, MinGW Windows compile checks, size-max and PCM regressions.
- Generated header SHA-256: c4eb727437fd341e16cfb5140c86135ac3508ad0a2735d42b9043b7c2e32d301.
- MinGW validation is compile-only. No native Windows runtime or real DirectSound/WinMM device was exercised.

### Patch 0013 — PulseAudio and JACK size guards
- Patch blob: 5081bcb4dcb0f9c91eafd026b93959ff984bef17.
- PulseAudio pa_buffer_attr fields are 32-bit. The helper now computes period and total sizes with checked arithmetic and uses the UINT32_MAX sentinel to request server-selected defaults when inputs or requested sizes cannot be represented. It also removes the zero-period division path. Pulse read/write BPF locals are widened and guarded against zero.
- JACK now shares checked helpers for PCM intermediary buffer sizes and port-array byte lengths. Initial capture/playback allocations and the dynamic buffer-size callback both use checked PCM sizing; capture/playback port arrays are bounded before allocation.
- Regression file: tests/backend_size_guards.c; Make target: make backend-size-guards. It calls the actual private sizing helpers in the implementation translation unit. It covers normal/oversized Pulse attributes, zero periods, invalid format, normal JACK buffer and port sizes, product overflow and zero port count. It does not open a device.
- Full-header CI run #33: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51972423585
- All steps passed. BACKEND_SIZE_GUARD_RESULT=PASS, smoke ALL PASSED, size-max, PCM ring-buffer, dynamic-channel and BPF range regressions passed; MinGW Windows compile check passed.
- Generated header SHA-256: c25c4927cb2bfb5f110e8d82075cd901dde7c61fa55681e74cc6b178970ba8c8.

### Validation boundaries and remaining work
- All three full-header runs used Ubuntu 24.04 x86_64/GCC. Sanitizer targets use AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow. ASAN_OPTIONS=detect_leaks=0 is configured; LeakSanitizer coverage is not claimed.
- Runs #32 and #33 emitted one non-fatal -Wlong-long diagnostic in the C89/pedantic compilation (generated header line 59602 in run #32 and 59713 in run #33). It is tracked separately and does not fail CI; the exact source-level origin remains to be located.
- No 32-bit runtime, ARM/NEON, native macOS/CoreAudio, iOS, Android/OpenSL, BSD/audio4/OSS, physical audio-device runtime or full Audio Engine integration test was performed.
- Remaining REPAIR-004 work: audit the remaining device cache/intermediary allocations and backend-specific size fields; perform native Android NDK/OpenSL compilation and runtime validation, alongside the relevant native OS/device checks. The current OpenSL helper test does not compile the MA_ANDROID backend branch.
- Decision: patches 0011-0013 are accepted for the tested Ubuntu 24.04 x86_64/GCC build and regression matrix only. This is not completion of all REPAIR-004 backend work, and REPAIR-005 remains deferred until the remaining backend paths are reviewed.


## REPAIR-004 — patch 0014 (CoreAudio and sndio)

- Patch: `patches/0014-coreaudio-sndio-buffer-size-guards.patch`
- Patch blob SHA: `2ce932d22e491417d5c721ad1ea37c329d3d5aac`
- Test: `tests/backend_layout_size_guards.c`; blob SHA `d2c8996688d43ac21851ac1fa4684875c157ecdb`.
- Make target: `backend-layout-size-guards`.

CoreAudio:
- The common helper `ma_get_audio_buffer_list_allocation_info()` validates descriptor-array size, data offset, total allocation size, and the UInt32 size of each `AudioBuffer.mDataByteSize`.
- Interleaved layout uses one AudioBuffer for all channels; planar layout uses one AudioBuffer per channel.
- `ma_allocate_AudioBufferList__coreaudio()` now uses checked sizes before allocation and pointer-offset formation. Public API and AudioBufferList data layout are intended to remain unchanged.
- The test calls this actual helper without requiring Apple's CoreAudio SDK or opening a device. It validates the two layouts, per-buffer UInt32 overflow, total PCM-size overflow, descriptor-array overflow, invalid arguments and transactional output behavior.

sndio:
- `sio_read`/`sio_write` return values are stored as `size_t`, matching the API's byte-count type.
- Request byte counts are derived from `ma_get_pcm_frame_range_size()` before conversion to `size_t` and before calling sndio.
- Existing nonzero/zero success handling is intentionally unchanged. Short-transfer semantics and frame-count reporting need a separate contract review.

Full-header CI run #36:
- URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51974722808
- Correction commit for patch hunk context: `26f720a7d6e65072e3fd16b75d5d463156dc736e`. Run #35 had a patch-application context failure; extra original context lines fixed the anchor. No implementation or test logic changed.
- The immutable upstream snapshot was verified, and patches 0001-0014 applied in order.
- C89/C11/C++17 warning builds, smoke, MinGW compile-only, size-max and all PCM/backend regressions passed.
- `BACKEND_LAYOUT_SIZE_GUARD_RESULT=PASS checks=8` in default and `MA_NO_STDINT`.
- Generated header SHA-256: `726ca67e6794ceb9034a19737d2045cd1dccfd326e867ba98d7f86a5a1cedd4e`.

Validation limits:
- Ubuntu 24.04 x86_64/GCC only. MinGW is compile-only.
- No native CoreAudio SDK/runtime or BSD sndio runtime; no physical device test, 32-bit runtime, ARM/NEON or Engine integration.
- `ASAN_OPTIONS=detect_leaks=0`; LeakSanitizer coverage is not claimed.
- The non-fatal C89 `-Wlong-long` warning remains a separate TODO.

Decision:
- Patch 0014 is accepted for the tested CI matrix only.
- REPAIR-004 is still open: audio(4), OSS, OpenSL ES and remaining device cache/intermediary allocations must be reviewed before REPAIR-005.
- Neither `main` nor `upstream/miniaudio.h` was modified.



## REPAIR-004 — patch 0015 (NetBSD/OpenBSD audio(4))

- Patch: `patches/0015-audio4-buffer-size-guards.patch`
- Patch blob SHA: `67db5ab18437213c7be88084c3ca2d46bae6da5b`
- Test: `tests/audio4_size_guards.c`; final blob SHA `e01085633189b50693e4adc61da0259f774ecfbf`.
- Make target: `make audio4-size-guards`.

Implementation:
- Added `ma_get_pcm_frame_range_size_with_limits()`, which reuses the checked PCM frame-range helper, validates min/max bounds and `MA_SIZE_MAX`, and leaves output unchanged on failure.
- Added `ma_get_pcm_frame_count_from_byte_count()`, which validates format/channels/BPF, divides in `ma_uint64`, floors incomplete trailing frames to preserve current callback semantics, and rejects values above `UINT32_MAX`.
- NetBSD audio(4): period byte counts are widened and bounded before assignment to unsigned `fdInfo.blocksize`; the returned block size is validated before converting it back to frames.
- OpenBSD audio(4): requested bytes are bounded before assignment to unsigned `fdPar.round`; returned format, channel count and block size are checked before frame conversion.
- The NetBSD/OpenBSD fields are unsigned, so the code checks their unsigned representation bound rather than incorrectly using `INT_MAX`.
- audio4 callbacks now retain POSIX `ssize_t` results. Requested PCM byte ranges are checked against `MA_SSIZE_MAX` before conversion to `size_t` and the system call. Returned byte counts are converted to frame counts without narrowing first.

Regression:
- The focused test exercises the actual shared helpers without opening a BSD device.
- Covers ordinary and clamped sizes, max-bound rejection, invalid min/max, normal/partial byte-to-frame conversion, UINT32 frame overflow, invalid format/channels and null output.
- `AUDIO4_SIZE_GUARD_RESULT=PASS checks=10` in both default and `MA_NO_STDINT`.
- The first full-header attempt, CI #42, applied patches 0001-0015 cleanly but stopped because the test expected 64 frames for 512 bytes of s16 stereo. The correct bytes-per-frame is 4, so the test expectation was corrected to 128 frames (and 127 for 510 bytes). No implementation logic changed.
- Full-header CI #43: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51985099865
- The immutable upstream checksum was verified; patches 0001-0015 applied in order; C89/C11/C++17 warnings, smoke, MinGW compile-only and existing regressions passed.
- Generated header SHA-256: `6fa56eed9d11929fe5ab2f07523690929e554390adfd959a73469f967191eafa`.

Validation limits:
- Ubuntu 24.04 x86_64/GCC only. The arithmetic test has `MA_NO_DEVICE_IO`; native NetBSD/OpenBSD audio(4) headers, BSD builds and device runtime were not tested.
- MinGW is compile-only; no 32-bit runtime, ARM/NEON, physical device or full Audio Engine integration test.
- `ASAN_OPTIONS=detect_leaks=0`; LeakSanitizer coverage is not claimed.
- The existing non-fatal C89 `-Wlong-long` warning remains tracked separately (generated header line 59950 in run #43).

Decision:
- Patch 0015 is accepted for the CI matrix above only.
- At the time of this patch-0015 entry, OSS and OpenSL ES implementation remained pending; those paths were subsequently addressed in patches 0016 and 0017. Remaining device cache/intermediary sizing and native backend validation still keep REPAIR-004 open. REPAIR-005 remains deferred.
- Neither `main` nor `upstream/miniaudio.h` was modified.


## REPAIR-004 — patch 0016 (OSS) — follow-up review, 2026-12-27

- Patch: `patches/0016-oss-fragment-and-buffer-size-guards.patch`.
- Latest patch blob at this review: `a7a97fcc90525be984c938c250f0dd4fcf99d711`.
- Test: `tests/oss_size_guards.c`; latest blob: `ea12e31f1ff3d8a8d7238f2ea6bf91977b5b22e1`.
- Make target: `make oss-size-guards`.

### Follow-up corrections

The OSS Programmer's Guide states that SETFRAGMENT should be submitted immediately after opening the device, that nonzero fragment counts must be at least two, and that the actual fragment configuration must be queried after setting final sampling parameters.

Accordingly, this follow-up:
- Moves SNDCTL_DSP_SETFRAGMENT directly after a successful OSS device open, before SNDCTL_DSP_SETFMT / CHANNELS / SPEED.
- Keeps GETISPACE / GETOSPACE after the device parameters are finalized to obtain the actual fragment size and count.
- Rejects nonzero periodCount values below 2; zero remains the driver's-choice request.
- Bounds the requested fragment size to INT_MAX before rounding and rejects rounded sizes that cannot fit in the signed int request field.
- Keeps checked PCM read/write byte ranges limited to MA_SSIZE_MAX and derives returned frames from the byte count.

### Regression and current status

- The focused OSS test uses MA_NO_DEVICE_IO and exercises the fragment-request arithmetic and shared PCM byte/frame helpers. It does not open OSS or exercise a native device.
- The test covers a 2^30-byte fragment request, rejection of a one-fragment request, and rejection when the nearest power-of-two would exceed the signed request bound.
- Previous run #52 passed before these follow-up changes; it is not evidence for the corrected patch.
- Full-header CI run #56 completed successfully on 2026-12-27 for commit `2c5270372c9a64faa88d24fb02d078e0cece72ef`.
- The immutable upstream snapshot was verified and patches 0001–0016 applied in order. C89/C11/C++17 warnings, smoke (`ALL PASSED`), MinGW compile-only, size-max, PCM, backend, audio4 and OSS regression targets passed.
- `OSS_SIZE_GUARD_RESULT=PASS checks=15` in both the default and `MA_NO_STDINT` configurations.
- Generated header SHA-256: `e24b475152308dc58d4c679fa46770a419844c93516be6a204ef4063950a0695`.
- One non-fatal C89 `-Wlong-long` diagnostic remains in `ma_pcm_rb_pointer_distance()` (generated header line 60119); it is tracked separately and does not fail the run.
- Decision: patch 0016 is **ACCEPTED for the Ubuntu 24.04 x86_64/GCC full-header CI matrix only**. The focused OSS test uses `MA_NO_DEVICE_IO`; this does not constitute a native BSD build, 32-bit runtime, or physical OSS device test.
- Even after a passing run, acceptance is limited to the Ubuntu 24.04 x86_64/GCC full-header and focused regression matrix. No BSD native headers/device, 32-bit runtime, or physical OSS device is covered.

Decision:
- Keep REPAIR-004 open.
- CI #56 has completed successfully; the generated-header checksum and validation boundary are recorded above.
- OpenSL ES source audit is recorded in `ReadmeForUs.txt` (upstream blob `b8f61372d97c88b54b97227a5d1d60902726b8e4`): unguarded per-period and aggregate calculations were found in init/start/callback paths, Enqueue accepts `SLuint32`, and duplex total-frame arithmetic could wrap before byte conversion.
- Patch 0017 now supplies the checked sizing/offset helpers, integrates them into capture/playback init, callbacks and start, and avoids changing the public `ma_device` layout. Its focused helper tests and full patch-stack CI validation are recorded below.
- The separate `sampleRate * 1000` conversion in `ma_SLDataFormat_PCM_init__opensl` remains an open audit item.
- Neither main nor upstream/miniaudio.h was modified.



## REPAIR-004 — patch 0017 (OpenSL ES) — 2026-12-27

Patch:
- File: `patches/0017-opensl-buffer-size-overflow-guards.patch`
- Commit: `884c2859d232b8fa7331b39919945d20e39df2de`
- Focused test: `tests/opensl_size_guards.c` (commit `020369fa15deb9790dd0f002f3959e4402548675`)

Implementation:
- Added `ma_get_opensl_buffer_sizes()` to validate a nonzero period geometry, ensure each Enqueue period byte count fits `SLuint32`, check the total frame count before narrowing to the `ma_uint32` client-read API, and verify aggregate allocation size against `MA_SIZE_MAX`.
- Added `ma_get_opensl_buffer_offset()` to check period indices, offset multiplication and full-period containment before pointer arithmetic.
- Integrated the helpers into capture/playback initialization allocations, callbacks and device start. Duplex startup validates both geometries before starting either side; the checked total frame and byte counts are reused for preload and silence-buffer operations.
- No public `ma_device` fields or public API layouts were changed.
- The separate `sampleRate * 1000` conversion in `ma_SLDataFormat_PCM_init__opensl` is not covered by this patch.

Focused tests:
- `MA_NO_DEVICE_IO`; no OpenSL ES headers or Android runtime are required by this helper test.
- 12 checks cover normal period/aggregate sizing, per-Enqueue `uint32` overflow, aggregate frame-count overflow, 4 GiB aggregate behavior under 64-bit versus `size_t` bounds, invalid zero/null inputs, valid offsets, invalid indices and truncated buffers.
- `make opensl-size-guards` is included in `make check` and the full-header workflow. Both the default and `MA_NO_STDINT` configurations passed.

CI evidence:
- GitHub Actions run #65: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52093793402
- Tested commit: `1d48424834b3bdd95d23f93875366ca6d73702eb`; completed successfully on 2026-12-27.
- Log confirms patches 0001–0017 applied in order and the full-header regression completed with `ALL PASSED`.
- `OPENSL_SIZE_GUARD_RESULT=PASS checks=12` in both default and `MA_NO_STDINT` configurations.
- Generated header SHA-256: `d4caa17b6234a10a2032c8ba7f3fbbb69ff946057a4c0e33ed4dfb5d1fc4a91a`.
- A non-fatal `-Wlong-long` warning was emitted at generated `miniaudio.h:60365:27`; it did not fail the run and remains visible for follow-up review.

Acceptance boundary:
- Patch 0017 is accepted for the Ubuntu 24.04 x86_64/GCC full-header CI and the focused `MA_NO_DEVICE_IO` helper tests only.
- This CI does not compile the `MA_ANDROID` OpenSL backend branch because Android NDK/SLES headers are not present. No Android-native build, physical device test, 32-bit runtime, or native OpenSL enqueue/callback execution was performed.
- REPAIR-004 remains open for remaining device/cache/intermediary sizing paths and native platform/backend validation. Keep REPAIR-005 deferred until that work is complete.


## REPAIR-004 — patch 0018 (device cache and intermediary buffer sizing)

Patch:
- File: `patches/0018-device-cache-intermediary-size-guards.patch`.
- Clean patch blob SHA: `f2b5f14d67de896dd09a6f0f698013c19f18e2d7`.
- Clean patch commit: `f32dcb44267a09ea6094ec25dc20df2fb8cb3fbb`.
- Focused test: `tests/device_cache_size_guards.c`.
- Make target: `make device-cache-size-guards`, included in `make check` and the full-header workflow.

Implementation:
- Added `ma_get_array_size_in_bytes()` for checked element-count × element-size conversion, including `ma_uint64` multiplication and `MA_SIZE_MAX` bounds.
- Guarded the ALSA poll descriptor array count before adding the wakeup descriptor and before allocation.
- Guarded the playback input-cache PCM byte range before `realloc`.
- Widened and checked fixed-callback capture/playback intermediary buffer sizes before allocation; zero capacities are rejected.
- Guarded WebAudio AudioWorklet and ScriptProcessor intermediary sizes with checked PCM frame-range arithmetic and nonzero dimensions.
- No public `ma_device` layout changes.

Focused regression:
- 10 checks cover ordinary array sizing, multiplication overflow, exact/over-limit `MA_SIZE_MAX` bounds, zero count, invalid arguments, ordinary PCM range sizing and PCM byte-size overflow.
- `DEVICE_CACHE_SIZE_GUARD_RESULT=PASS checks=10` in both default and `MA_NO_STDINT` configurations.
- The focused test uses `MA_NO_DEVICE_IO`; it validates shared arithmetic helpers, not live backend callbacks.

CI #69:
- URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52101833946
- Tested clean-patch commit: `f32dcb44267a09ea6094ec25dc20df2fb8cb3fbb`.
- Completed successfully on 2026-12-27; immutable upstream verification, ordered patches 0001–0018, full-header regression and configured focused tests all passed.
- The 10 hunks in patch 0018 applied successfully with no fuzz. Two fuzz notices in the overall log belong to earlier patches, not patch 0018.
- Smoke test: `ALL PASSED`; C89/C11/C++17 compile checks passed; MinGW Windows cross-compile passed (compile-only).
- Other focused suites passed: PCM RB (34 checks in default and `MA_NO_STDINT`), dynamic channels (14 checks in default and `MA_MAX_CHANNELS=32`), backend layout (8 checks in both configurations), audio4 (10 in both), OSS (15 in both), OpenSL (12 in both), and device-cache (10 in both).
- Generated header SHA-256: `b5c652c1ec028f10ad37a406d017fa432a7880b4fd96ab5f1d2451169e8cc735`.
- A non-fatal C89 `-Wlong-long` warning remains at generated `miniaudio.h:60448`, on the `0x7FFFFFFFULL` constant in `ma_pcm_rb_pointer_distance()`; track it separately.

Acceptance boundary:
- Patch 0018 is accepted for the Ubuntu 24.04 x86_64/GCC full-header CI and focused helper tests only.
- Linux CI compiles the ALSA branch with installed development headers but opens no physical ALSA device.
- Emscripten-only Worklet/ScriptProcessor code was not compiled or run; Emscripten/browser validation remains pending.
- No 32-bit runtime, native Windows/macOS/Android backend runtime, BSD device runtime, ARM/NEON test or physical audio-device test is implied.
- REPAIR-004 remains open for the other allocation paths listed in the audit above and native platform/backend validation. REPAIR-005 remains deferred.
- Neither `main` nor `upstream/miniaudio.h` was modified.


## Patch 0020 acceptance and next REPAIR-004 audit — 2026-12-27

- Patch 0020 (`patches/0020-coreaudio-global-device-tracking-size-and-ownership-guards.patch`) is accepted for the verified Ubuntu 24.04 x86_64/GCC full-header CI matrix.
- GitHub Actions run: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52126926370 — success.
- Immutable upstream snapshot verification passed. Patches 0001-0020 applied in order. Patch 0020's six hunks all succeeded at 6460, 36551, 36595, 37357, 37392 and 37423 with no fuzz; no reject file was generated.
- New regression `tests/coreaudio_tracking_size_guards.c`: `COREAUDIO_TRACKING_SIZE_GUARDS_RESULT=PASS checks=29` in default and `MA_NO_STDINT` configurations under ASan/UBSan/float-cast-overflow.
- Smoke passed; C89/C11/C++17 library and extension compile checks passed; MinGW compile-only passed. One known non-fatal C89 `-Wlong-long` warning remains tracked. LeakSanitizer was disabled in the focused CI targets.
- Generated header SHA-256: `e0fd89c6ae315206df4b32fac754fae3007124ebbc2bea41eaa519a887f86dff`.
- Acceptance is limited to the Linux full-header/helper matrix. The workflow defines `MA_NO_COREAUDIO` for the focused test and does not compile or execute the Apple Desktop backend. Native Apple SDK compile and macOS default-device/AudioUnit cleanup testing are still required.

### Resource Manager stream page-buffer audit — candidate, no patch yet

- Immutable source reviewed: `upstream/miniaudio.h`, blob `b8f61372d97c88b54b97227a5d1d60902726b8e4`.
- Default page duration macro is `MA_RESOURCE_MANAGER_PAGE_SIZE_IN_MILLISECONDS = 1000` at source line 69530.
- `ma_resource_manager_data_stream_get_page_size_in_frames()` and `ma_resource_manager_data_stream_get_page_data_pointer()` are at lines 72295 and 72303. The latter calculates `(pageSize * pageIndex + relativeCursor) * bytesPerFrame` without widening the frame offset before the first multiply/add.
- `ma_job_process__resource_manager__load_data_stream()` starts at line 73450. It declares `pageBufferSizeInBytes` as `ma_uint32` at 73454, computes `pageSizeInFrames * 2 * ma_get_bytes_per_frame(...)` at 73503, then passes the narrowed value to `ma_malloc()` at 73505.
- Patch 0011 widened `ma_get_bytes_per_frame()` to `ma_uint64`, but this local byte-size variable remains `ma_uint32`. The first `pageSizeInFrames * 2` operation can also overflow in 32-bit arithmetic before the widened bytes-per-frame operand participates. This can produce a smaller allocation than the two pages require; the subsequent page fill/offset path can then address beyond the allocation for sufficiently large decoder metadata. The arithmetic defect is confirmed statically; an end-to-end malicious-file overwrite has not yet been reproduced.
- The page-size calculation is configurable and ultimately stored as `ma_uint32`; it should be validated in a wider type and reject zero/unrepresentable values before use. The default 1000-ms setting avoids the frame-count overflow for ordinary 32-bit sample rates, but does not protect the byte-size product.
- Two adjacent initialization-lifecycle defects were found in the same load job: (1) if `ma_decoder_init_vfs[_w]()` succeeds but `ma_decoder_get_length_in_pcm_frames()` fails at line 73488, the function jumps to `done` before setting `isDecoderInitialized`; the free job at 73559 therefore skips `ma_decoder_uninit()`, leaving the decoder/VFS/backend resources live. (2) after page-buffer allocation failure, line 73507 explicitly calls `ma_decoder_uninit()` but leaves `isDecoderInitialized=MA_TRUE`; a later free job calls it again at line 73560. `ma_decoder_uninit()` at lines 67563-67584 tears down the backend/converter and frees `pInputCache` without resetting the relevant state, so this second call is not safely idempotent.
- Patch 0001 does not fix the page-buffer size or these load-data-stream cleanup transitions; its nearby Resource Manager data-source vtable change is separate. Patch 0011 widens the BPF helper but does not widen this local allocation variable or the page-offset frame arithmetic.
- Recommended candidate patch 0021: add a platform-independent checked page-frame/page-byte sizing helper using wide intermediate arithmetic and `ma_get_array_size_in_bytes()`; store the allocation size in `size_t`; widen page-offset arithmetic before multiply/add; and make decoder ownership/cleanup transitions single-owner and idempotent by setting the initialization flag only after successful page-buffer allocation, cleaning up explicitly on length-query/size/allocation failures, and preventing duplicate teardown.
- Focused tests should cover normal 44.1/48-kHz layouts, zero/very-low and extreme sample rates, configurable page-size overflow, multi-channel/format BPF boundaries, `MA_SIZE_MAX` overflow, 32-bit count boundaries, page-one offset arithmetic, allocator-injected page-buffer OOM, a custom decoder whose length query fails, and exactly-once backend uninitialization. Run default and `MA_NO_STDINT` under sanitizers plus full patch-stack CI.
- This is a static audit only. No Resource Manager code has been changed and no patch 0021 has been created.

- REPAIR-004 remains OPEN for Resource Manager, Node Graph/Engine processing caches, Decoder full-decode growth, and native platform validation. REPAIR-005 remains DEFERRED.


## Patch 0021 implementation — Resource Manager stream page-buffer sizing and cleanup

Patch:
- File: `patches/0021-resource-manager-stream-page-buffer-size-and-cleanup.patch`.
- Regression: `tests/resource_manager_stream_page_buffer.c`.
- Make target: `make resource-manager-stream-page-buffer`, included in `make check` and the full-header GitHub Actions workflow.
- The immutable upstream source remains `upstream/miniaudio.h`; no patch from 0001–0020 was edited.

Implementation:
- Added `ma_resource_manager_data_stream_get_page_buffer_size()`: it validates the configurable page duration, rejects rates that produce a zero frame count, widens the duration × sample-rate quotient operation, enforces the `ma_uint32` page cursor/count limit, checks the two-page frame multiplication and uses `ma_get_array_size_in_bytes()` to obtain a `size_t` allocation size.
- Added `ma_resource_manager_data_stream_get_page_offset_in_bytes()`: page index and relative cursor are validated; frame multiplication/addition is performed in `ma_uint64` before checked conversion to a byte offset.
- The load job no longer keeps the two-page allocation byte count in `ma_uint32`. A dedicated initializer validates and allocates the page buffer before setting `isDecoderInitialized`, so the decoder is not visible to other stream operations while its length is being scanned or before its storage exists.
- A length-query failure and either page-size validation or page-buffer allocation failure now release the successfully initialized decoder through one cleanup helper. The helper clears `isDecoderInitialized` before teardown; the later free job therefore does not uninitialize the same decoder a second time.
- The pre-existing initial-seek result handling was deliberately left unchanged; it is a separate behavior review item.

Focused test:
- 24 checks cover 44.1-kHz and 48-kHz page sizes, zero duration, sub-1-kHz sample rate, zero bytes per frame, duration/page-frame overflow, 32-bit page-frame boundary behavior, two-page `size_t` allocation bounds, page 0/page 1 offsets including the one-past-end offset, invalid page indexes/cursors, the `UINT32_MAX` page-two frame-offset addition, and oversized byte-offset arithmetic.
- The decoder length failure and page allocation OOM paths assert that the backend `onUninit` callback and decoder input-cache free callback each run exactly once and that the initialized flag remains false.
- Both default and `MA_NO_STDINT` test variants are wired under ASan/UBSan/float-cast-overflow with LeakSanitizer disabled, matching the existing focused test conventions.

Acceptance — GitHub Actions run #52283472940:
- Run URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52283472940
- Tested head: `a0cca1d31e3891f49ab7d4215c4b49ee6424c77d` (same as the reconciliation branch head at acceptance); run and job concluded `success` on 2026-12-28.
- Immutable upstream SHA256 verification passed. The ordered patch stack 0001–0021 applied. Patch 0021's three hunks succeeded at generated-header lines 71217, 74103 and 75304 with no fuzz. The workflow's `find build -name '*.rej'` emitted no reject path; `build/miniaudio.h.orig` is an ordinary patch backup, not a reject.
- `RESOURCE_MANAGER_STREAM_PAGE_BUFFER_RESULT=PASS checks=24` was emitted in both default and `MA_NO_STDINT` variants. These targets were compiled with AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow sanitization; LeakSanitizer was disabled, matching the existing test convention.
- Full regression reported `ALL PASSED`. C89, C11 and C++17 compile checks passed; MinGW cross-compilation of the library and extension passed (compile-only). The existing non-fatal C89 `-Wlong-long` warning at the PCM ring-buffer pointer-distance constant remains separate.
- Generated full-stack header SHA-256: `9b2a38be5e2aef410fd96c8dcc4eda837188a776847fde77d2bec7fb47d105d2`.
- Patch 0021 is ACCEPTED for the Ubuntu 24.04 x86_64/GCC full-header and focused-helper matrix only. The test defines `MA_NO_DEVICE_IO`: it does not cover live audio hardware, custom VFS end-to-end streaming, or native backend runtime.
- Native custom-VFS/decoder integration and non-Linux native runtime matrices remain separate validation areas. REPAIR-004 remains OPEN for the remaining Resource Manager/Node Graph/Engine cache and Decoder growth audit plus platform validation; REPAIR-005 remains DEFERRED.



## REPAIR-004 next audit — Decoder full-decode buffer growth (candidate 0022; audit only)

Immutable source:
- Source: `upstream/miniaudio.h`, blob `b8f61372d97c88b54b97227a5d1d60902726b8e4`.
- Main target: `ma_decoder__full_decode_and_uninit()`, source lines 67911–67989.
- Related Resource Manager decoded-buffer path: `ma_resource_manager_data_buffer_node_init_supply_decoded()`, source lines 70675–70766.
- No code patch 0022 has been created in this audit.

Confirmed findings in `ma_decoder__full_decode_and_uninit()`:
1. Capacity growth uses `newDataCapInFrames = dataCapInFrames * 2` with no checked multiplication. If the uint64 multiplication wraps to zero, the code resets capacity to 4096 instead of reporting an overflow; this loses the monotonic-growth invariant.
2. The allocation guard evaluates `newDataCapInFrames * bpf` in `ma_uint64` before comparing it with `MA_SIZE_MAX`. Because `bpf` is already `ma_uint64` after patch 0011, the expression can still overflow in 64-bit arithmetic. A wrapped product can pass the comparison and then be narrowed to `size_t` for `ma_realloc()`, potentially requesting an undersized allocation.
3. The output pointer offset repeats `totalFrameCount * bpf` without an explicit checked conversion to a `size_t) byte offset. Its safety currently depends on the preceding capacity invariant, which is precisely the invariant the unchecked growth code can break.
4. On capacity-size rejection and on `ma_realloc()` failure, the function frees `pPCMFramesOut` and returns immediately but does not call `ma_decoder_uninit(pDecoder)`. The caller has already initialized the decoder; this path can retain backend, VFS, converter and decoder-cache resources.
5. The loop breaks whenever `ma_decoder_read_pcm_frames()` returns anything other than `MA_SUCCESS`, but the function later unconditionally returns `MA_SUCCESS`. `MA_AT_END` is the normal completion signal; other errors such as backend/IO failures are currently indistinguishable from successful end-of-file. This is a separate behavioral correction to decide deliberately rather than silently combine with the allocation hardening.

Related Resource Manager finding (separate patch scope):
- `ma_resource_manager_data_buffer_node_init_supply_decoded()` first allocates and initializes `pDecoder`. If `ma_decoder_get_length_in_pcm_frames()` fails, it returns directly at source line 70701 without uninitializing or freeing that decoder object.
- The same function calculates `dataSizeInBytes = totalFrameCount * ma_get_bytes_per_frame(...)` in `ma_uint64` and only then checks `dataSizeInBytes > MA_SIZE_MAX`. The product itself is unchecked and may wrap before the comparison, leaving a possible undersized decoded buffer.
- This is the Resource Manager decoded-data node path, not the streaming two-page path fixed by patch 0021. Keep it separate from the standalone decoder full-decode patch unless a future review establishes a narrower shared implementation.

Relationship to existing patches:
- Patch 0011 widens the BPF return type, but does not change the full-decode growth function or check its capacity × BPF multiplication.
- Patch 0018 adds `ma_get_array_size_in_bytes()`, which is available to a new patch in the ordered stack and is a suitable primitive for checked capacity-to-byte conversion.
- Patch 0001, 0011 and 0018 do not contain changes to `ma_decoder__full_decode_and_uninit()`; no patch through 0021 currently addresses this path.

Candidate patch 0022 design:
- Add a small internal helper that computes the next frame capacity with checked uint64 doubling, rejects zero BPF, verifies BPF is representable by `size_t), and calculates the allocation bytes with `ma_get_array_size_in_bytes()`.
- Calculate the write offset from `totalFrameCount) through the same checked array-size helper before pointer arithmetic.
- Route capacity-overflow and allocation-failure paths through one cleanup exit that frees the partial PCM buffer and calls `ma_decoder_uninit()) exactly once.
- Commit `pFrameCountOut` and `ppPCMFramesOut` only on success, preserving the wrappers' initial zero/null outputs on failure.
- Keep read-error propagation as an explicitly reviewed policy choice: normalize `MA_AT_END` to normal completion, but test and decide whether all other errors must be returned. Do not leave the current unconditional success behavior unexamined.
- Do not change public structure layout or ABI.

Focused regression plan:
- Direct helper tests: initial 4096-frame capacity, ordinary growth, uint64 capacity-doubling overflow, zero BPF, BPF above `MA_SIZE_MAX), exact `MA_SIZE_MAX) byte limit, and one-byte-over rejection. Check output arguments remain unchanged on failure.
- Custom decoder backend with a counted `onUninit) callback and tracked `pInputCache) free callback.
- Inject first-allocation failure and growth-reallocation failure; require the partial PCM buffer to be freed and decoder/backend/cache cleanup to run exactly once.
- Use a small synthetic data source to fill the first capacity, trigger a second growth allocation, and exercise normal `MA_AT_END) completion without allocating large real buffers.
- Add an IO-error case to prove whether the error is propagated rather than converted to success.
- Run default and `MA_NO_STDINT) with ASan/UBSan/float-cast-overflow, then the full ordered patch-stack workflow.

Status:
- Static arithmetic and cleanup defects are confirmed by source inspection; no exploit or out-of-bounds runtime reproduction has been claimed.
- Candidate 0022 is not implemented and no code files were changed during this audit.
- Patch 0021 remains accepted within its documented Linux test boundary. REPAIR-004 remains OPEN; REPAIR-005 remains DEFERRED.



## Patch 0022 implementation — Decoder full-decode buffer growth and cleanup

Files:
- Patch: `patches/0022-decoder-full-decode-buffer-growth-and-cleanup.patch`.
- Regression: `tests/decoder_full_decode_growth.c`.
- Make target: `make decoder-full-decode-growth`; included in `make check` and the full-header workflow.
- Immutable `upstream/miniaudio.h` and patches 0001–0021 are unchanged.

Implementation:
- Added `ma_decoder_get_full_decode_buffer_capacity()`:  rejects invalid/zero BPF, checks BPF's size_t representability, performs checked uint64 capacity doubling, keeps capacity growth monotonic, and calculates the allocation byte count using `ma_get_array_size_in_bytes()`.
- Replaced the unchecked `newDataCapInFrames * bpf` allocation test with the checked helper and uses its size_t result directly in `ma_realloc()`.
- Calculates the write pointer's byte offset with `ma_get_array_size_in_bytes()` before using `ma_offset_ptr()`.
- Routes capacity validation, allocation failures, impossible frame-count results and read errors through one cleanup label. The partial output buffer is released and `ma_decoder_uninit()` is called exactly once on failure.
- Normalizes `MA_AT_END` to successful full-decode completion while returning other decoder read errors to the caller. Output PCM pointer and frame count are committed only on success.
- No public structure or ABI change.

Regression:
- 26 checks cover normal initial/growth capacity, zero BPF, uint64 doubling overflow, exact and over-`MA_SIZE_MAX` byte boundaries, BPF representability, injected initial allocation failure, injected growth realloc failure, backend/cache exactly-once cleanup, propagated read error cleanup, and normal successful full decode with EOF handling.
- Synthetic data source and allocation callbacks are used; both default and `MA_NO_STDINT` variants use ASan/UBSan/float-cast-overflow with LeakSanitizer disabled, following the existing test convention.

Acceptance — GitHub Actions run #52287647648:
- Run URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52287647648
- Tested head: `e9298b371d10101e59696c35dc39685d22422294`. This successful commit is an ancestor of the current reconciliation branch head. Commits after it changed only documentation files (`README.md`, `ReadmeForUs.txt`, and `RECONCILIATION_FIXED_V17.md`); the patch, regression source, Makefile, and workflow code are unchanged.
- Run and job concluded `success` on 2026-12-28. Immutable upstream hash verification passed.
- Ordered patch stack 0001–0022 applied. Both Patch 0022 hunks succeeded at generated-header lines 69579 and 69625 (offset +1671 lines for each) with no fuzz. The workflow's `find build -name '*.rej'` emitted no reject path; `build/miniaudio.h.orig` was an ordinary patch backup, not a reject.
- Focused results: `DECODER_FULL_DECODE_GROWTH_RESULT=PASS checks=26` in default and `MA_NO_STDINT`; `RESOURCE_MANAGER_STREAM_PAGE_BUFFER_RESULT=PASS checks=24` in both variants. Focused targets used ASan/UBSan/float-cast-overflow; LeakSanitizer was disabled, consistent with the existing workflow convention.
- Full smoke/header regression: `ALL PASSED`. C89, C11 and C++17 compile checks passed. MinGW compiled the library and extension (compile-only; not a Windows runtime test).
- The existing non-fatal C89 `-Wlong-long` warning at the `0x7FFFFFFFULL` PCM ring-buffer pointer-distance constant remains separately tracked.
- Generated full-stack header SHA-256: `50629a6f9b7d00037496459b8e97472014094cdb74d5f05e2df9aaeca37dcdb2`.
- Patch 0022 is ACCEPTED for the Ubuntu 24.04 x86_64/GCC full-header and focused-helper matrix only. Its synthetic regression defines `MA_NO_DEVICE_IO`; it does not validate physical audio hardware, production VFS file integration, or native Windows/macOS/Android/BSD/ARM runtime.
- The separate Resource Manager decoded-data findings recorded under candidate Patch 0023 remain outside the scope of 0022. REPAIR-004 remains OPEN; REPAIR-005 remains DEFERRED.


## REPAIR-004 follow-up audit — Resource Manager fully decoded data path (candidate 0023; audit only)

Immutable upstream:
- `upstream/miniaudio.h`, blob `b8f61372d97c88b54b97227a5d1d60902726b8e4`.
- Main initializer: `ma_resource_manager_data_buffer_node_init_supply_decoded()`, source lines 70675–70766.
- Synchronous caller: `ma_resource_manager_data_buffer_node_acquire()`, source lines 71087–71210.
- Node memory owner: `ma_resource_manager_data_buffer_node_free()`, source lines 70031–70069.
- Page decoder: `ma_resource_manager_data_buffer_node_decode_next_page()`, source starts at line 70767.
- Async page job: `ma_job_process__resource_manager__page_data_buffer_node()`, source starts at line 73239.
- No Patch 0023 is created in this audit.

Confirmed findings:
1. Decoder-init length failure leak:
   - `init_supply_decoded()` allocates `pDecoder` and initializes it successfully.
   - If `ma_decoder_get_length_in_pcm_frames()` fails, it returns the error directly at source line 70701.
   - It does not call `ma_decoder_uninit(pDecoder)` or `ma_free(pDecoder, ...)`. The caller receives no `ppDecoder` and cannot release either object. This leaks the decoder backend/VFS/converter/cache and the heap object.

2. Known-length PCM allocation multiplication is unchecked:
   - It calculates `totalFrameCount * ma_get_bytes_per_frame(...)` into a `ma_uint64` `dataSizeInBytes`, then compares the already-computed product to `MA_SIZE_MAX`.
   - The multiplication can overflow before the comparison. For example, a frame count whose byte product is an exact multiple of 2^64 can wrap to zero and pass the limit check; the subsequent allocation can be tiny while the later silence-fill/decode code assumes the full frame count.
   - Patch 0011 widened BPF to `ma_uint64`, but does not make this product checked. Patch 0018's `ma_get_array_size_in_bytes()` is available for a safe count × element-size result.

3. Synchronous partial decoded-data cleanup:
   - The synchronous decode path in `ma_resource_manager_data_buffer_node_acquire()` calls `init_supply_decoded()`, then repeatedly calls `decode_next_page()`.
   - If a later page decode fails, the caller uninitializes/frees the decoder, then falls through to `done`.
   - On failure, `done` removes the node and directly calls `ma_free(pDataBufferNode, ...)`; it does not call `ma_resource_manager_data_buffer_node_free()`.
   - When the data supply has already been set to decoded or decoded-paged, the node-free helper is what releases the PCM allocation or paged page list. Thus a mid-decode synchronous error can leak the already-allocated flat PCM buffer or accumulated paged data.
   - This is different from the async page-job path: the page job's final branch uninitializes and frees its decoder, while the node data is normally released later through the node-free job.

4. Related page size arithmetic:
   - `ma_resource_manager_data_buffer_node_decode_next_page()` computes `MA_RESOURCE_MANAGER_PAGE_SIZE_IN_MILLISECONDS * (pDecoder->outputSampleRate/1000)` into a `ma_uint64`. With the default 1000-ms macro and uint32 sample rate, the product is just below the uint32 limit, but an overridden duration can make the intermediate expression overflow before assignment.
   - The current page geometry is not validated as nonzero before use. It should be handled consistently with the accepted 0021 streaming-page helper, but a private Resource Manager decoded-page helper or a carefully shared internal helper needs review before implementation.

Scope proposal for candidate Patch 0023:
- Harden the known-length `totalFrameCount × BPF` calculation with `ma_get_array_size_in_bytes()` and transactional output state.
- Route the decoder length failure through one cleanup path that uninitializes and frees `pDecoder` exactly once.
- Fix synchronous failure cleanup so a partially initialized owned node releases decoded/decoded-paged content before the node object is freed; preserve the existing asynchronous node lifetime/job-order rules.
- Validate decoded-page frame geometry using wide arithmetic before allocating pages.
- Avoid public structure/ABI changes; do not change the streaming two-page path already accepted in 0021.

Focused regression plan:
- Custom VFS/decoder fixture where get-length returns an error after successful decoder initialization; assert backend/cache/free callbacks run once.
- Known-length sizes at exact and overflowing uint64/MA_SIZE_MAX byte boundaries; output and node supply type remain transactional on failure.
- Inject first-page and later-page allocations/read errors in synchronous full decode; verify flat PCM and paged page allocations are freed before the node object is released.
- Test async initialization error separately to verify error status and notification/fence signaling while preserving job-order lifetime.
- Test default and overridden page duration, sub-1-kHz output sample rate, zero page size and maximum sample rate.
- Run default and `MA_NO_STDINT` under ASan/UBSan/float-cast-overflow, followed by full ordered patch-stack CI.

Status:
- Findings are based on static source control-flow and arithmetic review; no crafted-file overwrite or runtime reproduction is claimed.
- No Patch 0023 or code change was created.
- Keep this Resource Manager path separate from Decoder full-decode Patch 0022.
- Patch 0021 and Patch 0022 are ACCEPTED within their documented Ubuntu 24.04 x86_64/GCC validation boundaries. REPAIR-004 remains OPEN; REPAIR-005 remains DEFERRED.



## Patch 0023 — Resource Manager decoded-buffer sizing and cleanup

Files:
- Patch: `patches/0023-resource-manager-decoded-buffer-sizing-and-cleanup.patch`.
- Regression: `tests/resource_manager_decoded_buffer_guards.c`.
- Make target: `make resource-manager-decoded-buffer-guards`; included in `make check` and the full-header CI workflow.
- Immutable `upstream/miniaudio.h` and patches 0001–0022 are unchanged.

Implementation:
- Added `ma_paged_audio_buffer_data_get_page_allocation_size()`: validates nonzero BPF, checks page-frame × BPF with `ma_get_array_size_in_bytes()`, then checks page-header addition before allocation.
- Added checked Resource Manager decoded-buffer sizing for total-frame × BPF, returning a size_t allocation size only when representable.
- Added checked Resource Manager page-duration × (sampleRate/1000) geometry through `ma_uint64_mul_checked()`; zero duration and rates below 1000 Hz are rejected without modifying the output.
- Added decoder cleanup helpers and routed a successful decoder initialization followed by a failed length query through exactly-once decoder uninit and heap-object free.
- Replaced decoded-page destination byte-offset multiplication with checked size conversion; guarded invalid decoder frame counts and decoded-frame counter overflow.
- Preserved `sampleRate` initialization for both flat decoded and decoded-paged data supplies.
- Updated the paged read path to preserve frames returned with `MA_AT_END`, propagate non-EOF errors, and treat successful partial pages as successful pages so paging can continue.
- Synchronous node-acquire failure now calls `ma_resource_manager_data_buffer_node_free()`, releasing Resource Manager-owned flat PCM or attached paged pages before freeing the node.
- No public structure-layout or ABI changes.

Focused regression:
- 26 sequential checks passed in both default and `MA_NO_STDINT`.
- Coverage includes decoded/page allocation sizing and overflow boundaries, the public paged allocator's output-reset behavior on overflow, page-duration geometry, decoder length-query cleanup (counted backend uninit, input-cache release and decoder-object free), and Resource Manager-owned flat/paged data cleanup.
- Both variants use AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow. LeakSanitizer is disabled, consistent with the existing workflow convention.
- The tests directly exercise internal helpers and the node-free owner. They do not execute a production VFS load end-to-end, the complete synchronous acquisition path with an injected mid-read failure, or threaded async job-order/fence/notification sequences. Those remain explicit validation follow-ups.

Acceptance — GitHub Actions run #52296628583:
- Run URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52296628583
- Tested head: `272717e1f2025e89df1f383d10b3be53a1280917`, which matches the current reconciliation branch head at acceptance.
- Run and job `161732936649` concluded `success` on 2026-12-28. Immutable upstream checksum verification passed.
- Ordered patch stack 0001–0023 applied. All six Patch 0023 hunks succeeded at generated-header lines 62457, 62496, 72356, 72669, 72745 and 73149, with no fuzz. The workflow's `find build -name '*.rej'` emitted no reject path; `build/miniaudio.h.orig` was an ordinary patch backup, not a reject.
- Results: `RESOURCE_MANAGER_DECODED_BUFFER_GUARDS_RESULT=PASS checks=26` in default and `MA_NO_STDINT`. Existing Patch 0021 streaming-page tests passed 24 checks in both variants; Patch 0022 decoder tests passed 26 checks in both variants.
- Full smoke/header regression: `ALL PASSED). C89, C11 and C++17 compile checks passed. MinGW compiled the library and extension (compile-only; not a Windows runtime test).
- The existing non-fatal C89 `-Wlong-long` warning at the `0x7FFFFFFFULL` PCM ring-buffer pointer-distance constant remains separately tracked.
- Generated full-stack header SHA-256: `2791f1ff87c44033e70bdd766a9cf8909845652dac70df9fda3f1dc057df198b`.
- Patch 0023 is ACCEPTED for the Ubuntu 24.04 x86_64/GCC full-header and focused-helper matrix only. Native VFS end-to-end, real threaded async job sequencing/fences/notifications, physical audio devices and native Windows/macOS/Android/BSD/ARM runtime are not covered.
- Patch 0021 and Patch 0022 remain ACCEPTED within their documented test boundaries. REPAIR-004 remains OPEN for the remaining native-platform and end-to-end Resource Manager validation; REPAIR-005 remains DEFERRED.



## Patch 0024 — Node Graph processing cache and stack sizing

Files:
- Patch: `patches/0024-node-graph-processing-cache-and-stack-size-guards.patch`.
- Regression: `tests/node_graph_cache_guards.c`.
- Make target: `make node-graph-cache-guards`; included in `make check` and full-header CI.
- Patch blob SHA: `490ae040affeb2522284998115b96146d47d5e15`.
- Regression blob SHA: `1bf9984140a3fb79c7e587070cc65b15fafff412`.
- Immutable upstream snapshot: `b8f61372d97c88b54b97227a5d1d60902726b8e4`; it is unchanged. Patches 0001–0023 are unchanged.

Implementation:
- Added checked size_t addition and power-of-two alignment helpers for Node Graph internal layouts.
- Added `ma_stack_get_allocation_size()` so `ma_stack_init()` checks fixed-header plus payload allocation before calling `ma_malloc()`.
- Reworked `ma_stack_alloc()`: checked alignment, verifies remaining capacity by subtraction, and forms the allocation pointer only after proving the allocation fits. Defensive `ma_stack_free()` guards offset underflow.
- Added checked helpers for processing-cache and default premix-stack sizes; Node Graph initialization rejects null config, channels outside 1–255, and unrepresentable cache/stack sizes before node initialization and allocation.
- `ma_node_translate_bus_counts()` validates each input/output bus channel count in 1–255 before the count is stored in `ma_uint8`.
- Reworked node heap layout sizing: checked bus-array sizes, per-bus cache byte counts, cumulative cache size, alignment and total heap additions.
- Reworked processing-cache copy/move arithmetic with checked byte sizes and checked sample offset before copying or moving cached floats.
- No public struct layout or ABI changes.

Focused regression:
- 37 unique sequential checks passed in both default and `MA_NO_STDINT`.
- Coverage includes checked size addition/alignment, stack total-size boundaries, actual stack allocation/free, rejected over-capacity requests and invalid offsets, processing-cache/premix sizing, invalid bus channel limits, heap layout, graph initialization, and sequential processing-cache consumption.
- The regression attaches a synthetic 64-frame data source to a 2-channel graph. With processing size 64, the first read requests 3 frames and leaves 61 in cache; a following 5-frame read consumes cached frames and leaves 56.
- A maximum-size 254-input/254-output bus layout at a 65535-frame cache cap exercises cumulative heap-size calculation. The current CI host is 64-bit; the 32-bit overflow outcome is encoded in the test but was not executed on a 32-bit runner.
- Both variants use ASan, UBSan and float-cast-overflow. LeakSanitizer is disabled in line with the existing suite convention.
- The regression defines `MA_NO_DEVICE_IO`: it exercises the software Node Graph path, not physical audio hardware or a native audio backend.

Acceptance — GitHub Actions run #52305231393:
- Run URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52305231393
- Job: `161761811182`; tested head: `84ceba262a2dc4284af56a6d1df92680c10eb1ef`. The run and job concluded `success` on 2026-12-28.
- Immutable upstream snapshot verification passed.
- Ordered patch stack 0001–0024 applied. All nine Patch 0024 hunks succeeded without fuzz at generated-header lines 75816, 75849, 75876, 75902, 75927, 76058, 76156, 76873 and 76946.
- The workflow's `find build -maxdepth 1 -type f -name '*.rej' -print` returned no reject paths. `build/miniaudio.h.orig` was the ordinary patch backup, not a reject.
- A fuzz-1 notice exists for an earlier hunk in patch 0010 in the ordered stack; no Patch 0024 hunk used fuzz.
- Results: `NODE_GRAPH_CACHE_GUARDS_RESULT=PASS checks=37` in default and `MA_NO_STDINT`.
- Related regression results in this same run: Resource Manager streaming page test 24 checks in both variants; decoder full-decode growth 26 checks in both; Resource Manager decoded-buffer guards 26 checks in both.
- Full smoke/header regression: `ALL PASSED`. C89, C11 and C++17 compile checks passed. MinGW cross-compilation of the library and extension passed (compile-only).
- The pre-existing non-fatal C89 `-Wlong-long` warning at `0x7FFFFFFFULL` in `ma_pcm_rb_pointer_distance()` remains separately tracked; it is unrelated to Patch 0024.
- Generated full-stack header SHA-256: `fefa5d6b0835b86f038a0707ea8cfb2661f0fe477da530ca82c2575e2d99b1f1`.
- Patch 0024 is ACCEPTED for Ubuntu 24.04 x86_64/GCC full-header and focused software-Node-Graph validation only. The 32-bit runtime branch, physical audio devices, native Windows/macOS/Android/BSD/ARM runtime, and multithreaded device callback interaction are not covered.
- Patches 0021, 0022 and 0023 remain ACCEPTED within their documented boundaries. REPAIR-004 remains OPEN for native-platform and broader end-to-end validation; REPAIR-005 remains DEFERRED.



## Patch 0025 — Engine and Sound time conversion overflow guards

Files:
- Patch: `patches/0025-engine-time-conversion-overflow-guards.patch`.
- Regression: `tests/engine_time_conversion_guards.c`.
- Make target: `make engine-time-conversion-guards`; included in `make check` and full-header CI.
- Patch blob SHA: `4a8f9bb51c9181859be767630131809fb6eb3331`.
- Regression blob SHA: `5dbae0f542d5f8b46ac86d7da42a99b671d95713`.
- Immutable upstream snapshot: `b8f61372d97c88b54b97227a5d1d60902726b8e4`; unchanged. Patches 0001–0024 are unchanged.

Implementation:
- Added quotient/remainder conversion from milliseconds to PCM frames; checks whole-second multiplication and final addition without evaluating the overflowing `milliseconds * sampleRate` expression.
- Added quotient/remainder conversion from PCM frames to milliseconds; checks the whole-second × 1000 portion and final addition without evaluating the overflowing `frameCount * 1000` expression.
- Added checked float-seconds-to-PCM-frames conversion: rejects negative/NaN values, rejects values outside the `ma_uint64` range before casting, and rejects zero sample rate.
- Added checked gain-smoothing conversion. Explicit frame values retain priority; the 8 ms default remains unchanged. Millisecond-derived values that do not fit the engine's `ma_uint32` field now fail initialization with `MA_TOO_BIG` and follow the existing listener/Node Graph cleanup path.
- Updated Engine time getters/setters. Getters return 0 for null/zero-rate engine and saturate to `MA_UINT64_MAX` if the mathematically converted result cannot fit the return type; setters return `MA_INVALID_ARGS` or `MA_TOO_BIG` before changing graph time.
- Updated Sound millisecond fade/start/stop APIs to convert before writing state; void setters leave prior state untouched if conversion fails. Error-returning stop-with-fade reports conversion errors.
- Checked `currentTime + fadeLength` in stop-with-fade-in-frames and return `MA_TOO_BIG` instead of wrapping.
- Updated Sound time getters to use the checked reverse conversion and saturate on unrepresentable results.
- Updated `ma_sound_seek_to_second()` to validate and convert seconds before casting to frame count.
- No public structure layout or API signature changes.

Focused regression:
- 39 sequential checks passed in both default and `MA_NO_STDINT`.
- Coverage includes milliseconds↔frames conversion/rounding, `UINT64_MAX) boundaries, zero sample rate, seconds NaN/infinity/negative/range validation, gain-smoothing default/override/narrowing, Engine initialization/time APIs, rejected Sound time changes leaving state unchanged, stop-time addition overflow, and Sound time getter saturation.
- Both variants use ASan, UBSan and float-cast-overflow. LeakSanitizer is disabled in line with the existing suite convention.
- The test defines `MA_NO_DEVICE_IO` and `MA_NO_RESOURCE_MANAGER`: it exercises Engine/graph time state and Sound time-control functions without a physical audio device or native backend.

Acceptance — GitHub Actions run #52315807364:
- Run URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52315807364
- Job: `161797647510`; tested head: `429b2cd3eaff92e3678ba430375ae8e14c530002`. Run and job concluded `success` on 2026-12-28.
- Immutable upstream snapshot verification passed.
- Ordered patch stack 0001–0025 applied. All 15 Patch 0025 hunks succeeded without fuzz at generated-header lines 79983, 80315, 80570, 80579, 80594, 80603, 81437, 81455, 81901, 81933, 81970, 81994, 82026, 82063 and 82144.
- The pre-build `find build -maxdepth 1 -type f -name '*.rej' -print` emitted no reject path. The uploaded diagnostic ZIP contains `miniaudio.h`, `miniaudio.h.orig) and `patch.log`; no `.rej) file was present. The `.orig) file is the normal patch backup, not a reject.
- A fuzz-1 notice exists for an earlier hunk in patch 0010 in the ordered stack; no Patch 0025 hunk used fuzz.
- Results: `ENGINE_TIME_CONVERSION_GUARDS_RESULT=PASS checks=39` in default and `MA_NO_STDINT).
- Related results in this same run: Node Graph cache guards 37 checks in both variants; Resource Manager streaming page 24 checks in both; decoder full-decode growth 26 checks in both; Resource Manager decoded-buffer guards 26 checks in both.
- Full smoke/header regression: `ALL PASSED). C89, C11 and C++17 compile checks passed. MinGW cross-compilation of the library and extension passed (compile-only).
- The pre-existing non-fatal C89 `-Wlong-long` warning at `0x7FFFFFFFULL` in `ma_pcm_rb_pointer_distance()` remains unrelated to Patch 0025.
- Generated full-stack header SHA-256: `dab59b365ee30fcd6a714fec2b574befd82c4658e06319b981607272977990fd`.
- Patch 0025 is ACCEPTED for Ubuntu 24.04 x86_64/GCC full-header and focused software Engine/Sound time-conversion validation only. Physical audio devices, native Windows/macOS/Android/BSD/ARM runtime, and device callback concurrency are not covered.
- Patches 0021–0024 remain ACCEPTED within their documented boundaries. REPAIR-004 remains OPEN for native-platform and broader end-to-end validation; REPAIR-005 remains DEFERRED.



## Patch 0026 — Node Graph global/local clock overflow guards

Files:
- Patch: `patches/0026-node-graph-global-and-local-time-overflow-guards.patch`.
- Regression: `tests/node_graph_time_overflow.c`.
- Make target: `make node-graph-time-overflow`; included in `make check` and full-header CI.
- Patch blob SHA: `e896d51b348a401fd55ff0f2d01145f26870b8d4`.
- Regression blob SHA: `0eb17aa8edbfdf54220e5d5a8a6140e735e439c0`.
- Immutable upstream snapshot: `b8f61372d97c88b54b97227a5d1d60902726b8e4`; unchanged. Patches 0001–0025 are unchanged.

Implementation:
- Added `ma_node_advance_local_time_saturating()`: advances `localTime` with an atomic compare-exchange retry loop; it saturates at `UINT64_MAX` rather than wrapping. Re-reading the current value after a failed CAS supports concurrent `ma_node_set_time()` updates.
- In `ma_node_read_pcm_frames()`, clamps the requested frame count to both `UINT64_MAX - globalTime` and `UINT64_MAX - localTime` before forming `globalTimeEnd`.
- The narrowing to `ma_uint32` occurs only when the available u64 time range is smaller than the original u32 frame request, so the conversion is representable.
- When no time range remains, the function returns `MA_SUCCESS` with `pFramesRead=0` and does not read attachments or invoke processing callbacks.
- Replaced the unchecked atomic local-time fetch-add with the saturating CAS helper. Nested input-bus reads use frame offsets within the already clipped interval.
- No public structure layout or API signature changes.

Focused regression:
- 24 unique sequential checks passed in both default and `MA_NO_STDINT`.
- Global-time boundary case: set graph time to `UINT64_MAX-4`, request 8 frames, expect exactly 4 graph frames, consume only 4 source frames, graph time reaches `UINT64_MAX`, and the next graph read returns zero.
- Local-time boundary case: keep graph time ordinary but set the source node's local clock to `UINT64_MAX-4`. The source consumes only 4 frames and saturates its local clock. The parent graph returns the requested 8 frames because the input-bus contract pads the unavailable source tail with silence. A direct subsequent read of the source node returns zero frames.
- Direct helper checks confirm an increment which crosses the maximum saturates and a further increment leaves the clock at the maximum.
- Diagnostic output in the local-time case recorded: `result=MA_SUCCESS`, graph `framesRead=8`, source remainder 60 (4 frames consumed), source local time `UINT64_MAX`, graph time 108.
- Both variants use ASan, UBSan and float-cast-overflow. LeakSanitizer remains disabled in line with the existing suite convention.
- The test defines `MA_NO_DEVICE_IO` and `MA_NO_RESOURCE_MANAGER`; it validates the software Node Graph clock path, not a physical audio device or native backend.

Acceptance — GitHub Actions run #52321373464:
- Run URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52321373464
- Job: `161816718579`; tested head: `3d3e968c699d60c9505b20c0275b904d83be6e1a`. Run and job concluded `success` on 2026-12-28.
- Immutable upstream snapshot verification passed.
- Ordered patch stack 0001–0026 applied. All three Patch 0026 hunks succeeded without fuzz:
  - Hunk #1 at generated-header line 75929 (offset +2167).
  - Hunk #2 at generated-header line 77619 (offset +2238).
  - Hunk #3 at generated-header line 77966 (offset +2238).
- The explicit `find build -maxdepth 1 -type f -name '*.rej' -print` command emitted no reject path. The downloaded diagnostics ZIP contains exactly `miniaudio.h`, `miniaudio.h.orig` and `patch.log`; no `.rej` file. `.orig` is the normal patch backup, not a reject.
- There are fuzz-1 notices on earlier hunks in the ordered stack (patches preceding 0026); none of Patch 0026's three hunks used fuzz.
- Results: `NODE_GRAPH_TIME_OVERFLOW_RESULT=PASS checks=24` in default and `MA_NO_STDINT`.
- Related regressions in the same run: Node Graph cache guards 37 checks in both variants; Engine time conversion guards 39 in both; Resource Manager decoded-buffer guards 26 in both; decoder full-decode growth 26 in both; Resource Manager stream page tests 24 in both.
- Full smoke/header marker: `ALL PASSED`. C89, C11 and C++17 compile checks passed. MinGW cross-compilation of the library and extension passed (compile-only).
- The existing non-fatal C89 `-Wlong-long` warning at `0x7FFFFFFFULL` in `ma_pcm_rb_pointer_distance()` remains unrelated and separately tracked.
- Generated full-stack header SHA-256: `d63c56537f8854f225d1e9724734f8eedb5753b57e06786965fc68679757b737`.
- Patch 0026 is ACCEPTED for Ubuntu 24.04 x86_64/GCC full-header and focused software Node Graph time validation only. No 32-bit execution, physical device, native Windows/macOS/Android/BSD/ARM runtime, or live audio callback stress test is claimed.
- Patches 0021–0025 remain ACCEPTED within their documented boundaries. REPAIR-004 remains OPEN for native-platform and broader end-to-end validation; REPAIR-005 remains DEFERRED.



## Patch 0027 — Fader signed cursor and offset overflow guards

Files:
- Patch: `patches/0027-fader-signed-cursor-and-offset-overflow-guards.patch`.
- Regression: `tests/fader_cursor_overflow.c`.
- Make target: `make fader-cursor-overflow`; included in `make check` and full-header CI.
- Patch blob SHA: `7dc284a018151120f3d60e04b6b1c095a0c8f516`.
- Regression blob SHA: `2127b4bbe29b789b8f93fd378431578d4bca4f4b`.
- Immutable upstream snapshot: `b8f61372d97c88b54b97227a5d1d60902726b8e4`; unchanged. Patches 0001–0026 remain unchanged.

Implementation:
- Preserved the existing Patch 0011 call to `ma_get_pcm_frame_range_size()` at the start of `ma_fader_process_pcm_frames()`, so the requested frame byte span is validated before processing or pointer movement.
- Fixed signed negative-preroll advancement. When the processed preroll consumes the entire negative cursor magnitude, the cursor is set directly to zero. Otherwise only a strictly smaller magnitude is converted to `ma_int64` and added, making `INT64_MIN` safe.
- Replaced the unsafe `frameCount + cursorInFrames` upper-bound expression with a checked remaining-capacity calculation. If cursor is at or beyond `UINT_MAX`, no further frames are processed; otherwise `UINT_MAX - cursor` is evaluated only after proving the cursor is smaller.
- Clamped `startOffsetInFrames` symmetrically to `[-INT_MAX, +INT_MAX]` before negation into `cursorInFrames`.
- Added `ma_engine_node_get_fade_start_offset_in_frames()` to derive past/future fade offsets using unsigned timestamp comparisons and subtraction, preserve `UINT64_MAX` as the immediate-start sentinel, and clamp to the signed range before conversion.
- No public structure layout, API signature or ABI changes.

Focused regression:
- 27 unique sequential checks passed in both default and `MA_NO_STDINT`.
- Coverage includes future/past fade-start offsets, the `UINT64_MAX) immediate sentinel, signed offset extremes, `INT64_MIN) preroll, exact negative-preroll completion to zero, cursor clamping at `UINT_MAX), cursor already beyond `UINT_MAX), and rejection of a PCM frame range larger than `MA_SIZE_MAX) while proving the cursor and output sentinels remain unchanged.
- The test defines `MA_NO_DEVICE_IO` and `MA_NO_RESOURCE_MANAGER`; it validates the software Fader and Engine-node fade-time logic without physical audio devices or native backends.
- Both variants use ASan, UBSan and float-cast-overflow. LeakSanitizer is disabled in line with the existing suite convention.

Acceptance — GitHub Actions run #52520659850:
- Run URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52520659850
- Job: `162488989843`; tested head: `5d366db1af69b448d6abc47784286037aad2f26d`. Run and job concluded `success` on 2026-12-29.
- Immutable upstream snapshot verification passed.
- Ordered patch stack 0001–0027 applied. All four Patch 0027 hunks succeeded without fuzz:
  - Hunk #1 at generated-header line 52994 (offset +1473).
  - Hunk #2 at generated-header line 53116 (offset +1473).
  - Hunk #3 at generated-header line 79219 (offset +2281).
  - Hunk #4 at generated-header line 79274 (offset +2281).
- The workflow's `find build -maxdepth 1 -type f -name '*.rej' -print` emitted no reject path. `build/miniaudio.h.orig` was the ordinary patch backup, not a reject. Fuzz-1 notices in the ordered stack belong to earlier patch 0010 hunks; none of Patch 0027's four hunks used fuzz.
- Results: `FADER_CURSOR_OVERFLOW_RESULT=PASS checks=27` in default and `MA_NO_STDINT`.
- Related regression results in this same run: Resource Manager stream-page 24 checks in both variants; decoder full-decode growth 26; Resource Manager decoded-buffer 26; Node Graph cache guards 37; Engine time conversion 39; Node Graph time overflow 24 (all in both variants).
- Full smoke/header marker: `ALL PASSED`. C89, C11 and C++17 compile checks passed. MinGW cross-compilation of the library and extension passed (compile-only).
- The existing non-fatal C89 `-Wlong-long` warning at `0x7FFFFFFFULL` in `ma_pcm_rb_pointer_distance()` remains separately tracked and is unrelated to Patch 0027.
- Generated full-stack header SHA-256: `5ee34a1e58604cda27466cc3df802505b737978d59908c6aa50afb9eb0e83d7f`.
- Patch 0027 is ACCEPTED for Ubuntu 24.04 x86_64/GCC full-header and focused software Fader/Engine-node validation only. No physical audio-device runtime, native Windows/macOS/Android/BSD/ARM runtime, or 32-bit runtime is claimed.
- Patches 0021–0026 remain ACCEPTED within their documented boundaries. REPAIR-004 remains OPEN for native-platform and broader end-to-end validation; REPAIR-005 remains DEFERRED.
