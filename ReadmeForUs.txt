READ ME FOR US
Engineering Review Notes — miniaudio and supporting audio libraries
Repository: mrkalthenroyman/Librarys-Sources-Code
Created: 2026-12-23
Language: Arabic
Status: WORK IN PROGRESS

======================================================================
0. PURPOSE AND REVIEW RULES
======================================================================

هذا الملف هو سجل هندسي داخلي لمراجعة المكتبات التي ندرسها لاستخدامها المحتمل
في مشروع Carnivores Remastered / Audio Engine.

الهدف ليس دمج المكتبة كما هي، ولا افتراض أنها ستصبح محرك الصوت الأساسي.
الهدف هو فهم المصدر والواجهات والبناء والاعتماديات والقيود والمخاطر، ثم اتخاذ
قرار مدعوم بالأدلة حول الجزء الذي يمكن الاستفادة منه.

قواعد المراجعة:
- نراجع الملفات واحداً تلو الآخر، ولا نعتبر الملف مقروءاً لمجرد معرفة اسمه.
- نميز بين: حقيقة موثقة، ملاحظة من الكود، احتمال يحتاج إلى تحقق، وقرار هندسي.
- لا نسجل الاحتمال بوصفه خطأ مثبتاً.
- لا نعدل نسخة upstream أثناء المراجعة.
- أي تعديل مستقبلي على مكتبة خارجية يحتاج سبباً مثبتاً، وتوثيقاً، واختبارات،
  مع الاحتفاظ بمرجع upstream وتسجيل الفرق.
- لا ندعي أن اختباراً تم تشغيله إلا إذا نُفذ فعلياً وسجلت نتيجته.
- حالات الملفات: NOT STARTED / IN PROGRESS / REVIEWED / NEEDS VERIFICATION.

تصنيف المكونات:
1. Production Component: مرشح للاستخدام في بناء الإصدار النهائي.
2. Optional Backend: دعم اختياري لمنصة أو واجهة محددة.
3. Development & Research: للتطوير والتجارب والاختبارات والتحقق.
4. Needs Investigation: لا قرار قبل استكمال التحقيق.
5. Not Required: لا حاجة له في التصميم الحالي.

قاعدة التكامل الأساسية للمشروع:
يجب أن يمتلك Audio Engine طبقة تكامل موحدة تتحكم في دورة الحياة والتوقيت
والذاكرة والأخطاء وتدفق الصوت. لا يجوز أن تتنافس مكتبتان على امتلاك جهاز
الإخراج أو التدفق الفعلي نفسه، ولا نكرر التحويل أو إعادة أخذ العينات دون حاجة.
وجود عدة مكتبات في المشروع لا يعني أن جميعها تعمل كـ Device I/O backend
للتدفق نفسه.

======================================================================
1. MINIAUDIO — SOURCE IDENTITY
======================================================================

Upstream repository:
https://github.com/mackron/miniaudio

Reviewed tag: 0.11.26
Release date stated by source: 2026-10-31
Upstream tag commit:
877ea4a7c2601c7b0f2a44e83dfac42e6470fea6

Tag reference verified through GitHub:
https://api.github.com/repos/mackron/miniaudio/git/ref/tags/0.11.26

User's source snapshot:
https://github.com/mrkalthenroyman/Librarys-Sources-Code/tree/main/Miniaudio%20Library-%20Source%20Code

Branch inspected: main
Directory currently contains 8 files.
The following Git blob SHAs and byte sizes were returned by GitHub for that
directory. These are the identities of the files reviewed in this snapshot.

File                         Size (bytes)   Git blob SHA
CHANGES.md                   77662          74f58ab54912935334a4413f7afdc8b07d8c333b
CMakeLists.txt               36812          e4f150b7ba7ec256027b65de760255ef33135e4d
CONTRIBUTING.md              5309           f899a1288d771a5408f3eb27a2870d8c2b779419
LICENSE                      2597           2f9423addfe68aa01449ba885d56d832f04b5e8e
README.md                    6253           7d885375388c6d27507962d828f6dacd727dab70
miniaudio.c                  56             afcddad04c8d20a79cecdd130264dc4934596c2f
miniaudio.h                  4161918        b8f61372d97c88b54b97227a5d1d60902726b8e4
miniaudio.pc.in              436            cae173bdb521c8a11000a594d566d17cf0753e0

The eight SHAs matched the upstream v0.11.26 files in the earlier comparison.
The current directory listing confirms that the same eight files are still present.
This identity check does not by itself prove runtime correctness or build success.

======================================================================
2. FILE-BY-FILE REVIEW
======================================================================

----------------------------------------------------------------------
2.1 CHANGES.md
Status: REVIEWED
----------------------------------------------------------------------
Purpose:
Chronological release history: fixes, additions, API changes and backend-specific
changes.

Important findings:
- miniaudio evolved from a relatively small audio device I/O library into a
  broader audio toolkit with conversion, resampling, decoding, encoding,
  resource management, a node graph and a high-level engine API.
- The history repeatedly records fixes involving data races, threading,
  deadlocks, buffer handling, device start/stop, device rerouting, resource
  lifetime, asynchronous loading and memory leaks.
- v0.11.26 (2026-10-31) records fixes involving sound cutoffs, node initialization,
  volume smoothing, races while changing volume during playback, scheduled node
  start times, duplex/resampling ring-buffer behavior, resource-manager loading
  and teardown, PulseAudio, AAudio, OpenSL, Web Audio and Emscripten.
- v0.11.24 records static-analysis fixes, possible null pointer dereferences,
  a PulseAudio context leak and Android pthread compatibility work.
- v0.11.23 records undefined-behavior fixes, including integer/sample conversion,
  random-number generation and a possible division-by-zero case.
- v0.11.22 introduced miniaudio.c as a transition toward a separate .c/.h pair.
  It also documents API deprecations and changes to ring-buffer behavior.
- v0.11.0 introduced the node graph, resource manager and high-level engine.
  It also made numerous breaking API changes.
- Historically, OpenAL and SDL backends were removed from miniaudio. The current
  README backend list does not present SDL or OpenAL as built-in miniaudio
  backends. They must be evaluated as separate libraries/integrations.
- The changelog documents the reason for fixing or changing behavior, but a
  historical bug report is not proof that the same bug remains in v0.11.26.

Project relevance:
- Use the changelog to identify high-risk subsystems for deeper code review:
  concurrency, device lifecycle, callback timing, routing, resampling, ring
  buffers and resource-manager teardown.
- Pin the exact upstream version and review API changes before upgrading.
- Do not infer a bug in the current source merely because an older release fixed
  a similar bug.

Preliminary decision:
Keep CHANGES.md as a permanent review reference.
Classification: Development & Research reference.
No defect in the current release was established from this file alone.

----------------------------------------------------------------------
2.2 CMakeLists.txt
Status: REVIEWED
----------------------------------------------------------------------
Purpose:
Official CMake build configuration for the library, its optional integrations,
examples, tests, tools, package metadata and install targets.

Build configuration:
- Minimum CMake version declared: 3.13.
- Project version is extracted from MA_VERSION_MAJOR, MA_VERSION_MINOR and
  MA_VERSION_REVISION in miniaudio.h.
- Default options disable examples, tests and tools; installation is enabled.
- Provides options to compile as C++, force C89, treat warnings as errors,
  include/exclude backends, remove APIs, disable SIMD paths and disable runtime
  linking.
- MINIAUDIO_BUILD_TESTS, MINIAUDIO_BUILD_EXAMPLES and MINIAUDIO_BUILD_TOOLS
  are separate opt-in build options.
- The core target is named miniaudio and is built from miniaudio.c and
  miniaudio.h.

Backend selection:
- CMake options use names such as MINIAUDIO_NO_WASAPI and
  MINIAUDIO_ENABLE_ONLY_SPECIFIC_BACKENDS.
- These options are translated into preprocessor definitions such as
  MA_NO_WASAPI, MA_ENABLE_ONLY_SPECIFIC_BACKENDS and MA_ENABLE_WASAPI.
- When MINIAUDIO_ENABLE_ONLY_SPECIFIC_BACKENDS is enabled, individual
  MINIAUDIO_ENABLE_* options select the permitted backends.
- Do not confuse CMake option names (MINIAUDIO_*) with C preprocessor
  definitions (MA_*).
- Emscripten configuration forces Web Audio, disables runtime linking and
  disables the C89 option.

Platform and linking behavior:
- On Apple platforms other than macOS/Darwin, miniaudio.c is compiled as
  Objective-C or Objective-C++ because the mobile Apple implementation uses
  Objective-C facilities.
- macOS/Darwin follows the C path described in the build comments.
- On Unix, the build searches for dl, pthread and m libraries.
- 32-bit ARM may additionally need libatomic.
- With runtime linking disabled, CMake searches for certain backend development
  libraries, including PulseAudio, ALSA, sndio and JACK.
- These are build/link configuration decisions; actual platform support must
  still be verified in the header and backend source.

Optional integrations:
- Optional Vorbis and Opus decoder libraries can be found through pkg-config or
  built from external source directories when those directories are present.
- Extra node targets include channel_combiner, channel_separator, ltrim, reverb
  and vocoder.
- SDL2 is detected for an optional SDL example; this does not make SDL2 a
  built-in miniaudio device backend.
- Steam Audio is detected for an optional example/integration. The shown
  architecture selection covers x86/x86_64 Windows and Linux paths.
- Absence of these optional dependencies excludes the relevant optional target;
  it does not mean the core miniaudio target requires them.

Tests and examples:
- CMake registers device I/O, conversion, filtering and generation tests, plus a
  C++ device I/O test when C++ is enabled.
- The build comments state that tests and examples compile as single translation
  units, with no need to link the miniaudio target into each one.
- Examples cover custom backends/decoders, duplex, node graph, resource manager,
  playback/capture, loopback and spatialization.
- CTest registration is not evidence that tests were executed in our environment.

Items requiring further verification:
- Several compiler-flag decisions use CMAKE_CXX_COMPILER_ID even though the
  normal miniaudio source is C. Check whether this matters in toolchains where
  C and C++ compiler IDs differ. This is a review question, not a confirmed bug.
- Verify the exact platform generator/toolchain behavior for every target we
  intend to support, especially iOS/iPadOS and Android.
- Verify which optional directories/dependencies actually exist in the uploaded
  snapshot before enabling related CMake targets.

Project relevance:
- The backend selection model is useful for building only the target platform's
  backend(s), rather than compiling every backend into every target.
- We should control miniaudio options centrally in our own build layer and avoid
  uncontrolled defaults.
- We should not adopt the high-level miniaudio engine or optional nodes just
  because CMake can build them. Each component needs a separate design review.

Preliminary decision:
Keep CMakeLists.txt as the upstream build reference. Treat its backend-selection
and platform logic as useful material for our own build design, not as a
replacement for our project-level build system.
Classification: Development & Research reference; optional backend support is
subject to further review.

----------------------------------------------------------------------
2.3 CONTRIBUTING.md
Status: REVIEWED
----------------------------------------------------------------------
Purpose:
Defines the maintainer's contribution process and design philosophy.

Important findings:
- Bug reports should include reproducible steps, sample programs and files.
- Contributors are asked to discuss significant work before doing it.
- Pull requests should be based on the dev branch, split into logical commits,
  and every commit should compile.
- The stated coding style emphasizes C89, /* ... */ comments, declarations at
  the start of code blocks and four-space indentation.
- The stated core goals are a single-file library, no external dependencies and
  public-domain availability.
- Contributions must be released under the same licensing choice as the
  project: public domain or MIT-0.
- The document discourages adding third-party dependencies and splitting the
  core library into multiple files.

Project relevance:
- If we patch or fork miniaudio, we are taking on responsibility for maintaining
  a divergence from upstream.
- Prefer a wrapper/adapter in our own code over invasive modifications to the
  miniaudio core unless a specific source-level reason justifies a patch.
- Preserve upstream source and document every patch separately.
- C89 style is the upstream contribution convention; it does not force our own
  engine code to use C89.

Preliminary decision:
Keep this file as the upstream contribution policy reference.
Classification: Development & Research reference.

----------------------------------------------------------------------
2.4 LICENSE
Status: REVIEWED
----------------------------------------------------------------------
The file offers a choice between:
1. Public Domain dedication (Unlicense).
2. MIT No Attribution (MIT-0).

Both alternatives include an "AS IS" warranty disclaimer and limitation of
liability. The license text identifies David Reid and includes a 2025 copyright
line in the MIT-0 alternative.

Project relevance:
- Record which alternative is selected when using or redistributing the library.
- Do not treat the two alternatives as cumulative licenses; the source presents
  them as a choice.
- Keep the license file with the source snapshot and preserve notices as
  appropriate to the selected option.
- A final distribution/legal review is separate from this engineering review.

Preliminary decision:
License file is essential and must be retained.
Classification: Production requirement / legal reference if miniaudio is used.
No final legal determination is made here.

----------------------------------------------------------------------
2.5 README.md
Status: REVIEWED
----------------------------------------------------------------------
Purpose:
Project overview, feature summary, usage examples, build instructions, supported
platforms, backend list, security policy link and license summary.

Documented feature groups:
- Low-level audio device I/O.
- High-level sound management, mixing, effects and basic optional 3D
  spatialization.
- Node graph and resource management.
- Built-in WAV, FLAC and MP3 decoding; custom decoder support.
- WAV encoding, data conversion, resampling, channel mapping, waveform/noise
  generation and filters/effects.

Important limits and build notes:
- The README states that core miniaudio is written in C and has no dependency
  beyond the standard library.
- Preferred integration is adding miniaudio.c and miniaudio.h directly to the
  source tree; ABI compatibility is not guaranteed between releases, including
  bug-fix releases. Static integration is recommended over assuming a stable
  shared-library ABI.
- Linux/BSD may require pthread and math libraries; dl and atomic may be needed.
- iOS must be compiled as Objective-C.
- Supported platforms listed: Windows, macOS/iOS, Linux, FreeBSD/OpenBSD/
  NetBSD, Android, Raspberry Pi and Emscripten/HTML5.
- Other platforms may require a custom backend.
- Backends listed include WASAPI, DirectSound, WinMM, Core Audio, ALSA,
  PulseAudio, JACK, sndio, audio(4), OSS, AAudio, OpenSL ES, Web Audio, Null
  and Custom. SDL and OpenAL are not in this current backend list.
- The README says miniaudio's high-level spatialization is optional/basic. The
  more detailed header documentation reviewed so far says HRTF and environmental
  occlusion are not currently supported in this release.

Project relevance:
- miniaudio may be useful as a cross-platform low-level device/capture/playback
  layer.
- Its built-in high-level engine is not equivalent to the simulation-oriented
  Audio Engine planned for Carnivores Remastered.
- Do not assume its spatialization provides our planned environmental acoustic
  model, terrain occlusion, acoustic regions, creature hearing profiles or
  event history.

Preliminary decision:
Keep README.md as the entry-point and platform/build reference.
Classification: Development & Research reference.

----------------------------------------------------------------------
2.6 miniaudio.c
Status: REVIEWED
----------------------------------------------------------------------
Full content:
    #define MINIAUDIO_IMPLEMENTATION
    #include "miniaudio.h"

Purpose:
Defines the implementation in one translation unit by enabling
MINIAUDIO_IMPLEMENTATION and including miniaudio.h.

Project relevance:
- Compile this source exactly once for the selected miniaudio build.
- Do not also define MINIAUDIO_IMPLEMENTATION in another source file.
- Application files should include miniaudio.h as a declaration/interface header.

Preliminary decision:
Required when using the documented .c/.h integration model.
Classification: Production Component (implementation translation unit).

----------------------------------------------------------------------
2.7 miniaudio.pc.in
Status: REVIEWED
----------------------------------------------------------------------
Purpose:
Template used by CMake to generate the pkg-config metadata file.

Fields:
- Installation prefix, include directory and library directory.
- Package name, description, URL and license label.
- Version from the CMake project version.
- Private package requirements and private linker dependencies.
- Compiler include flags and compile-time definitions.
- Library flags for linking miniaudio.

Project relevance:
- Relevant to Linux/BSD packaging and downstream pkg-config consumers.
- It is metadata for build integration, not part of the runtime audio engine.
- CMake derives the dependency and compiler-flag values before configuring it.

Preliminary decision:
Retain for upstream build/packaging parity. It is not a runtime dependency.
Classification: Development & Research / packaging support.

----------------------------------------------------------------------
2.8 miniaudio.h
Status: IN PROGRESS
Reviewed line ranges: 1-4800 only (not the complete 90k-line header).
No complete review or code-level approval has been made.

Header identity:
- File size reported by GitHub: 4,161,918 bytes.
- Git blob SHA:
  b8f61372d97c88b54b97227a5d1d60902726b8e4
- Header version banner: v0.11.26 - 2026-10-31.

Findings from the reviewed documentation portion (lines 1-1200):

A. Object lifetime and API conventions
- miniaudio uses transparent/public structures rather than opaque handles.
- The application allocates object storage.
- The address of each initialized object must remain stable during its lifetime.
- Do not copy initialized miniaudio objects as ordinary value structures.
- The library consistently uses config/init patterns; config objects can be
  temporary after initialization.

B. Low-level device API
- ma_device supports playback, capture, full-duplex and loopback where the
  backend supports it.
- Data is exchanged asynchronously using a caller-supplied callback.
- A PCM frame contains one sample per channel; multi-channel samples are
  interleaved.
- Formats described include f32, s16, packed s24, s32 and u8; formats are
  native-endian.
- Sample rate is expressed in Hz. The documentation recommends a practical
  range of 8000-384000 Hz.
- Playback and capture may use different formats/channel counts in duplex
  configuration, but the sample rate is shared; conversion between differing
  playback/capture formats may be the application's responsibility.
- The documented callback restrictions explicitly prohibit calling
  ma_device_init(), ma_device_init_ex(), ma_device_uninit(),
  ma_device_start() or ma_device_stop() from inside the data callback because
  this can deadlock.
- Lifecycle changes must be requested from callback-safe signaling and handled
  outside the callback.

C. Context and device enumeration
- ma_context sits above devices and manages backend-level operations and
  enumeration.
- A context object must also remain at a stable memory address.
- Device-info arrays returned by ma_context_get_devices() are internally
  managed; the caller must not free them.
- A caller-created context should be passed to device initialization when
  already created; passing NULL may cause miniaudio to create/manage a context.

D. High-level engine
- ma_engine wraps a resource manager and node graph, and normally creates an
  internal playback device.
- It can instead use a caller-provided device, or operate without a device for
  offline processing; in the no-device case the caller provides channel count
  and sample rate and calls ma_engine_read_pcm_frames().
- A custom resource manager can be shared between multiple engine instances.
- Decoding can be requested during loading with MA_SOUND_FLAG_DECODE; the
  documentation warns that decoding at mix time may be too expensive for an
  audio thread.
- Asynchronous loading is available with MA_SOUND_FLAG_ASYNC.
- The built-in engine supports listener positioning/orientation, cones,
  attenuation models and Doppler.
- The documented coordinate convention is +X right, +Y up and -Z forward.
- The reviewed documentation states HRTF and environmental occlusion are not
  currently supported in this release.

E. Data-source abstraction
- ma_data_source is a generic interface used by decoders, waveform/noise
  generators and custom data sources.
- APIs cover PCM-frame reads, seeking, format, cursor, length, ranges, looping
  and chaining.
- Some data sources have unknown or undefined lengths; querying length on a
  stream of unknown length may never return.
- Chaining setup is explicitly documented as not thread safe while the audio
  thread may be reading the chain.
- The documentation advises against seeking/reusing one data source for
  simultaneous instances; separate data-source instances should be initialized.
- A custom data source embeds ma_data_source_base as its first member, provides
  a vtable, and initializes/uninitializes the base through miniaudio functions.

F. Build options documented in the header
- Backend filtering uses MA_NO_* and MA_ENABLE_ONLY_SPECIFIC_BACKENDS /
  MA_ENABLE_* definitions.
- MA_NO_DEVICE_IO removes context/device playback and capture APIs but leaves
  other library areas available.
- MA_NO_NODE_GRAPH also disables the high-level engine because of the dependency.
- MA_NO_RESOURCE_MANAGER removes resource-manager functionality and several
  engine file-loading helpers.
- MA_NO_THREADING must be used with MA_NO_DEVICE_IO according to the docs.
- SIMD feature disabling options include MA_NO_SSE2, MA_NO_AVX2 and MA_NO_NEON.
- MA_USE_STDINT is described as a compiler flag and must not be defined before
  including miniaudio.c.
- MA_NO_RUNTIME_LINKING can be needed on targets that do not permit dlopen-style
  runtime linking and for Apple's notarization-related constraints.
- The Emscripten documentation describes optional AudioWorklets and required
  toolchain flags.

Project relevance:
- Potentially useful low-level device I/O and backend abstraction, pending source
  review and real platform verification.
- The high-level engine/resource-manager/node-graph functionality must be
  evaluated separately from the project's own simulation architecture.
- Callback restrictions, stable object addresses and data-source thread-safety
  are important integration constraints.
- Do not assume miniaudio's spatializer covers advanced environmental acoustics.

Unresolved work for this file:
- Continue reading the rest of miniaudio.h in bounded, thematic ranges.
- Compare documentation statements with actual declarations and implementation.
- Inspect object lifecycle, callback dispatch, backend selection, threading,
  synchronization, allocation, data conversion/resampling and error handling.
- Examine every backend needed by our target platforms.
- Inspect the final license notices and implementation configuration.
- Verify whether any observed concern is a real defect, an upstream limitation,
  or merely a design choice.

======================================================================
3. INITIAL PROJECT-LEVEL CONCLUSIONS (NOT FINAL INTEGRATION DECISIONS)
======================================================================

1. miniaudio's low-level device API is the strongest candidate for investigation
   as a platform-specific audio I/O component.
2. The high-level ma_engine is not automatically our engine. Its resource
   manager, node graph, mixing model and basic spatialization need independent
   review before any selective reuse.
3. The library's backend build-selection approach is relevant to our
   platform-specific build configuration.
4. We must define a single owner for each real audio device stream. Other
   libraries may be considered for separate roles only after their data flow,
   timing, ownership and conversion responsibilities are specified.
5. We should prefer wrapping miniaudio in our own integration layer over
   modifying the upstream core without demonstrated necessity.
6. No tests or builds were run as part of this source-reading session.

======================================================================
4. REVIEW PROGRESS
======================================================================

Completed:
- CHANGES.md — full file read.
- CMakeLists.txt — full file read.
- CONTRIBUTING.md — full file read.
- LICENSE — full file read.
- README.md — full file read.
- miniaudio.c — full file read.
- miniaudio.pc.in — full file read.

In progress:
- miniaudio.h — lines 1-1200 reviewed; remaining content not yet reviewed.

Not yet covered in this first batch:
- No tests/, examples/, extras/, external/, resources/, tools/ or .github/
  content is included in the current uploaded directory snapshot.

Next review step:
Continue miniaudio.h from line 1201 onward in bounded sections. Update this
record only when each range has actually been examined.


Additional findings from lines 1201-3120:

G. Sound instances and timing
- Each ma_sound is an individual playback instance; simultaneous plays should use
  separate sound objects.
- ma_sound can be configured from a file or data source, or as a node attached to
  a node graph without its own source.
- The docs describe synchronous and asynchronous loading, pre-decoding, and
  streaming. Streaming uses two pages of data per instance.
- Asynchronous loading can be coordinated with fences or notification callbacks.
  Notification objects must remain valid for the required lifetime.
- The ma_sound end callback is called from the audio thread; it must not
  uninitialize the sound from that callback.
- Sound starts/stops can be scheduled against the engine's global PCM-frame clock.
  A scheduled start still requires ma_sound_start().
- Spatial parameters include listener selection, position, direction, cone,
  velocity/Doppler, attenuation model, rolloff, min/max gain and distance.
- File resource caching uses a 64-bit hash and is documented as case-sensitive
  with a small collision possibility.

H. Resource manager, jobs, VFS and streaming
- ma_resource_manager can load encoded data into memory, pre-decode data, or
  stream data. The data-source interface is compatible with ma_data_source APIs.
- The resource manager can be configured to output a uniform decoded format,
  channel count and sample rate, moving format conversion from mix time to load
  time.
- Its asynchronous work uses a job queue. The default is one internally managed
  job thread; the application can instead set jobThreadCount to zero and process
  jobs using its own job system.
- The documented queue is multi-producer/multi-consumer and fixed-capacity, but
  is not fully lock-free: it uses a spinlock. Job notification also uses a
  semaphore/condition-variable path.
- Streaming uses two pages per data stream. When data is read and a page is
  consumed, a job to load the next page is posted from the same thread that
  called the read function. This may be the audio thread.
- A stream read can return MA_BUSY when no frames are available; partial reads
  may return fewer frames than requested.
- Stream teardown posts a job and waits for it to complete before returning.
  This is a blocking lifetime operation and must not be performed from a
  real-time audio callback.
- The VFS interface allows a game to read audio assets from a custom archive or
  virtual filesystem rather than ordinary file paths.
- When asynchronous resource loading uses a custom VFS, it must be fully
  thread-safe because multiple job threads can access it. The documentation
  also states that a single file should only be accessed by one thread at a time.
- Registered encoded/decoded data is not copied by the resource manager; the
  caller must keep the backing memory valid until it is unregistered and no
  longer used.
- Data-buffer reuse is reference-counted. Uninitializing the last reference can
  unload the buffer, so a later initialization may reload it.

Project implications:
- VFS integration is potentially useful for reading game audio from our asset
  archives, but it requires a thread-safe access design and file-level ownership.
- Never call resource-manager teardown or other potentially blocking lifecycle
  functions from the audio callback.
- The internal resource manager should not be assumed to satisfy strict
  lock-free requirements. If we use it, we must isolate its job queue from the
  real-time callback or verify the exact call paths and costs.
- For a future engine-wide job system, compare the value of integrating the
  resource manager's external job-processing mode against implementing our own
  asynchronous resource pipeline.

I. Node graph and synchronization
- The graph uses nodes with multiple input/output buses. Inputs may mix several
  attached outputs; channel counts are configured at initialization and cannot
  be changed later.
- Graph data is processed as floating-point audio. The data-source node requires
  f32 output; sample-rate consistency remains the application's responsibility.
- Custom nodes use a vtable and a processing callback. A custom node object embeds
  ma_node_base as its first member. The vtable defines bus counts and flags.
- Documented node flags include passthrough, continuous processing, allowing
  null input, different processing rates and silent output.
- The graph has global and local clocks. The global clock advances when graph
  frames are read; a node's local clock advances when its processing callback
  runs.
- The documentation says graph audio reading is intended to be lock-free, but
  attachment, detachment and node uninitialization use spinlocks.
- Detaching an output bus may wait for the audio thread to finish processing the
  affected node and recursively processing its inputs. A higher-level node can
  therefore take longer to detach than an early source node.
- Node attachment/detachment should be treated as control-thread operations with
  explicit coordination; do not assume they are non-blocking.
- Scheduled state changes made from another thread may not be perfectly exact
  due to multithreading. Scheduling from a processing callback is suggested
  when frame-exact timing is required.

J. Decoding, encoding, conversion and resampling
- Built-in decoders documented here are WAV, MP3 and FLAC. Custom decoder
  backends can be registered through a vtable and implement the data-source
  interface.
- A custom decoder must clean up correctly on initialization failure; miniaudio
  tries configured backends in the supplied order.
- The built-in encoder supports WAV only. The encoder does not perform format,
  channel or sample-rate conversion; convert before writing when required.
- Data conversion supports sample-format, channel-count/channel-map and sample
  rate conversion.
- Input and output layouts for channel conversion and resampling are interleaved;
  deinterleaved layouts are not supported by these interfaces.
- The documented resampler input formats are s16 and f32. The built-in algorithm
  is linear; custom algorithms can be supplied through a vtable.
- The linear resampler is designed for speed and is lower quality than more
  advanced algorithms; it applies configurable low-pass filtering around
  upsampling/downsampling.
- Resampling introduces latency, which can be queried. Sample rate can be
  changed dynamically; format and channel count cannot.
- The data converter combines sample format conversion, channel conversion and
  resampling in one operation.

Documentation item to verify against code:
- In the default channel-map table for 7 channels, the displayed indices appear
  to contain a duplicate index (and an inconsistent sequence). Treat this as a
  possible documentation typo until the channel-map initialization code is
  inspected. Do not assume the actual implementation is wrong.

Updated unresolved work for miniaudio.h:
- Continue the documentation review beyond line 3120.
- Compare all relevant documentation statements with declarations and source
  implementation, especially callback restrictions, job-queue behavior, VFS
  contracts, node graph locking and object teardown.
- Inspect actual channel-map tables/initializers to resolve the 7-channel
  documentation anomaly.
- Continue backend and low-level device implementation review.


Additional findings from lines 3121-4800:

K. Device backends and platform constraints
- The documented default backend order includes Windows backends (WASAPI,
  DirectSound, WinMM), Core Audio, BSD-specific backends, PulseAudio, ALSA,
  JACK, AAudio, OpenSL ES, Web Audio, Custom and Null.
- The backend table is a default priority list, not a promise that every backend
  is compiled or usable on every OS. Build target/platform filtering applies.
- On Android, AAudio is the preferred backend on Android 8+; OpenSL ES supports
  older API levels. OpenSL ES permits only one active ma_context at a time.
- AAudio does not provide full device enumeration in this interface; only
  default devices are enumerated, and Java-side enumeration is suggested for
  broader device selection.
- Android capture requires RECORD_AUDIO permission in the app manifest.
- WASAPI low-latency shared mode has a sample-rate conversion nuance when the
  requested rate differs from the device native rate.
- The Web Audio notes describe browser user-gesture restrictions and use of
  ScriptProcessorNode in this release; this is not one of our current native
  target platforms.
- The docs list Core Audio for macOS and iOS; iPadOS is not separately named.
  Treat iPadOS as a platform/toolchain verification task rather than assuming
  every build configuration works without testing.

L. Real-time performance notes and buffers
- The device API may pre-clip output and pre-silence the callback buffer.
  The docs expose noClip and noPreSilence options to disable those operations
  only when the application already guarantees the corresponding behavior.
- miniaudio's ring buffers are described as lock-free for a single producer and
  a single consumer. They are not general multi-producer/multi-consumer queues.
- ma_rb handles bytes; ma_pcm_rb handles PCM frames. The PCM ring buffer also
  has a deinterleaved initialization path.
- Ring-buffer acquire/commit is a two-phase API: acquire a contiguous region,
  process it, then commit the number of frames/bytes actually consumed or
  produced.

M. Initial implementation declarations (reviewed code lines 3600-4800)
- The version macros in the header identify 0.11.26.
- The header has platform detection branches for Windows, DOS, and POSIX-like
  targets, and identifies Linux, Apple, BSD, Android, Emscripten and several
  console/embedded macros.
- The code assumes POSIX for targets that are neither Win32 nor DOS. This
  assumption is worth checking for any nonstandard future targets; it is not
  currently a confirmed issue for our six native platforms.
- MA_NO_PTHREAD_IN_HEADER is explicitly undocumented and warns that fixed-size
  substitutes for pthread types may be too small on some platforms. Do not
  enable it for our project without a demonstrated need and platform validation.
- The API decoration defaults to extern. MA_DLL is explicitly described by
  upstream as unsupported; do not assume a stable supported DLL ABI.
- MA_SIMD_ALIGNMENT is 32 bytes.
- MA_ATOMIC(alignment, type) applies alignment where supported. Atomic values
  are wrapped in typed structures (ma_atomic_uint32, ma_atomic_int32,
  ma_atomic_uint64, ma_atomic_float and ma_atomic_bool32) to reduce accidental
  non-atomic access. Atomic pointer types use generated typed wrappers.
- Thread, mutex, event and semaphore representations differ by POSIX and
  Windows. The POSIX event/semaphore structures contain pthread mutex and
  condition-variable objects.
- MA_NO_THREADING is guarded by a compile-time error unless MA_NO_DEVICE_IO is
  also defined.
- MA_MAX_CHANNELS defaults to 254; MA_MAX_FILTER_ORDER defaults to 8.
- The log-level documentation says DEBUG/INFO/WARNING are not normally called
  from the data callback; ERROR can be called from the callback and causes the
  device to stop. The ma_log structure contains a mutex when threading is
  enabled, and stores allocation callbacks for logging buffers.
- The callback and logging path needs deeper implementation review to determine
  allocation, locking and user-callback behavior under error conditions.

Potential investigation items (not confirmed bugs):
- POSIX fallback detection for unusual targets.
- Pointer-size detection macros on unusual ABIs.
- Logging allocation/locking behavior when reporting errors from the audio
  callback.
- Whether the 7-channel default channel-map documentation anomaly matches the
  actual map initializer.

Updated miniaudio.h status:
- Documentation portion reviewed through approximately line 3600.
- Initial declarations and foundational types reviewed through line 4800.
- No full implementation review, build, or runtime test has been completed.


======================================================================
5. REVIEW SESSION ADDENDUM — 2026-12-23
======================================================================

This addendum records the work performed in the current review session.
Earlier notes above are preserved as historical entries; this addendum is the
latest status and should be used when choosing the next review range.

Files re-read or reviewed in this session:
- README.md — full file.
- CONTRIBUTING.md — full file.
- LICENSE — full file.
- miniaudio.c — full file.
- miniaudio.pc.in — full file.
- CMakeLists.txt — full file, from beginning to end.
- CHANGES.md — full file, from v0.11.26 back to v0.1.
- miniaudio.h — documentation sections and initial declarations, through
  approximately line 4620 in this session.

The existing review record above already contains notes extending the
miniaudio.h review through line 4800. That prior record has been retained
without claiming that this session re-read lines 4621-4800. The broader
existing review status remains: foundational declarations were previously
recorded through line 4800; the complete header and implementation have not
been reviewed.

Additional cross-checks and clarifications from this session:
- The current README backend list does not include SDL or OpenAL. The CMake
  reference to SDL2 is for an optional example; it is not a core miniaudio
  backend.
- miniaudio can run its high-level engine without owning an output device:
  the application can call ma_engine_read_pcm_frames() and route the produced
  PCM through another output system. This is a potentially useful integration
  boundary, but it does not by itself establish that miniaudio's high-level
  engine is suitable for our final architecture.
- The data-source and device callbacks have explicit lifecycle restrictions.
  Device initialization/start/stop/uninitialization must not be performed
  inside the device data callback.
- The documentation confirms that the Resource Manager's job queue is not
  fully lock-free. It uses a spinlock and a semaphore/condition-variable
  notification path. Streaming may post page-loading work from the thread
  reading the stream, and teardown waits for pending work. This makes the
  exact call path especially important if it can run from a real-time callback.
- The node graph's PCM read path is designed to avoid locks, but node
  attachment/detachment/uninitialization use spinlocks, and detachment may
  wait for current audio processing to finish. These operations must not be
  treated as universally non-blocking.
- The header explicitly enforces the documented MA_NO_THREADING requirement:
  MA_NO_THREADING without MA_NO_DEVICE_IO causes a compile-time #error.
- The built-in resampler documented in this version is Linear or Custom.
  Linear is optimized for speed and is described as lower quality than more
  advanced algorithms. We must evaluate output quality and latency before
  selecting it.
- The channel-map table's apparent 7-channel index anomaly remains a
  documentation investigation item only; the implementation has not yet been
  checked to establish whether it is a typo or a functional defect.
- No code defect was confirmed by the current documentation/header ranges.
  No build, test or runtime validation was performed in this session.

Current state after this session:
- The seven smaller/supporting files in this first batch have been read in
  full.
- miniaudio.h remains IN PROGRESS. The existing record has foundational
  declarations reviewed through line 4800; this session re-read documentation
  and declaration content through approximately line 4620.
- The next header review should continue after the already recorded
  foundational range (approximately line 4801), then move into the remaining
  declarations and implementation in thematic sections.
- No tests/, examples/, extras/, external/, resources/, tools/ or .github/
  files were present in the inspected first-batch directory listing.
- Upstream files have not been modified.



======================================================================
RELEASE-NOTE INTERPRETATION — miniaudio v0.11.26
======================================================================

The user highlighted that the maintainer's own release documentation already
states the issues and fixes associated with the exact version under review.
This is correct and should guide the review workflow: read the release notes
and header documentation before independently searching for issues.

The top section of the uploaded CHANGES.md (v0.11.26, dated 2026-10-31)
explicitly records the following fixes and platform-specific changes:

General/API/core:
- ma_sound end-of-sound cutoff fixed.
- Decoder initialization with null read or seek callbacks no longer crashes.
- Node initialization error fixed.
- MSVC Arm64EC build fixed.
- Volume-smoothing glitches fixed, including SSE2 and multichannel paths.
- Race while changing ma_sound and sound-group volume during playback fixed.
- Scheduled node start-time handling fixed.
- Repeated audio and possible ring-buffer overflow during duplex processing
  with resampling fixed.
- Data-converter input/output channel maps returned by queries no longer
  swapped.
- Miscellaneous compiler compatibility and warning fixes.

Resource Manager:
- Possible crash when a resource load fails fixed.
- Races during asynchronous loading and teardown that could access freed
  memory fixed.

PulseAudio:
- Format negotiation improved for the case where PulseAudio reports s24_32
  as its native format.
- Playback startup stalls fixed.
- Device queries after server restarts fixed.
- Initialization errors involving missing devices fixed.
- Resource leaks in the described initialization paths fixed.

AAudio:
- Possible crash during device rerouting fixed.
- Device settings are preserved when reopening streams.

OpenSL:
- Duplex-device draining fixed.
- Buffer-queue query failure handling fixed.

Web Audio / Emscripten:
- AudioWorklet initialization fixed.
- Unsafe stack cleanup fixed.
- Emscripten ALLOW_MEMORY_GROWTH error fixed.
- Emscripten 64-bit pointer handling issues fixed.

Interpretation rules:
1. These are maintainer-documented changes for v0.11.26 and must be recorded
   as bugs or issues fixed in this release, not as unresolved defects.
2. They are particularly useful regression targets. Where technically possible,
   inspect the relevant implementation and add/retain tests that would fail
   without the fix.
3. The release notes do not claim that every possible defect in the release
   has been enumerated. They document the changes the maintainer chose to list.
   We must not infer that there are no remaining defects.
4. The notes are not a substitute for source review. For every relevant entry,
   trace the affected code and verify whether the correction is present in the
   exact uploaded v0.11.26 source.
5. Do not re-report any of these fixed issues as current bugs unless a distinct
   reproduction demonstrates a regression in the reviewed source.
6. Historical CHANGES.md entries from older releases are evidence of past
   maintenance and possible regression areas, not proof of a current defect.

Workflow update:
- For each file/module, first record what the maintainer explicitly documents
  (version notes, API contracts, limitations, known caveats, and fixes).
- Then trace those statements into the code.
- Then inspect for additional risks not documented by the maintainer.
- Finally classify findings as: documented fixed issue, documented limitation,
  currently reproduced defect, or unresolved question.


======================================================================
GITHUB ISSUE TRACKER INVESTIGATION — miniaudio v0.11.26
======================================================================

This is a separate evidence source from README.md, CHANGES.md and in-code
documentation. The official upstream issue tracker contains user reports,
reproduction programs, sanitizer traces, patches and maintainer responses
that can identify defects in the exact release source.

Upstream issue tracker:
https://github.com/mackron/miniaudio/issues

The following reports explicitly identify v0.11.26 or commit
877ea4a7c2601c7b0f2a44e83dfac42e6470fea6. Status and content were checked
on 2026-12-23. Issue reports are third-party reports unless the maintainer
directly comments. We have not independently reproduced these reports yet.

A. OPEN REPORTS RELEVANT TO THE PINNED RELEASE
----------------------------------------------

1. Issue #1234 — ARM short-enum atomic access / misalignment
URL: https://github.com/mackron/miniaudio/issues/1234
Status at review: OPEN
Reported: 2026-12-22
Affected version: 0.11.26
Report:
- ma_spatializer_set_positioning() and
  ma_spatializer_set_attenuation_model() use 32-bit atomic functions on enum
  members.
- On targets using 1-byte enums (example: bare-metal ARM EABI with GCC
  -fshort-enums), this can cause an unaligned atomic access/crash.
- The 32-bit write may overwrite adjacent enum members.
Maintainer response (mackron):
- "The most logical solution is to just store them as uint32. Will address
  this when I get back onto miniaudio."
Classification:
- Open source-level bug report with a maintainer response acknowledging a
  likely fix direction.
- Verify the exact struct field declarations and atomic calls in v0.11.26.
- Reproduce with a compiler/target supporting short enums before patching.
Priority: HIGH for portability; relevant to ARM targets.

2. Issue #1223 — ma_device_stop early return and intermediary-buffer overflow
URL: https://github.com/mackron/miniaudio/issues/1223
Status at review: OPEN
Reported: 2026-12-18
Affected source: master at commit 877ea4a (v0.11.26), worker-thread backends
Report:
- A device can stop by itself and leave stopEvent signaled.
- A later ma_device_stop() can consume the stale event and return before the
  worker callback has actually completed.
- Resetting intermediaryBufferLen concurrently can cause underflow/wrap and
  a later out-of-bounds read from the intermediary buffer.
Evidence in issue:
- A custom-backend reproducer that does not require real audio hardware.
- AddressSanitizer reports heap-buffer-overflow READ.
- Follow-up comments discuss a compare-and-swap state transition and a loop
  waiting for the stopped state. The reporter says the combined changes
  passed repeated tests on Linux x86-64 with ASan/UBSan; not tested on other
  platforms or real hardware.
Classification:
- High-severity concurrency/memory-safety report with a hardware-independent
  reproducer. Not independently reproduced by our project yet.
Priority: CRITICAL to investigate before using worker-thread Device I/O.

3. Issue #1220 — AAudio stream reroute race during start/stop
URL: https://github.com/mackron/miniaudio/issues/1220
Status at review: OPEN
Reported: 2026-12-16
Affected version: 0.11.26, Android 12 / API 31 field reports
Report:
- Reroute job closes/reopens AAudio streams while holding rerouteLock.
- ma_device_start__aaudio() and ma_device_stop__aaudio() access stream
  pointers without taking that lock.
- A resume can call waitForStateChange on a stream concurrently closed by
  rerouting, producing a pure-virtual crash.
- Reported on three devices; no standalone reproducer attached yet.
Classification:
- Platform-specific race report; needs source trace and Android reproduction.
Priority: HIGH for Android.

4. Issue #1217 — AudioUnit multi-stream output channel enumeration
URL: https://github.com/mackron/miniaudio/issues/1217
Status at review: OPEN
Reported: 2026-12-13
Affected version: 0.11.26
Report:
- Some Core Audio devices expose output channels as multiple streams.
- The reported implementation appears to derive channel count from the first
  stream, so a multi-channel device (example in report: ZOOM L-8) is exposed
  as mono.
- Reporter supplied a workaround patch using the device-side AudioUnit.
Classification:
- Device capability/enumeration report; verify Core Audio stream handling.
Priority: MEDIUM/HIGH for macOS and multi-channel interfaces.

5. Issue #1216 — libopus/libvorbis chained-file heap buffer overflows
URL: https://github.com/mackron/miniaudio/issues/1216
Status at review: OPEN
Reported: 2026-12-13
Affected version: 0.11.26 and dev at 65c1fd32
Report:
- Chained Ogg links may change channel count.
- The libopus path may write beyond the output buffer when a later link has
  more channels.
- The libvorbis path may read beyond the channel pointer array when a later
  link has fewer channels.
- Reporter describes ASan reproductions for both mono-to-stereo Opus and
  stereo-to-mono Vorbis, and supplies patches.
Classification:
- High-severity reports in optional extras/decoders, not necessarily in the
  base decoder path. Must review these files when the extras/decoder batch is
  obtained. Do not assume the core miniaudio.h decoder has this defect.
Priority: CRITICAL for anyone including these optional decoder extensions.

6. Issue #1213 — Linear resampler instability when sample rates are nearly equal
URL: https://github.com/mackron/miniaudio/issues/1213
Status at review: OPEN
Reported: 2026-12-11
Affected version: 0.11.26 and dev at 65c1fd3
Report:
- Example 48002 Hz to 48000 Hz, and 47999 Hz to 48000 Hz.
- The low-pass cutoff approaches Nyquist; coefficient rounding may move a
  biquad pole outside the unit circle.
- Output grows rapidly and becomes infinity.
- The reporter supplies a small reproducer and a patch clamping cutoff below
  Nyquist, with before/after peak measurements.
Classification:
- Numerical stability report with reproducer and proposed patch.
- Reproduce and evaluate filter stability and sound quality; do not apply the
  patch without checking all rates, orders, formats and channel counts.
Priority: HIGH.

7. Issue #1209 — Wave64 malformed chunk causes extremely long CPU loop
URL: https://github.com/mackron/miniaudio/issues/1209
Status at review: OPEN
Reported: 2026-12-09
Affected version: 0.11.26 and dev at 65c1fd3
Report:
- A 35 KB Wave64 file with an unknown chunk size near 2^64 can make
  ma_decoder_init_memory() perform billions of seek-forward iterations.
- Reported duration is approximately 20 seconds in an optimized build and
  longer under sanitizers.
- No memory corruption is claimed; the issue is excessive CPU time / denial
  of service potential when processing untrusted media.
- The report identifies the WAV chunk-skip path and proposes bounds checks
  against the known file size or remaining bytes.
Classification:
- Malformed-input robustness / algorithmic-complexity issue with a PoC.
Priority: HIGH for any application loading untrusted or modded audio files.

8. Issue #1206 — Intermittent Core Audio shutdown crash
URL: https://github.com/mackron/miniaudio/issues/1206
Status at review: OPEN
Reported: 2026-12-03
Affected version: 0.11.26 / macOS
Report:
- Playback works, but application shutdown intermittently crashes in the
  node-processing path while Core Audio callback is active.
- Stack includes ma_node_process_pcm_frames_internal,
  ma_node_graph_read_pcm_frames, ma_engine_read_pcm_frames and Core Audio.
Classification:
- Shutdown/lifetime race report; needs a reproducer and teardown-order trace.
Priority: HIGH for macOS and Engine/Node Graph use.

9. Issue #1224 — -Wshadow warning in WAV decoder
URL: https://github.com/mackron/miniaudio/issues/1224
Status at review: OPEN
Reported: 2026-12-19
Affected version: 0.11.26
Report:
- A nested local declaration named fileSize shadows an earlier variable in
  ma_dr_wav_init__internal().
Classification:
- Code-quality/compiler-warning issue, not currently reported as runtime bug.
Priority: LOW/MEDIUM; relevant to strict warning policy.

B. CLOSED REPORTS — CLOSURE DOES NOT ALWAYS MEAN FIXED
------------------------------------------------------

10. Issue #1204 — RF64/W64 huge frame-count heap buffer overflow
URL: https://github.com/mackron/miniaudio/issues/1204
Status at review: CLOSED
Affected versions stated by reporter: 0.11.0 through 0.11.26 and dev.
Report describes integer overflow while calculating decoded buffer size,
followed by heap buffer overflow. The maintainer's visible comment says:
"I'm no longer accepting AI generated bug reports."
The issue was closed in that discussion. The closure is NOT evidence that the
code defect was fixed. We must inspect the exact v0.11.26 source independently
and decide whether the arithmetic issue remains.
Priority: CRITICAL to inspect because the report describes memory corruption
from crafted RF64/W64 metadata.

11. Issue #1205 — Web Audio AudioWorklet capture reads absent channels
URL: https://github.com/mackron/miniaudio/issues/1205
Status at review: CLOSED
Affected code: reported same code in 0.11.26 and dev.
The report describes reading more channels than AudioWorklet input supplies,
potentially reading uninitialized/adjacent stack data. The maintainer's
comment says: "I'm not accepting AI generated bug reports."
Closure does not establish a fix. Inspect the source and test only if the
Web/Emscripten backend is within our target scope.

12. Issue #1184 — Resource Manager job thread/cleanup on Engine init failure
URL: https://github.com/mackron/miniaudio/issues/1184
Status at review: CLOSED
Affected version: 0.11.26.
The report describes a resource-manager worker thread left alive and memory
leaks when ma_engine_init() fails while starting its device, plus a related
allocation leak when Resource Manager initialization itself fails.
Maintainer response explicitly says: "This has been fixed in dev and dev-0.12."
This is evidence of a fix in those branches, NOT proof that the tagged
v0.11.26 release contains the fix. Compare the tagged source to the fix commit
before deciding whether our pinned copy needs a patch.

13. Issue #1185 — AAudio performanceProfile lost after reroute
URL: https://github.com/mackron/miniaudio/issues/1185
Status at review: CLOSED
Affected version: 0.11.26.
Maintainer says this was addressed in the dev branch. Treat as a possible
release-vs-dev difference until the exact commit is identified and compared.

14. Issue #1194 — WASAPI failed reroute leaves a started device with NULL client
URL: https://github.com/mackron/miniaudio/issues/1194
Status at review: CLOSED
Report says the issue also exists in 0.11.26. Maintainer says it should be
addressed in dev, and that dev-0.12 is unaffected. This does not prove the
fix is in tagged v0.11.26. Identify and compare the relevant commit.

15. Issue #1193 — FLAC seek division by zero / infinity-to-integer conversion
URL: https://github.com/mackron/miniaudio/issues/1193
Status at review: CLOSED
Report identifies a division by zero yielding infinity and a subsequent
out-of-range floating-point-to-unsigned-integer conversion in the FLAC
binary-search seek path. The maintainer says it should be fixed in dev,
dev-0.12 and upstream. Verify whether the fix commit is included in the
exact v0.11.26 commit; do not infer from the issue's closed state alone.

C. IMPORTANT LESSONS FROM THE ISSUE TRACKER
-------------------------------------------

1. CHANGES.md is not a complete inventory of reported defects. The issue
   tracker contains release-specific reports that may post-date a release.
2. Search issues by exact release version and exact commit SHA, not only by
   feature name.
3. For every report capture:
   - issue number and URL;
   - reported version and exact commit if supplied;
   - environment and target backend;
   - reproducibility and attached test evidence;
   - maintainer response;
   - issue closure reason;
   - whether the proposed fix is included in our exact pinned source.
4. Do not equate GitHub CLOSED with FIXED. A report may be closed as
   unsupported, declined, stale, or fixed only in a later development branch.
5. Do not equate an open third-party report with a proven defect in our build.
   Trace the exact source and reproduce where possible.
6. Keep internal reports factual and concise. The upstream maintainer has
   explicitly asked contributors not to submit excessively detailed
   AI-generated bug reports. Our internal engineering notes may be detailed
   for our own use, but any external upstream report must follow maintainer
   guidance and be authored responsibly.
7. Issues in optional extras must be tracked separately from core-library
   defects, and only become integration blockers if we choose to use those
   extras.

D. PRIORITY INVESTIGATION QUEUE
-------------------------------
P0:
- #1223 worker-thread stop race / heap-buffer out-of-bounds read.
- #1204 RF64/W64 frame-count arithmetic overflow (closed, but not confirmed
  fixed in v0.11.26).
- #1216 optional libopus/libvorbis chained-stream heap overflows if those
  decoders are included.

P1:
- #1234 ARM short-enum atomic alignment/overwrite.
- #1213 near-equal-rate linear resampler instability.
- #1209 Wave64 huge-chunk CPU exhaustion.
- #1220 AAudio reroute/start-stop race.
- #1206 Core Audio shutdown crash.
- #1184, #1185, #1194, #1193 compare later dev fixes against pinned release.

P2:
- #1217 Core Audio multi-stream channel enumeration.
- #1224 strict -Wshadow warning.
- #1205 Web Audio AudioWorklet capture bounds, if Web target is later included.

No issue listed above has been independently reproduced by Carnivores Remastered
in this review session. They are upstream reports with varying levels of
evidence. They must be verified against the exact source before patching.

Next action:
- Continue the file-by-file source audit, but use these issue reports as
  regression targets and trace each reported function/line to v0.11.26.
- Start with #1223 and #1234 in core miniaudio.h, then investigate #1204
  and #1209 in WAV/RF64/W64 parsing/resource allocation.
- When extras/decoders are uploaded, inspect #1216 separately.


======================================================================
PRIMARY IN-SOURCE PROGRAMMING MANUAL — miniaudio.h, lines 12-3736
======================================================================

Important clarification:
The long block comment at the beginning of miniaudio.h is the maintainer's
in-source programming manual for this exact release. It is divided into
numbered sections 1 through 17 and is the primary authoritative guide to the
public API, design assumptions, platform details, limitations, optimization
conditions and miscellaneous caveats. It must be reviewed systematically
before we infer behavior from implementation alone.

Location:
https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L12-L3736

The comment begins at approximately line 12 and closes at line 3736.

Table of contents and line locations:
1. Introduction — line 13
   1.1 Low Level API — line 39
   1.2 High Level API — line 277
2. Building — line 453
   2.1 Windows — line 469
   2.3 Linux — line 503
   2.4 BSD — line 509
   2.5 Android — line 516
   2.6 Emscripten — line 527
   2.7 Build Options — line 547
3. Definitions — line 720
   3.1 Sample — line 726
   3.2 Frame / PCM Frame — line 731
   3.3 Channel — line 739
   3.4 Sample Rate — line 748
   3.5 Formats — line 753
4. Data Sources — line 771
   4.1 Custom Data Sources — line 939
5. Engine — line 1023
6. Resource Management — line 1525
   6.1 Asynchronous Loading and Synchronization — line 1754
   6.2 Resource Manager Implementation Details — line 1843
       6.2.1 Job Queue — line 1881
       6.2.2 Data Buffers — line 1926
       6.2.3 Data Streams — line 1991
7. Node Graph — line 2027
   7.1 Timing — line 2366
   7.2 Thread Safety and Locking — line 2417
8. Decoding — line 2498
   8.1 Custom Decoders — line 2591
9. Encoding — line 2660
10. Data Conversion — line 2716
    10.1 Sample Format Conversion — line 2723
        10.1.1 Dithering — line 2732
    10.2 Channel Conversion — line 2765
        10.2.1 Channel Mapping — line 2801
    10.3 Resampling — line 2903
        10.3.1 Resampling Algorithms — line 2992
            10.3.1.1 Linear Resampling — line 2997
        10.3.2 Custom Resamplers — line 3016
    10.4 General Data Conversion — line 3058
11. Filtering — line 3150
    11.1 Biquad Filtering — line 3153
    11.2 Low-Pass Filtering — line 3194
    11.3 High-Pass Filtering — line 3253
    11.4 Band-Pass Filtering — line 3269
    11.5 Notch Filtering — line 3286
    11.6 Peaking EQ Filtering — line 3297
    11.7 Low Shelf Filtering — line 3308
    11.8 High Shelf Filtering — line 3322
12. Waveform and Noise Generation — line 3339
    12.1 Waveforms — line 3342
    12.2 Noise — line 3387
13. Audio Buffers — line 3437
14. Ring Buffers — line 3539
15. Backends — line 3608
    15.1 WASAPI — line 3639
    15.2 PulseAudio — line 3648
    15.3 Android — line 3654
    15.4 UWP — line 3674
    15.5 Web Audio / Emscripten — line 3688
16. Optimization Tips — line 3702
    16.1 Low Level API — line 3706
    16.2 High Level API — line 3715
17. Miscellaneous Notes — line 3729

Important details from the final manual sections:
- Backend table order is the default fallback priority when no backend is
  specified. Backends unusable on a build target are excluded from that build.
- WASAPI low-latency shared mode has a documented limitation when an
  application-defined sample rate differs from the device native rate;
  noAutoConvertSRC can move conversion into miniaudio's own resampler.
- PulseAudio glitching/noise is documented as potentially environment-related;
  the manual suggests checking system configuration or trying another backend.
- Android OpenSL|ES permits only one active ma_context at a time.
- AAudio enumeration exposes only default devices through this API because
  AAudio lacks a device enumeration API; Java enumeration can be used to
  obtain IDs.
- UWP supports only default playback and capture devices.
- Web Audio has documented ScriptProcessorNode deprecation concerns and
  browser autoplay/user-interaction constraints.
- Automatic stream routing is explicitly enabled for WASAPI and Core Audio;
  other backends may support routing naturally, but not all were tested.
- VC6 and earlier are restricted to decoding files smaller than 2 GB because
  64-bit file APIs are unavailable.
- Low-level noClip is only safe when the application has already clipped the
  callback output correctly.
- noPreSilence is only safe when the application always writes valid output
  data to the complete callback output buffer.
- High-level performance can be improved by disabling pitch processing or
  spatialization for sounds that do not need those features, and by matching
  the configured sample rate with asset sample rates to avoid conversion.

Review methodology for this manual:
- Treat each numbered section and subsection as a separate review unit.
- For each unit, record the maintainer's exact documented contract and
  limitations, then trace relevant APIs and claims into implementation.
- Do not treat every limitation as a bug; some are platform/API constraints.
- Do not skip prose caveats simply because they are comments. They may explain
  when API calls are safe, what features are unsupported, and how backends
  behave.
- Mark each subsection as NOT STARTED / IN REVIEW / REVIEWED / NEEDS SOURCE
  VERIFICATION in the review log.
- The manual has now been indexed by section and line range, but this does not
  mean every section has received a complete line-by-line technical review.

======================================================================
SECTION 1 REVIEW — INTRODUCTION, LOW LEVEL API, HIGH LEVEL API
======================================================================

Source:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Upstream source: https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L13-L451
- Reviewed documentation ranges:
  - 1. Introduction: approximately lines 13-37
  - 1.1 Low Level API: approximately lines 39-275
  - 1.2 High Level API: approximately lines 277-451

Review status:
- Documentation review: REVIEWED.
- Implementation trace: NOT STARTED. The points below are documented contracts and design observations, not independent claims that the implementation has already been audited.
- No source code has been modified.

A. SECTION 1 — INTRODUCTION: LIBRARY MODEL AND OBJECT LIFETIMES
----------------------------------------------------------------

1. Integration model
- The documented simple integration is to include miniaudio.h and compile
  miniaudio.c as part of the application.
- Alternatively, miniaudio can be built and linked as a separate library.
- ABI compatibility is NOT guaranteed between versions, including bug-fix
  releases. This warning is especially important for shared-library builds.
- Engineering implication for Carnivores Remastered:
  - Pin the exact upstream revision used by our build.
  - Prefer rebuilding the library and all dependent code together rather than
    assuming binary compatibility across miniaudio versions.
  - If we ever use a shared-library boundary, version and test that boundary
    explicitly. Do not silently replace a shared miniaudio binary with a
    different release.
  - The current investigation baseline remains v0.11.26 / commit
    877ea4a7c2601c7b0f2a44e83dfac42e6470fea6.

2. Two API levels
- Low Level API: intended for applications that perform their own mixing and
  need a lightweight interface to an underlying audio device.
- High Level API: intended for applications that need more complex mixing
  and effects and want resource management, a node graph and an engine.
- Engineering implication:
  - These are alternative levels of abstraction over the device path, not
    two names for the same API.
  - We should not assume that using miniaudio's high-level engine is
    mandatory in order to use miniaudio's device/backend functionality.
  - Keep the decision to use ma_engine, or instead build our own mixer and
    processing architecture over the low-level device interface, open until
    the later Engine, Resource Management and Node Graph sections have been
    reviewed in detail.
  - Our game-specific acoustic simulation must remain an engine-level system;
    the presence of a convenient audio API does not by itself provide the
    gameplay/world simulation we intend to implement.

3. Transparent structures and memory ownership
- miniaudio objects are transparent C structures, not opaque handles.
- The application must allocate storage for each object.
- The object's address must remain unchanged during its lifetime.
- Objects must not be copied after initialization. A copied initialized
  structure is not a supported way to duplicate an object.
- Stack allocation is only valid when the object's lifetime is fully
  contained within that stack scope. Returning from the function invalidates
  such an object.
- Heap allocation is possible when a longer or dynamically managed lifetime
  is needed.
- The same address-stability concern is explicitly repeated for ma_context:
  miniaudio tracks a context by its pointer.
- Engineering implications:
  - Define explicit ownership and lifetime rules for contexts, devices,
    engines, sounds, resource managers and graph nodes.
  - Do not place initialized objects in containers or structures that may
    relocate them (for example, a growing array that moves its elements).
  - Avoid copying initialized miniaudio structures through assignment,
    memcpy, return-by-value or similar operations.
  - Any wrapper/adapter we write must preserve the address of the contained
    miniaudio object until its uninitialization is complete.
  - Object lifetime and ownership should be documented per subsystem rather
    than left to incidental call order.
- The manual's stack examples are illustrative; they are not permission to
  let an initialized object outlive the function-local storage that contains
  it.

4. Config/init pattern
- The library consistently uses a configuration-then-initialization pattern:
  create/fill a config object, then pass it to an init function.
- Config initialization functions set logical defaults and allow new config
  members to be added without requiring the application to manually
  initialize every field.
- The config object itself may be stack-allocated and does not need to remain
  alive after the corresponding initialization call completes.
- Engineering implications:
  - Always call the matching config initializer (for example,
    ma_device_config_init() or ma_engine_config_init()) before overriding
    selected fields.
  - Do not zero-initialize a config manually as a substitute for its
    documented initializer.
  - Distinguish the short-lived config object's lifetime from the longer
    lifetime of the initialized object.
  - During later source review, verify that every config structure and init
    pair follows this pattern and identify exceptions, if any.

B. SECTION 1.1 — LOW LEVEL API
-------------------------------

1. Purpose and supported device modes
- The low-level interface exposes raw audio data associated with a device.
- The documented modes are playback, capture, full-duplex and loopback.
- The manual explicitly says loopback is WASAPI-only.
- A device represents the selected physical input/output endpoint. The
  application supplies a callback and miniaudio asynchronously delivers
  audio data to or from that callback.
- Device configuration can select the data format, channel count, internal
  buffer settings and physical device ID.
- This section is introductory; exact backend-specific behavior and the
  complete configuration fields must be reviewed in their later sections.

2. Callback contract and data layout
- The callback receives:
  - pOutput: output data buffer when the mode requires playback;
  - pInput: input data buffer when the mode requires capture;
  - frameCount: the number of audio frames available for this callback;
  - pDevice: the device object, through which pUserData can be accessed.
- Never process more than frameCount frames.
- A frame is one sample for every channel. For stereo, one frame contains
  the left and right samples.
- Multi-channel data delivered by this device callback is interleaved:
  samples belonging to each frame are adjacent in memory.
- Device callback data layout must therefore be interpreted using the
  configured channel count and sample format; frameCount is not a count of
  individual scalar samples.
- Device modes and buffer responsibilities:
  - Playback: write pOutput; do not use pInput.
  - Capture: read pInput; leave pOutput untouched. The manual says pOutput
    is NULL for capture-only mode.
  - Duplex: read pInput and write pOutput.
  - Loopback: read pInput and leave pOutput untouched.
- The playback/capture format and channel count are configured separately.
  In full-duplex mode this allows, for example, mono capture and stereo
  playback.
- The manual states that the sample rate must be the same for playback and
  capture in a full-duplex configuration.
- If playback and capture use different data formats in full-duplex mode,
  the application must convert the data itself; miniaudio provides
  conversion functions discussed later in the manual.
- Engineering implications:
  - Keep an explicit distinction between frames, channels and scalar
    samples throughout our audio code.
  - Do not assume planar data from the low-level device callback.
  - Do not assume input and output channel counts or formats are identical
    in duplex mode.
  - Any input-to-output bridge must handle format/channel conversion
    deliberately and must respect frame counts and each side's layout.
  - Verify the exact format-conversion and channel-conversion APIs in
    Section 10 before implementing a duplex bridge.

3. Device sample formats
- The introductory table lists native-endian formats:
  - ma_format_f32: 32-bit floating point, documented nominal range [-1, 1].
  - ma_format_s16: signed 16-bit integer.
  - ma_format_s24: tightly packed signed 24-bit integer.
  - ma_format_s32: signed 32-bit integer.
  - ma_format_u8: unsigned 8-bit integer.
- The device channel count cannot exceed MA_MAX_CHANNELS.
- Sample rate is normally 44100 or 48000 Hz, but the manual permits other
  values and recommends staying within 8000 to 384000 Hz.
- Leaving format, channel count and/or sample rate at their default values
  requests the device's native configuration. The manual identifies this as
  useful for avoiding miniaudio's automatic data-conversion overhead.
- The ranges and recommendation above are documentation guidance; do not
  treat the recommended sample-rate interval as proof of a hard validation
  limit without checking implementation.
- Engineering implications:
  - Keep sample format and sample rate explicit in our internal audio
    format model.
  - Do not infer that every device supports every requested format/rate.
  - Compare the cost and behavior of native device format versus a fixed
    engine mixing format. This is a later architectural decision, not one to
    settle from this introduction alone.
  - Keep native-endian interpretation and the packed 24-bit representation
    in mind when reviewing conversion, memory sizing and serialization code.

4. Device configuration and lifecycle
- Initialize device configs with ma_device_config_init().
- ma_device_init() returns a result code; success is MA_SUCCESS.
- A successfully initialized device begins in the stopped state.
- Use ma_device_start() to start it; ma_device_stop() stops it; starting it
  again resumes it.
- ma_device_uninit() also stops the device.
- Device type is selected through ma_device_config_init() and determines
  which callback buffers are valid.
- pUserData is assigned through the config and is available through
  pDevice->pUserData; it is not a separate callback argument.
- Critical callback restriction: never call any of the following from the
  device callback:
    ma_device_init()
    ma_device_init_ex()
    ma_device_uninit()
    ma_device_start()
    ma_device_stop()
- The manual explicitly warns that calling these from the callback can
  deadlock. It recommends setting a variable or signaling an event and
  handling the requested operation from another thread.
- The manual also warns that additional callback restrictions arise from
  real-time processing requirements, but leaves those details outside this
  introductory explanation.
- Engineering implications:
  - The callback must not own device lifecycle management.
  - Route start/stop/reinitialization requests through a control path outside
    the callback.
  - Establish a documented callback-safety policy for our code. Blocking
    operations, file I/O, allocation, waits and ordinary logging should be
    investigated and treated conservatively in real-time code; this is our
    engineering policy to verify, not an exhaustive list quoted from this
    particular paragraph.
  - Review callback thread-safety and real-time guidance in the later
    Thread Safety section before finalizing synchronization primitives.

5. Device selection and context
- If no physical device ID is supplied, the default OS device is used.
- To choose a particular device, first enumerate devices and pass the
  selected ma_device_info.id into the playback and/or capture config.
- ma_context is the abstraction above individual devices. The manual
  describes one context to many devices.
- A context represents the backend at a global level and is used for tasks
  outside one device, especially runtime linking to backend libraries,
  backend initialization and device enumeration.
- ma_context_init() accepts:
  - an optional array of ma_backend values to override the default backend
    priority;
  - the number of backend values in that array;
  - an optional ma_context_config for logging, custom allocation callbacks,
    user data and backend-specific configuration;
  - the context object whose storage is supplied by the application.
- If no backend array is supplied, miniaudio's default backend priority is
  used.
- ma_context_get_devices() is the simpler enumeration API;
  ma_context_enumerate_devices() is the callback-based alternative.
- ma_context_get_devices() returns pointers to internally managed arrays
  of ma_device_info and counts. The manual explicitly says not to free the
  returned arrays.
- ma_device_info contains a device ID and a display name.
- When an application has initialized its own context, it must pass that
  context to ma_device_init(). Passing NULL causes miniaudio to create a
  context internally instead.
- The context's address must remain stable because it is tracked by pointer.
- The example uninitializes the device before uninitializing the context.
- Engineering implications:
  - Prefer an explicitly owned context where we need backend selection,
    enumeration, custom callbacks or coordinated multiple devices.
  - Track whether a device uses our context or an internally created
    context; do not accidentally mix the two ownership models.
  - Keep context storage at a stable address.
  - Do not free the device-info arrays returned by miniaudio.
  - Follow the demonstrated teardown order: uninitialize devices before
    uninitializing their context. Verify exact lifetime rules in the
    implementation and later context/device documentation.
  - Backend choice and fallback priority belong in a deliberate platform
    configuration policy rather than being accidental behavior.

C. SECTION 1.2 — HIGH LEVEL API
--------------------------------

1. Three high-level building blocks
- Resource Manager (ma_resource_manager):
  - loads sounds fully into memory or streams them;
  - performs reference counting to avoid loading the same sound multiple
    times unnecessarily.
- Node Graph (ma_node_graph):
  - connects nodes from outputs to inputs;
  - each node may implement an effect;
  - chaining nodes enables mixing and effect-processing pipelines.
- Engine (ma_engine):
  - wraps the Resource Manager and Node Graph into a simpler high-level API.
- Engineering implications:
  - Resource loading, graph processing and the engine facade are distinct
    responsibilities even when the high-level API bundles them.
  - We should preserve these conceptual boundaries in our own architecture.
  - Later sections must be examined for thread ownership, loading behavior,
    graph timing, locking and object lifetime before selecting which
    components to reuse.

2. ma_engine initialization and composition
- ma_engine_init(NULL, &engine) creates an engine using default configuration.
- In the documented default path, the engine initializes an internal device
  and an internal resource manager.
- The device is accessible through ma_engine_get_device().
- The resource manager is accessible through
  ma_engine_get_resource_manager().
- The engine itself is a node graph (ma_node_graph); graph APIs can be used
  with the appropriate cast, or through ma_engine_get_node_graph().
- A custom ma_engine_config is initialized with ma_engine_config_init().
- A custom resource manager can be supplied through
  engineConfig.pResourceManager. This permits multiple engines to share one
  resource manager, according to the manual.
- ma_engine_uninit() must be called when the engine is no longer needed.
- The manual's default engine is started after initialization, though no
  sound is playing until a sound is initialized/played.
- Engineering implications:
  - ma_engine is not merely a collection of sound helper functions; it
    owns or references a device, resource manager and node graph.
  - Reusing ma_engine therefore also means accepting and auditing its
    lifecycle and ownership interactions.
  - Sharing one resource manager across engines is documented, but its
    synchronization and lifetime constraints must be reviewed in Sections 6
    and 7 before relying on that topology.
  - The default engine device behavior is not automatically suitable for an
    architecture in which a separate platform backend adapter owns device
    lifetime. Keep this as an explicit integration decision.

3. ma_sound instances and playback behavior
- ma_engine_play_sound() is the simplest and least flexible way to play a
  sound. The manual calls this an "inline" sound: it plays once and then
  places the internal sound object up for recycling.
- For more control, initialize a ma_sound with ma_sound_init_from_file()
  and explicitly start it with ma_sound_start().
- Each ma_sound represents one playback instance. To play the same file
  simultaneously more than once, create a separate ma_sound for each
  instance.
- Uninitialize a sound with ma_sound_uninit().
- Sounds are not started by default.
- ma_sound_stop() does not rewind the sound. Use
  ma_sound_seek_to_pcm_frame(&sound, 0) to return to the beginning.
- Sound start/stop can be scheduled in PCM frames or milliseconds using
  the four documented start/stop-time APIs.
- Scheduling is based on the engine's absolute timer:
  ma_engine_get_time_in_pcm_frames() retrieves the current global frame
  time; ma_engine_set_time_in_pcm_frames() can change it for synchronization.
- A scheduled start still requires ma_sound_start() to be called.
- Engineering implications:
  - Separate an asset/resource from a playback instance in our own data
    model. One shared asset may have many independently controlled voices.
  - Avoid treating ma_engine_play_sound() as a persistent voice handle.
  - Our own event scheduler may need deterministic time semantics; compare
    the engine's global frame clock with the game's simulation clock before
    connecting them.
  - Stop, pause, rewind and restart must remain separate operations in our
    engine model.

4. Loading, decoding and asynchronous behavior
- In the described default ma_sound_init_from_file() path, the file is
  synchronously loaded fully into memory without decoding first.
- Without MA_SOUND_FLAG_DECODE, decoding occurs dynamically at mixing time.
  The manual warns that this may be too expensive on the audio thread.
- MA_SOUND_FLAG_DECODE causes the sound to be decoded before it is stored
  in memory. The manual identifies doing this during a loading stage as a
  way to pay the decode cost earlier.
- MA_SOUND_FLAG_ASYNC makes initialization return quickly. Playback does
  not begin until some audio has been decoded.
- Engineering implications:
  - Loading, decoding and mixing are separate costs and should be measured
    and scheduled deliberately.
  - Do not assume that "loaded" means "decoded".
  - Avoid unplanned decoding work in the real-time mixing callback.
  - We need to compare fully decoded assets, streamed assets and asynchronous
    loading against our game asset sizes, memory budgets and expected voice
    counts when Section 6 is reviewed.
  - Verify interactions between the ASYNC and DECODE flags in the relevant
    implementation before depending on any particular combination.

5. Sound groups, effects and controls
- A sound group organizes sounds and has its own effect processing and
  volume control. The manual gives SFX, voice and music as example groups.
- ma_sound_group_init() and ma_sound_group_init_ex() initialize groups.
- Sounds and groups are nodes in the engine's node graph and can connect to
  effect nodes.
- Volume can be set with ma_sound_set_volume(); decibel values can be
  converted to linear values with ma_volume_db_to_linear().
- Panning and pitch are supported through ma_sound_set_pan() and
  ma_sound_set_pitch().
- MA_SOUND_FLAG_NO_PITCH can be used when pitch will never be changed
  directly or through Doppler, as an optimization.
- Sounds and groups have spatialization enabled by default.
- MA_SOUND_FLAG_NO_SPATIALIZATION disables spatialization for a sound.
- The documented spatialization features are:
  - sound/listener positioning and orientation with cones;
  - attenuation models: none, inverse, linear and exponential;
  - Doppler effect.
- The manual says HRTF and environmental occlusion are not supported in
  this release, although upstream lists them as planned.
- The manual also documents fade control through
  ma_sound_set_fade_in_pcm_frames(), and status/query functions:
  ma_sound_is_playing(), ma_sound_at_end(), ma_sound_set_looping() and
  ma_sound_is_looping().
- Engineering implications:
  - Sound categories/groups are useful organizational and control concepts,
    but the game's categories and reaction system may require a richer
    model than volume groups alone.
  - miniaudio's documented spatialization is basic and does not constitute
    the planned world/terrain acoustic propagation model.
  - Do not assume support here for HRTF, geometry-aware occlusion,
    environment transmission, diffraction, reverberant spaces or the
    detailed acoustic-region simulation planned for Carnivores Remastered.
    Those capabilities need separate research and/or our own systems.
  - Disabling pitch or spatialization is a per-sound optimization only when
    the relevant feature is genuinely unnecessary.
  - Verify fade semantics, spatialization calculations and group/node
    routing in Sections 5 and 7 before designing adapters around them.

D. DOCUMENTATION EXAMPLE OBSERVATION
-------------------------------------
- The scheduled-start code example near the end of Section 1.2 appears to
  omit one closing ')' in the ma_sound_set_start_time_in_pcm_frames() call.
- This appears to be a documentation-snippet syntax issue, not evidence of
  an implementation defect.
- If we reuse that snippet, correct the parenthesis and compile the example.
  Do not alter upstream code on the basis of this observation.

E. FOLLOW-UP VERIFICATION ITEMS
--------------------------------
These are deliberately left open until the relevant sections and source
implementation are reviewed:

1. Trace object init/uninit functions and verify the no-copy/address-stability
   requirement for each object type we may use.
2. Verify context/device ownership, multiple-device lifetime and teardown.
3. Inspect callback execution/threading and all real-time restrictions.
4. Inspect the exact behavior of default/native format negotiation and
   automatic conversion.
5. Inspect full-duplex conversion requirements and APIs in Section 10.
6. Inspect ma_engine device ownership and the consequences of using a custom
   resource manager.
7. Inspect Resource Manager loading, reference counting, async jobs, streaming
   and synchronization in Section 6.
8. Inspect node graph routing, timing, locking and processing in Section 7.
9. Inspect the exact supported spatialization and effect behavior in the
   implementation; do not treat the simple introductory model as our final
   acoustic design.
10. Verify the scheduled-start documentation example if it is ever used.
11. Compare the low-level device path and high-level engine path against our
    intended platform-backend adapter architecture before selecting an
    integration strategy.

Section 1 conclusion:
- miniaudio can provide both a low-level device interface and a high-level
  playback/mixing framework.
- The most important design constraints introduced here are object lifetime
  and stable addresses, config/init discipline, asynchronous callback
  processing, strict device-lifecycle separation from the callback, and the
  distinction between resource assets and playback instances.
- Its built-in spatialization is deliberately much narrower than the
  world-aware acoustic simulation intended for Carnivores Remastered.
- Section 1 is REVIEWED at the documentation level. The implementation
  verification items above remain open; no code changes or fixes have been
  made during this review.

======================================================================
SECTION 2 REVIEW — BUILDING
======================================================================

Source:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Upstream source: https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L453-L719
- Reviewed documentation ranges:
  - 2. Building: approximately lines 453-467
  - 2.1 Windows: approximately lines 469-475
  - 2.2 macOS and iOS: approximately lines 477-500
  - 2.3 Linux: approximately lines 503-507
  - 2.4 BSD: approximately lines 509-514
  - 2.5 Android: approximately lines 516-525
  - 2.6 Emscripten: approximately lines 527-545
  - 2.7 Build Options: approximately lines 547-719

Review status:
- Documentation review: REVIEWED.
- Actual build configuration and platform verification: NOT STARTED as part
  of this section review.
- The section documents requirements and options; it does not prove that our
  current CMake presets already implement all of them.

A. GENERAL BUILD MODEL
----------------------

1. Dependency model
- The maintainer says miniaudio should work out of the box without downloading
  or installing dependencies.
- This means the library does not normally require external audio packages
  merely to compile its standard implementation. It does NOT mean every
  target has no system libraries/frameworks to link.
- Platform-specific linker requirements are documented separately below.

2. Source integration and linking model
- The preferred integration described by the maintainer is adding miniaudio
  directly to the application's source tree.
- Building it as a normal library is also supported.
- Shared-library integration requires caution because ABI compatibility is
  not guaranteed between releases, including bug-fix releases.
- The maintainer recommends static linking.
- Engineering implications:
  - Keep the exact miniaudio revision pinned and visible in our build.
  - Prefer static linking for our current project integration.
  - Avoid promising ABI compatibility across library updates.
  - Rebuild miniaudio and dependent code together after a version change.
  - If a shared library is considered later, treat its ABI as an explicitly
    versioned interface and test every update.

3. SIMD compilation
- GCC and Clang require target compiler flags such as -msse2 or -mavx2 to
  enable the corresponding SIMD optimizations.
- These flags are examples for particular instruction sets; they are not
  universal flags to apply indiscriminately to every architecture.
- The build-option list separately provides MA_NO_SSE2, MA_NO_AVX2 and
  MA_NO_NEON to disable those optimized paths.
- Engineering implications:
  - Select SIMD flags according to the target CPU/architecture and the
    minimum hardware we intend to support.
  - Do not compile a generic binary with an instruction-set requirement
    that excludes supported machines.
  - Keep architecture-specific optimization choices in per-target build
    configuration rather than global settings for every platform.
  - Validate the runtime/compile-time feature assumptions when we later
    inspect the implementation.

4. Atomic runtime linker requirement
- If the linker reports undefined references such as
  __sync_val_compare_and_swap_8 or __atomic_load_8, the maintainer says to
  link with -latomic.
- This is a conditional requirement triggered by the toolchain/target, not
  a universal dependency for all builds.
- Linux and BSD sections specifically mention that 32-bit ARM may require
  -latomic.
- Engineering implication:
  - Add libatomic only to the target configurations that need it and verify
    it with the actual compiler/linker. Do not assume every ARM target or
    every 64-bit target has the same requirement.

B. PLATFORM-SPECIFIC BUILD NOTES
--------------------------------

1. Windows
- The regular Windows build is documented as compiling with popular
  compilers without extra include paths or linked libraries.
- UWP may require mmdevapi.lib if the linker reports an unresolved
  ActivateAudioInterfaceAsync() symbol.
- MA_FORCE_UWP is a separate build option affecting only the WASAPI backend;
  the manual says UWP is normally auto-detected and this option is mainly
  useful for debugging.
- Engineering implications:
  - Keep ordinary desktop Windows and UWP build configurations distinct.
  - Do not add mmdevapi.lib to every Windows target without a reason; add it
    when the UWP path/toolchain requires it.
  - Do not force the UWP code path in normal desktop builds.

2. macOS and iOS
- The macOS build is documented to work without extra downloaded
  dependencies, libraries or frameworks in the normal configuration.
- The iOS build must compile miniaudio as Objective-C and link the required
  Apple frameworks.
- For command-line builds, the documentation calls out -lpthread and -lm.
- Apple runtime framework linking can cause an application to fail Apple's
  notarization process in some circumstances.
- The manual documents two possible approaches:
  A. Disable runtime linking with MA_NO_RUNTIME_LINKING and link:
       -framework CoreFoundation
       -framework CoreAudio
       -framework AudioToolbox
     If AudioToolbox produces linker errors, the manual suggests trying
     AudioUnit instead; it notes this may arise with older iOS versions.
  B. Keep runtime linking and add the following entitlements:
       com.apple.security.cs.allow-dyld-environment-variables = true
       com.apple.security.cs.allow-unsigned-executable-memory = true
- Engineering implications:
  - The iOS source language requirement is a real build-system requirement;
    the target must compile the implementation as Objective-C, not merely
    compile all project files as plain C.
  - Keep Apple platform compile-language and framework-link settings in the
    Apple-specific build configuration.
  - Treat notarization as a packaging/signing validation stage, not merely a
    compile test.
  - Do not add the two entitlements automatically. They alter executable
    security policy and must be evaluated against Apple's current signing,
    sandbox and distribution requirements before use.
  - Prefer investigating the explicit framework-linking route first when
    runtime linking conflicts with notarization; validate the correct
    frameworks for each supported Apple OS/SDK.
  - iPadOS is not separately discussed in this passage; confirm its build
    behavior through the iOS toolchain and actual target configuration.

3. Linux
- The documented link libraries are:
    -ldl
    -lpthread
    -lm
- No extra development packages are said to be required.
- 32-bit ARM may require -latomic.
- Engineering implications:
  - Represent these as Linux target link requirements in CMake.
  - Keep libatomic conditional on the actual architecture/toolchain result.
  - Confirm whether the chosen libc/toolchain needs each linker item rather
    than copying flags blindly to unrelated operating systems.

4. BSD
- The documented link libraries are -lpthread and -lm.
- Backend mapping stated by the manual:
  - NetBSD: audio(4)
  - OpenBSD: sndio
  - FreeBSD: OSS
- 32-bit ARM may require -latomic.
- BSD is not currently one of the stated primary Carnivores Remastered
  targets. Preserve this information as a possible portability reference,
  but do not expand current build scope solely because the library supports
  it.

5. Android
- AAudio has the highest backend priority on Android.
- The manual says AAudio works without special compiler configuration and
  is supported from Android 8 onward.
- Older Android versions fall back to OpenSL|ES, which requires API level
  16 or later.
- The maintainer reports that OpenSL|ES can fail to initialize on some
  devices because dlopen() cannot open libOpenSLES.so.
- The documented workaround for that situation is to define
  MA_NO_RUNTIME_LINKING and link with -lOpenSLES.
- Engineering implications:
  - Keep AAudio as the preferred backend for supported Android versions.
  - Treat OpenSL|ES as a compatibility fallback, not as an equal-priority
    default for modern devices.
  - Test both the normal runtime-linking path and the documented fallback
    on actual devices/emulators where possible.
  - Apply MA_NO_RUNTIME_LINKING only when required and review its other
    platform/compiler caveats before making it a global Android setting.
  - Android API-level support and backend availability must be explicit in
    the platform matrix; the mere presence of Android support does not mean
    all backends exist on every Android version.

6. Emscripten / Web Audio
- The Emscripten build is documented to emit Web Audio JavaScript and
  normally compile without additional dependencies.
- The manual explicitly says not to use -std=c* or -ansi compiler flags for
  Emscripten builds.
- AudioWorklet support is opt-in through MA_ENABLE_AUDIO_WORKLETS and
  requires:
    -sAUDIO_WORKLET=1
    -sWASM_WORKERS=1
    -sASYNCIFY
- Local execution is shown through emrun.
- Emscripten is not currently part of our primary target list. Keep this
  as a future-portability note, not a current build requirement.
- If Web is added later, its compiler options must be isolated from the
  ordinary native C23 build flags. Do not blindly reuse the same -std flag
  set for Emscripten.

C. BUILD OPTIONS — BACKEND SELECTION
------------------------------------

The manual says the options can generally be defined before including
miniaudio.c or supplied as compiler flags. These are compile-time controls
for the miniaudio implementation and should be centralized in our build
configuration.

1. Disable individual backends
- MA_NO_WASAPI: disable WASAPI.
- MA_NO_DSOUND: disable DirectSound.
- MA_NO_WINMM: disable WinMM.
- MA_NO_ALSA: disable ALSA.
- MA_NO_PULSEAUDIO: disable PulseAudio.
- MA_NO_JACK: disable JACK.
- MA_NO_COREAUDIO: disable Core Audio.
- MA_NO_SNDIO: disable sndio.
- MA_NO_AUDIO4: disable audio(4).
- MA_NO_OSS: disable OSS.
- MA_NO_AAUDIO: disable AAudio.
- MA_NO_OPENSL: disable OpenSL|ES.
- MA_NO_WEBAUDIO: disable Web Audio.
- MA_NO_CUSTOM: disable custom backends.
- MA_NO_NULL: disable the null backend.

2. Whitelist only selected backends
- MA_ENABLE_ONLY_SPECIFIC_BACKENDS disables all backends by default.
- When it is enabled, the desired backends must be explicitly re-enabled
  through their corresponding MA_ENABLE_* options.
- Documented matching enable options:
  MA_ENABLE_WASAPI, MA_ENABLE_DSOUND, MA_ENABLE_WINMM, MA_ENABLE_ALSA,
  MA_ENABLE_PULSEAUDIO, MA_ENABLE_JACK, MA_ENABLE_COREAUDIO,
  MA_ENABLE_SNDIO, MA_ENABLE_AUDIO4, MA_ENABLE_OSS, MA_ENABLE_AAUDIO,
  MA_ENABLE_OPENSL, MA_ENABLE_WEBAUDIO, MA_ENABLE_CUSTOM and MA_ENABLE_NULL.
- The manual says these MA_ENABLE_* options are used together with
  MA_ENABLE_ONLY_SPECIFIC_BACKENDS.
- Engineering implications:
  - A per-platform backend whitelist can reduce unused backend code and
    make backend selection deliberate.
  - Build one clear backend set per target OS rather than enabling every
    backend everywhere.
  - Ensure the selected backend set still includes the fallback behavior
    we intend to support.
  - Verify CMake's actual option-to-compile-definition mapping before
    relying on these names in our CMake presets. The C preprocessor macro
    names in this manual and CMake cache option names are not necessarily
    identical.
  - Keep custom and null backends intentional: do not remove them without
    checking whether they are useful for testing, offline processing or
    future adapter work.

D. BUILD OPTIONS — FEATURE/API REDUCTION
----------------------------------------

1. Decoding and encoding
- MA_NO_DECODING disables decoding APIs.
- MA_NO_ENCODING disables encoding APIs.
- MA_NO_WAV disables the built-in WAV decoder and encoder.
- MA_NO_FLAC disables the built-in FLAC decoder.
- MA_NO_MP3 disables the built-in MP3 decoder.
- These options operate at different levels: general API families versus
  specific built-in formats.
- Engineering implications:
  - Decide supported media formats deliberately.
  - Do not disable MA_NO_WAV if we still need the built-in WAV encoder or
    decoder.
  - Do not confuse removal of a built-in format implementation with removal
    of all decoding/encoding APIs.
  - Review asset formats and any custom decoder requirements before
    reducing these features.

2. Device I/O
- MA_NO_DEVICE_IO disables playback and recording and removes ma_context and
  ma_device APIs.
- The manual describes this as useful when miniaudio is used only for data
  conversion and/or decoding.
- Engineering implication:
  - This option is incompatible with using miniaudio as our physical device
    backend. Do not enable it for a build that needs playback or capture.

3. Resource Manager
- MA_NO_RESOURCE_MANAGER disables the Resource Manager.
- When used with the Engine, the manual says it also disables:
    ma_sound_init_from_file()
    ma_sound_init_from_file_w()
    ma_sound_init_copy()
    ma_engine_play_sound_ex()
    ma_engine_play_sound()
- The remaining way to initialize a ma_sound is from a data source.
- Engineering implications:
  - Disabling the Resource Manager does not mean that every possible ma_sound
    use disappears; data-source-based initialization remains documented.
  - This may be relevant if we later choose to own asset loading and lifetime
    management ourselves.
  - The cost/benefit cannot be decided until Sections 4, 5 and 6 have been
    reviewed.

4. Node Graph and Engine
- MA_NO_NODE_GRAPH disables the Node Graph API and also disables the Engine,
  because the Engine depends on the Node Graph.
- MA_NO_ENGINE disables the Engine API.
- Engineering implications:
  - MA_NO_NODE_GRAPH is a broader reduction than MA_NO_ENGINE.
  - If we want miniaudio's engine but not its node graph, the documented
    dependency means that combination is not available.
  - If we want only the low-level device API, disabling the high-level
    graph/engine facilities is a possible build choice, but this must be
    decided after reviewing the relevant sections and architecture.

5. Threading
- MA_NO_THREADING disables miniaudio's ma_thread, ma_mutex, ma_semaphore
  and ma_event APIs.
- The manual says some API families require threading and therefore
  MA_NO_DEVICE_IO must also be set when MA_NO_THREADING is used.
- Engineering implication:
  - MA_NO_THREADING is not a valid shortcut for making a normal device-driven
    real-time audio engine single-threaded.
  - It is intended for limited uses such as data conversion, decoding and/or
    encoding where the dependent threaded API families are not needed.
  - Do not combine MA_NO_THREADING with our expected device-I/O configuration
    without contradicting the documented requirement.

6. Generation and SIMD switches
- MA_NO_GENERATION disables waveform and noise generation APIs, including
  ma_waveform and ma_noise.
- MA_NO_SSE2 disables SSE2 optimizations.
- MA_NO_AVX2 disables AVX2 optimizations.
- MA_NO_NEON disables NEON optimizations.
- Engineering implications:
  - Keep waveform/noise generation only if useful to our planned sound
    generation or procedural audio features.
  - SIMD disable switches can be useful for diagnosis, portability and
    comparison builds; they are not automatically performance improvements.
  - Match the selected SIMD implementation to each architecture's baseline.

E. BUILD OPTIONS — PLATFORM, THREAD AND API CUSTOMIZATION
---------------------------------------------------------

1. Runtime linking
- MA_NO_RUNTIME_LINKING disables runtime linking.
- The manual identifies it as useful for Apple notarization and for targets
  that do not permit runtime linking through dlopen().
- The manual includes an additional caveat: on Linux, enabling this option
  may cause compilation errors when combined with -std=c89 or -std=c99 due
  to conflicts involving timespec and timeval.
- Engineering implications:
  - Treat runtime-linking policy as a platform-specific decision.
  - Do not define MA_NO_RUNTIME_LINKING globally without reviewing Linux
    compiler-mode consequences.
  - Use target-specific build definitions and test the exact compiler,
    libc and SDK combinations.

2. Fixed-width integer types
- MA_USE_STDINT forces use of stdint.h for sized integer types.
- The manual explicitly says to pass this option as a compiler flag and NOT
  to #define it before miniaudio.c.
- Engineering implication:
  - Preserve this unusual documented requirement exactly; do not move it
    into an ordinary header define without verifying the implementation.
  - Confirm which target/compiler combinations actually need it.

3. Debug output
- MA_DEBUG_OUTPUT enables printf() output for debug-level logs
  (MA_LOG_LEVEL_DEBUG).
- Engineering implications:
  - Keep noisy debug output out of performance-sensitive release builds
    unless intentionally required.
  - Review the library logging configuration and callback behavior before
    adopting this macro as the project's logging strategy.

4. Windows COM initialization
- MA_COINIT_VALUE is Windows-only and controls the value passed to internal
  CoInitializeEx() calls.
- Its documented default is COINIT_MULTITHREADED.
- Engineering implication:
  - Only override this after reviewing how our application and other
    Windows components initialize COM and which thread owns each operation.

5. UWP path selection
- MA_FORCE_UWP is Windows-only and affects only WASAPI.
- It forces the UWP code path rather than the normal desktop path.
- The manual says this is normally auto-detected and is rarely needed except
  for debugging.
- Engineering implication:
  - Keep this out of normal desktop configuration unless a concrete UWP
    requirement or diagnostic case demands it.

6. Internal thread hooks and stack size
- MA_ON_THREAD_ENTRY inserts code executed as the first operation in a
  miniaudio-managed thread entry point.
- MA_ON_THREAD_EXIT inserts code executed immediately before that thread
  entry point exits.
- MA_THREAD_DEFAULT_STACK_SIZE changes the default stack size used by
  miniaudio-managed threads.
- Engineering implications:
  - These are global implementation-level customization points, not
    per-thread runtime callbacks.
  - Inspect their exact expansion and thread creation paths before using
    them for diagnostics, naming, profiling or stack tuning.
  - Do not assume a custom stack size is safe for every backend/platform.

7. Public API decoration
- MA_API controls how public APIs are decorated; the default is extern.
- Engineering implication:
  - This may matter for symbol visibility, DLL/export decoration or a custom
    library integration, but the exact platform macros and resulting ABI
    must be checked before overriding it.

F. IMPORTANT DISTINCTIONS AND WARNINGS
--------------------------------------

1. This manual section documents C preprocessor build macros. It does not
   mean the CMake cache options have identical names or that defining a
   CMake option automatically creates the corresponding macro in every
   target. Inspect the repository's actual CMakeLists.txt and generated
   compile definitions when designing our presets.

2. The implementation is compiled in a translation unit that defines
   MINIAUDIO_IMPLEMENTATION (in our supplied miniaudio.c). Build-affecting
   definitions must be applied consistently to the implementation build.
   Where public declarations depend on the same configuration, ensure the
   application translation units see a compatible configuration as well.
   Verify this against miniaudio's actual preprocessor structure before
   finalizing the build system.

3. Do not interpret "works out of the box" as "identical build settings for
   every OS". Objective-C compilation, Apple frameworks, Linux system
   libraries, Android API/backend differences, Emscripten flags and optional
   atomic linkage all require target-aware configuration.

4. Do not enable every optimization or disable every feature preemptively.
   First identify the features our audio architecture actually uses, then
   create a reproducible per-platform configuration and measure its result.

G. FOLLOW-UP VERIFICATION ITEMS
--------------------------------

1. Compare every documented platform linker requirement against our
   CMakeLists.txt and the actual generated link commands for Windows,
   Linux, macOS, iOS and Android.
2. Verify the iOS Objective-C compilation requirement with the exact source
   file and Apple SDK configuration; account for iPadOS through the iOS
   toolchain unless later evidence indicates a separate path.
3. Verify Apple runtime linking and notarization behavior using the
   intended distribution/signing model; do not add entitlements without
   review.
4. Verify Android AAudio/OpenSL|ES selection for the intended minimum API
   level and test the OpenSL|ES runtime-linking fallback if that old path
   remains in scope.
5. Inspect how miniaudio selects and orders default backends, and whether
   compile-time whitelisting preserves the desired fallback order.
6. Compare CMake option names and target_compile_definitions against the
   MA_* macros documented here.
7. Verify where build definitions must be visible: implementation
   translation unit, application translation units and any library target.
8. Test conditional -latomic linkage only on affected toolchains/architectures.
9. Validate SIMD flags against the minimum CPU/architecture supported by
   each produced binary.
10. Decide which API families can be disabled only after reviewing the
    Data Sources, Engine, Resource Management, Decoding, Encoding and
    Data Conversion sections.
11. Record Emscripten and BSD as non-primary portability references unless
    the project's platform scope changes.

Section 2 conclusion:
- miniaudio's normal implementation is designed to be easy to integrate and
  does not generally require downloaded third-party dependencies, but its
  system link requirements and compilation mode still vary by platform.
- Static linking is the upstream recommendation because cross-release ABI
  compatibility is not guaranteed.
- Backend selection and feature reduction are controlled by compile-time
  options; they should be configured deliberately per target platform.
- MA_NO_DEVICE_IO and MA_NO_THREADING have significant architectural
  consequences, and MA_NO_THREADING requires MA_NO_DEVICE_IO according to
  this manual.
- Apple Objective-C/framework requirements, Android backend differences,
  Linux linker requirements, runtime linking and architecture-specific SIMD
  choices must be reflected in target-specific build configurations.
- Section 2 is REVIEWED at the documentation level. Actual CMake mapping,
  compile commands and per-platform builds remain to be verified. No source
  code or build configuration was modified during this review.

======================================================================
SECTION 3 REVIEW — DEFINITIONS
======================================================================

Source:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Upstream source: https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L720-L770
- Reviewed documentation ranges:
  - 3. Definitions: approximately lines 720-724
  - 3.1 Sample: approximately lines 726-729
  - 3.2 Frame / PCM Frame: approximately lines 731-737
  - 3.3 Channel: approximately lines 739-746
  - 3.4 Sample Rate: approximately lines 748-751
  - 3.5 Formats: approximately lines 753-769

Review status:
- Documentation review: REVIEWED.
- Implementation trace and format-conversion behavior: NOT STARTED; these
  belong to the relevant implementation and later conversion sections.
- This entry records the maintainer's terminology and derived arithmetic.
  It does not add assumptions about compressed codecs or speaker layouts
  beyond what the manual states.

A. SECTION 3 — WHY THESE DEFINITIONS MATTER
-------------------------------------------
- The maintainer explicitly says audio terminology is often ambiguous and
  that this section defines how miniaudio uses its terms.
- The definitions below must be used consistently when reading subsequent
  API documentation, calculating buffer lengths, handling PCM data and
  interpreting decoder/converter interfaces.
- In particular, never use "sample", "frame" and "channel" interchangeably.

B. 3.1 — SAMPLE
---------------
- A sample is one individual unit/value of audio data.
- For ma_format_f32, one sample is one 32-bit floating-point number.
- A sample is not necessarily a complete multichannel time instant.
- Example:
  - A single left-channel value in a stereo PCM stream is one sample.
  - The matching right-channel value is another sample.
  - Together, those two samples make one stereo frame.
- Engineering implications:
  - When a function takes a sample count, do not automatically pass a
    frame count.
  - When calculating memory sizes, multiply frame count by channel count
    before multiplying by bytes per sample for interleaved PCM.
  - Use names such as sample_count, frame_count and channel_count rather
    than an ambiguous variable called count.

C. 3.2 — FRAME / PCM FRAME
--------------------------
- A frame is a group of samples whose count equals the number of channels.
- Examples explicitly given by the manual:
  - Mono: 1 sample per frame.
  - Stereo: 2 samples per frame.
  - 5.1: 6 samples per frame.
- "Frame" and "PCM frame" are synonyms in miniaudio.
- A PCM frame must not be confused with a compressed-data frame. If
  miniaudio refers to a compressed frame, such as a FLAC frame, the
  documentation explicitly qualifies it as a FLAC frame.
- Engineering implications:
  - Device callbacks and many PCM APIs count frames, not scalar samples.
  - A frame represents one time position across all channels in the stream.
  - Frame count is therefore the natural unit for PCM durations and buffer
    processing.
  - Do not apply PCM frame arithmetic to compressed packets/frames without
    consulting the decoder/container format semantics.

D. 3.3 — CHANNEL
----------------
- In miniaudio terminology, a channel is a monaural audio stream emitted by
  one individual speaker in a speaker system, or received from one
  individual microphone in a microphone system.
- Stereo has two channels (left and right).
- The manual uses 5.1 as an example with six channels.
- The maintainer warns that some audio systems use "channel" to mean a
  complex stream mixed with other channels to produce a final mix. That is
  a different concept and must not be confused with miniaudio's definition.
- Engineering implications:
  - Keep PCM channel count separate from game audio categories, buses,
    tracks, sound groups, voices, sources and processing nodes.
  - "Music channel" or "SFX channel" in a game-design discussion must not be
    represented as a PCM channel count unless it truly represents a
    speaker/microphone stream.
  - Do not infer the meaning or ordering of surround channels from the
    channel count alone. Speaker positions, channel maps and channel
    conversion are treated elsewhere in the manual and must be reviewed
    separately.

E. 3.4 — SAMPLE RATE
--------------------
- miniaudio expresses sample rate in Hz.
- The sample rate is the number of PCM frames processed per second.
- Examples in the manual include 44100 Hz and 48000 Hz.
- Important distinction:
  - Mono at 48000 Hz = 48000 PCM frames per second and 48000 scalar samples
    per second.
  - Stereo at 48000 Hz = 48000 PCM frames per second and 96000 scalar
    samples per second.
  - The frame rate stays 48000 in both examples; channel count changes the
    number of scalar samples carried by each frame.
- Engineering implications:
  - Express PCM duration and time-to-frame conversion using the sample rate
    and frame count.
  - Do not multiply sample rate by channel count when calculating frames
    per second.
  - When calculating scalar samples per second, channel count is relevant.
  - Keep sample-rate conversion distinct from channel conversion; they
    change different properties of a PCM stream.

F. 3.5 — SAMPLE FORMATS
-----------------------
The manual lists five built-in sample formats and states that all are
native-endian:

1. ma_format_f32
   - 32-bit floating-point.
   - Documented nominal range: [-1, 1].
   - Storage size: 4 bytes per sample.

2. ma_format_s16
   - Signed 16-bit integer.
   - Documented integer range: [-32768, 32767].
   - Storage size: 2 bytes per sample.

3. ma_format_s24
   - Signed 24-bit integer, tightly packed.
   - Documented integer range: [-8388608, 8388607].
   - Storage size: 3 bytes per sample; do not assume it occupies a
     32-bit/4-byte slot.

4. ma_format_s32
   - Signed 32-bit integer.
   - Documented integer range: [-2147483648, 2147483647].
   - Storage size: 4 bytes per sample.

5. ma_format_u8
   - Unsigned 8-bit integer.
   - Documented integer range: [0, 255].
   - Storage size: 1 byte per sample.

- All formats use native byte order (endianness).
- Engineering implications:
  - The 24-bit format is tightly packed, so all byte-count and offset
    calculations must use 3 bytes per sample, not sizeof(int32_t).
  - Native-endian data is a host-memory representation. Do not treat a raw
    in-memory PCM buffer as a portable, canonical on-disk or network format
    without explicitly defining byte order and serialization.
  - Keep the logical sample format and its storage width explicit in
    conversion and buffer code.
  - The listed numeric ranges describe the formats. Do not assume that
    every processing stage clips or clamps to those ranges automatically;
    investigate the conversion and mixer implementation before relying on
    such behavior.
  - The manual's f32 range is documented as [-1, 1], but the exact policy
    for values outside this interval must be traced in the relevant
    processing/conversion paths.

G. DERIVED PCM SIZE AND RATE RULES
----------------------------------
The following formulas are derived directly from the definitions above
for ordinary interleaved PCM:

- Scalar sample count = PCM frame count * channel count.
- Bytes per PCM frame = channel count * bytes per sample.
- PCM buffer size in bytes = frame count * channel count * bytes per sample.
- Scalar samples per second = sample rate * channel count.
- Uncompressed PCM data rate in bytes/second =
  sample rate * channel count * bytes per sample.

Worked example:
- Format: ma_format_f32 (4 bytes/sample).
- Channels: stereo (2).
- Sample rate: 48000 Hz.
- One second contains 48000 PCM frames.
- Scalar sample count per second = 48000 * 2 = 96000 samples.
- Bytes per PCM frame = 2 * 4 = 8 bytes.
- One second of PCM data = 48000 * 8 = 384000 bytes.
- A 10 ms buffer at 48000 Hz contains 480 frames; at stereo f32 this is
  480 * 2 * 4 = 3840 bytes.

Important scope:
- These are calculations for raw, uncompressed PCM buffers using the
  indicated sample representation and interleaved channel layout.
- They are not compressed-file sizes, decoder packet sizes, total resource
  allocations or complete device-memory requirements; those may include
  additional metadata, buffering, alignment or backend overhead.
- For tightly packed s24, use 3 bytes per sample in the formulas.

H. FOLLOW-UP VERIFICATION ITEMS
-------------------------------
1. Trace ma_format_get_bytes_per_sample() or the corresponding implementation
   and verify the storage widths, especially tightly packed s24.
2. Review Section 10 (Data Conversion) for format conversion, clipping,
   dithering, channel conversion and resampling semantics.
3. Review channel maps and speaker/channel ordering; do not infer layout
   solely from a channel count such as 6.
4. Verify which public APIs consume PCM frames versus scalar samples or
   compressed data frames.
5. Trace duration/time conversion helpers and check rounding behavior when
   converting between milliseconds, frames and sample rates.
6. Confirm endian handling at file/container boundaries and avoid writing
   native-endian raw data as a portable format without serialization.
7. When defining our internal audio types, use separate strongly named
   fields/types for sample format, channel count, PCM frame count and sample
   rate.

Section 3 conclusion:
- Sample = one scalar audio value.
- Frame / PCM frame = one sample for each channel at a time position.
- Channel = an individual speaker/microphone audio stream in miniaudio's
  terminology, not a game audio bus or sound category.
- Sample rate = PCM frames per second, not scalar samples per second.
- The five listed formats are native-endian; s24 is tightly packed.
- These definitions provide the basis for correct PCM duration, frame,
  buffer-size and data-rate calculations.
- Section 3 is REVIEWED at the documentation level. The listed
  implementation/conversion checks remain open; no source code was modified.

======================================================================
SECTION 4 REVIEW — DATA SOURCES
======================================================================

Source:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Upstream source: https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L771-L1022
- Reviewed documentation ranges:
  - 4. Data Sources: approximately lines 771-937
  - 4.1 Custom Data Sources: approximately lines 939-1022

Review status:
- Documentation review: REVIEWED.
- Implementation trace of the generic data-source functions, ranges, looping,
  chaining and vtable dispatch: NOT STARTED.
- No source code has been changed.

A. SECTION 4 — THE DATA SOURCE ABSTRACTION
-----------------------------------------
- The maintainer defines a data source as an abstraction for retrieving audio
  data from some source.
- Examples explicitly named:
  - ma_decoder
  - ma_noise
  - ma_waveform
- ma_data_source is a generic interface for reading from a data source.
- Any object that implements this interface can be passed to the generic
  ma_data_source functions, with the documented exception that
  ma_data_source_init() and ma_data_source_uninit() are used by the custom
  data source itself.
- The abstraction therefore does not represent only a file or decoder. It
  can also represent generated audio or an application-defined source.
- Engineering implications for Carnivores Remastered:
  - Separate the identity/implementation of an audio source from consumers
    that read PCM frames from it.
  - Keep file decoding, procedural generation, memory-backed samples,
    streamed data and future game-specific sources behind a common source
    interface where appropriate.
  - The game's sound event/acoustic simulation should not assume that every
    sound begins as a file on disk.
  - Review source lifetime, concurrency and format contracts before plugging
    custom sources into the engine/mixer.

B. READING PCM FRAMES
---------------------

1. Generic read operation
- The documented generic read function is:
    ma_data_source_read_pcm_frames(pDataSource, pFramesOut,
                                   frameCount, pFramesRead)
- It reads PCM frames from the supplied source into the output buffer.
- pFramesRead is optional; NULL may be passed when the caller does not need
  the actual number of frames read.
- The function's frameCount is a count of PCM frames, not scalar samples.
- If the returned number of frames is smaller than requested, the manual
  says the end of the file/source has been reached.
- MA_AT_END is returned only when the number of frames read is zero.
- Important consequence:
  - A partial read can provide valid audio data while not yet returning
    MA_AT_END.
  - Consume/process the reported framesRead before treating the source as
    exhausted.
  - Do not discard a partial block merely because it is shorter than the
    requested frameCount.
- Engineering implications:
  - Every read loop must distinguish requested frames from actual frames
    read.
  - Handle zero frames, partial reads and error results as separate cases.
  - Test exact-boundary reads, short final reads and repeated reads after
    exhaustion.
  - Confirm the exact relationship between MA_SUCCESS and MA_AT_END in the
    implementation; follow the documented guarantee that MA_AT_END is only
    returned when zero frames were read.

2. Generic interface interoperability
- Any object implementing the data-source interface can be passed to
  ma_data_source_read_pcm_frames() and the other generic data-source
  functions.
- The manual demonstrates passing a ma_decoder directly as the source.
- This means callers do not need a separate read API for every source type.
- Engineering implication:
  - Prefer generic source-consuming code over code that depends directly on
    a specific decoder type, when the required features are supported by
    the generic interface.

3. Seeking forward and seeking to a position
- The manual says NULL may be supplied as pFramesOut to read/seek forward
  without retaining output data.
- ma_data_source_seek_pcm_frames() is also identified as an alternative for
  seeking forward.
- ma_data_source_seek_to_pcm_frame() seeks to a specified PCM frame index.
- Engineering implications:
  - Distinguish advancing/consuming source time from repositioning to an
    absolute PCM-frame position.
  - Verify the exact semantics, cost and support of each path in the
    implementation; not all source types necessarily support seeking.

C. LENGTH, CURSOR AND FORMAT QUERIES
------------------------------------

1. Source length
- ma_data_source_get_length_in_pcm_frames() retrieves total length in PCM
  frames when the source can provide one.
- Some sources have no meaningful finite length, such as noise and
  waveforms.
- Some decoder-backed sources may be unable to determine a length.
- A source with an underlying stream of undefined length, such as internet
  radio or a broadcast, may cause the length query to never return.
- Engineering implications:
  - Do not require every source to have a known duration.
  - Represent unknown/indefinite length explicitly; do not silently treat
    zero as a proven empty file.
  - Avoid synchronous length queries on sources that may depend on
    unbounded streams.
  - Do not call a potentially blocking length query from a real-time audio
    callback.
  - Review timeout/cancellation and streaming behavior before supporting
    network or broadcast sources.

2. Current cursor
- ma_data_source_get_cursor_in_pcm_frames() retrieves the current position
  in PCM frames.
- Engineering implication:
  - Treat the cursor as a position in decoded PCM time, not a byte offset
    into a compressed file.
  - Verify whether cursor positions are relative to the full source or to a
    selected range; the later range rules say range-related positions are
    relative to the range start.

3. Output data format
- ma_data_source_get_data_format() can retrieve:
  - sample format;
  - channel count;
  - sample rate;
  - channel map.
- Each output parameter that is not needed may be passed as NULL.
- The channel map output includes a caller-supplied capacity.
- Engineering implications:
  - Query and validate source format before consuming data into a mixer or
    converter.
  - Do not infer sample rate, channel count or channel ordering from the
    file extension or source type.
  - Respect the capacity passed for the channel map.
  - A custom source must report the same format that its read callback
    actually emits.

D. SOURCE RANGES AND LOOP POINTS
--------------------------------

1. Ranges
- ma_data_source_set_range_in_pcm_frames() limits playback/reading to a
  specified region of the underlying source.
- The manual gives a sound-bank example: multiple sounds may be stored in
  one file, and a range selects one sub-sound.
- Once a range is active, positions such as the cursor and loop points are
  relative to the beginning of the range.
- Setting a range resets any previously defined loop point.
- Engineering implications:
  - A single underlying asset can potentially expose several logical
    sub-sounds without duplicating the entire asset.
  - Keep source-global offsets distinct from range-relative playback
    positions.
  - When a range changes, re-establish a custom loop point if the desired
    behavior requires one.
  - The exact end-boundary convention and validation of rangeBegin/rangeEnd
    must be checked in the implementation; do not assume inclusive or
    exclusive semantics from the introduction alone.

2. Loop points and default loop behavior
- ma_data_source_set_loop_point_in_pcm_frames() defines a custom loop region.
- The loop point is relative to the current range.
- The manual states that data sources loop after reaching the end by default.
- This is an important documented behavior and must not be confused with
  assumptions about other object types or with a game's own one-shot policy.
- Engineering implications:
  - Explicitly decide whether each source should loop or be treated as a
    one-shot at the higher-level voice/playback layer.
  - Verify the default loop state and how it interacts with range boundaries
    and chained sources in the implementation.
  - Do not rely on implicit defaults where one-shot sound behavior matters.
  - Inspect exact loop-point boundary behavior and seeking interaction.

E. DATA SOURCE CHAINING
-----------------------

1. Sequential sources
- ma_data_source_set_next() links a source to another source.
- The manual demonstrates linking decoder1 to decoder2.
- Consumers should read from the top-level source in the chain.
- When the first source reaches its end, the next source starts; the manual
  describes this as a seamless transition without gaps.
- Engineering implications:
  - Chaining may be useful for sequential audio segments and continuous
    playback assembled from multiple source objects.
  - Consumers should hold/read from the head of the chain rather than
    independently advancing each linked source.
  - Confirm that chained sources have compatible formats/channel maps or
    understand how the implementation handles format differences. The
    introduction does not specify conversion between chained sources.
  - Confirm the ownership/lifetime requirements for every linked source;
    do not destroy a source while a chain may still reference it.

2. Looping a chain
- With looping enabled, only the currently active data source is looped.
- The manual demonstrates looping the entire chain by linking the last
  source back to the first.
- Engineering implications:
  - Per-source looping and whole-chain repetition are distinct behaviors.
  - A cyclic chain must be constructed deliberately.
  - Verify cycle handling, chain teardown and prevention of accidental
    infinite/corrupt link structures in the implementation.

3. Thread safety
- The manual explicitly says setting up chaining is not thread safe.
- Dynamically changing chain links while the audio thread is reading may
  therefore be unsafe.
- Engineering implications:
  - Build or modify chain topology only when concurrent reading is stopped
    or when a separately verified synchronization strategy is used.
  - Do not mutate chain links directly from gameplay code while the audio
    callback may traverse them.
  - Review the Node Graph and thread-safety sections for broader real-time
    coordination patterns, but do not assume those automatically make
    data-source chaining safe.

4. Multiple simultaneous instances
- The maintainer explicitly warns against reusing one data source for
  multiple simultaneous playbacks by repeatedly calling
  ma_decoder_seek_to_pcm_frame().
- Depending on source type, this may be extremely inefficient and can cause
  glitches due to subtle changes in internal filter state.
- The recommended approach is to initialize multiple data sources, one for
  each playback instance.
- Engineering implications:
  - Separate shared asset/resource identity from per-voice source/decoder
    state.
  - A single compressed decoder object should not be treated as a freely
    seekable shared source for multiple concurrent voices.
  - A future asset cache may share immutable encoded data or decoded sample
    storage while creating independent playback cursors/decoder states.
  - Review Resource Manager behavior later before deciding how source
    instances should share underlying memory or file data.

F. 4.1 — CUSTOM DATA SOURCES
----------------------------

1. Required object layout
- A custom data source is implemented by providing the functions in
  ma_data_source_vtable.
- The custom object's first member must be ma_data_source_base.
- Example shape from the manual:
    struct my_data_source
    {
        ma_data_source_base base;
        ...
    };
- Engineering implications:
  - Preserve the base as the first member exactly as documented.
  - Do not insert another member before it or wrap it in a different layout
    that changes this requirement.
  - The rest of the structure may hold application-specific state, such as
    a cursor, buffer reference, decoder state, generator parameters or
    stream handle, subject to verified lifetime/threading rules.

2. Vtable operations shown in the manual
- read:
  - Reads PCM frames.
  - Must output data in the same format reported by the custom source's
    get_data_format operation.
- seek:
  - Moves to a specified PCM frame.
  - If seeking is unsupported, return MA_NOT_IMPLEMENTED.
- get_data_format:
  - Reports the source format.
  - The example receives format, channel count, sample rate, channel map
    and channel-map capacity.
- get_cursor:
  - Reports current position.
  - If no cursor concept exists, return MA_NOT_IMPLEMENTED and set *pCursor
    to 0.
- get_length:
  - Reports length in PCM frames.
  - If no length exists or it is unknown, return MA_NOT_IMPLEMENTED and set
    *pLength to 0.
- Engineering implications:
  - Implement only honest capabilities: do not fake seek support, a finite
    length or a meaningful cursor when the source cannot provide one.
  - Return MA_NOT_IMPLEMENTED for unsupported operations as shown.
  - Ensure read output, data-format reporting and channel-map capacity agree.
  - Handle partial reads and end-of-source semantics consistently with the
    generic data-source contract.

3. Custom source initialization
- The custom source's initialization routine must:
  - initialize a ma_data_source_config using ma_data_source_config_init();
  - assign the custom vtable to baseConfig.vtable;
  - call ma_data_source_init() with the config and the base member;
  - then initialize the custom source's own state.
- If base initialization fails, return the error.
- The example returns MA_SUCCESS after custom state initialization.
- Engineering implications:
  - Follow config/init discipline for the base interface.
  - Define failure cleanup for custom state initialization; if custom
    initialization fails after the base is initialized, uninitialize the
    base before returning. The example is illustrative and does not show
    every partial-failure path.
  - Keep the custom source object at a stable address for its lifetime,
    consistent with Section 1's transparent-structure rule.

4. Custom source uninitialization
- The custom source's uninit routine first releases its own custom resources,
  then calls ma_data_source_uninit(&pMyDataSource->base).
- The manual explicitly states that ma_data_source_init() and
  ma_data_source_uninit() are never called directly outside the custom data
  source; the custom source calls them from its own init/uninit functions.
- Engineering implications:
  - Expose a type-specific init/uninit pair for each custom source type.
  - Call the generic base init/uninit internally, not from consumers.
  - Ensure all source-specific resources and dependent operations are
    finished before destroying the base object.
  - Keep destruction order explicit for sources that are chained or
    referenced by other audio objects.

G. POTENTIAL APPLICATIONS IN CARNIVORES REMASTERED
--------------------------------------------------

The data-source abstraction could be useful for several future source types.
These are architectural possibilities, not claims that miniaudio already
implements them:

- File-backed sources for existing game audio assets.
- Memory-backed sources for packed resources or sound-bank segments.
- Procedural waveform/noise sources for generated test or in-game audio.
- Custom sources for decoded/streamed assets managed by our own resource
  system.
- Sources for synthesized environmental/creature sounds if the generation
  system produces PCM frames.
- Composite/sequential sources for ordered audio segments, subject to the
  format, lifetime and thread-safety checks above.

The acoustic simulation itself remains separate. A data source supplies PCM
audio; it does not by itself model propagation through terrain, obstruction,
distance, environmental transmission, hearing sensitivity or AI reactions.

H. FOLLOW-UP IMPLEMENTATION VERIFICATION
-----------------------------------------

1. Inspect the exact ma_data_source_vtable definition and verify callback
   signatures, member order and any optional callbacks.
2. Trace ma_data_source_read_pcm_frames() to verify partial reads, result
   codes and MA_AT_END behavior.
3. Verify default looping behavior, loop points, range reset behavior and
   exact range boundary conventions.
4. Determine whether cursor and loop positions are range-relative in every
   relevant function, not merely in the documented examples.
5. Trace behavior for unknown/indefinite source lengths and determine which
   operations may block.
6. Verify chained source format compatibility, transition behavior, pointer
   ownership, cyclic chains and teardown.
7. Confirm which operations are safe concurrently with reads; chaining is
   explicitly documented as not thread safe to modify during reading.
8. Test partial reads, empty sources, exact-end reads and unsupported
   seek/length/cursor cases in custom sources.
9. Check error cleanup when custom state initialization fails after
   ma_data_source_init() succeeds.
10. Review how decoders, resource-manager data buffers and node graph
    consumers use the generic source interface in later sections.
11. Compare multiple independent source instances with any proposed shared
    asset-cache strategy; do not share mutable decoder/cursor/filter state
    across concurrent voices.

Section 4 conclusion:
- Data Source is a general PCM-producing interface, not merely a file reader.
- It unifies decoders, generated sources and custom application-defined
  sources behind common read/seek/format/cursor/length operations.
- PCM frame semantics apply to all positions, lengths and read counts.
- Partial reads must be consumed; MA_AT_END is documented only for a zero
  frame read.
- Unknown length is a valid source condition and may make a length query
  block indefinitely for unbounded streams.
- Range, loop and chain operations have relative-position and thread-safety
  rules that must be observed.
- Concurrent playbacks need independent source/decoder instances rather
  than repeatedly seeking one shared stateful decoder.
- Custom sources must embed ma_data_source_base as their first member and
  own the base init/uninit calls.
- Section 4 is REVIEWED at the documentation level. Implementation
  verification remains open; no source code was modified.

======================================================================
SECTION 5 REVIEW — ENGINE
======================================================================

Source:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Upstream source: https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L1023-L1524
- Reviewed documentation range:
  - 5. Engine: approximately lines 1023-1524

Review status:
- Documentation review: REVIEWED.
- Implementation trace of engine/device/resource-manager ownership,
  sound initialization flags, spatialization, timing, callbacks and internal
  graph behavior: NOT STARTED.
- No library source or project build configuration was modified.

A. ENGINE ROLE AND INTERNAL COMPOSITION
---------------------------------------
- ma_engine is the high-level API for managing and mixing sounds and
  processing effects.
- It encapsulates:
  - a Resource Manager;
  - a Node Graph.
- ma_sound objects represent sound instances.
- ma_sound_group objects represent mixing groups.
- Both ma_sound and ma_sound_group are nodes in the engine's node graph.
- The engine normally initializes a device internally, but it can also:
  - use a device initialized and owned by the application;
  - operate without a device.
- Engineering implications:
  - ma_engine is a complete high-level subsystem with device, resource and
    graph relationships, not merely a convenient playback function.
  - Decide separately whether to reuse its graph/mixing logic, its resource
    manager, its device integration or only selected parts.
  - Preserve the conceptual boundaries between device I/O, resource
    management, PCM production, graph processing and game-level sound
    simulation.
  - The engine's built-in spatialization and playback controls are not
    equivalent to the full acoustic-world simulation planned for Carnivores
    Remastered.

B. THREE DEVICE CONFIGURATION MODES
----------------------------------

1. Engine creates the playback device
- ma_engine_init(NULL, &engine) uses the default configuration.
- The documented default path initializes a playback device using the
  operating system's default playback device.
- This is the simplest configuration for ordinary playback.
- The broader ownership/cleanup behavior must still be checked in the
  implementation before using it inside a more complex engine lifecycle.

2. Application supplies a pre-initialized device
- The application can initialize a ma_device itself and set
  engineConfig.pDevice to its address before ma_engine_init().
- The device's data callback is controlled by the application.
- The application must call ma_engine_read_pcm_frames() from that callback
  to request processed frames from the engine.
- Example callback behavior:
    ma_engine_read_pcm_frames(&g_Engine, pOutput, frameCount, NULL);
- Engineering implications:
  - This mode permits us to retain control over device creation,
    enumeration and platform/backend selection while using the engine as
    the PCM processing/mixing source.
  - Keep the device callback small and real-time safe.
  - Do not assume the engine will fill the externally supplied device's
    output unless the application callback explicitly reads from it.
  - Verify who starts/stops the supplied device, who owns its storage, and
    whether engine uninitialization touches it. The introductory paragraph
    does not fully specify those ownership details.
  - Ensure the engine's expected channels/sample rate/format are compatible
    with the device callback's buffers; trace the exact negotiation and
    conversion behavior before implementing this mode.

3. Engine without a device
- Set engineConfig.noDevice = MA_TRUE to initialize without a device.
- When no device is attached, the application must explicitly set:
  - engineConfig.channels;
  - engineConfig.sampleRate.
- Without a device, miniaudio cannot infer these properties from a device.
- Audio processing/output is performed by calling
  ma_engine_read_pcm_frames().
- The manual identifies two uses:
  - offline processing;
  - using another audio system for playback, with SDL given as an example.
- Attempting to start or stop an engine with no associated device returns
  MA_INVALID_OPERATION.
- Engineering implications:
  - This mode cleanly separates the engine's PCM generation/mixing from the
    actual audio device backend.
  - It is a promising architecture for evaluating a platform-backend adapter
    or alternate output APIs.
  - It also permits deterministic/offline render workflows, provided the
    source and graph operations are otherwise controlled.
  - Do not call ma_engine_start()/ma_engine_stop() in no-device mode.
  - Explicitly define the engine output format, channel count and sample
    rate when creating a device-less instance.
  - Do not confuse "no device" with "no audio processing"; the engine still
    produces frames when read.

C. MULTIPLE ENGINES AND SHARED RESOURCE MANAGER
-----------------------------------------------
- The engine initializes a Resource Manager internally by default.
- An already initialized Resource Manager can be assigned through
  engineConfig.pResourceManager.
- The manual demonstrates two engines sharing the same Resource Manager.
- The stated benefit is avoiding duplicate loading of the same file into
  memory across engine instances.
- The use case given is a local multiplayer game in which each player may
  use a separate playback device/headphone set.
- If each engine has an independent Resource Manager, shared files may be
  loaded twice; a shared manager can load them once.
- The manual's sample initializes two engines but does not check their
  individual initialization return values. Production code must check every
  initialization result and unwind already-created objects on failure.
- Engineering implications:
  - Shared resource storage and independent playback/output paths are
    distinct concepts.
  - This model may be relevant to local multiplayer or multiple audio
    outputs, but we must determine whether the game's audio simulation
    should truly use multiple independent engines or a single world mixer
    with multiple output endpoints.
  - Verify thread safety and concurrent use of a shared Resource Manager in
    Section 6 and the implementation before relying on this arrangement.
  - Verify ownership: whether a supplied Resource Manager must outlive all
    engines using it, and whether ma_engine_uninit() leaves caller-owned
    managers intact. Do not infer this from the sample alone.
  - Verify whether shared manager resource identity is based on canonical
    paths, hashes or other metadata before using it as our asset-cache key.

D. ENGINE START/STOP AND MASTER VOLUME
--------------------------------------
- The engine is started automatically by default.
- engineConfig.noAutoStart = MA_TRUE suppresses automatic start; the
  application can then call ma_engine_start() manually.
- ma_engine_stop() stops an engine associated with a device.
- Starting/stopping is meaningful only when an engine has a device.
- Calling start/stop without a device returns MA_INVALID_OPERATION.
- Master volume is controlled through ma_engine_set_volume().
- The volume is linear:
  - 0 produces silence;
  - values greater than 1 amplify the signal.
- ma_volume_db_to_linear() can be used when the caller's control is in dB.
- Engineering implications:
  - Separate device lifecycle from engine graph processing in our own
    lifecycle model.
  - Do not expose engine start/stop as if they were universally valid
    operations on a device-less renderer.
  - A linear volume parameter is not the same representation as a decibel
    setting; convert deliberately.
  - Values above 1 imply headroom/clipping considerations later in the
    processing/output path. Verify where clipping occurs rather than
    assuming the engine clamps master volume to 1.

E. LISTENERS AND COORDINATE SYSTEM
----------------------------------

1. Multiple listeners
- engineConfig.listenerCount configures the listener count.
- The maximum is MA_ENGINE_MAX_LISTENERS.
- By default, a spatialized sound is evaluated relative to the closest
  listener.
- A sound can instead be pinned to one specific listener with
  ma_sound_set_pinned_listener_index().
- Listener indices are zero-based and valid from 0 to listenerCount - 1.
- The meaning of each index is caller-defined.
- Engineering implications:
  - Listener identity and player identity are game-level mapping decisions.
  - Explicitly map listener indices to players/cameras/audio viewpoints.
  - Validate listener indices against the configured listener count.
  - Closest-listener behavior is a built-in default, not necessarily the
    desired gameplay rule for every sound.

2. Listener properties
- Listeners have:
  - position;
  - direction/forward vector;
  - cone;
  - velocity for Doppler.
- Position, direction and velocity are specified in absolute coordinates.
- The listener's up vector defaults to +Y.
- It can be set with ma_engine_listener_set_world_up().
- Listener cone attenuation is controlled with:
  ma_engine_listener_set_cone(innerAngleInRadians,
                               outerAngleInRadians, outerGain).
- Inside the inner cone: no directional attenuation.
- Outside the outer cone: attenuation reaches outerGain.
- Between the two cones: attenuation is interpolated from 1 to outerGain.

3. Coordinate-system convention
- The engine uses the OpenGL coordinate convention:
  - positive X points right;
  - positive Y points up;
  - negative Z points forward.
- Engineering implications:
  - Establish one canonical world-coordinate convention for Carnivores
    Remastered and write explicit conversion functions at subsystem
    boundaries if the game's coordinates differ.
  - Verify handedness, forward axis, up axis, vector normalization and
    angular units when integrating positions/directions/cones.
  - The manual specifies cone angles in radians.
  - The listener's default up direction (+Y) must be reconciled with the
    game's coordinate system; do not assume the original game's axes match.
  - Multiple listeners and sound pinning may support split-screen or
    local-multiplayer output scenarios, but listener behavior must be tested.

F. SOUND INSTANCE CREATION AND NODE USE
---------------------------------------

1. Fire-and-forget playback
- ma_engine_play_sound() is the simplest and least flexible playback method.
- The engine internally manages the ma_sound object.
- Once playback finishes, the internal sound is put up for recycling.
- Engineering implication:
  - This API is convenient for transient effects but does not provide the
    same explicit lifecycle/control as an application-owned ma_sound.
  - Do not rely on it when the game needs a persistent voice handle,
    independent scheduling, advanced spatial control or explicit teardown.

2. Explicit ma_sound objects
- ma_sound_init_from_file() creates an explicit sound instance.
- ma_sound_uninit() is required when the object is no longer needed.
- Each ma_sound object represents one playback instance.
- Simultaneous playback of the same underlying sound requires separate
  ma_sound objects.
- If the Resource Manager is disabled, ma_sound_init_from_file() is
  unavailable and the source must instead be initialized through
  ma_sound_init_from_data_source().
- Engineering implications:
  - Separate a shared asset/resource from each playback voice.
  - A sound asset may be referenced by many independent sound instances,
    but each instance has its own playback state.
  - Keep resource ownership and voice ownership distinct.

3. ma_sound_init_ex() and source-less sounds
- ma_sound_init_ex() is the most configurable initialization route shown.
- It uses ma_sound_config_init() and supports configuration including:
  - file path;
  - data source;
  - initial node attachment;
  - input bus index;
  - input channel count;
  - output channel count.
- channelsOut = 0 means use the engine's native channel count.
- The manual demonstrates initialization with neither a file path nor a data
  source. This is valid: the resulting sound acts as a node in the middle
  of the node graph.
- Other sounds can be connected to it; it can function like a sound group.
- The manual says this is exactly the role of ma_sound_group.
- Engineering implications:
  - A ma_sound-like node need not always represent a file-backed playback
    voice; the API can also represent a processing/routing node.
  - This supports the conceptual separation between source nodes, grouping
    nodes and effect/routing nodes.
  - Inspect exact input/output bus semantics and channel conversion when
    reviewing Section 7.
  - Do not conflate a source-less node with a silent/empty sound resource.

G. LOADING, DECODING AND STREAMING MODES
---------------------------------------

1. Default load behavior
- With no loading flags, the sound is fully loaded into memory in the same
  format in which it is stored on the file system.
- The Resource Manager allocates a memory block and loads the file into it.
- Audio data is decoded dynamically during reading/mixing.
- The manual warns that this on-the-fly decode may be too expensive on the
  audio thread.
- Engineering implications:
  - "Loaded into memory" does not mean "decoded into PCM".
  - Encoded asset storage and decoded PCM storage are separate resource
    states.
  - Measure the decode cost of each supported codec and avoid unexpected
    decode work on the real-time audio path.
  - This default may be suitable for some assets, but it must not be assumed
    to be optimal for every game sound.

2. MA_SOUND_FLAG_DECODE
- This flag decodes the sound before storing/using it in the in-memory path.
- The maintainer presents this as a way to pay decoding cost earlier and
  reduce processing on the audio thread.
- Engineering implications:
  - Pre-decoding moves CPU cost and memory use toward the loading stage.
  - Decide per asset class whether memory cost or playback-time decode cost
    is more important.
  - Inspect how decoded buffers are allocated, retained and shared in
    Section 6.

3. MA_SOUND_FLAG_ASYNC and fences
- By default, ma_sound_init_*() loads synchronously and does not return
  until the sound is fully loaded.
- MA_SOUND_FLAG_ASYNC allows initialization to return quickly while loading
  continues.
- The sound will not output until some audio data is available.
- When MA_SOUND_FLAG_DECODE is also specified, playback may begin once some
  audio has been decoded, before the complete sound has finished decoding.
- A ma_fence can be supplied to track asynchronous completion.
- The manual describes a fence as a synchronization object that blocks
  while its internal counter has not yet reached zero.
- ma_fence_init(), passing the fence to asynchronous initialization calls,
  and ma_fence_wait() are shown as the basic workflow.
- Engineering implications:
  - Loading completion and playback readiness are not necessarily the same
    event.
  - A sound may be initialized but not yet have data available to output.
  - Do not wait on a fence from an audio callback or other real-time path.
  - The control/loading side can use fences where a blocking wait is
    appropriate.
  - Check every asynchronous initialization result and define cleanup for
    partial failure; the manual's short loop is illustrative.
  - Verify fence counter behavior when multiple jobs are submitted and when
    one or more loads fail in Section 6.

4. MA_SOUND_FLAG_STREAM
- Streaming avoids loading the entire sound into memory.
- The manual says two seconds worth of audio data is stored in memory for
  the streaming path.
- Streaming is described as useful for long music tracks.
- The maintainer says it should work, but is inefficient for short sounds.
- The Resource Manager reference-counting behavior described for files is
  explicitly not used for streams.
- Engineering implications:
  - Consider streaming for long music/ambience assets where full decoded or
    encoded file storage is costly.
  - Prefer in-memory loading for short frequently triggered effects unless
    later measurements show otherwise.
  - The two-second amount is a documented behavior for this version, not a
    universal fixed requirement for our own streaming implementation.
  - Streaming needs separate lifetime, buffering and resource-sharing
    analysis; do not assume file-backed cached sounds and streams follow
    identical rules.
  - Inspect stream refill jobs, underrun handling and thread interactions
    in Section 6.

H. RESOURCE MANAGER FILE REFERENCE COUNTING AND IDENTITY
-------------------------------------------------------

- When loading from a file path, the engine/Resource Manager reference-counts
  the file so it need not be loaded repeatedly while already resident.
- Uninitializing a sound decrements the reference count.
- When the count reaches zero, the sound resource is unloaded from memory.
- This reference-counting system is not used for streams.
- The engine identifies file paths using a 64-bit hash of the file name.
- The maintainer acknowledges a small possibility of hash collision.
- If a collision is a problem, the manual suggests using a different name
  for one colliding path or loading from a data source instead.
- Engineering implications:
  - This is a filename/hash-based cache identity in the documented path;
    it is not proof of canonical filesystem identity or content-based
    deduplication.
  - Investigate path normalization, case sensitivity, relative/absolute
    paths and hash collision handling in Section 6/source.
  - Our own asset system may prefer stable asset IDs or content hashes,
    independent of filenames.
  - Do not treat the Resource Manager's reference counting as a complete
    game asset lifetime system without reviewing its exact semantics.
  - Do not assume stream resources gain the same deduplication behavior.

I. SOUND COPYING AND GRAPH ATTACHMENT
-------------------------------------

1. ma_sound_init_copy()
- This function can initialize a copy of another sound.
- The manual restricts it to sounds initialized with
  ma_sound_init_from_file() and without MA_SOUND_FLAG_STREAM.
- Engineering implications:
  - This is not a universal clone operation for arbitrary data sources,
    streamed sounds or all sound node types.
  - Verify what internal state/buffers are copied or shared before using it
    for high-volume voice creation.
  - For other source types, design explicit source/voice creation.

2. Default graph attachment
- If a sound is initialized with a sound group, it is automatically attached
  to that group.
- If the group argument is NULL, it is automatically attached to the
  engine's endpoint.
- MA_SOUND_FLAG_NO_DEFAULT_ATTACHMENT prevents automatic attachment.
- The manual identifies this as useful for constructing a complex node
  graph manually.
- Engineering implications:
  - Understand automatic attachment before adding custom graph connections;
    otherwise duplicate or unintended graph paths may result.
  - Use explicit no-default-attachment only when the application will
    connect the node deliberately.
  - Verify graph routing and attachment lifetime in Section 7.
  - A sound group is a node in the graph, not merely a label or collection
    in application metadata.

J. SOUND CONTROLS
-----------------

1. Start/stop
- Sounds are not started automatically after initialization.
- Use ma_sound_start() to start and ma_sound_stop() to stop.
- This is separate from engine auto-start behavior.
- A started engine does not imply every initialized sound is playing.

2. Volume
- ma_sound_set_volume() controls per-sound linear volume, in the same
  representation as the engine master volume.
- Keep decibel-to-linear conversion explicit where needed.

3. Panning
- ma_sound_set_pan() controls stereo panning.
- 0 = unpanned.
- -1 = full shift left.
- +1 = full shift right.
- This is a stereo panning control; do not confuse it with world-space
  3D positioning.

4. Pitch
- ma_sound_set_pitch() controls playback pitch.
- Higher values produce a higher pitch.
- Pitch must be greater than zero.
- Engineering implication:
  - Validate pitch values before passing them to the library.
  - Distinguish pitch shifting from Doppler pitch change caused by motion.

K. SPATIALIZATION
-----------------

1. Enable/disable behavior
- Spatialization is enabled for sounds by default.
- It can be disabled during initialization with
  MA_SOUND_FLAG_NO_SPATIALIZATION.
- It can also be dynamically enabled/disabled with
  ma_sound_set_spatialization_enabled().
- The manual recommends disabling it for sounds that do not need it.
- Engineering implications:
  - Do not pay for spatialization on non-spatial UI or other appropriate
    sounds when the feature is genuinely unnecessary.
  - Make the decision per sound/category where possible, not by disabling
    spatialization globally without understanding the consequences.

2. Listener selection
- By default a sound is spatialized relative to the closest listener.
- ma_sound_set_pinned_listener_index() pins it to a specific listener.
- Engineering implication:
  - Closest listener is a built-in policy. Our game may need other policies
    for player-specific, AI-only or multiplayer sound perception.
  - Ensure the selected listener index remains valid.

3. Absolute and relative positioning
- Sound positions are absolute by default.
- ma_sound_set_positioning(..., ma_positioning_relative) switches to
  listener-relative positioning.
- The manual says relative positioning only makes sense with one listener,
  or when the sound is pinned to a specific listener.
- ma_sound_set_position() sets the sound position.
- ma_sound_set_direction() sets its forward direction.
- ma_sound_set_velocity() sets velocity for Doppler.
- Engineering implications:
  - Relative positioning is not generally defined when one sound is
    simultaneously interpreted against multiple listeners.
  - Keep world-space and listener-space positions distinct in our own data.
  - Convert coordinate spaces deliberately and validate listener pinning.

4. Directional cones
- A sound has a direction and a cone for directional attenuation.
- ma_sound_set_cone() takes inner/outer angles in radians and outer gain.
- This is the sound-source cone, distinct from the listener cone.
- Engineering implication:
  - Verify angle ranges, interpolation and vector normalization in
    implementation before relying on exact results.

5. Distance attenuation
- The default attenuation model is inverse.
- The manual says this is equivalent to OpenAL's
  AL_INVERSE_DISTANCE_CLAMPED.
- Available models:
  - none;
  - inverse;
  - linear;
  - exponential.
- ma_sound_set_attenuation_model() selects the model.
- ma_sound_set_rolloff() controls how quickly sound falls off with distance.
- ma_sound_set_min_gain() and ma_sound_set_max_gain() set spatialization
  gain bounds.
- ma_sound_set_min_distance() and ma_sound_set_max_distance() set the
  minimum and maximum distance used in attenuation calculations.
- Engineering implications:
  - This is a relatively conventional distance-attenuation model.
  - It does not model acoustic energy transmission through terrain,
    obstacles, caves, tunnels, materials, atmospheric absorption or
    diffraction.
  - Keep these parameters as a baseline/reference, not as the complete
    Carnivores acoustic environment model.
  - Verify behavior at zero distance, clamped ranges and unusual parameter
    combinations.

6. Doppler
- The engine supports Doppler effect.
- Sound velocity and listener velocity contribute to the effect.
- ma_sound_set_doppler_factor() controls the factor per sound.
- Engineering implications:
  - Verify units and sign conventions for velocity and the speed-of-sound
    assumptions in implementation.
  - Keep game physics velocity units consistent with the audio engine or
    convert them explicitly.
  - Do not apply Doppler to sources whose pitch must remain invariant.

L. FADING AND GLOBAL ENGINE TIME
--------------------------------

1. Fade in/out
- Sounds can fade using:
  - ma_sound_set_fade_in_pcm_frames();
  - ma_sound_set_fade_in_milliseconds().
- The manual demonstrates using the same fade API for both fade-in and
  fade-out.
- Passing -1 as the starting volume means use the current volume as the
  starting value.
- Example semantics:
  - fade from 0 to 1 over 1000 ms;
  - later fade from current volume (-1) to 0 over 1000 ms.
- Engineering implications:
  - Fades are time-based control envelopes; they are not equivalent to
    immediately changing volume.
  - Verify whether later fade commands replace, reset or interact with
    already scheduled fades in the implementation.
  - Prefer frame-based timing where sample-accurate synchronization matters;
    use milliseconds where that is the more appropriate control interface.

2. Scheduled start and stop
- The engine supports scheduling sound start/stop at absolute global
  engine times using PCM-frame or millisecond APIs.
- The time base is the engine's global clock.
- The global clock increments automatically as audio data is read.
- ma_engine_get_time_in_pcm_frames() retrieves the current global time.
- ma_engine_set_time_in_pcm_frames() can reset the global time for
  synchronization.
- A scheduled start still requires an explicit ma_sound_start() call.
- ma_sound_is_playing() takes scheduled start and stop times into account.
- Engineering implications:
  - The engine time is tied to audio-frame consumption, not necessarily the
    game's simulation tick or wall clock.
  - Establish a deliberate synchronization bridge between the game clock
    and audio-frame clock.
  - Resetting engine time can affect pending schedules; inspect and test
    exact semantics before using it for resynchronization.
  - Convert milliseconds to frames using the active engine sample rate and
    handle rounding/overflow carefully.
  - The scheduled time is an absolute engine time, not a relative duration
    argument by itself.

M. LOOPING, END DETECTION AND END CALLBACK
------------------------------------------

- Sounds do not loop by default.
- ma_sound_set_looping() controls looping; ma_sound_is_looping() queries it.
- ma_sound_at_end() detects whether a sound has reached its end.
- The manual says a looping sound should never report at-end.
- An end callback can be configured with ma_sound_set_end_callback(), or
  through ma_sound_config when using ma_sound_init_ex().
- The callback signature receives user data and the ma_sound pointer.
- Critical thread rule: the end callback is fired from the audio thread.
- The manual explicitly says the sound must not be uninitialized from this
  callback.
- Engineering implications:
  - End callbacks must not perform destruction or other unsafe lifecycle
    operations.
  - Signal/queue an end event to a control or resource-management thread,
    then uninitialize the sound there after safe synchronization.
  - Do not block the audio thread while waiting for the control thread.
  - Distinguish source-level default looping behavior from ma_sound's
    documented default: Section 4 says data sources loop by default, while
    this section says sounds do not loop by default. The sound-level policy
    must therefore be treated separately and verified in implementation.
  - Ensure that looping policy is explicit when creating game voices.

N. UNDERLYING DATA SOURCE ACCESS
--------------------------------
- Internally, a ma_sound wraps a data source.
- Convenience APIs expose underlying source operations:
  - ma_sound_seek_to_pcm_frame();
  - ma_sound_get_data_format();
  - ma_sound_get_cursor_in_pcm_frames();
  - ma_sound_get_length_in_pcm_frames().
- Sound groups expose the same sound-style API family except operations
  relating to an underlying data source are unavailable because groups have
  no data source of their own.
- Engineering implications:
  - A sound is both a playback/control object and a wrapper over a data
    source.
  - A group is a graph/routing/mixing node, not a source-backed voice.
  - Do not call/query source-position or source-length functions on groups
    as if they owned audio data.
  - The earlier Data Source range/loop/seek semantics may be relevant to
    sound convenience functions; verify delegation in the implementation.

O. DECODER EXTENSIBILITY
-----------------------
- Sound data is loaded through the ma_decoder API by default.
- The built-in sound-file support is therefore limited to formats supported
  by miniaudio's built-in decoders.
- The manual says support for other file formats can be added with custom
  decoders.
- The documented route requires a self-managed Resource Manager configured
  appropriately; details are deferred to Section 6.
- Engineering implications:
  - Do not assume ma_engine can load an arbitrary audio file format just
    because it accepts a path.
  - Custom decoders and external codec libraries must be integrated through
    the documented resource-manager path or another verified data-source
    route.
  - Review licenses, build requirements, threading and callback behavior of
    any external decoder separately.
  - This is a key point for future support of the game's asset formats and
    any additional codecs.

P. IMPORTANT ARCHITECTURAL OBSERVATIONS FOR CARNIVORES REMASTERED
-----------------------------------------------------------------

1. Device ownership can be separated from engine processing. The device-less
   engine and externally supplied device modes allow the engine's PCM
   processing to be connected to a separate output/backend layer.

2. The engine can support several output instances with a shared Resource
   Manager, but whether the game should use multiple independent engines or
   one shared world simulation with multiple outputs is a separate design
   decision.

3. Sound assets and sound instances are distinct. One asset may have many
   concurrently playing voices, each with its own playback/cursor/position
   state.

4. Resource sharing does not mean sharing a mutable decoder instance. The
   earlier Data Source section explicitly recommends independent sources
   for concurrent playbacks.

5. Resource loading mode is a memory-versus-CPU decision:
   - default: load encoded file into memory, decode during playback;
   - DECODE: pay decoding cost earlier;
   - ASYNC: return before loading is complete, optionally tracked with fence;
   - STREAM: keep a bounded streaming buffer (documented as two seconds).
   These options must be evaluated per asset type and workload.

6. The built-in spatialization can provide baseline position, direction,
   attenuation and Doppler behavior, but does not implement the advanced
   acoustic propagation and hearing simulation planned for the game.

7. The audio engine's global frame clock may support sample scheduling, but
   must be synchronized deliberately with gameplay events and simulation.

8. Audio-thread callbacks are not safe places for resource destruction.
   End-of-sound notification must be separated from object teardown.

Q. FOLLOW-UP IMPLEMENTATION VERIFICATION
----------------------------------------

1. Trace ma_engine_init() for each mode: internal device, caller-supplied
   device and noDevice.
2. Establish exactly who owns, starts, stops and uninitializes a supplied
   device and whether engine teardown touches it.
3. Verify the required format/channel/sample-rate relationship between an
   externally supplied device and engine_read_pcm_frames().
4. Verify whether engine uninitialization destroys an internally created
   Resource Manager and leaves a caller-supplied Resource Manager intact.
5. Verify multi-engine shared Resource Manager concurrency, lifetime and
   cleanup behavior.
6. Trace engine noAutoStart behavior and confirm all start/stop error paths.
7. Verify listener count validation, nearest-listener selection and pinned
   listener behavior.
8. Verify coordinate-system assumptions, vector normalization, cone angle
   units and attenuation edge cases.
9. Trace sound initialization flags and actual memory/decode behavior for
   default, DECODE, ASYNC, STREAM and all relevant combinations.
10. Inspect ma_fence counter accounting, failure paths and safe wait contexts.
11. Inspect path hashing, cache identity, reference counts and collision
    behavior in Resource Management.
12. Verify exact restrictions and copy behavior of ma_sound_init_copy().
13. Trace automatic node attachment and NO_DEFAULT_ATTACHMENT behavior.
14. Inspect volume/pan/pitch ranges, interpolation and clipping behavior.
15. Verify spatial attenuation equations, distance bounds, rolloff and Doppler
    units and sign conventions.
16. Verify fade replacement/overlap behavior and timing precision.
17. Trace engine global clock advancement, reset and interaction with
    scheduled start/stop operations.
18. Verify end-callback thread context and safe deferred destruction pattern.
19. Trace sound data-source convenience APIs and distinguish group behavior.
20. Review custom-decoder integration and Resource Manager requirements in
    Section 6.

Section 5 conclusion:
- ma_engine wraps a Resource Manager and a Node Graph and may own a default
  device, use an application-supplied device or run without a device.
- A device-less engine still processes audio via ma_engine_read_pcm_frames()
  and requires explicit channel count and sample rate.
- Multiple engines can share a Resource Manager to avoid duplicate file
  loads, but the exact lifetime and concurrency contract requires source
  verification.
- The engine separates assets from sound instances and offers several
  loading strategies: default in-memory load, pre-decoding, asynchronous
  loading and streaming.
- Its spatialization includes listeners, positions, direction, cones,
  distance attenuation and Doppler, with a documented OpenGL coordinate
  convention.
- Sound scheduling uses a global PCM-frame clock advanced as audio data is
  read; scheduled start still requires ma_sound_start().
- End callbacks run on the audio thread and must not uninitialize sounds.
- Section 5 is REVIEWED at the documentation level. All listed
  implementation-verification items remain open; no source code was
  modified.

======================================================================
SECTION 6 REVIEW — RESOURCE MANAGEMENT
======================================================================

Source:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Upstream source: https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L1525-L2026
- Reviewed documentation ranges:
  - 6. Resource Management: approximately lines 1525-1752
  - 6.1 Asynchronous Loading and Synchronization: approximately
    lines 1754-1841
  - 6.2 Resource Manager Implementation Details: approximately
    lines 1843-1879
  - 6.2.1 Job Queue: approximately lines 1881-1924
  - 6.2.2 Data Buffers: approximately lines 1926-1989
  - 6.2.3 Data Streams: approximately lines 1991-2026

Review status:
- Documentation review: REVIEWED.
- Implementation trace of resource-manager ownership, cache identity,
  queue capacity, worker scheduling, VFS calls, decoder pipelines,
  data-buffer lifetime and stream teardown: NOT STARTED.
- No source code or CMake configuration was modified.

A. RESOURCE MANAGER PURPOSE AND DATA-SOURCE RESULT
--------------------------------------------------

1. Main responsibilities
- The manual describes two main responsibilities:
  - loading sound files into memory with reference counting;
  - streaming sound data.
- Loading may be configured as:
  - fully loaded into memory;
  - optionally pre-decoded;
  - synchronous or asynchronous;
  - streamed.
- The result of loading a sound is a ma_resource_manager_data_source,
  which is compatible with the generic ma_data_source interface.
- The returned source may be read or sought through ma_data_source APIs.
- Internally, the resource-managed source wraps either a data buffer or a
  data stream, depending on the STREAM flag.
- Engineering implications:
  - Resource Manager is a resource-loading/storage/streaming service, not
    the mixer itself.
  - Keep the resource/asset layer distinct from the playback voice layer.
  - The common data-source interface allows downstream audio processing to
    consume memory-backed and streamed sources through a common API.
  - Do not assume all data sources share the same read latency, lifetime,
    seek behavior or cache semantics merely because they share the same API.

2. Resource-manager initialization
- The documented initialization pattern is:
    config = ma_resource_manager_config_init();
    ma_resource_manager_init(&config, &resourceManager);
- Check the result of initialization.
- The manual's example cleans up a previously initialized device if Resource
  Manager initialization fails.
- Engineering implications:
  - Follow the config/init pattern.
  - Build explicit rollback paths for partial initialization.
  - Track which objects were successfully initialized before attempting
    cleanup; never uninitialize an object whose initialization failed.
  - Verify resource-manager shutdown requirements and whether active sources
    must be uninitialized before the manager.

B. DECODED FORMAT AND LOAD-TIME CONVERSION
-----------------------------------------

- By default, decoded output uses the file's native data format.
- The Resource Manager config can specify:
  - decodedFormat;
  - decodedChannels;
  - decodedSampleRate.
- The manual shows matching these values to the playback device's format,
  channel count and sample rate.
- With this configuration, decoded data is pre-converted during loading.
- If native file format is retained instead, data may need conversion at
  mixing time when it differs from the output device format.
- The maintainer warns that dynamic conversion during mixing may become
  prohibitive in high-performance, large-scale scenarios such as games.
- Engineering implications:
  - Choose a consistent internal mixing format deliberately.
  - Consider pre-conversion at asset-load time when it reduces repeated
    conversion work on the real-time path.
  - Measure the memory and load-time cost of pre-converted assets before
    adopting this for every asset.
  - Do not assume a global conversion policy is optimal for all asset types:
    short effects, long music, ambience, voice and procedural sources may
    need different treatment.
  - Keep source/native format metadata if later re-conversion or alternate
    outputs are required.
  - Verify exactly which conversions are performed and whether format,
    channels and sample rate are all handled by the configured decoder
    pipeline.

C. CUSTOM DECODING BACKENDS
---------------------------

- Internally, Resource Manager uses the ma_decoder API.
- By default, it supports the decoders built into miniaudio.
- Extra formats can be supported by supplying
  ma_decoding_backend_vtable pointers in:
  - ppCustomDecodingBackendVTables;
  - customDecodingBackendCount;
  - pCustomDecodingBackendUserData.
- The manual gives libvorbis/libvorbisfile and libopus/libopusfile as
  examples available in the miniaudio repository.
- Engineering implications:
  - A file extension accepted by the Resource Manager is not automatically
    supported; support depends on registered built-in or custom decoders.
  - Keep optional codec integrations separate from the core miniaudio source
    and record their additional dependencies, licenses, build settings and
    thread-safety assumptions independently.
  - A custom decoder is a decoder integration, not automatically a complete
    resource-manager replacement.
  - When the custom decoder batch is reviewed, inspect each backend's
    vtable, initialization, read/seek behavior, cleanup and error handling.
  - Confirm how the custom backend list is searched and how decoder
    selection/fallback is performed in the actual implementation.

D. ASYNCHRONOUS JOB SYSTEM AND WORKER CONTROL
---------------------------------------------

1. Default behavior
- Asynchronous work is implemented through a job system.
- Operations such as decoding a page are posted to a job queue.
- Job threads process queued jobs.
- By default, Resource Manager creates one job thread.
- The number of internal job threads can be configured with jobThreadCount.
- More job threads may allow independent resources to be processed in
  parallel; per-object ordering rules are described later.
- Engineering implications:
  - One default worker is a policy choice, not proof that one worker is
    sufficient for the game's loading workload.
  - More workers may improve concurrent loading of different sounds, but
    do not assume they accelerate decoding of one individual source.
  - Choose worker count based on CPU cores, I/O behavior, target platform,
    and expected number of concurrently loading resources.
  - Avoid excessive workers on mobile/low-core systems without measurement.

2. Self-managed job threads
- Setting jobThreadCount = 0 disables internally managed job threads.
- The application can retrieve jobs using ma_resource_manager_next_job()
  and process them using ma_job_process().
- This permits integration into an application-owned job system.
- The manual's example uses:
  - MA_RESOURCE_MANAGER_FLAG_NON_BLOCKING as an optional resource-manager
    flag;
  - MA_NO_DATA_AVAILABLE when a non-blocking request finds no job;
  - MA_CANCELLED when a MA_JOB_TYPE_QUIT job is received.
- By default, ma_resource_manager_next_job() blocks while waiting for work.
- In non-blocking mode, it returns MA_NO_DATA_AVAILABLE if there is no work.
- MA_JOB_TYPE_QUIT is not removed from the queue. This allows every worker
  thread an opportunity to observe the termination signal and exit.
- Engineering implications:
  - Integrating Resource Manager into the game's future job system is
    explicitly supported by the manual and deserves serious evaluation.
  - Define who owns worker creation, wake-up, shutdown and joining.
  - Ensure every worker can observe the quit event; do not consume/remove it
    in a way that prevents other workers from exiting.
  - Handle MA_NO_DATA_AVAILABLE without an uncontrolled busy-spin. The
    manual's illustrative loop continues immediately; a production
    scheduler should coordinate waiting/waking or otherwise avoid wasting
    CPU when the queue is empty.
  - Do not call ma_job_process() on a job more than once or discard a job
    after retrieving it; verify error and cancellation semantics.
  - Keep job processing away from the audio callback unless the actual
    operation has been explicitly proven bounded and real-time safe.

3. VFS customization
- The Resource Manager uses standard operating-system file operations by
  default.
- A custom VFS can be assigned through config.pVFS.
- The manual identifies reading from an archive instead of the normal file
  system as an important use case for games.
- Engineering implications for Carnivores Remastered:
  - This is directly relevant to supporting packaged/archived game assets.
  - A custom VFS can present virtual paths to the decoder/resource manager
    while retrieving the bytes from our own archive/resource layer.
  - Keep archive lookup, file handles, seek/read semantics and error
    reporting behind the VFS abstraction.
  - The VFS must obey the asynchronous/threading constraints below.
  - Do not assume the example's initialized VFS object may be destroyed
    before every resource/data source using it has finished.

E. RESOURCE-MANAGED DATA SOURCE LIFETIME AND FLAGS
--------------------------------------------------

1. Caller ownership
- ma_resource_manager_data_source_init() creates a source for a given path
  and loading options.
- The returned ma_resource_manager_data_source object is owned by the
  caller.
- The caller is responsible for allocating its storage and freeing/
  uninitializing it.
- Each successful initialization must be paired with
  ma_resource_manager_data_source_uninit().
- The source can be passed to generic ma_data_source APIs.
- Engineering implications:
  - Resource Manager may own/cache underlying data, but the returned source
    object itself has caller-managed lifetime.
  - Distinguish source-object lifetime from cached resource-buffer lifetime.
  - Keep each initialized source at a stable address, consistent with
    Section 1's object rules.
  - Track every successful init and guarantee exactly one corresponding
    uninit.
  - The manager/VFS must outlive any operation or source that depends on it;
    verify exact shutdown rules in implementation.

2. Documented data-source flags
- The manual lists:
  - MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_STREAM
  - MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_DECODE
  - MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_ASYNC
  - MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_WAIT_INIT
  - MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_LOOPING
- Do not assume every flag combination is valid; examine the implementation
  and config validation before using combinations.
- Documentation gap: WAIT_INIT appears in this flag list, but this passage
  does not explain its precise behavior. Keep it as an explicit item for
  source-level verification rather than guessing its meaning.

3. Default in-memory, encoded-data mode
- With flags = 0, the sound is fully loaded into memory but is not decoded.
- The raw file bytes are stored in memory.
- Decoding then happens dynamically when
  ma_data_source_read_pcm_frames() is called.
- This is different from a decoded PCM buffer.
- Engineering implication:
  - "Loaded" and "decoded" are different resource states.
  - This default may still incur decoder work during reading/mixing.
  - Evaluate whether this is acceptable for each real-time playback category.

4. Pre-decoded in-memory mode
- MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_DECODE requests decoding before
  storing the audio in memory.
- This shifts decode cost to the loading path.
- Engineering implications:
  - It can reduce work during playback/mixing.
  - It requires storage for decoded audio and may increase memory use.
  - Compare encoded in-memory and decoded in-memory modes using the actual
    game assets and target memory budget.

5. Asynchronous in-memory mode
- The manual says MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_ASYNC makes
  initialization return quickly.
- Data may not be available immediately from read calls.
- When asynchronous decoding has not caught up and no data is available,
  ma_data_source_read_pcm_frames() may return MA_BUSY.
- The data-source result API is described in Section 6.1.
- Documentation wording issue:
  - One prose occurrence in this passage uses
    MA_RESOURCE_MANAGER_DATA_SOURCE_ASYNC without the word FLAG.
  - The earlier flag list and other examples use
    MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_ASYNC.
  - Treat the shortened spelling as a likely documentation typo, but
    verify the actual symbol in the header before writing code.

6. Streaming mode
- MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_STREAM selects a data stream instead
  of an in-memory data buffer.
- Streaming decodes audio in pages, described here as one second per page.
- When another page must be decoded, a job is posted to the queue and
  processed by a job thread.
- Engineering implications:
  - Streaming bounds memory usage relative to loading the full sound.
  - It introduces page availability, asynchronous refill, seek and
    shutdown behavior that must be handled by callers.
  - Do not assume a stream behaves like a fully resident buffer even though
    both implement the generic data-source interface.

7. Looping stream initialization
- MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_LOOPING makes a source loop by
  default.
- The manual recommends using this for looping streaming sounds.
- A very short stream may glitch if initialized without the LOOPING flag.
- Explanation from the maintainer:
  - The Resource Manager pre-fills the initial buffer during initialization.
  - If the sound is not marked as looping, pre-fill stops at end-of-file.
  - The resulting initial buffer may be discontinuous.
- Engineering implications:
  - Set LOOPING at initialization for looping streaming assets rather than
    assuming a later runtime loop toggle will produce the same initial
    buffer state.
  - Test very short looping clips and clips shorter than the pre-fill
    window.
  - Do not set LOOPING for one-shot streams unless the desired semantics
    truly require looping.
  - Verify interactions between LOOPING, ASYNC and WAIT_INIT.

F. MEMORY RESOURCE REFERENCE COUNTING AND REGISTRATION
-----------------------------------------------------

1. Path-based reference counting
- In-memory resource loads are reference-counted.
- Multiple calls to ma_resource_manager_data_source_init() with the same
  file path can reuse the same loaded file data.
- Every initialization must be balanced by a corresponding uninitialization.
- When the reference count reaches zero, the resource may be unloaded.
- Engineering implications:
  - Keep a persistent owner/reference for frequently reused assets if
    repeated load/unload cycles would be expensive.
  - Do not assume the manager keeps every previously loaded asset cached
    forever.
  - Separate "asset remains resident" policy from the lifetime of individual
    sound instances.
  - Test repeated sequential and overlapping initialization/uninitialization
    to understand actual cache residency.

2. Registering self-managed decoded/encoded data
- The manual provides:
  - ma_resource_manager_register_decoded_data();
  - ma_resource_manager_register_encoded_data();
  - ma_resource_manager_unregister_data();
  - ma_resource_manager_register_file();
  - ma_resource_manager_unregister_file().
- Decoded registration associates a pointer to raw decoded audio data, its
  data format and a name.
- Encoded registration associates a pointer to raw encoded file data and a
  name.
- These names do not have to be real filesystem paths.
- When data-source init is called without STREAM, the Resource Manager
  checks for an explicitly registered buffer with the specified name and
  may use it as backing data.
- The Resource Manager does NOT copy the supplied memory.
- The caller must keep the memory pointer valid for the entire time it may
  be accessed.
- The manual says STREAM does not make sense with a self-managed data
  pointer.
- Engineering implications:
  - This is a way to connect a custom asset/archive system to miniaudio
    without forcing the Resource Manager to duplicate the asset bytes.
  - Treat registered data pointers as borrowed memory, not transferred
    ownership.
  - The owner must guarantee stable allocation, valid contents and lifetime
    until all dependent data sources are uninitialized and the data is
    unregistered safely.
  - Do not resize/free/reuse the underlying memory while miniaudio may read
    it.
  - Keep registration names unique and normalized according to the lookup
    rules.
  - Do not combine self-managed memory registration with STREAM.
  - Verify whether unregistering data waits for active references or
    requires the caller to ensure that no source is still using it.

G. 6.1 — ASYNCHRONOUS LOADING AND SYNCHRONIZATION
-------------------------------------------------

1. Polling result state
- ma_resource_manager_data_source_result() checks asynchronous load state.
- For in-memory sources:
  - MA_SUCCESS means the entire file has been decoded.
  - MA_BUSY means decoding is still in progress.
  - Other errors report failed loading.
- For streams:
  - MA_SUCCESS means the first page has been decoded and the stream is ready
    to play.
  - MA_BUSY means the first page is still being decoded.
  - Other errors indicate loading failure.
- This means MA_SUCCESS has different completion scope:
  - complete-file decoding for an in-memory source;
  - first-page readiness for a streaming source.
- Engineering implications:
  - Do not interpret stream MA_SUCCESS as "the whole track is loaded".
  - Model at least separate states for initialization, ready-to-play,
    loading/refilling and failed.
  - Keep readiness and complete loading as distinct concepts in our asset
    system.
  - A stream can be ready while most of the sound remains unprocessed.

2. Two asynchronous pipeline stages
- The manual distinguishes:
  - initialization of the internal decoder;
  - completion of decoding the entire file.
- Separate fences can be used for these stages.
- Waiting for decoder initialization is important when the application
  needs to know format, channel count and sample rate.
- Completion of full decoding is a later event for an in-memory decode.
- Engineering implications:
  - Design asset-loading status around meaningful milestones, not one
    generic boolean called loaded.
  - The ability to query format after decoder initialization may allow an
    earlier planning stage than waiting for full decode.
  - Verify whether the same milestones apply to every custom decoder and
    streaming mode.

3. Fences
- ma_fence is a synchronization object.
- It can wait for a group of asynchronous resources rather than waiting
  individually.
- The documented notification configuration is
  ma_resource_manager_pipeline_notifications.
- notifications.done.pFence points to a fence that signals when loading/
  decoding is entirely finished.
- notifications.init.pFence points to a fence for decoder initialization.
- A fence can therefore represent either stage.
- Engineering implications:
  - Use fences for grouped loading barriers on a non-real-time control/load
    thread.
  - Do not block the audio callback waiting for a fence.
  - Define what happens when one job fails; check whether the fence still
    signals and how failure state is collected.
  - Initialize and uninitialize fences correctly and keep them alive until
    all associated jobs have completed.
  - Verify counter setup/accounting when multiple sources share one fence.

4. Per-source notifications and callbacks
- Instead of a fence, an individual asynchronous notification callback can
  be supplied through the pipeline notification structure.
- The manual shows a custom notification structure embedding
  ma_async_notification_callbacks and carrying application user data.
- Its onSignal callback is configured through pNotification.
- The manual says the notification object must remain valid.
- It also says both pFence and pNotification can be set together.
- Engineering implications:
  - Keep notification storage alive until the callback can no longer occur.
  - Do not allocate the notification object on a short-lived stack frame
    when asynchronous work may outlive that frame.
  - Determine the callback thread/context by tracing the implementation;
    this section does not explicitly state which thread invokes it.
  - Until callback context is verified, keep notification callbacks small
    and do not perform blocking operations or unsafe resource destruction.
  - Use a queue/event to transfer completion handling to the appropriate
    application thread when necessary.
  - Test success, failure, cancellation and shutdown completion paths.

H. 6.2 — INTERNAL RESOURCE REPRESENTATION
------------------------------------------

- The Resource Manager stores resources in two main ways:
  - a complete in-memory data buffer;
  - a streamed data source.
- ma_resource_manager_data_source encapsulates one of these:
  - STREAM set -> ma_resource_manager_data_stream;
  - STREAM not set -> ma_resource_manager_data_buffer.
- Both internal objects implement the data-source interface.
- Engineering implications:
  - Consumers may use the generic data-source API, but lifecycle,
    availability and memory behavior depend on the concrete backing type.
  - Keep backing type/streaming policy available to the asset system when
    it affects scheduling, memory budget or readiness.

I. ASYNCHRONOUS DECODING, PAGES AND FAIRNESS
-------------------------------------------

- The Resource Manager can decode asynchronously to keep expensive decoding
  work away from the audio thread.
- It uses a central multi-producer, multi-consumer, fixed-capacity job queue.
- Multiple job threads can process different work concurrently.
- During asynchronous loading, playback may begin before the entire sound
  is decoded.
- To distribute work fairly, decoding is split into pages.
- A page is one second long by default in this version.
- After a page is decoded, another job is posted to decode the next page.
- This means a long sound is divided into smaller jobs rather than one
  worker holding the entire queue for the complete file.
- The manual's stated goal is that one sound should not continually delay
  the first page of every other sound.
- Under heavy concurrent load, queue processing and worker capacity can
  still delay readiness.
- ma_resource_manager_data_source_get_available_frames() reports the
  available frame count starting from the current read position.
- Engineering implications:
  - One-second pages are a scheduling granularity documented for this
    release, not an invariant we should hard-code into our own engine.
  - Measure first-page latency, page refill latency and audio underruns.
  - Prioritize near-future playback assets if our own job system supports
    priorities, but first verify which resource-manager jobs can be safely
    prioritized/reordered.
  - Query available frames before making assumptions about how much streamed
    data can currently be consumed.
  - Separate "ready for initial playback" from "all pages decoded".
  - Test many simultaneous long streams and many short asynchronous effects
    under CPU and I/O pressure.

J. 6.2.1 — JOB QUEUE INTERNALS
-----------------------------

1. Queue topology and capacity
- The queue is multi-producer, multi-consumer (MPMC).
- It has fixed capacity; only a finite number of jobs can be allocated and
  inserted.
- The allocation of an index into a fixed-size array uses a lock-free data
  structure with reference counting to mitigate the ABA problem.
- The reference count used by that structure is 32-bit.
- Engineering implications:
  - MPMC does not mean unbounded capacity.
  - Inspect the configured/default queue capacity and behavior when the
    queue is full.
  - Track queue-full behavior as a possible loading failure or backpressure
    condition.
  - Treat the 32-bit ABA-mitigation counter as an implementation detail
    worth inspecting under extreme operation counts; do not replace or
    modify it without a reproducer and proof.
  - Do not describe the entire job queue as lock-free.

2. Not lock-free: spinlock
- The manual explicitly says the queue is not currently fully lock-free.
- A spinlock provides thread safety for a small section of queue operations.
- The same paragraph says the spinlock is relevant when using more than one
  job thread; with the default single worker, the lock should not actually
  wait in practice.
- The maintainer notes that the lock may be removed in a future version.
- Engineering implications:
  - If our architecture has strict lock-free requirements, the default
    Resource Manager job queue does not satisfy that claim for all
    configurations.
  - Multiple worker threads should be evaluated with profiling and
    contention testing.
  - Do not assume an upstream future plan has been implemented in v0.11.26.
  - Record this as a version-specific design constraint.

3. Per-resource job ordering
- Some job types must execute in a specific order.
- For Resource Manager, serial ordering is required per data buffer or
  data stream, not globally across every resource.
- Each object has an execution counter.
- A posted job records an execution-counter value.
- When processed:
  - if its counter matches the owning object's current counter, it runs;
  - if not, it is posted back to the queue for later processing.
- After completion, the owning object's execution counter is incremented.
- This allows multiple workers to run jobs for multiple resources in
  parallel while preserving serial decoding order within each resource.
- Engineering implications:
  - Parallelism is primarily across different resources; jobs for one
    individual resource are ordered.
  - Increasing worker count should help multiple simultaneous resource
    operations more than parallelizing one file's sequential page decoding.
  - Requeue behavior and queue capacity under many out-of-order jobs should
    be verified in implementation and stress tests.
  - Preserve the per-object serial ordering if we replace or integrate the
    job system with our own scheduler.

4. Semaphore/wakeup behavior
- Posting a job releases a semaphore.
- The manual describes Win32 using ReleaseSemaphore and POSIX using a
  condition variable with a mutex.
- This matters to strict lock-free requirements.
- The manual suggests using non-blocking mode and a custom processing
  routine for those who need to avoid this queue/wakeup path.
- It mentions MA_JOB_QUEUE_FLAG_NON_BLOCKING in this implementation-level
  discussion, while the earlier Resource Manager configuration example
  uses MA_RESOURCE_MANAGER_FLAG_NON_BLOCKING.
- These are two distinct macro spellings in the manual; do not assume they
  are interchangeable. Inspect declarations and implementation to learn
  where each flag is applied and whether this is an API/configuration
  distinction or documentation inconsistency.
- Engineering implications:
  - A queue can use a spinlock only briefly and still involve a semaphore,
    mutex or condition variable for worker wake-up.
  - Real-time safety must consider the whole job-posting path, not only the
    data structure used for queue insertion.
  - Data streams may post the next-page job from the thread performing
    the read; this has important audio-callback implications (see below).
  - If strict callback determinism is required, evaluate a separate
    non-blocking handoff mechanism or our own worker scheduler.

K. 6.2.2 — DATA BUFFERS
----------------------

1. Cache reuse and unload behavior
- When STREAM is not set, Resource Manager uses an in-memory data buffer.
- Before loading, it checks whether the same file is already loaded.
- If present, it increments the reference count and reuses the existing data.
- When a data-buffer source is uninitialized, its reference count is
  decremented.
- If the count reaches zero, the resource is unloaded.
- The manual warns that this can cause a file to be loaded again if one
  source is uninitialized and a later source is initialized afterward.
- Example sequence:
  - init first source -> count 1 and load;
  - uninit first source -> count 0 and unload;
  - init second source later -> count 1 and reload.
- Engineering implications:
  - Reference counting prevents duplicate overlapping loads, but does not
    automatically create a permanent cache.
  - Frequent one-at-a-time use can cause repeated I/O/decode/allocation.
  - Use a higher-level asset residency/cache policy for frequently reused
    resources if required.
  - Keep long-lived resource references for frequently used sounds only
    where the memory budget justifies them.
  - Measure resource churn and reload frequency.

2. Binary search tree and resource identity
- Data buffers are stored in a binary search tree.
- The key is a 64-bit hash of the file path passed to
  ma_resource_manager_data_source_init().
- The maintainer's stated advantages are lower memory use than storing the
  full path, faster comparisons and a mostly balanced tree due to the
  distribution of hash values.
- Documented disadvantages:
  - file names are case-sensitive;
  - hash collisions are possible, though described as small probability.
- The manual suggests normalizing names to upper- or lower-case if
  case-sensitivity is a problem.
- For collisions it suggests changing one colliding name or not using the
  Resource Manager.
- Engineering implications:
  - File path identity is not automatically canonical filesystem identity.
  - Establish path normalization rules before passing names into the
    Resource Manager.
  - Consider differences in case sensitivity between Windows, Linux,
    Android and Apple filesystems.
  - Do not assume hash equality is proof that two paths identify identical
    content.
  - Our own asset system may prefer stable asset IDs or content hashes,
    while using Resource Manager path names only as an adapter key.
  - Verify exact hash function and collision handling in source; the
    documentation does not describe collision resolution in detail.

3. Synchronous load path
- Without ASYNC, loading occurs synchronously on the calling thread.
- Without DECODE, raw file bytes are stored in memory.
- With DECODE, audio is decoded before being stored in memory.
- The manual describes a simple path: add to the BST, allocate memory and
  optionally decode into it.
- Engineering implications:
  - Synchronous loading can block the calling thread for file I/O,
    allocation and decoding.
  - Do not use this path from the real-time audio callback.
  - Prefer an asset-loading/control thread for synchronous operations.
  - Choose DECODE based on playback cost versus memory footprint.

4. Asynchronous data-buffer load path
- With ASYNC, a job is posted to load the data buffer and the initialization
  function returns immediately.
- The internal result is initially MA_BUSY.
- ma_resource_manager_data_source_result() returns MA_BUSY until decoding
  has completed, and MA_SUCCESS when it is fully complete.
- The load job copies the file path into its job state.
- The worker opens the file through the Resource Manager's VFS.
- When using a custom VFS, it must be completely thread-safe because
  multiple job threads may use it concurrently.
- The manual separately states that an individual file should only ever be
  accessed by one thread at a time.
- After opening:
  - encoded mode allocates memory and loads raw file contents;
  - decoded mode allocates/initializes a decoder on the heap.
- For known decoded length:
  - allocate a block for the decoded output;
  - initialize it to silence;
  - decode the first page.
- For unknown length:
  - allocate room for one page;
  - append pages as decoding proceeds.
- If a sound is shorter than one page, loading completes and the completion
  event is signalled.
- If more data remains, another page job is posted, repeating until full
  decoding completes.
- For unknown-length data, pages are linked as a list using
  ma_paged_audio_buffer.
- Engineering implications:
  - The VFS must support concurrent calls from different worker threads
    while serializing access to an individual file object as required.
  - Audit VFS file-handle ownership, seek/read serialization and close
    behavior.
  - Ensure the copied path and any custom VFS state outlive the worker
    operations.
  - Unknown-length decoded resources can grow page-by-page; account for
    unbounded memory growth if the input is an unbounded or malicious stream.
  - Verify allocation overflow/bounds checks and decoder cleanup on errors.
  - Verify why known-length output is initialized to silence and how
    partially decoded buffers are exposed to readers.
  - Test cancellation/shutdown while initial load or later page jobs are
    outstanding.

L. 6.2.3 — DATA STREAMS
-----------------------

1. Bounded page storage
- A data stream stores two pages of data per instance.
- The pages are used in rotation as playback advances.
- The manual identifies long music tracks as an appropriate use case when
  fully decoding/storing a large sound would use too much memory.
- Each page is one second by default in this release (per the earlier
  implementation description), so two pages represent approximately two
  seconds of audio data for each stream.
- Engineering implications:
  - Streaming trades full-resource memory for bounded page buffers and
    background refill work.
  - Memory cost scales with the number of active stream instances and
    their decoded output format.
  - Short sound effects are generally poor candidates for streaming.
  - Do not treat "two seconds" as a universal API guarantee for future
    versions; it is a documented implementation behavior for this release.

2. Page refill
- After the frames from a page have been consumed, a job is posted to load
  the next page through the VFS.
- This keeps future audio available while current page data is read.
- Engineering implications:
  - Refill latency must remain below the time before the next needed page
    is exhausted, or playback may stall/underrun.
  - Test slow disk/archive reads, CPU contention, many simultaneous streams
    and mobile storage conditions.
  - Page size and buffer depth are performance/latency parameters worth
    inspecting in the implementation, even if not exposed as public config.

3. ASYNC behavior during stream initialization
- For streams, ASYNC determines whether initialization waits for both pages
  to be decoded.
- If ASYNC is unset, ma_resource_manager_data_source_init() waits until
  the two pages are loaded.
- If ASYNC is set, initialization returns immediately.
- Engineering implications:
  - Synchronous stream initialization can block until its initial buffer
    is available.
  - Asynchronous initialization requires a separate readiness state and
    protection against reading before pages are available.
  - Do not interpret initialization success as equivalent to all later
    pages being loaded.

4. Stream read results and asynchronous seeking
- If no frames are available, ma_resource_manager_data_source_read_pcm_frames()
  returns MA_BUSY.
- If some frames are available but fewer than requested, it returns
  MA_SUCCESS and reports the actual smaller count.
- Seeking on a stream is asynchronous.
- If a read occurs while the stream is in the middle of a seek,
  MA_BUSY is returned.
- This is an important specialized behavior relative to the generic
  Data Source introduction:
  - the generic section says a short read indicates the end of the source;
  - the stream section explicitly allows a short read with MA_SUCCESS
    because only part of the requested data is currently available.
- Engineering implications:
  - Do not implement one universal "framesRead < requested => EOF" rule for
    every source type without checking its result code and concrete
    behavior.
  - For streams, consume the returned frames and treat MA_SUCCESS with a
    short count as partial availability, not necessarily end-of-file.
  - Treat MA_BUSY as temporary unavailability/in-progress seek rather than
    proof of permanent failure.
  - Verify how a true end-of-stream is reported for streams and how it
    differs from temporary page starvation.
  - Test short final pages separately from temporary short availability.
  - Keep the read path non-blocking; do not wait for the next page in the
    audio callback.

5. Teardown and blocking uninitialization
- Uninitializing a stream posts a job to the Resource Manager queue.
- The uninit function does not return until that job has been processed.
- The stated reason is that the caller owns the stream object, so miniaudio
  must ensure pending operations complete before returning ownership/control.
- If pages are in the middle of decoding, they must complete before
  underlying objects are destroyed; the job system handles this ordering.
- Engineering implications:
  - Stream uninitialization may block.
  - Never uninitialize a stream from the real-time audio callback.
  - Do not destroy its backing storage, VFS, decoder state or Resource
    Manager before the uninit operation has completed.
  - Coordinate voice shutdown, stream shutdown and worker shutdown in a
    strict order.
  - Test uninit while page decode, seek and refill jobs are pending.
  - Treat stream destruction as a control/resource-management operation,
    not an audio callback action.

6. Job posting from the audio thread
- The manual explicitly says a new-page job is posted to the Resource
  Manager job thread from the audio thread when a page needs loading.
- It instructs the reader to consider the Job Queue locking behavior.
- Posting work may involve queue synchronization and semaphore release.
- The earlier job-queue section documents a spinlock and platform-specific
  semaphore/condition-variable wake-up behavior.
- Engineering implications:
  - This is a significant real-time consideration: the stream read path
    can cause a job-posting operation from the audio thread.
  - The queue is not fully lock-free in this release.
  - The exact worst-case time of job posting must be inspected and measured.
  - If our audio architecture requires a strictly bounded/lock-free callback,
    consider an application-owned handoff or custom job-processing design.
  - Do not assume that "the expensive decode runs on a worker" means every
    operation triggered by streaming is free of synchronization on the
    audio thread.

M. IMPORTANT DISTINCTIONS / DOCUMENTATION ISSUES
------------------------------------------------

1. Resource Manager readiness differs by resource type:
   - in-memory asynchronous decoded buffer: MA_SUCCESS after entire file
     decoding;
   - asynchronous stream: MA_SUCCESS once the first page is ready.
   Do not use one ambiguous "fully loaded" state for both.

2. Data Source partial-read semantics need source-specific handling:
   - generic introductory text treats fewer frames than requested as end;
   - the streaming implementation section allows fewer frames with
     MA_SUCCESS because only currently available frames are returned.
   Verify the implementation and use result code plus source type/state.

3. Flag spelling discrepancy:
   - flag list: MA_RESOURCE_MANAGER_DATA_SOURCE_FLAG_ASYNC;
   - one prose occurrence: MA_RESOURCE_MANAGER_DATA_SOURCE_ASYNC.
   Verify the header macro definition before use.

4. Two non-blocking flag spellings appear:
   - MA_RESOURCE_MANAGER_FLAG_NON_BLOCKING in the Resource Manager config
     example;
   - MA_JOB_QUEUE_FLAG_NON_BLOCKING in the job queue implementation notes.
   Do not confuse them; trace declarations and exact configuration scope.

5. WAIT_INIT is listed among Resource Manager data-source flags but is not
   explained in this section. Inspect its actual implementation and tests.

6. The Resource Manager's path-hash identity, reference counting and VFS
   concurrency rules need independent verification; do not assume a general
   asset cache with permanent residency.

N. RECOMMENDATIONS FOR CARNIVORES REMASTERED
-------------------------------------------

1. Treat the Resource Manager as a useful reference/design component, not
   automatically as the complete asset-management architecture for the
   game.

2. Define separate asset states such as:
   - registered/known;
   - requested;
   - file/decoder initialized;
   - initial data ready;
   - fully decoded/resident;
   - streaming/refilling;
   - failed/cancelled;
   - released.
   Adapt the exact state machine after inspecting implementation behavior.

3. Keep asset lifetime separate from voice lifetime:
   - an asset/resource may remain resident;
   - individual playback instances own separate cursors/state;
   - streams have their own buffers and job lifecycle.

4. Consider the custom VFS route for archive-backed game assets. This can
   keep archive parsing and file access outside the decoder and mixer.

5. Consider custom decoded/encoded registration where the game asset layer
   already owns stable memory. Remember miniaudio does not copy those bytes.

6. Evaluate whether our own job system should own Resource Manager jobs.
   The manual explicitly supports jobThreadCount = 0 and manual job
   processing; this may avoid redundant thread pools and improve centralized
   scheduling. Verify shutdown, wake-up, backpressure and queue semantics
   before selecting it.

7. Keep heavy file I/O and decoding out of the audio callback. More
   importantly, inspect operations that the stream path itself performs
   from the audio thread, such as posting refill jobs.

8. Streaming is a memory/performance tradeoff:
   - likely useful for long music tracks;
   - generally inefficient for short sounds;
   - each stream instance has bounded page storage and refill overhead.
   Determine policies by asset category and measured memory/CPU behavior.

9. Do not blindly adopt the internal two-page/one-second implementation as
   our own engine design. Measure the required latency, memory, page size
   and refill cadence across desktop and mobile targets.

10. Use an explicit long-lived resource cache or asset residency policy if
    reference-count unload-at-zero behavior causes excessive repeated
    loading.

11. Keep custom VFS, custom decoders and registered memory buffers as
    separate integration options. Each has different ownership and
    concurrency responsibilities.

12. If deterministic or low-latency audio is a priority, test queue-full
    behavior, worker starvation, VFS delays, page starvation and teardown
    under load before using Resource Manager streaming in production.

O. FOLLOW-UP IMPLEMENTATION VERIFICATION
----------------------------------------

1. Inspect ma_resource_manager_config and all initialization/uninitialization
   paths, including partial failure cleanup.
2. Inspect the exact definitions and behavior of all five documented data
   source flags, especially WAIT_INIT.
3. Verify the ASYNC macro spelling against the actual preprocessor
   definition.
4. Trace MA_RESOURCE_MANAGER_FLAG_NON_BLOCKING and
   MA_JOB_QUEUE_FLAG_NON_BLOCKING to identify their separate roles.
5. Inspect job queue capacity, overflow/backpressure behavior, spinlock
   critical sections, semaphore signaling and shutdown protocol.
6. Verify custom job-thread behavior with multiple workers and the persistent
   MA_JOB_TYPE_QUIT queue event.
7. Trace per-object job execution counters, requeueing and the 32-bit ABA
   mitigation counter.
8. Determine exact callback thread context for init/done notifications and
   test notification lifetime under cancellation and shutdown.
9. Verify fence initialization, counter increments/decrements, multiple
   resource submissions, failure signaling and destruction requirements.
10. Inspect custom VFS requirements, including concurrent VFS calls and
    serialized access to one file object.
11. Verify data-buffer path normalization, hash function, BST collision
    behavior, reference-count ownership and unload timing.
12. Inspect register_decoded_data(), register_encoded_data(),
    register_file() and matching unregister functions; determine whether
    unregister waits for outstanding references.
13. Verify that self-managed registered memory is never copied and identify
    all cases where the caller must keep it alive.
14. Trace known-length and unknown-length decode allocation, paged buffer
    growth, memory initialization, overflow checks and cleanup on failure.
15. Verify ma_resource_manager_data_source_result() behavior for both
    in-memory resources and streams.
16. Inspect get_available_frames() and the exact availability semantics
    around page boundaries.
17. Trace stream buffer page size/depth, initial prefill, refill scheduling,
    underrun behavior and asynchronous seeking.
18. Verify stream read result codes for temporary starvation, partial reads,
    final EOF and read-during-seek.
19. Trace stream uninitialization and establish exactly which pending jobs
    must finish before return.
20. Verify whether any resource-manager or stream operations can block,
    allocate, lock or release semaphores on the audio callback path.
21. Stress-test short looping streams with and without LOOPING during
    initialization.
22. Stress-test many concurrent streams, many short asynchronous loads,
    slow VFS reads, queue saturation and shutdown with outstanding work.
23. Compare the Resource Manager's job integration with the project's own
    job-system architecture before choosing internal versus self-managed
    worker threads.

Section 6 conclusion:
- Resource Manager provides reference-counted in-memory buffers and
  bounded-page data streams through a common data-source interface.
- Decoded output can be normalized to a chosen format/channel count/sample
  rate at load time to reduce conversion work during mixing.
- Custom decoder backends and custom VFS integration are supported.
- Asynchronous work is handled by a configurable job system, and the
  application may self-manage workers by setting jobThreadCount to zero.
- In-memory data buffers are cached by a 64-bit file-path hash and unloaded
  when their reference count reaches zero; this is not a permanent cache.
- Asynchronous loading distinguishes decoder initialization from complete
  decoding, and supports fences and per-resource notifications.
- Data streams use two pages per instance, with one-second pages by default
  in this release, and refill through background jobs.
- Stream reads may return MA_BUSY or a successful partial read due to
  temporary data availability; do not equate every short read with EOF.
- Stream refill jobs may be posted from the audio thread, and stream
  uninitialization blocks until cleanup work completes. These are important
  real-time/lifecycle constraints.
- The job queue is fixed-capacity and not fully lock-free; it uses a spinlock
  and semaphore/wakeup mechanisms.
- Section 6 is REVIEWED at the documentation level. Implementation
  verification and all stress tests remain open; no source code was
  modified.

======================================================================
SECTION 7 REVIEW — NODE GRAPH
======================================================================

Source:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Upstream source: https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L2027-L2497
- Reviewed documentation ranges:
  - 7. Node Graph: approximately lines 2027-2364
  - 7.1 Timing: approximately lines 2366-2415
  - 7.2 Thread Safety and Locking: approximately lines 2417-2497

Review status:
- Documentation review: REVIEWED.
- Implementation trace of graph traversal, attachment lists, node processing,
  scheduling and synchronization: NOT STARTED.
- No source code or build configuration was modified.

A. SECTION 7 — GRAPH MODEL AND AUDIO ROUTING
--------------------------------------------

1. Core graph model
- miniaudio uses a node-graph routing model.
- Each node processes input audio and produces output audio.
- A node's output buses can be attached to input buses of other nodes.
- Multiple outputs can connect to one input bus; their signals are mixed
  before that receiving node performs its processing.
- A typical graph starts with one or more data-source nodes and ends at a
  special endpoint node.
- The endpoint represents the final output point from which graph audio is
  read.
- A node can implement its own effect or processing operation.
- Engineering implications:
  - Treat routing topology separately from source identity and playback
    voice state.
  - Mixing happens at receiving input buses before the receiving node's
    processing callback.
  - A graph can branch and recombine; it is not necessarily a simple linear
    chain.
  - Avoid assuming every node is an effect. Some nodes can route, duplicate,
    track timing or act as grouping/mixing points.
  - Keep graph topology changes in a controlled non-real-time path unless
    the exact operation has been proven safe and bounded.

2. Buses and channel compatibility
- Each node has a number of input buses and output buses.
- An output bus connects to an input bus.
- Multiple output buses can attach to the same input bus; the inputs are
  mixed before processing.
- The output channel count of a source bus must match the channel count of
  the destination input bus. If they do not match, attachment fails.
- The receiving node's input channel configuration and output channel
  configuration may differ. The manual says miniaudio automatically
  converts input data to the output channel count before processing.
- The manual's generic prose about input-bus channel counts is clarified by
  the custom-node discussion: custom nodes can configure different channel
  counts for individual input buses and output buses. Every connection to a
  particular input bus must satisfy that bus's own channel-count contract.
- Channel counts cannot be changed after a node is initialized.
- Engineering implications:
  - Define bus layouts at node creation time.
  - Validate source-output channel count against destination-input channel
    count before attachment.
  - Do not expect a mismatched connection to be silently attached and
    repaired later.
  - Keep channel conversion distinct from sample-rate conversion.
  - Do not build assumptions that all buses on a custom node must have one
    global channel count; the manual's custom-node example permits per-bus
    counts.
  - Verify the exact automatic input-to-output conversion path and costs
    before depending on it for large graphs.

B. NODE GRAPH INITIALIZATION AND ENDPOINT
----------------------------------------

- A ma_node_graph object is a container around the complete graph.
- The maintainer says it is required for certain thread-safety concerns.
- The graph is initialized with ma_node_graph_config_init(channelCount)
  and ma_node_graph_init().
- The channel count passed to the graph config becomes the channel count of
  the endpoint.
- The endpoint is a special node with one input bus and one output bus;
  both have the channel count configured for the graph.
- Nodes attached directly to the endpoint must produce that same channel
  count on their output bus.
- ma_node_graph_read_pcm_frames() reads the final graph output.
- Reading starts from the endpoint and pulls data recursively from its
  input attachments, then their input attachments, and so forth.
- At the beginning of the graph there is usually a source node with no
  inputs, which obtains data from an underlying source.
- The underlying source need not literally be a ma_data_source, although
  ma_data_source_node is provided for that use.
- Engineering implications:
  - The graph is pull-based: reading at the endpoint drives upstream
    processing through the connected graph.
  - A node that is disconnected from the graph is not necessarily processed
    just because it exists.
  - Graph channel count is an architectural configuration, not a value to
    change dynamically after graph initialization.
  - Verify initialization and teardown order for the graph and every node
    attached to it.

C. GRAPH DATA FORMAT AND SAMPLE RATE
-----------------------------------

- The manual states that graph audio data is always floating point
  (ma_format_f32).
- The graph's output channel count is the channel count configured for the
  graph/endpoint.
- The sample rate is defined by the underlying data sources.
- The application is responsible for ensuring sources use a consistent
  and appropriate sample rate.
- A ma_data_source_node requires the underlying data source to output
  ma_format_f32; otherwise its initialization fails.
- Engineering implications:
  - The graph's common processing representation is f32 PCM.
  - Convert integer or other input formats before they enter a data-source
    node, or use an appropriate source/conversion stage.
  - Do not assume the graph automatically resamples sources that have
    different sample rates.
  - Establish one graph sample-rate policy and ensure every source feeding
    that graph is compatible.
  - Verify how custom nodes handle sample rate and whether they preserve or
    intentionally change processing rate.

D. STOCK DATA SOURCE NODE AND CONNECTION MANAGEMENT
---------------------------------------------------

1. ma_data_source_node
- ma_data_source_node is a stock node that reads from a ma_data_source.
- It has one output bus and no input buses.
- The output channel count is determined by its configuration.
- The underlying data source must output f32.
- A newly initialized data-source node is not attached to the graph by
  default.
- Attach its output bus to another node's input bus using
  ma_node_attach_output_bus().
- The manual shows directly attaching it to the graph endpoint.
- Engineering implications:
  - Node initialization and graph attachment are separate operations.
  - A successfully initialized source node may still be disconnected and
    therefore not contribute to graph output.
  - Check all attachment results.
  - Detach/reconnect deliberately when routing topology changes.

2. Detach and reattach
- ma_node_detach_output_bus() detaches one output bus.
- ma_node_detach_all_output_buses() detaches all outputs.
- Calling ma_node_attach_output_bus() for an already connected output bus
  can move it to another attachment; a prior explicit detach is not needed.
- Engineering implications:
  - Re-routing can be performed through the attachment API, but it is still
    a graph topology mutation with synchronization and possible waiting
    costs as described in Section 7.2.
  - Do not initiate graph rewiring from real-time processing callbacks.
  - Verify the return values and current attachment state for every change.

E. CUSTOM NODE IMPLEMENTATION
-----------------------------

1. Vtable design
- Custom processing nodes are implemented with a ma_node_vtable.
- The example vtable includes:
  - processing callback;
  - optional callback for calculating input frames required for an output
    frame request;
  - number of input buses;
  - number of output buses;
  - node flags.
- The vtable normally has static storage duration.
- Engineering implications:
  - Keep vtable storage alive for every node that refers to it.
  - Treat the vtable as type-level behavior shared by instances, while
    per-instance mutable state belongs in the custom node object.
  - Verify the exact callback signatures and whether any vtable members may
    be NULL for each node configuration.

2. Processing callback contract
- The processing callback receives arrays of input and output buffers,
  together with frame-count information for each bus.
- Each input bus has its own stream of input data; each output bus has its
  own output buffer.
- On entry:
  - pFrameCountIn gives the number of input frames available for each input
    buffer;
  - pFrameCountOut gives the capacity of each output buffer.
- On return:
  - pFrameCountIn must indicate how many input frames the node consumed;
  - pFrameCountOut must indicate how many output frames the node produced.
- The manual says to process as many frames as possible.
- If input and output run at the same processing rate, the example says the
  node can process the exact output frame count.
- If the node resamples, it must correctly report both consumed input
  frames and produced output frames.
- Engineering implications:
  - Never confuse output capacity with output frames actually produced.
  - Do not claim to have consumed frames that were not processed.
  - Do not write beyond output capacity.
  - Resampling nodes require explicit accounting of input consumption and
    output production.
  - Test zero-frame, partial-frame and unequal-rate cases.

3. Custom-node bus counts
- The vtable normally specifies fixed input/output bus counts.
- If a node needs a variable number of buses per instance, the corresponding
  vtable count can be set to MA_NODE_BUS_COUNT_UNKNOWN.
- The variable bus count must then be supplied in ma_node_config.
- Channel-count arrays must have one element for every configured bus.
- When the vtable specifies an explicit count, inputBusCount/outputBusCount
  in the config must be left at their defaults; the manual warns not to
  override them.
- Engineering implications:
  - Use fixed vtable counts when node topology is fixed.
  - Use MA_NODE_BUS_COUNT_UNKNOWN only when per-instance variable bus counts
    are genuinely needed.
  - Validate channel-array lengths against the effective bus counts.
  - Do not set bus-count fields inconsistently with the vtable.

4. Custom-node object layout
- A custom structure should embed ma_node_base as its first member.
- This makes it compatible with the generic ma_node APIs.
- The remaining members may hold the custom node's own processing state.
- Engineering implications:
  - Preserve the first-member requirement.
  - Follow Section 1 object address-stability/no-copy rules.
  - Keep effect state, filter history, delay buffers and other mutable
    processing data owned by the correct node instance.
  - Ensure the node's processing callback cannot access state after that
    state has been destroyed.

5. Per-bus channel layouts and upstream mixing
- The manual says channel counts are determined by the node config.
- All connections attached to a particular input bus are pre-mixed by
  miniaudio before the custom node callback runs.
- The config can specify different channel counts for individual input and
  output buses.
- The effect itself must correctly handle the configured layouts; if it
  cannot, initialization should return an error.
- Engineering implications:
  - The callback receives already-mixed input per bus, not one separate
    callback input for every upstream connection.
  - If the effect needs to identify individual sources independently, do
    not connect them all to the same bus and expect separate buffers.
  - Use separate buses or distinct upstream nodes when independent source
    identity is required.
  - Validate supported channel layouts during node initialization, rather
    than discovering unsupported layouts during real-time processing.

F. CUSTOM NODE FLAGS
-------------------

1. MA_NODE_FLAG_PASSTHROUGH
- Intended for nodes that do no audio processing and primarily handle
  tracking time, events or similar behavior.
- Also used by the internal endpoint.
- Must have exactly one input bus and one output bus.
- Input and output bus channel counts must be identical.
- The node passes input directly to output.
- Engineering implication:
  - Do not set this flag on a node that filters, mixes, changes format,
    changes channel count or otherwise transforms the audio.

2. MA_NODE_FLAG_CONTINUOUS_PROCESSING
- Causes the processing callback to be invoked even when no data is
  available from input attachments.
- Without it, a node with inputs may not be processed when no inputs are
  connected or they produce no data.
- The maintainer identifies echo tails as a use case: the source may end,
  but the effect still has buffered output to emit.
- It can also be useful for nodes that must process even when no inputs are
  attached.
- Engineering implication:
  - Stateful effects with tails (delay, echo, reverb-like processing) may
    need continuous processing.
  - A normal source-following effect may not need it.
  - Verify how long such nodes continue running and how they signal that
    their tail is exhausted.

3. MA_NODE_FLAG_ALLOW_NULL_INPUT
- Used in conjunction with CONTINUOUS_PROCESSING.
- When set, ppFramesIn is NULL if no input frames are available.
- When unset, silence is supplied to the processing callback instead.
- Engineering implications:
  - A custom node must explicitly handle the selected no-input contract.
  - Do not dereference input pointers when null input is permitted and no
    data is available.
  - If silence is supplied instead, do not assume it indicates a real
    upstream source producing zeros; it may mean no frames were available.
  - Only use this flag with the continuous-processing behavior as
    documented.

4. MA_NODE_FLAG_DIFFERENT_PROCESSING_RATES
- Tells miniaudio that input and output are processed at different rates.
- The manual says to set it on nodes that perform resampling.
- Engineering implications:
  - Ensure the vtable's optional input-frame requirement calculation and
    callback frame accounting match the flag.
  - Test rate ratios, fractional positions, boundary frames and buffering.

5. MA_NODE_FLAG_SILENT_OUTPUT
- Declares that the node produces only silent output.
- The manual gives an example of a branch that exists for another purpose,
  such as outputting a stream to a file, without contributing to the final
  audible mix.
- When set, miniaudio ignores the node's output buffer; the callback should
  avoid writing to it.
- Engineering implications:
  - This is useful for monitoring, metering, analysis or auxiliary branches
    whose output should not affect the final audible mix, subject to the
    actual node behavior.
  - Do not combine this flag with an expectation that callback-written
    output samples will be heard or propagated as normal audio.

G. SPLITTER NODE AND PARALLEL EFFECT PATHS
-----------------------------------------

- ma_splitter_node is a stock node with one input bus and two output buses.
- It duplicates the incoming stream to both outputs.
- The manual shows connecting the two outputs to different downstream
  nodes, for example:
  - one branch to the endpoint;
  - one branch to an effect node.
- Each output bus has an independently configurable volume through
  ma_node_set_output_bus_volume().
- Engineering implications:
  - A splitter provides parallel routing, not an independent source
    playback; both branches originate from the same incoming stream.
  - This is suitable for dry/wet parallel effects, separate monitoring
    branches, or alternate processing paths.
  - Independent per-branch gain allows blending or attenuating those paths.
  - Verify whether downstream branches stay synchronized in frame
    consumption, especially when one branch has different processing rates
    or buffering behavior.

H. NODE STATE AND GROUP CONTROL
-------------------------------

- Nodes can be set to started or stopped using ma_node_set_state().
- The default state is started.
- A started but disconnected node is not invoked by the graph merely by
  existing.
- When a node is stopped, data is not read from any of its input
  connections.
- The manual identifies this behavior as useful for stopping a group of
  sounds atomically.
- Initial state can be set through nodeConfig.initialState.
- Specialized stock-node configurations contain a nodeConfig member; the
  initial state should be set through that nested config.
- The manual explicitly warns not to modify the vtable member of the
  nodeConfig object for specialized nodes such as ma_data_source_node and
  ma_splitter_node.
- Engineering implications:
  - Graph connectivity and node state are separate controls.
  - A started node does not imply it is actively processing.
  - Stopping a group node can stop upstream reads for the group, which may
    be useful for pausing/routing groups without individually stopping
    every source.
  - Verify whether stopping nodes affects local clocks and buffered effect
    tails as expected.
  - Configure stock nodes through their supplied config structures without
    replacing their internal vtable.

I. 7.1 — TIMING: GLOBAL AND LOCAL CLOCKS
----------------------------------------

1. Global clock
- One global clock exists per node graph.
- ma_node_graph_read_pcm_frames() advances the global clock.
- Scheduled node state changes must use the global clock because the local
  clock does not advance while the node is stopped.
- ma_node_graph_get_time() retrieves the global time.
- ma_node_graph_set_time() sets the global time.
- The manual notes that setting it may be useful for seeking on a global
  timeline.

2. Local clock
- Every node has a local clock.
- It advances only when that node's processing callback is invoked.
- It advances based on output frame count.
- ma_node_get_time() and ma_node_set_time() retrieve/set local time.
- Engineering implications:
  - Global time measures graph frame consumption; local time measures
    processing progress for a particular node.
  - A stopped/disconnected/uninvoked node may not advance its local time.
  - Use global time for scheduling across stopped and started states.
  - Use local time only when node-specific processing progress is intended.

3. Data races around clocks
- The manual says both clocks are advanced by the audio thread.
- Calls to get/set times from other threads can race with audio-thread
  updates.
- The maintainer says the ideal approach is to avoid calling these APIs
  outside node processing callbacks, which run on the audio thread.
- Engineering implications:
  - Do not treat clock getters/setters as automatically thread-safe merely
    because they are simple API calls.
  - If the game/control thread needs the current audio time, establish a
    documented atomic snapshot/message mechanism or use an API contract
    verified in the implementation.
  - Prefer scheduling timing changes through a thread-safe command path or
    from a processing callback after verifying exact semantics.
  - Keep global audio-frame time distinct from wall-clock time and game
    simulation ticks.

4. Scheduled node state changes
- The graph supports scheduled node start and stop.
- Only one scheduled start and one scheduled stop can be pending per node.
- The mechanism is intended for frame-exact state transitions.
- Without scheduling, node state changes are limited to the granularity of
  a ma_node_graph_read_pcm_frames() call, typically several milliseconds.
- APIs:
  - ma_node_set_state_time();
  - ma_node_get_state_time().
- Times are absolute and based on the graph's global clock.
- The manual provides both absolute examples and examples that add a
  relative delay to the current global time.
- Timing may not be 100% exact because of multithreading.
- For higher precision, the maintainer suggests scheduling from within a
  processing callback, possibly using a passthrough trigger node.
- Engineering implications:
  - A node cannot hold an arbitrary queue of many future state transitions
    through this interface; only one start and one stop schedule are
    supported at a time.
  - Build a higher-level event scheduler if the game requires many timed
    changes for the same node.
  - Validate future schedule replacement/cancellation semantics.
  - Use graph frame time for frame-domain scheduling and synchronize with
    gameplay time deliberately.
  - Do not promise sample-accurate external timing solely from this
    multithreaded scheduling API.

J. 7.2 — THREAD SAFETY AND LOCKING
----------------------------------

1. Lock-free graph reading
- The maintainer's goal is for ma_node_graph_read_pcm_frames() to execute
  without locks on the audio thread.
- The documentation explicitly distinguishes:
  - graph read/processing: expected to be lock-free;
  - attach/detach/uninit: use locks to simplify implementation.
- The graph API as a whole is NOT entirely lock-free.
- Engineering implications:
  - State precisely which API is expected to be lock-free; do not call the
    whole graph system lock-free.
  - Keep topology changes away from the audio callback.
  - Verify any additional synchronization introduced by custom nodes or
    underlying sources; a lock-free graph traversal does not make every
    callback operation lock-free.

2. Node uninitialization and memory safety
- The main difficulty is preventing a node's memory from being freed while
  the audio thread is still processing it.
- A node being processed may be referenced through its output and input
  buses while graph reading recursively traverses upstream nodes.
- The uninitialization process must delay returning until the audio thread
  has finished using the node.
- miniaudio achieves this by detaching output buses and waiting for the
  relevant processing to finish, then detaching input attachments and
  performing final cleanup.
- ma_node_uninit() is simplified by relying on the detach behavior.
- Engineering implications:
  - Node memory must remain alive until detach/uninit returns.
  - Do not free custom node state immediately after requesting detach.
  - Never perform blocking node teardown from the audio callback.
  - Ensure external references to the node are invalidated only after safe
    uninitialization has completed.
  - Coordinate the lifetime of attached data sources and effect buffers
    with their node.

3. Detachment can block
- ma_node_detach_output_bus() may wait until the audio thread finishes
  processing that output bus.
- Worst-case documented behavior: it can take as long as the processing
  work associated with that output bus, including recursive processing of
  its upstream inputs.
- Detaching an early node such as a data source is expected to be cheaper
  than detaching a high-level node near the endpoint.
- For mass detachment, the maintainer recommends starting at the lowest
  nodes in the graph and working toward the final endpoint.
- Do not try to detach the graph endpoint.
- If the audio thread is not running, detachment is described as fast, and
  order does not matter.
- Engineering implications:
  - Graph teardown is a synchronization operation and may have significant
    latency.
  - Batch teardown should proceed from upstream/source nodes toward
    downstream/final nodes.
  - Never block an audio callback waiting for itself to finish processing.
  - Plan engine shutdown so device/audio processing is stopped or otherwise
    synchronized before destructive graph changes where appropriate; verify
    the correct exact order in implementation.
  - Do not assume every node detach has equal cost.

4. Why detach waits for all input attachments
- The maintainer explains that a node may have multiple input attachments.
- If processing were terminated halfway through those inputs, some
  underlying data sources might already have been read while others had
  not.
- This could desynchronize data sources if the node is later detached and
  reattached.
- The current implementation waits for input processing to complete to
  avoid that risk.
- The manual mentions a possible future/alternative option to terminate
  processing before all input attachments are processed, but it is not
  presented as an implemented public behavior in this version.
- Engineering implications:
  - Preserve consistent frame consumption across mixed input sources.
  - Do not assume it is safe to interrupt a node halfway through its
    upstream inputs.
  - Treat the mentioned alternative as a design idea only, not an available
    flag/API.

5. Attach/detach locking
- Attaching and detaching use spinlocks.
- There is a lock for each input bus and output bus.
- When attaching an output bus to an input bus, both buses are locked.
- The manual says these locks protect attachment changes across different
  threads and do not affect ma_node_graph_read_pcm_frames().
- Engineering implications:
  - Concurrent graph topology edits may contend on per-bus spinlocks.
  - Do not perform high-frequency graph mutations without measurement.
  - A control-thread command queue that batches topology changes may be
    preferable to many independent operations from arbitrary threads.
  - Confirm lock ordering and deadlock behavior in implementation before
    allowing multiple concurrent graph editors.

6. Attachment-list implementation
- Each input bus owns a linked list of output buses attached to it.
- The list is doubly linked:
  - each item has next and previous pointers;
  - previous is used for fast detachment;
  - traversal uses only forward iteration.
- The implementation intentionally restricts operations:
  - iteration is forward only;
  - new items are added at the head of the list.
- During attachment, local next/previous links are prepared first, then an
  atomic exchange inserts the item at the head.
- The audio-thread iterator only follows forward links, so it does not need
  the previous pointer for traversal.
- The maintainer uses this property so insertion can become visible to the
  iterator through a single atomic head-pointer update, even if the next
  item's previous pointer is updated afterward.
- A corresponding principle applies to detach.
- Engineering implications:
  - This is an implementation-specific concurrency design, not a general
    permission to edit the attachment list directly.
  - Never bypass the public attach/detach APIs or mutate the links manually.
  - Preserve forward traversal assumptions if reviewing or proposing
    changes to this implementation.
  - Verify memory ordering and safe reclamation in the actual source rather
    than relying only on the prose description.
  - The atomic list update does not remove the need for the documented
    detach wait before freeing node memory.

K. IMPORTANT DESIGN RECOMMENDATIONS FOR CARNIVORES REMASTERED
-----------------------------------------------------------

1. Use the graph as a processing/routing architecture, not as the complete
   game acoustic simulation. It can mix and process PCM, but the game must
   supply environmental propagation, terrain interaction, creature hearing,
   sound-event history and gameplay reactions separately.

2. Separate routing buses from game categories and entity identity. A bus is
   a configured audio input/output path, not automatically an SFX/music
   category or a creature/player identifier.

3. Define graph topology before initializing nodes because bus counts and
   channel counts cannot be changed after initialization.

4. Standardize the graph's PCM representation (f32) and sample rate. Convert
   source format/channel/rate deliberately before connecting incompatible
   sources.

5. Build specialized custom nodes for processing units that have clear
   independent responsibilities. Keep each node's state per instance and
   its vtable static/long-lived.

6. A custom node that needs independent access to multiple upstream sources
   must use separate input buses; multiple sources attached to one bus are
   mixed before the callback and lose per-source separation at that point.

7. Use splitter-based branching for dry/wet paths, monitoring, analysis or
   parallel effects. Set per-output-bus gains deliberately.

8. Stateful effects with output tails, such as echo/delay, may require
   CONTINUOUS_PROCESSING so they can finish processing after input ends.
   Decide whether no-input is represented as NULL or silence and implement
   both cases safely if the node supports both modes.

9. Treat start/stop state, graph attachment, and source playback state as
   separate concepts. A started node can be disconnected; a stopped node
   does not read upstream data.

10. Keep scheduling in a graph-frame time domain and build a deliberate
    synchronization bridge to game simulation time. Do not assume the graph
    clock is wall time.

11. Keep graph read lock-free by avoiding topology edits during audio
    processing. Route attach/detach/uninit requests through a control thread.

12. Node teardown must be designed around safe memory reclamation. Detach
    and uninit may wait for audio processing to finish; only free custom node
    storage after uninit returns.

13. For large graph shutdowns, detach upstream/source nodes first and move
    toward downstream nodes. Do not detach the endpoint.

14. Because the graph clock and node clocks are audio-thread-owned, use
    verified synchronization or an audio-thread command/event mechanism for
    external readers/writers.

15. If strict callback timing is required, avoid using graph attachment,
    detachment or node destruction inside the callback; these operations
    have locks or waiting behavior.

L. FOLLOW-UP IMPLEMENTATION VERIFICATION
----------------------------------------

1. Inspect ma_node_graph_config and verify endpoint input/output channel
   counts and graph initialization/deinitialization behavior.
2. Trace graph read recursion and verify actual floating-point format and
   sample-rate assumptions.
3. Inspect channel conversion performed between each node's input/output
   buses and the exact rules for attached channel-count compatibility.
4. Inspect ma_data_source_node initialization and verify the f32 requirement,
   data-source lifetime and source read semantics.
5. Verify attach/detach behavior, moving an already attached output bus and
   multiple outputs attached to one input bus.
6. Inspect custom node vtable signatures, optional input-requirement
   callback and frame-count semantics.
7. Verify fixed versus variable bus-count configuration and the required
   channel-array sizes.
8. Verify the first-member ma_node_base layout and node object address
   stability for custom node implementations.
9. Trace each MA_NODE_FLAG and test its exact behavior, especially
   CONTINUOUS_PROCESSING, ALLOW_NULL_INPUT, DIFFERENT_PROCESSING_RATES and
   SILENT_OUTPUT.
10. Inspect splitter routing, branch synchronization and output-bus volume.
11. Verify node started/stopped state, initialState and interaction with
    upstream data-source reads.
12. Trace global/local clock increments, setter/getter synchronization and
    exact scheduled-state replacement/cancellation rules.
13. Verify whether only one scheduled start and one scheduled stop can be
    pending, and what happens when another is submitted.
14. Inspect graph read locking and prove the exact lock-free scope.
15. Trace per-bus spinlock acquisition order and possible contention/deadlock
    across multiple topology-editing threads.
16. Inspect detach wait implementation and worst-case duration under
    expensive/custom node processing.
17. Verify node uninitialization and memory reclamation while the graph is
    actively being read.
18. Test mass detachment in upstream-to-downstream order and document safe
    shutdown when the audio device is still running.
19. Inspect atomic list operations, memory ordering and safe iteration
    during concurrent attach/detach.
20. Stress-test many sources, multiple branches, continuous-processing
    effects, concurrent topology requests and shutdown under load.

M. SECTION 7 CONCLUSION
----------------------
- The Node Graph is a pull-based routing and processing graph: reading the
  endpoint recursively pulls data through upstream nodes.
- Multiple sources attached to one input bus are mixed before that node's
  processing callback.
- Bus/channel layout is established during node initialization; connection
  channel counts must match.
- Graph audio is f32, while sample rate comes from underlying sources and
  must be consistent.
- Custom nodes implement processing through a vtable and must embed
  ma_node_base as their first member.
- Processing callbacks must report actual input consumption and output
  production; resampling nodes need different-rate handling.
- Node flags control passthrough, continuous processing, null-input behavior,
  different processing rates and silent output.
- Splitter nodes support parallel processing branches.
- Global graph time and per-node local time advance differently; clocks are
  updated by the audio thread and can race with external accesses.
- Scheduled node changes are based on global time, with one start and one
  stop schedule per node; multithreading can make timing less than perfectly
  exact.
- ma_node_graph_read_pcm_frames() is intended to be lock-free, but graph
  attachment, detachment and uninitialization use spinlocks.
- Detaching nodes may wait for audio processing to complete, and bulk
  teardown should begin upstream and move toward the endpoint; the endpoint
  itself must not be detached.
- Section 7 is REVIEWED at the documentation level. Implementation
  verification and concurrency tests remain open; no source code was
  modified.

======================================================================
SECTION 8 REVIEW — DECODING
======================================================================

Source:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Upstream source: https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L2498-L2659
- Reviewed documentation ranges:
  - 8. Decoding: approximately lines 2498-2589
  - 8.1 Custom Decoders: approximately lines 2591-2659

Review status:
- Documentation review: REVIEWED.
- Implementation trace of decoder selection, output conversion, callback
  I/O, backend initialization and custom-backend cleanup: NOT STARTED.
- No source code was modified.

A. SECTION 8 — DECODER PURPOSE AND INDEPENDENCE
----------------------------------------------

- ma_decoder is the API used to read/decode audio files.
- The maintainer explicitly says decoders are decoupled from audio devices
  and can be used independently.
- Built-in decoding support listed in this release:
  - WAV
  - MP3
  - FLAC
- Individual built-in decoders can be disabled through:
  - MA_NO_WAV
  - MA_NO_MP3
  - MA_NO_FLAC
- These definitions are applied to the miniaudio implementation build.
- Engineering implications:
  - Decoding should be treated as an independent asset/codec operation,
    not something that requires a playback device.
  - We can decode or inspect assets during loading, offline processing or
    tooling without opening a sound device.
  - Do not infer that a format is supported merely because it is a common
    format or because a decoder library exists elsewhere in the repository.
    Only registered/built-in decoder implementations are available to the
    corresponding build.
  - Keep codec support decisions in the build/asset-format policy.
  - Disable unused built-in formats only after reviewing the game's asset
    requirements and any tools/workflows that depend on them.

B. DECODER INITIALIZATION SOURCES
---------------------------------

The documentation lists three initialization entry points:

1. ma_decoder_init_file()
   - Initializes a decoder from a file path.

2. ma_decoder_init_memory()
   - Initializes a decoder from a block of memory.

3. ma_decoder_init()
   - Initializes a decoder using data supplied through callbacks.

- The decoder must be uninitialized with ma_decoder_uninit() when it is no
  longer needed.
- Engineering implications:
  - A decoder can consume data from the filesystem, memory or an
    application-defined I/O source.
  - This is useful when assets are stored in archives or custom containers.
  - The callback-based route should be examined alongside the VFS and
    custom-decoder routes; these abstractions may solve related but distinct
    integration problems.
  - Keep file/memory/callback source lifetimes valid for the decoder's
    entire lifetime.
  - Apply Section 1 object rules: allocate decoder storage and keep its
    address stable; do not copy an initialized decoder.
  - Always pair successful initialization with exactly one uninitialization.

C. DECODER OUTPUT CONFIGURATION
-------------------------------

- Decoder initialization optionally accepts a ma_decoder_config pointer.
- The config can specify:
  - output sample format;
  - output channel count;
  - output sample rate;
  - output channel map.
- The manual shows:
    ma_decoder_config_init(ma_format_f32, 2, 48000)
  which requests floating-point, two-channel output at 48000 Hz.
- If NULL is passed for decoder config, the output format is the format
  provided by the selected decoding backend.
- Engineering implications:
  - Distinguish encoded/input format from decoded/output PCM format.
  - Do not assume the decoder output automatically uses the project's
    chosen mixer format unless a config explicitly requests it.
  - A configured decoder may provide a normalized output format useful for
    feeding a consistent graph/mixer.
  - Verify exactly which transformations are performed by decoder output
    configuration: sample-format conversion, channel mapping/conversion and
    resampling.
  - Check output buffer sizing and conversion costs for each transformation.
  - Preserve channel-map semantics; same channel count does not guarantee
    the same speaker/channel ordering.
  - Evaluate whether to normalize at decoder time, Resource Manager load
    time, or a later conversion stage; avoid accidentally performing the
    same conversion twice.

D. READING PCM FRAMES AND END-OF-DATA
------------------------------------

- ma_decoder_read_pcm_frames() reads decoded PCM frames.
- It reports how many frames were actually read through framesRead.
- If fewer frames are read than requested, the manual says the end has been
  reached.
- MA_AT_END is returned only when zero samples/frames were read and the end
  has been reached.
- Engineering implications:
  - Use framesRead as the authoritative amount of valid PCM output.
  - A final partial read can contain valid audio even if it is shorter than
    requested.
  - Process the valid frames before treating the decoder as exhausted.
  - Distinguish a zero-frame end result from a partial final read.
  - Compare this decoder contract with the specialized asynchronous
    Resource Manager stream semantics from Section 6; do not assume all
    source implementations report temporary unavailability identically.
  - Test empty files, exact-block endings, short final blocks and repeated
    reads after EOF.

E. SEEKING AND LOOPING
---------------------

- ma_decoder_seek_to_pcm_frame() seeks to an absolute PCM-frame position.
- The manual demonstrates seeking to frame zero to return to the beginning.
- Engineering implications:
  - Seeking is expressed in decoded PCM frames, not compressed file bytes
    or codec packet/frame positions.
  - Use the active decoder output sample rate and PCM frame model when
    converting time to a seek position.
  - Do not share one mutable decoder/cursor among concurrent independent
    voices by repeatedly seeking it; Section 4 explicitly recommends
    separate data-source/decoder instances for simultaneous playback.
  - Verify seek performance and support for each built-in/custom codec.
  - Test backward seeks, forward seeks, seeks near EOF and unsupported seek
    behavior for callback-backed sources.

F. DECODER BACKEND SELECTION
----------------------------

- miniaudio uses a trial-and-error technique to find a suitable decoding
  backend.
- The manual says this can be inefficient if the encoding type is already
  known.
- A specific encoding format can be supplied through the decoder config's
  encodingFormat member.
- ma_decoder_init_file() also uses the file extension to determine which
  decoding backend to prefer.
- Engineering implications:
  - When the asset system already knows an asset's format from verified
    metadata, pass the corresponding encoding hint where appropriate.
  - Do not trust file extensions as proof of content format; malformed or
    mislabeled assets still require safe validation.
  - Use the explicit encoding hint to reduce unnecessary backend probing,
    but verify the fallback/error behavior when the hinted backend rejects
    the content.
  - Keep in mind that the extension is described as influencing preference,
    not as an infallible content-identification system.
  - Inspect the order in which built-in and custom backends are attempted.

Documentation observation:
- The prose calls encodingFormat a variable in the "device config", but the
  example assigns decoderConfig.encodingFormat. This wording is likely an
  editorial mistake because the surrounding discussion concerns decoder
  initialization. Verify the actual member location/name in the header
  before using it. Do not copy the phrase "device config" into our code.

G. 8.1 — CUSTOM DECODERS
------------------------

1. Purpose and integration
- A custom decoder extends the ma_decoder API to support an encoding format
  not included among miniaudio's built-in formats.
- The manual highlights this as especially useful with ma_engine and
  ma_resource_manager because both use ma_decoder internally.
- Opus is given as an example of a format that can be added through a custom
  decoder.
- The repository is said to include an example Opus decoder in its extras
  folder using libopus and libopusfile.
- The earlier Resource Manager section also gives libvorbis/libvorbisfile
  and libopus/libopusfile as examples of custom decoder backends.
- Engineering implications:
  - Custom decoders are the documented extension route for making additional
    formats available through APIs that depend on ma_decoder.
  - This is particularly relevant if our asset catalog needs codecs beyond
    WAV, MP3 and FLAC.
  - Keep each external codec integration independently reviewable, including
    its license, version, build dependencies, memory ownership, thread
    safety and error handling.
  - Do not assume that adding an extras source file automatically registers
    that decoder with ma_decoder or Resource Manager; the backend vtable
    must be passed through the appropriate configuration.

2. Required custom-decoder architecture
- A custom decoder must implement a data source.
- It must provide a ma_decoding_backend_vtable and register the vtable in
  the decoder config.
- The manual shows an array of backend vtable pointers and assigns:
  - pCustomBackendUserData;
  - ppCustomBackendVTables;
  - customBackendCount.
- The custom decoder's onInit callback must produce a pointer to a
  ma_data_source implementing the custom decoder.
- This connects directly to Section 4: the custom decoder exposes decoded
  PCM through the common Data Source interface.
- Engineering implications:
  - The decoder backend should own the codec-specific state and present
    decoded PCM through the stable public data-source contract.
  - Downstream consumers should not need to know whether the data came from
    a built-in WAV/MP3/FLAC decoder or an external codec backend.
  - Keep codec parsing, decompression and container handling inside the
    decoder backend; do not leak codec internals into the mixer or gameplay
    sound systems.
  - Ensure the produced source reports accurate format, channels, sample
    rate, cursor/length and seek capabilities.

3. Decoding backend vtable members
The documented vtable contains five functions:

- onInit
- onInitFile
- onInitFileW
- onInitMemory
- onUninit

- Only onInit and onUninit are mandatory.
- The other functions are optional optimizations for file-path and memory
  initialization.
- If optional functions are absent, miniaudio provides a generic
  implementation.
- Engineering implications:
  - Implement the minimum required callbacks first.
  - Add specialized file/memory entry points only when they provide a real
    performance or integration benefit.
  - Do not duplicate common initialization logic across optional callbacks
    without a shared internal helper.
  - Verify how generic initialization adapts raw callbacks for the optional
    paths and whether file/memory metadata is preserved.

4. Raw-input callbacks
- onInit receives callbacks for reading raw encoded data from an arbitrary
  source.
- The custom decoder uses these callbacks to read/seek the encoded input
  and perform its decoding.
- pReadSeekTellUserData is passed to the relevant callback as the user-data
  context.
- Engineering implications:
  - Keep raw encoded input I/O distinct from decoded PCM output.
  - The decoder must correctly handle partial raw reads, seek/tell semantics
    and input errors.
  - Validate callback lifetime and user-data lifetime for the decoder's
    complete operation.
  - Test short reads, end-of-file, seek failures, truncated files and
    corrupt/malicious input.
  - Do not assume the raw-input callback is called only during
    initialization; the decoder may need it throughout its lifetime.

5. Decoder config hint
- onInit receives pConfig.
- The manual says this may be used to configure the backend.
- It is described as a hint and can be ignored.
- If particular config properties matter to the decoder, an optimal
  implementation should handle the relevant ones appropriately.
- Engineering implications:
  - Read the config fields that are meaningful to the codec backend.
  - Respect requested output format/channel/rate when feasible, or return a
    correct error when a requested configuration cannot be provided.
  - Be explicit about which fields the custom backend honors.
  - Verify whether miniaudio performs any conversion around a custom source
    that does not natively produce the requested output format.

6. Memory allocation callbacks
- If the custom decoder needs memory allocation, it should use the supplied
  pAllocationCallbacks where possible.
- Engineering implications:
  - Use the caller-provided allocation strategy for codec/backend-owned
    allocations when compatible.
  - Keep allocation and deallocation paired through the same allocator.
  - Do not mix custom allocator allocations with free() unless the contract
    explicitly allows it.
  - Verify how the supplied callback object is passed to all internal codec
    allocations and how partial failure cleanup is handled.

7. Initialization failure and backend fallback
- If custom decoder initialization fails:
  - leave ppBackend unset or set it to NULL;
  - clean up every partially allocated/initialized resource;
  - return the appropriate error result.
- When multiple custom backends are supplied, miniaudio attempts their
  vtables in the order they appear in the array.
- The manual emphasizes clean initialization routines because later
  backends may be attempted after one fails.
- Engineering implications:
  - Treat a failed onInit as a fully rolled-back transaction.
  - Never leave dangling backend pointers or partially live codec state.
  - Ensure that an attempted backend can fail without corrupting raw input
    state needed by the next candidate.
  - Order custom backends deliberately, considering expected frequency,
    format specificity and initialization cost.
  - Avoid returning success with an incomplete data source.
  - Test a file rejected by the first backend but accepted by a later one.

8. Decoder uninitialization
- When the decoder is uninitialized, onUninit is called.
- This gives the backend an opportunity to release its internal data.
- Engineering implications:
  - Release codec state, decoder handles, custom buffers and other owned
    resources in onUninit.
  - Ensure uninit is safe after every successful initialization path.
  - Confirm whether miniaudio calls onUninit after partial initialization
    failures; the implementation must be inspected rather than assumed.
  - Follow Section 1's stable object-lifetime rules and do not free the
    custom backend object while the data source can still be read.

H. ARCHITECTURAL RECOMMENDATIONS FOR CARNIVORES REMASTERED
---------------------------------------------------------

1. Keep the decoder layer independent from physical devices. This permits
   asset validation, preprocessing and offline decoding without requiring
   an audio endpoint.

2. Treat encoded assets, decoder state and decoded PCM as separate
   representations with explicit ownership and lifetime.

3. Use a common Data Source interface for all decoder outputs so that the
   mixer and processing graph can consume built-in and custom codecs
   consistently.

4. Choose an internal PCM format, channel-map policy and sample rate
   deliberately. Avoid repeatedly converting the same asset at playback
   time if load-time conversion is more efficient and affordable in memory.

5. Do not assume file extensions prove actual content format. Use metadata
   to prioritize a backend, but retain robust rejection/error paths for
   malformed and mislabeled files.

6. Keep custom decoder integrations modular. The codec's source files,
   dependencies, license and build options should be documented separately
   from the miniaudio core.

7. Avoid sharing a mutable decoder object between concurrent playback
   instances. Share immutable encoded data or decoded asset storage only
   when the relevant APIs and lifetimes support it; give each voice its own
   cursor/decoder state where required.

8. Treat custom decoder initialization as transactional: either return a
   fully usable Data Source or clean up completely and report failure.

9. Keep custom decoder callbacks bounded and predictable if they can be
   invoked from a real-time read path. Identify whether decoding occurs on
   the audio thread or a Resource Manager job thread for each loading mode.

10. For archive-backed assets, compare:
    - ma_decoder_init() with raw read/seek callbacks;
    - custom VFS through Resource Manager;
    - a registered encoded memory buffer;
    - a custom decoder with its own input adapter.
    These are related integration paths but have different ownership and
    threading contracts.

I. FOLLOW-UP IMPLEMENTATION VERIFICATION
----------------------------------------

1. Inspect ma_decoder_config and confirm the exact output format, channels,
   sample rate, channel map and encodingFormat fields.
2. Trace ma_decoder_init_file(), ma_decoder_init_memory() and ma_decoder_init()
   and compare their ownership and cleanup semantics.
3. Inspect the built-in decoder selection order and exact extension-based
   preference behavior.
4. Verify which output conversions are performed by ma_decoder and which
   are left to later converter/mixer stages.
5. Trace partial read and MA_AT_END behavior for WAV, MP3, FLAC and custom
   decoder paths.
6. Verify seek behavior and cost for each built-in codec and custom backend.
7. Inspect ma_decoding_backend_vtable declaration, callback signatures,
   structure layout, ownership and lifetime of vtable arrays/user data.
8. Verify the required contents/semantics of the raw read/seek/tell
   callbacks and pReadSeekTellUserData.
9. Trace pConfig handling for built-in and custom backends.
10. Verify allocation callback usage in custom backends and all error cleanup
    paths.
11. Inspect how failed custom backends are rolled back before the next vtable
    is attempted.
12. Determine exact backend selection order between built-in and custom
    decoders and test overlapping/ambiguous format support.
13. Verify when onUninit is called after successful initialization and
    failed/partial initialization.
14. Inspect the custom Opus/Vorbis examples when the extras batch is
    available; compare their decoder state, callback I/O, seek and cleanup.
15. Review optional codec licenses and external library requirements before
    deciding whether to include any decoder.
16. Check upstream issue reports that affect decoder/seek code against the
    exact pinned v0.11.26 implementation, including the FLAC seek report
    already listed in the upstream-issue notes.
17. Test corrupted, truncated, mislabeled and unusually large input files
    with safe bounds/overflow handling before trusting user-provided or
    modded audio assets.

J. SECTION 8 CONCLUSION
----------------------
- ma_decoder is device-independent and supports file, memory and callback
  input.
- The built-in formats listed in v0.11.26 are WAV, MP3 and FLAC.
- Decoder output can be configured by format, channels, sample rate and
  channel map; NULL config uses backend output format.
- Decoder reads and seeks use PCM-frame units.
- Backend selection can try candidate decoders; an explicit encoding-format
  hint and file extension can help prioritize the likely backend.
- Custom decoders extend ma_decoder by implementing a Data Source and
  registering a ma_decoding_backend_vtable.
- onInit and onUninit are required; file/memory initialization callbacks
  are optional optimizations.
- Custom backend initialization must clean up completely on failure because
  miniaudio may try later backends in configured order.
- Custom backend allocation should use the supplied allocation callbacks
  where possible.
- Section 8 is REVIEWED at the documentation level. Implementation tracing,
  custom codec example review and malformed-input testing remain open; no
  source code was modified.

======================================================================
SECTION 9 REVIEW — ENCODING
======================================================================

Source:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Upstream source: https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L2660-L2715
- Reviewed documentation range:
  - 9. Encoding: approximately lines 2660-2715

Review status:
- Documentation review: REVIEWED.
- Implementation trace of WAV header writing, output callbacks, sample
  format restrictions, partial writes and finalization: NOT STARTED.
- No source code or build configuration was modified.

A. SECTION 9 — ENCODER PURPOSE AND FORMAT SUPPORT
-------------------------------------------------

- The ma_encoding API is used for writing audio files.
- The only output format listed as supported by miniaudio v0.11.26 is WAV.
- The WAV encoder can be disabled with MA_NO_WAV before compiling the
  miniaudio implementation.
- MA_NO_WAV also disables the built-in WAV decoder, as recorded in
  Section 2; do not mistake it for an encoder-only switch.
- Engineering implications:
  - Do not assume that built-in MP3 or FLAC decoding means miniaudio can
    also encode MP3 or FLAC. The manual explicitly lists WAV as the only
    built-in encoder output format.
  - Treat decoding and encoding support as separate capability sets.
  - If the project requires export/recording to another format, it needs a
    separate encoder integration or custom output pipeline; the current
    section does not document built-in MP3/FLAC encoding.
  - Keep MA_NO_WAV disabled if built-in WAV writing is required.
  - Verify the implementation and build options before changing the
    MA_NO_WAV configuration.

B. ENCODER INITIALIZATION
-------------------------

1. Output destinations
- The encoder can be initialized to write to a file with
  ma_encoder_init_file().
- It can also be initialized with ma_encoder_init() using data delivered
  through callbacks.
- The manual's file example:
    config = ma_encoder_config_init(
        ma_encoding_format_wav, FORMAT, CHANNELS, SAMPLE_RATE);
    ma_encoder_init_file("my_file.wav", &config, &encoder);
- Engineering implications:
  - File output is the straightforward path for ordinary WAV export.
  - Callback-based output may allow integration with an application-owned
    destination such as a custom stream or archive writer, depending on
    the callback contract.
  - The callback path should be inspected before using it for memory,
    archive, network or custom-container output.
  - Keep the callback user data, destination handle and any backing storage
    valid until encoder finalization/uninitialization has completed.

2. Config must be initialized
- ma_encoder_config must be initialized using
  ma_encoder_config_init().
- The config specifies:
  - output file/encoding format;
  - output sample format;
  - output channel count;
  - output sample rate.
- The manual's listed format enum contains only:
  - ma_encoding_format_wav.
- Engineering implications:
  - Always use the config initializer before overriding fields.
  - Define the output PCM representation explicitly.
  - Do not assume the encoder can infer an output format suitable for all
    input data.
  - Check encoder initialization errors and clean up only objects whose
    initialization succeeded.
  - Keep encoder object storage stable and do not copy it after
    initialization, following Section 1's object-lifetime contract.

C. FORMAT SUPPORT AND NO AUTOMATIC CONVERSION
--------------------------------------------

- If the selected sample format, channel count or sample rate is not
  supported by the chosen output file format, initialization returns an
  error.
- The encoder does NOT perform data conversion.
- The application must convert input PCM to the required output format
  before writing it.
- Engineering implications:
  - Do not pass arbitrary mixer PCM directly to the encoder and assume it
    will convert sample format, channel layout or sample rate.
  - Use the Data Conversion APIs discussed in Section 10 to prepare data
    before encoding.
  - The conversion pipeline should explicitly handle:
    1. sample format conversion;
    2. channel conversion/mapping;
    3. sample-rate conversion, when required.
  - Verify the encoder's supported WAV subtype/format combinations in the
    implementation; the manual's statement that WAV is supported does not
    mean every possible PCM format/channel/rate combination is accepted.
  - Ensure the conversion output matches the encoder config exactly.
  - Avoid unnecessary repeated conversions by selecting a deliberate
    internal mix format and a deliberate export format.

D. WRITING PCM FRAMES
---------------------

- PCM output is written with ma_encoder_write_pcm_frames().
- The call accepts a PCM frame count and can report the actual number of
  frames written through framesWritten.
- framesWritten is optional; NULL may be passed if the caller does not need
  the count.
- The manual describes frame counts, consistent with Section 3's definition
  of a PCM frame as one sample per channel.
- Engineering implications:
  - Track framesWritten when correctness, progress reporting or recovery
    matters.
  - Do not assume the requested number of frames was written until the
    result and actual count have been checked.
  - Keep frame count distinct from scalar sample count and byte count.
  - For interleaved PCM, prepare the buffer according to the configured
    channel count and sample format.
  - Inspect the implementation to determine whether short writes are
    possible, how callback errors are reported and whether retrying is
    safe.
  - Check multiplication/size bounds when preparing large output buffers.

E. ENCODER LIFECYCLE
--------------------

- Every initialized encoder must be uninitialized with
  ma_encoder_uninit().
- Engineering implications:
  - Always finalize/uninitialize the encoder before considering the output
    file complete or releasing resources used by its callbacks.
  - Verify whether uninitialization writes/finalizes container metadata
    such as final data length fields or closes the file handle.
  - Do not assume the output file is valid if the application terminates
    without calling ma_encoder_uninit().
  - Handle initialization failure, write failure and finalization failure
    separately where the API exposes such results.
  - Keep the encoder away from the real-time audio callback unless the
    complete write path has been proven bounded and real-time safe. File
    I/O and callback output may block or perform work that is unsuitable
    for a real-time path.

F. RECOMMENDATIONS FOR CARNIVORES REMASTERED
-------------------------------------------

1. Treat the built-in encoder as a WAV output facility, not as a general
   compressed-audio export system.

2. Useful potential applications include:
   - debugging and inspecting generated PCM;
   - recording internal mixer output for regression comparisons;
   - exporting audio rendered by offline processing;
   - capturing diagnostic output from custom sound-generation systems.
   These are possible applications, not features automatically provided by
   the encoder itself.

3. If we later build an internal audio capture/debugging facility, route
   PCM from the audio engine into a bounded recording queue and perform
   WAV writing on a non-real-time worker. Do not write files directly from
   the device callback.

4. For offline rendering, feed the encoder from frames produced by a
   device-less engine/graph, after converting to the encoder's configured
   PCM format.

5. Keep the WAV writer behind a project-level output interface so that
   future encoders (if needed) can be added without changing mixer or
   gameplay code.

6. Do not enable MA_NO_WAV when the built-in WAV encoder is required; this
   macro also removes built-in WAV decoding.

7. Preserve source PCM and output PCM format metadata during export so that
   debugging records can identify whether a conversion occurred.

G. FOLLOW-UP IMPLEMENTATION VERIFICATION
----------------------------------------

1. Inspect ma_encoder_config and ma_encoder_config_init() for defaults and
   exact supported output settings.
2. Trace ma_encoder_init_file() and ma_encoder_init() to verify file and
   callback ownership/lifetime semantics.
3. Inspect the WAV encoder implementation for exact supported sample
   formats, channel counts, sample rates and WAV variants.
4. Verify whether any output formats beyond the documented WAV enum are
   conditionally available in this pinned source/build.
5. Trace ma_encoder_write_pcm_frames() for frame accounting, partial writes,
   error propagation and callback behavior.
6. Inspect how the WAV header/container sizes are written and finalized,
   including large-file limits and overflow handling.
7. Verify the work performed by ma_encoder_uninit(), including final header
   updates, file closing and error handling.
8. Inspect callback return/error semantics, short writes, seek/tell
   requirements and any need for a seekable output destination.
9. Review interaction with Section 10 conversion APIs; verify the exact
   converter configuration needed to match the encoder's requested format.
10. Test empty output, one-frame output, exact buffer boundaries, large
    output files and write failures.
11. Confirm that MA_NO_WAV disables the encoder and decoder together in the
    implementation and build.
12. Determine whether encoder operations allocate, block, perform file I/O
    or otherwise violate real-time callback constraints.

H. SECTION 9 CONCLUSION
----------------------
- ma_encoding is the API for writing audio files.
- The only documented built-in output format in v0.11.26 is WAV.
- The WAV encoder can write to a file or use callback-delivered output.
- Encoder config must define the output encoding format, sample format,
  channel count and sample rate.
- The encoder does not perform PCM conversion; the caller must convert
  input data before writing.
- ma_encoder_write_pcm_frames() works in PCM frames and can report the
  actual frames written.
- Every initialized encoder must be finalized/uninitialized with
  ma_encoder_uninit().
- Section 9 is REVIEWED at the documentation level. Exact implementation
  limits, callback semantics, WAV finalization and large-file behavior
  remain to be verified; no source code was modified.

======================================================================
SECTION 10 REVIEW — DATA CONVERSION
======================================================================

Source:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Upstream source: https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L2716-L3149
- Reviewed documentation ranges:
  - 10. Data Conversion: approximately lines 2716-2721
  - 10.1 Sample Format Conversion: approximately lines 2723-2730
  - 10.1.1 Dithering: approximately lines 2732-2763
  - 10.2 Channel Conversion: approximately lines 2765-2799
  - 10.2.1 Channel Mapping: approximately lines 2801-2901
  - 10.3 Resampling: approximately lines 2903-2990
  - 10.3.1 Resampling Algorithms: approximately lines 2992-2995
  - 10.3.1.1 Linear Resampling: approximately lines 2997-3014
  - 10.3.2 Custom Resamplers: approximately lines 3016-3056
  - 10.4 General Data Conversion: approximately lines 3058-3149

Review status:
- Documentation review: REVIEWED.
- Implementation trace of converters, channel-mix equations, dithering,
  resampler algorithms, custom backend memory and dynamic-rate behavior:
  NOT STARTED.
- No code or build settings were modified.

A. SECTION 10 — CONVERSION OVERVIEW
-----------------------------------

- The Data Conversion API supports the main conversion requirements:
  - sample format conversion;
  - channel count conversion and channel mapping;
  - sample-rate conversion.
- These are distinct operations and can be used separately or combined
  through ma_data_converter.
- Engineering implications:
  - Keep the three conversion dimensions explicit in our internal PCM
    format model.
  - Changing a sample format does not automatically change channel count
    or sample rate.
  - Changing channel count does not automatically resample.
  - A pipeline should identify which dimensions actually differ and perform
    only the required conversions.
  - Avoid accidental duplicate conversion at decoder, Resource Manager,
    graph and device boundaries.
  - Preserve source-format metadata so diagnostics can identify where a
    conversion occurred.

B. 10.1 — SAMPLE FORMAT CONVERSION
----------------------------------

The manual lists three related API families:

1. ma_pcm_*_to_*
   - Use when converting between two specific, statically known formats.
   - Example family: a conversion function for a particular input/output
     format pair.

2. ma_pcm_convert()
   - Use when the input/output formats are selected dynamically through a
     ma_format value.

3. ma_convert_pcm_frames_format()
   - Use when working with a variable frame count and channel count rather
     than supplying only a total scalar-sample count.
   - This aligns the interface more closely with the PCM-frame model.

Engineering implications:
- Prefer frame-oriented operations when the data is naturally described as
  multichannel PCM frames.
- Keep scalar sample counts separate from frame counts.
- Verify the exact count units and buffer size requirements for each API;
  do not assume all similarly named functions use the same count unit.
- Check whether conversions support overlapping input/output buffers or
  require separate memory; the introduction does not specify this.
- Review conversion behavior for out-of-range float values, clipping,
  integer rounding and sign handling in implementation.
- Account for tightly packed s24 at 3 bytes per sample, as documented in
  Section 3.

C. 10.1.1 — DITHERING
---------------------

1. Available modes
- Dithering is configured with the ditherMode parameter.
- The manual lists:
  - ma_dither_mode_none;
  - ma_dither_mode_rectangle;
  - ma_dither_mode_triangle.
- The documentation table gives them in order of efficiency:
  None, Rectangle, Triangle.

2. Conversions for which dithering is available
The manual lists these specific conversions:
- s16 -> u8
- s24 -> u8
- s32 -> u8
- f32 -> u8
- s24 -> s16
- s32 -> s16
- f32 -> s16

3. Ignored modes
- If a non-none dither mode is supplied for a conversion that does not
  support/use dithering, it is ignored.
- It is not an error to select such a mode.

Engineering implications:
- Dithering is relevant when reducing precision/bit depth in the
  conversions listed by the maintainer.
- Do not assume enabling a dither mode changes every conversion.
- Do not add dithering to all internal mixer operations by default.
- Decide whether dithering is appropriate at final quantization/export or
  device-format conversion boundaries.
- Verify the exact noise-generation method, amplitude, channel behavior
  and determinism in the implementation before choosing a mode.
- For repeatable offline rendering/tests, investigate whether dithering
  uses state or a random sequence that affects output reproducibility.
- Measure and listen to output at low levels; the existence of an option
  does not by itself mean it improves every use case.

D. 10.2 — CHANNEL CONVERSION
----------------------------

1. Channel converter
- The ma_channel_converter API handles:
  - rearranging channel order;
  - converting from one channel count to another.
- Configuration includes:
  - sample format;
  - input channel count;
  - optional input channel map;
  - output channel count;
  - optional output channel map;
  - channel mixing mode.
- Initialize with ma_channel_converter_config_init() and
  ma_channel_converter_init().
- Processing is performed with
  ma_channel_converter_process_pcm_frames().
- The caller is responsible for ensuring the output buffer is large enough
  for the resulting PCM frames.
- Input and output are always interleaved.
- Deinterleaved/planar layouts are not supported.
- Engineering implications:
  - Determine output buffer size from output channel count and bytes per
    output sample; do not size it only from input channel count.
  - Channel converter input/output layouts must use interleaved frames.
  - If our internal engine needs planar processing for a specialized DSP
    system, an explicit interleave/deinterleave layer will be required.
  - Keep channel conversion separate from spatial positioning and
    attenuation; a channel converter maps PCM speaker channels, it does
    not simulate a sound moving through the world.
  - Check the selected input/output maps, not only the channel counts.

2. Mono conversion rules
- Mono to multichannel: the mono channel is copied to each output channel.
- Multichannel to mono: audio from each output channel is averaged and
  copied into the mono channel.
- Engineering implications:
  - These documented rules can produce a straightforward mono/stereo
    conversion, but averaging all channels may not be the desired game mix
    for every surround layout.
  - Verify whether LFE and other channel roles are weighted or treated
    specially in the actual implementation.
  - Do not assume an average is perceptually correct for downmixing every
    surround format.

E. 10.2.1 — CHANNEL MAPPING
---------------------------

1. Reordering versus mixing
- Channel maps can be supplied for input and output.
- If the input and output channel counts are equal, and both maps contain
  the same channel positions in a different order, a simple channel shuffle
  is performed.
- If there is not a one-to-one mapping of channel positions, or the channel
  counts differ, channels are mixed according to the selected mixing mode.
- Engineering implications:
  - Same channel count does not guarantee the same channel order.
  - Reordering is different from downmixing/upmixing.
  - Always use explicit channel maps at format/container/device boundaries
    where ordering may differ.
  - Do not treat a six-channel stream as an identically ordered 5.1 stream
    without checking its map.

2. Mixing modes
- ma_channel_mix_mode_simple:
  - drops excess input channels;
  - fills extra output channels with silence.
  - Example documented: 4 -> 2 drops channels 3 and 4; 2 -> 4 places
    silence in output channels 3 and 4.
- ma_channel_mix_mode_rectangle:
  - uses spatial locality based on a rectangular speaker-room model to
    distribute input channels to output channels.
  - The manual describes the listener as centered in a room and speakers
    around the walls.
- ma_channel_mix_mode_custom_weights:
  - uses caller-supplied custom mixing weights.
  - The weights are supplied through the channel-converter config
    initializer.
- Engineering implications:
  - SIMPLE is a deterministic channel drop/fill policy, not a quality
    downmix algorithm.
  - RECTANGLE is a generic spatial distribution model; it is not the
    game's world-aware acoustic simulation.
  - CUSTOM_WEIGHTS is the most explicit choice when the game needs a
    deliberate mix matrix.
  - Verify the exact matrix layout, normalization and handling of unmapped
    channels in the implementation.
  - Test clipping/headroom when several inputs contribute to one output.
  - Do not assume output gain is automatically normalized or limited.

3. Standard channel maps
The manual lists predefined maps retrievable through
ma_channel_map_init_standard():

- ma_standard_channel_map_default:
  miniaudio's default channel layout.
- ma_standard_channel_map_microsoft:
  layout used by Microsoft's bitfield channel maps.
- ma_standard_channel_map_alsa:
  default ALSA channel map.
- ma_standard_channel_map_rfc3551:
  RFC 3551 layout, described in the manual as based on AIFF.
- ma_standard_channel_map_flac:
  FLAC channel map.
- ma_standard_channel_map_vorbis:
  Vorbis channel map.
- ma_standard_channel_map_sound4:
  FreeBSD sound(4).
- ma_standard_channel_map_sndio:
  sndio channel map.
- ma_standard_channel_map_webaudio:
  Web Audio API channel ordering.

Engineering implications:
- Use a source/container-specific standard map when interpreting files
  produced according to that format's channel ordering.
- Use a device/backend-specific map at the hardware boundary when needed.
- A project's internal channel map should be explicit and stable; do not
  rely on the current host's default map to define game asset semantics.
- When converting to/from FLAC, Vorbis, Web Audio, ALSA or Microsoft
  layouts, choose the matching map intentionally.
- Confirm the exact enum's map values in the implementation; the comment
  table is documentation, not a substitute for source verification.

4. Default map examples documented in the header
- 1 channel (Mono):
  - 0: MA_CHANNEL_MONO
- 2 channels (Stereo):
  - 0: MA_CHANNEL_FRONT_LEFT
  - 1: MA_CHANNEL_FRONT_RIGHT
- 3 channels:
  - 0: MA_CHANNEL_FRONT_LEFT
  - 1: MA_CHANNEL_FRONT_RIGHT
  - 2: MA_CHANNEL_FRONT_CENTER
- 4 channels (called Surround in this table):
  - 0: MA_CHANNEL_FRONT_LEFT
  - 1: MA_CHANNEL_FRONT_RIGHT
  - 2: MA_CHANNEL_FRONT_CENTER
  - 3: MA_CHANNEL_BACK_CENTER
- 5 channels:
  - 0: MA_CHANNEL_FRONT_LEFT
  - 1: MA_CHANNEL_FRONT_RIGHT
  - 2: MA_CHANNEL_FRONT_CENTER
  - 3: MA_CHANNEL_BACK_LEFT
  - 4: MA_CHANNEL_BACK_RIGHT
- 6 channels (5.1):
  - 0: MA_CHANNEL_FRONT_LEFT
  - 1: MA_CHANNEL_FRONT_RIGHT
  - 2: MA_CHANNEL_FRONT_CENTER
  - 3: MA_CHANNEL_LFE
  - 4: MA_CHANNEL_SIDE_LEFT
  - 5: MA_CHANNEL_SIDE_RIGHT
- 7 channels, as printed in the documentation:
  - 0: MA_CHANNEL_FRONT_LEFT
  - 1: MA_CHANNEL_FRONT_RIGHT
  - 2: MA_CHANNEL_FRONT_CENTER
  - 3: MA_CHANNEL_LFE
  - 4: MA_CHANNEL_BACK_CENTER
  - 4: MA_CHANNEL_SIDE_LEFT
  - 5: MA_CHANNEL_SIDE_RIGHT
- 8 channels (7.1):
  - 0: MA_CHANNEL_FRONT_LEFT
  - 1: MA_CHANNEL_FRONT_RIGHT
  - 2: MA_CHANNEL_FRONT_CENTER
  - 3: MA_CHANNEL_LFE
  - 4: MA_CHANNEL_BACK_LEFT
  - 5: MA_CHANNEL_BACK_RIGHT
  - 6: MA_CHANNEL_SIDE_LEFT
  - 7: MA_CHANNEL_SIDE_RIGHT
- Other channel counts:
  all channel positions are set to 0; the manual says this is equivalent
  to the same mapping as the device.

Documentation anomaly requiring verification:
- The printed 7-channel table repeats index 4 for both BACK_CENTER and
  SIDE_LEFT, and then lists SIDE_RIGHT at index 5.
- This is internally inconsistent with a seven-channel map and likely a
  documentation table/index typo.
- Do not silently correct it or implement this map from the comment alone.
- Inspect ma_channel_map_init_standard() and the actual default map values
  in the pinned source, then record the verified mapping.
- Treat this as a documentation anomaly, not a proven runtime bug.

F. 10.3 — RESAMPLING
--------------------

1. Resampler object and config
- Resampling is performed with ma_resampler.
- The config specifies:
  - sample format;
  - channel count;
  - input sample rate;
  - output sample rate;
  - resampling algorithm.
- Supported sample formats are ma_format_s16 and ma_format_f32.
- Input and output use the same sample format.
- If another format is required, pre-conversion and post-conversion must be
  performed by the caller.
- The sample format cannot be changed after initialization.
- Multiple channels are supported.
- Input and output are always interleaved; deinterleaved processing is not
  supported.
- Channel count cannot be changed after initialization.
- Input/output sample rates must be nonzero and are expressed in Hz.
- Sample rate is the only listed config property that can be changed after
  initialization.
- The algorithm cannot be changed after initialization.
- Engineering implications:
  - A resampler is not a general sample-format converter.
  - Convert other formats to s16 or f32 before resampling and convert back
    afterward if needed.
  - The resampler preserves a fixed channel count; perform channel
    conversion separately.
  - Keep input/output buffers interleaved.
  - Initialize with nonzero rates and validate rate changes.
  - If dynamic sample-rate changes are required, use the documented
    set-rate APIs rather than reinitializing blindly; inspect state and
    transition behavior first.

2. Processing contract
- ma_resampler_process_pcm_frames() receives:
  - pFramesIn and frameCountIn, where frameCountIn initially indicates the
    available input frames;
  - pFramesOut and frameCountOut, where frameCountOut initially indicates
    output buffer capacity.
- On return:
  - frameCountIn reports input frames consumed;
  - frameCountOut reports output frames produced.
- These are in/out parameters; input values are capacities/availability
  and output values are actual consumption/production.
- The manual says NULL input is treated as an infinitely large buffer of
  zeros.
- NULL output means the operation is treated as a seek.
- Engineering implications:
  - Always preserve the distinction between available input and consumed
    input, and output capacity and produced output.
  - Do not reuse the input counts as actual counts after the call without
    reading the updated values.
  - A caller must loop correctly when the resampler consumes only part of
    the supplied input or fills only part of the output buffer.
  - NULL input is not the same as "no data available"; it represents an
    unbounded zero-valued input stream according to the manual.
  - NULL output has seek semantics; it is not a normal discarded-output
    mode unless the implementation confirms the exact state advancement.
  - Test zero-frame input, zero output capacity and partial processing.

3. Dynamic sample-rate change
- ma_resampler_set_rate() changes explicit input/output rates.
- ma_resampler_set_rate_ratio() changes the ratio; the ratio is input rate
  divided by output rate (in/out).
- Sample rate is the only configuration property the manual says can
  change after initialization.
- Engineering implications:
  - Verify the ratio convention carefully; do not reverse input/output.
  - Rate changes can affect buffered state and continuity; inspect the
    implementation before using them for live speed changes.
  - Distinguish sample-rate conversion from playback pitch control. They
    can have related audible effects but are different controls.

4. Frame-count prediction and latency
- ma_resampler_get_required_input_frame_count() estimates how many input
  frames are required to produce a requested output-frame count.
- ma_resampler_get_expected_output_frame_count() estimates output frames
  for a given number of input frames.
- Resampling introduces latency.
- Latency can be queried in the input-rate domain and the output-rate
  domain using:
  - ma_resampler_get_input_latency();
  - ma_resampler_get_output_latency().
- Engineering implications:
  - Include resampler latency in audio/game timing and synchronization
    analysis.
  - Use frame-count prediction to size upstream/downstream buffers, but
    verify whether the returned values are exact, conservative or estimates.
  - Do not assume the same numeric latency in input frames and output
    frames; they are expressed in different rate domains.
  - Test timing and latency at multiple rate ratios and block sizes.

G. 10.3.1 — BUILT-IN RESAMPLING ALGORITHMS
-----------------------------------------

- The algorithm choice depends on application requirements.
- The manual lists:
  - ma_resample_algorithm_linear;
  - ma_resample_algorithm_custom.
- Linear is the documented built-in algorithm described here.
- The algorithm cannot be changed after resampler initialization.

1. Linear resampling quality/performance
- The maintainer describes linear resampling as the fastest, but lower
  quality than more sophisticated approaches.
- Quality can be adjusted through its low-pass filtering configuration.
- It applies low-pass filtering:
  - before downsampling when reducing sample rate;
  - after upsampling when increasing sample rate.
- The default low-pass filter order is 4.
- lpfOrder = 0 disables filtering.
- The default cutoff is half the lower of input and output sample rates
  (the Nyquist frequency of the lower rate).
- The manual says the API is otherwise the same as ma_resampler, but the
  object/API is named ma_linear_resampler.
- Engineering implications:
  - Linear resampling is a speed/quality tradeoff, not a universal
    high-fidelity choice.
  - Disabling the low-pass filter can increase aliasing during downsampling;
    verify with listening and spectral tests.
  - Filtering order and cutoff affect CPU cost, phase/transient behavior
    and frequency response.
  - For high-quality music or archival/offline rendering, compare other
    resampling implementations instead of assuming linear is sufficient.
  - For short game effects or real-time paths, evaluate quality and CPU
    cost with representative assets.
  - Avoid changing filter parameters without measuring frequency response
    and stability across supported rate ratios.
  - Cross-reference the previously recorded upstream issue #1213, which
    reports instability of the linear resampler for nearly equal sample
    rates in v0.11.26. This is an upstream report, not yet reproduced by
    our project; inspect the exact implementation and reproduce before
    deciding on a patch.

H. 10.3.2 — CUSTOM RESAMPLERS
-----------------------------

1. Custom backend registration
- A custom resampler is selected by using
  ma_resample_algorithm_custom.
- The resampler config must supply pBackendVTable pointing to a
  ma_resampling_backend_vtable.
- The custom vtable need not implement every callback, but the maintainer
  says callbacks should be implemented where possible.
- Engineering implications:
  - A custom resampler permits replacing the stock algorithm without
    redesigning the public processing API.
  - Keep custom resampler implementation independent and register it
    through the config.
  - Define precisely which capabilities are supported, especially dynamic
    rates, latency reporting and frame-count prediction.

2. Heap sizing and ownership
- onGetHeapSize calculates the size of internal memory needed for a
  supplied config.
- During onInit, miniaudio supplies a heap allocation where custom internal
  data should be stored.
- The manual explicitly says the custom backend must NOT free this
  allocation in onUninit; miniaudio owns/manages it.
- Engineering implications:
  - Use the provided memory block for backend state as designed.
  - Do not call free() on miniaudio-owned backend heap memory.
  - Allocate any separate custom allocations through the supported
    allocator callbacks and free those separately.
  - Verify alignment and size calculations in onGetHeapSize.
  - Ensure the custom state fits entirely within the supplied allocation.

3. Processing callback
- onProcess performs the actual resampling.
- Input pFrameCountIn is the number of available input frames.
- Input pFrameCountOut is the output buffer capacity.
- On return:
  - pFrameCountIn must be set to the number of input frames fully consumed;
  - pFrameCountOut must be set to the number of output frames written.
- Engineering implications:
  - Follow the same in/out frame-count contract as the public resampler.
  - Do not report partially consumed frames as fully consumed unless the
    callback contract explicitly allows that; the manual says fully
    consumed input frames.
  - Guard all buffer accesses by the supplied capacities.
  - Test that input state is retained correctly across calls when not all
    available frames are consumed.

4. Optional custom-resampler callbacks
- onSetRate is optional and supports dynamic sample-rate changes. If the
  backend does not support dynamic changes, it may be NULL.
- onGetInputLatency and onGetOutputLatency report latency in their
  respective rate domains. They may be NULL; the documentation says latency
  calculations are then assumed to be NULL.
- onGetRequiredInputFrameCount estimates required input frames for an
  output request.
- onGetExpectedOutputFrameCount estimates output frames from input frames.
- The last two are hints and are optional; they can be NULL if not
  implemented.
- Engineering implications:
  - Implement latency reporting when the custom algorithm has measurable
    latency.
  - Implement frame-count prediction when possible to help buffer sizing
    and graph scheduling.
  - Be careful with the documentation's wording that missing latency
    callbacks result in latency calculations being "NULL"; confirm the
    exact return/default semantics in declarations and source.
  - Keep unsupported dynamic rate changes explicit rather than accepting
    a change that the backend cannot perform.

I. 10.4 — GENERAL DATA CONVERSION
---------------------------------

1. Unified converter
- ma_data_converter combines:
  - sample format conversion;
  - channel conversion;
  - resampling.
- The manual says miniaudio uses it internally to convert between the
  format requested by an application at device initialization and the
  backend's native device format.
- This is a key shared abstraction for input/output adaptation.
- Engineering implications:
  - ma_data_converter is a useful reference for a unified conversion
    pipeline at device/asset boundaries.
  - It may reduce the need to manually chain three independent conversion
    objects when all are required.
  - Verify order of operations, latency and intermediate formats before
    adopting it as the complete internal conversion architecture.

2. Configuration
- ma_data_converter_config_init() accepts:
  - input format;
  - output format;
  - input channels;
  - output channels;
  - input sample rate;
  - output sample rate.
- The manual also shows ma_data_converter_config_init_default() followed
  by explicit member assignment for greater control.
- Additional options include channel maps and resampling quality/settings.
- The example sets a channel map using ma_channel_map_init_standard() and
  sets the linear low-pass filter order to MA_MAX_FILTER_ORDER.
- Documentation verification note:
  - The example assigns config.channelsIn and config.channelsOut, while
    its ma_channel_map_init_standard() call uses config.channelCountIn.
  - Confirm the exact field names and array capacity in the pinned
    ma_data_converter_config declaration before copying this snippet.
  - Do not silently replace either name based only on the comment.

3. Initialization and uninitialization
- Initialize with ma_data_converter_init().
- The manual's example uninitializes with
  ma_data_converter_uninit(&converter, NULL).
- Engineering implications:
  - Use the matching initializer and cleanup function.
  - Verify the meaning of the allocation-callback argument and whether
    it must match the init allocator.
  - Keep the converter object at a stable address during its lifetime.

4. Processing contract
- ma_data_converter_process_pcm_frames() uses the same general in/out
  frame-count pattern as ma_resampler:
  - initial input count = available input frames;
  - initial output count = output buffer capacity;
  - returned input count = frames consumed;
  - returned output count = frames written.
- Input/output are always interleaved.
- Multiple channels are supported.
- Channel count cannot be changed after initialization.
- NULL input is treated as an infinitely large buffer of zeros.
- NULL output is treated as a seek.
- Engineering implications:
  - Apply the same strict frame-count accounting rules as the resampler.
  - Ensure output capacity is sized for the output channel count and output
    sample format, not input dimensions.
  - Planar data requires explicit conversion outside this API.
  - Verify the behavior of NULL input/output when both channel/sample-rate
    conversion and stateful resampling are active.

5. Dynamic sample-rate changes
- Sample rates must be nonzero and expressed in Hz.
- Sample rate is the only configuration property that may be changed after
  initialization, and only when
  resampling.allowDynamicSampleRate is MA_TRUE.
- Change the rate through:
  - ma_data_converter_set_rate();
  - ma_data_converter_set_rate_ratio().
- The ratio is input/output.
- The resampling algorithm cannot be changed after initialization.
- Engineering implications:
  - Set allowDynamicSampleRate intentionally when configuring the converter.
  - Do not attempt to change channel count or formats after initialization.
  - Validate dynamic rate transitions and continuity/latency.
  - Keep ratio direction documented at the call site to avoid in/out
    reversal.

6. Frame-count prediction and latency
- ma_data_converter_get_required_input_frame_count() estimates required
  input frames for a desired output count.
- ma_data_converter_get_expected_output_frame_count() estimates output
  frames for a supplied input count.
- If resampling is required, the data converter introduces latency.
- Latency can be queried in input and output rate domains through:
  - ma_data_converter_get_input_latency();
  - ma_data_converter_get_output_latency().
- Engineering implications:
  - A converter with no rate difference may not have the same latency
    characteristics as one performing resampling.
  - Include converter latency in synchronization and buffer scheduling.
  - Verify prediction rounding and whether results include buffered state.

J. RECOMMENDATIONS FOR CARNIVORES REMASTERED
--------------------------------------------

1. Define a canonical internal PCM representation for the mixer. The
   current documentation suggests f32 is natural for the Node Graph, but
   the final choice must be checked against all planned processing modules
   and performance targets.

2. Keep format, channel map and sample rate as separate fields in every
   PCM format descriptor. A channel count without a channel map is not
   enough to identify speaker ordering.

3. Normalize audio deliberately:
   - decode source;
   - establish the source's true channel map and format;
   - convert channel layout/count when required;
   - resample to the engine rate when required;
   - convert sample format to the processing format when required.
   The exact operation order should be selected after implementation
   verification and performance measurement.

4. Avoid redundant conversions. If Resource Manager pre-converts decoded
   assets and the device converter later performs the same transformation,
   CPU work and quality loss may be duplicated.

5. Do not assume automatic conversion means high-quality conversion.
   Inspect the actual resampler algorithm and channel-mix mode selected by
   the defaults.

6. Treat channel maps as semantic data. The same number of channels can
   represent different speaker positions or different orderings.

7. Use custom channel weights when generic downmix behavior is not suitable.
   Define and test the mix matrix for surround-to-stereo/mono conversion.

8. Keep planar/interleaved conversion explicit if any future DSP subsystem
   uses planar buffers; the documented channel converter, resampler and
   general converter all expect interleaved data.

9. Keep resampling state per stream/voice/conversion path as appropriate.
   Do not share a mutable stateful resampler between unrelated simultaneous
   audio streams without a verified design.

10. Include resampler/converter latency in the audio event timing model.
    Sample-rate conversion can delay output relative to input.

11. Use linear resampling only after quality/performance evaluation. Its
    speed advantage may be useful for some real-time paths, but music or
    high-quality offline output may require a different backend.

12. Investigate upstream issue #1213 against the exact pinned v0.11.26 code.
    Reproduce near-equal-rate stability cases before patching or accepting
    the linear resampler for every rate combination.

13. Dithering should be considered at precision-reduction boundaries, not
    enabled indiscriminately throughout the internal floating-point mix.

14. Build conversion tests around real Carnivores asset formats and target
    device configurations, including mono/stereo, surround maps, integer
    PCM, f32, 44.1/48 kHz and unusual ratios.

K. FOLLOW-UP IMPLEMENTATION VERIFICATION
----------------------------------------

1. Inspect the exact ma_pcm_*_to_*(), ma_pcm_convert() and
   ma_convert_pcm_frames_format() signatures and count units.
2. Verify source/destination aliasing rules, alignment requirements and
   overlapping-buffer support for sample-format conversion.
3. Trace numeric clipping, saturation, rounding and handling of out-of-range
   f32 values.
4. Verify dither algorithms, available conversion pairs and how dither
   state behaves across repeated calls.
5. Inspect ma_channel_converter_config and confirm channel-map pointer,
   capacity and lifetime requirements.
6. Trace exact channel mixing matrices for SIMPLE, RECTANGLE and
   CUSTOM_WEIGHTS modes.
7. Verify mono/multichannel averaging and whether LFE receives special
   weighting or filtering.
8. Inspect ma_channel_map_init_standard() for every listed map.
9. Resolve the duplicated index in the documented 7-channel default map
   against the implementation.
10. Verify handling of unknown/zero channel positions and device default
    mappings.
11. Inspect ma_resampler_config and confirm accepted formats and rate
    validation.
12. Trace ma_resampler_process_pcm_frames() and verify partial consumption,
    output capacity, NULL input and NULL output semantics.
13. Verify the input/output ratio direction for set_rate_ratio().
14. Measure and verify input/output latency and frame-count prediction.
15. Inspect linear resampler filter coefficients, cutoff, order and behavior
    for upsampling/downsampling and nearly equal rates.
16. Reproduce or refute upstream issue #1213 using the exact pinned
    v0.11.26 source; do not infer a fix from a later branch.
17. Inspect custom resampler vtable layout, heap-size calculation,
    allocation alignment and ownership.
18. Verify that onUninit does not free miniaudio-owned custom-resampler heap
    storage, and inspect how separate allocations must be freed.
19. Verify custom resampler callback count semantics and state continuity
    between calls.
20. Inspect optional latency and frame-count callback fallback behavior.
21. Inspect ma_data_converter_config declaration and verify the example's
    channelsIn/channelCountIn field usage.
22. Trace ma_data_converter processing order and whether it composes sample
    conversion, channel conversion and resampling without unnecessary
    intermediate buffers.
23. Verify dynamic sample-rate changes are permitted only with
    resampling.allowDynamicSampleRate = MA_TRUE.
24. Test converter latency and frame prediction for rate-equal and
    rate-different cases.
25. Test all supported conversions with small/large blocks, partial input,
    zero frames, buffer boundary cases and multiple channel layouts.

L. SECTION 10 CONCLUSION
-----------------------
- miniaudio provides separate APIs for sample-format conversion, channel
  conversion and sample-rate conversion, plus ma_data_converter to combine
  them.
- Dithering is available only for specified precision-reducing conversions
  and is ignored for conversions where it is not needed.
- Channel mapping is essential because identical channel counts can still
  have different semantic positions/order.
- Channel conversion and the resampler operate on interleaved PCM; planar
  processing is not supported by these APIs.
- Linear resampling is fast but lower quality, with a default fourth-order
  low-pass filter and configurable cutoff/order.
- Resampling introduces latency and uses in/out frame-count parameters to
  report consumed input and produced output.
- Custom resamplers can be integrated through a vtable; miniaudio manages
  the heap block supplied during custom initialization.
- ma_data_converter combines format, channel and sample-rate conversion and
  is used internally for device-format adaptation.
- Several documentation/source verification points were found, including
  the 7-channel default-map index duplication and config member naming in
  the general-converter example.
- Section 10 is REVIEWED at the documentation level. Implementation
  verification, numerical stability checks and conversion tests remain open;
  no source code was modified.

======================================================================
SECTION 11 REVIEW — FILTERING
======================================================================

Source:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Upstream source: https://github.com/mackron/miniaudio/blob/0.11.26/miniaudio.h#L3150-L3338
- Reviewed documentation ranges:
  - 11. Filtering: approximately lines 3150-3151
  - 11.1 Biquad Filtering: approximately lines 3153-3192
  - 11.2 Low-Pass Filtering: approximately lines 3194-3251
  - 11.3 High-Pass Filtering: approximately lines 3253-3267
  - 11.4 Band-Pass Filtering: approximately lines 3269-3284
  - 11.5 Notch Filtering: approximately lines 3286-3295
  - 11.6 Peaking EQ Filtering: approximately lines 3297-3306
  - 11.7 Low Shelf Filtering: approximately lines 3308-3320
  - 11.8 High Shelf Filtering: approximately lines 3322-3338

Review status:
- Documentation review: REVIEWED.
- Implementation trace of coefficient generation, filter equations,
  state/register behavior, stability, gain ranges and channel handling:
  NOT STARTED.
- No source code was modified.

A. SECTION 11 — FILTERING OVERVIEW
----------------------------------

- miniaudio exposes a general biquad filter and several specialized filter
  APIs:
  - Low-pass;
  - High-pass;
  - Band-pass;
  - Notch;
  - Peaking EQ;
  - Low shelf;
  - High shelf.
- These filters provide signal-processing building blocks; they do not by
  themselves implement world acoustics, material absorption, terrain
  occlusion, room simulation or environmental sound propagation.
- Engineering implications for Carnivores Remastered:
  - Treat filters as reusable DSP primitives within our processing
    architecture.
  - Separate filter algorithms from their game-specific control logic.
  - A game acoustic/material system may select or automate filter parameters,
    but it must remain responsible for determining why and when a filter
    should be applied.
  - Do not assume a single filter can represent a complex environment.
  - Keep filter state per processing stream/node; stateful filters should
    not share mutable histories between unrelated simultaneous voices.

B. 11.1 — BIQUAD FILTERING
-------------------------

1. API and configuration
- Biquad filtering uses the ma_biquad API.
- The documented config initializer accepts:
  - sample format;
  - channel count;
  - numerator coefficients b0, b1, b2;
  - denominator coefficients a0, a1, a2.
- Initialization is performed with ma_biquad_init().
- Processing is performed with ma_biquad_process_pcm_frames().
- The documented supported formats are:
  - ma_format_s16;
  - ma_format_f32.
- Any other format must be converted before filtering.
- Input and output frames are always interleaved.
- Engineering implications:
  - Validate coefficients and format before initialization.
  - Keep a clear distinction between numerator and denominator
    coefficients.
  - The number of channels and sample format are initialization-time
    properties, not freely mutable runtime settings.
  - Use an explicit pre/post conversion stage for other PCM formats.

2. Filter structure and arithmetic
- The maintainer says the implementation uses transposed direct form II.
- Numerator coefficients are b0, b1 and b2.
- Denominator coefficients are a0, a1 and a2.
- a0 is required.
- The caller must not pre-normalize the coefficients.
- When using s16, the filter uses fixed-point arithmetic.
- When using f32, the filter uses floating-point arithmetic.
- Engineering implications:
  - Do not divide coefficients by a0 before passing them unless the
    implementation contract is changed/verified; the manual explicitly
    says not to pre-normalize.
  - Understand the coefficient convention before importing equations or
    coefficients from another DSP library; conventions can differ.
  - Fixed-point and floating-point implementations may have different
    precision, headroom, overflow and numerical behavior.
  - Verify exact coefficient validation and stability checks in source;
    the manual does not promise that arbitrary coefficients are safe.
  - For game audio processing, f32 may be preferable for cascaded effects
    and automation, but performance and target behavior must be measured.

3. Interleaving and in-place processing
- Input and output are interleaved.
- In-place processing is supported by passing the same pointer for input
  and output.
- Engineering implications:
  - Buffer layout must follow frame/channel interleaving.
  - In-place support can avoid an extra temporary buffer where the
    processing pipeline permits it.
  - Do not infer that all custom filters or other conversion APIs support
    in-place processing merely because ma_biquad does.

4. Changing coefficients without resetting state
- ma_biquad_reinit() can update coefficients while preserving the internal
  register values.
- This is intended for changing filter properties while avoiding glitches.
- The manual explicitly says not to use ma_biquad_init() for this purpose:
  full initialization clears registers to zero.
- Changing sample format or channel count after initialization is invalid
  and returns an error.
- Engineering implications:
  - Use the reinitialization path for coefficient automation when the
    format/channel layout remains unchanged.
  - Reinitializing fully can clear history and produce audible discontinuity.
  - Preserve register state only when the new coefficient set is compatible
    with the same underlying signal state; inspect exact behavior.
  - Smooth parameter transitions may still require interpolation or staged
    coefficient updates; ma_biquad_reinit() alone does not guarantee every
    arbitrary coefficient jump is inaudible.
  - Do not use reinit to change format or channel count.

C. 11.2 — LOW-PASS FILTERING
---------------------------

1. Available APIs
- ma_lpf1: first-order low-pass filter.
- ma_lpf2: second-order low-pass filter.
- ma_lpf: configurable higher-order Butterworth low-pass filter.
- The initialization example uses:
  - format;
  - channel count;
  - sample rate;
  - cutoff frequency;
  - filter order.
- Processing uses ma_lpf_process_pcm_frames() for the general filter.
- The manual says the corresponding format support is s16 and f32.
- Input/output are interleaved.
- In-place processing is supported.
- Engineering implications:
  - Use a first-order filter when its gentler roll-off is adequate and
    efficiency/simplicity matter.
  - Use a second-order filter for a stronger basic low-pass response.
  - Use ma_lpf for configurable higher order when the application requires
    a steeper response.
  - Select cutoff relative to the signal sample rate and the intended
    acoustic effect; validate allowed cutoff range in source.
  - Do not confuse cutoff frequency with sample rate.
  - Keep channel count and format fixed for the lifetime of the filter.

2. Filter order
- The maximum order is MA_MAX_FILTER_ORDER, documented as 8.
- Higher order than the limit can be constructed by chaining first- and
  second-order filter instances.
- For an even order, the general ma_lpf implementation chains second-order
  sections.
- For an odd order, it uses a first-order section followed by second-order
  sections.
- If only first or second order is needed, ma_lpf1 or ma_lpf2 is lighter
  and more efficient than the general higher-order object.
- Engineering implications:
  - Prefer the specialized first/second-order objects when their response
    is sufficient.
  - Higher order adds processing cost and state; choose the minimum order
    that meets the response requirement.
  - Cascading stages requires separate state per stage and careful
    initialization/cleanup.
  - Test gain and stability across the full cascade, not only each isolated
    section.
  - The documented maximum of 8 is this version's library limit; verify
    MA_MAX_FILTER_ORDER in the pinned source.

3. Dynamic reconfiguration
- ma_lpf_reinit() updates configuration while preserving internal register
  state.
- The manual identifies dynamic sample-rate and cutoff-frequency changes
  as use cases.
- Changing sample format or channel count after initialization is invalid.
- Engineering implications:
  - Use reinit for supported dynamic cutoff/rate changes where preserving
    filter history is desired.
  - Do not fully initialize a running filter simply to automate cutoff;
    that clears its registers.
  - Verify coefficient transition behavior and possible transients under
    large parameter jumps.
  - Keep the format/channel contract invariant.

D. 11.3 — HIGH-PASS FILTERING
-----------------------------

- Available APIs:
  - ma_hpf1: first-order high-pass;
  - ma_hpf2: second-order high-pass;
  - ma_hpf: configurable higher-order Butterworth high-pass.
- The manual says high-pass filters work the same way as low-pass filters,
  with corresponding API names.
- Engineering implications:
  - Use high-pass filtering to reduce low-frequency content below a
    selected cutoff.
  - Possible game-audio uses include reducing low-frequency rumble or
    simulating a playback/recording chain with reduced bass response.
    These are prospective uses, not automatic game acoustic features.
  - Observe the same supported formats, interleaved layout, in-place
    processing, order and reinitialization constraints described for LPF.
  - Verify exact cutoff and stability requirements in implementation.

E. 11.4 — BAND-PASS FILTERING
----------------------------

- Available APIs listed:
  - ma_bpf2: second-order band-pass;
  - ma_bpf: higher-order band-pass.
- The manual says its usage otherwise follows low-pass filtering.
- Band-pass order must be even.
- There is no first-order band-pass filter in the listed API.
- Engineering implications:
  - Band-pass can isolate a frequency region while attenuating lower and
    higher frequencies.
  - Potential game uses include specialized radio-like, muffled/filtered
    or creature-vocal processing, but these require listening tests and
    carefully chosen parameters.
  - Respect the even-order requirement.
  - Confirm exact ma_bpf API names, config structure and reinitialization
    functions in declarations.
- Documentation anomaly:
  - The prose says the APIs are ma_bpf2 and ma_hpf, even though the heading
    and table identify the higher-order band-pass API as ma_bpf.
  - This is likely a documentation typo (ma_hpf instead of ma_bpf).
  - Do not copy the incorrect name; verify the exact declaration and
    implementation in the pinned header.

F. 11.5 — NOTCH FILTERING
------------------------

- The manual lists ma_notch2 as the second-order notch filter.
- This section does not provide a longer example or additional parameter
  description.
- Engineering implications:
  - A notch filter is the narrow-band rejection counterpart useful when a
    specific frequency region should be attenuated.
  - Potential uses include removing a narrow tonal component or designing
    a specific coloration effect.
  - Do not infer exact Q/bandwidth/gain parameter semantics from the brief
    heading; inspect the config initializer and coefficient calculation.
  - Verify format/channel support, in-place behavior, reinitialization and
    numerical stability in source.

G. 11.6 — PEAKING EQ FILTERING
------------------------------

- The manual lists ma_peak2 as a second-order peaking filter.
- The section does not provide further examples or details.
- Engineering implications:
  - A peaking EQ can increase or decrease gain around a selected frequency
    region, depending on its configured parameters.
  - It may be useful for sound coloration or balancing a designed effect.
  - Inspect the exact config fields for center frequency, gain and Q/bandwidth.
  - Verify gain units and sign convention; do not assume they match another
    audio library's API.
  - Verify supported formats, channel count, in-place processing and
    coefficient stability.

H. 11.7 — LOW SHELF FILTERING
-----------------------------

- The manual lists ma_loshelf2 as a second-order low-shelf filter.
- The maintainer contrasts it with a high-pass filter:
  - a high-pass can eliminate lower frequencies;
  - a low shelf can reduce their level without eliminating them entirely.
- Engineering implications:
  - Use a low shelf when low-frequency energy should be attenuated or
    boosted while retaining the band, rather than sharply removing it.
  - This can represent a broad bass response change more naturally than a
    high-pass when complete removal is not intended.
  - Inspect the exact gain and frequency parameter units and valid ranges.
  - Verify whether the implementation provides boost and cut symmetrically
    and what happens at extreme settings.

I. 11.8 — HIGH SHELF FILTERING
------------------------------

- The manual lists ma_hishelf2 as a second-order high-shelf filter.
- It describes the high shelf as the equivalent of low shelf applied to
  high frequencies.
- The prose says to use "ma_hishelf" instead of "ma_loshelf" for the API,
  while the table lists ma_hishelf2.
- Engineering implications:
  - A high shelf adjusts a broad high-frequency region without simply
    eliminating all high frequencies.
  - Potential applications include frequency coloration or simulating a
    system with reduced high-frequency response.
  - Verify the exact type/function names in the header; the documentation
    distinguishes the table name ma_hishelf2 from prose shorthand
    ma_hishelf.
  - Inspect configuration, gain units, ranges and stability before use.

J. CROSS-FILTER IMPLEMENTATION AND REAL-TIME RECOMMENDATIONS
------------------------------------------------------------

1. Stateful filter ownership
- Biquad and specialized filter objects retain internal processing state
  (register/history values).
- Use independent filter state for independent audio streams/voices where
  their histories must not interact.
- Do not share a mutable filter object across unrelated concurrent streams
  without an explicitly designed synchronization/processing model.

2. Format and channel constraints
- Biquad, LPF and the documented specialized filter APIs support s16 and
  f32, with input/output interleaved.
- Other sample formats require conversion before filtering.
- Format and channel count cannot be changed after initialization.
- Verify exact details for each specialized filter type rather than
  assuming every implementation uses identical internals.

3. In-place processing
- The manual explicitly documents in-place operation for biquad and LPF.
- It does not explicitly make the same statement for every other filter in
  these brief subsections.
- Verify in-place support for HPF/BPF/notch/peak/shelf implementations
  before passing the same pointer as input and output.

4. Parameter automation
- Biquad and LPF have a documented reinitialization path that preserves
  internal registers.
- This is useful for changing filter properties without clearing history.
- It does not automatically prove that large abrupt coefficient changes
  are click-free or stable.
- For smooth game-audio parameter changes, evaluate gradual parameter
  interpolation, coefficient smoothing or crossfading between filter
  instances where appropriate.

5. Real-time operation
- The documentation section describes processing APIs but does not fully
  specify every operation's allocation, locking or real-time properties.
- Verify initialization/reinitialization behavior and ensure expensive
  configuration work is not accidentally performed inside the audio
  callback.
- Keep filter processing bounded and avoid file I/O, waits or resource
  teardown in filter callbacks.
- Profile chains of filters using realistic channel counts, sample rates
  and voice counts.

6. Filter selection guidance
- LPF: attenuate content above a cutoff.
- HPF: attenuate content below a cutoff.
- BPF: preserve a band and attenuate content outside it.
- Notch: attenuate a narrow frequency region.
- Peaking EQ: adjust gain around a central frequency region.
- Low shelf: adjust a broad low-frequency region.
- High shelf: adjust a broad high-frequency region.
- Biquad: general second-order filter primitive defined by coefficients.
- Do not select an algorithm only by its name; evaluate its actual frequency
  response, transient behavior, gain, phase and numerical stability.

K. POSSIBLE APPLICATIONS IN CARNIVORES REMASTERED
-------------------------------------------------

The following are prospective game-engine applications, not built-in
miniaudio acoustic simulation features:

- Low-pass response for sounds whose high-frequency content is reduced by
  an environmental/material model.
- High-pass response for removing low-frequency energy in a designed
  playback or transmission effect.
- Band-pass response for radio-like, narrow-band or specialized creature
  vocal effects.
- Notch filtering for removing a narrow tonal component from an effect.
- Peaking EQ for targeted sound coloration or asset balancing.
- Low/high shelf filters for broad frequency changes associated with
  designed playback characteristics.
- Biquad nodes as the building block for custom equalizers or other
  second-order DSP modules.

Important boundary:
- A low-pass filter alone does not represent terrain occlusion.
- Filter selection and parameter values must be driven by a separate
  acoustic model (for example, environmental material, obstruction or
  transmission state) if used to simulate the game world.
- Avoid hardcoding large collections of filter if-statements into the
  processing callback. Prefer data-driven parameters and controlled
  automation outside the callback.

L. FOLLOW-UP IMPLEMENTATION VERIFICATION
----------------------------------------

1. Inspect declarations/config initializers for ma_biquad and all
   specialized filters.
2. Verify coefficient sign conventions, a0 handling and normalization
   expectations for ma_biquad.
3. Trace transposed direct form II state/register layout and numerical
   precision for s16 and f32.
4. Verify format/channel validation and supported channel limits.
5. Verify in-place processing for every listed filter API.
6. Trace ma_biquad_reinit() and ma_lpf_reinit() to confirm which parameters
   may change and exactly how state is preserved.
7. Inspect LPF/HPF order handling, MA_MAX_FILTER_ORDER and section chaining.
8. Verify cutoff frequency validation relative to Nyquist and sample rate.
9. Inspect exact high-pass, band-pass and notch coefficient-generation
   algorithms and parameter ranges.
10. Inspect peaking EQ and shelf filter gain/frequency/Q semantics and units.
11. Verify exact API spellings around ma_bpf versus the mistaken ma_hpf
    reference in the band-pass prose.
12. Verify exact API/type names around ma_hishelf2 and the prose shorthand
    ma_hishelf.
13. Test frequency responses for each filter against analytical/reference
    curves.
14. Test impulse response, step response, phase, gain, transient behavior
    and numerical stability.
15. Test dynamic coefficient changes for clicks/glitches and state
    continuity.
16. Test extreme cutoff/gain/Q/order values and invalid config handling.
17. Profile long cascades and multiple simultaneous voices across desktop
    and mobile targets.
18. Check whether any filter operation allocates or locks during processing.
19. Decide the minimum useful filter set for the first engine version, while
    preserving the ability to add further specialized nodes later.

M. SECTION 11 CONCLUSION
------------------------
- miniaudio provides a general Biquad filter and specialized low-pass,
  high-pass, band-pass, notch, peaking EQ and shelf filters.
- The documented Biquad uses transposed direct form II, with b0/b1/b2 and
  a0/a1/a2 coefficients; a0 is required and coefficients must not be
  pre-normalized.
- The documented Biquad/LPF processing supports s16 and f32 and uses
  interleaved PCM.
- Biquad and LPF support in-place processing and reinitialization paths
  that preserve internal registers.
- LPF/HPF provide first-order, second-order and higher-order Butterworth
  variants; the documented maximum order is 8.
- Band-pass supports even orders only and has no first-order variant.
- Notch, peaking EQ and shelf APIs are listed briefly and need source-level
  inspection for detailed config semantics.
- The section contains likely API/documentation typos around the band-pass
  function name and high-shelf name, which must be checked against the
  header declarations.
- Filters are DSP primitives; any mapping from game-world acoustics to
  filter parameters must be implemented by our own acoustic simulation.
- Section 11 is REVIEWED at the documentation level. Coefficient
  verification, frequency-response testing, stability testing and
  implementation tracing remain open; no source code was modified.


======================================================================
SECTION 12 — WAVEFORM AND NOISE GENERATION
Status: REVIEWED (documentation level)
======================================================================

Source location:
miniaudio.h, section 12, approximately lines 3339–3436 in the pinned
v0.11.26 header.

A. SECTION OVERVIEW
-------------------

This section documents two separate procedural PCM generators:

1. ma_waveform:
   - Generates sine, square, triangle and sawtooth waveforms.
   - Exposes runtime setters for amplitude, frequency, waveform type and
     sample rate.

2. ma_noise:
   - Generates white, pink and Brownian noise.
   - Uses a simple LCG pseudo-random number generator.
   - Accepts a configurable seed, including a documented default behavior
     when the supplied seed is zero.
   - Exposes runtime setters for amplitude and seed.
   - Can generate independent channel values or duplicate the same random
     value across channels.

These APIs generate signal material. They do not, by themselves, implement
sound assets, musical composition, envelopes, modulation systems, acoustic
propagation, environmental simulation or game-world event logic.

B. 12.1 — WAVEFORM GENERATION (ma_waveform)
-------------------------------------------

1. Supported signal types
- The manual lists four waveform types:
  - ma_waveform_type_sine
  - ma_waveform_type_square
  - ma_waveform_type_triangle
  - ma_waveform_type_sawtooth
- The API is initialized through ma_waveform_config_init(), then
  ma_waveform_init().
- PCM generation is requested through
  ma_waveform_read_pcm_frames().

2. Configuration parameters
The documented configuration initializer receives:
- PCM sample format;
- channel count;
- sample rate;
- waveform type;
- amplitude;
- frequency.

The section's example uses FORMAT, CHANNELS, SAMPLE_RATE, amplitude and
frequency as placeholders. It does not state a universal supported-format
list, valid amplitude range, valid frequency range, maximum channel count
or behavior for invalid combinations. These must be inspected in the
declarations and implementation before relying on them.

3. Runtime parameter changes
The manual explicitly documents these runtime setters:
- ma_waveform_set_amplitude()
- ma_waveform_set_frequency()
- ma_waveform_set_type()
- ma_waveform_set_sample_rate()

This means the documented API is not limited to an immutable waveform
configuration established at initialization. However, the documentation
does not specify whether these setters are thread-safe, safe to call
concurrently with frame generation, allocation-free, lock-free or free
from audible discontinuities.

Engineering implications:
- Treat runtime changes as controlled parameter updates, not as proof that
  arbitrary cross-thread updates are safe.
- Inspect the implementation to determine whether each setter changes only
  scalar state, recalculates internal values, resets phase/state, allocates
  memory or takes locks.
- Determine whether a sudden frequency, sample-rate or waveform-type
  change can create a discontinuity or click.
- If smooth transitions are required, design an explicit parameter
  interpolation/crossfade policy in our own engine rather than assuming the
  setter provides smoothing.
- The generator's sample format, channel layout and initialization
  lifetime must be understood before it is integrated into a processing
  graph.

4. Negative amplitude and waveform inversion
- The manual states that setting amplitude to a negative value inverts the
  waveform.
- It gives the sawtooth ramp direction as an example: negative amplitude
  can be used to select a positive or negative ramp.
- Do not silently clamp negative amplitude to zero in an adapter; doing so
  would discard a documented behavior.
- Verify the exact amplitude arithmetic and numeric limits in the source.
- Verify whether negative amplitude is treated identically for all four
  waveform types and all output formats.

5. What the documentation does not establish
The short section does not explain:
- phase initialization or phase-continuity guarantees;
- frequency precision and allowed limits;
- whether a waveform setter resets or preserves phase;
- whether output is normalized or how amplitude maps to integer PCM;
- aliasing behavior for high frequencies;
- waveform-specific harmonics or band-limiting;
- thread-safety and real-time guarantees;
- whether multiple generators can share internal state (do not assume
  that they can).

These are implementation-review items, not confirmed defects.

C. 12.2 — NOISE GENERATION (ma_noise)
-------------------------------------

1. Supported noise types
The manual lists:
- ma_noise_type_white
- ma_noise_type_pink
- ma_noise_type_brownian

The API is initialized through ma_noise_config_init(), then ma_noise_init().
PCM generation is requested through ma_noise_read_pcm_frames().

The documentation names the three noise categories but does not explain
their spectral slopes, filtering method, statistical distribution,
normalization, frequency range or power characteristics. We must not
assume the exact algorithm merely from the category names.

2. Configuration parameters
The documented initializer receives:
- PCM sample format;
- channel count;
- noise type;
- random seed;
- amplitude.

The documentation example sets duplicateChannels separately through the
configuration structure. It does not specify the full valid ranges or
supported PCM formats in this section.

3. Pseudo-random generator and seed
- The manual says the noise API uses a simple LCG (linear congruential
  generator) for pseudo-random number generation.
- A custom seed is supported.
- A custom seed is specifically useful for reproducible automated tests.
- Supplying seed zero selects MA_DEFAULT_LCG_SEED.
- Runtime changes are documented for amplitude and seed through:
  - ma_noise_set_amplitude()
  - ma_noise_set_seed()

Engineering implications:
- Use an explicit nonzero seed in tests that need a known initial
  pseudo-random sequence.
- Record the seed alongside test parameters so that a generated test
  signal can be reproduced.
- Do not assume that matching seeds alone guarantee bit-identical output
  across library versions, architectures, formats, channel counts,
  generation call sizes or changes to the implementation. Verify the
  precise sequence contract before using it for deterministic replay,
  synchronization or network simulation.
- Inspect the LCG constants, integer widths, overflow behavior and
  conversion from generated integers to PCM values.
- Inspect what ma_noise_set_seed() does to the current generator state:
  whether it restarts the sequence immediately, changes only a seed field,
  or affects each channel's generator in a particular way.
- Do not treat this simple LCG as a cryptographic or security-grade
  random-number generator. The section only documents it as a basic
  procedural noise source.

4. Channel behavior and duplicateChannels
- By default, the noise API uses different random values for different
  channels.
- The manual's example describes the left and right channels of a stereo
  stream receiving different values.
- Setting config.duplicateChannels = MA_TRUE makes each channel use the
  same random value instead.
- This is a meaningful signal-layout option: the default produces
  channel-specific random material, whereas duplicateChannels requests
  shared per-channel values as documented.
- The manual does not detail whether generator state is maintained
  independently per channel, how the channel sequences are advanced, or
  whether duplication is implemented by generating once and copying.
  Inspect the implementation before depending on exact sequence alignment.

Engineering implications:
- Preserve duplicateChannels as an explicit configuration choice in any
  wrapper or serialized generator profile.
- Do not force all noise generators into independent-channel mode.
- Test mono, stereo and multichannel outputs separately.
- Verify whether changing channel count is possible only through
  reinitialization and how per-channel state is established.
- For stereo or spatial sound design, decide intentionally whether
  independent channel noise or duplicated channel noise matches the
  desired effect; neither mode is universally correct.

5. Runtime setters and limitations
- The manual documents runtime changes to amplitude and seed.
- It does not document a runtime noise-type setter in this section.
- Do not assume that the noise type can be changed on an initialized
  generator without reinitialization; search the declarations and
  implementation for the exact API.
- As with waveform setters, thread safety, allocation behavior, locking,
  state-reset behavior and audible transition behavior are not specified
  by this documentation section.

D. COMPARISON OF THE TWO GENERATORS
-----------------------------------

ma_waveform:
- Deterministic mathematical signal shape selected from four listed types.
- Has explicit frequency and sample-rate configuration.
- Runtime setters cover amplitude, frequency, type and sample rate.
- Negative amplitude is a documented inversion mechanism.

ma_noise:
- Pseudo-random signal generation using an LCG.
- Supports white, pink and Brownian noise categories.
- Uses a seed, with a defined default when the seed is zero.
- Runtime setters documented for amplitude and seed.
- Has an explicit option for duplicated versus differing channel values.

Important distinction:
- The documented waveform API exposes frequency directly.
- The noise API's documented configuration does not expose a frequency
  parameter; do not invent one in our abstraction unless a separate
  processing stage or verified library capability supplies it.
- The documentation describes a runtime waveform-type setter but does not
  describe a corresponding runtime noise-type setter.
- Do not force both generators into an identical configuration model when
  their documented controls differ.

E. ENGINEERING APPLICATIONS IN CARNIVORES REMASTERED
----------------------------------------------------

The following are possible uses to evaluate, not features that miniaudio
automatically provides:

Waveform generation:
- Generating simple oscillator signals for test tones and signal-path
  diagnostics.
- Producing basic synthetic tones or tonal components for procedural
  effects.
- Supplying a controllable source to test filters, converters, resamplers,
  mixers and output backends.
- Creating a base signal that our own synthesis layer may combine with
  envelopes, modulation, filtering or other components.

Noise generation:
- Producing controlled noise signals for DSP tests and diagnostics.
- Providing raw noise material for experiments with wind-like, hiss-like,
  rumble-like or other designed sound effects, subject to additional
  processing and listening tests.
- Comparing independent-channel and duplicated-channel behavior.
- Generating reproducible input for automated signal-processing tests.

Architectural boundaries:
- These are low-level signal generators, not complete sound-design tools.
- A generator does not decide when an in-world sound event occurs.
- A generator does not model a creature, weapon, terrain material, cave,
  tunnel, weather event or acoustic region.
- It does not provide a game-specific amplitude envelope, modulation
  system, event scheduler, spatial position or propagation path by virtue
  of the features documented here.
- Our engine should own game semantics and expose generator controls
  through a higher-level data-driven model.
- Any future use for ambient or environmental effects must be evaluated
  for its perceptual realism; raw white, pink or Brownian noise is not by
  itself a realistic environmental recording or complete sound effect.

F. IMPLEMENTATION AND REAL-TIME DESIGN RECOMMENDATIONS
------------------------------------------------------

1. Keep generators as reusable primitives
- Keep signal generation separate from game-world event logic.
- A higher-level procedural sound system can compose generators with
  envelopes, filters, modulation and spatial processing.
- Avoid embedding game-specific branching into the low-level generator
  implementation.

2. Preserve configuration explicitly
- Store waveform type, format, channel count, sample rate, amplitude and
  frequency as applicable to waveform profiles.
- Store noise type, format, channel count, seed, amplitude and
  duplicateChannels as applicable to noise profiles.
- Do not store unsupported or irrelevant fields in a way that suggests
  the underlying API honors them.

3. Define state ownership
- Treat each active generator as stateful until implementation review
  proves otherwise.
- Give independently evolving sounds separate generator state.
- Do not concurrently read from or mutate a shared generator without a
  verified synchronization/ownership design.
- Apply the general miniaudio object-lifetime rule established earlier:
  keep initialized objects at stable addresses and do not copy or move
  them as ordinary values.

4. Separate control updates from audio generation
- Determine which thread owns each generator.
- If control/game threads need to change parameters while the audio thread
  generates frames, use a defined command or parameter-publication
  mechanism.
- Do not infer that the setter functions are thread-safe simply because
  they are named "set".
- Avoid unbounded work, waits, file access or memory allocation in the
  real-time frame-generation path unless implementation inspection proves
  the operation is appropriate.

5. Make deterministic tests precise
- Use explicit seeds rather than relying on seed zero when a test requires
  a known sequence.
- Record the initial configuration and the exact frame-read pattern.
- Compare generated samples and statistical properties, not only whether
  the function returned successfully.
- Verify whether reproducibility holds across separate runs, supported
  architectures, compiler configurations and pinned library revisions.
- Keep generator tests separate from the future full Audio Engine tests;
  source-level and isolated utility checks can be planned according to
  the project's testing policy.

6. Evaluate quality and numerical behavior
- Inspect waveform phase progression, frequency accuracy and aliasing.
- Inspect the spectral characteristics and statistical distribution of
  each noise type.
- Check amplitude scaling, clipping, integer conversion and behavior at
  extreme parameter values.
- Test channel duplication and independence with sample-level comparisons.
- Measure CPU cost for realistic channel counts and frame block sizes.

G. FOLLOW-UP IMPLEMENTATION VERIFICATION
----------------------------------------

1. Inspect declarations and configuration structures for ma_waveform and
   ma_noise, including exact field types and initializer behavior.
2. Verify accepted PCM formats, channel counts and all configuration
   validation rules for both generators.
3. Trace ma_waveform_init(), ma_waveform_read_pcm_frames() and uninitialization
   to understand allocation, ownership and object-state behavior.
4. Trace the waveform phase accumulator and frequency-to-phase calculation.
5. Verify waveform amplitude scaling, output ranges, clipping and behavior
   for negative and extreme amplitudes.
6. Verify the exact generated shape and phase behavior for sine, square,
   triangle and sawtooth waveforms.
7. Determine whether waveform generation is band-limited or can alias at
   high frequencies.
8. Trace each waveform setter and determine whether it preserves phase,
   creates discontinuities, allocates memory or takes locks.
9. Verify whether waveform setters can safely run concurrently with
   ma_waveform_read_pcm_frames(); do not assume thread safety.
10. Trace ma_noise_init(), ma_noise_read_pcm_frames() and uninitialization.
11. Inspect the LCG recurrence, constants, integer widths, overflow and
    conversion to PCM samples.
12. Verify how a zero seed maps to MA_DEFAULT_LCG_SEED and whether the
    default seed is fixed in the pinned source.
13. Determine exactly how ma_noise_set_seed() changes generator state and
    whether it restarts or continues each channel's sequence.
14. Verify the statistical and spectral behavior of white, pink and
    Brownian noise in the implementation.
15. Inspect per-channel PRNG state and the exact duplicateChannels behavior.
16. Determine whether a runtime noise-type setter exists; do not infer it
    from the waveform API.
17. Verify whether amplitude/seed setters are safe during frame generation
    and whether they cause discontinuities, allocation or locking.
18. Test deterministic output using fixed seeds and fixed read sequences.
19. Test output for mono, stereo and multichannel configurations, including
    duplicateChannels enabled and disabled.
20. Profile generation cost at intended sample rates, channel counts and
    callback block sizes on desktop and mobile targets.
21. Decide whether these generators are useful production primitives,
    development-only signal sources, or both after implementation review.

H. SECTION 12 CONCLUSION
------------------------

- miniaudio provides two documented procedural signal generators:
  ma_waveform and ma_noise.
- ma_waveform generates sine, square, triangle and sawtooth signals.
  Its documented runtime controls are amplitude, frequency, waveform type
  and sample rate.
- Negative waveform amplitude is explicitly supported as an inversion
  mechanism, including control of sawtooth ramp direction.
- ma_noise generates white, pink and Brownian noise through an LCG-based
  pseudo-random generator.
- A custom seed is supported for reproducibility; seed zero selects
  MA_DEFAULT_LCG_SEED.
- Noise amplitude and seed can be changed at runtime according to the
  documented API.
- Noise channels use different random values by default; setting
  duplicateChannels to MA_TRUE requests the same random value across
  channels.
- The section does not specify all supported formats, numeric ranges,
  phase behavior, spectral characteristics, thread-safety or real-time
  guarantees. Those require source inspection.
- These generators are signal-processing primitives. They do not replace
  our own procedural sound system, game event model or environmental
  acoustic simulation.
- Section 12 is REVIEWED at the documentation level. The implementation
  verification items above remain open; no source code was modified.


======================================================================
SECTION 13 — AUDIO BUFFERS
Status: REVIEWED (documentation level)
======================================================================

Source location:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Reviewed documentation range: section 13, approximately lines 3437–3538.
- Source blob SHA: b8f61372d97c88b54b97227a5d1d60902726b8e4

A. SECTION OVERVIEW
-------------------

This section documents the ma_audio_buffer API for reading raw PCM audio
from an in-memory buffer.

The buffer may refer to memory managed by the application, or miniaudio
may allocate/manage the audio storage internally. The API exposes a
playback cursor, sequential frame reads, optional looping, seeking, and
a map/unmap mechanism for accessing a segment of the underlying PCM data
without first copying that segment into a separate output buffer.

This is a PCM buffer abstraction. It is not, by itself, a file decoder,
encoded-audio loader, streaming file system, game-world sound event, or
spatial/acoustic simulation system.

B. INITIALIZATION, COPYING AND MEMORY OWNERSHIP
-----------------------------------------------

1. ma_audio_buffer_init()
- Initialize a caller-provided ma_audio_buffer object using
  ma_audio_buffer_config.
- The configuration includes the PCM format, channel count, buffer size
  in frames, an optional pointer to existing PCM data, and allocation
  callbacks.
- When pExistingData points to application memory, the manual explicitly
  says this memory is not copied.
- Therefore, the application must keep the referenced memory valid for
  as long as the initialized audio buffer may access it. Do not free or
  relocate that storage while the buffer is using it.
- ma_audio_buffer_uninit() is the documented counterpart for this
  initialization form.

2. ma_audio_buffer_init_copy()
- Use this API when the intention is to make a copy of the source PCM
  data rather than have the audio buffer refer directly to
  application-owned storage.
- The copied-data ownership and exact allocation behavior should still
  be confirmed from the declaration and implementation.
- Pair it with the correct uninitialization function after verifying
  the API contract.

3. ma_audio_buffer_alloc_and_init()
- This API can allocate the ma_audio_buffer structure and its raw PCM
  storage in one contiguous memory block.
- The audio data is placed immediately after the structure according to
  the manual.
- Unlike ma_audio_buffer_init(), the manual says pExistingData is copied
  when this API is used.
- The manual directs callers to use ma_audio_buffer_uninit_and_free()
  for this allocation form.
- Keep the distinction between an ordinary caller-owned structure and
  the combined allocation form explicit. Do not mix their cleanup paths.
- Verify the exact pointer type, allocator behavior, alignment and
  ownership contract in the implementation before wrapping this API.

4. Allocation callbacks
- The config carries allocation callbacks. Their exact fallback behavior,
  allocator pairing, and effect on each initialization function are not
  explained in this section.
- Do not assume that all three initialization forms allocate or own the
  source PCM memory in the same way.

C. PLAYBACK CURSOR, READING AND LOOPING
---------------------------------------

- An audio buffer has a playback cursor, similar in concept to a decoder
  cursor.
- ma_audio_buffer_read_pcm_frames() reads PCM frames and advances that
  cursor.
- The function returns the number of frames actually read, not merely a
  success/failure status.
- If the returned count is smaller than the requested count, the manual
  says the end of the buffer has been reached when looping is disabled.
- The loop parameter requests automatic looping. With valid input and
  looping enabled, the manual says the read should not return fewer
  frames than requested.
- To perform a manual restart, the documented example seeks to frame
  zero using ma_audio_buffer_seek_to_pcm_frame().
- A short read must be handled using the actual returned frame count.
  Never process the requested count as if all those frames were filled.
- Verify behavior for empty buffers, zero-frame reads, invalid cursors,
  and requests that cross the end of the buffer.

Important consequence:
- The cursor is state associated with the buffer object. A single
  ma_audio_buffer instance should not be assumed to provide independent
  playback positions for multiple simultaneous voices.
- If multiple voices need independent cursors, evaluate separate buffer
  instances or independent data-source wrappers over shared immutable
  PCM storage. Confirm the implementation's ownership and concurrency
  rules before choosing the final design.

D. MEMORY MAPPING: ma_audio_buffer_map() / ma_audio_buffer_unmap()
-----------------------------------------------------------------

- Mapping gives the caller a pointer to a segment of the internal PCM
  data instead of first copying those frames to a separate output
  buffer.
- The caller supplies a requested frame count; the API may map fewer
  frames if the buffer ends before that amount is available.
- On success, the returned frame count is the number of frames actually
  mapped. Use that count as the upper bound for processing.
- After a successful map, the caller must unmap the buffer.
- The frame count passed to ma_audio_buffer_unmap() determines how many
  mapped frames are consumed and how far the playback cursor advances.
- The caller may consume fewer frames than were mapped by passing a
  smaller count to unmap.
- Do not assume that merely mapping data advances the cursor by the
  entire mapped amount; the manual assigns cursor advancement to unmap.
- The map/unmap path does not perform looping automatically.
- For manual loop handling, the manual identifies ma_audio_buffer_at_end()
  and the MA_AT_END result from ma_audio_buffer_unmap() as ways to detect
  the end.
- MA_AT_END from unmap() is an end-of-buffer condition, not an error that
  should automatically be treated as a processing failure.
- A successful mapping creates a pairing obligation: ensure every
  successful map is followed by an appropriate unmap, including error
  or early-exit paths in the caller's processing logic.
- Do not retain the mapped pointer beyond the valid map/unmap interval
  unless the implementation explicitly documents that this is allowed.

E. IMPORTANT DISTINCTIONS AND LIMITATIONS
-----------------------------------------

1. Copying versus mapping
- init_copy() and alloc_and_init() concern ownership/copying at
  initialization.
- map()/unmap() concern access to a segment of already-stored PCM data.
- Mapping avoids an additional copy into an intermediate output buffer;
  it does not mean the buffer was created without any allocation or
  copying in the first place.

2. Reading versus mapping
- read_pcm_frames() provides a direct read operation with an explicit
  loop option.
- map()/unmap() provides access to a mapped segment and leaves loop
  boundary handling to the caller.
- These are alternative access patterns; do not combine their cursor
  effects without checking the implementation.

3. Format and channel layout
- The configuration establishes the format and channel count of the
  stored PCM frames.
- The section does not describe automatic format conversion, channel
  remixing, sample-rate conversion, spatialization, or mixing.
- Treat the buffer as data in its configured PCM representation. Use
  separately verified converter/mixer stages when a different
  representation is required.

4. Threading and real-time behavior
- This section does not promise that concurrent reads, map/unmap calls,
  seeks, or uninitialization on the same buffer are thread-safe.
- It does not state that every operation is allocation-free or safe in a
  real-time audio callback.
- Do not infer real-time safety merely because the API operates on
  memory rather than files. Verify locks, allocations and synchronization
  in the pinned implementation.

F. ENGINEERING RECOMMENDATIONS FOR CARNIVORES REMASTERED
-------------------------------------------------------

1. Make PCM ownership explicit
- Every buffer profile/wrapper should state whether the PCM storage is
  borrowed from application memory, copied into owned storage, or
  allocated together with the buffer object.
- Keep the storage alive for the entire period in which a borrowed buffer
  can access it.
- Use one matching cleanup path for each initialization path.

2. Separate shared asset data from playback state
- Treat immutable PCM asset storage and mutable playback cursor state as
  different architectural concerns.
- Avoid sharing one cursor-bearing buffer object between voices that
  must progress independently.
- Consider shared immutable sample storage plus per-voice cursors or
  source objects if the implementation supports that safely.
- This will matter for repeated weapon sounds, creature calls,
  environmental loops, and multiplayer listeners.

3. Select read or map/unmap deliberately
- Prefer read_pcm_frames() when its copy/read interface and loop handling
  suit the use case.
- Evaluate map/unmap when avoiding an intermediate memory copy is
  important and the caller can manage end-of-buffer and loop boundaries
  correctly.
- Do not assume map/unmap is automatically faster in every workload;
  benchmark representative frame sizes and channel counts.

4. Handle frame counts exactly
- Use the actual framesRead or mapped frame count for all downstream
  processing.
- Handle partial reads and end-of-buffer states explicitly.
- Make manual loop transitions deliberate and test for off-by-one errors
  at the final frame and first frame.

5. Keep game semantics outside the primitive
- The buffer should provide PCM storage/access and cursor behavior.
- Higher-level engine systems should decide which asset is played, when
  it starts, whether it loops, which entity/listener owns a voice, and
  how terrain, distance, occlusion or creature hearing affect it.
- The buffer itself does not implement our planned acoustic world model.

6. Real-time control
- Establish a single, explicit owner for cursor-affecting operations
  unless implementation review proves concurrent access safe.
- Publish control changes through a bounded audio command mechanism
  rather than allowing arbitrary game-thread calls to mutate an active
  buffer without synchronization.
- Keep uninitialization and memory release out of the real-time callback
  unless the implementation and engine lifetime design specifically
  guarantee safety.

G. DOCUMENTATION ANOMALIES AND FOLLOW-UP VERIFICATION
-----------------------------------------------------

Documentation/example issues to check:
1. In the alloc_and_init() example, the declaration
   "ma_audio_buffer* pBuffer" is missing a terminating semicolon.
2. The same example declares pBuffer, but the cleanup line is written as
   "ma_audio_buffer_uninit_and_free(&buffer)". This appears inconsistent
   with the pBuffer variable and likely has the wrong argument expression.
   Verify the function declaration before correcting the example in any
   project documentation.
3. The example uses "result" without showing its declaration in that
   snippet. This may rely on context omitted from the abbreviated example.
4. The phrase "with with" in the manual's seek sentence is a repeated-word
   typo; it does not change the API meaning.
5. The prose contains a grammatical error in the sentence describing
   cursor advancement during unmap(); record it as editorial rather than
   API behavior.

Implementation verification checklist:
1. Inspect ma_audio_buffer_config and the exact field types, default
   values and initialization validation.
2. Inspect the declarations and signatures for:
   ma_audio_buffer_init(),
   ma_audio_buffer_init_copy(),
   ma_audio_buffer_alloc_and_init(),
   ma_audio_buffer_uninit(),
   ma_audio_buffer_uninit_and_free(),
   ma_audio_buffer_read_pcm_frames(),
   ma_audio_buffer_seek_to_pcm_frame(),
   ma_audio_buffer_map(),
   ma_audio_buffer_unmap(),
   and ma_audio_buffer_at_end().
3. Confirm the exact argument expected by ma_audio_buffer_uninit_and_free()
   and resolve the apparent pBuffer/&buffer example mismatch.
4. Trace allocation ownership for every initialization path, including
   pExistingData == NULL, caller-provided memory, copied memory, and
   allocation callbacks.
5. Verify whether init_copy() copies the full PCM range and how size and
   byte-count overflow are validated.
6. Verify alignment and layout of the contiguous alloc_and_init()
   allocation, including the location of PCM bytes after the structure.
7. Confirm the lifetime requirement for pExistingData and whether the
   API ever frees caller-provided data.
8. Trace read cursor advancement for normal reads, partial reads,
   looping reads, zero-frame requests and end-of-buffer reads.
9. Verify manual seek bounds and behavior when seeking to the exact end.
10. Verify map() behavior for empty buffers, end-of-buffer conditions,
    repeated mapping, and requests larger than the remaining frames.
11. Verify whether a successful map must always be paired with unmap()
    and how unmap() validates its consumed frame count.
12. Confirm precisely when the cursor advances and how partial consumption
    through unmap() affects the next map/read.
13. Verify ma_audio_buffer_at_end() and all MA_AT_END return paths,
    including the documented non-error use of MA_AT_END from unmap().
14. Determine whether read() and map()/unmap() may be mixed safely on one
    buffer and how they share cursor state.
15. Inspect thread-safety, locking and lifetime behavior for concurrent
    read, map, seek and uninit calls.
16. Determine whether any operation allocates, blocks, or performs work
    unsuitable for a real-time callback.
17. Verify whether the mapped pointer is writable, read-only by contract,
    or valid only until unmap; do not retain it without explicit support.
18. Test loop boundaries and frame accounting using small buffers with
    known sample values.
19. Test borrowed, copied and contiguous-allocation modes with allocator
    instrumentation and lifetime checks.
20. Compare read() versus map()/unmap() cost for representative PCM
    formats, channels and block sizes.
21. Decide which access mode best fits our engine's asset storage and
    voice playback model after the implementation review.

H. SECTION 13 CONCLUSION
------------------------

- ma_audio_buffer is an in-memory raw PCM buffer with a playback cursor.
- ma_audio_buffer_init() does not copy the memory referenced by
  pExistingData; the application must preserve that memory's lifetime.
- ma_audio_buffer_init_copy() is the documented choice when a copy is
  desired.
- ma_audio_buffer_alloc_and_init() places the buffer object and audio data
  in one contiguous allocation, and the manual says it copies
  pExistingData.
- Each initialization/allocation form has a corresponding cleanup
  requirement; the exact signatures and ownership rules must be checked
  in the pinned implementation.
- read_pcm_frames() returns the number of frames actually read and
  supports a loop option. A short read indicates the end when looping is
  disabled.
- map()/unmap() provides access to an available segment without an
  intermediate output copy. The consumed frame count passed to unmap()
  determines cursor advancement.
- Mapping does not provide automatic looping. The caller must handle the
  end using at_end() or the MA_AT_END result from unmap().
- The manual includes a likely variable/argument mismatch and missing
  semicolon in the alloc_and_init() example; these are recorded for
  declaration-level verification rather than silently corrected.
- Thread-safety, real-time guarantees, allocator details and exact
  edge-case behavior remain open for implementation review.
- Section 13 is REVIEWED at the documentation level. No source code was
  modified; the verification checklist remains open.


======================================================================
SECTION 14 — RING BUFFERS
Status: REVIEWED (documentation level)
======================================================================

Source location:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Reviewed documentation range: section 14, approximately lines 3539–3607.
- Source blob SHA: b8f61372d97c88b54b97227a5d1d60902726b8e4

A. SECTION OVERVIEW
-------------------

miniaudio documents two related single-producer/single-consumer ring
buffer APIs:

1. ma_rb:
   - Operates on bytes.
   - The caller requests and commits byte counts.

2. ma_pcm_rb:
   - Operates on PCM frames.
   - Its configuration includes sample format and channel count.
   - It is described as a wrapper around ma_rb and otherwise follows the
     same general model.

The manual explicitly describes these ring buffers as lock-free for the
single-producer, single-consumer use case. It also explicitly warns that
the ring buffer is thread-safe only with one consumer thread and one
producer thread.

This is not a general multi-producer/multi-consumer queue. Do not infer
that several worker threads can write to one instance, or that several
audio/render threads can read from one instance, without an external
serialization architecture or separate buffers.

B. MEMORY, INITIALIZATION AND ALLOCATION
----------------------------------------

1. Standard PCM initialization
- ma_pcm_rb_init() receives the PCM sample format, channel count, buffer
  capacity in frames, an optional preallocated backing-memory pointer,
  optional allocation callbacks, and the ring-buffer object.
- The sample format and channel count are needed because the API counts
  PCM frames rather than raw bytes.
- The manual's example passes NULL for the backing memory and allocation
  callbacks.
- When allocation callbacks are NULL, the manual says MA_MALLOC() and
  MA_FREE() are used.

2. Byte-level initialization
- ma_rb_init() is the byte-oriented alternative.
- It receives a capacity in bytes rather than a PCM format, channel count
  and frame count.
- Choose it for generic byte transport; choose ma_pcm_rb for PCM frame
  transport when frame semantics are useful.

3. Caller-provided backing memory
- The manual permits the caller to allocate the ring buffer's backing
  memory and provide it during initialization.
- This provides control over storage allocation and may be useful for
  custom memory arenas or preallocated real-time resources.
- The section does not fully describe ownership transfer, alignment
  requirements for caller-provided storage, or the exact lifetime
  contract. Verify these in the declarations and implementation.
- Do not assume the library owns or frees caller-provided memory.

4. Allocation callbacks
- The manual exposes ma_allocation_callbacks for custom allocation.
- Their exact use, allocation sizes, alignment requirements and matching
  free behavior require implementation-level verification.
- Preallocation may help avoid runtime allocation, but it does not by
  itself prove that every operation is allocation-free or real-time safe.

C. INTERLEAVED AND DEINTERLEAVED PCM
------------------------------------

- Unlike many other miniaudio APIs, ring buffers support both interleaved
  and deinterleaved streams.
- The standard ma_pcm_rb_init() path is presented as the common example.
- Use ma_pcm_rb_init_ex() when a deinterleaved buffer is required.
- In deinterleaved mode, each sub-buffer has an offset from the others
  based on a stride.
- The manual identifies three helpers for working with the sub-buffers:
  ma_pcm_rb_get_subbuffer_stride(),
  ma_pcm_rb_get_subbuffer_offset(),
  and ma_pcm_rb_get_subbuffer_ptr().
- Do not assume that a deinterleaved ring buffer is one ordinary
  interleaved PCM byte sequence.
- Before writing format-independent wrappers, determine the memory
  layout, stride units, per-channel pointer calculation and alignment
  rules for the selected configuration.

Engineering implication:
- Keep interleaved/deinterleaved layout explicit in configuration and
  metadata.
- Consumers must interpret the acquired pointers using the exact layout
  used at initialization.
- Test channel separation and frame accounting instead of assuming a
  contiguous interleaved layout.

D. ACQUIRE / COMMIT PROTOCOL
----------------------------

The central ring-buffer protocol is a two-stage operation:

1. Acquire
- ma_pcm_rb_acquire_write() reserves an available region for the producer.
- ma_pcm_rb_acquire_read() obtains an available region for the consumer.
- The caller supplies the requested frame count.
- The output frame count is adjusted to the number actually acquired.
- The returned pointer identifies the region that the caller may access
  for this operation.

2. Contiguous-region limitation
- A ring buffer wraps around at its capacity boundary.
- When the requested frames would cross that boundary, the acquire
  operation clamps the returned region at the end of the buffer.
- The actual acquired count can therefore be smaller than the requested
  count even when additional data/space exists after wraparound.
- The caller must use the returned count, not blindly process the
  original requested count.
- If more frames are required, the caller must complete the current
  acquire/commit operation and then acquire another region as appropriate.
- Verify exact wraparound behavior and whether a second acquire is
  immediately available after committing the first segment.

3. Work on the acquired region
- The producer writes only within the acquired write region.
- The consumer reads only within the acquired read region.
- Do not exceed the actual acquired frame/byte count.
- Do not hold an acquired region indefinitely; the protocol should be
  completed promptly and predictably.

4. Commit
- After processing the acquired region, call the matching commit API:
  ma_pcm_rb_commit_write() or ma_pcm_rb_commit_read().
- The commit call updates the ring buffer's write or read pointer.
- The buffer pointer passed to commit must be the pointer returned by the
  corresponding earlier acquire call; the manual says it is used only
  for validation.
- The frame count passed to commit is what advances the pointer.
- The committed count may be smaller than the count originally requested
  or acquired.
- This enables partial consumption/production of a reserved region.
- Commit the number of frames actually written or consumed, not the
  requested count and not automatically the full acquired count.

5. Correct pairing and ownership
- Treat acquire/commit as a paired protocol for each operation.
- Do not use a pointer from a different acquire operation as the commit
  validation pointer.
- Do not commit more frames than were acquired.
- Do not access the region as though it remains reserved after commit.
- Inspect the implementation to determine behavior for invalid pointers,
  invalid commit counts, repeated commits, zero-count commits and
  unmatched acquire/commit sequences.
- The exact behavior of simultaneous acquire operations from one side is
  not specified by this manual section; do not assume they are supported.

The same general byte-count pattern applies to ma_rb, using the ma_rb
functions and byte counts rather than PCM frame counts.

E. POINTER DISTANCE AND DRIFT CORRECTION
----------------------------------------

The manual identifies:
- ma_pcm_rb_pointer_distance()
- ma_pcm_rb_seek_read()
- ma_pcm_rb_seek_write()

These can be combined to correct drift between read and write pointers.

The documented restrictions and guidance are important:
- The ring-buffer pointers can only be moved forward.
- The consumer thread should move the read pointer forward.
- The producer thread should move the write pointer forward.
- If there is too much space between the pointers, the manual advises
  moving the read pointer forward.
- If there is too little space between the pointers, it advises moving
  the write pointer forward.

Interpretation and caution:
- Moving the read pointer forward can skip/discard data that has not yet
  been consumed.
- Moving the write pointer forward changes the producer's logical
  position; do not assume this is equivalent to producing valid PCM
  samples or that the skipped area contains initialized data.
- The manual gives high-level drift-correction guidance but does not
  define a complete clock-synchronization controller, target occupancy,
  correction interval, safe threshold or audio-quality policy.
- Do not implement automatic drift correction by blindly seeking either
  pointer. First inspect the exact pointer-distance convention and seek
  semantics, then define a bounded correction policy appropriate to the
  producer/consumer clocks.
- Keep pointer adjustment on the thread designated as the owner of that
  pointer, as the manual directs.

F. CAPACITY LIMIT
-----------------

The manual states that the maximum ring-buffer size in bytes is:

    0x7FFFFFFF - (MA_SIMD_ALIGNMENT - 1)

The documented reason is:
- The most significant bit is used internally to encode a loop flag.
- Internally managed buffers are always aligned to MA_SIMD_ALIGNMENT.

Consequences:
- Do not treat the capacity parameter as an unrestricted size_t-sized
  quantity.
- Validate requested byte capacity against the documented maximum.
- For PCM buffers, calculate the byte footprint from frame count,
  channel count, sample format and selected memory layout before
  initialization, and verify how the implementation validates this
  relationship.
- Check multiplication overflow before computing a requested allocation
  size.
- The exact capacity validation and whether external backing memory has
  additional restrictions must be verified in the source.

G. THREAD-SAFETY AND ENGINEERING BOUNDARIES
-------------------------------------------

The SPSC restriction is a core API contract, not a minor optimization.

Safe design pattern to evaluate:
- One designated producer thread writes to a ring buffer.
- One designated consumer thread reads from that same ring buffer.
- The producer and consumer do not exchange roles.
- Each side owns its respective pointer and performs the relevant
  acquire/commit and permitted seek operations.
- Any additional producers or consumers must be serialized elsewhere or
  use separate ring buffers.
- A central fan-in stage may combine data from several sources before
  feeding one SPSC buffer, if that architecture meets latency and
  scheduling requirements.
- For multiple independent consumers, evaluate separate rings or another
  explicitly designed distribution mechanism; do not let consumers race
  on one ma_rb/ma_pcm_rb instance.

Potential use in Carnivores Remastered:
- A decoder/streaming worker can be the sole producer while the audio
  callback is the sole consumer for a particular PCM stream.
- A procedural synthesis worker could produce blocks for one audio-side
  consumer, if its latency and synchronization model are suitable.
- A capture callback could be the producer while one recording/processing
  worker consumes the captured PCM.
- These are candidate patterns, not automatic miniaudio features. Our
  engine must decide ownership, buffer capacity, underflow/overflow
  policy, scheduling and shutdown behavior.

Missing policies in this manual section:
- It does not specify what our application should do when the producer
  cannot write enough frames (full buffer).
- It does not specify what our application should do when the consumer
  cannot read enough frames (empty/underflow).
- It does not define a universal drop-oldest/drop-newest, block, retry,
  silence-fill or backpressure policy.
- It does not provide a complete multi-stream synchronization system.
- It does not promise that arbitrary pointer correction is inaudible.
- These policies belong to our engine architecture and must be explicitly
  designed and tested.

H. ENGINEERING RECOMMENDATIONS FOR OUR AUDIO ENGINE
---------------------------------------------------

1. Treat each ring as an SPSC channel
- Document the unique producer and consumer for every ring buffer.
- Record which thread owns each side.
- Reject designs that silently introduce a second producer or consumer.
- Prefer multiple explicit SPSC channels over pretending one ring is
  MPMC-safe.

2. Choose bytes or PCM frames intentionally
- Use ma_pcm_rb for PCM transport when frame counts, sample format and
  channel count are part of the contract.
- Use ma_rb for generic byte streams where PCM frame semantics do not
  apply.
- Do not mix byte counts and frame counts in wrapper APIs.

3. Make data layout part of the contract
- Record sample format, channel count, interleaving mode, stride and
  capacity with the ring's configuration.
- Ensure producer and consumer agree on exactly the same layout.
- Do not pass deinterleaved storage to code that assumes interleaved PCM.

4. Use the actual acquired and committed counts
- Treat acquired counts as authoritative.
- Process only the acquired range.
- Commit only the amount actually written/read.
- Handle wraparound as multiple bounded regions rather than assuming
  every acquire returns the entire requested block.

5. Define full and empty behavior at engine level
- Decide what a producer does when the ring is full.
- Decide what the audio consumer does when the ring is empty or contains
  fewer frames than requested.
- Avoid blocking the real-time audio callback waiting for a producer.
- Consider bounded silence fill, controlled dropping, or a higher-level
  rescheduling policy only after defining which behavior preserves the
  intended sound/event semantics.
- Record counters/diagnostics for underruns, overruns and occupancy
  without adding unbounded work to the callback.

6. Manage drift deliberately
- Measure pointer distance/occupancy and clock drift before applying
  correction.
- Define a target occupancy, thresholds, correction amount and maximum
  correction rate.
- Keep read-pointer correction on the consumer and write-pointer
  correction on the producer.
- Treat skipping source audio or advancing the producer position as
  potentially audible/destructive operations.
- Prefer a resampling or clock-domain strategy when appropriate, after
  evaluating its cost and quality; pointer seeking is not a substitute
  for a full clock synchronization design.

7. Allocate predictably
- Evaluate preallocated backing memory for resources whose capacity is
  known in advance.
- Validate alignment, capacity and allocator lifetime.
- Avoid allocating or freeing backing storage in the audio callback.
- Do not assume that preallocation alone proves all ring operations are
  real-time safe; inspect the implementation.

8. Plan shutdown and lifetime
- Stop or otherwise coordinate producer and consumer activity before
  uninitializing or freeing a ring buffer.
- Ensure neither side retains a pointer into the ring after teardown.
- Verify whether uninit requires external quiescence and whether it
  performs allocations, locks or waits.

I. DOCUMENTATION LIMITATIONS AND FOLLOW-UP IMPLEMENTATION VERIFICATION
----------------------------------------------------------------------

Documentation observations:
1. The prose says lock-free SPSC and later explicitly says thread-safe
   only for one consumer and one producer. These two statements reinforce
   the same restriction; they do not imply general multi-thread safety.
2. The section says ma_pcm_rb is a wrapper around ma_rb, but the exact
   internal structure and whether every internal detail is identical
   should be established from the implementation.
3. The acquire/commit descriptions explain partial counts and pointer
   validation but do not specify all invalid-call behavior.
4. The pointer-distance/drift paragraph is intentionally high-level and
   is not a complete synchronization algorithm.
5. The maximum size is expressed in bytes even for discussion of the PCM
   wrapper; verify the exact conversion/validation for PCM frame capacity.
6. The manual does not define application-level full/empty handling,
   scheduling, shutdown coordination or real-time guarantees.

Implementation verification checklist:
1. Inspect declarations and exact signatures for ma_rb and ma_pcm_rb
   initialization, uninitialization, acquire, commit, seek and distance
   APIs.
2. Inspect ma_pcm_rb_init() and ma_pcm_rb_init_ex() configuration rules,
   defaults and validation.
3. Trace ma_rb_init() and determine whether capacity must satisfy any
   power-of-two, minimum-size or alignment requirements.
4. Verify ownership and lifetime of caller-provided backing memory.
5. Verify allocator callback behavior and the exact allocation/free
   pairing for internally allocated memory.
6. Confirm MA_SIMD_ALIGNMENT requirements for internal and external
   backing buffers.
7. Verify interleaved and deinterleaved address calculations, stride
   units, sub-buffer offsets and pointer helpers.
8. Confirm whether format, channel count, layout or capacity can change
   after initialization; do not assume reconfiguration is supported.
9. Trace acquire_read/acquire_write and determine how available space or
   readable data is calculated.
10. Verify exactly how acquire clamps at the physical end of the backing
    ring and how wraparound is continued by subsequent acquire calls.
11. Verify whether acquire can return success with zero frames and how
    empty/full conditions are represented.
12. Trace commit_read/commit_write validation, pointer matching and
    accepted commit counts.
13. Determine behavior for commit counts smaller than acquired counts,
    zero counts, excessive counts, invalid pointers and repeated commits.
14. Determine whether a caller may have more than one outstanding read
    or write acquisition; document the supported protocol exactly.
15. Inspect the atomic operations and memory ordering that make the
    SPSC producer/consumer exchange safe.
16. Confirm whether the implementation truly avoids locks and allocations
    in steady-state acquire/commit operations.
17. Verify the pointer-distance convention across wraparound and empty,
    full and equal-pointer states.
18. Trace seek_read/seek_write bounds and confirm that only forward
    movement is accepted in all relevant cases.
19. Verify which thread is expected to call each seek function and what
    happens if the wrong thread adjusts a pointer.
20. Validate the documented maximum byte capacity and all overflow
    checks, including PCM frame-to-byte multiplication.
21. Determine the exact behavior when the producer reaches a full buffer
    and when the consumer reaches an empty buffer.
22. Verify safe shutdown/uninit requirements while producer/consumer
    activity is in progress.
23. Perform isolated source-level checks and later controlled tests for
    wraparound, partial acquire/commit, interleaved/deinterleaved layouts,
    one-producer/one-consumer operation and drift handling, following the
    project's agreed testing stages.

J. SECTION 14 CONCLUSION
-----------------------

- miniaudio provides ma_rb for byte-oriented and ma_pcm_rb for PCM-frame-
  oriented ring-buffer transport.
- Both are documented as lock-free for a single producer and a single
  consumer. They are not general multi-producer/multi-consumer queues.
- Ring buffers support interleaved and deinterleaved PCM; ma_pcm_rb_init_ex()
  and the sub-buffer helpers support the deinterleaved case.
- The caller may provide backing memory or let miniaudio allocate it.
  Exact ownership, alignment and allocator details remain to be verified.
- acquire_read/acquire_write return a pointer and the actual contiguous
  region acquired. The actual region may be shorter than requested when
  the request would cross the ring's physical end.
- commit_read/commit_write advance the corresponding pointer by the
  committed count; this count may be smaller than the acquired count.
- The pointer passed to commit is the pointer from the matching acquire
  and is used for validation according to the manual.
- Pointer-distance and forward-only seek functions can support drift
  correction, but the manual does not define a complete drift-control
  algorithm.
- The documented maximum capacity in bytes is
  0x7FFFFFFF-(MA_SIMD_ALIGNMENT-1); validate sizes and arithmetic before
  allocating.
- Full/empty handling, overflow/underflow policy, scheduling, lifetime and
  shutdown coordination must be designed at our engine level.
- Section 14 is REVIEWED at the documentation level. No source code was
  modified; implementation verification remains open.


======================================================================
SECTION 15 — BACKENDS
Status: REVIEWED (documentation level)
======================================================================

Source location:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Reviewed documentation range: section 15, approximately lines 3608–3701.
- Source blob SHA: b8f61372d97c88b54b97227a5d1d60902726b8e4

A. SECTION OVERVIEW AND BACKEND SELECTION
-----------------------------------------

A backend is miniaudio's platform/system-specific layer for communicating
with an audio implementation supplied by the operating system, runtime,
or environment.

The manual lists the supported backends in default priority order.
When the application does not explicitly specify a backend while
initializing a context or device, miniaudio attempts the available
backends in that order.

Important qualification:
- Backends that are not usable for the build target are excluded from
  that build.
- The table is therefore not a promise that every compiled application
  contains every listed backend.
- The Windows example explicitly says that ALSA, being Linux-specific,
  is not included in a Windows build.
- Build configuration and platform selection determine which backend
  implementations are actually present.

The documented table, in its stated default priority order:

1. WASAPI — ma_backend_wasapi — Windows Vista+
2. DirectSound — ma_backend_dsound — Windows XP+
3. WinMM — ma_backend_winmm — Windows 95+
4. Core Audio — ma_backend_coreaudio — macOS and iOS
5. sndio — ma_backend_sndio — OpenBSD
6. audio(4) — ma_backend_audio4 — NetBSD and OpenBSD
7. OSS — ma_backend_oss — FreeBSD
8. PulseAudio — ma_backend_pulseaudio — cross-platform, but disabled on
   Windows, BSD and Android
9. ALSA — ma_backend_alsa — Linux
10. JACK — ma_backend_jack — cross-platform, but disabled on BSD and
    Android
11. AAudio — ma_backend_aaudio — Android 8+
12. OpenSL ES — ma_backend_opensl — Android API level 16+
13. Web Audio — ma_backend_webaudio — Web through Emscripten
14. Custom — ma_backend_custom — cross-platform
15. Null — ma_backend_null — cross-platform, not used on Web

The exact ordering above is the documented default fallback priority,
not a recommendation that every application should rely on automatic
selection. An application that needs a specific backend or deterministic
platform behavior should inspect the explicit backend-selection API and
the build's enabled-backend list.

B. PLATFORM BACKEND AVAILABILITY AND BUILD IMPLICATIONS
------------------------------------------------------

1. Windows
- The documented priority is WASAPI, then DirectSound, then WinMM.
- The table associates WASAPI with Windows Vista and later, DirectSound
  with Windows XP and later, and WinMM with Windows 95 and later.
- This is the compatibility statement in the pinned manual; verify the
  actual supported Windows versions and enabled implementations for our
  compiler/build configuration.
- A backend's presence in the source does not prove that it is enabled
  in a particular build. The build switches and implementation guards
  must be inspected.

2. Apple platforms
- Core Audio is the listed backend for macOS and iOS.
- The table does not separately list iPadOS. Do not infer a separate
  backend requirement from that omission; inspect the target/build
  conditions and verify the intended iOS-family deployment.
- The documentation table alone does not describe every Apple platform
  capability, permission or device-selection rule.

3. BSD family
- sndio is documented as currently enabled only for OpenBSD builds.
- audio(4) is documented for NetBSD and OpenBSD.
- The manual warns that on OpenBSD it may be necessary to disable
  sndiod before audio(4) can be used.
- OSS is listed for FreeBSD.
- Do not generalize one BSD backend's availability to all BSD variants.
  Backend build guards and the actual target OS need to be checked.

4. Linux and cross-platform backends
- ALSA is listed for Linux.
- PulseAudio is marked cross-platform but disabled on Windows, BSD and
  Android in this version's table.
- JACK is marked cross-platform but disabled on BSD and Android.
- The table does not list PipeWire as a separate backend. Do not infer
  that the named PulseAudio or ALSA backends represent a distinct native
  PipeWire backend. Inspect the implementation and the host audio
  compatibility layer before documenting any PipeWire behavior.

5. Android
- AAudio is listed for Android 8 and later.
- OpenSL ES is listed for Android API level 16 and later.
- The section gives separate operational constraints for these backends,
  documented below.
- Backend availability in a particular Android binary depends on build
  options and runtime/platform support; verify the actual fallback and
  failure behavior for each targeted API level.

6. Web / Emscripten
- Web Audio is the documented Web backend and is used through Emscripten.
- The section lists special compiler-flag restrictions and browser
  activation behavior.
- Treat a Web/Emscripten build as a distinct platform integration rather
  than assuming that a desktop backend can be reused unchanged.

7. Custom and Null
- Custom is listed as cross-platform.
- Null is also listed as cross-platform, with the explicit exception
  that it is not used on Web.
- The table does not describe the detailed custom-backend contract or
  the exact operational semantics of the Null backend. These need
  separate implementation inspection.
- Do not assume that Null provides audible output or that Custom is
  automatically configured for a real device; inspect their actual
  vtables, device behavior and intended use.

C. WASAPI — WINDOWS-SPECIFIC SAMPLE-RATE BEHAVIOR
------------------------------------------------

The manual documents a special WASAPI shared-mode case:

- Low-latency shared mode is disabled when the application supplies a
  sample rate different from the device's native sample rate.
- The documented cause is failure of
  IAudioClient3_InitializeSharedAudioStream() when the
  AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM flag is specified.
- The documented workaround is setting
  wasapi.noAutoConvertSRC to true in the device configuration.
- With noAutoConvertSRC enabled, miniaudio uses its own internal
  resampler instead. The manual says this allows low-latency shared
  mode to be used in this case.

Engineering interpretation:
- The option changes where sample-rate conversion takes place: it
  avoids relying on the described WASAPI automatic conversion path and
  uses miniaudio's resampler.
- This is not simply a generic "disable resampling" switch.
- It creates a trade-off that must be measured: device/OS conversion
  versus miniaudio's own conversion, with consequences for latency,
  CPU usage, quality and consistency.
- Do not enable it globally without testing the target device modes.
- Verify the exact configuration field name and behavior against the
  pinned declarations and WASAPI implementation.

D. PULSEAUDIO — LINUX GLITCH NOTE
---------------------------------

The manual notes that users who experience glitches, noise, skips or
crackling on Arch Linux may consult the Arch Wiki's PulseAudio
troubleshooting guidance. It also suggests considering another backend,
such as ALSA.

This is troubleshooting guidance, not a claim that PulseAudio is
generally unreliable or that ALSA is always superior.

Engineering implications:
- Record the actual backend selected at runtime when investigating
  platform-specific audio problems.
- Reproduce glitches with the same server, device, sample rate,
  channel count and buffer settings before attributing the problem to
  miniaudio or to a particular backend.
- Compare alternate backends only when they are actually available and
  enabled in the build.
- Keep backend-specific troubleshooting separate from common engine DSP
  and game-world audio logic.

E. ANDROID BACKEND DETAILS
--------------------------

1. Capture permission
- The manual reminds developers to add the RECORD_AUDIO permission to
  the Android manifest for audio capture:
  <uses-permission android:name="android.permission.RECORD_AUDIO" />
- This is a manifest declaration requirement stated by the manual.
- The section does not describe the complete Android runtime permission
  flow. Verify the target Android versions' runtime permission and
  application lifecycle requirements separately before implementing
  capture.
- Do not request recording permission for an output-only application
  unless another feature actually needs microphone capture.

2. OpenSL ES context restriction
- Only one ma_context can be active at any given time when using OpenSL ES.
- The manual attributes this to an OpenSL ES limitation.
- This matters when designing multi-context applications or separate
  engine subsystems.
- Do not create independent OpenSL ES contexts for multiple engine
  instances without first verifying the limitation and designing an
  appropriate shared-context arrangement.
- Verify whether multiple devices can coexist under one context and
  what the exact lifecycle restrictions are.

3. AAudio enumeration
- The manual says AAudio enumerates only default devices.
- The reason given is that AAudio has no device-enumeration API; the
  device list is obtained through Java.
- The application may perform its own enumeration in Java, assign the
  desired ID to ma_device_id.aaudio, and pass that device ID to
  ma_device_init().
- This means native AAudio enumeration and application-level device
  discovery are separate concerns in this documented version.
- If our application needs device selection, plan the Java/native
  boundary explicitly rather than assuming the C backend can enumerate
  every device.
- Verify the ID representation, lifetime and handoff rules in the
  actual Android implementation.

4. Resampling by the backend
- The manual says the backend API performs resampling where possible.
- The stated reason is to benefit from device-specific optimizations
  that the driver may implement, instead of always using miniaudio's
  built-in resampler.
- This is a deliberate platform integration choice.
- Do not assume that every platform performs conversion identically or
  that the same resampling implementation is used on all devices.
- Verify when conversion is performed by the backend, when miniaudio's
  converter/resampler is used, and how actual device format/rate is
  negotiated.
- When comparing output quality or latency between platforms, record
  the actual negotiated format, sample rate and conversion path.

F. BSD BACKEND DETAILS
----------------------

- The manual says sndio is currently enabled only on OpenBSD builds.
- audio(4) is documented for OpenBSD, but sndiod may need to be disabled
  before it can be used.
- OSS is listed in the backend table for FreeBSD.
- These are distinct interfaces and should not be treated as one
  generic "BSD backend".
- Verify compile-time guards, device discovery and initialization
  failures on every BSD target we decide to support.

G. UWP DETAILS
--------------

The manual treats UWP separately from the main backend table:

- UWP supports only the default playback and capture devices.
- UWP requires the Microphone capability to be enabled in the
  application's Package.appxmanifest for microphone capture.
- The section does not identify a separate UWP backend enum in the
  table. Do not invent one or assume that UWP's exact implementation
  path is obvious from this paragraph.
- Verify how UWP is selected in the source, which backend implementation
  it uses, and whether playback and capture restrictions differ.
- Keep the manifest capability requirement distinct from the Android
  RECORD_AUDIO permission; they are platform-specific mechanisms.

H. WEB AUDIO / EMSCRIPTEN DETAILS
---------------------------------

1. Compiler flags
- For the Emscripten build, the manual says not to use -std=c* compiler
  flags or -ansi.
- It explicitly limits this restriction to Emscripten; do not carry it
  over to native Windows, Linux, macOS, Android or iOS builds.
- This is relevant to our C23 build configuration: the Web target needs
  its own compiler-flag policy rather than blindly reusing the native
  C23 flags.
- Verify the exact current Emscripten compiler/toolchain requirements
  and the source's conditional compilation before setting the Web build.

2. Global JavaScript object
- The first context initialization creates a global object named
  "miniaudio".
- The manual describes its primary purpose as a factory for device
  objects.
- This is an implementation detail of the documented Web Audio backend.
  Avoid depending on undocumented internal properties of this global
  object.
- Verify object lifetime, repeated context initialization and behavior
  when multiple application instances share the same page.

3. ScriptProcessorNode
- The pinned manual says the Web Audio backend currently uses
  ScriptProcessorNode.
- It also acknowledges that ScriptProcessorNode has been deprecated
  and may need to be replaced in the future.
- Treat this as a known maintenance/latency/compatibility concern for
  the pinned version, not as a promise that a newer miniaudio revision
  uses the same implementation.
- Inspect the actual implementation before choosing this backend for a
  long-lived Web deployment.
- Evaluate the browser's supported audio callback mechanism and the
  integration/real-time constraints of any future replacement.

4. Browser user activation
- The manual explains that browser policy may prevent automatic media
  output before the page receives user input.
- Starting the device may fail if playback is started before such an
  interaction is handled.
- Design the Web application so that an explicit user action can
  initialize/resume or start audio as required by the browser.
- Treat this as a browser lifecycle/activation constraint, not merely
  an audio initialization bug.
- Verify behavior across target browsers and versions; do not assume
  that one browser's activation behavior proves all others behave the
  same.

I. ARCHITECTURAL IMPLICATIONS FOR CARNIVORES REMASTERED
------------------------------------------------------

1. Separate the platform backend from game audio semantics
- A backend should provide the platform/device-facing input/output path.
- Our own engine should retain ownership of game-specific sound events,
  procedural sound generation, world acoustics, creature hearing,
  listener logic, mixing policy and higher-level spatial behavior.
- Do not make WASAPI, Core Audio, ALSA, AAudio or Web Audio the owner of
  game-world simulation.
- Keep platform-specific code behind a narrow adapter boundary so the
  common engine does not depend on platform headers or APIs.

2. Select one explicit device ownership path
- The application should have a clear owner for the active output stream.
- Avoid opening competing device streams from multiple libraries or
  engine subsystems unless a deliberate routing/aggregation design
  requires it.
- Backend choice should be a platform integration decision, not a
  mechanism for duplicating audio output accidentally.
- Keep capture as a separate capability with its own permission and
  lifecycle requirements.

3. Do not assume identical backend behavior
- Device enumeration, sample-rate conversion, low-latency behavior,
  available devices, permissions and startup constraints differ by
  backend.
- The common engine should query/report negotiated device properties
  instead of assuming every platform accepted the requested format.
- Keep diagnostics for selected backend, device identity, requested and
  actual format/rate/channel count, and initialization/start failure.

4. Make fallback behavior observable
- Automatic fallback is useful, but it can hide which backend is
  actually running.
- Record the chosen backend and initialization errors in diagnostics.
- Provide explicit backend selection for controlled troubleshooting
  where supported.
- Do not mistake fallback success for proof that the preferred backend
  worked.

5. Treat Web and UWP as separate deployment profiles
- Web has Emscripten compiler, browser activation and Web Audio
  implementation constraints.
- UWP has default-device and manifest capability restrictions.
- Avoid forcing either profile through a desktop-only configuration.
- Keep build presets, permissions/capabilities and runtime initialization
  documented per target.

6. Be deliberate with Android context and Java responsibilities
- Account for the OpenSL ES one-active-context limitation.
- Plan Java-side AAudio device enumeration if selecting non-default
  devices is required.
- Keep Java/native device identity handoff and lifecycle ownership
  explicit.
- Distinguish playback-only features from capture features so permission
  requests are not unnecessarily broad.

J. DOCUMENTATION LIMITATIONS AND FOLLOW-UP IMPLEMENTATION VERIFICATION
----------------------------------------------------------------------

Documentation observations and cautions:
1. The table is a default fallback order, not a statement that all
   backends are compiled for every target.
2. The table is tied to the pinned v0.11.26 version and its stated
   platform support; it must not be treated as a complete, timeless
   platform compatibility matrix.
3. iPadOS is not named separately in the table even though Core Audio is
   listed for iOS; verify the actual target guards and supported build.
4. PipeWire is not listed as a separate backend; do not claim native
   PipeWire backend support based only on this section.
5. UWP is described in a separate subsection but does not appear as a
   separate row in the backend table; inspect the implementation path.
6. The Null and Custom backend descriptions are only brief table labels;
   their detailed semantics require separate source inspection.
7. The Emscripten ScriptProcessorNode note is specifically about this
   pinned version and may require re-evaluation before any future
   library upgrade.
8. The browser activation note is high-level; verify current behavior
   for each supported browser and the exact device start/resume flow.
9. Android's manifest permission reminder does not document the complete
   runtime permission flow.
10. The section does not define our engine's backend selection policy,
    fallback logging, stream ownership or cross-platform diagnostics.

Additional target-platform gap:
- Windows Phone and HarmonyOS are part of the wider platform ambitions
  discussed for the project, but neither is named in this miniaudio
  backend table or its platform-specific notes.
- This is not sufficient evidence to claim that either platform is
  impossible to support. It means this section does not document a ready
  backend path for them.
- Treat both as separate research items: investigate their native audio
  APIs, toolchains, deployment constraints and whether a custom backend
  or another integration layer would be required before adding either
  target to an official support matrix.

Implementation verification checklist:
1. Inspect ma_backend, ma_backend_vtable and all backend enum values.
2. Inspect the backend initialization code to confirm the default
   fallback order and how unavailable/disabled backends are filtered.
3. Determine how explicit backend selection bypasses or interacts with
   the default priority sequence.
4. Inspect build macros and CMake/build-system options that enable or
   disable each backend.
5. Generate or inspect the actual enabled-backend list for each intended
   target and architecture.
6. Verify Windows backend guards and initialization paths for WASAPI,
   DirectSound and WinMM.
7. Inspect wasapi.noAutoConvertSRC declaration and confirm how it
   changes WASAPI flags and miniaudio resampler usage.
8. Verify low-latency shared-mode behavior with matching and mismatching
   application/device sample rates, without assuming the documentation
   covers every Windows configuration.
9. Inspect Core Audio implementation and build conditions for macOS and
   iOS-family targets, including the intended iPadOS build.
10. Inspect PulseAudio and ALSA initialization, device enumeration,
    fallback and failure reporting on Linux.
11. Inspect JACK availability and whether its disabled platform list
    matches the documented table.
12. Inspect sndio, audio(4) and OSS build guards and platform selection
    for each supported BSD.
13. Verify the OpenBSD sndiod interaction and document any runtime
    preconditions.
14. Inspect Android OpenSL ES context ownership and prove the one-active-
    context restriction in the actual implementation.
15. Verify AAudio's device ID structure and how a Java-enumerated device
    ID is passed through ma_device_init().
16. Inspect Android backend sample-rate negotiation and determine when
    backend-level resampling is preferred over miniaudio conversion.
17. Verify Android manifest and runtime permission responsibilities for
    capture in our app integration.
18. Inspect the UWP compile-time selection and its relationship to the
    backend enum/implementation.
19. Verify UWP default-device-only behavior and Package.appxmanifest
    capability requirements for capture.
20. Inspect the Emscripten backend's actual use of ScriptProcessorNode
    and identify its exact callback path and buffer behavior.
21. Verify the Emscripten compiler flags accepted by the pinned build and
    define a separate Web compiler configuration.
22. Inspect creation, ownership and lifetime of the global JavaScript
    "miniaudio" object.
23. Verify how browser user activation interacts with context creation,
    device start, suspend and resume.
24. Inspect Custom backend vtable requirements and ownership/lifetime
    contracts.
25. Inspect Null backend semantics, including whether it is intended for
    tests, silent processing, timing or another purpose.
26. Record the actual selected backend and negotiated device properties
    in a diagnostic test application for each platform.
27. Test device initialization, start, stop, uninit, fallback and failure
    paths on each target only at the appropriate project test stage.
28. Keep source-level inspection and build-configuration verification
    distinct from the later full Audio Engine runtime test phase.

K. SECTION 15 CONCLUSION
-----------------------

- miniaudio supports multiple platform-specific backends and tries them
  in documented priority order when no backend is explicitly selected.
- Backends not usable for a target are excluded from that target's build.
- The documented set spans Windows, Apple, BSD, Linux, Android, Web,
  Custom and Null implementations.
- Backend selection and behavior are not identical across platforms:
  device enumeration, resampling, permissions, low-latency paths and
  startup requirements vary.
- WASAPI has a documented noAutoConvertSRC workaround for a particular
  low-latency shared-mode sample-rate mismatch.
- OpenSL ES has a documented one-active-ma_context limitation.
- AAudio enumerates only default devices through the native backend in
  the described implementation; Java-side enumeration can be used for
  other devices.
- Android capture requires the manifest permission, while the complete
  runtime permission flow must be checked separately.
- UWP supports only default playback/capture devices according to this
  section and requires the Microphone manifest capability for capture.
- The Emscripten backend has distinct compiler-flag restrictions, creates
  a global JavaScript miniaudio object, uses ScriptProcessorNode in this
  pinned version, and must account for browser user-activation policy.
- The engine should isolate platform device I/O from game audio semantics
  and should make backend selection and negotiated device properties
  observable.
- Section 15 is REVIEWED at the documentation level. No source code was
  modified; implementation and per-platform build verification remain
  open.


======================================================================
SECTION 16 — OPTIMIZATION TIPS
Status: REVIEWED (documentation level)
======================================================================

Source location:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Reviewed documentation range: section 16, approximately lines 3702–3728.
- Source blob SHA: b8f61372d97c88b54b97227a5d1d60902726b8e4

A. SECTION OVERVIEW
-------------------

This short section gives optimization advice for two API layers:

1. Low Level API:
   - Avoid miniaudio's output clipping pass when the application has
     already guaranteed that its callback data is clipped.
   - Avoid pre-silencing the output buffer when the callback guarantees
     that it writes valid output data.

2. High Level API:
   - Avoid pitch-processing work for sounds that do not need Doppler or
     pitch shifting.
   - Avoid spatialization work for sounds that do not need spatialization.
   - Use a consistent sample rate across sounds and the engine/resource
     manager where possible to avoid sample-rate conversion.

The section is brief and intentionally conditional: each optimization is
recommended only when the application can guarantee the condition stated
by the manual. These options should not be enabled globally just because
they appear to reduce CPU work.

B. LOW LEVEL API OPTIMIZATION
-----------------------------

1. noClip
- The manual describes the data callback output as being clipped by
  miniaudio before the data is copied into the output buffer.
- If the application's callback has already clipped the data, the
  application may set the device configuration option noClip to true.
- This disables miniaudio's built-in clipping function.
- The optimization removes redundant clipping work only when the
  application's own output path has already enforced the required
  clipping behavior.

Safety requirements:
- Establish exactly where clipping occurs in the complete signal path.
- Ensure that every sample written to the device output satisfies the
  intended numeric range when noClip is enabled.
- Do not assume that clipping performed early in the chain remains
  sufficient if later mixing, gain, filtering or other processing can
  increase the signal level again.
- If later stages can change the amplitude, make sure the final stage
  before device output provides the necessary protection.
- Test positive and negative overload, boundary values, all supported
  output formats and every callback path.
- Do not enable noClip when some callback paths bypass the application's
  clipping stage or when clipping guarantees are uncertain.

2. noPreSilence
- The manual says miniaudio pre-silences the data callback's output
  buffer by default.
- If the application knows it will always write valid data to the output
  buffer, it may set noPreSilence to true in the device configuration.
- This disables the pre-silencing operation.

Critical correctness condition:
- The callback must write all output frames that the device expects on
  every invocation, not merely the portion for which the application has
  source data.
- The guarantee must hold on every branch: normal processing, no active
  voices, missing/late data, underrun, error handling, early return and
  shutdown transitions.
- If a section of the output buffer is not written, it must not be assumed
  to contain silence. Its contents are not guaranteed by the disabled
  pre-silencing behavior.
- The application must explicitly fill unused output regions with valid
  samples (usually silence) when appropriate.
- A callback that sometimes writes fewer frames, leaves a tail untouched,
  or exits early must not enable noPreSilence unless it has a separate,
  complete output-initialization path.

Engineering interpretation:
- noPreSilence removes a default safety initialization step and transfers
  responsibility for complete output-buffer initialization to the
  application.
- It is a correctness-sensitive option, not merely a harmless speed flag.
- The engine should have a provable callback output-coverage rule before
  considering this option.

3. The two options are independent
- noClip affects clipping work.
- noPreSilence affects initialization of the output buffer to silence.
- Neither option implies the other.
- An application may need one, both or neither depending on its output
  pipeline and correctness guarantees.
- Their exact defaults, fields and code paths must be verified in the
  pinned device configuration and callback implementation.

C. HIGH LEVEL API OPTIMIZATION
------------------------------

1. MA_SOUND_FLAG_NO_PITCH
- The manual recommends initializing a sound with MA_SOUND_FLAG_NO_PITCH
  when that sound does not require Doppler or pitch shifting.
- The intent is to avoid pitch-related processing for sounds that do not
  need it.
- This is a per-sound initialization choice in the documented example,
  not a statement that all engine sounds should disable pitch.
- Sounds that rely on Doppler, dynamic pitch changes or other pitch
  variation must retain the required pitch capability.
- Verify exactly which pitch-related nodes/state/processing are omitted
  by this flag in the pinned implementation.
- Verify whether later pitch-related setter calls are rejected,
  ignored or otherwise constrained for a sound initialized with this
  flag. Do not guess from the flag name alone.

2. MA_SOUND_FLAG_NO_SPATIALIZATION
- The manual recommends initializing a sound with
  MA_SOUND_FLAG_NO_SPATIALIZATION when spatialization is not required.
- This disables spatialization for that sound at initialization.
- The manual explicitly says spatialization can be re-enabled later by
  calling ma_sound_set_spatialization_enabled().
- Therefore, the documented behavior is not necessarily an irreversible
  choice for the entire lifetime of the sound.
- Verify which spatial processing operations are bypassed by the flag,
  whether any associated nodes or state are omitted, and the cost of
  re-enabling spatialization after initialization.
- Do not assume the flag removes every spatial-related property or that
  it has no effect on later position/orientation/cone/Doppler processing
  without inspecting the implementation.

Potential use categories to evaluate:
- Sounds that are intentionally global or non-positional, such as UI
  cues or some non-world interface sounds, may be candidates.
- Music or other non-positional content may also be candidates depending
  on how the engine routes and mixes it.
- In-world creature, weapon and environmental sounds generally need an
  explicit decision based on whether they should have a world position,
  listener-relative behavior or spatial attenuation.
- These are engine design examples, not a claim that miniaudio classifies
  these sound categories automatically.

3. Consistent sample rate
- The manual says that if all sounds use the same sample rate, the engine
  sample rate should be configured to match those sounds.
- For an application using a self-managed Resource Manager, it suggests
  setting the decoded sample rate to match the sounds as well.
- The stated benefit is avoiding sample-rate conversion.
- This is a data-pipeline consistency optimization: avoid introducing a
  conversion stage when all relevant content can already share one rate.

Important limitations:
- This recommendation is conditional on the sounds actually using a
  common sample rate.
- If source assets have different sample rates, conversion may still be
  needed unless they are normalized during asset preparation or decode.
- The final output device may negotiate a different native sample rate.
  This section does not promise that matching the engine to source
  sounds eliminates every possible conversion between engine and device.
- Do not assume that setting the engine/resource manager rate changes
  the native device's supported rate.
- Verify the actual configured engine rate, decoded resource rate,
  device rate and every converter/resampler stage.
- Compare CPU, latency and audio quality with the selected conversion
  path; never change rates solely from the nominal assumption that a
  particular rate is always faster.

D. ENGINEERING IMPLICATIONS FOR CARNIVORES REMASTERED
-----------------------------------------------------

1. Make optimization flags profile-driven
- Keep noPitch and noSpatialization decisions explicit in sound
  definitions/profiles rather than scattering arbitrary flag choices
  through gameplay code.
- Each sound category should declare whether it requires pitch behavior,
  Doppler and spatial processing.
- Preserve the ability to use different policies for different sound
  classes.
- Do not disable spatialization globally: our world-audio design depends
  on positional behavior for many in-world sources and listeners.

2. Define callback output completeness
- Establish a strict rule that the low-level callback produces a complete
  output block for every call.
- Define what happens when no sound is active, a source is unavailable,
  a ring buffer is empty, or a decoder/worker is late.
- Fill the relevant output ranges deliberately; do not rely on a previous
  callback's memory contents.
- Only consider noPreSilence after this rule is implemented and
  demonstrated for every path.

3. Define clipping ownership at one known stage
- Document which layer owns final output clipping/limiting.
- Avoid duplicate clipping stages when a single final stage is
  sufficient and verified.
- Do not disable miniaudio clipping if the application has no equivalent
  protection where it is needed.
- Distinguish a hard clipper from a limiter or dynamic-range processor;
  the manual's clipping optimization does not claim those processes are
  interchangeable.

4. Keep pitch capability per sound
- Preserve Doppler and pitch changes for sound classes that need them.
- Consider NO_PITCH only for sounds whose design and runtime behavior do
  not require those operations.
- Verify the effect of this flag on sound nodes and setter behavior
  before using it as a standard profile property.

5. Keep spatialization capability per sound
- Non-spatial content may use NO_SPATIALIZATION if it does not need
  position/listener processing.
- Spatial world sounds should retain the required spatialization path.
- Since the manual permits re-enabling spatialization later, decide
  whether a sound can change class dynamically and what that transition
  costs.

6. Normalize sample rates intentionally
- Inventory source asset rates before selecting a common engine rate.
- Decide whether normalization happens in asset import, resource-manager
  decode or runtime conversion.
- Keep the chosen sample-rate policy explicit and consistent.
- Verify the negotiated device rate separately from the asset/engine
  rate.
- Do not convert source assets destructively without preserving the
  original media and recording the conversion policy.

7. Measure before standardizing
- The manual identifies possible sources of unnecessary work; it does
  not quantify the savings on our target hardware.
- Benchmark callback CPU time, voice count, sample rate, channel count
  and block size before and after each optimization.
- Measure for representative content on Windows, Linux, macOS and
  Android targets, with other targets added when supported.
- Record both performance and correctness results. A faster callback
  that produces incomplete or clipped output incorrectly is not a valid
  optimization.

E. DOCUMENTATION LIMITATIONS AND FOLLOW-UP VERIFICATION
-------------------------------------------------------

Documentation observations:
1. The section gives conditional recommendations, not measured
   performance figures or universal defaults.
2. The low-level tips concern the device data callback and its output
   buffer; do not confuse them with arbitrary application-side buffers.
3. noClip is safe only when the application's callback output is already
   clipped appropriately at the correct point in the signal chain.
4. noPreSilence requires complete output initialization by the callback
   for every invocation and every execution path.
5. MA_SOUND_FLAG_NO_PITCH is recommended only when Doppler and pitch
   shifting are unnecessary.
6. MA_SOUND_FLAG_NO_SPATIALIZATION is recommended only when spatial
   processing is unnecessary; the manual explicitly documents that it
   can be re-enabled with ma_sound_set_spatialization_enabled().
7. Matching engine and sound sample rates can avoid a conversion stage,
   but the manual does not promise to eliminate conversion required by
   a device with a different native rate.
8. The section does not provide benchmark results, numerical savings,
   latency measurements or an ordering of which optimization is most
   valuable.

Implementation verification checklist:
1. Inspect ma_device_config and confirm exact noClip/noPreSilence field
   names, types and default values.
2. Trace the low-level device callback to find exactly where output
   pre-silencing occurs.
3. Trace the clipping stage and confirm when it is bypassed by noClip.
4. Determine the output formats and callback configurations for which
   clipping/pre-silencing are applied.
5. Verify the exact callback frame-count guarantee and whether every
   invocation must fill the entire requested output block.
6. Build a callback output-coverage audit covering normal processing,
   no active sounds, source underruns, errors, short reads and shutdown.
7. Verify that every output region is initialized when noPreSilence is
   enabled, including explicit silence where no source data is available.
8. Inspect MA_SOUND_FLAG_NO_PITCH declaration and initialization path.
9. Trace which pitch/Doppler processing components are omitted by
   MA_SOUND_FLAG_NO_PITCH.
10. Check behavior of pitch and Doppler setters after initializing with
    MA_SOUND_FLAG_NO_PITCH.
11. Inspect MA_SOUND_FLAG_NO_SPATIALIZATION and verify exactly which
    spatial stages it omits.
12. Trace ma_sound_set_spatialization_enabled() and establish whether
    re-enabling spatialization allocates, locks, reconnects nodes or
    changes processing cost.
13. Check behavior when the flag is combined with other sound flags and
    initialization modes.
14. Inspect engine sample-rate configuration and the self-managed
    Resource Manager decodedSampleRate setting.
15. Trace all places where engine, sound, resource manager and device
    rates may differ and determine when conversion is inserted.
16. Verify whether the backend may negotiate or convert to a device rate
    different from the requested rate.
17. Measure the CPU cost of clipping enabled/disabled using identical
    callback workloads and output data.
18. Measure pre-silencing enabled/disabled while verifying every output
    sample is initialized in both cases.
19. Compare pitch-enabled and NO_PITCH sound instances with representative
    voice counts, including required Doppler cases.
20. Compare spatialization-enabled and NO_SPATIALIZATION sounds for
    representative positional and non-positional workloads.
21. Measure resampling cost for mixed-rate assets versus normalized
    assets at a common engine rate.
22. Record the exact build, hardware, backend, sample rate, channel count,
    block size, voice count and test data for each benchmark.
23. Keep these focused optimization checks distinct from the future full
    Audio Engine integration test phase, according to the project's
    agreed testing policy.

F. SECTION 16 CONCLUSION
------------------------

- The Low Level API offers noClip to bypass miniaudio's clipping step
  when the application already clips the callback output correctly.
- It offers noPreSilence to bypass pre-silencing when the callback
  guarantees that it writes a complete valid output block on every call.
- noPreSilence transfers a correctness responsibility to the application;
  incomplete output writes must never rely on an untouched buffer region
  being silent.
- The High Level API offers MA_SOUND_FLAG_NO_PITCH for sounds that do
  not need Doppler or pitch shifting.
- MA_SOUND_FLAG_NO_SPATIALIZATION can avoid spatial processing for
  sounds that do not need it and can be re-enabled through
  ma_sound_set_spatialization_enabled().
- Matching engine/resource-manager decoded sample rates to a common
  sound sample rate can avoid sample-rate conversion where rates would
  otherwise differ.
- None of these recommendations is a universal optimization to enable
  indiscriminately. Each depends on a correctness or content requirement.
- The section gives no numerical performance results; the savings and
  trade-offs must be measured on our target configurations.
- Section 16 is REVIEWED at the documentation level. No source code was
  modified; the implementation and benchmark checklist remains open.


======================================================================
SECTION 17 — MISCELLANEOUS NOTES
Status: REVIEWED (documentation level)
======================================================================

Source location:
- Pinned source: miniaudio v0.11.26
- File: Miniaudio Library- Source Code/miniaudio.h
- Reviewed documentation range: section 17, approximately lines 3729–3736.
- Source blob SHA: b8f61372d97c88b54b97227a5d1d60902726b8e4
- This is the final section in the large opening documentation comment.
  The comment closes immediately after the two notes reviewed here.

A. AUTOMATIC STREAM ROUTING
---------------------------

The manual states:
- Automatic stream routing is enabled on a per-backend basis.
- It is explicitly enabled for WASAPI and Core Audio.
- Other backends, with PulseAudio given as an example, may naturally
  support it.
- The manual cautions that not all such backends have been tested.

Important boundaries:
- The documentation does not define the exact meaning or scope of
  "automatic stream routing" in this short note.
- It does not describe the user-visible routing behavior, the trigger
  for a route change, the data path, notification mechanism, or whether
  the behavior is controlled by miniaudio or by the underlying OS/audio
  service.
- It does not promise support for every backend or every device.
- PulseAudio is an example of a backend that may naturally support the
  behavior; the wording is not confirmation that miniaudio has verified
  and enabled the same feature there.
- Do not confuse this platform/backend stream-routing concept with our
  game's own routing of sounds among entities, listeners, buses, acoustic
  regions or multiplayer participants.

Engineering implications for Carnivores Remastered:
- Treat backend stream routing as a platform integration capability,
  separate from the engine's internal audio graph and game-world sound
  routing.
- Do not build gameplay, listener selection, environmental propagation
  or sound-event semantics around an assumption that this feature exists.
- If a platform's OS/audio stack can route a stream automatically, the
  engine should continue to treat the output device/backend as the owner
  of the final platform stream.
- Keep the selected backend and any route/device change observable in
  diagnostics if the implementation exposes that information.
- Test route changes and device changes separately from the engine's
  own graph/node routing.

Follow-up implementation verification:
1. Search the pinned header and implementation for the exact phrase
   "automatic stream routing" and all related configuration fields,
   backend flags and callbacks.
2. Determine precisely what "stream" and "routing" refer to in this
   miniaudio context; do not infer a definition from the name alone.
3. Inspect WASAPI's implementation to identify where the behavior is
   enabled, which OS interfaces are used, and which device/route changes
   it covers.
4. Inspect Core Audio's implementation for the corresponding routing
   support and determine whether its semantics match WASAPI's.
5. Inspect PulseAudio and other backend implementations to establish
   whether support is absent, native/passive, conditional or simply
   unverified in this manual.
6. Determine whether route changes are reported to the application and
   whether the device/context must be restarted or reconfigured.
7. Identify what happens when the destination device disappears, changes
   format, changes sample rate or becomes unavailable.
8. Keep OS/backend routing separate from ma_node_graph routing and any
   future game-world acoustic-routing system.
9. Record only backend behavior demonstrated by the pinned source or
   reproducible platform evidence; retain "untested/unknown" where the
   source does not establish support.

B. LEGACY VC6 AND 2 GB DECODING LIMIT
-------------------------------------

The manual states:
- When compiling with VC6 and earlier, decoding is restricted to files
  smaller than 2 GB.
- The stated reason is that 64-bit file APIs are not available in those
  compiler environments.

Interpretation:
- This is a compiler/toolchain-specific compatibility limitation in the
  documented note.
- It is not a general statement that miniaudio decoding is limited to
  files smaller than 2 GB on all platforms or all compilers.
- The wording applies to VC6 and earlier, not automatically to modern
  Visual C++, GCC, Clang, Android NDK or other supported toolchains.
- It concerns decoding files; do not generalize it without evidence to
  every in-memory buffer, every custom decoder, every encoder, or every
  resource-manager operation.
- "Less than 2 GB" should be preserved as the documented strict wording;
  inspect the implementation to determine exact boundary behavior and
  integer/file-offset constraints.

Engineering implications:
- Our current modern C23-oriented toolchain is not the legacy VC6
  environment described by this note. Do not introduce a universal
  2 GB decoder limit into the engine based on this compatibility note.
- If legacy VC6 compatibility is ever considered, large-file handling
  must be reviewed explicitly and the documented limitation must be
  surfaced.
- Our own file, archive and asset pipeline should use appropriately
  sized file-offset and length types, validate conversions and guard
  against integer overflow independently of miniaudio's old-compiler
  compatibility note.
- For files at or above 2 GB, verify every relevant path separately:
  file opening, seeking, decoding, custom VFS, resource management and
  any application-side size calculations.

Follow-up implementation verification:
1. Find the compile-time conditions that identify VC6 and earlier.
2. Inspect the file I/O abstraction and the exact APIs/types used for
   file offsets and file lengths in those compiler configurations.
3. Identify where the 2 GB restriction is enforced: compile-time guard,
   file-open failure, seek limitation or decoder-level validation.
4. Verify the exact boundary behavior around 2 GB and the maximum
   representable file offset in the legacy path.
5. Confirm that modern compiler/platform paths use the appropriate
   64-bit file APIs where available.
6. Check whether custom VFS implementations inherit any such limitation
   or whether their offset type and implementation determine the limit.
7. Keep decoder file-size limitations distinct from in-memory PCM buffer
   sizes and from encoder output-file limitations.
8. Ensure our own asset/archive code uses explicit-width offset and size
   types and checks multiplication, addition and narrowing conversions.

C. FINAL SECTION CONCLUSION
---------------------------

- The final manual section adds a backend-dependent note about automatic
  stream routing: it is explicitly enabled for WASAPI and Core Audio,
  while other backends such as PulseAudio may support it naturally but
  were not all tested.
- The precise meaning and lifecycle of automatic stream routing are not
  defined in this short note and must be established from the relevant
  backend implementations.
- This backend capability must not be confused with the game's own
  internal audio graph or world-acoustic routing.
- The manual also records a legacy compatibility restriction: VC6 and
  earlier builds limit decoding to files smaller than 2 GB because
  64-bit file APIs are unavailable.
- That legacy limit must not be generalized to current modern toolchains
  without source evidence.
- Our file/archive layers should still use safe wide offsets and explicit
  overflow checks independently of the legacy compiler note.
- Section 17 is REVIEWED at the documentation level. No source code was
  modified; the backend-routing and legacy-file-I/O implementation checks
  remain open.


======================================================================
MINIAUDIO OPENING MANUAL COMMENT — DOCUMENTATION REVIEW COMPLETE
======================================================================

Reviewed source:
- Library: miniaudio
- Pinned version: v0.11.26 (2026-10-31)
- Upstream commit: 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
- File: Miniaudio Library- Source Code/miniaudio.h
- Reviewed opening documentation comment: section 1 through section 17,
  approximately lines 13–3736.
- Source blob SHA: b8f61372d97c88b54b97227a5d1d60902726b8e4
- The original documentation comment closes with */ immediately after
  section 17.

Documentation review status:
- Sections 1–17 have individual review records in this file.
- The final ReadmeForUs.txt audit found review markers for all seventeen
  sections; no section number was missing.
- Each section records the documented behavior, engineering implications,
  cautions/limitations and a follow-up implementation verification list
  where applicable.
- Documentation typos and ambiguities have been recorded as items to
  verify, rather than silently treated as confirmed implementation facts.

Important scope boundary:
- This milestone is completion of the opening manual-comment
  documentation review only.
- It does not mean that every declaration, implementation path, backend,
  concurrency guarantee, allocator behavior or API edge case has been
  verified.
- The implementation-verification items recorded throughout this file
  remain open until checked against the pinned v0.11.26 declarations and
  source implementation.
- No miniaudio source code was modified as part of this documentation
  review.
- No Audio Engine runtime/integration test was performed as part of this
  review.

Recommended next research phase:
1. Use the per-section verification lists in this file as the source of
   truth for the questions to investigate.
2. Inspect the actual declarations, structures, flags, enums, vtables and
   function signatures in miniaudio.h.
3. Trace the corresponding implementation in the pinned source, checking
   behavior rather than inferring it from names or brief documentation.
4. Resolve the recorded documentation typos and apparent inconsistencies
   against the exact declarations and code.
5. Record confirmed behavior separately from unresolved questions,
   implementation-dependent observations and platform-specific caveats.
6. Keep all findings tied to the pinned source revision. Re-check them
   before carrying conclusions to a different miniaudio version.
7. Preserve the project's testing policy: source inspection and narrowly
   scoped structural/build checks are distinct from full Audio Engine
   testing, which remains subject to the agreed project milestone.

Final result:
The entire opening documentation comment in the pinned miniaudio.h has
now been read and documented section by section. The next phase is
source-level verification of the recorded findings, not an assumption
that the documentation pass alone proves implementation behavior.

======================================================================
END OF OPENING MANUAL COMMENT DOCUMENTATION REVIEW
======================================================================


======================================================================
MINIAUDIO SOURCE-LEVEL AUDIT — BATCH S1–S40 (INITIAL PASS)
======================================================================

Review target:
- Working batch: miniaudio_batch_s1_to_s40.h
- The uploaded batch is a partial, intentionally assembled working set.
  It is NOT a complete replacement for miniaudio.h.
- The batch currently contains selected source sections and preliminary
  fixes. Its intentional omissions must not be reported as missing API
  declarations or removed implementation features.
- Pinned comparison source:
  Miniaudio Library- Source Code/miniaudio.h
- Version: miniaudio v0.11.26
- Upstream revision: 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
- Original source blob SHA:
  b8f61372d97c88b54b97227a5d1d60902726b8e4

Review method and boundaries:
- Reviewed selected declarations and implementation sections in the
  uploaded S1–S40 batch against the pinned original source.
- Findings below distinguish observed code facts from conditional risks
  and questions that still need proof.
- The line numbers below refer to the uploaded working batch, not to the
  original upstream file.
- One isolated GCC preprocessor probe was used to reproduce the
  MA_SIZE_MAX fallback problem described below.
- No miniaudio source code was edited during this review.
- No complete library build, backend runtime test, or Audio Engine
  integration/runtime test was performed.
- This is an initial source-audit pass, not a declaration that all forty
  parts have been fully audited.

A. POSITIVE CHANGES CONFIRMED IN THIS PASS
------------------------------------------

1. MA_PRIVATE guard correction
- Batch location: approximately line 324.
- The local condition is now:
      #if !defined(MA_PRIVATE)
- The pinned original used:
      #if !defined(MA_STATIC)
- This corrects the guard so that the fallback definition is controlled
  by whether MA_PRIVATE is already defined, rather than by MA_STATIC.
- Assessment: correct and useful preprocessor fix.

2. Atomic field typing
- ma_fence.counter is changed to ma_atomic_uint32.
- ma_async_notification_poll.signalled is changed to ma_atomic_bool32.
- AAudio pendingReroutes is changed to ma_atomic_uint32.
- The inspected implementation paths use the corresponding atomic
  helper functions rather than direct scalar reads/writes.
- Assessment: internally consistent in the inspected code.
- Compatibility note: these are visible structure fields. External code
  that directly accesses the old scalar fields may require source changes.
  Confirm structure size/alignment and ABI for the supported compiler
  matrix before treating the change as ABI-neutral.

3. Biquad cache clearing
- Batch location: approximately line 44517.
- ma_biquad_clear_cache() now clears pR1 and pR2 for every configured
  channel instead of only clearing channel zero.
- Assessment: this fixes incomplete cache/state reset for multichannel
  filters.

4. Allocation-size hardening
- ma_aligned_malloc() now validates alignment and guards the calculations
  for extra alignment bytes and total allocation size before adding them.
- The inspected audio-buffer and paged-audio-buffer allocation paths also
  add bytes-per-frame and SIZE_MAX checks before allocation.
- Assessment: useful hardening. Continue reviewing all related allocation
  and release paths to ensure identical assumptions and allocator pairing.

5. Device initialization cleanup
- A new ma_device__cleanup_init_failure() helper consolidates cleanup for
  failures after backend initialization has succeeded.
- It calls backend uninitialization, tears down device synchronization
  objects and converters, frees intermediary/input-cache allocations,
  and clears the device structure.
- The inspected call sites use it for post-init and later allocation or
  worker-thread/duplex-buffer failures.
- Assessment: promising centralization. The backend-specific partial
  initialization and failure contracts still need a backend-by-backend
  audit; do not yet assume every onDeviceUninit callback is safe after
  every possible partial initialization state.

B. ISSUES REQUIRING CORRECTION
------------------------------

BATCH-AUDIT-001 — MA_SIZE_MAX fallback is not usable in #if expressions
- Batch locations: lines 123–130; preprocessor use at lines 9767 and 9787.
- The 64-bit fallback defines MA_SIZE_MAX in terms of MA_UINT64_MAX.
  MA_UINT64_MAX contains casts to ma_uint64.
- The two later #if directives compare MA_SIZE_MAX as a preprocessor
  integer expression.
- C preprocessor expressions do not accept a typedef-name cast such as
  (ma_uint64). The isolated GCC preprocessor probe reproduced:
      error: missing binary operator before token "long"
- Trigger condition: SIZE_MAX is not defined and MA_SIZEOF_PTR is 8.
  This is therefore a conditional portability/build failure, not a
  failure expected in every modern C23 configuration where <stdint.h>
  supplies SIZE_MAX.
- Required follow-up: make the preprocessor branch depend on a
  preprocessor-safe numeric property (for example the existing
  MA_SIZEOF_PTR distinction), while keeping the runtime size maximum
  correctly typed. Do not place a cast-based C expression in a #if.
- Status: CONFIRMED for the stated fallback condition.

BATCH-AUDIT-002 — PCM ring-buffer byte-count arithmetic is incomplete
- Batch locations:
  ma_pcm_rb_acquire_read(): lines 56228–56251
  ma_pcm_rb_commit_read(): lines 56254–56261
  ma_pcm_rb_acquire_write(): lines 56263–56286
  ma_pcm_rb_commit_write(): lines 56289–56296
  ma_pcm_rb_seek_read(): lines 56298–56305
  ma_pcm_rb_seek_write(): lines 56307–56314
- The acquire functions now reject bytes-per-frame equal to zero and
  store the byte count in size_t. However, they multiply after converting
  the frame count to size_t without first proving the multiplication is
  representable. On 32-bit size_t, that multiplication can wrap.
- The commit and seek functions still multiply two ma_uint32 values
  directly. The multiplication can overflow in ma_uint32 before its
  result is passed to ma_rb_commit_* or ma_rb_seek_*.
- An overflow can cause the ring buffer to receive a smaller byte count
  than the frame count requested by the caller, resulting in incorrect
  acquire/commit/seek behavior. In particular, the four commit/seek
  paths need to avoid narrow-width multiplication.
- Required follow-up: review all six functions as one unit. Validate
  bytes-per-frame, check frameCount <= SIZE_MAX / bytesPerFrame before
  multiplication, widen the operation before multiplying, and preserve
  the API's established error conventions.
- Status: CONFIRMED arithmetic-hardening gap. The acquire-specific
  representability problem is conditional on 32-bit size_t; the
  ma_uint32 commit/seek multiplication is narrow on both 32-bit and
  64-bit targets.

BATCH-AUDIT-003 — ma_log_postv still forms length + 1 as signed int
- Batch locations: lines 10162–10209; legacy MSVC branch around
  lines 10220–10245.
- The new heap-size check is useful, but the subsequent call:
      vsnprintf(pFormattedMessageHeap, length + 1, ...)
  computes length + 1 while length is an int.
- If the formatter reports INT_MAX, length + 1 overflows signed int
  before conversion to the size argument type. The legacy formattedLen
  allocation and vsprintf_s size expressions have the same pattern.
- Required follow-up: convert the validated length to size_t first and
  perform the addition in size_t, with a corresponding bound check.
  Keep the older MSVC path under review rather than assuming it is
  protected by the modern branch's check.
- Status: CONFIRMED edge-case arithmetic defect; extremely large
  formatted messages are required to reach it.

BATCH-AUDIT-004 — LPF2 and HPF2 accept negative or NaN Q values
- Batch locations:
  LPF2: lines 44988–45002, with matching init/reinit checks nearby.
  HPF2: lines 45886–45900, with matching init/reinit checks nearby.
- These paths reject q == 0, but q < 0 and NaN both pass that condition.
- The coefficient calculations divide by 2*q and use the resulting
  value to construct the biquad coefficients. A negative or NaN Q can
  therefore produce invalid or unintended filter coefficients.
- The BPF2 path at lines 46475–46490 uses !(q > 0), which rejects both
  negative values and NaN. LPF2 and HPF2 should use a consistent
  positivity check, and the complete filter family should agree on
  whether non-finite positive values are accepted.
- Required follow-up: update all corresponding get_heap_size, init and
  reinit validations together. Review frequency and sample-rate bounds
  separately; this finding is specifically about Q.
- Status: CONFIRMED validation inconsistency.

BATCH-AUDIT-005 — ma_delay_init does not enforce the channel-count limit
- Batch locations: lines 47685–47722.
- The function now rejects zero channels and checks the resulting
  allocation size, but does not reject channels greater than
  MA_MAX_CHANNELS.
- ma_get_bytes_per_frame() returns ma_uint32 and multiplies bytes per
  sample by the supplied channel count. An extreme channel count can
  overflow that calculation. ma_delay_process_pcm_frames() subsequently
  uses config.channels to calculate channel offsets and iterate the
  delay buffer, so a wrapped bytes-per-frame value can disagree with the
  indexing requirements.
- Required follow-up: validate the channel count against the library's
  accepted maximum before computing bytes per frame or allocating.
  Return the established invalid-argument result for an invalid config.
- Status: CONFIRMED missing input-bound validation in this function.

C. CONDITIONAL HARDENING AND OPEN QUESTIONS
-------------------------------------------

BATCH-AUDIT-006 — Device input-cache multiplication is checked too late
- Batch locations: lines 39688–39704.
- newInputCacheSizeInBytes is calculated by multiplying a ma_uint64 frame
  count by bytes-per-frame, and only afterwards compared with MA_SIZE_MAX.
- If the multiplication itself exceeds the ma_uint64 range, the result
  can wrap before the comparison. The current post-multiplication check
  would not detect that wrap.
- The normal device sample-rate and period-size ranges may make this
  unreachable on ordinary hardware. However, the arithmetic should be
  made self-validating: reject zero bytes-per-frame and check the frame
  count against MA_SIZE_MAX / bytesPerFrame before multiplying.
- Also review the bounds of ma_calculate_frame_count_after_resampling()
  for extreme sample-rate ratios before relying on its output.
- Status: CONDITIONAL hardening gap; verify which input ranges the
  surrounding device/backend contract guarantees.

BATCH-AUDIT-007 — AAudio callback lifetime and reroute-counter ordering
- Batch locations: error callback around lines 36135–36168;
  uninitialization around lines 36508–36528;
  reroute job completion around lines 37105–37115.
- The callback logs through pDevice and queries AAudio stream state before
  it increments pendingReroutes. The uninitialization path sets
  isTearingDown and waits for pendingReroutes to reach zero before taking
  rerouteLock and closing the streams.
- The counter protects posted/running reroute jobs after the increment,
  but the initial callback work before that increment is not represented
  in the counter. This is a lifetime/synchronization question that needs
  a proof from the backend callback/close contract; do not label it a
  confirmed use-after-free without that proof.
- There is also a wording question in the local comment that says closing
  streams may cause a timeout error callback. The Android NDK r27 AAudio
  header says the error callback is not called because of application
  actions such as stopping or closing a stream, and that AAudio callbacks
  are not called simultaneously from multiple threads. A timeout that
  occurs independently of the application's close action is a different
  case and should be described precisely.
- External reference used for this question:
  Android NDK r27 AAudio.h, especially the error-callback contract around
  lines 1432–1447:
  https://android.googlesource.com/toolchain/prebuilts/ndk/r27/+/77eba0d553f8f58557f99fa98f327eb5f46e0c8c/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/include/aaudio/AAudio.h
- Required follow-up: establish when AAudio error callbacks can still be
  in flight relative to AAudioStream_close(), whether close synchronizes
  callback completion, and whether the callback's first pDevice access
  must be covered by a lifetime mechanism. Reassess the counter/lock
  protocol using that documented contract.
- Status: OPEN — synchronization proof required; comment wording needs
  clarification.

BATCH-AUDIT-008 — MA_CPU_PAUSE architecture/compiler coverage
- Batch location: around line 13920.
- The x86 branches use _mm_pause / __builtin_ia32_pause. The ARM branch
  emits the YIELD hint for every GCC/Clang target defining __arm__ or
  __aarch64__.
- This is a sensible optimization on supported targets, but __arm__ alone
  does not prove that every older ARM assembler target accepts YIELD.
  The MSVC branch also assumes immintrin.h and _mm_pause for all x86/x64
  compiler versions.
- Required follow-up: define the minimum compiler and architecture
  versions that are supported, then guard the intrinsic/assembly paths
  accordingly. Keep a no-op or architecture-appropriate fallback where
  the hint is unavailable.
- Status: OPEN — compatibility matrix required; no unsupported target
  has been compiled in this pass.

D. REVIEW PASS STATUS
---------------------

- The first pass has identified several correct preliminary fixes and
  the issues/open questions listed above.
- The current batch remains a working repair baseline, not an approved
  final header.
- Do not infer that an issue is fixed merely because a nearby allocation,
  zero-value or null-pointer check was added; validate the complete
  arithmetic and lifecycle path.
- Continue reviewing by functional family. Keep fixes separate from
  refactoring, and keep each issue tied to the pinned v0.11.26 source.
- The next review pass should continue the platform backends and the
  remaining modified memory/conversion paths, then reconcile the full
  issue ledger before making source edits.
- Per the project testing policy, this pass did not perform full Audio
  Engine tests. Structural/source checks and isolated compiler probes
  remain separate from the later engine test milestone.

======================================================================
END OF INITIAL S1–S40 SOURCE-LEVEL AUDIT PASS
======================================================================


======================================================================
ANDROID BACKEND REVIEW — AAudio AND OpenSL ES (INITIAL PASS)
======================================================================

Scope:
- Working file: miniaudio_batch_s1_to_s40.h
- Android AAudio and OpenSL ES backend code was inspected in the current
  batch and compared with the pinned miniaudio v0.11.26 source where
  relevant.
- The local line numbers below refer to the uploaded S1–S40 working batch.
- No Android device/runtime test was performed.
- No source header was modified.

A. POSITIVE CHANGES CONFIRMED
-----------------------------

1. AAudio dynamic loading and API availability
- Local locations: approximately lines 36939–37015.
- The runtime-linking path checks the library handle before resolving
  symbols.
- The required AAudio entry points are validated as a group. If any
  mandatory symbol is missing, the library is closed, its handle is
  cleared, and MA_API_NOT_FOUND is returned.
- Optional API functions such as setUsage, setContentType, setInputPreset
  and setAllowedCapturePolicy are not treated as mandatory. Their call
  sites check the resolved function pointer before calling them.
- The statically linked path guards setAllowedCapturePolicy by the
  appropriate Android API level.
- The AAudio job-thread initialization failure path closes the dynamically
  loaded library and clears its handle.
- Assessment: good separation between required API functions and
  version-dependent optional functions.

2. AAudio reroute jobs are tracked
- Local locations: callback approximately lines 36127–36168;
  device uninitialization approximately lines 36501–36530;
  reroute job completion approximately lines 37087–37140.
- The callback increments pendingReroutes before checking isTearingDown
  and before posting a job. It decrements the counter if teardown has
  begun or if posting fails.
- The worker job decrements the counter after its final device work.
- Uninitialization sets isTearingDown, waits for pendingReroutes to
  become zero, then locks rerouteLock, closes streams and destroys the
  lock.
- Assessment: the counter covers posted/running reroute jobs and the
  lock-destruction concern addressed by the local comment.
- Important boundary: the counter is not incremented at the very first
  instruction of the error callback. Logging and AAudioStream_getState()
  occur first. The lifetime of those initial callback operations relative
  to uninitialization still needs a synchronization proof; this pass does
  not call it a confirmed use-after-free.

3. OpenSL ES partial-initialization cleanup
- Local locations: ma_device_uninit__opensl() approximately lines
  37677–37715; device initialization approximately lines 37850–38112.
- Recorder, player and output-mix objects are checked before destruction.
- Associated interface pointers are cleared after destroying their
  owning objects.
- Capture and playback buffers are freed and cleared independently.
- The Realize, GetInterface and RegisterCallback operations now have
  explicit result checks in the device initialization paths, with
  cleanup attempted on failure.
- The OpenSL engine's Realize result is also checked. Failed engine
  realization or interface retrieval destroys the engine object, clears
  the global pointers and decrements the global initialization counter.
- Assessment: meaningful improvement to partial-initialization handling.
  Backend object ownership and callback quiescence still need platform
  validation.

4. OpenSL ES runtime symbol handling
- Local locations: approximately lines 38274–38443.
- Each required SL_IID symbol is checked. On lookup failure, the dynamic
  library is closed and its handle is cleared.
- slCreateEngine is checked independently.
- Context uninitialization decrements the global reference count under
  the OpenSL spinlock. It destroys the global engine only when the count
  reaches zero, then closes the context's dynamic library reference.
- Assessment: the loader and shared-engine lifecycle are more defensive
  than the original path.

5. OpenSL ES queue operation failure paths
- Local locations: capture/playback callbacks approximately lines
  37594–37674; stop/drain paths approximately lines 38186–38272.
- The buffer-queue callbacks now check Enqueue results and return instead
  of advancing the circular buffer index after a failed enqueue.
- Stop logic clears capture and playback queues after setting the
  respective device states to stopped.
- Drain code checks for a null queue and checks GetState failures before
  using the returned queue state.
- Assessment: good defensive changes. A queue Enqueue failure in a
  callback still means that queue processing stops advancing; verify the
  intended device recovery/notification behavior separately.

B. ISSUES REQUIRING CORRECTION
------------------------------

ANDROID-AUDIT-001 — OpenSL ES buffer-size multiplication can overflow
- Local locations:
  capture allocation: lines 37957–37974
  playback allocation: lines 38092–38109
  capture callback: lines 37621–37635
  playback callback: lines 37659–37673
  start path: lines 38131–38180
- In the allocation paths, bufferSizeInBytes is declared as size_t, but
  the expression is evaluated from ma_uint32 operands:
      periodSizeInFrames * ma_get_bytes_per_frame(...) * periodCount
  Assignment to size_t happens only after the multiplication. Therefore
  the intermediate calculation can wrap in ma_uint32 before the result
  reaches the size_t destination.
- The new checks for periodSizeInFrames == 0 and bufferSizeInBytes == 0
  do not detect every overflow. A wrapped result can be nonzero and pass
  those checks, allowing a smaller allocation than the buffer layout
  actually requires.
- The callback and start functions repeat the per-period expression:
      internalPeriodSizeInFrames * ma_get_bytes_per_frame(...)
  The operands are again ma_uint32 before assignment to size_t. A wrapped
  period size then affects pointer offsets and the size passed to Enqueue.
- The duplex initialization/start path also computes the total frame or
  byte count using ma_uint32 products before passing the result to
  MA_ZERO_MEMORY or ma_device__read_frames_from_client.
- OpenSL ES SimpleBufferQueue Enqueue takes its size argument as SLuint32,
  measured in bytes. Therefore merely switching the local variable to
  size_t is not enough: the per-period byte count must also be representable
  by SLuint32 before calling Enqueue.
- The caller-supplied ma_device_config.periods value is copied into
  descriptor.periodCount; zero is replaced by MA_DEFAULT_PERIODS, but
  there is no general upper-bound validation at that point.
- Required follow-up:
  1. Calculate bytes-per-frame once and reject zero.
  2. Widen operands before multiplication.
  3. Check periodSizeInFrames * bytesPerFrame against SIZE_MAX.
  4. Check totalPeriodBytes * periodCount against SIZE_MAX before
     allocation and clearing.
  5. Check that each per-period Enqueue size is <= UINT32_MAX (SLuint32).
  6. Reuse the same validated sizes in callbacks, start and cleanup paths
     rather than recalculating them with narrower expressions.
  7. Apply the same checks to capture, playback and duplex.
- Comparison note: the original source has the same narrow multiplication
  pattern; the batch adds zero-result checks but does not yet make the
  arithmetic overflow-safe. This is an unresolved defect in the current
  working batch, not a regression introduced by the new checks.
- External API reference: Khronos OpenSL ES 1.0 specification, Enqueue
  signature and byte-size parameter:
  https://registry.khronos.org/OpenSL-ES/specs/OpenSL_ES_Specification_1.0.pdf
  Android NDK r27 header confirms SLAndroidSimpleBufferQueueItf::Enqueue
  also takes SLuint32 size:
  https://android.googlesource.com/toolchain/prebuilts/ndk/r27/+/refs/heads/androidx-room3-release/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/include/SLES/OpenSLES_Android.h
- Status: CONFIRMED arithmetic-width gap; triggering it requires large
  configured period sizes/counts, but the arithmetic must still be
  correct for the full input type range or explicitly reject the range.

ANDROID-AUDIT-002 — AAudio optional buffer-capacity calculation can wrap
- Local location: approximately lines 36247–36258.
- When allowSetBufferCapacity is enabled, the code computes:
      calculate_buffer_size_in_frames(...) * periodCount
  into a ma_uint32 variable. Both operands are ma_uint32, so the product
  can wrap before it is passed to AAudio.
- The resulting value is passed to APIs whose parameter is int32_t:
  AAudioStreamBuilder_setBufferCapacityInFrames() and
  AAudioStreamBuilder_setFramesPerDataCallback().
- The configured period count is copied from ma_device_config.periods
  without a general upper-bound check.
- Required follow-up: widen the multiplication, validate the result
  against both the supported frame-count semantics and INT32_MAX, and
  only then narrow to the AAudio API's int32_t parameter. Validate that
  periodCount is nonzero before dividing by it.
- Scope: this path is conditional on the user explicitly enabling
  allowSetBufferCapacity and supplying the period configuration.
- Status: CONFIRMED conditional arithmetic/narrowing gap.

C. OPEN SYNCHRONIZATION AND PLATFORM QUESTIONS
----------------------------------------------

ANDROID-AUDIT-003 — AAudio error callback versus device teardown
- Local locations:
  error callback: approximately lines 36127–36168
  uninitialization: approximately lines 36501–36530.
- The callback logs and calls AAudioStream_getState() through pDevice
  before incrementing pendingReroutes. The counter then protects job
  posting and job execution, but does not represent those first callback
  operations.
- Uninitialization sets isTearingDown and waits for pendingReroutes to
  reach zero before closing streams and destroying rerouteLock.
- A callback that has already begun but has not yet incremented the
  counter is therefore the boundary case that needs to be ruled out.
- The Android NDK r27 AAudio.h contract says:
  - The error callback can be caused by disconnection, timeout or an
    unanticipated internal error.
  - It must not stop or close the stream itself; a separate thread should
    do that.
  - It is not called as a result of application actions such as stopping
    or closing a stream.
  - AAudio callbacks are not called simultaneously from multiple threads.
- This corrects the local comment saying that closing a stream may cause
  a timeout error. The more precise situation is that an independent
  timeout/error callback may already be in flight while application
  teardown begins; closing itself is not documented as the cause.
- The header documents that AAudioStream_release() may leave some
  callbacks in process for non-MMAP streams. That note is specifically
  about release; it must not be treated as proof either way about
  AAudioStream_close().
- Required follow-up: verify the exact synchronization guarantee of
  AAudioStream_close() relative to a callback already in flight. Until
  that contract is established, retain this as an open lifetime question;
  do not claim a confirmed use-after-free.
- External reference: Android NDK r27 AAudio.h, callback and stream
  lifecycle documentation:
  https://android.googlesource.com/toolchain/prebuilts/ndk/r27/+/77eba0d553f8f58557f99fa98f327eb5f46e0c8c/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/include/aaudio/AAudio.h
- Status: OPEN — needs API contract/source proof.

ANDROID-AUDIT-004 — OpenSL ES sample-rate conversion multiplies before
                         range selection
- Local location: approximately line 37749.
- ma_SLDataFormat_PCM_init__opensl() multiplies the configured ma_uint32
  sampleRate by 1000 to obtain OpenSL's millihertz value before passing it
  to ma_round_to_standard_sample_rate__opensl().
- The multiplication is performed in ma_uint32. ma_device_init() does
  not impose an upper bound on pConfig->sampleRate in the generic
  validation inspected in this pass.
- Extremely large caller-supplied sample rates can therefore wrap before
  the Android 48 kHz clamp/range-selection logic. Some wrapped values can
  select an unintended low sample rate rather than the intended fallback.
- Required follow-up: widen and range-check the sample rate before
  converting to millihertz; define the accepted input range and preserve
  the Android 48 kHz maximum explicitly.
- Status: CONDITIONAL input-range arithmetic issue; confirm whether the
  project intends to reject invalid sample-rate configurations globally
  or normalize them per backend.

D. ANDROID REVIEW PASS STATUS
-----------------------------

- AAudio dynamic symbol validation and optional API handling are
  satisfactory in the paths inspected.
- OpenSL ES object cleanup, result handling and dynamic symbol cleanup
  have useful improvements.
- The major remaining Android issue is size arithmetic in OpenSL buffers
  and the optional AAudio buffer-capacity path. Both require widened
  calculation and explicit narrowing checks, not just zero-result tests.
- AAudio callback lifetime during uninitialization remains open until the
  stream-close synchronization contract is established.
- No Android runtime test, full library build or Audio Engine integration
  test was performed. Source inspection and references to the public
  Android/Khronos API contracts do not replace platform runtime testing.

======================================================================
END OF INITIAL ANDROID BACKEND REVIEW
======================================================================


======================================================================
LINUX BACKEND REVIEW — ALSA AND PULSEAUDIO (INITIAL PASS)
======================================================================

Scope:
- Working file: miniaudio_batch_s1_to_s40.h
- Reviewed the batch's ALSA and PulseAudio initialization, buffer sizing,
  poll descriptor handling and read/write result paths.
- Compared the arithmetic patterns with the pinned upstream v0.11.26
  source. The uncorrected arithmetic patterns described below are also
  present in the original source; they are unresolved hardening gaps in
  this working batch, not regressions introduced by its recent edits.
- No Linux backend runtime test or Audio Engine integration test was run.
- No miniaudio source code was modified.

A. POSITIVE CHANGES / CORRECT BEHAVIOR OBSERVED
-----------------------------------------------

1. PulseAudio period-count normalization
- Local location: ma_device__pa_buffer_attr_new(), lines 28237–28249.
- The batch now changes a zero periods argument to 1 before calculating
  maxlength and dividing to compute tlength and fragsize.
- The pinned original function did not contain this guard and divided
  attr.maxlength by periods directly.
- Assessment: correct protection against division by zero for this
  helper. This does not, by itself, protect the preceding multiplication
  from overflow (see LINUX-AUDIT-002).

2. PulseAudio channel-count clamp
- Local location: lines 28739–28742 for playback; the corresponding
  capture path also validates its returned sample specification.
- Playback channel count is capped at 32 before channel-map creation,
  consistent with the comment that PulseAudio has a 32-channel maximum.
- The actual capture/playback sample specifications are checked for
  unknown format, zero channels and zero sample rate before use.
- Assessment: useful validation of backend-returned format metadata.

3. ALSA signed frame-result handling
- Local locations: ma_device_read__alsa() lines 26336–26391 and
  ma_device_write__alsa() lines 26394–26455.
- The result variable uses ma_snd_pcm_sframes_t, preserving ALSA's
  signed frame-count/error return type.
- Negative results are handled before conversion to ma_uint32.
- Assessment: correct type choice. The final narrowing to ma_uint32 is
  consistent with the functions' requested frameCount type provided the
  ALSA readi/writei contract returns no more frames than requested.
  Preserve that condition if these functions are refactored.

4. ALSA initialization cleanup paths
- Local location: ma_device_init_by_type__alsa(), approximately
  lines 25703–26138.
- On the inspected failure paths, hardware/software parameter allocations
  are freed and the PCM handle is closed.
- After a successful eventfd creation, later poll-descriptor or
  snd_pcm_prepare failures close the eventfd, free the descriptor array
  and close the PCM handle.
- If the capture half of a duplex initialization succeeds and playback
  initialization subsequently fails, ma_device_uninit__alsa() is used
  to release the already-initialized half.
- Assessment: the inspected early-return paths are generally careful
  about ownership. Continue checking the remaining backend error paths
  and ensure cleanup is called only for resources that were initialized.

B. ISSUES REQUIRING CORRECTION
------------------------------

LINUX-AUDIT-001 — ALSA frame-count products are evaluated as ma_uint32
- Local locations:
  initial buffer-size calculation: line 25907
  fallback buffer boundary: line 25965
  playback start threshold: line 25973
- ma_snd_pcm_uframes_t is either ALSA's snd_pcm_uframes_t or, in the
  runtime-linking declaration path, unsigned long.
- In the initial buffer calculation, both multiplication operands are
  returned/stored as ma_uint32:
      ma_calculate_buffer_size_in_frames_from_descriptor(...) *
      internalPeriods
  The expression is therefore evaluated in ma_uint32 before it is
  assigned to the potentially wider ma_snd_pcm_uframes_t variable.
- The bufferBoundary fallback has the same issue:
      internalPeriodSizeInFrames * internalPeriods
- The playback start threshold also multiplies in ma_uint32:
      internalPeriodSizeInFrames * 2
  before conversion to ma_snd_pcm_uframes_t.
- These can wrap on both 32-bit and 64-bit platforms because the
  arithmetic type is determined by the operands, not the destination.
- The internalPeriods == 0 check currently occurs after the initial
  buffer-size multiplication and the call to
  snd_pcm_hw_params_set_buffer_size_near(). Check the count before
  calculating/passing the requested frame count.
- Required follow-up:
  1. Validate internalPeriods > 0 before calculating buffer size.
  2. Widen at least one operand before every multiplication.
  3. Check the result against the maximum representable
     ma_snd_pcm_uframes_t value before assignment or API call.
  4. Apply the same treatment to the buffer-boundary fallback and
     start-threshold calculation.
  5. Keep any ALSA-specific maximum and device-driver limits explicit.
- Status: CONFIRMED narrow-intermediate arithmetic gap. The practical
  trigger depends on unusually large period sizes/counts and backend
  limits, but the expression itself is narrow regardless of whether
  the destination type is wider.

LINUX-AUDIT-002 — PulseAudio maxlength multiplication can wrap in uint32
- Local location: ma_device__pa_buffer_attr_new(), lines 28237–28249.
- ma_pa_buffer_attr fields maxlength, tlength, prebuf, minreq and fragsize
  are all ma_uint32.
- The batch computes:
      periodSizeInFrames * periods * bytesPerFrame
  where all three operands are ma_uint32. The multiplication is evaluated
  in ma_uint32 before assignment to attr.maxlength.
- The zero-period guard prevents division by zero, but does not prevent
  this multiplication from wrapping to an arbitrary nonzero result.
  The subsequent tlength and fragsize values are then derived from that
  potentially corrupted maxlength.
- The function is used for both capture and playback stream attributes.
- Required follow-up:
  1. Validate bytesPerFrame is nonzero.
  2. Widen before multiplying periodSizeInFrames by periods.
  3. Check the final byte count against UINT32_MAX, because the PulseAudio
     buffer-attribute fields are 32-bit.
  4. Define the intended policy if the requested buffer exceeds the
     PulseAudio representation: reject with a clear error before stream
     creation, or apply a documented safe clamp that preserves valid
     period/tlength relationships. Do not silently accept a wrapped
     value.
  5. Because this helper currently returns ma_pa_buffer_attr rather than
     ma_result, consider changing the helper contract or validating the
     parameters in its callers before invoking it.
- Status: CONFIRMED narrow-intermediate arithmetic gap. Triggering it
  requires a large requested buffer, but the current expression itself
  cannot represent the full product safely.

LINUX-AUDIT-003 — ALSA poll descriptor count + 1 can overflow signed int
- Local locations:
  count validation and allocation: lines 26066–26078
  final descriptor-count storage: lines 26117–26128
  wait wrappers: lines 26326–26334.
- snd_pcm_poll_descriptors_count() returns int. The code rejects values
  <= 0, then evaluates pollDescriptorCount + 1 as a signed int inside
  the allocation expression:
      sizeof(*pPollDescriptors) * (pollDescriptorCount + 1)
- If the backend/library returned INT_MAX, the addition would overflow
  before the multiplication is converted to size_t.
- The stored capture/playback counts are also int, and the wait wrappers
  again add 1 in int arithmetic to include the wakeup descriptor.
- Required follow-up: ensure count is strictly below INT_MAX before
  adding one; convert to size_t before allocation-size multiplication;
  check count-plus-one against SIZE_MAX / sizeof(*pPollDescriptors);
  and preserve a safe representation for the total poll() count.
- The ALSA API's practical descriptor count is expected to be small, so
  this is a defensive boundary condition rather than evidence of a
  likely everyday failure.
- Status: CONDITIONAL hardening gap; preserve in the issue ledger.

C. REVIEW NOTES / SCOPE
-----------------------

- The ALSA and PulseAudio arithmetic findings above also exist in the
  pinned original source. The current batch has not yet addressed them.
  They must not be described as regressions caused by this batch.
- The PulseAudio periods == 0 normalization is a positive change compared
  with the original source and should be retained.
- The ALSA read/write functions correctly use the signed ALSA frame
  result type and only narrow after checking for a nonnegative result.
  Keep the relationship between the API's requested frameCount and its
  returned frame count explicit when reviewing any future changes.
- This pass was limited to the inspected ALSA/PulseAudio sections. It
  does not establish that every Linux backend path is correct.
- No ALSA/PulseAudio runtime test, complete miniaudio build or Audio
  Engine integration test was performed.

======================================================================
END OF INITIAL LINUX BACKEND REVIEW
======================================================================


======================================================================
BSD / POSIX BACKEND REVIEW — sndio, audio4 AND OSS
======================================================================

Scope:
- Working file: miniaudio_batch_s1_to_s40.h
- Reviewed selected initialization, buffer-size, read/write and cleanup
  paths in the sndio, audio4 and OSS backends.
- Compared the read/write implementations with the pinned upstream
  v0.11.26 source where the corresponding functions were inspected.
- No BSD/POSIX backend runtime test was performed.
- No miniaudio source code was edited.

A. POSITIVE CHANGES CONFIRMED
-----------------------------

1. sndio read/write result and byte-count handling
- Local locations:
  write: lines 34174–34198
  read: lines 34201–34225
- The batch now uses size_t for the byte count and result returned by
  sio_write()/sio_read(), rather than the original int result and
  ma_uint32 frameCount * bytesPerFrame expression.
- It also checks bytes-per-frame for zero before using it and derives the
  reported frame count from the actual number of bytes returned.
- The pinned original returned frameCount whenever the operation
  succeeded, without accounting for a partial byte transfer.
- Assessment: clear improvement. The multiplication still needs a
  representability check on platforms where size_t is 32-bit
  (see POSIX-AUDIT-001).

2. audio4 read/write hardening
- Local locations:
  write: lines 35156–35180
  read: lines 35183–35208
- The batch changes the syscall result to ssize_t, rejects
  bytes-per-frame equal to zero, converts the frame and byte operands to
  size_t before multiplication, and computes returned frames from the
  actual byte count.
- The pinned original used int for the read/write result and passed the
  raw ma_uint32 multiplication directly to read()/write().
- Assessment: meaningful type and partial-I/O improvements. The
  size_t multiplication still requires an overflow check on 32-bit
  targets, and POSIX read/write count limits should be considered.

3. OSS read/write hardening
- Local locations:
  write: lines 35786–35818
  read: lines 35820–35851
- The batch changes the result type to ssize_t, checks bytes-per-frame
  for zero and computes the byte request using size_t operands.
- The pinned original used int for the result and passed
  frameCount * bytesPerFrame directly to read()/write().
- Assessment: good improvement, with the same remaining 32-bit
  size_t and syscall-count limits noted below.

4. Duplex cleanup and invalid descriptor checks
- sndio closes and clears the already-open capture handle if playback
  initialization fails in duplex mode (approximately lines 34113–34120).
- audio4 initializes both descriptors to -1 and closes/clears the
  capture descriptor if playback initialization fails in duplex mode
  (approximately lines 35064–35079).
- OSS initializes both file descriptors to -1 and closes/clears the
  capture descriptor if playback initialization fails in duplex mode
  (approximately lines 35716–35740).
- The shared ma_device_descriptor_is_valid() check rejects an unknown
  format, zero channels, channels greater than MA_MAX_CHANNELS and zero
  sample rate before post-init consumes the descriptor.
- Assessment: useful ownership and final descriptor validation.
  Important boundary: this shared descriptor check occurs after the
  backend-specific setup has already calculated some buffer sizes. It
  does not replace validation before those calculations.

B. ISSUES REQUIRING CORRECTION
------------------------------

POSIX-AUDIT-001 — size_t frameCount * bytesPerFrame can still overflow
- Local locations:
  sndio read/write: lines 34188 and 34215
  audio4 read/write: lines 35170 and 35197
  OSS read/write: lines 35807 and 35841
- The batch improves the original expression by converting each operand
  to size_t before multiplying:
      (size_t)frameCount * (size_t)bpf
- This avoids the original ma_uint32 intermediate overflow on platforms
  with a wider size_t. It does not make the expression safe when
  SIZE_MAX is 32-bit: frameCount can still be large enough that the
  size_t multiplication wraps.
- Required follow-up for all six functions:
  1. Reject bpf == 0 (already present).
  2. Before multiplying, check frameCount <= SIZE_MAX / bpf.
  3. Compute the byte count only after that check.
  4. For audio4 and OSS, also account for the POSIX read()/write()
     contract when the requested byte count exceeds SSIZE_MAX; reject
     or split the request instead of relying on implementation-defined
     behavior for a count above SSIZE_MAX.
  5. Keep the partial-I/O handling and returned-frame calculation.
- Status: CONFIRMED conditional arithmetic gap on 32-bit size_t. The
  casts are a correct improvement over the original but do not provide
  a complete overflow guarantee.

POSIX-AUDIT-002 — sndio appbufsz multiplication can wrap
- Local location: lines 34052–34055.
- The batch calculates:
      par.appbufsz = par.round * pDescriptor->periodCount;
- In the local sndio compatibility structure, both par.round and
  par.appbufsz are unsigned int, and periodCount is ma_uint32.
  The product is therefore evaluated in a 32-bit unsigned integer before
  it is assigned to appbufsz.
- A large period size/count can wrap to a smaller appbufsz and cause the
  device to be configured with a smaller buffer than requested.
- After sio_getpar(), the code checks par.round for zero but does not
  reject appbufsz == 0 or appbufsz < round before calculating:
      internalPeriods = par.appbufsz / par.round;
  A zero appbufsz therefore produces an internal period count of zero,
  and a non-integral appbufsz/round ratio is silently truncated.
- Required follow-up:
  1. Check par.round > 0 before multiplication.
  2. Check periodCount <= UINT_MAX / par.round before multiplication.
  3. After sio_getpar(), require appbufsz >= round and decide whether
     appbufsz must be an exact multiple of round.
  4. Require the resulting internalPeriods to be nonzero.
  5. Validate returned channels against MA_MAX_CHANNELS before calling
     channel-map and byte-count helpers.
- Status: CONFIRMED unsigned-width gap in requested buffer calculation;
  returned appbufsz consistency checks remain an additional validation
  gap.

POSIX-AUDIT-003 — audio4 buffer-byte multiplication and validation order
- Local locations:
  new API path: lines 34908–34949
  older API path: lines 34967–35010.
- In both branches, the code calculates:
      internalPeriodSizeInFrames * ma_get_bytes_per_frame(...)
  into ma_uint32 internalPeriodSizeInBytes.
- Both operands are effectively 32-bit, so the multiplication can wrap
  before it is assigned. The result is then used as blocksize/round in
  AUDIO_SETINFO or AUDIO_SETPAR.
- The returned channel count is not consistently validated against
  MA_MAX_CHANNELS before this calculation. The generic descriptor
  validation rejects excessive channel counts later in ma_device_post_init(),
  but only after this backend has already used the count in
  ma_get_bytes_per_frame() and computed its block size.
- In the old API path, the code also divides fdPar.round by
  ma_get_bytes_per_frame() without a local zero check. It checks
  internalChannels == 0, but does not cap the returned channel count
  before calculating bytes-per-frame.
- The new API path adds a bpf == 0 check after AUDIO_SETINFO, but this
  check is too late to protect the earlier block-size calculation.
- Required follow-up:
  1. Validate internalFormat, internalChannels > 0 and
     internalChannels <= MA_MAX_CHANNELS, and internalSampleRate > 0
     immediately after retrieving device parameters.
  2. Compute bpf once and reject zero before using it.
  3. Check periodSizeInFrames <= UINT32_MAX / bpf before creating
     internalPeriodSizeInBytes.
  4. Validate the target audio4 blocksize field's range before ioctl.
  5. In the old API path, validate bpf before dividing fdPar.round.
- Status: CONFIRMED validation-order and narrow-arithmetic gaps in the
  inspected paths. The exact maximum blocksize must be tied to each
  supported BSD audio4 structure definition.

POSIX-AUDIT-004 — OSS fragment-size and period-count packing
- Local locations: lines 35644–35668, with returned parameter validation
  at lines 35671–35705.
- The batch computes:
      periodSizeInFrames * ma_get_bytes_per_frame(...)
  in ma_uint32 before passing it to ma_round_to_power_of_2().
- A large product can wrap before rounding. In addition,
  ma_round_to_power_of_2() is based on ma_next_power_of_2(); values beyond
  the highest representable power of two can wrap the next-power result
  to zero. The OSS fragment size should be range-checked before this
  helper is called, rather than relying on its wrapped result.
- OSS encodes period count and fragment-size power into one int:
      (pConfig->periods << 16) | ossFragmentSizePower
  The high 16 bits carry the period count. Values above 65535 cannot be
  represented faithfully in that field; shifting a larger ma_uint32
  silently drops high bits before the int cast.
- The code also checks ossChannels <= 0, ossSampleRate <= 0 and
  fragShift >= 31 only after calculating the requested byte size and
  issuing SNDCTL_DSP_SETFRAGMENT. The descriptor validation at the
  later post-init stage is too late to protect this arithmetic.
- Required follow-up:
  1. Validate the negotiated OSS format, channel count and sample rate
     immediately after the relevant ioctl operations.
  2. Reject channels outside the supported MA_MAX_CHANNELS range before
     calling ma_get_bytes_per_frame().
  3. Widen and range-check periodSizeInFrames * bpf before rounding.
  4. Limit the rounded fragment size to a value representable by the OSS
     fragment-power field and the accepted OSS shift range.
  5. Validate periods <= 65535 before packing the high 16 bits, and
     preserve the existing meaning of periods == 0 if the driver uses it
     to select a default.
  6. Validate the returned period count and fragment shift before
     publishing them in the device descriptor.
- Status: CONFIRMED narrow-intermediate and field-width gaps for large
  values; validation order also needs correction.

C. REVIEW PASS STATUS
---------------------

- The sndio, audio4 and OSS read/write functions contain real improvements
  over the pinned original: bpf-zero guards, size_t byte calculations
  and wider signed syscall result types.
- These improvements should be retained, but the size_t multiplication
  needs division-based overflow guards on 32-bit targets.
- The sndio buffer setup, audio4 blocksize setup and OSS packed fragment
  setup need separate widened calculations and explicit API-field range
  checks.
- Final descriptor validation is useful but happens after backend setup;
  it cannot protect arithmetic performed before the backend returns.
- No runtime test on sndio, BSD audio4 or OSS hardware was performed.
  No complete library build or Audio Engine integration test was run.

======================================================================
END OF INITIAL BSD / POSIX BACKEND REVIEW
======================================================================


======================================================================
WINDOWS BACKEND REVIEW — WASAPI AND WINMM (INITIAL PASS)
======================================================================

Scope:
- Working file: miniaudio_batch_s1_to_s40.h
- Reviewed selected WASAPI initialization/reinitialization, buffer sizing,
  teardown, and WinMM allocation, header preparation, start/stop,
  read/write, and teardown paths.
- Compared the relevant WinMM code with the pinned upstream v0.11.26
  blob. Findings identify both improvements made in the batch and
  remaining conditions already present in the original.
- External WinMM lifecycle statements below were checked against current
  Microsoft Learn documentation.
- No Windows runtime test or full library build was performed.
- No miniaudio source code was modified.

A. POSITIVE CHANGES CONFIRMED
-----------------------------

1. WinMM playback-header cleanup guard corrected
- Local batch location: ma_device_init__winmm() error path, approximately
  lines 24200–24215.
- The playback cleanup branch now checks:
      pDevice->winmm.pWAVEHDRPlayback != NULL
- The pinned original incorrectly checked pWAVEHDRCapture in this
  playback branch, even though it then iterated over pWAVEHDRPlayback.
- This is a real repair: in playback-only initialization failure, the
  original guard could skip unpreparing playback headers; in duplex mode
  it could enter based on the capture pointer even if the playback
  header array had not been established.
- Assessment: correct pointer-guard repair. It does not fix the separate
  successful-device teardown problem (see WINDOWS-AUDIT-002).

2. WinMM period-count fallback
- Local batch locations: approximately lines 24065 and 24103.
- The batch assigns MA_DEFAULT_PERIODS when a descriptor period count is
  zero, rather than repeating the original value in a self-assignment.
- The public generic device initialization already normalizes
  descriptorPlayback.periodCount and descriptorCapture.periodCount to
  MA_DEFAULT_PERIODS before calling the backend (approximately lines
  40850–40867).
- Assessment: defensive and clearer backend code, but normally redundant
  through the public initialization path. Do not count this as the only
  protection for period counts if internal/reinitialization paths change.

3. WinMM event and device-handle guards in uninitialization
- Local batch location: ma_device_uninit__winmm(), approximately
  lines 23956–23985.
- The batch checks device handles and event handles against NULL before
  closing them. The pinned original called close/CloseHandle
  unconditionally for the relevant device types.
- Assessment: correct defensive pointer checks. They do not make close
  failures safe when the driver still owns queued headers.

4. WinMM start/stop operation checks
- Local locations: approximately lines 24240–24320.
- waveInAddBuffer(), waveInStart() and waveOutWrite() results are checked
  and translated/logged.
- Stop calls waveInReset() and waveOutReset(), logging failure.
- Assessment: useful runtime error handling. Partial-start rollback and
  successful uninitialization still need a complete lifecycle protocol.

5. WASAPI release paths
- Local location: ma_device_uninit__wasapi(), approximately
  lines 19965–20015.
- Mapped render/capture buffers are released when present, service
  interfaces and audio clients are released conditionally, and event
  handles are closed conditionally.
- The internal WASAPI initializer also has a common failure path that
  releases interfaces it acquired.
- Assessment: the inspected ordinary teardown and internal initialization
  failure paths are reasonably structured. The separate routing-change
  reinitialization leak is documented below.

B. ISSUES REQUIRING CORRECTION
------------------------------

WINDOWS-AUDIT-001 — WinMM heap-size and buffer-size arithmetic can wrap
- Local locations:
  ma_get_period_size_in_bytes(): lines 23586–23589
  heapSize declaration/calculation: lines 24003 and 24120–24129
  per-period pointer offsets: lines 24154–24158 and 24184–24188
  duplex playback-buffer base offset: approximately line 24181.
- ma_get_period_size_in_bytes() returns ma_uint32 and multiplies
  periodSizeInFrames by bytes-per-frame without checking the product.
  The result is later assigned to WAVEHDR.dwBufferLength, which is a
  32-bit DWORD field. The requested per-header byte count must therefore
  be explicitly proven to fit that field before preparing the header.
- heapSize itself is declared ma_uint32. It accumulates WAVEHDR array
  sizes and audio-buffer sizes and is then passed to ma_calloc().
  On 64-bit Windows the compound assignment can truncate a size_t
  intermediate back to ma_uint32, limiting the allocation size to 32
  bits. On 32-bit Windows, the size_t products also need independent
  overflow checks.
- The audio-buffer subexpressions:
      periodSizeInFrames * periodCount * bytesPerFrame
  are evaluated using ma_uint32 operands before they are added to the
  size_t WAVEHDR expression. Those intermediate products can wrap
  before heapSize is updated.
- In duplex mode, the sum:
      capturePeriodCount + playbackPeriodCount
  is also evaluated as ma_uint32 inside the WAVEHDR offset expression.
  It can wrap before sizeof(MA_WAVEHDR) converts the expression to
  size_t.
- The per-header pointer offsets:
      periodSizeInBytes * iPeriod
  are ma_uint32 products as well. A valid individual DWORD-sized header
  does not guarantee that the aggregate buffer or its later header
  offsets fit in the same type.
- Required follow-up:
  1. Replace the aggregate heap-size type with size_t.
  2. Use checked addition/multiplication for each header array and each
     capture/playback audio region before allocating.
  3. Validate each periodSizeInFrames * bytesPerFrame product before
     narrowing it to DWORD/WAVEHDR.dwBufferLength.
  4. Use size_t for pointer offsets and checked region boundaries.
  5. Validate the duplex header-count sum before multiplying by
     sizeof(MA_WAVEHDR).
  6. Do not let a narrowed or wrapped size reach ma_calloc(), memset,
     or a WAVEHDR pointer.
- Status: CONFIRMED narrow-intermediate and aggregate-size gaps.

WINDOWS-AUDIT-002 — WinMM successful-device teardown does not return
                       and unprepare all queued buffers
- Local location: ma_device_uninit__winmm(), lines 23956–23985.
- The generic ma_device_uninit() explicitly does not call
  ma_device_stop() first (lines approximately 41216–41249). It sets the
  device state to uninitialized and invokes the backend uninitialization
  callback. Therefore the backend teardown must handle a device that
  was still running.
- In the current batch's capture teardown, waveInClose() is called
  without first calling waveInReset(). The code then closes the event,
  frees _pHeapData and clears the backend state without checking the
  return value from waveInClose().
- Microsoft documents that waveInClose() fails with WAVERR_STILLPLAYING
  when buffers submitted through waveInAddBuffer() have not been returned.
  The documented remedy is waveInReset(), which stops input and returns
  all pending buffers marked done.
- In the playback teardown, waveOutReset() is called before waveOutClose(),
  which is the correct first step for queued output. However, the code
  does not call waveOutUnprepareHeader() for the prepared headers before
  freeing _pHeapData.
- Microsoft documents that waveInUnprepareHeader() and
  waveOutUnprepareHeader() must be called before freeing the buffers
  prepared by waveInPrepareHeader()/waveOutPrepareHeader(). An
  unprepare call fails with WAVERR_STILLPLAYING if the header is still
  in the queue.
- Consequence: the capture close can fail while the driver still owns
  queued WAVEHDRs; regardless, the current code proceeds to free the
  memory those headers reference and discards its handle. Playback also
  frees header/data memory without explicitly unpreparing its prepared
  headers.
- Required follow-up:
  1. Reset capture before closing it, even when the caller did not
     explicitly call ma_device_stop().
  2. Reset playback and then unprepare every prepared header on both
     sides after the driver has returned it.
  3. Check unprepare/close results. Do not free header or audio memory
     while the driver can still reference it.
  4. Close event handles only after the relevant backend operations
     have been safely completed.
  5. Make cleanup safe for partially initialized devices and for
     capture-only, playback-only and duplex configurations.
- Status: CONFIRMED lifecycle defect in the inspected uninitialization
  path, based on the generic uninit call sequence and Microsoft's API
  contract.
- External references:
  waveInClose:
  https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveinclose
  waveInReset:
  https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveinreset
  waveInUnprepareHeader:
  https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveinunprepareheader
  waveOutUnprepareHeader:
  https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveoutunprepareheader
  waveOutReset:
  https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveoutreset

WINDOWS-AUDIT-003 — WinMM PrepareHeader return values are ignored
- Local locations:
  capture preparation loop: approximately lines 24149–24162
  playback preparation loop: approximately lines 24179–24192.
- The batch calls waveInPrepareHeader() and waveOutPrepareHeader() but
  discards each returned MA_MMRESULT. The function then returns
  MA_SUCCESS even if a header was not prepared.
- Later waveInAddBuffer()/waveOutWrite() requires a prepared WAVEHDR.
  Microsoft documents WAVERR_UNPREPARED for waveOutWrite() when the
  header has not been prepared. The corresponding input queue operation
  also requires the prepared header state.
- Required follow-up:
  1. Check each prepare result immediately.
  2. On failure, enter a cleanup path that unprepares only headers that
     were successfully prepared, or rely on the documented harmless
     behavior for unpreparing an unprepared header while still checking
     the result.
  3. Preserve the first failing result for diagnostics.
  4. Test failure at every header index so partial preparation does not
     leak prepared headers or leave a device half-initialized.
- Status: CONFIRMED ignored API-result gap.
- External reference:
  waveOutWrite:
  https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveoutwrite
  waveInPrepareHeader:
  https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveinprepareheader

WINDOWS-AUDIT-004 — WASAPI buffer-duration calculations need range checks
- Local locations:
  requested format and nAvgBytesPerSec: lines 20219–20223
  period duration: lines 20256–20271
  exclusive buffer duration: lines 20274–20294
  shared buffer duration: lines 20410–20424
  process-loopback buffer calculation: lines 20436–20445.
- wf.nSamplesPerSec is used as a divisor at line 20271 without an
  explicit nonzero check. It comes from the native mix format or can be
  replaced with the caller's requested sample rate when automatic SRC
  is enabled. Validate the final format before calculating durations.
- When automatic SRC is enabled, nAvgBytesPerSec is computed using
  wf.nSamplesPerSec * wf.nBlockAlign into a DWORD field. The expression
  is not checked against the 32-bit WAVEFORMATEX field range before
  assignment.
- MA_REFERENCE_TIME is ma_int64. The products:
      periodDurationInMicroseconds * periodsOut * 10
  at the exclusive/shared initialization sites are performed in the
  signed reference-time type. pData->periodsOut is a caller-configurable
  ma_uint32 and there is no general upper-bound validation before this
  multiplication. Extreme but representable configuration values can
  overflow signed 64-bit arithmetic before the value reaches
  IAudioClient::Initialize().
- In process-loopback mode, the calculation:
      periodDurationInMicroseconds * periodsOut * sampleRateOut
  is also performed before conversion to ma_uint32. It can overflow
  the signed 64-bit intermediate or exceed the output frame-count range.
- Required follow-up:
  1. Validate sample rate, channels, block alignment and the computed
     bytes-per-second field before using the WAVEFORMATEX structure.
  2. Check periodDuration and periodsOut against INT64_MAX before each
     multiply; never rely on a later WASAPI Initialize failure to detect
     an already-overflowed expression.
  3. Calculate process-loopback frame count with checked wide arithmetic,
     validate the final value against UINT32_MAX, and only then narrow.
  4. Define sensible upper bounds for caller-provided period size/count
     consistent with supported WASAPI buffer durations.
- Status: CONFIRMED arithmetic/range-check gap for extreme input
  values; ordinary default device settings do not approach these limits.

WINDOWS-AUDIT-005 — WASAPI SetEventHandle/GetBufferSize results ignored
- Local locations:
  reinitialization: lines 20624–20648
  initial capture: lines 20730–20733
  initial playback: lines 20826–20829.
- The HRESULT returned by IAudioClient::SetEventHandle() is ignored.
  The HRESULT returned by IAudioClient::GetBufferSize() is also ignored.
  The same pattern occurs in capture, playback and the routing-change
  reinitialization path.
- If SetEventHandle fails, the event-driven stream may not be configured
  as expected. If GetBufferSize fails, the stored actual buffer size
  remains zero or stale but the initializer/reinitializer continues and
  can report success.
- Required follow-up: check both HRESULT values in each path. On
  initialization failure, release the new service/client interfaces and
  close the new event handle through the appropriate partial-init
  cleanup. On reinitialization failure, retain a valid/known device
  state rather than publishing zero or stale buffer metadata.
- Status: CONFIRMED unchecked HRESULTs; the practical trigger depends on
  the COM/audio-client state and driver behavior.

C. KNOWN WASAPI LIMITATION — ROUTING-CHANGE REINITIALIZATION LEAK
-----------------------------------------------------------------

WINDOWS-OPEN-006 — Existing IAudioClient reference leak during reroute
- Local location: ma_device_reinit__wasapi(), lines approximately
  20545–20583.
- The code explicitly documents a known memory leak: when routing-change
  notification arrives, it releases the IAudioCaptureClient or
  IAudioRenderClient service interface but sets the old
  pAudioClientCapture/pAudioClientPlayback pointer to NULL without
  calling IAudioClient::Release().
- The source comment explains that releasing IAudioClient from within
  the routing-change callback can deadlock, and suggests posting delayed
  work to another command thread after the callback returns.
- Assessment: this is a known upstream limitation, not an accidental
  new regression in this working batch. Each reroute can leave a COM
  reference outstanding. Do not simply uncomment Release() in the
  callback: first design and prove a safe deferred teardown/reinit
  protocol, including callback lifetime and reroute serialization.
- Status: OPEN — architectural fix required.

D. CORRECTION TO THE PREVIOUS ANDROID AUDIT
-------------------------------------------

ANDROID-AUDIT-002 clarification:
- The batch already guards the optional AAudio buffer-capacity calculation
  with pDescriptor->periodCount > 0 at approximately line 36247.
- Therefore division by zero through that specific path is already
  prevented by the outer condition. The remaining confirmed defect is
  that the frame-count product is performed in ma_uint32 and then passed
  to AAudio's signed 32-bit frame-count parameters without a widened
  calculation and explicit range check.
- This clarification supersedes the earlier wording that separately
  instructed the code to validate periodCount before the division.

E. WINDOWS REVIEW PASS STATUS
-----------------------------

- The WinMM playback-header pointer guard in the error cleanup path is
  a verified repair compared with the pinned original.
- The principal WinMM problems still outstanding are the aggregate
  allocation-size arithmetic, ignored header-preparation results, and
  incomplete uninitialization of prepared/queued buffers.
- The generic device uninitializer intentionally does not call
  ma_device_stop(), so each backend teardown must be independently safe
  for a device that was still running.
- WASAPI needs checked format/range arithmetic, checked HRESULT handling
  for event/buffer setup, and a future safe solution for the documented
  COM reference leak during rerouting.
- This pass did not run a Windows runtime test, complete library build,
  Audio Engine test, or fault-injection test of WinMM/COM failures.

======================================================================
END OF INITIAL WINDOWS BACKEND REVIEW
======================================================================


======================================================================
APPLE / JACK BACKEND REVIEW — CORE AUDIO AND JACK
======================================================================

Scope:
- Working file: miniaudio_batch_s1_to_s40.h
- Reviewed the Core Audio AudioUnit initialization, AudioBufferList
  allocation and callback buffer sizing; also reviewed the JACK client,
  port setup, process callback and buffer-size callback.
- Compared key JACK callback logic and the Core Audio allocation helper
  with the pinned upstream v0.11.26 source.
- External API contracts below were checked against Apple Developer
  Documentation and JACK API documentation.
- No Apple or JACK runtime test was run.
- No miniaudio source code was modified.

A. POSITIVE CHANGES CONFIRMED
-----------------------------

1. JACK capture buffer-size metadata bug corrected
- Local location: ma_device__jack_buffer_size_callback(), approximately
  lines 29585–29616.
- In the capture branch, the batch now updates:
      pDevice->capture.internalPeriodSizeInFrames = frameCount;
- The pinned original source mistakenly updated:
      pDevice->playback.internalPeriodSizeInFrames = frameCount;
  while reallocating the capture intermediary buffer.
- This was a real cross-stream state bug. Capture-only devices could
  update playback metadata, and duplex devices could update the playback
  period field during the capture half of the resize operation.
- Assessment: correct targeted fix. Retain it.

2. JACK dynamic symbol validation and client initialization
- Local locations: approximately lines 29944–30020.
- Runtime linking resolves the required JACK symbols, validates the
  function pointers as a group, and closes/nulls the library handle if
  a required entry point is missing.
- The code opens a temporary client to verify that the server/library
  combination is usable; on failure it frees the copied client name and
  closes the runtime library.
- The device initialization checks the return values of
  jack_set_process_callback() and jack_set_buffer_size_callback().
  Failure invokes backend cleanup and returns an error.
- Assessment: good loader and callback-registration handling.

3. Core Audio framework loading and cleanup
- Local location: ma_context_init__coreaudio(), approximately
  lines 33199–33320.
- Runtime loading of CoreFoundation, CoreAudio and AudioUnit is checked.
  The AudioToolbox fallback is attempted if AudioComponentFindNext is
  unavailable from AudioUnit.
- All resolved function pointers used by the backend are checked before
  context initialization succeeds. On a missing symbol, the loaded
  frameworks are closed and their handles are cleared.
- Core Audio device initialization checks the principal AudioUnit
  creation, property, callback registration and initialization statuses.
  Failure paths dispose the AudioUnit and free a capture AudioBufferList
  if it had already been allocated.
- Assessment: solid loader validation and generally careful
  AudioUnit/AudioBufferList cleanup on the inspected initialization
  paths.

B. ISSUES REQUIRING CORRECTION
------------------------------

APPLE-AUDIT-001 — Core Audio AudioBufferList allocation arithmetic is
                    not overflow-safe
- Local locations:
  ma_allocate_AudioBufferList__coreaudio(): lines 31659–31702
  ma_device_realloc_AudioBufferList__coreaudio(): lines 31705–31728
  input callback buffer-byte-size assignment: approximately line 31876.
- The helper calculates:
      allocationSize += sizeInFrames * ma_get_bytes_per_frame(format, channels)
  The operands are ma_uint32. The multiplication is therefore evaluated
  as 32-bit arithmetic before it is added to size_t allocationSize.
  This can wrap even on a 64-bit process; the fact that the destination
  is size_t does not widen the multiplication.
- The per-channel size is also calculated as:
      (UInt32)(sizeInFrames * ma_get_bytes_per_sample(format))
  The product is formed before the cast. UInt32 is 32-bit, and
  AudioBuffer.mDataByteSize is also UInt32.
- In the interleaved case, the expression:
      audioBufferSizeInBytes * channels
  is another UInt32 multiplication assigned to mDataByteSize.
- In the deinterleaved case, the pointer offset:
      audioBufferSizeInBytes * iBuffer
  is formed from UInt32 operands before it is added to the pointer.
- The capture callback independently assigns:
      audioBufferCapInFrames * bytesPerSample * mNumberChannels
  to mDataByteSize. That expression also needs checked widened
  arithmetic before narrowing to UInt32.
- Apple documents AudioBuffer.mDataByteSize as UInt32 and states that
  its byte size and channel count must match the memory layout of mData.
  Therefore it is not sufficient to widen the malloc size alone: every
  mDataByteSize field must also be proven to fit UInt32.
- Required follow-up:
  1. Validate sizeInFrames > 0, channels > 0 and bytes-per-frame > 0
     at runtime, not only with MA_ASSERT.
  2. Widen operands before multiplication.
  3. Check the total allocation size against SIZE_MAX before adding it
     to the AudioBufferList structure size.
  4. Check each individual AudioBuffer byte size against UINT32_MAX
     before storing it in mDataByteSize.
  5. Use size_t for all pointer offsets, with checked multiplication.
  6. Apply the same checks to the dynamic reallocation path and to the
     AudioUnitRender callback's mDataByteSize update.
  7. Do not free/replace the old capture list until the complete new
     allocation has been validated and allocated.
- This helper is unchanged in the inspected portion of the pinned
  original. The batch has not addressed these arithmetic gaps yet.
- Status: CONFIRMED narrow-intermediate and API-field-width gaps.
- External API references:
  Apple AudioBuffer.mDataByteSize (UInt32):
  https://developer.apple.com/documentation/coreaudiotypes/audiobuffer/mdatabytesize
  Apple AudioBuffer layout and relationship between mDataByteSize,
  mNumberChannels and mData:
  https://developer.apple.com/documentation/coreaudiotypes/audiobuffer

APPLE-AUDIT-002 — Core Audio sample-rate and frame-count conversions need
                    explicit bounds
- Local locations:
  sample rate assignment: approximately lines 32615–32618
  buffer-size selection: approximately lines 32681–32710
  iOS IOBufferDuration conversion: approximately lines 32718–32725
  AudioBufferList creation: approximately lines 32770–32782.
- bestFormat.mSampleRate is a floating-point value, and the code converts
  it to ma_uint32:
      pData->sampleRateOut = (ma_uint32)bestFormat.mSampleRate
  without first verifying that it is finite, positive and representable
  by ma_uint32.
- A non-finite, negative or out-of-range floating-point value must not be
  converted to an integer. Validate the source value before the cast.
- On iOS, IOBufferDuration * sampleRate is converted to ma_uint32 and
  passed to ma_next_power_of_2(). The code does not first verify that
  the product is finite, positive and within the supported frame-count
  range. The resulting value should also be checked for zero or overflow
  before it is used as MaximumFramesPerSlice or to allocate a buffer.
- On desktop, the selected AudioObject buffer-size bounds are converted
  from AudioValueRange floating-point values to ma_uint32 in the helper
  that chooses the closest buffer size. Verify those values are finite,
  ordered and representable before narrowing them.
- Required follow-up:
  1. Validate bestFormat.mSampleRate with an explicit finite/positive
     check and an upper bound before integer conversion.
  2. Validate the active AVAudioSession sample rate and IOBufferDuration
     before multiplying or converting.
  3. Validate the selected period size is nonzero and representable
     before setting MaximumFramesPerSlice.
  4. Validate Core Audio's returned buffer-size range before narrowing
     its floating-point endpoints.
- These values are normally supplied by the operating system or audio
  driver; this is primarily defensive validation against invalid or
  unexpected platform metadata. The integer-conversion rule still needs
  to be explicit.
- Status: CONDITIONAL range-validation gap.

APPLE-AUDIT-003 — Explicit iOS input selection can fail silently
- Local location: ma_device_init_internal__coreaudio(), approximately
  lines 32510–32530.
- When pDeviceID is supplied for capture, the code finds a matching
  AVAudioSessionPortDescription and calls:
      [AVAudioSession sharedInstance] setPreferredInput:pPortDesc error:nil
  It then sets found = MA_TRUE without checking the BOOL result.
- Apple's API contract says setPreferredInput:error: returns true when
  the request succeeds and false otherwise. It also requires the audio
  session to be active before setting a preferred input port.
- The Core Audio context has a noAudioSessionActivate option. If the
  session is not active, or if the requested routing change is rejected,
  the current code can still proceed as if it selected the requested
  device. This can produce successful device initialization on a
  different input route than the caller requested.
- Required follow-up:
  1. Check the BOOL return value from setPreferredInput:error:.
  2. Where possible, capture/log the NSError rather than passing nil.
  3. If the request fails, return an appropriate error or clearly document
     a fallback policy; do not mark the requested port as selected merely
     because its UID was found in the route list.
  4. Consider verifying currentRoute after the routing request if the
     backend promises that a requested device ID must be honored.
- Status: CONFIRMED unchecked routing-request result; runtime behavior
  depends on session activation and route availability.
- External reference:
  Apple setPreferredInput:error: return value and active-session
  requirement:
  https://developer.apple.com/documentation/avfaudio/avaudiosession/setpreferredinput%28_%3A%29?language=objc

JACK-AUDIT-001 — JACK intermediary buffer-size calculations can wrap
- Local locations:
  buffer-size callback: lines 29585–29616
  capture initial allocation: approximately line 29778
  playback initial allocation: approximately line 29835.
- ma_jack_nframes_t is jack_nframes_t in the direct-linking path and
  ma_uint32 in the runtime-linking declaration path. The frame count,
  channels and bytes-per-sample operands are 32-bit values in the paths
  inspected.
- The callback calculates:
      size_t newBufferSize =
          frameCount * (channels * bytesPerSample);
  Although the destination is size_t, the multiplication is evaluated
  from the narrower operands before assignment. It can wrap before the
  allocator receives the size.
- The initial capture/playback allocations similarly pass:
      periodSizeInFrames * ma_get_bytes_per_frame(format, channels)
  where the multiplication is performed using ma_uint32 operands.
- Required follow-up:
  1. Reject frameCount == 0 and invalid channel/format metadata.
  2. Calculate bytesPerFrame once and check it is nonzero.
  3. Check frameCount <= SIZE_MAX / bytesPerFrame before multiplication.
  4. Use the checked size for both initialization and buffer-size changes.
  5. Validate the initial JACK-reported sample rate and buffer size before
     publishing them in the device descriptor.
- Status: CONFIRMED narrow-intermediate arithmetic gap.

JACK-AUDIT-002 — Duplex buffer resize partially commits on allocation
                    failure
- Local location: ma_device__jack_buffer_size_callback(), lines
  approximately 29585–29616.
- In duplex mode, the callback allocates and installs the new capture
  buffer first, frees the old capture buffer, and updates capture period
  metadata. It then attempts to allocate the playback buffer.
- If playback allocation fails, the callback returns MA_OUT_OF_MEMORY
  after capture has already been replaced. The callback has therefore
  partially changed the device's state even though the buffer-size
  callback reports an error.
- JACK's API says the buffer-size callback returns zero on success and
  nonzero on error. It is called before the process callback receives the
  changed buffer size. The process cycle is suspended during this callback,
  and allocation is explicitly permitted there.
- Required follow-up:
  1. Allocate the new capture and playback buffers into temporary
     pointers first.
  2. If either allocation fails, free only the temporary allocations
     and leave both current buffers and both period-size fields unchanged.
  3. Only after all allocations succeed, replace the old buffers and
     update the two metadata fields together.
  4. Apply the checked byte-size calculations in JACK-AUDIT-001 to both
     temporary allocations.
- Status: CONFIRMED partial-state mutation on the duplex allocation-failure
  path. The exact server-level response to a client callback error is not
  assumed here; the local callback itself does mutate one half before
  returning failure.
- External JACK API references:
  Buffer-size callback prototype, callback-thread behavior and return
  contract:
  https://jackaudio.org/api/types_8h.html
  Callback registration and requirement to register before activation:
  https://jackaudio.org/api/group__ClientCallbacks.html

JACK-AUDIT-003 — Backend-reported size/rate and port count should be
                    validated before resource setup
- Local locations: ma_device_init__jack(), approximately
  lines 29722–29835.
- The initial JACK buffer size and sample rate are retrieved but not
  explicitly rejected when zero before they are assigned to the
  descriptors or used in buffer setup.
- Physical port counts are accumulated into descriptor.channels and
  port arrays are allocated/registered before the later generic
  ma_device_post_init() validates that channels are no greater than
  MA_MAX_CHANNELS.
- The generic validation eventually rejects an unsupported channel
  count and ma_device_init() invokes ma_device__cleanup_init_failure()
  on post-init failure. Therefore this is not evidence of an unchecked
  port-array write or a successful unsupported device; the problem is
  that backend resources/ports and buffer calculations are performed
  before rejecting an invalid descriptor.
- Required follow-up:
  1. Validate the JACK sample rate and buffer size immediately after
     querying them.
  2. Stop counting/allocating/registering ports once MA_MAX_CHANNELS
     is exceeded and return a clear unsupported-channel result.
  3. Ensure the size calculations are checked before allocating either
     intermediary buffer.
- Status: CONFIRMED late-validation/initialization-order issue; no
  runtime out-of-bounds access was established in this pass.

C. REVIEW PASS STATUS
---------------------

- The JACK capture-period metadata correction is a verified repair
  relative to the pinned original.
- JACK dynamic symbol validation and callback registration checks are
  useful and should be retained.
- The most important remaining issues in the inspected JACK/Core Audio
  paths are unchecked allocation arithmetic and the JACK duplex resize
  callback's partial update on failure.
- Core Audio's AudioBufferList helper still needs checked arithmetic
  for allocation size, UInt32 byte-size fields and pointer offsets.
- Core Audio's explicit iOS input selection should not silently ignore
  a failed setPreferredInput request.
- The inspected Core Audio loader and AudioUnit initialization failure
  paths include useful cleanup. This does not establish that every
  listener/callback teardown race or every platform route-change path
  is correct; those require separate lifecycle review.
- No macOS/iOS build, JACK build, runtime audio test, full miniaudio build
  or Audio Engine integration test was performed.

======================================================================
END OF INITIAL APPLE / JACK BACKEND REVIEW
======================================================================


======================================================================
WEB AUDIO, DIRECTSOUND AND NULL BACKEND REVIEW — INITIAL PASS
======================================================================

Scope:
- Working file: miniaudio_batch_s1_to_s40.h
- Reviewed Web Audio AudioWorklet and ScriptProcessor paths, the DirectSound
  backend, and the Null backend's worker/event lifecycle.
- The pinned original v0.11.26 blob was checked for representative
  expressions. The unresolved patterns noted below are also present in
  the original source where explicitly stated; they are not automatically
  regressions introduced by the S1–S40 edits.
- Browser/Emscripten and Microsoft API contracts are cited by URL below.
- No browser, DirectSound hardware, Null backend runtime, or full library
  tests were performed.
- No miniaudio source code was modified.

A. WEB AUDIO BACKEND
--------------------

1. Confirmed positive design observations
- The AudioWorklet branch checks whether emscripten_create_audio_context()
  returns a zero handle.
- It waits for the asynchronous AudioWorklet thread/processor setup to
  update initResult before returning from backend initialization.
- Failure callbacks set initResult to an error and free the parameter
  object; the outer initialization path then releases the intermediary
  buffer and AudioContext.
- The AudioWorklet stack allocation is intentionally retained after
  handing it to Emscripten. Do not report this as an ordinary leak without
  considering the Emscripten API contract: the current Emscripten
  documentation says a Wasm AudioWorklet scope is initialized once per
  page lifetime and has no shutdown/uninitialization mechanism.
- The ScriptProcessor period calculator constrains its frame count to a
  power of two between 256 and 16384.
- Generic ma_device_init() validates user-supplied capture/playback
  channel counts against MA_MAX_CHANNELS before calling the backend.
  Therefore, the earlier concern that a huge user channel count alone
  could overflow the Web Audio intermediary allocation is not retained
  as a finding. The generic validation makes that scenario unsupported.

WEBAUDIO-AUDIT-001 — getUserMedia Promise failures are reported too late
- Local locations:
  AudioWorklet: lines 38920–38938
  ScriptProcessor: lines 39244–39259.
- In the AudioWorklet branch, EM_ASM_INT initializes getUserMediaResult
  to zero, calls navigator.mediaDevices.getUserMedia(), attaches then()
  and catch() handlers, and returns getUserMediaResult immediately.
- getUserMedia() returns a Promise. The then/catch handlers execute
  asynchronously after the current JavaScript stack has returned.
  Therefore, the C-side EM_ASM_INT return is zero before permission or
  device acquisition has completed. Assigning -1 inside catch() cannot
  change the already returned C value.
- The callback then proceeds to set initResult = MA_SUCCESS. A denied
  permission or unavailable microphone is therefore not reported as a
  backend initialization failure by this path; it is only logged to the
  browser console.
- In the ScriptProcessor fallback, the getUserMedia() catch handler also
  only logs an error. The C-side initialization proceeds to track the
  device and return MA_SUCCESS without receiving the asynchronous error.
- MDN documents getUserMedia() as returning a Promise which resolves to a
  MediaStream or rejects for cases such as permission denial or missing
  matching devices. It can also remain pending if the user does not make
  a permission choice.
- Required follow-up:
  1. Model microphone acquisition as an asynchronous operation with an
     explicit pending/success/failure state.
  2. Notify the C side when the Promise resolves or rejects; do not
     interpret the synchronous EM_ASM_INT return as the Promise result.
  3. Define what the public device-init contract should be while
     permission is pending. Avoid blocking forever when the user leaves
     the permission prompt unanswered.
  4. Ensure duplex/playback graph connection occurs only after successful
     capture attachment.
  5. Preserve the actual rejection reason for diagnostics.
- Status: CONFIRMED asynchronous-result handling defect.
- External reference:
  https://developer.mozilla.org/en-US/docs/Web/API/MediaDevices/getUserMedia

WEBAUDIO-AUDIT-002 — MediaStream tracks are not explicitly stopped on
                       device uninitialization
- Local locations:
  AudioWorklet uninit: lines 38664–38690
  ScriptProcessor uninit: lines 38691–38722
  AudioWorklet source attachment: lines 38920–38938
  ScriptProcessor source attachment: lines 39244–39259.
- Both capture paths obtain a MediaStream from getUserMedia() and create
  a MediaStreamAudioSourceNode from it.
- The ScriptProcessor teardown disconnects device.streamNode and closes
  the AudioContext, but it does not retain the MediaStream or call
  stop() on its tracks.
- The AudioWorklet path stores the source node on the raw JavaScript
  AudioContext object as audioContext.streamNode. However, its teardown
  retrieves the tracked device object and checks device.streamNode.
  The tracked object instead stores the raw AudioContext in
  device.webaudio. The worklet cleanup therefore looks for the source
  node in a different object from the one to which initialization
  assigned it.
- Neither branch explicitly stops the acquired MediaStream tracks.
  Closing an AudioContext releases context resources and stops its
  processing/output, but the Web Audio specification says streams
  connected to a closed context have their output ignored; that is not
  a substitute for explicitly stopping the acquired MediaStreamTrack.
- MDN documents MediaStreamTrack.stop() as the operation that tells the
  user agent the track source is no longer needed by that track.
- Required follow-up:
  1. Retain the MediaStream object in the tracked device state.
  2. Disconnect the source node using the same property path used during
     initialization.
  3. Call stop() on each acquired track during teardown.
  4. Clear the retained stream and source-node references after teardown.
  5. Make the same ownership rule apply to AudioWorklet and
     ScriptProcessor.
- Status: CONFIRMED incomplete stream ownership/teardown; whether a
  browser indicator remains active in a particular browser is runtime
  dependent and was not tested.
- External references:
  https://www.w3.org/TR/webaudio/#AudioContext
  https://developer.mozilla.org/en-US/docs/Web/API/MediaStreamTrack/stop

WEBAUDIO-AUDIT-003 — A pending getUserMedia Promise can outlive teardown
- Local locations: Promise attachment callbacks in lines 38920–38938
  and 39244–39259; backend teardown in lines 38664–38722.
- The Promise callbacks close over the AudioContext/device JavaScript
  objects. The device teardown can close or clear those objects before
  the user makes a permission choice.
- If the Promise later resolves, the callback may attempt to create or
  connect a source node against an already closed or cleared context.
  The catch handler logs the failure but does not stop the MediaStream
  that was just acquired.
- MDN explicitly notes that getUserMedia() may remain pending indefinitely
  when the user ignores the permission prompt. This means the gap between
  initiating acquisition and receiving the Promise result is not bounded
  by the API.
- Required follow-up:
  1. Add a cancellation/teardown state associated with the tracked device.
  2. When a pending Promise resolves after cancellation, stop all tracks
     immediately and do not attach the source node.
  3. When a pending Promise rejects after cancellation, discard the stale
     notification safely.
  4. Avoid dereferencing device/context state after it has been cleared.
- Status: OPEN — asynchronous teardown race; browser runtime proof and
  the eventual state-machine design are required.

B. DIRECTSOUND BACKEND
----------------------

1. Positive changes/behavior observed
- The dynamic loader resolves DirectSoundCreate, DirectSoundEnumerateA,
  DirectSoundCaptureCreate and DirectSoundCaptureEnumerateA, then rejects
  backend initialization if any required pointer is missing.
- The loader closes the DLL and clears the handle on missing symbols.
- The inspected COM creation paths initialize output pointers to NULL,
  check HRESULT values and release the DirectSound object when setting
  the cooperative level fails.
- Device uninitialization checks each COM object pointer before Release().
- Device initialization checks most creation and format HRESULTs and
  routes partial failures through ma_device_uninit__dsound().
- The capture path retrieves the actual format after creating its first
  buffer and attempts to recreate the buffer when the actual bytes-per-
  frame imply a different frame count. This is a useful format-
  reconciliation step; its size arithmetic and failure-state ownership
  still need hardening.

DIRECTSOUND-AUDIT-001 — Buffer-size calculations can overflow before
                           assignment to DWORD
- Local locations:
  capture buffer request: lines 22614–22622
  capture post-format recalculation: lines 22654–22662
  playback buffer request: lines 227xx–228xx
  repeated circular-buffer size calculations: lines 22912–23356.
- DSCBUFFERDESC.dwBufferBytes and DSBUFFERDESC.dwBufferBytes are DWORD
  fields. The current code calculates:
      periodSizeInFrames * periodCount * wf.nBlockAlign
  and:
      periodSizeInFrames * periodCount * bytesPerFrame
  using 32-bit operands before assigning the result to dwBufferBytes.
- The post-GetFormat capture recreation repeats the same narrow
  multiplication with ma_get_bytes_per_frame().
- The DirectSound data loop repeatedly recomputes the circular buffer
  byte size using:
      internalPeriodSizeInFrames * internalPeriods * bytesPerFrame
  and computes period byte counts such as:
      internalPeriodSizeInFrames * bytesPerFrame
      internalPeriodSizeInFrames * 2 * bytesPerFrame
  These expressions are also evaluated with 32-bit operands before
  assignment to DWORD variables or comparison with DWORD cursors.
- A wrapped result can produce a different buffer size from the frame
  configuration the code believes it has, and can invalidate circular
  cursor calculations.
- Required follow-up:
  1. Calculate bytes-per-frame once and reject zero.
  2. Widen before multiplying period frames, period count and bytes/frame.
  3. Check the total against UINT32_MAX before storing it in DWORD.
  4. Enforce the documented DirectSound secondary-buffer size range
     (DSBSIZE_MIN/DSBSIZE_MAX) and the capture API's representable size.
  5. Store the validated byte size once per stream and reuse it in the
     data loop instead of repeating unchecked products.
  6. Derive period byte size from the checked total and period count,
     then validate every pointer/cursor offset against the same buffer
     size.
- The same principal dwBufferBytes multiplication patterns are present
  in the pinned upstream source; these are unresolved correctness gaps
  in the working batch, not new regressions from the present edits.
- Status: CONFIRMED narrow-intermediate arithmetic gap.
- External references:
  https://learn.microsoft.com/en-us/previous-versions/windows/desktop/ee416823(v=vs.85)
  https://learn.microsoft.com/en-us/previous-versions/windows/desktop/ee416820(v=vs.85)

DIRECTSOUND-AUDIT-002 — Native channel count is not bounded before
                           channel-map conversion
- Local locations:
  capture native format assignment and map conversion: lines 22638–22648
  playback native format assignment and map conversion: approximately
  lines 227xx–228xx
  ma_channel_mask_to_channel_map__win32(): approximately lines 18022–18040.
- After GetFormat(), the code assigns the driver's pActualFormat->nChannels
  to the descriptor and immediately calls
  ma_channel_mask_to_channel_map__win32().
- The descriptor's channelMap has a fixed MA_MAX_CHANNELS capacity.
  When the native channel mask is zero, the helper calls
  ma_channel_map_init_standard() with channelMapCap set equal to the
  untrusted channel count, rather than the actual destination capacity.
  A driver-reported channel count greater than MA_MAX_CHANNELS can
  therefore write beyond the descriptor's channelMap array before the
  later generic ma_device_post_init() validation runs.
- With a nonzero mask, the helper iterates at most 32 mask bits, but the
  descriptor's channel count still needs an early supported-range check.
- Required follow-up:
  1. Validate native format, nonzero sample rate and
     1 <= nChannels <= MA_MAX_CHANNELS immediately after GetFormat().
  2. Pass ma_countof(pDescriptor->channelMap) as the actual map capacity.
  3. Reject unsupported native channel counts before any channel-map
     conversion or use of the descriptor.
- Status: CONFIRMED validation-order/memory-boundary defect if a backend
  returns a channel count beyond the library's fixed channel-map capacity.
  The exact hardware trigger was not tested.

DIRECTSOUND-AUDIT-003 — WAVEFORMATEX average-byte-rate multiplication
                           needs a representability check
- Local locations:
  ma_config_to_WAVEFORMATEXTENSIBLE(): lines 22495–22545
  capture format setup: approximately line 22608
  playback native/fallback format setup: approximately lines 227xx–228xx.
- nAvgBytesPerSec is a DWORD field. The code calculates
  nBlockAlign * nSamplesPerSec without checking whether the product fits
  in DWORD.
- nBlockAlign is normally small because the public channel count is
  bounded, but sampleRate is a ma_uint32 and is not bounded by the
  early generic config checks. Very large sample rates can wrap
  nAvgBytesPerSec before the WAVEFORMATEX is passed to DirectSound.
- Required follow-up: validate nBlockAlign > 0 and
  nSamplesPerSec <= UINT32_MAX / nBlockAlign before assigning
  nAvgBytesPerSec. Apply the same rule to fallback/native format values.
- Status: CONFIRMED field-width validation gap for extreme sample-rate
  inputs.

DIRECTSOUND-AUDIT-004 — Lost playback buffers are not restored
- Local locations: playback Lock/error paths around lines 23027 and
  23266; backend has a Restore wrapper around line 21882.
- The backend defines a wrapper for IDirectSoundBuffer::Restore(), but
  the inspected data-loop paths do not call it when Lock/Play reports
  DSERR_BUFFERLOST. Failures are converted to a generic miniaudio result
  and the data loop returns/fails instead of restoring the buffer and
  repopulating valid audio data.
- Microsoft documents DSERR_BUFFERLOST as a possible Lock/Play result
  and documents Restore() as the method for restoring lost buffer memory;
  restored memory contents must be written again.
- Required follow-up: decide whether the backend should attempt Restore()
  for recoverable lost-buffer errors, then rewrite the required silence/
  audio region before resuming. Do not blindly retry if Restore itself
  fails due to focus/cooperative-level constraints.
- Status: OPEN — recovery policy and restart sequence need design.
- External reference:
  https://learn.microsoft.com/en-us/previous-versions/windows/desktop/ee418075(v=vs.85)

DIRECTSOUND-AUDIT-005 — Some playback cursor HRESULT failures are ignored
- Local locations:
  playback-only GetCurrentPosition(): approximately lines 23194–23197
  duplex inner playback loop: approximately lines 22968–22970
  conversion-error Unlock cleanup: approximately line 23062.
- In the playback-only branch, a failed GetCurrentPosition() executes
  break from the switch, not from the surrounding while loop, and leaves
  result as MA_SUCCESS. The outer loop can immediately retry the same
  failing operation without a delay or error propagation.
- In the duplex inner loop, a failed playback GetCurrentPosition()
  breaks only the inner loop; the capture processing path can continue
  without explicitly recording the failure.
- If the data converter fails after a playback buffer has been locked,
  the cleanup Unlock() call's HRESULT is ignored.
- Required follow-up:
  1. Preserve and propagate the relevant HRESULT (or use a bounded retry
     policy for explicitly transient results).
  2. Prevent a tight loop on persistent GetCurrentPosition failure.
  3. Check/log the Unlock result on the conversion-error cleanup path
     without overwriting the primary conversion error.
- Status: CONFIRMED error-path handling gaps in the inspected code.

C. NULL BACKEND
----------------

1. Intended worker design
- A dedicated thread waits for an operation event. Start/suspend/kill
  requests are sent through a single-slot semaphore/event protocol, and
  the worker signals an operation-completion event and releases the slot.
- This design can work when all synchronization operations succeed.
  The issues below concern failed initialization and failed primitive
  operations.

NULL-AUDIT-001 — Partial initialization leaks events/semaphore on failure
- Local locations: ma_device_init__null(), lines 17594–17612.
- The backend initializes operationEvent, then operationCompletionEvent,
  then operationSemaphore, then the worker thread.
- If operationCompletionEvent initialization fails, the already
  initialized operationEvent is not uninitialized.
- If semaphore initialization fails, both events remain initialized.
- If thread creation fails, both events and the semaphore remain
  initialized.
- The generic ma_device_init() path that handles a failed onDeviceInit()
  only uninitializes the generic device events/mutex. It does not call
  the backend's onDeviceUninit() callback. The Null backend therefore
  must clean up its own partially initialized objects before returning
  failure.
- Required follow-up: track which Null objects were initialized and
  unwind them in reverse order on every failure path. Do not call
  ma_device_uninit__null() unless the worker thread was successfully
  created and can receive a kill operation.
- Status: CONFIRMED partial-initialization resource leak.

NULL-AUDIT-002 — Operation failures are discarded by start/stop/uninit
- Local locations:
  ma_device_do_operation__null(): lines 17426–17462
  ma_device_uninit__null(): lines 17535–17550
  ma_device_start__null(): lines 17617–17624
  ma_device_stop__null(): lines 17627–17634.
- ma_device_do_operation__null() waits on operationSemaphore, writes
  the operation field, signals operationEvent and waits for the
  completion event.
- If operationEvent signaling fails after the semaphore wait succeeds,
  the function returns MA_ERROR without releasing the semaphore slot.
  Subsequent operations can then remain blocked waiting for the slot.
- ma_device_start__null() and ma_device_stop__null() ignore the return
  from ma_device_do_operation__null(), update isStarted as though the
  operation succeeded, and return MA_SUCCESS.
- ma_device_uninit__null() also ignores the result of the KILL operation
  and proceeds to ma_thread_wait(). If the kill request was not delivered,
  the worker may remain blocked waiting for operationEvent while the
  caller waits for the worker to exit.
- Required follow-up:
  1. Propagate start/stop operation failures instead of always returning
     MA_SUCCESS.
  2. Repair the operation-slot protocol on signal failure without
     introducing a race with a worker that may already have observed
     the event.
  3. Make uninitialization handle a failed KILL signal without blindly
     waiting forever or destroying synchronization objects while the
     worker may still use them.
  4. Check and preserve the result from ma_thread_wait().
- Status: CONFIRMED error-propagation/worker-lifecycle defect on
  synchronization failure paths.

NULL-AUDIT-003 — Capture read byte offsets use 32-bit multiplication
- Local location: ma_device_read__null(), lines 17724–17769.
- The code calculates:
      totalPCMFramesProcessed * bpf
      framesToProcess * bpf
  where all operands are ma_uint32. The products are evaluated in
  ma_uint32 before being passed to ma_offset_ptr() or MA_ZERO_MEMORY().
- This can wrap even on 64-bit targets because the intermediate type
  is still ma_uint32. A large public frameCount can therefore zero the
  wrong byte range or compute an incorrect destination offset.
- Required follow-up:
  1. Validate bpf > 0.
  2. Widen the products before multiplication.
  3. Check frameCount <= SIZE_MAX / bpf before calculating the total
     byte range, especially on 32-bit platforms.
  4. Use size_t for both the destination offset and zeroing byte count.
- Status: CONFIRMED narrow-intermediate pointer/length arithmetic gap.

NULL-AUDIT-004 — Worker thread ignores operationEvent wait failure
- Local location: ma_device_thread__null(), approximately lines
  17366–17423.
- The worker ignores the return value of ma_event_wait() and reads
  pDevice->null_device.operation regardless. If the wait fails, the
  worker can interpret a stale operation value as a new request or
  loop without a valid signal.
- Required follow-up: check the wait result and use a defined worker
  shutdown/error strategy that cannot race with destruction of the
  event or device object.
- Status: OPEN — primitive failure handling needs a deliberate policy.

D. REVIEW CORRECTIONS AND SCOPE
-------------------------------

- The generic device initializer rejects user-provided channel counts
  greater than MA_MAX_CHANNELS before calling any backend. The Web Audio
  allocation/cast concern based solely on a huge caller channel count
  is therefore removed from this issue ledger.
- Driver-returned format metadata is a separate boundary: DirectSound
  receives its native channel count after backend setup and must validate
  it before writing into the fixed-size descriptor channel map.
- The Web Audio stack allocation retained for the AudioWorklet is
  intentional under the Emscripten API's page-lifetime worklet-scope
  model; it must not be "fixed" by freeing the stack while the worklet may
  still reference it.
- The DirectSound dwBufferBytes products and Null initialization sequence
  checked above are also present in the pinned upstream source. They are
  unresolved issues in the current working batch, not regressions proven
  to have been introduced by the current edits.
- No browser, DirectSound, Null runtime, complete miniaudio build or
  Audio Engine integration test was performed.

======================================================================
END OF WEB AUDIO / DIRECTSOUND / NULL BACKEND REVIEW
======================================================================


======================================================================
DSP / CHANNEL CONVERSION / RING BUFFER REVIEW — INITIAL PASS
======================================================================

Scope:
- Working file: miniaudio_batch_s1_to_s40.h
- Reviewed the main DSP helpers from S31–S35, channel conversion and
  data conversion code from S36–S37, channel-map and ring-buffer helpers
  from S38–S39, and audio-buffer helpers from S40 where they intersect
  the inspected arithmetic and ownership issues.
- Compared the important findings below with the pinned v0.11.26 source.
  Where a defect is present in the original as well, it is explicitly
  described as an unresolved upstream issue rather than a regression in
  this working batch.
- No full library build, DSP numerical comparison, fuzzing or runtime
  audio test was performed.
- No miniaudio source code was modified.

A. POSITIVE CHANGES CONFIRMED
-----------------------------

1. ma_pcm_rb_init_ex() now checks its initial byte calculations
- Local location: approximately lines 56160–56203.
- Before multiplying subbufferSizeInFrames or subbufferStrideInFrames
  by bytes-per-frame, the batch checks:
      frames <= MA_SIZE_MAX / bytesPerFrame
- It rejects bytes-per-frame equal to zero before calculating sizes.
- This is a correct representability check for the initial subbuffer
  and stride byte counts. The original code did not contain these
  division-based guards.
- Important boundary: this does not protect later acquire/commit/seek
  operations on an already initialized PCM ring buffer (see
  CORE-AUDIT-002).

2. ma_delay_init() now checks its allocation byte count
- Local location: approximately lines 47685–47722.
- The batch widens delayInFrames * bytesPerFrame to ma_uint64 and checks
  for zero bytes-per-frame, multiplication consistency and SIZE_MAX.
- This is an improvement over the original, whose allocation expression
  multiplied in ma_uint32 before converting to size_t.
- Remaining input/index validation is recorded below.

3. ma_biquad_clear_cache() resets all channels
- Local location: approximately line 44517.
- The batch clears pR1 and pR2 for every configured channel. The original
  only cleared the first element of each state array.
- This is a correct multichannel-state reset fix.

4. Gainer zero-duration smoothing
- Local location: ma_gainer_calculate_current_gain(), approximately
  lines 48000–48015.
- The batch returns the target gain directly when smoothTimeInFrames is
  zero, avoiding division by zero in the interpolation calculation.
- Assessment: correct zero-duration handling.

5. Resampler rate-change arithmetic
- Local location: ma_linear_resampler_adjust_timer_for_new_rate(),
  approximately lines 50420–50445.
- The batch returns safely when the old/new/configured output rate is
  zero and uses ma_uint64 intermediates for the fractional conversion.
- The inspected operations preserve the old/new rate divisions and
  modulus with explicit nonzero checks.
- Assessment: meaningful arithmetic hardening; the full numerical
  range and resampler output equivalence still need later testing.

6. Fader frame-count clamp
- Local location: ma_fader_process_pcm_frames(), approximately
  lines 48660–48770.
- The batch bounds frameCount to the remaining UINT_MAX cursor range
  before using the 32-bit interpolation cursor.
- This is a sensible protection against cursor overflow in the current
  interpolation design. The code explicitly documents the 32-bit limit.
- Portability note: the use of UINT_MAX assumes the supported ABI has
  at least 32-bit unsigned int; confirm this as part of the eventual
  compiler/platform matrix.

B. ISSUES REQUIRING CORRECTION
------------------------------

CORE-AUDIT-001 — ma_delay sample index can overflow ma_uint32
- Local location: ma_delay_process_pcm_frames(), approximately
  lines 47739–47764.
- The batch computes:
      ma_uint32 iBuffer =
          (pDelay->cursor * pDelay->config.channels) + iChannel;
- Both operands in the multiplication are ma_uint32, and the sum is
  also stored in ma_uint32.
- ma_delay_init() can allocate a buffer whose total number of float
  elements exceeds UINT32_MAX on a 64-bit platform, because it checks
  the byte count against SIZE_MAX rather than restricting the total
  sample-element count to UINT32_MAX.
- In that valid large-allocation case, cursor * channels can wrap even
  though the allocation itself succeeded. The subsequent read/write
  indexes a different element than the current frame/channel location.
- The same index expression exists in the pinned original source.
  The batch improves allocation arithmetic but does not repair this
  indexing width.
- Required follow-up:
  1. Validate channels against MA_MAX_CHANNELS before calling
     ma_get_bytes_per_frame().
  2. Calculate the sample index as size_t (or another type proven wide
     enough for the allocation) before multiplying cursor by channels.
  3. Confirm the maximum element count fits SIZE_MAX / sizeof(float).
  4. Preserve pDelay->cursor as a frame cursor; only widen the derived
     sample-array index.
- Status: CONFIRMED narrow-index arithmetic gap, particularly relevant
  to large delay buffers on 64-bit systems.

CORE-AUDIT-002 — PCM ring buffer wrappers still contain unchecked
                    frame-to-byte conversions
- Local locations:
  ma_pcm_rb_acquire_read(): lines 56228–56251
  ma_pcm_rb_commit_read(): lines 56254–56261
  ma_pcm_rb_acquire_write(): lines 56263–56286
  ma_pcm_rb_commit_write(): lines 56289–56296
  ma_pcm_rb_seek_read(): lines 56298–56305
  ma_pcm_rb_seek_write(): lines 56307–56314.
- The initial ma_pcm_rb_init_ex() multiplication is now guarded, but the
  six public operations still have separate requirements.
- acquire_read/acquire_write:
  - The batch checks bytes-per-frame != 0.
  - It converts the requested frame count to size_t before multiplying.
  - On a 32-bit size_t target, the size_t multiplication can still wrap
    unless the code checks:
        frameCount <= SIZE_MAX / bytesPerFrame
- commit_read/commit_write/seek_read/seek_write:
  - The product is still calculated as ma_uint32 * ma_uint32 before it
    is passed to the ring-buffer helper, even on 64-bit systems.
  - It can therefore wrap before the callee receives the byte count.
- Required follow-up:
  1. Keep the bpf == 0 check in all six paths.
  2. Use frameCount <= SIZE_MAX / bpf before each size_t multiplication.
  3. Convert the frame count to size_t before multiplying in every
     commit/seek function.
  4. Keep the API's existing MA_INVALID_ARGS/MA_OUT_OF_MEMORY/MA_TOO_BIG
     conventions consistent, and ensure an oversized request is rejected
     rather than silently committed or sought by a smaller byte count.
  5. Add targeted boundary tests later for 32-bit size_t and for products
     that cross UINT32_MAX on 64-bit.
- Status: CONFIRMED incomplete arithmetic hardening.

CORE-AUDIT-003 — ma_delay_init() and ma_pcm_rb_init_ex() do not enforce
                    the configured maximum channel count
- Local locations:
  ma_delay_init(): lines 47685–47722
  ma_pcm_rb_init_ex(): lines 56160–56203.
- Both functions reject channels == 0 and check whether the returned
  bytes-per-frame is zero.
- Neither function explicitly rejects channels > MA_MAX_CHANNELS before
  calling ma_get_bytes_per_frame().
- ma_get_bytes_per_frame() returns ma_uint32. With a channel count
  outside the library's declared supported range, its internal
  bytes-per-sample * channels calculation can wrap to a nonzero value;
  checking only bpf == 0 does not prove the computed frame size is valid.
- The default MA_MAX_CHANNELS value is 254, and the header explicitly
  reserves the 255 channel index as MA_CHANNEL_INDEX_NULL. Builds can
  override MA_MAX_CHANNELS within the documented range.
- Required follow-up: reject channels > MA_MAX_CHANNELS before deriving
  bytes-per-frame in both APIs. Apply the same rule to other public
  helpers that accept a channel count and use it to size or index arrays.
- Status: CONFIRMED missing configured-range validation in these two
  initialization paths.

CORE-AUDIT-004 — DSP heap-layout calculations do not guard size_t
                    multiplication/addition/alignment overflow
- Local examples:
  ma_biquad_get_heap_layout(): approximately lines 44360–44375
  ma_gainer_get_heap_layout(): approximately lines 47870–47900
  ma_spatializer_listener_get_heap_layout(): approximately
  lines 49120–49155
  ma_spatializer_get_heap_layout(): approximately lines 49469–49530
  ma_channel_converter_get_heap_layout(): approximately
  lines 52609–52670
  ma_linear_resampler_get_heap_layout(): approximately
  lines 50590–50665.
- These helpers use size_t for the final heap size, which is appropriate,
  but calculate terms such as:
      sizeof(element) * channels
      sizeof(float) * channelsIn * channelsOut
  and add the results to sizeInBytes without checking multiplication
  or addition overflow.
- The alignment helper itself is:
      #define ma_align(x, a) (((x) + ((a)-1)) & ~((a)-1))
  Its addition can also wrap if x is already close to SIZE_MAX.
- Some of the configs only require channel counts to be nonzero; they do
  not first constrain the count to MA_MAX_CHANNELS. A wrapped size can
  therefore produce an undersized heap, after which the init loop writes
  per-channel arrays or a channel-weight matrix using the untruncated
  counts.
- The most significant matrix allocation is the channel-converter weight
  table, whose size is proportional to channelsIn * channelsOut.
- Required follow-up:
  1. Use shared checked-size helpers for multiply, add and alignment.
  2. Validate supported channel ranges where the relevant API is meant
     to honor MA_MAX_CHANNELS.
  3. For APIs intentionally supporting larger channel counts, retain that
     flexibility but reject any heap layout that cannot be represented
     in size_t.
  4. Check every offset and cumulative size before calling ma_align()
     or adding it to the heap size.
  5. Add preallocated-heap capacity documentation/validation where the
     public API cannot know the caller's actual allocation size.
- Comparison note: the inspected expressions are present in the pinned
  original. This is an unresolved hardening issue in the current batch,
  not a regression shown to have been introduced by these edits.
- Status: CONFIRMED checked-arithmetic gap; practical trigger is
  configuration- and architecture-dependent (especially 32-bit size_t).

C. DSP NUMERICAL VALIDATION NOTES
---------------------------------

1. LPF2 and HPF2 Q validation
- LPF2 local locations: approximately lines 44988–45002, 45016–45030,
  and 45073–45090.
- HPF2 local locations: approximately lines 45886–45900, 45914–45928,
  and 45971–45988.
- The batch rejects q == 0 in get_heap_size/init/reinit validation.
  Negative Q and NaN pass that test.
- BPF2 and the other inspected second-order filters use !(q > 0),
  which rejects both negative values and NaN.
- Required follow-up: make LPF2 and HPF2 use the same positive-Q
  predicate across get_heap_size, init and reinit. Then review all
  filter frequency and coefficient inputs for finite values separately.
- Status: CONFIRMED validation inconsistency (also recorded as
  BATCH-AUDIT-004).

2. Shelf-filter square-root clamping
- The batch clamps a negative sqrt argument to zero in both low-shelf
  and high-shelf coefficient paths.
- This prevents sqrt() from receiving a negative value in that branch.
  It does not prove that every invalid gain/slope/frequency combination
  should be normalized this way instead of rejected.
- Status: OPEN — requires a formula/domain review and numerical tests;
  do not treat the clamp alone as proof of valid filter coefficients.

D. REVIEW CORRECTIONS AND BOUNDARIES
------------------------------------

- ma_pcm_rb_init_ex() already has a good initial multiplication check in
  the batch. The remaining problem is in later acquire/commit/seek APIs,
  not in that initial size calculation.
- ma_delay_init() now improves the original allocation check, but
  ma_delay_process_pcm_frames() retains the original ma_uint32 sample
  index expression. Allocation-width and indexing-width are separate
  requirements.
- The ring-buffer and delay findings above are not a claim that all
  PCM ring-buffer operations fail in ordinary small audio buffers.
  They concern representability at the API boundary and must be tested
  with targeted edge conditions.
- The resampler timer change uses wider intermediates and zero-rate
  guards. No numerical regression was established by static inspection.
- The fader cursor clamp is reasonable for its documented 32-bit
  interpolation design. The remaining UINT_MAX portability assumption
  should be addressed in the compiler/ABI matrix, not confused with a
  confirmed runtime defect.
- No complete DSP numerical comparison, filter sweep, sanitizer test,
  fuzz test, 32-bit build, full miniaudio build or Audio Engine test
  was performed.

======================================================================
END OF INITIAL DSP / CHANNEL CONVERSION / RING BUFFER REVIEW
======================================================================


======================================================================
REPAIR LOG — FIRST LOCAL SOURCE CORRECTION
======================================================================

REPAIR-001 — Make the MA_SIZE_MAX width branch preprocessor-safe
----------------------------------------------------------------

Problem:
- The 64-bit MA_SIZE_MAX fallback expands to MA_UINT64_MAX.
- MA_UINT64_MAX is a typed C expression containing casts to ma_uint64.
- The implementation later compared MA_SIZE_MAX inside #if directives:
      #if MA_SIZE_MAX > 0xFFFFFFFF
- C preprocessor expressions cannot parse a cast to a typedef name.
  The fallback therefore failed before C compilation when SIZE_MAX was
  not defined and the target used the 64-bit fallback.

Change made in the independent working copy:
- Added:
      #if MA_SIZEOF_PTR == 8
          #define MA_SIZE_MAX_IS_64BIT 1
      #else
          #define MA_SIZE_MAX_IS_64BIT 0
      #endif
- Replaced both:
      #if MA_SIZE_MAX > 0xFFFFFFFF
  with:
      #if MA_SIZE_MAX_IS_64BIT
- Kept the MA_SIZE_MAX definition itself unchanged. It remains available
  as the correctly typed C expression for ordinary C calculations.
- No behavior in the copy/zero loops was changed; only the compile-time
  selection of the 32-bit versus 64-bit path was separated from the
  typed size-maximum expression.

Files:
- Input batch: miniaudio_batch_s1_to_s40.h
- Independent corrected copy:
  miniaudio_batch_s1_to_s40_fixed_v1.h
- Minimal diff:
  miniaudio_batch_s1_to_s40_fixed_v1.diff
- Working-copy paths at review time:
  /mnt/data/miniaudio_batch_s1_to_s40_fixed_v1.h
  /mnt/data/miniaudio_batch_s1_to_s40_fixed_v1.diff

Validation performed:
1. C23 syntax pass with normal <stdint.h>/SIZE_MAX path:
      gcc -std=c23 -fsyntax-only -Wall -Wextra -Wpedantic
           probe_miniaudio_size_c23_impl.c
   Result: exit code 0.
2. C23 syntax pass with MA_NO_STDINT, forcing the 64-bit fallback:
      gcc -std=c23 -fsyntax-only -Wall -Wextra -Wpedantic
           probe_miniaudio_size_fallback_impl.c
   Result: exit code 0.
3. Both probes defined MINIAUDIO_IMPLEMENTATION, so the implementation
   section containing ma_copy_memory_64() and ma_zero_memory_64() was
   preprocessed and parsed.
4. Both commands emitted warnings about static Resource Manager job
   functions whose definitions are located in later source sections
   intentionally absent from this partial S1–S40 batch. These warnings
   are expected for this partial assembled file and do not indicate a
   failure of REPAIR-001.
5. No full link, complete-library build, backend test or Audio Engine
   runtime test was performed.

Portability note:
- MA_SIZE_MAX_IS_64BIT follows the existing MA_SIZEOF_PTR architecture
  classification. The supported compiler/ABI matrix should confirm the
  existing assumption that size_t width follows pointer width on every
  supported target.

Status:
- Implemented in the independent corrected working copy.
- Not merged into the uploaded source file or any GitHub source branch.
- README repair record appended separately.
- This is a local working-copy correction, not a release-ready library.

======================================================================
REPAIR PRIORITY REGISTER — S1–S40
======================================================================

The priority order below is a review-based implementation order. It is
not a claim that every issue has the same trigger probability. Confirmed
memory-safety/lifecycle defects take precedence over extreme-input
hardening and numerical polish.

P0 — Memory ownership and direct bounds safety
-----------------------------------------------

1. DIRECTSOUND-AUDIT-002
   Validate the native channel count and channel-map destination capacity
   immediately after GetFormat(), before the driver-reported count can
   be used to populate the fixed descriptor channel map.

2. WINDOWS-AUDIT-002
   Repair WinMM teardown so queued/prepared capture and playback headers
   are returned, unprepared and safely closed before their backing memory
   and events are released.

3. CORE-AUDIT-001 / CORE-AUDIT-002 / CORE-AUDIT-003
   Repair the ma_delay size/index arithmetic and complete checked PCM
   ring-buffer frame-to-byte conversion. Addressed in REPAIR-001 through
   REPAIR-003.

4. ANDROID-AUDIT-001, APPLE-AUDIT-001, JACK-AUDIT-001,
   LINUX-AUDIT-001/002, LINUX-AUDIT-003, POSIX-AUDIT-001/002/003/004,
   WINDOWS-AUDIT-001/004, DIRECTSOUND-AUDIT-001/003
   Apply checked arithmetic before the relevant allocation, byte-size
   field assignment, pointer offset or native API call. Respect each
   native API's narrower field limit (DWORD, SLuint32, PulseAudio uint32,
   ALSA frame type, ssize_t, etc.).

P1 — Partial initialization and asynchronous resource lifetime
--------------------------------------------------------------

1. NULL-AUDIT-001/002/004
   Make partial event/semaphore/thread initialization unwind safely and
   propagate synchronization failures without leaking resources or
   waiting forever for a worker that was never signalled to exit.

2. WEBAUDIO-AUDIT-001/002/003
   Introduce an explicit asynchronous microphone acquisition state,
   retain the MediaStream, stop tracks during teardown, and handle a
   Promise that resolves after cancellation.

3. JACK-AUDIT-002
   Allocate both duplex replacement buffers before committing either
   buffer or period-size field.

4. ANDROID-AUDIT-003
   Prove AAudio callback lifetime against stream close before changing
   the pending-reroute protocol.

5. WINDOWS-OPEN-006
   Design deferred WASAPI COM teardown/reinitialization for routing
   changes. Do not call IAudioClient::Release() directly from the
   callback while the documented deadlock concern remains unresolved.

P2 — Error propagation and recoverable backend states
------------------------------------------------------

1. WINDOWS-AUDIT-003 and WINDOWS-AUDIT-005
   Check WinMM PrepareHeader results and WASAPI SetEventHandle/
   GetBufferSize HRESULT values.

2. DIRECTSOUND-AUDIT-004/005
   Define recovery for DSERR_BUFFERLOST, propagate cursor failures and
   check cleanup Unlock results without masking the primary error.

3. NULL-AUDIT-002 and the backend queue/wait findings
   Preserve actual operation and native API failures rather than
   returning success after a failed primitive operation.

4. APPLE-AUDIT-003
   Respect the result of AVAudioSession setPreferredInput:error:.

P3 — DSP numerical validity, ABI and portability consistency
-------------------------------------------------------------

1. BATCH-AUDIT-004 / DSP filter note
   Make LPF2/HPF2 Q validation consistent with BPF2 and the other
   second-order filters; then conduct coefficient-domain review.

2. CORE-AUDIT-004
   Add checked multiplication/addition/alignment in DSP heap-layout
   functions, with supported channel-count rules made explicit.

3. BATCH-AUDIT-008
   Complete the MA_CPU_PAUSE compiler/architecture guard matrix.

4. Atomic fields and platform structures
   Verify size, alignment and source/ABI compatibility on all supported
   compiler targets before treating public structure changes as stable.

Suggested repair workflow:
- Keep one logical defect or one tightly coupled function family per
  patch/commit.
- Compare the corrected code against both the uploaded working batch and
  the pinned upstream source.
- Update this README with exact location, cause, correction, compatibility
  impact and validation result.
- Use isolated compile/preprocessor checks and targeted unit tests as
  appropriate. Do not run full Audio Engine tests before the agreed 1.0v
  milestone.
- After the current S1–S40 batch is repaired and reviewed, move to the
  remaining source chunks, then perform the final assembly and full
  cross-section consistency review.

======================================================================
END OF REPAIR-001 AND PRIORITY REGISTER
======================================================================


======================================================================
REPAIR LOG — CORE-AUDIT-002: PCM RING-BUFFER FRAME/BYTE CONVERSION
======================================================================

REPAIR-002 — Centralize checked frame-to-byte conversion for PCM RB
-------------------------------------------------------------------

Problem:
- The PCM ring-buffer public API accepts frame counts as ma_uint32.
- The underlying generic ring buffer API accepts byte counts as size_t.
- acquire_read/acquire_write converted frame counts to bytes using
  size_t, but did not first check whether the multiplication fit size_t.
  On 32-bit size_t this could wrap before the generic ring-buffer API
  received it.
- commit_read/commit_write/seek_read/seek_write multiplied ma_uint32
  frame counts by ma_uint32 bytes-per-frame. This multiplication could
  overflow in ma_uint32 even on 64-bit systems, before the resulting
  value reached the size_t-based generic ring-buffer function.
- The generic ring buffer encodes its byte offset and loop flag in a
  ma_uint32. Its initialized subbuffer is limited to approximately 2 GB.
  Its commit/seek functions validate the requested byte count against
  the current subbuffer boundary, but they cannot detect a product that
  already wrapped to a smaller byte count in the PCM wrapper.

Change made in the independent working copy:
- Added the internal helper:
      ma_pcm_rb_get_size_in_bytes()
- The helper:
  1. Rejects null ring-buffer/output pointers.
  2. Retrieves bytes-per-frame and rejects zero.
  3. Converts the frame count to size_t and verifies that the value
     survived the conversion.
  4. Checks frameCount <= SIZE_MAX / bytesPerFrame using
     (size_t)-1, avoiding a narrow intermediate multiplication.
  5. Returns MA_TOO_BIG if the frame count cannot be represented or
     the multiplication would overflow size_t.
  6. Writes the output byte count only after all checks succeed.
- All six PCM ring-buffer operations now call this helper before
  forwarding the byte count to the generic ma_rb_* API:
      ma_pcm_rb_acquire_read()
      ma_pcm_rb_commit_read()
      ma_pcm_rb_acquire_write()
      ma_pcm_rb_commit_write()
      ma_pcm_rb_seek_read()
      ma_pcm_rb_seek_write()
- The acquire functions retain the generic ring-buffer behavior: valid
  oversized requests are clamped to currently available bytes and then
  converted back to frames. On an unrepresentable request, the wrapper
  returns before calling the generic ring buffer or changing the
  caller's frame-count value.
- The commit/seek functions pass the full checked size_t byte count to
  ma_rb_*. If the product is representable but exceeds the ring's actual
  capacity/current boundary, the generic ring-buffer API returns its
  existing MA_INVALID_ARGS result. Thus arithmetic overflow and
  insufficient ring capacity remain distinct outcomes.
- No public function signature, structure layout, public ABI field or
  ring-buffer capacity rule was changed.

Files:
- Input batch: miniaudio_batch_s1_to_s40.h
- Previous corrected working copy:
  miniaudio_batch_s1_to_s40_fixed_v1.h
- New corrected working copy:
  miniaudio_batch_s1_to_s40_fixed_v2.h
- Incremental diff from v1 to v2:
  miniaudio_batch_s1_to_s40_fixed_v2.diff
- Full diff from the original uploaded batch through repairs 001 and 002:
  miniaudio_batch_s1_to_s40_fixed_v2_full.diff
- Reproducible x86_64 runtime test source:
  miniaudio_pcm_rb_repair_002_test.c
- Working-copy paths at review time:
  /mnt/data/miniaudio_batch_s1_to_s40_fixed_v2.h
  /mnt/data/miniaudio_batch_s1_to_s40_fixed_v2.diff
  /mnt/data/miniaudio_batch_s1_to_s40_fixed_v2_full.diff

Relevant locations in fixed_v2:
- Shared conversion helper: approximately line 56169.
- ma_pcm_rb_acquire_read(): approximately line 56264.
- ma_pcm_rb_commit_read(): approximately line 56287.
- ma_pcm_rb_acquire_write(): approximately line 56304.
- ma_pcm_rb_commit_write(): approximately line 56327.
- ma_pcm_rb_seek_read(): approximately line 56344.
- ma_pcm_rb_seek_write(): approximately line 56361.

Validation performed:
1. Actual x86_64 miniaudio partial-implementation test:
   - Compiled the S1–S40 partial implementation with
     MINIAUDIO_IMPLEMENTATION, MA_NO_DECODING, MA_NO_RESOURCE_MANAGER
     and MA_NO_ENGINE, using function/data sections and linker garbage
     collection to avoid linking intentionally omitted later modules.
   - Created an actual f32 stereo, 8-frame PCM ring buffer (64 bytes).
   - Exercised normal acquire_write, commit_write, acquire_read and
     commit_read operations.
   - Exercised both seek functions with normal offsets.
   - Sent a request of 0x20000008 frames to commit/seek. With 8 bytes
     per frame the mathematical product is 0x100000040 bytes, but a
     32-bit multiplication wraps to 0x40 (64) bytes.
   - Confirmed that fixed_v2 does not accept the wrapped 64-byte
     commit/seek request. The ring buffer rejects the real, much larger
     byte count with MA_INVALID_ARGS.
   - Confirmed that oversized but representable acquire requests are
     clamped by the generic ring buffer to the actual 8-frame capacity.
   - Compiler command used C23 plus -Wall -Wextra -Wpedantic,
     -Wconversion and -Wsign-conversion.
   - Result: build succeeded; test process exit code 0.

2. Baseline comparison against fixed_v1:
   - Rebuilt the same runtime test against fixed_v1.
   - The baseline returned success for the crafted commit_write request
     because its ma_uint32 product wrapped to exactly the 64-byte ring
     capacity.
   - The test stopped at the expected failure point with exit code 6.
   - This demonstrates that REPAIR-002 closes a real narrow-intermediate
     arithmetic bug, not just a hypothetical 32-bit size_t case.

3. 32-bit compiler/link validation:
   - Extracted the exact helper and six wrapper function bodies from
     fixed_v2 into a freestanding 32-bit harness. The generic ma_rb
     endpoints were stubbed only for this narrow arithmetic check.
   - Compiled and linked with:
       gcc -m32 -std=c23 -ffreestanding -nostdlib -fno-pie -no-pie
           -O0 -Wall -Wextra -Wpedantic -Wconversion
           -Wsign-conversion -Werror
   - Result: compile and link passed with warnings treated as errors.
   - Runtime limitation: the environment could not execute the resulting
     i386 binary and returned an Exec format error. Therefore no 32-bit
     runtime result is claimed. The 32-bit helper/wrapper code was
     compiled and linked, but runtime behavior still needs validation
     on an executable 32-bit environment or emulator.

4. No complete miniaudio build, Audio Engine build, backend runtime test,
   sanitizer run or Audio Engine integration/runtime test was performed.

Status:
- Implemented in the independent fixed_v2 working copy.
- Runtime-tested against the actual partial implementation on x86_64.
- The crafted baseline comparison confirmed the original wrap behavior.
- 32-bit compile/link passed; 32-bit execution remains unverified here.
- Not merged into the uploaded source file or any GitHub source branch.
- README repair record appended separately.

Remaining follow-up:
- CORE-AUDIT-003 was addressed by REPAIR-003. ma_pcm_rb_init_ex()
  now calculates bytes-per-frame in ma_uint64 and rejects only values
  that cannot fit its ma_uint32 BPF representation. ma_delay_init()
  calculates its f32 bytes-per-frame in ma_uint64, checks the complete
  allocation size against overflow and MA_SIZE_MAX, and clears exactly
  that validated byte count. ma_delay_process_pcm_frames() now uses
  size_t for its per-frame sample index.
- REPAIR-003 intentionally does not impose MA_MAX_CHANNELS on these
  dynamic-channel APIs. The v0.11.0 change history explicitly removes
  MA_MAX_CHANNELS dependencies from filters and data conversion; the
  channel-map initializer also respects its caller-provided capacity.
- A broader review of ma_get_bytes_per_frame() call sites remains
  separate: the inline helper itself still multiplies in ma_uint32, so
  other public APIs using it with unvalidated extreme channel counts
  need targeted review before changing the helper globally.
- CORE-AUDIT-004 remains open: the other DSP heap-layout functions need
  checked multiply/add/alignment operations.

======================================================================
END OF REPAIR-002
======================================================================



======================================================================
REPAIR LOG — CORE-AUDIT-003: SAFE CHANNEL-SIZE ARITHMETIC
======================================================================

REPAIR-003 — Preserve dynamic channel counts while preventing BPF wrap
----------------------------------------------------------------------

Source comparison:
- Pinned upstream: mackron/miniaudio, commit
  877ea4a7c2601c7b0f2a44e83dfac42e6470fea6.
- Upstream miniaudio.h blob SHA:
  b8f61372d97c88b54b97227a5d1d60902726b8e4.
- The source functions and the relevant v0.11.0 change-history entry
  were checked at the pinned source revision.
- The change history says that the dependency on MA_MAX_CHANNELS was
  removed from filters and data conversion. MA_MAX_CHANNELS is needed
  by fixed-capacity channel-map/device structures; it is not a universal
  cap for APIs that store/process channel data dynamically.
- ma_channel_map_init_standard() also respects the caller-provided
  channelMapCap and stops when that capacity is exhausted. Therefore,
  this repair does not impose MA_MAX_CHANNELS on ma_pcm_rb or ma_delay.

Problem:
- ma_get_bytes_per_frame(format, channels) returns
  ma_get_bytes_per_sample(format) * channels.
- Both operands and the return value are ma_uint32. The multiplication
  can wrap before a caller widens the result to ma_uint64 or size_t.
- ma_pcm_rb_init_ex() stores bytes-per-frame in ma_uint32 because its
  PCM wrapper and ma_pcm_rb_get_bpf() use that representation. It must
  reject a mathematically larger result before narrowing.
- ma_delay_init() does not need the ma_uint32 bytes-per-frame result.
  It can calculate the f32 frame size directly in ma_uint64 and retain
  channel counts beyond MA_MAX_CHANNELS, provided the complete backing
  allocation fits size_t.
- ma_delay_process_pcm_frames() also calculated cursor * channels in
  ma_uint32 for its per-frame sample index. That expression could wrap
  for sufficiently large delay/channel dimensions even when the backing
  allocation itself was representable.

Concrete reproducer:
- Format: ma_format_f32 (4 bytes per sample).
- channels: 0x40000001.
- The mathematical bytes-per-frame value is 0x100000004
  (4,294,967,300), but a ma_uint32 multiplication wraps to 4.
- Against fixed_v2, ma_pcm_rb_init() accepted the count and stored it.
- Against fixed_v2, ma_delay_init() asked the supplied allocation
  callback for only 4 bytes. The test callback refused the allocation,
  preventing a multi-gigabyte allocation attempt.

Change in the independent fixed_v3 working copy:
- ma_pcm_rb_init_ex():
  1. Reject channels == 0 and unknown/invalid sample formats.
  2. Calculate bytesPerSample * channels in ma_uint64.
  3. Return MA_TOO_BIG when the mathematical bytes-per-frame result
     cannot fit the ma_uint32 BPF representation used by this API.
  4. Narrow to ma_uint32 only after the representability check.
  5. Preserve the existing size_t checks for subbuffer byte counts.
- ma_delay_init():
  1. Calculate the f32 bytes-per-frame directly as
     (ma_uint64)ma_get_bytes_per_sample(ma_format_f32) * channels.
  2. Keep the delay-frame multiplication in ma_uint64.
  3. Retain the division-based multiplication-overflow check and the
     MA_SIZE_MAX limit before converting the allocation size to size_t.
  4. Clear the allocated f32 buffer using ma_zero_memory_64() and the
     exact already-validated bufferSizeInBytes value. This avoids
     recomputing the frame size through the ma_uint32 helper.
- ma_delay_process_pcm_frames():
  Replace the ma_uint32 sample index with size_t and perform the cursor
  by channel-count multiplication in size_t. The buffer-size validation
  in ma_delay_init() ensures the total f32 sample count fits the
  allocation's size_t byte limit.
- No public function signature, structure layout or ABI field changed.
- No MA_MAX_CHANNELS cap was added. A channel count of 255 remains valid
  for these dynamic-channel APIs, even when a project configures a
  smaller MA_MAX_CHANNELS value for fixed channel-map structures.

Files:
- Input batch: miniaudio_batch_s1_to_s40.h
- Previous working copy: miniaudio_batch_s1_to_s40_fixed_v2.h
- Corrected working copy:
  miniaudio_batch_s1_to_s40_fixed_v3.h
- Incremental diff from fixed_v2 to fixed_v3:
  miniaudio_batch_s1_to_s40_fixed_v3.diff
- Full diff from the original uploaded batch through repairs 001–003:
  miniaudio_batch_s1_to_s40_fixed_v3_full.diff
- Baseline reproducer against fixed_v2:
  miniaudio_core_audit_003_baseline_repro.c
- Regression test against fixed_v3:
  miniaudio_core_audit_003_test.c
- Sanitizer-enabled regression test:
  miniaudio_core_audit_003_test_sanitized.c
- Working-copy paths at review time:
  /mnt/data/miniaudio_batch_s1_to_s40_fixed_v3.h
  /mnt/data/miniaudio_batch_s1_to_s40_fixed_v3.diff
  /mnt/data/miniaudio_batch_s1_to_s40_fixed_v3_full.diff
  /mnt/data/miniaudio_core_audit_003_baseline_repro.c
  /mnt/data/miniaudio_core_audit_003_test.c
  /mnt/data/miniaudio_core_audit_003_test_sanitized.c

Relevant locations in fixed_v3:
- ma_delay_init(): approximately line 47693.
- ma_delay_process_pcm_frames(): approximately line 47747.
- ma_pcm_rb_init_ex(): approximately line 56200.
- ma_get_bytes_per_frame() remains an unchecked ma_uint32 helper; its
  other call sites require a separate focused audit before any global
  change to its contract.

Validation performed:
1. Baseline reproduction against fixed_v2:
   - Built the C23 partial-implementation test with a custom allocation
     callback that records the requested size and refuses allocation.
   - ma_pcm_rb_init() accepted channels=0x40000001 and stored that value.
   - ma_delay_init() requested 4 bytes, demonstrating the wrapped
     ma_uint32 bytes-per-frame result.
   - Baseline reproducer exit code: 0 (expected vulnerable behavior
     observed).

2. Regression test against fixed_v3:
   - Confirmed that 255 channels (above the default MA_MAX_CHANNELS=254)
     are accepted by both ma_pcm_rb_init() and ma_delay_init().
   - Processed two f32 frames with 255 channels through ma_delay and
     checked the first and last sample values.
   - Confirmed ma_pcm_rb_init() returns MA_TOO_BIG for
     channels=0x40000001 because the mathematical BPF cannot fit
     ma_uint32; the output ring-buffer object remains zeroed.
   - Confirmed ma_delay_init() computes the true 4,294,967,300-byte
     request for the same one-frame input. The custom allocator refused
     it, and the API returned MA_OUT_OF_MEMORY without requesting only
     the wrapped 4-byte size.
   - Confirmed zero channels remain invalid.
   - C23 build completed with -Wall -Wextra -Wpedantic, -Wconversion
     and -Wsign-conversion using function/data sections and linker GC.
   - Runtime test exit code: 0.

3. Configured MA_MAX_CHANNELS independence:
   - Rebuilt the regression test with MA_MAX_CHANNELS=32.
   - The dynamic-channel APIs still accepted 255 channels and completed
     the targeted delay processing test.
   - Runtime test exit code: 0. This confirms the repair did not
     introduce an unintended dependency on the fixed channel-map cap.

4. AddressSanitizer and UndefinedBehaviorSanitizer:
   - Built and ran the same targeted regression test with
     -fsanitize=address,undefined and leak detection enabled.
   - The partial batch omits Resource Manager job-handler definitions.
     Test-only stubs satisfied those static job-vtable references; none
     of the stubbed Resource Manager paths were invoked by this test.
   - Sanitized test exit code: 0; no sanitizer diagnostics were reported.

5. Scope and limitations:
   - No complete miniaudio build, Audio Engine build, backend runtime
     test or Audio Engine integration/runtime test was performed.
   - No 32-bit runtime result is claimed in this repair.
   - The inline ma_get_bytes_per_frame() helper itself remains unchanged.
     Other public APIs that call it with user-controlled, extreme channel
     counts need a call-site audit before a global helper modification.

Status:
- Implemented and targeted-runtime-tested in the independent fixed_v3
  working copy on x86_64.
- The baseline test reproduced the original arithmetic wrap.
- The repaired test verified full-size allocation arithmetic, dynamic
  channel counts above 254, and the configured MA_MAX_CHANNELS=32 case.
- AddressSanitizer and UndefinedBehaviorSanitizer targeted run passed.
- Not merged into the uploaded source header or any source-code branch.
- This README record documents the local repair only.

Remaining follow-up:
- Audit all remaining ma_get_bytes_per_frame() call sites and their input
  validation before deciding whether to make the inline helper itself
  overflow-aware.
- CORE-AUDIT-004 remains open: check multiplication, addition and
  alignment in DSP heap-layout calculations.
- Continue the agreed source-only/targeted-validation workflow. Full
  Audio Engine tests remain deferred until the agreed 1.0v milestone.

======================================================================
END OF REPAIR-003
======================================================================



======================================================================
REPAIR LOG — CORE-AUDIT-005: ma_get_bytes_per_frame AND ITS CONSUMERS
======================================================================

REPAIR-004 — Widen frame-size arithmetic and guard dependent PCM ranges
----------------------------------------------------------------------

Input snapshot:
- User-provided partial source:
  miniaudio_batch_s1_to_s45.c
- Input SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Input size: 2,811,263 bytes; 67,156 physical lines.
- Pinned upstream identity remains miniaudio v0.11.26:
  commit 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
  source header blob b8f61372d97c88b54b97227a5d1d60902726b8e4

Source finding:
- ma_get_bytes_per_frame(format, channels) originally returned ma_uint32
  and evaluated ma_get_bytes_per_sample(format) * channels in ma_uint32.
- The maximum valid product for the current format table is:
  4 * UINT32_MAX = 17,179,869,180 bytes per frame.
  This fits ma_uint64 but not ma_uint32.
- A caller widening the old result after the call could not repair the
  multiplication that had already wrapped.
- The same narrow helper expression exists in the pinned upstream
  revision. This is an inherited upstream arithmetic weakness, not a
  newly introduced defect in the S1-S45 assembly.
- The uploaded snapshot contained 119 textual occurrences of the helper
  (including its definition); therefore changing its result width required
  review of local result variables, divisors, memory sizes and pointer math.

Changes in the independent fixed_v2 working copy:
1. Central helper:
   - ma_get_bytes_per_frame() now returns ma_uint64.
   - Both factors are widened before multiplication.
   - Invalid format and zero channels retain the zero sentinel.
   - No MA_MAX_CHANNELS cap was added. Dynamic-channel APIs remain
     independent of the fixed channel-map limit.
   - No public API signature or public structure layout was changed.

2. Checked arithmetic:
   - Added ma_uint64_mul_checked() for checked 64-bit multiplication.
   - Added ma_get_pcm_frame_range_size() to check frameCount * bytesPerFrame,
     reject zero/invalid BPF, detect ma_uint64 overflow, and require the
     complete byte range to fit MA_SIZE_MAX before pointer arithmetic or
     memory access.
   - Updated the relevant local BPF variables to ma_uint64, including
     ma_pcm_rb_get_bpf().

3. Generic PCM helpers:
   - ma_copy_pcm_frames() and ma_silence_pcm_frames() now avoid copying or
     clearing when the entire byte range cannot be represented/addressed.
   - ma_offset_pcm_frames_ptr() and its const sibling return NULL when the
     byte offset is invalid or cannot fit the platform's size_t.
   - The void-returning copy/silence helpers cannot report an error; their
     safe behavior for an unrepresentable range is therefore to do nothing.

4. PCM ring buffer and delay:
   - Preserved/re-integrated the safe PCM frame-to-byte conversion helper
     for acquire_read/acquire_write/commit_read/commit_write/seek_read/
     seek_write.
   - ma_pcm_rb_init_ex() validates the widened BPF before narrowing to the
     generic ring-buffer byte-size fields.
   - ma_delay_init() validates the full f32 allocation size before
     converting it to size_t; ma_delay_process_pcm_frames() checks the
     caller's input/output range and uses a size_t sample index for
     cursor * channels.
   - These changes do not impose MA_MAX_CHANNELS on dynamic channel counts.

5. Public processing entry points and generators:
   - ma_channel_converter_process_pcm_frames() validates both output and
     (when present) input frame ranges before internal per-frame offsets.
   - ma_data_converter_process_pcm_frames() validates caller-provided input
     and output capacities before the converter's internal pointer offsets.
   - ma_panner_process_pcm_frames() and ma_fader_process_pcm_frames()
     validate their input/output range before processing.
   - Waveform, pulsewave and noise read functions validate the requested
     output range before entering generator loops.
   - The four waveform generators and three noise generators now keep their
     manually calculated bytes-per-frame value in ma_uint64 rather than
     ma_uint32.

6. Native/backend buffer boundaries reviewed and guarded in source:
   - WinMM: WAVEHDR DWORD period length and total heap accumulation.
   - DirectSound: DWORD buffer-byte sizes.
   - PulseAudio: pa_buffer_attr byte lengths; values exceeding the 32-bit
     fields use UINT32_MAX as the documented server-default sentinel.
   - CoreAudio: AudioBufferList allocation arithmetic and UInt32 byte-size
     fields.
   - JACK: intermediary buffer-size multiplication and MA_SIZE_MAX bound.
   - audio(4): signed int period-byte-size bound.
   - OSS: period-byte-size bound before power-of-two rounding.
   - OpenSL ES: SLuint32 per-buffer length and size_t aggregate allocation.
   - OpenSL ES runtime callbacks/start: validate period bytes, aggregate
     bytes, current period index and pointer offset before Enqueue/zero/read;
     reject invalid runtime dimensions before changing native device state.
   - The shared OpenSL size helper is kept outside the MA_ANDROID callback
     guard because the start helper is compiled in the common backend section.
   - Device input/intermediary cache allocations: checked multiplication
     and MA_SIZE_MAX before allocation.
   - PulseAudio buffer-attribute reference:
     https://www.freedesktop.org/software/pulseaudio/doxygen/structpa__buffer__attr.html

7. Portability preprocessor repair retained:
   - MA_SIZE_MAX_IS_64BIT is used for the two #if tests instead of testing
     the cast-based MA_SIZE_MAX expression directly. This preserves the
     previously identified MA_NO_STDINT fallback fix in this assembled
     S1-S45 source.

Files:
- Input:
  miniaudio_batch_s1_to_s45.c
- Corrected independent working copy:
  miniaudio_batch_s1_to_s45_fixed_v2.c
- SHA-256:
  ebb853cb3b449b2c0464bc368a4454402a64c7bdec70514a63f2ca0595b0005c
- Unified diff from the exact uploaded input:
  miniaudio_batch_s1_to_s45_fixed_v2.diff
- Diff SHA-256:
  a058661a6baeea6cade709831610f79b6f0f712394e06ad2e0ea07d1e47b6d16
- Targeted regression test:
  miniaudio_bpf_repair_test_v2.c
- Regression test SHA-256:
  9b36385092320dca6eaa02d5b3e4129e1c86a48fcc3bb8d43938b37d8d8660ad
- Backend arithmetic guard test (exact helper bodies extracted from the
  fixed source):
  miniaudio_backend_size_guard_test.c
- Backend arithmetic guard test SHA-256:
  b5db90a3d9fc53f240bf3ccef1ff44346fb6465d8cb33504fb0de8771e716156
- Baseline vulnerable-behavior reproducer:
  miniaudio_bpf_repair_baseline.c
- 32-bit freestanding compile-only harness:
  miniaudio_pcm_rb_32bit_compile.c

Validation performed:
1. Baseline reproduction:
   - Built a targeted test against the exact uploaded source.
   - The f32 stereo request 0x20000008 frames has the mathematical byte
     size 0x100000040, but the old ma_uint32 expression wrapped to 0x40.
   - The original PCM ring-buffer commit path accepted the wrapped 64-byte
     operation.
   - Result: BASELINE_OVERFLOW_REPRODUCED=PASS.

2. C23 targeted runtime regression:
   - Compiled the partial S1-S45 source with MINIAUDIO_IMPLEMENTATION,
     MA_NO_DEVICE_IO, MA_NO_DECODING, MA_NO_RESOURCE_MANAGER and
     MA_NO_ENGINE; generation was included.
   - Used function/data sections and linker garbage collection because
     this assembled fragment omits the Resource Manager job-handler
     implementations. Test-only stubs satisfy those static references;
     the stubbed Resource Manager paths are not invoked.
   - Exercised all supported format BPF results, UINT32_MAX channel
     arithmetic, invalid format/zero-channel sentinel behavior, PCM ring
     buffer acquire/commit/seek behavior, delay processing, generic
     copy/silence/offset helpers, waveform/pulsewave/noise range checks,
     channel/data converter range checks, and panner/fader range checks.
   - Result: BPF_REPAIR_TEST=PASS.

3a. Targeted native-backend arithmetic helper test:
   - Extracted the exact ma_get_period_size_in_bytes() and
     ma_opensl_get_buffer_sizes__checked() helper bodies from fixed_v2
     into a standalone C23 harness.
   - Verified normal period/aggregate sizes, a WinMM uint64 multiplication
     overflow sentinel, OpenSL per-period SLuint32 overflow rejection,
     zero period size and zero period count.
   - Compiled with -Wall -Wextra -Wpedantic -Wconversion,
     -Wsign-conversion and -Werror.
   - Result: BACKEND_SIZE_GUARD_TEST=PASS.
   - This tests the extracted arithmetic helpers only. It is not an
     Android/WinMM backend build or device-runtime test.

3. Configuration variants:
   - C23 with MA_NO_STDINT: PASS.
   - C23 with MA_MAX_CHANNELS=32: PASS; dynamic-channel tests still
     accept 255 channels where the relevant APIs permit them.
   - AddressSanitizer + UndefinedBehaviorSanitizer with leak detection:
     PASS; no sanitizer diagnostics.

4. 32-bit source compatibility:
   - Extracted the exact widened helper and PCM ring-buffer helper/wrapper
     logic into a freestanding i386 compile harness.
   - GCC -m32 C23 compilation passed with -Wall -Wextra -Wpedantic,
     -Wconversion, -Wsign-conversion and -Werror.
   - This was compile-only. The environment cannot execute the i386
     binary; no 32-bit runtime result is claimed.

5. Warnings and scope:
   - The C23 source/test build completed, but reported 70 warnings in
     pre-existing/unmodified code in this partial source (including
     sign-conversion, alignment-macro and floating conversion warnings).
     The warnings were not globally silenced or treated as proof of a
     warning-free build.
   - The changed helper, checked range helper and targeted PCM test paths
     produced no diagnostics in this build.
   - Backend-specific code was source-reviewed, but was not compiled
     against Windows, Apple, Android, PulseAudio, JACK, OSS or other
     target SDKs in this environment. The OpenSL/WinMM helper arithmetic
     harness does not replace native SDK compilation.
   - No complete miniaudio build, no Audio Engine build, no backend device
     runtime test and no Audio Engine integration test was performed.
   - Full Audio Engine tests remain deferred until the agreed 1.0v milestone.

Compatibility/performance note:
- The widened helper is a private static inline implementation helper;
  public API signatures and public structure layouts were not changed.
- The helper now uses 64-bit multiplication. The correctness tests do not
  measure performance on 32-bit CPUs. Benchmark the normal audio callback
  paths on the project's 32-bit targets before treating performance as
  verified.

Remaining work:
- Review every remaining public frame-processing API that performs its
  own per-frame pointer arithmetic but does not route through the guarded
  PCM range helpers, especially DSP/filter families and any backend paths
  not covered by the native-size checks above.
- Complete the source/SDK build matrix for the guarded native backend
  changes on their actual target platforms.
- CORE-AUDIT-004 remains open: checked multiplication/addition/alignment
  across DSP heap-layout calculations, including noise heap layout.
- The partial S1-S45 file is still not a complete replacement for the
  upstream miniaudio.h; final full-header assembly and cross-section
  validation remain separate milestones.

Status:
- Implemented in an independent local fixed_v2 working copy.
- Baseline overflow behavior reproduced on the uploaded source.
- Targeted x86_64 runtime, configuration variants, sanitizer run and
  i386 compile-only checks passed.
- Not merged into miniaudio upstream or the user's source snapshot.
- README documents the repair and its validation limits.

======================================================================
END OF REPAIR-004
======================================================================



======================================================================
CORE-AUDIT-004 — CHECKED DSP / INTERNAL HEAP-LAYOUT ARITHMETIC
======================================================================

REPAIR-005 — Checked heap-layout arithmetic and Pink Noise alignment
---------------------------------------------------------------------

Input and baseline:
- User-provided partial source:
  miniaudio_batch_s1_to_s45.c
- Original input SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent working copy before this repair:
  miniaudio_batch_s1_to_s45_fixed_v2.c
- Parent SHA-256:
  ebb853cb3b449b2c0464bc368a4454402a64c7bdec70514a63f2ca0595b0005c
- Pinned upstream identity remains miniaudio v0.11.26:
  commit 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
  upstream header blob b8f61372d97c88b54b97227a5d1d60902726b8e4

Scope:
The audit covers in-file heap-layout calculations and the immediate use
of their offsets in initialization. It includes slot allocator/job queue,
DSP filters, gainer, spatializer, linear resampler, channel converter,
data converter and noise. Delegated sizing APIs which merely forward to
a caller-provided backend or node vtable were not rewritten as if they
owned the delegate's layout arithmetic.

Confirmed problems:
1. Multiple layout functions accumulated array sizes with unchecked
   multiplication and addition. Large channel/capacity/configuration
   values could wrap size_t, producing a smaller heap requirement than
   the corresponding initializer later uses.
2. Several functions aligned sizes using the upstream ma_align_64(x)
   macro. Despite its historical name, this macro aligns to 8 bytes
   (ma_align(x, 8)); its x + 7 operation can overflow size_t.
3. ma_data_converter_get_heap_layout() added sizes returned by child
   converters/backends without checking whether the combined allocation
   size was representable.
4. Pink Noise stored a double* pointer table immediately before its
   per-channel double arrays. On a 32-bit target with 4-byte pointers
   and an odd channel count (for example 3), the array following the
   pointer table began at an offset not divisible by 8. This can misalign
   double data on 32-bit ABIs requiring 8-byte double alignment.

Changes in the independent fixed_v3 working copy:
1. Added checked heap-layout primitives:
   - ma_heap_layout_add_size_checked()
   - ma_heap_layout_add_array_checked()
   - ma_heap_layout_add_array2_checked()
   - ma_heap_layout_align_64_checked()
   - ma_heap_layout_add_aligned_array_checked()
   - ma_heap_layout_add_aligned_size_checked()
   They reject multiplication/addition/alignment overflow before changing
   the running size. The "64" in the alignment helper name follows the
   historical ma_align_64 name; the actual alignment is 8 bytes.

2. Replaced unchecked layout arithmetic in:
   - ma_slot_allocator_get_heap_layout()
   - ma_job_queue_get_heap_layout()
   - ma_biquad_get_heap_layout()
   - ma_lpf1_get_heap_layout()
   - ma_lpf_get_heap_layout()
   - ma_hpf1_get_heap_layout()
   - ma_hpf_get_heap_layout()
   - ma_bpf_get_heap_layout()
   - ma_gainer_get_heap_layout()
   - ma_spatializer_listener_get_heap_layout()
   - ma_spatializer_get_heap_layout()
   - ma_linear_resampler_get_heap_layout()
   - ma_channel_converter_get_heap_layout()
   - ma_data_converter_get_heap_layout()
   - ma_noise_get_heap_layout()
   Any failed size calculation now returns MA_TOO_BIG rather than
   publishing a wrapped heap size.

3. Data converter composition:
   - Child channel-converter and resampler heap sizes are added using
     checked size_t addition.
   - A custom backend returning SIZE_MAX is no longer allowed to wrap
     the aggregate size to zero and make the parent layout report success.

4. Pink Noise:
   - Added an internal binDataOffset to the private heap-layout structure.
   - The pointer table size is checked, then the running offset is aligned
     to 8 bytes before the first channel's double array.
   - All per-channel double arrays are laid out from this aligned offset.
   - ma_noise_init_preallocated() now uses binDataOffset when assigning
     the per-channel bin pointers.
   - The final heap size is checked and 8-byte aligned.
   - No public structure, public function signature or public ABI field
     was changed.

Files:
- Corrected independent working copy:
  miniaudio_batch_s1_to_s45_fixed_v3.c
- SHA-256:
  1da792d1cfd2f9085be6c5ea152e6a763ba695ef3cf3172bd3a2d88231da4838
- Incremental diff from fixed_v2 to fixed_v3:
  miniaudio_batch_s1_to_s45_fixed_v3.diff
- Incremental diff SHA-256:
  ec98f2a3b215f365322ea762ee082507e9006c35784df57055645a51796ead35
- Full diff from the uploaded S1-S45 source to fixed_v3:
  miniaudio_batch_s1_to_s45_fixed_v3_full.diff
- Full diff SHA-256:
  4c8d6c65119ba61a7056456048e5b06fc509e509fd5dae8f2a4c3070b675cb53
- Main targeted regression test:
  miniaudio_core_audit_004_heap_layout_test.c
- Main test SHA-256:
  55ddeb357cbba843d4faba81d8c41089afb7a860483badcd97b40a6bb8129de1
- Baseline overflow reproducer against fixed_v2:
  miniaudio_core_audit_004_baseline_repro.c
- Baseline reproducer SHA-256:
  dedde7f7437230c82c72cef916436ca40bb2411f9cd75555a70631c61a734dc5
- Normal-case baseline layout comparison against fixed_v2:
  miniaudio_core_audit_004_baseline_normal_test.c
- Normal-case baseline test SHA-256:
  0f35f533fc442c5377d83646700363f9658dc2eb750298d3ee19a4b3911bb900
- i386 freestanding compile/link harness:
  miniaudio_core_audit_004_i386_compile.c
- i386 harness SHA-256:
  a31403695059d8c5f465526767318e100dd63e128baa2deb245f7530aa4d9784

Validation performed:
1. Baseline vulnerability reproduction:
   - Built the baseline reproducer against fixed_v2.
   - A custom resampling backend returned SIZE_MAX from onGetHeapSize.
   - The prior data-converter layout addition/alignment overflowed and
     returned:
       BASELINE_RESULT=0
       BASELINE_HEAP_SIZE=0
   - This confirms a real success-with-zero-size result in the previous
     working copy for the crafted backend size.

2. Normal-size compatibility comparison:
   - Built and ran a baseline test against fixed_v2 covering normal
     filter, gainer, spatializer, resampler, channel/data converter,
     noise, slot allocator and job queue layouts.
   - Result: BASELINE_HEAP_LAYOUT_NORMAL_CASES=PASS.
   - The fixed_v3 regression test independently checks the expected
     normal aligned sizes and succeeds.
   - This validates the tested ordinary configuration cases; it is not
     an exhaustive proof of all possible configurations.

3. Targeted C23 runtime regression:
   - Built and ran the partial source with MINIAUDIO_IMPLEMENTATION,
     MA_NO_DEVICE_IO, MA_NO_DECODING, MA_NO_RESOURCE_MANAGER and
     MA_NO_ENGINE.
   - Exercises checked add/multiply/alignment primitives, representative
     heap layouts, dynamic DSP channel count 255, pink-noise layout and
     initialization, and data-converter child-size overflow.
   - Result: CORE_AUDIT_004_HEAP_LAYOUT_TEST=PASS.

4. Build configuration variants:
   - C23 standard configuration: PASS.
   - C23 with MA_NO_STDINT: PASS.
   - C23 with MA_MAX_CHANNELS=32: PASS.
   - AddressSanitizer + UndefinedBehaviorSanitizer with leak detection:
     PASS; no sanitizer diagnostics.

5. 32-bit source compatibility:
   - Extracted the exact checked layout helpers and Pink Noise heap-layout
     function into a freestanding i386 harness.
   - Compiled and linked with GCC -m32, C89, -Wall -Wextra -Wpedantic,
     -Wconversion, -Wsign-conversion and -Werror.
   - Result: compile and link passed.
   - Execution returned Exec format error (exit 126) because the current
     host cannot run the i386 binary. No 32-bit runtime pass is claimed.

6. Warnings and scope:
   - The main C23 partial-source test build emitted 50 warnings in
     pre-existing/unmodified source lines. They include sign conversions,
     integer/float conversions and existing ring-buffer alignment code.
   - No warning-free full-source claim is made.
   - The source fragment was not built as a complete miniaudio library.
   - No platform SDK build (Windows, Apple or Android) was performed.
   - No actual device/backend runtime test was performed.
   - No Audio Engine build or integration/runtime test was performed.
     Full Audio Engine tests remain deferred until the agreed 1.0v
     milestone.

Status:
- CORE-AUDIT-004 is addressed by REPAIR-005 for the heap-layout functions
  listed above in this partial S1-S45 source.
- Baseline data-converter size overflow was reproduced; the guarded
  implementation passes the targeted regression.
- Normal layout tests, C23 variants and sanitizer checks passed.
- i386 source compile/link passed; i386 runtime remains unverified.
- No changes were made to upstream miniaudio or the uploaded input file.
- The fixed_v3 source remains an independent local working copy.
- The S1-S45 fragment is still not a complete replacement for upstream
  miniaudio.h; final assembly and whole-header validation remain future
  work.

Remaining follow-up:
- Review heap and offset calculations outside the audited layout functions,
  including initialization and teardown paths not exercised by this test.
- Complete native builds of the affected backends on their target SDKs.
- Continue the remaining DSP numerical, filter-parameter and API validation
  work under separate audit items.
- Keep full Audio Engine testing deferred until the agreed 1.0v milestone.

======================================================================
END OF REPAIR-005
======================================================================



======================================================================
CORE-AUDIT-005 — HEAP-BACKED INITIALIZATION / TEARDOWN LIFECYCLE
======================================================================

REPAIR-006 — Make heap-backed initialization failure-safe and uninit repeat-safe
-------------------------------------------------------------------------------

Input and parent:
- User-provided partial source:
  miniaudio_batch_s1_to_s45.c
- Original input SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent independent working copy:
  miniaudio_batch_s1_to_s45_fixed_v3.c
- Parent SHA-256:
  1da792d1cfd2f9085be6c5ea152e6a763ba695ef3cf3172bd3a2d88231da4838
- Pinned upstream remains miniaudio v0.11.26:
  commit 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
  upstream header blob b8f61372d97c88b54b97227a5d1d60902726b8e4

Audit objective:
For each audited heap-backed component, compare:
- The layout returned by get_heap_size/get_heap_layout.
- The offsets consumed by init_preallocated.
- The ownership state and failure behavior of the allocating wrapper.
- The resources and pointers retained by uninit.

Confirmed issues:
1. ma_slot_allocator_uninit() freed an owned heap but retained _pHeap,
   _ownsHeap, pGroups and pSlots. A repeated uninit could request a
   second free and leave the object appearing initialized.
2. ma_job_queue_uninit() could destroy its semaphore and free its owned
   heap again when called more than once; it did not clear the queue.
3. ma_job_queue_init_preallocated():
   - Did not reject a NULL heap for a non-empty layout.
   - In MA_NO_THREADING builds, discovered a blocking-queue request only
     after entering the initialization path rather than rejecting it before
     heap mutation.
   - Ignored ma_semaphore_init() failure.
   - Ignored the result of allocating the queue's initial dummy slot.
4. ma_resampler_uninit() called a custom backend onUninit callback on
   every invocation because the backend vtable and user data remained set.
5. Several init_preallocated functions installed heap pointers in the
   public object, then returned a later error while those pointers remained.
   The normal allocating wrapper subsequently freed the heap, leaving a
   caller-visible object with dangling pointers:
   - Biquad, LPF1, HPF1.
   - Composite LPF, HPF and BPF.
   - Spatializer, linear resampler and generic resampler.
   - Data converter and Noise.
6. ma_channel_converter_get_heap_layout() could accept custom-weight mode
   without ppWeights, or with a NULL per-input row. The error was detected
   late in init after the converter had already been populated; a NULL row
   could be dereferenced while copying weights.
7. The failure paths of composite converters were checked against the
   previously repaired heap layout. The parent object must not retain a
   pointer into a heap that the allocating wrapper frees.

Changes in the independent fixed_v4 working copy:
1. Slot allocator teardown:
   - ma_slot_allocator_uninit() still frees only when _ownsHeap is true.
   - It now zeroes the entire allocator object after the optional free.
   - The caller-owned preallocated heap is not freed.

2. Job queue initialization:
   - ma_job_queue_init_preallocated() rejects a NULL heap when the calculated
     layout is non-empty.
   - With MA_NO_THREADING, a blocking queue is rejected with
     MA_INVALID_OPERATION before the heap is modified.
   - The return value of ma_semaphore_init() is now checked and propagated.
   - The initial dummy-slot allocation result is now checked.
   - If dummy-slot allocation fails after semaphore initialization, the
     semaphore is uninitialized, the embedded preallocated allocator is
     invalidated, and the queue object is zeroed.
   - When semaphore initialization fails, the queue object is zeroed.
     The embedded slot allocator owns no separate heap in this preallocated
     arrangement; its references are invalidated with the parent object.

3. Job queue teardown:
   - A non-NULL pJobs pointer is used as the fully-initialized-state marker
     before destroying the blocking semaphore.
   - The embedded allocator is uninitialized.
   - An owned heap is freed once.
   - The entire queue object is zeroed, making repeated uninit harmless.
   - A preallocated heap remains caller-owned.

4. Failed preallocated initialization:
   - Biquad, LPF1 and HPF1 now clear their objects if reinit fails after
     heap pointers were installed.
   - Composite LPF, HPF and BPF clear the parent object if an internal
     sub-filter initialization/reinitialization fails.
   - Spatializer clears the parent object if gainer initialization fails.
   - Linear resampler clears the object if initial rate setup fails.
   - Generic resampler clears the object when backend vtable lookup,
     onInit availability or backend onInit fails.
   - The allocating resampler wrapper also clears the object after freeing
     its just-allocated heap on failure.
   - Data converter clears the parent object if its channel converter or
     resampler child initialization fails. The allocating wrapper clears
     the object after releasing the failed allocation.
   - Noise clears the object if data-source initialization fails.
   - The caller's preallocated memory remains caller-owned and is not freed
     by these failure paths.

5. Repeat-safe generic resampler teardown:
   - ma_resampler_uninit() invokes onUninit only while the backend vtable
     is still present.
   - It frees an owned heap if required, then zeroes the entire object.
   - Repeated uninit no longer repeats the custom backend onUninit callback
     or attempts to free the same owned heap again.

6. Channel converter custom weights:
   - ma_channel_converter_get_heap_layout() now validates ppWeights before
     returning a layout for custom-weight conversion.
   - Every input row pointer is checked before any heap allocation or
     preallocated initialization.
   - A missing weight table or row returns MA_INVALID_ARGS during the
     layout query; the initializer no longer has a late missing-table
     failure path or dereferences a NULL row.
   - This does not change the heap structure or public API.

Offset / ownership review:
- The reviewed layout offsets matched the initialization consumers for
  the audited components: slot allocator, job queue, Biquad, LPF/HPF/BPF
  composites, gainer, spatializer, linear resampler, channel converter,
  data converter, Noise and Pink Noise.
- Pink Noise uses the binDataOffset added in REPAIR-005 consistently in
  both layout and pointer assignment.
- No new offset/layout mismatch was confirmed in this pass.
- Preallocated APIs do not receive a heap-capacity argument. The caller
  must still provide a correctly sized and suitably aligned block returned
  by the matching get_heap_size API. This contract cannot be validated
  from the pointer alone.
- No public function signature or public structure layout/ABI field was
  changed by REPAIR-006.

Files:
- Input:
  miniaudio_batch_s1_to_s45.c
- Parent:
  miniaudio_batch_s1_to_s45_fixed_v3.c
- Corrected independent working copy:
  miniaudio_batch_s1_to_s45_fixed_v4.c
- SHA-256:
  e589838e4a45b8c74c02b8190bdd5e23af20e4f9e4e383edf94a6f4ea6b47347
- Incremental diff from fixed_v3 to fixed_v4:
  miniaudio_batch_s1_to_s45_fixed_v4.diff
- Incremental diff SHA-256:
  5af0c075f2fc2d4d14d7e459d81f2298410ad3bf8d04bd59d28ada48d6bbe227
- Full diff from the uploaded S1-S45 input to fixed_v4:
  miniaudio_batch_s1_to_s45_fixed_v4_full.diff
- Full diff SHA-256:
  356242a4094ec1f36fe0959596b9329be4b2091004727e9f647c7787d3c10028
- Targeted lifecycle regression test:
  miniaudio_core_audit_005_lifecycle_test.c
- Lifecycle test SHA-256:
  bd33fd36fdedc2dccc59da85c27ff93b5c6809e1e9e0ce2aa7047def68f032ae
- Baseline reproducer against fixed_v3:
  miniaudio_core_audit_005_baseline_repro.c
- Baseline reproducer SHA-256:
  8870c6853884c35b257de342e4cc5de8cb98dba6d5692c45ca1e804451166ca1

Validation performed:
1. Baseline reproduction against fixed_v3:
   - A custom allocation tracker retained the allocated block so repeat
     frees could be counted safely without causing an actual double free.
   - pthread semaphore wrappers tracked repeated condition/mutex destruction.
   - The test reproduced eight lifecycle findings:
       repeated slot allocator free / stale ownership state;
       repeated job queue heap free;
       repeated semaphore destruction;
       ignored semaphore condition initialization failure;
       stale Biquad pointers after an allocating-init failure;
       late missing custom channel weights failure after heap assignment;
       repeated custom resampler onUninit callback.
   - Result:
       BASELINE_LIFECYCLE_FINDINGS=8
       BASELINE_RC=0
   - The reproducer intentionally tests the previous fixed_v3 code and
     retains memory for safe observation; it is not a test of fixed_v4.

2. Targeted fixed_v4 lifecycle runtime test:
   - Compiled the partial implementation with C23, MINIAUDIO_IMPLEMENTATION,
     MA_NO_DEVICE_IO, MA_NO_DECODING, MA_NO_RESOURCE_MANAGER and MA_NO_ENGINE.
   - Function/data sections plus linker garbage collection were used because
     the S1-S45 fragment omits Resource Manager job-handler definitions.
     Test-only stubs satisfy those static references; the stubbed paths are
     not invoked by these lifecycle tests.
   - Exercised:
       slot allocator repeated uninit and owned-heap free count;
       blocking job queue teardown and repeated uninit;
       preallocated job queue NULL heap rejection and caller heap ownership;
       MA_NO_THREADING blocking queue rejection;
       injected pthread_cond_init failure and queue cleanup;
       failed Biquad, LPF1, HPF1, composite LPF, HPF, BPF and linear
       resampler initialization clearing their objects;
       missing custom-weight table and NULL row rejection;
       generic custom resampler onUninit idempotence and onInit failure;
       data-converter child backend init failure and parent cleanup.
   - Result: CORE_AUDIT_005_LIFECYCLE_TEST=PASS.

3. Configuration variants:
   - C23 default configuration: PASS.
   - C23 with MA_NO_STDINT: PASS.
   - C23 with MA_MAX_CHANNELS=32: PASS.
   - C23 with MA_NO_THREADING: PASS.

4. AddressSanitizer and UndefinedBehaviorSanitizer:
   - The lifecycle regression test was rebuilt with
     -fsanitize=address,undefined and leak detection enabled.
   - Result: CORE_AUDIT_005_LIFECYCLE_TEST=PASS.
   - No sanitizer diagnostics were reported.

5. Warnings and limitations:
   - The C23 test build reported 52 compiler warnings in the partial source
     (50 for MA_NO_THREADING); they are in pre-existing conversion and
     unused-function code, not in the changed lifecycle paths.
   - No warning-free full-source build is claimed.
   - No 32-bit runtime test was performed for this lifecycle repair.
   - No complete miniaudio build or platform SDK build was performed.
   - No native audio device/backend runtime test was performed.
   - No Audio Engine build or integration test was performed.
   - Full Audio Engine testing remains deferred until the agreed 1.0v
     milestone.

Status:
- CORE-AUDIT-005 is addressed by REPAIR-006 for the lifecycle cases and
  components listed above in the partial S1-S45 source.
- Eight baseline lifecycle findings were reproduced against fixed_v3.
- Targeted fixed_v4 runtime tests passed in four C23 configurations and
  under AddressSanitizer/UndefinedBehaviorSanitizer.
- No public ABI or public API signature changes were made.
- The uploaded input and upstream miniaudio source were not modified.
- fixed_v4 is an independent working copy, not a complete miniaudio.h.

Remaining follow-up:
- Review heap-backed object teardown semantics for preallocated objects
  beyond the idempotence cases covered here; caller-owned backing memory
  must remain under caller control.
- Continue the DSP numerical/filter-parameter audit and verify each
  component against the remaining S46+ source chunks when assembled.
- Perform platform SDK builds before accepting backend behavior as
  platform-verified.
- Keep full Audio Engine testing deferred until the agreed 1.0v milestone.

======================================================================
END OF REPAIR-006
======================================================================

 

======================================================================
CORE-AUDIT-006 — DSP NUMERICAL CORRECTNESS
======================================================================

REPAIR-007 — Validate DSP numerical parameters and control inputs
------------------------------------------------------------------

Input and parent:
- User-provided partial source:
  miniaudio_batch_s1_to_s45.c
- Original input SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent working copy:
  miniaudio_batch_s1_to_s45_fixed_v4.c
- Parent SHA-256:
  e589838e4a45b8c74c02b8190bdd5e23af20e4f9e4e383edf94a6f4ea6b47347
- Upstream remains miniaudio v0.11.26:
  commit 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
  upstream header blob b8f61372d97c88b54b97227a5d1d60902726b8e4

Audit scope:
- Biquad coefficient normalization and representation.
- First- and second-order LPF/HPF/BPF filters.
- Notch, peaking EQ, low-shelf and high-shelf filters.
- Delay, Gainer, Panner and Fader numerical control values.
- Linear and generic resampler ratio-to-integer conversion.
- No general maximum gain, maximum Q or MA_MAX_CHANNELS restriction
  was invented for APIs whose documented/input model permits those values.

Confirmed baseline findings in fixed_v4:
1. LPF2/HPF2 accepted negative or non-finite Q values in configurations
   that could produce invalid coefficient calculations.
2. First-order and second-order filter configurations accepted NaN,
   infinite, negative or above-Nyquist cutoff frequencies in cases where
   no validation prevented them.
3. Biquad heap/config validation accepted NaN/infinite coefficients and
   normalized values that could not be represented in the selected
   floating-point or fixed-point processing format.
4. Notch accepted an infinite Q; peaking EQ accepted an infinite gain.
5. Delay initialization accepted non-finite wet/dry values. The wet/dry
   setters also accepted and stored non-finite values.
6. Gainer set_gain, set_gains and set_master_volume accepted non-finite
   gains. set_gains updated channels as it iterated, so a non-finite value
   later in the array could leave earlier channels changed.
7. Fader initialization accepted a zero channel count. Its void fade
   setter stored non-finite start/end volume values.
8. Panner initialization and set_mode accepted unknown enum values.
9. Both resampler ratio setters converted ratio * denominator to
   ma_uint32 without first ensuring the value was finite and representable.
   Very large finite values and positive infinity could reach an
   out-of-range floating-to-integer conversion.

Changes in the independent fixed_v5 working copy:
1. Shared finite/parameter helpers:
   - Added ma_double_is_finite().
   - Added a filter-frequency validator requiring sampleRate > 0 and
     0 <= frequency <= sampleRate/2 (Nyquist).
   - Added a Q validator requiring finite Q > 0.
   - Added a gain validator that checks finite gainDB and verifies the
     resulting A and reciprocal 1/A are finite and representable.
   - Added shelf parameter validation for finite frequency/gain/slope,
     slope > 0, finite reciprocal values and finite square-root radicand.
   - A finite negative shelf radicand remains accepted because the original
     shelf equation explicitly clamps it to zero. No arbitrary upper shelf
     slope or Q limit was introduced.

2. Biquad:
   - Added shared coefficient validation before heap-size calculation and
     reinitialization.
   - Rejects zero a0, non-finite source coefficients and non-finite
     normalized coefficients.
   - For f32, normalized coefficients must fit the finite float range.
   - For s16 fixed-point, normalized coefficients are scaled using the
     configured MA_BIQUAD_FIXED_POINT_SHIFT and must fit ma_int32 before
     conversion.
   - Added a compile-time check that MA_BIQUAD_FIXED_POINT_SHIFT is 0..30,
     preventing an invalid/undefined signed shift.
   - No Biquad public structure fields or function signatures changed.

3. Filter families:
   - LPF1/HPF1 validate supported sample format, nonzero channel count,
     nonzero sample rate and finite cutoff frequency within Nyquist.
   - LPF2/HPF2/BPF2 validate cutoff frequency and finite positive Q.
   - Notch2 validates frequency and finite positive Q.
   - Peak2 validates frequency, Q and finite/representable gainDB.
   - LowShelf2/HighShelf2 validate frequency, gainDB and shelf slope
     before coefficient generation.
   - The same validation is used by sizing/initialization/reinitialization
     paths so an invalid configuration is rejected before allocating or
     mutating filter state.
   - Valid default filter configurations were compared against fixed_v4;
     all recorded normal-case coefficients were identical.

4. Delay:
   - ma_delay_init() rejects non-finite wet and dry values.
   - ma_delay_set_wet() and ma_delay_set_dry() ignore non-finite updates,
     preserving the last valid value.
   - Finite wet/dry values are not artificially clamped; gain above 1
     remains permitted.
   - Existing decay clamping behavior is retained.

5. Gainer:
   - ma_gainer_set_gain() and ma_gainer_set_master_volume() reject
     non-finite values with MA_INVALID_ARGS.
   - ma_gainer_set_gains() validates the complete channel array before
     changing any channel, avoiding partial updates on invalid input.
   - Finite gain values are not artificially clamped.

6. Panner and Fader:
   - ma_panner_init() validates nonzero channels, a supported sample format
     and a recognized pan mode.
   - ma_panner_set_mode() ignores unknown enum values.
   - Existing pan behavior is retained: NaN is normalized to center and
     positive/negative infinity is clamped by the existing [-1,1] logic.
   - ma_fader_init() now rejects a zero channel count.
   - ma_fader_set_fade_ex() ignores non-finite endpoints. A negative
     finite starting volume remains the existing "use current volume"
     sentinel; finite values are otherwise not clamped.

7. Resampler ratios:
   - Added ma_rate_ratio_to_uint32(), shared by
     ma_linear_resampler_set_rate_ratio() and
     ma_resampler_set_rate_ratio().
   - Rejects NaN/infinity/non-positive ratios before conversion.
   - Calculates ratio * denominator in double precision.
   - Returns MA_OUT_OF_RANGE if the scaled value exceeds UINT32_MAX.
   - Returns MA_INVALID_ARGS for a positive ratio too small to produce
     a numerator of at least one.
   - Performs the ma_uint32 cast only after all bounds checks.
   - Corrected the internal dummy LPF configuration used by
     ma_linear_resampler_get_heap_layout(): it now uses sampleRate=2
     and cutoff=1 (exactly Nyquist), rather than sampleRate=1/cutoff=1.
     The dummy pair only supplies the child heap layout, but the stricter
     frequency validator now correctly rejects the old above-Nyquist pair.

Files:
- Corrected independent working copy:
  miniaudio_batch_s1_to_s45_fixed_v5.c
- SHA-256:
  8147563d9b13032fe3a85a875244a335cf4f1a7fec3b2f21bdb51b0c4c4f9dc7
- Incremental diff from fixed_v4 to fixed_v5:
  miniaudio_batch_s1_to_s45_fixed_v5.diff
- Incremental diff SHA-256:
  9cadc9aa9cd99df1cc1fc7151045166c413e542930bef852c0419d630a6de377
- Full diff from the uploaded S1-S45 source to fixed_v5:
  miniaudio_batch_s1_to_s45_fixed_v5_full.diff
- Full diff SHA-256:
  7deb263578b9c65d854582226144d086f016833dae6a28f29a8ba6ea0882fc6f
- Main DSP numeric regression test:
  miniaudio_dsp_numeric_regression_test.c
- Main test SHA-256:
  b4918150b9cc8accc0ff994d47693f7ba56bdaf45d743984347142af89d0e256
- Filter baseline reproducer against fixed_v4:
  miniaudio_dsp_numeric_baseline.c
- Filter baseline reproducer SHA-256:
  1504be7dffd776dd5f8ba384490b0eed02b0c2fb2e5510de14920ff4ed886056
- Gain/control baseline reproducer against fixed_v4:
  miniaudio_dsp_numeric_effects_baseline.c
- Gain/control baseline reproducer SHA-256:
  0dc003353bb7e5f7f9f7c278a62fc9a72f9a351d2efa4053de56fdd7a5a96801
- 32-bit ratio helper compile harness:
  miniaudio_dsp_ratio_helper_i386_compile.c
- Harness SHA-256:
  deb275b25598a8745a99746130bf5bbf3e4943497cb8d8af6a89d32a61093286
- Artifact checksum list:
  miniaudio_dsp_repair_artifacts.sha256

Validation performed:
1. Baseline filter reproduction against fixed_v4:
   - LPF2 negative Q returned MA_SUCCESS.
   - LPF1 NaN cutoff returned MA_SUCCESS.
   - Biquad NaN coefficient returned MA_SUCCESS.
   - Notch infinite Q returned MA_SUCCESS.
   - Peak infinite gain returned MA_SUCCESS.
   - These baseline values were observed in the test output; zero means
     MA_SUCCESS.

2. Baseline controls reproduction against fixed_v4:
   - Delay initialization accepted a NaN wet value.
   - Gainer single/array gain setters accepted NaN; the array test showed
     the first channel updated before the later NaN value was encountered.
   - Gainer accepted an infinite master volume.
   - Fader accepted zero channels and stored a NaN fade endpoint.
   - Panner accepted an unknown mode at initialization and stored it through
     the mode setter.
   - Baseline results were recorded in
     miniaudio_dsp_numeric_effects_baseline.c.

3. Targeted C23 runtime regression:
   - Built the S1-S45 partial implementation with
     MINIAUDIO_IMPLEMENTATION, MA_NO_DEVICE_IO, MA_NO_DECODING,
     MA_NO_RESOURCE_MANAGER and MA_NO_ENGINE.
   - Function/data sections and linker garbage collection were used because
     the partial source omits Resource Manager job-handler implementations.
     Test-only stubs satisfy those static references; the stubbed paths are
     not invoked by these DSP tests.
   - Covered filter frequency/Q/gain/shelf bounds; Biquad normalization and
     float/fixed-point coefficient representation; reinitialization
     transactional behavior; dynamic channel count 255; Delay wet/dry;
     Gainer single and bulk gains; Fader fade endpoints and channel count;
     Panner mode/pan; and both linear and generic resampler ratio conversion.
   - Result:
       DSP_NUMERIC_CHECKS=88
       DSP_NUMERIC_FAILURES=0
       DSP_NUMERIC_RESULT=PASS

4. Build configuration variants:
   - C23 default: PASS (88 checks).
   - C23 with MA_NO_STDINT: PASS (88 checks).
   - C23 with MA_MAX_CHANNELS=32: PASS (88 checks).
   - C23 with MA_NO_THREADING: PASS (88 checks).
   - AddressSanitizer + UndefinedBehaviorSanitizer with leak detection:
     PASS (88 checks); no sanitizer diagnostics.

5. C89 and 32-bit source compatibility:
   - A C89 build/run probe with MA_NO_STDINT passed.
   - The exact finite/ratio helper logic was separately compiled for i386
     using GCC -m32, C89, freestanding mode, -Wall -Wextra -Wpedantic,
     -Wconversion, -Wsign-conversion and -Werror.
   - Result: i386 compile passed.
   - No i386 runtime result is claimed; the host cannot execute the
     produced 32-bit binary.

6. Compatibility and warnings:
   - The recorded standard-valid filter coefficients for LPF1, HPF1,
     LPF2, HPF2, BPF2, Notch2, Peak2, LowShelf2 and HighShelf2 were
     identical between fixed_v4 and fixed_v5.
   - The strict C23 partial-source test build emitted 48 compiler warnings
     in pre-existing/unmodified source lines (mostly conversion warnings
     in unrelated or untouched processing functions). No warning was
     emitted in the new shared finite/ratio helper bodies or the modified
     parameter-validation entry points.
   - This is not a warning-free full-source build.
   - No complete miniaudio build, platform SDK build, native audio device
     test, or Audio Engine integration/runtime test was performed.
   - Full Audio Engine testing remains deferred until the agreed 1.0v
     milestone.

Compatibility notes:
- No public API signatures or public structure layouts were changed.
- No arbitrary gain ceiling, Q ceiling, shelf-slope ceiling or
  MA_MAX_CHANNELS restriction was added to dynamic-channel APIs.
- For void setters, invalid non-finite updates are ignored because the
  API has no error return.
- ma_linear_resampler_get_heap_layout() now uses a valid dummy LPF
  configuration solely for heap-size calculation, avoiding a false
  Nyquist rejection.

Status:
- CORE-AUDIT-006 is addressed by REPAIR-007 for the filter and control
  families listed above in this partial S1-S45 source.
- Invalid baseline behavior was reproduced against fixed_v4.
- 88 targeted checks pass across four C23 configurations and ASan/UBSan.
- Standard valid filter coefficients remained identical in the tested set.
- C89 and i386 compile-only checks passed.
- No changes were made to the uploaded input source or upstream miniaudio.
- fixed_v5 remains an independent working copy, not a complete miniaudio.h.

Remaining follow-up:
- Continue numerical and range review of other DSP processing APIs and
  sample-format conversion paths not covered by this repair.
- Review the filter/parameter validation changes after final assembly
  with the later source chunks and perform the full-header build matrix.
- Compile all affected backend/platform targets with their native SDKs.
- Keep full Audio Engine testing deferred until the agreed 1.0v milestone.

======================================================================
END OF REPAIR-007
======================================================================


======================================================================
CORE-AUDIT-007 — DSP PROCESSING PATHS / PCM CONVERSION / SAMPLE RANGES
======================================================================

REPAIR-008 — Make PCM sample processing arithmetic defined and bounded
------------------------------------------------------------------------

Input and parent:
- User-provided partial source:
  miniaudio_batch_s1_to_s45.c
- Original input SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent working copy:
  miniaudio_batch_s1_to_s45_fixed_v5.c
- Parent SHA-256:
  8147563d9b13032fe3a85a875244a335cf4f1a7fec3b2f21bdb51b0c4c4f9dc7
- Upstream remains miniaudio v0.11.26:
  commit 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
  upstream header blob b8f61372d97c88b54b97227a5d1d60902726b8e4

Confirmed problems reproduced against fixed_v5:
1. Signed left-shift undefined behavior:
   - ma_pcm_u8_to_s16__reference() shifted a negative signed value left.
   - ma_pcm_u8_to_s32__reference() shifted a negative signed value left.
   - ma_pcm_s16_to_s32__reference() shifted a negative signed value left.
   These are not defined C integer operations for negative operands.
2. Floating-point to integer conversion:
   - f32 NaN/Inf paths reached integer casts in PCM format conversion.
   - NaN/out-of-range values reached conversion casts in the fixed 8.8
     volume helper and in ma_copy_and_apply_volume_factor_* functions.
   - UBSan/float-cast-overflow reported NaN or infinity outside the target
     integer type's representable range.
3. Fixed-point volume arithmetic:
   - ma_apply_volume_unclipped_s16() multiplied a wide signed sample by
     an 8.8 gain in a 32-bit signed intermediate; large samples overflowed
     before the later clipping stage.
   - s24/s32 fixed-volume products also needed a defined wide/saturating
     multiplication path for their full intermediate range.
4. Unsigned 8-bit PCM gain semantics:
   - ma_copy_and_apply_volume_factor_u8() multiplied the raw unsigned
     byte value. Since u8 PCM silence is 128, a half-gain operation
     changed silence 128 into 64, introducing a large DC offset.
   - Baseline example input {0,128,255} at 0.5 gain produced
     {0,64,127} in the old implementation.
5. PCM range multiplication:
   - A number of PCM-frame/sample entry points calculated
     frameCount * channels or sampleCount * bytesPerSample without
     first proving that the product and addressable byte range fit.
   - A crafted huge frame count wrapped to a small sample count, allowing
     a volume/clip/convert/interleave operation to touch a tiny prefix and
     return success. ma_mix_pcm_frames_f32() also returned success for
     a request whose range could not be represented.
6. 24-bit sign conversion:
   - Reconstructing a signed s24 sample from an unsigned 32-bit bit pattern
     could rely on an out-of-range unsigned-to-signed conversion, whose
     result is implementation-defined.

Changes in the independent fixed_v6 working copy:
1. Signed PCM expansion:
   - Replaced negative signed left shifts with multiplication by the exact
     powers of two in u8->s16, u8->s32 and s16->s32 reference converters.
   - The resulting values remain exactly the same for valid samples.
2. Float-to-integer conversion:
   - Added a PCM-specific f32 normalization helper.
   - NaN is mapped to the zero-valued normalized sample before integer
     conversion; positive/negative infinity and values beyond [-1,1] are
     clipped to the representable normalized endpoints.
   - Applied the protection to scalar conversion paths and to the s16
     SSE2/NEON vector paths before their float-to-integer conversion.
   - General ma_clip_f32() semantics were deliberately not changed: it
     continues to preserve NaN and clip infinities as before.
3. Fixed 8.8 gain:
   - ma_float_to_fixed_16() now maps NaN to zero and saturates infinities
     and out-of-range finite gains before conversion.
   - s16 fixed-volume multiplication now uses a ma_int64 intermediate
     and saturates its result to ma_int32 before the clipping stage.
   - Added ma_mul_s64_s16_saturate(), implemented with unsigned 32-bit
     limbs so the s24/s32 fixed-volume multiply does not require a 64-bit
     division helper on 32-bit targets.
4. Float volume-factor functions for integer PCM:
   - Added saturating float-to-s16, float-to-s24-Q8 and float-to-s32
     conversion helpers. NaN maps to zero; infinities and out-of-range
     values saturate instead of invoking undefined conversion behavior.
   - s24 sign extension is now expressed without relying on an
     out-of-range unsigned-to-signed cast.
   - s24/s32 unity-gain paths preserve the original bytes exactly.
   - u8 gain is now applied around the PCM silence midpoint 128:
       output = 128 + saturate((input - 128) * gain)
     Unity gain is bit-preserving; half gain preserves silence at 128.
   - F32-to-f32 volume processing retains its floating-point behavior;
     NaN propagation in the floating-point domain was not redefined here.
5. Checked PCM range helpers:
   - Added helpers to validate sampleCount * bytesPerSample and
     frameCount * channels * bytesPerSample before memory access.
   - Guards were added to the audited sample clipping and volume/clip
     functions, PCM-frame volume-factor wrappers, ma_clip_pcm_frames(),
     ma_copy_and_apply_volume_and_clip_pcm_frames(),
     ma_convert_pcm_frames_format(), ma_pcm_convert() and
     ma_mix_pcm_frames_f32().
   - A range that cannot be represented/addressed is rejected (or is a
     no-op for a void API) before the first output write.
   - Generic interleave/deinterleave and raw f32 interleave/deinterleave
     now validate aggregate range and required channel pointers before
     changing output.
   - Direct typed ma_pcm_*_to_* conversion entry points and typed
     u8/s16/s24/s32 raw interleave/deinterleave still need a separate
     range audit; this repair does not claim every low-level conversion
     entry point in the full library is covered.

Files:
- Corrected independent working copy:
  miniaudio_batch_s1_to_s45_fixed_v6.c
- SHA-256:
  3291a9d8b0524932ea7aea778adb23ae8027253b8e9c8f727e7b3bb14bfd92c7
- Incremental diff from fixed_v5 to fixed_v6:
  miniaudio_dsp_processing_repair.diff
- Incremental diff SHA-256:
  519ddbbe04d42a77f18d3590550fd48b164c8a76a17386f6f368bfe82942adfb
- Full diff from uploaded S1-S45 input to fixed_v6:
  miniaudio_batch_s1_to_s45_fixed_v6_full.diff
- Full diff SHA-256:
  0acff336a1c182b796e4231ccc0b6c73e35f66f40d12c5f9e0b6eee24f915837
- Targeted regression test:
  miniaudio_dsp_processing_regression_test.c
- Test SHA-256:
  9356c9c7622b06e09847f59149e31be8a5e1b5c20959f826c463504c4f4b7d50
- Baseline extended reproducer against fixed_v5:
  miniaudio_dsp_processing_extended_baseline.c
- Baseline reproducer SHA-256:
  1f91343ed7ba158dbac2df8b9b6bafb3e28960f0e3cf209d6fe59801498a6429
- 32-bit freestanding compile/link harness:
  miniaudio_dsp_processing_i386_compile.c
- i386 harness SHA-256:
  3091ac90010c62a550bb2ce400e16813f177945916c506671f2aea9ce98004c6
- Finite-path compatibility template:
  miniaudio_dsp_processing_finite_compat_template.c
- Integer volume-factor compatibility template:
  miniaudio_dsp_processing_factor_compat_template.c
- Artifact checksums:
  miniaudio_dsp_processing_repair.sha256

Validation performed:
1. Baseline reproduction:
   - The fixed_v5 baseline executable emitted UBSan diagnostics for
     negative signed left shifts and NaN/Inf floating-to-integer casts.
   - Fixed-volume s16 arithmetic emitted signed overflow for large inputs.
   - The old u8 half-gain result for {0,128,255} was {0,64,127}.
   - A huge frame-count request wrapped to a two-sample prefix in selected
     wrappers; the old float mixer returned MA_SUCCESS and modified only
     the small prefix.
2. Targeted C23 regression:
   - Built the S1-S45 partial implementation with MINIAUDIO_IMPLEMENTATION,
     MA_NO_DEVICE_IO, MA_NO_DECODING, MA_NO_RESOURCE_MANAGER and MA_NO_ENGINE.
   - Function/data sections and linker garbage collection were used because
     the fragment omits Resource Manager job-handler implementations.
     Test-only stubs satisfy those static references; they are not invoked.
   - Covered signed sample expansion, f32 NaN/Inf conversion to u8/s16/s24/
     s32, SIMD s16 dither paths, 8.8 fixed volume, fixed gain/clipping,
     float-factor volume, u8 silence-centered gain, wide s24/s32 saturation,
     and overflow rejection in the audited PCM-frame/mixer/interleave paths.
   - Result:
       DSP_PROCESSING_CHECKS=62
       DSP_PROCESSING_FAILURES=0
       DSP_PROCESSING_RESULT=PASS
3. Sanitizers:
   - AddressSanitizer, UndefinedBehaviorSanitizer and
     float-cast-overflow were enabled together with leak detection.
   - Result: 62 checks passed; no sanitizer diagnostics.
4. Configuration variants:
   - C23 default: PASS (62 checks).
   - C23 with MA_NO_STDINT: PASS (62 checks).
   - C23 with MA_MAX_CHANNELS=32: PASS (62 checks).
   - C23 with MA_NO_THREADING: PASS (62 checks).
   - C23 with MA_USE_REFERENCE_CONVERSION_APIS: PASS (62 checks).
5. Compatibility comparisons:
   - The finite conversion/fixed-volume compatibility output remained
     byte-identical between fixed_v5 and fixed_v6:
       4d6d441cfaa1c49b8e745c73d781079885d870c180524b4d5afc11e773db5b4d
   - A separate factor-volume comparison for ordinary s16/s24/s32 data
     at gain 0.625 also remained byte-identical:
       4864e5f972ba3b3e70259653680f42517845996a5760142f23603b610be85788
   - The u8 raw volume-factor result is intentionally different, because
     it now respects the unsigned PCM silence midpoint at 128 rather than
     multiplying the unsigned byte value directly.
6. C89 / 32-bit source compatibility:
   - The specialized multiplication/conversion helper harness compiled
     and linked with GCC -m32, C89, freestanding mode, -Wall/-Wextra/
     -Wpedantic/-Wconversion/-Wsign-conversion and -Werror.
   - The produced file was confirmed as a statically linked i386 ELF.
   - Attempted execution returned Exec format error (exit 126) because
     the host does not execute i386 binaries. No 32-bit runtime pass is
     claimed.
7. Strict warnings and scope:
   - The strict partial-source compile reported 49 warnings in total;
     3 were in the regression-test source and the remainder were in
     pre-existing source code, primarily conversion warnings.
   - No warning was reported in the newly added checked-range and
     saturating conversion helper bodies.
   - This is not a warning-free full-header build.
   - No complete miniaudio build, native platform SDK build, actual
     audio-device/backend runtime test or Audio Engine integration test
     was performed.
   - Full Audio Engine testing remains deferred until the agreed 1.0v
     milestone.

Compatibility and behavior notes:
- No public function signature or public structure layout was changed.
- The u8 gain correction is an intentional behavior fix: PCM silence
  remains 128 at every finite gain, and unity gain preserves input bytes.
- Generic ma_clip_f32() keeps its prior NaN behavior; the NaN-to-zero
  policy applies specifically to float-to-integer PCM conversion.
- The S1-S45 source is a partial working fragment, not a replacement
  for the complete upstream miniaudio.h.
- All changes remain in an independent fixed_v6 working copy. Neither
  the uploaded input nor upstream miniaudio was modified.

Remaining follow-up:
- Audit the remaining direct typed ma_pcm_*_to_* conversion entry points
  and typed raw interleave/deinterleave functions for independent count
  multiplication and pointer-range validation.
- Continue checking other processing APIs not included in the S1-S45
  fragment, then perform the full-header cross-section review after
  all source chunks have been assembled.
- Run native platform builds against the appropriate Windows, Apple,
  Android, Linux and BSD SDKs/toolchains before declaring those paths
  platform-verified.
- Keep full Audio Engine testing deferred until the agreed 1.0v milestone.

======================================================================
END OF REPAIR-008
======================================================================


======================================================================
CORE-AUDIT-008 — DIRECT TYPED PCM CONVERSION / TYPED
INTERLEAVE-DEINTERLEAVE RANGE VALIDATION
======================================================================

REPAIR-009 — Guard direct typed conversion and planar PCM entry points
------------------------------------------------------------------------

Input and parent:
- User-provided partial source:
  miniaudio_batch_s1_to_s45.c
- Original input SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent working copy:
  miniaudio_batch_s1_to_s45_fixed_v6.c
- Parent SHA-256:
  3291a9d8b0524932ea7aea778adb23ae8027253b8e9c8f727e7b3bb14bfd92c7
- Upstream reference:
  miniaudio v0.11.26
  commit 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
  header blob b8f61372d97c88b54b97227a5d1d60902726b8e4

Upstream/source audit:
- The exact upstream header at the commit above was inspected.
- All 25 public direct typed ma_pcm_*_to_* conversion functions were
  present without a source/destination byte-range guard.
- All 10 typed ma_pcm_interleave_* / ma_pcm_deinterleave_* entry points
  were present without an aggregate checked sample-count / byte-range
  guard.
- The audited public conversion set is:
  u8, s16, s24, s32 and f32 as source formats crossed with the five
  destination formats.
- The planar set is interleave and deinterleave for u8, s16, s24, s32
  and f32.
- The direct s24 conversion routines and s24 planar indexing use
  three-byte sample offsets; count-derived multiplication therefore
  needs to be validated before dispatch/loop entry.
- fixed_v6 already contained the aggregate range checks and channel
  pointer checks added to the raw f32 interleave/deinterleave wrappers
  in REPAIR-008. The f32 wrappers are included here for a consistent
  pointer-array-span check and a unified audit of all ten typed planar
  entry points.

Changes in the independent fixed_v7 working copy:
1. Direct typed conversion entry points (25/25):
   - Added ma_pcm_conversion_range_is_valid().
   - Every public ma_pcm_<source>_to_<destination>() wrapper now checks
     both sampleCount * sourceBytesPerSample and
     sampleCount * destinationBytesPerSample before dispatching to its
     reference, optimized, SSE2 or NEON path.
   - The checks use ma_get_pcm_sample_range_size(), which rejects both
     ma_uint64 multiplication overflow and ranges larger than MA_SIZE_MAX.
   - This also protects copy-style same-format functions whose byte
     count was previously calculated directly, including u8->u8,
     s16->s16, s24->s24, s32->s32 and f32->f32.
   - The conversion arithmetic, sample scaling and dither algorithms
     were not changed in this repair.

2. Typed interleave/deinterleave entry points (10/10):
   - Added ma_pcm_channel_pointer_array_is_addressable() to validate
     channels * sizeof(void*) before indexing the planar pointer array.
   - All ten wrappers now validate the top-level pointers, non-zero
     channel count, frame-derived sample count and total byte range
     before entering the typed implementation.
   - All channel pointers are checked before the first destination
     write. A null pointer in a later channel therefore cannot leave
     earlier channels partially modified.
   - The checks use each format's actual sample width: 1 byte for u8,
     sizeof(ma_int16) for s16, 3 bytes for s24, sizeof(ma_int32) for s32,
     and sizeof(float) for f32.
   - No arbitrary MA_MAX_CHANNELS limit was introduced.
   - These are void APIs, so invalid ranges or missing required pointers
     cause an early no-op; their signatures were not changed.

Files:
- Corrected independent working copy:
  miniaudio_batch_s1_to_s45_fixed_v7.c
- SHA-256:
  9cf7300f0a2f54c41e97dae1f97f55b9f5b2cb489973e65dea2158a63c61560a
- Incremental diff from fixed_v6 to fixed_v7:
  miniaudio_pcm_range_repair.diff
- Incremental diff SHA-256:
  6fde18cc6f3c287ddd7ddb3f963192d7cbbd6bf2911a33586e79c36ec885f9c2
- Full diff from original S1-S45 input to fixed_v7:
  miniaudio_batch_s1_to_s45_fixed_v7_full.diff
- Full diff SHA-256:
  490cc4e93aea486d01cbe157a926d034c14b0b6a4a96eb1dc528c55eb252bfdb
- Targeted range/entry-point regression:
  miniaudio_pcm_range_repair_entrypoints_test.c
- Test SHA-256:
  3b9fe79a0f01e2ff78ee3fe6980d5ff3b1d2abfe30ea6accefbdfb0faff20822
- Normal-data compatibility test:
  miniaudio_pcm_conversion_compatibility_test.c
- Compatibility test SHA-256:
  5a8e57be2df4111092c5cc8b8ebcf5bbdd29390e605fd46e716667fa8554b898
- Inherited DSP regression test rebuilt against fixed_v7:
  miniaudio_pcm_range_repair_regression_test.c
- Regression test SHA-256:
  60693d6bf16d88fe22ef8bb545d06f45147abd14a2e0d39e07cb96900ca5d372
- C89 / i386 freestanding range-helper compile harness:
  miniaudio_pcm_range_i386_compile.c
- i386 harness SHA-256:
  7eb888196ca0e82f8d976118574e40447b7666fd5307eca6d31c163eb44e2c15
- Artifact checksums:
  miniaudio_pcm_range_repair.sha256

Validation performed:
1. Static coverage:
   - Confirmed 25/25 direct typed conversion wrappers contain the
     source-and-destination range guard.
   - Confirmed 10/10 typed interleave/deinterleave wrappers contain
     aggregate sample-range and channel-pointer-array checks.
2. Targeted range tests:
   - 52 checks passed; zero failures.
   - Covered all 25 direct converters except one unrepresentable test
     case described below, both interleave and deinterleave for all five
     formats, overflowing frameCount * channels, representable sample
     counts whose aggregate byte range exceeds MA_SIZE_MAX, and
     null-channel atomicity (no partial output writes).
   - One test was skipped on the 64-bit host: u8->u8 has a one-byte
     source and destination range, so no ma_uint64 count can exceed
     64-bit SIZE_MAX by multiplication. On a 32-bit size_t target the
     corresponding count-overflow case is representable and is covered
     by the helper compile harness, but no 32-bit runtime test is claimed.
   - Result:
       PCM_RANGE_ENTRYPOINT_CHECKS=52
       PCM_RANGE_ENTRYPOINT_SKIPS=1
       PCM_RANGE_ENTRYPOINT_FAILURES=0
       PCM_RANGE_ENTRYPOINT_RESULT=PASS
3. Configuration variants:
   - C23 default: PASS (52 checks).
   - C23 with MA_NO_STDINT: PASS (52 checks).
   - C23 with MA_MAX_CHANNELS=32: PASS (52 checks).
   - C23 with MA_NO_THREADING: PASS (52 checks).
   - C23 with MA_USE_REFERENCE_CONVERSION_APIS: PASS (52 checks).
4. Sanitizers:
   - AddressSanitizer, UndefinedBehaviorSanitizer and
     float-cast-overflow were enabled together with leak detection.
   - Result: 52 checks passed; no sanitizer diagnostics.
5. Existing DSP regression:
   - The 62-check REPAIR-008 regression suite was rebuilt against
     fixed_v7.
   - Result:
       DSP_PROCESSING_CHECKS=62
       DSP_PROCESSING_FAILURES=0
       DSP_PROCESSING_RESULT=PASS
6. Valid-data compatibility:
   - All 25 direct typed conversion functions were run on ordinary
     finite/integer sample vectors with dither disabled.
   - All five planar formats were interleaved and deinterleaved and
     checked for byte-exact round-trip.
   - fixed_v6 and fixed_v7 produced the same compatibility hash:
       012AA0F4B83E59BD
   - Thus the tested ordinary conversion and planar PCM output remained
     byte-identical; only invalid-range/null-channel calls now return
     before access.
7. C89 / 32-bit compile compatibility:
   - A freestanding helper harness compiled and linked under GCC -m32,
     -std=c89, -Wall, -Wextra, -Wpedantic, -Wconversion,
     -Wsign-conversion and -Werror (with -Wno-long-long).
   - The output was confirmed as a statically linked i386 ELF.
   - The full S1-S45 test translation unit could not be compiled for
     -m32 because the host lacks the 32-bit libc headers
     (bits/libc-header-start.h).
   - No i386 runtime pass is claimed.
8. Strict warnings and scope:
   - The strict syntax-only compile reported 46 warnings in other
     pre-existing portions of the partial source.
   - No warning was reported in the newly added range helpers or the
     modified conversion/interleave/deinterleave wrappers.
   - This is not a warning-free full-header build.
   - No complete miniaudio build, native platform SDK build, actual
     audio-device/backend runtime test or Audio Engine integration test
     was performed.

Compatibility and behavior notes:
- No public function signature or public structure layout was changed.
- Valid input behavior was byte-identical in the tested compatibility set.
- The new early returns affect only inputs whose computed source/output
  ranges cannot be represented/addressed or whose required channel
  pointers are null.
- The S1-S45 source remains a partial working fragment, not a replacement
  for the complete upstream miniaudio.h.
- All changes remain in an independent fixed_v7 working copy. Neither
  the original upload nor upstream miniaudio was modified.
- Full Audio Engine testing remains deferred until the agreed 1.0v
  milestone.

Remaining follow-up:
- Continue auditing the remaining non-conversion PCM processing APIs
  and any typed variants present in later source chunks.
- Review all range guards together after full-header assembly to check
  for inconsistent validation policy or missed wrappers.
- Run native builds against the appropriate Windows, Apple, Android,
  Linux and BSD SDKs/toolchains before declaring those paths verified.
- Keep full Audio Engine testing deferred until the agreed 1.0v milestone.

======================================================================
END OF REPAIR-009
======================================================================


======================================================================
CORE-AUDIT-009 — PCM POINTER OFFSETS / GENERIC AND PCM RING-BUFFER
SUBBUFFER LAYOUT
======================================================================

REPAIR-010 — Validate null bases, stored strides and subbuffer spans
------------------------------------------------------------------------

Input and parent:
- User-provided partial source:
  miniaudio_batch_s1_to_s45.c
- Original input SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent working copy:
  miniaudio_batch_s1_to_s45_fixed_v7.c
- Parent SHA-256:
  9cf7300f0a2f54c41e97dae1f97f55b9f5b2cb489973e65dea2158a63c61560a
- Upstream reference:
  miniaudio v0.11.26
  commit 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
  header blob b8f61372d97c88b54b97227a5d1d60902726b8e4

Confirmed baseline problems reproduced against fixed_v7:
1. PCM frame offset helpers:
   - ma_offset_pcm_frames_ptr() and
     ma_offset_pcm_frames_const_ptr() performed pointer arithmetic even
     when the base pointer was NULL.
   - A NULL base with a valid non-zero frame offset returned a non-NULL
     pointer value instead of failing safely.
   - The original S1-S45 implementation also multiplied
     offsetInFrames * bytesPerFrame without checked arithmetic. Earlier
     range work had already added the checked byte calculation; this
     repair adds the missing base-pointer validation.
2. Generic ring-buffer preallocated stride narrowing:
   - ma_rb stores subbufferStrideInBytes as ma_uint32, while
     ma_rb_init_ex() accepts size_t.
   - The preallocated-buffer branch narrowed the supplied size_t stride
     without checking that it fitted ma_uint32.
   - On a 64-bit host, stride 0x100000000 was accepted and stored as 0.
     The getter then reported the default subbuffer size, not the
     requested stride.
3. Caller-owned subbuffer layout addressability:
   - The preallocated-buffer branch did not validate the complete span
     of all subbuffers.
   - On a 32-bit target, (subbufferCount - 1) * stride + subbufferSize
     could exceed SIZE_MAX, making valid-index subbuffer offsets
     unrepresentable.
4. Ring-buffer subbuffer pointer access:
   - ma_rb_get_subbuffer_ptr() checked pRB but did not check pBuffer.
     With a NULL base and non-zero offset it returned a non-NULL pointer
     obtained from NULL-base pointer arithmetic.
   - It also did not reject subbufferIndex >= subbufferCount.
5. Ring-buffer offset multiplication:
   - ma_rb_get_subbuffer_offset() multiplied subbufferIndex by stride
     without checking the product or whether the final subbuffer extent
     remained representable.

These baseline observations were independently reproduced:
- NULL_PCM_OFFSET=NONNULL
- NULL_CONST_PCM_OFFSET=NONNULL
- RB_WIDE_PREALLOC_STRIDE_RESULT=0 (MA_SUCCESS)
- RB_STORED_STRIDE=0 after truncating the requested 0x100000000
- RB_NULL_BASE_SUBBUFFER=NONNULL

Upstream/source comparison:
- The exact upstream definitions at commit
  877ea4a7c2601c7b0f2a44e83dfac42e6470fea6 were inspected.
- The upstream offset helpers directly apply ma_offset_ptr() after
  multiplying frame offset by bytes per frame.
- The upstream ma_rb_init_ex() preallocated path narrows the stride to
  ma_uint32 without a representability or aggregate-span check.
- The upstream ma_rb_get_subbuffer_ptr() checks pRB only, then performs
  pointer arithmetic on the supplied pBuffer.
- The upstream ma_rb_get_subbuffer_offset() multiplies index by stride
  without checked arithmetic.

Changes in the independent fixed_v8 working copy:
1. PCM frame offset helpers:
   - Both mutable and const offset helpers now return NULL immediately
     when the base pointer is NULL.
   - They retain the checked frame-to-byte range calculation introduced
     by the earlier range repair.
2. Preallocated ring-buffer layout:
   - Added ma_rb_preallocated_span_is_addressable().
   - It validates:
       (subbufferCount - 1) * effectiveStride + subbufferSize
     against the supplied addressable-size limit without overflowing.
   - A zero stride is interpreted consistently with
     ma_rb_get_subbuffer_stride(): effective stride equals subbuffer size.
   - When a caller-owned buffer is supplied, ma_rb_init_ex() now rejects
     strides that cannot fit the public ma_uint32 storage field.
   - It validates the complete span against MA_SIZE_MAX before zeroing
     or otherwise modifying the output ma_rb object.
   - A too-wide stored stride returns MA_INVALID_ARGS; an aggregate span
     that cannot be addressed returns MA_TOO_BIG.
3. 32-bit-compatible arithmetic:
   - The new preallocated-span helper uses size_t arguments and
     size_t division, not ma_uint64 division.
   - An initial 64-bit-division formulation was rejected after the i386
     link test exposed an unwanted __udivdi3 dependency.
   - The final helper compiles and links in the C89 freestanding i386
     harness without undefined helper symbols.
4. Subbuffer offset and pointer helpers:
   - ma_rb_get_subbuffer_offset() checks that the index-derived offset
     and complete subbuffer extent fit in MA_SIZE_MAX before multiplying.
     It returns 0 when the requested arithmetic is not representable.
   - ma_rb_get_subbuffer_ptr() now rejects a NULL rb, NULL base pointer,
     out-of-range subbuffer index, zero stride, or unrepresentable
     subbuffer span before pointer arithmetic.
   - ma_pcm_rb_get_subbuffer_ptr() inherits the checked behavior through
     its generic ring-buffer call.
5. Related API review:
   - ma_copy_pcm_frames(), ma_silence_pcm_frames(), sample clipping,
     sample volume-factor processing, PCM-frame wrappers, clip-and-volume
     functions and ma_mix_pcm_frames_f32() were reviewed in this pass.
     Their previously added range checks already cover the corresponding
     sample and byte calculations; no additional patch was needed here.
   - ma_copy_and_apply_volume_factor_per_channel_f32() already validates
     a non-zero frame/channel sample range before indexing the channel
     gains. Because frameCount must be non-zero before the loop and each
     gain is one float per channel, the checked frame sample range also
     bounds the channel-gain array's representable byte count. No
     redundant guard was added.
   - No public function signature or public structure layout changed.

Files:
- Corrected independent working copy:
  miniaudio_batch_s1_to_s45_fixed_v8.c
- SHA-256:
  8b0fedb9fca6a51a0521dfdd081c7cdb8cd43c1321823849718516278f64d610
- Incremental diff from fixed_v7 to fixed_v8:
  miniaudio_pcm_processing_range_repair.diff
- Incremental diff SHA-256:
  6adaad5bdbef41e140684d30c9c1aa609cc9a0d0df2d9e76f48c43428d38f072
- Full diff from original S1-S45 input to fixed_v8:
  miniaudio_batch_s1_to_s45_fixed_v8_full.diff
- Full diff SHA-256:
  9efdef017ce5d0185a2c0a691948e9a5016140dc63f1c49abfde2da2a8dabe0a
- Focused PCM pointer/ring-buffer regression:
  miniaudio_pcm_processing_range_regression_test.c
- Test SHA-256:
  f82faed775bb6e7dd3f00f4b968aa835da27c8d50665cdccdd0c28fa4a8ac4f3
- Fixed_v8 version of the typed PCM range regression:
  miniaudio_pcm_range_repair_entrypoints_fixed_v8_test.c
- Test SHA-256:
  d36421a91aaacb319a4003bb6f8a8b050fdaa7c9475e958156eeff646884c04c
- Fixed_v8 version of the DSP regression:
  miniaudio_pcm_range_repair_regression_fixed_v8_test.c
- Test SHA-256:
  0bdcacf3ea1fbf6efedf7913693080696cd5739c2eeb6b04c46ec70292813633
- C89 / i386 freestanding helper compile harness:
  miniaudio_pcm_processing_i386_compile.c
- i386 harness SHA-256:
  0a40db25534f5b8098d9f4d86861e73e3cc37e7e7e53168cc3030a69f6d493c0
- fixed_v7 baseline reproducer:
  miniaudio_pcm_processing_extended_baseline.c
- Baseline reproducer SHA-256:
  f6ebec27a42f781ec58d57ad31142e4dbeaa3bac28035ad9b9028a06a59a23ea
- Captured baseline output:
  miniaudio_pcm_processing_extended_baseline.txt
- Validation log:
  miniaudio_pcm_processing_validation.txt
- Validation log SHA-256:
  fcde5060b06ac57bbf36049f6a9bd2e9a7fb60e849e94e69efd35a4e7d571ab9
- Artifact checksums:
  miniaudio_pcm_processing_range_repair.sha256

Validation performed:
1. Focused regression:
   - 29 checks passed; zero failures.
   - Covered NULL mutable/const PCM offsets at zero and non-zero frame
     offsets, valid offsets, invalid formats/channels, oversized
     preallocated stride rejection without modifying pRB, valid strided
     preallocated layouts, subbuffer pointer bounds, overflow-safe
     subbuffer offsets and 32-bit span-limit boundary cases.
   - Result:
       PCM_PROCESSING_RANGE_CHECKS=29
       PCM_PROCESSING_RANGE_FAILURES=0
       PCM_PROCESSING_RANGE_RESULT=PASS
2. Configuration variants:
   - C23 default: PASS (29 checks).
   - C23 with MA_NO_STDINT: PASS (29 checks).
   - C23 with MA_MAX_CHANNELS=32: PASS (29 checks).
   - C23 with MA_NO_THREADING: PASS (29 checks).
   - C23 with MA_USE_REFERENCE_CONVERSION_APIS: PASS (29 checks).
3. Previous regression suites rebuilt against fixed_v8:
   - Typed conversion/interleave range suite:
       PCM_RANGE_ENTRYPOINT_CHECKS=52
       PCM_RANGE_ENTRYPOINT_SKIPS=1
       PCM_RANGE_ENTRYPOINT_FAILURES=0
       PCM_RANGE_ENTRYPOINT_RESULT=PASS
     The one skip remains the u8->u8 size-overflow case that cannot
     exceed 64-bit SIZE_MAX with a ma_uint64 sample count.
   - DSP processing suite:
       DSP_PROCESSING_CHECKS=62
       DSP_PROCESSING_FAILURES=0
       DSP_PROCESSING_RESULT=PASS
   - Both suites also pass with MA_USE_REFERENCE_CONVERSION_APIS.
4. Sanitizers:
   - AddressSanitizer, UndefinedBehaviorSanitizer, float-cast-overflow
     and pointer-overflow enabled together.
   - Leak detection enabled.
   - Result: 29 checks passed; no sanitizer diagnostics.
5. Valid-data compatibility:
   - PCM typed conversion and planar interleave/deinterleave compatibility
     test passed on fixed_v7 and fixed_v8.
   - Both outputs were identical:
       PCM_COMPATIBILITY_HASH=012AA0F4B83E59BD
6. C89 / 32-bit compile compatibility:
   - The freestanding helper harness compiled and linked with GCC -m32,
     -std=c89, -Wall, -Wextra, -Wpedantic, -Wconversion,
     -Wsign-conversion and -Werror (with -Wno-long-long for test
     constants).
   - Output confirmed as a statically linked i386 ELF.
   - nm -u reported no undefined symbols, including no __udivdi3.
   - The i386 executable was not run on this host. Compile/link only is
     claimed, not a 32-bit runtime pass.
7. Strict warnings and scope:
   - Strict syntax-only compile of the partial source reported 46
     warnings in pre-existing source areas.
   - No warning was emitted on the new span helper, offset null checks,
     preallocated-layout validation statements or new subbuffer guards.
   - This is not a warning-free full-header build.
   - No complete miniaudio build, native platform SDK build, actual
     audio-device/backend runtime test or Audio Engine integration test
     was performed.

Compatibility and behavior notes:
- Valid frame offsets and valid ring-buffer subbuffer access remain
  unchanged in the tested set.
- Invalid NULL bases now return NULL instead of producing a non-NULL
  pointer through null-base arithmetic.
- Unrepresentable preallocated strides/layouts are rejected before
  modifying the caller's output ma_rb object.
- Out-of-range subbuffer pointer requests now return NULL.
- The S1-S45 source is still a partial working fragment, not a complete
  replacement for upstream miniaudio.h.
- All changes remain in an independent fixed_v8 working copy. Neither
  the original upload nor upstream miniaudio was modified.
- Full Audio Engine testing remains deferred until the agreed 1.0v
  milestone.

Remaining follow-up:
- Continue auditing additional PCM/data-source read/write and resampling
  paths in the remaining source chunks for count, byte-range and pointer
  offset calculations.
- Review all range and pointer guards together after full-header
  assembly, to identify policy inconsistencies or missed entry points.
- Run native builds against the appropriate Windows, Apple, Android,
  Linux and BSD SDKs/toolchains before declaring those paths verified.
- Keep full Audio Engine testing deferred until the agreed 1.0v milestone.

======================================================================
END OF REPAIR-010
======================================================================


======================================================================
CORE-AUDIT-010 — DATA SOURCE / DECODER / RESAMPLER COUNT AND RANGE
SAFETY
======================================================================

REPAIR-011 — Check frame arithmetic, callback counts and relative ranges
------------------------------------------------------------------------

Input and parent:
- User-provided partial source:
  miniaudio_batch_s1_to_s45.c
- Original input SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent working copy:
  miniaudio_batch_s1_to_s45_fixed_v8.c
- Parent SHA-256:
  8b0fedb9fca6a51a0521dfdd081c7cdb8cd43c1321823849718516278f64d610
- Upstream reference:
  miniaudio v0.11.26
  commit 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
  header blob b8f61372d97c88b54b97227a5d1d60902726b8e4

Confirmed baseline problems reproduced against fixed_v8:
1. Resampler frame-count arithmetic:
   - ma_linear_resampler_get_required_input_frame_count() multiplied
     outputFrameCount by the integer/fractional advance terms and added
     the results without overflow checks.
   - ma_linear_resampler_get_expected_output_frame_count() multiplied
     inputFrameCount by the output rate and calculated preliminary input
     consumption with further unchecked products and additions.
   - ma_calculate_frame_count_after_resampling() used the same general
     unchecked multiply/divide and add-one logic.
   - Initialized resamplers with very large counts produced wrapped
     results while returning MA_SUCCESS. The regression compares actual
     initialized configurations, including their gcd-reduced rates,
     against an independent __uint128_t arithmetic reference.
2. Resampler processing byte ranges:
   - The linear and generic resampler process wrappers accepted frame
     counts without first validating the corresponding format/channel
     byte ranges when the input/output buffer pointer was non-NULL.
3. Data Source callback count contracts:
   - A read callback could report more frames than requested. The
     caller-side code accumulated the returned count without first
     rejecting the impossible callback result.
   - The discard-read callback path likewise needed a bound check.
4. Data Source range-relative seek:
   - frameIndex is relative to rangeBegInFrames, but the old seek
     validation compared frameIndex with the absolute rangeEndInFrames.
   - With an active range beginning above zero, this could accept a
     relative seek beyond the range and then calculate an unchecked
     absolute seek target.
5. Loop-point range invariant:
   - Loop points are documented relative to rangeBegInFrames.
   - The old setter could accept loopBegInFrames beyond the active
     range length, then clamp a finite loop end to the range length,
     leaving loopBegInFrames > loopEndInFrames.
   - Reproduction with range [100,200], loop begin 101 and loop end 150
     returned success and stored LOOP_BEG=101, LOOP_END=100.
6. Decoder cursor tracking:
   - ma_decoder_read_pcm_frames() incremented readPointerInPCMFrames
     without first proving that the requested frame count could be
     represented when added to the current cursor.
   - Decoder output byte ranges also needed checking before conversion
     or writing when an output buffer was supplied.
7. Decoder seek with no cursor callback:
   - ma_decoder_seek_to_pcm_frame() ignored the result of
     ma_data_source_get_cursor_in_pcm_frames().
   - When the backend did not implement cursor retrieval, that function
     set the output cursor to zero and returned MA_NOT_IMPLEMENTED.
     The old code treated this zero as a confirmed current cursor and
     could skip a requested seek to frame zero.
   - Reproduction:
       BASELINE_NO_CURSOR_SEEK_RESULT=0
       SEEK_CALLS=0
       DECODER_CURSOR=500
8. Seconds-to-frame conversion and frame-to-seconds reporting:
   - Negative, NaN, infinite or too-large seconds values could reach
     floating-point to ma_uint64 conversion without a representability
     check.
   - Converting a ma_uint64 frame count to ma_int64 before reporting
     seconds could be implementation-defined for values above INT64_MAX.

Changes in the independent fixed_v9 working copy:
1. Checked resampler count arithmetic:
   - Added checked unsigned addition and a quotient/remainder
     multiply-divide helper for ma_uint64 values multiplied/divided by
     ma_uint32 rates.
   - The remainder product is bounded by two 32-bit factors; the main
     quotient product and all accumulated terms are checked separately.
   - ma_linear_resampler_get_required_input_frame_count() now checks
     whole and fractional input advances, fractional carry and final
     additions.
   - ma_linear_resampler_get_expected_output_frame_count() now checks
     preliminary output and input-consumption arithmetic. If a
     preliminary input count cannot be represented, that count is
     necessarily greater than any representable available input count,
     so the optional extra output frame is not added.
   - Added an internal checked frame-count conversion helper used by
     decoder seek and length paths.
   - The legacy ma_calculate_frame_count_after_resampling() signature
     remains unchanged. Since it has no error return, it preserves the
     historical zero result for zero/invalid rates or zero input and
     saturates to UINT64_MAX when checked arithmetic cannot represent
     the result. Decoder internals use the checked result-returning
     helper instead.
2. Resampler process ranges:
   - The linear resampler validates input and output frame byte ranges
     before dispatch when the corresponding data pointer is non-NULL.
   - The generic resampler validates non-NULL input/output ranges and
     rejects a non-NULL output with no output frame-count pointer.
3. Data Source reads:
   - Validate the requested output frame byte range when the source
     format can be resolved and an output buffer is supplied.
   - Reject callback-reported frames greater than the requested count
     with MA_INVALID_DATA before accumulating the invalid count.
   - Apply equivalent count validation to the discard-read callback.
   - Check the relative cursor-to-absolute range addition and finite
     loop-end translation before using the resulting frame positions.
4. Range-relative seek:
   - Validate frameIndex against rangeEndInFrames - rangeBegInFrames.
   - Use checked addition to obtain the absolute backend seek position.
   - Reject malformed ranges and unrepresentable absolute positions.
5. Loop-point invariant:
   - Validate the active range ordering.
   - Reject loopBegInFrames greater than the range length before changing
     either stored loop point.
   - Preserve the existing finite loop-end policy: a finite end beyond
     the absolute rangeEnd is rejected; an end that passes that check
     but exceeds the relative range length is clamped to that length.
   - Preserve the UINT64_MAX sentinel for end-of-range.
6. Seconds conversions:
   - Added a finite/non-negative/range-checked seconds-to-frame helper.
   - Reused it for Data Source seek-seconds and seek-to-second paths.
   - Frame-to-seconds reporting now converts the unsigned frame count
     directly to float rather than first narrowing it to ma_int64.
7. Decoder:
   - Guard the requested cursor advance against ma_uint64 overflow.
   - Validate the output byte range before processing when pFramesOut
     is non-NULL.
   - Decoder seek skips a backend seek only when cursor retrieval
     succeeds and confirms the backend is already at the requested
     internal frame. MA_NOT_IMPLEMENTED is treated as unknown cursor
     state, not as proof that the cursor is zero.
   - Decoder seek/length resampling use the checked conversion helper.
8. No public function signatures or public structure layouts changed.

Files:
- Corrected independent working copy:
  miniaudio_batch_s1_to_s45_fixed_v9.c
- SHA-256:
  98a5865024282256da4375a1107f09665fac6cd8c6a05bd8b848d91ef57a31ad
- Incremental diff from fixed_v8 to fixed_v9:
  miniaudio_io_resampler_repair.diff
- Incremental diff SHA-256:
  02a86067fffada6a7c7c2bcc5b62193851f7190aa94bf8874ace076ef979a594
- Full diff from original S1-S45 input to fixed_v9:
  miniaudio_batch_s1_to_s45_fixed_v9_full.diff
- Full diff SHA-256:
  7fd5f044a6913c0470ab97422c1dc70a12d7a731c60d14a7e038185db01bf582
- Data Source / Resampler regression:
  miniaudio_io_resampler_regression_test.c
- Test SHA-256:
  3301fcaeb514411dcf0479e32f59b856b820f53c5ef7172c86e8f963965b7fe9
- Decoder regression (Decoder enabled; external codec integrations disabled):
  miniaudio_decoder_io_regression_test.c
- Test SHA-256:
  ea9485932b3ca01d688863d57555de9b8473acce51dc351cebadadb1a18341b6
- Updated prior PCM pointer/ring-buffer regression:
  miniaudio_pcm_processing_range_regression_fixed_v9_test.c
- Test SHA-256:
  71de908f10b5cf4ab2b86379c0534ee601fbb3ce36cad9e165c5a9ac12e292d9
- Updated typed PCM entry-point regression:
  miniaudio_pcm_range_repair_entrypoints_fixed_v9_test.c
- Test SHA-256:
  8c7d5f7c68c9e764d1ee9693ba2d31dfdb29d8ca6adf773fab080e70209b858d
- Updated DSP regression:
  miniaudio_pcm_range_repair_regression_fixed_v9_test.c
- Test SHA-256:
  695cbe89ff350b8e39f74024fb49c6244361f0c7a899b656c42de1aefa87d626
- C89 / i386 helper compile source:
  miniaudio_io_resampler_i386_compile.c
- Test SHA-256:
  f95a98385cb96af0973aaa2118877b79f2ca588fe7076422da5f963556ddffc8
- fixed_v8 loop-point baseline reproducer:
  miniaudio_io_resampler_loop_baseline_fixed_v8.c
- SHA-256:
  1294b35a19add99e70b849cfbe1c9f9eecffa556dc4f40c858186ba9cf0ce25e
- fixed_v8 Decoder no-cursor baseline reproducer:
  miniaudio_decoder_seek_baseline_fixed_v8.c
- SHA-256:
  44dc4fba4e77ee8d988be499846cb1126e1ef4bccb85751e461b412eab6658a1
- Baseline observations and fixed_v9 comparison:
  miniaudio_io_resampler_baseline_and_comparison.txt
- SHA-256:
  a434f9f2e07c9a162c79f80865b5ea663eadfc03aa21310037b5f9b2ca9593f7
- Validation report:
  miniaudio_io_resampler_validation.txt
- SHA-256:
  bb37eff196d189a92d92cb94e3e18cca42a5110043af1e2ade1e3a8af9dd447f
- Artifact checksums:
  miniaudio_io_resampler_repair.sha256

Validation performed:
1. Data Source / Resampler:
   - 2,081 checks; zero failures.
   - C23 default, MA_NO_STDINT, MA_MAX_CHANNELS=32,
     MA_NO_THREADING, MA_USE_REFERENCE_CONVERSION_APIS all PASS.
   - The rate matrix uses initialized resampler configuration values
     after gcd reduction and compares wide-count arithmetic against an
     independent __uint128_t reference.
2. Decoder I/O:
   - 6 checks; zero failures.
   - The Decoder implementation was compiled enabled. Optional WAV,
     FLAC, MP3 and Vorbis integrations were disabled for this isolated
     regression; this is not a codec integration test.
   - The same five C23 configuration variants all PASS.
3. Earlier regression suites rebuilt against fixed_v9:
   - PCM pointer/ring-buffer range: 29 checks, zero failures.
   - Typed PCM conversion/interleave: 52 checks, zero failures,
     one u8->u8 size-overflow case skipped because it cannot exceed
     64-bit SIZE_MAX with a ma_uint64 count.
   - DSP processing: 62 checks, zero failures.
4. Sanitizers:
   - AddressSanitizer, UndefinedBehaviorSanitizer,
     float-cast-overflow and pointer-overflow were enabled with leak
     detection.
   - All five test suites above passed with no sanitizer diagnostics.
5. Valid resampler compatibility:
   - A separate valid-data resampler processing test produced the same
     output hash on fixed_v8 and fixed_v9:
       RESAMPLER_COMPAT_HASH=7347D66A95173824
6. Strict diagnostics:
   - Strict syntax-only C23 compile completed successfully.
   - 41 conversion/sign-conversion warnings remain in pre-existing
     portions of the partial source.
   - No warning was reported in the newly modified checked arithmetic,
     Resampler count, Data Source read/seek/loop, seconds conversion,
     or Decoder read/seek/length logic.
   - This is not a warning-free complete-header build.
7. C89 / 32-bit compile-only:
   - The helper source compiled successfully to an ELF i386 relocatable
     object using -std=c89, -Wall, -Wextra, -Wpedantic, -Wconversion,
     -Wsign-conversion and -Werror.
   - Linking was not completed because the host lacks a compatible
     32-bit libgcc archive. nm shows unresolved __udivdi3 and
     __umoddi3 references in the object.
   - No i386 link or runtime success is claimed.
8. Scope:
   - The S1-S45 input is a partial source fragment, not the complete
     upstream miniaudio.h.
   - No complete-header build, native platform SDK build, actual audio
     backend/device runtime test, or Audio Engine integration test was
     performed.
   - Full Audio Engine testing remains deferred until the agreed 1.0v
     milestone.

Compatibility and behavior notes:
- Valid resampler output remained byte-identical in the tested case.
- Corrected overflow cases now return MA_TOO_BIG through checked APIs,
  rather than returning a wrapped count as MA_SUCCESS.
- Invalid callback frame counts are rejected with MA_INVALID_DATA.
- Data Source frame indices remain relative to the active range and are
  translated to absolute backend positions with checked addition.
- Decoder cursor retrieval failure no longer suppresses a required seek.
- The partial S1-S45 source and upstream miniaudio were not modified.
- All changes remain in the independent fixed_v9 working copy.

Remaining follow-up:
- Continue with data converter cache and decoder internal buffer paths
  when the remaining relevant source chunks are available.
- Review all count and pointer guards together after full-header
  assembly, to find any remaining gaps or inconsistent policy.
- Run native Windows, Linux, Apple and Android SDK/toolchain builds
  before declaring those platform paths verified.
- Keep full Audio Engine testing deferred until the agreed 1.0v milestone.

======================================================================
END OF REPAIR-011
======================================================================


======================================================================
CORE-AUDIT-011 — DATA CONVERTER / DECODER INPUT CACHE /
CUSTOM RESAMPLER CONTRACTS
======================================================================

REPAIR-012 — Validate custom resampler counts and invalidate stale
              decoder prefetch after successful seek
------------------------------------------------------------------------

Input and parent:
- User-provided partial source:
  miniaudio_batch_s1_to_s45.c
- Original input SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent working copy:
  miniaudio_batch_s1_to_s45_fixed_v9.c
- Parent SHA-256:
  98a5865024282256da4375a1107f09665fac6cd8c6a05bd8b848d91ef57a31ad
- Upstream reference:
  miniaudio v0.11.26
  commit 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
  header blob b8f61372d97c88b54b97227a5d1d60902726b8e4

Confirmed baseline problems reproduced against fixed_v9:
1. Custom resampler count over-reporting:
   - ma_resampler_process_pcm_frames() passed caller-provided input and
     output capacities to a custom onProcess callback, then returned
     the callback's result without checking the updated counts.
   - A callback that increased both counts from 2 to 3 returned
     MA_SUCCESS, allowing impossible counts to propagate into caller-side
     offsets and cache arithmetic.
   - Baseline:
       INIT=0
       RESULT=0 IN_COUNT=3 OUT_COUNT=3
2. Decoder cache surviving a successful seek:
   - When the Decoder used pInputCache, ma_decoder_seek_to_pcm_frame()
     reset the data converter but did not invalidate inputCacheConsumed
     and inputCacheRemaining.
   - After a successful seek, the next read could therefore return
     samples prefetched from the previous backend position.
   - Baseline sample sequence returned old cached samples 2.0, 3.0
     after a successful seek to a new position.
3. Backend read-ahead confused with the logical Decoder cursor:
   - The backend cursor may be ahead of the Decoder's output cursor
     because the Decoder reads input frames into its cache before the
     caller consumes the corresponding output frames.
   - The old seek path compared the backend cursor with the requested
     internal frame. In a 2:1 conversion case the backend had read ahead
     to internal frame 4 while the Decoder's logical output cursor was
     only frame 1. A seek to logical output frame 2 was incorrectly
     skipped because the backend cursor already equalled internal frame
     4.
   - Baseline:
       READ1=0 N=1 OUT=0.0 ... CURSOR=4
       SEEK=0 SEEK_CALLS=0 CURSOR=4
       READ2=0 N=2 OUT=1.0,2.0 ...
4. Decoder cache invariants:
   - inputCacheConsumed and inputCacheRemaining were used in pointer
     offset and subtraction operations without an explicit check that
     each remained within inputCacheCap and that their combined span
     did not exceed it.
   - Callback-reported cache fill counts and Data Converter processed
     counts also needed explicit upper bounds before updating state.
5. Decoder source-format stability:
   - The slow Decoder path retrieved the backend format on each read,
     but the persistent input cache and Data Converter were configured
     using the format captured at initialization.
   - If a custom data source changed its format, channel count or sample
     rate after initialization, later cache offsets and converter
     assumptions could no longer describe the same data layout.
6. Required-input-count result:
   - The Decoder stack-buffer path called
     ma_data_converter_get_required_input_frame_count() without checking
     its result before using requiredInputFrameCount.
   - A failed query could therefore be treated as a valid count.
7. Stack-path returned counts:
   - The Decoder stack path needed to verify that the Data Converter did
     not claim more input frames than had been read into the intermediary
     buffer, or more output frames than the caller's remaining request.

Changes in the independent fixed_v10 working copy:
1. Custom resampler callback contract:
   - ma_resampler_process_pcm_frames() saves the original input and
     output frame capacities before invoking a custom onProcess callback.
   - After the callback returns, it rejects any input-consumed or
     output-produced count larger than the corresponding caller capacity.
   - An invalid report returns MA_INVALID_DATA and resets both supplied
     count outputs to zero so impossible values cannot propagate into
     caller-side cache arithmetic or pointer offsets.
   - The wrapper cannot undo output writes or internal backend state
     mutations already performed by a callback which violates its
     contract. The callback itself must still obey the supplied buffer
     capacities.
2. Decoder logical cursor and seek:
   - The Decoder's readPointerInPCMFrames is now the authority for
     determining whether a seek is a logical no-op.
   - If the requested output frame equals the Decoder's logical cursor,
     the function returns success without seeking or discarding valid
     prefetched data.
   - If the requested logical frame differs, the backend seek is issued
     even when its current cursor happens to equal the target internal
     frame due to read-ahead.
   - Only after a successful backend seek does the Decoder update its
     logical cursor, clear inputCacheConsumed/inputCacheRemaining and
     reset the Data Converter.
   - If the backend seek fails, the previous cursor, cache and converter
     state are preserved.
3. Decoder cache invariant checks:
   - Before reading from pInputCache, validate:
       inputCacheCap != 0
       inputCacheConsumed <= inputCacheCap
       inputCacheRemaining <= inputCacheCap - inputCacheConsumed
   - Validate processed input against the cache's remaining frames and
     available span before advancing the cache cursor.
   - Validate produced output against the caller's remaining output
     request before advancing Decoder totals or output pointers.
   - Validate backend-reported cache fill count against inputCacheCap.
4. Source format stability:
   - Each slow-path Decoder read now compares the backend's format,
     channel count and sample rate with the Data Converter's captured
     input configuration.
   - A changed source format returns MA_INVALID_DATA before reading
     data into a buffer whose layout was allocated for the old format.
5. Required input count and stack processing:
   - The Decoder now checks the result of
     ma_data_converter_get_required_input_frame_count() before using its
     output.
   - It validates actual input consumed against frames read into the
     stack intermediary buffer and validates actual output produced
     against the remaining Decoder request.
6. Related API review:
   - All six Data Converter execution paths were exercised with ordinary
     valid data: passthrough, format_only, channels_only, resample_only,
     resample_first and channels_first.
   - The common ma_data_converter_process_pcm_frames() entry point
     already had input/output frame-range checks in fixed_v9. This was
     verified in the full function body, so no duplicate guard or source
     change was added for that API.
   - No public function signature or public structure layout changed.

Files:
- Corrected independent working copy:
  miniaudio_batch_s1_to_s45_fixed_v10.c
- SHA-256:
  94d0780b5305d5c4e1fec8520285000ad95c740c767234d199c8a50793d03f3a
- Incremental diff from fixed_v9 to fixed_v10:
  miniaudio_converter_cache_repair.diff
- Incremental diff SHA-256:
  5cbab45511d34004d5c4b49c75aa80d32d82e58af9b846d3f8aa02d03b524f58
- Full diff from original S1-S45 input to fixed_v10:
  miniaudio_batch_s1_to_s45_fixed_v10_full.diff
- Full diff SHA-256:
  9a10814047ccc7b092344b9604f35fc9a837ec57f5cf7cd699197d712192f348
- New targeted regression:
  miniaudio_converter_cache_regression_test.c
- Test SHA-256:
  437f57394c524fb424ceb1c34b35d03c34be8a304ddfbab9cde1d7a6266969b9
- Custom resampler baseline reproducer and output:
  miniaudio_converter_backend_baseline_v9.c
  miniaudio_converter_backend_baseline_v9.txt
- Decoder stale-cache baseline reproducer and output:
  miniaudio_decoder_cache_seek_baseline_v9.c
  miniaudio_decoder_cache_seek_baseline_v9.txt
- Decoder read-ahead/seek-skip baseline reproducer and output:
  miniaudio_decoder_cache_skip_baseline_v9.c
  miniaudio_decoder_cache_skip_baseline_v9.txt
- Normal-data six-path compatibility test:
  miniaudio_converter_compatibility_test.c
- Compatibility outputs:
  miniaudio_converter_compatibility_v9.txt
  miniaudio_converter_compatibility_v10.txt
- Validation report:
  miniaudio_converter_cache_validation.txt
- Validation report SHA-256:
  da70292b27227edfafa1a721e9933f8284f516f1d849c199bf39cb434c1cc3c7
- Artifact checksum manifest:
  miniaudio_converter_cache_repair.sha256

Validation performed:
1. New targeted regression:
   - 26 checks; zero failures.
   - Result:
       CONVERTER_CACHE_CHECKS=26
       CONVERTER_CACHE_FAILURES=0
       CONVERTER_CACHE_RESULT=PASS
2. Configuration variants for the new regression:
   - C23 default: PASS (26 checks).
   - C23 with MA_NO_STDINT: PASS (26 checks).
   - C23 with MA_MAX_CHANNELS=32: PASS (26 checks).
   - C23 with MA_NO_THREADING: PASS (26 checks).
   - C23 with MA_USE_REFERENCE_CONVERSION_APIS: PASS (26 checks).
3. Earlier regression suites rebuilt and executed against fixed_v10:
   - Data Source / Resampler: 2,081 checks, zero failures.
   - Decoder I/O: 6 checks, zero failures.
   - PCM pointer / ring buffer: 29 checks, zero failures.
   - Typed PCM conversion / interleave: 52 checks, zero failures,
     one known u8->u8 size-overflow case skipped on the 64-bit host.
   - DSP processing: 62 checks, zero failures.
4. Sanitizers:
   - The new test and the five prior regression suites passed under
     AddressSanitizer, UndefinedBehaviorSanitizer, float-cast-overflow
     and pointer-overflow with leak detection enabled.
   - No sanitizer diagnostics were emitted.
5. Normal-data compatibility:
   - All six Data Converter execution paths produced the same frame
     counts and output bytes on fixed_v9 and fixed_v10.
   - In/out frame counts:
       passthrough:    128 / 128
       format_only:   128 / 128
       channels_only: 128 / 128
       resample_only: 128 / 118
       resample_first:128 / 118
       channels_first:128 / 118
   - Both builds produced:
       CONVERTER_COMPAT_HASH=B94F1EAC0B9A121E
       CONVERTER_COMPAT_RESULT=PASS
6. Strict diagnostics:
   - Strict C23 syntax-only compile completed.
   - 41 conversion/sign-conversion warnings remain in pre-existing
     portions of the partial source.
   - No warning was reported in the modified resampler wrapper,
     Decoder cache, Decoder seek or source-format consistency logic.
   - This is not a warning-free complete-header build.
7. Scope:
   - The S1-S45 source is a partial fragment, not the complete upstream
     miniaudio.h.
   - No complete-header build, native platform SDK build, audio-device
     or backend runtime test, codec integration test, or Audio Engine
     integration test was performed.
   - Full Audio Engine testing remains deferred until the agreed 1.0v
     milestone.
   - All changes remain in an independent fixed_v10 working copy.
     Neither the original upload nor upstream miniaudio was modified.

Remaining follow-up:
- Continue with Data Converter partial-error semantics and device-side
  input-cache paths, then review all converter/cache guards together.
- Review all changes after full-header assembly to detect inconsistent
  count semantics or missed entry points.
- Run native Windows, Linux, Apple and Android SDK/toolchain builds
  before declaring those platform paths verified.
- Keep full Audio Engine testing deferred until the agreed 1.0v milestone.

======================================================================
END OF REPAIR-012
======================================================================


======================================================================
CORE-AUDIT-011 — DATA CONVERTER PARTIAL-ERROR SEMANTICS /
DEVICE PLAYBACK-CAPTURE CACHE PATHS
======================================================================

REPAIR-013 — Preserve partial frame progress and propagate converter
              errors through device I/O
------------------------------------------------------------------------

Input and parent:
- User-provided partial source:
  miniaudio_batch_s1_to_s45.c
- Original input SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent working copy:
  miniaudio_batch_s1_to_s45_fixed_v10.c
- Parent SHA-256:
  94d0780b5305d5c4e1fec8520285000ad95c740c767234d199c8a50793d03f3a
- Upstream reference:
  miniaudio v0.11.26
  commit 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
  header blob b8f61372d97c88b54b97227a5d1d60902726b8e4

Confirmed baseline problems reproduced against fixed_v10:
1. Data Converter partial-progress reporting:
   - ma_data_converter_process_pcm_frames__resample_with_format_conversion()
     stopped after a resampler error without consistently accounting for
     valid input consumed and output produced during the failing call.
     With a custom backend that first consumed/produced 1 frame
     successfully, then consumed 3 and produced 2 before returning
     MA_IO_ERROR, the old wrapper reported only 1/1 instead of 4/3.
   - ma_data_converter_process_pcm_frames__resample_first() could replace
     a resampler error with the result of the following channel converter.
     In the reproduced test, the function then repeated backend calls
     and returned misleading frame counts.
   - ma_data_converter_process_pcm_frames__channels_first() did not
     consistently publish progress already made when a downstream
     operation returned an error.
   - The direct resample-only path serves as a control: it passes the
     resampler's per-call counts through, and it is tested over two
     successive calls (one valid partial success followed by an error).
2. Device playback cache:
   - ma_device__read_frames_from_client() broke immediately when the
     converter returned an error, before updating inputCacheConsumed,
     inputCacheRemaining and the amount of output already produced.
   - The unfilled part of the device output buffer was not guaranteed to
     be silent after a converter error.
   - The stack-intermediary path ignored the result of
     ma_data_converter_get_required_input_frame_count() before using the
     resulting count.
   - Cache counters were not explicitly validated against inputCacheCap
     at the helper boundary.
3. Device capture:
   - ma_device__send_frames_to_client() stopped on a converter error
     before forwarding valid partial output frames to the client callback.
   - Its return type was void, so the backend caller could not receive a
     converter error.
4. Duplex capture:
   - ma_device__handle_duplex_callback_capture() broke on converter
     error before committing valid partial output frames to the capture
     ring buffer.
   - It then returned MA_SUCCESS even when conversion had failed.
5. Duplex playback:
   - ma_device__handle_duplex_callback_playback() ignored the result of
     ma_data_converter_process_pcm_frames(), then updated cache counters
     as though the processing had succeeded.
   - It did not guarantee silence in the unfilled output tail on error.
   - Ring-buffer acquire failures were treated as if they were ordinary
     underruns, and a read count could be committed even when no
     successful acquisition had occurred.
6. Error propagation at device boundaries:
   - ma_device_handle_backend_data_callback() ignored the results of
     the duplex capture/playback helpers and the non-duplex read/send
     helpers, then returned MA_SUCCESS.
   - The default worker and platform backend helper call sites also
     ignored the read/send helper results.

Baseline reproduction against fixed_v10:
- Data Converter partial-error suite:
    CONVERTER_PARTIAL_ERROR_CHECKS=21
    CONVERTER_PARTIAL_ERROR_FAILURES=6
    CONVERTER_PARTIAL_ERROR_RESULT=FAIL
- Device cache / partial-error suite (19 focused checks):
    DEVICE_CACHE_PARTIAL_ERROR_CHECKS=19
    DEVICE_CACHE_PARTIAL_ERROR_FAILURES=13
    DEVICE_CACHE_PARTIAL_ERROR_RESULT=FAIL

Changes in the independent fixed_v11 working copy:
1. Data Converter partial-error semantics:
   - The resample-with-format-conversion path now converts any valid
     partial output through the post-format stage, accounts the input
     consumed/output produced by the failing resampler call, then returns
     the original error.
   - resample-first preserves the resampler result across the subsequent
     channel-converter call. It accounts the resampler's consumed input
     and produced output before returning an error.
   - If the channel-converter stage itself fails, the resample-first path
     reports the input already consumed and only output known to have
     reached the caller.
   - channels-first now publishes completed prior-iteration counts when
     channel conversion fails, and processes valid partial resampler
     output through post-format conversion before returning a resampler
     error.
   - Direct resample-only behavior remains delegated to the resampler;
     the new test verifies a valid partial-success call followed by a
     partial-error call with the correct per-call counts.
2. Device playback helper:
   - ma_device__read_frames_from_client() now returns ma_result.
   - It validates the requested output byte range and the playback
     input-cache invariant before use.
   - When conversion returns an error after partial progress, it updates
     cache consumed/remaining counters and the output pointer/count using
     the returned actual counts, then silences the remaining device
     output frames and propagates the error.
   - The stack-intermediary path checks the required-input-count result
     before using it and validates the counts returned by the converter.
   - Invalid cache state is rejected, and the requested output is
     silenced before returning.
3. Device capture helper:
   - ma_device__send_frames_to_client() now returns ma_result.
   - Valid partial converted frames are delivered to the client callback
     before a converter error is propagated.
   - Input pointer advancement uses the actual input frames consumed.
4. Duplex capture:
   - The helper validates the input frame range and returned per-call
     counts.
   - Valid partial output is committed to the PCM ring buffer before a
     converter error is returned.
   - Converter, acquire and commit errors are now propagated instead of
     being replaced with MA_SUCCESS.
5. Duplex playback:
   - Cache capacity/consumed/remaining are validated before access.
   - Actual consumed/produced counts update the cache and output pointer
     even when the converter returns an error.
   - The unfilled output tail is silenced on error or underrun.
   - A successful zero-frame ring-buffer read is treated as the normal
     no-data case and supplies silent capture input; an actual
     acquire/commit error is propagated. Only successfully acquired
     frames are committed as consumed.
6. Device result propagation:
   - ma_device_handle_backend_data_callback() now propagates read/send
     and duplex helper errors. For duplex it runs the available capture
     and playback halves and gives a capture error precedence over the
     playback result.
   - Updated the default worker, DirectSound capture/playback and OpenSL
     initial-playback call sites to handle the new internal result.
   - ma_device__read_frames_from_client() and
     ma_device__send_frames_to_client() are private static helpers; their
     return type change does not alter the public API.
   - The public backend callback now reports converter failures instead
     of unconditionally returning MA_SUCCESS.
7. No public structure layout or public function signature changed.

Files:
- Corrected independent working copy:
  miniaudio_batch_s1_to_s45_fixed_v11.c
- SHA-256:
  aea201ae500b11c87c957a3e2dcbc5d87ca6030841394bfa48cb2569d53d2ce2
- Incremental diff from fixed_v10 to fixed_v11:
  miniaudio_device_converter_partial_error_repair.diff
- Incremental diff SHA-256:
  3372dacd2c0aeb7dde6b149904a1940c0585999835836c37dfb9beef8709d400
- Full diff from original S1-S45 input to fixed_v11:
  miniaudio_batch_s1_to_s45_fixed_v11_full.diff
- Full diff SHA-256:
  fd23b945b195c8d9cb7fbc1af38a2be0d08d38662723b784b4251841b3c4803b
- Data Converter partial-error regression:
  miniaudio_converter_partial_error_test.c
- Test SHA-256:
  a209d7f5676adcb82a0eb8c55ab86a88f139c697f74b11a66b8a7b972a0312c6
- Device Playback/Capture cache regression:
  miniaudio_device_cache_partial_error_test.c
- Test SHA-256:
  79b94bdc02a0b9bb35ca3ab4dbcb392c4e510b1dfbeae5896fa74082f7130c35
- Data Converter baseline against fixed_v10:
  miniaudio_converter_partial_error_baseline_fixed_v10.c
  miniaudio_converter_partial_error_baseline_fixed_v10.txt
- Device baseline against fixed_v10:
  miniaudio_device_cache_partial_error_baseline_fixed_v10.c
  miniaudio_device_cache_partial_error_baseline_fixed_v10.txt
- Valid-data compatibility outputs:
  miniaudio_converter_compatibility_fixed_v10.txt
  miniaudio_converter_compatibility_fixed_v11.txt
- Focused validation outputs:
  miniaudio_converter_partial_error_fixed_v11_validation.txt
  miniaudio_device_cache_partial_error_fixed_v11_validation.txt
  miniaudio_device_converter_partial_error_validation.txt
  miniaudio_device_converter_prior_suites_v11_validation.txt
- Strict diagnostic log:
  miniaudio_device_converter_strict_warnings.txt
- Sanitizer outputs:
  miniaudio_converter_partial_error_sanitizer_validation.txt
  miniaudio_device_cache_partial_error_sanitizer_validation.txt
- Artifact SHA-256 manifest:
  miniaudio_device_converter_partial_error_repair.sha256

Validation performed:
1. New targeted suites:
   - Data Converter partial-error semantics:
       21 checks; zero failures.
   - Device Playback/Capture cache paths:
       24 checks; zero failures.
2. Configuration variants:
   - Data Converter suite:
       C23 default: PASS (21).
       MA_NO_STDINT: PASS (21).
       MA_MAX_CHANNELS=32: PASS (21).
       MA_NO_THREADING: PASS (21), with MA_NO_DEVICE_IO defined.
       MA_USE_REFERENCE_CONVERSION_APIS: PASS (21).
   - Device suite:
       C23 default: PASS (24).
       MA_NO_STDINT: PASS (24).
       MA_MAX_CHANNELS=32: PASS (24).
       MA_USE_REFERENCE_CONVERSION_APIS: PASS (24).
     MA_NO_THREADING is not applicable to the Device I/O suite because
     miniaudio rejects MA_NO_THREADING when Device I/O is enabled.
3. Earlier regression suites rebuilt against fixed_v11:
   - Data Source / Resampler: 2,081 checks, zero failures.
   - Decoder I/O: 6 checks, zero failures.
   - PCM pointer / Ring Buffer: 29 checks, zero failures.
   - Typed PCM conversion / interleave / deinterleave: 52 checks,
     zero failures, one known u8->u8 size-overflow case skipped on the
     64-bit host.
   - DSP processing: 62 checks, zero failures.
   - Aggregate existing-suite counter: 2,230 checks, zero failures,
     one documented skipped case.
   - Including the two new suites, the aggregate test counters total
     2,275 checks with zero failures and one documented skip.
4. Sanitizers:
   - Both new tests and all five earlier regression suites passed under
     AddressSanitizer, UndefinedBehaviorSanitizer, float-cast-overflow
     and pointer-overflow, with leak detection enabled.
   - No sanitizer diagnostics were emitted.
5. Valid-data compatibility:
   - All six Data Converter execution paths retained the same counts and
     output bytes between fixed_v10 and fixed_v11:
       passthrough:     128 / 128
       format_only:     128 / 128
       channels_only:   128 / 128
       resample_only:   128 / 118
       resample_first:  128 / 118
       channels_first:  128 / 118
   - Both builds produced:
       CONVERTER_COMPAT_HASH=B94F1EAC0B9A121E
       CONVERTER_COMPAT_RESULT=PASS
6. Strict diagnostics:
   - C23 syntax-only compile with -Wall, -Wextra, -Wpedantic,
     -Wconversion and -Wsign-conversion succeeded.
   - 48 warnings remain in pre-existing portions of the partial source
     and the test translation unit.
   - No warning was reported in the modified device helper bodies or
     their changed call sites.
   - This is not a warning-free full-header build.
7. Scope and limitations:
   - The S1-S45 source remains a partial fragment, not the complete
     upstream miniaudio.h.
   - Device core tests were compiled with native audio backends disabled.
     DirectSound, OpenSL, WASAPI, ALSA, CoreAudio, AAudio and other native
     backend SDK-specific paths were not compiled or run in this host
     session. Their call sites were updated by source inspection.
   - No native hardware/device runtime test, full-header build, 32-bit
     Device I/O build, codec integration test or Audio Engine integration
     test was performed.
   - Full Audio Engine testing remains deferred until the agreed 1.0v
     milestone.
   - All changes remain in an independent fixed_v11 working copy.
     Neither the original upload nor upstream miniaudio was modified.

Remaining follow-up:
- Continue checking device-side fixed-size intermediary-buffer paths and
  platform-backend callback error handling against their native SDK
  implementations when those platform environments are available.
- Review all Data Converter partial-count semantics together after
  full-header assembly.
- Run native Windows, Linux, Apple and Android SDK/toolchain builds
  before declaring those platform paths verified.
- Keep full Audio Engine testing deferred until the agreed 1.0v milestone.

======================================================================
END OF REPAIR-013
======================================================================

======================================================================
CORE-AUDIT-012 — DEVICE FIXED-SIZE BUFFERS / PLATFORM BACKEND ERROR PATHS
======================================================================

REPAIR-014 — Validate Device I/O capacities and preserve backend errors
------------------------------------------------------------------------

Input and parent:
- Partial input: miniaudio_batch_s1_to_s45.c
- Original input SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent: fixed_v11
- Parent SHA-256:
  aea201ae500b11c87c957a3e2dcbc5d87ca6030841394bfa48cb2569d53d2ce2
- Upstream: miniaudio v0.11.26, commit
  877ea4a7c2601c7b0f2a44e83dfac42e6470fea6,
  header blob b8f61372d97c88b54b97227a5d1d60902726b8e4

Findings and changes in the independent fixed_v12 copy:
1. Added checked frame-capacity calculation for fixed-size Device I/O stack
   buffers. It rejects zero bytes-per-frame, zero capacity and capacities
   not representable by ma_uint32.
2. Applied capacity checks to generic default read/write buffers, nested
   client-format arrays, DirectSound duplex client arrays and CoreAudio
   temporary buffers.
3. Validated onDeviceRead/onDeviceWrite counts against requested counts,
   and validated Device I/O converter consumed/produced counts against
   their original capacities.
4. Prevented a successful zero-consumed/zero-produced duplex conversion
   loop. Failed playback reads no longer send uninitialized stack data to
   a backend writer; the output is silenced and the error returned.
5. Fixed an early-return hole in duplex playback: invalid cache/format
   state now silences the requested output range before returning.
6. Added an asynchronous device error notification carrying ma_result.
   The new enum value is appended as 6; existing notification values
   0..5 are unchanged. On the x86_64 host sizeof(ma_device_notification)
   remained 16 bytes in both fixed_v11 and fixed_v12.
7. Worker data-loop and onDeviceStop failures now reach the new error
   notification without losing their original result.
8. PulseAudio mainloop iteration failures now return MA_ERROR. JACK
   returns a nonzero process result after dispatcher failure. AAudio
   capture/playback callbacks return STOP after dispatcher failure.
9. CoreAudio stack capacity and byte-size arithmetic received source-level
   guards. DirectSound converter counts are bounded, and its duplex input
   cache cursor now advances by input frames consumed, not output frames
   produced.
10. Error notifications may be delivered on an audio/backend callback
    thread and may repeat while failures continue. The notification
    callback must be real-time safe and nonblocking; applications should
    defer recovery to a control thread.
11. No original S1-S45 file or upstream source was modified.

Files and identities:
- Working copy: miniaudio_batch_s1_to_s45_fixed_v12.c
- SHA-256:
  77d18b472dd0cf1726afd3231a3bdbff5e8caa2867596e00aa199f7af5032803
- Incremental diff fixed_v11 -> fixed_v12:
  miniaudio_device_backend_repair.diff
- Incremental diff SHA-256:
  7657f0b06e2cb329372a25f8e6a8974631be496846f2e88091cadf3a3cb5b591
- Full diff original S1-S45 -> fixed_v12:
  miniaudio_batch_s1_to_s45_fixed_v12_full.diff
- Full diff SHA-256:
  3c6f235a19d5ba99f279276d60e8d47deed25539b5577826c487dcd7ce5de9fe
- Device backend guard test:
  miniaudio_device_backend_guard_test.c
  SHA-256 cf630faf4d694dd40290f318b7b1a3b4f6fed12b0cb38a7777eee6f4897c4572
- PulseAudio/JACK callback-stub test:
  miniaudio_platform_callback_stub_test.c
  SHA-256 f28792972f8c4231aa0ff0bd01bf8e4bc00fc0a725e8b9163a171d9de7fc4059
- Device cache test SHA-256:
  ac8ae12ccf0114433038508ad1afb340f83b10550dd0cca893dcfdaa8d68110a
- Data Converter test SHA-256:
  517f70fee12b85d61066fb3e31a21b4359919dd3c1077c59ad27b65a592c8490
- Test logs, sanitizer logs, ABI comparison, strict-warning logs,
  validation report and SHA-256 manifest are retained with the artifacts.

Validation:
1. New focused functional suites:
   - Device backend guard: 19 checks, zero failures.
   - PulseAudio/JACK stubs: 23 checks, zero failures.
   - Device cache partial-error: 24 checks, zero failures.
   - Data Converter partial-error: 21 checks, zero failures.
2. Earlier groups re-run against fixed_v12:
   - Data Source/Resampler: 2,081 checks.
   - Decoder I/O: 6 checks.
   - PCM pointer/Ring Buffer: 29 checks.
   - Typed PCM entry points: 52 checks, one documented skip.
   - DSP processing: 62 checks.
   - Combined distinct suite counter: 2,317 checks, zero failures,
     one documented skip.
3. The 19-check Device backend guard suite passed C23 default,
   MA_NO_STDINT, MA_MAX_CHANNELS=32 and
   MA_USE_REFERENCE_CONVERSION_APIS.
4. Four focused suites (19, 23, 24 and 21 checks) passed ASan, UBSan,
   float-cast-overflow and pointer-overflow with leak detection. The five
   earlier regression suites were re-run functionally, not under
   sanitizers in this REPAIR-014 pass.
5. Freestanding C89 syntax-only checks passed for the Device guard and
   PulseAudio/JACK stub translation units.
6. Strict C23 warning count fell from 48 in fixed_v11 to 45 in fixed_v12.
   No new warning appeared in modified Device/backend processing lines.
7. PulseAudio and JACK source branches were host-compiled and tested with
   function stubs, not with live servers/devices.
8. DirectSound, CoreAudio and AAudio were source-reviewed but not compiled
   against native Windows/Apple/Android SDKs. OpenSL, WASAPI, ALSA and
   WebAudio runtime paths were not exercised.
9. The S1-S45 fragment is not a complete miniaudio.h. No complete-header
   build, native hardware test, 32-bit Device I/O build, codec integration
   test or Audio Engine integration test was performed.
10. Full Audio Engine testing remains deferred until milestone 1.0v.

Remaining follow-up:
- Verify DirectSound, CoreAudio and AAudio with native SDK/toolchains.
- Continue reviewing remaining converter/decoder stack intermediaries
  and backend callback paths after full-header assembly.
- Decide the Audio Engine adapter's error coalescing and recovery policy;
  a generic callback error must not automatically imply blocking teardown.
- Keep full Audio Engine testing deferred until 1.0v.

======================================================================
END OF REPAIR-014
======================================================================

======================================================================
CORE-AUDIT-013 — DATA CONVERTER / DECODER INTERMEDIARY BUFFERS
======================================================================

REPAIR-015 — Preserve partial Decoder progress and guard local buffer sizing
------------------------------------------------------------------------

Input and parent:
- User's partial source: miniaudio_batch_s1_to_s45.c
- Original source SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent working copy: miniaudio_batch_s1_to_s45_fixed_v12.c
- Parent SHA-256:
  77d18b472dd0cf1726afd3231a3bdbff5e8caa2867596e00aa199f7af5032803
- Upstream reference: miniaudio v0.11.26, commit
  877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
- Upstream header blob: b8f61372d97c88b54b97227a5d1d60902726b8e4

Confirmed problems reproduced against fixed_v12:
1. Decoder heap input-cache path:
   - A converter error after valid partial input consumption/output production
     caused the old Decoder path to break before updating inputCacheConsumed,
     inputCacheRemaining, total output frames and the output pointer.
   - Data Source errors accompanied by valid frames were returned before those
     frames could be converted.
   - An empty source error prevented the converter from being called with zero
     new input to drain output already buffered by the Resampler.
2. Decoder stack-intermediary path:
   - Partial converter progress was not consistently published before returning
     a conversion error.
   - Valid partial input accompanying a Data Source error was discarded.
   - Empty-source errors stopped processing before buffered Resampler output
     could be drained.
3. Data Converter local stack-buffer capacity:
   - The channels-only path divided a fixed temporary-buffer size by a
     bytes-per-frame value without first rejecting zero.
   - The resample/format-conversion path had the same zero-divisor risk.
   - Targeted invalid-state tests against fixed_v12 reached SIGFPE in these
     zero-bytes-per-frame cases.
4. Decoder input-cache allocation:
   - The input cache capacity byte count was changed to use checked
     multiplication and explicit size_t representability before allocation.
     The previous capacity formula is bounded, but the explicit checked
     operation makes the allocation contract robust against future changes.

Changes in the independent fixed_v13 working copy:
1. Heap input-cache Decoder processing:
   - Validate converter-consumed and converter-produced counts against the
     supplied input cache and remaining output request.
   - Commit valid consumed/produced progress and advance the output pointer
     even when the converter returns an error.
   - Process frames returned by a Data Source together with an error before
     propagating the source error.
   - Once the source has ended or failed, call the converter with zero new
     input to drain already-buffered output, bounded by the remaining output
     request and terminated on zero progress.
   - Converter errors take precedence over a previously observed source error.
2. Stack-intermediary Decoder processing:
   - Validate the source's actual read count against the stack buffer capacity.
   - Process valid partial input even if the source also reports an error.
   - Publish partial output and cursor progress before propagating conversion
     or source errors.
   - Allow a zero-input converter pass to drain buffered output after an empty
     source read, while terminating if neither input nor output progresses.
3. Data Converter:
   - Compute bytes-per-frame once and check for zero before dividing the
     fixed temporary-buffer size in channels-only and resample/format paths.
   - Invalid/corrupted converter state returns MA_INVALID_OPERATION instead
     of invoking undefined division-by-zero behavior.
4. Decoder cache allocation:
   - Use ma_uint64_mul_checked() for inputCacheCap * bytesPerFrame.
   - Reject values not representable by MA_SIZE_MAX before allocation.
5. Compatibility decision:
   - The old heap-cache path returns MA_AT_END together with the last four
     valid frames in the normal terminal-read regression case. This existing
     result behavior was preserved.
   - The old stack-intermediary path returns MA_SUCCESS with the same four
     frames in its corresponding test. This pre-existing heap/stack distinction
     remains; REPAIR-015 does not attempt to normalize public result semantics.
6. No public function signature or public structure layout changed.

Files and identities:
- Working copy: miniaudio_batch_s1_to_s45_fixed_v13.c
- SHA-256:
  7111b9cc4c60ca2e2a25c5be408124918b6cd7a4d34996b86fea117f0b343139
- Incremental diff fixed_v12 -> fixed_v13:
  miniaudio_decoder_intermediary_repair.diff
- Incremental diff SHA-256:
  eea1ad33efd429da2eab660afaec28790c06eb0afaf76a1fe2e97ab266016c51
- Full diff original S1-S45 -> fixed_v13:
  miniaudio_batch_s1_to_s45_fixed_v13_full.diff
- Full diff SHA-256:
  113ea461c57d623847abbbd1a62f167a69e8e591eae5e043441b9dce62970fd9
- New regression test:
  miniaudio_decoder_intermediary_regression_test.c
- Regression test SHA-256:
  99127eda9a353b5f459bbc4d3b3b0c15cd24d184e6a48e570482a1a8a034dc9e
- Baseline reproducer using fixed_v12:
  miniaudio_decoder_intermediary_baseline_v12.c
- Baseline expected-failure record:
  miniaudio_decoder_intermediary_baseline_v12.txt
- Configuration matrix:
  miniaudio_decoder_intermediary_config_matrix.txt
- Sanitizer record:
  miniaudio_decoder_intermediary_sanitizer.txt
- Earlier suites rebuilt against fixed_v13:
  miniaudio_decoder_intermediary_prior_suites_v13_validation.txt
- C89 syntax check:
  miniaudio_decoder_intermediary_c89_compile.txt
- Strict diagnostic output and comparison:
  miniaudio_decoder_intermediary_strict_v13.txt
  miniaudio_decoder_intermediary_strict_comparison.txt
- Validation report:
  miniaudio_decoder_intermediary_validation.txt
- SHA-256 manifest:
  miniaudio_decoder_intermediary.sha256

Validation:
1. New targeted regression:
   - 34 checks, zero failures.
2. Configuration matrix:
   - C23 default: PASS (34).
   - MA_NO_STDINT: PASS (34).
   - MA_MAX_CHANNELS=32: PASS (34).
   - MA_NO_THREADING with MA_NO_DEVICE_IO: PASS (34).
   - MA_USE_REFERENCE_CONVERSION_APIS: PASS (34).
3. Baseline reproduction:
   - 10 targeted progress/cache/drain cases fail against fixed_v12.
   - The baseline then reaches SIGFPE in the zero-bytes-per-frame guard case.
   - The expected normal heap-cache terminal status compatibility case passes
     when checked as MA_AT_END with four valid frames.
4. Sanitizers for the new 34-check suite:
   - AddressSanitizer, UndefinedBehaviorSanitizer, float-cast-overflow and
     pointer-overflow all pass with leak detection enabled; no diagnostics.
5. Earlier suites rebuilt and run against fixed_v13:
   - Data Source / Resampler: 2,081 checks.
   - Decoder I/O: 6 checks.
   - PCM pointer / Ring Buffer: 29 checks.
   - Typed PCM conversion / interleave / deinterleave: 52 checks, one
     documented skip.
   - DSP processing: 62 checks.
   - Data Converter partial-error: 21 checks.
   - Device cache partial-error: 24 checks.
   - Device fixed-size buffer guard: 19 checks.
   - PulseAudio / JACK callback stubs: 23 checks.
   - Previous-suite total: 2,317 checks, zero failures, one documented skip.
   - Including the new suite: 2,351 checks, zero failures, one documented skip.
   - These earlier suites were functionally re-run; they were not all re-run
     under sanitizers in this REPAIR-015 pass.
6. Compiler/source checks:
   - C89 syntax-only compile: exit 0. This is not a full C89 link/build.
   - Strict C23 syntax-only compile with -Wall, -Wextra, -Wpedantic,
     -Wconversion and -Wsign-conversion: exit 0.
   - Strict warning count is 41 in fixed_v12 and 41 in fixed_v13.
   - No strict warning occurred in the modified Data Converter/Decoder function
     ranges.
7. Scope:
   - S1-S45 remains a partial fragment, not the complete miniaudio.h.
   - No full-header build, native audio backend SDK build, native hardware test,
     codec integration test or Audio Engine integration test was performed.
   - Full Audio Engine testing remains deferred until milestone 1.0v.
   - The original source and upstream miniaudio were not modified.

Remaining follow-up:
- Revisit these paths after complete header assembly and verify the behavior
  with the full translation unit.
- Continue reviewing fixed-size local buffers in filters, effects and encoding.
- Keep full Audio Engine integration testing deferred until milestone 1.0v.

======================================================================
END OF REPAIR-015
======================================================================

======================================================================
CORE-AUDIT-014 — DSP FILTER / ENCODER RANGE AND CALLBACK SAFETY
======================================================================

REPAIR-016 — Guard filter frame ranges and preserve WAV encoder I/O errors
------------------------------------------------------------------------

Input and parent:
- User's partial source: miniaudio_batch_s1_to_s45.c
- Original SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent working copy: miniaudio_batch_s1_to_s45_fixed_v13.c
- Parent SHA-256:
  7111b9cc4c60ca2e2a25c5be408124918b6cd7a4d34996b86fea117f0b343139
- Upstream: miniaudio v0.11.26, commit
  877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
- Upstream header blob:
  b8f61372d97c88b54b97227a5d1d60902726b8e4

Source review findings:
1. The leaf filters Biquad, LPF1 and HPF1 walked input/output pointers for
   frameCount*channels samples without validating the full byte range first.
   Their state pointers also needed validation before nonzero-frame processing.
2. The composite LPF, HPF and BPF APIs contain non-in-place paths that copy
   and advance frame pointers directly. They do not necessarily route through
   the leaf process functions, so leaf-only guards were insufficient.
3. Gainer uses fixed 32-channel stack arrays only on its <=32-channel path;
   the >32-channel fallback is a separate path. The 33-channel fallback was
   tested and retained.
4. Spatializer invokes channel-map, copy, silence and Gainer paths over a
   caller-supplied frameCount. It now validates both f32 input and output
   frame byte ranges before processing.
5. Delay, Panner and Fader already had relevant range protections in the
   reviewed source and were not changed in this repair.
6. Fixed CoreAudio/Device and Data Source temporary arrays already had
   capacity guards in the reviewed fragment. Decoder and Data Converter
   stack intermediary guards were added in earlier repairs.

Changes in the independent fixed_v14 working copy:
1. Added complete PCM frame-range validation before pointer-walking loops in:
   - ma_biquad_process_pcm_frames()
   - ma_lpf1_process_pcm_frames()
   - ma_hpf1_process_pcm_frames()
   - ma_lpf_process_pcm_frames()
   - ma_hpf_process_pcm_frames()
   - ma_bpf_process_pcm_frames()
2. The three composite filter functions validate their own ranges even when
   the caller selects non-in-place processing and no leaf filter stage is
   called.
3. Filter state pointers are checked when frameCount is nonzero. Existing
   zero-frame behavior is preserved, including calls with null filter-state
   pointers where no frame is actually processed.
4. ma_gainer_process_pcm_frames() validates f32 frame range before calling
   the internal processing function.
5. ma_spatializer_process_pcm_frames() validates f32 input and output frame
   ranges using channelsIn and channelsOut before copy/channel-map/silence
   processing.
6. WAV Encoder now uses a private ma_encoder_wav_internal wrapper containing
   the ma_dr_wav object, parent ma_encoder pointer and first callback result.
   No field was added to the public ma_encoder structure.
7. WAV write callback failures and seek callback failures are retained and
   propagated through encoder initialization/write calls. Valid partial byte
   and frame progress is preserved.
8. Encoder callbacks that report bytes or frames greater than requested are
   rejected with MA_INVALID_DATA.
9. ma_encoder_write_pcm_frames() validates the requested input frame range
   before invoking the writer and validates the backend frame count.
10. WAV blockAlign is checked against its 16-bit RIFF field and
    sampleRate*blockAlign is checked against the 32-bit avgBytesPerSec field.
11. If the WAV initializer succeeds but a header write/seek callback has
    already failed, the partially initialized WAV object and private wrapper
    are uninitialized/freed and the callback's ma_result is returned.
12. No public function signature or public structure layout changed.

Files and identities:
- Working copy: miniaudio_batch_s1_to_s45_fixed_v14.c
- SHA-256:
  c6a513bdc5fee48ddcb0570c58430fb924df14731e9a169f4e1f6a796543454b
- Incremental diff fixed_v13 -> fixed_v14:
  miniaudio_dsp_encoder_range_repair.diff
- Incremental diff SHA-256:
  df6c801be7c4871ab0aec80536a5b198ecfff753ddd86c8aebca7ec68efcbc16
- Full diff original S1-S45 -> fixed_v14:
  miniaudio_batch_s1_to_s45_fixed_v14_full.diff
- Full diff SHA-256:
  8cc906908322d06e0f9d6dfcd32deaadbafce6a9e197f1ff8192df451c8021a3
- Targeted regression test:
  miniaudio_dsp_encoder_range_regression_test.c
- Test SHA-256:
  33d683efab86ec2a25afb657483b94768c70c483803bd4684ca75b923fdf8c65
- Encoder baseline against fixed_v13:
  miniaudio_encoder_baseline_v13_test.c
  miniaudio_encoder_baseline_v13.txt
- Configuration matrix:
  miniaudio_dsp_encoder_range_config_matrix.txt
- Sanitizer record:
  miniaudio_dsp_encoder_range_sanitizer.txt
- C89 syntax check:
  miniaudio_dsp_encoder_range_c89_compile.txt
- Strict diagnostics and comparison:
  miniaudio_dsp_encoder_range_strict_v13.txt
  miniaudio_dsp_encoder_range_strict_v14_scoped.txt
  miniaudio_dsp_encoder_range_strict_comparison.txt
- DSP compatibility probe and results:
  miniaudio_dsp_compatibility_probe.c
  miniaudio_dsp_compatibility_v13.txt
  miniaudio_dsp_compatibility_v14.txt
- Earlier suites rebuilt against fixed_v14:
  miniaudio_dsp_encoder_range_prior_suites_v14_validation.txt
- Full validation report:
  miniaudio_dsp_encoder_range_validation.txt
- SHA-256 manifest:
  miniaudio_dsp_encoder_range_repair.sha256

Validation:
1. New focused regression:
   - 53 checks, zero failures.
   - Covers leaf/composite filter overflow, no-write guarantees, in-place and
     non-in-place paths, zero-frame state compatibility, normal composite
     copy behavior, Spatializer input/output ranges, 33-channel Gainer
     fallback, Encoder partial/full writes, write/seek errors, callback
     over-reporting, input range overflow, WAV field representability and
     header-initialization callback failure cleanup.
2. Configuration matrix:
   - C23 default: PASS (53).
   - MA_NO_STDINT: PASS (53).
   - MA_MAX_CHANNELS=32: PASS (53).
   - MA_NO_THREADING with MA_NO_DEVICE_IO: PASS (53).
   - MA_USE_REFERENCE_CONVERSION_APIS: PASS (53).
3. Sanitizers for the 53-check new regression:
   - AddressSanitizer, UndefinedBehaviorSanitizer, float-cast-overflow and
     pointer-overflow passed with leak detection enabled.
   - No sanitizer diagnostics.
4. Compatibility:
   - Normal Biquad/LPF1/HPF1/Gainer output hash is unchanged:
     fixed_v13 = 64CA9D9E1EC294B3
     fixed_v14 = 64CA9D9E1EC294B3
   - Composite LPF/HPF/BPF zero-stage non-in-place copies matched input bytes.
   - WAV adapter callback behavior was tested with dr_wav function stubs;
     an actual WAV byte stream was not generated or externally decoded.
5. Baseline reproduction against fixed_v13:
   - 11 Encoder checks; six failed.
   - Reproduced missing propagation of write/seek errors, byte-count
     over-reporting, oversized encoder input acceptance, blockAlign overflow
     acceptance and avgBytesPerSec overflow acceptance.
   - The old oversized filter calls were not executed because doing so would
     walk invalid caller memory with the unguarded implementation. Those
     filter range gaps were established by source-path inspection.
6. Earlier regression groups re-run functionally against fixed_v14:
   - Decoder intermediary: 34 checks.
   - Decoder I/O: 6 checks.
   - Data Source / Resampler: 2,081 checks.
   - PCM pointer / Ring Buffer: 29 checks.
   - Typed PCM entry points: 52 checks, one documented skip.
   - DSP processing: 62 checks.
   - Data Converter partial-error: 21 checks.
   - Device cache partial-error: 24 checks.
   - Device fixed-size backend guard: 19 checks.
   - PulseAudio / JACK callback stubs: 23 checks.
   - Earlier suite counter: 2,351; zero failures; one documented skip.
   - Including the new 53 checks: 2,404 total check counters; zero failures;
     one documented skip.
   - Earlier suites were functionally re-run; they were not all re-run under
     sanitizers during this repair.
7. Compiler/source checks:
   - C89 syntax-only: PASS.
   - Strict C23 syntax-only with -Wall -Wextra -Wpedantic -Wconversion
     -Wsign-conversion: PASS.
   - The warning count remains 41 in fixed_v13 and fixed_v14.
   - No warning occurred in the modified function ranges.
   - These are syntax/source checks, not complete-header builds.
8. Scope:
   - S1-S45 remains a partial fragment, not the complete upstream miniaudio.h.
   - No full-header build, native platform SDK build, native hardware test,
     actual WAV-file validation, codec integration or Audio Engine integration
     test was performed.
   - Full Audio Engine testing remains deferred until milestone 1.0v.
   - The original source and upstream miniaudio were not modified.

Remaining follow-up:
- After assembling the complete header, run full implementation builds and
  verify the encoder adapter against the actual dr_wav implementation.
- Continue source review of other local buffers in encoding and optional
  codecs not fully present in this S1-S45 fragment.
- Keep native Windows/Apple/Android backend checks tied to their native SDKs.
- Keep full Audio Engine testing deferred until milestone 1.0v.

======================================================================
END OF REPAIR-016
======================================================================

======================================================================
CORE-AUDIT-015 — GENERATION PHASE / FLAC-MP3-VORBIS OPTIONAL DECODER RANGES
======================================================================

REPAIR-017 — Guard waveform phase math and decoder output/callback budgets
------------------------------------------------------------------------

Input and parent:
- User's partial source: miniaudio_batch_s1_to_s45.c
- Original source SHA-256:
  64c94b25c676aa3b43ac9b27dbb0435e6a037dd731252e3f89e0f1ba5e6f7fb9
- Parent working copy: miniaudio_batch_s1_to_s45_fixed_v14.c
- Parent SHA-256:
  c6a513bdc5fee48ddcb0570c58430fb924df14731e9a169f4e1f6a796543454b
- Upstream reference: miniaudio v0.11.26, commit
  877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
- Upstream header blob:
  b8f61372d97c88b54b97227a5d1d60902726b8e4

Confirmed findings in fixed_v14:
1. ma_waveform__data_source_on_get_cursor() converted a potentially negative
   or out-of-range double to ma_uint64 without checking representability.
   A seek beyond INT64_MAX followed by cursor retrieval triggered
   float-to-unsigned undefined behavior.
2. Square/triangle/sawtooth waveform phase calculation converted arbitrary
   double phase values to ma_int64 to obtain a fractional component. Large
   phase values triggered out-of-range float-to-signed conversion.
3. Waveform and Pulsewave null-output skip and seek paths narrowed ma_uint64
   frame counts/indices to ma_int64 before using them in double arithmetic.
4. Vorbis Pull Mode passed pFramesOut == NULL to
   stb_vorbis_get_samples_float_interleaved(), even though the STB routine
   writes decoded samples through that pointer. This did not implement the
   data-source NULL-output skip contract safely.
5. Vorbis Push Mode needed stricter validation of callback byte counts and
   parser-reported consumed bytes, sample counts and packet pointer.
6. Vorbis no-frame/EOF result handling could overwrite a prior callback or
   parser error with MA_AT_END.
7. MP3 NULL-output forwarding and direct FLAC/MP3 output frame-range checks
   needed independent wrapper-level validation.
8. Existing adequate bounds on MP3 seek-point allocation and Gainer's
   >32-channel fallback were confirmed; no duplicate bounds were added.

Changes in the independent fixed_v15 working copy:
1. Waveform cursor conversion:
   - Reject negative and NaN cursor values before floating-to-unsigned
     conversion.
   - Return MA_TOO_BIG and saturate the output cursor to MA_UINT64_MAX when
     the double value is >= 2^64.
2. Waveform phase:
   - Use time - floor(time) for square, triangle and sawtooth phase.
   - Remove casts of arbitrary double phase values to ma_int64.
   - Use double multiplication for waveform/pulsewave frame advancement rather
     than narrowing ma_uint64 frame counts or indices to ma_int64.
3. Vorbis Pull Mode:
   - NULL-output reads decode into a bounded local float scratch buffer.
   - Chunk size is constrained by the scratch capacity and int API limits.
   - Reject invalid returned sample counts and checked cursor overflow.
4. Vorbis Push Mode:
   - Validate bytesRead <= bytesAvailable before increasing dataSize.
   - Validate parser consumedDataSize, samplesRead and packet pointer before
     mutating push-cache state.
   - Reject dataSize > INT_MAX before passing it to stb_vorbis.
   - Treat successful zero-byte reads as end-of-stream to prevent zero-progress
     retry loops.
   - Preserve callback/parser errors rather than replacing them with MA_AT_END.
   - Cleanup partially initialized push data and concrete handles on failure;
     base data-source uninit is called on failure paths.
5. MP3:
   - Validate the caller output frame range before direct decode.
   - NULL-output skip uses bounded f32/s16 scratch buffers in chunks, rather
     than passing NULL to the dr_mp3 read implementation.
   - Reject backend frame counts greater than the requested chunk.
6. FLAC:
   - Validate the output frame byte range before direct decode when an output
     buffer is supplied.
   - Reject backend frame counts greater than the requested count.
   - Preserve MA_INVALID_DATA instead of replacing it with MA_AT_END.
7. C89 declaration ordering:
   - Move declarations to the beginning of blocks in the touched FLAC/MP3 and
     Waveform paths.
   - Also clean the previously mixed declarations in interleave/deinterleave,
     the rectangular channel-weight helper, Vorbis read and Decoder stack
     paths.
   - Strict ISO C90 syntax-only validation now passes for this partial source
     plus the focused test translation unit.
8. No public function signature or public structure layout changed.

Files and identities:
- Working copy: miniaudio_batch_s1_to_s45_fixed_v15.c
- SHA-256:
  34b6b046508e8f76fb3583276e89e660f3f976f91c6346d60a687f842aa3b212
- Incremental diff fixed_v14 -> fixed_v15:
  miniaudio_generation_codec_repair.diff
- Incremental diff SHA-256:
  be3878f11bd2196099f1770eba18c43d9a0174bc354f281e45aa36152fd43b10
- Full diff original S1-S45 -> fixed_v15:
  miniaudio_batch_s1_to_s45_fixed_v15_full.diff
- Full diff SHA-256:
  9b8aa90588762135ec302017af1e0cbeabae58b68cfc99720fa477302c380c8b
- New focused regression:
  miniaudio_generation_codec_regression_test.c
- Test SHA-256:
  04268f97ee324ea23e2d4cde6ee57269ca3e0e6b6b8eb3a5ea35458d3640b66a
- Baseline reproducer against fixed_v14:
  miniaudio_generation_codec_baseline_v14.c
- Baseline sanitizer output:
  miniaudio_generation_codec_baseline_v14.txt
- Configuration outputs:
  miniaudio_generation_codec_default.txt
  miniaudio_generation_codec_no_stdint.txt
  miniaudio_generation_codec_max_channels_32.txt
  miniaudio_generation_codec_no_threading.txt
  miniaudio_generation_codec_reference_conversion.txt
- Sanitizer output:
  miniaudio_generation_codec_sanitizer.txt
- Strict C89 output:
  miniaudio_generation_codec_c89_final.txt
- Strict C23 warning logs:
  miniaudio_generation_codec_strict_v14.txt
  miniaudio_generation_codec_strict_v15.txt
- Earlier suites rebuilt against fixed_v15:
  miniaudio_generation_codec_prior_suites_v15_validation.txt
- Full validation report:
  miniaudio_generation_codec_validation.txt
- SHA-256 manifest:
  miniaudio_generation_codec_repair.sha256

Validation:
1. New focused regression:
   - 41 checks, zero failures.
2. Configuration matrix:
   - C23 default: PASS (41).
   - MA_NO_STDINT: PASS (41).
   - MA_MAX_CHANNELS=32: PASS (41).
   - MA_NO_THREADING with MA_NO_DEVICE_IO: PASS (41).
   - MA_USE_REFERENCE_CONVERSION_APIS: PASS (41).
3. Sanitizers for the new 41-check suite:
   - AddressSanitizer, UndefinedBehaviorSanitizer, float-cast-overflow and
     pointer-overflow pass with leak detection enabled; no diagnostics.
4. Compiler checks:
   - Strict ISO C89 syntax-only with -pedantic -Werror: PASS.
   - Strict C23 syntax-only: PASS.
   - Strict C23 warning count in the source+test translation unit is 47
     on fixed_v14 and 41 on fixed_v15. No warning was introduced by the
     modified processing paths.
5. Baseline reproduction against fixed_v14:
   - UBSan reproduces out-of-range floating-to-unsigned conversion in
     ma_waveform__data_source_on_get_cursor().
   - UBSan reproduces out-of-range floating-to-signed conversion in
     ma_waveform_square_f32().
   - The Vorbis NULL-output Pull Mode test records one NULL output passed to
     the decoder in the old implementation.
6. Earlier regression suites rebuilt and executed against fixed_v15:
   - Data Source / Resampler: 2,081 checks.
   - Decoder I/O: 6 checks.
   - PCM Pointer / Ring Buffer: 29 checks.
   - Typed PCM conversion/interleave/deinterleave: 52 checks, one documented
     skip.
   - DSP Processing: 62 checks.
   - Decoder intermediary: 34 checks.
   - Data Converter partial-error: 21 checks.
   - Device Cache partial-error: 24 checks.
   - Device fixed-size backend guard: 19 checks.
   - PulseAudio/JACK callback stubs: 23 checks.
   - DSP/Encoder range: 53 checks.
   - Previous-suite total: 2,404 checks, zero failures, one documented skip.
   - Including the new suite: 2,445 check counters, zero failures, one
     documented skip.
   - Previous suites were functionally re-run; they were not all re-run under
     sanitizers during this repair.
7. Codec validation scope:
   - FLAC, MP3 and Vorbis wrapper tests use controlled backend/library stubs.
     They verify wrapper range, skip, count and callback contracts.
   - No actual FLAC/MP3/Vorbis media-file decode, codec round-trip or full
     upstream embedded-codec integration test was performed.
8. Scope:
   - S1-S45 remains a partial fragment, not the complete miniaudio.h.
   - No full-header build, native platform SDK build, hardware audio test or
     Audio Engine integration test was performed.
   - Original S1-S45 source and upstream miniaudio were not modified.
   - Full Audio Engine integration tests remain deferred until milestone 1.0v.

Remaining follow-up:
- After full-header assembly, validate wrappers against the exact embedded
  dr_mp3, dr_flac and stb_vorbis implementation versions and real media.
- Continue reviewing optional codec and encoding buffers not present in S1-S45.
- Preserve the agreed 1.0v deferral for full Audio Engine integration tests.

======================================================================
END OF REPAIR-017
======================================================================


======================================================================
CORE-AUDIT-016 — INDEPENDENT MINIAUDIO FORK FIXES REVIEW
======================================================================

Scope:
- Reviewed repository path:
  miniaudoi-fork_fixes/
- Consolidated patch:
  miniaudio-0.11.26-fixes.patch (94 hunks).
- Also reviewed the structured ma-fork/ patch stack, upstream snapshot,
  extension headers, and ma-fork/README.md.
- The fork's upstream snapshot identifies miniaudio 0.11.26 and the same
  upstream header Git blob used by this audit:
  b8f61372d97c88b54b97227a5d1d60902726b8e4
- upstream/SHA256SUMS reports:
  6b376c7fbb1352ba1e0e432ab66069b335ea9405e45cb6c30b97ef0f3c9c3e0e

Patch-stack assessment:
1. 0001 (upstream development fixes):
   High-value candidates include WASAPI reroute-failure handling, COM format
   and PROPVARIANT cleanup, WASAPI NULL-client guards, AAudio performance
   profile preservation, Resource Manager job-order fixes, decoder VFS status
   handling, Engine partial-init cleanup and seek/resampler reset. The decoder
   status logic was ported in REPAIR-019. WASAPI/AAudio changes remain
   candidates pending native platform compilation and validation. Resource
   Manager, Engine and dr_wav/dr_flac/dr_mp3 hunks are beyond the current
   S1-S45 fragment and are deferred until the complete header is assembled.
   The JACK change that installs a no-op process-wide error callback is not
   accepted by default because it suppresses diagnostics for the host process.
2. 0002 (dr_flac unsigned prediction arithmetic):
   Strong malformed-stream hardening candidate; not ported because the code
   is outside S1-S45. Revisit against complete dr_flac source and fuzz tests.
   The fork README notes that *_64_s64 predictors remain signed.
3. 0003 (Linux sem_t overlay):
   Not ported. Its proposed sem_t-in-pthread-mutex-storage layout needs
   further review for effective-type/object-lifetime rules, ABI guarantees,
   32-bit/libc portability and Android/Linux target behavior. Keep opt-in
   until resolved.
4. 0004 (resampler ratio precision):
   Ported as REPAIR-018. The existing shared conversion helper already
   provides stronger finite/range checks than the fork's local guard.
5. 0005 (public device-notification posting APIs):
   Useful for a future custom callback backend, but not added to the core API
   until that backend is selected and callback/thread semantics are specified.
6. 0006 (duplex silence for unproduced frames):
   Already present in the current working source; no duplicate added.
7. 0007 (NaN/huge f32-to-integer conversion):
   Already covered by the current source's shared PCM clipping/sanitization
   path, including the architecture paths it supports; no duplicate added.

Extensions reviewed but not merged:
- ma_ext_nodes.h: useful separate Reverb, Look-ahead Limiter and parametric
  Binaural nodes. The Binaural node is not a measured HRTF. Before production
  use, add checked allocation-size arithmetic and finite-parameter validation;
  audit the direction sequence lock's multi-writer assumptions; perform
  listening tests.
- ma_ext_resampler.h: promising public-backend windowed-sinc implementation
  with integer/fractional timeline and no process-time allocation. Before
  adoption, harden extreme rate ratios, Hmax/ring/heap sizing and 64-bit frame
  count arithmetic, then reproduce quality/CPU measurements on project targets.
- ma_ext_softdriver.h: useful hardware-independent backend/test harness and
  callback-backend template. A concrete allocator mismatch needs correction:
  pRecord is allocated with context allocation callbacks but freed with NULL
  (default callbacks) in ma_ext_softdriver_uninit(). Also audit device-slot
  lifetime and concurrent control calls.
- The extension test totals, sanitizer/TSan results, RT-audit results and
  performance figures described in the fork README are recorded as upstream
  project claims; they were not independently run during this review.
- Platform gaps declared in that README include WASAPI, AAudio, CoreAudio,
  JACK/ALSA/Pulse hardware, macOS, Android, 32-bit and ARM/NEON.

REPAIR-018 — Improve custom resampler rate-ratio precision
----------------------------------------------------------
Parent:
- miniaudio_batch_s1_to_s45_fixed_v15.c
- SHA-256:
  34b6b046508e8f76fb3583276e89e660f3f976f91c6346d60a687f842aa3b212

Finding:
- ma_resampler_set_rate_ratio() used denominator 1000, quantizing rate ratios
  at 1e-3 resolution. A ratio such as 1.0004 was rounded to 1.0, unlike the
  Linear Resampler path which already used 1,000,000.

Change:
- Changed the denominator to 1,000,000.
- Reused ma_rate_ratio_to_uint32(), already present in the working source,
  for finite, positive and uint32-range validation. No duplicate local guard
  was added.
- No public API or structure layout change.

Output:
- miniaudio_batch_s1_to_s45_fixed_v16.c
- SHA-256:
  30f497965dd1f1a3e49596e1ae6ee04776b4c38df5a12704a2de92f7c1a43828
- Incremental diff:
  miniaudio_fork_ratio_precision_repair.diff
- Diff SHA-256:
  19eb64f0e3bcf423466603929197198c78dfb5bd065ef033a27fa3d6ed9039f1

REPAIR-019 — Preserve successful custom decoder initialization
---------------------------------------------------------------
Finding:
- ma_decoder_init__internal() returned MA_NO_BACKEND whenever a specific
  encodingFormat had been requested, even when the custom backend had just
  returned MA_SUCCESS.
- ma_decoder_init_vfs() and ma_decoder_init_vfs_w() had the same logic error.
  Their premature failure branch also closed the VFS handle after a custom
  backend had successfully initialized.

Change:
- All three checks now return MA_NO_BACKEND / close the VFS file only when
  result != MA_SUCCESS and the requested format is specific.
- Existing close-on-real-failure cleanup is preserved.
- No public API or structure layout change.

Focused regression:
- Test covers generic ma_decoder_init(), narrow ma_decoder_init_vfs(), and
  wide ma_decoder_init_vfs_w() with a successful custom decoding backend.
- Baseline against fixed_v16 reproduces all three failures.
- Updated fixed_v17 result: 52 checks, 0 failures.
- ASan, UBSan, float-cast-overflow and leak detection enabled; no diagnostics.
- Strict ISO C89 syntax-only: PASS (-pedantic -Werror; empty stderr).
- Strict C23 syntax-only: exit 0, 41 existing warnings; warning count matches
  fixed_v15.

Final working source:
- miniaudio_batch_s1_to_s45_fixed_v17.c
- SHA-256:
  f3608c4702817cd818a2e24757fbf287c9b6f6b9224fef0093b99ec3bed2cd5a
- Combined incremental diff from fixed_v15:
  miniaudio_fork_imported_fixes_v17.diff
- Diff SHA-256:
  a29f6184529cdd893c34c00519b2570f3157518eb56b09b628fa2fe715ab5f5f
- Focused regression source:
  miniaudio_fork_decoder_backend_regression_test.c
- Test SHA-256:
  434d348047915c915c2ce55297f602aa1b8c4ec7eb74f568852b76006aa19aa2
- Test output:
  miniaudio_fork_decoder_backend_test.txt
- Test output SHA-256:
  8d8767b810b828557a86297be0a2eee65537fc8290923781a6d143246a030102
- Baseline test/output:
  miniaudio_fork_decoder_backend_baseline_test.c
  miniaudio_fork_decoder_backend_baseline.txt
- Strict C89 output:
  miniaudio_fork_decoder_backend_c89.txt
- Strict C23 warning log:
  miniaudio_fork_decoder_backend_c23_warnings.txt
- Review notes:
  miniaudio_fork_fixes_review.txt
- SHA-256 manifest:
  miniaudio_fork_imported_fixes_v17.sha256

Scope:
- fixed_v17 remains the user's partial S1-S45 source, not the complete
  miniaudio.h. No full-header build, native WASAPI/AAudio test, full codec
  integration/media decode or Audio Engine integration test was performed.
- Original source and upstream were not modified.
- Full Audio Engine integration remains deferred until milestone 1.0v.

======================================================================
END OF REPAIR-019
======================================================================

======================================================================
SUPPLEMENTAL STATIC REVIEW — MA-FORK EXTENSION SAFETY NOTES
======================================================================

Additional source-level risks identified in ext/ (not yet ported):
1. ma_ext_nodes.h:
   - ma_ext__clampf() does not sanitize NaN. NaN passed to runtime setters
     can defeat the limiter's documented ceiling behavior or poison Reverb
     state. Validate finite values during init and setters/process reads.
   - ma_ext_atomic_float uses plain volatile fallback operations on compiler
     families outside MSVC and GCC/Clang; this is not atomic under the C
     memory model. Restrict the concurrency promise or add a valid atomic
     implementation.
   - The Binaural direction sequence lock assumes a single writer. Multiple
     concurrent setters can interleave and publish inconsistent updates.
   - Reverb/Limiter/Binaural allocation size calculations need checked
     multiplication/addition and representability checks.
2. ma_ext_resampler.h:
   - An extreme initial input/output sample-rate ratio can raise maxRatio
     beyond the nominal cap before Hmax is derived; the double-to-ma_uint32
     conversion then lacks a range guard.
   - Hmax, ring sizing, heap-size calculations, and 64-bit required/expected
     frame-count arithmetic need checked operations.
3. ma_ext_softdriver.h:
   - pRecord is allocated with the context allocation callbacks but freed
     with NULL/default callbacks in ma_ext_softdriver_uninit(). Store and
     reuse the same allocator for release.
   - Device-slot lifetime and cross-thread control operations need further
     review before relying on fault injection in concurrent tests.

These are static-review findings only; no extension code was modified or
merged, and the extension suites were not independently executed here.

======================================================================
END OF SUPPLEMENTAL STATIC REVIEW
======================================================================


======================================================================
MA-FORK-IMPORT-001 — PORT FIXED_V17 REPAIR-001 AS PATCH 0008
======================================================================

Comparison references:
- fixed_v17 source:
  miniaudio_batch_s1_to_s45_fixed_v17.c
- fixed_v17 SHA-256:
  f3608c4702817cd818a2e24757fbf287c9b6f6b9224fef0093b99ec3bed2cd5a
- Upstream miniaudio v0.11.26 Git blob:
  b8f61372d97c88b54b97227a5d1d60902726b8e4
- Upstream SHA-256 recorded by ma-fork:
  6b376c7fbb1352ba1e0e432ab66069b335ea9405e45cb6c30b97ef0f3c9c3e0e

Finding:
- In upstream 0.11.26, if SIZE_MAX is unavailable, MA_SIZE_MAX is fixed to
  0xFFFFFFFF even when MA_SIZEOF_PTR identifies a 64-bit target.
- This is preprocessor-safe, but it does not express the full 64-bit size_t
  range on a 64-bit MA_NO_STDINT build.
- fixed_v17 improves this by using MA_UINT64_MAX for the 64-bit fallback.
  Because MA_UINT64_MAX is a typed expression containing casts, it cannot
  safely be evaluated in #if expressions.
- The only two upstream preprocessor comparisons against MA_SIZE_MAX are in
  ma_copy_memory_64() and ma_zero_memory_64(). Other MA_SIZE_MAX references
  are ordinary C expressions and remain valid.

Ported change:
1. MA_UINT64_MAX is placed before the MA_SIZE_MAX selection.
2. MA_SIZE_MAX selection is now:
   - SIZE_MAX when the standard macro is available.
   - MA_UINT64_MAX when SIZE_MAX is unavailable and MA_SIZEOF_PTR == 8.
   - 0xFFFFFFFFU on the 32-bit fallback.
3. MA_SIZE_MAX_IS_64BIT is defined from MA_SIZEOF_PTR.
4. The two #if MA_SIZE_MAX > 0xFFFFFFFF conditions are replaced with
   #if MA_SIZE_MAX_IS_64BIT.
5. No public function, structure layout or runtime copy semantics are changed
   when SIZE_MAX is available. The MA_NO_STDINT 64-bit fallback now uses the
   complete size_t range rather than the old conservative 32-bit ceiling.

Patch:
- patches/0008-size-max-64-bit-fallback-and-preprocessor-safe-width.patch
- Git blob SHA:
  7b4388882e282d1885f116169170dbaade2da72c

Regression test and build integration:
- tests/size_max_fallback.c
- Git blob SHA:
  956c2bc89bd594c7b806f21ce321f8d9fd862f9f
- Makefile adds target size-max and includes it in make check.
- Makefile Git blob SHA:
  07c3751f7f81ef8018e1642edee162cd920fe8d7

Validation actually performed:
1. Baseline behavior:
   - On 64-bit with SIZE_MAX absent, the upstream fallback is 0xFFFFFFFF.
   - A focused baseline test reproduced that this is smaller than (size_t)-1.
2. Patch context:
   - The three patch hunks applied successfully to a fixture containing
     the exact macro and helper contexts extracted from upstream 0.11.26.
3. fixed_v17 S1-S45 partial-source regression on x86_64 Linux/GCC:
   - Default configuration: compiled, linked and ran PASS.
   - MA_NO_STDINT: compiled, linked and ran PASS.
   - Both verified MA_SIZE_MAX_IS_64BIT, MA_SIZE_MAX == (size_t)-1,
     ma_copy_memory_64() and ma_zero_memory_64().
   - The local partial-source translation unit supplied temporary stubs for
     nine Resource Manager job handlers whose definitions are outside S1-S45.
4. Sanitizers:
   - Both configurations passed AddressSanitizer, UndefinedBehaviorSanitizer,
     float-cast-overflow and leak detection; no diagnostics.
5. Strict syntax:
   - Both configurations passed ISO C89 syntax-only compilation with
     -pedantic -Wno-long-long and empty stderr.

Validation scope and remaining limitations:
- The full generated-header patch stack and committed make size-max target have
  since been run successfully in GitHub Actions on 64-bit Ubuntu 24.04/GCC.
  See MA-FORK-IMPORT-001 — FULL-HEADER VALIDATION UPDATE below.
- Full make check, 32-bit build/runtime and native platform builds remain
  outstanding.
- This is a portability/range enhancement over upstream's conservative
  fallback, not a claim that upstream's original #if was syntactically broken
  under its original 32-bit fallback.

Decision:
- Keep patch 0008 as the canonical ma-fork implementation of fixed_v17
  REPAIR-001.
- Do not edit upstream/miniaudio.h or the main branch.
- Re-run full generated-header validation before selecting the next repair.

======================================================================
END OF MA-FORK-IMPORT-001
======================================================================


======================================================================
MA-FORK-IMPORT-001 — FULL-HEADER VALIDATION UPDATE (2026-12-26)
======================================================================

Final patch state:
- Patch 0008 blob SHA:
  7b4388882e282d1885f116169170dbaade2da72c
- Makefile blob SHA:
  07c3751f7f81ef8018e1642edee162cd920fe8d7
- Upstream remains unchanged and matches the pinned SHA-256:
  6b376c7fbb1352ba1e0e432ab66069b335ea9405e45cb6c30b97ef0f3c9c3e0e

Full-header CI:
- GitHub Actions run:
  https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51945044795
- Runner: Ubuntu 24.04 x86_64, GCC.
- All patches 0001-0008 applied sequentially.
- Verbose patch output confirmed all three hunks of patch 0008 succeeded.
- Generated build/miniaudio.h SHA-256:
  48c7ec0f9a63453fcc1bf217c8e4b5dbcc89053dde0dfdcf0239df0c4f5a0e72

Committed full-header test results:
1. Default configuration:
   PASS: ptr_bytes=8 size_t_bytes=8 MA_SIZE_MAX_IS_64BIT=1 MA_NO_STDINT=0
2. MA_NO_STDINT configuration:
   PASS: ptr_bytes=8 size_t_bytes=8 MA_SIZE_MAX_IS_64BIT=1 MA_NO_STDINT=1

Both configurations compiled, linked and ran the complete generated-header
translation unit. The test checked:
- MA_SIZE_MAX_IS_64BIT against the actual size_t width.
- MA_SIZE_MAX against (size_t)-1.
- ma_copy_memory_64() output.
- ma_zero_memory_64() output.

Sanitizer/compiler coverage in this run:
- AddressSanitizer.
- UndefinedBehaviorSanitizer.
- float-cast-overflow.
- -fno-sanitize-recover=all.
- ASAN_OPTIONS=detect_leaks=0 was used by the Makefile target, so this
  specific full-header run does not claim leak detection.

Important patch-format diagnosis:
- The original copy-helper hunk declared 3 old/new lines although its
  unified-diff body contains 4.
- GNU patch consequently processed only the first two hunks; the zero-helper
  width check remained unchanged even though the wrapper script returned
  success.
- The hunk count is now 4/4. The subsequent verbose run confirmed:
  Hunk #1 succeeded at 3851.
  Hunk #2 succeeded at 13482 with fuzz 1.
  Hunk #3 succeeded at 13502.
- Both generated helper conditions now use MA_SIZE_MAX_IS_64BIT.

Build-system adjustment:
- Makefile's header recipe now executes:
  sh tools/apply-patches.sh
  This avoids relying on an executable bit that was not present in Git.

Accepted scope:
- REPAIR-001 is accepted as patch 0008 on the reconciliation branch for
  the verified 64-bit Linux/GCC target.
- main and upstream/miniaudio.h remain untouched.
- No claim is made for 32-bit, Windows/macOS/iOS/Android, ARM/NEON,
  native device backends, full make check, hardware audio or Engine
  integration. These remain separate future validation tasks.

======================================================================
END OF MA-FORK-IMPORT-001 — FULL-HEADER VALIDATION UPDATE
======================================================================



======================================================================
MA-FORK-RECONCILIATION — FIXED_V17 OVERLAP AUDIT (2026-12-26)
======================================================================

الهدف:
حسم التداخل بين إصلاحات fixed_v17 التالية وبين patches الموجودة في ma-fork:
REPAIR-006, 008, 011, 012, 014, 015, 017, 018, 019.
تمت مراجعة محتوى patches الفعلي وتحديد ما إذا كان التداخل في الدالة/المسار
نفسه أم مجرد تشابه في الغرض.

مرجع المصدر وحدود المقارنة:
- upstream miniaudio v0.11.26:
  commit 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
  header blob b8f61372d97c88b54b97227a5d1d60902726b8e4
- تم استرجاع مصدر S1-S45 الأصلي وإعادة بناء fixed_v12 من المصدر الأصلي
  والفرق التراكمي المسجل.
- fixed_v12 SHA-256:
  77d18b472dd0cf1726afd3231a3bdbff5e8caa2867596e00aa199f7af5032803
- لم نتمكن في هذه الجلسة من استرجاع ملف fixed_v17 الكامل نفسه من Library.
  لذلك عند الحديث عن مصدر fixed_v17، نعتمد على fixed_v12 الفعلي وعلى سجل
  الإصلاحات اللاحقة الذي يبين التغييرات من fixed_v12 إلى fixed_v17.
  لا نسجل ذلك على أنه مقارنة byte-for-byte للملف النهائي fixed_v17.
- تمت قراءة محتوى patches 0001 و0004 و0006 و0007 مباشرة من فرع المصالحة.

النتائج والقرارات:

1) REPAIR-006 مقابل patch 0001 — مختلفان ومتكاملان:
- REPAIR-006 يصلح دورة حياة Slot Allocator وJob Queue، وفشل تهيئة
  heap-backed objects، وتكرار uninit، وcustom resampler teardown،
  والتحقق المبكر من custom channel weights.
- patch 0001 يضيف تنسيقاً لنشر Resource Manager page jobs وترتيب التنفيذ،
  إلى جانب تغييرات Engine وma_sound.
- تشابه كلمات job/heap/lifecycle لا يعني أنها تعالج الوظائف نفسها.
القرار: الاحتفاظ بالإصلاحين وعدم اعتبار Resource Manager patch بديلاً عن
إصلاح Slot Allocator/Job Queue أو دورة حياة الكائنات الأخرى.

2) REPAIR-008 مقابل patch 0007 — تداخل مباشر في PCM العام وجزء مستقل:
- REPAIR-008 يوفر الدالة المشتركة:
  ma_clip_f32_for_pcm_conversion()
  لتطبيع NaN إلى صفر وقص القيم اللانهائية/الخارجة عن [-1,1] قبل التحويل
  إلى صيغ PCM الصحيحة.
- مسارات scalar وSSE2 وNEON في إصلاح REPAIR-008 تتعامل مع NaN والقيم
  الخارجة عن المجال قبل التحويل الصحيح.
- لذلك لا نكرر sanitization نفسه في دوال التحويل العامة التي يغطيها
  patch 0007.
- لكن REPAIR-008 يتضمن أيضاً إصلاحات مستقلة: signed left-shift UB،
  fixed-point gain overflow، تصحيح U8 silence midpoint عند 128،
  S24 sign extension، وفحوص نطاقات الذاكرة.
- patch 0007 يتضمن تعديلاً خاصاً داخل dr_mp3 لتحويل F32 إلى S16/SIMD،
  وهذا ليس نفس مسار دوال PCM العامة المشتركة.
القرار: عند استيراد REPAIR-008 نعتمد sanitizer المشترك كتنفيذ مركزي،
ونحتفظ بإصلاحاته الأخرى، ولا نحذف تعديل dr_mp3 الخاص من 0007.

3) REPAIR-011 مقابل patch 0001 — مسارات مختلفة:
- REPAIR-011 يعالج حسابات Resampler، وعدّ الإطارات في callbacks،
  وrelative range seek/loop في Data Source، ومؤشر Decoder، والتحويل
  بين seconds وframes.
- patch 0001 يعيد ضبط processing cache وresampler الخاصين بـma_sound
  بعد successful sound seek، ويعالج Decoder VFS initialization.
القرار: الاحتفاظ بالإصلاحين؛ لا يستبدل sound-node seek reset حواجز
Data Source/Decoder/Resampler في REPAIR-011.

4) REPAIR-012 مقابل patch 0001 — مالكو cache مختلفون:
- REPAIR-012 يتحقق من أعداد custom resampler callbacks، ويصلح logical
  Decoder cursor وinput cache بعد seek وread-ahead والسعة.
- patch 0001 يعيد ضبط cache وresampler في ma_sound engine node.
القرار: الاحتفاظ بكليهما؛ لا نخلط cache الـDecoder مع cache الـSound node.

5) REPAIR-014 مقابل patch 0006 — كتلة صمت نهائية مكررة، وبقية الإصلاحات إضافية:
- في مصدر fixed_v12 المتاح، نهاية
  ma_device__handle_duplex_callback_playback()
  تحتوي بالفعل على نفس سلوك patch 0006: إذا لم يتم إنتاج كل frameCount،
  يتم إسكات بقية خرج التشغيل.
- REPAIR-014 يضيف كذلك حواجز مبكرة لحالات cache/format/range الفاسدة،
  وفحوص سعات stack buffers وأعداد callback/converter، وتمرير أخطاء backend.
القرار: لا نضيف كتلة tail-silence نفسها مرتين عند استيراد REPAIR-014.
نحتفظ ببقية guards وerror propagation في REPAIR-014.
تبقى تغييرات WASAPI/AAudio في patch 0001 منفصلة.
ملاحظة الدليل: مصدر المقارنة هو fixed_v12 وسجل الإصلاحات اللاحقة، وليس
نسخة fixed_v17 النهائية التي لم نستطع استرجاعها في هذه الجلسة.

6) REPAIR-015 مقابل patch 0001 — cleanup أثناء init مقابل progress أثناء القراءة:
- REPAIR-015 يحفظ progress الصالح عند أخطاء Data Converter/Decoder،
  ويصرّف buffered resampler output، ويتحقق من cache/stack intermediary
  counts، ويحمي حساب سعات buffers.
- patch 0001 يغلق VFS handle عند فشل Decoder initialization الحقيقي.
القرار: مختلفان؛ نحتفظ بهما ولا نستبدل read-time partial progress
بـVFS initialization cleanup.

7) REPAIR-017 مقابل patches 0001/0002 — wrapper layer مقابل codec internals:
- REPAIR-017 يحمي Waveform phase/cursor وواجهات Vorbis/MP3/FLAC العامة
  من أخطاء skip/count/range/callback.
- patches 0001/0002 تعدل أجزاء داخلية من dr_wav/dr_flac/dr_mp3،
  metadata وSIMD وFLAC prediction.
القرار: الاحتفاظ بحماية wrapper وبالتحسينات الداخلية غير المتعارضة.
اختبارات REPAIR-017 استخدمت codec stubs مضبوطة؛ لم يتم اختبار فك ملفات
FLAC/MP3/Vorbis حقيقية أو round-trip كامل.

8) REPAIR-018 مقابل patch 0004 — نفس API لكن helper أفضل:
- الاثنان يرفعان دقة ma_resampler_set_rate_ratio() من denominator=1000
  إلى denominator=1,000,000.
- patch 0004 يضيف local upper-bound check.
- fixed_v17 يحتوي helper مشتركاً من REPAIR-007:
  ma_rate_ratio_to_uint32()
  يفحص NULL output وdenominator وfinite/positive ratio، ثم scaled ratio
  ونطاق uint32 قبل إجراء cast.
القرار: عند reconciliation، نستخدم helper المشترك للمسارين linear/generic،
ونستبدل local guard في patch 0004 بدلاً من بناء مسارين متكررين للتحويل.
يجب اختبار NaN وInf وzero والقيم الموجبة الصغيرة والحدود العليا ودقة 1.0004.

9) REPAIR-019 مقابل patch 0001 — نفس الإصلاح موجود بالفعل:
- patch 0001 يحتوي الشروط الثلاثة نفسها في generic Decoder وVFS narrow
  وVFS wide init: لا يرجع MA_NO_BACKEND ولا يغلق الملف إلا عند
  result != MA_SUCCESS.
القرار: REPAIR-019 ممثل بالفعل في patch 0001؛ لا ننشئ إصلاحاً مكرراً.

حالة patches الحالية:
- لا نحذف patch 0006 أو 0007 الآن؛ كلاهما جزء من baseline ma-fork الحالي.
- عند استيراد REPAIR-014 لاحقاً، نمنع تكرار كتلة الصمت النهائية من 0006.
- عند استيراد REPAIR-008 لاحقاً، نمنع تكرار sanitization العام من 0007
  مع إبقاء dr_mp3-specific hunk.
- نحتفظ بpatch 0001 بما فيه إصلاح REPAIR-019.
- يظل تغيير JACK الذي يثبت no-op process-wide error callback غير مقبول
  تلقائياً لأنه يوقف diagnostics الخاصة بالتطبيق المضيف.
- لم يتم إنشاء patch 0009 في هذه المراجعة؛ المخرجات هنا قرارات دمج
  وتوثيق فقط، بلا تغييرات على المصدر أو patch stack.
- لم يتغير upstream أو main.

الخطوة التالية حسب ترتيب سجل الإصلاحات:
نعود إلى أقدم إصلاح غير مستورد، وهو REPAIR-002 الخاص بحسابات PCM Ring
Buffer frame/byte. يجب فحص اعتماده على helpers من REPAIR-001/003/004
قبل إعداد patch مستقل واختباراته. لا نتجاوز REPAIR-002 لمجرد أن تدقيق
التداخل لإصلاحات لاحقة قد انتهى.

حدود التحقق:
- لا اختبارات منصة أصلية جديدة في هذه المراجعة.
- لا اختبارات جهاز صوت حقيقي أو codec media integration.
- لا اختبار Engine integration.
- تظل اختبارات تكامل Audio Engine مؤجلة حتى milestone 1.0v.

======================================================================
END OF MA-FORK-RECONCILIATION — FIXED_V17 OVERLAP AUDIT
======================================================================



======================================================================
MA-FORK-IMPORT-002 — PORT REPAIR-002 AS PATCH 0009 (2026-12-26)
======================================================================

الهدف:
نقل إصلاح حساب frameCount إلى bytes في PCM Ring Buffer إلى سلسلة ma-fork
من دون تغيير واجهات المكتبة العامة أو تعديل upstream.

مرجع المصدر:
- miniaudio v0.11.26
- commit: 877ea4a7c2601c7b0f2a44e83dfac42e6470fea6
- upstream header blob: b8f61372d97c88b54b97227a5d1d60902726b8e4
- fixed_v17 المرجعي هو fragment S1-S45، ولا يتم استخدامه كبديل للهيدر الكامل.

المشكلة:
- واجهات ma_pcm_rb_* تستقبل frame counts من نوع ma_uint32.
- طبقة ma_rb_* تستقبل byte counts من نوع size_t.
- acquire_read/acquire_write كانتا تضربان frame count في bytes-per-frame
  مباشرة قبل تمرير الناتج إلى ma_rb.
- commit_read/commit_write/seek_read/seek_write كانت تضرب قيم ma_uint32
  في BPF من نوع ma_uint32، ما يسمح بحدوث overflow قبل وصول الناتج إلى
  دوال ma_rb حتى على أنظمة 64-bit.
- acquire APIs قد تفقد جزءاً من الطلب قبل أن تتمكن ma_rb من تطبيق
  clamp الصحيح على السعة المتاحة.

التعديل في Patch 0009:
- أُضيف helper داخلي:
  ma_pcm_rb_get_size_in_bytes()
- يتحقق من المؤشرات، وBPF غير الصفري، وقابلية تمثيل frameCount في size_t،
  ومن حد SIZE_MAX / bytesPerFrame قبل الضرب.
- لا يكتب قيمة output إلا بعد نجاح جميع الفحوص.
- تم ربط العمليات الست به:
  ma_pcm_rb_acquire_read()
  ma_pcm_rb_acquire_write()
  ma_pcm_rb_commit_read()
  ma_pcm_rb_commit_write()
  ma_pcm_rb_seek_read()
  ma_pcm_rb_seek_write()
- تظل acquire operations محافظة على clamp behavior للطلبات الكبيرة
  القابلة للتمثيل.
- الطلب غير القابل للتمثيل يعيد MA_TOO_BIG قبل تعديل frame count أو output.
- الطلب القابل للتمثيل الذي يتجاوز سعة الحلقة يظل يصل إلى ma_rb ويُرفض
  بنتيجة السعة الأصلية MA_INVALID_ARGS.
- أُضيف فحص NULL لـpSizeInFrames في ma_pcm_rb_acquire_write()؛ كان غائباً
  في upstream لكنه موجود في مصدر S1-S45.
- لم نغير ma_pcm_rb_get_bpf() أو ma_pcm_rb_init_ex() أو
  ma_get_bytes_per_frame()؛ فحص عرض BPF وتهيئة الحلقة جزء من REPAIR-003
  وليس هذا الاستيراد.

اعتماد لازم أُضيف إلى نفس Patch:
- مصدر S1-S45 يتضمن subtraction-based boundary checks داخل
  ma_rb_commit_read() وma_rb_commit_write() قبل narrowing إلى ma_uint32.
- upstream v0.11.26 كان يحول readOffsetInBytes + sizeInBytes أو
  writeOffsetInBytes + sizeInBytes إلى ma_uint32 أولاً ثم يقارن الناتج.
- مصدر S1-S45 يتضمن أيضاً شرط
  offsetInBytes > subbufferSizeInBytes في ma_rb_seek_write().
  upstream v0.11.26 لم يكن يحتوي هذا الشرط في seek_write، رغم وجوده في
  seek_read.
- أول اختبار full-header كشف أن oversized ma_pcm_rb_seek_write() أعاد
  نجاحاً غير صحيح عند الطلب الكبير، بعد اجتياز بقية الفحوص ونجاح size-max.
- لذلك أضفنا إلى Patch 0009 حارس seek_write نفسه الموجود في المصدر
  المرجعي، إلى جانب حارسي commit_read/write. هذه الحواجز تمنع وصول
  byte count صحيح وموسع ثم التفافه أو اختزاله داخل طبقة ma_rb.
- هذا ليس توسيعاً اعتباطياً للنطاق؛ إنه شرط للحفاظ على نفس حدود generic
  ring buffer الموجودة في fixed_v17 بعد نقل فحوص الضرب إلى طبقة PCM.

الملفات:
- Patch:
  miniaudoi-fork_fixes/ma-fork/patches/
  0009-pcm-ring-buffer-checked-frame-byte-conversion.patch
- Patch Git blob:
  38da44ef2d4d2afa393272effbedf906788cfbc7
- Test:
  miniaudoi-fork_fixes/ma-fork/tests/pcm_rb_size_overflow.c
- Test Git blob:
  7b9b8955ceea6c66ef5959545fcda5cf5266307c
- Makefile Git blob بعد إضافة pcm-rb-overflow:
  7987afb2b26a522d7948313c2517884302273cfd
- Workflow Git blob بعد توسيع التحقق:
  b0266dda122821b585d36f9cc41ca27fdc75a4ab
- README Git blob:
  11e622f4252e51bd87b201dc78dcde3e7202a9e5

الاختبار:
- يهيئ f32 stereo PCM Ring Buffer بسعة 8 frames.
- يتحقق من helper في الحالة العادية: 8 frames × 8 bytes = 64 bytes.
- يختبر frameCount=0x20000008؛ القيمة الرياضية هي 0x100000040 bytes.
- على 64-bit يتأكد من بقاء الحجم الرياضي الكامل، لا 0x40 بعد الالتفاف.
- على size_t الأضيق يتأكد من MA_TOO_BIG وعدم تغيير output sentinel.
- يختبر acquire/commit/read العادية وصحة بيانات PCM.
- يختبر جميع wrapper paths الستة عند overflow.
- يختبر clamp لطلبات acquire الكبيرة عندما تكون قابلة للتمثيل.
- يختبر generic ma_rb commit boundary checks مباشرة.
- يختبر NULL pSizeInFrames في acquire_write.

البناء:
- أُضيف target: make pcm-rb-overflow
- يشغّل target الوضع العادي وMA_NO_STDINT، باستخدام:
  AddressSanitizer, UndefinedBehaviorSanitizer, float-cast-overflow
  و-fno-sanitize-recover=all.
- أُضيف target إلى make check.
- تم تحديث GitHub Actions لتطبيق patches 0001-0009 من upstream immutable
  وتشغيل:
  make size-max pcm-rb-overflow CC=gcc

حالة التحقق — GitHub Actions run #22:
- الرابط:
  https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51949855250
- المنصة: Ubuntu 24.04 x86_64 / GCC.
- تم التحقق من بصمة upstream immutable وتطبيق patches 0001-0009 بترتيبها.
- generated header SHA-256:
  7b47dfc32c747d99197b285113683f50b06ee63ca332646c6ac8974ae6ee9a09
- make size-max:
  - Default: PASS.
  - MA_NO_STDINT: PASS.
- make pcm-rb-overflow:
  - Default: PCM_RB_OVERFLOW_CHECKS=34 / RESULT=PASS.
  - MA_NO_STDINT: PCM_RB_OVERFLOW_CHECKS=34 / RESULT=PASS.
- الاختباران شُغّلا مع AddressSanitizer وUndefinedBehaviorSanitizer
  وfloat-cast-overflow و-fno-sanitize-recover=all.
- ASAN_OPTIONS=detect_leaks=0؛ لذلك لا ندعي تغطية LeakSanitizer في هذا
  التشغيل.
- التشغيل الأول كشف نقص حارس generic ma_rb_seek_write()؛ أضفناه إلى
  patch 0009 ثم نجح تشغيل #22 كاملاً.
- لا ندعي اختبار 32-bit runtime؛ runner الحالي x86_64 فقط.
- لا ندعي اختبار Windows/Apple/Android/ARM native SDK أو جهاز صوت حقيقي.
- لا يوجد Engine integration test؛ ما زال مؤجلاً حتى milestone 1.0v.

القرار:
- Patch 0009 مقبول بوصفه استيراد REPAIR-002 إلى ma-fork للمنصة التي تم
  التحقق منها: Ubuntu 24.04 x86_64/GCC.
- الخطوة التالية هي REPAIR-003؛ نحافظ على فصل فحوص BPF وma_pcm_rb_init_ex()
  عن إصلاحات frame-to-byte الستة في patch 0009.
- عند استيراد REPAIR-010 لاحقاً، لا نكرر generic ma_rb_commit_read/write
  وma_rb_seek_write bounds الموجودة بالفعل في patch 0009؛ نستورد بقية
  إصلاحات pointer-offset وsubbuffer layout.
- لم يتم تعديل main أو upstream/miniaudio.h.

======================================================================
END OF MA-FORK-IMPORT-002 — PORT REPAIR-002 AS PATCH 0009
======================================================================


======================================================================
MA-FORK-IMPORT-003 — PORT REPAIR-003 AS PATCH 0010 (2026-12-26)
======================================================================

الهدف:
نقل إصلاحات عرض Bytes Per Frame والقنوات الديناميكية إلى ma-fork،
مع الحفاظ على واجهات miniaudio العامة وتخطيط البنى، وعدم وضع حد
MA_MAX_CHANNELS على واجهات PCM Ring Buffer وDelay الديناميكية.

مرجع المصدر:
- miniaudio v0.11.26
- upstream Git blob: b8f61372d97c88b54b97227a5d1d60902726b8e4
- upstream SHA-256: 6b376c7fbb1352ba1e0e432ab66069b335ea9405e45cb6c30b97ef0f3c9c3e0e
- fixed_v17 هو fragment من S1 إلى S45، وليس بديلاً للهيدر الكامل.
- patch 0009 يظل مسؤولاً عن تحويلات frame-to-byte داخل واجهات PCM RB الست؛
  هذا الإصلاح يتناول BPF أثناء التهيئة وحجم ذاكرة Delay.

المشكلة:
- ma_get_bytes_per_frame() في upstream يرجع ma_uint32 ويحسب
  ma_get_bytes_per_sample(format) * channels بعرض 32-bit.
- عند f32 وchannels=0x40000001 تكون القيمة الرياضية:
  4,294,967,300 bytes، لكنها تلتف إلى 4 عند الضرب في ma_uint32.
- ma_pcm_rb_init_ex() يخزن BPF في ma_uint32؛ لذلك لا يمكنه تمثيل
  قيمة BPF التي تتجاوز UINT32_MAX ويجب رفضها قبل التضييق.
- ma_delay لا يخزن BPF في حقل ma_uint32؛ يجب أن يحتفظ بالحجم الحقيقي
  حتى يفحص overflow في الضرب وإمكان التمثيل في size_t قبل allocation.
- مؤشر العينة في ma_delay_process_pcm_frames() كان يضرب cursor في
  channels داخل ma_uint32، ما يسمح بالتفاف فهرس العينة.

التعديل في Patch 0010:
1) ma_pcm_rb_init_ex():
- فحص channels != 0.
- التحقق من مجال ma_format قبل استدعاء ma_get_bytes_per_sample()،
  لأن جدول أحجام العينات في upstream مفهرس مباشرة بالقيمة.
- حساب bytesPerSample * channels داخل ma_uint64.
- إرجاع MA_TOO_BIG إذا تجاوزت القيمة UINT32_MAX، ثم تضييقها إلى
  ma_uint32 بعد التحقق فقط.
- فحص حجم subbufferSizeInFrames وsubbufferStrideInFrames بعد تحويلهما
  إلى bytes مقابل MA_SIZE_MAX قبل تكوين قيم size_t وتمريرها إلى ma_rb_init_ex().
- لا نضع MA_MAX_CHANNELS كقيد على هذا API.

2) ma_delay_init():
- فحص channels وdelayInFrames غير الصفريين.
- حساب f32 BPF مباشرة في ma_uint64 بدلاً من helper الذي يرجع ma_uint32.
- منع overflow في ضرب delayInFrames * bytesPerFrame داخل ma_uint64.
- فحص bufferSizeInBytes مقابل MA_SIZE_MAX قبل تحويله إلى size_t.
- تمرير الحجم المحسوب والمتحقق منه إلى ma_malloc().
- استخدام ma_zero_memory_64() لمسح عدد البايتات نفسه، كي لا نعيد الحساب
  عبر ma_get_bytes_per_frame() ذي العرض الضيق.

3) ma_delay_process_pcm_frames():
- تغيير iBuffer إلى size_t.
- إجراء الضرب بعد تحويل cursor وchannels إلى size_t، فلا يحدث ضرب
  ma_uint32 ثم محاولة توسيعه بعد وقوع الالتفاف.

النطاق الذي لم نغيره:
- لم نغير public ma_get_bytes_per_frame() أو ABI أو layout للبنى؛
  مستهلكو helper العام يحتاجون تدقيقاً منفصلاً قبل أي تغيير شامل.
- لم نستورد إضافات لاحقة تخص pointer offsets أو preallocated stride
  narrowing أو generic subbuffer layout؛ تظل ضمن REPAIR-010.
- لم نكرر أي تغييرات في patch 0009.
- لا يوجد حد MA_MAX_CHANNELS=254 أو 32 على واجهات PCM RB/Delay هذه.

الاختبار:
- الملف:
  miniaudoi-fork_fixes/ma-fork/tests/pcm_dynamic_channels.c
- Git blob validated at run #27:
  2f682e98e0c8d118781f9645d3f70497cc07876d
- يهيئ PCM RB بعدد 255 قناة ويتحقق من BPF=1020.
- يهيئ Delay بعدد 255 قناة ويعالج إطارين (510 عينات) ويتحقق من القيم.
- يرفض PCM RB BPF البالغ 4,294,967,300 ب MA_TOO_BIG.
- يستخدم allocator callback رافضاً كي يسجل طلب Delay الحقيقي؛ على 64-bit
  يتلقى 4,294,967,300 bytes، وعلى size_t ضيق يجب أن يرفض قبل allocator.
- يختبر overflow في حاصل ضرب Delay داخل ma_uint64 قبل allocation.
- يختبر channel count صفر، وdelay frames صفر، وunknown/negative/out-of-range
  sample format.
- لا توجد stubs؛ الاختبار يبني complete generated header.
- target make pcm-dynamic-channels يشغل الاختبار مرتين:
  default و-DMA_MAX_CHANNELS=32.
- تستخدم الاختبارات AddressSanitizer وUndefinedBehaviorSanitizer
  وfloat-cast-overflow و-fno-sanitize-recover=all.
- ASAN_OPTIONS=detect_leaks=0؛ لذلك لا ندعي LeakSanitizer coverage.

حالة التحقق — GitHub Actions run #27:
- الرابط:
  https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51953833039
- المنصة: Ubuntu 24.04 x86_64 / GCC.
- تم التحقق من upstream immutable SHA-256.
- جميع patches 0001-0010 طُبقت بالترتيب؛ hunks الثلاثة في 0010 نجحت،
  ولم ينتج patch reject.
- generated header SHA-256:
  4afb3e886322928c9ad1fd91b696e13a3837c765995caa9682fb4dfecdd3d3af
- make size-max:
  Default PASS، وMA_NO_STDINT PASS.
- make pcm-rb-overflow:
  Default: 34 checks PASS.
  MA_NO_STDINT: 34 checks PASS.
- make pcm-dynamic-channels:
  Default: 14 checks PASS.
  MA_MAX_CHANNELS=32: 14 checks PASS.
- جميع الأهداف المطلوبة انتهت بنجاح.
- لا ندعي اختبار 32-bit runtime؛ تم تشغيل CI على x86_64 فقط.
- لم يتم اختبار Windows/macOS/iOS/Android/ARM native SDK أو backend
  صوت حقيقي أو جهاز مادي.
- لم يتم تنفيذ Full Audio Engine integration.

القرار:
- Patch 0010 مقبول بوصفه استيراد REPAIR-003 إلى ma-fork على المنصة
  التي جرى التحقق منها: Ubuntu 24.04 x86_64/GCC.
- الخطوة التالية في ترتيب الإصلاحات هي REPAIR-004 الخاص بتوسيع frame
  sizes وحراس PCM range.
- لم يتم تعديل main أو upstream/miniaudio.h.

======================================================================
END OF MA-FORK-IMPORT-003 — PORT REPAIR-003 AS PATCH 0010
======================================================================


======================================================================
MA-FORK-IMPORT-004 — REPAIR-004 PORT STATUS (PATCHES 0011-0013)
التاريخ: 2026-12-26
======================================================================

الحالة:
- تم اعتماد الجزء المنفذ من REPAIR-004 على منصة التحقق:
  Ubuntu 24.04 x86_64 / GCC.
- الإصلاح موزع على patches 0011 و0012 و0013 حتى لا تختلط تغييرات
  public PCM arithmetic مع مسارات الأجهزة المختلفة.
- لا يعني هذا أن REPAIR-004 انتهى بالكامل؛ ما زالت CoreAudio وsndio
  وaudio(4) وOSS وOpenSL ومسارات cache/intermediary الأخرى قيد المراجعة.
- لم ننتقل إلى REPAIR-005.

PATCH 0011 — WIDEN BPF AND GUARD PCM FRAME RANGES
- Patch blob:
  129ef238d490740296cfca24e9af0f1167b15ffc
- Test: tests/pcm_bpf_range.c
- تم توسيع ma_get_bytes_per_frame() إلى ma_uint64 وإضافة helper
  للضرب الآمن ma_uint64_mul_checked() وhelper لحساب نطاق PCM:
  ma_get_pcm_frame_range_size().
- تم تدقيق نطاقات الإطارات/البايتات في واجهات PCM المشتركة قبل استعمال
  المؤشرات أو النسخ أو التصفير.
- CI run #31:
  https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51959379259
- نجح الاختبار في default وMA_NO_STDINT وMA_MAX_CHANNELS=32.
- generated header SHA-256:
  de2bb51fc051630950abcf44fa9a858474654e493eab42bdc4af3d85301ba117
- اختبار هذا الجزء يعطّل Device I/O عمداً، ولا يثبت سلامة أي backend.

PATCH 0012 — DIRECTSOUND AND WINMM BUFFER SIZE GUARDS
- Patch blob:
  f079a0c4efd8e22c4f4ce362f118ae579fc85efc
- DirectSound:
  * فحص period bytes والحجم الكلي قبل التحويل إلى DWORD.
  * فحص حجم silent-padding لفترتين، لأنه يستخدم حساباً منفصلاً داخل
    data loop وقد يلتف حتى لو كان حجم buffer نفسه قابلاً للتمثيل.
  * توسيع BPF وحسابات الحجم الكلي مع تحويل الطرف الأيسر إلى ma_uint64
    قبل الضرب لمنع overflow داخل intermediate ma_uint32.
- WinMM:
  * جعل ma_get_period_size_in_bytes() ترجع ma_uint64 مع multiplication
    checked.
  * فحص capture/playback period size وعدد الفترات ومصفوفات WAVEHDR
    ومجموع heap layout وإزاحات intermediate buffers.
  * لا يتم تضييق الحجم إلى DWORD داخل WAVEHDR.dwBufferLength إلا بعد
    إثبات أنه <= 0xFFFFFFFF.
  * توسعة BPF في read/write callbacks وفحص frameCount * BPF قبل
    حساب pointer offsets.
- CI run #32:
  https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51970290864
- اجتاز تطبيق stack وwarnings (C89/C11/C++17) وsmoke وwin-compile
  (MinGW) وsize-max واختبارات PCM السابقة.
- generated header SHA-256:
  c4eb727437fd341e16cfb5140c86135ac3508ad0a2735d42b9043b7c2e32d301
- MinGW هنا compile-only؛ لم نشغّل Windows native runtime ولا جهاز
  DirectSound/WinMM حقيقياً.

PATCH 0013 — PULSEAUDIO AND JACK BUFFER SIZE GUARDS
- Commit:
  1602c88fd73ec03e97beb6f9d1ddb066d27f27d6
- Patch blob:
  5081bcb4dcb0f9c91eafd026b93959ff984bef17
- Test: tests/backend_size_guards.c
- Make target: make backend-size-guards

PulseAudio:
- pa_buffer_attr يحتوي على حقول uint32_t؛ القيمة UINT32_MAX تعمل كإشارة
  لترك PulseAudio يختار قيمة افتراضية.
- يتم الآن حساب period bytes وaggregate maxlength باستخدام checked
  ma_uint64 arithmetic.
- عند عدم إمكان تمثيل الحجم أو عند format غير صالح أو periods/frame count
  صفر، تُستخدم sentinel بدلاً من truncation.
- تم إلغاء مسار القسمة على periods عندما يكون periods=0.
- BPF في callbacks الخاصة بالقراءة والكتابة صار ma_uint64 مع zero guard.

JACK:
- تمت إضافة helper لحساب PCM intermediary buffer bytes باستخدام
  ma_get_pcm_frame_range_size().
- تمت إضافة helper لفحص port-array byte size قبل allocation.
- الفحوصات مستخدمة في initial capture/playback allocations وفي callback
  الذي يعيد تخصيص intermediate buffers عند تغيّر JACK buffer size.
- لم نعد نحسب frameCount * BPF أو channels * sampleSize داخل نوع ضيق
  قبل فحص النتيجة.

اختبار 0013:
- يختبر دوال الحجم الداخلية الفعلية من داخل نفس implementation TU،
  وليس نسخة مستقلة مكررة من الخوارزمية.
- Pulse: حالة طبيعية، حجم أكبر من UINT32، periods=0، وinvalid sample format.
- JACK: allocation طبيعي، overflow في frameCount * BPF، port-array طبيعي،
  overflow في portCount * elementSize، وportCount=0.
- الاختبار لا يفتح أي صوت device ولا يدّعي اختبار عتاد أو تشغيل backend.
- CI run #33:
  https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51972423585
- جميع خطوات التشغيل نجحت:
  * apply patches 0001-0013 على upstream immutable.
  * warnings وsmoke وwin-compile.
  * size-max وPCM RB وdynamic channels وBPF range.
  * BACKEND_SIZE_GUARD_RESULT=PASS.
- generated header SHA-256:
  c25c4927cb2bfb5f110e8d82075cd901dde7c61fa55681e74cc6b178970ba8c8

حدود التحقق:
- جميع هذه الاختبارات تمت على Ubuntu 24.04 x86_64/GCC.
- sanitizer targets تستخدم ASan وUBSan وfloat-cast-overflow مع
  -fno-sanitize-recover=all.
- ASAN_OPTIONS=detect_leaks=0؛ لا ندعي LeakSanitizer coverage.
- لا يوجد 32-bit runtime ولا ARM/NEON test.
- لا يوجد native macOS/CoreAudio أو iOS أو Android/OpenSL runtime test.
- لا يوجد BSD audio4/OSS runtime test ولا physical audio device test.
- لا يوجد Full Audio Engine integration test؛ يظل مؤجلاً حتى milestone 1.0v.
- سجل CI في run #32 و#33 تحذيراً واحداً غير قاتل من نوع
  -Wlong-long أثناء C89/pedantic:
  line 59602 في run #32، وline 59713 في run #33.
  يظهر التحذير في stack الحالي؛ لم يمنع نجاح CI، لكنه يبقى TODO منفصلاً
  لتحديد مصدره وإصلاحه دون توسيع نطاق REPAIR-004.

القرار:
- PATCH 0011 و0012 و0013 مقبولة ضمن منصة Ubuntu 24.04 x86_64/GCC
  ومصفوفة الاختبارات المنفذة فقط.
- هذا قبول للجزء المنفذ من REPAIR-004، وليس إعلاناً بانتهاء جميع
  backends.
- الخطوة التالية داخل REPAIR-004: CoreAudio، sndio، audio(4)، OSS،
  OpenSL ES، ثم device input cache/intermediary allocations المتبقية.
- لا نبدأ REPAIR-005 قبل تدقيق هذه المسارات وتوثيقها.
- لم يتم تعديل main أو upstream/miniaudio.h.

======================================================================
END OF MA-FORK-IMPORT-004 — PARTIAL BACKEND PORTS 0011-0013
======================================================================


======================================================================
MA-FORK-IMPORT-004A — PATCH 0014 (COREAUDIO + SNDIO)
التاريخ: 2026-12-26
======================================================================

الحالة:
- تم قبول patch 0014 في فرع reconcile/fixed-v17-s1-s45 بعد نجاح
  GitHub Actions run #36.
- لم يتغير upstream/miniaudio.h أو main؛ التعديل محفوظ كpatch مرقم
  ضمن ma-fork.

الملفات:
- Patch:
  miniaudoi-fork_fixes/ma-fork/patches/0014-coreaudio-sndio-buffer-size-guards.patch
- Patch Git blob SHA:
  2ce932d22e491417d5c721ad1ea37c329d3d5aac
- Regression:
  miniaudoi-fork_fixes/ma-fork/tests/backend_layout_size_guards.c
- Test Git blob SHA:
  d2c8996688d43ac21851ac1fa4684875c157ecdb
- Make target:
  make backend-layout-size-guards
- Makefile blob SHA at this review:
  5705f0b377ed932de28533f8678e22c157f902b5

CoreAudio:
- تمت إضافة ma_get_audio_buffer_list_allocation_info() كحساب مشترك
  مستقل عن CoreAudio SDK. يحسب header/descriptor array/data offsets
  وحجم التخصيص باستخدام checked ma_uint64 arithmetic، ثم يفحص قابلية
  التمثيل في MA_SIZE_MAX.
- في interleaved layout يوجد descriptor واحد يحمل كل القنوات؛ وفي
  non-interleaved يوجد descriptor واحد لكل قناة.
- تتم مراجعة حجم البيانات لكل AudioBuffer منفرداً لأن
  AudioBuffer.mDataByteSize حقل UInt32؛ نجاح الحجم الإجمالي في size_t
  لا يكفي وحده لإثبات قابلية تمثيل هذا الحقل.
- أعيد بناء ma_allocate_AudioBufferList__coreaudio() حول helper كي لا
  يجري ضرب أو جمع حجم allocation في أنواع ضيقة قبل التحقق.
- بقي تخطيط البيانات interleaved/planar كما كان، مع استخدام offset
  محسوب ومتحقق منه.

sndio:
- sio_read وsio_write يعيدان size_t؛ المتغير الذي يستقبل النتيجة أصبح
  size_t بدلاً من int لتجنب تضييق قيمة الإرجاع.
- حجم PCM المطلوب قبل النداء يحسب عبر
  ma_get_pcm_frame_range_size()، ولا يتم حساب frameCount * BPF
  داخل نوع ضيق قبل التحقق.
- لا يدعي هذا التصحيح اختباراً على sndio runtime أو BSD.
- لم نغير سياسة التعامل مع short I/O: أي نتيجة غير صفرية ما زالت
  تعامل كما كانت في upstream باعتبارها نجاحاً للطلب؛ يجب مراجعة هذا
  العقد مستقلاً قبل تغيير دلالات framesRead/framesWritten.

الاختبار:
- الاختبار يستدعي helper الحقيقي داخل implementation translation unit.
- لا يعطل الاختبار حساب helper، لكنه يعرّف MA_NO_DEVICE_IO لتجنب
  اعتماد الاختبار على SDK أصلي أو فتح جهاز.
- interleaved f32 stereo / 64 frames:
  dataOffset=96, allocationSize=608, dataSizePerBuffer=512,
  bufferCount=1.
- planar f32 stereo / 64 frames:
  dataOffset=128, allocationSize=640, dataSizePerBuffer=256,
  bufferCount=2.
- حالات الرفض تشمل:
  * تخطي UInt32 في mDataByteSize.
  * overflow في حساب حجم PCM الكلي.
  * overflow في descriptor-array allocation.
  * sizeInFrames=0 وchannels=0 وma_format_unknown.
- يفحص الاختبار أيضاً أن output parameters تبقى دون تغيير عند الفشل
  في الحالات التي تتطلب ذلك.
- النتيجة: BACKEND_LAYOUT_SIZE_GUARD_RESULT=PASS checks=8.
- نجح الهدف في default وMA_NO_STDINT.

التحقق الكامل — GitHub Actions run #36:
- الرابط:
  https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51974722808
- التصحيح الذي سبق الاختبار:
  commit 26f720a7d6e65072e3fd16b75d5d463156dc736e.
- كان run #35 قد فشل عند تطبيق hunk helper الأول بسبب قلة context
  المثبتة في unified diff؛ لم يكن الفشل ناتجاً عن فشل اختبار منطقي.
- أضيفت أسطر context أصلية إضافية فقط، دون تغيير حساب helper أو
  كود backend أو الاختبار، ثم نجح تطبيق patch في run #36.
- تحقق immutable upstream snapshot، وطبقت patches 0001-0014 بالترتيب.
- نجحت warnings (C89/C11/C++17)، smoke، MinGW compile-only،
  size-max، PCM RB، dynamic channels، BPF range، backend-size-guards،
  وbackend-layout-size-guards.
- BACKEND_LAYOUT_SIZE_GUARD_RESULT=PASS checks=8 في default
  وMA_NO_STDINT.
- generated header SHA-256:
  726ca67e6794ceb9034a19737d2045cd1dccfd326e867ba98d7f86a5a1cedd4e

حدود التحقق:
- المنصة Ubuntu 24.04 x86_64/GCC.
- MinGW اختبار ترجمة فقط؛ لا يعني تشغيل Windows.
- لم يتم بناء CoreAudio مع Apple SDK أو تشغيل جهاز CoreAudio فعلي.
- لم يتم تشغيل sndio أو BSD runtime.
- لم يتم اختبار 32-bit runtime أو ARM/NEON أو الأجهزة الفعلية.
- ASAN_OPTIONS=detect_leaks=0؛ لا ندعي LeakSanitizer coverage.
- Full Audio Engine integration يظل مؤجلاً حتى milestone 1.0v.
- تحذير C89 -Wlong-long السابق ما زال TODO منفصلاً؛ لم يصلحه patch 0014.

القرار:
- PATCH 0014 مقبول في ma-fork ضمن حدود CI المذكورة.
- لا يعني قبول patch 0014 اكتمال REPAIR-004؛ يتبقى audio(4)، OSS،
  OpenSL ES، ومسارات device cache/intermediary.
- لم يتم تعديل main أو upstream/miniaudio.h.

======================================================================
END OF MA-FORK-IMPORT-004A — PATCH 0014
======================================================================



======================================================================
MA-FORK-IMPORT-004B — PATCH 0015 (AUDIO(4) / AUDIO4)
التاريخ: 2026-12-26
======================================================================

الحالة:
- Patch 0015 مقبول في فرع reconcile/fixed-v17-s1-s45 بعد نجاح
  GitHub Actions run #43.
- بقي REPAIR-004 مفتوحاً؛ ما زال OSS وOpenSL ES ومسارات device
  cache/intermediary بحاجة إلى المراجعة.
- لم يتم تعديل main أو upstream/miniaudio.h.

الملفات والهوية:
- Patch:
  miniaudoi-fork_fixes/ma-fork/patches/0015-audio4-buffer-size-guards.patch
- Patch blob SHA:
  67db5ab18437213c7be88084c3ca2d46bae6da5b
- Test:
  miniaudoi-fork_fixes/ma-fork/tests/audio4_size_guards.c
- Test blob SHA بعد تصحيح التوقعات:
  e01085633189b50693e4adc61da0259f774ecfbf
- Make target:
  make audio4-size-guards
- Makefile blob SHA:
  be50b9deafb30171b0eb2c9fce5e3ae81d38f4a2
- Workflow blob SHA:
  d8775ce0edab9a927bc5271af52474a55ba47c32
- Patch creation commit:
  38df3de4d6e675d5017a89b6cfbf8c8500580ffa
- Test expectation correction commit:
  3dd1a72a47d254012c43aaf1db340d64f960ba2d

نطاق التغيير:
1) أضيف helper ma_get_pcm_frame_range_size_with_limits():
   - يعتمد على ma_get_pcm_frame_range_size() الموجود من patch 0011.
   - يفرض حداً أدنى وحداً أقصى لحجم PCM.
   - يتحقق من قابلية التمثيل في MA_SIZE_MAX.
   - لا يكتب إلى output عند الفشل.
2) أضيف helper ma_get_pcm_frame_count_from_byte_count():
   - يتحقق من format وchannels وBPF وoutput pointer.
   - يحسب عدد الإطارات بقسمة ma_uint64 دون تضييق مسبق.
   - يتجاهل ذيل البايتات الذي لا يكمل إطاراً، حفاظاً على سلوك callback
     الحالي.
   - يعيد MA_TOO_BIG إذا تجاوز عدد الإطارات MA_UINT32_MAX.
3) NetBSD audio(4):
   - يحسب حجم الكتلة في ma_uint64 بدلاً من ma_uint32.
   - يفحص frame count وPCM byte range قبل تحويل الحجم إلى unsigned
     field fdInfo.blocksize.
   - يفحص blocksize الذي يعيده النظام قبل تحويله إلى frame count.
4) OpenBSD audio(4):
   - يفحص حجم الكتلة قبل تخزينه في fdPar.round.
   - يتحقق من format وchannels وround بعد AUDIO_GETPAR لتجنب القسمة
     على BPF غير صالح أو صفر.
   - يحول حجم الكتلة إلى frames عبر helper واسع ومتحقق منه.
5) read/write callbacks:
   - أصبح نوع نتيجة POSIX read()/write() هو ssize_t بدلاً من int.
   - يتم حساب frameCount * BPF باستخدام helper مع حد MA_SSIZE_MAX
     قبل تحويل الحجم إلى size_t وتمريره إلى النظام.
   - يحول عدد البايتات العائد إلى frames دون cast مسبق إلى ma_uint32.

ملاحظة مهمة عن أنواع حقول audio(4):
- NetBSD fdInfo.blocksize وOpenBSD fdPar.round حقول غير موقعة؛ لذلك
  استخدمنا حد التمثيل غير الموقع (UINT_MAX) بدلاً من افتراض INT_MAX.
- لا يعني هذا أن الحجم صالح تلقائياً: ما زالت فحوصات BPF وMA_SIZE_MAX
  وعدد الإطارات مطلوبة قبل وبعد ioctl.

الاختبار:
- tests/audio4_size_guards.c يختبر helpers الفعلية التي يستخدمها
  implementation، ولا يفتح جهاز صوت.
- يغطي:
  * الحجم الطبيعي وحد الحد الأدنى 16 bytes.
  * تجاوز الحد الأقصى مع إبقاء output دون تغيير.
  * رفض min > max.
  * تحويل s16 stereo: 512 bytes إلى 128 frames.
  * 510 bytes إلى 127 frames مع تجاهل الذيل غير المكتمل.
  * تجاوز عدد الإطارات UINT32_MAX، وformat/channels/output غير صالح.
- Make target يعمل في default وMA_NO_STDINT.
- النتيجة في كلا الوضعين:
  AUDIO4_SIZE_GUARD_RESULT=PASS checks=10

التحقق:
- CI #42:
  https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51984366819
  طبقت جميع patches 0001-0015 بنجاح واجتازت warnings وsmoke وبقية
  الاختبارات السابقة، لكن توقفت في الاختبار الجديد بسبب توقع خاطئ:
  s16 stereo يحتاج 4 bytes/frame؛ لذلك 512 bytes = 128 frames وليس 64.
- تم تصحيح توقعات الاختبار فقط، دون تغيير منطق Patch 0015.
- CI #43:
  https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/51985099865
- تحقق immutable upstream SHA-256، وطبقت patches 0001-0015 بالترتيب.
- نجحت warnings (C89/C11/C++17)، smoke، MinGW compile-only، size-max،
  PCM RB، dynamic channels، BPF range، Pulse/JACK وCoreAudio layout
  وaudio4 size guards.
- AUDIO4_SIZE_GUARD_RESULT=PASS checks=10 في default وMA_NO_STDINT.
- Generated header SHA-256:
  6fa56eed9d11929fe5ab2f07523690929e554390adfd959a73469f967191eafa

حدود التحقق:
- CI على Ubuntu 24.04 x86_64/GCC.
- اختبار audio4 هو اختبار حسابات helpers المشتركة؛ لم يتم بناء مسارات
  backend باستخدام NetBSD/OpenBSD native headers أو تشغيل جهاز audio(4).
- MinGW compile-only، ولا يختبر audio(4) أو BSD.
- لم يتم اختبار 32-bit runtime أو ARM/NEON أو أجهزة فعلية أو Audio
  Engine integration.
- ASAN_OPTIONS=detect_leaks=0؛ لا ندعي LeakSanitizer coverage.
- تحذير C89 غير القاتل -Wlong-long لا يزال موجوداً في الكود السابق
  (generated header line 59950)، ولم يعالجه patch 0015.

القرار:
- PATCH 0015 مقبول ضمن منصة CI ومصفوفة الاختبارات المذكورة فقط.
- ما زال REPAIR-004 غير مكتمل. الخطوة التالية: OSS، ثم OpenSL ES،
  ثم device input cache/intermediary allocations المتبقية.
- لم يتم تعديل main أو upstream/miniaudio.h.

======================================================================
END OF MA-FORK-IMPORT-004B — PATCH 0015
======================================================================


======================================================================
متابعة مراجعة ma-fork — 2026-12-27
======================================================================

نطاق العمل:
- الفرع العامل: reconcile/fixed-v17-s1-s45
- لم يتم تعديل main أو upstream/miniaudio.h.
- هذا السجل يوثق متابعة patch 0016 ومراجعة OSS، وليس اعتماداً نهائياً قبل اكتمال CI.

OSS / patch 0016:
- تمت مراجعة patch 0016 مقابل الملاحظات السابقة في REPAIR-004.
- دليل OSS Programmer's Guide يوضح أن SNDCTL_DSP_SETFRAGMENT ينبغي إرساله مباشرة بعد فتح الجهاز، وأنه يسجل طلباً ليستخدم بعد تثبيت خصائص sampling النهائية.
- لذلك أعيد ترتيب OSS initializer لإرسال الطلب بعد open وقبل ضبط format/channels/rate، مع إبقاء قراءة GETISPACE/GETOSPACE بعد الضبط لمعرفة حجم وعدد الفترات الفعليين.
- تم رفض periodCount غير الصفري الأقل من 2؛ الصفر يبقى طلباً لترك العدد للمشغل.
- تم تقييد حجم fragment قبل التقريب بحيث لا يتجاوز INT_MAX، والتحقق أن الحجم المقرب قوة اثنين قابلة للتمثيل في حقل int.
- بقيت حدود read/write مع ssize_t وMA_SSIZE_MAX، والتحويل من bytes الفعلية إلى frame count.
- اختبارات tests/oss_size_guards.c حُدثت لتغطي رفض periodCount=1، والحد الأعلى 2^30، والرفض عندما يؤدي التقريب إلى حجم يتجاوز الحد.
- الاختبار يستخدم MA_NO_DEVICE_IO ويختبر helpers حسابية؛ لا يثبت تشغيل OSS backend أو جهاز صوت فعلي.
- كان CI run #52 ناجحاً للكود السابق قبل هذه التعديلات، ولا يُستخدم دليلاً على صحة النسخة المعدلة.
- CI run #56 اكتمل بنجاح بتاريخ 2026-12-27 على commit 2c5270372c9a64faa88d24fb02d078e0cece72ef؛ تم التحقق من upstream snapshot المثبت وتطبيق patches 0001–0016 بالترتيب.
- اجتازت warnings (C89/C11/C++17)، وsmoke (ALL PASSED)، وMinGW compile-only، واختبارات size-max وPCM وbackend وaudio4 وOSS.
- OSS_SIZE_GUARD_RESULT=PASS checks=15 في default وMA_NO_STDINT.
- Generated header SHA-256: e24b475152308dc58d4c679fa46770a419844c93516be6a204ef4063950a0695.
- بقي تحذير C89 غير قاتل -Wlong-long في ma_pcm_rb_pointer_distance() (generated header line 60119)، وهو منفصل عن patch 0016.
- القرار: patch 0016 ACCEPTED ضمن Ubuntu 24.04 x86_64/GCC full-header CI فقط؛ اختبار OSS يستخدم MA_NO_DEVICE_IO، ولا يثبت BSD native runtime أو 32-bit runtime أو تشغيل جهاز OSS فعلي.
- بعد نجاح CI، يكون القبول محصوراً في Ubuntu 24.04 x86_64/GCC واختبارات الحساب/الإنشاء/التحويل المدرجة. لا يعني ذلك BSD native build أو اختبار جهاز OSS فعلياً أو 32-bit runtime.

قرار المراجعة:
- patch 0016 يحتاج نجاح CI على النسخة المعدلة قبل اعتماده.
- لا يزال REPAIR-004 مفتوحاً.
- مسار المراجعة التالي: OpenSL ES buffer sizing؛ يجب فحص حسابات single-period وaggregate allocation قبل size_t allocation، وحد SLuint32 الذي تستقبله Android Simple Buffer Queue Enqueue، ثم مراجعة مسارات device cache/intermediary الأخرى.
- يجب أن يبقى كل ادعاء عن Android NDK/native backend compile أو device runtime منفصلاً عن الاختبار الحسابي المشترك.

======================================================================
END OF FOLLOW-UP REVIEW — 2026-12-27
======================================================================

تأكيد حالة التوثيق — 2026-12-27:
- تم استعادة السجل الكامل من النسخة السابقة قبل التحديث الجزئي، مع الحفاظ على جميع الملاحظات التاريخية.
- يظل قرار اعتماد OSS محصوراً بنتيجة GitHub Actions run #56 وبحدودها المذكورة أعلاه.


======================================================================
OPENSL ES SIZE AUDIT — SOURCE REVIEW 2026-12-27
======================================================================

مرجع المصدر:
- تمت مراجعة النسخة المثبتة وغير المعدلة:
  miniaudoi-fork_fixes/ma-fork/upstream/miniaudio.h
- Upstream blob SHA:
  b8f61372d97c88b54b97227a5d1d60902726b8e4
- لم يتم تعديل OpenSL source في هذه المراجعة؛ هذه نتائج audit أولي لتحديد نطاق REPAIR-004 التالي.

1. Android buffer-queue callbacks
- Capture callback في المصدر قرب lines 40395–40420، وplayback callback قرب 40420–40450.
- يحسب كل callback:
  periodSizeInBytes = internalPeriodSizeInFrames * ma_get_bytes_per_frame(...)
- ثم يحسب عنوان الفترة:
  currentBufferIndex * periodSizeInBytes
- ثم يمرر periodSizeInBytes إلى Android Simple Buffer Queue Enqueue.
- في Android NDK، وسيط حجم Enqueue هو SLuint32، بينما المتغير المحلي size_t. لذلك يلزم إثبات أن حجم الفترة لا يتجاوز UINT32_MAX قبل التحويل الضمني.
- يجب أيضاً إثبات سلامة إزاحة currentBufferIndex داخل المخزن الإجمالي، لا حجم الفترة وحده.

2. Device initialization allocations
- ma_device_init__opensl يبدأ قرب line 41060.
- مخزن capture يحسب periodSizeInFrames * BPF * periodCount ثم يخزن الناتج في size_t قبل ma_calloc وMA_ZERO_MEMORY.
- مخزن playback يستخدم الصيغة نفسها.
- لا يوجد في هذه المواضع checked multiplication ظاهر قبل تكوين الحجم أو قبل narrowing إلى size_t.
- نتيجة ma_get_bytes_per_frame واسعة بعد patch 0011، لكن اتساع نوع BPF لا يجعل ضرب period frames وBPF وperiod count آمناً تلقائياً؛ يجب فحص كل ضرب على حدة.

3. Device start path
- ma_device_start__opensl يبدأ قرب line 41334.
- يعاد حساب single-period byte size قبل كل مجموعة Enqueue من frames * BPF، ثم يمرر الحجم إلى Enqueue الذي يأخذ SLuint32.
- مسار duplex ينفذ MA_ZERO_MEMORY بمقدار:
  internalPeriodSizeInFrames * internalPeriods * BPF
  والضرب الأول يجمع قيمتين ma_uint32؛ لذلك يمكن أن يحدث overflow في 32-bit arithmetic قبل ترقية النتيجة عند ضرب BPF.
- استدعاء ma_device__read_frames_from_client يأخذ كذلك frame count ناتجاً عن periodSizeInFrames * periods؛ يلزم فحص أن مجموع الإطارات قابل للتمثيل في ma_uint32 قبل تمريره.
- pointer offsets بين الفترات يجب أن تعتمد على فترة ومجموع تم التحقق منهما، حتى لا يحدث offset wrap أو تجاوز للمخزن المخصص.

4. الإصلاح المقترح قبل التنفيذ
- إنشاء helper حسابي مشترك لا يعتمد على SLES headers ويمكن اختباره مع MA_NO_DEVICE_IO.
- التحقق من format/channels/frameCount/periodCount قبل أي تخصيص.
- حساب period byte size باستخدام checked PCM range helper مع حد SLuint32 (UINT32_MAX) وحد MA_SIZE_MAX.
- حساب totalFrameCount باستخدام ma_uint64_mul_checked، ثم رفضه إن تجاوز UINT32_MAX لأن واجهة ma_device__read_frames_from_client تستقبل ma_uint32.
- حساب aggregate allocation size من totalFrameCount وBPF باستخدام ma_get_pcm_frame_range_size، بحيث يكون الناتج قابلاً للعنونة عبر size_t.
- تنفيذ helper بطريقة transactional: لا تتغير أي مخرجات عند فشل التحقق.
- إعادة استخدام helper في init وstart وcallbacks؛ تجنب إضافة حقول إلى ma_device public structure قبل إثبات أن تغيير layout مقبول. يمكن إعادة الحساب من الحقول المحققة لتفادي تغيير ABI.

5. الاختبارات المطلوبة
- الحالة العادية: single-period bytes، total bytes، وtotal frame count صحيحة.
- رفض single-period size أكبر من UINT32_MAX.
- رفض periodCount=0 أو periodSizeInFrames=0 إذا كان ذلك غير صالح في عقد helper.
- رفض total frame count الذي يتجاوز UINT32_MAX.
- اختبار aggregate allocation الذي يتجاوز MA_SIZE_MAX (مع اختبار مشروط بالمنصة حتى لا يرفض 64-bit حالة صحيحة بلا سبب).
- التأكد من بقاء مخرجات helper دون تغيير في جميع حالات الفشل.
- تشغيل test مستقل في default وMA_NO_STDINT، ثم إدخاله في full-header CI.
- لا تُعد هذه الاختبارات بديلاً عن Android NDK compile أو تشغيل OpenSL على جهاز Android فعلي؛ يجب تسجيلهما كحدود تحقق منفصلة.

ملاحظة منفصلة:
- في ma_SLDataFormat_PCM_init__opensl يوجد sampleRate * 1000 عند تحويل المعدل إلى millihertz. هذا مسار arithmetic مستقل عن buffer sizing ويحتاج audit منفصلاً قبل اعتماده، ولا ينبغي خلطه مع patch حجم المخازن دون دراسة contract الخاص بمعدلات العينة.

الحالة:
- OPENSL REPAIR: REVIEWED / IMPLEMENTATION NOT STARTED.
- next step: بناء helper والاختبارات الحسابية أولاً، ثم تطبيق الحماية على init/start/callbacks بطريقة لا تغير public struct layout دون ضرورة.

======================================================================
END OF OPENSL ES SIZE AUDIT — 2026-12-27
======================================================================


======================================================================
OPENSL ES IMPLEMENTATION FOLLOW-UP — 2026-12-27
======================================================================

Branch:
- reconcile/fixed-v17-s1-s45

Files added:
- miniaudoi-fork_fixes/ma-fork/patches/0017-opensl-buffer-size-overflow-guards.patch
- miniaudoi-fork_fixes/ma-fork/tests/opensl_size_guards.c

Patch implementation:
- Added shared ma_get_opensl_buffer_sizes() beside the existing checked PCM helpers (outside device-I/O backend guards, so it can be tested without SLES headers).
- Validates a nonzero frame count and period count.
- Validates the single-period PCM byte range against UINT32_MAX, the maximum byte count accepted by Android Simple Buffer Queue Enqueue's SLuint32 parameter.
- Computes periodSizeInFrames * periodCount through ma_uint64_mul_checked and rejects a total frame count that cannot fit ma_uint32 before the client-read API receives it.
- Computes and validates the aggregate PCM allocation against MA_SIZE_MAX/size_t, and checks that period-bytes * period-count agrees with the aggregate PCM byte-range result.
- Added ma_get_opensl_buffer_offset() to validate the period index, checked offset multiplication, and full-period containment inside the aggregate buffer. Outputs stay unchanged when validation fails.
- Updated capture/playback callbacks to use checked period sizes and offsets before pointer arithmetic and Enqueue.
- Updated device init allocation paths to use the checked aggregate size and reject zero queue period counts before object creation where possible.
- Updated device start to validate both capture and playback geometry before starting either side of a duplex device; playback preload now uses the checked total frame count and duplex silence uses the checked total byte count.
- No public ma_device structure fields or public API layouts were changed.
- The independent sampleRate * 1000 conversion noted in the earlier OpenSL audit remains a separate review item and was not included in patch 0017.

Focused test:
- MA_NO_DEVICE_IO / no SLES dependency.
- Covers normal sizing, per-Enqueue uint32 overflow, aggregate ma_uint32 frame-count overflow, 4 GiB aggregate behavior under 64-bit versus size_t limits, invalid zero values, null outputs, valid offsets, out-of-range indices and truncated aggregate allocations.
- Make target added: make opensl-size-guards, default and MA_NO_STDINT builds.
- Added opensl-size-guards to make check and the full-header GitHub Actions workflow.

Commits:
- patch 0017: 884c2859d232b8fa7331b39919945d20e39df2de
- focused test: 020369fa15deb9790dd0f002f3959e4402548675
- Makefile target: 4ebac8c20642806974798da120bd929bc803ea36
- workflow target: 1d48424834b3bdd95d23f93875366ca6d73702eb

Validation completed:
- GitHub Actions run #65 (https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52093793402) targeted commit 1d48424834b3bdd95d23f93875366ca6d73702eb and completed successfully on 2026-12-27.
- The logs confirm that patches 0001–0017 applied in order, the full-header regression completed with ALL PASSED, and the generated header was produced.
- OPENSL_SIZE_GUARD_RESULT=PASS checks=12 in both the default and MA_NO_STDINT configurations.
- Generated header SHA-256: d4caa17b6234a10a2032c8ba7f3fbbb69ff946057a4c0e33ed4dfb5d1fc4a91a.
- A non-fatal -Wlong-long warning was emitted at generated miniaudio.h:60365:27. It did not fail the build or tests; retain it as a separate warning to review.
- Decision: patch 0017 is accepted for the Ubuntu 24.04 x86_64/GCC full-header CI and the focused MA_NO_DEVICE_IO helper test only.
- The helper tests do not compile the MA_ANDROID OpenSL backend branch because the workflow has no Android NDK/SLES headers. Android NDK compilation, an Android-native backend build, and physical device runtime remain separate required validation steps.
- No 32-bit runtime or actual OpenSL queue enqueue/callback execution was tested.
- This patch and test do not change main or upstream/miniaudio.h.

======================================================================
END OF OPENSL ES IMPLEMENTATION FOLLOW-UP — 2026-12-27
======================================================================


======================================================================
DEVICE CACHE / INTERMEDIARY BUFFER AUDIT — 2026-12-27
======================================================================

Scope:
- Continue REPAIR-004 after the OpenSL ES patch 0017.
- Immutable source reviewed: miniaudoi-fork_fixes/ma-fork/upstream/miniaudio.h
- Upstream blob: b8f61372d97c88b54b97227a5d1d60902726b8e4
- Keep upstream/miniaudio.h and main untouched; all implementation changes are numbered patches.

Source findings selected for patch 0018:
1. Playback input cache, ma_device__post_init_setup(), original source near line 42834:
   - The frame-count × bytes-per-frame multiplication was performed in ma_uint64 before checking MA_SIZE_MAX.
   - A ma_uint64 overflow could therefore wrap before the size limit check.
   - The calculated cache capacity could also be zero.
   - Patch 0018 uses ma_get_pcm_frame_range_size() before realloc and rejects a zero capacity.
2. Common fixed-callback capture intermediary buffer, ma_device_init(), original source near line 44071:
   - The byte count was stored in ma_uint32 after patch 0011 widened ma_get_bytes_per_frame() to ma_uint64.
   - This could truncate a valid wide product before allocation.
   - Patch 0018 uses a ma_uint64 temporary and the checked PCM range helper, rejecting zero capacity.
3. Common fixed-callback playback intermediary buffer, ma_device_init(), original source near line 44097:
   - The multiplication used ma_uint64 operands but was not checked for ma_uint64 overflow or MA_SIZE_MAX addressability before conversion to size_t.
   - Patch 0018 uses the same checked PCM range helper and rejects zero capacity.
4. ALSA poll descriptor array, ma_device_init_by_type__alsa(), original source near line 29654:
   - pollDescriptorCount is a positive int, but the old expression adds one before widening, so INT_MAX + 1 could overflow in int.
   - The element-count × element-size allocation was not checked against ma_uint64 or MA_SIZE_MAX.
   - Patch 0018 adds ma_get_array_size_in_bytes() and widens the descriptor count before adding the wakeup descriptor.
5. WebAudio AudioWorklet intermediary buffer, ma_audio_worklet_processor_created__webaudio(), original source near line 42068:
   - The frames × channels × sizeof(float) expression was not guarded against intermediate integer overflow or size_t narrowing.
   - Patch 0018 uses ma_get_pcm_frame_range_size() and validates nonzero channel/frame counts.
6. WebAudio ScriptProcessor intermediary buffer, ma_device_init__webaudio(), original source near line 42312:
   - The frames × channels × sizeof(float) allocation expression was unguarded.
   - Patch 0018 uses ma_get_pcm_frame_range_size() and validates nonzero channel/frame counts.

Patch 0018 files:
- miniaudoi-fork_fixes/ma-fork/patches/0018-device-cache-intermediary-size-guards.patch
- miniaudoi-fork_fixes/ma-fork/tests/device_cache_size_guards.c
- Makefile target: device-cache-size-guards, included in make check.
- Workflow command includes device-cache-size-guards.
- Implementation commit: 0796681928cc98d2556505e888987a816f98f4df
- The first CI run #67 stopped before compilation because the patch file's hunk length metadata was malformed (line 30); this was a patch-format error, not a compiler or arithmetic-test failure.
- Corrected patch hunk counts were committed in dcfb880b66ff97efdb576b35c8f4eba86c5d6ee2.
- CI run #68 targets the corrected commit. At the time of this journal entry, patch application/full-header regression is still in progress and job logs are not yet downloadable. Do not mark patch 0018 accepted until run #68 completes successfully.
- Focused test design: 10 checks for ordinary array byte sizing, ma_uint64 multiplication overflow, exact MA_SIZE_MAX boundary, over-limit rejection, zero element count, invalid arguments, ordinary PCM frame sizing, and PCM byte-size overflow. Both default and MA_NO_STDINT builds are included in CI.
- CI limitations: the workflow is Ubuntu 24.04 x86_64/GCC. ALSA headers are installed and the Linux full-header build can compile the ALSA branch, but it does not open a physical ALSA device. The Worklet and ScriptProcessor edits are in Emscripten-only code and are not built by this Linux workflow; Emscripten/browser compilation and runtime remain separate validation requirements. No 32-bit runtime was performed.

Additional source paths identified but deliberately not included in patch 0018:
- ma_context_get_devices__enum_callback(): the total playback+capture count, capacity expansion, and ma_device_info array allocation need checked addition/multiplication. Original source near line 43650.
- ma_device__track__coreaudio(): doubling the tracked-device capacity and allocating the pointer array need checked growth arithmetic. Original source near line 35660.
- Resource Manager stream page buffer: pageSizeInFrames × 2 × bytes-per-frame is currently multiplied before allocation. Original source near line 73503. Review with streaming/decoder changes, likely alongside REPAIR-015.
- Node Graph processing cache: processingSizeInFrames × channels × sizeof(float) is an unchecked allocation expression. Original source near line 73916. Review with heap/layout and graph configuration validation.
- Engine per-sound processing cache: processingCacheCap × f32 bytes-per-frame is an unchecked allocation expression. Original source near line 78740. Keep in the Engine/resource-cache audit group.
- Decoder full-decode growth: newDataCapInFrames × bytes-per-frame is compared against MA_SIZE_MAX after a potentially overflowing ma_uint64 multiplication. Original source near line 67939. Review with REPAIR-015 decoder/cache semantics.
- These are review candidates, not yet accepted defects or patches. Inspect their invariants and lifetimes before implementing them.

Decision:
- Keep REPAIR-004 open until the remaining allocations and platform-specific validation paths are reviewed.
- Keep REPAIR-005 deferred.
- Do not infer Emscripten/WebAudio backend validation from the common helper test.
- Do not modify upstream/miniaudio.h or main.

======================================================================
END OF DEVICE CACHE / INTERMEDIARY BUFFER AUDIT — 2026-12-27
======================================================================

## REPAIR-004 — patch 0018 validation follow-up — 2026-12-27

CI #68:
- Run: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52097542027
- Tested commit: dcfb880b66ff97efdb576b35c8f4eba86c5d6ee2
- Result: success. All patches 0001–0018 applied. Full-header warning/smoke/MinGW compile and all configured focused regressions passed.
- DEVICE_CACHE_SIZE_GUARD_RESULT=PASS checks=10 in both default and MA_NO_STDINT configurations.
- Other key gates also passed: ALL PASSED smoke; OPENSL_SIZE_GUARD_RESULT=PASS checks=12 (default and MA_NO_STDINT); OSS_SIZE_GUARD_RESULT=PASS checks=15 (default and MA_NO_STDINT); AUDIO4_SIZE_GUARD_RESULT=PASS checks=10 (default and MA_NO_STDINT); backend/layout, PCM, warnings and MinGW compile-only.
- Generated header SHA-256: b5c652c1ec028f10ad37a406d017fa432a7880b4fd96ab5f1d2451169e8cc735.
- Known non-fatal C89 warning remains at generated header line 60448: 0x7FFFFFFFULL in ma_pcm_rb_pointer_distance(); tracked separately.

Patch-context review:
- The first #68 success log showed several 0018 hunks accepted with fuzz 1 or 2.
- The generated artifact was compared against the pre-0018 miniaudio.h.orig; the resulting 0018 changes were confirmed at the intended source regions and the generated file was inspected.
- To avoid relying on fuzzy context matching, 0018 was regenerated as a clean unified diff from the pre-0018 header to the #68 generated header.
- The clean patch was applied locally to the exact pre-0018 base; the resulting header matched the #68 generated miniaudio.h byte-for-byte (SHA-256 above). A local patch --dry-run and application completed with no fuzz.
- Clean patch blob: f2b5f14d67de896dd09a6f0f698013c19f18e2d7.
- Clean patch commit: f32dcb44267a09ea6094ec25dc20df2fb8cb3fbb.
- CI #69 targets that clean-patch commit. At this journal update, run #69 has verified checkout, dependency installation and the immutable upstream snapshot; its patch-application/full-header regression step remains in progress, and workflow logs are not yet downloadable.
- Do not yet mark the clean patch revision accepted until CI #69 completes successfully.

Validation boundary:
- Linux full-header compile includes ALSA because its development headers are installed; no physical ALSA device was opened.
- MA_NO_DEVICE_IO focused tests validate the shared arithmetic helpers, not live backend callbacks.
- Emscripten Worklet/ScriptProcessor branches are not compiled by this Ubuntu workflow; Emscripten/browser build and runtime validation remain pending.
- No 32-bit runtime, native CoreAudio/Android OpenSL device run, BSD native audio(4)/OSS device test, macOS device test or ARM runtime is implied by these results.
- Keep REPAIR-004 open; keep REPAIR-005 deferred.


======================================================================
DEVICE CACHE / INTERMEDIARY BUFFER — CI #69 CLEAN PATCH ACCEPTANCE — 2026-12-27
======================================================================

Status resolution:
- This section supersedes the earlier pending-status note above that said CI #69 was still in progress.
- CI #69 completed successfully on 2026-12-27.
- Workflow: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52101833946
- Tested commit: f32dcb44267a09ea6094ec25dc20df2fb8cb3fbb (clean-context revision of patch 0018).
- Job: size-max-full-header, completed / success.
- Immutable upstream verification passed; ordered patches 0001–0018 applied; full-header workflow completed.

Patch-context verification:
- Patch 0018 has ten hunks. All ten succeeded in CI without fuzz or offset adjustment.
- The complete workflow log contains two fuzz notices on hunks applied before patch 0018. The patch-application log does not identify the source patch filenames beside those notices, so their exact patch numbers are intentionally left unattributed. They are outside the final 0018 application block. Do not describe the entire patch stack as fuzz-free.
- Generated header SHA-256: b5c652c1ec028f10ad37a406d017fa432a7880b4fd96ab5f1d2451169e8cc735.

Validation results:
- C89 / C11 / C++17 compile checks passed. The C89 step emitted the known non-fatal -Wlong-long warning at generated miniaudio.h:60448 for 0x7FFFFFFFULL in ma_pcm_rb_pointer_distance().
- Smoke test: ALL PASSED.
- MinGW x86_64 Windows compile-only checks passed; no Windows runtime was performed.
- size-max passed in default and MA_NO_STDINT configurations.
- PCM RB: 34 checks passed in default and MA_NO_STDINT.
- Dynamic channels: 14 checks passed in default and MA_MAX_CHANNELS=32.
- PCM BPF/frame-range variants passed.
- Backend size guards passed; backend layout: 8 checks in default and MA_NO_STDINT.
- audio4: 10 checks in default and MA_NO_STDINT.
- OSS: 15 checks in default and MA_NO_STDINT.
- OpenSL ES: 12 checks in default and MA_NO_STDINT.
- Device cache/intermediary: DEVICE_CACHE_SIZE_GUARD_RESULT=PASS checks=10 in default and MA_NO_STDINT.

Decision:
- Patch 0018 is ACCEPTED for the Ubuntu 24.04 x86_64/GCC full-header CI and the focused helper-test matrix above only.
- The focused device-cache test uses MA_NO_DEVICE_IO; it does not exercise live callbacks or physical devices.
- Linux CI compiles the ALSA branch but does not open an ALSA device.
- Emscripten/WebAudio Worklet and ScriptProcessor branches are not compiled by this workflow; browser validation remains pending.
- No 32-bit runtime, native Apple/Android/BSD backend runtime, ARM/NEON or physical audio-device testing is claimed.
- REPAIR-004 remains OPEN: continue with the remaining allocation candidates (device enumeration growth, CoreAudio tracked-device growth, Resource Manager page buffers, Node Graph processing cache, Engine per-sound processing cache, Decoder full-decode growth) and separately audit the OpenSL sampleRate * 1000 conversion.
- REPAIR-005 remains DEFERRED.
- The immutable upstream/miniaudio.h and main branch remain untouched.

======================================================================
END OF DEVICE CACHE / INTERMEDIARY BUFFER — CI #69 CLEAN PATCH ACCEPTANCE
======================================================================


======================================================================
DEVICE ENUMERATION CAPACITY / ERROR-PROPAGATION AUDIT — 2026-12-27
======================================================================

Scope and immutable source:
- Audited ma_context_get_devices__enum_callback() in:
  miniaudoi-fork_fixes/ma-fork/upstream/miniaudio.h
- Immutable upstream blob: b8f61372d97c88b54b97227a5d1d60902726b8e4
- Source lines below refer to that exact unmodified upstream snapshot.
- No patch has been written in this audit step. Keep upstream/miniaudio.h and main untouched.

Relevant structure and lifecycle:
- ma_context stores deviceInfoCapacity, playbackDeviceInfoCount and captureDeviceInfoCount as ma_uint32, followed by pDeviceInfos (source lines 7384-7387).
- ma_context_init() zeroes the complete context with MA_ZERO_OBJECT(pContext), so the initial capacity/counts and pointer begin as zero/null.
- ma_context_get_devices() resets the playback and capture counts before each enumeration, but retains the existing allocation/capacity for reuse.
- ma_context_uninit() frees pDeviceInfos.
- Playback entries are maintained before capture entries. Adding playback shifts the existing capture suffix one slot to the right; capture entries append at the end.
- The returned lists point into the context-owned allocation and are not application-owned memory.

Confirmed arithmetic findings in ma_context_get_devices__enum_callback():
1. Combined device count:
   - Source line 43650 computes playbackDeviceInfoCount + captureDeviceInfoCount directly in ma_uint32.
   - Unsigned wrap can make the apparent total smaller than the actual combined count. This value controls capacity checking and indexing, so wrapping can bypass the growth guard and direct writes/shifts to the wrong array positions.
2. Capacity growth:
   - Source line 43653 computes deviceInfoCapacity + 2 directly in ma_uint32.
   - Near UINT32_MAX, this can wrap to a small capacity. A subsequent allocation can be too small for the index that is about to be written.
3. Allocation byte count:
   - Source line 43654 computes sizeof(*pDeviceInfos) * newCapacity directly in the allocation call.
   - On 32-bit size_t, the multiplication can wrap before ma_realloc receives the byte count, potentially producing an undersized allocation.
   - The checked ma_get_array_size_in_bytes() helper introduced by patch 0018 already provides the required ma_uint64 multiplication and MA_SIZE_MAX/size_t representability check; reuse it rather than introducing a duplicate helper.
4. Per-type counters:
   - Source lines 43675 and 43679 increment the relevant ma_uint32 count without an explicit bound check.
   - The callback must reject a new entry before either counter could wrap. Keep the public ma_context layout and field types unchanged.

Additional confirmed error-propagation finding:
- The callback returns MA_FALSE when ma_realloc() fails at source line 43656.
- The public enumeration callback contract says MA_FALSE stops enumeration (source line 8383); it is not itself an error code.
- The NULL backend checks the callback result to stop further enumeration but still returns MA_SUCCESS (source lines 21142-21156).
- WinMM returns MA_SUCCESS explicitly when a callback returns MA_FALSE (source lines 27510-27513 and 27539-27542).
- The internal ma_context_get_devices__enum_callback() currently ignores pUserData (source line 43682), and ma_context_get_devices() passes NULL as pUserData (see the implementation following line 43686).
- Consequently, an allocation failure can stop the backend enumeration normally and still cause ma_context_get_devices() to return MA_SUCCESS with a partial device list. This is separate from arithmetic overflow and must be fixed in the same focused change or a clearly linked follow-up.
- A compatible direction is to pass a small stack-owned status value through pUserData from ma_context_get_devices(). The internal callback records MA_TOO_BIG for unrepresentable counts/sizes and MA_OUT_OF_MEMORY when ma_realloc() fails, then returns MA_FALSE to stop. After the backend returns, ma_context_get_devices() must prefer the recorded internal failure and must not publish partial output pointers/counts. This does not require changing ma_context's public structure or the callback API.
- The callback should short-circuit with MA_FALSE if a prior internal error is already recorded, in case a backend continues attempting callbacks after the first stop request. Confirm this behavior remains safe for supported backend implementations.

Proposed implementation constraints for the next patch:
- Compute the combined count in ma_uint64 before comparison, indexing or narrowing.
- Reject an additional device when the total cannot be represented by the ma_uint32 count/capacity model; do not permit either per-type count to wrap.
- Compute growth in ma_uint64. Preserve the existing small fixed-increment policy where possible, but saturate at UINT32_MAX or otherwise choose a capacity that is strictly greater than the current total. Reject if a representable next capacity cannot be produced.
- Use ma_get_array_size_in_bytes() before ma_realloc(); do not multiply sizeof(element) by count in the allocation expression.
- Keep the playback-before-capture ordering and the existing reuse of the context-owned array.
- Keep failure transactional: do not update pDeviceInfos/deviceInfoCapacity until realloc succeeds; do not increment counters or publish partial output on failure.
- Do not change ma_context field types/layout or public API signatures.
- Use the status channel described above to distinguish internal allocation/size failure from the documented normal callback-stop signal.

Focused regression design for a proposed patch 0019:
- Test ordinary interleaved backend enumeration and verify playback-before-capture ordering.
- Test capacity growth from zero and repeated enumeration while retaining the allocation.
- Exercise near-UINT32_MAX count/capacity calculations through a pure checked planning helper or equivalent, without attempting giant allocations.
- Exercise checked array byte sizing at the MA_SIZE_MAX boundary and rejection immediately above it.
- Inject a realloc failure and use a fake backend that returns MA_SUCCESS after callback returns MA_FALSE; verify ma_context_get_devices() returns MA_OUT_OF_MEMORY rather than MA_SUCCESS and leaves caller outputs at their initialized NULL/zero values.
- Test overflow/too-big reporting separately from out-of-memory reporting.
- Run focused tests in default and MA_NO_STDINT modes, then the complete ordered patch stack/full-header CI. Native backend/device runtime remains outside this helper-test claim.

CI follow-up:
- Documentation commit for patch 0018: f2bd16ac0cc4d329c020280b58649f2e48a25e3a.
- Full-header CI run #70: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52104437279
- Run #70 completed successfully for commit f2bd16ac0cc4d329c020280b58649f2e48a25e3a on 2026-12-27. The later root journal-only note does not alter ma-fork code or its CI-tested README/reconciliation files.

Decision:
- Device enumeration growth is a CONFIRMED arithmetic audit finding.
- OOM/error propagation through the internal enumeration callback is a CONFIRMED behavioral finding.
- No patch has been started or accepted for these findings yet. Keep the next code change isolated as patch 0019 after reviewing the design and tests.
- REPAIR-004 remains OPEN. The separate CoreAudio tracked-device capacity audit and later Resource Manager, Node Graph, Engine and Decoder allocation audits remain pending.
- REPAIR-005 remains DEFERRED.

======================================================================
END OF DEVICE ENUMERATION CAPACITY / ERROR-PROPAGATION AUDIT
======================================================================


======================================================================
DEVICE ENUMERATION PATCH 0019 — IMPLEMENTATION / LOCAL REGRESSION — 2026-12-27
======================================================================

Implementation commit:
- Commit: e3da5d5363b557c8ba9ea14adf7054e0bf7570b0
- URL: https://github.com/mrkalthenroyman/Librarys-Sources-Code/commit/e3da5d5363b557c8ba9ea14adf7054e0bf7570b0
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0019-device-enumeration-capacity-and-error-propagation.patch
- Patch blob: e8bff87fc3adb8bad7d4a57c889d099c74b87512
- Focused test: miniaudoi-fork_fixes/ma-fork/tests/device_enum_capacity.c
- Test blob: 5a1b54007f43a7d0cc2738931e6b06ac06dbd943
- Makefile blob: f105804d1e6f029b3f9ab14ef4837d0ca409e33d
- Workflow blob: 2499535c8671f10f1bbab5d1089000016f27169a

Code changes:
- Added private ma_context_get_devices__get_new_buffer_capacity() to calculate the next capacity in ma_uint64, preserve the normal two-entry growth policy, ensure capacity is strictly greater than the next index, clamp only within the ma_uint32 representability limit, and check the allocation byte count through the existing ma_get_array_size_in_bytes() helper.
- The combined playback+capture count is now computed in ma_uint64 before comparisons/indexing. A new insertion is rejected with MA_TOO_BIG when the resulting total cannot fit the ma_uint32 count/capacity model.
- Playback and capture per-type counts are explicitly checked before increment.
- The allocation byte size is checked before ma_realloc(); no raw sizeof(element) * capacity expression remains in this callback.
- The new buffer pointer and capacity are committed only after realloc succeeds.
- A private stack status object is passed through the backend enumeration pUserData to the internal callback. The callback records MA_TOO_BIG/MA_INVALID_ARGS/MA_OUT_OF_MEMORY and returns MA_FALSE. ma_context_get_devices() then overrides a backend's MA_SUCCESS with the recorded internal failure and publishes no partial output pointers/counts.
- The callback short-circuits on any previously recorded internal error in case a backend calls it again after MA_FALSE.
- No public ma_context fields/layout or API signatures changed.

Focused test coverage:
- The test uses the Null context backend and a deterministic fake enumeration callback; other native backends are disabled in this test translation unit so no platform audio SDK is required.
- Exercises Playback/Capture interleaving and preserves Playback-first storage order.
- Exercises initial two-entry capacity growth and reuse of the retained array on a later enumeration.
- Exercises the capacity-planning boundary near UINT32_MAX and platform-dependent MA_SIZE_MAX rejection without attempting a giant allocation.
- Injects a combined-count overflow state and verifies MA_TOO_BIG reaches the caller while outputs remain NULL/zero.
- Injects realloc failure after an initial successful allocation; the fake backend deliberately ignores callback termination and continues calling the callback, then returns MA_SUCCESS. The public function must return MA_OUT_OF_MEMORY, preserve the previous allocation/capacity, avoid further realloc attempts, and leave caller outputs NULL/zero.
- Result marker: DEVICE_ENUM_CAPACITY_RESULT=PASS checks=24.
- Local sanitizer runs passed in default and MA_NO_STDINT configurations.
- Additional local C89 and C11 focused-test builds/runs passed. Full generated-header C89/C11/C++17 compilation also passed; C89 still reports the previously tracked non-fatal -Wlong-long warning in ma_pcm_rb_pointer_distance(), outside patch 0019.

Build integration:
- Added make device-enum-capacity with default and MA_NO_STDINT runs.
- Included the target in make check and .github/workflows/ma-fork-size-max.yml.
- Patch was generated against the exact CI #70 artifact's post-0018 generated header. A local --dry-run and apply completed with all four patch hunks succeeding without fuzz; applying the patch recreated the modified generated header byte-for-byte (SHA-256 7e23911e6c8ffbd5025f86b1f3b23c33a439d707de8611cbe44e938e928439cb).

CI validation pending:
- GitHub Actions run #71: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52108911444
- Tested commit: e3da5d5363b557c8ba9ea14adf7054e0bf7570b0.
- At the time of this journal append the run is in progress; dependency installation has not yet been reported complete and job logs are not downloadable. Do not mark patch 0019 accepted until CI #71 completes successfully and its patch-application/test results are inspected.
- Neither main nor upstream/miniaudio.h was modified.

Decision:
- Patch 0019 is IMPLEMENTED / LOCAL TESTS PASS / FULL-HEADER CI PENDING.
- Keep REPAIR-004 open until CI #71 is reviewed and the separate CoreAudio tracked-device growth, Resource Manager, Node Graph, Engine and Decoder allocation audits are complete.
- Keep REPAIR-005 deferred.

======================================================================
END OF DEVICE ENUMERATION PATCH 0019 — IMPLEMENTATION / LOCAL REGRESSION
======================================================================


======================================================================
COREAUDIO DEFAULT-DEVICE TRACKING CAPACITY / OWNERSHIP AUDIT — 2026-12-27
======================================================================

Scope and immutable source:
- Audited the desktop CoreAudio global tracked-device list in:
  miniaudoi-fork_fixes/ma-fork/upstream/miniaudio.h
- Immutable upstream blob: b8f61372d97c88b54b97227a5d1d60902726b8e4
- Source line references in this entry refer to that exact unmodified upstream snapshot.
- No CoreAudio patch has been written in this audit step. Keep upstream/miniaudio.h and main untouched.

CoreAudio tracking architecture:
- Desktop CoreAudio owns a process-global tracking array:
  g_ppTrackedDevices_CoreAudio, g_TrackedDeviceCap_CoreAudio and g_TrackedDeviceCount_CoreAudio (source lines 35500-35505 vicinity; exact declarations occur immediately before the default-device listener).
- Device tracking is serialized by g_DeviceTrackingMutex_CoreAudio.
- Context setup/teardown is reference-counted through g_DeviceTrackingInitCounter_CoreAudio. The first CoreAudio context registers the global default-input/default-output property listeners; the last context removes them (ma_context__init_device_tracking__coreaudio() at line 35586 and ma_context__uninit_device_tracking__coreaudio() at line 35614).
- The process-global array is shared by devices from all active CoreAudio contexts; the context counter and single global listener setup make this a cross-context data structure, not a per-context array.
- Only devices using a default capture or playback endpoint are added. The capture and playback branches avoid double-tracking a duplex device whose two sides both use defaults.
- ma_device_uninit__coreaudio() calls ma_device__untrack__coreaudio() for every desktop device; an untracked/custom-endpoint device is ignored after the linear search.

Confirmed arithmetic findings:
1. Capacity doubling:
   - ma_device__track__coreaudio(), source line 35660, computes newCap = g_TrackedDeviceCap_CoreAudio * 2 in ma_uint32.
   - When the existing capacity is at or above 2^31, doubling can wrap. If it wraps to zero, the following branch resets it to 1, which is not sufficient for the current tracked-device count.
   - The function can then realloc a one-entry buffer and write at g_TrackedDeviceCount_CoreAudio, producing an out-of-bounds write.
2. Allocation byte count:
   - Source line 35665 multiplies sizeof(*g_ppTrackedDevices_CoreAudio) by newCap directly in the ma_realloc() call.
   - This has no checked ma_uint64 multiplication or MA_SIZE_MAX/size_t bound. The existing ma_get_array_size_in_bytes() helper from patch 0018 should be reused.
3. Count increment:
   - Source line 35676 increments g_TrackedDeviceCount_CoreAudio without rejecting UINT32_MAX.
   - A further registration can wrap the count and break the list invariants. Guard a new insertion before capacity/index operations when count is already at the maximum representable count.
4. Capacity/count model:
   - Both fields are ma_uint32. A checked capacity planner should widen before doubling, ensure capacity is strictly greater than the current count before writing, reject a count that cannot be incremented, and ensure the resulting allocation byte size is addressable.

Confirmed allocator-ownership finding (cross-context):
- The tracking array is static/global, but ma_device__track__coreaudio() passes the current device's pContext->allocationCallbacks to ma_realloc() (source line 35665).
- ma_device__untrack__coreaudio() passes the pContext->allocationCallbacks of the device that happens to remove the final list entry to ma_free() (source line 35702).
- Each ma_context owns its own allocationCallbacks. ma_context_init() copies the corresponding ma_context_config allocation callbacks into pContext->allocationCallbacks (source line 43381). Multiple active CoreAudio contexts share the same global tracking list via g_DeviceTrackingInitCounter_CoreAudio.
- ma_realloc() calls the supplied callback's onRealloc directly when callbacks are supplied (source line 59226); ma_free() likewise calls the supplied onFree directly (source line 59239). There is no fallback or allocator-origin tracking in these functions.
- Therefore, if contexts use different custom allocators, one context may attempt to realloc a block allocated by another context, and the last device to untrack may free the block through a different allocator. This can cause invalid heap operations/corruption. Even retaining a copy of the first context's callbacks is not automatically safe: the context supplying pUserData may be uninitialized while other contexts still have devices tracked.
- This is a separate defect from integer overflow and must be resolved deliberately. Candidate designs:
  A. Use one process-wide allocator independent of individual context callbacks for this static global list (for example the library's consistent default allocation path), with the choice documented.
  B. Replace the contiguous global array with per-device tracking nodes, each allocated and freed with the owning device/context allocator; keep the global list lock and traversal semantics.
  Do not simply switch the realloc/free calls to an arbitrary "current" context or store a raw pUserData whose context lifetime is not guaranteed.

Confirmed error-handling finding:
- ma_device__track__coreaudio() returns MA_OUT_OF_MEMORY when growth fails (source lines 35666-35669).
- Both call sites ignore that result:
  - default capture branch at source line 36463;
  - default playback branch at source line 36527.
- Device initialization therefore continues successfully although the device was not added to the global default-device tracking list. The actual audio device may work, but automatic reinitialization/reroute on default-device changes is silently unavailable for that device.
- Decide whether tracking is a required part of successful default-device initialization (propagate failure and let the established backend cleanup path run) or a best-effort feature (log an explicit warning and expose/record degraded routing behavior). Silently discarding the result is not acceptable.
- ma_device_init() calls the backend onDeviceInit and returns a backend failure after tearing down its synchronization primitives (source lines 43954-43959). Verify the device/backend cleanup sequence before choosing to propagate the tracking failure from either branch, especially the duplex capture-then-playback path.
- The tracking calls are arranged to avoid duplicate registration for duplex default/default devices: capture default is tracked once; playback tracks only if playback is default and the duplex capture endpoint is explicit.

Additional count/lifecycle candidate:
- g_DeviceTrackingInitCounter_CoreAudio is also ma_uint32 and increments without a UINT32_MAX check at source line 35607. It is a reference count for active desktop CoreAudio contexts; overflow is extremely remote but should be noted separately from the tracked-device capacity patch.
- ma_context__uninit_device_tracking__coreaudio() checks for >0 before decrementing, then removes the global listeners at zero and expects the tracked-device list to be empty. No change to this lifecycle policy is proposed until the allocator ownership model is selected.

Patch overlap:
- Patch 0001 does not modify ma_device__track__coreaudio(), ma_device__untrack__coreaudio() or the global CoreAudio tracking state.
- Patch 0014's CoreAudio AudioBufferList layout sizing work is a separate memory-layout path; do not duplicate or conflate it with this global device-pointer list.
- Patch 0018's ma_get_array_size_in_bytes() is reusable for the pointer-array byte count.

Proposed focused patch / regression plan (candidate patch 0020):
- Add a pure checked capacity-planning helper that can be tested without Apple SDK headers. Cover initial capacity, ordinary doubling, growth near 2^31/UINT32_MAX, count overflow rejection, MA_SIZE_MAX representability, output-unchanged failure behavior.
- Use the checked array-size helper before realloc and commit pointer/capacity only after successful allocation.
- Protect the tracked-device count increment.
- Resolve global allocator ownership before implementing allocation/free; add a deterministic test with two distinct custom allocator states to prove alloc/realloc/free stay with the chosen ownership policy (or each list node is released with its own allocator under a per-node design).
- Add a failure-injection test for the capacity growth allocation and prove the tracked pointer/count/capacity invariants remain unchanged.
- Verify both default capture and default playback registration propagate or explicitly report tracking failures according to the chosen policy. Preserve the single-registration rule for duplex default/default.
- Run helper tests in default and MA_NO_STDINT configurations, then full-header CI. These do not compile the actual MA_APPLE_DESKTOP branch.

Platform validation boundary:
- Linux CI does not compile MA_APPLE_DESKTOP CoreAudio code and cannot validate CoreAudio property listeners or AudioObject routing.
- No Apple SDK build, macOS runtime, device-change notification or multi-context CoreAudio hardware test was run in this audit.
- A native Apple toolchain compile is required before claiming CoreAudio backend compilation; actual default-device switching and custom-allocator multi-context tests on macOS remain necessary where available.

CI and previous patch status:
- Patch 0019 commit: e3da5d5363b557c8ba9ea14adf7054e0bf7570b0.
- CI #71: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52108911444
- CI #71 completed successfully on 2026-12-27. Immutable upstream verification and ordered patch application 0001–0019 passed.
- Device enumeration suite: DEVICE_ENUM_CAPACITY_RESULT=PASS checks=24 in both default and MA_NO_STDINT.
- Smoke: ALL PASSED. C89/C11/C++17 compile checks and MinGW compile-only passed.
- Generated header SHA-256: 7e23911e6c8ffbd5025f86b1f3b23c33a439d707de8611cbe44e938e928439cb.
- Patch 0019 is accepted for the Ubuntu 24.04 x86_64/GCC full-header and focused helper-test matrix only.

Decision:
- CoreAudio tracked-device growth contains confirmed arithmetic defects.
- The process-global allocation callbacks have a confirmed cross-context ownership mismatch risk when custom allocators differ.
- Ignored OOM results at both default-device registration call sites are a confirmed failure-reporting gap.
- No CoreAudio patch has been started or accepted yet. Resolve allocator ownership and initialization failure policy before implementing patch 0020.
- REPAIR-004 remains OPEN; the Resource Manager page buffer, Node Graph cache, Engine per-sound cache and Decoder full-decode growth audits remain pending.
- REPAIR-005 remains DEFERRED.
- Neither main nor upstream/miniaudio.h was modified.

======================================================================
END OF COREAUDIO DEFAULT-DEVICE TRACKING CAPACITY / OWNERSHIP AUDIT
======================================================================


======================================================================
COREAUDIO TRACKING AUDIT — FAILURE CLEANUP / ALLOCATOR POLICY FOLLOW-UP
======================================================================

Additional control-flow verification:
- In the shared device initialization path, pContext->callbacks.onDeviceInit() is invoked at source line 43954.
- If it returns an error, the caller only uninitializes startEvent, wakeupEvent and startStopLock, then returns the error at source lines 43955-43959. It does not call the backend's onDeviceUninit callback in this failure branch.
- Therefore, simply changing either ignored ma_device__track__coreaudio() result into an immediate return would risk leaking already-created CoreAudio AudioUnits / AudioBufferList allocations.
- The capture registration call occurs after the capture AudioUnit and AudioBufferList have been stored in pDevice (source line 36463). The playback registration call occurs after the playback AudioUnit is stored and, for duplex, after the capture side may already exist (source line 36527).
- Any chosen fatal error propagation must perform backend-local rollback of every initialized side before returning. The existing ma_device_uninit__coreaudio() cleanup routine is a candidate because it disposes the stored AudioUnits and frees the AudioBufferList; verify its partial-init assumptions and state assertions in the implementation/test review. Do not rely on the generic onDeviceUninit callback being called automatically.

Allocator policy recommendation for patch 0020:
- The tracking array is a single process-global object, not owned by one ma_context. Use a process-wide allocator policy for this one static array, independent of whichever device happens to trigger growth or last removal.
- ma_malloc()/ma_realloc()/ma_free() use the library default allocation path when their allocation-callback argument is NULL (source lines 59203-59250). The default path consistently routes to MA_MALLOC / MA_REALLOC / MA_FREE.
- Preferred minimal design: allocate, grow and free g_ppTrackedDevices_CoreAudio with a NULL allocation-callback argument, so every operation uses the same library-wide allocator implementation. Document that this process-global bookkeeping allocation intentionally does not use per-context custom callbacks.
- Alternative: replace the contiguous array with per-device nodes allocated and freed using each owning device's context callbacks. This is a larger design change and changes traversal/compaction behavior.
- Do not store the first device's context allocationCallbacks in a global static as a shortcut: its pUserData lifetime is not guaranteed after that context is uninitialized while other CoreAudio contexts/devices remain active.

Registration failure policy recommendation:
- Prefer treating default-device tracking allocation failure as a failed default-device initialization, because silent continuation leaves automatic default-device switching unavailable.
- To do this safely, the CoreAudio backend init function must roll back the initialized capture/playback units and AudioBufferList itself before returning the tracking error; generic initialization does not call onDeviceUninit after onDeviceInit failure.
- Preserve the no-duplicate-tracking rule for duplex default/default. Ensure a failure in capture registration or playback registration cannot leave a stale pointer in the global list or a partially initialized AudioUnit.
- If implementation review determines tracking is intentionally best-effort instead, it must log a clear warning and document the degraded routing behavior. Do not silently ignore MA_OUT_OF_MEMORY.

Test-plan refinement:
- Add a regression for two contexts with distinct custom allocation callback states. The process-global tracking allocation must not be reallocated or freed through either per-context custom allocator under the selected default-global policy.
- Inject global tracking allocation failure. Verify no new tracked pointer/count/capacity is committed and the corresponding CoreAudio init rollback disposes all initialized resources.
- The pure capacity helper can run on Linux in default and MA_NO_STDINT configurations. The actual CoreAudio-specific call sites, allocator policy and AudioUnit rollback require a native Apple SDK compile and macOS runtime validation; do not overstate Linux helper tests.

Decision:
- Keep these findings and design constraints attached to the CoreAudio audit. Patch 0020 is not implemented yet.
- The CI #71 success and patch-0019 acceptance recorded in the previous audit section remain valid.
- REPAIR-004 remains OPEN; REPAIR-005 remains DEFERRED.

======================================================================
END OF COREAUDIO TRACKING AUDIT — FAILURE CLEANUP / ALLOCATOR POLICY FOLLOW-UP
======================================================================


======================================================================
PATCH 0020 IMPLEMENTATION — COREAUDIO GLOBAL DEFAULT-DEVICE TRACKING
======================================================================

Implementation scope:
- Added a platform-independent capacity planner beside ma_get_array_size_in_bytes(). It widens the ma_uint32 capacity before doubling, bounds the new capacity to the ma_uint32 count model, and validates array bytes with ma_get_array_size_in_bytes().
- Added a shared reserve helper used directly by the Apple Desktop CoreAudio tracker. It uses ma_realloc(..., NULL), and only commits the new pointer/capacity after allocation succeeds. On failure, the old pointer and capacity remain unchanged.
- The process-global tracking array is now grown and freed through the library-default allocator (ma_realloc(..., NULL) / ma_free(..., NULL)); it no longer uses whichever ma_context happens to trigger a growth or final untrack.
- The tracker now propagates size/allocation errors rather than silently ignoring them. Default capture and default playback registration failures call ma_device_uninit__coreaudio() to release already-created AudioUnits and the capture AudioBufferList before returning to the common init path.
- Duplex playback internal-init failure now uses ma_device_uninit__coreaudio() instead of manually disposing only capture resources. This also removes a default capture device that might already have been inserted into the global tracking list, avoiding a stale device pointer.
- The single-registration rule for duplex default/default is unchanged: the capture side registers once; playback does not register the same device a second time.
- The separate g_DeviceTrackingInitCounter_CoreAudio increment overflow candidate was not included; it remains a separate review item.

Patch and test files:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0020-coreaudio-global-device-tracking-size-and-ownership-guards.patch
- Regression: miniaudoi-fork_fixes/ma-fork/tests/coreaudio_tracking_size_guards.c
- Added make coreaudio-tracking-size-guards and included it in make check and the full-header GitHub Actions workflow.
- README now documents patch 0019 and patch 0020, the new test target, and the native CoreAudio validation boundary.

Local implementation validation:
- Applied patch 0020 to the generated post-0019 header artifact. All six patch hunks applied at their expected locations with no fuzz; no .rej or .orig file was created.
- Generated post-0020 header SHA-256: e0fd89c6ae315206df4b32fac754fae3007124ebbc2bea41eaa519a887f86dff.
- The CoreAudio helper/allocator regression passed 28 checks in the default configuration and 28 checks with MA_NO_STDINT.
- Both configurations passed ASan, UBSan and float-cast-overflow instrumentation locally.
- The test exercises the platform-independent capacity and reserve helpers, uint32/size_t boundaries, injected initial-allocation and growth failures, pointer/capacity transactionality, and separate context allocator callback states.

Validation boundary / status:
- The test intentionally defines MA_NO_COREAUDIO. It does not compile the MA_APPLE_DESKTOP backend, AudioUnit cleanup, property-listener callbacks or default-device switching.
- Native Apple SDK compilation and macOS runtime validation remain required, including actual default capture/playback failures, duplex cleanup, cross-context allocator behavior and device-change notifications.
- A full-stack CI run for patch 0020 has not yet been observed. The connected GitHub workflow-run lookup returned no run for the branch update; therefore patch 0020 is IMPLEMENTED BUT NOT ACCEPTED. Do not supersede this status without a successful full-header CI run and inspection of its patch.log/test markers.
- CI #71 and patch 0019 acceptance remain valid for the previously verified 0001–0019 stack only.
- REPAIR-004 remains OPEN; the Resource Manager page buffer, Node Graph cache, Engine per-sound cache and Decoder full-decode growth reviews remain pending.
- REPAIR-005 remains DEFERRED.
- Neither main nor upstream/miniaudio.h was modified.

======================================================================
END OF PATCH 0020 IMPLEMENTATION — COREAUDIO GLOBAL TRACKING
======================================================================


======================================================================
PATCH 0020 TEST MATRIX ADDENDUM — MA_SIZE_MAX REJECTION
======================================================================

The focused regression was extended after the initial local run to cover a second size-arithmetic boundary directly on the current 64-bit host:
- With an existing one-entry allocation/capacity, request growth using elementSize=MA_SIZE_MAX. The computed two-entry byte size must return MA_TOO_BIG before realloc.
- Assert the existing tracked-array pointer and capacity remain unchanged and the global realloc wrapper is not called.
- The final test marker is COREAUDIO_TRACKING_SIZE_GUARDS_RESULT=PASS checks=29 (supersedes the earlier 28-check implementation snapshot above).
- Final local runs: 29 checks passed in default and MA_NO_STDINT builds, both under ASan/UBSan/float-cast-overflow.
- The corresponding test and README row were updated on the reconciliation branch.
- This additional test still exercises only the platform-independent helper; it does not expand the claim to MA_APPLE_DESKTOP/CoreAudio backend or macOS runtime validation.

======================================================================
END OF PATCH 0020 TEST MATRIX ADDENDUM
======================================================================

======================================================================
PATCH 0020 CI FAILURE ANALYSIS AND HUNK-COUNT CORRECTION
======================================================================

First full-stack CI attempt for the 0020 branch failed during patch parsing, before compilation or the new regression test:
- Run #52126468141, job 161183093348.
- Upstream SHA verification passed.
- Patches 0001-0019 applied. The job log confirmed patch 0019's four hunks succeeded at 44845, 44953, 44962 and 44996.
- Patch 0020 was rejected with: patch: malformed patch at line 102: closing comment context.
- Root cause was the first hunk's declared old-line count. Restoring the two missing trailing context lines (closing comment and ma_log_level_to_string declaration) corrected the source context but the hunk header still declared only six old lines. The final hunk contains eight old/context lines and 100 new lines.
- Corrected header: @@ -6460,8 +6460,100 @@.
- A programmatic recount of the uploaded patch now reports exactly old=8 and new=100 for hunk one; the following hunk header is parsed after those counts. No source-code change beyond patch formatting/count correction was made in this CI repair.
- Repaired patch file blob: c229ef4eeca1d2f50a5c026487ba120b6fe2d8a0.
- Corrective commit: 35429230019f45bd70eeec806898ce76cb76b8b5.

Status:
- The failing CI run is not a code/test failure; the patch was syntactically malformed and no compilation/regression target was reached.
- The corrected patch must be verified by a fresh full-stack GitHub Actions run. Do not accept 0020 until the new run passes, all six 0020 hunks apply cleanly, no 0020 fuzz/reject is reported, and both 29-check test configurations pass.
- Native macOS CoreAudio SDK/device validation remains separate and is still not performed.

======================================================================
END OF PATCH 0020 CI FAILURE ANALYSIS
======================================================================

======================================================================
PATCH 0020 PATCH-HEADER / SOURCE-CONTEXT FINAL RECONCILIATION
======================================================================

Correction to the preceding CI hunk-count analysis:
- The CI run #52126468141 was based on an intermediate malformed patch snapshot. Its first hunk had two separator lines represented as context, although the immutable upstream source has only the original comment opener there; the separator blank and second comment opener must be additions.
- The correct final first hunk has six old/context lines and 100 new lines: @@ -6460,6 +6460,100 @@.
- Final first-hunk tail is: added blank line, added `/*`, then the original `Converts a log level to a string.` comment body, its closing delimiter, and the existing MA_API declaration as context.
- Therefore the previous follow-up's statement that the final hunk has eight old/context lines and should use @@ -6460,8 +6460,100 @@ was incorrect. That header/content pairing did not apply to the actual upstream source and was superseded.
- Final corrective commit: 2ab1fc31b87c61234c832a2185caf9a41c6b42e5; patch blob: ac1a69cfde1b60b8d61e7f2f62910221b45984a9.
- Recount of the final uploaded patch reports old=6/new=100, matching the declared hunk header.
- Local GNU patch --dry-run against the generated post-0019 header reports all six hunks succeeded without fuzz. Actual application produced generated header SHA-256 e0fd89c6ae315206df4b32fac754fae3007124ebbc2bea41eaa519a887f86dff.
- Local default ASan/UBSan/float-cast-overflow test passed with COREAUDIO_TRACKING_SIZE_GUARDS_RESULT=PASS checks=29. The local MA_NO_STDINT compile attempt exceeded the tool time limit; its CI result remains pending.

Fresh full-stack CI:
- GitHub Actions run #52126926370 was detected for corrective commit 2ab1fc31b87c61234c832a2185caf9a41c6b42e5.
- At the time of this entry, upstream verification had passed and the full ordered patch-application/build/test step was running.
- Do not infer success from the in-progress state; update this entry only after inspecting final job conclusion and logs.

======================================================================
END OF PATCH 0020 PATCH-HEADER / SOURCE-CONTEXT FINAL RECONCILIATION
======================================================================

======================================================================
PATCH 0020 LOCAL TEST MATRIX — FINAL ASAN / UBSAN CONFIRMATION
======================================================================

After the preceding note about the local MA_NO_STDINT command exceeding a combined tool time limit, the two configurations were rerun separately:
- Default: COREAUDIO_TRACKING_SIZE_GUARDS_RESULT=PASS checks=29 under ASan, UBSan and float-cast-overflow.
- MA_NO_STDINT: COREAUDIO_TRACKING_SIZE_GUARDS_RESULT=PASS checks=29 under ASan, UBSan and float-cast-overflow.
- An additional unsanitized MA_NO_STDINT run also passed the same 29 checks.
- This resolves the earlier timeout note; it was a command time-budget issue, not a test failure.
- These are local Linux helper/allocator tests and still do not execute the Apple Desktop CoreAudio backend or represent macOS SDK/device validation.

Full-stack GitHub Actions run #52126926370 was still in progress at the time of this entry; its final status and logs remain the acceptance gate.

======================================================================
END OF PATCH 0020 LOCAL TEST MATRIX CONFIRMATION
======================================================================


======================================================================
PATCH 0020 ACCEPTANCE — FULL-HEADER CI #52126926370
======================================================================

Final CI decision:
- GitHub Actions run: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52126926370
- Job 161184524430 completed with conclusion SUCCESS.
- Upstream immutable snapshot verification passed. The complete ordered patch stack 0001-0020 applied. Patch 0020's six hunks succeeded at generated-header lines 6460, 36551, 36595, 37357, 37392 and 37423. None of the six 0020 hunk log lines contains a fuzz notice.
- The CI search for build/*.rej produced no reject-file path. An existing build/miniaudio.h.orig was present from the ordered patch-stack process; it is not evidence of a 0020 reject. The 0020-specific six-hunk log is clean.
- Generated header SHA-256: e0fd89c6ae315206df4b32fac754fae3007124ebbc2bea41eaa519a887f86dff.
- Smoke: ALL PASSED.
- Compile gates: GNU89/C89, C11, C++17 and MinGW cross compile for the library and extension passed. MinGW is compile-only; no Windows runtime claim.
- One known non-fatal C89 warning remains: `-Wlong-long` for a `ULL` constant in the previously tracked `ma_pcm_rb_pointer_distance()` path. It did not fail CI.
- New focused target `coreaudio-tracking-size-guards`: COREAUDIO_TRACKING_SIZE_GUARDS_RESULT=PASS checks=29 in default and MA_NO_STDINT, with AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow instrumentation. `ASAN_OPTIONS=detect_leaks=0`, so no LeakSanitizer claim.
- Existing focused targets and the full workflow command passed, including size-max, PCM RB, dynamic channel, BPF range, backend size/layout, audio4, OSS, OpenSL, device cache and device enumeration. Device enumeration passed 24 checks in both configurations.
- Decision: Patch 0020 is ACCEPTED for the Ubuntu 24.04 x86_64/GCC full-header/helper-test matrix. Native Apple SDK compilation, MA_APPLE_DESKTOP execution, AudioUnit rollback and real default-device-change testing remain unverified and must not be inferred from Linux CI.
- README and reconciliation documentation were updated to reflect acceptance. Upstream and main remain unmodified.
- REPAIR-004 remains OPEN; REPAIR-005 remains DEFERRED.

======================================================================
RESOURCE MANAGER STREAM PAGE-BUFFER AUDIT — STATIC REVIEW, NO PATCH
======================================================================

Source identity and exact locations:
- Immutable source is upstream/miniaudio.h, blob b8f61372d97c88b54b97227a5d1d60902726b8e4.
- Default MA_RESOURCE_MANAGER_PAGE_SIZE_IN_MILLISECONDS is 1000 (line 69530).
- ma_resource_manager_data_stream_get_page_size_in_frames() starts at line 72295; ma_resource_manager_data_stream_get_page_data_pointer() starts at line 72303.
- ma_job_process__resource_manager__load_data_stream() starts at line 73450. `pageBufferSizeInBytes` is ma_uint32 (line 73454), isDecoderInitialized is set true at line 73500, allocation byte arithmetic occurs at line 73503, and ma_malloc() uses that value at line 73505.
- The free job starts at line 73540 and calls ma_decoder_uninit() only when isDecoderInitialized is true (lines 73559-73560).
- ma_decoder_uninit() is at line 67563 and invokes backend onUninit, converter uninitialization and pInputCache free (lines 67569-67584) without clearing the decoder's backend/cache ownership fields.

Confirmed findings:
1. The local page allocation byte count is stored in ma_uint32 even though patch 0011 widened ma_get_bytes_per_frame() to ma_uint64. The computed two-page byte count can exceed UINT32_MAX and be narrowed before ma_malloc(). The left operand multiplication `pageSizeInFrames * 2` also occurs before the widened bytes-per-frame operand and can overflow in the 32-bit type. This can under-allocate the two-page buffer; the page fill/read path later uses offsets based on the intended full page sizes. Static arithmetic defect confirmed; no crafted-file OOB write reproducer has been run yet.
2. The second-page byte offset expression multiplies/adds pageSizeInFrames, pageIndex and relativeCursor before widening. For page sizes above the signed/unsigned half-range this can wrap the intermediate frame offset even on a 64-bit process. It should widen before multiply/add and then convert to size_t only after the allocation range has been validated.
3. If decoder initialization succeeds but ma_decoder_get_length_in_pcm_frames() fails (line 73488), load_data_stream jumps to done without setting isDecoderInitialized and without uninitializing the decoder. The later free job sees the flag false and skips cleanup. The length API can propagate a backend length-query error; custom decoders/VFS paths make this a reachable failure class. This leaves backend/VFS/converter resources live until the object/process is abandoned.
4. If page-buffer ma_malloc() fails, line 73507 explicitly uninitializes the decoder but leaves isDecoderInitialized true. A later data_stream_uninit() queues the free job, which calls ma_decoder_uninit() again. The decoder uninit routine does not reset pBackend/pInputCache ownership state; it invokes backend onUninit and frees pInputCache, so this is not safely idempotent and risks a repeated teardown/double free.
5. The page-frame computation uses a configurable millisecond constant and returns ma_uint32. It should validate the wide computed frame count, ensure it is nonzero, and ensure it is representable in the downstream page cursor/count fields before allocation/streaming.

Overlap review:
- Patch 0001 has a nearby change to the Resource Manager data-stream data-source vtable but does not change the page-buffer allocation, page pointer offset calculation or the load/free decoder cleanup transitions described above.
- Patch 0011 widens ma_get_bytes_per_frame() but leaves `pageBufferSizeInBytes` as ma_uint32 and does not fix the page-offset intermediate arithmetic.
- The checked array-size helper from patch 0018 is reusable; no identical Resource Manager stream page-buffer guard was found in 0001-0019.

Proposed next patch (candidate 0021; not implemented):
- Add a pure checked helper for page-size frames and two-page allocation bytes. Widen before every multiply, validate configurable page-frame count, validate BPF representation, and use ma_get_array_size_in_bytes() to return a size_t byte count.
- Change pageBufferSizeInBytes to size_t and allocate only after the complete checked size succeeds.
- Widen page-offset frame arithmetic before multiply/add, with a size_t byte offset bounded by the validated allocation size.
- Make the load job's decoder ownership transitions single-owner: on length-query failure, explicitly uninit the successfully initialized decoder while the accessible flag remains false; do not leave the cleanup flag true after manually uninitializing on page-buffer sizing/allocation failure. Prefer setting isDecoderInitialized only after the decoder and page buffer are both ready for worker/read access.
- Focused test plan: normal 44.1/48-kHz cases; zero/low and extreme sample rates; custom page-duration overflow; multiple formats/channel counts; 32-bit and MA_SIZE_MAX boundaries; second-page offset at large page sizes; allocator-injected page-buffer failure; custom decoder get-length failure; and exactly-once backend uninit. Run default and MA_NO_STDINT under ASan/UBSan, then the full ordered patch-stack CI.
- No Resource Manager code was changed and no patch 0021 was created in this audit pass. Treat these as static findings pending a targeted reproducer and implementation review.

======================================================================
END OF PATCH 0020 ACCEPTANCE / RESOURCE MANAGER STATIC AUDIT
======================================================================


======================================================================
PATCH 0021 IMPLEMENTATION — RESOURCE MANAGER STREAM PAGE BUFFER
======================================================================

Files added:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0021-resource-manager-stream-page-buffer-size-and-cleanup.patch
- Regression: miniaudoi-fork_fixes/ma-fork/tests/resource_manager_stream_page_buffer.c
- Updated Makefile and .github/workflows/ma-fork-size-max.yml to run the regression in both default and MA_NO_STDINT variants as part of the full check matrix.

Implementation details:
1. Added ma_resource_manager_data_stream_get_page_buffer_size():
   - Reject null outputs, zero page duration, sample rates below 1000 Hz (which would produce zero frames under the existing sampleRate/1000 rule), and zero bytes-per-frame.
   - Check that bytes-per-frame is representable by size_t.
   - Multiply page duration by the sampleRate/1000 quotient in ma_uint64 with ma_uint64_mul_checked().
   - Reject a page frame count larger than UINT32_MAX because Resource Manager page cursors/counts are ma_uint32.
   - Widen the two-page frame-count multiplication and use ma_get_array_size_in_bytes() to produce a checked size_t allocation size.
   - Commit output values only after all checks pass.
2. Added ma_resource_manager_data_stream_get_page_offset_in_bytes():
   - Validate pageIndex and relativeCursor against the two-page layout.
   - Widen pageSize × pageIndex and the cursor addition before calculating a checked byte offset.
3. Replaced the page pointer's original multiply/add expression with the checked offset helper.
4. Removed the ma_uint32 pageBufferSizeInBytes local from the stream load job. A new page-buffer initialization helper calculates the size as size_t and allocates it before publishing isDecoderInitialized=MA_TRUE.
5. Added a single decoder cleanup transition for length-query, size-validation and page-allocation failures. It clears isDecoderInitialized before calling ma_decoder_uninit(), preventing the later free job from repeating teardown. The initial seek result handling was not changed.

Focused regression coverage:
- 23 checks in each of default and MA_NO_STDINT are now wired into make resource-manager-stream-page-buffer and make check.
- Cases include default 44.1-kHz/48-kHz page geometry, zero duration, sample rates below 1000 Hz, zero BPF, page-duration overflow, exact UINT32 page-frame boundary, size_t allocation overflow, page 0/page 1 offsets and one-past-end calculation, invalid page index/cursor, and checked offset overflow.
- Decoder cleanup cases use a custom test backend vtable and tracked decoder allocation callback. Both the length-query error and page-buffer allocation failure assert exactly one backend onUninit and exactly one pInputCache free, with isDecoderInitialized left false.
- Both variants use ASan/UBSan/float-cast-overflow; LeakSanitizer remains disabled as with the other focused targets.

Current validation status:
- Patch/test/build-workflow wiring is IMPLEMENTED.
- Full ordered patch application and the actual sanitizer test outcomes are still PENDING GitHub Actions verification. The next acceptance gate is to inspect the full run, confirm every 0021 hunk succeeded without fuzz/reject, verify both RESOURCE_MANAGER_STREAM_PAGE_BUFFER_RESULT markers, and review all compile/smoke/test logs before acceptance.
- The focused regression uses MA_NO_DEVICE_IO. It does not imply a physical-device test, custom VFS end-to-end runtime, or native Windows/macOS/Android/BSD runtime.
- upstream/miniaudio.h and main remain unchanged. Patches 0001–0020 remain unchanged.
- REPAIR-004 remains OPEN; REPAIR-005 remains DEFERRED.

======================================================================
END OF PATCH 0021 IMPLEMENTATION — PENDING FULL CI VALIDATION
======================================================================



PATCH 0021 TEST AMENDMENT — WIDENED PAGE-TWO OFFSET BOUNDARY
- Added regression check 24: pageSizeInFrames=UINT32_MAX, pageIndex=1, relativeCursor=UINT32_MAX, bytesPerFrame=1.
- On 64-bit size_t the expected offset is 8589934590 bytes; on 32-bit size_t the checked conversion must return MA_TOO_BIG and leave the caller's output unchanged.
- This verifies the page-size multiplication plus relative-cursor addition is widened before byte conversion. README and reconciliation test counts are updated from 23 to 24.
- Updated test blob is included in the next full-header Actions runs; Patch 0021 remains pending full CI acceptance.



======================================================================
PATCH 0021 ACCEPTANCE — RESOURCE MANAGER STREAM PAGE BUFFER
======================================================================

Final CI:
- Workflow: ma-fork patch-stack full-header validation.
- Run: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52283472940
- Run ID: 52283472940; Job ID: 161689123835.
- Tested commit: a0cca1d31e3891f49ab7d4215c4b49ee6424c77d.
- The tested commit exactly matched the branch head reconcile/fixed-v17-s1-s45 at verification.
- Final run and job both concluded SUCCESS on 2026-12-28.

Patch application:
- Immutable upstream/miniaudio.h checksum verification passed.
- Ordered patch stack 0001–0021 applied successfully.
- Patch 0021 has exactly three hunks. All succeeded without fuzz:
  Hunk #1 at generated-header line 71217 (offset +1688 lines).
  Hunk #2 at generated-header line 74103 (offset +1723 lines).
  Hunk #3 at generated-header line 75304 (offset +1737 lines).
- The workflow's find for build/*.rej produced no reject path. build/miniaudio.h.orig was produced as an ordinary patch backup; it is not a .rej file.
- Earlier patches have their own historical fuzz notices in the overall stack log; none belong to Patch 0021.

Patch/test identity:
- Patch file: miniaudoi-fork_fixes/ma-fork/patches/0021-resource-manager-stream-page-buffer-size-and-cleanup.patch
- Patch blob SHA: b4f2fc8c2495edbc851a43045451baead77a52f4
- Regression: miniaudoi-fork_fixes/ma-fork/tests/resource_manager_stream_page_buffer.c
- Final test blob SHA: feaa761466963687e57a60547027ed17b1ef6409
- Regression emitted RESOURCE_MANAGER_STREAM_PAGE_BUFFER_RESULT=PASS checks=24 in default and MA_NO_STDINT.
- Focused binaries ran with AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow. LeakSanitizer was disabled, consistent with existing targets.
- Overall smoke/full-header regression marker: ALL PASSED.
- C89, C11 and C++17 compile checks passed.
- MinGW cross-compilation of miniaudio.c and ma_ext.c passed. This is compile-only; it is not a Windows runtime test.
- Existing non-fatal C89 warning remains at generated miniaudio.h:60625 for 0x7FFFFFFFULL in ma_pcm_rb_pointer_distance(); it is separate from Patch 0021.
- Generated header for the complete ordered patch stack: SHA256 9b2a38be5e2aef410fd96c8dcc4eda837188a776847fde77d2bec7fb47d105d2.

Acceptance boundary:
- Patch 0021 is ACCEPTED for Ubuntu 24.04 x86_64/GCC full-header and focused-helper validation only.
- The focused regression uses MA_NO_DEVICE_IO. It tests shared arithmetic helpers and decoder cleanup transitions with a custom test data-source/backend fixture; it does not exercise physical audio hardware or prove real custom-VFS end-to-end streaming.
- Native custom-VFS/decoder integration, 32-bit runtime behavior, Windows runtime, macOS/CoreAudio, Android/OpenSL/AAudio, BSD and ARM/NEON runtime remain unverified.
- REPAIR-004 remains OPEN for remaining Resource Manager, Node Graph/Engine processing-cache, Decoder full-decode growth and native platform validation. REPAIR-005 remains DEFERRED.
- main and immutable upstream/miniaudio.h were not changed. Patches 0001–0020 were not modified.

======================================================================
END OF PATCH 0021 ACCEPTANCE RECORD
======================================================================



======================================================================
REPAIR-004 AUDIT — DECODER FULL-DECODE BUFFER GROWTH (CANDIDATE 0022)
======================================================================

Audit source:
- Immutable upstream/miniaudio.h blob: b8f61372d97c88b54b97227a5d1d60902726b8e4.
- ma_decoder__full_decode_and_uninit(): source lines 67911–67989.
- Related Resource Manager decoded-data initializer: ma_resource_manager_data_buffer_node_init_supply_decoded(), source lines 70675–70766.
- This is an audit record only. No patch 0022 or code change was created.

A. ma_decoder__full_decode_and_uninit() — confirmed findings

1. Unchecked capacity doubling:
   newDataCapInFrames = dataCapInFrames * 2;
   The multiplication is uint64 but is not checked. If it wraps to zero, the existing code resets capacity to 4096. That loses the monotonic-growth invariant rather than returning MA_TOO_BIG.

2. Unchecked capacity × bytes-per-frame:
   if ((newDataCapInFrames * bpf) > MA_SIZE_MAX)
   The multiplication takes place before the MA_SIZE_MAX comparison. Patch 0011 widened bpf to ma_uint64 but did not make this product safe. In a sufficiently large case it can wrap in uint64, pass the comparison, and be narrowed to size_t for ma_realloc(), potentially yielding a smaller allocation than the requested PCM frame capacity requires.

3. Unchecked write offset:
   ma_decoder_read_pcm_frames() receives a destination computed from:
   (ma_uint8*)pPCMFramesOut + (totalFrameCount * bpf)
   The byte offset is also multiplied in uint64 without an explicit checked size_t conversion. It currently relies on the buffer-capacity invariant; that invariant can fail if the preceding product wraps.

4. Decoder leak on early allocation/size failure:
   The MA_TOO_BIG branch frees pPCMFramesOut and returns directly. The MA_OUT_OF_MEMORY branch also frees pPCMFramesOut and returns directly. Neither branch calls ma_decoder_uninit(pDecoder), although the decoder was already initialized by ma_decode_from_vfs()/ma_decode_memory(). The backend, VFS, converter and decoder input-cache resources can therefore remain allocated.

5. Separate read-error behavior:
   The loop breaks whenever ma_decoder_read_pcm_frames() returns non-MA_SUCCESS, then the function continues to commit output counts and unconditionally returns MA_SUCCESS. MA_AT_END is normal end-of-stream; other failures such as I/O/backend errors are currently hidden as successful partial decodes. This should be tested and decided deliberately. It is related to the full-decode helper but is a behavioral correction distinct from arithmetic/cleanup hardening.

B. Related Resource Manager decoded-buffer path — separate scope

- ma_resource_manager_data_buffer_node_init_supply_decoded() initializes and allocates pDecoder first.
- If ma_decoder_get_length_in_pcm_frames() fails, it returns directly without ma_decoder_uninit(pDecoder) and without freeing the heap object pDecoder. This is an initialization cleanup leak.
- For known-length decoded data, it calculates:
  dataSizeInBytes = totalFrameCount * ma_get_bytes_per_frame(...)
  in ma_uint64 and then compares the already-computed result with MA_SIZE_MAX. The multiplication itself is not checked and may wrap before the limit test, enabling an undersized allocation.
- This code is not part of the streaming two-page code changed in 0021 and should receive a separate patch review rather than being silently bundled with the standalone decoder full-decode patch.

Existing patch coverage:
- Patch 0011 widens ma_get_bytes_per_frame() to ma_uint64 but does not modify ma_decoder__full_decode_and_uninit() or guard its allocation product.
- Patch 0018 adds ma_get_array_size_in_bytes(), suitable for checked capacity × element-size conversion in a new patch.
- A source inspection of patches 0001, 0011 and 0018 found no modification to ma_decoder__full_decode_and_uninit().
- No patch through 0021 addresses the standalone decoder full-decode growth path.

Candidate Patch 0022:
- Add an internal next-capacity helper with checked uint64 doubling and size_t byte sizing through ma_get_array_size_in_bytes().
- Validate nonzero BPF and BPF representability by size_t.
- Check the destination byte offset before pointer arithmetic.
- Refactor early exits so partial PCM storage is freed and ma_decoder_uninit() runs once on all post-init failures.
- Preserve transactional output semantics: set frame count and PCM pointer only after successful decode; keep caller-initialized zero/null outputs on error.
- Decide/test error propagation separately: treat MA_AT_END as normal completion, but do not silently convert unrelated read errors to MA_SUCCESS.
- Avoid public ABI/layout changes.

Focused regression plan:
- Unit-test 4096 initial capacity, ordinary growth, doubling overflow, zero BPF, BPF > MA_SIZE_MAX, exact and over-limit array sizes, and transactional outputs.
- Test with a custom backend whose onUninit callback is counted and a tracked pInputCache allocation.
- Inject first allocation failure and second/growth reallocation failure; assert the output buffer is released and decoder/backend/cache are uninitialized exactly once.
- Drive one normal growth cycle with a small synthetic source and verify EOF handling. Add an I/O-error propagation case.
- Run default and MA_NO_STDINT under ASan/UBSan/float-cast-overflow and then the full ordered patch-stack CI.

Status:
- The arithmetic and cleanup defects above are confirmed statically. No crafted-file exploit or runtime out-of-bounds reproduction is claimed.
- Candidate patch 0022 is not implemented. No code files were modified during this audit.
- Separately, the Resource Manager decoded-data initializer needs a later dedicated follow-up.
- Patch 0021 remains ACCEPTED within its documented Ubuntu 24.04 x86_64/GCC validation boundary.
- REPAIR-004 remains OPEN; REPAIR-005 remains DEFERRED.

======================================================================
END OF DECODER FULL-DECODE GROWTH AUDIT
======================================================================



======================================================================
PATCH 0022 IMPLEMENTATION — DECODER FULL-DECODE GROWTH AND CLEANUP
======================================================================

Files:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0022-decoder-full-decode-buffer-growth-and-cleanup.patch
- Test: miniaudoi-fork_fixes/ma-fork/tests/decoder_full_decode_growth.c
- Makefile target: decoder-full-decode-growth; included in make check.
- Full-header GitHub Actions workflow also runs the new target.
- Immutable upstream/miniaudio.h and patches 0001–0021 remain unchanged.

Code changes:
1. Added ma_decoder_get_full_decode_buffer_capacity():
   - Rejects null outputs and zero bytes-per-frame.
   - Validates bytes-per-frame <= MA_SIZE_MAX before size_t conversion.
   - Uses ma_uint64_mul_checked() for capacity doubling; rejects overflow and non-monotonic capacity.
   - Uses ma_get_array_size_in_bytes() to compute a checked size_t allocation size.
   - Commits output capacity/bytes only after successful validation.
2. Full decode now allocates using that size_t byte result, removing the unchecked newDataCapInFrames * bpf multiplication before MA_SIZE_MAX comparison.
3. The PCM destination byte offset is checked through ma_get_array_size_in_bytes() before pointer offset arithmetic.
4. Capacity validation, allocation failure, invalid frame-count response and decoder read errors now converge on one error cleanup path: free partial PCM output, call ma_decoder_uninit() exactly once, and preserve caller-visible null/zero outputs.
5. MA_AT_END is treated as normal end-of-stream. Other non-success read results are propagated instead of being converted unconditionally into MA_SUCCESS. Output config, frame count and PCM pointer are committed only on success.
6. No public structure or ABI change.

Focused test:
- 26 sequential checks in tests/decoder_full_decode_growth.c.
- Capacity tests cover 4096 initial frames, normal doubling, uint64 growth overflow, zero BPF, exact and over-MA_SIZE_MAX byte counts, and BPF not representable in size_t.
- Synthetic decoder/backend tests inject first-allocation failure and growth-reallocation failure. They assert that the output allocation is freed, decoder backend onUninit runs exactly once, and pInputCache is freed exactly once.
- A forced backend read error must propagate MA_ERROR while cleaning all resources.
- A small successful synthetic decode verifies returned frame count/data ownership and successful end-of-stream behavior.
- Both default and MA_NO_STDINT targets run under AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow. LeakSanitizer remains disabled, consistent with existing tests.

Validation status:
- Patch/test/Makefile/workflow integration is IMPLEMENTED.
- Full ordered patch-stack application, clean no-fuzz application of both 0022 hunks, compile/smoke matrix and both 26-check sanitizer results are PENDING CI.
- No 0022 acceptance is claimed until the complete workflow logs are inspected.
- The focused test uses a synthetic data source and MA_NO_DEVICE_IO; it does not validate physical audio devices or a native backend.
- The Resource Manager decoded-data issue in ma_resource_manager_data_buffer_node_init_supply_decoded() remains a separate follow-up audit item and was not mixed into Patch 0022.
- Patch 0021 remains ACCEPTED within its documented Linux matrix. REPAIR-004 remains OPEN; REPAIR-005 remains DEFERRED.

======================================================================
END OF PATCH 0022 IMPLEMENTATION — PENDING FULL CI
======================================================================



======================================================================
REPAIR-004 AUDIT — RESOURCE MANAGER FULLY DECODED DATA (CANDIDATE 0023)
======================================================================

Source reviewed:
- Immutable upstream/miniaudio.h blob b8f61372d97c88b54b97227a5d1d60902726b8e4.
- ma_resource_manager_data_buffer_node_init_supply_decoded(): lines 70675–70766.
- ma_resource_manager_data_buffer_node_decode_next_page(): starts line 70767.
- ma_resource_manager_data_buffer_node_acquire() synchronous decode path: lines 71087–71210.
- ma_resource_manager_data_buffer_node_free(): lines 70031–70069.
- ma_job_process__resource_manager__page_data_buffer_node(): starts line 73239.
- Audit only. No Patch 0023 was created and no code changed.

Confirmed defects:

1. Decoder length-query failure:
   - init_supply_decoded() allocates pDecoder and ma_resource_manager__init_decoder() succeeds.
   - ma_decoder_get_length_in_pcm_frames() failure returns at line 70701 without ma_decoder_uninit(pDecoder) or freeing pDecoder.
   - The caller receives no decoder pointer and cannot clean it. This can retain backend/VFS/converter/input-cache allocations plus the pDecoder object.

2. Known decoded buffer byte-size multiplication:
   - dataSizeInBytes = totalFrameCount * ma_get_bytes_per_frame(...) is performed in ma_uint64 before checking dataSizeInBytes > MA_SIZE_MAX.
   - The product may wrap before the check. If it wraps to zero or a small value, a very small buffer can be allocated while silence-fill and the later decoder page fill assume totalFrameCount frames.
   - Patch 0011 widened BPF but did not check the multiplication. Patch 0018's ma_get_array_size_in_bytes() is reusable here.

3. Synchronous partial data cleanup:
   - ma_resource_manager_data_buffer_node_acquire() performs full synchronous decoding by calling init_supply_decoded(), looping decode_next_page(), and then uninitializing/freeing pDecoder.
   - If a later page decode fails, execution reaches done with result != MA_SUCCESS. The error branch removes the node and directly ma_free()s pDataBufferNode.
   - That bypasses ma_resource_manager_data_buffer_node_free(), which releases the already allocated flat decoded.pData or decodedPaged page list when the node owns its data. As a result, a mid-decode synchronous failure can leak the PCM output allocation or previously accumulated decoded pages.
   - Async page decode differs: the page job cleans up its decoder on a terminal result, and the node's data lifetime is subsequently handled by its free job. Preserve this sequencing and don't blindly replace all free paths.

4. Decoded-page geometry:
   - decode_next_page() computes pageSizeInFrames from MA_RESOURCE_MANAGER_PAGE_SIZE_IN_MILLISECONDS * (outputSampleRate/1000) before assigning to ma_uint64.
   - With the default 1000-ms page and a uint32 sample rate this product is below UINT32_MAX, but a user override of the duration can overflow the intermediate expression.
   - A zero page size is not rejected before page allocation/reading. Validate with wide intermediates and a checked page-size helper consistent with the intent of accepted Patch 0021.

Candidate Patch 0023 scope:
- Check totalFrameCount × BPF with ma_get_array_size_in_bytes() and keep the decoded data-supply state transactional.
- Add single-owner cleanup for pDecoder on get-length failure.
- Make synchronous partial-decode errors release owned flat PCM or paged content before freeing the node.
- Validate decoded-page geometry for zero/overflow and handle allocation-size boundaries.
- Do not change public struct layout/ABI. Keep asynchronous job ordering, node refcounts, notifications and fences intact. Do not touch the accepted stream page logic in 0021 or the standalone decoder full-decode helper in 0022.

Test plan:
- Custom decoder/VFS fixture where length query errors after successful initialization; assert exactly-once backend onUninit and input-cache free.
- Test exact and overflow totalFrameCount × BPF / MA_SIZE_MAX boundaries and transactional node state.
- Inject first-page and later-page allocation/read errors in synchronous decode, then assert partial flat PCM and paged pages are freed.
- Test async initialization failure status and notification/fence signaling with its existing job order.
- Test default/overridden duration, sampleRate <1000, zero page geometry and maximum sample rate.
- Run default and MA_NO_STDINT under ASan/UBSan/float-cast-overflow followed by full patch-stack CI.

Status:
- Findings are static source/control-flow and arithmetic findings; no end-to-end overwrite reproduction is claimed.
- Candidate Patch 0023 is not implemented.
- Patch 0021 accepted for the documented Ubuntu 24.04 x86_64/GCC matrix.
- Patch 0022 is implemented and pending the full CI run/log review.
- REPAIR-004 OPEN; REPAIR-005 DEFERRED.

======================================================================
END OF RESOURCE MANAGER FULL-DECODE AUDIT
======================================================================



======================================================================
PATCH 0022 ACCEPTANCE — DECODER FULL-DECODE GROWTH AND CLEANUP
======================================================================

Final successful CI:
- Workflow: ma-fork patch-stack full-header validation.
- Run: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52287647648
- Job: 161703050640.
- Tested commit: e9298b371d10101e59696c35dc39685d22422294.
- The run concluded SUCCESS on 2026-12-28.
- The current branch head after subsequent documentation-only commits is a descendant of this tested commit. A GitHub compare confirmed the later commits changed only ReadmeForUs.txt and RECONCILIATION_FIXED_V17.md; no patch/test/Makefile/workflow source changed after the tested commit.

Patch application:
- Immutable upstream SHA verification passed.
- Ordered patch stack 0001–0022 applied successfully.
- Patch 0022 has two hunks. Both succeeded without fuzz:
  Hunk #1 at generated-header line 69579 (offset +1671 lines).
  Hunk #2 at generated-header line 69625 (offset +1671 lines).
- The workflow's find for build/*.rej emitted no reject path. build/miniaudio.h.orig was a normal patch backup, not a reject.
- Earlier intermediate draft 0022 commit b55f0a729cc8a80156049070d3aadf7b5b05b759 had an incorrectly anchored second hunk and failed to apply. That draft was superseded; the final patch recorded here is blob 36d03972e07e0443be780c70885ab711a6e3850d, with the second hunk anchored to the actual implementation body. The final full-stack run above verifies the corrected patch.

Final patch/test:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0022-decoder-full-decode-buffer-growth-and-cleanup.patch
- Patch blob SHA: 36d03972e07e0443be780c70885ab711a6e3850d
- Test: miniaudoi-fork_fixes/ma-fork/tests/decoder_full_decode_growth.c
- Test blob SHA: 339dd01ad5736449e5dfcb17035df21ba952b339
- 26 sequential checks passed in default and MA_NO_STDINT:
  DECODER_FULL_DECODE_GROWTH_RESULT=PASS checks=26
- The checks cover ordinary initial/growth capacity, uint64 doubling overflow, zero/oversized BPF, exact/over MA_SIZE_MAX byte boundaries, initial and growth allocation failures, exactly-once backend/cache/output cleanup, propagated read errors, and successful EOF completion with a synthetic data source.
- Both configurations ran under AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow. LeakSanitizer was disabled as in the existing test matrix.
- The existing Resource Manager streaming page regression also passed: RESOURCE_MANAGER_STREAM_PAGE_BUFFER_RESULT=PASS checks=24 in default and MA_NO_STDINT.

Full build validation:
- Full smoke/header marker: ALL PASSED.
- C89, C11 and C++17 compile checks passed.
- MinGW cross-compilation of miniaudio.c and ma_ext.c passed (compile-only; no Windows runtime).
- Existing non-fatal C89 warning remains at generated miniaudio.h:60625 for 0x7FFFFFFFULL in ma_pcm_rb_pointer_distance(); unrelated to Patch 0022.
- Generated full-stack header SHA-256: 50629a6f9b7d00037496459b8e97472014094cdb74d5f05e2df9aaeca37dcdb2.

Acceptance boundary:
- Patch 0022 is ACCEPTED for Ubuntu 24.04 x86_64/GCC full-header and focused-helper validation only.
- The regression uses a synthetic data source and MA_NO_DEVICE_IO. It does not prove production VFS integration, live audio hardware behavior, or native Windows/macOS/Android/BSD/ARM runtime.
- Patch 0021 remains ACCEPTED within its own documented Linux matrix.
- Resource Manager fully decoded-data findings remain separately documented under candidate Patch 0023; they were not mixed into 0022.
- REPAIR-004 remains OPEN for Resource Manager decoded full-buffer fixes, Node Graph/Engine processing-cache review and native platform validation. REPAIR-005 remains DEFERRED.
- main and immutable upstream/miniaudio.h were not modified. Patches 0001–0021 were not modified.

======================================================================
END OF PATCH 0022 ACCEPTANCE RECORD
======================================================================



PATCH 0022 ACCEPTANCE DIFF CLARIFICATION — FINAL BRANCH HEAD
- Tested CI commit: e9298b371d10101e59696c35dc39685d22422294.
- A final compare against current branch head 09ea5303e09ce907d4546bab5d9ae477a3ea8eac confirms all 3 later changed files are documentation only: ReadmeForUs.txt, miniaudoi-fork_fixes/ma-fork/README.md, miniaudoi-fork_fixes/ma-fork/RECONCILIATION_FIXED_V17.md.
- No patch, regression source, Makefile or GitHub Actions workflow file changed after the tested commit. The successful CI evidence for code and tests therefore remains applicable to the current branch.



======================================================================
PATCH 0023 IMPLEMENTATION — RESOURCE MANAGER DECODED BUFFER SIZING
======================================================================

Files:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0023-resource-manager-decoded-buffer-sizing-and-cleanup.patch
- Test: miniaudoi-fork_fixes/ma-fork/tests/resource_manager_decoded_buffer_guards.c
- Make target: resource-manager-decoded-buffer-guards, included in make check.
- Workflow: full-header patch-stack job runs default and MA_NO_STDINT regression targets.
- Immutable upstream/miniaudio.h and patches 0001–0022 have not been modified.

Code:
1. Paged PCM allocation:
   - Added ma_paged_audio_buffer_data_get_page_allocation_size().
   - Checks pageSizeInFrames × bytesPerFrame through ma_get_array_size_in_bytes().
   - Checks addition of sizeof(page) before allocation.
   - The helper is placed in the implementation section immediately before the page allocation implementation, not among public declarations.
2. Fully decoded Resource Manager storage:
   - Added ma_resource_manager_data_buffer_node_get_decoded_buffer_size() using ma_get_array_size_in_bytes(), rejecting zero/unrepresentable BPF.
   - Uses size_t for allocation and checked byte offsets.
3. Decoder cleanup:
   - Added ma_resource_manager__uninit_and_free_decoder().
   - Added ma_resource_manager__get_decoder_length_or_cleanup() so a length-query failure after successful decoder initialization tears down backend/VFS/converter/cache resources and frees the heap-allocated decoder.
4. Page geometry:
   - Added checked uint64 multiplication for page duration × (sampleRate/1000).
   - Rejects zero duration and sample rates under 1000 Hz.
5. Page reads:
   - Checks decoded byte offsets and decoder-reported frames against requested frames.
   - Checks decoded page frame-count addition for overflow.
   - Retains valid partial frame data returned with MA_AT_END; propagates read errors; a partial successful page remains a successful page so a later page can be requested.
6. Synchronous partial node cleanup:
   - On node acquisition failure, calls ma_resource_manager_data_buffer_node_free() rather than freeing only the node struct.
   - This releases owned flat PCM data or accumulated paged-data pages.
7. No public structure or ABI changes.

Test coverage:
- 26 sequential focused checks.
- Checks the helper allocation sizes and invalid/overflow bounds, public paged allocator overflow and NULL output reset, decoded-buffer sizing, invalid/overflow page geometry, exactly-once decoder backend uninit + input-cache free + heap object free, and node-owned flat/paged allocation release.
- Default and MA_NO_STDINT run with AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow. LeakSanitizer remains disabled consistent with existing test targets.

Validation status:
- Patch/test/Makefile/workflow wiring is IMPLEMENTED.
- Full patch-stack apply, no-fuzz checks for the six 0023 hunks, full smoke/compile checks and both 26-check sanitizer variants are PENDING CI.
- Focused tests call the internal sizing/cleanup helpers and node-free owner directly. They do not validate production VFS initialization end-to-end, full synchronous acquisition with injected mid-read failure, or threaded async ordering/notifications/fences. Those remain explicitly unverified.
- Patch 0021 and 0022 remain ACCEPTED within their documented Linux matrices. Candidate Patch 0023 is pending CI. REPAIR-004 remains OPEN; REPAIR-005 remains DEFERRED.

======================================================================
END OF PATCH 0023 IMPLEMENTATION — PENDING FULL CI
======================================================================



======================================================================
PATCH 0023 ACCEPTANCE — RESOURCE MANAGER DECODED BUFFER SIZING
======================================================================

Final successful CI:
- Workflow: ma-fork patch-stack full-header validation.
- Run: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52296628583
- Job: 161732936649.
- Tested commit: 272717e1f2025e89df1f383d10b3be53a1280917; it exactly matches the reconciliation branch head at acceptance.
- Run and job concluded SUCCESS on 2026-12-28.
- Immutable upstream checksum verification passed.

Patch application:
- Ordered patch stack 0001–0023 applied successfully.
- Patch 0023 has six hunks; all succeeded without fuzz:
  Hunk #1 at generated-header line 62457 (offset +1668 lines).
  Hunk #2 at generated-header line 62496 (offset +1668 lines).
  Hunk #3 at generated-header line 72356 (offset +1863 lines).
  Hunk #4 at generated-header line 72669 (offset +1888 lines).
  Hunk #5 at generated-header line 72745 (offset +1888 lines).
  Hunk #6 at generated-header line 73149 (offset +1888 lines).
- The workflow's find for build/*.rej emitted no reject path. build/miniaudio.h.orig was an ordinary patch backup, not a reject.
- The log includes an existing fuzz notice on an earlier patch in the ordered stack (not Patch 0023); Patch 0023 itself had no fuzz.

Patch/test identity:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0023-resource-manager-decoded-buffer-sizing-and-cleanup.patch
- Patch blob SHA: 6c2c30f35943bde53a0ab375c8d96b9de3d729a9
- Regression: miniaudoi-fork_fixes/ma-fork/tests/resource_manager_decoded_buffer_guards.c
- Test blob SHA: 0a6768a60bc69a6d26997c4c71ec17078e9b14b6
- RESOURCE_MANAGER_DECODED_BUFFER_GUARDS_RESULT=PASS checks=26 in default and MA_NO_STDINT.
- Existing related tests also passed in this same run:
  RESOURCE_MANAGER_STREAM_PAGE_BUFFER_RESULT=PASS checks=24 in both variants.
  DECODER_FULL_DECODE_GROWTH_RESULT=PASS checks=26 in both variants.
- Focused targets ran with ASan, UBSan and float-cast-overflow. LeakSanitizer was disabled per the existing test convention.

Full build validation:
- Full smoke/header regression marker: ALL PASSED.
- C89, C11 and C++17 compile checks passed.
- MinGW cross-compilation of miniaudio.c and ma_ext.c passed (compile-only; not a Windows runtime test).
- Existing non-fatal C89 warning remains at generated miniaudio.h:60625 for 0x7FFFFFFFULL in ma_pcm_rb_pointer_distance(); unrelated to Patch 0023.
- Generated full-stack header SHA-256: 2791f1ff87c44033e70bdd766a9cf8909845652dac70df9fda3f1dc057df198b.

Acceptance boundary:
- Patch 0023 is ACCEPTED for Ubuntu 24.04 x86_64/GCC full-header and focused-helper validation only.
- The focused tests call the internal sizing/cleanup helpers and node-free owner directly. They do not prove production VFS loading end-to-end, full synchronous acquisition cleanup under a real injected mid-read failure, or threaded async job-order/fence/notification sequencing.
- No physical audio-device runtime or native Windows/macOS/Android/BSD/ARM runtime is claimed. MinGW validation is compile-only.
- Patch 0021 and Patch 0022 remain ACCEPTED within their earlier documented boundaries.
- REPAIR-004 remains OPEN for native-platform and end-to-end Resource Manager validation. REPAIR-005 remains DEFERRED.
- main and immutable upstream/miniaudio.h were not modified. Patches 0001–0022 were not modified.

======================================================================
END OF PATCH 0023 ACCEPTANCE RECORD
======================================================================



======================================================================
PATCH 0024 IMPLEMENTATION — NODE GRAPH CACHE AND STACK SIZE GUARDS
======================================================================

Files:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0024-node-graph-processing-cache-and-stack-size-guards.patch
- Regression: miniaudoi-fork_fixes/ma-fork/tests/node_graph_cache_guards.c
- Make target: node-graph-cache-guards, included in make check.
- Full-header workflow runs default and MA_NO_STDINT variants.
- Immutable upstream/miniaudio.h and patches 0001–0023 have not been modified.

Source audit and implemented changes:
1. Added ma_node_graph_size_add_checked() and ma_node_graph_size_align_checked() for checked size_t accumulation and power-of-two alignment.
2. Added ma_stack_get_allocation_size(): validates fixed stack-header plus payload allocation size before ma_malloc().
3. Reworked ma_stack_alloc():
   - rejects null stacks and invalid offsets;
   - checks padded allocation alignment before arithmetic;
   - calculates remaining capacity by subtraction;
   - proves that header plus aligned payload fit before pointer formation or offset update.
4. Defensive ma_stack_free() validation prevents corrupt offsets/underflow before reducing the stack offset.
5. Added ma_node_graph_get_processing_cache_size() using ma_get_array_size_in_bytes() for processingSizeInFrames × channels × sizeof(float).
6. Added ma_node_graph_get_default_pre_mix_stack_size() using checked channel × MA_DEFAULT_PREMIX_STACK_SIZE_PER_CHANNEL arithmetic.
7. ma_node_graph_init() now rejects null config, channels 0 or >=256, and unrepresentable processing cache/premix stack sizes before initializing/allocating the graph's cache resources.
8. ma_node_translate_bus_counts() validates each input/output bus channel count 1..255 before it can be stored in ma_uint8, instead of depending only on MA_ASSERT.
9. ma_node_get_heap_layout() now checks:
   - input/output bus array counts × element sizes;
   - alignment of bus arrays;
   - per-bus cache capacity × bytes per frame;
   - addition of all cache regions;
   - cache-region alignment and total node heap additions.
10. ma_node_graph_read_pcm_frames() uses checked byte counts for processing-cache copy/move and a checked frame × channel sample offset before moving cached float samples.
11. No public structure layout or ABI changes.

Focused regression:
- 31 sequential checks in node_graph_cache_guards.c.
- Checks include size_t addition overflow, alignment overflow/invalid alignment, stack allocation-size overflow, real stack allocation/free, a failed too-large allocation that must not corrupt stack offset, invalid stack offset, processing-cache byte sizing, default premix stack sizing, invalid channel counts, node heap layout, graph init input validation, and consecutive reads exercising processing-cache consumption.
- The two builds are default and MA_NO_STDINT; both use ASan/UBSan/float-cast-overflow. LeakSanitizer remains disabled following the existing suite convention.
- The test defines MA_NO_DEVICE_IO and validates the software Node Graph processing path; no live audio hardware or native backend runtime is claimed.

Validation status:
- Patch/test/Makefile/workflow integration is IMPLEMENTED.
- Full ordered patch-stack application, no-fuzz status for all nine Patch 0024 hunks, full smoke/compile matrix and both 31-check sanitizer runs are PENDING CI.
- No acceptance is claimed until complete GitHub Actions logs are inspected.
- Patches 0021–0023 remain ACCEPTED within their documented Linux test boundaries.
- REPAIR-004 remains OPEN for native platform and broader end-to-end engine validation. REPAIR-005 remains DEFERRED.

======================================================================
END OF PATCH 0024 IMPLEMENTATION — PENDING FULL CI
======================================================================



PATCH 0024 REGRESSION AMENDMENT — EXERCISE THE PROCESSING CACHE WITH A REAL ATTACHED SOURCE
- The initial 31-check fixture attempted to read from a graph with no attached source. A graph with no input attachments can correctly return success with zero frames; that did not prove cache fill/consume behavior.
- Replaced that section with a synthetic ma_data_source (f32, 2 channels, 48 kHz, 64 remaining frames), wrapped in ma_data_source_node and attached to the node-graph endpoint.
- First graph read requests 3 frames. Because processingSizeInFrames is 64, the graph reads 64 frames into pProcessingCache then returns 3, leaving exactly 61 cached frames.
- Second graph read requests 5 frames and consumes those cached frames, leaving exactly 56.
- Added explicit assertions for source/node init, attachment, both returned frame counts, and cache remainder. The focused regression now has 36 unique sequential checks in each build variant.
- This changes only the test and documentation; Patch 0024 source patch remains the same. The new test blob must be the one exercised by final CI before acceptance.



PATCH 0024 REGRESSION AMENDMENT — MAXIMUM NODE HEAP LAYOUT CASE
- Added a maximum-bus heap-layout test to the existing synthetic Node Graph regression.
- The test creates config arrays for MA_MAX_NODE_BUS_COUNT (254) input buses and the same number of output buses, with 255 channels per bus, and uses processingSizeInFrames=65535 (the maximum cache frame count retained by ma_node_config_get_cache_size_in_frames()).
- ma_node_get_heap_layout() does not allocate this heap; it only computes the layout. On 32-bit size_t, the cumulative cached PCM layout must return MA_TOO_BIG. On 64-bit it must succeed with total layout size greater than UINT32_MAX.
- Check IDs were normalized; the regression now contains 38 unique sequential checks in default and MA_NO_STDINT.
- This updates only the test and documentation; the Patch 0024 source patch remains unchanged. A successful CI run must include this latest test blob before acceptance.



PATCH 0024 TEST FIX — EXPLICIT STRING HEADER
- The synthetic data-source read callback uses memset() to fill the generated PCM frames.
- Added the required #include <string.h> to node_graph_cache_guards.c.
- This is a test-source-only correction; the Patch 0024 implementation and its 38 sequential checks are otherwise unchanged.
- Final CI acceptance must use test blob 1ea293572a1cbb8991a525759919527f417428a4 or a newer descendant.



PATCH 0024 REGRESSION COUNT CORRECTION
- The 254-input/254-output maximum heap-layout case adds one check to the 36-check source-attached regression, not two.
- Final static inspection and CI run #52302238926 both report exactly 37 sequential checks in the current node_graph_cache_guards.c.
- README and reconciliation notes have been corrected from 38 to 37. The earlier 38 count in the previous amendment was a bookkeeping error; no test assertion or implementation code was affected.



======================================================================
PATCH 0024 ACCEPTANCE — NODE GRAPH PROCESSING CACHE AND STACK GUARDS
======================================================================

Final successful CI:
- Workflow run: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52305231393
- Job: 161761811182
- Tested commit: 84ceba262a2dc4284af56a6d1df92680c10eb1ef
- Date: 2026-12-28; run and job conclusion SUCCESS.
- Immutable upstream snapshot verification passed; upstream blob remains b8f61372d97c88b54b97227a5d1d60902726b8e4.

Patch/test identity:
- Patch path: miniaudoi-fork_fixes/ma-fork/patches/0024-node-graph-processing-cache-and-stack-size-guards.patch
- Patch blob SHA: 490ae040affeb2522284998115b96146d47d5e15
- Regression path: miniaudoi-fork_fixes/ma-fork/tests/node_graph_cache_guards.c
- Regression blob SHA: 1bf9984140a3fb79c7e587070cc65b15fafff412
- Both are the exact blobs in tested commit 84ceba262a2dc4284af56a6d1df92680c10eb1ef.

Patch application:
- Ordered patch stack 0001–0024 applied in full.
- All nine Patch 0024 hunks succeeded without fuzz:
  Hunk #1: generated-header line 75816.
  Hunk #2: generated-header line 75849.
  Hunk #3: generated-header line 75876.
  Hunk #4: generated-header line 75902.
  Hunk #5: generated-header line 75927.
  Hunk #6: generated-header line 76058.
  Hunk #7: generated-header line 76156.
  Hunk #8: generated-header line 76873.
  Hunk #9: generated-header line 76946.
- The CI search for build/*.rej returned no paths. build/miniaudio.h.orig is an ordinary patch backup, not a reject.
- The workflow has a fuzz-1 notice on an earlier hunk in patch 0010. That is pre-existing in the ordered stack and is not one of Patch 0024's nine hunks.

Focused test:
- NODE_GRAPH_CACHE_GUARDS_RESULT=PASS checks=37 in default and MA_NO_STDINT.
- Checks cover checked size_t addition/alignment, stack allocation-size overflow, actual stack allocate/free, over-capacity allocation and invalid offset handling, processing-cache and default premix-stack sizing, bus-channel validation, node heap layout, and Node Graph initialization validation.
- The attached synthetic source has 64 frames, two f32 channels. The first graph request is 3 frames: the graph reads 64 frames into the processing cache and leaves 61. The next request consumes 5 cached frames and leaves 56. Explicit assertions verify this state transition.
- A maximum 254-input/254-output bus layout at 65535 cache frames checks cumulative heap sizing. The current CI runs on x86_64; the 32-bit overflow branch exists in the test but was not executed on a 32-bit runner.
- Both test variants use AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow. LeakSanitizer is disabled consistent with the existing suite.
- Test uses MA_NO_DEVICE_IO: this is a software Node Graph regression, not a hardware/device runtime test.

Full build validation:
- Full smoke/header marker: ALL PASSED.
- C89, C11, C++17 compile checks passed.
- MinGW cross-compilation of miniaudio.c and ma_ext.c passed (compile-only).
- Related tests in the same run passed: resource-manager stream pages (24 checks x2), decoder full-decode growth (26 x2), Resource Manager decoded-buffer guards (26 x2).
- Generated full-stack header SHA-256: fefa5d6b0835b86f038a0707ea8cfb2661f0fe477da530ca82c2575e2d99b1f1.
- The pre-existing non-fatal C89 warning at 0x7FFFFFFFULL in ma_pcm_rb_pointer_distance() remains separate and unrelated.

Acceptance boundary:
- Patch 0024 is ACCEPTED for Ubuntu 24.04 x86_64/GCC full-header and focused software Node Graph validation only.
- Not validated: 32-bit runtime branch, physical audio devices, native Windows/macOS/Android/BSD/ARM runtime, or threaded device-callback interactions. The broader end-to-end validation remains open.
- Patches 0021–0023 remain ACCEPTED within their own documented boundaries.
- REPAIR-004 remains OPEN for native-platform and broader end-to-end validation; REPAIR-005 remains DEFERRED.
- main, immutable upstream and patches 0001–0023 were not changed by Patch 0024.

======================================================================
END OF PATCH 0024 ACCEPTANCE RECORD
======================================================================



======================================================================
PATCH 0025 IMPLEMENTATION — ENGINE/SOUND TIME CONVERSION OVERFLOW
======================================================================

Files:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0025-engine-time-conversion-overflow-guards.patch
- Regression: miniaudoi-fork_fixes/ma-fork/tests/engine_time_conversion_guards.c
- Make target: engine-time-conversion-guards, included in make check.
- Full-header CI runs default and MA_NO_STDINT variants.
- Immutable upstream/miniaudio.h and patches 0001–0024 have not been modified.

Audit:
The Engine/Sound layer contains multiple unsigned time-conversion expressions that multiply before dividing:
- milliseconds * sampleRate / 1000 when deriving frame positions;
- frameCount * 1000 / sampleRate when returning milliseconds;
- gainSmoothTimeInMilliseconds * sampleRate / 1000 before narrowing to ma_uint32;
- currentTimeInFrames + fadeLengthInFrames when scheduling a fade stop.
The seconds-based Sound seek also cast a float product to ma_uint64 without checking negative, NaN, infinity or out-of-range values.

Implementation:
1. Added ma_engine_time_milliseconds_to_pcm_frames(): splits milliseconds into whole seconds and remainder, checks whole-seconds multiplication and final addition, preserving floor conversion semantics without an overflowing intermediate product.
2. Added ma_engine_time_pcm_frames_to_milliseconds(): splits frames into whole seconds and remainder, checks the whole-second × 1000 result and final addition.
3. Added ma_engine_time_seconds_to_pcm_frames(): rejects negative/NaN seconds, zero sample rate and values outside ma_uint64 before casting.
4. Added ma_engine_get_gain_smooth_time_in_frames(): preserves the explicit frame override and 8 ms default; rejects computed values which cannot fit the ma_uint32 destination.
5. ma_engine_init() now propagates invalid/oversized gain-smoothing configuration using its existing cleanup path.
6. Engine millisecond getters saturate at ~(ma_uint64)0 when the converted result cannot fit; null engine or zero sample rate returns 0. Engine millisecond setter checks conversion before changing graph time and returns its error.
7. Sound stop-with-fade checks the current-time plus fade-length addition before scheduling.
8. Sound millisecond fade/start/stop setters convert all arguments before mutating state; failed conversions leave current settings unchanged. Error-returning Sound fade-stop returns the conversion error.
9. Sound millisecond getter uses checked reverse conversion and saturates if required.
10. ma_sound_seek_to_second() validates and converts seconds before casting to frame count.
11. No public structure layout or API signature changes.

Focused regression:
- 39 sequential checks planned in default and MA_NO_STDINT variants.
- Coverage: milliseconds↔frames exact conversion and rounding, UINT64_MAX overflow/saturation, zero sample rate, seconds NaN/infinity/negative/too-large cases, gain-smoothing default and explicit override, gain result narrowing, Engine init and time set/get, rejected Sound time changes leaving state unchanged, stop-time addition overflow, and Sound time getter saturation.
- Uses MA_NO_DEVICE_IO and MA_NO_RESOURCE_MANAGER so the test validates software engine/graph time state without a device or native audio backend.
- Both variants use ASan, UBSan and float-cast-overflow; LeakSanitizer remains disabled per existing test convention.

Validation status:
- Patch/test/Makefile/workflow integration is IMPLEMENTED.
- Full ordered patch application, no-fuzz status for all 15 Patch 0025 hunks, C89/C11/C++17/MinGW compile checks and both 39-check sanitizer runs are PENDING CI.
- No acceptance is claimed until complete logs are inspected.
- Patches 0021–0024 remain ACCEPTED within their documented boundaries.
- REPAIR-004 remains OPEN for native-platform and broader end-to-end validation. REPAIR-005 remains DEFERRED.

======================================================================
END OF PATCH 0025 IMPLEMENTATION — PENDING FULL CI
======================================================================



======================================================================
PATCH 0025 ACCEPTANCE — ENGINE/SOUND TIME CONVERSION OVERFLOW GUARDS
======================================================================

Final successful CI:
- Workflow: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52315807364
- Job: 161797647510
- Tested commit: 429b2cd3eaff92e3678ba430375ae8e14c530002
- Date: 2026-12-28; run and job conclusion SUCCESS.
- Immutable upstream snapshot verification passed; upstream blob remains b8f61372d97c88b54b97227a5d1d60902726b8e4.

Patch/test identity:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0025-engine-time-conversion-overflow-guards.patch
- Patch blob SHA: 4a8f9bb51c9181859be767630131809fb6eb3331
- Regression: miniaudoi-fork_fixes/ma-fork/tests/engine_time_conversion_guards.c
- Regression blob SHA: 5dbae0f542d5f8b46ac86d7da42a99b671d95713
- Both blobs are part of tested commit 429b2cd3eaff92e3678ba430375ae8e14c530002.

Patch application:
- Ordered patch stack 0001–0025 applied.
- All 15 Patch 0025 hunks succeeded without fuzz:
  #1 79983; #2 80315; #3 80570; #4 80579; #5 80594;
  #6 80603; #7 81437; #8 81455; #9 81901; #10 81933;
  #11 81970; #12 81994; #13 82026; #14 82063; #15 82144.
- Pre-build find for build/*.rej emitted no reject path.
- Diagnostic ZIP contains miniaudio.h, miniaudio.h.orig and patch.log; it does not contain miniaudio.h.rej. The .orig is the normal patch backup.
- A fuzz-1 notice exists on an earlier hunk in patch 0010; none of Patch 0025's 15 hunks used fuzz.

Focused regression:
- ENGINE_TIME_CONVERSION_GUARDS_RESULT=PASS checks=39 in default and MA_NO_STDINT.
- Both variants used AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow. LeakSanitizer is disabled consistently with the existing suite.
- Covered millis↔frames conversion/rounding, UINT64_MAX boundary behavior, zero sample rate, seconds NaN/infinity/negative/range validation, gain-smoothing default/override/narrowing, Engine init/time APIs, Sound setter no-partial-update behavior, stop-time addition overflow, and saturating Sound time getter.
- Test build defines MA_NO_DEVICE_IO and MA_NO_RESOURCE_MANAGER; no physical device/native backend runtime is claimed.

Full build validation:
- Full smoke/header marker: ALL PASSED.
- C89, C11, C++17 compile checks passed.
- MinGW cross-compilation of miniaudio.c and ma_ext.c passed (compile-only).
- Related tests in the same run: Node Graph cache guards 37 checks x2; Resource Manager stream pages 24 x2; decoder full-decode growth 26 x2; Resource Manager decoded-buffer guards 26 x2.
- Generated full-stack header SHA-256: dab59b365ee30fcd6a714fec2b574befd82c4658e06319b981607272977990fd.
- Existing non-fatal C89 -Wlong-long warning at 0x7FFFFFFFULL in ma_pcm_rb_pointer_distance() remains separate and unrelated.

Acceptance boundary:
- Patch 0025 is ACCEPTED for Ubuntu 24.04 x86_64/GCC full-header and focused software Engine/Sound time conversion validation only.
- No physical audio-device or native Windows/macOS/Android/BSD/ARM runtime is covered.
- Patches 0021–0024 remain ACCEPTED within their documented boundaries.
- REPAIR-004 remains OPEN for native-platform and broader end-to-end validation. REPAIR-005 remains DEFERRED.
- main, immutable upstream and patches 0001–0024 were not modified by Patch 0025.

======================================================================
END OF PATCH 0025 ACCEPTANCE RECORD
======================================================================



======================================================================
PATCH 0026 IMPLEMENTATION — NODE GRAPH GLOBAL/LOCAL TIME OVERFLOW
======================================================================

Files:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0026-node-graph-global-and-local-time-overflow-guards.patch
- Regression: miniaudoi-fork_fixes/ma-fork/tests/node_graph_time_overflow.c
- Make target: node-graph-time-overflow, included in make check.
- Full-header CI runs default and MA_NO_STDINT variants.
- Immutable upstream/miniaudio.h and patches 0001–0025 have not been modified.

Audit findings:
- ma_node_read_pcm_frames() formed globalTimeEnd with globalTime + frameCount without checking uint64 overflow. The wrapped end time could corrupt scheduled start/stop range checks and permit nested attachment reads outside the representable global timeline.
- The same function advanced localTime with ma_atomic_fetch_add_64(), which could wrap at UINT64_MAX.
- localTime is explicitly writable from another thread through ma_node_set_time(), so a one-time check followed by fetch-add would not be concurrency-safe.

Implementation:
1. Added ma_node_advance_local_time_saturating():
   - Uses ma_atomic_compare_exchange_weak_64() in a retry loop.
   - Re-reads the current localTime after failed compare-exchange attempts.
   - Adds frameCount only when the sum is representable; otherwise writes UINT64_MAX.
   - Concurrent ma_node_set_time() updates cannot cause an unchecked fetch-add wrap.
2. Before forming globalTimeEnd, ma_node_read_pcm_frames() clamps frameCount against:
   - UINT64_MAX - globalTime;
   - UINT64_MAX - the node's current localTime.
3. frameCount is reduced only when its original ma_uint32 request exceeds the available uint64 range; the narrowing cast is then within range.
4. If the representable frame count becomes zero, the function returns MA_SUCCESS with pFramesRead already set to zero and does not touch input attachments or call node processing.
5. globalTimeEnd is calculated only after the clipping, and nested input-bus reads use frame offsets contained within this clipped interval.
6. Replaced the unchecked localTime fetch-add with the saturating compare-exchange helper.
7. No public struct layout or API signature changes.

Focused regression:
- 23 unique sequential checks planned in default and MA_NO_STDINT.
- A synthetic 64-frame source is attached to a two-channel Node Graph:
  * Global-time case: graph time UINT64_MAX-4, request 8 frames, expect exactly 4 read/source-consumed, graph clock UINT64_MAX, and next request returns zero.
  * Local-time case: source-node local clock UINT64_MAX-4 while graph global time is 100, request 8, expect exactly 4 source frames consumed, source local clock UINT64_MAX, and next request returns zero.
  * Direct helper tests prove saturation at UINT64_MAX and no further wrap on another increment.
- Both variants use AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow. LeakSanitizer is disabled according to existing suite convention.
- Test uses MA_NO_DEVICE_IO and MA_NO_RESOURCE_MANAGER. It validates software Node Graph timing, not physical devices or native backends.

Validation status:
- Patch/test/Makefile/workflow integration is IMPLEMENTED.
- Full ordered patch-stack application, no-fuzz status for all three Patch 0026 hunks, smoke/compile matrix and both 23-check sanitizer runs are PENDING CI.
- No acceptance is claimed until complete logs are inspected.
- Patches 0021–0025 remain ACCEPTED within their documented boundaries.
- REPAIR-004 remains OPEN for native-platform and broader end-to-end validation. REPAIR-005 remains DEFERRED.

======================================================================
END OF PATCH 0026 IMPLEMENTATION — PENDING FULL CI
======================================================================


PATCH 0026 AMENDMENT — REJECT FUZZED CONTEXT AND DIAGNOSE LOCAL-CLOCK CASE
- Exploratory CI run #52318383525 did not pass: full ordered patch application and compilation/smoke succeeded (ALL PASSED), but the new Node Graph time test failed at check 17 in the localTime boundary case.
- In that exploratory run, the first Patch 0026 hunk inserted the CAS helper with fuzz 2. This is not accepted as clean patch evidence.
- Rebuilt the first hunk as a one-line replacement of the exact ma_node_read_pcm_frames() forward declaration, moving the same helper immediately before the declaration. The intent is to avoid fuzzy multi-line context matching.
- Added a diagnostic line before check 17 to emit the ma_result, framesRead, source remainingFrames, source localTime and graph time. This should identify the exact condition in the next full run.
- Updated patch blob: e896d51b348a401fd55ff0f2d01145f26870b8d4.
- Updated regression blob: 295b29b45a1229304f4421b009c3b252718da11b.
- The exact current blobs need a new CI run. Patch 0026 remains IMPLEMENTED / PENDING CI; the failed exploratory run is not an acceptance run.



PATCH 0026 REGRESSION AMENDMENT — DISTINGUISH SOURCE READ LIMIT FROM GRAPH SILENCE PADDING
- The first local-time test expected the parent graph to return only 4 frames when its attached source node reached its own localTime ceiling. Inspection of ma_node_input_bus_read_pcm_frames() showed that this is not the intended graph contract: the input bus pads the unread tail with silence and reports the full requested frameCount to its parent.
- Therefore a source node limited to 4 actual frames can still produce 8 output frames at the parent graph, with the remaining 4 silent. This is not an overflow and is deliberate input-bus behavior.
- Revised local-time case:
  1. Set graph time to 100 and source-node localTime to UINT64_MAX-4.
  2. Request 8 graph frames. Assert graph returns 8; source has consumed only 4; source-node localTime is UINT64_MAX.
  3. Request another 8 graph frames. Assert graph still returns 8 silence-padded frames and source consumption remains unchanged.
  4. Directly call ma_node_read_pcm_frames() on the source node and assert it returns zero frames at the saturated local clock.
- Global-time case remains different: when the graph endpoint's own global/local clock reaches UINT64_MAX, the graph read itself is limited to 4 frames from an 8-frame request, and the next graph read returns zero.
- Added the direct source-node check; the test now contains 24 unique sequential checks in both build variants.
- Current updated test blob: 0eb17aa8edbfdf54220e5d5a8a6140e735e439c0.
- The current diagnostic NODE_GRAPH_LOCAL_CLOCK_DIAG remains immediately before check 17 so the next run records actual graph/source state.
- A new full-header CI run is required for these corrected expectations; Patch 0026 remains pending acceptance.



======================================================================
PATCH 0026 ACCEPTANCE — NODE GRAPH GLOBAL/LOCAL CLOCK OVERFLOW GUARDS
======================================================================

Final successful CI:
- Workflow: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52321373464
- Job: 161816718579
- Tested commit: 3d3e968c699d60c9505b20c0275b904d83be6e1a
- Date: 2026-12-28; run and job conclusion SUCCESS.
- Immutable upstream snapshot verification passed; upstream blob remains b8f61372d97c88b54b97227a5d1d60902726b8e4.

Patch/test identity:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0026-node-graph-global-and-local-time-overflow-guards.patch
- Patch blob SHA: e896d51b348a401fd55ff0f2d01145f26870b8d4
- Regression: miniaudoi-fork_fixes/ma-fork/tests/node_graph_time_overflow.c
- Regression blob SHA: 0eb17aa8edbfdf54220e5d5a8a6140e735e439c0
- Both blobs are part of tested commit 3d3e968c699d60c9505b20c0275b904d83be6e1a.

Patch application:
- Ordered patch stack 0001–0026 applied successfully.
- All three Patch 0026 hunks succeeded without fuzz:
  Hunk #1: generated-header line 75929 (offset +2167).
  Hunk #2: generated-header line 77619 (offset +2238).
  Hunk #3: generated-header line 77966 (offset +2238).
- The workflow's find for build/*.rej emitted no reject path.
- The downloaded diagnostic ZIP contains exactly miniaudio.h, miniaudio.h.orig and patch.log; it contains no .rej. The .orig is an ordinary patch backup, not a reject.
- Earlier patches in the ordered stack have fuzz-1 notices; no Patch 0026 hunk used fuzz.

Focused regression:
- NODE_GRAPH_TIME_OVERFLOW_RESULT=PASS checks=24 in default and MA_NO_STDINT.
- Both variants used AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow. LeakSanitizer remains disabled consistently with the existing suite.
- Global-time case: graph time UINT64_MAX-4; an 8-frame request returns exactly 4; source consumes 4; graph reaches UINT64_MAX; next graph read returns zero.
- Source-local-time case: graph time remains ordinary while source localTime is UINT64_MAX-4. Source consumes exactly 4 and reaches UINT64_MAX; the parent graph still returns 8 because the bus fills the unavailable tail with silence. Direct subsequent source-node read returns zero.
- Diagnostic emitted: result=0 (MA_SUCCESS), framesRead=8, sourceRemaining=60, sourceLocalTime=18446744073709551615, graphTime=108.
- Helper tests prove local-time advancement saturates instead of wrapping, including another increment after saturation.

Full build validation:
- Full smoke/header marker: ALL PASSED.
- C89, C11 and C++17 compile checks passed.
- MinGW cross-compilation of miniaudio.c and ma_ext.c passed (compile-only).
- Related tests in the same run: Node Graph cache 37 x2; Engine time conversions 39 x2; Resource Manager decoded buffer 26 x2; decoder full-decode growth 26 x2; Resource Manager stream pages 24 x2.
- Generated full-stack header SHA-256: d63c56537f8854f225d1e9724734f8eedb5753b57e06786965fc68679757b737.
- Existing non-fatal C89 -Wlong-long warning at 0x7FFFFFFFULL in ma_pcm_rb_pointer_distance() remains separate and unrelated.

Acceptance boundary:
- Patch 0026 is ACCEPTED for Ubuntu 24.04 x86_64/GCC full-header and focused software Node Graph time validation only.
- No 32-bit execution, physical audio-device runtime, native Windows/macOS/Android/BSD/ARM runtime or live audio callback stress test is claimed.
- Patches 0021–0025 remain ACCEPTED within their documented boundaries.
- REPAIR-004 remains OPEN for native-platform and broader end-to-end validation. REPAIR-005 remains DEFERRED.
- main, immutable upstream and patches 0001–0025 were not modified by Patch 0026.

======================================================================
END OF PATCH 0026 ACCEPTANCE RECORD
======================================================================



PATCH 0027 REGRESSION CORRECTION — SIGN OF THE INT_MIN OFFSET EXPECTATION
- The Fader setter clamps startOffsetInFrames symmetrically to [-INT_MAX, +INT_MAX] and stores cursorInFrames = -startOffsetInFrames.
- Therefore an INT_MIN input offset is clamped to -INT_MAX and produces a positive cursor of +INT_MAX. The earlier test expected -INT_MAX; that expectation had the wrong sign.
- Corrected CHECK(11) in tests/fader_cursor_overflow.c to expect +(ma_int64)INT_MAX. The 21-check sequential test count is unchanged.
- This is a test expectation correction, not a change to the implementation patch. The exact updated test blob must be included in the final successful CI run.



======================================================================
PATCH 0027 IMPLEMENTATION — FADER SIGNED CURSOR AND OFFSET GUARDS
======================================================================

Files:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0027-fader-signed-cursor-and-offset-overflow-guards.patch
- Regression: miniaudoi-fork_fixes/ma-fork/tests/fader_cursor_overflow.c
- Make target: fader-cursor-overflow, included in make check and full-header CI.
- Immutable upstream/miniaudio.h and patches 0001–0026 remain unchanged.

Source findings and changes:
1. Fader negative-preroll arithmetic:
   - The cursor is signed and can legally be INT64_MIN when represented by a ma_fader object.
   - The unsigned magnitude calculation remains defined, but adding that magnitude directly to a signed cursor can overflow at the exact INT64_MIN boundary.
   - The update now detects when the requested preroll consumes the entire negative magnitude and writes zero directly. Otherwise it casts only a strictly smaller magnitude to ma_int64 and adds it safely.
2. Preserve existing frame-range validation:
   - Patch 0011 already inserted ma_get_pcm_frame_range_size() validation into ma_fader_process_pcm_frames().
   - The first Patch 0027 draft replaced the whole function without preserving that pre-existing guard; CI correctly rejected its hunk.
   - The rebased hunk retains the sizeInBytes/result locals and the frameCount range validation before touching the buffers. No protection from patch 0011 is discarded.
3. Positive cursor upper bound:
   - The old expression frameCount + cursorInFrames could overflow before its UINT_MAX comparison.
   - The old subtraction UINT_MAX - cursorInFrames also underflowed if an invalid/already-exhausted cursor exceeded UINT_MAX.
   - The new logic first checks cursorInFrames >= UINT_MAX and sets processable frameCount to zero. Otherwise it subtracts a known-smaller nonnegative cursor from UINT_MAX to compute maxFrameCount, then clamps by comparison.
   - The Fader cursor therefore cannot be advanced beyond UINT_MAX by a normal processing call, and no unsigned/signed addition is used to test the bound.
4. Signed fade-start offset:
   - ma_fader_set_fade_ex() previously clamped only positive offsets to INT_MAX, leaving INT64_MIN negation undefined.
   - The offset is now clamped symmetrically to [-INT_MAX, +INT_MAX] before storing cursorInFrames = -startOffsetInFrames. This makes the negation representable.
5. Engine-node fade time:
   - Added ma_engine_node_get_fade_start_offset_in_frames() to compare absolute unsigned global timestamps before subtracting.
   - UINT64_MAX remains the sentinel for "start immediately".
   - Future and past deltas are clamped to +/-INT_MAX before conversion to signed ma_int64, avoiding an out-of-range unsigned-to-signed cast and signed subtraction overflow.
   - The engine-node fade setup now uses this helper rather than casting an absolute ma_uint64 timestamp to ma_int64 and subtracting current time.
6. No public structure layout, public API signature or ABI changes.

Focused regression:
- fader_cursor_overflow.c has 21 sequential checks.
- Covers future/past fade-start offsets, UINT64_MAX sentinel and signed-offset clamp limits, INT64_MIN/INT64_MAX/INT_MIN/INT_MAX setter inputs, UINT_MAX cursor clamp and exhausted-cursor handling, and processing from INT64_MIN negative preroll.
- Both default and MA_NO_STDINT variants run ASan, UBSan and float-cast-overflow; LeakSanitizer is disabled consistently with the established suite.
- The test defines MA_NO_DEVICE_IO and MA_NO_RESOURCE_MANAGER; it validates the software fader/engine-node control logic without a physical device or native backend.
- CHECK(11) was corrected: a requested INT_MIN offset is clamped to -INT_MAX and then negated into a positive +INT_MAX cursor. The test's expectation now reflects the setter's documented sign convention.

Validation:
- A failed earlier full-stack run #52326238781 showed Patch 0027 hunk #1 failed because it did not include the earlier Patch 0011 frame-range validation prelude. Hunks #2–#4 succeeded.
- A later draft also had an incorrect unified-diff count in hunk #1; this was corrected by comparing actual old/new line totals.
- Patch 0027 is NOT yet accepted. The current full-stack CI run must apply all four hunks cleanly, show no Patch 0027 fuzz/reject, pass both 21-check variants, pass smoke/C89/C11/C++17 and MinGW compile-only checks, and produce a complete log before acceptance.
- Patches 0021–0026 remain ACCEPTED within their recorded Ubuntu 24.04 x86_64/GCC boundaries. REPAIR-004 remains OPEN for broader native-platform/end-to-end validation; REPAIR-005 remains DEFERRED.

======================================================================
END OF PATCH 0027 IMPLEMENTATION — PENDING FULL CI
======================================================================



PATCH 0027 REGRESSION AMENDMENT — EXACT CURSOR LIMITS AND FRAME-RANGE PREFLIGHT
- Expanded tests/fader_cursor_overflow.c from 21 to 27 unique sequential CHECKs.
- Added a second processing call while cursorInFrames equals UINT_MAX exactly; it must process zero frames, leave the cursor at UINT_MAX, and leave all output sentinels untouched.
- Added the exact negative-preroll completion case cursorInFrames=-3 with a 3-frame request; it must copy all 3 frames and set the cursor to 0. This checks the branch where absCursorInFrames equals the entire negative magnitude, separate from the INT64_MIN partial-preroll case.
- Added test_fader_process_frame_range_size_guard(): with 2-channel f32 and frameCount = MA_SIZE_MAX / bytesPerFrame + 1, ma_fader_process_pcm_frames() must return MA_TOO_BIG before processing, leave cursorInFrames unchanged, and leave output sentinels untouched. This directly verifies that the pre-existing Patch 0011 ma_get_pcm_frame_range_size() guard was preserved in Patch 0027.
- Current test blob: 2127b4bbe29b789b8f93fd378431578d4bca4f4b. This exact blob must be included in the final successful CI run before Patch 0027 acceptance.


PATCH 0027 DIFF METADATA AND CURRENT VALIDATION RUN
- After retaining the Patch 0011 PCM frame-range guard, the first Patch 0027 hunk grew by a net 14 lines. Later hunk new-start coordinates were rebased so the old/new ranges are sequential and non-overlapping:
  Hunk #1: @@ -51521,108 +51521,122 @@
  Hunk #2: @@ -51629,35 +51643,37 @@
  Hunk #3: @@ -76922,6 +76938,31 @@
  Hunk #4: @@ -76952,12 +76993,9 @@
- Actual line counts were compared with all four unified-diff headers; every hunk count is internally consistent.
- Latest patch blob: 7dc284a018151120f3d60e04b6b1c095a0c8f516.
- Latest focused test blob: 2127b4bbe29b789b8f93fd378431578d4bca4f4b (27 sequential checks).
- Exact test commit: 5d366db1af69b448d6abc47784286037aad2f26d.
- Full-stack run #52520659850 was triggered for that exact code/test commit. It must be inspected for all four Patch 0027 hunk results, fuzz/reject status, both 27-check results, full build results and generated header SHA-256 before acceptance.
- A later append-only journal commit changes ReadmeForUs.txt only. Its commit metadata lists ReadmeForUs.txt as the only modified file; it does not change the tested patch or test blobs.



======================================================================
PATCH 0027 ACCEPTANCE — FADER SIGNED CURSOR AND OFFSET OVERFLOW GUARDS
======================================================================

Final successful CI:
- Workflow run: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52520659850
- Job: 162488989843.
- Tested commit: 5d366db1af69b448d6abc47784286037aad2f26d; it contains the accepted Patch 0027 source and the final 27-check regression.
- Run and job concluded SUCCESS on 2026-12-29.
- Immutable upstream checksum verification passed.

Patch/test identity:
- Patch: miniaudoi-fork_fixes/ma-fork/patches/0027-fader-signed-cursor-and-offset-overflow-guards.patch
- Patch blob SHA: 7dc284a018151120f3d60e04b6b1c095a0c8f516
- Regression: miniaudoi-fork_fixes/ma-fork/tests/fader_cursor_overflow.c
- Regression blob SHA: 2127b4bbe29b789b8f93fd378431578d4bca4f4b
- The regression contains 27 unique sequential checks; CI passed all 27 in both default and MA_NO_STDINT.

Patch application:
- Ordered patch stack 0001–0027 applied successfully.
- All four Patch 0027 hunks succeeded without fuzz:
  Hunk #1: generated-header line 52994 (offset +1473).
  Hunk #2: generated-header line 53116 (offset +1473).
  Hunk #3: generated-header line 79219 (offset +2281).
  Hunk #4: generated-header line 79274 (offset +2281).
- The explicit workflow command find build -maxdepth 1 -type f -name '*.rej' -print emitted no reject path.
- build/miniaudio.h.orig was the normal patch backup, not a reject.
- Fuzz-1 notices are present on earlier patch 0010 hunks in the ordered stack. No Patch 0027 hunk used fuzz.

Focused regression:
- FADER_CURSOR_OVERFLOW_RESULT=PASS checks=27 in default and MA_NO_STDINT.
- Coverage includes past/future fade-start conversion, UINT64_MAX immediate sentinel, signed start-offset extremes, INT64_MIN preroll, exact preroll completion to zero, UINT_MAX cursor equality and beyond-maximum handling, and the retained PCM frame-range byte-size guard (MA_TOO_BIG before output/cursor changes).
- Both variants used AddressSanitizer, UndefinedBehaviorSanitizer and float-cast-overflow. LeakSanitizer remains disabled consistently with the existing suite.
- The test uses MA_NO_DEVICE_IO and MA_NO_RESOURCE_MANAGER. It verifies software Fader/Engine-node time arithmetic, not device or native-backend runtime.

Full build validation:
- Full smoke/header marker: ALL PASSED.
- C89, C11 and C++17 compile checks passed.
- MinGW cross-compilation of miniaudio.c and ma_ext.c passed (compile-only).
- Related regression targets in this same CI run also passed in both variants:
  RESOURCE_MANAGER_STREAM_PAGE_BUFFER_RESULT=PASS checks=24.
  DECODER_FULL_DECODE_GROWTH_RESULT=PASS checks=26.
  RESOURCE_MANAGER_DECODED_BUFFER_GUARDS_RESULT=PASS checks=26.
  NODE_GRAPH_CACHE_GUARDS_RESULT=PASS checks=37.
  ENGINE_TIME_CONVERSION_GUARDS_RESULT=PASS checks=39.
  NODE_GRAPH_TIME_OVERFLOW_RESULT=PASS checks=24.
- The existing non-fatal C89 -Wlong-long warning at 0x7FFFFFFFULL in ma_pcm_rb_pointer_distance() remains separate and unrelated.
- Generated full-stack header SHA-256: 5ee34a1e58604cda27466cc3df802505b737978d59908c6aa50afb9eb0e83d7f.

Acceptance boundary:
- Patch 0027 is ACCEPTED for Ubuntu 24.04 x86_64/GCC full-header and focused software Fader/Engine-node time validation only.
- No physical audio-device/native Windows/macOS/Android/BSD/ARM runtime or 32-bit runtime is claimed. MinGW validation is compile-only.
- Patches 0021–0026 remain ACCEPTED within their documented boundaries.
- REPAIR-004 remains OPEN for native-platform and broader end-to-end validation. REPAIR-005 remains DEFERRED.
- The immutable upstream snapshot remains b8f61372d97c88b54b97227a5d1d60902726b8e4; main and the upstream file were not modified.

======================================================================
END OF PATCH 0027 ACCEPTANCE RECORD
======================================================================


======================================================================
CORE-AUDIT-017 — REMAINING RESOURCE MANAGER DATA STREAM LIFECYCLE AUDIT
======================================================================

Date: 2026-12-31
Immutable upstream:
- Repository: https://github.com/mackron/miniaudio
- Version: 0.11.26
- Header blob: b8f61372d97c88b54b97227a5d1d60902726b8e4
Working fork:
- Path: miniaudoi-fork_fixes/ma-fork
- Review branch: reconcile/fixed-v17-s1-s45

Scope:
A source-level lifecycle review of ma_resource_manager_data_stream:
init_ex -> load job -> page fill -> read/map/unmap -> asynchronous seek
-> page/seek jobs -> uninit/free job.

Important baseline:
- Patch 0021 (Resource Manager stream page-buffer sizing and cleanup) is
  already implemented and accepted for its documented Ubuntu 24.04
  x86_64/GCC focused/full-header CI matrix.
- Patch 0021 addresses checked page geometry, two-page allocation sizing,
  checked page offsets, and exactly-once decoder cleanup after a length
  query, page geometry, or page-buffer allocation failure.
- Patch 0021's 24-check test exercises internal sizing/offset/cleanup helpers.
  Its documented limitations remain: it does not execute production VFS
  streaming end-to-end, live audio hardware, or threaded queue/fence/notification
  sequencing.
- Do not reopen the already-fixed Patch 0021 decoder ownership findings as
  new defects. The following are separate residual findings in the immutable
  upstream stream lifecycle and are not fixed by Patch 0021.

A. Partial initialization rollback is incomplete
Severity: P1 — resource/lifecycle correctness

Source:
- ma_resource_manager_data_stream_init_ex(), upstream lines 72102-72236.
- Inline notification helper, upstream lines 70072-70117.

Observed control flow:
1. The function zeroes the caller's stream and initializes its ma_data_source
   base before validating pResourceManager and the selected file path.
2. If pResourceManager is NULL or both path fields are NULL, it returns
   MA_INVALID_ARGS after ma_data_source_init() has succeeded.
3. If copying the path fails, it returns MA_OUT_OF_MEMORY after the data-source
   base has already been initialized.
4. If posting the initial load job fails, it frees the copied path and releases
   the local notification/fences, but does not uninitialize the data-source
   base or restore the stream to a documented uninitialized state.
5. The local inline-notification initializer's ma_result is ignored. In the
   threaded path it can fail while creating its event, yet the caller proceeds
   to post the job and later wait using that notification.

Risk:
- A failed init can leave an initialized embedded data source and partially
  populated stream fields behind.
- The caller receives an error but is not given a fully rolled-back object.
  A subsequent cleanup attempt may encounter a NULL/invalid Resource Manager
  or an execution-order gap if the initial job was never accepted.
- Failure to initialize the wait event is not propagated before the code
  proceeds to wait on it.

Required review/fix direction:
- Validate pConfig, pResourceManager, path choice and other required inputs
  before creating the embedded data source wherever possible.
- Track which initialization stages succeeded and use one rollback path that
  reverses only completed stages.
- Check inline-notification initialization before acquiring fences or posting
  a job; never wait on an uninitialized notification.
- Ensure a failed initial job post leaves no outstanding execution-order token
  and no partially initialized data-source base.
- Add allocator/event-init/job-queue fault injection tests for every init stage.

B. Page-fill errors are converted into apparently valid pages
Severity: P1 — decoder/VFS error propagation

Source:
- ma_resource_manager_data_stream_fill_page(), upstream lines 72312-72345.
- ma_resource_manager_data_stream_fill_pages(), adjacent implementation.
- ma_job_process__resource_manager__page_data_stream(), upstream lines
  73582-73610.

Observed control flow:
- fill_page() stores the result of ma_data_source_read_pcm_frames(), but only
  treats MA_AT_END or a short frame count specially.
- Other non-success errors are not returned to the caller and are not stored
  in the stream result.
- The function then publishes pageFrameCount and sets isPageValid to true.
- fill_pages() returns void, and the page job handler cannot observe a decode
  or VFS read failure.

Risk:
- A decoder/VFS error can become a short page or apparent EOF while the stream
  result remains MA_SUCCESS.
- A page may be published as valid even though its refill failed.

Required review/fix direction:
- Define an explicit policy for MA_AT_END with partial frames versus other
  decoder errors.
- Propagate non-EOF failures through fill_page/fill_pages and the page job.
- Publish a page as valid only according to that policy; preserve a valid
  partial prefix only if the read contract and consumer logic explicitly
  support it.
- Test MA_AT_END, successful short reads, errors with zero frames, and errors
  after a nonzero partial read.

C. Initial and runtime decoder seek results are ignored
Severity: P2 — cursor/data correctness

Source:
- Initial seek in ma_job_process__resource_manager__load_data_stream(),
  upstream around line 73513.
- Runtime seek in ma_job_process__resource_manager__seek_data_stream(),
  upstream lines 73612-73649.
- ma_decoder_seek_to_pcm_frame() returns ma_result, upstream lines
  67758-67798.

Observed control flow:
- Both the initial seek and queued runtime seek call
  ma_decoder_seek_to_pcm_frame() without checking its return value.
- The code proceeds to fill pages as though the decoder is positioned at the
  requested frame.
- Runtime seek decrements seekCounter after filling, but has no distinct
  failure path for an unsuccessful decoder seek.

Risk:
- A failed seek can publish audio from an unexpected decoder position while
  reporting success.
- The runtime seek completion protocol can signal completion without reaching
  the requested position.

Required review/fix direction:
- Check and propagate the decoder seek result before filling pages.
- On runtime-seek failure, release the seek-in-progress state exactly once and
  put the stream into a well-defined recoverable or terminal error state.
- Add a custom decoder whose seek callback deterministically fails at initial
  load and at runtime.

D. Queue-post failure can leave state and execution order inconsistent
Severity: P1 — stream progress / teardown liveness

Sources:
- ma_resource_manager_data_stream_unmap(), upstream lines 72423-72475.
- ma_resource_manager_data_stream_seek_to_pcm_frame(), upstream lines
  72548-72602.
- ma_job_queue_post(), upstream lines 19251-19320.
- ma_resource_manager_post_job(), upstream lines 73023-73030.
- Ordered retry branches in the load/free/page/seek job handlers.

Observed control flow:
- unmap() updates the absolute cursor, reserves an execution order, marks the
  next page invalid, and changes page/cursor indices before posting the refill
  job. A post failure therefore leaves committed state with no refill job.
- seek_to_pcm_frame() increments seekCounter, updates the absolute cursor,
  invalidates pages and reserves an execution order before posting the seek
  job. A post failure leaves the stream in seek-in-progress state.
- The job queue can fail to allocate a slot when its fixed capacity is
  exhausted; ma_job_queue_post() returns that failure.
- Out-of-order job handlers re-post the same job. If that re-post fails, the
  job is lost while executionPointer still expects its order.

Risk:
- A page can remain invalid with no refill job, causing subsequent reads to
  remain MA_BUSY.
- A failed seek post can leave seekCounter nonzero.
- A lost out-of-order retry can leave an execution-order gap; later jobs,
  including free, may keep retrying behind the missing order.

Required review/fix direction:
- Treat job submission and per-object state publication as one transaction.
- Do not repair this by blindly decrementing executionCounter: other concurrent
  submissions may already have reserved later order values.
- Define a cancellation/tombstone or serialized reservation/publication scheme
  that guarantees every reserved order eventually advances executionPointer.
- Define backpressure behavior for queue-full conditions, especially when a
  page refill is requested from the read path.
- Add deterministic queue-capacity tests, failed retry-post tests, overlapping
  seek/page jobs, and shutdown with outstanding jobs.

E. Uninit ignores notification initialization and free-job submission results
Severity: P1 — possible indefinite wait or premature return

Source:
- ma_resource_manager_data_stream_uninit(), upstream lines 72263-72291.
- ma_resource_manager_inline_notification_init()/wait()/wait_and_uninit(),
  upstream lines 70072-70117.
- ma_job_process__resource_manager__free_data_stream(), upstream lines
  73540-73580.

Observed control flow:
- uninit() marks the stream MA_UNAVAILABLE, then ignores the return from
  inline_notification_init().
- It reserves an execution order and ignores the result from
  ma_resource_manager_post_job().
- It then waits unconditionally for the free notification and returns
  MA_SUCCESS.
- In no-threading mode, inline_notification_wait() breaks when the job queue
  returns MA_NO_DATA_AVAILABLE or MA_CANCELLED without proving the requested
  notification was signalled.
- In threaded mode, if the free job is not accepted, there is no worker job
  that can signal the local event.
- The free handler can itself be requeued when out of order; a failed requeue
  has the same lost-order problem described in D.

Risk:
- Threaded uninit can wait forever after failed event/job setup or failed
  free-job submission.
- No-threading uninit can return without freeing the decoder/page buffer if
  it exits its polling wait while the notification remains unsignalled.
- Returning MA_SUCCESS without confirmed cleanup misreports object lifetime.

Required review/fix direction:
- Propagate event initialization and job-post errors.
- Never block waiting for a job that was not successfully queued.
- Define a guaranteed synchronous cleanup fallback that first proves all
  earlier jobs have stopped accessing the object.
- In no-threading mode, do not treat an empty queue as completion unless the
  relevant completion predicate is satisfied.
- Test event-init failure, free-job queue saturation, no-threading empty queue,
  ordered retry failure, and exactly-once decoder/page-buffer release.

F. Seek completion counter is not balanced on every terminal path
Severity: P2 — state invariant

Source:
- ma_resource_manager_data_stream_seek_to_pcm_frame(), upstream lines
  72548-72602.
- ma_job_process__resource_manager__seek_data_stream(), upstream lines
  73612-73649.

Observed control flow:
- seek_to_pcm_frame() increments seekCounter before job submission.
- The seek job decrements it only after the successful seek-and-fill path.
- If the job reaches its terminal error branch because the stream is no longer
  MA_SUCCESS or the decoder is unavailable, it goes to done without the
  matching decrement. A failed out-of-order re-post can also lose the only job
  responsible for completion.

Qualification:
- When stream result is already an error/unavailable, public reads are also
  blocked by the stream result, so this counter leak is not by itself proof of
  a currently audible deadlock. It is nevertheless an unbalanced state
  invariant and compounds the queue/lifecycle failures above.

Required review/fix direction:
- Give each accepted seek a single completion owner and balance its pending
  count on every success, cancellation, and terminal-error path.
- Do not decrement for a job that was never accepted; tie counter ownership
  to successful job submission or an explicit cancellation record.

VALIDATION STATUS AND LIMITATIONS
---------------------------------
- This is a static source audit against the immutable v0.11.26 header and the
  already-reviewed fork patch stack.
- Patch 0021's existing 24-check helper/cleanup suite was not rerun in this
  audit. Its previously recorded CI result remains limited to its documented
  matrix.
- No new production VFS, threaded queue-saturation, no-threading shutdown,
  injected decoder-read-error, or injected seek-error test was executed here.
- No source, patch, fork header, or upstream snapshot was changed by this audit.
- No defect above is being marked runtime-reproduced until a dedicated test
  demonstrates it.

Proposed next work item:
- Candidate Patch 0028: Resource Manager stream lifecycle, error propagation,
  queue submission and teardown invariants.
- Recommended order:
  1. Design a cancellation-safe per-stream job-order/backpressure protocol.
  2. Make init_ex rollback all partial initialization stages.
  3. Make fill_page/seek propagate decoder errors.
  4. Make uninit wait only for an accepted cleanup operation and provide a
     verified fallback for no-threading mode.
  5. Balance seek completion ownership on all terminal paths.
  6. Build focused fault-injection tests plus a full-header threaded/no-threading
     integration suite before accepting the patch.

Decision:
- Keep Patch 0021 accepted within its documented test boundary.
- Keep this audit as OPEN findings; no Patch 0028 is implemented yet.
- Preserve the immutable upstream snapshot and do not merge speculative fixes
  until the job-order protocol is designed and tested.

======================================================================
END OF CORE-AUDIT-017
======================================================================


======================================================================
CORE-DESIGN-028 — RESOURCE MANAGER STREAM LIFECYCLE DESIGN
======================================================================

Date: 2026-12-31
Status: DESIGN PROPOSAL v0.1 — NOT IMPLEMENTED
Target patch:
- 0028-resource-manager-stream-lifecycle-and-job-order-safety.patch

Reference baseline:
- Immutable upstream file:
  miniaudoi-fork_fixes/ma-fork/upstream/miniaudio.h
- Upstream version: 0.11.26
- Upstream header blob:
  b8f61372d97c88b54b97227a5d1d60902726b8e4
- Working branch:
  reconcile/fixed-v17-s1-s45
- Previous lifecycle audit:
  CORE-AUDIT-017 (2026-12-31)
- Existing related patch:
  0021-resource-manager-stream-page-buffer-size-and-cleanup.patch

PURPOSE
-------
Design a coherent fix for the remaining Resource Manager data-stream lifecycle
findings A-F in CORE-AUDIT-017. This section defines the intended invariants,
candidate architecture, error semantics, and tests before implementation.

No upstream file, generated fork header, patch file, or test source was changed
as part of this design entry.

1. DESIGN DECISION: SERIALIZED PER-STREAM JOB SUBMISSION
-------------------------------------------------------
Candidate mechanism:
- Add a short per-stream job-submission spinlock to
  ma_resource_manager_data_stream.
- Route every stream job submission through one helper. The helper acquires
  the per-stream lock, reserves the next execution order, posts the job, and
  releases the lock.
- If posting fails, roll back the just-reserved executionCounter while still
  holding the same lock, before any other producer can reserve a later order.
- All stream producers must use this helper: initial load, page refill, and
  runtime seek. The teardown path is redesigned separately and does not need
  to enqueue a free job.

Why rollback is safe in this design:
- The earlier audit correctly rejected an unconditional fetch_sub as a general
  repair because another producer could have reserved a later ticket.
- Under the proposed lock, no second producer for this stream can reserve or
  publish a ticket between this helper's reservation and its failed-post
  rollback.
- Therefore the failed reservation is necessarily the most recent reservation
  for this stream and can be rolled back before unlocking.
- A queue-post failure must not leave an executionCounter increment behind.

Required helper properties:
- Re-check the stream lifecycle state while holding the lock.
- Reserve one order value and assign it to the job.
- Post the job while still holding the lock.
- On success, retain the reservation.
- On failure, undo only this reservation before unlocking.
- Return the actual posting error to the caller.
- Never wait for queue capacity while holding the lock.
- No decoder/VFS work, notification wait, or teardown wait may occur while
  holding the lock.

Implementation verification:
- Confirm the existing ma_spinlock zero-initialization contract and add the
  field consistently with the stream's MA_ZERO_OBJECT initialization.
- All job-producing call sites must be audited so none bypasses the helper.
- The field changes sizeof(ma_resource_manager_data_stream); document the
  source/ABI rebuild implication and rebuild all consumers using this header.

2. WORKER ORDERING: WAIT FOR TURN, DO NOT RE-POST
-------------------------------------------------
Current problem:
- The load/page/seek/free handlers re-post an out-of-order job.
- Re-posting needs another queue slot and can fail when the queue is saturated.
- Losing that retry can permanently strand executionPointer behind the missing
  ticket.

Proposed behavior:
- Preserve FIFO queue insertion order for jobs belonging to the same stream by
  serializing their submission and ticket reservation with the per-stream lock.
- Once a worker has dequeued a stream job, if its order is later than
  executionPointer, it waits/yields until the earlier accepted stream job
  advances executionPointer.
- Remove the out-of-order re-post operation from stream job handlers.
- Each accepted load/page/seek job advances executionPointer exactly once,
  including its terminal-error and cancellation paths.

Correctness argument to validate:
- The Resource Manager job queue is FIFO.
- Per-stream serialization makes ticket order agree with the enqueue order for
  that stream, including when unrelated streams enqueue jobs between them.
- If a worker has dequeued a later FIFO job for a stream, every earlier accepted
  job for that stream has already been dequeued and is either executing on a
  worker or has completed.
- Therefore the later worker can wait for the earlier worker to advance the
  pointer without requiring another queue slot.
- The no-threading path processes the FIFO queue serially and should encounter
  the expected order directly.

Known trade-off:
- With multiple job workers, a worker may be occupied waiting for an earlier
  job of the same stream. This avoids loss/requeue failure but may cause
  temporary worker head-of-line blocking.
- Test with multiple workers, slow/fault-injected earlier jobs, and unrelated
  streams. If measurements show unacceptable worker starvation, reconsider a
  deferred per-stream scheduler rather than reintroducing fallible re-posting.

Do not implement an unbounded spin without first proving the FIFO/ticket
invariant. An order mismatch must be investigated as a broken invariant, not
silently retried by posting again.

3. PAGE-REFILL BACKPRESSURE
---------------------------
The read path must not lose already-consumed frames or replay them when the job
queue is full.

Proposed bounded behavior:
- When unmap reaches the end of the current page, advance the absolute cursor
  for the frames already consumed.
- Represent an unsubmitted page transition with the current page's relative
  cursor at the page-size boundary; do not reserve an execution order if the
  refill job was not accepted.
- On the next map/read attempt, detect this boundary state and retry scheduling
  the refill.
- Only after successful job submission should the code invalidate the old
  page, switch currentPageIndex, and reset relativeCursor for the next page.
- If the queue is still full, return MA_BUSY with the already-consumed frame
  count preserved. Do not replay those frames and do not publish a nonexistent
  job.
- The pending boundary state must be cancelled/cleared safely by a successful
  seek or teardown.
- If the decoder is already at end, do not schedule unnecessary refill work;
  move to the already-prepared next page/end state according to the two-page
  buffer invariant.

Important validation:
- Confirm that map always clamps a read to the current page, so a boundary
  sentinel cannot represent more than one page transition.
- Confirm behavior for a full page at exact EOF and for a partial final page.
- Test repeated queue-full retries and prove that cursor values are monotonic
  and audio frames are neither duplicated nor skipped.

4. RUNTIME SEEK TRANSACTION AND COMPLETION OWNERSHIP
----------------------------------------------------
Submission:
- Perform seek state changes under the per-stream submission lock.
- Increment seekCounter before making the accepted seek visible to readers.
- Preserve the previous absolute cursor.
- Reserve the execution order and post the seek job.
- If posting fails, roll back executionCounter, seekCounter, and the absolute
  cursor before releasing the lock. Do not leave a seek pending without a job.
- If posting succeeds, readers remain MA_BUSY while seekCounter is nonzero.

Execution:
- The seek job owns exactly one completion token after successful submission.
- Check ma_decoder_seek_to_pcm_frame() and do not refill pages after a failed
  seek.
- Reset relativeCursor/currentPageIndex/page-valid state in the ordered worker
  path, after preceding stream jobs have completed.
- Decrement seekCounter from one common completion path on success,
  decoder-seek failure, invalid stream state, and any other terminal path.
- Every accepted seek must release exactly one token. A failed queue post must
  release the API-side increment because no worker owns that token.

Multiple seeks:
- Preserve FIFO order for accepted seeks. If several are accepted, each job
  owns one seekCounter token and each completion releases one token.
- Do not silently collapse seeks unless a separately documented latest-wins
  semantic is designed and tested.

5. PAGE-FILL ERROR PROPAGATION
------------------------------
Proposed result policy:
- MA_AT_END is a normal terminal-read condition. Any frames returned with
  MA_AT_END may be published as a valid final-page prefix; set the decoder-at-end
  state and retain the exact frame count.
- A short successful read should only be interpreted as EOF if the
  ma_data_source/decoder read contract confirms that interpretation. Verify
  this against the exact upstream implementation before coding.
- Any other non-success result is a decoder/VFS failure, not EOF.
- On a non-EOF error, do not mark the failed page valid. Set a stable terminal
  stream error and propagate the result out of fill_page, fill_pages, and the
  page job handler.
- The initial load path must also observe errors when filling its initial pages.
- Stop filling later pages after a terminal non-EOF error.
- Do not expose a partially read page after a non-EOF error unless a separate
  deferred-error design is specified. The initial implementation should prefer
  deterministic terminal failure over silently publishing ambiguous data.

Tests:
- MA_AT_END with zero frames.
- MA_AT_END with a nonzero partial final page.
- MA_SUCCESS with a short count, according to the verified read contract.
- Non-EOF error with zero frames.
- Non-EOF error after a nonzero partial count.
- Error while filling the first and second initial pages.
- Runtime refill error after playback has consumed the preceding page.

6. INITIALIZATION ROLLBACK
--------------------------
Proposed sequence:
1. Validate pDataStream, pConfig, pResourceManager, and the selected path
   before initializing the embedded ma_data_source.
2. Zero the output object only after the required input validation.
3. Initialize the data-source base and track that stage as successful.
4. Copy the selected file path and track ownership.
5. Initialize any required inline wait notification and check its result.
6. Acquire pipeline fences only after every preceding fallible setup stage has
   succeeded.
7. Submit the load job through the ordered submission helper.
8. On any pre-acceptance failure, run one reverse-order rollback:
   release acquired fences, uninitialize an initialized notification, free the
   copied path, uninitialize the initialized data-source base, and restore a
   documented zero/uninitialized state.
9. Never wait on a notification whose initialization failed and never wait
   for a load job that was not accepted.

Synchronous/wait-init behavior:
- The wait path must use a completion predicate, not merely the return value
  from a queue poll.
- MA_NO_DATA_AVAILABLE or MA_CANCELLED is not proof that the target load job
  completed.
- In no-threading mode, keep processing until the target notification is
  signalled; if the queue is empty while the accepted job is still outstanding,
  report an invariant/error condition rather than returning success.
- After an accepted load job completes with an initialization error, wait until
  its final executionPointer update has retired before cleaning the failed
  object and returning the original load error.
- For asynchronous initialization, a later load failure leaves an initialized
  errored stream that the caller must uninitialize normally.

7. TEARDOWN: CLOSE SUBMISSION, DRAIN, THEN CLEAN UP
--------------------------------------------------
Preferred design:
- Do not enqueue a FREE_DATA_STREAM job from uninit.
- Acquire the per-stream submission lock, transition the stream to
  MA_UNAVAILABLE, clear unsubmitted pending page-transition state, then release
  the lock. Any producer that posted before this transition is included in
  executionCounter; later producers must reject the unavailable stream.
- Wait until executionPointer equals executionCounter. No free job or local
  notification is required.
- In threaded mode, wait/yield while accepted stream jobs finish.
- In no-threading mode, process queued jobs until the counters match. If the
  queue reports empty while the counters differ, do not report success or free
  memory; return an explicit invariant/error status.
- Only after all accepted jobs have retired, uninitialize the decoder if it is
  initialized, free the page buffer if allocated, and uninitialize the embedded
  data source.
- The caller-side wait must not hold the submission lock.
- The free-job handler may be retained for internal compatibility, but no
  normal stream teardown path should depend on submitting it.

Reasons:
- Removes the ignored notification-init and free-job-post results.
- Avoids waiting for an event that no accepted job can signal.
- Avoids consuming another queue slot just to tear down an object.
- Guarantees cleanup happens only after the last accepted stream job has
  stopped referencing the object, provided every job completion path advances
  executionPointer exactly once.

Preconditions to verify:
- uninit is not called from a Resource Manager worker while that same worker is
  responsible for completing an outstanding job on this stream.
- No caller may remove and indefinitely hold an earlier stream job outside the
  FIFO processing path while concurrently destroying the stream.
- The no-threading pump must distinguish a signalled/retired target from an
  empty queue.

8. INITIAL LOAD AND RUNTIME SEEK ERROR HANDLING
-----------------------------------------------
- Check the initial decoder seek result before filling the first pages.
- Check the runtime decoder seek result before refilling pages.
- A decoder seek failure becomes the stream's terminal result; do not publish
  pages from an unknown decoder position.
- A failed initial seek or initial page fill must be returned to a synchronous
  initializer, which then performs complete teardown before returning failure.
- An asynchronous initializer returns after job acceptance; if its load later
  fails, the stream remains an errored initialized object until uninit.

9. IMPLEMENTATION ORDER
-----------------------
1. Verify the ma_spinlock type/zero-init contract, stream struct location, and
   all stream job submission call sites.
2. Implement the per-stream ordered submission helper and use it for load,
   page, and seek jobs.
3. Replace out-of-order re-posting with a verified wait-for-turn mechanism.
4. Implement page-boundary backpressure and retry without frame replay.
5. Make seek submission rollback-safe and balance seekCounter in one finalizer.
6. Propagate fill-page and decoder-seek errors.
7. Refactor init_ex rollback and its wait-init completion predicate.
8. Refactor uninit to close submissions, drain accepted jobs, and clean up.
9. Add focused regression tests and run the complete compile/sanitizer matrix.

10. REQUIRED TEST MATRIX
------------------------
A. Ordered submission:
- Concurrent producers posting page/seek work to one stream.
- Force the queue to fill between ticket reservation and post.
- Verify failed posts leave executionCounter unchanged after rollback.
- Verify every accepted ticket appears exactly once and executionPointer reaches
  executionCounter.
- Verify no handler calls ma_resource_manager_post_job() to re-post itself.
- Exercise jobThreadCount values 1, 2, and 4.
- Exercise MA_NO_THREADING.
- Exercise MA_USE_EXPERIMENTAL_LOCK_FREE_JOB_QUEUE if that configuration is
  supported by the branch.

B. Page backpressure:
- Fill the Resource Manager queue to capacity before a page boundary.
- Verify the consumed cursor advances exactly once and remains monotonic.
- Verify repeated MA_BUSY results do not repeat or skip audio frames.
- Release queue capacity and verify the pending boundary schedules one refill.
- Verify a second page cannot overtake the first pending refill.
- Verify seek and uninit correctly supersede/cancel an unsubmitted boundary.

C. Seek:
- Queue full at runtime seek submission.
- Initial decoder seek callback fails.
- Runtime decoder seek callback fails.
- Seek job reaches terminal invalid-state path.
- Several accepted seeks, including out-of-order worker start, all release their
  seekCounter ownership exactly once.

D. Fill:
- EOF/partial EOF and the verified short-read contract.
- Non-EOF decoder/VFS error with zero and nonzero frame counts.
- Error in first and second initial page fills.
- Runtime page refill failure.
- Failed pages never become valid.

E. Init/uninit:
- Invalid Resource Manager/path before base initialization.
- Path allocation failure.
- Notification initialization failure.
- Initial load queue-post failure.
- Decoder initialization, initial seek, and initial page-fill failures.
- Teardown while load/page/seek jobs are accepted and outstanding.
- Threaded teardown with multiple workers.
- No-threading teardown with queued work and with an empty queue.
- Exactly-once decoder, page-buffer, and data-source cleanup.

F. Existing Patch 0021 regression:
- Keep the existing 24-check page-geometry/page-buffer/decoder-cleanup suite.
- Do not regress its default and MA_NO_STDINT configurations.
- Retain the previously documented limitation that this helper suite alone
  does not prove production VFS streaming or native device playback.

11. OPEN DESIGN RISKS — MUST RESOLVE BEFORE IMPLEMENTATION
----------------------------------------------------------
- Verify exact FIFO dequeue guarantees in both the normal and experimental
  lock-free queue configurations.
- Verify ma_spinlock's initialization semantics and whether adding it changes
  public structure ABI expectations.
- Measure/assess worker head-of-line blocking when later jobs wait for earlier
  jobs from the same stream.
- Verify ma_data_source_read_pcm_frames semantics for MA_SUCCESS with a short
  frame count before finalizing the EOF policy.
- Verify that no supported Resource Manager usage calls stream uninit from a
  worker in a way that would wait on itself.
- Verify no-threading teardown pumping behavior in the presence of quit jobs
  and externally managed job consumers.
- Decide the exact return value for a queue-full page boundary (proposed MA_BUSY)
  and confirm callers correctly handle partial frames with MA_BUSY.
- Review public documentation/comments for the new MA_BUSY and uninit behavior.

DECISION
--------
- Preferred candidate: per-stream serialized ticket reservation/submission,
  no out-of-order re-post, page-boundary backpressure, explicit seek/fill error
  propagation, full init rollback, and close-drain-cleanup teardown.
- No cancellation/tombstone queue is proposed in this first design.
- This is still a design proposal. No source patch or tests have been created.
- Implementation must stop and revisit the design if FIFO guarantees or the
  worker wait-for-turn proof fail during source verification or deterministic
  tests.

======================================================================
END OF CORE-DESIGN-028
======================================================================


======================================================================
CORE-DESIGN-028A — FIFO, SPINLOCK, AND WORKER-ORDER VERIFICATION
======================================================================

Date: 2026-12-31
Status: SOURCE-VERIFIED DESIGN ADDENDUM — NO IMPLEMENTATION
Baseline:
- Immutable upstream: miniaudio v0.11.26
- Header blob:
  b8f61372d97c88b54b97227a5d1d60902726b8e4
- Branch: reconcile/fixed-v17-s1-s45
- Main design: CORE-DESIGN-028

1. SPINLOCK TYPE AND INITIAL STATE — VERIFIED
---------------------------------------------
Upstream declaration:
- ma_spinlock is typedef ma_uint32.
- The source comment says spinlocks are 32-bit for compatibility reasons.
- There is no separate ma_spinlock_init() API.

Lock implementation:
- ma_spinlock_lock_ex() obtains the lock with an atomic exchange of value 1,
  using acquire ordering, and succeeds only when the previous value was 0.
- When already locked, the yielding variant calls ma_yield() while waiting.
- ma_spinlock_unlock() stores 0 with release ordering.

Initialization evidence:
- ma_job_queue_init_preallocated() starts with MA_ZERO_OBJECT(pQueue).
- ma_job_queue contains a plain ma_spinlock lock field when
  MA_USE_EXPERIMENTAL_LOCK_FREE_JOB_QUEUE is not defined.
- The queue does not explicitly initialize this lock after zeroing the object.
- ma_resource_manager_data_stream_init_ex() also zeroes pDataStream before
  initializing the embedded data source.

Conclusion:
- A per-stream plain ma_spinlock can follow the library's existing zero-init
  pattern, provided it is guaranteed to be zeroed before the object is exposed
  to any concurrent caller.
- The lock field should be unconditional with respect to MA_NO_THREADING and
  MA_USE_EXPERIMENTAL_LOCK_FREE_JOB_QUEUE so the stream structure layout does
  not vary with those build options.
- Use the yielding ma_spinlock_lock() variant in the ordinary submission path.
- The lock must only cover short state/ticket/queue-publication work. Never hold
  it during decoder/VFS work, notification waiting, job completion waiting, or
  teardown draining.
- Check the return values from lock/unlock defensively, even though a non-NULL
  embedded lock address should make MA_INVALID_ARGS impossible.

ABI consequence:
- ma_resource_manager_data_stream is a public concrete struct in the header.
  Adding a field changes sizeof and member offsets. Consumers must be rebuilt
  against the same header revision and compile-time configuration.
- Do not claim binary compatibility with applications built against the
  previous struct definition.

2. DEFAULT JOB QUEUE FIFO — VERIFIED
------------------------------------
Queue structure and initialization:
- The default ma_job_queue struct contains a ma_spinlock lock member.
- Queue initialization zeroes the queue object.
- The experimental lock-free build removes the queue lock member and omits
  the corresponding lock/unlock calls.

Default posting:
- ma_job_queue_post() first allocates a slot. Slot-allocation failure returns
  before the job is linked into the queue.
- It writes the job into the allocated slot.
- It then locks pQueue->lock, appends the new slot to the linked-list tail,
  updates tail, and unlocks the queue lock.
- For normal threaded mode, the semaphore is released after the job has been
  linked and the queue lock released.
- No error return is produced after successful linking in the normal post path.

Default retrieval:
- ma_job_queue_next() waits on the semaphore when configured for blocking mode.
- It then locks the same queue lock, reads head->next, copies that job, advances
  head, and unlocks.
- In non-blocking mode the same linked-list removal is performed without the
  semaphore wait, but still under the queue lock in the default build.
- Therefore append order and removal order are FIFO in the default locked queue.

Required implication for Patch 0028:
- Serialize each stream's ticket reservation and call to
  ma_resource_manager_post_job() under one per-stream submission lock.
- The per-stream lock must remain held through the complete post call, not just
  around executionCounter increment.
- This guarantees that the order assigned to two jobs for the same stream is
  the same as their successful queue insertion order.
- Queue-full/slot-allocation failure happens before linking. While the
  per-stream lock excludes another same-stream reservation, the most recent
  executionCounter reservation can be rolled back safely before unlocking.
- No generic fetch_sub rollback is permitted outside this serialized critical
  section.

3. EXPERIMENTAL LOCK-FREE QUEUE — EXPLICITLY BLOCKED
----------------------------------------------------
When MA_USE_EXPERIMENTAL_LOCK_FREE_JOB_QUEUE is defined:
- The queue lock field and queue lock/unlock calls are compiled out.
- ma_job_queue_next() contains an upstream source comment explicitly identifying
  a bug when multiple threads execute the dequeue section concurrently: one
  thread may free a head slot while another thread is still using it.
- This is a known source-level limitation, not a hypothetical concern.

Patch 0028 support decision:
- The initial Patch 0028 correctness claim and required multi-worker test
  matrix apply to the default locked queue.
- Do not claim correctness for multiple concurrent consumers using the
  experimental lock-free queue.
- A one-consumer experimental configuration may be examined separately, but
  it is not a substitute for fixing and testing the multi-consumer queue issue.
- Any future enablement must have its own deterministic stress tests, memory
  safety checks, and queue-specific acceptance criteria.

4. WAIT-FOR-TURN PROOF — VALID WITH EXPLICIT PRECONDITIONS
---------------------------------------------------------
For the default locked FIFO queue, the intended ordering is:

1. A producer acquires the stream submission lock.
2. It reserves execution order N.
3. It posts job N; successful queue insertion completes before the producer
   releases the stream submission lock.
4. A later same-stream producer cannot reserve N+1 until the first post has
   completed. Thus job N is linked before job N+1.
5. The FIFO queue cannot return N+1 before N has already been dequeued.
6. With the built-in worker loop, a worker calls ma_job_process() immediately
   after dequeuing a job. Therefore, if another worker has dequeued N+1 while
   executionPointer still equals N, job N has already been assigned to another
   worker and is either executing or has completed its final pointer advance.
7. Job N+1 may wait/yield until executionPointer becomes N, then process.
   It must not re-post itself or consume another queue slot.

Worker-count cases:
- One worker: same-stream jobs are naturally processed in FIFO order; an
  out-of-order wait should never occur.
- Two workers: the first worker can execute N while the second waits on N+1.
- Four workers: the earliest job is already assigned to a worker before later
  same-stream jobs are dequeued; at most the other workers can be waiting on
  later tickets for that stream.
- The proof depends on every accepted earlier job reaching exactly one terminal
  path that advances executionPointer exactly once.

Required preconditions:
- Per-stream ticket reservation and queue insertion are serialized together.
- Every stream job producer uses this one protocol.
- A successful queue post means the job was actually linked.
- Worker consumers do not remove an earlier job and then indefinitely park it
  without processing it.
- No job handler waits while holding the stream submission lock.
- No handler re-posts an out-of-order stream job.
- Every accepted job advances executionPointer exactly once on success, error,
  and cancellation, except a separately specified final-destruction mechanism.

Head-of-line risk:
- A later job occupies a worker while waiting for its predecessor.
- If a predecessor is slow, workers assigned to later jobs can be unavailable
  for unrelated Resource Manager work.
- This does not violate ordering correctness, but it may reduce throughput.
- Test with jobThreadCount 1, 2, and 4, slow decoder/VFS callbacks, and
  interleaved work from unrelated streams.
- Record throughput and maximum wait duration; do not assume this scheme is
  performance-neutral.

No-threading / single-consumer behavior:
- In no-threading mode, queue processing is serial. Given FIFO insertion and
  serialized ticket assignment, an order mismatch is impossible under the
  intended protocol.
- Do not spin indefinitely inside a synchronously processed job if this
  invariant is violated. Treat mismatch as an invariant failure and return a
  visible error without claiming successful completion or freeing an object
  whose earlier jobs may still reference it.
- Exact error-state and recovery behavior for this impossible-state branch must
  be specified in implementation review; it must not hang the no-threading
  caller.

External job consumers:
- The public next_job/process_job workflow must be examined in implementation
  review. A consumer must not dequeue an earlier stream job and hold it
  indefinitely while allowing later stream jobs to be processed.
- If externally managed consumers can reorder or defer jobs, the wait-for-turn
  proof requires an explicit contract or a different scheduler.

5. IMPORTANT REFINEMENT: LOCK THE WHOLE SUBMISSION TRANSACTION
--------------------------------------------------------------
The lock must not be hidden only inside a helper that reserves and posts, if
the caller mutates stream state before invoking that helper.

For page and seek operations, the transaction is:
- acquire submission lock;
- re-check lifecycle/result state;
- snapshot any state that must be restored on failure;
- publish the minimal in-progress state needed to block readers;
- reserve the order and attempt queue insertion through a locked internal
  helper;
- on failure, roll back the ticket and the caller's state snapshot before
  unlocking;
- on success, retain the state and unlock.

Use a low-level post-job-locked helper whose precondition is that the caller
already holds the stream lock, or an equivalent transaction abstraction.
Do not acquire the same non-recursive spinlock twice.

For seek, the state snapshot includes at least absolute cursor, relative cursor,
current page index, page-valid flags, decoder-at-end state, and seekCounter
ownership. For page refill, the pending page-boundary state must be explicit
and must not be confused with a successfully submitted refill.

6. TEARDOWN AND PUBLIC-API CONCURRENCY CONTRACT
-----------------------------------------------
The submission lock can serialize job submission, but by itself it does not
protect an API call that has begun reading/mapping the stream and has not yet
entered the submission critical section.

Initial implementation precondition:
- The caller must stop playback and quiesce public read/map/seek operations
  before calling stream uninit.
- Uninit closes future submissions under the lock, drains all accepted jobs,
  then releases stream resources.
- Do not claim that arbitrary concurrent public API calls and uninit are safe
  unless a separate in-flight public-operation reference protocol is added and
  tested.

7. REQUIRED TEST MATRIX UPDATE
------------------------------
Supported initial queue configuration:
- Default locked queue, jobThreadCount = 1, 2, and 4.
- Default locked queue in MA_NO_THREADING builds.
- Default locked queue in runtime MA_RESOURCE_MANAGER_FLAG_NO_THREADING mode.
- Interleaved stream A/B producers and deliberately slow earlier stream jobs.
- Queue-full failure between ticket preparation and insertion.
- Prove failed post rolls back ticket and state before another same-stream
  producer proceeds.
- Prove every accepted order advances exactly once and final pointer equals
  counter after drain.
- Prove no stream handler re-posts an out-of-order job.

Separately blocked:
- Multiple concurrent consumers with MA_USE_EXPERIMENTAL_LOCK_FREE_JOB_QUEUE.
- This mode remains unsupported for Patch 0028 acceptance until the upstream
  queue race/slot-reclamation defect is independently resolved.

8. DESIGN DECISION UPDATE
-------------------------
- The zero-initialized ma_spinlock mechanism is source-verified and suitable
  for a per-stream short critical section.
- Default ma_job_queue FIFO is source-verified when the queue lock is enabled.
- Same-stream ticket order can be coupled to FIFO insertion by holding the
  per-stream lock over reservation and the complete successful post call.
- Wait-for-turn is logically sound for built-in workers under the listed
  preconditions, but carries measurable head-of-line blocking risk.
- The experimental lock-free multi-consumer queue is excluded from the initial
  Patch 0028 support claim.
- The no-threading mismatch path must fail visibly rather than wait forever.
- Public stream operations must be quiesced before uninit in the initial
  design; arbitrary concurrent API teardown is not claimed safe.
- No code or tests have been implemented in this review.

======================================================================
END OF CORE-DESIGN-028A
======================================================================
