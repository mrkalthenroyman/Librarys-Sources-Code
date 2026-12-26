# Reconciliation: fixed_v17 (S1-S45) vs ma-fork

Status: reconciliation in progress. REPAIR-001 has been imported as patch 0008 and full generated-header validation passed on 64-bit Ubuntu 24.04/GCC; remaining repairs and platform/test matrices are still pending.

## Immutable references

- Repository: mrkalthenroyman/Librarys-Sources-Code
- Base branch HEAD: edd533c86660621c68a84304e83dcc5e7abaa950
- Reconciliation branch: reconcile/fixed-v17-s1-s45
- fixed_v17 source: miniaudio_batch_s1_to_s45_fixed_v17.c
- fixed_v17 SHA-256: f3608c4702817cd818a2e24757fbf287c9b6f6b9224fef0093b99ec3bed2cd5a
- Original S1-S45 SHA-256: 64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- ma-fork upstream Git blob: b8f61372d97c88b54b97227a5d1d60902726b8e4
- ma-fork upstream SHA-256 in upstream/SHA256SUMS: 6b376c7fbb1352ba1e0e432ab66069b335ea9405e45cb6c30b97ef0f3c9c3e0e

The correct comparison target is the generated ma-fork header (upstream + patches in order), not the separate top-level miniaudio.h file. The ma-fork build output is generated and is not committed in the repository. The full ordered patch stack (0001-0008) has now been applied in GitHub Actions against the exact immutable upstream SHA, and `make size-max` passed on 64-bit Ubuntu 24.04/GCC in both normal and `MA_NO_STDINT` configurations. This validates REPAIR-001 on that target only; it does not constitute the full `make check` matrix, a 32-bit build, native Windows/macOS/Android backend tests, hardware testing, or Engine integration.

## Existing ma-fork patch stack

| Patch | Blob SHA | Relevance to fixed_v17 |
|---|---|---|
| 0001 upstream dev fixes | 88c5b46f04ee6028b2c271e22a46beb02f9111cb | WASAPI, AAudio, Resource Manager, Decoder VFS, Engine init, seek/resampler and embedded codec changes. Several function areas need overlap review. |
| 0002 dr_flac unsigned prediction | ef0043c87d8c9084be2bb65c40221e882e9268df | Separate embedded FLAC predictor hardening; predictor implementation is not present in S1-S45 fixed_v17. Keep. |
| 0003 Linux native semaphore | 884b16abd2830123338a9e8b52dd479f3ad68950 | Additive Linux real-time optimization. Not part of fixed_v17 repairs; keep separate pending strict storage/ABI/alignment review. |
| 0004 Resampler ratio precision | 69d94c96068cd5e8617ad5881ee8cb057278e7a8 | Directly overlaps REPAIR-018. Both raise ma_resampler ratio precision to 1e-6; fixed_v17 uses the shared checked conversion helper from its earlier DSP repair. |
| 0005 public device notifications | 516732264e1fde11f52b11f53e5fa94e50d74815 | Additive API needed by the Soft Driver/custom callback backend. Not a duplicate repair; preserve as an opt-in extension dependency. |
| 0006 duplex unproduced-output silence | 6a18b9685fc865bcf7eb07dfdacdf81a2ec14689 | Behavior is already present in fixed_v17's duplex playback helper; verify exact semantics during generated-header comparison before considering replacement/removal. |
| 0007 f32-to-integer NaN/large-value handling | a3b24c2aa5863df7f6182e3a32f30e0c22d311e3 | Directly overlaps REPAIR-008. fixed_v17 uses a shared scalar sanitizer and clips SIMD lanes before scaling; compare every conversion path and architecture before choosing a canonical implementation. |

## Preliminary REPAIR mapping

| fixed_v17 repair | ma-fork status | Next action |
|---|---|---|
| REPAIR-001 MA_SIZE_MAX portability | Not present in patches 0001-0007; upstream fallback remains 32-bit if SIZE_MAX is unavailable | Ported as patch 0008 on this reconciliation branch. It preserves the 64-bit `size_t` fallback and makes both preprocessor width tests cast-free. Full generated-header `make size-max` passed on 64-bit Ubuntu 24.04/GCC in normal and `MA_NO_STDINT` configurations. |
| REPAIR-002 PCM ring-buffer frame/byte arithmetic | No equivalent identified | Port candidate; check helper dependencies. |
| REPAIR-003 BPF width and dynamic channel counts | No equivalent identified | Port candidate; preserve the dynamic-channel contract. |
| REPAIR-004 widened frame size and PCM range guards | No equivalent identified | Port candidate; inspect backend-specific overlap with 0001/0006. |
| REPAIR-005 checked heap layouts and Pink Noise alignment | No equivalent identified | Port candidate; retain checked-layout helpers and their dependent changes together. |
| REPAIR-006 heap-backed lifecycle safety | Partial topical overlap with 0001 Resource Manager/Engine changes, but not yet shown to be the same functions | Compare per function; port only non-overlapping fixes. |
| REPAIR-007 DSP numerical parameter validation | No equivalent identified | Port candidate; includes shared finite/range helpers used by REPAIR-018. |
| REPAIR-008 defined PCM arithmetic and conversion safety | Overlaps 0007 | Compare scalar, SSE2, NEON and reference paths; retain one canonical implementation, not both. |
| REPAIR-009 typed PCM conversion/interleave APIs | No equivalent identified | Port candidate. |
| REPAIR-010 pointer offsets, generic buffers and PCM ring buffer | No equivalent identified | Port candidate; cross-check REPAIR-002/004 helper dependencies. |
| REPAIR-011 data source/decoder/resampler counts and ranges | Potential topical overlap with 0001 decoder/resampler changes | Compare callbacks, seek paths and actual modified functions; do not assume same fix. |
| REPAIR-012 custom resampler counts and stale cache invalidation | Potential topical overlap with 0001 seek/resampler reset, likely different call sites | Inspect exact state transitions and merge compatible logic. |
| REPAIR-013 partial converter progress/error propagation | No equivalent identified | Port candidate. |
| REPAIR-014 device fixed-size buffers/backend error handling | Potential topical overlap with 0001 WASAPI and 0006 duplex silence | Compare by backend function and preserve the stronger validated guard. |
| REPAIR-015 decoder intermediary/cache safety | Potential topical overlap with 0001 Decoder VFS cleanup | Compare heap-cache and stack-intermediary paths separately from VFS handle ownership. |
| REPAIR-016 DSP filter ranges and WAV Encoder callback errors | 0001 contains dr_wav parser updates, not necessarily the public WAV Encoder adapter | Keep the encoder callback repair unless exact same writer/adapter logic is found. |
| REPAIR-017 waveform and FLAC/MP3/Vorbis wrapper budgets | 0001/0002 touch embedded codec internals; wrapper guards are a separate layer | Preserve wrapper protections; compare codec-internal hunks when the complete matching source is present. |
| REPAIR-018 Resampler ratio precision | Already represented by 0004 | Reconcile implementation quality; no duplicate patch. |
| REPAIR-019 custom Decoder success status | Already represented by 0001 in the three relevant paths | No duplicate patch; keep the existing ma-fork fix and regression test. |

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

- Finish exact overlap review for REPAIR-006, 008, 011, 012, 014, 015 and 017.
- Patch 0008 (REPAIR-001) is present and its full generated-header `make size-max` validation has passed. Continue with exact overlap review for REPAIR-006, 008, 011, 012, 014, 015 and 017 before choosing the next import.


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
