# سجل تغييرات تشخيص WASAPI الآلي — V3

## سبب التحديث

أظهرت قراءة V2 أن KSJACK_DESCRIPTION::IsConnected بقيت TRUE لكل الموصلات. هذه القيمة وحدها لا تميز بين قابس موصول وتعريف لا يدعم اكتشاف وجود القابس؛ لذلك لا يجوز اعتبارها دليلاً مادياً مستقلاً.

## التغييرات

1. ترقية علامة سجل التشغيل إلى WASAPI_AUTO_DIAGNOSTIC_V3.
2. بعد الحصول على جزء موصل الـ adapter، يحاول الاختبار تفعيل IKsJackDescription2 بالطريقة المحددة في Windows Device Topology API.
3. يقرأ عدد مقابس الواجهة الثانية وKSJACK_DESCRIPTION2::JackCapabilities لكل موصل مطابق.
4. يسجل دعم اكتشاف القابس اعتماداً على البت JACKDESC2_PRESENCE_DETECT_CAPABILITY (0x00000001).
5. لا يفسر IsConnected كوجود مادي إلا عندما تكون قدرة اكتشاف القابس مدعومة:
   - PRESENT: القدرة مدعومة وIsConnected=TRUE.
   - NOT_PRESENT: القدرة مدعومة وIsConnected=FALSE.
   - UNRELIABLE_NO_PRESENCE_DETECTION: القدرة غير مدعومة، ولذلك لا يمكن الاعتماد على القيمة.
   - UNKNOWN: تعذر الحصول على معلومات القدرات أو فشل استعلام الجاك.
6. يحتفظ الاختبار بقيم ConnectionType وGeoLocation وPortConnection من V2، ويضيف حالة تفعيل الواجهة الثانية ونتيجة تعدادها وعدد المقابس.
7. يغير نتيجة نافذة المراقبة التي لم يحدث فيها انتقال Endpoint من PASS إلى INCONCLUSIVE_NO_OS_TRANSITION_OBSERVED_DURING_WINDOW؛ سلامة تشغيل المحرك تبقى في BASIC_RESULT مستقلة.
8. يضيف سكربت النتائج سجل T0_BASELINE إلى الملخص لتسهيل رؤية قدرات الجاك في بداية الاختبار.

## ما لم يتغير

- لا يغيّر البرنامج جهاز Windows الافتراضي ولا يعطّل أجهزة أو تعريفات.
- لا يمكن للبرنامج فصل قابس 3.5mm أو إثبات أن الصوت مسموع فعلياً؛ فصل القابس يظل إجراءً مادياً يدوياً.
- Peak Meter يقيس الإشارة ضمن مسار Windows Audio Engine ولا يثبت وحده خروج الصوت من السماعة الفيزيائية.
- عدم وجود إشعارات Windows خلال فترة الاختبار يعني أن انتقالاً لم يُرصد في تلك النافذة، لا أن hot-plug اجتاز الاختبار.

## التوافق والتحقق

- IKsJackDescription2 وKSJACK_DESCRIPTION2 معرفان في ترويسة MinGW-w64 devicetopology.h الحالية، بينما قيم capability موثقة من Microsoft على أنها 0x1 و0x2. يستخدم الاختبار ثوابت محلية بهذه القيم لتجنب الاعتماد على توفر أسماء macros في كل حزمة headers.
- لم يتم إجراء Windows/MinGW build أو اختبار عتاد بعد هذا التعديل من بيئة المراجعة. يجب تنفيذ سكربت MSYS2 UCRT64 على جهاز Windows للتأكد من البناء ونتيجة تعريف Realtek الفعلية.
