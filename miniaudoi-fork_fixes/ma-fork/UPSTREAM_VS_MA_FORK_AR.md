# الفرق بين miniaudio الأصلي و ma-fork — دليل عربي

**المستودع:** mrkalthenroyman/Librarys-Sources-Code  
**الفرع:** reconcile/fixed-v17-s1-s45  
**الإصدار المرجعي:** miniaudio v0.11.26  
**آخر نطاق Patch مكتمل:** 0001–0027

---

## 1. الخلاصة أولاً

لدينا ثلاث طبقات يجب عدم الخلط بينها:

1. **الأصل الرسمي:** ملف miniaudio v0.11.26 الذي نحتفظ به دون تعديل.
2. **سلسلة التصحيحات ma-fork:** 27 ملف Patch منفصلاً، تطبق بالترتيب على الأصل.
3. **الملف الناتج:** build/miniaudio.h، وهو نسخة مولّدة من الأصل بعد تطبيق Patch 0001–0027.

إذن النسخة التي نعتمدها في البناء والاختبارات ليست نسخة يدوية نعدّلها مباشرة؛ بل نعيد إنتاجها في كل مرة من أصل ثابت + Patch stack. هذا يجعلنا قادرين على معرفة مصدر كل تغيير، ومراجعته، وإعادة تطبيقه عند تحديث upstream.

**قاعدة المشروع:** لا تعدّل upstream/miniaudio.h ولا تعدّل build/miniaudio.h يدوياً. غيّر Patch المناسبة، ثم أعد توليد الملف واختبره.

---

## 2. ما الملفات التي تمثل كل طبقة؟

| الدور | المسار | الحالة |
|---|---|---|
| نسخة miniaudio الأصلية المرفوعة في المستودع | Miniaudio Library- Source Code/miniaudio.h | مرجع أصلي |
| النسخة المثبتة داخل ma-fork | miniaudoi-fork_fixes/ma-fork/upstream/miniaudio.h | نسخة مطابقة للأصل ومحمية ببصمة |
| ملفات التعديلات | miniaudoi-fork_fixes/ma-fork/patches/0001...0027 | مصدر التغييرات المعتمد |
| أداة إعادة بناء النسخة المطورة | miniaudoi-fork_fixes/ma-fork/tools/apply-patches.sh | تطبق Patch بالترتيب |
| النسخة المطورة الناتجة | miniaudoi-fork_fixes/ma-fork/build/miniaudio.h | ملف مولّد، لا يحرر يدوياً |
| الاختبارات | miniaudoi-fork_fixes/ma-fork/tests/ | اختبارات الانحدار والحدود والتزامن |
| الإضافات المنفصلة | miniaudoi-fork_fixes/ma-fork/src/ و ext/ | وظائف إضافية فوق واجهة miniaudio العامة |
| نسخة مجمعة قديمة في جذر مجلد الإصلاحات | miniaudoi-fork_fixes/miniaudio.h | لقطة مدمجة منفصلة؛ ليست مدخل بناء ma-fork الحالي |
| Patch مجمّع قديم | miniaudoi-fork_fixes/miniaudio-0.11.26-fixes.patch | أثر سابق؛ لا يحل محل سلسلة 0001–0027 |

### بصمات النسخ المرجعية

| الملف | الحجم المسجل | Git blob SHA |
|---|---:|---|
| upstream الأصلي | 4,161,918 بايت | b8f61372d97c88b54b97227a5d1d60902726b8e4 |
| upstream/miniaudio.h داخل ma-fork | 4,161,918 بايت | b8f61372d97c88b54b97227a5d1d60902726b8e4 |
| اللقطة المجمعة في مجلد الإصلاحات | 4,180,756 بايت | 8b6d62924593044b343b24016e3685905cc24487 |

بصمة SHA-256 الموثقة لملف upstream:
6b376c7fbb1352ba1e0e432ab66069b335ea9405e45cb6c30b97ef0f3c9c3e0e

النسختان الأوليان متطابقتان وفق Git blob SHA، كما أن ملف UPSTREAM يثبت الإصدار 0.11.26 ومصدره. أما اللقطة المجمعة في الجذر فهي ملف مختلف عن الأصل، وتحمل أرقام الإصدار 0.11.26 أيضاً؛ لكنها ليست الملف الذي يعيد نظام ma-fork توليده. لذلك لا نستخدمها كمرجع للحكم على ناتج Patch stack الحالي قبل إجراء مقارنة مستقلة لها.

### كيف ينتج ma-fork الملف المطور؟

tools/apply-patches.sh ينفذ هذه الخطوات:

1. يتحقق من SHA-256 للأصل مقابل upstream/SHA256SUMS.
2. ينسخ الأصل إلى build/miniaudio.h.
3. يطبق جميع ملفات patches/*.patch بترتيب أرقامها.
4. ينسخ ملف التنفيذ src/miniaudio.c إلى مجلد البناء.

الناتج هو:
upstream/miniaudio.h + Patch 0001 + Patch 0002 + ... + Patch 0027

ولا تدمج src/ وext/ تلقائياً داخل header؛ هذه طبقة إضافات منفصلة تُبنى وفق أهداف Makefile.

---

## 3. ماذا تغيّر في المكتبة؟ — خريطة Patch 0001 إلى 0027

التصحيحات ليست إعادة كتابة كاملة لمحرك الصوت. معظمها إصلاحات لصحة الحسابات، وحماية الذاكرة، وحدود الأحجام، وسلامة التهيئة والتنظيف، والتعامل مع backends. كما توجد تحسينات محددة في دقة resampler وسلوك الصوت والتنبيهات.

### المجموعة A — إصلاحات upstream والسلوك الصوتي (0001–0007)

| Patch | المشكلة والتغيير | المعنى العملي |
|---|---|---|
| **0001** upstream dev fixes | نقل إصلاحات منتقاة لم تكن موجودة في v0.11.26: مشكلات WASAPI reroute/leaks/NULL client، الحفاظ على AAudio performance profile عند reroute، سباقات ترتيب وظائف Resource Manager، تسريب VFS decoder handle، تسريب عند فشل تهيئة Engine، إعادة ضبط resampler عند seek، وتقوية dr_wav/dr_flac/dr_mp3، وكبح أخطاء JACK غير المفيدة. | يجمع مجموعة إصلاحات من upstream dev بدلاً من ترك العيوب المعروفة في الإصدار المرجعي. بعض مسارات WASAPI/AAudio/JACK لم تحصل على اختبار جهاز أصلي في CI. |
| **0002** FLAC arithmetic | يحول حساب LPC prediction بعرض 32-bit إلى حساب unsigned مضبوط لتجنب signed overflow غير معرّف عند التعامل مع بيانات FLAC تالفة. | يجعل التعامل مع الملفات المشوهة أكثر أماناً. توثيق fuzzing سجل انتقالاً من 87–114 فشلاً لكل 700 ملف معدل إلى صفر من 4200. |
| **0003** Linux semaphore | يستخدم sem_t على Linux بدلاً من semaphore مبني على mutex/condition-variable في المسار الذي يحتاجه audio thread. | يقلل دخول قفل user-space عند نشر/انتظار مهام الصوت المتدفق. لا يعني أن كل مسارات Resource Manager أصبحت real-time safe. |
| **0004** resampler precision | يرفع دقة مقام ma_resampler_set_rate_ratio من 1000 إلى 1,000,000، ويضيف حراسة لتحويل float إلى unsigned عند النسب الضخمة. | يمنع quantization خشناً في pitch/doppler ويمنع undefined behavior عند النسب الخارجة عن النطاق. |
| **0005** custom backend notifications | يضيف واجهات عامة للإبلاغ عن started/stopped/rerouted/interruption began/interruption ended من custom backend. | يستطيع backend مخصص إبلاغ التطبيق بانقطاع أو إعادة ضبط الجهاز أو مقاطعة النظام. هذه إضافة API عامة يجب أخذها بالحسبان عند مراجعة التوافق. |
| **0006** duplex silence | يملأ الجزء الذي لم ينتج صوتاً بالصمت عند عدم بدء الجهاز أو حدوث capture underrun، بدلاً من ترك buffer قديم أو غير مهيأ. | يمنع إرسال عينات قديمة/غير مهيأة إلى السماعات. |
| **0007** float-to-integer conversion | يجعل NaN يتحول إلى صفر، ويصحح قص/clip مسار SSE2 f32→s16 قبل التحجيم. | يمنع تحول عينات كبيرة موجبة أو NaN إلى -32768 وما قد ينتج عنه من click شديد. مسار NEON لم يتغير في هذا Patch. |

### المجموعة B — حسابات PCM والذاكرة الأساسية (0008–0011)

| Patch | المشكلة والتغيير | المعنى العملي |
|---|---|---|
| **0008** SIZE_MAX | يحافظ على fallback كامل بعرض 64-bit عندما لا يتوفر SIZE_MAX، ويستخدم MA_SIZE_MAX_IS_64BIT في شروط preprocessor بدلاً من مقارنة macro typed. | يحافظ على الحساب الصحيح في compilers/targets التي لا توفر SIZE_MAX بالطريقة المعتادة. |
| **0009** PCM Ring Buffer | يتحقق من تحويل PCM frames إلى bytes في واجهات acquire/commit/seek الست لـ ma_pcm_rb_*، ويحتفظ بحواجز overflow في generic ring buffer. | يمنع overflow أو قبول ranges أكبر من الحجم القابل للتمثيل أو سعة الـ ring buffer. |
| **0010** BPF / dynamic channels / delay | يوسّع حساب bytes-per-frame قبل narrowing، يتحقق من ma_format، يحافظ على dynamic channel counts، ويفحص حسابات تخصيص ma_delay والفهرسة. | يمنع فقدان البتات عند القنوات الكبيرة أو BPF أكبر من UINT32_MAX ويمنع أخطاء حجم تخصيص التأخير. |
| **0011** PCM frame ranges | يوسّع bytes-per-frame إلى ma_uint64 ويحرس ranges الخاصة بتحويل frame count إلى byte count في helpers الأساسية. | يحمي الحسابات التي تتجاوز 32-bit ويمنع pointer/size range غير صالح. هذا Patch يستدعي مراجعة توافق الواجهات التي تغيّر عرض نوعها. |

### المجموعة C — حراسة Audio Backends وذاكرة الجهاز (0012–0020)

| Patch | النطاق | ما أصلحه |
|---|---|---|
| **0012** DirectSound / WinMM | Windows backends | أحجام DirectSound DWORD، silent padding، أحجام heap والـ WAVEHDR وفترات WinMM وإزاحات المؤشرات. |
| **0013** PulseAudio / JACK | Linux/Unix backends | حدود PulseAudio buffer attributes، bytes-per-frame، وأحجام intermediary buffers ومصفوفات منافذ JACK. |
| **0014** CoreAudio / sndio | Apple وBSD | تخطيط AudioBufferList متغير الطول، حد UInt32 لكل AudioBuffer، ومدى bytes لعمليات sndio. |
| **0015** audio(4) | NetBSD/OpenBSD | حساب period sizes، وقراءة/كتابة POSIX ضمن حدود ssize_t وSSIZE_MAX وتحويل bytes إلى frames. |
| **0016** OSS | BSD/Unix | حدود fragment requests، طلب SETFRAGMENT مباشرة بعد open، الاستعلام عن buffer geometry الفعلي، وحراسة أحجام read/write. |
| **0017** OpenSL ES | Android backend | حدود Enqueue لكل فترة SLuint32، إجمالي frames/bytes، وإزاحات الفترات في capture/playback/init/start. |
| **0018** Device caches | ALSA / device cache / WebAudio buffers | حراسة أحجام poll-descriptor arrays وinput caches وintermediary buffers الثابتة وWebAudio Worklet/ScriptProcessor. |
| **0019** Device enumeration | تعداد الأجهزة والذاكرة | يمنع تجاوز combined device counts وgrowth capacity، ويحافظ على أول خطأ callback/allocation، ويجعل توسعة المصفوفة أكثر أماناً. |
| **0020** CoreAudio global tracker | إدارة أجهزة CoreAudio العامة | تخطيط السعة والحجم، reserve transaction آمن مع فشل التخصيص، توحيد allocator، نشر أخطاء التسجيل، وتنظيف التهيئة الجزئية وduplex. |

هذه المجموعة لا تعني أننا شغّلنا كل backend على جهازه. الاختبارات المركزة تستدعي helpers داخلية وتختبر الحدود، بينما بعض backends لم تُختبر مع جهاز صوت أصلي. سجلات الاختبار في README تذكر حدود كل تحقق بدقة.

### المجموعة D — Resource Manager وDecoder وNode Graph وEngine (0021–0027)

| Patch | النطاق | المشكلة والتغيير |
|---|---|---|
| **0021** Resource Manager stream page buffers | يتحقق من مدة الصفحة وعدد frames وحجم صفحتي streaming بحسابات واسعة ومتحققة؛ يوسع حساب page offset؛ ولا ينشر decoder كملكية جاهزة قبل نجاح تخصيص page buffers؛ ويضمن تنظيف decoder مرة واحدة عند فشل length/size/allocation. |
| **0022** full decoder growth | يضمن سلامة تضاعف سعة full-decode، وأحجام capacity/offset، وتنظيف decoder عند فشل التخصيص/القراءة، ويميز MA_AT_END عن أخطاء القراءة الأخرى. |
| **0023** Resource Manager decoded buffers | يحرس أحجام PCM/page المخصصة للبيانات المفكوكة بالكامل، geometry مدة الصفحة، تنظيف decoder عند فشل length query، ويحافظ على partial final pages وينظف الملكية الجزئية. |
| **0024** Node Graph cache/stack | يضيف checked arithmetic لأحجام processing cache وpremix stack وstack alignment/offset وnode heap layout، ويتحقق من bus channel counts قبل تخزينها في uint8. لا يغير public structure layout وفق سجل Patch. |
| **0025** Engine/Sound time | يمنع overflow في تحويل milliseconds↔PCM frames وseconds↔frames، ويحرس gain-smoothing narrowing وإضافة fade length إلى current time، ويمنع تحديث state جزئياً عند المدخلات غير الصالحة. |
| **0026** Node Graph clocks | يحرس global time وlocal time من التفاف uint64؛ يقص القراءة إلى المجال القابل للتمثيل، ويستخدم saturating compare-exchange لتقدم local clock. |
| **0027** Fader cursor | يحمي INT64_MIN في negative preroll، ويقيد fade offsets الموجبة والسالبة قبل التحويل/النفي، ويمنع overflow في cursor + frameCount عند حدود UINT_MAX، مع الإبقاء على فحص PCM byte range. |

---

## 4. ما الذي أضفناه خارج Patch stack؟

هناك ثلاثة أشياء منفصلة عن تعديلات header:

### A. الاختبارات

توجد اختبارات مستقلة لكل مجموعة رئيسية:
- pcm_rb_size_overflow.c
- pcm_dynamic_channels.c
- pcm_bpf_range.c
- اختبارات backend size/layout/cache/device enumeration/CoreAudio
- اختبارات Resource Manager وdecoder
- اختبارات Node Graph وEngine وFader
- atomic_capabilities.c
- نموذجا lifecycle: deterministic وpthread/TSan.

الاختبار لا يعني دائماً فتح جهاز صوت حقيقي. عدد كبير من الاختبارات يعزل helper أو يستخدم synthetic source مع MA_NO_DEVICE_IO. يجب قراءة خانة "Verified on" لكل Patch قبل تعميم النتيجة على كل منصة.

### B. تدقيق atomic capabilities

atomic_capabilities.c ليس Patch إنتاجياً. إنه برنامج اختبار يقيس:
- backend الذري الذي اختاره compiler؛
- architecture وpointer width؛
- حجم ومحاذاة كائن 32-bit و64-bit؛
- هل العنوان الفعلي lock-free (ma_atomic_is_lock_free_32/64)؛
- صحة CAS/load/store/exchange.

هو اختبار قدرة وصحة، وليس benchmark للزمن الحقيقي ولا برهاناً على أن Data Stream كله مناسب لـ audio callback.

### C. تصميم دورة حياة Data Stream

CORE-DESIGN-028A إلى 028G وCORE-TEST-028H إلى 028K وCORE-AUDIT-028L وCORE-TEST-028M وثائق ونماذج اختبار وتصميم. هي ليست Patch 0028، ولم ندمج بعد lifecycle redesign داخل miniaudio.h.

القرارات المسجلة:
- عدادات الجيل والتذاكر في النموذج 32-bit modulo مع مقارنة equality فقط.
- إبقاء absoluteCursor العام 64-bit حالياً.
- Reader Gate وMapping Lease لحماية القراءة والـ seek والإغلاق.
- إبقاء Resource Manager/Decoder/VFS/job submission في Stream Feeder.
- جعل audio callback يستهلك PCM جاهزاً من PCM Ring فقط.

---

## 5. ماذا أثبتت الاختبارات حتى الآن؟

### CI 205 — Linux x86_64

- patch stack واختبارات full-header: نجاح.
- النموذج الحتمي لدورة الحياة: 228 تحققاً عبر 16 سيناريو.
- نموذج pthreads: 3,212 تحققاً عبر 9 سيناريوهات.
- ThreadSanitizer: 3,212 تحققاً عبر 9 سيناريوهات، دون اكتشاف سباق في النموذج.
- atomic probe: 32-bit و64-bit كلاهما lock-free على Linux x86_64 المختبر، واختبارات العمليات PASS.

رابط: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52971113219

### CI 207 — مصفوفة المنصات

كل وظائف هذا الـ workflow اكتملت بنجاح:
- size-max-full-header: Linux Ubuntu 24.04 — نجاح تطبيق Patch 0001–0027 والاختبارات الشاملة.
- windows-ucrt64-atomic-probe: Windows x86_64، MSYS2 UCRT64، GCC 16.2.0 Rev9 — تشغيل أصلي؛ 32-bit و64-bit lock-free، وatomic_operation_checks=PASS.
- android-arm64-atomic-compile: NDK r27c، target aarch64-linux-android24 — بناء وربط ناجح لملف ELF بمعمارية AArch64. لم يُشغّل على Android؛ لذلك لا توجد نتيجة lock-free runtime لـ Android.

رابط: https://github.com/mrkalthenroyman/Librarys-Sources-Code/actions/runs/52977847751

الاختبار المحلي على GCC 16.2.0-7 ما زال مطلوباً حتى لا نستبدل نتيجة بيئة جهازك بنتيجة runner مختلف الإصدار.

بصمة SHA-256 للملف المولّد build/miniaudio.h في وظيفة Linux من CI 207:
5ee34a1e58604cda27466cc3df802505b737978d59908c6aa50afb9eb0e83d7f

---

## 6. ما الذي لم ننجزه بعد؟

لا ينبغي فهم نجاح CI على أنه إثبات لجميع الأهداف. ما زال يلزم:
- اختبار UCRT64 محلياً على نسخة GCC المثبتة لديك.
- تشغيل atomic probe على Android ARM64 جهاز فعلي أو محاكي ARM64.
- ARM32 runtime وLinux ARM64 runtime.
- MSVC x64 على Windows، وmacOS x86_64/arm64، وiOS/iPadOS، وHarmonyOS وفق toolchains الخاصة بها.
- اختبارات أجهزة صوت أصلية للـ backends التي اختُبرت حالياً عبر helper tests فقط.
- تنفيذ lifecycle redesign الإنتاجي بعد اكتمال التصميم والمراجعة والاختبارات؛ Patch 0028 لم يُنفّذ.

---

## 7. طريقة تشغيل اختبار UCRT64 المحلي

من جذر المستودع، افتح **MSYS2 UCRT64** ثم انتقل إلى:

miniaudoi-fork_fixes/ma-fork

ثبّت مكتبة الربط إذا لم تكن موجودة:

~~~bash
pacman -S --needed mingw-w64-ucrt-x86_64-libatomic
~~~

ثم شغّل المشغّل المرفق:

~~~bash
bash tools/run-atomic-capabilities-ucrt64.sh
~~~

سينفذ المشغّل:
1. التأكد من أن shell هو UCRT64.
2. طباعة GCC target/version وبيئة النظام.
3. التحقق من بصمة upstream.
4. إعادة بناء build/miniaudio.h من Patch 0001–0027.
5. بناء atomic_capabilities.exe وربطه بـ libatomic.
6. تشغيل الاختبار وحفظ التقرير في:
   build/atomic-capabilities-ucrt64.txt

أرسل لنا محتوى هذا التقرير كاملاً لنقارنه مع CI 207.

---

## 8. الخلاصة النهائية

- miniaudio الأصلي v0.11.26 محفوظ كما هو، وبصمته مثبتة.
- ma-fork الحالي ليس نسخة يدوية بديلة؛ إنه بناء قابل لإعادة الإنتاج من الأصل و27 Patch مرقمة.
- Patch 0001–0027 تعالج مجموعة من أخطاء الصحة الحسابية، سلامة الذاكرة، تنظيف الموارد، backends، Resource Manager، Decoder، Node Graph، Engine، Sound وFader.
- الاختبارات والوثائق منفصلة عن كود الإنتاج؛ نجاح نموذج lifecycle لا يعني أن lifecycle redesign نُفذ داخل المكتبة.
- CI 207 اجتاز وظائفه الثلاث على Linux وWindows UCRT64 وAndroid ARM64 compile.
- لا نغيّر upstream، ولا نحرر الملف المولّد يدوياً. كل إصلاح جديد يجب أن يكون Patch موثقاً واختباراً يثبت سلوكه.
