# سجل تغييرات تشخيص WASAPI الآلي — V2

## لماذا أُنشئت هذه النسخة؟

أظهرت نتائج التشغيل السابق أن الاختبار الأساسي مرّ بنجاح، لكن فصل نقطة الإخراج تخطِّي، وبالتالي لم يكن `RECOVERY_COUNT=0` دليلاً على نجاح أو فشل الاستعادة. كما أن الاختبار السابق اعتمد على تأكيد المستخدم ولم يسجل معرفات endpoints أو إشعارات Windows أو مستوى إشارة Windows.

## التغييرات

1. أضيف `wasapi_auto_diagnostic_test.cpp`، يعمل 120 ثانية دون مطالبة المستخدم بإدخال.
2. تعداد جميع Render Endpoints بما فيها الحالات غير النشطة، وتسجيل اسم كل جهاز ومعرّف Endpoint ID وحالته.
3. تسجيل الجهاز الافتراضي لكل من Console وMultimedia وCommunications.
4. تسجيل إشعارات Windows عبر `IMMNotificationClient`: الإضافة والإزالة وتغيّر الحالة وتغيّر الافتراضي وتغيّر الخصائص.
5. قراءة مستوى الذروة عبر `IAudioMeterInformation` مرة كل ثانية وتسجيل HRESULT.
6. تشغيل 440 Hz loop tone منخفض المستوى، وإضافة One-shot مدته 60 ثانية عند الثانية 20.
7. قراءة حالة مقبس الصوت عبر `IDeviceTopology` و`IKsJackDescription`، وتسجيل `KSJACK_DESCRIPTION::IsConnected` إذا دعمه التعريف.
8. تسجيل مؤشرات Audio Engine كل ثانية: `renderedFrames`, `activeVoices`, `deviceRecoveries`, `droppedCommands`, وحالة Backend.
9. تحديث سكربت MSYS2 ليشغّل الاختبار الآلي بدلاً من الاختبار التفاعلي، ويجمع بيانات PnP وخدمات Windows قبل الاختبار وبعده.
10. إنشاء `07_upload_this.txt` آلياً لتجميع جميع السجلات المهمة في ملف واحد.
11. إصلاح `DeviceNotifier` بحيث يوقظ مسار WASAPI عند تغيّر حالة endpoint الحالي أو إزالته، بدلاً من تجاهل هذين الإشعارين.

## ما لم يفعله الاختبار

- لا يغيّر جهاز Windows الافتراضي عبر واجهات COM غير موثقة.
- لا يعطّل أي جهاز أو تعريف ولا يغيّر إعدادات PnP.
- لا يستطيع فصل مقبس مادي. فصل 3.5mm قد لا يغير حالة Audio Endpoint على بعض تعريفات Realtek.
- Peak Meter يراقب الإشارة داخل Windows قبل المخرج المادي، ولا يثبت وحده أن الصوت مسموع فعلياً.
- قراءة `IsConnected` تصبح دليلاً على كشف القابس فقط إذا كان محول الصوت وتعريفه يدعمان jack-presence detection؛ تعريفات لا تدعمها قد تعيد TRUE دائماً.

## التحقق المنجز هنا

- `bash -n` على سكربت MSYS2: PASS.
- CMake configure/build على Linux: PASS.
- CTest: 2/2 PASS.
- لا تتوفر في بيئة إنشاء هذه الحزمة Windows WASAPI فعلي أو MinGW cross compiler، لذلك لم يُنفّذ تجميع أو تشغيل V2 على Windows هنا. يجب أن يبني سكربت MSYS2 الهدف `wasapi_auto_diagnostic_test` على جهاز المستخدم؛ كما أن GitHub Actions الحالية تتضمن Windows build job.
