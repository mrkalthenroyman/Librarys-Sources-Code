# اختبار WASAPI عملي على Windows من MSYS2 UCRT64

هذا الاختبار مخصص لتشغيل backend الحقيقي `WASAPI` على جهاز Windows. لا تستخدم MSYS shell العام ولا MINGW64؛ افتح **MSYS2 UCRT64** كي يكون `g++` مترجماً لبرامج Windows.

## 1. المتطلبات

من UCRT64 نفّذ:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-make
```

يفترض أن تكون الأوامر التالية موجودة:

```bash
which g++ cmake ninja
g++ -dumpmachine
```

يجب أن يحتوي ناتج `g++ -dumpmachine` على `mingw` أو `w64`، وألا يكون `x86_64-pc-msys`.

## 2. تشغيل الاختبار

انتقل إلى مجلد المشروع المستخرج، ثم نفّذ:

```bash
cd /c/path/to/MyProject
bash tools/run-windows-wasapi-diagnostic.sh
```

استبدل المسار بمسار مجلد المشروع الحقيقي. سيقوم السكربت تلقائياً بـ:

1. تسجيل نسخة Windows ومعمارية النظام وأداة GCC وCMake وNinja.
2. تسجيل قائمة أجهزة الصوت وAudio Endpoints قبل الاختبار.
3. تهيئة CMake وبناء `audio_engine` مع WASAPI الحقيقي.
4. تشغيل اختبارات المحرك وminiaudio غير المعتمدة على جهاز صوت.
5. تشغيل اختبار WASAPI تفاعلياً مع نغمة 440 Hz منخفضة المستوى.
6. أخذ قراءات دورية لحالة المحرك ومعدل العينة وعدد الإطارات وأخطاء WASAPI ومرات الاستعادة.
7. تسجيل قائمة أجهزة الصوت بعد الاختبار.

ستظهر النتائج في مجلد جديد مثل:

```text
test-results/windows-wasapi-YYYYMMDD-HHMMSS/
```

## 3. خطوات الاختبار اليدوي

لا تغلق نافذة MSYS2 أثناء التشغيل. ستطلب منك نافذة الاختبار تنفيذ هذه المراحل بالترتيب:

- **BASELINE:** لا تغيّر أي إعداد. استمع إلى نغمة 440 Hz وتأكد من استمرارها.
- **PHASE_1:** أثناء استمرار الصوت، غيّر جهاز الإخراج الافتراضي من Windows Settings > System > Sound > Output إلى جهاز آخر. بعد التغيير اكتب `D` ثم Enter في نافذة MSYS2. إذا لم يكن لديك جهاز إخراج بديل، اكتب `S` لتسجيل أن المرحلة تم تخطيها.
- **PHASE_2_PREP:** اضغط Enter عندما تكون جاهزاً. يبدأ الاختبار نغمة إضافية هادئة مدتها 60 ثانية (one-shot)، كي نراقب سلوكها عند حدوث recovery.
- **PHASE_2:** افصل أو عطّل جهاز الإخراج الافتراضي الحالي (مثلاً USB headset أو Bluetooth)، ثم اكتب `D` واضغط Enter. إذا لم يكن لديك جهاز قابل للفصل بأمان، اكتب `S` لتخطي المرحلة. سيقارن السجل `activeVoices` قبل الانقطاع وبعده.
- **PHASE_3:** أعد توصيل/تمكين الجهاز نفسه. إذا لم يعده Windows تلقائياً كجهاز افتراضي، اختره مجدداً ضمن Output، ثم اكتب `D`. إذا تخطيت فصل الجهاز، يمكنك تخطي هذه المرحلة أيضاً بكتابة `S`.

بعد كل مرحلة سيأخذ الاختبار قراءات لمدة 15–20 ثانية (أو 5 ثوانٍ عند التخطي). في النهاية ينفذ `stopAll()` ثم `shutdown()` ويسجل الحالة النهائية.

## 4. الملفات التي نحتاجها منك

أرسل هذه الملفات النصية من مجلد النتائج:

- `00_environment.txt`
- `01_audio_devices_before.txt`
- `02_offline_tests.txt`
- `03_wasapi_runtime.txt`
- `04_console_transcript.txt`
- `05_audio_devices_after.txt`
- `06_summary.txt`

كما أرسل `01_build.txt` و`01_cmake_configure.txt` إذا حدث فشل أثناء البناء.

## 5. معنى أهم الحقول

- `backendRunning=1`: backend يعمل وقت أخذ العينة.
- `renderedFrames`: عدد الإطارات التي مزجها المحرك.
- `deviceRecoveries`: عدد مرات نجاح فتح stream جديد بعد أول تشغيل.
- `backendErrorStage`: آخر مرحلة WASAPI سجلت خطأ.
- `backendErrorCode`: قيمة HRESULT بالنظام الست عشري.
- `backendErrorOccurrences`: عدد مرات تسجيل خطأ backend حتى لحظة القراءة.
- `droppedCommands`: الأوامر التي لم يستطع المحرك قبولها؛ المتوقع صفر.
- `PHASE_1_DEFAULT_SWITCH_RECOVERY_DELTA`: عدد مرات الاستعادة التي حدثت أثناء تبديل الجهاز الافتراضي.
- `PHASE_2_ENDPOINT_DISCONNECT_RECOVERY_DELTA`: عدد مرات الاستعادة أثناء فصل endpoint.
- `PHASE_3_ENDPOINT_RECONNECT_RECOVERY_DELTA`: عدد مرات الاستعادة أثناء إعادة التوصيل.
- `activeVoices`: يفترض أن يكون 1 للصوت الدوري وحده؛ عند تشغيل one-shot يظهر عادةً 2. إذا عاد إلى 1 بعد انقطاع استلزم إعادة فتح stream فهذا دليل مفيد على أن one-shot تم التخلص منه أثناء recovery.
- `HOTSWAP_RESULT=RECOVERY_OBSERVED_CHECK_PHASE_DELTAS`: بقي backend سليماً وسجل عداد الاستعادة قيمة أكبر من صفر؛ يجب النظر إلى فروق كل مرحلة لتحديد أي إجراء سببها.
- `HOTSWAP_RESULT=INCONCLUSIVE_NO_RECOVERY_COUNTER`: لم يتغير عداد الاستعادة؛ راجع اختيارات D/S وقائمة الأجهزة وسجل Windows قبل استنتاج وجود خلل.

## 6. احتياطات

- لا ترفع مستوى الصوت؛ النغمة هادئة ومقصود بها إثبات استمرار التشغيل فقط.
- لا تفصل جهازاً تعتمد عليه وحده إذا كان ذلك سيقطع اتصالك أو يسبب خطراً على العمل الجاري.
- لا تشغّل برنامج اختبار WASAPI آخر بالتزامن.
- لا تعدّل إعدادات التسجيل/الميكروفون؛ الاختبار يخص مخرج الصوت `eRender` ودور `eConsole`.
- هذا اختبار يدوي وليس قياساً مخبرياً. سجلات Windows وقائمة الأجهزة ضرورية لتفسير الحالات غير الحاسمة.


## الإصدار الآلي V3 — بدون مطالبات إدخال

شغّل `bash tools/run-windows-wasapi-diagnostic.sh` من MSYS2 UCRT64. سيبني السكربت `wasapi_auto_diagnostic_test.exe` ثم يشغله 120 ثانية دون أن يطلب منك كتابة D أو S. أثناء هذه الفترة يسجل البرنامج تلقائياً:

1. جميع Render Endpoints وحالة كل واحد ومعرّفه واسم العرض.
2. Default Render Endpoint للأدوار الثلاثة.
3. إشعارات Windows لإضافة/حذف/تغيير حالة Endpoint أو تغيير الافتراضي أو الخصائص.
4. Peak Meter الافتراضي مرة كل ثانية.
5. حالة محرك الصوت والأخطاء وعدّاد التعافي والإطارات.
6. نغمة دورية 440 Hz وصوتاً غير متكرر مدته 60 ثانية يبدأ عند الثانية 20.
7. قدرات الجاك عبر `IKsJackDescription2`، وبخاصة دعم كشف وجود القابس، حتى لا نفسر `IsConnected=TRUE` على أنه توصيل فعلي من دون دليل من التعريف.

الملف الأساسي الجديد هو `03_wasapi_auto_runtime.txt`. لا يلزم فتح Settings أو تأكيد الإجراءات داخل البرنامج. إذا أردت اختبار فصل فعلي، افصل جهاز USB/Bluetooth خارجياً وأعده أثناء مدة الـ120 ثانية؛ لا يستطيع التطبيق فصل قابس فعلي أو تعطيل تعريف تلقائياً بأمان. توصيل سماعة Realtek 3.5mm قد لا يولد Device State Notification. كما أن `IsConnected` لا يثبت وجود القابس إلا عند تفعيل `JACKDESC2_PRESENCE_DETECT_CAPABILITY` في `KSJACK_DESCRIPTION2::JackCapabilities`. إذا كان البت غير موجود، يسجل V3 الحالة `UNRELIABLE_NO_PRESENCE_DETECTION`؛ وإذا تعذرت قراءة `IKsJackDescription2` فالحالة `UNKNOWN`. وقراءة Peak Meter لا تثبت وصول الصوت إلى الأذن لأنها تقاس قبل المخرج المادي.

البرنامج لا يغير Default Device ولا يعطل أي جهاز. إذا لم يجد أكثر من Render Endpoint نشط واحد، يكتب `AUTO_DEFAULT_SWITCH=SKIPPED_NO_SECOND_ACTIVE_RENDER_ENDPOINT` بدلاً من تنفيذ تبديل زائف.


في نهاية التشغيل، ينشئ السكربت `07_upload_this.txt` الذي يجمع سجل البيئة والأجهزة والبناء والاختبارات وWASAPI وملخص النتيجة. أرسل هذا الملف وحده للمراجعة؛ واحتفظ بالملفات الفردية إذا احتجنا إلى التعمق.
