# MyProject — محرك الصوت

هذه نسخة مراجعة ومصححة من المشروع المرفق `MyProject.rar`.

## مكونات المشروع

- `audio_engine.cpp`: دورة حياة المحرك، إدارة الأصوات، الطوابير، المزج، التعافي، وإدارة المقابض.
- `audio_dsp.cpp`: تخزين PCM، إعادة أخذ العينات، المرشحات، والتموضع المكاني.
- `audio_legacy.cpp`: طبقة التوافق مع واجهة الصوت القديمة.
- `audio_wasapi.cpp`: backend خاص بـ Windows WASAPI.
- `audio.h` و`audio_internal.h`: الواجهة العامة والبنية الداخلية.
- `miniaudio.h`: نسخة miniaudio v0.11.26 المرفقة والمعدّلة.
- `miniaudio.h.orig`: ملف المقارنة الأصلي الذي ورد في الأرشيف؛ لم يُستبدل.
- `patch.log`: سجل تاريخي لتطبيق التصحيحات، وليس مجموعة patch قابلة لإعادة التطبيق بذاتها.
- `audio_tests.cpp`: اختبارات محرك الصوت.
- `miniaudio_fader_tests.c`: اختبارات حدود حساب مؤشر الـ fader في miniaudio.

ملاحظة: ملفات `audio_*` الحالية لا تتضمن `miniaudio.h` مباشرة؛ محرك الصوت المخصص يستخدم تنفيذ WASAPI مستقلاً. اختبارات `miniaudio_fader_tests.c` تتحقق من تصحيحات fader في الترويسة بشكل مستقل.

## البناء والاختبار

المتطلبات: CMake 3.20 أو أحدث، ومترجم C11 وC++17.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

على Windows، هدف `audio_engine` يبني backend WASAPI الحقيقي ويربط `ole32` و`uuid`. هدف `audio_engine_headless` يُبنى مع `AUDIO_EXTERNAL_BACKEND` كي تعمل الاختبارات دون جهاز صوت فعلي.

على Linux وmacOS، يبنى `audio_engine` بوضع offline rendering لأن backend WASAPI خاص بـ Windows.

## ملاحظات سلامة مهمة

- عمليات `initialize()` و`shutdown()` يجب أن تكون متسلسلة خارجياً مع بقية نداءات المحرك، كما ينص تعليق الواجهة.
- يسمح بمستدعٍ واحد فقط لعملية render في الوقت نفسه.
- عند استخدام backend نظام التشغيل، لا تستدعِ `renderFrames*()` بالتوازي معه.
- حافظ على ثبات محتوى PCM طوال فترة استخدام `SoundBufferView` أو التسجيل في legacy cache. عند استبدال البيانات، استخدم مخزناً جديداً أو ألغِ التسجيل القديم أولاً.
- لا تحذف `miniaudio.h.orig` أو `patch.log`؛ فهما مرجع المقارنة والتاريخ.

## الملفات التنفيذية القديمة

إن وُجدت ملفات `.exe` أو `.o` مرفقة في الأرشيف الأصلي، فهي محفوظة في `reference_artifacts/` للمقارنة فقط، وليست نواتج البناء الحالي. أعد بناء الاختبارات من المصدر باستخدام CMake.

## اختبار WASAPI عملي على Windows

أُضيف برنامج `wasapi_diagnostic_test.cpp` لاختبار تغيير جهاز الإخراج الافتراضي وفصل/إعادة توصيل endpoint أثناء تشغيل نغمة اختبار منخفضة المستوى. يكتب البرنامج سجلاً زمنياً بصيغة TXT يتضمن حالة المحرك ومعدل العينة والإطارات الممزوجة وعدد مرات الاستعادة ومرحلة/رمز HRESULT.

من بيئة **MSYS2 UCRT64** شغّل:

```bash
bash tools/run-windows-wasapi-diagnostic.sh
```

ستُحفظ سجلات البيئة وأجهزة الصوت والبناء والاختبارات وWASAPI تحت `test-results/windows-wasapi-<timestamp>/`. تعليمات المراحل والملفات المطلوب إرسالها موضحة في `tools/README_WINDOWS_TEST_AR.md`.


## اختبار WASAPI الآلي (الإصدار الثالث)

أضيف الهدف `wasapi_auto_diagnostic_test` لتشغيل مراقبة WASAPI لمدة 120 ثانية دون أسئلة تفاعلية. يسجل البرنامج:

- كل أجهزة إخراج Windows وحالاتها ومعرّفات Endpoint IDs وأسماءها.
- جهاز الإخراج الافتراضي لأدوار Console وMultimedia وCommunications.
- إشعارات `IMMNotificationClient`: إضافة الجهاز وإزالته وتغير حالته وتغير الجهاز الافتراضي وتغير الخصائص.
- قراءة `IAudioMeterInformation::GetPeakValue` لجهاز الإخراج الافتراضي مرة كل ثانية.
- قراءة وصف الجاك عبر `IKsJackDescription`، ثم قراءة `IKsJackDescription2::GetJackDescription2` وبتّ `JACKDESC2_PRESENCE_DETECT_CAPABILITY` لتحديد ما إذا كان `IsConnected` صالحاً للاستدلال على وجود القابس.
- حالة Audio Engine وعداد الإطارات والأصوات النشطة ومحاولات الاستعادة وأخطاء WASAPI.
- صوتاً دورياً منخفض المستوى 440 Hz، وصوتاً غير متكرر 60 ثانية يبدأ بعد 20 ثانية.

التشغيل من MSYS2 UCRT64:

```bash
bash tools/run-windows-wasapi-diagnostic.sh
```

تُكتب النتائج في مجلد زمني داخل `test-results/windows-wasapi-*`. يجمع `07_upload_this.txt` السجلات الأساسية كلها في ملف TXT واحد لإرساله للمراجعة، بينما يبقى `03_wasapi_auto_runtime.txt` السجل التفصيلي لأحداث WASAPI.

**حدود الاختبار:** البرنامج مراقب آلي ولا يطلب إدخالاً، لكنه لا يغيّر جهاز Windows الافتراضي تلقائياً ولا يعطّل الأجهزة أو تعريفاتها؛ هذه عمليات على مستوى النظام قد تقطع الصوت وتحتاج صلاحيات أو واجهات غير موثقة. فصل مقبس سماعة Realtek التناظرية 3.5mm قد لا يغيّر حالة Windows Audio Endpoint إطلاقاً، لأن تعريف Realtek قد يُبقي Endpoint نشطاً. كما أن Peak Meter يقيس الإشارة داخل Windows قبل المحول/المقبس، ولا يثبت وحده أن الصوت مسموع فعلياً. تقرأ الأداة `KSJACK_DESCRIPTION2::JackCapabilities` عبر `IKsJackDescription2`. لا نعتبر `IsConnected` دليلاً على وجود القابس إلا إذا كان بت `JACKDESC2_PRESENCE_DETECT_CAPABILITY` مفعلاً. عند غياب هذا البت تسجل الأداة `UNRELIABLE_NO_PRESENCE_DETECTION`، وعند تعذر قراءة واجهة القدرات تسجل الحالة `UNKNOWN` بدلاً من التخمين. لإثبات hot-unplug يلزم توصيل/فصل القابس فعلياً أثناء فترة المراقبة؛ كل إشعارات Windows وتغيرات jack التي يبلغ عنها التعريف ستُسجل تلقائياً دون ضغط D أو S.
