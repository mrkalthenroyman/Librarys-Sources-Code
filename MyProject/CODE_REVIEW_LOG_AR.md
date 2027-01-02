# السجل الرئيسي الموحد والمعتمد للمشروع — MyProject

> **حالة السجل:** هذا الملف هو المرجع الرئيسي الموحد والمعتمد للمشروع، والمصدر الوحيد لحالة الملاحظات والقرارات وخطة العمل. اكتملت المراجعة الساكنة لجميع عناصر الجرد الـ148 من أصل 148 (100%) وفق معيار كل نوع؛ لا توجد عناصر قيد الفحص أو لم تبدأ مراجعتها. لا يعني اكتمال الجرد إغلاق الملاحظات الفنية أو حسم كل قيود provenance؛ فما زالت الملاحظات الفنية الـ212 (96 خارج miniaudio.h.orig و116 داخله) مفتوحة ما لم يوثق إصلاحها والتحقق منها، كما يبقى INV-0005 قيداً على إثبات منشأ الثنائيات الجذرية. الوثائق الأخرى محفوظة كمصادر تاريخية وأدلة، وليست مراجع مستقلة للحالة الحالية.

## 1. هدف السجل وقاعدة الاكتمال

هذا السجل هو المرجع الوحيد المعتمد لتتبع ملاحظات MyProject وقراراته وحالة إصلاحه والتحقق منه وخطوات العمل التالية. كما يحتفظ بجرد الملفات ومراجعاتها وأدلة البناء والتشغيل. ملفات README وتقارير الإصلاح وسجلات V2/V3 وملفات patch ونتائج التشغيل تبقى محفوظة لأغراض الشرح أو المصدر أو الإثبات التاريخي، لكنها لا تحدد حالة الملاحظة أو أولوية العمل عند اختلافها مع هذا السجل. عند ظهور دليل جديد، تُحدّث الملاحظة ومعرّفها هنا بدلاً من إنشاء سجل موازٍ.

لا توضع علامة **مفحوص 100%** إلا بعد استيفاء كل ما ينطبق على نوع الملف: قراءة المحتوى كاملاً؛ فحصه من البداية إلى النهاية؛ ربطه بالملفات والواجهات التي يعتمد عليها؛ تسجيل الملاحظات والقيود والمخاطر والتحذيرات والاقتراحات والحلول في هذا السجل؛ وتحديد الأسئلة أو الاختبارات التي بقيت مفتوحة. بالنسبة للملفات الثنائية أو المولّدة، يكون الفحص المناسب هو التحقق من النوع والمنشأ والبصمة وعلاقته بمصدر البناء وإمكانية إعادة توليده، وليس ادعاء مراجعة أسطر غير موجودة.

## 2. حالات الفحص وتعريفها

| الحالة | العلامة | التعريف |
|---|---|---|
| لم يبدأ | `[ ]` | أُدرج الملف في الجرد ولم تبدأ مراجعته. |
| قيد الفحص | `[~]` | بدأت المراجعة، لكنها لم تغطِّ الملف وكل علاقاته بعد. |
| مفحوص 100% | `[x]` | استُوفيت قائمة الاكتمال المناسبة لنوع الملف وسُجلت النتائج. |
| متعذر/يحتاج مادة إضافية | `[!]` | لا يمكن إغلاق الفحص دون ملف أصلي أو سجل أو بيئة أو معلومة إضافية. |
| مستثنى مع سبب | `[-]` | تقرر عدم تدقيقه فنياً بعد توثيق السبب، مثل ملف مكرر/مخرج مؤقت؛ لا يُعد ذلك فحصاً 100%. |

**قاعدة مهمة:** اكتمال الجرد لا يعني اكتمال مراجعة أي ملف. تبدأ كل الملفات بحالة غير مفحوص، ثم تتغير حالة كل ملف بصورة مستقلة وفق الأدلة المسجلة.

## 3. نطاق المستودع واللقطات المرجعية

المستودع: `mrkalthenroyman/Librarys-Sources-Code`  
المجلد: `MyProject/`  

| المرجع | Commit | الملفات داخل MyProject | المجلدات داخل MyProject | الغرض |
|---|---|---:|---:|---|
| فرع V3 المرشح للمراجعة | `f83add6016cd8eb4accc031f5fb01ad9fe3b4b21` | 115 | 24 | خط أساس الشيفرة الذي يحمل تعديلات V3. |
| فرع main | `67f3a7ce76f08cc59d950367939379bc53b886f1` | 147 | 28 | يحتوي نتائج الاختبارات الأحدث، لكنه ما زال يحمل نسخة V2 من بعض ملفات مصدر V3. |

**قرار نطاق المراجعة التاريخي:** بدأ تدقيق V3 على فرع wasapi-auto-v3-jack-capability، ثم استمر سجل التدقيق على فرع comprehensive-code-review الذي يحمل مصدر V3. فرع main ما زال يحتوي مصدر V2 في ملف الاختبار الآلي، كما يحتوي نتائج تشغيل أحدث من بعض نتائج فرع V3. لذلك نربط كل نتيجة بإصدار البرنامج ومسار المصدر، ولا نستنتج إصدار المصدر من الفرع الذي رُفعت إليه نتيجة التشغيل فقط. لا يشكل هذا القرار دمجاً أو تغييراً لـ main أو PR #1.

## 4. اختلافات الفروع التي يجب عدم إغفالها

تأكدنا من أن الملفات التالية لها محتويات مختلفة بين `main` وV3. سنراجع نسخة V3 باعتبارها النسخة المرشحة، ونقارنها بنسخة `main` عند فحص الملف حتى لا تضيع الفروق:

| الملف | Blob SHA على main | Blob SHA على V3 | الملاحظة |
|---|---|---|---|
| `MyProject/README_AR.md` | `b09d6a94efce` | `4f9c938bcde6` | README main يصف نسخة أقدم ولا يصف قدرات V3. |
| `MyProject/tools/README_WINDOWS_TEST_AR.md` | `21602481d239` | `3736bacffa21` | دليل التشغيل على main يوثق صيغة V2، بينما V3 يتضمن شرح قراءة قدرات jack. |
| `MyProject/tools/run-windows-wasapi-diagnostic.sh` | `ec08157635e9` | `82f4def96297` | سكربت التشغيل مختلف؛ يلزم مقارنة خيارات البناء والاختبار ومخرجاته. |
| `MyProject/wasapi_auto_diagnostic_test.cpp` | `03221f7893a8` | `162355022b35` | ملف main يحتوي V2 ولا يحتوي IKsJackDescription2؛ ملف V3 يحتوي Query لواجهة IKsJackDescription2 وبت presence capability. |

ملف `WASAPI_AUTO_V3_CHANGELOG_AR.md` موجود على فرع V3 ولا يظهر في لقطة `main` التي جُردت. يجب إبقاء هذه الحقيقة في الاعتبار عند تقييم اكتمال وثائق الإصدار.

### نتائج التشغيل الإضافية على main

توجد **33 ملف نتيجة إضافياً** على `main` غير موجودة في لقطة V3، موزعة على مجلدات الجولات `203846` و`203948` و`204714` و`205244`. جولة `205244` هي أدلة تشغيل V3 بحسب ملف البيئة ومسار نسخة V3، رغم أن ملفات النتائج نفسها رُفعت إلى `main`. هذه الملفات مدرجة منفردة أدناه كأدلة مرتبطة بفرع main، وليست دليلاً على أن مصدر `main` نفسه هو مصدر V3.

## 5. ملخص الجرد الأولي

| مجموعة الملفات | العدد | وضع المراجعة |
|---|---:|---|
| الشيفرة المصدرية والترويسات | 13 | 13 ملفاً مكتملاً؛ 0 قيد الفحص؛ 0 لم يبدأ |
| إعداد البناء | 1 | 100% — مفحوص بالكامل |
| التوثيق وسجلات القرارات السابقة | 5 | 5 ملفات مكتملة (100%)؛ شملت README والتقرير وسجلي V2/V3 ودليل Windows |
| أدوات التشغيل | 1 | 1 ملف مكتمل (100%) — راجع القسم 29 |
| ملفات الإصلاح والبصمات والتاريخ | 5 | 5 ملفات مفحوصة؛ تم التحقق من 10 إدخالات مرجعية في PROJECT_SHA256SUMS، وباقي إدخالات manifest غير متحقق منها بعد |
| ملفات Object/Executable في جذر المشروع | 8 | 8/8 مفحوصة وفق نوعها؛ provenance الأرشيف/أوامر البناء ما زال قيداً مفتوحاً في INV-0005 |
| نواتج البناء المولّدة داخل build/ | 45 | 45 ملفاً تمت مراجعتها وفق نوعها (100%) |
| الأصول المرجعية | 10 | 10 ملفات مكتملة (100%)؛ تم التحقق الحسابي من SHA-256 لجميع العناصر التسعة في reference SHA256SUMS ومن بصمة ملف القائمة في PROJECT_SHA256SUMS |
| نتائج الاختبارات الموجودة على فرع V3 | 27 | 27 ملفاً مكتمل المراجعة (100%) — راجع القسم 36 |
| نتائج إضافية على main | 33 | 33 ملفاً مكتمل المراجعة (100%) — راجع القسم 37 |
| **الإجمالي الفريد عبر اللقطتين** | **148** | **148 مكتملة (100%)؛ 0 قيد الفحص؛ 0 لم تبدأ مراجعتها** |

> بعض العناصر ملفات ثنائية أو مولّدة؛ تُغلق مراجعتها وفق معيار مناسب لنوعها، ولا تُحتسب قراءة سطرية لها. الملفات الأربعة ذات المحتوى المختلف تمثل نسختين يجب مقارنتهما، لا مسارين منفصلين.

## 6. قائمة الملفات التفصيلية

### A. الشيفرة المصدرية والترويسات

ملفات C/C++ والترويسات، بما فيها نسختا miniaudio للمقارنة.

- [x] `MyProject/audio.h` — **مفحوص 100%** — Blob: `ec701a6b1041` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 8.
- [x] `MyProject/audio_dsp.cpp` — **مفحوص 100%** — Blob: `b188e90c85dc` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 11.
- [x] `MyProject/audio_engine.cpp` — **مفحوص 100%** — Blob: `19af4ca56319` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 10.
- [x] `MyProject/audio_internal.h` — **مفحوص 100%** — Blob: `bc38693e1ece` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 9.
- [x] `MyProject/audio_legacy.cpp` — **مفحوص 100%** — Blob: `1dd208a7abea` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 12.
- [x] `MyProject/audio_tests.cpp` — **مفحوص 100%** — Blob: `0e786a4a5258` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 13.
- [x] `MyProject/audio_wasapi.cpp` — **مفحوص 100%** — Blob: `f54294777d3c` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 14.
- [x] `MyProject/miniaudio.h` — **مفحوص 100% تفاضلياً** — Blob: `28fb95cfcbb5` — قورنت النسخة كاملةً مع `miniaudio.h.orig`، وفُحصت جميع مناطق الاختلاف المحلية؛ راجع القسم 15. لا يعني ذلك تدقيقاً مستقلاً لكل كود miniaudio الموروث غير المعدّل.
- [x] `MyProject/miniaudio.h.orig` — **مفحوص 100% ساكناً** — Blob: `02d2a91841fb` — اكتملت مراجعة كل المقاطع، بما فيها Auto Generated؛ راجع القسم 20. لم تُشغّل اختبارات تنفيذية أو بناء.
- [x] `MyProject/miniaudio_fader_tests.c` — **مفحوص 100% ساكناً** — Blob: `12f0a972752e` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 16.
- [x] `MyProject/wasapi_auto_diagnostic_test.cpp` — **مفحوص 100% ساكناً** — Blob: `162355022b35` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 17.
- [x] `MyProject/wasapi_diagnostic_test.cpp` — **مفحوص 100% ساكناً** — Blob: `207f903d7cde` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 18.
- [x] `MyProject/wasapi_smoke_test.cpp` — **مفحوص 100% ساكناً** — Blob: `62467caefeca` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 19.


### B. إعداد البناء

إعدادات CMake التي تتحكم في أهداف البناء والاختبارات.

- [x] `MyProject/CMakeLists.txt` — **مفحوص 100%** — Blob: `3341a76515b7` — أُغلقت المراجعة في 2027-01-01؛ راجع القسم 7.

### C. التوثيق وسجلات القرارات السابقة

وثائق المشروع وتقارير المراجعة وسجلات إصدارات الاختبار.

- [x] `MyProject/README_AR.md` — **مفحوص 100% ساكناً** — Blob: `4f9c938bcde6` — اكتملت المراجعة في 2027-01-02؛ 5 ملاحظات موثقة في القسم 25.
- [x] `MyProject/REVIEW_REPORT_AR.md` — **مفحوص 100% ساكناً** — Blob: `7edb82cfa539` — اكتملت المراجعة في 2027-01-02؛ 5 ملاحظات موثقة في القسم 26.
- [x] `MyProject/WASAPI_AUTO_V2_CHANGELOG_AR.md` — **مفحوص 100% ساكناً** — Blob: `5fa6e2cf3a73` — راجع القسم 27؛ ملاحظة واحدة عن حدود jack telemetry في V2.
- [x] `MyProject/WASAPI_AUTO_V3_CHANGELOG_AR.md` — **مفحوص 100% ساكناً** — Blob: `41f40e17673d` — راجع القسم 28؛ طوبقت الادعاءات مع مصدر V3 ونتيجة التشغيل.
- [x] `MyProject/tools/README_WINDOWS_TEST_AR.md` — **مفحوص 100% ساكناً** — Blob: `3736bacffa21` — راجع القسم 29؛ التباس تشغيل التفاعلي/الآلي مرتبط بـ CR-README-0001.

### D. أدوات التشغيل

السكربتات التنفيذية وأدوات إجراء الاختبارات.

- [x] `MyProject/tools/run-windows-wasapi-diagnostic.sh` — **مفحوص 100% ساكناً** — Blob: `82f4def96297` — راجع القسم 29؛ ثلاث ملاحظات CR-SCRIPT-0001..0003.

### E. ملفات الإصلاح والبصمات والتاريخ

ملفات patch/diff والبصمات وسجل التصحيحات. سنراجع صلاحيتها وسياقها؛ وجودها لا يعني أنها قابلة للتطبيق حالياً.

- [x] `MyProject/MyProject_WASAPI_V2_MinGW_Build_Fix_v2.patch` — **مفحوص نصياً** — Blob: `73cd991b4897` — راجع القسم 30؛ قورنت التغييرات مع مصدر V2 وسجلات البناء.
- [x] `MyProject/ORIGINAL_ARCHIVE_SHA256.txt` — **مفحوص نصياً** — Blob: `d5a0d8dce147` — راجع القسم 30؛ يحتوي بصمة الأرشيف فقط، ولا يحتوي الأرشيف أو manifest مدخلاته.
- [x] `MyProject/PROJECT_SHA256SUMS.txt` — **مفحوص ومتحقق جزئياً حسابياً** — Blob: `88532399b73f` — راجع القسم 35؛ 10 إدخالات تخص reference_artifacts تطابقت، وباقي manifest لم يُعاد حسابه بعد.
- [x] `MyProject/REPAIR_CHANGES.diff` — **مفحوص 100% نصياً** — Blob: `ef2b5045f9ab` — راجع القسم 30؛ طوبقت الإصلاحات الستة مع التقرير والمصدر.
- [x] `MyProject/patch.log` — **مفحوص 100% نصياً** — Blob: `796b560f7cb0` — راجع القسم 30؛ سجل أداة تاريخي وليس patch قابلاً لإعادة التطبيق.

### F. ملفات Object/Executable في جذر المشروع

نواتج تنفيذية/ثنائية موجودة في جذر المشروع. لا تعامل كمصدر نصي؛ تمت مراجعتها وفق نوعها وبنيتها وبصماتها وعلاقتها بنظائر reference_artifacts ومخرجات build/. إغلاق الجرد لا يثبت سلسلة المنشأ من الأرشيف أو أمر البناء؛ يبقى هذا القيد موثقاً في INV-0005 والقسم 38.

- [x] `MyProject/audio_dsp.o` — **مفحوص وفق نوعه** — Blob: `93c812a4a4a6` — COFF AMD64، 44 sections، 150 symbol-table entries، timestamp=0، بلا DWARF/debug sections؛ يطابق بايتياً نسخة reference_artifacts ويختلف عن build objects ذات debug info. راجع القسم 38؛ provenance الأرشيف ما زال مفتوحاً في INV-0005.
- [x] `MyProject/audio_engine.o` — **مفحوص وفق نوعه** — Blob: `d02fb1d4b649` — COFF AMD64، 41 sections، 266 symbol-table entries، timestamp=0، بلا debug sections؛ رموزه تتضمن وظائف Engine/mix/voice/ambient. يطابق reference_artifacts ويختلف عن native/headless build objects. راجع القسم 38 وINV-0005.
- [x] `MyProject/audio_legacy.o` — **مفحوص وفق نوعه** — Blob: `b90c4d0e2c16` — COFF AMD64، 19 sections، 110 symbol-table entries، timestamp=0، بلا debug sections؛ يحتوي أغلفة API القديمة ويرتبط برموز المحرك/التزامن. يطابق reference_artifacts ويختلف عن build objects. راجع القسم 38 وINV-0005.
- [x] `MyProject/audio_tests.exe` — **مفحوص وفق نوعه** — Blob: `029fb964c45e` — PE32+ AMD64 Console، 9 sections، timestamp PE=`2027-01-01T15:42:34Z`، بلا debug directory؛ يستورد MinGW/GCC runtime ولا يستورد `ole32.dll`، وتظهر strings لأسماء ملفات المحرك والاختبار. يطابق reference_artifacts ويختلف عن CMake build executable. لم يثبت تشغيل نسخة الجذر؛ راجع القسم 38.
- [x] `MyProject/audio_tests_audit.exe` — **مفحوص وفق نوعه** — Blob: `6c268acd3d4a` — PE32+ AMD64 Console، 18 sections، timestamp PE=`2027-01-01T15:32:48Z`؛ يحمل DWARF/source paths وmetadata `GNU C++17 16.2.0 -g -O1`، لكن لا يوجد target بهذا الاسم في CMakeLists/build.ninja ولا سجل تشغيل معروف. يطابق reference_artifacts؛ راجع القسم 38.
- [x] `MyProject/audio_tests_san.exe` — **مفحوص وفق نوعه** — Blob: `82e7a20c45c7` — PE32+ AMD64 Console، 14 sections، timestamp PE=`2027-01-01T15:33:00Z`؛ يعتمد `libclang_rt.asan_dynamic-x86_64.dll` و`libc++.dll`، مع مؤشرات ASan وبعض UBSan handlers ومسارات Clang64. لا يوجد target CMake أو سجل تشغيل معروف، ولا دليل كافٍ على تفعيل LeakSanitizer. يطابق reference_artifacts؛ راجع القسم 38.
- [x] `MyProject/audio_wasapi.o` — **مفحوص وفق نوعه** — Blob: `9c6faec25b8f` — COFF AMD64، 35 sections، 192 symbol-table entries، timestamp=0، بلا debug sections؛ رموز/مراجع COM تتضمن `IMMNotificationClient` و`IAudioClient` و`IAudioRenderClient` واستدعاءات COM/WASAPI فعلية، ما يميزه عن Headless stub في build/. يطابق reference_artifacts؛ راجع القسم 38 وINV-0005.
- [x] `MyProject/wasapi_smoke_test.exe` — **مفحوص وفق نوعه** — Blob: `c8d1426e4e8e` — PE32+ AMD64 Console، 9 sections، timestamp PE=`2027-01-01T15:42:47Z`؛ يستورد `ole32.dll` إلى جانب MinGW/GCC runtime، وتظهر strings لملف `wasapi_smoke_test.cpp`. يطابق reference_artifacts ويختلف عن CMake build executable؛ لم يثبت تشغيل نسخة الجذر. راجع القسم 38.

### G. نواتج البناء المولّدة داخل build/

ملفات CMake/Ninja وملفات object وexecutables وسجلات CTest المولّدة. تخضع لمراجعة مصدرها وقابليتها لإعادة التوليد، لا لتدقيق سطر برمجي يدوي.

- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeCache.txt` — **مفحوص كبيانات إعداد مولّدة** — Blob: `c0264c564eba` — مسارات مطلقة مرتبطة بالنسخة المحلية؛ راجع القسم 32.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeCCompiler.cmake` — **مفحوص كبيانات compiler مولّدة** — Blob: `f45ddeb6869b`.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeCXXCompiler.cmake` — **مفحوص كبيانات compiler مولّدة** — Blob: `aca52a59b825`.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeDetermineCompilerABI_C.bin` — **مفحوص كـ PE probe مولّد من CMake** — Blob: `87cffb74b27e` — PE32+ AMD64 Console؛ linker 2.47.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeDetermineCompilerABI_CXX.bin` — **مفحوص كـ PE probe مولّد من CMake** — Blob: `78d33a143ecf` — PE32+ AMD64 Console؛ linker 2.47.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeRCCompiler.cmake` — **مفحوص كبيانات RC compiler مولّدة** — Blob: `f0b371e7e9bd`.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeSystem.cmake` — **مفحوص كبيانات نظام مولّدة** — Blob: `4a4b1fe93e5e`.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CompilerIdC/CMakeCCompilerId.c` — **مفحوص كقالب CMake مولّد لتحديد المترجم** — Blob: `baf4c90096dd`.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CompilerIdC/a.exe` — **مفحوص كـ CompilerId probe** — Blob: `f397d962e908` — PE32+ AMD64 Console.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CompilerIdCXX/CMakeCXXCompilerId.cpp` — **مفحوص كقالب CMake مولّد لتحديد المترجم** — Blob: `5f5d4357e092`.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CompilerIdCXX/a.exe` — **مفحوص كـ CompilerId probe** — Blob: `574f54028264` — PE32+ AMD64 Console.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/CMakeConfigureLog.yaml` — **مفحوص** — Blob: `e46d87863733` — compiler identification وABI checks موثقة.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/CTestScript.cmake` — **مفحوص** — Blob: `1f6449560de3` — dashboard script مولّد ولم يثبت تشغيله.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/InstallScripts.json` — **مفحوص** — Blob: `54f1ddf880c3`.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/TargetDirectories.txt` — **مفحوص** — Blob: `f199a2c9e5f1` — targets الفعلية مميزة عن CTest dashboard targets.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine.dir/audio_dsp.cpp.obj` — **مفحوص كـ COFF object** — Blob: `5e3ac568628a` — AMD64، GNU C++17 16.2.0، DWARF debug sections.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine.dir/audio_engine.cpp.obj` — **مفحوص كـ COFF object** — Blob: `7a20572dac7f` — AMD64، GNU C++17 16.2.0، DWARF debug sections.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine.dir/audio_legacy.cpp.obj` — **مفحوص كـ COFF object** — Blob: `216751cddb69` — AMD64، GNU C++17 16.2.0.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine.dir/audio_wasapi.cpp.obj` — **مفحوص كـ COFF object** — Blob: `ca42e05d8c7d` — AMD64، GNU C++17 16.2.0؛ native WASAPI compilation.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine_headless.dir/audio_dsp.cpp.obj` — **مفحوص كـ COFF object** — Blob: `5e3ac568628a` — مطابق بايتياً لـ audio_engine/audio_dsp object.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine_headless.dir/audio_engine.cpp.obj` — **مفحوص كـ COFF object** — Blob: `7b09f67ab8f0` — AMD64، GNU C++17 16.2.0؛ يختلف عن native Engine object.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine_headless.dir/audio_legacy.cpp.obj` — **مفحوص كـ COFF object** — Blob: `33066f4bca3f` — AMD64، GNU C++17 16.2.0؛ يختلف Blob عن native object.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine_headless.dir/audio_wasapi.cpp.obj` — **مفحوص كـ COFF object** — Blob: `3a58ef39156e` — AMD64؛ 47 sections و137 symbols، أصغر بكثير من native WASAPI object.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_tests.dir/audio_tests.cpp.obj` — **مفحوص كـ COFF object** — Blob: `aac3bd2b40a0` — AMD64، GNU C++17 16.2.0؛ يُبنى مع AUDIO_EXTERNAL_BACKEND.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/cmake.check_cache` — **مفحوص كملف تحقق cache مولّد** — Blob: `56c437b9b7ac` — لا يحمل سوى تعليق توليد CMake.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/miniaudio_fader_tests.dir/miniaudio_fader_tests.c.obj` — **مفحوص كـ COFF object** — Blob: `cda70e7ed51f` — AMD64، GNU C11 16.2.0، `-O0` وDWARF.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/rules.ninja` — **مفحوص** — Blob: `ecbf670d7b73` — أوامر compile/link مطلقة إلى UCRT64 GCC/G++.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/wasapi_auto_diagnostic_test.dir/wasapi_auto_diagnostic_test.cpp.obj` — **مفحوص كـ COFF object** — Blob: `f613bca15dc1` — AMD64، GNU C++17 16.2.0.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/wasapi_diagnostic_test.dir/wasapi_diagnostic_test.cpp.obj` — **مفحوص كـ COFF object** — Blob: `7dd53b8d4431` — AMD64، GNU C++17 16.2.0.
- [x] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/wasapi_smoke_test.dir/wasapi_smoke_test.cpp.obj` — **مفحوص كـ COFF object** — Blob: `2480d3dcb0fd` — AMD64، GNU C++17 16.2.0.
- [x] `MyProject/build/windows-wasapi-diagnostic/CTestTestfile.cmake` — **مفحوص** — Blob: `86af6d4feaba` — يسجل اختبارين فقط.
- [x] `MyProject/build/windows-wasapi-diagnostic/DartConfiguration.tcl` — **مفحوص** — Blob: `cf79df38b176` — dashboard metadata محلي.
- [x] `MyProject/build/windows-wasapi-diagnostic/Testing/Temporary/CTestCostData.txt` — **مفحوص** — Blob: `d4060b2261d1`.
- [x] `MyProject/build/windows-wasapi-diagnostic/Testing/Temporary/LastTest.log` — **مفحوص** — Blob: `4a1181f0b9e5` — سجل CTest تاريخي؛ 10,690 فحص محرك وfader PASS.
- [x] `MyProject/build/windows-wasapi-diagnostic/Testing/Temporary/LastTestRun/cdc50d26bb4b89118d998b5f5d843a21.stamp` — **مفحوص** — Blob الفارغ `e69de29bb2d1`.
- [x] `MyProject/build/windows-wasapi-diagnostic/Testing/Temporary/LastTestRun/da37b6489af27208cf42a614be224afc.stamp` — **مفحوص** — Blob الفارغ `e69de29bb2d1`.
- [x] `MyProject/build/windows-wasapi-diagnostic/audio_tests.exe` — **مفحوص كـ PE executable** — Blob: `97e4b3f0b6d3` — PE32+ AMD64 Console؛ links headless library.
- [x] `MyProject/build/windows-wasapi-diagnostic/build.ninja` — **مفحوص** — Blob: `f7218829489e` — compile graph/flags/link targets موثقة.
- [x] `MyProject/build/windows-wasapi-diagnostic/cmake_install.cmake` — **مفحوص** — Blob: `4274b39a8c41` — لا تظهر file(INSTALL) directives.
- [x] `MyProject/build/windows-wasapi-diagnostic/libaudio_engine.a` — **مفحوص كـ GNU COFF archive** — Blob: `d19aaad90b31` — يضم أربعة object members للمسار native.
- [x] `MyProject/build/windows-wasapi-diagnostic/libaudio_engine_headless.a` — **مفحوص كـ GNU COFF archive** — Blob: `4de6c0e1d6d0` — يضم أربعة object members لمسار Headless.
- [x] `MyProject/build/windows-wasapi-diagnostic/miniaudio_fader_tests.exe` — **مفحوص كـ PE executable** — Blob: `4ab0ab791d1a` — PE32+ AMD64 Console؛ C11 test binary.
- [x] `MyProject/build/windows-wasapi-diagnostic/wasapi_auto_diagnostic_test.exe` — **مفحوص كـ PE executable** — Blob: `53c0f9d4a070` — PE32+ AMD64 Console؛ WASAPI/COM imports.
- [x] `MyProject/build/windows-wasapi-diagnostic/wasapi_diagnostic_test.exe` — **مفحوص كـ PE executable** — Blob: `1a9b15b45f72` — PE32+ AMD64 Console؛ WASAPI/COM imports.
- [x] `MyProject/build/windows-wasapi-diagnostic/wasapi_smoke_test.exe` — **مفحوص كـ PE executable** — Blob: `9a58e8776948` — PE32+ AMD64 Console؛ WASAPI/COM imports.

### H. الأصول المرجعية

ملفات محفوظة للمقارنة المرجعية، بما فيها artifacts ثنائية وملف تعريف/بصمات.

- [x] `MyProject/reference_artifacts/README_AR.md` — **مفحوص 100% توثيقياً وبصمةً** — Blob: `9f674db8ef53` — SHA-256 مطابق لـ PROJECT_SHA256SUMS؛ منشأ النقل من الأرشيف لم يُتحقق منه.
- [x] `MyProject/reference_artifacts/SHA256SUMS.txt` — **مفحوص ومتحقق حسابياً** — Blob: `8ae675cdbf6b` — العناصر التسعة (README + 8 binaries) تطابق جميع SHA-256 المحسوبة؛ بصمة ملف القائمة نفسها مطابقة في PROJECT_SHA256SUMS.
- [x] `MyProject/reference_artifacts/audio_dsp.o` — **مفحوص ومتحقق حسابياً** — Blob مطابق لنسخة الجذر؛ COFF AMD64؛ SHA-256 مطابق للـ reference manifest وPROJECT_SHA256SUMS؛ نسخة الجذر مطابقة بايتياً.
- [x] `MyProject/reference_artifacts/audio_engine.o` — **مفحوص ومتحقق حسابياً** — Blob مطابق لنسخة الجذر؛ COFF AMD64؛ SHA-256 مطابق للـ reference manifest وPROJECT_SHA256SUMS؛ نسخة الجذر مطابقة بايتياً.
- [x] `MyProject/reference_artifacts/audio_legacy.o` — **مفحوص ومتحقق حسابياً** — Blob مطابق لنسخة الجذر؛ COFF AMD64؛ SHA-256 مطابق للـ reference manifest وPROJECT_SHA256SUMS؛ نسخة الجذر مطابقة بايتياً.
- [x] `MyProject/reference_artifacts/audio_tests.exe` — **مفحوص ومتحقق حسابياً** — Blob مطابق لنسخة الجذر؛ PE32+ AMD64؛ SHA-256 مطابق للـ reference manifest وPROJECT_SHA256SUMS؛ نسخة الجذر مطابقة بايتياً.
- [x] `MyProject/reference_artifacts/audio_tests_audit.exe` — **مفحوص ومتحقق حسابياً** — Blob مطابق لنسخة الجذر؛ PE32+ AMD64؛ SHA-256 مطابق للـ reference manifest وPROJECT_SHA256SUMS؛ نسخة الجذر مطابقة بايتياً.
- [x] `MyProject/reference_artifacts/audio_tests_san.exe` — **مفحوص ومتحقق حسابياً** — Blob مطابق لنسخة الجذر؛ PE32+ AMD64؛ SHA-256 مطابق للـ reference manifest وPROJECT_SHA256SUMS؛ نسخة الجذر مطابقة بايتياً.
- [x] `MyProject/reference_artifacts/audio_wasapi.o` — **مفحوص ومتحقق حسابياً** — Blob مطابق لنسخة الجذر؛ COFF AMD64؛ SHA-256 مطابق للـ reference manifest وPROJECT_SHA256SUMS؛ نسخة الجذر مطابقة بايتياً.
- [x] `MyProject/reference_artifacts/wasapi_smoke_test.exe` — **مفحوص ومتحقق حسابياً** — Blob مطابق لنسخة الجذر؛ PE32+ AMD64؛ SHA-256 مطابق للـ reference manifest وPROJECT_SHA256SUMS؛ نسخة الجذر مطابقة بايتياً.

### I. نتائج الاختبارات الموجودة على فرع V3

سجلات البيئة والبناء والتشغيل والملخصات المرفوعة على فرع V3.

- [x] `MyProject/test-results/windows-wasapi-20270101-184050/00_environment.txt` — **مفحوص** — Blob: `a673e17a67a6` — MSYS2 UCRT64 / GCC-G++ 16.2.0 / Windows x64.
- [x] `MyProject/test-results/windows-wasapi-20270101-184050/01_audio_devices_before.txt` — **مفحوص** — Blob: `1c8144cc4fae` — لقطة أجهزة قبل V1.
- [x] `MyProject/test-results/windows-wasapi-20270101-184050/01_build.txt` — **مفحوص** — Blob: `94efe730fdc4` — 18 خطوة build اكتملت.
- [x] `MyProject/test-results/windows-wasapi-20270101-184050/01_cmake_configure.txt` — **مفحوص** — Blob: `1d87c4fe9142` — Configure ناجح / Threads found.
- [x] `MyProject/test-results/windows-wasapi-20270101-184050/02_offline_tests.txt` — **مفحوص** — Blob: `27f4f68087bb` — CTest 2/2.
- [x] `MyProject/test-results/windows-wasapi-20270101-184050/03_wasapi_runtime.txt` — **مفحوص** — Blob: `729fd721c802` — WASAPI_DIAGNOSTIC_V1; Phase2 disconnect skipped; recovery=0; INCONCLUSIVE.
- [x] `MyProject/test-results/windows-wasapi-20270101-184050/04_console_transcript.txt` — **مفحوص** — Blob: `560dc3495768` — يتضمن إدخالات المستخدم وتخطي Phase2 وقبول D في Phase3.
- [x] `MyProject/test-results/windows-wasapi-20270101-184050/05_audio_devices_after.txt` — **مفحوص** — Blob: `8f09d5fc6d14` — لقطة أجهزة بعد V1؛ لا تثبت التبديل السابق أو حدوث recovery.
- [x] `MyProject/test-results/windows-wasapi-20270101-184050/06_summary.txt` — **مفحوص** — Blob: `6743d3771014` — BASIC_TESTS_PASS / HOTSWAP_RESULT=INCONCLUSIVE_NO_RECOVERY_COUNTER.
- [x] `MyProject/test-results/windows-wasapi-20270101-190635/00_environment.txt` — **مفحوص** — Blob: `93883251b192` — MSYS2 UCRT64 / GCC-G++ 16.2.0.
- [x] `MyProject/test-results/windows-wasapi-20270101-190635/01_audio_devices_before.txt` — **مفحوص** — Blob: `76267aa8a3f4` — لقطة PnP قبل محاولة البناء.
- [x] `MyProject/test-results/windows-wasapi-20270101-190635/01_build.txt` — **مفحوص** — Blob: `17da7c3a154d` — compile fail: incomplete IAudioMeterInformation + enum warnings.
- [x] `MyProject/test-results/windows-wasapi-20270101-190635/01_cmake_configure.txt` — **مفحوص** — Blob: `c7fc79d7a823` — configure مختصر؛ build هو الذي فشل.
- [x] `MyProject/test-results/windows-wasapi-20270101-195720/00_environment.txt` — **مفحوص** — Blob: `51785b765e68` — MSYS2 UCRT64 / GCC-G++ 16.2.0.
- [x] `MyProject/test-results/windows-wasapi-20270101-195720/01_audio_devices_before.txt` — **مفحوص** — Blob: `761272414982` — لقطة PnP قبل محاولة البناء.
- [x] `MyProject/test-results/windows-wasapi-20270101-195720/01_build.txt` — **مفحوص** — Blob: `29982bf03445` — 20 خطوة بدأت؛ فشل compile على IAudioMeterInformation incomplete.
- [x] `MyProject/test-results/windows-wasapi-20270101-195720/01_cmake_configure.txt` — **مفحوص** — Blob: `1db9d6709d5f` — Configure وABI checks ناجحة؛ الفشل لاحق في build.
- [x] `MyProject/test-results/windows-wasapi-20270101-200541/00_environment.txt` — **مفحوص** — Blob: `454efa08933e` — MSYS2 UCRT64 / GCC-G++ 16.2.0 / Windows x64.
- [x] `MyProject/test-results/windows-wasapi-20270101-200541/01_audio_devices_before.txt` — **مفحوص** — Blob: `67e48e6be615` — لقطة قبل التشغيل؛ Realtek default endpoint.
- [x] `MyProject/test-results/windows-wasapi-20270101-200541/01_build.txt` — **مفحوص** — Blob: `ac1e57f74d72` — سجل incremental يبين ربط fader وinteractive targets فقط؛ لا يثبت وحده إعادة بناء V2 auto executable.
- [x] `MyProject/test-results/windows-wasapi-20270101-200541/01_cmake_configure.txt` — **مفحوص** — Blob: `c7fc79d7a823` — configure output مقتضب؛ source runtime banner هو V2.
- [x] `MyProject/test-results/windows-wasapi-20270101-200541/02_offline_tests.txt` — **مفحوص** — Blob: `72faff781c66` — CTest 2/2 فقط.
- [x] `MyProject/test-results/windows-wasapi-20270101-200541/03_wasapi_auto_runtime.txt` — **مفحوص** — Blob: `8f2acdcacca6` — V2; no transition; recovery=0; BASIC_RESULT=PASS فقط.
- [x] `MyProject/test-results/windows-wasapi-20270101-200541/04_console_transcript.txt` — **مفحوص** — Blob: `8f2acdcacca6` — مطابق بايتياً لسجل runtime؛ ليس تأكيداً مستقلاً.
- [x] `MyProject/test-results/windows-wasapi-20270101-200541/05_audio_devices_after.txt` — **مفحوص** — Blob: `486793f2188e` — مطابق لقطة البداية عدا CapturedAt؛ endpoint وحالة الأجهزة نفسها.
- [x] `MyProject/test-results/windows-wasapi-20270101-200541/06_summary.txt` — **مفحوص** — Blob: `1ad384b82537` — V2 INCONCLUSIVE; backend basic health passed.
- [x] `MyProject/test-results/windows-wasapi-20270101-200541/07_upload_this.txt` — **مفحوص** — Blob: `7ec5eb90fda2` — bundle يجمع 9 ملفات فردية؛ runtime/transcript مكرران؛ لا يعد دليلاً جديداً مستقلاً.

### J. ملفات نتائج الاختبار الموجودة فقط على main (33 ملفاً)

هذه الملفات ليست ضمن لقطة فرع V3، لكنها جزء من مواد المشروع الحالية ويجب فحصها وربطها بنسخ المصدر التي أنتجتها.

- [x] `MyProject/test-results/windows-wasapi-20270101-203846/00_environment.txt` — **مفحوص وفق نوعه** — main Blob: `6cfcb8fbfd7b` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203846/01_audio_devices_before.txt` — **مفحوص وفق نوعه** — main Blob: `50a56f5dd8d4` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203846/01_cmake_configure.txt` — **مفحوص وفق نوعه** — main Blob: `f918b9dcceb0` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203948/00_environment.txt` — **مفحوص وفق نوعه** — main Blob: `6a37835ece45` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203948/01_audio_devices_before.txt` — **مفحوص وفق نوعه** — main Blob: `4ed07688fbe6` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203948/01_build.txt` — **مفحوص وفق نوعه** — main Blob: `4e3039a28047` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203948/01_cmake_configure.txt` — **مفحوص وفق نوعه** — main Blob: `4fe659bdf975` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203948/02_offline_tests.txt` — **مفحوص وفق نوعه** — main Blob: `6e628ca6c0c6` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203948/03_wasapi_auto_runtime.txt` — **مفحوص وفق نوعه** — main Blob: `c6101eaee818` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203948/04_console_transcript.txt` — **مفحوص وفق نوعه** — main Blob: `c6101eaee818` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203948/05_audio_devices_after.txt` — **مفحوص وفق نوعه** — main Blob: `74ef46e3e3c0` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203948/06_summary.txt` — **مفحوص وفق نوعه** — main Blob: `003c1850d866` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-203948/07_upload_this.txt` — **مفحوص وفق نوعه** — main Blob: `23ffa2cfb414` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-204714/00_environment.txt` — **مفحوص وفق نوعه** — main Blob: `410bd463219c` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-204714/01_audio_devices_before.txt` — **مفحوص وفق نوعه** — main Blob: `14c392f2ab26` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-204714/01_build.txt` — **مفحوص وفق نوعه** — main Blob: `4e3039a28047` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-204714/01_cmake_configure.txt` — **مفحوص وفق نوعه** — main Blob: `c7fc79d7a823` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-204714/02_offline_tests.txt` — **مفحوص وفق نوعه** — main Blob: `850a90e0c829` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-204714/03_wasapi_auto_runtime.txt` — **مفحوص وفق نوعه** — main Blob: `a842e41979c9` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-204714/04_console_transcript.txt` — **مفحوص وفق نوعه** — main Blob: `a842e41979c9` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-204714/05_audio_devices_after.txt` — **مفحوص وفق نوعه** — main Blob: `cc8b9b392409` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-204714/06_summary.txt` — **مفحوص وفق نوعه** — main Blob: `b147f21ecfb6` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-204714/07_upload_this.txt` — **مفحوص وفق نوعه** — main Blob: `462c8f7b7110` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-205244/00_environment.txt` — **مفحوص وفق نوعه** — main Blob: `d8c6456a4244` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-205244/01_audio_devices_before.txt` — **مفحوص وفق نوعه** — main Blob: `4a08163f97a2` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-205244/01_build.txt` — **مفحوص وفق نوعه** — main Blob: `b65be4cb28bc` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-205244/01_cmake_configure.txt` — **مفحوص وفق نوعه** — main Blob: `405cee0cb617` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-205244/02_offline_tests.txt` — **مفحوص وفق نوعه** — main Blob: `b45f45a2d8f3` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-205244/03_wasapi_auto_runtime.txt` — **مفحوص وفق نوعه** — main Blob: `202f936bf465` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-205244/04_console_transcript.txt` — **مفحوص وفق نوعه** — main Blob: `202f936bf465` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-205244/05_audio_devices_after.txt` — **مفحوص وفق نوعه** — main Blob: `6cd3f291ebd8` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-205244/06_summary.txt` — **مفحوص وفق نوعه** — main Blob: `854f35275758` — راجع القسم 37.
- [x] `MyProject/test-results/windows-wasapi-20270101-205244/07_upload_this.txt` — **مفحوص وفق نوعه** — main Blob: `9b606f84566a` — راجع القسم 37.

## 7. التدقيق الفني التفصيلي — `MyProject/CMakeLists.txt`

**الحالة: مكتمل 100%** — تمت مراجعة محتوى الملف كاملاً (الأسطر الفعلية 1–98)، وتتبع تعريف جميع الأهداف والشروط وروابطها، والتحقق من الاستخدام الفعلي لتعريفات البناء في ملفات المصدر ذات الصلة. لم يُعدّل ملف CMake أثناء التدقيق.

**مرجع النسخة المفحوصة:** فرع `comprehensive-code-review`، Blob SHA: `3341a76515b713f34a4f7a6bc0b29f5762cc9de3`.

### 7.1 تغطية المراجعة

| النطاق | موضوع التدقيق | النتيجة |
|---|---|---|
| 1–5 | الحد الأدنى لـ CMake، تعريف المشروع، CTest، Threads | مكتمل؛ لا خلل مؤكد في الترتيب أو الربط الأساسي. |
| 7–12 | معايير C11 وC++17 وإيقاف امتدادات المترجم | مكتمل؛ الإعدادات صريحة ومناسبة لمحتوى المشروع الحالي. |
| 14–19 | قائمة مصادر Audio Engine | مكتمل؛ كل ملفات المصدر الأربعة المحددة موجودة، وملف WASAPI يحوي مساراً احتياطياً غير Windows. |
| 21–30 | المكتبة الأساسية وربط Threads وWASAPI | مكتمل؛ ربط `ole32` و`uuid` مع مسار Windows، وتعريف backend خارجي على غير Windows. |
| 32–36 | مكتبة headless المخصصة للاختبارات | مكتمل؛ تُبنى من المصادر نفسها مع تعطيل backend الأصلي. |
| 38–46 | تحذيرات المترجم للمكتبتين | مكتمل؛ الإعداد الحالي أساسي وليس ملف تحذيرات صارماً. |
| 48–70 | أدوات WASAPI الثلاثة على Windows وربطها | مكتمل؛ الأهداف محددة على Windows، لكنها لا تملك خيار بناء مستقل. |
| 72–78 | هدف اختبارات Audio Engine | مكتمل؛ يُنشأ الهدف خارج شرط `BUILD_TESTING`. |
| 80–93 | اختبارات miniaudio fader واعتمادياتها | مكتمل؛ ربط Threads وdl وm مشروط بالنظام، والتعطيل التحسيني `-O0` / `/Od` مقصود ومشروح. |
| 95–98 | تسجيل اختبارات CTest | مكتمل؛ يسجل اختبارين فقط، ولا يحيط شرط `BUILD_TESTING` بإنشاء أهداف الاختبار. |

### 7.2 تتبع الترابط مع ملفات المشروع

- `audio_wasapi.cpp`: شرط `defined(_WIN32) && !defined(AUDIO_EXTERNAL_BACKEND)` في بداية الملف يطابق اختيار CMake؛ وفي النهاية يوجد تنفيذ احتياطي لـ `createOsBackend()` يعيد `nullptr` عندما يكون backend الأصلي معطلاً. لذلك لا يُطلب ربط واجهات WASAPI في مكتبة headless أو في بناء غير Windows.
- `audio_engine.cpp`: يرفض `useOsBackend=true` عندما لا يكون backend الأصلي متاحاً، ثم يستدعي `createOsBackend()` في مسار Windows الحقيقي. هذا يتفق مع فصل المكتبتين.
- `audio_tests.cpp`: يعرّف `AUDIO_EXTERNAL_BACKEND` محلياً عند غياب التعريف قبل إدخال `audio_internal.h`؛ لذا لا يبدو أن نشر التعريف من مكتبة headless إلى جميع المستهلكين مطلوب لهذا الاختبار.
- `audio.h` و`audio_internal.h`: لا يستخدمان `AUDIO_EXTERNAL_BACKEND` في واجهاتهما أو تعريفاتهما الحالية؛ الاستخدام الذي تم العثور عليه داخل ملفات التنفيذ.
- `wasapi_auto_diagnostic_test.cpp`: يستخدم واجهات COM وخصائص endpoints و`PROPVARIANT`، ويشمل رؤوس Windows ذات الصلة؛ هدفه يربط `ole32` و`uuid` و`propsys`.
- `tools/run-windows-wasapi-diagnostic.sh`: يطلب بناء أهداف WASAPI الثلاثة واختباري offline صراحةً، ولذلك سيظل سير العمل اليدوي الحالي قادراً على بنائها عند توفير خيار بناء مستقل مستقبلاً.
- `README_AR.md`: يشرح البناء العام بواسطة `cmake --build --parallel`، ويصف WASAPI diagnostics كأدوات اختبار على Windows.

### 7.3 الملاحظات الفنية المسجلة

| المعرّف | الأسطر | التصنيف / الأولوية | النتيجة والأثر | الحل المقترح | الحالة |
|---|---|---|---|---|---|
| CR-CMAKE-0001 | 72–78، 81–98 | خلل في فصل الاختبارات / متوسطة | `BUILD_TESTING` يتحكم هنا في استدعاءات `add_test()` فقط؛ بينما `audio_tests` و`miniaudio_fader_tests` أُنشئا خارج الشرط. بالتالي، عند `-DBUILD_TESTING=OFF` لا يتم تسجيلهما في CTest، لكنهما يظلان هدفين ضمن البناء الافتراضي. | وضع إنشاء أهداف اختبارات offline وتسجيلها داخل شرط متسق مع `BUILD_TESTING`، أو إضافة خيار مشروع واضح مثل `AUDIO_BUILD_TESTS`. يجب الحفاظ على إمكانية بناء الأهداف صراحةً عند طلبها. | مفتوحة — لا تعديل قبل مراجعة التصميم. |
| CR-CMAKE-0002 | 48–70 | قصور في التحكم بأدوات التشخيص / متوسطة | جميع أهداف `wasapi_smoke_test` و`wasapi_diagnostic_test` و`wasapi_auto_diagnostic_test` تُنشأ دائماً على Windows، ولا يوجد خيار CMake مستقل لتعطيلها في بناء إنتاجي. | إضافة خيار مستقل مثل `AUDIO_BUILD_WASAPI_DIAGNOSTICS`، وتحديث سكربت التشخيص ليطلب تفعيله عند الحاجة. لا ينبغي إخفاؤها خلف `BUILD_TESTING` دون التأكد من أن سكربت المستخدم يفعّل الخيار. | مفتوحة — قرار تصميمي. |
| CR-CMAKE-0003 | 48–70، 95–98 | حدّ في تغطية CTest / معلوماتية | أهداف WASAPI أدوات تنفيذية مبنية على Windows، لكنها غير مسجلة بواسطة `add_test`. الاختباران الوحيدان المسجلان في CTest هما `audio_engine_tests` و`miniaudio_fader_tests`. لذلك نتيجة CTest 2/2 لا تعني أن WASAPI smoke/diagnostics قد نُفذت أو اجتازت اختباراً. هذا متوافق مع كون بعض الاختبارات تتطلب جهازاً مادياً أو تفاعلاً يدوياً، لكنه يجب أن يبقى واضحاً في تقارير الاختبار. | إبقاء الاختبارات العتادية خارج CTest الافتراضي إن كان ذلك مقصوداً، مع تسمية واضحة بأنها اختبارات منفصلة. يمكن لاحقاً إضافة خيار opt-in لتشغيل الاختبار الآلي فقط على أجهزة Windows المؤهلة. | موثق — حدّ معروف، وليس عيباً في تشغيل المحرك بحد ذاته. |
| CR-CMAKE-0004 | 29، 35 | تسريب تعريف بناء إلى واجهة المستهلك / منخفضة | `AUDIO_EXTERNAL_BACKEND` يضاف باستخدام النطاق `PUBLIC`، فينتقل إلى كل هدف يربط المكتبة. فحص الترويسات العامة والداخلية الحالية لم يجد اعتماداً عليه، كما أن `audio_tests.cpp` يعرّفه محلياً عند الحاجة. هذا يجعل التعريف تفصيلاً تنفيذياً مكشوفاً للمستهلكين دون ضرورة مثبتة. | تحويله إلى `PRIVATE` للمكتبتين بعد التأكد من عدم وجود مستهلك آخر خارج الملفات المتاحة يعتمد على انتشاره. | مفتوحة — تغيير منخفض المخاطر يحتاج تحققاً. |
| CR-CMAKE-0005 | 14–19، 22–35 | تكرار بناء / تحسين منخفضة | على الأنظمة غير Windows، كل من `audio_engine` و`audio_engine_headless` يُبني من قائمة المصادر نفسها، ويحصل كلاهما على `AUDIO_EXTERNAL_BACKEND` وبخيارات التحذير نفسها؛ لذلك ينتج تجميع مكتبتين ثابتتين متقاربتين/متطابقتين وظيفياً مع مضاعفة عمل البناء. على Windows يختلفان عمداً: أصلية مقابل headless. | دراسة جعل `audio_engine_headless` اسماً مستعاراً أو إعادة استخدام هدف واحد على غير Windows، مع المحافظة على أسماء الأهداف وسلوك الواجهات الذي يعتمد عليه السكربت والمستهلكون. | مفتوحة — تحسين اختياري. |
| CR-CMAKE-0006 | 38–46، 61–69، 74–78، 87–93 | قصور في صرامة الفحص / منخفضة | إعدادات التحذير الحالية هي `-Wall -Wextra -Wpedantic` أو `/W4`. لا يوجد خيار صريح لملف تحذيرات أشد مثل conversion/sign-conversion/shadow/undef/format، ولا خيار مركزي لتشغيل محلل ثابت أو sanitizer من إعداد CMake. هذا لا يثبت وجود خطأ في الكود؛ لكنه يجعل جودة التغطية مرتبطة بإعدادات خارج CMake. | إنشاء خيار اختياري مثل `AUDIO_ENABLE_STRICT_WARNINGS` بخصائص مخصصة لكل عائلة مترجمات، وخيار منفصل لـ sanitizers/analyzer حين يدعمها المترجم. لا نجعل `-Werror` إلزامياً افتراضياً لكل المترجمات. | مفتوحة — اقتراح تحسين. |
| CR-CMAKE-0007 | 23، 34 | تسريب مسار التضمين الداخلي / منخفضة | مجلد المشروع بأكمله يعلن `PUBLIC`، ما يجعل `audio_internal.h` و`miniaudio.h` وسائر الملفات الموجودة في الجذر قابلة للتضمين من مستهلكي الهدف، بينما واجهة المحرك الظاهرة هي `audio.h`. لا يوجد حالياً فصل مجلد `include/` عن مصادر التنفيذ. | عند استقرار الواجهة، فصل الترويسات العامة في مجلد مخصص واستخدام مسارات `BUILD_INTERFACE` و`INSTALL_INTERFACE`، وإبقاء مجلد التنفيذ خاصاً. | مفتوحة — تحسين معماري لاحق. |

### 7.4 نقاط تم التحقق من سلامتها ضمن نطاق هذا الملف

- تعيين C11 وC++17 مع `*_STANDARD_REQUIRED ON` وإيقاف امتدادات المترجم صريح ومتسق مع كون المشروع يجمع C وC++.
- `Threads::Threads` مربوط بالمكتبتين كاعتمادية عامة، وهو مناسب لأن مكتبات static لا تحزم اعتماديات النظام داخل الأرشيف نفسه، ويجب تمرير اعتماديات الربط إلى المستهلك النهائي.
- اعتماديات WASAPI الأصلية `ole32` و`uuid` محددة للمكتبة الأصلية على Windows، بينما نسخة headless لا تُفعّل ذلك المسار.
- اعتماديات أداة التشخيص الآلية تتضمن `propsys` بالإضافة إلى COM/UUID.
- عدم ربط `avrt` مباشرة لا يظهر خطأً في هذا الملف؛ كود backend يحمل رمز `AvSetMmThreadCharacteristicsW` ديناميكياً عبر `LoadLibrary/GetProcAddress`.
- ربط `m` مشروط بـ `UNIX` في اختبار C، و`${CMAKE_DL_LIBS}` مستخدم بطريقة تسمح بأن يكون فارغاً على الأنظمة التي لا تحتاجه.
- خيار `-O0` أو `/Od` لاختبار fader مقصود ومشروح في التعليق، ولا يُعد خطأً بحد ذاته.
- عدم تسجيل اختبار WASAPI الآلي في CTest ليس خطأً مؤكداً؛ لكنه حد يجب عدم تجاوزه عند تفسير نتيجة CTest.

### 7.5 القرار الخاص بهذا الملف

**تم إغلاق المراجعة الفنية لـ `CMakeLists.txt` بنسبة 100%.** هذا يعني اكتمال فحص محتواه وربط أهدافه واعتمادياته وتسجيل الملاحظات، ولا يعني أن المشكلات المفتوحة قد أُصلحت. لم يُغيّر أي كود في هذه الجولة.

**مراجع CMake الرسمية المستخدمة للتحقق من السلوك:**
- CTest و`BUILD_TESTING`: https://cmake.org/cmake/help/latest/module/CTest.html
- متغير `BUILD_TESTING`: https://cmake.org/cmake/help/latest/variable/BUILD_TESTING.html
- نطاق `PUBLIC/PRIVATE` لتعريفات البناء: https://cmake.org/cmake/help/latest/command/target_compile_definitions.html
- نطاقات الاعتماديات في `target_link_libraries`: https://cmake.org/cmake/help/latest/command/target_link_libraries.html

## 8. التدقيق الفني التفصيلي — `MyProject/audio.h`

**الحالة: مكتمل 100% من ناحية المراجعة الساكنة للواجهة العامة.** تمت قراءة الأسطر 1–177 كاملة، وفحص كل تعريف ونوع وتوقيع دالة وتعليق، ثم تتبع السلوك المرتبط في `audio_dsp.cpp` و`audio_engine.cpp` و`audio_legacy.cpp` و`audio_internal.h`. لم يتم تعديل كود المحرك أو الترويسة أثناء هذه الجولة.

**مرجع النسخة المفحوصة:** فرع `comprehensive-code-review`، Blob SHA: `ec701a6b1041c8d9b87bdca7ad56cf04862792ab`.

> اكتمال المراجعة لا يعني أن جميع المشاكل قد أُصلحت. توجد أدناه مشكلات مؤكدة ومخاطر محتملة وقرارات تصميمية مفتوحة. الفحص السلوكي واختبارات إعادة الإنتاج ستأتي عند ترتيب الإصلاحات.

### 8.1 تغطية الأسطر

| الأسطر | ما تمت مراجعته | النتيجة |
|---|---|---|
| 1–6 | الترويسة والاعتماديات | مكتمل؛ `#pragma once` مستخدم، والملف واجهة C++ وليست واجهة C. |
| 8–20 | الثوابت العامة | مكتمل؛ تمت مقارنة حدود القيم الافتراضية مع حدود التهيئة الفعلية. |
| 22–33 | Enums و`Vec3` و`ListenerState` و`VoiceHandle` | مكتمل؛ ظهرت ملاحظات عن اتساق بيانات المستمع وارتباط المقبض بالمحرك. |
| 35–61 | `SoundBufferView` و`SoundBuffer` و`SoundBufferPtr` | مكتمل؛ تمت مطابقة التحقق من الصحة والنسخ وملكية الذاكرة مع التنفيذ. |
| 62–75 | `AudioConfig` | مكتمل؛ تمت مقارنة القيم الافتراضية بمدى القيم المقبولة وسلوك الأنظمة غير Windows. |
| 76–93 | `EngineStats` و`BackendStage` و`BackendError` | مكتمل؛ تمت مقارنة الإحصاءات بمصدر تحديثها الفعلي. |
| 95–149 | واجهة `Engine` ودورة الحياة والأصوات والـ ambient والرسم | مكتمل؛ تمت مطابقة كل التواقيع الرئيسية مع التنفيذ، بما في ذلك سلوك الطوابير وإدارة الذاكرة. |
| 150–153 | دوال spatial وlimiter | مكتمل؛ تمت مراجعة مدخلات `computeSpatialGains` والاعتماد على بيانات ListenerState. |
| 155–177 | واجهة التوافق القديمة والماكروات العامة | مكتمل؛ تمت مقارنتها بـ `audio_legacy.cpp` وفحص قيود الأحجام والأنواع. |

### 8.2 المشكلات والمخاطر والقيود المسجلة

| المعرّف | الأسطر في audio.h | التصنيف / الأولوية | الدليل والأثر | الحل أو الإجراء المقترح | الحالة |
|---|---|---|---|---|---|
| CR-AUDIOH-0001 | 48–61 | خطر سلامة ذاكرة وتزامن / عالية | `SoundBufferPtr` هو `shared_ptr<const SoundBuffer>`، لكن `SoundBuffer` نفسه struct عام و`samples` وحقول metadata قابلة للتعديل. يستطيع المستدعي الاحتفاظ بـ `shared_ptr<SoundBuffer>` قابل للتعديل ثم تحويل نسخة منه إلى `SoundBufferPtr`. يحتفظ المحرك بالـ pointer داخل الأمر/الصوت ويقرأ البيانات لاحقاً في `mixVoice`. تعديل المتجه أو إعادة تخصيصه بالتوازي قد يسبب data race أو قراءة ذاكرة غير صالحة. const في نسخة shared_ptr لا يلغي وجود mutable aliases أخرى. | الأفضل جعل بيانات SoundBuffer غير قابلة للتعديل بعد الإنشاء فعلياً: أعضاء خاصة، factory/builder ينقل الملكية، وعدم كشف vector mutable. البديل الأقل قوة هو نسخ عميق داخل المحرك عند التسليم. إضافة اختبار يثبت أن تغيير alias خارجي لا يستطيع التأثير على صوت قيد التشغيل. | مفتوحة — أولوية عالية. |
| CR-AUDIOH-0002 | 30–33، 97–149 | خلل صحة واجهة / عالية | `VoiceHandle` يحمل `id` فقط ولا يحمل هوية Engine. كل `Engine::Impl` يملك عداد IDs يبدأ من 1 وجدول handles خاصاً به. لذلك يمكن لمحركين مختلفين إنشاء أول صوت بالمعرّف نفسه؛ تمرير مقبض المحرك الأول إلى `stopVoice` أو `updateVoice` في المحرك الثاني قد يتحكم بصوت المحرك الثاني إذا تطابق المعرّف والحالة. | ربط المقبض بهوية المحرك بالإضافة إلى معرّف الصوت، أو استخدام token/generation لا يمكن التباسه بين مثيلات Engine. إضافة اختبار بمحركين متزامنين وتبادل المقابض بينهما. | مفتوحة — أولوية عالية. |
| CR-AUDIOH-0003 | 113–114 | تناقض موثق/تنفيذي / متوسطة | التعليق يقول إن `cutoffHz >= 20000` يتجاوز المرشح. لكن `audio_engine.cpp:396` يطبق المرشح عندما تكون القيمة أقل من `0.45 * outputRate`. عند 48 kHz يكون الحد 21600 Hz، لذا 20000 Hz لا يتجاوز المرشح كما يعد التعليق. وتتغير النتيجة باختلاف معدل الخرج. | إما تغيير التنفيذ ليعامل 20000 Hz فأعلى على أنه bypass، أو تعديل التعليق ليصف حد 0.45 من معدل الخرج بوضوح. إضافة اختبارات عند 19999 و20000 و20001 وعند معدلات خرج مختلفة. | مفتوحة — يوجد تعارض مؤكد. |
| CR-AUDIOH-0004 | 62–75، وبالأخص 69 | تعارض افتراضي متعدد المنصات / متوسطة | `useOsBackend` افتراضياً `true`. لكن `Engine::initialize()` يرفض هذه القيمة صراحةً في البناء غير Windows أو عند تفعيل `AUDIO_EXTERNAL_BACKEND` ويسجل `BackendStage::Unavailable`. لذلك `Engine::initialize()` دون تمرير إعدادات على Linux/macOS يفشل رغم وجود نمط offline rendering. | جعل القيمة الافتراضية متوافقة مع المنصة أو توفير إعداد افتراضي/مصنع واضح لكل backend، مع توثيق أن مستخدم offline يجب أن يمرر `useOsBackend=false`. اختبار initialize الافتراضي على Windows وغير Windows. | مفتوحة — قرار API متعدد المنصات. |
| CR-AUDIOH-0005 | 25–29، 150–151 | غموض نموذج بيانات / متوسطة | `ListenerState` يحتوي `yawRadians/pitchRadians` إلى جانب `cosYaw/sinYaw/cosPitch/sinPitch`. لكن `computeSpatialInternal` يستخدم قيم sin/cos فقط ولا يعيد اشتقاقها من الزوايا. المحرك نفسه يحدّث الحقول معاً في مسار Listener؛ أما المستخدم الذي يستدعي `computeSpatialGains` مباشرةً ويعدل الزاوية فقط فسيحصل على نتيجة مبنية على القيم المثلثية القديمة. | اختيار مصدر حقيقة واحد: إما جعل ListenerState يحوي الزوايا فقط واشتقاق sin/cos داخلياً، أو إخفاء الحقول المشتقة وتوفير factory/setter يحافظ على الاتساق، أو توثيق شرط الاتساق بوضوح. | مفتوحة — غموض API مؤكد. |
| CR-AUDIOH-0006 | 155–157 | تلوث namespace / توافق preprocessor / منخفضة | الماكروات `MAX_CHANNEL` و`MAX_RADIUS` و`MIN_RADIUS` معرفة في المجال العام ودون `#ifndef`، ما يعرّض المستهلك لتعارض أسماء أو إعادة تعريف. كما أن `MAX_CHANNEL` يتوسع إلى تعبير C++ يحوي `static_cast`، فلا يصلح كتعبير رقمي في توجيه preprocessor مثل `#if MAX_CHANNEL > ...`. | تفضيل constexpr داخل namespace، والإبقاء على ماكروات التوافق القديمة فقط عند الحاجة مع guards وتوسعات رقمية مناسبة للـ preprocessor. اختبار تضمين الترويسة مع ملفات قديمة تعرف الماكروات ذاتها. | مفتوحة — تحسين توافق. |
| CR-AUDIOH-0007 | 107–123، 137–144 | فقدان حالة الخطأ / متوسطة | عدة دوال تعديل تُرجع `void` وتتجاهل القيمة المنطقية من `Impl::submit`، مثل `setResampleQuality` و`setSpatialMode` و`setAirAbsorption` وعمليات ambient و`stopAll`. إذا لم يكن المحرك مهيأً أو امتلأ command queue، يمكن ألا يطبّق التغيير؛ بعض أوامر Stop/Clear لها emergency path، لكن أوامر الإعدادات/ambient العادية قد تُرفض ويزداد `droppedCommands` دون نتيجة مباشرة للمستدعي. | إما إرجاع حالة نجاح من الدوال القابلة للفشل، أو توثيق آلية إسقاط الأوامر وكيفية مراقبة `droppedCommands`، أو استخدام نتيجة/receipt للأوامر إذا كان ذلك مناسباً للتصميم. اختبار تشبّع الطابور. | مفتوحة — سلوك فقدان الأوامر يحتاج عقداً واضحاً. |
| CR-AUDIOH-0008 | 76–82 | غموض قياس / متوسطة | `EngineStats::activeVoices` يبدو اسمه كأنه إجمالي الأصوات النشطة، لكن `audio_engine.cpp:415–417` يحسبه من `voices` فقط ولا يضم `ambient2` أو `ambient3`، رغم أن المزج يشغّلها في المسار نفسه. قد يستنتج التشخيص أو المستخدم أن المحرك لا يملك أصواتاً نشطة بينما ambient ما زال يعمل. | تسمية الحقل `activeRegularVoices` أو إضافة حقول ambient مستقلة وحقل إجمالي واضح، مع توثيق المقصود. | مفتوحة — دلالة الإحصاء غير كاملة. |
| CR-AUDIOH-0009 | 37–46، 48–57 | تحقق غير متسق / منخفضة | `SoundBuffer::create` يرفض `sampleCount > PTRDIFF_MAX - 32` في `audio_dsp.cpp:124–126`، لكن `SoundBuffer::valid()` لا يتحقق من هذا الحد. وبما أن SoundBuffer يمكن إنشاؤه يدوياً لأن أعضائه عامة، يمكن أن يمر مخزن لا يفي بقيد create عبر `play()` الذي يعتمد على `valid()`، ثم يصل إلى عمليات DSP التي تحول frame counts إلى `ptrdiff_t` وتستخدم حدوداً إضافية للعينات. هذا حد نظري/طرفي لكنه اختلاف حقيقي بين مساري الإنشاء والتحقق. | توحيد شروط التحقق في helper واحد واستخدامها من `create` و`valid`، ومنع بناء SoundBuffer غير صالح خارج factory. | مفتوحة — اختلاف مؤكد في قواعد التحقق، والخطر يعتمد على حجم نادر جداً. |
| CR-AUDIOH-0010 | 97–99 | تسريب تفاصيل التنفيذ / منخفضة | `Engine::Impl` معلن داخل القسم `public` رغم أن ملكيته خاصة. هذا يجعل اسم نوع التنفيذ جزءاً ظاهراً من الواجهة العامة، مع أن المستهلك لا يحتاج إلى معرفته. السبب الحالي أن backend factory في `audio_internal.h` يتعامل مع `Engine::Impl&`. | دراسة نقل التصريح إلى نطاق خاص أو إعادة تنظيم factory/واجهة backend كصديق داخلي، دون جعل تفاصيل التنفيذ جزءاً من API العامة. | مفتوحة — تحسين encapsulation. |
| CR-AUDIOH-0011 | 97–149 | قيد قابلية النقل / منخفضة | النسخ محذوف، ويوجد destructor معلن، ولا توجد move constructor أو move assignment معلنة. بالتالي Engine غير قابل للنقل أيضاً، وهو أمر قد يفاجئ مستخدم PIMPL الذي يتوقع إمكان نقل `unique_ptr` داخلياً. لا يوجد ما يثبت أن عدم النقل خطأ؛ لكنه غير موثق. | إما إعلان move operations آمنة بعد تحليل خيوط backend وعمر Impl، أو حذفها صراحةً وتوثيق عدم قابلية Engine للنقل. | مفتوحة — قرار تصميمي. |
| CR-AUDIOH-0012 | 22–23، 62–75، 110–112 | تحقق enum / منخفضة | قيم enum يمكن تجاوزها عبر cast إلى قيمة عددية غير معرّفة. لا يظهر تحقق صريح عند initialize أو setResampleQuality/setSpatialMode؛ بعض المسارات ستتعامل معها ضمنياً كـ fallback، ما يخفي خطأ المستدعي بدلاً من رفضه. | إضافة دالة تحقق للقيم enum عند حدود API، وتحديد هل السلوك المطلوب رفض الإعداد أو تطبيعه إلى قيمة افتراضية. | مفتوحة — hardening. |
| CR-AUDIOH-0013 | 40–45، 50–59، 104، 120–144 | نقص توثيق العقود الرقمية / منخفضة | مدى معدل الخرج المقبول 8000–192000، وعدد الأصوات 1–256، وحدود pitch ‏0.01–16، وسياسة volume ‏0–4/القص، وحقيقة أن القنوات المدعومة 1 أو 2، وصيغة الخرج stereo interleaved، غير موثقة بشكل كافٍ بجانب الواجهة. بعض القيود لا يمكن معرفتها إلا بقراءة التنفيذ. | إضافة تعليقات API دقيقة أو constants مسماة للحدود، وشرح السلوك عند تجاوز الحدود (رفض/قص/إسكات/تجاهل). | مفتوحة — توثيق واجهة. |
| CR-AUDIOH-0014 | 42، 52 | سلوك frameCount على مدخل غير صالح / منخفضة | `frameCount()` يحسب القسمة لأي `channels` غير صفرية، حتى لو كانت 3 مثلاً أو كان `sampleCount` غير قابل للقسمة على القنوات. ينتج عندئذ رقم مقطوع لمخزن غير صالح، ما قد يضلل المستدعي الذي لم يستدعِ `valid()` أولاً. | إما جعل `frameCount()` يعيد صفراً عند metadata غير صالحة، أو توثيق أن استدعاءها يتطلب `valid()==true`، أو فصل دالة unchecked عن checked. | مفتوحة — تحسين دفاعية. |
| CR-AUDIOH-0015 | 120–144، 150–152 | سهولة اكتشاف فشل / منخفضة | دوال مهمة ترجع status/handle مثل `initialize` و`play2D/3D` و`registerLegacySound` لا تحمل `[[nodiscard]]`. يمكن تجاهل فشل التهيئة أو رفض الصوت أو فشل التسجيل دون تحذير مترجم. | إضافة `[[nodiscard]]` حيث يكون تجاهل النتيجة خطأً غالباً، مع إبقاء الاستثناءات المتعمدة موثقة. | مفتوحة — تحسين تشخيصي. |
| CR-AUDIOH-0016 | 158–177 | نقص عقد الواجهة القديمة / منخفضة | وظائف legacy تستقبل `lengthBytes` و`short*`، لكن الترويسة لا توضح أن المسار يحول البيانات إلى PCM signed 16-bit mono بمعدل 22050 Hz، وأن حجم البايتات يجب أن يكون موجباً ومضاعفاً لـ2. التنفيذ يحتوي `static_assert(sizeof(short)==sizeof(int16_t))` ويرفض الحجم الفردي، كما أن `Audio_RenderFrames` يخرج stereo int16. | توثيق صيغة PCM وعدد القنوات ومعدل العينة ووحدات الطول وشروط الحجم في واجهة legacy، وإبقاء static_assert. | مفتوحة — توثيق توافق قديم. |
| CR-AUDIOH-0017 | 134–141، ويتكرر النمط في `audio_legacy.cpp:19–54` | قيد هوية ambient/cache / منخفضة | تعليق الترويسة يحذر من إعادة استخدام عنوان View لمصدر مختلف، والتنفيذ يؤكد أن تطابق الهوية يعتمد على عنوان المصدر مع الحجم والمعدل والقنوات، ولا يقارن محتوى PCM. وتضيف واجهة legacy مخزناً منفصلاً `AmbientCache` يطابق المصدر باستخدام `const short*` و`lengthBytes` فقط؛ عند تعديل البيانات في المكان نفسه أو إعادة تخصيص العنوان نفسه لطول مطابق، يعيد `get2D/get3D` نسخة `SoundBuffer` القديمة. كما أن `AmbientCache::clear()` لا يُستدعى إلا من `ShutdownAudioSystem()`؛ إعادة التهيئة عبر `InitAudioSystem/InitDirectSound` تستدعي `Engine::initialize()` الذي يغلق المحرك داخلياً، لكنها لا تمسح هذا المخزن. لذلك يمكن أن يستمر المحتوى القديم عبر إعادة التهيئة أيضاً. | اعتماد asset ID/generation صريح بدلاً من عنوان خام، أو إضافة invalidation واضحة عند تحرير/تغيير PCM، ومسح cache عند بدء/إنهاء lifecycle legacy، أو توثيق عقد immutable storage مع آلية إبطال قابلة للاستدعاء. إضافة اختبار يعدل المحتوى عند العنوان نفسه ويعيد استخدام العنوان مع حجم مطابق، ثم يتحقق من أن الصوت الجديد لا يعيد النسخة القديمة. | موثق كقيد؛ أثر إضافي في legacy مؤكد من تنفيذ cache.
| CR-AUDIOH-0018 | 137–142 | اختلاف سلوك overloads / متوسطة | `setAmbient2D/3D(SoundBufferView)` تمسح ambient الحالي عند invalid view، لكن overloads الخاصة بـ `SoundBufferPtr` تمسح فقط عند null pointer. إذا كانت shared_ptr غير null لكنها تشير إلى SoundBuffer غير صالح، فإن `Impl::ambient` يرفضها ويترك الصوت السابق كما هو. السلوك بين overloads متباين ولا يوضحه العقد العام. | توحيد سياسة البيانات غير الصالحة بين overloads: clear أو preserve أو status صريح. يفضل ألا يكون القرار ضمنياً أو مختلفاً بين أنواع المعاملات. | مفتوحة — اختلاف مؤكد. |
| CR-AUDIOH-0019 | 13، 155 | غموض اسم ثابت / منخفضة | `kMaxVoices=64` هو الافتراضي ويدخل في `MAX_CHANNEL`، لكن `Engine::initialize` يقبل `maxVoices` حتى 256. الاسم يوحي بأنه حد مطلق، بينما هو فعلياً default/legacy count. | إعادة تسميته إلى `kDefaultMaxVoices`، أو تعريف حدين واضحين `kDefaultMaxVoices` و`kAbsoluteMaxVoices`. | مفتوحة — تحسين تسمية. |
| CR-AUDIOH-0020 | 1 | ملاحظة portability / معلوماتية | `#pragma once` مدعوم عملياً من MSVC وGCC/Clang المستخدمة في المشروع، لكنه ليس توجيهاً معيارياً في C++. لا توجد مشكلة حالية ضمن toolchains المستهدفة، لكن porting لمترجم غير داعم قد يتأثر. | لا يلزم تغييره فوراً؛ يمكن إضافة include guard تقليدي إذا استهدفت المنظومة مترجمات لا تدعم pragma once. | موثق — لا خلل حالي مثبت. |

### 8.3 ملاحظات إضافية تم التحقق منها

- `SoundBufferView::valid()` يتحقق من القنوات قبل إجراء modulo، لذلك لا تحدث قسمة على صفر في هذا الشرط بسبب ترتيب short-circuit.
- `SoundBuffer::create()` ينسخ PCM إلى vector مملوك للمخزن، ويتعامل مع `bad_alloc` و`length_error`.
- `VoiceHandle::operator bool()` يستخدم الصفر كقيمة invalid، وهو واضح، لكن لا يحقق وحده ارتباط المقبض بمحرك محدد؛ راجع CR-AUDIOH-0002.
- التعليق حول ambient View identity صحيح ومفيد، لكنه لا يحل مشكلة إعادة استخدام العنوان؛ راجع CR-AUDIOH-0017.
- `tryStopVoice()` يعيد نتيجة الطلب، بينما `stopVoice()` يتجاهل نتيجة `requestStop`; هذا فرق متعمد ظاهرياً لكنه يجب أن يبقى واضحاً للمستدعي.
- `renderFramesFloat/Int16` يخرجان قناتين متداخلتين؛ يجب ألا يستدعيهما المستخدم مع backend نظام التشغيل كما ينص تعليق lifecycle.
- `Engine::shutdown/initialize` معلن أنهما يتطلبان serialization خارجياً، وهذا التحذير مهم ولا ينبغي إزالته.
- `AudioConfig::masterVolume` وقيم play/update تُقص إلى نطاقات داخلية بدلاً من رفض كل قيمة خارج النطاق؛ يجب توثيق هذه السياسة كي لا يخلط المستخدم بين validation وclamping.
- لا يوجد ضمان ظاهر في `EngineStats` بأن كل الحقول تمثل لحظة ذرية واحدة؛ هي قراءة عدة atomics متفرقة. عند استخدام الإحصاءات في قرارات صارمة يجب التعامل معها كـ telemetry تقريبية وليست snapshot transactionally consistent.

### 8.4 القرار الخاص بهذا الملف

**تم إغلاق المراجعة الساكنة لـ `audio.h` بنسبة 100%.** شمل ذلك كامل الترويسة وربط التعريفات بسلوك التنفيذ المرتبط. تم تسجيل 20 ملاحظة بين أخطاء/مخاطر/قيود/تحسينات، ولم يُعدّل أي كود في هذه الجولة. بعض الملاحظات تحتاج إلى اختبارات مخصصة أو قرار تصميم قبل الإصلاح.

---

## 9. التدقيق الفني التفصيلي — `MyProject/audio_internal.h`

**الحالة: مكتمل 100% من ناحية المراجعة الساكنة للبنية الداخلية.** تمت قراءة الأسطر 1–175 كاملة، وتتبّع استخدام البنى والثوابت والذرات والطوابير ومخزن إعادة التحرير في `audio_engine.cpp` و`audio_dsp.cpp` و`audio_wasapi.cpp` و`audio_tests.cpp`. لم يتم تعديل أي كود في هذه الجولة.

**مرجع النسخة المفحوصة:** فرع `comprehensive-code-review`، Blob SHA: `bc38693e1eceb02c7d7cd1b942c82046200b1c23`.

> اكتمال المراجعة يعني أن كل أسطر الملف وعلاقاته المباشرة فُحصت ووُثقت. لا يعني أن المخاطر المشروطة قد ثبت وقوعها على كل منصة؛ سنحدد الاختبارات اللازمة قبل اتخاذ قرارات الإصلاح.

### 9.1 تغطية الأسطر

| الأسطر | موضوع المراجعة | ما تم التحقق منه |
|---|---|---|
| 1–13 | الحماية والـ includes | توافق الترويسة مع أنواعها وحاوياتها ودوالها القياسية. |
| 15–22 | الثوابت والأحجام | أحجام command/owner/ring/tails/ambient وSinc table. |
| 24–40 | مساعدات الأرقام وDSP | شروط finite/clamp وتحويل PCM وتصريحات DSP. |
| 42–66 | `Type` و`Command` و`Voice` | ملكية PCM وحالة الصوت وبياناته المنقولة بين الخيوط. |
| 67–96 | `VoiceUpdate` و`UpdateBank` و`SoundKey` | فهرسة التحديثات وحدود dirty indices وهوية ذاكرة PCM. |
| 98–104 | `BackendHost` | عقد start/stop وربطه بمصنع WASAPI. |
| 106–140 | `Engine::Impl` والحقول | بنكا الأوامر والتحديثات، المقابض، مخزن retirement، الذرات، الأصول، الأصوات وbackend. |
| 142–152 | تحديثات الأخطاء وحالة backend | packing للخطأ، عدادات الاستعادة وحالة التهيئة. |
| 154–173 | واجهات التنفيذ الداخلية | مطابقة التواقيع وتعاقب الملكية وتدفق الأوامر والمزج. |
| 174–175 | إغلاق النطاق | اكتمال البنية وعدم وجود نص بعد نهاية التعريف. |

### 9.2 نتائج تتبع العلاقات بين الملفات

- **`audio_engine.cpp`:** `submit()` يضيف مرجع المالك إلى `outstanding` عند قبول الأمر؛ ثم يُنقل المالك إلى Voice أو إلى قائمة `retired`؛ وتقوم `collect()` بإزالة عناصر القائمة وتخفيض `outstanding`. هذا يوضح أن العداد يمثل ملكيات المحرك التي لم تصل بعد إلى مرحلة التحرير النهائي، وليس عدد الأصوات النشطة وحدها.
- **بنكا الأوامر والتحديثات:** `submit()` و`publishUpdate()` يكتبان إلى البنك المحدد بـ `writeBank` تحت `commandMutex`. تقوم `drain()` بالتبديل بين البنكين داخل القفل، ثم تعالج البنك القديم بعد تحريره. هذا يمنع المنتج من الكتابة في البنك الذي يعالجه خيط المزج، ما دام هناك مستهلك مزج واحد كما ينص عقد الواجهة.
- **مخزن retirement:** `retire()` هو الكاتب الاعتيادي لـ `writeIndex` وعناصر `retired` في مسار المزج. `collect()` هو المستهلك، ويحميه `collectMutex` من مستهلكين متزامنين. إيقاف backend قبل تنظيف المحرك في `shutdown()`، مع شرط serialize لدورة الحياة ومستهلك render واحد، يحقق افتراض الكاتب الواحد في التصميم الحالي.
- **`audio_wasapi.cpp`:** خيط WASAPI الواحد هو مستهلك المزج في مسار النظام، ويستدعي `impl_.mix()`؛ كما يحدّث معدل الإخراج والاستعادة والأخطاء وحالة backend عبر دوال `Impl` الذرية.
- **`audio_dsp.cpp`:** يستخدم ثوابت Sinc ومساعدات التحويل والحدود الحسابية المعلنة في `detail`.
- **`audio_tests.cpp`:** توجد اختبارات لدورة حياة المحرك، التشغيل، استعادة one-shots، وحالة ambient null owner؛ لكن لا توجد اختبارات ظاهرة لاختبار wraparound للمقابض، أو lock-freedom على معماريات 32 بت، أو مسار امتلاء retirement ring، أو تنافس عدة مستهلكين على `collect()`.

### 9.3 الملاحظات الفنية المسجلة

| المعرّف | الأسطر | التصنيف / الأولوية | الدليل والأثر | الحل أو الإجراء المقترح | الحالة |
|---|---|---|---|---|---|
| CR-INTERNAL-0001 | 116، 127، 129–130، وبخاصة 116 و129 | خطر قابلية زمنية حقيقي / عالية للمنصات ذات 32 بت | يحتوي المسار الحساس للصوت على `std::atomic<std::uint64_t>` للمقابض وعدّاد الإطارات، ويستخدم التنفيذ `load/CAS/fetch_add` لهذه الذرات من مسار المزج وإعادة تحرير الأصوات. معيار C++ لا يشترط أن تكون جميع تخصصات atomic lock-free؛ كما أن العمليات غير lock-free قد تحجب الخيط. قد يعني ذلك قفلاً داخلياً أو runtime helper على منصة/مترجم معين، وهو غير مرغوب في خيط الصوت. لم نثبت أن هذا يحدث على Windows x64 الحالي؛ الخطر يتعلق بكل هدف 32-bit أو toolchain لم يُقَس بعد. | قياس `std::atomic<std::uint64_t>::is_lock_free()` على كل toolchain/ABI مستهدف، والتحقق من generated code/link dependencies. إذا لم تكن lock-free، فإما توفير مسار بديل ملائم للصوت أو التصريح بأن ذلك الهدف لا يدعم backend real-time بهذا التصميم. أضف فحص build/runtime موثقاً بدلاً من افتراض lock-free. | مفتوحة — تتطلب قياساً حسب المنصة. |
| CR-INTERNAL-0002 | 120–123، 161–163 | افتراض تزامن غير موثق بما يكفي / متوسطة | مخزن `retired` يستخدم مؤشري قراءة وكتابة منفصلين، ولا يحمي `retire()` بقفل؛ هذا تصميم SPSC (كاتب واحد، مستهلك واحد). التتبع الحالي يبيّن أن الكاتب واحد في الظروف المسموح بها: خيط المزج، أو خيط shutdown بعد توقف backend، لأن الواجهة تشترط مستهلك render واحداً وserialize لعمليات دورة الحياة. لكن هذا الافتراض الحرج غير موضح بجانب بنية الحلقة، وأي backend مستقبلي متعدد الخيوط أو استدعاء retire من خيط ثانٍ قد يسبب data race أو overwrite. | توثيق SPSC صراحةً قرب الحقول والدوال، وحصر استدعاءات retire في مسار واحد، أو تحويله إلى MPSC إذا قرر التصميم مستقبلاً السماح بعدة منتجين. إضافة اختبار/تحقق بنيوي يحافظ على هذا العقد. | مفتوحة — التصميم الحالي متسق مع العقد المنشور، لكن القيد يجب تثبيته. |
| CR-INTERNAL-0003 | 120–123، 161–163 (والتنفيذ: `audio_engine.cpp:106–117`) | خطأ مشروط في مسار الطوارئ / متوسطة إلى عالية | عند امتلاء الحلقة، مسار fallback ينفذ `p.reset()`؛ إذا حدث ذلك في خيط المزج فقد يؤدي تحرير آخر مرجع إلى تدمير vector/PCM وتحرير ذاكرة في خيط الصوت، ما قد يسبب تأخيراً مسموعاً. كما أن هذا المسار يزيد `dropped` لكنه لا ينفذ `outstanding.fetch_sub(1)`، لذلك يفقد العداد تطابقه مع الملكيات وقد يرفض لاحقاً أوامر صوت جديدة بسبب بلوغ حد `kOwners`. احتمال الوصول يعتمد على invariant السعة، وعلى رؤية مؤشر قراءة قديم/حالة امتلاء مؤقتة؛ لا نعتبر المسار مستحيلاً لمجرد أن السعة النظرية كبيرة. | لا تُسقط آخر shared_ptr في مسار الصوت. يجب أن يضمن التصميم بقاء المورد محفوظاً حتى يستطيع المستهلك تحريره، مع معالجة صريحة للسعة/إعادة المحاولة، وضمان موازنة `outstanding` لكل owner token في جميع الفروع. سجّل هذا الشرط في اختبارات الضغط. | مفتوحة — مسار fallback يحتاج إعادة تصميم/إثبات. |
| CR-INTERNAL-0004 | 116–118، 127 (والتنفيذ: `audio_engine.cpp:25–26, 51–68, 87–98`) | خطر ABA للمقابض / منخفضة إلى متوسطة | `VoiceHandle` و`nextId` يستخدمان معرفاً من 32 بت. عند التفاف `nextId` بعد استهلاك مجال المعرفات، يعاد استخدام معرف سابق. إذا احتفظ المستدعي بمقبض قديم، فقد يطابق حالة صوت جديد يحمل الرقم نفسه على المحرك نفسه؛ عندها قد ينجح `stopVoice/updateVoice` بالمقبض القديم. تخطي المعرف صفر لا يحل إعادة استخدام الأرقام السابقة. | إضافة generation/epoch أوسع للمقبض أو تصميم token لا يعيد هوية قديمة خلال عمر المحرك. أضف اختباراً يضبط `nextId` قرب `UINT32_MAX` ويثبت رفض المقبض القديم بعد الالتفاف. هذا مرتبط أيضاً بملاحظة فصل المقبض عن هوية Engine في `CR-AUDIOH-0002`. | مفتوحة — حالة حدية قابلة للإثبات باختبار داخلي. |
| CR-INTERNAL-0005 | 17–18، 72–75 | اعتماد صامت على حد نوع عددي / منخفضة | `UpdateBank::dirty` يخزن فهارس `values` في `std::uint16_t`. مع `kOwners=4096` الحالي كل الفهارس 0–4095 قابلة للتمثيل؛ لكن إذا زيد `kOwners` إلى أكثر من 65536 مستقبلاً فسيحدث truncation للفهرس وقد تُمسح خانة خاطئة أو لا تُمسح خانة التحديث المقصودة. لا يوجد `static_assert` يثبت هذا القيد. | إضافة `static_assert(kOwners <= std::numeric_limits<std::uint16_t>::max() + 1)` أو استخدام نوع فهرس مشتق من الحجم مثل `std::size_t` إذا كانت الزيادة المستقبلية مطلوبة. | مفتوحة — لا خلل مع القيمة الحالية، لكنه شرط صيانة مهم. |
| CR-INTERNAL-0006 | 130، 142–146 (والقراءة: `audio_engine.cpp:625–632`) | اتساق telemetry / منخفضة إلى متوسطة | `recordError()` يخزن `errorInfo` ثم يزيد `errorCount` كعمليتين ذريتين مستقلتين؛ و`getBackendError()` يقرأهما على التوالي. عند قراءة متزامنة مع تسجيل خطأ قد يرى المستهلك رمز/مرحلة الخطأ الجديدة مع عداد occurrences السابق، أو زوجاً لا يمثل لحظة ذرية واحدة. لا توجد حماية تسلسلية أو رقم إصدار يثبت اتساق الحقلين. وفي `wasapi_diagnostic_test.cpp` و`wasapi_auto_diagnostic_test.cpp` تقرأ `logSnapshot/logEngine` stats وbackend error كلّاً على حدة، فلا تقدم الواجهة التشخيصية snapshot موحداً. | إما توثيق `BackendError` كـ best-effort telemetry غير متسقة ذرياً، أو إضافة sequence counter/seqlock مناسب، أو تجميع معلومات الخطأ في آلية snapshot آمنة. تجنب mutex في خيط الصوت إن كان ذلك يؤثر على الزمن الحقيقي. | مفتوحة — اختلاف snapshot محتمل أثناء التحديث. |
| CR-INTERNAL-0007 | 108–121، 134–140 | تكلفة ذاكرة ثابتة / معلوماتية إلى منخفضة | لكل `Engine::Impl` تُحجز مصفوفات ثابتة لبنكي أوامر بسعة 1024 لكل منهما، وبنكي تحديثات بسعة 4096 لكل منهما، وجدول مقابض 4096 وخاتمة ملكيات 4097. هذه السعة لا تنخفض عندما يختار المستخدم `maxVoices` صغيراً؛ قد تستهلك عدة مثيلات Engine ذاكرة ثابتة ملحوظة، بما فيها منصات الهاتف أو 32-bit. لا نملك حالياً قياساً فعلياً لـ `sizeof(Engine::Impl)` على كل ABI. | قياس حجم Impl على Windows x64 و32-bit وARM، وقياس عدد المثيلات المتوقع. بعد ذلك قارن الثبات والبساطة الحالية مع تخصيص/تقسيم حسب الحاجة، دون تقليل السعات عشوائياً. | مفتوحة — قياس مطلوب قبل الحكم بأنه عبء فعلي. |
| CR-INTERNAL-0008 | 17–18، 72–75، 116–130، 142–152 | نقص اختبارات invariants / متوسطة | اختبارات `audio_tests.cpp` تغطي دورة حياة وتشغيل وبعض حالات الاستعادة وambient، لكنها لا تغطي بصورة ظاهرة lock-freedom للذرات على المنصات المستهدفة، التفاف معرفات 32-bit، fallback عند retirement ring، الحد الأعلى لفهرس dirty، تناسق قراءة خطأ متزامنة، ضغط producer/consumer متعدد الخيوط، أو تزامن control/render. كما لا تختبر حالات تحديث صوت بدأ fade-out. وبما أن هذه كلها invariants داخلية، فقد تتغير في refactor دون أن تكتشفها الاختبارات الحالية. | إضافة اختبارات موجهة لكل invariant، وإضافة build/run matrix للمعماريات المطلوبة، واختبار ضغط متزامن producer/consumer، دون تشغيل اختبارات طويلة أو عتادية ضمن CTest الافتراضي بالضرورة. | مفتوحة — فجوة تغطية مثبتة من الاختبارات الحالية. |

### 9.4 نقاط مرتبطة سبق تسجيلها ولا نكررها كعيوب مستقلة

- `SoundKey` يستخدم عنوان PCM كجزء من مفتاح cache مع الحجم والمعدل والقنوات؛ هذا يعيد تأكيد قيد إعادة استخدام العنوان المسجل في `CR-AUDIOH-0017`. لا نكرر الملاحظة برقم جديد: يجب إصلاحها على مستوى عقد asset identity كله.
- `Engine::Impl` ظاهر عبر تعريف nested type العام، وبنيته الداخلية مكشوفة في هذا الملف؛ وهذا امتداد لملاحظة encapsulation المسجلة في `CR-AUDIOH-0010`.
- `kOwners=4096` يجعل فهارس dirty الحالية ضمن مدى `uint16_t`؛ لم نجد overflow حاضراً مع الثابت الحالي.
- `collectMutex` يمنع تداخل مستهلكين لـ `collect()`، كما أن قراءة/كتابة بنكي الأوامر والتحديثات محمية بـ `commandMutex`.
- تهيئة كل عنصر في `handles` إلى صفر في constructor تمنع قراءة ذرات غير مهيأة.
- `kRingSize=kOwners+1` يترك خانة فارغة لتمييز الامتلاء عن الفراغ في الحلقة.
- `recordError` يحفظ 32 بت من HRESULT/الرمز و8 بت للمرحلة؛ عدد قيم `BackendStage` الحالي يدخل في هذا النطاق.
- `bounded()` يستخدم حالياً بنطاقات تحتوي الصفر، لذلك إرجاعه للصفر عند non-finite لا يخرق الحدود المستخدمة في المواضع الحالية.
- `std::uintptr_t` وعمليات hash للعنوان مستخدمة كهوية فقط، ولا يجري dereference للمفتاح داخل `SoundKeyHash`.

### 9.5 القرار الخاص بهذا الملف

**اكتملت المراجعة الساكنة لـ `audio_internal.h` بنسبة 100%.** تم تتبع كل الحقول والدوال المعلنة إلى مواضع استخدامها المباشرة، وتسجيل 8 ملاحظات فنية، إضافة إلى ربط ملاحظتين بسجل `audio.h` بدلاً من تكرارهما. لم يُعدّل أي كود.

**مرجع معياري حول lock-free atomics في C++17:** يعرّف معيار C++17 الخاصية `is_always_lock_free` على أنها implementation-defined، وينص على أن العمليات الذرية غير lock-free قد تحجب الخيط. هذا يثبت ضرورة القياس على المنصة المستهدفة، ولا يثبت أن منصات المشروع الحالية تستخدم أقفالاً داخلية:
- https://isocpp.org/files/papers/n4713.pdf
- https://dci.dci-gitlab.cines.fr/webextranet/_downloads/ff370440f111a21d6c1e44de2fdcfff4/CPP_2017_n4640.pdf

---

## 10. التدقيق الفني التفصيلي — `MyProject/audio_engine.cpp`

**الملف:** `MyProject/audio_engine.cpp`  
**Blob SHA:** `19af4ca5631954a071daafd5e37c81cfbdd301b3`  
**النطاق:** الأسطر 1–636 كاملة.  
**المراجعة:** قراءة ساكنة كاملة، تتبع دورة حياة الملكية والأوامر والمقابض، وفحص مسارات المزج والتهيئة والإغلاق وربطها بـ `audio.h` و`audio_internal.h` و`audio_dsp.cpp` و`audio_wasapi.cpp` و`audio_legacy.cpp`. لم يُشغّل اختبار جديد ولم يُعدّل كود المحرك.

### 10.1 نتائج التدقيق الفني

| المعرّف | الأسطر | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | الحالة |
|---|---|---|---|---|---|
| CR-ENGINE-0001 | 440–480، وبالأخص 472–478؛ مصنع backend في `audio_wasapi.cpp` عند `createOsBackend()` | سلامة الاستثناء والتهيئة / متوسطة | بعد ضبط `initialized=true` في السطر 472، يستدعي السطر 474 `createOsBackend(*impl_)` خارج كتلة `try`. المصنع في WASAPI ينشئ `WasapiBackend` عبر `std::make_unique`، ويمكن أن يرمي `std::bad_alloc`. لا يوجد catch حول هذا الإنشاء في `initialize()`. إذا وقع الاستثناء، فلن تُنفذ معالجة فشل `start()` ولا `shutdown()`؛ وقد يخرج الاستثناء من دالة تُرجع `bool` بينما تبقى `initialized=true` رغم عدم وجود backend عامل، ولا يُسجل `BackendStage::Resource`. | إحاطة إنشاء backend وبدئه بمعالجة استثناءات متسقة مع بقية التهيئة؛ عند فشل الإنشاء أو البدء يجب إعادة المحرك إلى حالة غير مهيأة، وتسجيل مرحلة Resource/Thread المناسبة. أضف اختبار fault-injection يجعل factory يفشل في التخصيص، وتحقق من أن `initialize()` يعيد false وأن `isInitialized()` و`backendRunning` كلاهما false ولا تبقى أوامر/ملكية عالقة. | مفتوحة — مسار فشل تخصيص غير محمي ومثبت من تسلسل التنفيذ. |
| CR-ENGINE-0002 | 29–38، 197–231، 254–313، 548–550 | تحديث صوت يُقبل ثم يُهمل / متوسطة | `publishUpdate()` يتحقق من أن حالة المقبض هي ACTIVE فقط. لكن `apply(StopAll)` يضع `target=0` للصوت المتلاشي دون تغيير حالة مقبضه، كما أن مسار سرقة الصوت ينقل الصوت إلى خانة tail ثم يضع `target=0` مع بقاء المقبض ACTIVE. لاحقاً، يعيد `updateVoice()` true لأن المقبض ما زال ACTIVE، لكن `drain()` يتعمد تجاهل التحديثات للأصوات التي `target==0` في السطر 305. النتيجة أن المستدعي يتلقى نجاحاً لتحديث لن يُطبّق، حتى يكتمل التلاشي ويُحرر المقبض. | عرّف حالة صريحة للصوت الذي بدأ الإنهاء، واجعل `updateVoice()` يرفضه، أو قرر أن التحديث يلغي التلاشي وطبّق ذلك بوضوح. إذا استُخدمت حالة STOPPING في خانة المقبض، فحدّثها عند StopAll وعند نقل الصوت إلى tail مع الحفاظ على سلامة CAS وعدم المساس بمقبض أعيد استخدامه. اختبر: update بعد StopAll غير الفوري، وupdate بعد voice stealing، وتأكد أن قيمة الإرجاع تطابق ما يحدث فعلياً. | مفتوحة — تناقض مثبت بين شرط قبول التحديث وشرط تطبيقه. |
| CR-ENGINE-0003 | 329–334؛ التحقق من الإعدادات 443–448 | فيضان حسابي في إعدادات المسافة / منخفضة | يتحقق `initialize()` من أن `fadeStartDistance` و`fadeRange` كل منهما finite، لكن `mixVoice()` يجمعهما في `float` عند `fadeStartDistance + fadeRange`. يمكن لقيمتين موجبتين finite وكبيرتين أن تنتجا (+infty). يصبح `distance / maxAirDist` قريباً من الصفر، فيبقى cutoff قرب 18 kHz بدلاً من التدرج إلى 1.2 kHz عند مسافة نهاية المجال؛ أي إن امتصاص الهواء لا يتصرف كما توحي الإعدادات. يرتبط هذا بالقصور الأوسع في حدود ومدى الإعدادات المسجل في `CR-AUDIOH-0013`، لكنه يضيف موضع الفيضان الحسابي المحدد. | احسب مجموع المسافات بدقة `double`، أو ارفض الإعدادات التي لا يكون مجموعها finite ضمن دقة التمثيل المستخدمة. أضف اختبار إعدادات بقيم كبيرة finite، واختبر أن `distNorm` يبقى محدوداً وأن cutoff يظل finite ويتدرج ضمن المجال المتوقع. | مفتوحة — حالة حدية قابلة لإعادة الإنتاج حسابياً. |

### 10.2 نقاط مرتبطة بملاحظات سابقة — لا نكررها

- **`CR-AUDIOH-0007`:** استدعاءات setters ذات الإرجاع `void` لا تكشف فشل `submit()`. يؤكد هذا الملف أن `stopAll` و`setResampleQuality` و`setSpatialMode` و`setAirAbsorption` وعمليات clear/ambient تتبع هذا النمط؛ لا ننشئ رقماً مكرراً.
- **`CR-AUDIOH-0008`:** حساب `activeVoices` في الأسطر 415–417 يجمع `voices` فقط، ولا يحتسب `ambient2` و`ambient3`. هذا يثبت الملاحظة العامة السابقة.
- **`CR-AUDIOH-0012`:** قيم enum غير الصالحة لا تُرفض في التهيئة أو setters؛ `sampleChannel()` يسقط عملياً إلى مسار cubic لغير Linear، فيما لا يفعّل `computeSpatialInternal()` الوضع الأمامي/الخلفي إلا عند القيمة المحددة. لا نكرر الملاحظة.
- **`CR-AUDIOH-0013`:** نطاقات القيم العامة غير موثقة بما يكفي؛ أُضيفت هنا حالة overflow محددة تحت `CR-ENGINE-0003`.
- **`CR-AUDIOH-0017`:** هوية ambient/cache المبنية على عنوان PCM وأبعاده تظل قيداً عاماً؛ `resolve()` و`setAmbient()` يتبعان هذا التصميم ولا نكرر الملاحظة.
- **`CR-INTERNAL-0001` و`CR-INTERNAL-0003` و`CR-INTERNAL-0004` و`CR-INTERNAL-0006`:** مخاطر الذرات غير lock-free، fallback الخاص بحلقة retirement، التفاف المعرّف، وعدم اتساق لقطة BackendError سبق تسجيلها في تدقيق `audio_internal.h`. تتفاعل معها وظائف هذا الملف، ولا نكررها كعيوب مستقلة هنا.

### 10.3 السلوكيات التي فُحصت ولم يظهر فيها خلل حالي مع القيود المعلنة

- دورة ملكية الصوت متسقة في المسار الطبيعي: `submit()` يحتسب المالك، و`beginVoice()` ينقله من الأمر إلى الصوت، و`retire()` ينقله إلى حلقة الاسترجاع، ثم يحرر `collect()` المرجع خارج قفل الحلقة.
- حلقة الاسترجاع تستخدم release/acquire على مؤشري الكتابة والقراءة، ويحمي `collectMutex` المستهلكين المتعددين. يبقى افتراض المنتج الواحد مهماً، ويتوافق مع وجود مستهلك render واحد وعقد التزامن المعلن في `audio.h`.
- تبديل بنكي الأوامر والتحديثات محمي بـ `commandMutex`، وخيط المزج يستخدم `try_to_lock` كي لا ينتظر قفل التحكم عند كل كتلة صوتية.
- تخصيص المقابض يتحقق من أن خانة modulo فارغة باستخدام CAS؛ وحالة stop العادية والفورية متميزة، ويُرفض تشغيل أمر انتهى مقبضه قبل تطبيقه.
- عند سرقة صوت ممتلئ، ينتقل الصوت القديم إلى tail ليكمل fade-out بدلاً من إيقاف عينته فجأة؛ وعند امتلاء كل خانات tail يُستبدل الأقل envelope بعد تحرير مالكه. الملاحظة الجديدة CR-ENGINE-0002 تخص قابلية تحديث هذه الأصوات أثناء التلاشي، لا آلية النقل نفسها.
- فحصت مؤشرات PCM وحسابات resampling: شروط الحدود في `sampleChannel/sampleSincChannel` تُراجع في ملف DSP، ومع حدود `SoundBuffer::create` الحالية لا يظهر تجاوز فهرسة في المسار المعتاد.
- تقسيم `renderFramesInt16()` إلى كتل من 512 frame يمنع الحاجة إلى scratch buffer كبير؛ وفحص `count <= SIZE_MAX/2` يحمي حساب عدد عناصر stereo في واجهتي render العامة.
- `shutdown()` يوقف backend وينتظر انتهاء خيط WASAPI عبر `stop()` قبل تحرير الأصوات. وهذا يتماشى مع عقد `audio.h` الذي يشترط تسلسل عمليات دورة الحياة خارجياً، ورندر caller واحداً في كل مرة.
- `flushOneShotsPending` يوقف one-shots فقط، بينما أصوات ambient تُنشأ looping؛ لم يظهر تعارض في هذا الفصل.
- لا يُعد عدم احتساب ambient ضمن `activeVoices` نتيجة هذا الملف وحده؛ إنه موثق أعلاه كامتداد للملاحظة السابقة.

### 10.4 قرار هذا الملف

**اكتملت المراجعة الساكنة لـ `audio_engine.cpp` بنسبة 100%، من الأسطر 1 إلى 636.** سُجلت 3 ملاحظات جديدة، وربطت الملاحظات المتقاطعة بمعرفاتها السابقة لتجنب التكرار. لم يتغير أي ملف كود، ولم تُجرَ إصلاحات أو اختبارات تنفيذية في هذه الجلسة.

---

## 11. التدقيق الفني التفصيلي — `MyProject/audio_dsp.cpp`

**الملف:** `MyProject/audio_dsp.cpp`  
**Blob SHA:** `b188e90c85dc19832b90d0580a5b7df3dcc40963`  
**النطاق:** الأسطر 1–155 كاملة.  
**المراجع المرتبطة:** `audio.h` و`audio_internal.h` و`audio_engine.cpp` و`audio_tests.cpp`.  
**نوع الفحص:** مراجعة ساكنة كاملة، تتبع حسابات الفهرسة وإعادة أخذ العينات والمكان والصوت، ومقارنة اختبارات DSP الحالية. لم يتم تعديل كود التنفيذ أو تشغيل اختبارات جديدة.

### 11.1 الملاحظات الفنية

| المعرّف | الأسطر | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | الحالة |
|---|---|---|---|---|---|
| CR-DSP-0001 | `testSincTable()` و`testResampling()` في `audio_tests.cpp:118–162`؛ المسار المقابل في `audio_dsp.cpp:25–82` | فجوة تغطية جودة إعادة أخذ العينات / متوسطة | الاختبارات الحالية تتحقق من حجم الجدول ومجموع معاملات كل صف، ومن حالة النبضة عند المرحلة صفر، ومن عينة واحدة في مسار sinc عند موضع صحيح. لكنها لا تقيس رفض aliasing عند downsampling، ولا الاستجابة عبر عدة نسب تحويل/نطاقات، ولا استمرارية الصوت عند انتقال phase بين صفوف الجدول، ولا حدود loop في sinc/cubic، ولا الفصل الصحيح لقناتي stereo عند Bandlimited. لذلك يمكن أن تتراجع جودة المرشح أو اختيار النطاق أو التعامل مع الحدود دون فشل الاختبارات الحالية. | إضافة اختبارات إشارة اصطناعية بموجات تقع تحت وفوق Nyquist بعد خفض المعدل، وقياس RMS/الطاقة الطيفية أو DFT، وتجربة نسب تحويل عند حدود band، وقياس عينات حول phase 0/1 وعند التفاف loop، واختبار stereo بمحتوى مختلف لكل قناة. احتفظ باختبارات القيمة الدقيقة الحالية كاختبارات وحدات ولا تستبدلها بقياسات RMS وحدها. | مفتوحة — فجوة ظاهرة عند مقارنة الاختبارات مع فروع التنفيذ. |
| CR-DSP-0002 | 61–63 | دقة طور مرشح sinc / منخفضة | يختار `sampleSincChannel()` أقرب phase من 257 صفاً باستخدام التقريب إلى أقرب عدد صحيح، ولا يستوفي معاملات المرشح بين صفين متجاورين. أقصى خطأ طور نظري في هذا الاختيار يقارب نصف خطوة جدول، أي (1/512) من عينة المصدر مع 256 مرحلة. هذا يقلل كلفة الحساب ويُعد أسلوباً شائعاً في polyphase resampling، لكنه يترك تكميم طور صغيراً قد يظهر كتغير طفيف في الاستجابة/الضجيج عند تغير cursor تدريجياً؛ لم يثبت من المراجعة الساكنة أنه مسموع أو مؤثر في الاستخدام الحالي. | أبقِه حالياً كقرار جودة/أداء يحتاج قياساً، لا كخلل مؤكد. قارن nearest-phase مع interpolation خطي بين الصفين المتجاورين (والجدول يحوي صف النهاية phase=256) باستخدام sweep وsine عالي التردد وقياس spectral error، ثم قرر بناءً على تكلفة خيط الصوت والفرق المسموع. | مفتوحة — تحسين محتمل يحتاج قياساً سمعياً/طيفياً. |
| CR-DSP-0003 | 25–26 | عقد داخلي غير محروس / معلوماتية إلى منخفضة | `buildSincTable()` تعود فوراً عندما تكون `table` غير فارغة، دون التحقق من أن حجمها يساوي `kSincSize` أو أن محتوياتها صالحة. مسار Engine الحالي آمن لأن الجدول يُبنى في متجه محلي ثم يُبدّل إلى `sincTable` مرة واحدة، ولا يضع أي مسار آخر بيانات جزئية فيه. لكن استدعاء الدالة مستقبلاً على متجه غير فارغ جزئياً سيُعامل خطأً على أنه جدول مكتمل، وقد يؤدي لاحقاً إلى قراءة خارج حدود المتجه عند اختيار Bandlimited. | اجعل الشرط صريحاً: إن كان الحجم صحيحاً يمكن العودة، وإلا أعد البناء أو ارفض الحالة بوضوح. يمكن أيضاً إخفاء الدالة وراء نوع جدول ثابت الحجم بدلاً من `std::vector`. أضف اختباراً يستدعيها بمتجه غير فارغ صغير ويتحقق من الناتج. | مفتوحة — غير قابلة للوصول في مسار Engine الحالي وفق الاستخدامات التي تم تتبعها؛ تحصين عقد داخلي. |

### 11.2 التحقق العددي والسلوكي الذي أُنجز

- **جدول sinc:** تمت مراجعة صيغة sinc والنافذة Blackman، وتطبيع كل phase، وحدود الدعم من 32 tap، ومطابقة fast path مع المسار العام عند حدود البيانات. فحص عددي مستقل لجميع `41 × 257` صفاً لم يجد مجموع معاملات غير finite أو صفاً بمجموع صفري؛ أقل قيمة مطلقة لمجموع المعاملات قبل التطبيع كانت تقريباً `0.0131244637` عند band 40 / phase 128.
- **مدى band:** وفق حدود الواجهة (مصدر حتى 384 kHz، pitch من 0.01 إلى 16، ومعدل إخراج مُهيأ من 8 إلى 192 kHz)، أقصى `step` نظري هو 768؛ اختيار band يصل إلى 39، وهو ضمن الفهارس 0–40. وعند `step <= 1` يُستخدم band صفر، كما أن `ceil` يجعل cutoff المختار لا يتجاوز حد Nyquist النظري للنسبة المختارة.
- **الفهرسة:** تحت عقد SoundBuffer الصالح الذي تنتجه `SoundBuffer::create()`، حد `PTRDIFF_MAX - 32` يوفر هامشاً لجيران cubic و32 tap في sinc. إزاحات fast path لقناة mono وstereo متوافقة مع layout المتداخل، بينما يتعامل المسار العام مع حدود البداية والنهاية عبر clamp أو modulo.
- **تحويلات PCM:** `toFloat()` يحول مجال int16 إلى [-1, 32767/32768]، و`toInt16()` يقص إلى [-1,1] ثم يضمن عدم تحويل +1 إلى قيمة int16 غير قابلة للتمثيل. اختبارات التحويل الحالية تغطي الحدود وعدداً من القيم.
- **Cubic Hermite:** الصيغة المستخدمة Catmull–Rom/Hermite المكافئة ذات tangents مركزية، وتُستخدم العينات المجاورة مع clamp عند حواف الصوت غير المتكرر أو modulo عند loop. لا يظهر تجاوز فهرسة تحت ضمانات SoundBuffer.
- **Spatial gains:** تُجرى فروق الإحداثيات والدوران والمسافة بــ `double` بعد قبول إحداثيات float finite؛ لا يظهر تجاوز double في مربعات فروق float. attenuation وpan ينتجان gain محدوداً ضمن الإعدادات الصالحة. سلوك ListenerState غير المتسق بين الزوايا وsin/cos مسجل سابقاً في `CR-AUDIOH-0005` ولا نكرره.
- **Soft limiter:** الدالة مستمرة عند نقطة الانتقال 0.8 من حيث القيمة والميل، وتعيد صفراً للمدخلات غير finite؛ اختبارات الحدود وNaN/Inf موجودة.
- **قيود متقاطعة:** `SoundBuffer::valid()` لا يكرر كل قيود `SoundBuffer::create()`، ومنها حارس PTRDIFF، كما أن قابلية تعديل PCM عبر alias mutable مرتبطة بملاحظتي `CR-AUDIOH-0001` و`CR-AUDIOH-0009`. لم نكررها كملاحظات DSP مستقلة؛ ضمانات الفهرسة أعلاه مشروطة بسلامة ملكية Buffer وعدم تغييره أثناء الاستهلاك.

### 11.3 نقاط لا تُعد عيوباً مثبتة في الوضع الحالي

- دالة `sampleInt16At()` تفترض أن عدد الإطارات موجب وأن `ch` ضمن عدد القنوات. هذا الشرط مضمون في مسار Engine الطبيعي عبر فحص `SoundBuffer::valid()`، والقيم المستعملة من `sampleChannel()` و`sampleSincChannel()` هي 0 أو 1 فقط. الخطر يعود إذا تم خرق عقد immutability/validity المشار إليه في ملاحظات `audio.h`.
- تطبيع sinc لا يحوي guard منفصلاً لمجموع صف يساوي صفراً، لكن الفحص العددي لكل الصفوف الحالية لم يظهر صفاً قريباً من الصفر بما يهدد القسمة؛ أقل مجموع مطلق أعلاه موجب بوضوح. يبقى الاختبار الذي يتحقق من المجموع لكل صف مهماً كـ invariant.
- تقريب phase إلى أقرب صف ليس خطأ تنفيذياً تلقائياً؛ هو trade-off بين كلفة CPU ودقة الطور، ولذلك سجلناه كمسألة قياس لا كخلل قطعي.
- `outDistance` نوعه float بينما الحساب الداخلي double؛ المسافات التي تتجاوز مجال float قد تتحول إلى +Inf. في استعمال Engine الحالي يُستخدم هذا الخرج لاتخاذ تدرج امتصاص الهواء للمسافات البعيدة، حيث تعامل المسافة الكبيرة كأقصى البعد. لا نرى حالياً فساداً في فهرسة أو ذاكرة بسبب هذا التحويل؛ يمكن لاحقاً تشبيعها إلى `FLT_MAX` إن تطلب عقد الدالة قيمة finite دائماً.
- `computeSpatialGains()` ينشئ AudioConfig افتراضياً ثم يمرر SpatialMode؛ وهو مقصود كواجهة مساعدة بإعدادات المسافة الافتراضية، وليس وسيلة لاستعمال AudioConfig مخصص.

### 11.4 قرار هذا الملف

**اكتملت المراجعة الساكنة لـ `audio_dsp.cpp` بنسبة 100%، من الأسطر 1 إلى 155.** سُجلت 3 ملاحظات، منها فجوة اختبارات، وتحسين دقة محتمل، وتحسين عقد داخلي. لم يُعدّل كود التنفيذ ولم تُنفذ إصلاحات في هذه الجولة.

---

## 12. التدقيق الفني التفصيلي — `MyProject/audio_legacy.cpp`

**الملف:** `MyProject/audio_legacy.cpp`  
**Blob SHA:** `1dd208a7abea7ccfe57fc3289dbfb91dc7b29933`  
**النطاق:** الأسطر 1–98 كاملة.  
**المراجع المرتبطة:** `audio.h` و`audio_internal.h` و`audio_engine.cpp` و`audio_dsp.cpp` و`audio_wasapi.cpp` و`audio_tests.cpp`.  
**نوع الفحص:** قراءة ساكنة كاملة، تتبع واجهات legacy إلى `Engine` وذاكرة PCM وWASAPI، ومقارنة `testLegacyApi()` الموجود. لم تُشغّل اختبارات ولم يُعدّل كود التنفيذ.

### 12.1 الملاحظات الفنية

| المعرّف | الأسطر | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | الحالة |
|---|---|---|---|---|---|
| CR-LEGACY-0001 | 14–17، 96–98 | افتراض نوعي غير مضمون / منخفضة | `legacyView()` يحوّل `const short*` إلى `const std::int16_t*`، و`Audio_RenderFrames()` يحوّل `short*` إلى `std::int16_t*`. الـ `static_assert` يتحقق فقط من تساوي `sizeof`، ولا يثبت أن `short` و`std::int16_t` هما النوع نفسه أو أن محاذاتهما متطابقة. إذا كان `int16_t` alias لنوع صحيح آخر له الحجم نفسه على منصة مسموحة معيارياً، فإن قراءة كائنات `short` أو الكتابة إليها عبر مؤشر `int16_t*` قد تخالف strict-aliasing/effective-type rules أو متطلبات المحاذاة. لا يوجد دليل على وقوع ذلك في toolchains الحالية الشائعة التي تستخدم `short` كـ `int16_t`؛ إنها فجوة portability في عقد الكود، وليست عيباً مثبتاً على Windows الحالي. | إما فرض التطابق النوعي صراحةً عبر `static_assert(std::is_same_v<short, std::int16_t>)` إذا كان ذلك شرط المنصات المدعومة، أو تحويل PCM عنصرًا بعنصر إلى `int16_t`، وبالنسبة للخرج استخدام buffer وسيط ثم تحويل العناصر إلى `short`. أضف compile-time check في مصفوفة toolchains/architectures المستهدفة. | مفتوحة — افتراض الحجم وحده لا يثبت تطابق النوع. |
| CR-LEGACY-0002 | 19–60، 77–84 | ميزانية ذاكرة cache غير محددة بالبايت / منخفضة | `AmbientCache` يثبت عدد الإدخالات عند خانة 2D واحدة وثماني خانات 3D، لكنه لا يحدد حداً إجمالياً لحجم PCM المحتفظ به. كل إدخال ينسخ البيانات إلى `SoundBuffer`; ومع `lengthBytes` من نوع `int` يمكن أن يقارب حجم الإدخال الواحد 2 GiB نظرياً، فتصل النسخ الإضافية في التسع خانات إلى نحو 18 GiB قبل احتساب سعات الحاويات. `bad_alloc` يمنع الاستثناء من الخروج، لكنه لا يمنع الضغط الكبير على الذاكرة أو فشل إنشاء أصوات لاحقة؛ كما أن `build()` يجري النسخ أثناء الاحتفاظ بقفل cache. | أضف حداً أقصى لحجم الصوت والميزانية الإجمالية للـ cache، واحسب bytes المحتفظ بها عند الإدخال والاستبدال والإبطال. ارفض أو لا تخزّن الإدخال الذي يتجاوز الميزانية، وقلل مدة الاحتفاظ بالقفل حول النسخ الكبير إن أمكن دون خلق سباق. اختبر تجاوز ميزانية البايتات واستعادة الميزانية بعد LRU eviction وclear. | مفتوحة — حد عدد الإدخالات موجود، لكن لا يوجد حد عملي للذاكرة. |
| CR-LEGACY-0003 | 86–94؛ المسار المقابل `audio_engine.cpp:15–23` | كلفة نسخ/تخصيص متكررة في one-shots / منخفضة | كل `AddVoice*` يبني `SoundBufferView` ثم يستدعي overload الخاص بـ View؛ يمر `Engine::Impl::resolve()` على خريطة `assets`، وإذا لم يسجل المستدعي الصوت مسبقاً عبر `registerLegacySound()` ينشئ نسخة PCM جديدة بواسطة `SoundBuffer::create()` في كل استدعاء. `AmbientCache` لا يخدم أصوات one-shot. هذا يحمي عمر PCM من انتهاء مصدره، لكنه يسبب نسخاً وتخصيصات متكررة عند تشغيل المؤثر نفسه كثيراً. | وضّح في توثيق legacy أن التسجيل المسبق عبر `Engine::registerLegacySound()` يفعّل إعادة الاستخدام، أو وفر طبقة asset/cache legacy ذات هوية وعمر واضحين. لا تستخدم pointer-only caching دون حل مشكلة `CR-AUDIOH-0017`. قِس عدد التخصيصات وزمن الاستدعاء عند إعادة تشغيل المؤثر نفسه، وقارن المسار المسجل وغير المسجل. | مفتوحة — تكلفة أداء مشروطة بتكرار الاستخدام؛ لا خلل في سلامة النسخ نفسها. |
| CR-LEGACY-0004 | 96–98؛ `audio.h` عقد lifecycle؛ `audio_wasapi.cpp:317–325` | واجهة render legacy قد تنشئ مستهلك مزج ثانياً / متوسطة (مشروطة) | `Audio_RenderFrames()` يستدعي `Engine::renderFramesInt16()` دون التحقق من حالة backend. عند تشغيل WASAPI، يستدعي خيط backend `impl_.mix()` مباشرةً داخل حلقة render. لذلك فإن استدعاء `Audio_RenderFrames()` بالتزامن مع WASAPI يخلق مستهلكين لحالة `Impl::mix()` غير المصممة للتزامن؛ ويمسّ ذلك بيانات `Voice` و`sequence` وحالة المرشح والإطار ومؤشرات المزج غير الذرية. عقد `audio.h` يمنع renderFrames مع OS backend ويشترط render caller واحداً، لكن واجهة legacy لا تكرر التحذير ولا تحرس المسار. | أضف تحذيراً صريحاً بجانب تصريح `Audio_RenderFrames()`، وادرس رفض/تعطيل هذه الواجهة عندما يكون OS backend فعالاً (مع معالجة سباق lifecycle وفق عقد serialization، لا بمجرد فحص ذري غير كافٍ). اختبر أن محاولة الجمع بين WASAPI وlegacy offline rendering لا تسمح بمزج متزامن. | مفتوحة — خطر مشروط باستدعاء محظور في العقد العام، لكن واجهة legacy لا توضّح ذلك مباشرة. |
| CR-LEGACY-0005 | 7–12، 67–71 | فقدان نتيجة تهيئة من API قديم / منخفضة | `initializeLegacy()` يعيد `bool`، و`InitDirectSound()` يحوّله إلى 1/0؛ لكن `InitAudioSystem()` يتجاهل النتيجة تماماً في فرعي Windows وغير Windows. عند غياب الجهاز أو فشل COM/backend أو التخصيص، لا يتلقى مستدعي `InitAudioSystem()` أي إشارة مباشرة إلى أن الصوت لم يبدأ. يمكن معرفة الحالة من واجهة `Engine` الحديثة، لكن عميل legacy الذي لا يستخدمها قد يبقى صامتاً دون تفسير. | المحافظة على التوقيع القديم، مع توفير وسيلة status/error legacy واضحة أو logging اختياري، وتوثيق أن `InitDirectSound()` هو البديل الذي يعيد نجاح التهيئة. لا تُخفِ تفاصيل الخطأ المسجلة في `Engine::getBackendError()`. اختبر فشل backend وتأكد من قابلية اكتشافه من واجهة legacy. | مفتوحة — قصور observability في واجهة `void` القديمة. |
| CR-LEGACY-0006 | `audio_tests.cpp:445–460` | فجوة تغطية API legacy / متوسطة | `testLegacyApi()` يغطي مساراً واحداً: `InitDirectSound` على مكتبة Headless، و`AddVoice`، و`SetAmbient`، ونسختي `SetAmbient3d` مع volume، و`Audio_RenderFrames`، و`AudioStop`، و`ShutdownAudioSystem`. لا يغطي `InitAudioSystem()`، أو `AddVoicev/AddVoice3d/AddVoice3dv`، أو overload `SetAmbient3d` بلا volume، أو `AudioSetCameraPos/AudioSetCameraPosition`، أو الحالات غير الصالحة (null/bytes صفر/سالبة/فردية)، أو cache hits/eviction/reuse، أو الفشل بسبب ضغط الأوامر والذاكرة، أو حظر offline render مع OS backend. | وسّع الاختبار إلى مجموعات: validation وvolume/range mapping، كل overload، 2D/3D cache hits وLRU/invalidation، فشل التهيئة، وإدارة lifecycle. اجعل اختبارات WASAPI المتزامن منفصلة بحيث لا تشغّل render caller ثانياً فعلياً؛ يكفي اختبار أن الواجهة ترفض/تمنع المسار. | مفتوحة — الفجوات مثبتة بمقارنة تغطية الاختبار مع الواجهات. |

### 12.2 نقاط مرتبطة بملاحظات سابقة — لا نكررها كمعرّفات جديدة

- **`CR-AUDIOH-0017`:** هوية ambient القائمة على عنوان PCM وأبعاده تظهر مرة أخرى داخل `AmbientCache` الخاصة بالـ legacy، مع فجوة إضافية في invalidation عند إعادة التهيئة؛ أُضيف هذا الدليل إلى الملاحظة الأصلية بدلاً من إنشاء ملاحظة ثانية للجذر نفسه.
- **`CR-AUDIOH-0007`:** `SetAmbient*` ودوال التحكم القديمة تعيد `void` وتتجاهل إخفاق `submit()`؛ هذا امتداد لنمط فقدان نتيجة الأمر المسجل سابقاً، ولا نكرر كل wrapper كعيب منفصل.
- **`CR-AUDIOH-0016`:** الواجهات القديمة تفترض PCM signed 16-bit mono عند 22050 Hz، وأحجاماً بالبايتات مضاعفة لـ2، وخرج stereo؛ لكن التصريحات لا توثق العقد بصورة كافية. نحتفظ بالملاحظة الأصلية.
- **`CR-AUDIOH-0013`:** نطاقات volume والتحويل `/256` وسياسة القص في المحرك تحتاج توثيقاً. لم نفترض أن مجال `int volume` التاريخي هو 0–256 دون توثيق مصدر مستقل؛ وسجلنا فقط التحويل الفعلي.
- `legacyView()` يرفض null والطول الأقل من بايتين والطول الفردي، ثم يعتمد `SoundBuffer::create()` على فحوص العدد ومعدل العينة والقنوات؛ لا يظهر overflow حسابي في `bytes / 2` لأن القيمة لا تمر إلا بعد التحقق من أنها موجبة.

### 12.3 السلوكيات التي فُحصت ولم يظهر فيها خلل حالي

- `AmbientCache` يحمي الإدخالات والـ LRU clock بواسطة mutex، ويعيد `shared_ptr` مستقل المرجع؛ استبدال cache entry لا يحرر PCM ما دام أمر/صوت المحرك يحتفظ بمرجع آخر.
- اختيار أقدم إدخال في `slots3D` صحيح في الحالة التي تكون فيها كل الخانات مشغولة؛ وعند وجود خانة فارغة تُفضّل لإعادة الاستخدام. لم يظهر خطأ LRU مباشر.
- `clear()` يمسح خانة 2D وخانات 3D ويعيد الساعة إلى الصفر تحت القفل. نقطة القصور ليست سلامة العملية نفسها، بل أن استدعاءها محصور في `ShutdownAudioSystem()`.
- معاملات volume من نوع `int` تُحوّل إلى float بقسمة 256 قبل أن يطبق المحرك القص إلى `[0,4]`؛ لا يظهر overflow float عند كامل مجال int.
- `Audio_RenderFrames()` يمرر null وcount غير الصالح إلى Engine؛ ودوال render العامة تتجاهل null أو count صفر وتتحقق من حد `SIZE_MAX/2` قبل حساب عناصر stereo.
- `AddVoice*` تعيد 0 عند رفض view أو فشل التخصيص أو فشل إدراج الأمر، وتعيد 1 عند الحصول على VoiceHandle؛ هذه دلالة نجاح الإدراج/الحصول على المقبض، وليست ضماناً أن الجهاز أخرج الصوت فعلياً.
- `InitDirectSound()` يعيد نتيجة التهيئة فعلاً؛ القصور في observability خاص بـ `InitAudioSystem()` ذات التوقيع void.

### 12.4 قرار هذا الملف

**اكتملت المراجعة الساكنة لـ `audio_legacy.cpp` بنسبة 100%، من الأسطر 1 إلى 98.** سُجلت 6 ملاحظات جديدة، ووُسّعت `CR-AUDIOH-0017` بدليل تنفيذ إضافي دون تكرار جذر المشكلة. لم يتغير أي ملف كود، ولم تُشغّل اختبارات تنفيذية في هذه الجلسة.

---
## 13. التدقيق الفني التفصيلي — `MyProject/audio_tests.cpp`

**الملف:** `MyProject/audio_tests.cpp`  
**Blob SHA:** `0e786a4a5258dfc99d29ac1b937598623078bff8`  
**النطاق:** الأسطر 1–485 كاملة.  
**المراجع المرتبطة:** `audio.h` و`audio_internal.h` و`audio_engine.cpp` و`audio_dsp.cpp` و`audio_legacy.cpp` و`CMakeLists.txt`.  
**نوع الفحص:** مراجعة ساكنة كاملة لاختبارات الوحدة والتكامل ومساعدات الاختبار وشروط التحقق؛ مقارنة تغطية الاختبارات بالملاحظات الفنية السابقة. لم تُشغّل الاختبارات في هذه الجلسة.

### 13.1 الملاحظات الفنية

| المعرّف | الأسطر | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | الحالة |
|---|---|---|---|---|---|
| CR-TEST-0001 | 32–40 | false positive عند NaN في assertion عددي / متوسطة | يستخدم `CHECK_NEAR` الشرط `std::fabs(_a - _b) > eps` لتحديد الفشل. إذا كانت `_a` أو `_b` تساوي `NaN`، فإن `fabs(NaN)` تكون `NaN` والمقارنة `NaN > eps` تكون false؛ لذلك لا يسجل الماكرو فشلاً وقد يعتبر الاختبار العددي ناجحاً رغم أن الناتج غير صالح. ينطبق ذلك على فحوص قيم DSP/spatial وعلى مجموع معاملات كل صف في `testSincTable()`، ما يضعف قدرة الاختبارات على كشف فساد غير finite. كما أن ±Inf متساويين حسابياً ينتجان `Inf-Inf = NaN` وقد يمران. | اجعل الفشل عند عدم finite صريحاً: `!std::isfinite(_a) || !std::isfinite(_b) || !(std::fabs(_a - _b) <= eps)`، مع التحقق من أن tolerance finite وغير سالبة. أضف اختبارات للماكرو نفسه: finite ضمن/خارج tolerance، وNaN في actual/expected، و±Inf. وأضف `std::isfinite` لكل معامل Sinc وليس المجموع فقط. | مفتوحة — خلل مؤكد في منطق assertion. |
| CR-TEST-0002 | 118–136، 139–161 | الوصول إلى بيانات غير صالحة بعد فشل setup / منخفضة | `testSincTable()` يسجل فشل الحجم في السطر 121 لكنه يواصل فوراً حساب المؤشرات وقراءة `table.data()` عبر كل الصفوف، دون guard أو return؛ فإذا أعادت الدالة جدولاً ناقصاً بسبب regression فستصبح الاختبارات نفسها عرضة لقراءة خارج الحدود بعد أن سجلت الفشل. كذلك `testResampling()` dereferences `linBuf` و`hermBuf` و`sincBuf` مباشرةً دون التأكد من نجاح `SoundBuffer::create()`. فشل الإنشاء يتحول إلى crash بدلاً من تقرير test failure محدد. | بعد كل setup حرج، تحقق من المؤشر/الحجم ثم أوقف الاختبار الحالي بأمان عند فشل الشرط. يمكن إضافة assertion خاص يوقف جسم الاختبار أو استخدام helper يعيد نتيجة setup. اختبر مسار failure injection/متجه ناقص وتأكد من أن runner يسجل failure ولا ينفذ قراءة غير صالحة. | مفتوحة — مسارات فشل الاختبار لا تُعالج بأمان. |
| CR-TEST-0003 | 336–350 | تأكيدات غير حاسمة لقيم Inf / منخفضة | `softLimitSample()` يجب أن يعيد صفرًا لكل مدخل non-finite بحسب التنفيذ الحالي. الاختبار يثبت ذلك لـ NaN فقط عبر equality في السطر 348، لكنه لا يثبت القيمة نفسها لـ +Inf و-Inf؛ الشروط في السطرين 349–350 تسمح بأي قيمة ضمن `[0,1]` أو `[-1,0]`، بما فيها قيم غير صفرية لا تطابق عقد sanitization. يمكن أن يتراجع السلوك دون فشل الاختبار. | استبدل تأكيدات اللانهاية بـ `CHECK(softLimitSample(inf) == 0.0f)` و`CHECK(softLimitSample(-inf) == 0.0f)`، وأضف اختباراً عاماً لكل مدخلات non-finite. | مفتوحة — test assertion أضعف من السلوك المقصود. |

### 13.2 تغطية الاختبارات الحالية وما يجب عدم تكراره

- `testBounded()` و`testFinite()` و`testConversions()` تغطي مجموعة مفيدة من حالات الحدود وNaN/Inf؛ لا نعتبر الاختبارات كلها ضعيفة. لكن صلاحية `CHECK_NEAR` شرط أساسي لفحوص floating-point الدقيقة، لذا عيبه أوسع من اختبار واحد.
- `testSoundBufferValidation()` يغطي null/empty/rate/channel/odd stereo count والعدد `SIZE_MAX`، لكنه لا يغطي `SoundBuffer::valid()` مقابل القيود الكاملة لـ `create()`؛ هذا التباين مسجل في `CR-AUDIOH-0009`.
- `testSincTable()` يتحقق من حجم الجدول ومجموع كل صف ومن impulse واحد في band0/phase0، لكنه لا يتحقق من finite لكل tap، ولا من الحالات التي يكون فيها المتجه غير فارغ/ناقص؛ يرتبط هذا بـ `CR-TEST-0001` و`CR-TEST-0002` و`CR-DSP-0003`.
- `testResampling()` يختبر قيمة Linear، وعدة نقاط Cubic، ونقطة واحدة فقط لـ Sinc عند phase صحيح؛ لا توجد اختبارات قياس alias rejection عند downsampling، أو loop boundaries، أو عدة ratios/bands، أو stereo bandlimited separation. هذه فجوة تغطية DSP مسجلة بالفعل في `CR-DSP-0001` ولا نكررها بمعرّف جديد.
- `testStereoBuffers()` يقدم اختباراً جيداً لفصل القنوات في 2D والتحويل إلى mono في 3D عند المصدر الأمامي؛ لكنه لا يغطي Sinc stereo ولا عدة مواضع pan أو أطراف المسافة.
- `testAirAbsorptionAndEnvironmentLowPass()` يقيس RMS لنغمة 6 kHz و200 Hz ويقارن نسب التوهين؛ القياس مفيد لكنه لا يحلل الاستجابة الطيفية أو تغيرات الطور أو حالات إعدادات fade القصوى. الملاحظات المرتبطة موجودة في `CR-DSP-0001` و`CR-ENGINE-0003`.
- `testEngineLifecycleAndPlayback()` يغطي initialize/play/update/stop/stealing/ambient/collect/shutdown، لكنه لا يختبر update بعد بدء fade بسبب StopAll أو voice stealing، ولا يختبر قبول update مقابل تطبيقه؛ هذا مرتبط بـ `CR-ENGINE-0002`.
- كل الاختبارات الحالية في `main()` تنفذ تسلسلياً في process واحد، والهدف في CMake مرتبط بمكتبة `audio_engine_headless`. لذلك لا تمثل هذه المجموعة stress/concurrency test لخيط WASAPI أو تداخل control/render. كما أنها لا تختبر lock-free atomic guarantees أو retirement overflow أو handle wraparound أو تزامن error snapshot؛ تبقى هذه فجوات `CR-INTERNAL-0008`، وليست عيوباً جديدة مستقلة هنا.
- `testLegacyApi()` يجمع AddVoice و2D/3D ambient في output واحد ثم يكتفي بـ `maxAbs > 100`؛ هذه النتيجة يمكن أن تتحقق من مصدر واحد ولا تثبت إخراج كل واجهة على حدة. كما أن الاختبار لا يغطي كل overloads أو cache invalidation أو InitAudioSystem؛ التفاصيل مسجلة في `CR-LEGACY-0006`.
- اختبار `testRecoveryFlushWithoutQueuedCommands()` و`testAmbientNullOwnerClearsSafely()` يستخدمان `Engine::Impl` مباشرةً لاختبار invariants داخلية محددة؛ هذا مناسب كاختبار regression داخلي، لكنه لا يحل محل اختبارات التكامل أو التزامن.

### 13.3 قرارات وسلوكيات سليمة ضمن الاختبارات الحالية

- ماكرو `CHECK` يسجل الشرط عند فشله ويواصل بقية الاختبارات بدلاً من إنهاء البرنامج فور أول فشل، وهذا مناسب لتجميع نتائج مجموعة الاختبارات؛ المشكلة المحددة تخص floating assertion `CHECK_NEAR` لا ماكرو `CHECK` العام.
- `testSincTable()` يبدأ بمتجه فارغ، و`buildSincTable()` الحالي يبني متجهاً محلياً ثم يبدّله عند النجاح؛ لذلك لا يظهر أن حجم الجدول ناقص في المسار الحالي. ملاحظة 0002 تخص صلابة test عند regression مستقبلي أو تغير عقد الدالة.
- أحجام الخرج الممررة إلى `rmsChannel()` في الاستدعاءات الحالية موجبة ومتوافقة مع حجم المتجهات، لذلك لم يظهر قسمة على صفر أو قراءة خارج الحدود في استعمال helper الحالي. يظل من الأفضل إضافة شروط precondition إذا سيُعاد استخدامه في اختبارات أخرى.
- لا يوجد في هذا الملف دليل يثبت أن CTest نجح في الجلسة الحالية؛ تمت مراجعة نص الاختبارات فقط. نتائج CTest التاريخية المذكورة في سجلات المشروع تبقى أدلة سابقة مرتبطة ببنائها وبيئتها، ولا نعيد نسبتها إلى هذه الجلسة.

### 13.4 قرار هذا الملف

**اكتملت المراجعة الساكنة لـ `audio_tests.cpp` بنسبة 100%، من الأسطر 1 إلى 485.** سُجلت 3 ملاحظات جديدة تخص موثوقية assertions وسلامة setup واكتمال التحقق من non-finite، وربطت فجوات التغطية الأخرى بالملاحظات السابقة منعاً للتكرار. لم تُشغّل الاختبارات ولم يتغير أي ملف كود.

---
## 14. التدقيق الفني التفصيلي — `MyProject/audio_wasapi.cpp`

**الملف:** `MyProject/audio_wasapi.cpp`  
**Blob SHA:** `f54294777d3c8b070fe033f575f6ddbbef776828`  
**النطاق:** الأسطر 1–395 كاملة.  
**المراجع المرتبطة:** `audio.h` و`audio_internal.h` و`audio_engine.cpp` و`audio_dsp.cpp` و`CMakeLists.txt` و`wasapi_smoke_test.cpp` و`wasapi_diagnostic_test.cpp` و`wasapi_auto_diagnostic_test.cpp`.  
**نوع الفحص:** قراءة ساكنة كاملة لتكامل COM، endpoint notifications، صيغة الخرج، تحويل PCM، إنشاء WASAPI، خيط backend، event loop، الاستعادة، وإدارة الموارد. جرى فحص طبيعة برامج WASAPI المرتبطة لتحديد نوع التغطية؛ لم تُشغّل على جهاز Windows في هذه الجلسة.

### 14.1 الملاحظات الفنية

| المعرّف | الأسطر | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | الحالة |
|---|---|---|---|---|---|
| CR-WASAPI-0001 | 220–233، 299–315 | تراجع صامت في اكتشاف تبديل/إزالة endpoint / متوسطة | إنشاء `deviceChangeEvent` اختياري، وإن فشل `CreateEventW` لا يسجل خطأ ولا يمنع استمرار backend. وإذا نجح إنشاء الحدث لكن فشل `new (nothrow) DeviceNotifier` أو `RegisterEndpointNotificationCallback`، لا تسجل أي ملاحظة وتظل قيمة `deviceChangeEvent` غير null؛ لذلك يضيفها backend إلى `WaitForMultipleObjects` رغم أنها لن تُرسل إليها إشعارات. كذلك فشل `GetId()` يترك `currentId_` فارغاً، وعندها لا تتطابق إشعارات `OnDeviceStateChanged/OnDeviceRemoved` مع endpoint. المسار الدوري كل 200ms يستدعي `GetCurrentPadding()` فقط ولا يعيد فحص هوية default endpoint؛ إذا تغير default endpoint وبقي الجهاز القديم صالحاً، فقد يستمر المحرك في إخراج الصوت إلى الجهاز القديم دون اكتشاف التبديل. | اجعل نتيجة إعداد notifier واضحة: إما فشل تهيئة backend في وضع يطلب hot-swap موثوقاً، أو سجّل degraded mode وألغِ حدثاً لن يستخدم، مع fallback حقيقي يعيد استعلام `eRender/eConsole` وendpoint ID خلال polling. سجّل مراحل/رموز فشل CreateEvent/GetId/Register، وأضف اختباراً بحقن فشل كل مرحلة ثم تغيير default endpoint مع إبقاء endpoint السابق فعالاً. | مفتوحة — مسار degraded mode لا يضمن إعادة اكتشاف default endpoint. |
| CR-WASAPI-0002 | 261–268، 270–337، 343–374 | انتظار تهيئة غير محدود / متوسطة | `start()` تنتظر `startCv_.wait()` حتى `startDone_` دون timeout. لا يرسل backend إشارة النجاح/الفشل إلا بعد `CoInitializeEx` وفتح الجهاز وتفعيل `IAudioClient` وجلب mix format وتهيئة event stream وبدء العميل، أو عند رجوع فشل صريح. إذا علق driver/COM/system call داخل `openStream()` أو قبل `signalStart()` فلن تعود `Engine::initialize()` للمستدعي أبداً، ولا يستطيع مسارها المعتاد الوصول إلى `shutdown()` لإرسال `stopEvent_`. هذا احتمال يعتمد على توقف API/driver وليس سلوكاً طبيعياً متوقعاً. | صمم عقد startup قابل للإلغاء/الانتهاء بمهلة مع ضمان lifetime آمن لـ `Engine::Impl` وbackend thread. لا يكفي إضافة `wait_for` ثم إرجاع false إذا ظل الخيط يعمل ويحتفظ بمرجع `Impl`؛ يلزم حل shutdown/cancellation لا يترك خيطاً يكتب في كائن محرر. اختبر backend وهمياً يعلق قبل الإشارة، وتحقق من أن initialize لا يترك thread أو Impl dangling. | مفتوحة — خطر تعليق غير محدود عند توقف خارجي. |
| CR-WASAPI-0003 | 220–225 | تسريب COM task memory عند فشل تخصيص نادر / منخفضة | `IMMDevice::GetId()` يخصص `devId` عبر COM task allocator، ثم تنفذ `idStr = devId` قبل `CoTaskMemFree(devId)`. إذا رمى تخصيص `std::wstring` استثناءً (مثل `std::bad_alloc`)، يقفز التنفيذ إلى catch العام في `backendMain()` قبل تحرير `devId`. ينتهي مسار الفشل ويُسجل Resource، لكن كتلة الذاكرة التي أعادها COM تتسرب. | لفّ `LPWSTR` مباشرةً في RAII deleter يستدعي `CoTaskMemFree` قبل أي عملية قد ترمي، ثم انسخ النص من خلال المؤشر المحروس. أضف fault injection لتخصيص `wstring` بعد نجاح `GetId()` وتحقق من تحرير مورد COM. | مفتوحة — مسار OOM محدد. |
| CR-WASAPI-0004 | 151–208؛ ملفات الاختبار المرتبطة | نقص اختبارات parser/serializer لصيغ WASAPI / متوسطة | `parseFormat()` و`writeSample()` و`writeStereo()` تتعامل مع حالات عديدة: PCM16/24/32، IEEE float32، WAVEFORMATEXTENSIBLE، valid-bits أقل من container bits، channel mask، mono، stereo ومتعدد القنوات. لا توجد اختبارات وحدات اصطناعية لهذه الحالات في `audio_tests.cpp`؛ أما `wasapi_smoke_test.cpp` و`wasapi_diagnostic_test.cpp` و`wasapi_auto_diagnostic_test.cpp` فهي برامج تشغيل/تشخيص تعتمد على endpoint حقيقي، فلا تضمن تجربة جميع الصيغ وحدود البتات وتوزيعات القنوات على كل جهاز. قد تبقى أخطاء في التحويل أو القناة أو التعامل مع صيغة جهاز معينة غير مكتشفة. | افصل تحليل WAVEFORMATEXTENSIBLE وتحويل العينة عن COM داخل helpers قابلة للاختبار أو قدم واجهة اختبار داخلية، ثم اختبر عينات مرجعية لكل PCM width/valid bits/float، وendianness/sign extension/clipping، وchannel mask صحيح/ناقص/زائد، وmono/stereo/5.1. يمكن إبقاء اختبارات الجهاز الفعلية خارج CTest، لكن ينبغي أن توجد اختبارات حتمية لا تحتاج جهازاً. اربط ذلك بملاحظة عدم تسجيل اختبارات WASAPI في CTest `CR-CMAKE-0003` دون اعتبارها نفس المشكلة. | مفتوحة — فجوة تغطية لصيغة الجهاز والتحويل. |

### 14.2 نقاط مرتبطة بملاحظات سابقة — لا نكررها

- **`CR-ENGINE-0001`:** `createOsBackend()` يستخدم `std::make_unique<WasapiBackend>`؛ استثناء التخصيص لا يزال خارج كتلة try في `Engine::initialize()`. سجلناه في تدقيق engine ولا نكرر مشكلة التهيئة نفسها هنا.
- **`CR-LEGACY-0004`:** هذا الملف يؤكد أن backend يستدعي `impl_.mix()` مباشرة في خيط WASAPI؛ الجمع مع `Audio_RenderFrames()` غير مسموح بموجب عقد الخيط الواحد المسجل سابقاً.
- **`CR-CMAKE-0003`:** أدوات smoke/diagnostic الخاصة بـ WASAPI ليست مسجلة كاختبارات CTest. ملاحظة `CR-WASAPI-0004` أضيق: حتى عند تشغيل تلك الأدوات يدوياً لا توجد اختبارات اصطناعية منفصلة لتحليل الصيغ وتحويل العينات.
- **`CR-INTERNAL-0001`:** خيط WASAPI هو real-time consumer لعمليات atomics في Impl؛ lock-freedom للذرات 64-bit يظل مسألة منصة مسجلة سابقاً.

### 14.3 نقاط تم التحقق منها ولم يظهر فيها خلل مباشر ضمن المسار الحالي

- **عمر COM:** `CoInitializeEx(COINIT_MULTITHREADED)` يُستدعى في خيط backend، وتحرر `ComScope` عبر `CoUninitialize()` بعد انتهاء Streams المحلية؛ فحص النجاح يسمح بـ `S_FALSE` بصورة صحيحة.
- **ملكية COM:** `ComRef` يحرر الواجهات عبر `Release()`، و`Stream` يحرر `WAVEFORMATEX` عبر `CoTaskMemFree`. كما أن notifier يوازن المرجع الابتدائي مع مرجع التسجيل، ويحاول unregister ثم يفصل event تحت mutex قبل إغلاق الـ handle؛ لم يظهر مسار واضح لاستخدام الحدث بعد إغلاقه.
- **إدارة stream:** لا يضبط `started=true` إلا بعد نجاح `IAudioClient::Start()`، وبالتالي لا يستدعي destructor `Stop()` على client لم يبدأ. كما يوقف stream عند مغادرة نطاق iteration قبل محاولة إعادة الفتح.
- **التنسيق:** event الخاص بالصوت وdevice event هما auto-reset، بينما stop event manual-reset؛ ترتيب `WaitForMultipleObjects` يعالج stop ثم device switch ثم render/timeout، وtimeout يسمح بفحص padding دوري.
- **GetBuffer/ReleaseBuffer:** لا يُستدعى `ReleaseBuffer` بعد فشل `GetBuffer`؛ وعند نجاح المزج والكتابة، تُسجل أخطاء `ReleaseBuffer` ويعاد فتح stream. تهيئة stream priming تتعامل مع GetBuffer ثم ReleaseBuffer(SILENT) قبل Start.
- **الاستعادة:** الأخطاء بعد التشغيل تسجل مرحلة backend، وتغلق Stream، ثم تعيد المحاولة بعد مهلة؛ كما أن device-switch يُعامل منفصلاً عن إعادة الفتح بعد عطل backend، ويتبع ذلك recovery flush وفق سياسة engine الحالية.
- **فك صيغة الخرج:** يدعم التنفيذ PCM 16/24/32-bit وIEEE float32، ويأخذ valid bits في WAVEFORMATEXTENSIBLE بالحسبان. صيغة غير مدعومة تُرفض صراحةً بـ UnsupportedFormat بدلاً من تفسيرها خطأً.
- **القنوات المتعددة:** `writeStereo()` يكتب L/R في موضعي Front Left/Front Right بعد التحقق من channel mask، ويترك القنوات الأخرى صفراً. هذا سلوك stereo-front mapping وليس upmix محيطي؛ يجب توثيق القرار إذا كان مطلوباً دعم إخراج صوتي على Center/Surround/LFE.
- **الاستثناءات:** `backendMain` محاط بـ catch لـ `bad_alloc` وcatch عام، ويسجل Resource/Thread ويوقف `backendRunning` ويستدعي `abortInitialization()`. كما أن تخصيص scratch داخل خيط backend يخضع لهذه المعالجة؛ الاستثناء المختلف المسجل في `CR-WASAPI-0003` يتعلق بذاكرة COM حصل عليها `GetId()` قبل اكتمال النسخ.
- **MMCSS:** تحميل `avrt.dll` اختياري؛ غياب المكتبة أو الدوال لا يوقف backend، بينما عند نجاح التهيئة يتم revert قبل FreeLibrary.

### 14.4 قرار هذا الملف

**اكتملت المراجعة الساكنة لـ `audio_wasapi.cpp` بنسبة 100%، من الأسطر 1 إلى 395.** سُجلت 4 ملاحظات جديدة تخص إشعارات endpoint، انتظار startup، تحرير ذاكرة COM عند OOM، وفجوة اختبار صيغ الجهاز. لا تتضمن هذه الجولة اختباراً فعلياً على Windows أو تغييراً لكود التنفيذ.

---
## 15. التدقيق الفني التفاضلي — `MyProject/miniaudio.h`

**الملف الحالي:** `MyProject/miniaudio.h`  
**Blob SHA:** `28fb95cfcbb529a30fa4a5c77b3f9dfbe031ef47`  
**الملف المرجعي للمقارنة:** `MyProject/miniaudio.h.orig` — Blob SHA: `02d2a91841fbc1650f655457420434f6924a4745`  
**الحجم:** النسخة الحالية 99,554 سطراً؛ المرجع 99,516 سطراً.  
**نطاق المراجعة:** قُرئ الملفان كاملين، وتمت مقارنة النسخة الحالية بالمرجع بعد محاذاة الإضافات. ثبت التطابق الحرفي في ثلاثة مقاطع غير معدّلة: الأسطر الحالية 1–53,021 مع المرجع دون إزاحة؛ 53,143–79,221 مع إزاحة 16 سطراً؛ و79,460–99,554 مع إزاحة 38 سطراً. مجموع الاختلافات داخل هذه المقاطع الثلاثة = صفر. لذلك اقتصرت المراجعة الدلالية المفصلة على كتل التعديل المحلية حول `ma_fader` وحساب توقيت fade في `ma_engine`، مع تتبع واجهات setter/getter والـ CMake والاختبار المركّز.
**حدود الادعاء:** هذه مراجعة تفاضلية كاملة للتغييرات المحلية في الملف وليست إعادة تدقيق مستقلة لكل 99 ألف سطر من مكتبة miniaudio. تبيّن لاحقاً أن `miniaudio.h.orig` نفسها ليست نسخة upstream نظيفة؛ فهي خط أساس محلي يحوي تعديلات/تقويات متعددة، وتفاصيل المقارنة مع upstream موثقة في القسم 20. لذلك لا تعني المطابقة مع `.orig` أن الجزء غير المعدل مطابق لإصدار miniaudio الرسمي.

### 15.1 الملاحظات الفنية

| المعرّف | الأسطر الحالية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | الحالة |
|---|---|---|---|---|---|
| CR-MINIAUDIO-0001 | 79,273–79,284؛ 82,011–82,014 | نشر غير ذري لإعداد fade / متوسطة إلى عالية | يكتب `ma_sound_set_fade_start_in_pcm_frames()` القيم `volumeBeg` و`volumeEnd` ثم ينشر `fadeLengthInFrames` وأخيراً `absoluteGlobalTimeInFrames`. يقرأ خيط المعالجة طول fade أولاً ويعتبره علامة الجاهزية، ثم يقرأ بقية الحقول، وبعد تطبيق الإعداد يعيد الطول إلى sentinel بلا مقارنة إصدار. يمكن للقارئ أن يرى الطول الجديد بين كتابة الطول وكتابة الوقت فيلتقط timestamp قديماً، كما يمكن أن يمحو reset طلباً أحدث كتبه التطبيق بعد قراءة الطلب السابق. كل عنصر atomic منفرداً، لكن tuple ليس لقطة متسقة؛ والتعليق في setter يصرح بأن التحديث مؤجل عمداً إلى خيط الصوت، أي أن هذا التداخل متوقع في الاستخدام المقصود. النتيجة الممكنة fade يبدأ في توقيت خاطئ أو طلب fade يختفي. | استخدم command slot/queue لنشر snapshot متكامل، أو sequence/version protocol بحيث يقرأ المستهلك مجموعة متسقة ويقرّ فقط الإصدار الذي استهلكه؛ لا تجعل المستهلك يكتب sentinel بلا CAS/version check. حافظ على خيط الصوت بلا mutex أو تخصيص. أضف اختباراً متعدد الخيوط يضع علامة مميزة لكل طلب، ويضغط reader/writer لإثبات عدم خلط حقول طلبين أو إسقاط الأحدث، مع اختبار setter ثانية أثناء مرحلة تطبيق الأولى. | مفتوحة — خلل تزامن مثبت من ترتيب النشر والإقرار. |
| CR-MINIAUDIO-0002 | 79,222–79,245؛ 53,138–53,148 | حد زمني غير موثق يؤدي إلى تغيير دلالة الجدولة / منخفضة | يحصر helper فرق الوقت الموجب والسالب في `INT_MAX`، ثم يعيد `ma_fader_set_fade_ex()` فرض المجال نفسه على `startOffsetInFrames`. عند 48 kHz لا يمكن تمثيل فرق يزيد على 2,147,483,647 إطاراً، أي نحو 12 ساعة و25 دقيقة. fade مجدول بعد مدة أبعد يبدأ بعد هذا الحد بدلاً من الوقت المطلوب؛ وfade قديم جداً لا يُعكس تقدمه الحقيقي. الواجهة العامة تستخدم `ma_uint64` للأوقات والأطوال ولا توثق هذا السقف. | إما دعم مجال أكبر باستخدام تمثيل cursor مناسب وعمليات آمنة، أو إعلان حد زمني موثق والتحقق من المدخل ورفض ما يتجاوزه بدلاً من القص الصامت. اختبر ±(INT_MAX+1) وUINT_MAX ومجالات قريبة من حدود `ma_int64`. | مفتوحة — قص صامت لقيم زمنية قابلة للتمرير عبر API. |
| CR-MINIAUDIO-0003 | 79,273–79,284؛ 82,011–82,014 | تصادم قيمة بيانات مع sentinel / منخفضة | يستخدم `UINT64_MAX` في `fadeLengthInFrames` كعلامة «لا يوجد fade pending»، ويستخدم المستهلك الشرط `fadeLengthInFrames != UINT64_MAX` لتقرير وجود طلب. setter العامة تقبل `ma_uint64 fadeLengthInFrames` دون رفض القيمة المحجوزة. إذا مرر العميل `UINT64_MAX` بالضبط، فلن يطبق fade مطلقاً؛ بينما `ma_fader_set_fade_ex()` نفسه يقص الأطوال الأكبر من `UINT_MAX`، ما يوحي بأن قيمة الطول الضخمة ينبغي أن تصل إلى fader لتتعامل معها السياسة. | احجز sentinel في عقد API صراحةً وافحصه في setter مع نتيجة/سلوك واضح، أو افصل حالة pending عن قيمة الطول باستخدام flag/version مستقل. أضف اختباراً للقيم `UINT64_MAX-1` و`UINT64_MAX` و`UINT64_MAX` بعد تحويل milliseconds. | مفتوحة — قيمة عامة صالحة من النوع تصطدم بعلامة داخلية. |
| CR-MINIAUDIO-0004 | 53,039–53,049، 53,090 | توقف معالجة دائم عند بلوغ سقف cursor / متوسطة؛ موروثة من المرجع | يقيّد `ma_fader_process_pcm_frames()` مقدار `frameCount` بحيث لا يتجاوز cursor قيمة `UINT_MAX`. عندما يصل cursor إلى `UINT_MAX` يصبح `maxFrameCount=0`، فتُعالج صفر إطارات، ولا يتحرك cursor بعدها؛ تستمر الدالة بإرجاع `MA_SUCCESS` مع عدم كتابة/استهلاك أي عينات في الاستدعاءات التالية. في مسار engine يبقى `isFadingEnabled` صحيحاً عندما `volumeBeg != volumeEnd`، لذلك يمكن أن يتوقف مسار الصوت بعد نحو 2^32 إطاراً متراكماً (قرابة 24 ساعة و51 دقيقة عند 48 kHz). تحققنا من أن هذا السلوك موجود أيضاً في `.orig`؛ فهو عيب في الأساس المرجعي لم تُدخله التعديلات المحلية، لكنه موجود في النسخة المرشحة ويؤثر في استقرار التشغيل طويل الأمد. | بعد اكتمال fade، طبّق `volumeEnd` على كامل الإطارات اللاحقة دون الحاجة إلى زيادة cursor غير محدود، أو استخدم cursor saturating مع fast path نهائي لا يوقف نسخ/معالجة الصوت. اختبر cursor عند `UINT_MAX-1` و`UINT_MAX` وعدة استدعاءات لاحقة، وتحقق من كل عينة وعودة الدالة. | مفتوحة — عيب موروث من المرجع الأصلي. |
| CR-MINIAUDIO-0005 | `miniaudio_fader_tests.c:2–5`؛ `CMakeLists.txt:80–97`؛ 79,222–79,284 | جزء engine المعدّل غير مترجم في اختبار المكتبة الحالي / متوسطة | اختبار fader المركّز يعرّف `MA_NO_ENGINE` قبل تضمين `miniaudio.h`، بينما كتلة `ma_engine_node_get_fade_start_offset_in_frames()` وتكاملها داخل engine تقع في جزء لا يُترجم عند تعطيل engine. وضمن أهداف CMake الحالية، `miniaudio_fader_tests` هو الهدف الذي يضم `MINIAUDIO_IMPLEMENTATION` للـ header، لذلك لا يترجم هذا الهدف التغييرات الجديدة الخاصة بـ engine؛ واختبار `audio_tests` يختبر محرك المشروع الآخر ولا يضم miniaudio. بذلك قد تمر اختبارات fader دون أن يترجم أو يختبر مسار التوقيت الجديد، ولا توجد تغطية لاختبارات السباق أو sentinel أو offsets الطويلة. | أضف هدف compile-only مستقل يضم `miniaudio.h` مع engine enabled (مع أقل backend/device dependencies لازمة)، ثم اختبارات unit للـ helper والتكامل مع fade schedule، تشمل الوقت الفوري، المستقبل/الماضي، حدود INT_MAX، sentinel، وتحديثاً متزامناً. أبقِ اختبار fader بدون engine كاختبار منفصل. | مفتوحة — فجوة بناء واختبار مباشرة لأسطر التعديل. |
| CR-MINIAUDIO-0006 | 53,971–53,994 | نجاح تهيئة إعداد لا يمكن معالجته / منخفضة | `ma_fader_init()` يتحقق من وجود `pConfig` ومن أن format هو `ma_format_f32` فقط، ثم يعيد `MA_SUCCESS` حتى لو كانت `channels==0`. لكن `ma_fader_process_pcm_frames()` يستدعي `ma_get_pcm_frame_range_size()`، الذي يرفض `channels==0` بـ `MA_INVALID_ARGS` لأي معالجة ذات frameCount موجب. بذلك يقبل init إعداداً غير صالح ثم يفشل أول process بصورة مؤجلة. `sampleRate` لا يستخدم في حساب fader نفسه، لذلك لا نعتبر الصفر فيه عيباً مؤكداً هنا. | أضف تحققاً من `channels>0` عند init (وأي قيود إضافية يثبت عقد fader احتياجها)، واختبر channels=0 و1 وmaximum supported count. يجب أن يفشل init مبكراً مع بقاء object في حالة معروفة. | مفتوحة — تحقق config ناقص. |

### 15.2 التعديلات التي راجعناها ووجدناها سليمة

- تعديل المؤشر السالب قبل بداية fade في `ma_fader_process_pcm_frames()` ينسخ الجزء السابق لبداية fade دون تضخيم، ويقص النسخ إلى عدد الإطارات المطلوب، ثم يقدّم مؤشري الإدخال والإخراج ويواصل المعالجة عند وصول cursor إلى الصفر.
- حساب magnitude للمؤشر السالب باستخدام unsigned arithmetic يتجنب محاولة نفي `INT64_MIN` مباشرةً، والتحقق من بلوغ magnitude كاملاً قبل تعيين cursor إلى صفر يمنع جمعاً غير آمن في الحالة القصوى.
- قص `startOffsetInFrames` بشكل متناظر إلى `[-INT_MAX,+INT_MAX]` يمنع حالة نفي `INT64_MIN` داخل `cursorInFrames = -startOffsetInFrames`؛ المشكلة المسجلة هي نطاق الدلالة الضيق، لا overflow في تنفيذ هذا القص.
- helper الخاص بتوقيت المحرك يحسب الفرق باستخدام مقارنة وطرح unsigned، ويتجنب تحويل timestamp كبير إلى signed قبل معرفة المجال؛ كما يتعامل صراحةً مع sentinel الخاص بالبدء الفوري.
- اختبار `miniaudio_fader_tests.c` يثبت حالات future start وalready-started و`INT64_MIN/INT64_MAX` بالنسبة إلى fader core. لكن لأنه يعطل `MA_NO_ENGINE` فلا يختبر helper أو handoff المتزامن في engine.

### 15.3 نقاط متصلة بملفات أخرى

- `CR-MINIAUDIO-0005` هو السبب المباشر لإضافة اختبار compile/test engine مستقل؛ لا نكرر هنا الملاحظات العامة عن CTest في `CR-CMAKE-0003`، لأن تلك تخص تسجيل اختبارات WASAPI ولا تخص ما إذا كان مقطع miniaudio engine يُترجم أصلاً.
- `miniaudio_fader_tests.c` يبقى ملفاً مستقلاً غير مفحوص بالكامل في الجرد، وستتم مراجعته كسجل اختبار مستقل. هذه الجولة قارنت فقط تعريفات البناء والاختبارات اللازمة لفهم تغطية header.
- `miniaudio.h.orig` يبقى ملفاً مرجعياً مستقلاً غير مفحوص كملف؛ استُخدم هنا لإثبات مناطق التطابق والفروق ولا يعني ذلك إغلاق مراجعة الملف المرجعي نفسه.

### 15.4 قرار هذا الملف

**اكتملت المراجعة التفاضلية لـ `miniaudio.h` بنسبة 100% بالنسبة إلى التغييرات المحلية في النسخة المرشحة.** تمت قراءة الملفين كاملين، وتأكد التطابق الحرفي في جميع المقاطع غير المعدّلة بعد محاذاة الإضافات، وفُحصت جميع مناطق الاختلاف المحلية وربطها بالواجهة العامة والاختبار وCMake. سُجلت 6 ملاحظات فنية، منها عيب موروث من المرجع وعيب تزامن في تسليم fade. لا يُدّعى هنا تدقيق مستقل لكل تنفيذ miniaudio الموروث غير المعدّل. لم يتغير أي ملف كود ولم تُشغّل اختبارات.

---
## 16. التدقيق الفني التفصيلي — `MyProject/miniaudio_fader_tests.c`

**الملف:** `MyProject/miniaudio_fader_tests.c`  
**Blob SHA:** `12f0a972752e37da115c06e5453d9caa6fed5f57`  
**النطاق:** الأسطر 1–83 كاملة.  
**المراجع المرتبطة:** `miniaudio.h` و`CMakeLists.txt`.  
**نوع الفحص:** مراجعة ساكنة لكل helper والماكرو والاختبارات وترتيبها، مع تتبع compile definitions وCTest. لم تُشغّل الاختبارات.

### 16.1 الملاحظات الفنية

| المعرّف | الأسطر | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | الحالة |
|---|---|---|---|---|---|
| CR-FADETEST-0001 | 16–20، 29، 45، 60، 67 | فشل setup لا يوقف الاختبار التابع / منخفضة إلى متوسطة | `initFader()` تعيد `void`، وتستخدم `CHECK` لتسجيل فشل `ma_fader_init()` لكنها لا تعيد حالة النجاح ولا توقف الاختبار المستدعي. تستمر كل test function في استدعاء `ma_fader_set_fade_ex()` و`ma_fader_process_pcm_frames()` على كائن قد فشل تهيئته؛ وقد تظهر سلسلة failures ثانوية أو قراءة/كتابة غير صالحة بدلاً من تقرير سبب setup الأول فقط. الماكرو مصمم لمواصلة تجميع الفشل عبر الاختبارات، لكن هذا لا يعني أن كل اختبار يجب أن يستمر بعد فشل شرط تهيئته. | اجعل `initFader()` تعيد `int`/`bool` أو `ma_result`، ثم أوقف الاختبار الحالي عند فشلها مع احتفاظ runner بتشغيل بقية الاختبارات المستقلة. ويمكن إضافة macro منفصل مثل `REQUIRE` يوقف test case دون إنهاء العملية كلها. اختبر عمداً فشل init أو helper وهمي وتأكد من عدم استدعاء العمليات التابعة. | مفتوحة — مسار فشل الإعداد لا يحمي بقية الاختبار. |
| CR-FADETEST-0002 | 24–36 | قراءة مخرجات غير مهيأة عند فشل العملية / منخفضة إلى متوسطة | `testFutureFadeStart()` يعلن `float output[15];` دون تهيئة. إذا فشل `ma_fader_process_pcm_frames()` فإن `CHECK` يسجل failure فقط، ثم يواصل الاختبار قراءة `output[0..9]` و`output[10]`. قد تكون هذه القيم indeterminate؛ وبالتالي يصبح سلوك test بعد الخطأ غير موثوق وقد تنتج قراءات غير معرّفة/نتائج عشوائية بدلاً من فشل نظيف. بقية الاختبارات تهيئ output arrays، لذلك الخلل محدد بهذا المسار. | صفّر `output` قبل الاستدعاء، والأهم: احفظ نتيجة process وافحصها ثم لا تقرأ المصفوفة إن لم تكن `MA_SUCCESS`. تهيئة المصفوفة وحدها لا تغني عن guard لأنها قد تخفي عدم كتابة كل العينات. أضف اختبار فشل process يثبت أن لا assertions تعتمد على buffer غير مكتوب. | مفتوحة — قراءة output تعتمد على نجاح غير مضمون بعد CHECK غير حاجب. |
| CR-FADETEST-0003 | 22–37، 39–52 | تأكيدات غير كاملة لمنحنى fade وحدود الدفعات / منخفضة | `testFutureFadeStart()` يتحقق من أول عشر عينات قبل البداية، ومن `output[10]==0` عند بداية fade، لكنه لا يتحقق من `output[11..14]` رغم أن هذه العينات هي التي تثبت فعلياً أن منحنى fade بدأ يتقدم؛ يمكن أن يكتب التنفيذ صفراً أو قيمة ثابتة لكل بقية الدفعة وتظل التأكيدات الحالية تمر. كما أن كل حالة pre-start تعالج في استدعاء واحد؛ لا يوجد اختبار ينتهي استدعاؤه الأول قبل نقطة البداية ثم يكمل استدعاء ثانٍ عبر الحد، ولا حالة تصل إلى نقطة البداية بالضبط على حد الدفعة. | افحص كل عينة بعد البداية وفق expected interpolation أو حدود monotonic/range واضحة، وأضف حالات: دفعة تنتهي قبل fade start، ثم دفعة تالية تعبر الصفر؛ دفعة تنتهي بالضبط عند الصفر، ثم أول عينة من الدفعة التالية؛ وعدة قنوات وin-place إذا كان العقد يدعمها. اربط اختبارات cursor عند `UINT_MAX` مع `CR-MINIAUDIO-0004` واختبارات offsets البعيدة مع `CR-MINIAUDIO-0002`. | مفتوحة — test assertions لا تثبت كامل السلوك الذي توحي به أسماء الحالات. |

### 16.2 ما يغطيه الاختبار الحالي بصورة مفيدة

- `testFutureFadeStart()` يتحقق من أن الجزء السابق لبداية fade يبقى دون تغيير، وأن المؤشر السالب يتحول إلى cursor موجب/صفر بصورة صحيحة عند عبور نقطة البدء في استدعاء واحد.
- `testAlreadyStartedFade()` يتحقق من بداية منحنى fade عندما يبدأ التوقيت قبل الوقت الحالي، ويتأكد من تقدم cursor بعد معالجة أربع عينات.
- `testExtremeOffsets()` يختبر `INT64_MIN` و`INT64_MAX` مباشرةً ضد `ma_fader_set_fade_ex()`، ويؤكد تطبيق volumeEnd في حالة الماضي البعيد والنسخ دون تعديل في حالة المستقبل البعيد بعد القص.
- `CHECK` يقيم التعبير مرة واحدة ويجمع عدد الإخفاقات عبر test cases؛ هذا سلوك مقصود ومفيد للـ runner. العيب في استخدام CHECK غير الحاجب لمسارات setup/operation التي تعتمد عليها قراءات لاحقة.
- `CMakeLists.txt` يبني الهدف ويربطه بـ CTest عند `BUILD_TESTING`; لم يُعثر على خطأ في تسجيل اسم الاختبار نفسه. لكن `MA_NO_ENGINE` في هذا الملف يستبعد كود engine؛ وقد رُبط ذلك بالفعل بـ `CR-MINIAUDIO-0005` دون إنشاء معرف مكرر.

### 16.3 فجوات لا نكررها كمعرفات مستقلة

- لا يختبر الملف handoff المتزامن لإعداد fade أو helper توقيت engine لأن `MA_NO_ENGINE` معرّف قبل تضمين header؛ هذه النقطة مسجلة في `CR-MINIAUDIO-0005`.
- لا يختبر cursor عند `UINT_MAX` أو scheduled offsets أكبر من `INT_MAX` أو length sentinel `UINT64_MAX`؛ هذه الحالات مرتبطة مباشرةً بـ `CR-MINIAUDIO-0002` و`0003` و`0004`، وأضفناها كاختبارات مطلوبة في تلك الملاحظات.
- لا توجد ضرورة لتشغيل WASAPI أو جهاز صوت لهذا الملف؛ إنه اختبار fader core مستقل، واختبارات الجهاز ليست بديلاً مناسباً له.

### 16.4 قرار هذا الملف

**اكتملت المراجعة الساكنة لـ `miniaudio_fader_tests.c` بنسبة 100%، من الأسطر 1 إلى 83.** سُجلت 3 ملاحظات تخص فشل setup، وقراءة مخرجات غير مهيأة بعد فشل المعالجة، وعدم اكتمال تأكيد منحنى fade. لم تُشغّل الاختبارات ولم يتغير كود الاختبار أو المكتبة.

---
## 17. التدقيق الفني التفصيلي — `MyProject/wasapi_auto_diagnostic_test.cpp`

**الملف:** `MyProject/wasapi_auto_diagnostic_test.cpp`  
**Blob SHA:** `162355022b359d9110878518e810d9b0ee0765c9`  
**النطاق:** الأسطر 1–613 كاملة.  
**المراجع المرتبطة:** `audio.h` و`audio_engine.cpp` و`audio_internal.h` و`audio_wasapi.cpp` و`CMakeLists.txt` وواجهات Windows MMDevice/DeviceTopology/EndpointVolume.  
**نوع الفحص:** قراءة ساكنة كاملة لتدفق main، وإشعارات COM، وعمليات enumeration والـ jack telemetry، والـ meter والـ engine stats والنتيجة النهائية ودورة التنظيف. لم يُشغّل البرنامج على Windows في هذه الجولة.

### 17.1 الملاحظات الفنية

| المعرّف | الأسطر | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | الحالة |
|---|---|---|---|---|---|
| CR-AUTODIAG-0001 | 65–74، 177–225 | callback حاجب يخالف عقد MMNotificationClient / متوسطة إلى عالية | جميع callbacks في `EndpointObserver` تستدعي `Logger::line()`. هذه الدالة تنتظر `std::mutex` عبر `lock_guard`، وتنفذ `std::flush` للكونسول و`file_.flush()` لكل حدث. أحداث properties قد تتكرر؛ لذلك قد تنتظر callback على تنازع القفل أو قرص بطيء/ممتلئ بدلاً من العودة سريعاً. توثيق Microsoft ينص على أن callbacks الخاصة بـ `IMMNotificationClient` يجب أن تكون nonblocking وألا تنتظر على synchronization objects. التأخير لا يخصم frames مباشرةً من خيط الصوت، لكنه يعرقل تسليم/معالجة إشعارات endpoint وقد يسبب backlog ويشوّه زمن الحدث. | اجعل callback يلتقط حقولاً صغيرة فقط في queue محدودة nonblocking، ثم ينفذ خيط logger منفصل تحويل النص والكتابة والـ flush. لا تستخدم mutex أو file/console I/O أو allocations غير محدودة داخل callback. أضف ضغط إشعارات متزامن مع logger بطيء وتحقق أن callback latency تبقى محدودة وأن queue overflow يتم عده والإبلاغ عنه. | مفتوحة — نمط callback الحالي حاجب بصورة صريحة. |
| CR-AUTODIAG-0002 | 196–225 | استثناءات C++ قد تعبر حدود COM callback / متوسطة | callbacks تبني `std::string` عبر concatenation و`narrow()`، و`OnPropertyValueChanged()` يستخدم `std::ostringstream`؛ ويمكن أن ترمي هذه العمليات `std::bad_alloc` أو استثناءات تخصيص أخرى. لا توجد `try/catch` داخل أي callback. إذا خرج استثناء C++ من دالة COM تُستدعى عبر vtable/RPC، فقد ينهي thread أو يفسد سلوك مستدعي COM بدلاً من إرجاع HRESULT صالح. هذه المخاطرة تزيد لأن callback يستدعي logger الذي ينشئ strings ويكتب streams. | اجعل حدود callbacks لا تسمح بخروج أي استثناء: catch `std::bad_alloc` وأي استثناء آخر وأعد HRESULT مناسباً، مع تجنب إنشاء نص/ostringstream داخل callback قدر الإمكان. أضف fault injection للتخصيص داخل كل callback وتحقق من عدم عبور exception وأن العدادات/الـ queue لا تفسد. | مفتوحة — لا توجد exception barrier عند حدود COM. |
| CR-AUTODIAG-0003 | 217–224 | تسجيل PROPERTYKEY غير كامل / منخفضة | `OnPropertyValueChanged()` يطبع `fmtid.Data1` و`Data2` و`Data3` و`pid`، لكنه يهمل `fmtid.Data4[8]`. GUID يتكون من Data1/Data2/Data3/Data4؛ لذلك السجل لا يحتوي معرف fmtid كاملاً، وقد تتطابق النصوص الناتجة لمفتاحين يختلفان في Data4، ما يصعّب تحديد أي property تغيرت ويحد من قيمة تحليل أحداث V3/V4. | أضف الثمانية bytes من `Data4` بصيغة hex ثابتة إلى السجل أو استخدم formatter موحد لـ GUID/PROPERTYKEY. اختبر GUIDين متماثلين في Data1–Data3 مختلفين في Data4 وتأكد أن التمثيل النصي يميزهما. | مفتوحة — البيانات المسجلة لا تمثل كامل GUID. |
| CR-AUTODIAG-0004 | 593–601 | إشعارات property وCAPTURE تُحسب كأنها انتقال Endpoint خاص بمخرج الصوت / متوسطة إلى عالية | anyOsTransition يضم stateChanges وadded وremoved وdefaults وproperties في متغير واحد. لا يفصل مصدر الإشعار أو نوعه: أي property update تكفي لإعلان OS transition، كما أن أحداث IMMNotificationClient التي تخص CAPTURE أو أدواراً غير eConsole تُحسب أيضاً في defaults؛ ولا توجد مطابقة للـ flow/role مع endpoint الإخراج الذي يختبره محرك الصوت. الدليل العملي: جولة V2 رقم 204714 سجلت stateChanged=5 وdefaultChanged=15 وpropertyChanged=386، وتضمنت إشعارات صريحة flow=CAPTURE؛ ولقطة 204714 اللاحقة أضافت AudioEndpoint باسم Microphone (Realtek High Definition Audio) بمعرف capture `{0.0.1...1851BB7A-FE92-47C2-AE9A-EE7C16293F51}`، بينما بقي Render Speakers endpoint هو نفسه. ومع ذلك بقي DEFAULT_CONSOLE_ID_CHANGED=0 وFINAL_DEVICE_RECOVERIES=0. والأوضح في جولة V3 رقم 205244: stateChanged=0 وadded=0 وremoved=0 وdefaultChanged=0 وpropertyChanged=460، وDEFAULT_CONSOLE_ID_CHANGED=0 وFINAL_DEVICE_RECOVERIES=0، لكن النتيجة أصبحت OS_ENDPOINT_NOTIFICATION_OBSERVED=1 وAUTOMATIC_RESULT=OS_TRANSITION_OBSERVED_RECOVERY_NOT_CONFIRMED. هذا يثبت false positive من property-only notifications في المصدر الحالي V3، ويؤكد أن ترقية نتيجة عدم وجود إشعارات إلى INCONCLUSIVE في V3 لم تصلح تصنيف وجود الإشعار الخاطئ. | افصل anyNotification عن anyEndpointTransition. لا تحتسب property changes انتقالاً؛ وصنّفها كقناة مستقلة. اربط انتقال الإخراج بـ eRender والـ role المقصود وبمعرف endpoint ذي الصلة؛ ولا تساوِ كل CAPTURE/COMMUNICATIONS event بتغيير جهاز الإخراج. احتفظ بطوابع زمنية/معرفات endpoint، واختبر property-only وcapture-only وrender state/default منفردة. ثم اختبر event يتبعه recovery فعلياً وevent بلا recovery. | مفتوحة — خطأ تصنيف مثبت في V2/V3 وتدعمه سجلات 204714 و205244. |
| CR-AUTODIAG-0005 | 547–601 | لا يوجد ربط زمني/سببي بين notification وdevice recovery / متوسطة | `recoveredAfterEvent` يُحسب فقط من `anyOsTransition` و`stats.deviceRecoveries > 0` في snapshot نهائي. العداد تراكمي ولا يُلتقط عند كل event؛ لذا recovery حصل قبل transition أو بسبب عطل مختلف في وقت سابق يكفي لتمرير شرط «transition and recovery observed». حتى مع استبعاد properties، الشرط لا يثبت أن recovery وقع بعد transition المعني. | التقط baseline recovery counter قبل فترة الملاحظة، وراقب زيادة العداد بعد transition ذي timestamp محدد، واربط recovery بالـ endpoint ID/وقت الحدث إن أمكن. استخدم monotonic timestamps أو sequence ids، واطبع `recoveryDeltaAfterTransition` بدلاً من boolean مبني على counter نهائي غير مرتبط. اختبر recovery قبل event وevent بعد recovery، وevent يتبعه recovery، وevent بلا recovery. | مفتوحة — احتمال false positive في إثبات recovery. |
| CR-AUTODIAG-0006 | 498–510، 573–610 | نافذة جمع الأحداث لا تتطابق مع نافذة baseline/final counters / متوسطة | تؤخذ لقطة `BEFORE` عند السطر 498 قبل إنشاء/تسجيل observer عند 499–504؛ أي event يقع بين اللقطة والتسجيل لن يدخل callback counters. وفي الطرف الآخر، تُقرأ counters وتُطبع عند 576–580 ثم تُحسب النتيجة، بينما لا يتم unregister إلا عند 607 بعد `stopAll/shutdown` وانتظار 300ms؛ أي event يصل بعد قراءة العدادات وقبل unregister قد يظهر في log event line لكنه لا يدخل `OS_NOTIFICATION_COUNTS` أو `AUTOMATIC_RESULT`. polling كل 5 ثوان قد يلتقط فقط default console ID ولا يعوض جميع state/add/remove/property events المفقودة. | سجل observer قبل baseline snapshot، ثم خذ snapshot بعد registration وحدد baseline sequencing، أو أجرِ reconciliation snapshot. في النهاية أوقف مرحلة observation وألغِ التسجيل بنجاح وانتظر انتهاء callbacks قبل أخذ العدادات النهائية وإصدار النتيجة. وثق حدود نافذة القياس. اختبر event يحدث تحديداً أثناء بدء التسجيل وآخر أثناء الإغلاق. | مفتوحة — توجد نافذتا فقد محتمل للأحداث. |
| CR-AUTODIAG-0007 | 154–160، 163–174 | تسرب موارد COM عند فشل تخصيص/تحويل / منخفضة | `getDeviceId()` يأخذ `LPWSTR raw` من `IMMDevice::GetId()` ثم ينشئ `std::wstring value(raw)` قبل `CoTaskMemFree(raw)`. إذا فشل تخصيص wstring، لن يصل التنفيذ إلى تحرير ذاكرة COM؛ وهذا تكرار لنمط `CR-WASAPI-0003` في ملف التشخيص. كذلك `getFriendlyName()` يهيئ `PROPVARIANT` ثم يستدعي `PropVariantClear()` بعد تحويل الاسم؛ إذا رمى `narrow()` أثناء إنشاء string، لن ينفذ `PropVariantClear()`، فتتسرب قيمة PROPVARIANT/ذاكرتها. لا توجد معالجة عامة للاستثناءات في main. | استخدم RAII deleter لـ LPWSTR يضمن `CoTaskMemFree`، وRAII wrapper لـ PROPVARIANT يستدعي `PropVariantClear` عند كل خروج/استثناء. اختبر fault injection بعد نجاح GetId/GetValue وقبل اكتمال النسخ، وتحقق من تحرير كل الموارد. | مفتوحة — استثناء تخصيص يترك COM-owned resources دون تحرير. |
| CR-AUTODIAG-0008 | 532–533، 542–543، 607–608 | تجاهل فشل إلغاء تسجيل COM observer قبل تحريره / منخفضة إلى متوسطة | كل مسارات الخروج تستدعي `UnregisterEndpointNotificationCallback(observer)` وتتجاهل HRESULT ثم تستدعي `observer->Release()`. توثيق Microsoft يوضح أن Register/Unregister لا يستدعيان AddRef/Release نيابةً عن التطبيق، وأن التطبيق مسؤول عن إبقاء callback object حياً حتى إلغاء التسجيل؛ لذا يجب معرفة أن إلغاء التسجيل تم بنجاح قبل إسقاط المرجع الأخير. إذا فشل unregister وبقي التسجيل فعلياً، فإن Release يحذف الكائن بينما قد تبقى الخدمة قادرة على استدعاء مؤشّره، كما أن `Logger&` داخله ستنتهي حياتها بعد رجوع main. لا نزعم أن هذا يحدث في المسار الطبيعي؛ الخطر في مسار HRESULT failure غير المفحوص. | تحقق من HRESULT في كل مسار، ولا تحرر observer أو logger ownership قبل تأكيد unregister/تأمين lifetime بديل. اجمع cleanup في RAII registration guard، وسجل فشل unregister مع طريقة آمنة للإبقاء على callback والـ logger حتى نهاية عمر enumerator/process. أضف اختبار فشل unregister إن أمكن عبر wrapper/mock. | مفتوحة — cleanup يعتمد على نجاح غير متحقق. |
| CR-AUTODIAG-0009 | 69–74 في `wasapi_auto_diagnostic_test.cpp`؛ 34–40 في `wasapi_diagnostic_test.cpp` | فشل الكتابة إلى ملف النتائج لا يُبلّغ / منخفضة | `Logger::line()` يفحص `file_` قبل الكتابة، ثم يكتب ويستدعي `flush()` لكنه لا يفحص `fail()`/`bad()` بعد ذلك ولا يسجل حالة فشل sticky. إذا امتلأ القرص أو انقطعت الكتابة بعد نجاح فتح الملف، سيستمر البرنامج في طباعة console، بينما يتوقف ملف النتائج عن استقبال أسطر لاحقة بصمت؛ وقد ينهي الاختبار بنجاح دون سجل مكتمل. | افحص stream state بعد كل write/flush أو على الأقل عند الإغلاق، وسجل `LOG_FILE_WRITE_FAILED` إلى stderr/console مع status flag ينعكس في نهاية الاختبار أو exit code. تجنب محاولة إعادة الكتابة إلى stream فاشل بلا إبلاغ. اختبر مسار disk-full أو streambuf يفشل. | مفتوحة — قد يكون ملف التقرير جزئياً دون علامة فشل. |
| CR-AUTODIAG-0010 | 469–471، 550–571 | مدخل مدة التشغيل غير محقق ولا يوجد حد أعلى / منخفضة | `std::atoi(argv[2])` لا يميز النص غير الرقمي من الصفر، ولا يوفر مساراً موثوقاً لاكتشاف overflow إذا تجاوز النص مجال `int`. لا يوجد حد أعلى لمدة الاختبار؛ يمكن إدخال INT_MAX أو قيمة كبيرة جداً لتشغيل حلقة لسنوات، وعند `durationSeconds==INT_MAX` فإن زيادة متغير الحلقة `second` بعد آخر دورة قد تتجاوز signed int. القيمة السالبة/الصفرية تُقص إلى 10 دون توضيح للمستخدم. | استخدم `strtol` أو `std::from_chars` مع فحص كامل النص وrange، وحد أقصى عملي موثق (مثلاً مدة قصوى يحددها test harness)، وأعد exit code/usage error عند مدخل malformed أو تجاوز الحدود بدلاً من القص الصامت. اجعل عداد الحلقة من نوع واسع وتجنب overflow. اختبر null/empty/abc/negative/0/INT_MAX/out-of-range. | مفتوحة — parsing/range غير محكومين. |
| CR-AUTODIAG-0011 | `wasapi_auto_diagnostic_test.cpp`: getDefaultEndpointPeak() عند 381–395؛ logEngine() عند 439–464؛ WINDOWS_ENDPOINT_SIGNAL_OBSERVED عند نهاية الاختبار | Peak meter الخاص بالـ endpoint لا ينسب النشاط إلى Audio Engine test tone / متوسطة | يستدعي الاختبار `IMMDevice::Activate(IAudioMeterInformation)` على default `eRender/eConsole` endpoint ثم يعدّ أي `maximumEndpointPeak > 0.0001` دليلاً على `WINDOWS_ENDPOINT_SIGNAL_OBSERVED=1`. هذه الواجهة تقيس نشاط stream على مستوى endpoint ولا تربط العينة بـ `IAudioClient` أو session الخاصة بمحركنا؛ لذلك يمكن لأي تطبيق/صوت آخر على endpoint نفسه أن يرفع القراءة، ولا يمكن إثبات أن العينة كانت نغمة 440Hz أو one-shot التي أنشأها الاختبار. تؤكد Microsoft أن GetPeakValue يعيد قمة عينات stream خلال device period وأن العداد قد يكون hardware أو software: https://learn.microsoft.com/en-us/windows/win32/api/endpointvolume/nf-endpointvolume-iaudiometerinformation-getpeakvalue ، https://learn.microsoft.com/en-us/windows/win32/coreaudio/peak-meters ، https://learn.microsoft.com/en-us/windows/win32/api/endpointvolume/nn-endpointvolume-iaudiometerinformation. في سجلي 204714 و205244 وصل MAX_ENDPOINT_PEAK_OBSERVED إلى 1.0، لكن لا توجد بيانات session attribution أو spectral signature تثبت مصدر هذا المستوى. | افصل القياسين: `ENDPOINT_OUTPUT_ACTIVITY_OBSERVED` كمعلومة عامة، و`ENGINE_TEST_SIGNAL_IDENTIFIED` لا يُعلن إلا إذا تم التقاط صوت الاختبار نفسه عبر WASAPI loopback والتحقق من تردده/توقيعه أو استخدام آلية session-specific موثوقة. أضف baseline قبل تشغيل النغمة، واختباراً مع مصدر صوت خارجي غير تابع للمحرك، وحالة صمت للمحرك مع بقاء مصدر آخر نشط؛ يجب ألا تُسجل هذه الحالات على أنها دليل خرج المحرك. لا تدّعِ السماع الفيزيائي حتى لو تم التعرف على الإشارة برمجياً. | مفتوحة — احتمال false positive في إثبات خرج محرك الاختبار. |

### 17.2 نقاط فُحصت ولم يظهر فيها خلل مباشر

- `ComPtr<T>` غير قابل للنسخ ويحرر الواجهة عبر `Release()`، و`put()` يحرر القيمة السابقة قبل تمرير عنوان المؤشر إلى COM؛ لا يظهر double release في الاستخدامات الحالية.
- `CoInitializeEx(COINIT_MULTITHREADED)` يقبل `S_OK` و`S_FALSE` لأن الفحص يستخدم `FAILED`، ويُوازن بـ `CoUninitialize()` من `CoScope`. عند فشل COM init يعود قبل إنشاء `CoScope`، وهذا صحيح.
- ترتيب `EndpointObserver` في مسار النجاح الطبيعي هو register ثم unregister ثم Release؛ عدم وجود AddRef إضافي بعد التسجيل ليس خطأ، لأن توثيق Microsoft يوضح أن هاتين الدالتين لا تستدعيان AddRef/Release، وعلى التطبيق الاحتفاظ بمرجع callback بنفسه.
- تعريف MinGW المحلي لـ `IAudioMeterInformation` يطابق ترتيب الواجهات الأربع بعد `IUnknown` في هذه الواجهة، ويستخدم GUID ثابتاً معروفاً بدلاً من الاعتماد على `__uuidof` للـ shim.
- `getJackTelemetry()` لا يستنتج presence من `IsConnected` إلا عندما ينجح `IKsJackDescription2` وتكون `JACKDESC2_PRESENCE_DETECT_CAPABILITY` مضبوطة؛ وعند غياب capability أو الاستعلام يعيد UNKNOWN/UNRELIABLE. كما يحدّد عدد jack من `IKsJackDescription` ولا يفهرس Description2 إلا إذا كان index ضمن `jackCount2`.
- `makeTone()` يتحقق من finite frequency/amplitude والحد Nyquist والـ amplitude قبل تحويل PCM إلى int16؛ والقيم الثابتة المستخدمة في main تقع ضمن المجال.
- `oneShotStarted` يمثل نجاح الحصول على VoiceHandle/إدراج الطلب، والسطر النهائي يسميه `ONE_SHOT_PROBE_WAS_QUEUED`، لذا لا نزعم أنه دليل مستقل على سماع one-shot؛ هذا التسمية متسقة مع معنى المتغير.
- لا يُغيّر الاختبار سياسة default endpoint ولا يعطّل أجهزة، ولا يحاول إنشاء unplug/replug اصطناعي؛ هذه الحدود موضحة في header/log messages وهي قرار أمان صحيح.

### 17.3 مصادر عقد Windows ذات الصلة

- [Microsoft Learn — IMMNotificationClient](https://learn.microsoft.com/en-us/windows/win32/api/mmdeviceapi/nn-mmdeviceapi-immnotificationclient): callback methods should be nonblocking and should not wait on synchronization objects.
- [Microsoft Learn — RegisterEndpointNotificationCallback](https://learn.microsoft.com/en-us/windows/win32/api/mmdeviceapi/nf-mmdeviceapi-immdeviceenumerator-registerendpointnotificationcallback): register/unregister do not call the callback object's AddRef/Release; client owns its lifetime.
- [Microsoft Learn — UnregisterEndpointNotificationCallback](https://learn.microsoft.com/en-us/windows/win32/api/mmdeviceapi/nf-mmdeviceapi-immdeviceenumerator-unregisterendpointnotificationcallback): documents HRESULT results including E_NOTFOUND.

### 17.4 قرار هذا الملف

**اكتملت المراجعة الساكنة لـ `wasapi_auto_diagnostic_test.cpp` بنسبة 100%، من الأسطر 1 إلى 613.** سُجلت 10 ملاحظات فنية تخص blocking COM callbacks، سلامة exception boundary، اكتمال PROPERTYKEY، تصنيف transition/recovery، نافذة جمع الأحداث، إدارة موارد COM، نتيجة logger، والتحقق من duration. لم يُشغّل البرنامج على Windows ولم يتغير كود الاختبار.

---
## 18. التدقيق الفني التفصيلي — `MyProject/wasapi_diagnostic_test.cpp`

**الملف:** `MyProject/wasapi_diagnostic_test.cpp`  
**Blob SHA:** `207f903d7cde5f2bdb07b9a74de31fb162645b32`  
**النطاق:** الأسطر 1–350 كاملة.  
**المراجع المرتبطة:** `audio.h` و`audio_engine.cpp` و`audio_internal.h` و`audio_wasapi.cpp` و`CMakeLists.txt` و`wasapi_auto_diagnostic_test.cpp` و`wasapi_smoke_test.cpp`.  
**نوع الفحص:** قراءة ساكنة كاملة لمساعدات الاختبار وتدفق المراحل الثلاث، وإدخال المستخدم، وتهيئة المحرك وتشغيل الأصوات والمراقبة وتفسير النتائج والإغلاق. لم يُشغّل البرنامج على Windows.

### 18.1 الملاحظات الفنية

| المعرّف | الأسطر | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | الحالة |
|---|---|---|---|---|---|
| CR-DIAG-0001 | 273–290 | مدة probe تخالف تعليمات الاختبار / منخفضة | رسالة `PHASE_2_PREP` تقول إن الاختبار سيشغل «quiet 30-second one-shot tone»، لكن `makeTone(48000, 48000u * 60u, ...)` ينشئ صوتاً طوله 60 ثانية، كما يؤكد سجل `ONE_SHOT_PROBE_STARTED` النص `duration=60s`. يختلف دليل التشغيل المكتوب عن السلوك الفعلي؛ وقد يخطط المستخدم لتوقيت فصل الجهاز على أساس 30 ثانية بينما الاختبار ينتظر/يعرض 60 ثانية. | وحّد المدة في ثابت واحد `kOneShotProbeSeconds` واستخدمه في عدد الإطارات ورسالة المستخدم ورسالة السجل. أضف فحصاً حسابياً/اختباراً يثبت أن المدة المسجلة تطابق `frames/rate`. | مفتوحة — تناقض مباشر بين التعليمات والتنفيذ. |
| CR-DIAG-0002 | 278–307 | one-shot قد ينتهي قبل تنفيذ إجراء الفصل / متوسطة | يُنشأ one-shot بطول 60 ثانية ويُدرج قبل استدعاء `waitForAction()` الذي ينتظر إدخال المستخدم دون مهلة. إذا احتاج المستخدم أكثر من 60 ثانية لفصل/تعطيل الجهاز، تنتهي النغمة قبل وقوع الحدث؛ ثم يبدأ `monitor()` بعد أن يعلن المستخدم أن الإجراء اكتمل. بذلك قد لا توجد أي one-shot نشطة أثناء إعادة فتح الجهاز، رغم أن التقرير يسجل `ONE_SHOT_PROBE_STARTED` و`AFTER_DISCONNECT_ONE_SHOT_CHECK`. لا يتم فحص حالة `oneShotHandle` بعد التعافي ولا وجود output للصوت تحديداً. | لا تبدأ مؤقت probe قبل انتظار المستخدم. اطلب الجاهزية أولاً، ثم ابدأ probe بفترة كافية/looped controlled source مباشرةً قبل طلب التنفيذ الفوري، أو استخدم probe loopable ويوقفه البرنامج بعد انتهاء نافذة المراقبة. سجّل/تحقق من أن الصوت كان نشطاً عند لحظة الانقطاع وعند أول render بعد recovery، ولا تكتف بنجاح enqueue. اختبر تأخير المستخدم أكثر من مدة probe الحالية. | مفتوحة — نافذة الإجراء البشري غير محدودة مقابل probe محدودة. |
| CR-DIAG-0003 | 262–271، 292–307، 309–319، 327–347 | نسبة recovery إلى مرحلة المستخدم غير محكمة / متوسطة | `beforeSwitchRecoveries` و`beforeDisconnectRecoveries` و`beforeReconnectRecoveries` تُلتقط قبل عرض prompt وانتظار المستخدم. الزمن بين baseline وقيام المستخدم بالإجراء غير محدد؛ لذلك أي recovery يقع أثناء الانتظار قبل أن يبدل المستخدم الجهاز/يفصله/يعيده سيظهر ضمن phase delta وكأنه مرتبط بالإجراء. ثم يحسب `HOTSWAP_RESULT` من `finalStats.deviceRecoveries > 0` بصورة كلية ولا يستخدم deltas المسجلة في القرار؛ كما أن exit code النهائي يعيد 0 متى نجح `basicPass` حتى إن لم تحدث recovery في أي مرحلة. التقرير إذن يجمع deltas للمراجعة اليدوية لكنه لا يثبت causality ولا يجعل حالة hot-swap قابلة للتمييز آلياً عن basic health. | خذ baseline الخاص بكل مرحلة بعد تأكيد المستخدم أنه أكمل الإجراء مباشرةً وقبل نافذة monitor، أو أضف علامة زمنية واضحة قبل وبعد الإجراء. اجعل النتيجة التفصيلية مستقلة عن `BASIC_RESULT`، وقرر صراحةً هل exit code يمثل صحة backend فقط أم نجاح سيناريو hot-swap. إذا كان المطلوب automation قابل للفرز، استخدم exit code منفصلاً أو ملف نتيجة فيه basic/recovery status لكل مرحلة. اختبر recovery أثناء prompt وقبل الإجراء، وrecovery أثناء monitor، وعدم recovery مطلقاً. | مفتوحة — phase attribution وexit contract لا يمثلان تحققاً من التعافي لكل إجراء. |
| CR-DIAG-0004 | 166–178، 211–347 في `wasapi_diagnostic_test.cpp`؛ و16–46، 51–153 في `wasapi_smoke_test.cpp` | لا توجد exception boundary للبرنامج / منخفضة إلى متوسطة | `makeTone()` ينشئ `std::vector`، وبناء السجلات يستخدم `std::string`/`std::ostringstream`، والـ Logger ينشئ نص timestamp ويكتب عبر streams. هذه العمليات يمكن أن ترمي `std::bad_alloc` أو `std::length_error` أو استثناءات stream إذا فُعّلت exceptions. لا يوجد `try/catch` حول `main` أو مراحل التجربة؛ لذلك قد يخرج البرنامج دون سجل منظم أو تنفيذ مسار توقف/إغلاق المحرك عند فشل تخصيص بعد `initialize()`. بعض الموارد لها destructors، لكن لا توجد guard مخصصة تربط shutdown/النتيجة/ملف السجل بكل مسارات الاستثناء. | أضف top-level exception boundary مع RAII لإغلاق المحرك وتسجيل النتيجة، مع ضمان أن معالجة OOM نفسها لا تعتمد على تخصيصات جديدة. يمكن أيضاً حصر catch حول بناء الصوت/الرسائل وإرجاع status واضح. اختبر fault injection بعد initialize وقبل/أثناء makeTone وlogging. | مفتوحة — استثناءات التخصيص لا تتحول إلى فشل تشخيصي مضبوط. |
| CR-DIAG-0005 | 293–319 في `wasapi_diagnostic_test.cpp`؛ تشغيل V1 `184050` | مرحلة إعادة التوصيل قد تُسجّل مكتملة دون مرحلة فصل سابقة / منخفضة | إذا اختار المستخدم `S` في PHASE_2، يوقف الاختبار one-shot ويكتب `PHASE_2_DISCONNECT_SKIPPED`، لكنه يستمر إلى PHASE_3 ويقبل `D` كـ `USER_ACTION_COMPLETED phase=PHASE_3_ENDPOINT_RECONNECT` ثم يسجل snapshots باسم `AFTER_ENDPOINT_RECONNECT` ويحسُب recovery delta. التعليمات تقول للمستخدم أن يختار `S` إذا تخطى الفصل، لكن الكود لا يفرض ذلك ولا يمنع حالة انتقال غير صالحة. سجل 184050 يثبت وقوعها: Phase2 skipped، one-shot cancelled، ثم Phase3 completed، بينما لم يحدث فصل سابق في هذا التشغيل؛ recovery ظل صفراً والنتيجة النهائية INCONCLUSIVE، لذا لا نعد هذه الجولة نجاحاً كاذباً، لكن سجل المرحلة الثالثة يصف إجراءً لم تسبقه مرحلة فصل موثقة وقد يضلل التحليل اللاحق. | نمذج مراحل الاختبار كآلة حالات. عند تخطي PHASE_2، اجعل PHASE_3 skipped تلقائياً أو ارفض `D` برسالة تشرح أن إعادة التوصيل غير صالحة دون فصل سابق. سجل `PHASE_3_NOT_APPLICABLE` منفصلاً عن `PHASE_3_RECONNECT_SKIPPED`، ولا تسجل AFTER_ENDPOINT_RECONNECT في هذه الحالة. أضف تحققاً ثابتاً لترتيب phase transitions، واختبر completed/skip/error combinations. | مفتوحة — نزاهة تسلسل المراحل والسجل. |

### 18.2 ملاحظات سابقة تمتد إلى هذا الملف — لا نكرر جذورها

- **`CR-AUTODIAG-0009`:** `Logger::line()` في هذا الملف أيضاً يكتب `file_` ثم `flush()` دون فحص حالة stream بعد الكتابة. أُضيف هذا الموضع (الأسطر 34–40) إلى نطاق الملاحظة نفسها: قد يكون ملف التقرير ناقصاً رغم استمرار البرنامج وخروجه بنتيجة عادية.
- **`CR-INTERNAL-0006`:** `logSnapshot()` يقرأ `engine.getStats()` ثم `engine.getBackendError()` على حدة؛ هذه لقطتان ذريتان منفصلتان وليستا snapshot موحداً متسقاً زمنياً. هذه حالة أخرى من فصل قراءات telemetry، ونحتفظ بالملاحظة الأصلية ولا ننشئ واحدة جديدة.
- لا نستخدم معرفاً جديداً لسلوك قديم: التسجيل والتجميع في Logger هنا يحدثان من خيط main فقط ولا يسببان مشكلة callback blocking كما في `CR-AUTODIAG-0001`.
- `engine.tryStopVoice(oneShotHandle, true)` عند تخطي disconnect يتجاهل قيمة النجاح؛ لكن `stopAll(false)` ينفذ قبل نهاية البرنامج على أي حال، ولا يغير التجاهل نتيجة cleanup النهائية. يمكن تحسين تسجيل فشل الإلغاء، لكن لم نسجله عيباً مستقلاً في هذه الجولة.

### 18.3 ما فُحص ولم يظهر فيه خلل مباشر

- `waitForEnter()` و`waitForAction()` يتعاملان مع EOF/stdin failure ويعيدان `InputError`؛ لا يبقى البرنامج عالقاً داخل حلقة الإدخال عند انقطاع stdin.
- `waitForAction()` لا يعتبر النص إلا D/d/done/DONE أو S/s/skip/SKIP؛ لا يقبل المسافات أو صيغ mixed-case مثل `Done`. هذا قيد UX بسيط وليس خللاً في إدارة المحرك أو سلامة البيانات.
- `makeTone()` يتحقق من rate غير صفري، وعدد frames الذي يمكن ضربه في حجم int16 دون تجاوز `size_t`، وأن frequency وamplitude finite، وأن frequency أقل من Nyquist وamplitude ضمن `(0,0.8]`. جميع القيم الثابتة الحالية تحقق هذه الشروط، والتحويل إلى int16 يقع ضمن المجال.
- `48000u * 60u` لا يفيض في نوع unsigned int؛ حاصل الضرب 2,880,000 قبل تحويله إلى `size_t`.
- `monitor()` يستخدم مدد ثابتة موجبة، وينفذ `collectGarbage()` مرة كل ثانية؛ لم يظهر خطأ في عداد الحلقة أو تجاوز بسبب قيم argv لأن الملف لا يأخذ مدة من command line.
- كائن `tone` و`oneShotProbe` يحتفظان بملكية shared buffer خلال الاختبار، و`loopVoice` و`oneShotHandle` يحتفظان بالمقابض؛ لا يظهر dangling PCM من المتغيرات المحلية. `engine.stopAll(false)` قبل shutdown يوقف الأصوات المفعلة ضمن المسار الطبيعي.
- الفحص غير Windows مقصود: يسجل build info ثم يعود برسالة أن الاختبار يحتاج WASAPI؛ CMake يبني هذه الأداة أصلاً على Windows فقط.
- `USER_ACTION_COMPLETED` يمثل تأكيد المستخدم اليدوي لا برهاناً آلياً على أن Windows غيّر endpoint؛ هذا حد تصميم موضح بطبيعة V1 التفاعلية، ويجب عدم تفسيره كـ OS notification.

### 18.4 قرار هذا الملف

**اكتملت المراجعة الساكنة لـ `wasapi_diagnostic_test.cpp` بنسبة 100%، من الأسطر 1 إلى 350.** سُجلت 4 ملاحظات جديدة تخص تناقض مدة probe، واحتمال انتهائها أثناء انتظار الإجراء، وإسناد recovery إلى مرحلة غير دقيقة، وغياب exception boundary. كما رُبطت مشكلتا logger وsnapshot بالملاحظات السابقة دون تكرار معرفاتهما. لم يُشغّل البرنامج على Windows ولم يتغير كود الاختبار.

---
## 19. التدقيق الفني التفصيلي — `MyProject/wasapi_smoke_test.cpp`

**الملف:** `MyProject/wasapi_smoke_test.cpp`  
**Blob SHA:** `62467caefeca27abb445719a3981686f2c4c6ad8`  
**النطاق:** الأسطر 1–154 كاملة.  
**المراجع المرتبطة:** `audio.h` و`audio_engine.cpp` و`audio_internal.h` و`audio_dsp.cpp` و`audio_wasapi.cpp` و`CMakeLists.txt` و`wasapi_diagnostic_test.cpp` و`wasapi_auto_diagnostic_test.cpp`.  
**نوع الفحص:** قراءة ساكنة كاملة لتوليد stereo/mono PCM، وتهيئة WASAPI، وتسلسل تشغيل 2D/3D، وتحريك voice، وlow-pass toggling، وفترة hot-swap، وإحصاءات النهاية وشروط الخروج. لم يُشغّل على Windows.

### 19.1 الملاحظات الفنية

| المعرّف | الأسطر | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | الحالة |
|---|---|---|---|---|---|
| CR-SMOKE-0001 | 127–132، 138–153 | hot-swap غير مختبر فعلياً رغم تسمية الاختبار / متوسطة | نافذة hot-swap مدتها 2.5 ثانية فقط (`100 × 25ms`) ويُطلب من المستخدم أن «يحاول» تبديل جهاز Windows خلالها دون prompt انتظار/تأكيد أو رصد endpoint identity. `deviceRecoveries` يُطبع فقط ولا يدخل شرط النجاح، والبرنامج يرجع 0 إذا كان `renderedFrames>0` و`droppedCommands==0` حتى لو لم يحدث أي تبديل أو recovery. من غير المرجح أن تتيح 2.5 ثانية إكمال فتح Settings وتغيير الجهاز، وحتى إذا لم يبدّل المستخدم شيئاً يبقى الاختبار PASS. لذلك يختبر هذا الجزء استمرار backend لفترة قصيرة، ولا يثبت hot-swap. | افصل Smoke Playback عن Hot-swap. اجعل hot-swap خطوة تفاعلية تنتظر تأكيد المستخدم أو تعتمد endpoint notifications/polling وهوية endpoint، ثم قس recovery delta بعد الإجراء. إذا كانت hot-swap اختيارية، اطبع `SKIPPED/INCONCLUSIVE` ولا تعرضها كجزء تم اجتيازه من smoke. اختبر بدون تبديل وبوجود تبديل ناجح وفشل recovery. | مفتوحة — شرط النتيجة لا يثبت الفرضية المسماة. |
| CR-SMOKE-0002 | 67–69، 138–153 | شرط صحة نهائي لا يكشف توقف backend بعد أول render / متوسطة | يلتقط `initStats.backendRunning` بعد initialize ويطبعه فقط، لكن في النهاية لا يشمل شرط `stats.backendRunning` ولا `err.occurrences`/مرحلة الخطأ؛ النجاح يعتمد فقط على `stats.renderedFrames != 0` و`stats.droppedCommands == 0`. إذا عمل backend وأنتج بعض الإطارات ثم توقف/فشل قبل نهاية السيناريو، سيبقى `renderedFrames>0` ويمكن للبرنامج أن يرجع 0 مع `backendRunning=false` أو أخطاء backend متراكمة. هذا يجعل final health weaker من واجهة الإحصاءات المتاحة. | اجعل pass criterion يشمل `stats.initialized` و`stats.backendRunning`، وافحص backend error وفق سياسة معلنة (مثلاً لا يوجد خطأ حرج مستمر أو فشل غير متعافٍ)، مع طباعة stage/code/occurrences. قِس صحة backend في عدة نقاط أثناء الاختبار لا في النهاية فقط. أضف اختباراً يوقف backend بعد أن renderedFrames أصبحت غير صفرية ثم يتحقق من nonzero exit. | مفتوحة — false pass ممكن بعد عطل لاحق. |
| CR-SMOKE-0003 | 71–88، 90–125، 138–153 | لا يوجد تحقق من خروج صوت مسموع / متوسطة | كل التأكيدات تعتمد على نجاح `play2D/play3D` في الحصول على handle، نجاح `updateVoice`، وارتفاع `renderedFrames`. هذه إشارات برمجية إلى قبول الصوت ومعالجة/إرسال إطارات، لكنها لا تثبت أن الإشارة وصلت من DAC أو أن الجهاز غير muted أو أن volume/route الفيزيائي يسمح بسماعها. لا يوجد loopback capture/meter أو خطوة تطلب من المشغّل تأكيد سماع left/right stereo والـ 3D pulse، و`renderedFrames` يمكن أن يتقدم مع endpoint muted أو output inaudible. لذلك قد يسمى الاختبار «Live playback» ويمر رغم عدم سماع أي صوت. | أضف مستوى تحقق صريحاً: على الأقل prompt للمستخدم لتأكيد اليسار ثم اليمين ثم استمرار الـ 3D، أو loopback capture على endpoint مناسب لمقارنة RMS/الترددات بعد render، مع التمييز بين `ENGINE_RENDER_PASS` و`AUDIBLE_OUTPUT_CONFIRMED`. لا تعتبر frame counter وحده دليل audibility. اختبر endpoint muted وvolume صفر/غير مسموع، ثم جهازاً يعمل. | مفتوحة — فجوة بين software render والتحقق الفيزيائي للصوت. |

### 19.2 نقاط فُحصت ولم يظهر فيها خلل حسابي مباشر

- `makeStereoPingPong()` يضمن `frames>=2` قبل حساب `half=frames/2`، فلا توجد قسمة modulo على صفر. حد `frames<=SIZE_MAX/2` يمنع overflow في `frames*2` عند تحديد عدد عناصر المتجه؛ حجم المتجه الفعلي يبقى خاضعاً لحدود `vector::max_size` والتخصيص.
- `makeMonoPulse()` يستخدم rate موجباً وعدد frames موجباً، ويولد عينات من مزيج 220/440 Hz عند 22,050 Hz؛ Nyquist يظل أعلى من الترددين. القيم المستخدمة حالياً ثابتة وصحيحة.
- سعة `makeStereoPingPong` لا تتجاوز 0.35 قبل int16 conversion، وسعة `makeMonoPulse` مقيدة بـ `std::clamp` إلى `[-1,1]`، لذلك التحويل إلى int16 لا يتجاوز النطاق.
- `stereo` عبارة عن 72,000 frame عند 48kHz = 1.5 ثانية؛ 36,000 frame لكل قناة اختبارية، والـ modulo envelope لا يخرج عن حدود المتجه. `pulse` مدته ثانية واحدة ويعمل looping في مسار 3D.
- `play2D` و`play3D` يتحقق الاختبار من مقابضهما، كما يتحقق من نتيجة كل `updateVoice()`؛ إذا فشل قبول الأمر أو تعذر المقبض يظهر failure مبكر ويتبع ذلك shutdown.
- الحلقة 3D تنفذ 150 خطوة × 25ms ≈ 3.75 ثانية؛ والتحويل من `sin/cos` إلى float في نطاق ±1800 آمن. low-pass يُضبط عند step 50 ثم يعاد إلى bypass عند step 100.
- `stopAll(false)` يتبعها انتظار 50ms ثم `collectGarbage()` قبل snapshots؛ لا يظهر استخدام مباشر لمؤشر PCM منتهي العمر.
- CMake يبني هذا الهدف على Windows ضمن WASAPI tools، وعدم تسجيل WASAPI smoke ضمن CTest مغطى مسبقاً في `CR-CMAKE-0003`؛ لا نكرر مشكلة registration هنا.

### 19.3 ملاحظات سابقة تمتد إلى هذا الملف

- **`CR-DIAG-0004`:** هذا البرنامج أيضاً ينشئ `std::vector` لمخازن PCM ولا يضع exception boundary على `main`; تم توسيع نطاق نفس مشكلة عدم تحويل OOM/`length_error` إلى نتيجة smoke مضبوطة. لا نكررها كمعرف جديد.
- **`CR-AUDIOH-0007`:** `setListener()` و`setEnvironmentLowPass()` واجهتان `void`، فلا يستطيع الاختبار التحقق من قبول كل command بصورة فردية. عداد `droppedCommands` النهائي يلتقط بعض حالات الرفض، لكنه لا يثبت تطبيق كل إعداد؛ لا ننشئ تكراراً للملاحظة العامة.

### 19.4 قرار هذا الملف

**اكتملت المراجعة الساكنة لـ `wasapi_smoke_test.cpp` بنسبة 100%، من الأسطر 1 إلى 154.** سُجلت 3 ملاحظات جديدة تخص اختبار hot-swap، وشرط صحة backend النهائي، وغياب قياس audibility. وُسّعت الملاحظة `CR-DIAG-0004` لتشمل غياب exception boundary في هذا الملف أيضاً. لم يُشغّل الاختبار على Windows ولم يتغير كود التنفيذ.

---
## 20. المراجعة الساكنة لملف `MyProject/miniaudio.h.orig`

**الملف:** `MyProject/miniaudio.h.orig`  
**Blob SHA:** `02d2a91841fbc1650f655457420434f6924a4745`  
**المرجع الرسمي المقارن:** `mackron/miniaudio/miniaudio.h` عند ref `0.11.26` — Blob SHA: `b8f61372d97c88b54b97227a5d1d60902726b8e4`.  
**الحجم:** النسخة المحلية 99,516 سطراً / 4,250,331 محرفاً؛ نسخة upstream عند الإصدار نفسه 96,950 سطراً / 4,161,918 محرفاً.  
**الهوية المعلنة:** `miniaudio v0.11.26 — 2026-10-31`، ومطابقة لنسخة upstream من حيث banner/version macros.  
**الحالة:** اكتملت المراجعة الساكنة لجميع مقاطع الملف، بما فيها backends وDecoders وResource Manager وNode Graph وEngine ومقطع Auto Generated. أُغلقت حالة الملف في قائمة الجرد؛ لا يعني ذلك أن البناء أو الاختبارات التنفيذية قد شُغّلت.

### 20.1 نتيجة فحص المصدر والمنشأ

- ترويسة `.orig` تعلن miniaudio v0.11.26 بتاريخ 2026-10-31، والـ upstream المرجعي عند ref `0.11.26` يعلن الإصدار والتاريخ نفسيهما.
- رغم تطابق الإصدار المعلن، لا تمثل `.orig` نسخة مطابقة من ملف upstream: حجمها يزيد 2,566 سطراً. محاذاة مقارنة مبنية على الأسطر الفريدة المتطابقة أعطت 35,212 مرساة متسلسلة، و378 كتلة اختلاف محاذاة (378 hunks قبل تجميع المناطق القريبة)، موزعة على عشرات مناطق الكود. مجموع أسطر الكتل غير المتطابقة بعد تقليم البادئات/اللواحق المتطابقة بلغ 3,747 سطراً محلياً مقابل 1,181 سطراً في upstream؛ هذه أعداد داخل مناطق الاختلاف وليست عدّاً حرفياً لكل سطر مختلف، لأن التكرارات قد لا تدخل في المرساة الفريدة.
- من أبرز المناطق التي ظهر فيها اختلاف محلي: حسابات الأحجام والتحقق من overflow، WASAPI، DirectSound، WinMM، Linux semaphore، OSS، PulseAudio، JACK، CoreAudio، sndio/audio4، OpenSL، device enumeration، PCM/ring buffers، decoder/resource manager، node graph، WAV/FLAC/MP3، وengine time/fade.
- الاستنتاج الحالي: كلمة `.orig` تعني «مرجعاً محلياً سابقاً» في تنظيم المشروع، ولا يجوز وصف الملف بأنه pristine upstream أو الاعتماد على رقم الإصدار وحده لإثبات سلامة كل محتواه.
- رأس الترخيص يتيح اختيار Public Domain/Unlicense أو MIT No Attribution. يجب الحفاظ على نص الترخيص المختار/المتاح كاملاً عند توزيع الملف وعدم حذف كتلة الترخيص النهائية.

### 20.2 مجموعة أولية: حدود الذاكرة والـ semaphore والواجهات المشتركة

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0001 | 3,916–3,924؛ 4,496–4,502؛ 18,343–18,405 | تخزين `sem_t` داخل حقل معلن كـ `pthread_mutex_t` / عالية | عند Linux من دون `MA_NO_NATIVE_SEMAPHORE` يعلن الكود `ma_pthread_mutex_t` كـ alias لـ `pthread_mutex_t` (`3918`)، ثم يعلن `ma_semaphore.lock` بهذا النوع (`4500`). بعد ذلك يقوم المسار المحلي الجديد بتمرير `&pSemaphore->lock` إلى `sem_init/sem_wait/sem_post/sem_destroy` بعد cast إلى `sem_t*` (`18364/18377/18386/18401`). فحوص `sizeof` والمحاذاة في `18351–18354` تتحقق فقط من الحجم/المحاذاة ولا تغيّر النوع المعلن للكائن ولا تجعل `pthread_mutex_t` متوافقاً مع `sem_t`. وفق C 6.5p6–p7، النوع الفعّال للكائن ذي النوع المعلن يبقى نوعه المعلن، والوصول إليه عبر lvalue من نوع غير متوافق (ما لم يقع ضمن استثناءات aliasing المحددة) غير مسموح؛ وواجهة POSIX تعرف `sem_init(sem_t *sem,...)` على أنها تهيئ كائن semaphore عند العنوان المحدد. كذلك عند `MA_NO_PTHREAD_IN_HEADER` يصبح الحقل union تخزين خاصاً بالـ mutex، وليس `sem_t` أيضاً. هذه الإضافة غير موجودة في upstream 0.11.26؛ upstream يستخدم pthread mutex+condition variable للـ POSIX semaphore، لذلك هذا خطر أدخلته طبقة التعديل المحلية. | لا تعِد استخدام مساحة `pthread_mutex_t` كـ `sem_t` عبر pointer cast. استخدم storage عضو/union معرفاً بشكل صحيح يحتوي `sem_t` عند تفعيل المسار، مع المحافظة الصريحة على ABI إن كان تغيير `ma_semaphore` layout غير مقبول؛ أو عطّل المسار الأصلي حتى اعتماد تخزين صحيح. اختبر build/runtime على glibc/musl و32/64-bit، وتحقق من size/alignment دون الاعتماد عليهما كبديل عن توافق النوع. | تعديل محلي مقارنة بـ upstream؛ مفتوحة. |
| CR-ORIG-0002 | 18,356–18,365؛ 18,408–18,429؛ 6,631–6,634 | عقد `initialValue` غير محقق/اختلاف سلوك بين native وfallback / منخفضة إلى متوسطة | API يعلن `ma_semaphore_init(int initialValue, ...)` من دون توثيق مجال القيمة أو التحقق من أنها غير سالبة ولا تتجاوز الحد المدعوم. المسار native يحول `int` إلى `unsigned int` مباشرةً عند `sem_init`؛ قيمة سالبة تتحول إلى قيمة unsigned كبيرة، وPOSIX sem_init يرفض القيمة إذا تجاوزت `SEM_VALUE_MAX` بـ `EINVAL`. أما fallback pthread فيخزن القيمة السالبة كما هي، و`wait()` ينتظر فقط أثناء `value == 0`؛ بالتالي قيمة سالبة لا تنتظر، ثم تنقص أكثر. هذا ينتج سلوكاً غير متسق بين تهيئتي Linux لنفس مدخل API. لا تظهر حالياً استدعاءات داخلية سالبة؛ المشكلة في عقد API والتحقق من المدخلات. | تحقق من `initialValue >= 0` قبل المسارات كلها، وأعلن الحد الأقصى إن كان قابلاً للتحديد، وأعد خطأً ثابتاً عند تجاوزه. أضف اختبارات للـ -1 و0 و1 والحد المسموح والحد+1 في native وfallback. | مشكلة عقد/تحقق في API؛ أصل fallback موجود upstream، والمسار native يضيف اختلافاً جديداً؛ مفتوحة. |
| CR-ORIG-0003 | 19,702–19,724؛ `ma_job_queue_uninit()` عند 19,757 وما بعدها | تجاهل فشل تهيئة semaphore ثم إعلان queue جاهزاً / متوسطة  | `ma_job_queue_init_preallocated()` يستدعي `ma_semaphore_init(0,&pQueue->sem)` ويتجاهل `ma_result`، ثم يكمل تهيئة queue ويعيد `MA_SUCCESS`. إذا فشلت `sem_init` أو `pthread_mutex_init/cond_init` بسبب resource exhaustion أو backend/system error، يظل semaphore غير مهيأ بينما queue يبدو صالحاً؛ عمليات wait/release تستخدم هذا المورد لاحقاً. وعند uninit ينفذ `ma_semaphore_uninit()` لأن flag queue يشير إلى blocking mode، رغم أن init ربما فشل. قارنا موضع الاستدعاء مع upstream 0.11.26 ووجدنا تجاهل نتيجة `ma_semaphore_init` نفسه موجوداً هناك؛ لذا هو عيب موروث في baseline وليس regression من تعديل native semaphore، لكنه يظل موجوداً في `.orig` الحالية ويجب ألا يضيع من المراجعة. | افحص نتيجة init وأعدها مباشرةً قبل نشر queue كجاهزة. عند أي failure نظف slot allocator/heap وأعد object لحالة zero/known state؛ ولا تستدعِ uninit على semaphore لم يتم تهيئته. أضف fault injection لفشل sem_init/mutex_init/cond_init ثم تحقق أن init يفشل بأمان ولا تنفذ العمليات على semaphore غير مهيأ. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0004 | 25,100؛ `ma_mutex_init__win32()` عند 18,514–18,521؛ lock/unlock عند 18,529–18,536؛ uninit عند 24,220 | تجاهل فشل إنشاء rerouteLock / متوسطة | يهيئ WASAPI `rerouteLock` باستدعاء `ma_mutex_init()` لكنه يهمل `ma_result`. في Windows تنفذ الدالة `CreateEventA()` وتعيد خطأ إذا رجع handle فارغاً؛ رغم ذلك يستمر تهيئة الجهاز ويصبح الحقل NULL. بعد ذلك `ma_mutex_lock__win32()` يستدعي `WaitForSingleObject(NULL, INFINITE)` و`unlock` يستدعي `SetEvent(NULL)` من دون فحص النتيجة، فيصبح القفل غير عامل بينما يعتقد كود start/stop/notification أنه يحمي عمليات إعادة التوجيه. كما يستدعي uninit `CloseHandle(NULL)` في حالة الفشل. الاستدعاء والتصميم موجودان في upstream 0.11.26؛ إنه عيب موروث في الأساس. | احفظ نتيجة `ma_mutex_init()` وأوقف تهيئة WASAPI إن فشل، مع cleanup يميّز بين lock initialized/not initialized. اجعل حقل الجاهزية صريحاً إن كان uninit قد يستدعى قبل الإنشاء. اختبر فشل CreateEvent عبر wrapper/fault injection، وتأكد من عدم نشر backend مع قفل غير صالح. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0005 | 23,022–23,110؛ 23,139–23,244؛ 25,256–25,269؛ 25,387–25,400 | rerouteLock لا يحمي معاملة إعادة التوجيه كاملة / متوسطة إلى عالية | توجد فجوات تزامن حول `rerouteLock`. في `OnDeviceStateChanged()` يستدعي callback `ma_device_stop()` (الذي يأخذ القفل ويحرره)، ثم ينفذ `ma_device_reroute__wasapi()` مباشرةً من دون القفل، وبعدها قد يستدعي `ma_device_start()` الذي يأخذ القفل لاحقاً. وفي `OnDefaultDeviceChanged()` يُلتقط `previousState` ويُنفذ `ma_device_stop()` قبل أخذ `rerouteLock`، ثم يتم reroute تحت القفل. API العام موثق بأنه Thread-Safe (start/stop آمنان من أي thread غير callback thread)، لذلك يمكن لخيط التطبيق أن يستدعي start بعد انتهاء stop وقبل أن يبدأ callback عملية reroute؛ عندها قد تعيد callback تهيئة/تحرير IAudioClient أثناء تشغيل جديد أو تتعامل مع حالة جهاز تغيرت بعد snapshot. إضافة startStopLock العامة لا تحمي الفترة بين العمليتين لأنها تُحرر عند رجوع `ma_device_stop()`. هذا النمط موجود في upstream أيضاً؛ تعديلات `.orig` أضافت معالجة نتائج reroute لكنها لم تجمع transaction كاملة تحت lock. | نفّذ انتقال حالة device/reroute/start/stop كوحدة متسلسلة واحدة: acquire rerouteLock أولاً، ثم استخدم `ma_device_stop__wasapi_nolock()` و`ma_device_start__wasapi_nolock()` أو helper transaction حتى لا تعيد قفل نفسه، وأعد فحص state تحت القفل. اختبر interleavings: app start بين stop وreroute، app stop أثناء reroute، وduplex side detach بالتتابع. | موروث من upstream؛ مفتوحة — خطر race مشروط بالتداخل بين التطبيق وnotification thread. |
| CR-ORIG-0006 | 23,139–23,146؛ 23,073–23,079 (helper الافتراضي) | معالجة تغييرات أدوار default غير المرتبطة بدور الجهاز / منخفضة إلى متوسطة | `OnDefaultDeviceChanged()` يهمل `ERole role` صراحةً بـ `(void)role`، بينما `ma_context_get_default_device_id_from_IMMDeviceEnumerator__wasapi()` يطلب دائماً `ma_eConsole`. وبذلك يستجيب stream لتغيير default endpoint في أي role يشارك نفس `EDataFlow`، حتى إذا تغير `eCommunications` أو `eMultimedia` فقط بينما بقي `eConsole` المستخدم فعلياً دون تغيير. النتيجة إعادة تهيئة غير لازمة على endpoint نفسه، مع توقف/بدء قد يسبب انقطاعاً قصيراً أو recovery غير مرتبط بمسار الصوت الجاري. | قارن role مع الدور الذي اعتمده engine (`eConsole`) قبل reroute، أو اجعل role configurable ومتسقاً بين GetDefaultAudioEndpoint والتسجيل. اختبر إشعاراً لتغيير eCommunications فقط مع ثبات eConsole، ثم eConsole نفسه، لكل من render/capture. | موروث من upstream؛ مفتوحة. |
| CR-ORIG-0007 | 23,565–23,589؛ وبالأخص 23,577–23,587 | WAVEFORMATEXTENSIBLE candidates تحتوي `nAvgBytesPerSec=0` / منخفضة إلى متوسطة | `MA_ZERO_OBJECT(&wf)` يجعل `wf.nSamplesPerSec` صفراً. ثم يضبط الكود `wf.nAvgBytesPerSec = wf.nBlockAlign * wf.nSamplesPerSec` قبل حلقة sample-rate التي لا تضبط `wf.nSamplesPerSec` إلا لاحقاً. لذلك تبقى `nAvgBytesPerSec` صفراً في جميع استدعاءات `IAudioClient::IsFormatSupported()` لهذه المرشحات. في PCM/IEEE_FLOAT توضح وثائق Microsoft أن `nAvgBytesPerSec` ينبغي أن يساوي `nSamplesPerSec * nBlockAlign`؛ المرشح المرسل ليس WAVEFORMATEX متسقاً، وقد يؤدي إلى رفض formats صالحة أو اختلاف نتائج دعم exclusive بين drivers. هذا الترتيب مطابق في upstream 0.11.26، لذا فهو عيب موروث وليس تعديلاً محلياً. | احسب `nAvgBytesPerSec` داخل حلقة sample-rate بعد تحديث `nSamplesPerSec`، واستخدم checked multiplication قبل التحويل إلى DWORD. أضف اختباراً يؤكد أن كل candidate يحقق `nAvgBytesPerSec == nSamplesPerSec * nBlockAlign` وأن القيمة قابلة للتمثيل. | موروث من upstream؛ مفتوحة. |
| CR-ORIG-0008 | 25,208–25,253 (WASAPI)؛ 30,523–30,553 (ALSA)؛ 33,357–33,391 (PulseAudio)؛ generic `ma_device_start()` عند 45,859–45,925 | فشل بدء duplex لا ينظف الطرف الذي بدأ بنجاح / متوسطة إلى عالية | `ma_device_start__wasapi_nolock()` يبدأ capture أولاً (`IAudioClient_Start`, ثم `isStartedCapture=TRUE`) ثم playback. إذا نجح capture وفشل playback، يعيد الدالة خطأ مباشرةً دون `Stop/Reset` للـ capture أو `AvRevertMmThreadCharacteristics` رغم احتمال إنشاء `hAvrtHandle` قبل البدء. الدالة العامة `ma_device_start()` تكتفي بإعادة حالة miniaudio إلى `stopped` عند الخطأ (45,918–45,920) ولا تستدعي backend stop للتراجع عن الجزء الذي بدأ فعلياً. بذلك يمكن أن يبقى capture client شغالاً داخلياً بينما الجهاز ظاهرياً stopped، وقد تفشل المحاولة التالية أو تبقى موارد MMCSS مرتبطة. نفس النمط موجود upstream 0.11.26 أيضاً في ALSA: يبدأ capture ثم قد يفشل playback دون rollback؛ وفي PulseAudio، failure uncork playback يترك capture uncorked؛ في الأنظمة الثلاثة لا يوجد rollback شامل للطرف الأول الذي بدأ. | نفّذ rollback عند فشل أي طرف: أوقف وأعد ضبط كل endpoint بدأ بالفعل، حدّث atomics، وارجع MMCSS handle؛ واجعل cleanup idempotent. اختبر duplex حيث capture Start succeeds وplayback Start fails، ثم أعد start وتحقق من عدم وجود stream orphan/handle stale. | موروث من upstream؛ مفتوحة. 

### 20.3 مجموعة WASAPI على Windows — فحص أولي للعقد والمسارات

- التغييرات المحلية التي بدت سليمة: `ma_device_start__wasapi_nolock()` يتحقق من وجود audio client وclient interface لكل طرف قبل البدء؛ `OnDeviceStateChanged()` و`OnDefaultDeviceChanged()` لا تمسحان detached flag عند فشل reroute؛ فشل `GetMixFormat` لا يترك `pWF` بلا تحرير بعد النجاح، وأضيف `ma_CoTaskMemFree` مع تعيين المؤشر NULL؛ وتتم `ma_PropVariantClear()` الآن حتى لو نجح أول exclusive-format query؛ كما يعاد `IAudioClient::Reset` حتى خمس محاولات عند `AUDCLNT_E_BUFFER_OPERATION_PENDING`.
- توجد حمايات null في `ma_device_stop__wasapi_nolock()` و`ma_device_read__wasapi()` و`ma_device_write__wasapi()` قبل استعمال الواجهات؛ لكن استمرار سلامة هذه المسارات يعتمد على اتساق عمر mapped buffers مع client interfaces، وهو ما سيُتتبع في مراجعة بقية lifecycle.
- `ma_device_start__wasapi_nolock()` وgeneric `ma_device_start()` تمت مراجعتهما معاً؛ عند فشل بدء playback بعد نجاح capture لا يقوم generic wrapper بعملية backend rollback، وسُجل ذلك في `CR-ORIG-0008`.
- `OnDeviceStateChanged()` في النسخة المحلية يحافظ على detached flag إذا فشل `ma_device_reroute__wasapi()`، على خلاف upstream الذي يمسح العلم قبل محاولة reroute؛ هذا تحسين محلي صحيح من حيث قابلية إعادة المحاولة.
- `OnDefaultDeviceChanged()` لا يستخدم `pDefaultDeviceID` للتحقق من الهوية، ويهمل role؛ لذلك يجب متابعة ما إذا كانت إعادة التوجيه إلى eConsole على كل إشعار role مقصودة. النتيجة الحالية موثقة في `CR-ORIG-0006`.

### 20.4 مجموعة DirectSound وWinMM — مراجعة أولية

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0009 | 27,480–27,500 | فشل DirectSound capture Lock يتبعه استعمال مؤشرات/أحجام غير صالحة / عالية | في فرع `ma_device_type_capture`، إذا فشل `ma_IDirectSoundCaptureBuffer_Lock()` يسجل الكود الخطأ ويعين `result` فقط، لكنه لا يخرج من المسار ولا ينفذ `continue`. يتابع فوراً قراءة `mappedSizeInBytesCapture` و`pMappedDeviceBufferCapture` اللذين لم يضمن API تهيئتهما عند الفشل، ثم يمررهما إلى `ma_device__send_frames_to_client()` ويستدعي `Unlock()` رغم عدم نجاح `Lock()`. هذا يمكن أن يؤدي إلى قراءة ذاكرة غير صالحة أو استخدام مؤشر قديم من iteration سابقة، وقد يسبب crash أو فساد بيانات بدلاً من إرجاع خطأ backend. المقطع نفسه موجود في upstream `0.11.26`؛ عيب موروث. | عند فشل Lock، أعد `ma_result_from_HRESULT(hr)` فوراً أو انتقل إلى مسار خروج لا يلمس mapped pointer/size ولا يستدعي Unlock. أضف fault injection يجعل DirectSound Lock يعيد HRESULT فاشلاً، وتأكد من عدم استدعاء send_frames/Unlock بعده. | موروث من upstream 0.11.26؛ مفتوحة — مسار خطأ غير آمن. |
| CR-ORIG-0010 | 27,511–27,520؛ حلقة worker عند 27,205–27,207 | DirectSound playback يتحول إلى busy-spin عند فشل GetCurrentPosition / متوسطة | في فرع playback-only، عند فشل `ma_IDirectSoundBuffer_GetCurrentPosition()` ينفذ الكود `break` من `switch` فقط. لا يعيّن `result` إلى خطأ ولا ينام؛ وبعد `switch` لا يخرج شرط `if (result != MA_SUCCESS)` لأن result ما زال `MA_SUCCESS`، فيعود مباشرة إلى `while (ma_device_get_state(...) == started)`. إذا استمر فشل API، يبقى خيط backend يدور بلا حد وباستهلاك CPU مرتفع، بينما لا يظهر failure في نتيجة الحلقة. المسار مطابق في upstream. | عيّن نتيجة الخطأ وسجل HRESULT ثم أعدها للخارج، أو استخدم retry محدوداً مع `ma_sleep()` وعداد/سياسة إنهاء واضحة. اختبر GetCurrentPosition يفشل بصورة مستمرة وبصورة عابرة، وتحقق من عدم وجود spin غير محدود أو نجاح زائف. | موروث من upstream؛ مفتوحة. |
| CR-ORIG-0011 | 27,480–27,483 | مقارنة bytes بعدد frames في شرط DirectSound capture / منخفضة إلى متوسطة | `lockSizeInBytesCapture` قيمة بوحدة البايت، بينما `pDevice->capture.internalPeriodSizeInFrames` بوحدة الإطارات؛ تتم المقارنة مباشرةً دون الضرب في `bpfDeviceCapture`. لذلك يختلف حد الانتظار حسب صيغة الصوت وعدد القنوات: في PCM16 mono يصبح الحد نصف حجم فترة كاملة تقريباً، وفي stereo أقل من ربع حجمها، فتُرسل أجزاء أصغر من الفترة التي يبدو أن الشرط يقصد انتظارها. هذا قد يغير حجم callbacks وموعدها بين التنسيقات، ويجعل معيار الفترة غير متسق. السطر مطابق في upstream. | قارن بوحدات متطابقة: `lockSizeInBytesCapture < periodSizeInFrames * bpfDeviceCapture` مع checked arithmetic، أو حوّل bytes إلى frames بعد التحقق من المحاذاة. اختبر mono/stereo/صيَغاً مختلفة وقياس عدد frames في كل callback. | موروث من upstream؛ مفتوحة — خطأ وحدات مؤكد، والأثر timing/fragmentation. |
| CR-ORIG-0012 | 28,509–28,522؛ 28,536–28,549 | تجاهل فشل إعداد WAVEHDR في WinMM / متوسطة | يستدعي التهيئة `waveInPrepareHeader()` و`waveOutPrepareHeader()` لكل header، لكنها تتجاهل قيمة `MMRESULT` تماماً، ثم تهيئ `dwUser` وتعيد `MA_SUCCESS` بعد الحلقة. توثيق Microsoft يوضح أن الدالتين تعيدان `MMSYSERR_NOERROR` عند النجاح أو رمز خطأ عند الفشل، وأن `WHDR_PREPARED` لا يثبت إلا عند نجاح الإعداد. لذلك يمكن أن يعلن backend التهيئة ناجحة رغم أن بعض headers لم تُجهز؛ ثم يظهر الفشل لاحقاً عند `waveInAddBuffer()`/`waveOutWrite()`، بعيداً عن سبب الإعداد الأصلي، ولا توجد قائمة بعدد الـ headers التي نجحت كي تنظف بدقة. | افحص كل نتيجة Prepare، وسجل عدد headers التي تم تجهيزها فعلاً، وأوقف init عند أول فشل مع unprepare للناجح فقط ثم reset/close/free بترتيب صحيح. اختبر فشل Prepare للـ header الأول والوسطي والأخير في capture وplayback وduplex. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0013 | 28,293–28,312 | تحرير heap الخاص بـ WinMM دون Unprepare للـ headers ودون ضمان نجاح Close / عالية | `ma_device_uninit__winmm()` يغلق capture عبر `waveInClose()` مباشرةً، ويعمل `waveOutReset()` ثم `waveOutClose()` للـ playback، لكنه لا يستدعي `waveInUnprepareHeader()` أو `waveOutUnprepareHeader()` لأي header في مسار uninit الطبيعي. بعد ذلك يغلق الأحداث ويحرر `_pHeapData` الذي يحتوي WAVEHDR structures والـ PCM buffers. توثيق Microsoft ينص على أن Unprepare ينظف Prepare ويجب استدعاؤه قبل تحرير buffer. كذلك يتجاهل uninit نتائج `waveInClose/waveOutReset/waveOutClose`؛ إذا فشل reset/close (مثلاً `WAVERR_STILLPLAYING` أو بقاء buffer في queue) يحرر الكود الذاكرة رغم أن driver قد لا يكون قد تخلى عنها. مسار cleanup لا يضمن سلامة عمر WAVEHDR/PCM تحت كل فشل driver. هذا التنفيذ موجود في upstream 0.11.26. | أوقف/صفّر الجهاز أولاً مع فحص النتيجة، انتظر رجوع كل header من driver، نفّذ Unprepare لكل header نجح Prepare له، ثم تحقق من نجاح Close قبل تحرير ذاكرة headers/PCM؛ لا تحرر heap إذا بقي handle/driver ownership. أضف fault injection لفشل reset/close وWAVERR_STILLPLAYING وتحقق من عدم تحرير الذاكرة قبل زوال ملكية driver. | موروث من upstream؛ مفتوحة — دورة حياة headers غير مكتملة. |
| CR-ORIG-0014 | 28,586–28,616؛ generic `ma_device_start()` عند 45,918–45,920 | فشل بدء WinMM بعد إدراج بعض capture buffers لا ينفذ rollback / متوسطة إلى عالية | `ma_device_start__winmm()` يضيف headers واحداً تلو الآخر عبر `waveInAddBuffer()`. إذا فشل إضافة header لاحق، يعيد الخطأ مباشرةً تاركاً headers سابقة في queue. وإذا فشل `waveInStart()` بعد إدراج جميعها، يعيد خطأً دون `waveInReset()` لإرجاع buffers. generic `ma_device_start()` عند الفشل يعيد حالة miniaudio إلى `stopped` فقط؛ لا يستدعي `onDeviceStop` تلقائياً للتراجع عن جزئية backend start. نتيجة ذلك قد تبقى WAVEHDRs تحت ملكية WinMM رغم أن الجهاز ظاهرياً stopped، وقد يفشل إغلاق الجهاز لاحقاً أو يصبح تحرير `_pHeapData` غير آمن. المقطع نفسه موجود في upstream. | نفّذ rollback داخل backend عند كل فشل بعد أول AddBuffer: استدعِ `waveInReset()` وتحقق من رجوع كل header، وصفّر `dwUser/flags` وحالة start قبل إعادة الخطأ. اختبر فشل AddBuffer عند index 1/وسط/آخر وفشل waveInStart بعد نجاح جميع الإضافات، ثم تحقق من إمكانية إعادة start/uninit. | موروث من upstream؛ مفتوحة. |
| CR-ORIG-0015 | 28,627–28,670 | WinMM stop يخفي فشل reset ويعيد نجاحاً / متوسطة | `ma_device_stop__winmm()` يسجل تحذيراً فقط إذا فشل `waveInReset()` أو `waveOutReset()` ثم يعيد `MA_SUCCESS` في كل الأحوال. في capture قد تبقى headers داخل queue إن فشل reset؛ وفي playback قد لا ترجع buffers queued. مع ذلك يعتقد المستدعي أن backend stop اكتمل، فتتغير state إلى stopped ويمكن أن يتبع ذلك uninit/تحرير الذاكرة. هذا يضاعف مخاطر `CR-ORIG-0013` لأن عدم نجاح عملية إعادة buffers لا ينتقل إلى caller. المسار مطابق في upstream. | أعد الخطأ عند فشل reset، واحتفظ بحالة backend التي تمنع uninit/free حتى يتم reset أو close بنجاح. إن كانت هناك سياسة best-effort، فيجب ألا تدّعي نجاح stop أو تسمح بتحرير heap مع ownership غير محسومة. اختبر reset failure في capture وplayback وduplex وتحقق من state وclose behavior. | موروث من upstream؛ مفتوحة. |

**ما تأكد أنه سليم ضمن هذه المجموعة:**

- DirectSound أضاف `ma_dsound_calculate_buffer_size_in_bytes()` و`ma_dsound_is_two_period_size_valid()` مع تحقق من المؤشرات والقيم غير الصفرية، وضرب 64-bit checked، وحد `DWORD` (`0xFFFFFFFF`) قبل التحويل؛ هذا hardening محلي مفيد.
- WinMM أضاف `ma_winmm_add_heap_size()` الذي يتحقق من الإضافة وحد `MA_SIZE_MAX` قبل بناء layout، كما تتحقق حقول buffer period bytes من عدم الصفر و`DWORD` ومن عمليات الضرب لعدد الفترات. ومؤشرات capture/playback data offsets متسقة مع layout المعلن `[Capture Headers][Playback Headers][Capture Buffer][Playback Buffer]` في الحالات capture/playback/duplex.
- السطران `pDescriptorCapture->periodCount = pDescriptorCapture->periodCount` و`pDescriptorPlayback->periodCount = pDescriptorPlayback->periodCount` no-op، لكن لا نعدّهما bug وظيفياً في الاستعمال العام الذي فُحص: `ma_device_init()` يضع `MA_DEFAULT_PERIODS` في descriptors قبل استدعاء backend (التهيئة العامة عند الأسطر 45,321 و45,337).
- في DirectSound، مسار duplex يتعامل مع فشل capture Lock بإرجاع الخطأ فوراً، ومسارات Lock/Unlock الأخرى المرئية تخرج بالخطأ أو تتحقق من نتيجة Unlock. العيب المسجل أعلاه خاص بمسار capture-only، ولا نعممه على كل الحالات.
- `totalPCMBytes` في WinMM يُستخدم كحارس overflow للضرب frameCount × bytesPerFrame وحد `MA_SIZE_MAX` قبل pointer arithmetic؛ عدم استخدام القيمة لاحقاً في حساب النسخ لا يلغي فائدته كتحقق مسبق.

### 20.5 قرار هذه المجموعة

**اكتملت المراجعة الساكنة الأولية لمقاطع DirectSound وWinMM التي فُحصت هنا، لا مراجعة الملف `.orig` كاملاً.** سُجلت 7 ملاحظات إضافية، كلها موروثة من upstream `0.11.26` في المقاطع المقابلة؛ أما hardening المحلي لحساب buffer sizes/heap offsets فقد بدا سليماً في النطاق المفحوص. ما زالت بقية الأنظمة والأجزاء المشتركة بحاجة إلى مراجعة.

---

### 20.6 مجموعة ALSA — eventfd/poll ودورة duplex

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0016 | 30,616–30,631 | استمرار غير محدود بعد أخطاء poll الدائمة / متوسطة إلى عالية | `ma_device_wait__alsa()` يستدعي `poll(...,-1)`؛ وإذا عاد -1 يسجل تحذيراً ثم ينفذ `continue` بلا فحص `errno` أو حد للمحاولات أو انتظار. إعادة المحاولة قد تكون مقبولة عند `EINTR`، لكن أخطاء مستمرة مثل `EBADF` أو `EINVAL` ستُعيد -1 فوراً في كل دورة، فتظل حلقة الخيط تعمل وتكتب تحذيرات بلا توقف، ولا تعود إلى `ma_device_read/write__alsa()` أو تنتهي استجابة لخطأ backend. هذا يستهلك CPU وقد يمنع worker من الوصول إلى إنهاء الجهاز/معالجة stop بالشكل الطبيعي. نفس الحلقة موجودة في upstream 0.11.26؛ عيب موروث. | أعد المحاولة مباشرةً فقط عند `errno == EINTR` مع التحقق من حالة الجهاز، وأعد `ma_result_from_errno(errno)` للأخطاء الأخرى، أو استخدم retry محدوداً مع backoff وسياسة فشل. اختبر `poll()` يرد EINTR بصورة متكررة ثم EBADF/EINVAL، وتأكد من عدم وجود spin أو فقدان stop. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0017 | 30,806–30,830 | إخفاء فشل wakeup لأحد طرفي duplex / متوسطة | `ma_device_data_loop_wakeup__alsa()` يكتب إلى `wakeupfdCapture` ثم `wakeupfdPlayback` مستخدماً متغير نتيجة واحداً `resultWrite`. في حالة duplex إذا فشل write الأول (capture) ثم نجح الثاني (playback)، تُستبدل نتيجة الفشل بالقيمة الناجحة، فتُرجع الدالة `MA_SUCCESS` رغم أن capture poll لم يُوقظ. وبالعكس، النتيجة النهائية تعكس دائماً آخر write لا جميع العمليات. إذا كان worker ينتظر descriptor الذي فشل إيقاظه فقد يبقى عالقاً في `poll(...,-1)`، بينما يظن مسار stop أنه نفذ wakeup بنجاح. نفس التنفيذ موجود في upstream 0.11.26؛ عيب موروث. | افحص نتيجة كل write بصورة مستقلة واحتفظ بأول/كل الأخطاء، ولا ترجع نجاحاً إلا إذا تم إيقاظ كل descriptor المطلوب. عالج `EINTR`/`EAGAIN` بشكل مقصود، وسجل أي جانب فشل. اختبر duplex: capture write يفشل/playback ينجح، ثم العكس، مع عامل ينتظر كل poll descriptor. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0018 | 30,496–30,520 (ALSA)؛ 38,416–38,440 (sndio)؛ 40,117–40,145 (OSS)؛ generic `ma_device_init()` عند 45,341–45,347 | تسرب موارد جهة capture عند فشل تهيئة جهة playback في duplex / عالية | في ALSA، يهيئ `ma_device_init__alsa()` جهة capture ويحتفظ بـ PCM وpoll descriptors وeventfd، ثم إذا فشلت تهيئة playback يعيد الخطأ من دون تنظيف capture. النمط نفسه موجود في `ma_device_init__sndio()`: يفتح handle capture أولاً ثم إذا فشلت تهيئة playback يعيد الخطأ من دون `sio_close(handleCapture)`؛ وفي `ma_device_init__oss()` يفتح `fdCapture` ثم يعيد الخطأ عند فشل playback دون `close(fdCapture)`. Generic `ma_device_init()` عند فشل `callbacks.onDeviceInit` ينظف start/wakeup events و`startStopLock` فقط، ولا يستدعي `onDeviceUninit()` (45,341–45,347)، لذا لا يحدث cleanup لاحق يغطي الأطراف التي نجحت جزئياً. بالمقابل، `ma_device_init__audio4()` يغلق capture fd صراحةً إذا فشل فتح playback (39,403–39,420). هذه حالات partial-init leak مؤكدة عند duplex capture-success/playback-failure، وموجودة في upstream 0.11.26. | اجعل كل backend ينظف الطرف الذي نجح فور فشل الطرف الثاني، أو غيّر عقد generic init ليدعم rollback جزئياً بحالة initialized واضحة. اختبر capture success/playback failure لكل ALSA وsndio وOSS، وتحقق من تحرير PCM/eventfd/poll allocation وsio handle وOSS fd؛ ثم كرر init/uninit لرصد أي تسرب. | موروث من upstream 0.11.26؛ مفتوحة — تسرب جزئي init.
| CR-ORIG-0019 | 30,556–30,613 | تجاهل أخطاء إسقاط/إعادة إعداد PCM وإرجاع نجاح stop / متوسطة | `ma_device_stop__alsa()` يتجاهل القيمة المعادة من `snd_pcm_drop()` تماماً، ثم ينفذ `snd_pcm_prepare()` ويكتفي برسالة debug عند فشله. وتُطبع رسالة `Dropping ... successful` حتى لو فشل drop. في جميع الحالات ترجع الدالة `MA_SUCCESS`. إذا فشل drop فقد لا يتوقف الـ PCM فعلياً؛ وإذا فشل prepare قد تبقى الجهة غير قابلة لإعادة التشغيل. مع ذلك يرى generic layer أن backend stop نجح ويحول state إلى stopped، فلا يستطيع caller معرفة فشل الإيقاف أو يتخذ قراراً آمناً بشأن restart/uninit. نفس التنفيذ موجود في upstream 0.11.26. | افحص نتائج `snd_pcm_drop()` و`prepare()` لكل جهة، واحتفظ بأول خطأ وأعده بعد محاولة تنظيف capture وplayback معاً. لا تسجل النجاح قبل نجاح syscall. عرف حالة واضحة إذا نجح drop وفشل prepare، واختبر أخطاء كل استدعاء بصورة منفصلة في capture/playback/duplex. | موروث من upstream 0.11.26؛ مفتوحة. |

**الحماية المحلية التي فُحصت وبدت سليمة:**

- `pollDescriptorCount` يُفحص أولاً أنه موجب، ثم يُحوّل إلى `ma_uint64` قبل إضافة wakeup slot. `ma_get_array_size_in_bytes()` يتحقق من حاصل الضرب وحد `MA_SIZE_MAX` قبل تخصيص المصفوفة، مع إغلاق PCM إذا فشل الحساب أو التخصيص.
- تُوضع eventfd في الموضع صفر، وتوضع descriptors من ALSA بعده. `ma_device_wait_read/write__alsa()` تمرر العدد مع +1، و`ma_device_wait__alsa()` يستثني خانة eventfd من `snd_pcm_poll_descriptors_revents()` عبر `pPollDescriptors+1` و`pollDescriptorCount-1`. ترتيب الفهرسة والعدد متسق في المسار الناجح.
- ALSA يوثق أن `snd_pcm_poll_descriptors()` يملأ مساحة تمثل عدد poll descriptors، وأن `snd_pcm_poll_descriptors_revents()` يجب أن يتلقى المصفوفة الأصلية كاملة وبالترتيب نفسه؛ واجهة المكتبة تصف `snd_pcm_drop/prepare` بأنها تعيد قيمة سالبة عند الخطأ. لذلك لا ينبغي تجاهل نتائجها في stop.

### 20.7 ملاحظات ALSA مرتبطة بملاحظات سابقة

- **`CR-ORIG-0008`:** أُضيف إلى نطاقها `ma_device_start__alsa()` (30,523–30,553): يبدأ capture أولاً، وإذا فشل بدء playback يعيد الخطأ دون `snd_pcm_drop()` أو `prepare()` للـ capture الذي بدأ بالفعل. generic `ma_device_start()` يعيد الحالة إلى stopped ولا ينفذ rollback backend. هذا نفس جذر الفشل الجزئي المسجل لـ WASAPI، لذلك وسّعنا الملاحظة نفسها بدلاً من إنشاء duplicate.
- `ma_device_init__alsa()` partial-init leak مختلف عن start rollback: الأول يحدث أثناء init ويترك PCM/eventfd/descriptor memory مخصصاً؛ لذلك سجلناه مستقلاً في `CR-ORIG-0018`.

### 20.8 قرار هذه المجموعة

**اكتملت المراجعة الساكنة الأولية لمسار ALSA الذي فُحص هنا، لا مراجعة الملف `.orig` كاملاً.** سُجلت 4 ملاحظات جديدة (CR-ORIG-0016..0019)، وامتدت CR-ORIG-0008 لتشمل partial duplex start في ALSA. جميع عيوب هذه المجموعة الأربعة موجودة في upstream `0.11.26`؛ أما حساب حجم poll descriptors وإدراج wakeup slot فقد بدا سليماً في النطاق المفحوص. لا تزال PulseAudio وJACK وCoreAudio وsndio/audio4 وOSS وبقية الأنظمة بحاجة إلى المراجعة.

---

### 20.9 مجموعة PulseAudio — stream callbacks والـ lifecycle

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0020 | 32,632–32,690 | إسقاط PulseAudio capture holes دون تمثيل الإطارات المفقودة / متوسطة | عند نجاح `pa_stream_peek()` وعودة `pMappedPCMFrames == NULL` مع `bytesMapped > 0`، فهذا hole بطول معلوم في مخزن التسجيل. الكود يكتب log ثم يستدعي `pa_stream_drop()` ويزيد `framesProcessed`، لكنه لا يستدعي `ma_device_handle_backend_data_callback()` ولا يرسل صمتاً مقابلاً إلى client capture. توثيق PulseAudio يوضح أن NULL مع nbytes>0 يعني hole ويجب drop له؛ كما أن مثال `pacat` الرسمي يولد silence للـ holes (إلا passthrough). بذلك يفقد callback frames من الجدول الزمني بدلاً من تسليم silence، وقد يتسبب في فجوة/اختلاف توقيت capture؛ وفي duplex قد لا يتقدم capture side من `duplexRB` بعدد الإطارات الذي انقضى فعلياً. المقطع مطابق في upstream `0.11.26`؛ عيب موروث. | مثّل hole كعدد إطارات صامتة وسلّمه عبر مسار capture المناسب، مع buffer صفري محدود/قابل لإعادة الاستخدام دون تخصيص في callback. في duplex يجب إدخال الإطارات الصامتة إلى ring buffer أيضاً. اختبر pMappedPCMFrames=NULL مع حجم يساوي عدة frames، وتحقق أن client callback/ring buffer يتلقى نفس عدد الإطارات مع samples صفر. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0021 | 33,394–33,425؛ generic worker عند 44,327–44,349؛ `ma_device_stop()` عند 45,961–45,989 | فشل cork لطرف duplex يترك الطرف الآخر في حالة تشغيل مع إرجاع stop ظاهر ناجح / متوسطة إلى عالية | `ma_device_stop__pulse()` يوقف capture أولاً؛ إذا فشل cork capture يعيد فوراً ولا يحاول playback. وإذا نجح capture ثم فشل cork playback، يعيد الخطأ ويترك playback uncorked. في worker العام، عندما يفشل `onDeviceStop` لا يرسل stopped notification، لكنه مع ذلك يضبط حالة الجهاز إلى `stopped` ويشير `stopEvent` (44,327–44,349). أما `ma_device_stop()` في المسار synchronous فينتظر event ثم يضع `result=MA_SUCCESS` ولا يقرأ `stopResult` من worker (45,979–45,989). النتيجة الممكنة: أحد Pulse streams يظل uncorked، بينما الجهاز العام يُعلن stopped وواجهة stop تعيد نجاحاً؛ قد يستمر تدفقه/يستهلك موارد أو يتعارض مع restart/uninit. التنفيذ موروث من upstream. | حاول إيقاف الطرفين حتى عند فشل الأول، وجمع نتائج مستقلة ثم أعد failure واضحاً. والأهم: generic synchronous worker ينبغي أن ينقل `stopResult` إلى caller عبر `stopEvent/workResult` بدلاً من تحويل كل انتهاء worker إلى `MA_SUCCESS`، مع عدم إعلان state stopped على نحو يوحي بتنظيف مكتمل إذا بقي stream نشطاً. اختبر فشل كل cork في capture/playback/duplex وتحقق من أن كلاً من stream state وdevice state وreturn code متسقة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0022 | 33,428–33,449 | ابتلاع فشل PulseAudio mainloop iteration / متوسطة | `ma_device_data_loop__pulse()` يفحص `pa_mainloop_iterate()`؛ إذا عاد بقيمة سالبة يخرج من `while`، لكنه يرجع `MA_SUCCESS` دائماً. هذا يحول خطأ mainloop فعلياً إلى خروج طبيعي من data loop. بعدها ينفذ worker مسار onDeviceStop، وقد يفقد التطبيق السبب الحقيقي للعطل؛ لا توجد `BackendError`/notification تميز فشل mainloop من stop طبيعي إذا نجح cork اللاحق. نفس الكود في upstream `0.11.26`. | احتفظ بنتيجة `resultPA` وحوّل الخطأ إلى `ma_result` مناسب مع تسجيل Pulse context error، ثم مرر سبب الخروج إلى طبقة backend health/notification. اختبر mainloop_iterate يرجع -1 وتأكد أن النتيجة لا تُسجل كنجاح طبيعي وأن التطبيق يمكنه تمييز backend fault. | موروث من upstream؛ مفتوحة. |

**ما فُحص ولم يظهر فيه خلل في التعديلات المحلية الخاصة بـ PulseAudio:**

- `ma_device__pa_buffer_attr_new()` يتحقق من null وzero في sample spec/periods، يحسب period bytes باستخدام helper محدد لصيغ PCM والقنوات، يتحقق من ضرب period×periods في 64-bit، ويتجنب truncation إلى `uint32_t` باستخدام `UINT32_MAX` كقيمة default غير قابلة للتمثيل. الحقول `prebuf/minreq` تظل sentinel، وعند عدم إمكان تمثيل الحجم تُترك جميع قيم الحجم للخادم ليختارها.
- تغيير `bpf` من `ma_uint32` إلى `ma_uint64` مع فحص `bpf == 0` في read/write callbacks جيد: يمنع القسمة على صفر في release builds، ويجعل حساب frame counts واتجاهات byte/frame أوضح.
- `pa_stream_writable_size()` يعامل `(size_t)-1` كخطأ، و`pa_stream_begin_write()`/`pa_stream_write()` يفحصان نتائج Pulse ويحوّلان الخطأ إلى `ma_result`. `pa_stream_write()` هو استدعاء إنهاء عملية begin_write؛ لا نضيف ملاحظة cancel بعد فشله لأن عقد Pulse يجعل `pa_stream_cancel_write()` صالحاً فقط قبل استدعاء write/cancel.
- تهيئة PulseAudio في duplex تملك مسارات `on_error` متدرجة تفصل playback ثم capture ثم context/mainloop؛ لم يظهر تسرب مباشر في تسلسل labels في المقاطع المفحوصة.

### 20.10 ملاحظات PulseAudio مرتبطة بملاحظات سابقة

- **`CR-ORIG-0008`:** أُضيف `ma_device_start__pulse()` (33,357–33,391): في duplex يفتح capture أولاً عبر uncork، ثم إذا فشل prefill أو uncork playback قد يعيد الخطأ/يكمل دون إعادة cork capture. إذا فشل uncork playback تحديداً، يرجع start failure بينما capture يبقى uncorked. هذا نفس جذر partial start backend المسجل سابقاً، ولذلك نوسّع الملاحظة بدلاً من إنشاء معرف مكرر.
- لا نكرر `CR-ORIG-0003` (تجاهل semaphore init داخل job queue) ولا `CR-ORIG-0018` (ALSA partial init cleanup)؛ مسارات Pulse init error labels تمت مراجعتها وتظهر فيها cleanup صريح للstreams/context.

### 20.11 قرار هذه المجموعة

**اكتملت المراجعة الساكنة الأولية لمسارات PulseAudio التي فُحصت هنا، لا مراجعة الملف `.orig` كاملاً.** سُجلت 3 ملاحظات جديدة (CR-ORIG-0020..0022)، وامتدت CR-ORIG-0008 لتشمل partial duplex start في PulseAudio. جميع المشكلات الجديدة موروثة من upstream `0.11.26`؛ والتحسينات المحلية في buffer attributes وbytes-per-frame validation بدت سليمة في النطاق المفحوص. لا تزال JACK وCoreAudio وsndio/audio4 وOSS وبقية الأنظمة بحاجة إلى المراجعة.

---

### 20.12 مجموعة JACK — client lifecycle وport arrays وbuffer-size changes

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0023 | 33,771–33,773؛ 34,446–34,460؛ `ma_context_uninit__jack()` عند 34,461–34,474 | تغيير process-global JACK error callback إلى silent callback دون استرجاعه / متوسطة إلى عالية | التعديل المحلي يضيف dynamic symbol `jack_set_error_function` ويستدعيه مع `ma_silence_error__jack()` قبل تجربة فتح dummy client، بهدف إسكات رسائل فشل الاتصال بالخادم. هذه الدالة تضبط `jack_error_callback` العام في مكتبة JACK، وليس callback محلياً لـ `ma_context` أو `ma_jack_client`. لا يتم حفظ القيمة السابقة أو إعادتها بعد نجاح/فشل probe، كما أن `ma_context_uninit__jack()` يغلق مكتبة JACK فقط ولا يعيد callback. إذا كان التطبيق أو مكتبة أخرى قد سجلت handler خاصاً لرسائل JACK، فسيتم استبداله بصمت miniaudio وقد تختفي رسائل أخطاء فعلية لكل clients داخل العملية. هذا تعديل محلي غير موجود في upstream 0.11.26. | تجنب تغيير callback العام لمجرد إسكات probe. الأفضل توفير خيار تهيئة صريح أو استخدام إعداد server/autostart مناسب. إذا لزم التغيير، احفظ الـ callback السابق من export موثوق وأعده فور انتهاء probe في كل مسارات النجاح والفشل؛ لا تترك global callback معتمداً على lifetime سياق miniaudio. اختبر handler مخصص قبل `ma_context_init()` وتأكد من استدعائه بعد نجاح وفشل التهيئة وبعد uninit. | تعديل محلي؛ مفتوحة. |
| CR-ORIG-0024 | 34,109–34,121؛ 34,130–34,139؛ 34,153–34,158؛ 34,207–34,228 | مسارات فشل JACK init لا تنظف client/port list/الجانب الأول / عالية | بعد نجاح `ma_context_open_client__jack()` توجد عدة exits لا تستدعي `ma_device_uninit__jack()`: فشل تسجيل process callback أو buffer-size callback؛ فشل استعلام capture ports؛ فشل تخصيص `ppPortsCapture` بعد جلب قائمة JACK؛ فشل استعلام playback ports بعد أن تكون capture قد أنشأت client ports/buffer؛ وفشل تخصيص `ppPortsPlayback`. في مسار capture array allocation failure لا يستدعي `jack_free(ppPorts)` ولا يغلق pClient. وفي مسار playback array allocation failure يحرر `pDevice->jack.ppPortsCapture` فقط، لكنه لا يصفر المؤشر، ولا يحرر قائمة playback التي أعادها `jack_get_ports()`، ولا يغلق client أو يحرر intermediary capture buffer/المنافذ المسجلة. generic `ma_device_init()` لا يستدعي `onDeviceUninit()` عند فشل `onDeviceInit()`؛ وقد سبق أن سجلنا هذا العقد مع ALSA في CR-ORIG-0018. هذه الفروع موروثة من upstream 0.11.26؛ بعض فروع التسجيل المتأخرة تستدعي uninit بشكل صحيح، لكن التنظيف ليس موحداً. | اجعل `ma_device_init__jack()` transactional: كل failure بعد فتح client يمر عبر cleanup واحد يعرف بالضبط أي قوائم جاك/مصفوفات/منافذ/مخازن/client تم إنشاؤها. صفّر pointers بعد free، وحرر أي `jack_get_ports()` result عبر `jack_free` قبل الخروج. اختبر fault injection لكل مرحلة من callback registration حتى playback allocation وتحقق من عدم تسرب client أو JACK-owned port lists وعدم بقاء dangling pointers. | موروث من upstream 0.11.26؛ مفتوحة — partial-init cleanup. |
| CR-ORIG-0025 | 34,284–34,329؛ arrays allocated عند 34,153–34,158 و34,207–34,212 | عدد server ports غير محدود بحجم client port arrays عند start / عالية | عند init يحدد الكود `pDescriptorCapture->channels` و`pDescriptorPlayback->channels` من قائمة physical ports الحالية، ويخصص `ppPortsCapture/Playback` وفق هذا العدد. لكن عند كل `ma_device_start__jack()` يجلب قائمة physical ports جديدة ثم يكرر `for (i=0; ppServerPorts[i] != NULL; ++i)` دون مقارنة `i` بعدد عناصر client arrays المخصصة عند init. إذا أضيفت منافذ فعلية بين init وstart، أو تغيرت topology قبل restart، فقد تصبح القائمة الجديدة أطول من المصفوفة القديمة، وعند قراءة `pDevice->jack.ppPortsCapture[i]` أو `ppPortsPlayback[i]` يحدث out-of-bounds read ثم استدعاء `jack_port_name()` على قيمة غير صالحة. هذا المسار مطابق في upstream 0.11.26. | خزّن صراحةً عدد منافذ client المسجلة لكل اتجاه، واستخدم `min(serverCount, clientPortCount)` مع سياسة واضحة عند اختلاف العدد، أو أعد بناء client ports/descriptor بصورة كاملة قبل الربط. لا تعتمد على null-termination لقائمة جديدة كحد للمصفوفة القديمة. اختبر زيادة ونقصان عدد physical ports بين init وstart ثم restart. | موروث من upstream؛ مفتوحة — خطر قراءة خارج الحدود عند تغير topology. |
| CR-ORIG-0026 | 33,979–34,024؛ `ma_duplex_rb_init()` عند 33,268 و45,535–45,540؛ capture callback عند 34,050–34,051 | تغيير JACK buffer size لا يعيد تهيئة duplex ring buffer / متوسطة إلى عالية | `ma_device__jack_buffer_size_callback()` يعيد تخصيص intermediary capture/playback buffers عند تغير `frameCount`، لكنه لا يعيد بناء `pDevice->duplexRB`. في duplex، الـ ring buffer ينشأ قبل start بسعة محسوبة من `capture.internalPeriodSizeInFrames * 5` داخل `ma_duplex_rb_init()`. إذا زاد JACK block size بعد init إلى قيمة تتجاوز السعة المتاحة (أو ظل ring buffer صغيراً نسبةً إلى block size الجديد)، فإن `ma_device__handle_duplex_callback_capture()` يكتب ما يمكنه فقط ثم يخرج عند امتلاء ring buffer، ويسجل التعليق الداخلي أن الإطارات الزائدة تُسقط. وبذلك تضيع إطارات capture رغم أن intermediary buffer أصبح بالحجم الجديد. كما أن فرع capture في buffer-size callback يحدّث `pDevice->playback.internalPeriodSizeInFrames` بدلاً من `capture.internalPeriodSizeInFrames` (السطر 34,000)، وهو خطأ copy/paste موروث من upstream يجعل بيانات capture period stale؛ وفرع playback يحدّث playback field مرة أخرى. | عند تغيير JACK block size في duplex، أعد تهيئة/توسعة duplexRB بصورة آمنة مع المحافظة على البيانات/الحالة، أو صمم ring buffer بسعة قصوى كافية مسبقاً مع overflow policy موثقة. حدّث capture period field الصحيح. اختبر تغيير block size من صغير إلى كبير يتجاوز 5×الفترة الأصلية، وتحقيق أن capture frames المضافة تساوي frames المقبولة دون إسقاط أو overrun. | عيب موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0027 | 33,979–34,024 | buffer-size callback يغيّر capture buffer قبل ضمان تجهيز playback في duplex / متوسطة | في duplex، ينشئ callback مخزن capture الجديد ثم يحرر القديم ويثبت المؤشر الجديد مباشرةً؛ بعد ذلك فقط يحاول إنشاء playback buffer. إذا فشل تخصيص playback، يرجع `MA_OUT_OF_MEMORY` بعد أن أصبح جانب capture committed بينما بقي playback على مخزنه القديم. JACK يستدعي callback قبل تغيير حجم process buffers، والـ callback يعيد non-zero عند الفشل؛ لذلك لا توجد معاملة تضمن أن كل مخازن الجهاز إما انتقلت إلى الحجم الجديد معاً أو بقيت على الحجم القديم. إذا فشل callback ولم يعتمد الخادم حجم block الجديد، قد يكون مخزن capture قد صغر بالفعل، بينما يمكن أن يستمر process callback بالحجم السابق؛ وإذا اعتمد الحجم الجديد على الرغم من failure، يبقى playback buffer القديم دون ضمان سعة كافية. هذا الترتيب موجود upstream أيضاً. | احسب أحجام الطرفين أولاً، وخصص مخازن capture وplayback الجديدة في مؤشرات مؤقتة دون تحرير القديمة؛ لا تبدّل أي pointer إلا بعد نجاح جميع تخصيصات duplex، ثم نفّذ commit موحداً. عند الفشل حرر المؤقتات واحتفظ بالاثنين السابقين. اختبر فشل تخصيص الطرف الثاني عند زيادة ونقصان block size، وتحقق أن العملية إما كلها تنجح أو لا تغير أي buffer. | موروث من upstream 0.11.26؛ مفتوحة. |

**التحسينات المحلية التي فُحصت وبدت سليمة ضمن النطاق:**

- `ma_jack_get_pcm_buffer_size()` يستخدم `ma_get_pcm_frame_range_size()` مع فحص `frameCount` وformat وchannels وحد `MA_SIZE_MAX` قبل تخصيص intermediary buffer.
- `ma_jack_get_port_array_size()` يتحقق من `portCount` و`elementSize` وmultiply overflow وحد `MA_SIZE_MAX` قبل تخصيص pointer arrays. ومسار فشل حساب الحجم نفسه يحرر `ppPorts` ويستدعي `ma_device_uninit__jack()` بصورة صحيحة.
- تحديثات `jack_get_ports()` تُحرر عبر `jack_free()` في مسارات النجاح والفشل المتأخرة التي فُحصت؛ لا ينبغي استخدام `free()` القياسية مع هذه القوائم.
- `ma_device__jack_process_callback()` لا يستخدم mutex أو malloc/stdio؛ وهو متوافق مع قاعدة JACK بأن process callback يجب أن يكون real-time safe. نقل interleave/deinterleave إلى loops على buffers وسيطة ثابتة خلال دورة المعالجة، ولا يظهر تخصيص أو حظر داخل process callback.
- فحص واجهة `ma_device_descriptor_is_valid()` يؤكد رفض `channels==0` أو `channels>MA_MAX_CHANNELS` بعد رجوع backend init؛ لذلك لا تتحول قائمة JACK ذات عدد قنوات أكبر من الحد إلى descriptor صالح، وإن كان backend قد يكون أنشأ ports/arrays زائدة قبل رفضها.

### 20.13 ملاحظات JACK مرتبطة بملاحظات سابقة

- `CR-ORIG-0024` امتداد backend-specific لمشكلة partial initialization التي سجلنا لها حالة ALSA في `CR-ORIG-0018`، لكنه يبقى مستقلاً لأن JACK يملك موارد مختلفة: client، قوائم `jack_get_ports()`، registered ports ومصفوفات pointers.
- `CR-ORIG-0025` و`CR-ORIG-0026` و`CR-ORIG-0027` كلها موروثة من upstream؛ أما global error callback في `CR-ORIG-0023` فهو تغيير محلي جديد.
- لا نسجل خطأ في restart بسبب `jack_connect()` بإرجاع `EEXIST` بعد stop طبيعي؛ توثيق JACK يقول إن `jack_deactivate()` يفصل جميع ports التابعة للعميل، ولذلك لا يفترض بقاء الاتصال السابق عند start التالي.

### 20.14 قرار هذه المجموعة

**اكتملت المراجعة الساكنة الأولية لمسارات JACK التي فُحصت هنا، لا مراجعة الملف `.orig` كاملاً.** سُجلت 5 ملاحظات جديدة (CR-ORIG-0023..0027): واحدة محلية تخص global error callback، وأربع موروثة من upstream تخص partial init cleanup، وحدود port arrays، وتغيير buffer size في duplex. التحسينات المحلية للحسابات checked-size بدت سليمة. لا تزال CoreAudio وsndio/audio4 وOSS وبقية الأنظمة والصوت والـ decoders وResource Manager بحاجة إلى المراجعة.

---

### 20.15 مجموعة CoreAudio — listener tracking وAudioUnit lifecycle وI/O callbacks

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0028 | 37,519–37,527؛ listener removal عند 36,531–36,535 | استدعاء CoreAudio function pointer بعد dlclose / عالية | في مسار desktop مع runtime linking، ينفذ `ma_context_uninit__coreaudio()` `ma_dlclose()` على `hAudioUnit` ثم `hCoreAudio` ثم `hCoreFoundation`، وبعدها فقط يستدعي `ma_context__uninit_device_tracking__coreaudio()`. هذه الأخيرة تستخدم `pContext->coreaudio.AudioObjectRemovePropertyListener` عند إزالة listener الخاص بـ default input/output؛ ذلك المؤشر تم تحميله من `hCoreAudio` عبر dlsym. بعد إغلاق المكتبة، استدعاء المؤشر لم يعد صالحاً وقد يؤدي إلى jump إلى عنوان unmapped أو crash عند تحرير آخر context. الكود نفسه وبالترتيب ذاته في upstream `0.11.26`؛ عيب موروث. | أزل listeners أولاً بينما CoreAudio library ما زالت محملة، ثم انتظر انتهاء/خروج callbacks، وبعدها أزل بقية موارد tracking وأغلق المكتبات. يجب ألا يبقى أي function pointer مستعملاً بعد dlclose. اختبر MA_NO_RUNTIME_LINKING غير معرف، وسياقاً يضيف listeners ثم يغلقه، مع التحقق من إزالة جميع listeners قبل unload. | موروث من upstream 0.11.26؛ مفتوحة — use-after-dlclose مشروط بالـ runtime linking. |
| CR-ORIG-0029 | 36,431–36,480؛ 20,813–20,824؛ untrack عند 36,579–36,594 وuninit عند 37,439–37,445 | استدعاء callback المستخدم مع الاحتفاظ بقفل tracking global / عالية (مشروطة بإعادة الدخول) | `ma_default_device_changed__coreaudio()` يأخذ `g_DeviceTrackingMutex_CoreAudio` ثم يعيد تهيئة الأجهزة المتتبعة، وبعد نجاح reroute يستدعي `ma_device__on_notification_rerouted()` قبل تحرير القفل. هذه الدالة تستدعي `ma_device__on_notification()` مباشرةً، والتي تنفذ `pDevice->onNotification()` تزامنياً على خيط property listener. إذا نفذ callback التطبيق `ma_device_uninit()` للجهاز نفسه، يدخل backend uninit ثم `ma_device__untrack__coreaudio()` الذي يحاول أخذ القفل نفسه؛ لأنه قفل غير recursive، تتوقف العملية في deadlock ذاتي. كما قد تستدعي callback API أخرى تحاول إزالة device tracking. النمط نفسه موجود في upstream. | لا تستدعِ callbacks الخاصة بالتطبيق أثناء امتلاك global tracking mutex. اجمع إشعارات/أجهزة لإبلاغها بعد تحرير القفل، مع ضمان عمر الجهاز/مرجعه حتى انتهاء الإشعار. اختبر callback يعيد استدعاء `ma_device_uninit()` على الجهاز الذي تلقى rerouted notification وتحقق من انتهاء callback بلا deadlock. | موروث من upstream؛ مفتوحة — خطر إعادة دخول مشروط. |
| CR-ORIG-0030 | 36,489–36,515؛ 36,517–36,549؛ 37,525–37,527 | تجاهل فشل تهيئة/إزالة CoreAudio device tracking / عالية | `ma_context__init_device_tracking__coreaudio()` يتجاهل نتيجة `ma_mutex_init()`، ويتجاهل OSStatus من `AudioObjectAddPropertyListener()` لكل من default input/output ثم يزيد init counter ويعيد `MA_SUCCESS`. إذا فشل mutex init فقد تستخدم callback قفلاً غير مهيأ؛ وإذا فشل تسجيل listener (أو نجح input وفشل output) ينجح context رغم أن tracking غير مكتمل ولا يوجد rollback لعملية التسجيل الجزئية. عند uninit تُهمل أيضاً نتائج `AudioObjectRemovePropertyListener()`؛ وإذا بقيت أجهزة متتبعة تعيد الدالة `MA_INVALID_OPERATION` بعد إزالة listeners، لكن `ma_context_uninit__coreaudio()` يتجاهل نتيجة دالة uninit tracking ويعيد `MA_SUCCESS`. توثيق Apple يبين أن Add/Remove يعيدان OSStatus يميز النجاح من الفشل. هذا السلوك موجود في upstream. | اجعل إنشاء mutex وتسجيل كل listener خطوات transactional: افحص النتيجة، ونظف أي listener تم تسجيله عند فشل الآخر، ولا ترفع refcount إلا بعد اكتمال التسجيل. افحص Remove أيضاً، ولا تتجاهل نتيجة tracking uninit عند إنهاء context. اختبر فشل mutex init، وفشل input listener، وفشل output listener بعد نجاح input، وفشل remove، ووجود tracked device عند uninit. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0031 | 36,874–36,877؛ upstream 35,977–35,980 | تحويل متغير النتيجة الخطأ عند فشل AudioUnitSetProperty / عالية | بعد فشل `AudioUnitSetProperty(kAudioOutputUnitProperty_CurrentDevice,...)` يتم التخلص من AudioUnit، لكن الدالة تعيد `ma_result_from_OSStatus(result)` بدلاً من `ma_result_from_OSStatus(status)`. `status` هو OSStatus الفاشل؛ أما `result` فهو متغير `ma_result` ابتدأ بـ `MA_SUCCESS` وقد بقي نجاحاً بعد العثور على AudioObjectID. وبذلك يمكن إرجاع `MA_SUCCESS` رغم التخلص من AudioUnit وعدم تطبيق الجهاز المطلوب؛ فيواصل caller نسخ `data.audioUnit` الذي أصبح disposed إلى كائن الجهاز، ويبدو init ناجحاً وهو لا يملك AudioUnit صالحاً. هذا الخطأ مطابق في upstream 0.11.26. | مرر `status` إلى converter، وتأكد من إعادة جميع مخارج pData إلى حالة NULL/known state عند الفشل. أضف fault injection لـ AudioUnitSetProperty وتأكد من إرجاع فشل وعدم نشر AudioUnit disposed إلى الجهاز. | موروث من upstream؛ مفتوحة — false-success محتمل. |
| CR-ORIG-0032 | 37,201–37,255؛ الاستخدام اللاحق 37,734–37,765 | إعادة توجيه غير transactional تترك AudioUnit وAudioBufferList قديمة بعد فشل إعادة التهيئة / عالية | عند `disposePreviousAudioUnit==true` توقف الدالة وتُتلف AudioUnit القديمة، وتحرر `pDevice->coreaudio.pAudioBufferList`، لكنها لا تصفر حقول `audioUnitCapture/Playback` أو `pAudioBufferList`. بعد ذلك تستدعي `ma_device_init_internal__coreaudio()`؛ إذا فشل init الجديد تعود فوراً عند 37,253–37,255 دون مسح المؤشرات القديمة أو نقل الجهاز إلى حالة فشل/متوقف. `ma_default_device_changed__coreaudio()` يعالج إعادة التشغيل والإشعار فقط عندما تكون `reinitResult==MA_SUCCESS`. لذلك قد يظل device state `started` بينما الـ AudioUnit السابق disposed والـ buffer pointer محرر، وتصبح عمليات uninit لاحقة معرضة إلى Dispose/Free مزدوج، أو start/stop يستخدمان handle قديماً. النمط موجود في upstream. | اجعل reroute transactional: جهز AudioUnit وbuffers الجديدة قبل تحرير القديمة قدر الإمكان؛ أو عند اضطرار التخلص أولاً، صفّر كل المؤشرات فوراً وحدد حالة device متوقفة/غير صالحة عند فشل إعادة الإنشاء، مع cleanup آمن لاحقاً. أضف fault injection بعد disposal وقبل اكتمال كل خطوة من AudioUnit reinit، ثم تحقق من عدم استعمال stale handle/التحرير المزدوج. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0033 | 37,136–37,174 | تسرب AudioBufferList عند فشل callback/listener setup أثناء capture init / متوسطة | يُخصص `pData->pAudioBufferList` في 37,141 ويُخزن المؤشر في بيانات التهيئة عند 37,147. إذا فشل `AudioUnitSetProperty(...SetInputCallback...)` في 37,161–37,165، أو فشل `AudioUnitAddPropertyListener` في 37,170–37,174، يتم التخلص من AudioUnit ثم إرجاع الخطأ دون `ma_free(pData->pAudioBufferList)`. مسار `AudioUnitInitialize` failure فقط يحرر القائمة ويصفر pointer؛ أما الفشلين السابقين فيتركان التخصيص. Caller لا يستلم pData عند failure ولا توجد backend uninit قادرة على تحريره. الكود موروث من upstream. | استخدم cleanup label موحداً لكل مراحل init بعد إنشاء AudioBufferList، وحرر القائمة وصفرها قبل التخلص من AudioUnit عند كل فشل. اختبر فشل SetInputCallback وAddPropertyListener وAudioUnitInitialize بعد نجاح تخصيص القائمة، وتحقق من تساوي عدد allocations/frees. | موروث من upstream؛ مفتوحة — partial-init memory leak. |
| CR-ORIG-0034 | 36,099–36,118؛ استدعاء من input callback عند 36,235 | تخصيص/تحرير heap داخل CoreAudio real-time input callback / متوسطة إلى عالية | `ma_on_input__coreaudio()` يعمل كـ AudioUnit input callback. إذا تجاوز `frameCount` السعة الحالية يستدعي `ma_device_realloc_AudioBufferList__coreaudio()`؛ هذه الدالة تستدعي allocator المستخدم عبر `ma_malloc()` ثم تحرر المخزن القديم بـ `ma_free()` من داخل callback. Allocation/free قد يتضمن قفلاً أو انتظاراً أو سلوكاً غير محدود، ويتجاوز ميزانية زمن real-time؛ وقد يسبب dropouts أو glitch أو overrun عند تغيّر block size غير المتوقع. نفس المسار موجود في upstream. توجيهات Apple لعمليات audio I/O الحقيقية تحظر التخصيص والعمليات غير المحددة زمنياً داخل render callbacks. | جهز مخازن بحجم أقصى آمن قبل بدء AudioUnit، أو عالج buffer-size change على خيط غير real-time قبل بدء block الجديد، أو استخدم pool ثابتاً محجوزاً مسبقاً مع سياسة حد واضحة. لا تنفذ ma_malloc/ma_free داخل callback. اختبر زيادة frameCount بصورة ديناميكية مع callback timing وقياس allocation count داخل real-time thread (يجب أن يظل صفراً). | موروث من upstream 0.11.26؛ مفتوحة — real-time safety. |
| CR-ORIG-0035 | 36,235–36,240 | فشل realloc داخل input callback يسقط كتلة capture بصمت / متوسطة | إذا فشل `ma_device_realloc_AudioBufferList__coreaudio()`، يكتب الكود رسالة debug ثم يعيد `noErr` مباشرةً من CoreAudio callback دون تمرير `frameCount` إلى `ma_device_handle_backend_data_callback()`. لذلك تضيع كتلة capture كاملة ولا يتلقى التطبيق samples أو خطأ backend؛ وعلى مستوى النظام يبدو callback ناجحاً. قد يتكرر الأمر عند كل block أكبر من السعة الحالية. هذا المسار موجود في upstream. | حافظ على حجم مناسب مسبقاً لتجنب الفشل، وعند حدوثه سجّل/ارفع حالة backend failure أو قدم صمتاً لعدد frames مفقود مع عداد overrun واضح بدلاً من إسقاط الكتلة بلا أثر. اختبر allocator fail بعد تشغيل capture وتأكد أن فقد الإطارات قابل للكشف ولا يُسجل callback كنجاح صامت. | موروث من upstream؛ مفتوحة — فقد بيانات بلا إشارة. |
| CR-ORIG-0036 | 37,441 | تجاهل فشل تهيئة CoreAudio stopEvent / متوسطة إلى عالية | تهيئة الجهاز تستدعي `ma_event_init(&pDevice->coreaudio.stopEvent)` وتتجاهل `ma_result`. تنفيذ POSIX لـ `ma_event_init()` يرجع فشلاً إذا فشل `pthread_mutex_init` أو `pthread_cond_init`، وينظف mutex إذا فشل cond. رغم ذلك تواصل `ma_device_init__coreaudio()` إرجاع نجاح. لاحقاً `on_start_stop__coreaudio()` يستدعي `ma_event_signal()` والـ stop path يستدعي `ma_event_wait()` على event قد لا يكون مهيأ؛ وهذا قد يسبب سلوكاً غير معرّف أو تعليقاً. | افحص نتيجة event init، وإذا فشلت فنظف AudioUnits/AudioBufferLists التي تم إنشاؤها وأعد الفشل قبل نشر الجهاز. أضف fault injection لفشل pthread mutex/cond init، وتأكد من عدم بدء الجهاز أو استعمال event غير مهيأ. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0037 | 37,441؛ backend uninit عند 37,734–37,765؛ generic uninit عند 45,731–45,734 | CoreAudio stopEvent لا يُلغى تهيئته / متوسطة | يُهيأ `pDevice->coreaudio.stopEvent` في `ma_device_init__coreaudio()`، ويستخدمه `ma_device_stop__coreaudio()` للانتظار، لكن `ma_device_uninit__coreaudio()` لا يستدعي `ma_event_uninit(&pDevice->coreaudio.stopEvent)`. Generic `ma_device_uninit()` يحرر فقط `pDevice->stopEvent` و`startEvent` و`wakeupEvent`؛ لا يعرف event الخاص داخل CoreAudio، ولا يوجد موضع آخر يحرره. على POSIX macOS يعني هذا عدم تدمير pthread mutex/condition variable لكل جهاز، كما أن إعادة استخدام نفس `ma_device` قد يعيد تهيئة موارد ما زالت مهيأة. | أضف `ma_event_uninit()` في مسار backend uninit بعد التأكد من توقف callbacks وعدم انتظار أي thread على الحدث، مع flag/state يضمن عدم uninit لحدث فشلت تهيئته. اختبر تكرار init/uninit لعدد كبير من أجهزة الصوت ورصد توازن event init/uninit. | موروث من upstream؛ مفتوحة — lifecycle resource leak. |
| CR-ORIG-0038 | 37,485–37,501؛ generic stop عند 45,961–45,970 | فشل إيقاف أحد طرفي CoreAudio duplex يترك الطرف الآخر يعمل مع state متوقف / عالية | `ma_device_stop__coreaudio()` يوقف capture أولاً ثم يعيد الخطأ فوراً إذا فشل `AudioOutputUnitStop`، فلا يحاول إيقاف playback. وإذا نجح capture وفشل playback يعيد الخطأ بعد أن صار capture متوقفاً بينما playback قد يظل يعمل. Generic `ma_device_stop()` يعتبر CoreAudio backend asynchronous، وينفذ `onDeviceStop` ثم يضع state إلى `stopped` بلا شرط على نتيجة callback؛ لذلك قد يصبح الجهاز منطقياً متوقفاً بينما أحد AudioUnits ما زال يعمل. هذا يربك restart/uninit وقد يترك I/O callbacks تستخدم موارد لم يعد مالك الجهاز يتوقع استخدامها. التنفيذ موجود في upstream. | حاول إيقاف الطرفين حتى عند فشل الأول، واجمع statuses مستقلة. لا تضع الحالة `stopped` إذا بقي AudioUnit فعالاً؛ احتفظ بحالة fault/stopping أو أعد محاولة cleanup قبل السماح بـ uninit. اختبر فشل capture stop ثم playback stop، والعكس، وتحقق من تطابق حالة كل AudioUnit مع device state والنتيجة المعادة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0039 | 34,993–35,010؛ 35,013–35,037 | تسرب CFString عند فشل تحويل UID أو اسم الجهاز / منخفضة | `ma_get_AudioObject_uid()` و`ma_get_AudioObject_name()` يحصلان على `CFStringRef` عبر `AudioObjectGetPropertyData()` ثم يستدعيان `CFStringGetCString()`. عند فشل التحويل يرجعان `MA_ERROR` مباشرةً دون `CFRelease()`؛ بينما يحرران CFString في مسار النجاح فقط. قد يحدث الفشل عندما لا يكفي buffer الثابت أو لا يمكن تمثيل النص في UTF-8؛ ومع enumeration/reroute المتكرر تتسرب مراجع CF. هذا السلوك موجود في upstream. | استخدم cleanup موحداً أو RAII deleter لـ CFString، وحرر المرجع في كل مسارات النجاح والفشل بعد إنشاء القيمة. اختبر buffer أقصر من الاسم/UID، ثم كرر enumeration مرات كثيرة وتحقق من توازن retain/release. | موروث من upstream؛ مفتوحة. |
| CR-ORIG-0040 | 36,884–36,893 | تجاهل فشل setPreferredInput والإعلان أن الجهاز المطلوب تم اختياره / منخفضة إلى متوسطة | في مسار iOS عند البحث عن `deviceID` في قائمة inputs، يستدعي الكود `[AVAudioSession setPreferredInput:pPortDesc error:nil]` لكنه يتجاهل قيمة BOOL، ثم يضبط `found = MA_TRUE` بغض النظر عن نجاح العملية. Apple توثق أن الدالة تعيد true فقط إذا نُفذ الطلب بنجاح وfalse عند الفشل. بالتالي قد يقبل engine device ID ويواصل التهيئة على المسار الحالي رغم رفض اختيار الميكروفون المطلوب. | افحص BOOL وNSError، ولا تضبط `found` إلا عند نجاح الطلب، ثم تحقق من `currentRoute` إذا كانت هوية الإدخال الفعلية مطلوبة. اختبر مدخلاً متاحاً لكن يرفض تغيير التوجيه بسبب session state/priority، وتأكد من إرجاع خطأ بدلاً من نجاح مضلل. | موروث من upstream؛ مفتوحة. |

**التحسينات المحلية التي فُحصت وبدت سليمة ضمن CoreAudio:**

- `ma_get_audio_buffer_list_allocation_info()` يتحقق من عدد الإطارات والقنوات والمؤشرات، ويحسب حجم كل buffer والمجموع وموقع البيانات في 64-bit مع checked multiplication/addition، ثم يتحقق من حد `UInt32` لكل `mDataByteSize` وحد `MA_SIZE_MAX` للتخصيص الكلي.
- `ma_device__coreaudio_get_new_tracked_device_capacity()` يوسّع السعة في `ma_uint64` قبل المضاعفة، يمنع التفاف `ma_uint32`، ثم يستخدم `ma_get_array_size_in_bytes()` للتحقق من الحجم الفعلي قبل `ma_realloc`.
- `ma_device__coreaudio_reserve_tracked_device_array()` لا يغير pointer/capacity إلا بعد نجاح التخصيص، ويستخدم allocator افتراضياً ثابتاً لأن القائمة مشتركة بين contexts ذات allocation callbacks قد تختلف؛ لم يظهر خلل في المعاملة الحسابية/التخصيصية نفسها.
- interleaved AudioBufferList يستخدم buffer واحداً بعدد قنوات المصدر؛ non-interleaved يستخدم buffer لكل قناة مع `mNumberChannels=1` وoffset مستقل. حساب offsets يتبع helper checked-size؛ لم يظهر تجاوز حسابي في المسار السليم.

### 20.16 ملاحظات CoreAudio مرتبطة بملاحظات سابقة

- **`CR-ORIG-0029`:** امتداد لمخاطر callback/reentrancy الموجودة أيضاً في أساليب الإشعار المباشرة؛ هنا الدليل المحدد هو استدعاء callback المستخدم أثناء امتلاك قفل تتبع الأجهزة global، وما يسببه من deadlock إذا أزال الجهاز من القائمة.
- **`CR-ORIG-0030`:** يربط أخطاء OSStatus بعقد listener register/unregister في Apple. هذه ليست نفس مشكلة `CR-ORIG-0028`: الأولى تتعلق بترتيب unload/function pointer، والثانية بتجاهل نتائج تسجيل/إزالة listener وتهيئة mutex.
- **`CR-ORIG-0034/0035`:** ملاحظتان منفصلتان: الأولى RT-safety بسبب allocation/free؛ والثانية فقد capture frames بصمت عند فشل allocation.

### 20.17 قرار هذه المجموعة

**اكتملت المراجعة الساكنة الأولية لمسارات CoreAudio التي فُحصت هنا، لا مراجعة الملف `.orig` كاملاً.** سُجلت 13 ملاحظة جديدة (CR-ORIG-0028..0040)، كلها موروثة من upstream `0.11.26` في الوظائف المقابلة. أبرزها unload-before-listener-removal، وإعادة دخول callback تحت tracking mutex، وخطأ تحويل OSStatus، وstale AudioUnit pointers بعد reinit failure، وreal-time allocation/drop، ودورة حياة stopEvent. أما helpers المحلية لحساب AudioBufferList وسعة tracking array فقد بدت سليمة ضمن الحدود المفحوصة. ما زالت sndio/audio4 وOSS وبقية المناطق المشتركة والـ decoders وResource Manager بحاجة إلى مراجعة.

---

### 20.18 أجزاء أولية تمت مراجعتها ولم يظهر فيها خلل مؤكد حتى الآن

- `MA_SIZE_MAX` و`MA_SIZE_MAX_IS_64BIT` و`ma_copy_memory_64/ma_zero_memory_64` تمت معاينة منطقها الأولي؛ استخدام `MA_SIZEOF_PTR` يفترض تطابق عرض المؤشر و`size_t`، وهو صحيح على أهداف Windows/Linux/Android/Apple المعتادة التي يستهدفها المشروع، لكنه يبقى افتراض منصة ينبغي توثيقه إذا أضيفت ABI غير معتادة.
- helper `ma_uint64_mul_checked()` يتحقق من الضرب قبل التنفيذ ويحافظ على output كما هو عند الفشل. `ma_get_pcm_frame_range_size()` و`ma_get_array_size_in_bytes()` تتحقق من NULL/format/channels والضرب وحد `MA_SIZE_MAX` قبل commit للنتائج.
- `ma_get_audio_buffer_list_allocation_info()` يميز بين حجم buffer الفردي الذي يجب أن يناسب `UInt32` وحجم التخصيص الكلي الذي يجب أن يناسب `size_t`، ويتحقق من الإضافات والضربات قبل كتابة المخارج.
- OpenSL helpers تحسب حجم الفترة والإجمالي وتتحقق من الحد `0xFFFFFFFF` للإطار/البايتات، كما تحسب offset في 64-bit وتتحقق أن الفترة كاملة داخل allocation قبل إرجاع size_t.
- CoreAudio tracked-device array helpers توسع السعة بعد الحساب بعرض 64-bit وتُحدّث pointer/capacity فقط بعد نجاح `ma_realloc`؛ لم يظهر خلل حسابي في المقطع الأولي، وتبقى ضرورة مراجعة callers/lifetime ضمن مجموعة CoreAudio.
- `ma_device_post_notification_*` تضيف واجهة عامة لإبلاغ custom backend بالأحداث؛ التعليق يوضح أن الدوال تستدعي notification callback فقط ولا تغير حالة الجهاز، وهذا فصل سليم من حيث العقد الظاهر.
- إضافة `ma_device__handle_duplex_callback_playback()` تملأ بقية output frames بالصمت إذا لم تستطع إنتاجها، لمنع تسريب محتوى سابق/غير مهيأ إلى خرج الجهاز؛ في المقطع الذي فُحص يتحرك مؤشر الإخراج مع عدد الإطارات المنتجة، ثم يبدأ ملء الصمت من موضع الإطار التالي.
- يجب مواصلة فحص بقية تنفيذ كل مجموعة؛ هذه الملاحظات لا تعني إغلاق أقسام WASAPI أو DirectSound أو WinMM أو PulseAudio أو JACK أو CoreAudio أو decoders أو resource manager.

### 20.19 مراجع فنية للتحقق من العقود

- [Apple — AudioObjectAddPropertyListener](https://developer.apple.com/documentation/coreaudio/audioobjectaddpropertylistener%28_%3A_%3A_%3A_%3A%29): يعيد OSStatus يحدد نجاح/فشل التسجيل.
- [Apple — AudioObjectRemovePropertyListener](https://developer.apple.com/documentation/coreaudio/audioobjectremovepropertylistener%28_%3A_%3A_%3A_%3A%29): يعيد OSStatus يحدد نجاح/فشل إزالة listener.
- [Apple — AVAudioSession.setPreferredInput:error:](https://developer.apple.com/documentation/avfaudio/avaudiosession/setpreferredinput%28_%3A%29): يعيد BOOL؛ true عند نجاح الطلب وfalse عند الفشل، ويتحقق التطبيق من currentRoute لمعرفة المسار الفعلي.
- [Apple Technical Q&A QA1715](https://developer.apple.com/library/archive/qa/qa1715/_index.html): يجب تجنب allocation والعمليات التي قد تحجب أو تستغرق زمناً غير محدد داخل Remote I/O render callback؛ هذه النصيحة تنطبق على مسار AudioUnit callback الذي نراجعه.


- [JACK Client Functions — `jack_deactivate()`](https://jackaudio.org/api/group__ClientFunctions.html): deactivation removes client from process graph and disconnects all ports belonging to it.
- [JACK Port Functions — `jack_connect()`](https://jackaudio.org/api/group__PortFunctions.html): returns `EEXIST` if the connection is already made; see deactivation note above for restart analysis.
- [JACK Client Callbacks — `jack_set_buffer_size_callback()` / process callback](https://jackaudio.org/api/group__ClientCallbacks.html): buffer-size callback is invoked before size changes; process callback must be real-time safe.
- [JACK Error Output — `jack_set_error_function()`](https://jackaudio.org/api/group__TimeFunctions.html): sets the library's global `jack_error_callback`; [header declaration](https://github.com/jackaudio/headers/blob/master/jack.h) exposes the callback variable.


- [PulseAudio `pa_stream_peek()`](https://www.freedesktop.org/software/pulseaudio/doxygen/stream_8h.html): يميز بين empty buffer (`NULL` و0 bytes) وhole (`NULL` مع nbytes > 0)، ويشترط `pa_stream_drop()` للـ hole.
- [PulseAudio `pa_stream_begin_write()` / `pa_stream_cancel_write()`](https://www.freedesktop.org/software/pulseaudio/doxygen/stream_8h.html): يوضح حدود الذاكرة وصلاحية `cancel_write()` قبل استدعاء write/cancel فقط.
- [PulseAudio `pa_stream_writable_size()`](https://www.freedesktop.org/software/pulseaudio/doxygen/stream_8h.html): يعيد `(size_t)-1` عند الخطأ.
- [PulseAudio `pacat` example](https://github.com/pulseaudio/pulseaudio/blob/master/src/utils/pacat.c): يحول holes إلى silence في capture بدلاً من إسقاطها بصمت.


- [ALSA PCM API — poll descriptors, revents, prepare/drop](https://www.alsa-project.org/alsa-doc/alsa-lib/group___p_c_m.html): `snd_pcm_poll_descriptors()` returns the filled descriptor count; `snd_pcm_poll_descriptors_revents()` expects the original complete descriptor array and returns a negative code on error; `snd_pcm_prepare()` and other PCM functions report error via negative return.
- [Linux `poll(2)`](https://www.kerrisk.com/linux/man-pages/man2/poll.2.html): returns `-1` and sets `errno` on error; `EINTR` is one case, not the only possible failure.

المراجع السابقة:

- C effective type / incompatible-lvalue rule: [WG14 N1609](https://www.open-std.org/JTC1/SC22/wg14/www/docs/n1609.pdf).
- POSIX semaphore object/value contract: [sem_init(3p)](https://man.archlinux.org/man/sem_init.3p.en) و[Linux sem_init(3)](https://man7.org/linux/man-pages/man3/sem_init.3.html).
- Windows format descriptor: [WAVEFORMATEX](https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/ns-mmeapi-waveformatex) و[IAudioClient::IsFormatSupported](https://learn.microsoft.com/en-us/windows/win32/api/audioclient/nf-audioclient-iaudioclient-isformatsupported).
- WinMM contracts: Microsoft Learn `waveInPrepareHeader`, `waveOutPrepareHeader`, `waveInUnprepareHeader`, `waveInClose`, `waveOutReset`, `waveOutUnprepareHeader`, `waveOutClose`.


- [Microsoft Learn — waveInPrepareHeader](https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveinprepareheader) و[waveOutPrepareHeader](https://learn.microsoft.com/en-us/previous-versions/dd743868%28v%3Dvs.85%29): تعيدان `MMRESULT` يحدد نجاح prepare أو فشله، ويُضبط `WHDR_PREPARED` عند النجاح.
- [Microsoft Learn — waveInUnprepareHeader](https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveinunprepareheader): يجب استدعاؤها قبل تحرير buffer.
- [Microsoft Learn — waveInClose](https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveinclose) و[waveOutClose](https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveoutclose): قد يفشل الإغلاق إذا بقيت buffers في queue/playing.
- [Microsoft Learn — waveOutReset](https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveoutreset) و[Waveform Audio devices and data types](https://learn.microsoft.com/en-us/windows/win32/multimedia/devices-and-data-types): reset يعيد buffers المعلقة، ويجب unprepare لكل data block قبل تحريره.


- C effective type / incompatible-lvalue rule: [WG14 N1609](https://www.open-std.org/JTC1/SC22/wg14/www/docs/n1609.pdf).
- POSIX semaphore object/value contract: [sem_init(3p)](https://man.archlinux.org/man/sem_init.3p.en) و[Linux sem_init(3)](https://man7.org/linux/man-pages/man3/sem_init.3.html).
- Windows format descriptor: [WAVEFORMATEX](https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/ns-mmeapi-waveformatex) و[IAudioClient::IsFormatSupported](https://learn.microsoft.com/en-us/windows/win32/api/audioclient/nf-audioclient-iaudioclient-isformatsupported).

- [OpenBSD 7.8 — `sio_open(3)`](https://man.openbsd.org/OpenBSD-7.8/sio_open.3): توثيق قيم نجاح/فشل `sio_start/sio_stop`، وعدد bytes الفعلي الذي تعيده `sio_read`، ودلالة blocking مقابل non-blocking.
- [OpenBSD 7.8 — `audio(4)`](https://man.openbsd.org/OpenBSD-7.8/audio.4): يصف حقول `audio_swpar`، ويعرّف `sig` كعلامة signed PCM و`round` بوصفه عدد frames لكل block، ويفصل `AUDIO_START` عن `AUDIO_STOP`.
- [OpenBSD `audioio.h`](https://github.com/openbsd/src/blob/master/sys/sys/audioio.h): تعريف ABI لـ `struct audio_swpar` و`AUDIO_START/AUDIO_STOP`.
- [Linux OSS `soundcard.h`](https://github.com/torvalds/linux/blob/master/include/uapi/linux/soundcard.h): تعريف `AFMT_S16_BE` و`AFMT_S32_BE` كـ bit flags غير صفرية، وتعريف حقول `audio_buf_info`.
- [OSS Programmer’s Guide — GETISPACE/GETOSPACE](https://13thmonkey.org/documentation/misc/oss.pdf#page=96): يشرح `fragsize` و`fragstotal` وفرقها عن `bytes` المتاح حالياً.

### 20.20 قرار المرحلة السابقة قبل مراجعة sndio/audio4/OSS

**مراجعة `miniaudio.h.orig` لا تزال قيد التنفيذ.** أُنجز التحقق من منشأ الملف ومقارنته بالـ upstream، ومراجعة أولية لحدود الحساب العامة وواجهات notification وsemaphore/OpenSL/CoreAudio وWindows WASAPI وDirectSound وWinMM وALSA وPulseAudio وJACK. أصبحت 40 ملاحظة أولية مسجلة؛ بينها regression محلي في native semaphore وتغيير محلي لـ JACK global error callback، وبقية الملاحظات الحالية موروثة/تتعلق بعقد baseline. لا تزال sndio/audio4 وOSS وبقية الأنظمة وطبقات الصوت والـ decoders وResource Manager بحاجة إلى مراجعة. لم تُشغّل اختبارات ولم يتغير أي كود.

---
### 20.21 مجموعة sndio وOpenBSD audio4 وOSS — إكمال مراجعة مسارات BSD/POSIX

تمت مقارنة الوظائف ذات الصلة في `MyProject/miniaudio.h.orig` مع upstream `mackron/miniaudio` عند ref `0.11.26`. جميع العيوب الجديدة أدناه موجودة في الوظائف المقابلة upstream؛ لم يظهر في هذه المجموعة regression محلي جديد. التعديلات المحلية في checked-size paths مفيدة، لكنها لا تعالج أخطاء lifecycle أو semantics الموضحة.

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0041 | 38,140–38,156 | تسرب sndio handle عند فشل getcap / متوسطة | `ma_context_get_device_info__sndio()` يفتح handle بنجاح عبر `sio_open()` (38,149)، ثم إذا أعاد `sio_getcap()` صفراً يرجع `MA_ERROR` مباشرةً (38,154–38,155) من دون `sio_close(handle)`. مسار النجاح يغلق handle لاحقاً، لكن مسار الفشل لا يفعل ذلك؛ لذا يتسرب handle عند فشل capability query أثناء طلب معلومات الجهاز/الـ enumeration. | استخدم cleanup label موحداً يغلق handle في كل خروج بعد نجاح `sio_open()`. اختبر فشل `sio_getcap()` اصطناعياً وتحقق من استدعاء `sio_close()` مرة واحدة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0042 | 38,443–38,455 | تجاهل فشل `sio_start()` والإبلاغ عن بدء ناجح / متوسطة إلى عالية | يستدعي `ma_device_start__sndio()` `sio_start()` لكل جهة capture/playback لكنه يهمل قيمة الإرجاع ويعيد `MA_SUCCESS` دائماً. وثائق sndio تحدد أن `sio_start()` يعيد 1 عند النجاح و0 عند الفشل. في duplex قد تفشل جهة وتبدأ الأخرى، ومع ذلك يرى generic layer بدءاً ناجحاً ويضع الجهاز في started؛ وقد لا تبدأ أي جهة مع استمرار حالة النجاح الظاهرية. | افحص نتيجة كل start؛ في duplex حاول rollback للطرف الذي بدأ إذا فشل الآخر، وأعد أول خطأ بعد معالجة الطرفين. اختبر فشل start في capture وحده/playback وحده وكل ترتيب duplex. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0043 | 38,458–38,480 | تجاهل فشل `sio_stop()` والإبلاغ عن إيقاف ناجح / متوسطة | `ma_device_stop__sndio()` يستدعي `sio_stop()` لكل handle لكنه يتجاهل نتيجتي الطرفين ويرجع `MA_SUCCESS` في كل الأحوال. توثيق sndio ينص أن `sio_stop()` يرجع 1 عند النجاح و0 عند الفشل. إذا فشل إيقاف capture أو playback فقد يبقى stream نشطاً بينما backend يقول إن الإيقاف نجح؛ وفي duplex قد لا تُحاول معالجة الطرف الآخر بناءً على نتيجة الفشل. | افحص نتائج الطرفين مع محاولة إيقافهما كليهما، واحتفظ بحالة fault إذا بقي أحدهما نشطاً، ولا تعد نجاحاً مضللاً. اختبر فشل كل `sio_stop()` منفرداً وفي duplex. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0044 | 38,513–38,538 | الإبلاغ عن عدد frames المطلوب بدلاً من عدد frames المقروء فعلياً في sndio / متوسطة إلى عالية | `sio_read()` يعيد `size_t` يمثل عدد bytes التي نقلها فعلياً؛ وتوضح الوثائق أنه يحفظ *على الأكثر* `nbytes` ويعود بعد توفر البيانات، ولا تقدم ضماناً بأنه يملأ كامل الطلب. رغم ذلك، إذا كانت النتيجة غير صفرية فقط، يضع `ma_device_read__sndio()` `*pFramesRead = frameCount` من دون استخدام `result`. إذا حدث short read، سيُعلن backend عن frames لم تُملأ في buffer، ما قد يجعل بقية البيانات القديمة/غير المهيأة تُعامل كعينات صالحة ويحرّف تقدم capture. `sio_open()` يستخدم `nbio_flag=0`، لكن blocking mode لا يبدل عقد `sio_read()` إلى ضمان ملء كل bytes؛ الوثائق تذكر هذا الضمان صراحةً لـ `sio_write()` فقط. | حوّل `result` إلى frames عبر `ma_get_pcm_frame_count_from_byte_count()`، وتحقق من اكتمال frame وأعد التعامل مع القراءة الجزئية/الخطأ وفق عقد backend. اختبر إرجاع أحجام أصغر من الطلب مع blocking handle وتأكد من عدم الإعلان عن frames لم تُكتب. | منطق over-report موروث من upstream؛ local checked-size calculation لا يعالج تجاهل عدد bytes الفعلي؛ مفتوحة. |
| CR-ORIG-0045 | 38,543–38,550؛ 38,554–38,580 | عدم تحرير libsndio المحمّلة ديناميكياً / متوسطة | في runtime-linking path يفتح `ma_context_init__sndio()` المكتبة ويحفظ handle في `pContext->sndio.sndioSO` (38,560–38,580)، لكن `ma_context_uninit__sndio()` لا يستدعي `ma_dlclose()`، ويكتفي بإرجاع `MA_SUCCESS`. بذلك لا يتحرر مرجع المكتبة عند كل دورة context init/uninit، وقد تتراكم handles/المراجع مع إنشاء contexts وإتلافها. backends ديناميكية أخرى داخل الملف (مثل ALSA/PulseAudio/JACK) تنفذ `ma_dlclose()` في uninit. | أضف `ma_dlclose(ma_context_get_log(pContext), pContext->sndio.sndioSO)` تحت `#ifndef MA_NO_RUNTIME_LINKING` بعد إنهاء كل استعمال للرموز، مع تصفير handle إذا كان ذلك متسقاً مع lifecycle. اختبر دورات context كثيرة وتحقق من توازن dlopen/dlclose. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0046 | 38,377–38,398 | التفاف حساب appbufsz في sndio عند periodCount كبير / متوسطة | يحسب backend `par.appbufsz = par.round * pDescriptor->periodCount` في نوع `unsigned int` من دون checked multiplication أو حد أعلى للمدخل. `periodCount` من إعداد الجهاز وهو `ma_uint32`، ولذلك يمكن أن يلتف حاصل الضرب قبل تمريره إلى `sio_setpar()`. بعد ذلك يقسم الكود `par.appbufsz / par.round` ويعتمد الناتج على أنه العدد الفعلي للفترات؛ فتنتج قيمة صغيرة/غير صحيحة أو صفرية بدلاً من الحجم المطلوب، وقد يفشل التفاوض أو ينتهي بbuffer أصغر بكثير من المتوقع. | احسب حاصل الضرب في `ma_uint64` مع checked multiplication، وتحقق من `UINT_MAX` قبل التحويل إلى `par.appbufsz`، وارفض `periodCount` الذي لا يمكن تمثيله. اختبر الحدود وحالة overflow مثل `round` غير صفري مع `periodCount` كبير، مع التحقق من أن المخرجات لا تتغير عند الفشل. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0047 | 38,813–38,830 | تصنيف signed 32-bit PCM في OpenBSD audio4 على أنه float / عالية | في فرع `MA_AUDIO4_USE_NEW_API` تعتبر `ma_format_from_swpar__audio4()` أن `bits=32,bps=4,sig=1` يساوي `ma_format_f32`. لكن `audio_swpar.sig` في عقد OpenBSD يعني أن العينات signed، ولا يوجد في هذا الهيكل حقل يعلن IEEE floating-point؛ `bits/bps/sig/le` تصف signed PCM. بالتالي يُفسر stream من نوع signed 32-bit integer على أنه IEEE float، فينتج تحويل/تشغيل عينات خاطئة عندما يفاوض الجهاز هذا التنسيق. | لا تُرجع `ma_format_f32` من حقول PCM integer وحدها. اربط 32-bit signed بتمثيل S32 إذا كانت بقية شروط المحاذاة/endianness متوافقة، أو ارفضه إن لم يكن مدعوماً. أضف اختبار mapping لكل combinations لـ bits/bps/sig/le/msb على OpenBSD الجديد. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0048 | 39,423–39,460 | OpenBSD audio4 لا يعيد تشغيل الجهاز بعد `AUDIO_STOP` / متوسطة إلى عالية | في مسار `MA_AUDIO4_USE_NEW_API`، يقوم `ma_device_stop_fd__audio4()` بإرسال `AUDIO_STOP` لكل fd (39,453–39,457). لكن `ma_device_start__audio4()` لا يفعل سوى التحقق من أن fd صالح ثم يعيد `MA_SUCCESS` (39,423–39,440)، ولا يرسل `AUDIO_START` أو يعيد تشغيل حالة pause. توثيق OpenBSD يميز الأمرين صراحةً: `AUDIO_STOP` يوقف التشغيل/التسجيل و`AUDIO_START` يبدأهما؛ لذلك بعد stop ناجح سيظل الجهاز في حالة التوقف عند start لاحق، بينما generic layer يعتقد أن backend بدأ. لا يخص هذا المسار القديم الذي يستخدم `AUDIO_FLUSH` بدلاً منه؛ الخلل في API الجديد. | أعد تصميم تسلسل start/stop للـ API الحديث بما يراعي شرط OpenBSD أن playback buffer يجب أن يُملأ قبل `AUDIO_START`، ثم أرسل start في توقيت متوافق مع مسار data loop. اختبر start→stop→start لكل capture/playback/duplex وتحقق عبر `AUDIO_GETSTATUS` أو سلوك I/O من استعادة النشاط فعلياً. | موروث من upstream 0.11.26؛ مفتوحة — يحتاج اختباراً على OpenBSD حديث. |
| CR-ORIG-0049 | 39,856–39,870 | OSS يعلن صيغاً غير مدعومة على big-endian / منخفضة إلى متوسطة | في `ma_context_get_device_info__oss()` يفحص فرع big-endian التعبير `(AFMT_S16_BE && ma_is_big_endian())` و`(AFMT_S32_BE && ma_is_big_endian())` بدلاً من فحص `(formatMask & AFMT_*_BE) != 0`. ثوابت AFMT الخاصة بصيغ BE هي bit flags غير صفرية، وليست حالة دعم للجهاز؛ لذلك على جهاز big-endian يضيف الكود S16/S32 دائماً إلى `nativeDataFormats` حتى لو لم تتضمن mask صيغة BE المقابلة. قد تعرض enumeration format لا يقبله الجهاز ثم تفشل التهيئة عند اختيارها. | استخدم bitwise AND مع `formatMask` في فرعي BE كما في LE، واختبر masks تحتوي LE فقط وBE فقط ولا تحتوي أياً منهما على big-endian host باستخدام mock header/ioctl. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0050 | 38,661–38,690؛ caller عند 39,008–39,019 | parser لمعرّف audio4 يقبل suffix غير رقمي ويحوّله إلى الجهاز صفر / منخفضة | `ma_extract_device_index_from_id__audio4()` يتحقق من prefix `/dev/audio` ومن أن suffix غير فارغ فقط، ثم يستخدم `atoi()` بلا التحقق من أن جميع المحارف أرقام ولا أن القيمة ضمن المجال. suffix مثل `xyz` ينتج index يساوي 0، و`2junk` ينتج 2، ثم يبني `ma_context_get_device_info__audio4()` مسار `/dev/audioctl0` أو `/dev/audioctl2` ويعيد معلومات جهاز آخر بدلاً من رفض ID المشوه. | استخدم `strtol()` مع `errno` والتحقق من `endptr` ومن المجال غير السالب، وارفض أي trailing characters. اختبر suffix فارغ/حروف/رقم مع trailing junk/سالب/قيمة تتجاوز INT_MAX. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0051 | 39,298–39,345 | خلط frames وbytes في حقل `audio_swpar.round` على OpenBSD audio4 الحديث / متوسطة إلى عالية | توثيق OpenBSD يعرّف `audio_swpar.round` بأنه عدد frames لكل block. لكن فرع API الجديد يحسب `internalPeriodSizeInBytes` ثم يعيّن `fdPar.round = (unsigned int)internalPeriodSizeInBytes` (39,298–39,312)، أي يرسل bytes في حقل يتوقع frames. بعد `AUDIO_GETPAR` يعيد تفسير `fdPar.round` كأنه byte count ويقسمه على bytes-per-frame (39,341–39,345). إذا قبل driver القيمة كما هي، فسيُطلب block بحجم أكبر بمقدار bytes-per-frame، بينما engine يسجل period أصغر بالقسمة نفسها؛ فتختلف وحدة block size الفعلية عن descriptor الذي يستخدمه miniaudio ويختل توقع latency/period timing. هذا ليس مشكلة في helper checked-size بحد ذاته بل في وحدة القيمة الممررة/المسترجعة. | مرّر `internalPeriodSizeInFrames` إلى `fdPar.round` وفق عقد ABI، ثم اقرأ الناتج على أنه frames مباشرةً، مع استخدام conversion bytes فقط عند APIs التي تحدد الحجم بالبايت. تحقق من مصدر/تنفيذ driver وجرّب قيم channels/formats مختلفة للتأكد أن round وdescriptor يمثلان نفس عدد الإطارات. | موروث من upstream 0.11.26؛ مفتوحة — يحتاج تحققاً على OpenBSD الجديد. |

**ملاحظات الربط بين هذه المجموعة وما سبق:**

- `CR-ORIG-0018` جرى توسيعه ليشمل partial duplex initialization في sndio وOSS إلى جانب ALSA؛ لم نكررها كملاحظات مستقلة لأن السبب العام واحد: generic init لا يستدعي `onDeviceUninit()` عندما يفشل `onDeviceInit()`.
- لا نضيف ملاحظة على `sio_write()` لافتراض اكتمال الكتابة هنا؛ السياق يفتح handle بـ `nbio_flag=0` ووثائق sndio تقول إن blocking `sio_write()` ينتظر حتى كتابة العدد المطلوب. أما `sio_read()` فلا يحمل نفس ضمان ملء الطلب، ولذلك سُجل `CR-ORIG-0044`.
- `ma_device_init__audio4()` يغلق capture fd عند فشل فتح playback، بخلاف sndio/OSS؛ لذلك لم نضف audio4 إلى `CR-ORIG-0018`.

**التعديلات المحلية التي فُحصت وبدت سليمة ضمن النطاق:**

- تحويل `ma_device_write/read__sndio()` إلى `size_t` مع `ma_get_pcm_frame_range_size()` يمنع overflow في حساب حجم النقل قبل cast إلى `size_t`؛ لكن هذا لا يعالج تجاهل عدد bytes المقروء فعلياً في `ma_device_read__sndio()`.
- `ma_device_init_fd__audio4()` في نسخة local يتحقق من حجم الفترة ضمن `UINT_MAX`، ثم يحول الحجم الفعلي من bytes إلى frames بعد استرجاع بيانات old API. هذه الحمايات الحسابية جيدة في حد ذاتها، لكن مسار `audio_swpar.round` الحديث يحتفظ بخطأ وحدة مستقل مسجل في `CR-ORIG-0051`.
- `ma_device_read/write__audio4()` يستخدمان `ssize_t` وحد `MA_SSIZE_MAX` ثم يحسبان frames من عدد bytes الفعلي؛ هذا تحسين صحيح مقارنةً بالضرب/الافتراض غير المحمي.
- helper المحلي `ma_get_oss_fragment_request()` يتحقق من periodCount وحد `INT_MAX`، ويرفض حجم fragment غير القابل للتمثيل ويقرب الحجم إلى power-of-two ضمن المجال؛ لم يظهر خلل حسابي مؤكد في هذا helper ضمن القيم المفحوصة.

### 20.21.1 قرار مجموعة sndio/audio4/OSS

اكتملت المراجعة الساكنة الأولية لهذه المجموعة فقط. أضيفت 11 ملاحظة جديدة (`CR-ORIG-0041..0051`)، وجميعها موروثة من upstream `0.11.26` في الوظائف المقابلة. كما امتدت `CR-ORIG-0018` لتشمل تسرب partial-init في sndio وOSS. لم يُعثر على regression محلي جديد في النطاق؛ التحسينات المحلية لحساب أحجام نقل sndio/audio4 وOSS fragment request بدت سليمة حسابياً ضمن المسارات التي فُحصت. ما زالت بقية backends والـ decoders والـ Resource Manager وأجزاء أخرى من الملف بحاجة إلى مراجعة. لم تُشغّل اختبارات على OpenBSD/BSD/OSS ولم يتغير أي كود مصدر.

### 20.22 قرار المرحلة السابقة بعد مجموعة BSD/OSS

**مراجعة `miniaudio.h.orig` لا تزال قيد التنفيذ وليست مكتملة.** أصبح عدد الملاحظات الأولية المسجلة في `.orig` هو 51 (CR-ORIG-0001..0051)، مع توسيع CR-ORIG-0018. المجموع الفني عبر الملفات المدرجة حالياً 131 ملاحظة. ما زالت ملفات كثيرة ضمن جرد 148 ملفاً لم تبدأ مراجعتها؛ كما أن بقية أجزاء `.orig` نفسها، بما فيها backends المتبقية وdecoders وResource Manager، لم تكتمل. لم تُشغّل اختبارات في هذه الجلسة ولم يتغير أي ملف مصدر.

---

### 20.23 مجموعة AAudio وOpenSL|ES — Android asynchronous backends

تمت مراجعة مساري Android من حدود تعريف الـ function pointers حتى إنشاء streams، callbacks، التشغيل والإيقاف، إعادة التوجيه، وإغلاق السياق. قورنت الوظائف المحلية مع upstream `mackron/miniaudio` عند ref `0.11.26`. هذه المجموعة تضم وظائف محلية موسعة عن upstream، خصوصاً OpenSL callbacks وتهيئة/تشغيل OpenSL؛ لذلك سُجلت التحسينات الآمنة منفصلة عن المشكلات التي بقيت. الملاحظات أدناه تتعلق بالسلوك الحالي في الملف، ومعظمها موجود أيضاً في المسارات المناظرة upstream؛ لا يعني ذلك أن كل سطر محلي مطابق للأصل.

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0052 | 41,026–41,057؛ generic `ma_device_init()` عند 45,341–45,346 | تسرب موارد AAudio عند فشل التهيئة الجزئية / عالية | `ma_device_init_streams__aaudio()` يفتح capture أولاً في duplex ثم يفتح playback. إذا نجح capture وفشل فتح playback، يعيد الخطأ مباشرةً من دون إغلاق `pStreamCapture` (41,026–41,037). كذلك إذا نجح فتح كل stream ثم فشلت `ma_mutex_init(&rerouteLock)` في `ma_device_init__aaudio()` (41,054–41,057)، يرجع من دون إغلاق أي stream. مسار `ma_device_init()` العام، عند فشل `onDeviceInit`، يحرر أحداثه و`startStopLock` فقط ولا يستدعي `onDeviceUninit` للـ backend الذي فشلت تهيئته؛ لذا لا يوجد cleanup خارجي ينقذ هذه الموارد. | نفّذ rollback داخلياً داخل `ma_device_init_streams__aaudio()` عند فشل فتح الجهة الثانية، وأغلق جميع streams إذا فشل إنشاء rerouteLock. اجعل كل موارد backend مملوكة بوضوح بعد نجاح خطوة الإنشاء، واختبر فشل capture/playback/mutex في كل ترتيب مع عدّاد close لكل stream. | السلوك موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0053 | 40,587–40,592؛ 41,911–41,925، 41,945–41,976 تقريباً | إعادة توجيه AAudio لجهاز duplex تعيد إنشاء نصف الجهاز فقط / عالية | error callback يحدد `deviceType` بحسب stream الذي أبلغ عن الخطأ (capture أو playback). لكن `ma_close_streams__aaudio()` يغلق كلا streamَي الجهاز عندما يكون `pDevice->type == duplex`. بعدها `ma_device_reinit__aaudio(pDevice, deviceType)` ينشئ `deviceConfig` بنوع الجهة المنفصلة التي أبلغت عن الخطأ، فيعيد فتح capture وحده أو playback وحده لا الجهاز المزدوج. ثم يظل `pDevice->type` هو duplex، بينما `ma_device_start__aaudio()` عند 41,144–41,165 يحاول تشغيل capture وplayback معاً؛ أحد المؤشرين أصبح NULL، فتفشل الاستعادة. النتيجة أن انقطاع أو خطأ أي stream في جهاز duplex يهدم كلا الجانبين ويمنع إعادة تشغيل الجهاز بصورة سليمة. | عند reroute لجهاز duplex أعد إنشاء الجهتين معاً وبنفس descriptor/config المتزامن، أو صمم آلية تحافظ على stream الآخر بدلاً من إغلاقه. أضف اختبارات فصل capture فقط وفصل playback فقط أثناء duplex، وتحقق من بقاء الجهتين فعالتين بعد recovery ومن callbacks/notifications المتوقعة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0054 | 40,678–40,690؛ typedef setter عند 40,459 | overflow في سعة AAudio وتحويل غير آمن إلى int32 / متوسطة إلى عالية | يحسب الكود `bufferCapacityInFrames` من حاصل ضرب نتيجة `ma_calculate_buffer_size_in_frames_from_descriptor()` (نوعها `ma_uint32`) في `periodCount` (أيضاً unsigned 32-bit) من دون checked multiplication. قد يلتف الناتج قبل استدعاء `AAudioStreamBuilder_setBufferCapacityInFrames`، أو قد يتجاوز `INT32_MAX` رغم بقائه ضمن `UINT32_MAX`، بينما توقيع setter هو `int32_t numFrames` (40,459). تمرير قيمة غير قابلة للتمثيل قد يحولها إلى قيمة سالبة/صغيرة، فينتج طلب buffer capacity خاطئ أو فشل فتح stream. | استخدم checked multiplication بوسيط 64-bit، ثم تحقق من أن الناتج موجب ولا يتجاوز `INT32_MAX` قبل التحويل إلى توقيع AAudio. تحقق أيضاً من قيمة `framesPerDataCallback` بعد القسمة. اختبر period size/count عند الحدود، وعند overflow، وعند تجاوز INT32_MAX. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0055 | 41,168–41,184؛ generic `ma_device_stop()` عند 45,969 | إيقاف AAudio duplex جزئي ثم إظهار حالة stopped / متوسطة إلى عالية | `ma_device_stop__aaudio()` يوقف capture أولاً، وإذا فشل `ma_device_stop_stream__aaudio()` يرجع مباشرة ولا يحاول إيقاف playback (41,172–41,176). في duplex قد يبقى playback يعمل. طبقة `ma_device_stop()` العامة تضبط حالة الجهاز إلى `ma_device_state_stopped` بعد callback غير المتزامن حتى عندما تكون نتيجة callback فشلاً (45,961–45,970)، فيظهر الجهاز متوقفاً بينما stream playback ما زال نشطاً. توجد مشكلة rollback قريبة في start: إذا فشل بدء playback يحاول إيقاف capture لكنه يتجاهل نتيجة الإيقاف (41,155–41,161). | عالج الجهتين حتى عند فشل الأولى، ولا تترك حالة backend غير متوافقة مع حالة الجهاز العامة. احتفظ بأول خطأ مع محاولة cleanup لكل stream، وأضف حالة backend fault/disconnected إذا تعذر الإيقاف. اختبر فشل requestStop لكل جهة وفشل rollback بعد فشل بدء playback. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0056 | 41,859–41,880 | OpenSL device-info enumeration يستبعد stereo رغم أن التعليق يقول mono/stereo / منخفضة إلى متوسطة | `ma_context_add_data_format__opensl()` يضع `minChannels=1` و`maxChannels=2` ثم يستخدم الشرط `iChannel < maxChannels`. تبدأ الحلقة عند 1 وتنتهي قبل 2، لذلك تضيف mono فقط ولا تضيف stereo. النتيجة أن `nativeDataFormats` تعرض صيغ mono دون stereo، مع أن التعليق في 41,871–41,874 يصرّح أن كل sample format يدعم mono وstereo وأن الحلقة يفترض أن تغطيهما. هذا يضلل التطبيقات التي تختار الصيغ من device-info وقد يخفي خيار stereo المدعوم. | اجعل حد الحلقة شاملاً للقيمة 2 أو عرّف الحد الأعلى الحصري على أنه 3، مع التحقق من سعة `nativeDataFormats`. اختبر عدد entries لكل format وsample rate وتأكد من وجود channels=1 وchannels=2. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0057 | 41,656–41,703؛ التحويل عند 41,587–41,592 | Android OpenSL يحول معدلات أعلى من 48 kHz إلى 16 kHz بدلاً من 48 kHz / متوسطة | التعليق داخل `ma_round_to_standard_sample_rate__opensl()` يقول إن Android لا يدعم أكثر من 48,000 (41,686). لكن على Android يتجاوز الكود فرع المعدلات 64/88.2/96/192 kHz بسبب `#ifndef MA_ANDROID` ثم يصل إلى `return SL_SAMPLINGRATE_16` (41,702). بعد ذلك في `ma_SLDataFormat_PCM_init__opensl()` يوجد clamp إلى 48 kHz فقط إذا كانت القيمة المحسوبة أكبر من 48 kHz؛ لكن القيمة أصبحت 16 kHz بالفعل، فلا يعمل clamp. لذلك طلب 96 kHz مثلاً قد يتحول إلى 16 kHz لا 48 kHz. | اجعل fallback على Android أعلى قيمة مدعومة (48 kHz) أو clamp قبل اختيار fallback. اختبر 48,000 و48,001 و96,000 و192,000 وطلباً أعلى، وتحقق من descriptor الفعلي بعد deconstruct. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0058 | 42,617–42,621 | فشل بدء playback في OpenSL duplex يترك capture يعمل / عالية | في `ma_device_start__opensl()` يبدأ capture أولاً ويضبط `SL_RECORDSTATE_RECORDING` ثم يملأ capture queue. إذا أعاد `SetPlayState(...PLAYING)` لجهة playback خطأً (42,617–42,621)، يرجع فوراً دون إيقاف recorder الذي بدأ بالفعل. generic start يعيد الجهاز إلى حالة stopped عند فشل callback، لكن capture قد يستمر في التسجيل. توجد rollback عند فشل enqueue playback في الأسطر اللاحقة، لكنها لا تغطي فشل `SetPlayState` نفسه. | نفّذ rollback capture عند كل فشل لاحق لبدء duplex playback، مع فحص نتيجة الإيقاف ومحاولة تنظيف queue. اختبر فشل SetPlayState بعد بدء capture وتأكد من توقف recorder وعدم استمرار callback بعد رجوع start بالفشل. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0059 | 42,596–42,613؛ 42,631–42,653 | بقايا buffers في OpenSL queue بعد فشل بدء جزئي / متوسطة | عندما ينجح enqueue لواحد أو أكثر من capture buffers ثم يفشل enqueue لاحق، يوقف الكود recorder لكنه لا يستدعي `BufferQueue::Clear()` على capture queue قبل إرجاع الخطأ. وينطبق الأمر على playback queue بعد فشل enqueue في الحلقة. يمكن أن تبقى entries من محاولة البدء الفاشلة، ثم تدخل في محاولة start لاحقة أو تنتج callbacks متأخرة. توصي وثائق Android صراحةً باستدعاء `BufferQueue::Clear()` بعد انتقال الكائن إلى STOPPED لجعل حالة queue معلومة؛ الكود ينفذ Clear في مسار stop الاعتيادي فقط ولا ينفذه في هذه مسارات rollback. | بعد إيقاف كل object إثر فشل start، نفّذ Clear للـ queue ذات الصلة وتحقق من نجاحه، وأعد مؤشرات buffer index لحالة بداية نظيفة. اختبر فشل enqueue عند كل index ثم أعد start وتأكد أن queue تبدأ فارغة ولا تعالج buffer قديماً. | السلوك موجود في upstream؛ التغييرات المحلية لم تضف تنظيفاً كاملاً لكل rollback؛ مفتوحة. |
| CR-ORIG-0060 | 42,712–42,730؛ generic `ma_device_stop()` عند 45,969 | إيقاف OpenSL duplex يتوقف عند أول جهة فاشلة ويترك الجهة الأخرى نشطة / عالية | `ma_device_stop__opensl()` يعالج capture أولاً. إذا فشل `SetRecordState(STOPPED)` يرجع فوراً ولا يحاول إيقاف playback (42,712–42,719). وإذا نجح capture ثم فشل إيقاف playback، يرجع بخطأ وقد يترك playback نشطاً (42,724–42,730). كحال AAudio، generic async stop يضع حالة الجهاز stopped بعد callback حتى إذا فشل؛ لذلك يمكن أن يعلن الجهاز stopped بينما أحد OpenSL objects ما زال يعمل. | لا تستخدم early return قبل محاولة إيقاف كل جهة. اجمع نتائج Capture/Playback وحاول Clear لكلا queue بعد محاولات الإيقاف، واحتفظ بمعلومة failure state إذا تعذر إيقاف أحدهما. اختبر فشل كل SetRecordState/SetPlayState منفرداً وفي duplex. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0061 | 8,425–8,426؛ القراءة عند 41,993–42,001؛ الكتابة عند 42,667–42,695 | data race على أعلام OpenSL drain / متوسطة إلى عالية | `isDrainingCapture` و`isDrainingPlayback` معرفان كـ `ma_bool32` عاديين في بنية الجهاز، ويكتب `ma_device_drain__opensl()` القيمتين من thread الذي يستدعي stop، بينما يقرأ callback الخاص بكل queue القيمة في thread داخلي مختلف ليقرر العودة دون إعادة enqueue. لا توجد atomic operation أو mutex/آلية مزامنة تحمي القراءة والكتابة. وثائق Android تذكر أن callbacks تعمل على internal threads وأن مشاركة المتغيرات مع callback تتطلب مزامنة non-blocking مناسبة. في C، القراءة والكتابة المتزامنتان غير المحميتين على نفس object تمثلان data race وسلوكاً غير معرّف. | حوّل flags إلى نوع atomic متوافق مع نمط المشروع أو استخدم آلية مزامنة non-blocking مناسبة للـ callback، وتأكد من ترتيب set-draining ثم فحص queue ثم clear-draining. أضف اختبار stress لتكرار start/stop مع callbacks متزامنة وTSAN حيثما أمكن. | السلوك موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0062 | 42,661–42,698؛ caller عند 42,712–42,725 | فشل GetState أثناء drain يتحول إلى نجاح زائف وفقد ضمان drain / متوسطة | إذا فشل `BufferQueue::GetState()` أثناء `ma_device_drain__opensl()`، يطبع الكود تحذيراً ويكسر الحلقة ثم يعيد `MA_SUCCESS` دون أن يثبت أن queue أصبحت فارغة. يستمر `ma_device_stop__opensl()` بعدها إلى SetState(STOPPED) ثم Clear؛ وقد تُفقد بيانات ما زالت queued بدلاً من drain. هذا يتعارض مع عقد `ma_device_stop()` العام الذي يطلب من backend drain أو pause قبل العودة كي لا تُفقد frames عند stop/resume. | أعد خطأً من drain عند فشل GetState، أو أعد نتيجة تشير إلى drain غير مكتمل وتعامل معها بسياسة واضحة قبل Clear. اختبر فشل GetState مع وجود queued buffers وتحقق من عدم إعلان stop ناجح مع إسقاط بيانات غير drained. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0063 | 42,743–42,761؛ تحميل المكتبة عند 42,817–42,893 | تسرب مرجع `libOpenSLES.so` في كل دورة context / متوسطة | في runtime-linking path تقوم `ma_context_init__opensl()` بتحميل `libOpenSLES.so` وتخزين handle في `pContext->opensl.libOpenSLES` (42,824–42,829)، لكن `ma_context_uninit__opensl()` يتجاهل `pContext` ويخفض global init counter ويدمر المحرك فقط عند وصوله للصفر؛ لا يستدعي `ma_dlclose()` على handle الخاص بكل context. لذلك لا يوازن كل context ناجح مرجع `ma_dlopen` الخاص به، ويمكن أن تتراكم مراجع المكتبة عند تكرار init/uninit. | أضف إدارة متوازنة للـ library handle لكل context بعد التأكد من عدم وجود objects/engine interfaces تستخدم المكتبة. لأن محرك OpenSL global مشترك، يجب تنسيق lifetime بحيث لا تُغلق المكتبة التي تعتمد عليها engine قبل تدميره؛ ثم اختبر عدة contexts متداخلة ودورات متتابعة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0064 | 42,029–42,035؛ 42,088–42,094 | فشل إعادة enqueue داخل OpenSL callback يوقف تدوير buffers بصمت / متوسطة | في capture/playback queue callbacks يتم استدعاء `Enqueue()` لإعادة استخدام buffer بعد معالجة البيانات. إذا فشل Enqueue، ترجع callback مباشرة دون تسجيل الخطأ أو إبلاغ backend/client أو محاولة recovery. مع عدم إضافة buffer بديل، سيقل عدد entries في queue وقد تصل إلى الصفر؛ عندها يتوقف ورود callbacks ويظل الجهاز في حالة started دون نقل صوت فعلي. وثائق Android تشرح أن callback يعالج buffer ثم يعيد enqueue وأن عدم توفير buffers كافية قد يؤدي إلى starvation أو توقف/إنهاء مسار المعالجة. | سجّل فشل Enqueue مع backend/device context، وابدأ مسار recovery/stop آمن خارج callback (مثل job/event thread) بدلاً من العودة بصمت. اختبر فشل enqueue بعد عدة دورات وتحقق من ظهور backend error أو recovery أو انتقال واضح إلى stopped/faulted. | السلوك موجود في upstream؛ callback المحلي expanded لكنه ما زال يتجاهل الفشل تشغيلياً؛ مفتوحة. |
| CR-ORIG-0065 | 42,675–42,690 | انتظار drain في OpenSL بلا timeout أو مسار إلغاء / منخفضة إلى متوسطة | `ma_device_drain__opensl()` يكرر `GetState()` ثم `ma_sleep(10)` إلى أن تصبح `state.count == 0`، بلا حد زمني أو فحص disconnect/teardown. إذا توقف HAL عن استكمال buffers أو لم يعد callback يحرر queue entries، سيبقى `ma_device_stop()` عالقاً داخل هذه الحلقة إلى أجل غير محدد. المسار الطبيعي يفرغ queue عبر callbacks، لكن لا توجد حماية من توقف التقدم. | أضف deadline/timeout مناسباً مع تسجيل واضح عند عدم اكتمال drain، ثم اتخذ fallback محدداً لإيقاف الـ object وتنظيف queue من دون تعليق غير محدود. اختبر callback لا يعود أو queue لا ينخفض count فيها وتأكد من أن stop ينتهي بخطأ مضبوط خلال حد زمني. | موروث من upstream 0.11.26؛ مفتوحة. |

**التغييرات المحلية التي بدت سليمة في نطاق المجموعة:**

- في `ma_device_init_streams__aaudio()` و`ma_device_reinit__aaudio()` أضيف حفظ `performanceProfile` وإعادة تمريره عند reroute؛ هذا يعالج فقد إعداد الأداء أثناء إعادة البناء، ولا يظهر أنه يسبب regression بحد ذاته.
- في OpenSL أضيفت حسابات checked لأحجام الفترة والـ buffer offsets، والتحقق من أحجام capture/playback قبل بدء أي جانب في `ma_device_start__opensl()`. هذا يمنع بدء capture ثم اكتشاف أن حساب حجم playback غير صالح؛ لكنه لا يحل فشل API الفعلي في `SetPlayState` أو فشل enqueue بعد بدء الجانب الأول.
- تم توسيع callbacks المحلية لحساب buffer sizes/offsets عبر helpers وإرجاع مبكر عند فشل الحساب؛ لا يظهر overflow مباشر في هذه helpers ضمن النطاق المفحوص. مع ذلك، فشل إعادة enqueue بعد callback ما زال صامتاً كما في CR-ORIG-0064.

**مراجع التحقق الفني:**

- [Android NDK — AAudio](https://developer.android.com/ndk/guides/audio/aaudio/aaudio): stream disconnect/error callback، ضرورة تنفيذ stop/close خارج callback، وعقد stream lifecycle.
- [Android NDK — AAudio header](https://android.googlesource.com/platform/frameworks/av/+/refs/heads/main/media/libaaudio/include/aaudio/AAudio.h): توقيع callback ودلالات error callback؛ لا توقف أو تغلق stream من callback.
- [Android NDK — OpenSL ES for Android](https://developer.android.com/ndk/guides/audio/opensl/opensl-for-android): قيود Android على OpenSL ES.
- [Android NDK — OpenSL Android extensions](https://developer.android.com/ndk/guides/audio/opensl/android-extensions): SimpleBufferQueue callbacks، إعادة enqueue، وسلوك `Clear()` بعد الانتقال إلى STOPPED.
- [Android NDK — OpenSL programming notes](https://developer.android.com/ndk/guides/audio/opensl/opensl-prog-notes): callbacks تعمل على internal threads ومتطلبات مزامنة الحالة المشتركة.

### 20.23.1 قرار مجموعة AAudio/OpenSL

اكتملت المراجعة الساكنة الأولية لمساري AAudio وOpenSL|ES فقط. أضيفت 14 ملاحظة جديدة (`CR-ORIG-0052..0065`). الملاحظات تتضمن قصور lifecycle/rollback في AAudio duplex، حدود حساب buffer capacity، تنسيق OpenSL ومعدلات العينات، أخطاء start/stop، تزامن drain، إدارة المكتبة، ومتابعة buffer queues. تمت مقارنة مواضع كثيرة بالـ upstream؛ غالبية المشكلات موجودة في المرجع أيضاً، مع بقاء بعض الوظائف المحلية الموسعة بحاجة إلى اختبارات Android فعلية. لا نعتبر هذا إغلاقاً للملف `miniaudio.h.orig`: decoders وResource Manager وبقية الأجزاء التي لم تصلها المراجعة ما زالت بحاجة إلى الفحص. لم تُشغّل اختبارات على Android ولم يتغير أي كود مصدر.



---

### 20.24 مجموعة Null backend وWeb Audio — المسارات غير المرتبطة بـ backend نظام تقليدي

تمت مراجعة Null backend بالكامل، ثم Web Audio من enumerating/device-info حتى ScriptProcessor وAudioWorklets وعمليات start/stop/uninit ومشاركة موارد JavaScript. قورنت دوال Null الأربع عشرة مع upstream 0.11.26: تطابقها حرفي، لكن هذا لا ينفي العيوب الموروثة. وفي Web Audio، الدالتان اللتان تحتويان تغييرات محلية هما ma_audio_worklet_processor_created__webaudio() وma_device_init__webaudio()؛ أضافتا checked-size calculations لحجم intermediary buffer، وهي إضافة سليمة في النطاق المفحوص. بقية السلوك الأساسي في هذه المجموعة موروث من upstream، مع بعض المخاطر التي تحتاج تحققاً تنفيذياً في المتصفح.

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0066 | 21,824–21,841؛ generic ma_device_init() عند 45,341–45,346 | تسرب موارد Null عند فشل التهيئة الجزئية / عالية | ينشئ ma_device_init__null() الحدث الأول ثم الثاني ثم semaphore ثم device thread، لكنه يرجع مباشرة عند فشل أي خطوة لاحقة دون rollback. فشل الحدث الثاني يترك الأول؛ فشل semaphore يترك الحدثين؛ وفشل إنشاء thread يترك الحدثين والـ semaphore. مسار التهيئة العامة عند فشل onDeviceInit لا يستدعي onDeviceUninit للـ backend غير المكتمل، ولذلك لا يوجد cleanup خارجي لهذه الموارد؛ وهو نفس قيد generic init المشار إليه في CR-ORIG-0052. | نفّذ cleanup عكسياً حسب آخر خطوة نجحت، واستخدم أعلام/مراحل تهيئة أو مسار فشل موحداً يمنع uninit لمورد لم يُنشأ. اختبر فشل كل واحدة من event/semaphore/thread creation مع عدّاد uninit وتحقق من عدم بقاء handles أو threads. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0067 | 21,847–21,864 | Null start/stop يبلّغان النجاح حتى عند فشل أمر الخيط / متوسطة إلى عالية | يستدعي ma_device_start__null() وma_device_stop__null() الدالة ma_device_do_operation__null() لكنهما يهملان قيمة ma_result، ثم يغيران isStarted ويعيدان MA_SUCCESS دائماً. إذا فشل انتظار semaphore أو إرسال event أو انتظار إكمال العملية، يمكن أن تصبح حالة backend started/stopped غير متوافقة مع timer/thread الفعلي، بينما الطبقة العامة تعتقد أن العملية نجحت. | أعد نتيجة ma_device_do_operation__null() إلى المستدعي، ولا تغيّر isStarted إلا بعد نجاح الأمر. اختبر فشل كل primitive من event/semaphore، وتحقق من أن الحالة العامة والداخلية لا تتباعدان. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0068 | 21,656–21,691 تقريباً | semaphore slot في Null قد يبقى محجوزاً بعد فشل إرسال event / عالية | بعد نجاح ma_semaphore_wait(operationSemaphore)، يكتب الكود رمز العملية ثم إذا فشل ma_event_signal(operationEvent) يرجع MA_ERROR مباشرةً دون استدعاء ma_semaphore_release(). عندها لا يستيقظ worker thread لمعالجة الأمر، ويبقى semaphore عند الصفر؛ أي start/stop/uninit لاحق ينتظر slot لن يتحرر. ma_device_uninit__null() يستدعي أيضاً أمر KILL ثم ينتظر thread، لذلك قد يتحول هذا المسار إلى تعليق دائم أثناء الإغلاق. | أطلق semaphore في مسار فشل signal قبل الرجوع، مع إبقاء رمز العملية وحالة worker متسقين. أضف fault injection يفشل ma_event_signal(operationEvent) بعد نجاح wait، ثم تحقق من أن العملية التالية وuninit لا تتوقفان إلى أجل غير محدد. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0069 | 21,596–21,650 تقريباً | Null worker يتجاهل أخطاء completion event وsemaphore release / متوسطة | في كل فرع من فروع START/SUSPEND/KILL/NONE يستدعي worker ma_event_signal(operationCompletionEvent) وma_semaphore_release(operationSemaphore) دون فحص النتيجة. إذا فشل signal، يبقى caller منتظراً في ma_event_wait(operationCompletionEvent) رغم انتهاء العمل؛ وإذا فشل release، لا يتوفر operation slot للعملية التالية. وهذا يجعل أخطاء المزامنة تتحول إلى hang بدلاً من إرجاع خطأ قابل للتشخيص. | افحص نتائج الإشارات والتحرير، وسجل فشل المزامنة مع حالة worker؛ صمم fallback لا يترك caller ينتظر event لن يصدر. اختبر فشل completion signal وsemaphore release في START وSUSPEND وKILL. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0070 | 43,365–43,383؛ ScriptProcessor عند 43,691–43,700 | Web Audio يعلن نجاح capture قبل انتهاء طلب الإذن / عالية | في Worklet path يبدأ getUserMedia() عملية Promise غير متزامنة، لكن getUserMediaResult يبدأ بالقيمة 0 ثم تعيد كتلة EM_ASM_INT هذه القيمة فوراً؛ لا يمكن لفرع then أو catch أن يغير النتيجة قبل انتهاء JavaScript stack الحالي. لذلك يرى C نجاحاً فورياً حتى لو رفض المستخدم الإذن لاحقاً أو لم يوجد microphone. وفي ScriptProcessor path، فرع catch يطبع رسالة فقط ولا يرسل الفشل إلى C أو يغيّر حالة الجهاز. النتيجة أن تهيئة capture/duplex قد تنجح ظاهرياً مع عدم وجود stream أو بيانات التقاط. | اجعل إكمال التهيئة مرتبطاً بنتيجة Promise الفعلية: أرسل success/failure من callback غير متزامن إلى حالة backend، ولا تعلن device ready قبل الحصول على MediaStream أو انتهاء المهلة/الرفض. اختبر السماح والرفض وغياب الجهاز وترك نافذة الإذن دون اختيار. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0071 | 43,370–43,374؛ cleanup عند 43,107–43,119؛ ScriptProcessor عند 43,123–43,145 | Web Audio لا يغلق capture MediaStream بصورة صريحة، وWorklet cleanup يفحص مسار property مختلفاً / متوسطة إلى عالية | في Worklet path يُحفظ المصدر في audioContext.streamNode، لكن uninit يبحث عن device.streamNode؛ بينما device.webaudio هو كائن AudioContext، فيفوت disconnect الصريح للمصدر. وفي ScriptProcessor path يتم disconnect لـ device.streamNode، لكن في المسارين لا يُحفظ MediaStream نفسه ولا تُستدعى getTracks().forEach(track => track.stop()). فصل AudioNode أو إغلاق AudioContext ليس بديلاً صريحاً عن إنهاء MediaStreamTrack؛ لذلك لا يضمن الكود تحرير microphone track في الوقت المتوقع، وقد تبقى حالة الالتقاط قائمة إلى أن يتحرر المصدر/المسار بآلية أخرى. | خزّن MediaStream في كائن device، وصحح Worklet cleanup إلى device.webaudio.streamNode، ثم افصل node واستدعِ stop() على كل track مملوك لهذا الجهاز قبل إسقاط المراجع. اختبر uninit ومراقبة MediaStreamTrack.readyState ومؤشر استخدام الميكروفون، مع عدم إيقاف tracks التي لا يملكها الجهاز. | السلوك موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0072 | 43,781–43,799 | إغلاق Web Audio context واحد يعطل unlock listeners لبقية contexts / متوسطة | ma_context_uninit__webaudio() يزيل document event listeners الخاصة بـ window.miniaudio.unlock قبل إنقاص referenceCount والتحقق مما إذا كان سيصل إلى الصفر. إذا كان هناك أكثر من context، فإن إغلاق أول context يزيل listeners بينما يبقى global object والـ contexts الأخرى فعالة؛ لن تُستدعى آلية unlock التي تعيد تشغيل contexts المتبقية بعد user gesture/autoplay restriction. | لا تزل listeners إلا عندما يصبح referenceCount صفراً، أو أدِر عدد تسجيلات listener مستقلاً عن عدد contexts. اختبر إنشاء contextين، تشغيلهما، إغلاق الأول، ثم تفاعل المستخدم؛ يجب أن يظل الثاني قادراً على تنفيذ unlock. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0073 | process callback عند 43,209–43,280؛ uninit عند 43,101–43,156 | احتمال use-after-free في Worklet عند teardown أثناء callback / متوسطة، تحتاج تحققاً تنفيذياً | Worklet callback يستخدم pDevice->webaudio.pIntermediaryBuffer أثناء interleave/deinterleave، بينما uninit يستدعي emscripten_destroy_web_audio_node() وemscripten_destroy_audio_context() ثم يحرر pIntermediaryBuffer مباشرةً. لا يوجد في المسار المحلي handshake أو انتظار يثبت أن callback الجاري انتهى قبل التحرير. كما أن الكود نفسه يعلّق أن teardown لا ينتظر جميع مستخدمي stack (43,541–43,544)، والـ AudioWorklet callbacks تعمل على audio-processing thread منفصل؛ هذا لا يثبت وحده أن buffer callback سيبقى جارياً بعد destroy، لكنه يجعل افتراض quiescence بحاجة إلى إثبات. إذا كانت destroy calls لا تنتظر callback الحالي، فقد يقرأ/يكتب callback ذاكرة محررة. | أضف إشارة quiescence/reference count للـ callbacks، وأوقف قبول callbacks ثم انتظر انتهاء الجاري قبل تحرير intermediary buffer أو بيانات الجهاز؛ أو استخدم آلية Emscripten موثقة تضمن ذلك. اختبر teardown متزامناً مع callback بطيء باستخدام instrumentation/ASan حيث تسمح بيئة Wasm. | خطر محتمل موروث من upstream 0.11.26؛ غير محسوم دون اختبار browser/SDK. |
| CR-ORIG-0074 | 43,757–43,778؛ ScriptProcessor handler عند 43,651–43,688 | ScriptProcessor stop لا ينتظر اكتمال suspend / متوسطة، تحتاج اختباراً | ma_device_stop__webaudio() يستدعي AudioContext.suspend() ثم يعيّن JavaScript state إلى stopped ويرسل notification ويعيد MA_SUCCESS فوراً دون انتظار Promise. في ScriptProcessor handler لا يوجد فحص لـ device.state قبل استدعاء _ma_device_process_pcm_frames_capture__webaudio أو playback؛ لذا إذا كان processing callback جارياً أو وصل قبل اكتمال suspend، لا توجد بوابة حالة تمنعه من لمس بيانات الجهاز/استدعاء client callback بعد رجوع stop. توثيق Web Audio يحدد أن Promise يحل عند اكتمال التعليق، وليس عند مجرد طلبه. | انتظر اكتمال suspend() قبل تأكيد stop، أو أضف gate ذري/مشتركاً في بداية onaudioprocess يمنع callback من معالجة البيانات بعد انتقال الجهاز إلى stopping. اختبر callback متزامناً مع stop وقِس عدم وصول onData بعد اكتمال stop. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0075 | 43,127–43,145 | ScriptProcessor uninit لا ينتظر تحرير موارد AudioContext / منخفضة إلى متوسطة | في ScriptProcessor path يستدعي uninit device.webaudio.close() ثم يمسح المراجع ويحرر intermediary buffer ويعيد MA_SUCCESS دون انتظار Promise الناتجة من close(). توثيق Web Audio يذكر أن Promise يحل عند تحرير الموارد التي تمنع إنشاء AudioContexts جديدة؛ لذلك قد يعود uninit قبل اكتمال تحرير موارد المتصفح، وقد تتداخل إعادة تهيئة فورية مع إغلاق context السابق. | أضف مساراً غير متزامن ينتظر اكتمال close قبل إكمال teardown/إتاحة إعادة التهيئة، أو ضع completion token يمكن لمالك الجهاز انتظاره. اختبر دورات init/uninit سريعة وراقب عدد AudioContexts والموارد المحجوزة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0076 | 43,515–43,546؛ struct عند 8,440؛ teardown عند 43,101–43,156 | Worklet stack يحتفظ بذاكرة دائمة مع كل تهيئة / قيد lifetime وتكلفة ذاكرة | يخصص Worklet path كتلة stack بحجم MA_AUDIO_WORKLETS_THREAD_STACK_SIZE=131072 بايت، ويمررها إلى emscripten_start_wasm_audio_worklet_thread_async(). الكود يتعمد عدم تحريرها بعد handoff حتى عند فشل التهيئة، ولا يخزن pointer في الحقل pStackBuffer الموجود في struct ولا يحرره في uninit. يذكر اختبار Emscripten الحالي أن تهيئة Wasm AudioWorklet scope لا يوجد لها shutdown/uninitialize وأنها تستدعى مرة واحدة خلال page lifetime؛ لذا الاحتفاظ قد يكون مطلوباً لعقد الـ API، لكنه يعني نمواً دائماً في الذاكرة مع كل device initialization/retry، ويستدعي حسم ما إذا كان يجب مشاركة scope/stack على مستوى الصفحة بدلاً من إعادة تهيئة واحدة لكل جهاز. | لا تحرر stack قبل ضمان توقف كل مستخدميه. لكن راجع عقد إصدار Emscripten المستهدف، وحدد ملكية scope واحدة/عمر الصفحة بوضوح؛ إن كان الدعم يسمح بتعدد contexts فاختبر تعدد الأجهزة ودورات init/uninit، وإلا امنع إعادة تهيئة scope بطريقة غير مدعومة أو شاركها. | السلوك موروث من upstream 0.11.26 ومقصود جزئياً كحماية lifetime؛ قيد مفتوح يحتاج اختبار Emscripten version. |

**التغييرات المحلية التي بدت سليمة في نطاق المجموعة:**

- دوال Null الأربع عشرة (thread/operation/read/write/init/start/stop/uninit/context) مطابقة حرفياً للنسخة المرجعية 0.11.26؛ لم يظهر regression محلي في هذا backend، لكن عيوب lifecycle أعلاه موروثة من المرجع.
- في ma_audio_worklet_processor_created__webaudio() أضيف ma_get_pcm_frame_range_size() مع التحقق من النتيجة قبل تخصيص intermediary buffer، بدلاً من حساب frames * channels * sizeof(float) مباشرةً كما في upstream. وجرى تطبيق النهج نفسه على ScriptProcessor path داخل ma_device_init__webaudio(). هذه إضافة دفاعية سليمة في حدود المسارات المفحوصة.
- الحقول المحلية الإضافية في Web Audio لا تثبت وحدها اكتمال cleanup؛ على وجه الخصوص pStackBuffer موجود في struct لكنه غير مستخدم لتوثيق الملكية أو الاسترجاع، والذاكرة تُحتفظ بها وفق تعليق lifetime.

**مراجع التحقق الفني:**

- [MDN — MediaDevices.getUserMedia()](https://developer.mozilla.org/en-US/docs/Web/API/MediaDevices/getUserMedia): يعيد Promise؛ رفض الإذن أو غياب device يرفض Promise ولا يظهر في القيمة المتزامنة قبل انتهائه.
- [MDN — MediaStreamTrack.stop()](https://developer.mozilla.org/en-US/docs/Web/API/MediaStreamTrack/stop): يوضح أن stop() ينهي track ويخبر المتصفح أن المصدر لم يعد مطلوباً من هذا المسار.
- [MDN — AudioContext.suspend()](https://developer.mozilla.org/en-US/docs/Web/API/AudioContext/suspend): يعيد Promise يحل عند اكتمال suspend.
- [MDN — AudioContext.close()](https://developer.mozilla.org/en-US/docs/Web/API/AudioContext/close): يعيد Promise يحل عند تحرير موارد AudioContext التي تمنع إنشاء contexts أخرى.
- [Emscripten — Wasm Audio Worklets API](https://emscripten.org/docs/api_reference/wasm_audio_worklets.html): callbacks تعمل على audio-processing thread منفصل، ولكل AudioContext thread واحد.
- [Emscripten test — audioworklet.c](https://github.com/emscripten-core/emscripten/blob/main/test/webaudio/audioworklet.c): تعليق المطور يذكر أن worklet scope لا يملك آلية shutdown/uninitialize وأن تهيئته في هذا المثال تكون مرة واحدة خلال page lifetime؛ يجب التحقق من ذلك على إصدار SDK الذي سيستخدمه المشروع.

### 20.24.1 قرار مجموعة Null وWeb Audio

اكتملت المراجعة الساكنة الأولية لمساري Null وWeb Audio. أضيفت 11 ملاحظة جديدة (CR-ORIG-0066..0076): أربع في Null، وسبع في Web Audio. تشمل النتائج تسرب التهيئة الجزئية، فشل المزامنة وإخفاء أخطائها، false-success في capture permission، قصور إغلاق MediaStream وunlock listeners، ومخاطر async teardown/lifetime في المتصفح. جميع ملاحظات المجموعة موروثة من upstream 0.11.26؛ أما الـ checked-size المحلي في Web Audio فبدا سليماً. لا نعتبر هذا إغلاقاً لملف miniaudio.h.orig: ما زالت decoders وResource Manager وبقية الأجزاء التي لم تصلها المراجعة بحاجة إلى الفحص. لم تُشغّل اختبارات Null أو Browser/Emscripten، ولم يتغير أي كود مصدر.



---

### 20.25 مجموعة Decoders — ma_decoder وWAV وFLAC وMP3 وVorbis

تمت مراجعة طبقة decoder العامة، وقراءة الإطارات والـ seek والتهيئة والإغلاق، وتحميل الملف كاملاً، ثم المقاطع ذات الصلة في WAV وFLAC وMP3 وstb_vorbis. قورنت الدوال المعدلة مع upstream 0.11.26، كما جرت مراجعة عقود القراءة والـ seek في data source ومراجع تنسيق FLAC وAPEv2 وstb_vorbis. ظهرت ثلاث ملاحظات موروثة من upstream؛ أما الإصلاحات المحلية في اختيار custom decoder وحساب أحجام decode-full، وتحويل PCM 24-bit، وبعض إصلاحات FLAC/MP3 فقد بدت صحيحة في النطاق المفحوص.

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0077 | 89,037–89,040؛ 89,202–89,204؛ الجمع عند 89,238–89,242، 89,547–89,550، 89,930، 90,280، 90,348–90,352 | تضييق تنبؤ FLAC ذي 64-bit إلى 32-bit قبل جمع residual / عالية | `ma_dr_flac__calculate_prediction_64_s32()` يراكم حاصل التنبؤ في `ma_int64 prediction`، لكنه يعيده كـ `ma_int32` عبر `return (ma_int32)(prediction >> shift)` قبل أن يضيف المستدعي residual. وتُظهر مسارات Rice المرجعية وscalar وSSE/NEON وunencoded أن الجمع النهائي يحصل بعد هذا التضييق في متغير/عنصر 32-bit. ينص RFC 9639 Appendix A.4 صراحةً على أن residuals مقيدة بنطاق signed 32-bit (مع استثناء أقل قيمة سالبة)، لكن **prediction نفسها غير مقيدة بهذا النطاق**، ولذلك يجب تنفيذ جمع كل residual مع prediction في signed integer واسع بما يكفي. إذا تجاوزت prediction مجال S32 ثم عوّضها residual إلى sample صالح ضمن bit depth، فإن cast المبكر يفقد البتات العليا قبل التعويض، ويمكن أن ينتج PCM خاطئاً من FLAC صحيح. التغيير المحلي الذي يستخدم unsigned 32-bit في الجمع يتجنب signed-overflow UB، لكنه لا يعالج فقدان البتات الناتج من return type. | اجعل مسار 64-bit يعيد prediction من نوع `ma_int64` (أو يكتبها إلى مخرج 64-bit)، واجمع residual معها في signed 64-bit، ثم تحقق من مجال sample النهائي وضيّقه بعد اكتمال الجمع فقط. لا تغيّر المسارات التي يثبت فيها `ma_dr_flac__use_64_bit_prediction()` أن S32 كافٍ. اختبر bitstreams صحيحة ذات 32-bit samples وLPC orders/precisions تجعل prediction خارج S32 مع residual يعيد sample إلى مجاله، وقارن الناتج بمرجع FLAC مستقل مع UBSan. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0078 | 5,885–5,886؛ 67,729–67,742؛ 67,637–67,640؛ 69,325–69,335 | Vorbis pull mode لا يدعم forward seek الذي يستخدم output pointer يساوي NULL / عالية | عقد `ma_data_source_read_pcm_frames()` يذكر أن `pFramesOut = NULL` يجب أن ينفذ forward seek بدلاً من تخزين العينات، وتستخدم `ma_decoder_read_pcm_frames()` هذا المسار فعلياً عندما يكون طلب القراءة لتجاوز الإطارات دون إخراج صوت (69,333–69,335). في Vorbis push mode يوجد فحص صريح لـ `pFramesOut != NULL` ويتجاوز نسخ العينات مع تحديث cursor (67,648–67,659). أما pull mode فيمرر `ma_offset_pcm_frames_ptr(pFramesOut,...)` مباشرةً إلى `stb_vorbis_get_samples_float_interleaved()` من دون فحص. عندما يكون `pFramesOut == NULL` و`frameCount > 0`، يستمر stb في نسخ العينات إلى `buffer`؛ تنفيذ الدالة يكتب عبر `*buffer++` ولا يقدم مسار discard لمؤشر null. لذلك قد يحدث null dereference بدلاً من تنفيذ forward seek في Vorbis file/memory (pull-mode) devices. | أضف مسار discard صريحاً في pull mode: اقرأ دفعات إلى scratch buffer محدود ثم تجاهلها مع تحديث cursor، أو استخدم آلية seek مدعومة من stb عند ضمان الدقة المطلوبة. لا تمرر NULL إلى `stb_vorbis_get_samples_float_interleaved()`. اختبر `ma_data_source_seek_pcm_frames()` وقراءة decoder بمؤشر output NULL على Vorbis file وmemory، مع مقارنة cursor والنتيجة بمسار read العادي. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0079 | 67,729–67,741 | Vorbis pull mode يحد عدد الإطارات بدلاً من عدد العينات قبل تحويله إلى int / متوسطة إلى عالية | يحد الكود `framesRemaining` إلى `INT_MAX` (67,733–67,735)، ثم يحسب وسيط stb بهذه الصيغة: `(int)framesRemaining * channels` (67,737). لكن توقيع `stb_vorbis_get_samples_float_interleaved()` يستقبل `int num_floats`، أي عدد العينات المتداخلة لا عدد frames. عندما يكون `channels > 1` ويتجاوز `framesRemaining * channels` قيمة `INT_MAX`، يحدث unsigned wrap أو تحويل خارج مجال `int` بحسب الأنواع/المنصة؛ وقد يصل إلى stb رقم سالب أو أصغر كثيراً. في تنفيذ stb يحسب `len = num_floats / channels`، وإذا أصبح سالباً/صفراً فلن يقرأ frames كما طلب backend؛ ثم يرى miniaudio `framesRead == 0` ويعلن `MA_AT_END` رغم أن الملف لم يصل إلى نهايته. يمكن بلوغ الحد بقراءة كبيرة متواصلة، ويصبح الحد الفعلي أقل كلما زاد عدد القنوات. | حدد أقصى عدد frames في كل استدعاء إلى `INT_MAX / channels` (بعد التحقق من أن channels غير صفري)، أو احسب عدد العينات في نوع أوسع وتحقق من حد `INT_MAX` قبل التحويل. اختبر على الأقل mono/stereo وقنوات متعددة مع requests حول `INT_MAX/channels)، باستخدام mock لـ stb أو طبقة اختبار تتحقق من قيمة `num_floats` دون تخصيص مخزن ضخم. | موروث من upstream 0.11.26؛ مفتوحة. |

**التغييرات المحلية التي بدت سليمة أو حسّنت السلوك مقارنةً بـ upstream:**

- في `ma_decoder_init__internal()` أصبح فشل اختيار backend مخصص لا يؤدي إلى إرجاع `MA_NO_BACKEND` عندما يكون custom decoder قد نجح بالفعل في تهيئة الصيغة الصريحة المطلوبة. وبالمثل، معالجة `ma_decoder_init_vfs()` ونسخة wide-path لم تعد ترفض نجاح custom decoder لمجرد أن `encodingFormat` محدد. كما أن مسار VFS المحلي يفحص حالة handle قبل close في مسار الفشل.
- helper المحلي `ma_decoder_get_full_decode_buffer_capacity()` يتحقق من حجم frame والضرب/التخصيص، و`ma_decoder__full_decode_and_uninit()` يفصل `MA_AT_END` كحالة اكتمال طبيعية عن الأخطاء الحقيقية، ويرفض counts غير الممكنة وينظف الذاكرة عند الفشل. لم يظهر خلل حسابي مباشر في هذين المسارين ضمن المراجعة.
- WAV: أضيف `ma_dr_wav__s24_to_s32()` لتوحيد استخراج signed 24-bit PCM مع مراعاة endianness المضيف، وأصبحت دوال s24→s16/f32/s32 تعتمد عليه. تتبع قراءة WAV يبدل sample bytes إلى endianness المضيف قبل التحويل؛ لم يظهر خلل في helper أو callers المفحوصة.
- FLAC: دوال قراءة 32-bit unaligned أصبحت تحول كل byte صراحةً إلى `ma_uint32` قبل shift، فتمنع signed-shift overflow في التجميع. كما أضيفت معالجة midpoint عندما تكون `pcmRangeLo == 0` في binary seek، وتغيرت جمعيات predictor/residual إلى unsigned 32-bit لتجنب signed-overflow UB في العمليات المعيارية. لكن هذا لا يعالج قصّ prediction ذي 64-bit المسجل في CR-ORIG-0077.
- MP3: مسار APEv2 المحلي يقرأ `tagSize` من الإزاحة الصحيحة 12–15، ويقرأ version/flags ويضيف 32 bytes فقط عند وجود header وفق flag؛ المرجع upstream في هذه النسخة يقرأ reserved bytes 24–27. كما يكرر فحص الوسوم الخلفية ويضيف Lyrics3v2، ويحسّن frame matching للتوقف عند ID3v1/null tail. كذلك local float→s16 يصفّر NaN، و`ma_dr_mp3dec_f32_to_s16()` يستخدم unaligned SIMD store مناسباً. هذه تغييرات محلية سليمة في المقاطع التي فُحصت، وليست عيوباً جديدة.
- تمت مقارنة دوال Vorbis الست عشرة المحلية بالوظائف المناظرة upstream؛ لم يظهر اختلاف محلي في هذه المجموعة، لذلك الملاحظتان المسجلتان تخصان السلوك الموروث.

**مراجع التحقق الفني:**

- [RFC 9639 — Appendix A.4, Residual](https://www.rfc-editor.org/rfc/rfc9639.html): يحدد نطاق residual signed 32-bit، وينص على أن prediction قد تتجاوز 32-bit وأن الجمع يجب أن يستخدم signed type واسعاً بما يكفي.
- [stb_vorbis.c — get_samples_float_interleaved](https://github.com/mendsley/stbvorbis/blob/master/stb_vorbis.c): توقيع الوسيط `int num_floats` وسلوك نسخ العينات إلى `buffer`.
- [Mutagen APEv2 specification](https://mutagen-specs.readthedocs.io/en/latest/apev2/apev2.html): layout للـ footer/header؛ size عند البايتات 12–15، flags عند 20–23، reserved عند 24–31، وحجم tag يشمل footer ولا يشمل header.

### 20.25.1 قرار مجموعة Decoders

اكتملت المراجعة الساكنة الأولية للمجموعة التي تشمل `ma_decoder` وWAV وFLAC وMP3 وstb_vorbis. أضيفت 3 ملاحظات جديدة (`CR-ORIG-0077..0079`)، وكلها موروثة من upstream 0.11.26: قصّ FLAC 64-bit prediction قبل جمع residual، وعدم دعم Vorbis pull mode لمؤشر output NULL رغم أن data source contract يستخدمه للـ forward seek، والخطأ في تحويل frame count إلى int sample count عند القنوات المتعددة. لم يظهر regression محلي جديد في هذه المجموعة؛ بعض تغييرات decoder/WAV/FLAC/MP3 المحلية حسّنت التحقق والتعامل مع الحدود، ومن ضمنها إصلاح APEv2 size offset في MP3. ما زال `miniaudio.h.orig` قيد الفحص، ولم تبدأ بعد مراجعة Resource Manager وبقية الأجزاء غير المغطاة. لم تُشغّل اختبارات WAV/FLAC/MP3/Vorbis ولم يتغير أي كود مصدر.


## 20.26 مجموعة Resource Manager — دورة الحياة والموارد والتحميل غير المتزامن والتدفقات

تمت مراجعة Resource Manager من تعريف البنى والتهيئة والإغلاق، وBST ومراجع العقد والتسجيل/إلغاء التسجيل، وتهيئة Data Buffer وConnector، والتحميل/فك الترميز على دفعات، ثم Data Stream ذي الصفحتين والـ map/unmap/seek، وصولاً إلى معالجات وظائف العاملين. قورنت المسارات الموروثة مع upstream mackron/miniaudio عند ref 0.11.26. ظهرت عيوب في فشل التخصيص والتهيئة الجزئية، وإدارة طابور الوظائف وترتيب التنفيذ، وإغلاق الموارد، وبعض أخطاء قراءة/seek. كما ظهرت إضافات محلية مفيدة لحساب أحجام الصفحات والـ offsets وانتظار تقاعد الوظائف؛ لم يظهر في تلك الإضافات التي فُحصت regression محلي مؤكد.

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0080 | 72,196–72,208 | فحص مؤشر خاطئ بعد تخصيص قائمة Custom Decoding Backends / عالية | ينسخ الإعداد أولاً إلى pResourceManager->config، ولذلك يبقى ppCustomDecodingBackendVTables في config مؤشراً إلى مصفوفة pConfig غير الفارغة. بعد ma_malloc عند 72,200، يفحص الكود هذا المؤشر القديم عند 72,201 بدلاً من فحص ppCustomDecodingBackendVTables المحلي الناتج عن التخصيص. في حالة فشل ma_malloc، يبقى شرط NULL خاطئاً، ثم ينفذ MA_COPY_MEMORY إلى المؤشر NULL عند 72,206؛ والنتيجة كتابة إلى عنوان غير صالح بدلاً من إرجاع MA_OUT_OF_MEMORY. | افحص المؤشر المحلي الناتج عن ma_malloc مباشرةً. عند NULL، نفّذ rollback موحداً لكل الموارد التي سبق تهيئتها ثم أعد MA_OUT_OF_MEMORY. اختبر بمخصّص مخصص يفشل تحديداً عند تخصيص مصفوفة الـ backend، مع ASan و/أو حارس ذاكرة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0081 | 72,228–72,235 | فشل إنشاء خيط لاحق لا ينظف خيوط العمل التي أُنشئت قبله / عالية | يبدأ إنشاء job threads بالتتابع. إذا نجح إنشاء خيط واحد أو أكثر ثم فشل إنشاء خيط لاحق، ينظف مسار الخطأ dataBufferBSTLock وjobQueue مباشرةً ويعيد الخطأ، من دون إرسال أمر إنهاء للخيوط السابقة أو انتظارها. الخيوط السابقة قد تكون محجوبة في ma_resource_manager_next_job() على semaphore تابع للطابور، أو قد تواصل لمس مدير الموارد؛ ثم يصبح الطابور والقفل غير صالحين تحتها. وقد يبقى خيط عامل حياً بعد أن اعتبر المستدعي تهيئة المدير فاشلة وحرر الذاكرة التي تحتويه؛ ويظهر هذا الخطر تحديداً في ma_engine_init() عند 80,400–80,404، إذ يحرر المحرك بنية Resource Manager فور فشل init من دون استدعاء uninit للنسخة التي لم تكتمل تهيئتها. | تتبع عدد الخيوط التي نجح إنشاؤها، وأوقفها/أيقظها وانتظرها جميعاً قبل تحرير القفل والطابور. ينبغي أن يعمل مسار rollback حتى عندما لا يمكن إدراج quit job في الطابور؛ يمكن استخدام stop flag مع wakeup موثوق أو آلية إيقاف مخصصة. اختبر فشل إنشاء الخيط الثاني أو الثالث بعد نجاح الأول، وتحقق من عدم وجود thread متبقٍ أو وصول إلى manager بعد رجوع init بالفشل. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0082 | 72,270–72,284 | إغلاق Resource Manager يتجاهل فشل إرسال quit job / عالية | ma_resource_manager_uninit() يستدعي ma_resource_manager_post_job_quit() عند 72,274 ولا يفحص النتيجة، ثم ينتظر كل jobThreads عند 72,282–72,284. ma_job_queue_post() يمكن أن يفشل عند امتلاء السعة وعدم وجود slot. إذا فشل إدراج quit، قد تكمل الخيوط المهام الموجودة ثم تعود إلى انتظار الطابور، بينما uninit ينتظرها بلا مهلة أو مسار بديل؛ ينتج deadlock أثناء الإغلاق. | لا تبدأ join قبل ضمان إيقاف العمال. افحص نتيجة الإرسال، وأعد المحاولة/انتظر مساحة أو استخدم آلية stop/wakeup لا تعتمد على slot عادي في طابور ممتلئ. اختبر queue capacity صغيرة مع طابور ممتلئ عند بدء uninit، وتحقق من انتهاء جميع العمال وعدم تسرب أي خيط. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0083 | 72,144–72,191؛ 72,221–72,225 | مسارات فشل init لا تتراجع عن كل الموارد التي تم تهيئتها / متوسطة | عندما لا يمرر العميل pLog، ينشئ ma_resource_manager_init() سجلاً داخلياً عبر ma_log_init() عند 72,144. بعد ذلك توجد عودات مباشرة عند إعداد flags غير صالح، أو فشل ma_job_queue_init(). هذه المسارات لا تستدعي ma_log_uninit(). وبعد تخصيص نسخة custom backend array، فإن فشل ma_mutex_init() عند 72,222 ينظف jobQueue فقط، ولا يحرر مصفوفة backends ولا السجل الداخلي. لذلك تترك حالات الفشل المبكرة موارد مزامنة/ذاكرة مهيأة من دون cleanup؛ كما أن فشل إنشاء thread يترك الموارد نفسها إضافة إلى مشكلة الخيوط في CR-ORIG-0081. | اجعل التهيئة ذات مراحل واضحة مع أعلام نجاح لكل مورد، واجعل كل فشل يذهب إلى rollback مركزي يعكس ترتيب التهيئة: العمال، القفل، مصفوفة backends، الطابور، ثم السجل الداخلي. لا تستدعِ ma_log_uninit() إذا كان السجل مقدماً من المستخدم. اختبر فشل كل مرحلة على حدة، وتحقق من توازن init/uninit للمخصّص والقفل والطابور والسجل. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0084 | تعريف helper عند 71,977–71,995؛ الاستدعاءات عند 72,957 و73,446 و74,209 و74,307 | تجاهل فشل تهيئة inline notification في عدة مسارات Resource Manager / متوسطة إلى عالية | ma_resource_manager_inline_notification_init() يعيد نتيجة ma_async_notification_event_init() عندما تكون threading مفعلة؛ وma_event_init() نفسه يمكن أن يعيد فشلاً من backend النظام. لكن مسارات WAIT_INIT في acquire/init، وتهيئة Data Stream المتزامنة، وتهيئة freeEvent في Data Stream uninit تستدعي helper من دون حفظ أو فحص النتيجة. بعد الفشل قد يجري signal أو wait على event لم تكتمل تهيئته، فينتج فشل مزامنة أو تعليق أو سلوك يعتمد على النظام. من اللافت أن data_buffer_uninit() عند 73,632 يفحص نتيجة helper بصورة صحيحة، ما يبين أن تجاهلها في المسارات الأخرى غير لازم. | افحص نتيجة كل استدعاء قبل نشر job أو اكتساب fences أو تغيير حالة المورد. عند الفشل، تراجع عن الحالة المؤقتة وأعد الخطأ، أو استخدم مسار polling صالحاً حيث تسمح سياسة threading. أضف مخصّص/طبقة event تجريبية تحاكي فشل event init وتتحقق من عدم تنفيذ wait/signal على كائن غير مهيأ. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0085 | 73,178–73,258؛ تجاهل النتيجة في 73,578–73,590 | فشل جدولة تحرير العقدة بعد إزالتها من BST يسرّب العقدة وبياناتها / متوسطة إلى عالية | عندما يصبح refCount صفراً، تزيل ma_resource_manager_data_buffer_node_unacquire() العقدة من شجرة الموارد داخل القفل عند 73,218–73,222. إذا كانت لا تزال MA_BUSY، تحددها MA_UNAVAILABLE وتحجز execution order ثم تحاول إدراج FREE_DATA_BUFFER_NODE job عند 73,258. إذا كان الطابور ممتلئاً وفشل post، تعيد الخطأ من دون إعادة العقدة إلى الشجرة أو تنفيذ free متزامن؛ وبذلك تصبح العقدة غير قابلة للوصول من الشجرة، ولا يحررها delete_all_data_buffer_nodes() لاحقاً. وعند تحرير Data Buffer، تتجاهل ma_resource_manager_data_buffer_uninit_internal() نتيجة unacquire وتعيد MA_SUCCESS، فتخفي التسرب عن المستدعي في ذلك المسار. | اجعل الإزالة والجدولة عملية قابلة للتراجع: احتفظ بالعقدة في قائمة pending-free أو أعد إدراجها/استرجع حالتها إذا فشل post، أو نفّذ تحريراً آمناً بانتظار تقاعد الوظائف. ولا تتجاهل نتيجة node_unacquire في uninit_internal. اختبر queue saturation عند آخر unreference لعقدة busy، وتحقق من تحرير backing data والعقدة وعدم فقد مرجعها من كل قوائم الإدارة. | المسار الأساسي موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0086 | 73,594–73,650؛ حجز الأمر عند 73,638 وإرساله عند 73,643؛ معالج FREE_DATA_BUFFER عند 75,505–75,530 | فشل جدولة تحرير Data Buffer يترك فجوة دائمة في execution order / عالية | في فرع Data Buffer غير المكتمل التحميل، يغير uninit حالة المورد إلى MA_UNAVAILABLE، ثم يحجز order عبر ma_resource_manager_data_buffer_next_execution_order() عند 73,638 قبل post. إذا فشل post، ينظف notification ويرجع الخطأ عند 73,643، لكنه لا يعيد executionCounter ولا يعيد الكائن إلى حالة قابلة للتحرير. إذا حاول المستدعي uninit مرة أخرى، سيحصل job الجديد على order تالٍ للفجوة؛ ومعالج FREE_DATA_BUFFER لا ينفذ إلا عندما يساوي job.order قيمة executionPointer، وإلا يعيد إدراج job. لذلك لا يمكن للطلب الجديد تجاوز الأمر المفقود، ويظل الكائن غير محرر. | يجب ألا يُحجز order نهائياً قبل ضمان قبول job، أو يجب إرجاع counter/state عند فشل الإدراج بصورة متزامنة وآمنة. الأفضل توفير enqueue transaction يحجز slot ثم يثبت order، أو يعيد order المحجوز وحالة المورد عند الفشل. اختبر فشل post ثم retry وتحقق من أن job الثاني يحرر connector والعقدة دون إعادة تدوير بلا نهاية. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0087 | 74,291–74,319 | Data Stream uninit يتجاهل فشل تهيئة حدث التحرير وفشل إدراج مهمة التحرير / عالية | ma_resource_manager_data_stream_uninit() يضع stream في MA_UNAVAILABLE، ثم يتجاهل نتيجة inline_notification_init() عند 74,307 ويتجاهل نتيجة ma_resource_manager_post_job() عند 74,314، ثم ينتظر freeEvent بلا شرط عند 74,317 ويعيد MA_SUCCESS. إذا فشل post بسبب امتلاء الطابور، لن تصل إشارة إكمال: في وضع threading قد ينتظر المستدعي إلى الأبد، وفي وضع self-managed polling قد ينتهي wait عند عدم وجود jobs ثم ترجع الدالة نجاحاً رغم عدم تنفيذ التحرير، ما يترك موارد stream والـ decoder/page buffer غير محررة. كما أن حجز execution order قبل post يزيد تعقيد إعادة المحاولة. | افحص نتيجة تهيئة الحدث ونتيجة post، ولا تنتظر إلا بعد ضمان جدولة المهمة. عند فشل post أعد الكائن إلى حالة قابلة لإعادة المحاولة أو استرجع order، وأعد الخطأ للمستدعي. اختبر queue-full في وضع worker threads وفي وضع self-managed/no-threading، وتحقق من عدم deadlock ومن تحرير decoder وpage buffer فعلياً. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0088 | 74,372–74,405؛ تحميل stream عند 75,583–75,659؛ page job عند 75,707–75,728 | أخطاء قراءة Decoder في صفحات Data Stream تُخفى باعتبارها نهاية الملف / متوسطة إلى عالية | ma_resource_manager_data_stream_fill_page() يخزن نتيجة ma_data_source_read_pcm_frames() في result، لكنه لا يعيدها ولا يتعامل مع أخطاء القراءة؛ يعلّم decoder كأنه عند EOF إذا كانت framesRead أقل من pageSize، ثم ينشر الصفحة كصالحة. في مسار التهيئة، يستدعي load_data_stream() fill_pages() ثم يفرض result = MA_SUCCESS حتى لو فشلت القراءة داخل إحدى الصفحتين. وفي page jobs اللاحقة لا يمكن تمرير خطأ القراءة لأن fill_page ترجع void. بذلك يمكن أن يتحول تلف/خطأ VFS أو Decoder مع قراءة جزئية أو صفرية إلى stream يبدو ناجح التهيئة ثم ينتهي صوتياً مبكراً بدلاً من إبلاغ العميل بالخطأ. | اجعل fill_page تعيد ma_result، وافصل MA_AT_END عن أي فشل آخر، واحفظ حالة error مستقلة لكل صفحة أو حوّل stream result إلى الخطأ بعد ضمان عدم وجود قارئ متزامن. مرر الخطأ من initial load ومن page jobs إلى حالة Data Stream والإشعارات. اختبر Decoder وهمياً يعيد MA_IO_ERROR وMA_INVALID_FILE مع صفر frames ومع قراءة جزئية، وتحقق من عدم تحويلها إلى EOF ناجح. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0089 | 75,638؛ 75,764–75,770؛ توقيع ma_decoder_seek_to_pcm_frame عند 69,471 | تجاهل نتيجة seek الداخلي للـ Decoder في Stream initialization والـ seek jobs / متوسطة إلى عالية | ma_decoder_seek_to_pcm_frame() يعيد ma_result، لكن load_data_stream() يستدعيه عند 75,638 من دون حفظ النتيجة، ثم يملأ الصفحات ويضبط result إلى MA_SUCCESS. ويكرر seek_data_stream() الخطأ نفسه عند 75,764، ثم يملأ الصفحات وينقص seekCounter كما لو أن الانتقال نجح. إذا رفض backend عملية seek أو فشلت بسبب وسيط/حالة decoder، فستقرأ الصفحات من موضع decoder السابق بينما absoluteCursor والموضع المنطقي للـ stream يمثلان target الجديد؛ كما يختفي خطأ العملية عن المستدعي. | افحص نتيجة seek قبل ملء الصفحات. في initial load، حوّل الفشل إلى نتيجة التهيئة وأغلق decoder بصورة متسقة. وفي seek runtime، أبلغ الخطأ وأزل حالة seeking أو أعد الحالة السابقة بطريقة ذرية، ولا تعلن اكتمال seek قبل نجاحه. اختبر decoder backend يعيد خطأ seek متعمداً في البداية وأثناء التشغيل، وتحقق من cursor والصفحات والنتيجة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0090 | 74,483–74,529؛ انتقال الصفحة وحجز order عند 74,505–74,529 | Data Stream unmap يغيّر حالة الصفحة قبل ضمان إدراج مهمة إعادة تعبئتها / عالية | عند عبور حد الصفحة، يزيد unmap absolute cursor، ويحجز execution order، ويعلّم الصفحة الحالية invalid، ثم يغير relativeCursor وcurrentPageIndex قبل استدعاء post_job عند 74,529. إذا فشل post بسبب امتلاء الطابور، لا توجد مهمة تعيد تعبئة الصفحة ولا تراجع عن invalidation أو cursor أو order. قد يتمكن القارئ من استهلاك الصفحة التالية المخزنة مسبقاً، لكن عند الرجوع إلى الصفحة التي لم تُملأ سيجدها invalid، كما ستُحجز الأوامر اللاحقة بعد فجوة فلا تتقاعد؛ والنتيجة توقف stream أو بقاءه في MA_BUSY. | نفّذ rollover والـ enqueue بصورة transaction: لا تنشر page invalid ولا تحرك المؤشر إلا بعد ضمان قبول job، أو استرجع جميع الحقول والـ order إذا فشل post. اختبر queue-full بالتزامن مع page boundary، ثم تحقق من بقاء القراءة قابلة للاستمرار وعدم وجود execution-order gap. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0091 | 74,608–74,661؛ رفع seekCounter عند 74,634 وحجز order/post عند 74,657–74,661 | فشل جدولة Stream seek يترك seekCounter عالقاً والصفحات غير صالحة / عالية | seek_to_pcm_frame() يرفع seekCounter، ويغيّر absoluteCursor، ويصفّر cursor المحلي، ويبطل الصفحتين ويزيل علامة EOF قبل إرسال SEEK_DATA_STREAM job. إذا فشل post، يعيد الخطأ فقط؛ لا يخفض seekCounter ولا يعيد page state أو executionCounter. subsequent map/read يرى seekCounter أكبر من صفر ويعيد MA_BUSY، كما أن seek لاحقاً يحصل على order تالٍ للفجوة ولن ينفذ قبل الأمر المفقود. يصبح stream عملياً عالقاً إلى أن يتم teardown، الذي قد يتأثر بدوره بمشكلات enqueue في CR-ORIG-0087. | حضّر الطلب ثم أرسل job قبل commit حالة seek، أو استرجع seekCounter والصفحات والـ absolute cursor والـ execution order عند فشل الإدراج. اختبر queue-full أثناء seek ثم أفرغ الطابور وأعد المحاولة، وتحقق من إمكانية الاستمرار والقراءة من الموضع المتوقع. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0092 | معالجات الوظائف عند 75,108 و75,277 و75,310 و75,388 و75,493 و75,583 و75,665 و75,707 و75,737؛ حلقة العامل عند 72,064–72,088 | إعادة إدراج jobs التي وصلت بترتيب مبكر لا تتعامل مع فشل إعادة الإدراج / عالية | عدة معالجات تتحقق من أن pJob->order يساوي executionPointer؛ وإذا لم يساوِه، تعيد post للوظيفة نفسها وتعيد نتيجة post مباشرة. في إعداد متعدد العمال يمكن أن يسحب عامل وظيفة ذات order لاحق بينما لا يزال العامل السابق ينفذ الأمر الأقدم، فيلزم إعادة الإدراج. إذا امتلأ الطابور في تلك اللحظة وفشل post، تسقط الوظيفة المحجوز لها executionCounter order بالفعل، ولا يتقدم executionPointer. كما أن ma_resource_manager_job_thread() يستدعي ma_job_process() ولا يفحص نتيجة الفشل، فلا توجد إعادة محاولة أو آلية إنقاذ. ستبقى أوامر لاحقة تعاد إلى الطابور بانتظار execution order مفقود، ما قد يسبب دوراناً مستمراً أو تعليق المورد. | لا تعتمد على إعادة إدراج الوظيفة في طابور محدود السعة من دون ضمان slot. يمكن الاحتفاظ بالوظائف غير الجاهزة في قائمة deferred per-object، أو استخدام ترتيب جدولة يمنع سحبها مبكراً، أو بناء enqueue/requeue مع rollback وإبلاغ يمكن استعادته. اختبر عدة job threads، مع إجبار job متأخر على الوصول مبكراً، وملء الطابور وقت إعادة الإدراج، ثم تحقق من تقدم executionPointer لكل الأوامر. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0093 | حقل المفتاح في بنية العقدة عند 10,848؛ مقارنة المفتاح في insert_point عند 71,617–71,654؛ طلب المرجع عند 73,021–73,055 | هوية المورد تعتمد على hash من 32-bit بلا مقارنة الاسم الأصلي / متوسطة | العقدة تحتفظ hashedName32 فقط باعتباره المفتاح، وBST يعدّ أي hashedName32 مطابق عقدة موجودة. acquire عند نتيجة MA_ALREADY_EXISTS يزيد refCount ويعيد العقدة الحالية دون مقارنة مسار الملف/الاسم الذي طلبه المستدعي بالاسم الذي سبق تسجيله. لذلك إذا تصادم اسمان مختلفان في ma_hash_string_32 أو ma_hash_string_w_32 فسوف يعاملان الموردين على أنهما المورد نفسه، ويمكن أن يحصل الطلب الثاني على صوت الملف الأول بدلاً من محتوى اسمه. لا توجد داخل العقدة سلسلة أصلية أو آلية bucket للتحقق من التصادم. | استخدم hash لتحديد bucket فقط، ثم قارن مفتاحاً كاملاً canonicalized/path أو احتفظ بقائمة تصادمات لكل hash. يمكن أيضاً توسيع hash لتقليل الاحتمال لكنه لا يغني عن التحقق من التطابق. اختبر زوج أسماء معروفاً بتصادم 32-bit وتأكد من تسجيلهما وقراءتهما كموردين مستقلين. | موروث من upstream 0.11.26؛ قيد التصميم/مفتوحة. |

**التحسينات المحلية التي بدت سليمة في النطاق المفحوص:**

- تمت إضافة ma_resource_manager_data_stream_get_page_buffer_size() بحسابات checked multiplication، والتحقق من أن page frame count يناسب uint32 وأن الحجم الكلي يناسب size_t. كما أن ma_resource_manager_data_stream_get_page_offset_in_bytes() يوسّع حساب الإزاحة ويتحقق من الحدود قبل إرجاعها. هذان التعديلان يعالجان overflow/truncation في الحساب الأصلي، ولم يظهر خلل في callers المفحوصة.
- helper ma_resource_manager_data_stream_init_page_buffer() يتحقق من هندسة الصفحات وحجم allocation، ولا ينشر isDecoderInitialized إلا بعد نجاح التخصيص. ومسارا ma_resource_manager_data_stream_get_decoder_length() وma_resource_manager__get_decoder_length_or_cleanup() ينظفان decoder عند فشل استعلام length.
- مسار decoded Data Buffer المحلي يضيف حساباً آمناً لحجم المخزن، ويتحقق من حدود frames/offsets وframesRead، ويعالج القراءة الجزئية في paged decode، ويحرر page إذا فشل إلحاقها. لم يظهر خطأ محلي مباشر في هذه الفحوص ضمن النطاق.
- تمت إضافة ma_resource_manager_data_buffer_node_post_page_job() حتى يتحقق من بقاء العقدة MA_BUSY قبل جدولة الصفحة التالية، ويرجع executionCounter إذا فشل إدراج page job. كما أضيف قفل BST حول جدولة الصفحة لتجنب سباق نشر وظيفة لاحقة بعد بدء تحرير العقدة.
- تمت إضافة انتظار لتساوي executionPointer وexecutionCounter قبل تحرير العقدة غير المشغولة، وبعد تحرير Data Buffer في بعض المسارات؛ هذا يعالج وصولاً متأخراً إلى العقدة/المخزن من ذيل job انتهى من نشر MA_SUCCESS لكنه لم يتقاعد بعد.
- عند فشل تهيئة decoded supply، يستدعي مسار acquire المحلي node_free() لتحرير backing data إن كانت قد أنشئت، بدلاً من تحرير struct العقدة وحده. هذا تنظيف محلي مفيد.
- التحسينات أعلاه لا تعالج فقدان الوظائف عند فشل post في مسارات أخرى، ولا أخطاء القراءة/seek التي لا تمرر نتائجها إلى Data Stream.

**قرار المجموعة وحدودها:** اكتملت المراجعة الساكنة الأولية لمسارات Resource Manager الأساسية في هذا النطاق؛ أضيفت 14 ملاحظة جديدة (CR-ORIG-0080..0093). جميع العيوب المسجلة موروثة من upstream 0.11.26، بينما التغييرات المحلية الخاصة بالـ checked-size/page calculations وبعض عمليات cleanup/order ظهرت سليمة ضمن الجزء المفحوص. لم تُشغّل اختبارات أو بناء أو محاكاة queue-full/thread-failure؛ يلزم التحقق الديناميكي لاحقاً، خصوصاً سيناريوهات نفاد سعة الطابور وتعدد العمال وفشل event/decoder. لا يعني ذلك اكتمال الملف miniaudio.h.orig بأكمله؛ ما زالت مناطق أخرى خارجه بحاجة إلى المراجعة.

## 20.27 مجموعة Node Graph — الاتصالات ودورة حياة العقد والعقد القياسية

تمت مراجعة مجموعة Node Graph من stack والـ checked-size helpers، وتهيئة الرسم البياني وقراءة الإطارات والساعة العامة، ثم قوائم Input/Output Bus وآليات attach/detach والتزامن، وتخطيط ذاكرة العقد وتهيئتها وإغلاقها، وإدارة حالة العقدة وتوقيتها، ثم Data Source/Splitter والعقد القياسية للمرشحات والتأخير. قورنت الوظائف المعدلة مع upstream mackron/miniaudio عند ref 0.11.26؛ كما تتبعنا مسار القراءة المتكرر بين العقد للتحقق من سلامة topology ودورة حياة الاتصالات.

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0094 | ma_node_input_bus_attach() عند 76,568–76,627، وبالأخص 76,575–76,580؛ ma_node_attach_output_bus() عند 77,396–77,420؛ توثيق النقل عند 2,141–2,144 | نقل Output Bus إلى اتصال آخر يفصلها من قائمة الحافلة الجديدة بدلاً من القديمة / عالية | عقد API يوثق صراحة أن استدعاء ma_node_attach_output_bus() مرة أخرى لنقل output bus من اتصال إلى آخر يكفي، ولا يتطلب detach يدوياً. الدالة العامة تمرر إلى ma_node_input_bus_attach() الحافلة الجديدة (pOtherNodeBase->pInputBuses[otherNodeInputBusIndex]). داخل attach، يقرأ التنفيذ pOutputBus->pInputNode عند 76,575، لكنه لا يستخرج input bus القديم ولا يستخدم inputNodeInputBusIndex المخزن في output bus؛ وعند 76,579 يستدعي detach helper باستخدام pInputBus الجديد. بينما pOutputBus->pPrev/pNext لا تزال تشير إلى قائمة الحافلة القديمة. بذلك تُعدّل روابط القائمة القديمة تحت قفل الحافلة الجديدة، ويُنتظر nextCounter للحافلة الجديدة لا القديمة. قد يعود detach قبل انتهاء مرحلة اختيار/قراءة الحافلة القديمة على خيط الصوت، كما يمكن أن تتداخل عملية attach/detach أخرى على القائمة القديمة بلا قفلها الصحيح. النتيجة اتصال شجري غير متسق أو سباق عمر/مراجع قد يسمح باستخدام اتصال قديم بعد اعتقاد المستدعي أنه فُصل بأمان. | استخرج pOldInputNode كـ ma_node*، ثم احصل على base الخاص به وعلى input bus السابق باستخدام pOutputBus->inputNodeInputBusIndex، ونفّذ detach تحت قفل الحافلة القديمة وانتظر عدادها ومرجع output bus قبل تثبيت الاتصال الجديد. حافظ على ترتيب الأقفال لتجنب deadlock. اختبر النقل المباشر بين عقدتين مختلفتين وبين حافلتين مختلفتين للعقدة نفسها، مع خيط قراءة متزامن وتكرار attach/detach والتحقق من سلامة القوائم وعدم بقاء مراجع للحافلة القديمة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0095 | Biquad 78,255–78,267؛ LPF 78,347–78,359؛ HPF 78,441–78,453؛ BPF 78,536–78,548؛ Notch 78,630–78,642؛ Peak 78,724–78,736؛ Low Shelf 78,819–78,831؛ High Shelf 78,913–78,925؛ مثال rollback الصحيح في Delay 79,007–79,010 | فشل إنشاء قاعدة Node بعد تهيئة مرشح DSP يسرّب heap المرشح / متوسطة إلى عالية | في كل واحد من المرشحات الثمانية، تنجح دالة DSP الخاصة (ma_biquad_init، ma_lpf_init، ma_hpf_init، ma_bpf_init، ma_notch2_init، ma_peak2_init، ma_loshelf2_init، ma_hishelf2_init) أولاً، ثم تُستدعى ma_node_init(). إذا فشل إنشاء قاعدة العقدة، تعيد الدالة الخطأ فوراً ولا تستدعي *_uninit() للمرشح الذي تم تهيئته. دوال *_init() هذه تملك/تخصص heap داخلياً وتضبط ملكيته، كما أن دوال *_node_uninit() المقابلة تستدعي ma_node_uninit() ثم *_uninit() لتحريره. لذلك يفقد المستدعي وسيلة الوصول إلى المرشح المخصص بعد فشل init، فيبقى تسرب الذاكرة كلما فشل تخصيص heap قاعدة العقدة أو تحقق فشل متأخر فيها. عقدة Delay في المقابل تنفذ ma_delay_uninit() عند فشل ma_node_init() وتعرض نمط rollback الصحيح. | أضف rollback لكل المرشحات: عند فشل ma_node_init() استدعِ *_uninit() على DSP object الذي نجح تهيئته، ثم أعد الخطأ الأصلي. تجنب استدعاء ma_node_uninit() قبل نجاح base node init. اختبر تخصيص DSP بنجاح ثم إجبار التخصيص اللاحق الخاص بـ node على الفشل، وتحقق من أن allocator يسجل تحرير heap الأول لكل نوع من المرشحات. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0096 | ma_node_attach_output_bus() عند 77,396–77,420؛ الاستدعاء العودي من ma_node_input_bus_read_pcm_frames() عند 76,743 و76,762 إلى ma_node_read_pcm_frames()؛ العودة إلى input bus عند 77,730 و77,818؛ تعليم has_read بعد المعالجة قرب 77,960 | السماح بإنشاء دورة في graph رغم أن مسار المعالجة recursive ولا يملك حماية من إعادة الدخول / عالية | يمنع attach الاتصال الذاتي المباشر فقط (pNodeBase == pOtherNodeBase عند 77,405–77,407)، لكنه لا يتحقق مما إذا كانت العقدة المستقبلة تصل بالفعل إلى العقدة المرسلة عبر سلسلة اتصالات موجودة. أثناء المعالجة، ma_node_input_bus_read_pcm_frames() يستدعي ma_node_read_pcm_frames() لكل output bus متصل؛ وقراءة عقدة أخرى تعود إلى قراءة input buses الخاصة بها، فتتكرر السلسلة. إذا أنشأ التطبيق دورة مثل A→B ثم B→A، مع وجود مسار من أحد مخرجات الدورة إلى endpoint (باستخدام عقدة متعددة المخارج مثلاً)، فإن قراءة A تستدعي B ثم B تعيد استدعاء A قبل أن يُعلّم output bus الجاري كـ has_read بعد اكتمال المعالجة. لا توجد visited set أو cycle guard أو حد عمق في مسار القراءة، ولذلك يمكن أن يستمر الاستدعاء العودي حتى استنفاد stack أو انهيار العملية. لا تظهر في توثيقات Node Graph قاعدة معلنة تقول إن المستخدم مسؤول عن منع الدورات. | إما ارفض أي اتصال يُنشئ cycle عبر فحص reachability من العقدة الجديدة إلى مصدر الاتصال قبل commit، أو نفّذ معالجة feedback architecture صريحة ذات buffer/tick semantics قبل السماح بالدورات. لا يكفي وجود Delay node عادي لأن pull-recursion ما زال يدخل إلى input bus قبل معالجة عقدة التأخير. اختبر دورة ثنائية وثلاثية، ودورة تمر عبر Delay node، وتحقق من إرجاع MA_INVALID_OPERATION قبل تعديل أي linked list، أو من السلوك المحدد إذا طُوّر دعم feedback فعلي. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0097 | ma_node_config.initialState وتعريفه عند 11,1xx؛ تخزينه في ma_node_init_preallocated() عند 77,1xx؛ ma_node_set_state() عند 77,454–77,466؛ المقارنة في ma_node_get_state_by_time_range() عند 77,509–77,539؛ مقارنة التحقق في ma_node_set_state_time() عند 77,479–77,489 | قبول enum غير صالح لحالة العقدة والإبلاغ عن نجاحه / منخفضة إلى متوسطة | ma_node_set_state() يتحقق من pNode لكنه يكتب قيمة state مباشرةً إلى atomic state ويعيد MA_SUCCESS لأي قيمة enum، ولا يرفض ما عدا ma_node_state_started وma_node_state_stopped. كذلك ma_node_init_preallocated() ينسخ pConfig->initialState بلا تحقق. لاحقاً ma_node_get_state_by_time_range() يعامل كل حالة ليست ma_node_state_stopped على أنها started، فتتحول قيمة enum غير صالحة إلى سلوك تشغيل فعلي بدلاً من رفض الإعداد. ويظهر التناقض داخل الواجهة نفسها لأن ma_node_set_state_time() يتحقق صراحةً من قيمتي started/stopped قبل استخدامها. | أضف فحصاً موحداً لقيمة الحالة في ma_node_set_state() وقبل حفظ initialState أثناء التهيئة، وأعد MA_INVALID_ARGS عند أي قيمة أخرى. اختبر كل القيم الصحيحة، والقيم خارج المجال عبر cast، والقيمة غير الصالحة في config، وتحقق من أن graph لا يشغّل callback في حالة غير معرفة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0098 | ma_data_source_node_uninit() عند 78,087–78,090؛ ma_biquad_node_reinit() عند 78,273–78,280؛ مقارنة بالحراس في LPF عند 78,365–78,373 وباقي filter reinit/uninit | غياب null guard في غلافين عامين يسبب dereference بدلاً من سلوك invalid/null الآمن / منخفضة | ma_data_source_node_uninit() يكوّن &pDataSourceNode->base مباشرة من دون فحص pDataSourceNode، رغم أن ma_node_uninit() الذي يستدعيه يقبل null ويعود بأمان، وأن أغلفة العقد الأخرى تحمي المؤشر قبل الوصول إلى الأعضاء. كذلك ma_biquad_node_reinit() يعتمد على MA_ASSERT(pNode != NULL) ثم يمرر &pLPFNode->biquad إلى ma_biquad_reinit()؛ في build لا يحتوي asserts، يكون pNode == NULL dereference/undefined behavior قبل أن يصل التحقق الداخلي الذي يرفض null. بقية أغلفة lpf/hpf/bpf/notch/peak/shelf تعيد MA_INVALID_ARGS عند null في reinit. | أضف if (pDataSourceNode == NULL) return; قبل أخذ عنوان base، وif (pNode == NULL) return MA_INVALID_ARGS; في Biquad reinit. اختبر الاستدعاء بمؤشر null في Debug وRelease، وتحقق من عدم وقوع crash أو UB. | موروث من upstream 0.11.26؛ مفتوحة. |

**التغييرات المحلية التي بدت سليمة في هذه المجموعة:**

- ma_node_graph_size_add_checked() وma_node_graph_size_align_checked() يتحققان من overflow ومن شرط أن يكون alignment قوة للعدد 2. وتستخدمهما حسابات الـ stack والـ node heap layout في المواضع المعدلة.
- ma_stack_get_allocation_size() وma_stack_init() يمنعان overflow في حجم allocation. وma_stack_alloc() يحسب المساحة المتبقية بعد التحقق من offset/header/aligned payload؛ كما تمنع ma_stack_free() طرح حجم غير متسق من offset. لم يظهر خطأ حسابي في الاستخدامات المفحوصة.
- ma_node_graph_init() يرفض config/null والقنوات خارج 1–255، ويتحقق من حجم processing cache والـ premix stack قبل التهيئة، ويحرر endpoint/base/cache عند فشل التهيئة اللاحقة.
- ma_node_graph_read_pcm_frames() يحسب أحجام copy/move وإزاحة العينات باستخدام ma_get_array_size_in_bytes() قبل عمليات الذاكرة؛ لم يظهر overflow في عمليات cache المحلية.
- ma_node_translate_bus_counts() يتحقق من وجود vtable/callback، وتوافق أعداد الحافلات مع vtable، والحد الأعلى وعدد القنوات لكل bus، وقواعد passthrough. ma_node_get_heap_layout() يستخدم حسابات checked لكل مخازن bus وcache.
- ma_node_read_pcm_frames() يحصر القراءة بحيث لا تتجاوز UINT64_MAX في الساعة العامة أو المحلية، ويستخدم ma_node_advance_local_time_saturating() لتجنب التفاف local clock. لم يظهر خلل محلي في هذه الحماية.
- ma_delay_node_init() ينظف DSP delay عند فشل تهيئة قاعدة node؛ هذا هو نمط rollback الذي ينبغي توحيده في بقية عقد المرشحات.

**حدود المجموعة:** تشمل هذه المرحلة Node Graph والعقد القياسية وتنتهي عند #endif MA_NO_NODE_GRAPH قرب السطر 79,080. يبدأ قسم Engine المنفصل بعد ذلك؛ لم تُضمّن نتائجه في الملاحظات أعلاه حتى لا تختلط مجموعتا المراجعة. اكتملت المراجعة الساكنة الأولية لهذه المجموعة؛ أضيفت 5 ملاحظات جديدة (CR-ORIG-0094..0098). جميع العيوب المسجلة هنا موجودة في upstream 0.11.26؛ التغييرات المحلية الخاصة بالـ checked-size والـ stack والـ graph clocks بدت سليمة في المسارات المفحوصة. لم تُشغّل اختبارات أو بناءً أو اختبار ضغط متعدد الخيوط؛ يلزم لاحقاً اختبار إعادة التوصيل المتزامن والدورات وحقن فشل تخصيص المرشحات. لا يعني ذلك اكتمال الملف miniaudio.h.orig بالكامل.

## 21. سجل الملاحظات والعيوب والقرارات

سنسجل كل ملاحظة برقم ثابت لا يتغير، حتى بعد إصلاحها. القالب:

| الحقل | ما يجب تسجيله |
|---|---|
| المعرّف | مثل `CR-0001`. |
| الملف/الأسطر | المسار وأرقام الأسطر الدقيقة أو نطاقها. |
| التصنيف | خطأ مؤكد، مشكلة محتملة، قيد، خطر، تحذير، تحسين، سؤال مفتوح. |
| الأولوية | حرجة، عالية، متوسطة، منخفضة، معلوماتية. |
| الدليل | النص البرمجي/المرجع/السجل/التجربة التي تثبت الملاحظة. |
| السبب | لماذا يحدث الخلل أو لماذا يعد السلوك محدوداً. |
| الأثر | ما الذي قد يتأثر، ومتى، وتحت أي شروط. |
| الحل المقترح | المعالجة والبدائل والآثار الجانبية المحتملة. |
| التحقق | اختبار أو تحليل يثبت أن الحل عالج المشكلة ولم يسبب تراجعاً. |
| الحالة | مفتوحة، قيد التحليل، حل متفق عليه، قيد الإصلاح، تم الإصلاح، تم التحقق، مؤجلة، مرفوضة مع السبب. |

### فهرس ملاحظات تدقيق الملفات

| الملف | نطاق المعرّفات | عدد الملاحظات |
|---|---|---:|
| `CMakeLists.txt` | `CR-CMAKE-0001` إلى `CR-CMAKE-0007` | 7 |
| `audio.h` | `CR-AUDIOH-0001` إلى `CR-AUDIOH-0020` | 20 |
| `audio_internal.h` | `CR-INTERNAL-0001` إلى `CR-INTERNAL-0008` | 8 |
| `audio_engine.cpp` | `CR-ENGINE-0001` إلى `CR-ENGINE-0003` | 3 |
| `audio_dsp.cpp` | `CR-DSP-0001` إلى `CR-DSP-0003` | 3 |
| `audio_legacy.cpp` | `CR-LEGACY-0001` إلى `CR-LEGACY-0006` | 6 |
| `audio_tests.cpp` | `CR-TEST-0001` إلى `CR-TEST-0003` | 3 |
| `audio_wasapi.cpp` | `CR-WASAPI-0001` إلى `CR-WASAPI-0004` | 4 |
| `miniaudio.h` | `CR-MINIAUDIO-0001` إلى `CR-MINIAUDIO-0006` | 6 |
| `miniaudio.h.orig` | `CR-ORIG-0001` إلى `CR-ORIG-0116` (أولي) | 116 |
| `README_AR.md` | `CR-README-0001` إلى `CR-README-0005` | 5 |
| `REVIEW_REPORT_AR.md` | `CR-REPORT-0001` إلى `CR-REPORT-0005` | 5 |
| `miniaudio_fader_tests.c` | `CR-FADETEST-0001` إلى `CR-FADETEST-0003` | 3 |
| `wasapi_auto_diagnostic_test.cpp` | `CR-AUTODIAG-0001` إلى `CR-AUTODIAG-0011` | 11 |
| `wasapi_diagnostic_test.cpp` | `CR-DIAG-0001` إلى `CR-DIAG-0005` | 5 |
| `wasapi_smoke_test.cpp` | `CR-SMOKE-0001` إلى `CR-SMOKE-0003` | 3 |
| `WASAPI_AUTO_V2_CHANGELOG_AR.md` | `CR-V2CHANGE-0001` | 1 |
| `tools/run-windows-wasapi-diagnostic.sh` | `CR-SCRIPT-0001` إلى `CR-SCRIPT-0003` | 3 |

تفاصيل الملاحظات وأدلتها وحلولها المقترحة موجودة في قسمي التدقيق التفصيلي لكل ملف. لا تُحذف هذه المعرّفات عند إصلاح المشكلات؛ بل تتغير الحالة ويضاف دليل التحقق.

### الملاحظات الأولية الناتجة عن الجرد فقط

- **INV-0001 — ملفات بناء مولّدة ومتتبعة داخل المستودع:** تضم اللقطة 45 ملفاً تحت `MyProject/build/windows-wasapi-diagnostic/`، إضافة إلى ثنائيات الجذر وأصول `reference_artifacts/`. اكتملت مراجعة 45/45 من build/ و8/8 من ثنائيات الجذر و10/10 من الأصول المرجعية وفق معايير نوعها. تحتوي ملفات CMake/Ninja على مسارات Windows مطلقة إلى `C:/Users/.../Desktop/MyProject` وأدوات MSYS2 UCRT64، فلا تمثل بيئة بناء قابلة للنقل بين checkout أو أجهزة مختلفة؛ كما فسّر CMakeCache القديم فشل 203846 بعد نقل المجلد. قرار سياسة .gitignore وحفظ الأصول المرجعية والـ manifests وسجلات النتائج يجب أن يبقى قرار أرشفة مستقلاً؛ لا نحذف أو نستبدل artifacts حالياً.
- **INV-0002 — انقسام V2/V3 بين الفروع وربط نتائج التشغيل بمصدرها:** مصدر V2 في main Blob SHA=03221f7893a8، ومصدر V3 في comprehensive-code-review Blob SHA=162355022b35. سجلات 200541 و203948 و204714 تحمل WASAPI_AUTO_DIAGNOSTIC_V2؛ وسجل 205244 يحمل WASAPI_AUTO_DIAGNOSTIC_V3 ومسار تشغيله يشير إلى نسخة مشروع V3 منفصلة. لا يُنسب أي سجل إلى إصدار آخر اعتماداً على branch الرفع وحده. نتيجة 205244 دليل V3 على مستوى banner ومخرجات البرنامج، لكن commit المصدر الدقيق وhash الملف التنفيذي غير مضمنين في الملخص. كذلك سجل build الخاص بـ 200541 يحتوي خطوتي linking فقط لـ miniaudio_fader_tests وwasapi_diagnostic_test ولا يعرض compile/link صريحاً لـ wasapi_auto_diagnostic_test.exe؛ قد يكون الهدف up-to-date في Ninja، لذا لا يثبت هذا أن الملف لم يُبنَ في invocation، لكنه لا يوفر provenance كافياً لربط runtime V2 ببناء محدد. يلزم حفظ مسار executable وSHA-256 وsource commit/Blob SHA مع كل تشغيل. ينبغي مستقبلاً تسجيل source commit وsource Blob SHA وexecutable SHA256 مع كل تشغيل.
- **INV-0003 — محاولة 203846 توقفت عند CMake configure بسبب cache من مجلد مشروع مختلف:** تحتوي الجولة على ملفات البيئة ولقطة الأجهزة قبل التشغيل وملف configure فقط. يذكر configure أن CMakeCache سبق إنشاؤه تحت Desktop/MyProject بينما أُعيد تشغيل المشروع من Desktop/MyProjects، وأن مسار source لا يطابق CMakeLists الحالي. لذلك لم تصل الجولة إلى build أو CTest أو WASAPI، ولم تُنشأ لقطة بعد التشغيل أو summary أو upload bundle. هذا فشل تهيئة بسبب cache/نقل مجلد البناء، وليس فشلاً في compile أو WASAPI.
- **INV-0004 — لا يتوفر تاريخ كافٍ لإثبات ما قبل إصلاح DeviceNotifier:** المصدر الحالي في audio_wasapi.cpp يحتوي OnDeviceStateChanged وOnDeviceRemoved لاستدعاء signalIfCurrent، ويعالج OnDefaultDeviceChanged حالة eRender/eConsole. هذا يثبت وجود السلوك في النسخة الحالية، لكنه لا يثبت وحده متى أُضيف أو شكل التنفيذ السابق؛ تاريخ Git المتاح للملف لا يعرض سوى commit رفع أولي. يلزم patch تاريخي أو نسخة مصدر سابقة أو commit تفصيلي لحسم provenance.
- **INV-0005 — ثنائيات الجذر نسخ مطابقة للأصول المرجعية لكن سلسلة المنشأ/البناء غير مثبتة:** الملفات الثمانية في جذر `MyProject/` (`audio_dsp.o` و`audio_engine.o` و`audio_legacy.o` و`audio_tests.exe` و`audio_tests_audit.exe` و`audio_tests_san.exe` و`audio_wasapi.o` و`wasapi_smoke_test.exe`) تطابق بايتياً نظائرها داخل `reference_artifacts/`؛ لكل زوج Git Blob SHA متماثل، كما أن SHA-256 المحسوبة لهذه المحتويات الثمانية تطابق `reference_artifacts/SHA256SUMS.txt` وقيَم `PROJECT_SHA256SUMS.txt` المسجلة لمسارات reference. لكن إدخالات PROJECT_SHA256SUMS تخص مسارات `reference_artifacts/*` ولا تسجل مسارات الجذر مباشرةً. سُجلت الأصول المرجعية أولاً في commit `461afd615f2ad4b5dc717dee6de0c428694d6c3f` بتاريخ 2027-01-01 18:22:57Z برسالة عامة `Add files via upload`، ثم ظهرت ملفات الجذر مع ملفات المصدر الأساسية و`CMakeLists.txt` والتوثيق وسجلات التشغيل الأولى في commit واحد `422217b3c031df362df2be298ec43f3cda5b2241` بتاريخ 18:24:41Z بالرسالة العامة نفسها؛ ولا يظهر في تاريخ Git أي commit مستقل يربط كل binary بـ source revision أو compiler/command line أو target. تاريخ ملفات المصدر الأساسية و`CMakeLists.txt` لا يظهر تحديثاً لاحقاً بعد الرفع الأول، لكن جمعها في commit واحد لا يثبت وحده أنها كانت مدخلات بناء كل ثنائي. README المرجعي يصرح بأن هذه الأصول نُقلت من جذر الأرشيف الأصلي دون تعديل وأنها مخرجات ما قبل الإصلاحات، لكن `MyProject.rar` نفسه غير موجود للتحقق من SHA-256 المعلن في `ORIGINAL_ARCHIVE_SHA256.txt` (`a590890266998940a67cfe989a346712c8e488b5e4e2d8267cdf7266f350ff4f`). كما تختلف Blob SHAs والأحجام عن نظائر build/ التي تحتوي DWARF/debug metadata وتنتج عن إعداد CMake الحالي؛ وهذا فرق بين artifact مرجعي قديم ومخرج build الحالي، وليس دليلاً بذاته على فساد أو خطأ في الثنائيات المرجعية. `audio_tests_audit.exe` و`audio_tests_san.exe` لا يظهر لهما target في CMakeLists/build.ninja ولا سجل تشغيل؛ الأول يحمل metadata GCC C++17 `-g -O1`، والثاني يعتمد Clang64/libc++ وDynamic ASan وبعض UBSan handlers. سجل `LastTest.log` شغّل صراحة executable الموجود تحت `build/windows-wasapi-diagnostic/audio_tests.exe`، لا نسخة الجذر المختلفة في Blob SHA؛ لذلك لا ننسب نتيجة 10,690 checks التاريخية إلى ثنائي الجذر أو إلى audit/san. تظهر Rev7 وRev8 GCC marker strings في ملفات الجذر وبعض executables المبنية حالياً، ولذلك لا تعد هذه السلاسل وحدها دليلاً على خلط compiler objects أو وجود ABI defect. النتيجة: سلامة المحتوى بالنسبة إلى manifests والتطابق بين نسخ الجذر/reference مثبتان؛ أما النقل من الأرشيف وسلسلة البناء والـ source/command line provenance والتشغيل الفعلي فما زالت غير مثبتة. هذا قيد جرد/provenance وليس finding برمجياً مؤكداً؛ نحافظ على الملفات كما هي ولا نحذفها أو نستبدلها قبل قرار أرشفة موثق.
- **INV-0006 — انقسام سجل الملاحظة CR-ORIG-0003:** كان صف الملاحظة ينتهي بعد حقل الأولوية، بينما أُلحقت أدلته وحلّه وحالة inherited/open خطأً بنهاية صف CR-ORIG-0008. أدى ذلك إلى سجل ناقص لـ CR-ORIG-0003. تم نقل النص إلى صفه الصحيح في القسم 39 وإعادة CR-ORIG-0008 إلى حدوده الصحيحة؛ وتم التحقق من اكتمال الحقول الستة للصفين دون تغيير المعرّفات أو عدد findings. هذا خلل توثيق داخلي في السجل، وليس عيباً في المصدر.

## 20.28 مجموعة Engine — دورة حياة المحرك والأصوات والمستمعين والتوقيت

تمت مراجعة قسم Engine كاملاً من تهيئة `ma_engine_node` ومعالجة الصوت والمجموعة، وتخطيط heaps وتهيئة العقد، وتهيئة/إغلاق `ma_engine` وربطه بالجهاز وResource Manager، ثم واجهات المستمعين وتشغيل الأصوات المضمنة وتهيئة `ma_sound` وإغلاقه، والتحكم بالتشغيل والصوت المكاني والـ fade والتوقيت والبحث، وصولاً إلى أغلفة `ma_sound_group`. يمتد القسم المحلي من السطر 79,083 إلى 82,644، ويحتوي 206 تعريفات/دوال مقابل 202 في upstream `mackron/miniaudio` عند ref `0.11.26`. تمت مطابقة الوظائف المتغيرة بالاسم ومقارنة مسارات الخلل مع النسخة المرجعية؛ لا تعني زيادة عدد الدوال المحلية وحدها وجود خلل.

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0099 | `ma_engine_play_sound_ex()` عند 81,011–81,029، وبالأخص attach failure عند 81,014–81,025؛ cleanup الصحيح في `ma_sound_uninit()` عند 81,396–81,424 | فشل إرفاق الصوت المضمن يحرر الغلاف الخارجي ويترك موارد الصوت الداخلية دون تحرير / متوسطة إلى عالية | ينجح `ma_sound_init_from_file()` أولاً مع `MA_SOUND_FLAG_NO_DEFAULT_ATTACHMENT`، فينشئ `ma_sound` داخلياً ويهيئ `ma_engine_node` ويخصص processing cache و`ma_resource_manager_data_source` المملوك للصوت. بعد ذلك قد يفشل `ma_node_attach_output_bus()` بسبب عقدة/حافلة غير صالحة أو فشل ربط؛ لكن فرع الخطأ عند 81,024–81,025 يستدعي `ma_free(pSound)` فقط، ولا يستدعي `ma_sound_uninit(&pSound->sound)`. بذلك تُحرر بنية `ma_sound_inlined` الخارجية بينما تبقى heaps العقدة وprocessing cache ومورد Resource Manager غير محررة، وتفقد مراجعها. ينطبق ذلك على الصوت الجديد وكذلك على كائن أعيد تدويره بعد إغلاق الصوت السابق. | عند فشل attach بعد نجاح sound init، نفّذ `ma_sound_uninit(&pSound->sound)` قبل تحرير `pSound`. أضف اختباراً يمرر input bus index غير صالح أو عقدة لا تقبل الاتصال بعد نجاح تهيئة الصوت، وتحقق بمخصّص تتبع من تحرير engine-node heap والـ cache وResource Manager data source في كل مرة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0100 | `ma_engine_node_config_init()` عند 79,121–79,134؛ اختيار المستمع في المعالجة قرب 79,371–79,380؛ `ma_sound_set_pinned_listener_index()` عند 81,637–81,644؛ التوثيق عند 1,358، والثابت عند 11,553 | الأصوات الجديدة تُثبّت على المستمع صفر بدلاً من اختيار أقرب مستمع، ولا يمكن إعادة وضع الاختيار التلقائي عبر setter / متوسطة إلى عالية | التوثيق يقول إن الصوت يستخدم أقرب listener افتراضياً. لكن `ma_engine_node_config_init()` يبدأ بـ `MA_ZERO_OBJECT()` ولا يضع `pinnedListenerIndex = MA_LISTENER_INDEX_CLOSEST`؛ لذلك تبدأ القيمة صفراً. مسار المعالجة يعتبر أي index صالح تعييناً مثبتاً، فيستخدم listener 0 بدلاً من حساب الأقرب عند وجود عدة مستمعين. وفوق ذلك، `ma_sound_set_pinned_listener_index()` يرفض كل قيمة `listenerIndex >= listenerCount`، ما يرفض sentinel `MA_LISTENER_INDEX_CLOSEST` نفسه (قيمته 255) ويمنع المستخدم من إلغاء التثبيت والعودة إلى الاختيار التلقائي بعد تعيين مستمع محدد. | اجعل قيمة التهيئة الافتراضية `MA_LISTENER_INDEX_CLOSEST`، واسمح صراحةً بالـ sentinel في setter مع التحقق من بقية الفهارس. اختبر محركاً بعدة مستمعين وصوتاً أقرب إلى listener غير صفر، ثم ثبّت الصوت على مستمع محدد وأعده إلى وضع closest وتحقق من تغيّر الاختيار مع الحركة. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0101 | `ma_engine_node_process_pcm_frames__sound()` عند 79,455–79,465؛ وصف `ma_node_base.localTime` عند 11,199؛ `ma_sound_seek_to_second()` عند 82,190–82,212؛ `ma_sound_get_time_in_milliseconds()` عند 82,109–82,129 | seek يضبط ساعة العقدة بوحدات مصدر الصوت بدلاً من إطارات خرج المحرك / متوسطة | `seekTarget` هو index من PCM data source؛ ويتضح ذلك أيضاً من `ma_sound_seek_to_second()` الذي يحوله باستخدام sample rate الخاص بالمصدر. لكن بعد نجاح seek يمرر الكود القيمة نفسها إلى `ma_node_set_time(pSound, seekTarget)`. توثيق `localTime` يعرّفه على أنه مجموع output frames المعالجة، كما أن `ma_sound_get_time_in_milliseconds()` يحول ساعة الصوت باستخدام sample rate الخاص بالمحرك. لذلك إذا كان المصدر 44.1 kHz والمحرك 48 kHz، فإن seek إلى frame 44,100 (ثانية واحدة من المصدر) يضع الساعة المحلية عند 44,100 frame، ثم تُقرأ على أنها نحو 0.91875 ثانية من زمن المحرك. تتأثر بذلك قيمة elapsed time وأي تأثير يعتمد على ساعة العقدة بعد seek. | حوّل موضع المصدر إلى إطار مكافئ على ساعة خرج المحرك قبل `ma_node_set_time()`، باستخدام نسبة sample rates مع checked arithmetic؛ أو افصل ساعة مصدر الصوت عن ساعة node-local بوضوح. اختبر مصادر 44.1/48/96 kHz على محرك بمعدل مختلف، وتحقق من أن seek إلى ثانية معينة يعيد time getter إلى الثانية نفسها وأن fades/time-dependent processing لا تنحرف. | السلوك الخاطئ موروث من upstream 0.11.26؛ التعديل المحلي أضاف reset للـ cache/resampler لكنه أبقى عدم تطابق الوحدات؛ مفتوحة. |
| CR-ORIG-0102 | قراءة/مسح الطلب في `ma_engine_node_process_pcm_frames__sound()` عند 79,453–79,465؛ نشر الطلب في `ma_sound_seek_to_pcm_frame()` عند 82,173–82,189 | سباق بين خيط التحكم وخيط الصوت قد يمحو طلب seek أحدث / عالية | يقرأ خيط الصوت `seekTarget` ذرياً، وينفذ seek للهدف المقروء، ثم ينفذ `ma_atomic_exchange_64(..., MA_SEEK_TARGET_NONE)` بلا مقارنة. إذا نشر خيط التحكم هدفاً جديداً بعد قراءة الهدف القديم وقبل عملية المسح النهائية، فإن عملية exchange من خيط الصوت تمحو الهدف الجديد أيضاً. عندها يظن المستدعي أن طلب seek الثاني قُبل لأن API أعاد `MA_SUCCESS` عند تخزينه، لكنه لن ينفذ أبداً. هذه نافذة سباق حقيقية لأن setter وconsumer يعملان على الخيطين ويستخدمان المتغير الذري نفسه. | لا تمسح الطلب إلا إذا كان ما زال هو نفس الطلب الذي قرأه consumer؛ استخدم compare-exchange مناسباً أو رقم generation/sequence مع mailbox واضح حتى لا يمحو consumer طلباً أحدث. اختبر بتزامن مضبوط يجعل setter ينشر طلباً ثانياً بعد قراءة audio thread للطلب الأول وقبل clear، وتحقق من تنفيذ الطلب الأخير. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0103 | `ma_engine_node_process_pcm_frames__sound()` عند 79,453–79,485؛ طلب seek العام عند 82,173–82,189 | فشل seek الفعلي لمصدر البيانات يُبتلع ويُزال الطلب كأنه نُفذ / متوسطة | ينفذ callback `ma_data_source_seek_to_pcm_frame()` ويحفظ النتيجة، لكنه لا يسجل الفشل ولا يعيده؛ يمسح `seekTarget` حتى إذا كانت النتيجة `MA_BAD_SEEK` أو `MA_NOT_IMPLEMENTED` أو فشلاً آخر. بعد ذلك يُعاد استخدام `result` لاستدعاء `ma_data_source_get_data_format()`، فتضيع نتيجة seek نهائياً. واجهة `ma_sound_seek_to_pcm_frame()` تعيد `MA_SUCCESS` بمجرد وضع الطلب في خانة الانتظار، لذلك لا توجد قناة أخرى توصل فشل التنفيذ الفعلي إلى المستدعي. قد يبقى المصدر عند موضعه السابق بينما يعتقد التطبيق أن البحث تمت جدولته ونفذ. | أضف آلية واضحة لإظهار نتيجة العملية غير المتزامنة، مثل callback/status قابل للاستعلام أو event خاص بنتيجة seek. لا تمسح الطلب وتتابع بصمت عند فشل المصدر؛ احتفظ بحالة فشل محددة أو أرسلها إلى المستدعي، مع توثيق حالات المصادر التي لا تدعم seek. اختبر custom data source يعيد `MA_NOT_IMPLEMENTED` وآخر يرفض بعض المواضع. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0104 | `ma_sound_get_cursor_in_pcm_frames()` عند 82,246–82,266؛ `ma_sound_get_cursor_in_seconds()` عند 82,282–82,305 | غياب التحقق من مؤشر الإخراج يؤدي إلى dereference لـ NULL في getters عامة / منخفضة إلى متوسطة | `ma_sound_get_cursor_in_pcm_frames()` لا يتحقق من `pCursor` قبل الكتابة إليه في فرع وجود seek pending عند 82,059–82,062؛ وهذا الفرع لا يصل إلى data-source getter الذي قد يتحقق من المؤشر. أما `ma_sound_get_cursor_in_seconds()` فيسمح ضمنياً بـ NULL في بدايته عبر شرط `if (pCursor != NULL)`، لكنه بعد نجاح جلب cursor وformat يكتب `*pCursor` دون تحقق عند 82,303. استدعاء أي من الواجهتين بمؤشر إخراج NULL مع صوت صالح قد يسبب crash بدلاً من إعادة `MA_INVALID_ARGS`. | ارفض `pCursor == NULL` في بداية الدالتين وأعد `MA_INVALID_ARGS` قبل أي قراءة أو كتابة. اختبر كل دالة مع صوت صالح، ومع seek pending/غير pending، وبمؤشر NULL في Debug وRelease. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0105 | `ma_sound_set_pitch()` عند 81,597–81,608؛ استخدام pitch في rate ratio عند 79,137–79,161 | setter يسمح بقيم pitch غير منتهية رغم اشتراط قيمة موجبة صالحة / منخفضة إلى متوسطة | الفحص الحالي يرفض فقط `pitch <= 0`. مقارنة NaN مع الصفر تعطي false، ولذلك يمر NaN إلى atomic pitch؛ كما يمرر +Infinity لأنه أكبر من الصفر. يستخدم audio thread هذه القيمة عند حساب `basePitch * pitch * dopplerPitch` وتمريرها إلى `ma_resampler_set_rate_ratio()`. يمكن بذلك إدخال NaN/Infinity في معدل resampling، وإفساد الحسابات اللاحقة أو الصوت الناتج. توثيق الواجهة يشترط pitch أكبر من صفر، لكنه لا يوضح قبول القيم غير المنتهية. | تحقّق من أن القيمة finite وأنها أكبر من صفر قبل نشرها، باستخدام فحص finite متوافق مع منصات المكتبة. اختبر الصفر والسالب وNaN و±Infinity وأصغر قيمة موجبة وقيمة كبيرة، وتأكد من بقاء pitch السابق دون تغيير عند رفض مدخل غير صالح. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0106 | `ma_engine_read_pcm_frames()` عند 80,520–80,544؛ `ma_engine_get_endpoint()` عند 80,611–80,613؛ `ma_engine_get_channels()` عند 80,676–80,678 | بعض واجهات Engine العامة تفك مؤشر المحرك مباشرةً من دون null guard / منخفضة | هذه الدوال الثلاث تصل إلى `pEngine->nodeGraph` دون التحقق من `pEngine`. تمرير NULL إلى `ma_engine_read_pcm_frames()` أو `ma_engine_get_endpoint()` أو `ma_engine_get_channels()` يؤدي إلى dereference قبل أن تتمكن دوال Node Graph من التحقق من المدخل. هذا غير متسق مع واجهات Engine المجاورة التي تتعامل مع NULL صراحةً، مثل `ma_engine_get_node_graph()` و`ma_engine_get_sample_rate()`، ومع واجهات start/stop التي تعيد `MA_INVALID_ARGS`. | أضف حارساً متسقاً: `MA_INVALID_ARGS` في دالة القراءة، وNULL في endpoint، وقيمة موثقة مثل 0 في getter الخاص بالقنوات. اختبر تمرير NULL إلى الواجهات الثلاث في Debug وRelease، وتأكد من عدم حدوث dereference. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0107 | تطبيق الإعداد في `ma_sound_init_from_data_source_internal()` عند 81,171–81,180؛ تحقق range عند 61,634–61,652 وloop point عند 61,725–61,742 | تهيئة الصوت تتجاهل فشل تطبيق range وloop points وتعيد نجاحاً زائفاً / متوسطة | عند تمرير data source موجودة مع إعداد range أو loop point، تستدعي التهيئة `ma_data_source_set_range_in_pcm_frames()` و`ma_data_source_set_loop_point_in_pcm_frames()` لكنها لا تحفظ ولا تفحص نتيجتيهما، ثم تعيد `MA_SUCCESS`. الدالتان يمكن أن تعيدا `MA_INVALID_ARGS`، مثل range تكون فيه النهاية قبل البداية، أو loop point تكون نهايته قبل بدايته أو تتجاوز نهاية range. بذلك يكتمل `ma_sound_init_ex()` بنجاح بينما الإعداد المطلوب لم يطبق؛ وقد يعمل الصوت على النطاق الكامل أو بنقاط loop السابقة من دون تنبيه المستدعي. | تحقق من كل نتيجة قبل متابعة التهيئة. عند فشل range/loop point، نفّذ rollback للصوت والعقدة والـ cache ومصدر البيانات المملوك إن وجد، ثم أعد الخطأ الأصلي. اختبر كل حد غير صالح مع custom data source ومع resource-manager data sources، وتحقق من عدم بقاء موارد جزئية. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0108 | استهلاك fade في `ma_engine_node_process_pcm_frames__general()` عند 79,231–79,246؛ نشر الإعداد في `ma_sound_set_fade_start_in_pcm_frames()` عند 81,962–81,976 | خيط الصوت قد يمحو طلب fade جديداً نشره خيط التحكم أثناء تنفيذ fade السابق / متوسطة إلى عالية | ينشر setter إعداد fade عبر عدة atomic stores، ويستخدم `fadeLengthInFrames` كعلامة تدل على وجود طلب. يقرأ audio thread طول fade ثم بقية الحقول ويطبق fade، وبعد ذلك يعيد `fadeLengthInFrames` إلى sentinel بلا مقارنة. إذا نشر خيط التحكم fade جديداً بعد أن قرأ audio thread الطول القديم وقبل reset عند 79,246، فإن reset يمحو طول fade الجديد؛ فتضيع العملية الجديدة ولا يتم تطبيقها. وقد تتداخل أيضاً قراءة الحقول مع كتابة الطلب الجديد فتنتج مجموعة قيم من طلبين مختلفين. كون كل حقل ذرياً لا يجعل مجموعة الحقول عملية ذرية واحدة. | استخدم mailbox ذرياً متسقاً للطلب كله، أو sequence/generation protocol يضمن أن consumer لا يمحو إصداراً أحدث، مع قراءة snapshot متسق للحقول. اختبر سباقاً مضبوطاً يرسل fade ثانياً أثناء تطبيق الأول، وتحقق من تطبيق آخر طلب كاملاً دون خلط beg/end/duration/start time أو فقده. | موروث من upstream 0.11.26؛ مفتوحة. |

**تداخل مهم مع ملاحظات Resource Manager السابقة:** ملاحظة `CR-ORIG-0081` أصبحت مرتبطة مباشرةً بمسار Engine: عند 80,400–80,404 يحرر `ma_engine_init()` بنية المدير فور فشل `ma_resource_manager_init()`. إذا كان الفشل قد حدث بعد إنشاء بعض worker threads كما في سيناريو `CR-ORIG-0081`، فقد تبقى خيوط عاملة تشير إلى بنية المدير أو مزامنتها بعد تحريرها. لم أضف معرفاً مكرراً لأن جذر الخلل في rollback الخاص بـ Resource Manager مسجل بالفعل.

**تحسينات محلية ظهرت سليمة في الجزء المفحوص:**

- أضيفت helpers لتحويل milliseconds/seconds إلى PCM frames والعكس مع تقسيم quotient/remainder وفحوص overflow؛ كما أن helper حساب gain smoothing يتحقق من التحويل وحدود `ma_uint32` بدلاً من الضرب المباشر.
- `ma_engine_init()` أصبح ينظف Resource Manager الذي نجح تهيئته إذا فشل `ma_engine_start()` في الخطوة الأخيرة؛ وهذا أفضل من مسار upstream الذي لا ينفذ uninit للمدير في ذلك المسار. يبقى فشل init الجزئي نفسه مرتبطاً بـ `CR-ORIG-0081` كما سبق.
- مسار seek المحلي يفرغ processing cache ويعيد ضبط resampler فقط بعد نجاح seek، وهو تحسين مقارنةً بالمرجع؛ لكنه لا يحل سباق مسح الطلب، أو ابتلاع فشل seek، أو اختلاف وحدات الساعة التي وثقتها الملاحظات أعلاه.
- تحويلات fade وstop بالمللي ثانية لا تحدث الحالة جزئياً عند فشل التحويل، كما أن `ma_sound_stop_with_fade_in_pcm_frames()` يتحقق من overflow عند إضافة مدة fade إلى global time.

**حدود المجموعة:** انتهى قسم Engine المحلي عند السطر 82,644. يبدأ بعده مباشرةً مقطع Auto Generated عند 82,648؛ لم أضمّن ذلك المقطع في مراجعة Engine. أضيفت 10 ملاحظات جديدة (`CR-ORIG-0099..0108`)، وجميع العيوب المسجلة في هذه المجموعة موروثة من upstream 0.11.26؛ لم يظهر regression محلي مؤكد ضمن التغييرات التي فُحصت. لم تُشغّل اختبارات أو بناءً أو محاكاة تعدد الخيوط؛ يلزم لاحقاً اختبار حقن فشل attach والتخصيص، واختلاف sample rates، وسباقات seek/fade، ومدخلات NULL/NaN وحدود range.

## 20.29 مجموعة Auto Generated — `dr_wav` و`dr_flac` و`dr_mp3`

تمت مراجعة مقطع Auto Generated الذي يلي Engine، من بداية `dr_wav` قرب السطر 82,648 إلى نهاية `dr_mp3` قرب السطر 99,453. قُسم إلى المكتبات الثلاث وطوبقت أجسام الدوال المحلية مع الدوال المناظرة بالاسم في upstream `mackron/miniaudio` عند ref `0.11.26`. تتضمن المطابقة 234 دالة محلية في `dr_wav` مقابل 233 upstream، و259 في `dr_flac` في كلتا النسختين، و121 في `dr_mp3` مقابل 118 upstream؛ كما فُحصت أجسام الدوال التي اختلفت وأضيفت محلياً. اختلاف عدد الدوال وحده ليس عيباً.

| المعرّف | الأسطر المحلية | التصنيف / الأولوية | الدليل والأثر | المعالجة والتحقق المقترح | المنشأ / الحالة |
|---|---|---|---|---|---|
| CR-ORIG-0109 | `ma_dr_wav_init__internal()`، فرع AIFF `SSND` عند 84,413–84,427 و84,438–84,442 | حساب طول بيانات AIFF يتجاهل حقلي `offset` و`blockSize` مع نقص تحقق حجم رأس `SSND` / متوسطة إلى عالية | يقرأ الكود الحقول الثمانية `offset` و`blockSize` من بداية payload، لكن يضبط `dataChunkSize = chunkSize` ثم يطرح `offset` فقط؛ بينما `ckSize` في AIFF يتضمن هذين الحقلين الثمانية bytes، ويجب أيضاً طرح `offset` قبل حساب حجم بيانات العينات. لهذا يُحتسب حجم البيانات أكبر بثمانية bytes من حجمه الحقيقي. وتؤكد وثيقة AIFF-C أن `ckDataSize` يتضمن حقلي `offset` و`blockSize`، وأن `offset` يحدد بداية أول sample frame ([AIFF-C §5.0](https://www.mmsp.ece.mcgill.ca/Documents/AudioFormats/AIFF/Docs/AIFF-C.9.26.91.pdf)، [Apple Sound Manager — Sound Data Chunks](https://dev.os9.ca/techpubs/mac/Sound/Sound-84.html)). كذلك لا يتحقق المسار من أن `chunkSize >= 8` قبل قراءة الحقلين؛ وفي المسار غير المتسلسل يجري `chunkSize += paddingSize` ثم يطرح 8 عند 84,439–84,440، ما قد يسبب unsigned underflow لكتل SSND غير الصالحة الأصغر من الرأس، ثم تمرير مقدار ضخم إلى `ma_dr_wav__seek_forward()`. | ارفض `SSND` إذا كان `chunkSize < 8`، وتحقق من `offset <= chunkSize - 8`، ثم احسب `dataChunkSize = chunkSize - 8 - offset`. اجعل حساب بقية الكتلة يستخدم القيمة نفسها بعد إثبات صلاحيتها. اختبر `offset=0` وoffset غير صفري، و`chunkSize` من 0 إلى 8، وoffset يتجاوز المساحة المتبقية، مع chunk تالٍ للتحقق من عدم قراءة أو تخطي بياناته. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0110 | `ma_dr_wav__metadata_process_chunk()` عند 83,976–83,980؛ helper التقسيم الآمن `ma_dr_wav__seek_forward()` عند 83,144–83,162 | تضييق عدد bytes من 64-bit إلى `int` عند تخطي LIST subchunk كبير / منخفضة إلى متوسطة | عندما لا يستهلك metadata handler كامل subchunk، يحسب الكود `bytesToSeek` كـ `ma_uint64` ثم يمرره مباشرةً إلى `onSeek` بعد cast إلى `int`. يمكن أن يصل `subchunkDataSize` إلى قيمة تتجاوز `INT_MAX`؛ وعندها يكون تحويلها إلى `int` implementation-defined، وقد تصبح قيمة سالبة أو مختلفة، فيتحرك مؤشر الملف إلى موضع خاطئ أو يفشل تخطي بقية chunk. هذا المسار غير الضروري يتجاوز helper `ma_dr_wav__seek_forward()` الموجود في الملف نفسه، والذي يقسم القفزات الكبيرة إلى دفعات لا تتجاوز `0x7FFFFFFF`. | استخدم `ma_dr_wav__seek_forward()` بدلاً من cast المباشر، أو قسّم القفزة صراحةً إلى دفعات قابلة للتمثيل في وسيط callback. اختبر LIST chunk sparse/mock يتجاوز `INT_MAX` مع callback يسجل كل offset، وتحقق من عدم تمرير قيم سالبة أو فقد موضع parser. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0111 | `ma_dr_wav_init__internal()` عند 84,100–84,102 | فحص الحد الأدنى لحجم RIFF موجود لكنه فارغ ولا يرفض الملف غير الصالح / منخفضة | في فرع RIFF/RIFX يفحص الكود ما إذا كان `chunkSize < 36`، لكن جسم الشرط فارغ؛ لذلك لا يرفض أي ملف بسبب هذا الشرط، ويواصل قراءة صيغة WAVE والبحث عن chunks رغم أن حجم RIFF المعلن أصغر من الحد الأدنى الذي تتطلبه بنية WAVE المعتادة: 4 bytes لـ `WAVE`، و24 bytes على الأقل لـ `fmt ` (header + 16-byte PCM body)، و8 bytes لـ `data` header. لا يثبت ذلك وحده تجاوز ذاكرة، لكنه يجعل فحص الصلاحية الحالي بلا أثر ويسمح بقبول ملف لا يتسق طول RIFF المعلن فيه مع البنية المطلوبة. | قرر سياسة صريحة للملفات غير القياسية: إما رفض الحجم الأصغر من الحد الأدنى قبل متابعة القراءة، أو إزالة هذا الفحص والتعامل مع الملف وفق سياسة permissive موثقة مع الالتزام بحد RIFF المعلن. اختبر الأحجام 0 و35 و36، وتأكد من عدم قراءة chunks خارج نطاق الحاوية المعلن. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0112 | `ma_dr_wav_init__internal()` عند 84,448–84,453؛ تهيئة `fileSize/hasKnownFileSize` عند 84,053–84,061 | فحص حجم metadata chunk يقارن مع طول الملف الكامل بدلاً من المساحة المتبقية عند موضعه / منخفضة | أضاف التعديل المحلي معرفة حجم الملف، لكنه يفحص `header.sizeInBytes > (ma_uint64)fileSize` فقط. عند هذه النقطة يكون `cursor` قد تقدم إلى بداية payload بعد قراءة chunk header؛ لذلك قد يكون chunk أكبر من البايتات المتبقية حتى لو كان أصغر من طول الملف الكلي. مثال: ملف حجمه 1,000 byte وموضع payload عند 950 مع chunk معلن حجمه 100؛ الشرط الحالي يمرر الحجم رغم أن المتبقي 50 فقط. هذا لا يثبت أن كل callback سيقرأ خارج حدود ذاكرته، لكنه يجعل حارس التحقق غير كافٍ ويسمح بمحاولة تحليل/تخطي chunk مبتور أو غير متوافق مع نهاية الملف، مع metadata جزئية أو فشل متأخر. | تحقق أولاً من `cursor <= fileSize`، ثم افحص payload باستخدام طرح آمن: `header.sizeInBytes <= fileSize - cursor`، وأضف شرط padding عند التحقق من نهاية chunk كاملة. لا تستخدم جمعاً قد يفيض. اختبر chunk يبدأ قرب نهاية الملف ويعلن حجماً يتجاوز المتبقي، مع metadata types معروفة وغير معروفة، وتحقق من إرجاع فشل متسق قبل بدء تحليل payload. | إضافة محلية غير كافية في النسخة الحالية؛ ملاحظة محلية وليست عيباً منسوخاً من upstream؛ مفتوحة. |
| CR-ORIG-0113 | ma_slot_allocator_config.capacity عند 6,741؛ ma_job عند 6,811–6,817؛ إنشاء slot كامل العرض عند 19,389–19,398؛ ma_job_extract_slot() عند 19,471–19,474؛ فحص سعة queue عند 19,619–19,625؛ فهرسة pJobs عند 19,813–19,816 و19,900–19,913 | قبول سعة أكبر من مجال slot ذي 16-bit قد يؤدي إلى alias بين الخانات / منخفضة إلى متوسطة | capacity وma_slot_allocator.capacity من نوع ma_uint32، وma_job_queue_get_heap_layout() لا يرفض إلا السعة صفر. في المقابل، ma_job.breakup.slot من نوع ma_uint16، وma_job_extract_slot() يقتطع أقل 16 bit من token، بينما ma_slot_allocator_alloc() ينشئ token يحمل slotIndex كاملاً في الجزء الأدنى ذي 32 bit. لذلك إذا كانت السعة أكبر من 65,536 ووصل التخصيص إلى slot index 65,536، فإن استخراج الفهرس يعيده إلى 0؛ ثم تكتب ma_job_queue_post() في pJobs[0] بدلاً من pJobs[65536]، كما تصبح إحالات head/tail/free غير متسقة مع allocator. عند capacity=65,536 يصبح أعلى فهرس متاح 65,535؛ وهو قابل للتمثيل بـ ma_uint16 في الطابور الافتراضي المحمي بالقفل، فلا أعدّه خطأً عاماً في هذا الوضع. لكن في MA_USE_EXPERIMENTAL_LOCK_FREE_JOB_QUEUE يمكن أن يُنشر رابط إلى slot 65,535 قبل تحديث tail؛ وقد يرى خيط آخر هذا الرابط في الفترة الانتقالية، ثم يفسره فحص ma_job_extract_slot(next)==0xFFFF على أنه sentinel فارغ لأنه لا يفحص refcount. أما عند capacity>=65,537 فيمكن تخصيص slot index=65,536، وعندها يلتف الفهرس إلى 0 بعد اقتطاعه إلى ma_uint16، وهذا خلل مستقل عن وضع القفل. لا يوجد حد أعلى موثق أو تحقق يمنع هذه السعات. الخطر يتطلب إعداد سعة عالية والوصول إلى تلك الخانات؛ لا يظهر في السعات الافتراضية الصغيرة. | لضمان عقد سعة واحد يعمل في الوضعين، ارفض capacity > 65,535 ما دام مسار lock-free التجريبي يستخدم sentinel 0xFFFF بهذه الطريقة؛ وهذا حد محافظ بوحدة slot واحدة بالنسبة إلى الوضع الافتراضي المحمي بالقفل، حيث يمكن تمثيل الفهرس 65,535 دون الالتباس الانتقالي. البديل هو وضع حد مختلف بحسب نمط queue (حتى 65,536 في الوضع المحمي، وأقل من ذلك في experimental lock-free) مع منع أي capacity أكبر من 65,536، أو توسيع تمثيل slot وجميع عمليات الاستخراج والمقارنة وsentinel إلى عرض موحد دون اقتطاع. أضف اختبارات حدية للسعات 65,535 و65,536 و65,537، واملأ الطابور حتى آخر slot ثم اسحب الوظائف، مع مسار القفل الافتراضي والمسار التجريبي lock-free. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0114 | ma_resource_manager_init() عند 72,196–72,210؛ ma_resource_manager_uninit() عند 72,264–72,317؛ حقول config عند 10,934–10,936 | تحرير مؤشر custom backend غير مملوك عندما يكون count صفراً / منخفضة إلى متوسطة | ينسخ init بنية config أولاً من pConfig، فيحتفظ pResourceManager->config.ppCustomDecodingBackendVTables بمؤشر المستدعي. لا يخصص نسخة داخلية إلا إذا كان المؤشر غير NULL والعدد أكبر من صفر. إذا كان المؤشر غير NULL والعدد صفراً، يتجاوز النسخ ويترك المؤشر الخارجي في config. لكن uninit ينفذ ma_free لهذا الحقل دون علم ملكية أو فحص للعدد، فيحرر ذاكرة لم يخصصها Resource Manager؛ إذا كان المؤشر إلى مصفوفة static أو stack أو heap يملكه المستدعي، فقد ينتج invalid free أو double-free أو heap corruption. هذه ليست CR-ORIG-0080: تلك تخص فشل ma_malloc أثناء محاولة نسخ مصفوفة عددها موجب؛ أما هذه فتخص مسار نجاح init مع count=0. | ارفض pointer غير NULL مع count=0، أو صفّر مؤشر config الداخلي عند عدم نسخ المصفوفة، والأفضل إضافة ownership flag صريح لا يحرر إلا النسخة التي أنشأها المدير. اختبر pointer إلى مصفوفة static وstack مع count=0، وتحقق من عدم تمريره إلى allocation callback free. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0115 | توثيق ma_job_queue_config.capacity عند 6,938–6,944؛ allocator capacity عند 19,634–19,646 و19,696–19,721؛ استهلاك dummy head عند 19,717–19,722 | السعة الفعلية للـ queue أقل من capacity الموثق بسبب dummy head / منخفضة إلى متوسطة | يذكر عقد ma_job_queue_config وma_job_queue أن capacity هي أقصى عدد من jobs التي يمكن أن يحتويها الطابور. لكن get_heap_layout/init يضبطان ma_slot_allocator.capacity مساوياً تماماً لـ pConfig->capacity، ثم يخصص init خانة عبر ma_slot_allocator_alloc لإنشاء dummy head الدائم. كل job حقيقي يحتاج خانة إضافية من allocator؛ لذلك تصبح السعة الفعلية للوظائف capacity-1. عند capacity=1 ينجح init مع أن queue لا يستطيع قبول أي job مطلقاً، لأن الخانة الوحيدة محجوزة للـ dummy. Resource Manager يسمح بأي قيمة غير صفرية لـ jobQueueCapacity، لذلك يمكن أن يكون الإعداد 1 مقبولاً شكلياً لكنه يعطل جدولة جميع الوظائف. هذه مشكلة سعة مستقلة عن اقتطاع slot ذي 16-bit في CR-ORIG-0113. | اجعل allocator وpJobs يحجزان capacity+1 خانات مع checked arithmetic مع بقاء capacity كعدد الوظائف usable، أو عدّل عقد API صراحةً ليقول إن capacity تشمل dummy وارفض القيمة 1 على الأقل. أضف اختبارات queue capacity=1 و2 وN وتحقق أن العدد الفعلي من jobs المقبولة يساوي العقد المعلن، مع إبقاء خانة dummy خارج ميزانية الوظائف. | موروث من upstream 0.11.26؛ مفتوحة. |
| CR-ORIG-0116 | ma_job_queue_next() عند 19,924–19,933؛ ma_job_queue_post() عند 19,800–19,840؛ worker loop عند 72,064–72,086؛ Resource Manager uninit عند 72,270–72,284 | فشل إعادة نشر QUIT بعد أن يستهلكه عامل قد يفقد علامة الإنهاء ويعلق العمال الباقين / عالية | عند سحب job من queue، يحرر ma_job_queue_next() خانة الرأس القديمة عند 19,924، ثم إذا كان job من نوع QUIT يستدعي ma_job_queue_post() لإعادة وضعه حتى تراه بقية العمال. لكنه يتجاهل نتيجة إعادة النشر ثم يعيد MA_CANCELLED دائماً، فينهي العامل الحالي. توجد نافذة سباق بين تحرير الخانة وإعادة النشر: ma_job_queue_post() يخصص slot قبل دخوله قفل الطابور، ولذلك يمكن لمنتج متزامن (عامل آخر ينشر page/follow-up job أو يعيد job خارج الترتيب) أن يحصل على الخانة المحررة أولاً. إذا امتلأ allocator بعدها يفشل إعادة نشر QUIT بـ MA_OUT_OF_MEMORY، لكن النتيجة تُهمل والـ marker لم يعد موجوداً. العمال الباقون يواصلون حتى يفرغوا الوظائف ثم يحجبون في semaphore؛ ma_resource_manager_uninit() ينتظرهم بلا مسار إيقاف بديل. هذا مختلف عن CR-ORIG-0082: هناك يفشل إرسال أول QUIT من Resource Manager؛ هنا نجح الإرسال الأول ووصل marker لعامل، لكن يفشل نشره مجدداً لتوزيعه على العمال الباقين. | لا تجعل نشر QUIT المتكرر يعتمد على تخصيص slot عادي قابل للمنافسة. استخدم stop-generation/عدد عمال متبقٍ مع wakeup مضمون، أو احجز marker/slot إيقاف لا يستطيع المنتجون استهلاكه، أو اجعل إعادة النشر معاملة مضمونة قبل تحرير العامل. افحص نتيجة كل محاولة، وأضف اختباراً حتمياً متعدد العمال يجعل منتجاً متزامناً يستهلك الخانة المحررة بين dequeue وre-post ثم يثبت أن جميع العمال يخرجون وأن uninit لا يعلق. | موروث من upstream 0.11.26؛ مفتوحة. |

**التغييرات المحلية التي بدت سليمة في النطاق المفحوص:**

- `dr_wav`: فحص طول subchunk وحدود LIST داخل parent chunk، التحقق من سلبية `tell`، حصر data chunk بحجم الملف المعروف والتعامل مع data size المجهول، وإضافة `ma_dr_wav__s24_to_s32()` لإعادة استخدام تحويل S24. لا تلغي هذه التحسينات الملاحظات الأربع أعلاه.
- `dr_flac`: تحويلات endian byte-wise للقراءات غير المحاذاة، واستخدام unsigned accumulation لإزالة signed-overflow UB في تنبؤات S32 ثم إضافة residual بطريقة wrapping؛ كما أن مسار seek يتجنب القسمة على `pcmRangeLo == 0`. بقيت مشكلة قصّ نتيجة prediction 64-bit قبل جمع residual المسجلة سابقاً في `CR-ORIG-0077`؛ لم أكررها هنا. ولم أعتبر تغييرات SIMD الخاصة بمحاذاة residual ميزة محلية، إذ توجد النظائر نفسها في upstream بعد مطابقة الدوال بالاسم.
- `dr_mp3`: التعرف على علامات ID3v1/null عند فحص frame sync، إزالة ذيول ID3v1 وAPEv2 وLyrics3v2 من طول stream، استخدام unaligned SSE store، وتطبيع NaN إلى صفر مع clamping في مسار إخراج `f32` الداخلي إلى `s16`. فُصل هذا المسار عن دالة `ma_dr_mp3dec_f32_to_s16()` العامة التي لها جسم مختلف؛ ولم أخلط بينهما.

**حدود المجموعة:** تضم المجموعة التنفيذ المولّد للمكتبات الثلاث `dr_wav` و`dr_flac` و`dr_mp3`، وتنتهي عند `dr_mp3_c end` قرب السطر 99,453؛ لم أضمّن الترويسة/الواجهات السابقة لهذه المكتبات مجدداً، لأن لها مراجعات مستقلة. أضيفت 4 ملاحظات جديدة (`CR-ORIG-0109..0112`): ثلاث ملاحظات موروثة من upstream وملاحظة واحدة على فحص حجم الملف المحلي. تمت مطابقة أجسام الدوال المتغيرة مع upstream 0.11.26، ولم يظهر regression إضافي مؤكد في بقية التغييرات التي فُحصت. لم يُشغّل بناء أو اختبارات WAV/AIFF/FLAC/MP3 أو اختبارات malformed-input وlarge-file؛ يلزم ذلك قبل إعلان سلامة الإصلاحات.
### 20.30 قرار إغلاق مراجعة الملف

**اكتملت المراجعة الساكنة لـ `MyProject/miniaudio.h.orig` بنسبة 100%**، من بداية الملف حتى نهاية التنفيذ المولّد، مع مراجعة الترويسة والمقاطع السابقة ثم `dr_wav` و`dr_flac` و`dr_mp3`. يحتوي السجل الآن على 112 ملاحظة أولية (`CR-ORIG-0001..0112`)، منها الموروث من upstream ومنها الملاحظات المحلية؛ ولم يُعدّل أي سطر في ملف المصدر. آخر Blob SHA للمصدر هو `02d2a91841fbc1650f655457420434f6924a4745`.

هذا إغلاق للمراجعة الساكنة فقط: ما زالت جميع الملاحظات مفتوحة ما لم يُوثق إصلاحها والتحقق منه، ولم تُنفذ بعد اختبارات بناء أو تشغيل أو fuzzing. كما أن اكتمال مراجعة هذا الملف لا يعني اكتمال جرد المستودع؛ كان قد بقي 132 ملفاً لم يبدأ فحصها عند إغلاق ذلك القسم. العدد الحالي بعد مراجعات الوثائق والأدوات والملفات النصية المساندة هو 121، وفق القسم 31.

## 22. عدادات التقدم

- مجموع الملاحظات الفنية المسجلة عبر الملفات: **209** (96 خارج `.orig` + 113 في `.orig`)، بعد إضافة CR-ORIG-0113 في التدقيق اللاحق.

- الملفات الفريدة المدرجة: **148 / 148**.
- ملفات مفحوصة وفق معيار نوعها: **148 / 148 (100%)**.
- ملفات قيد الفحص: **0**.
- ملفات لم تبدأ مراجعتها: **0**.
- مراجعة مخرجات build/ المولّدة: **45 / 45 (100%)**؛ اكتملت المراجعة الساكنة لجميع العناصر المولّدة.
- ملاحظات الجرد الأولية: **6**.
- ملاحظات التدقيق الفني في CMakeLists.txt: **7**.
- ملاحظات التدقيق الفني في audio.h: **20**.
- ملاحظات التدقيق الفني في audio_internal.h: **8**.
- ملاحظات التدقيق الفني في audio_engine.cpp: **3**.
- ملاحظات التدقيق الفني في audio_dsp.cpp: **3**.
- ملاحظات التدقيق الفني في audio_legacy.cpp: **6**.
- ملاحظات التدقيق الفني في audio_tests.cpp: **3**.
- ملاحظات التدقيق الفني في audio_wasapi.cpp: **4**.
- ملاحظات التدقيق التفاضلي في miniaudio.h: **6**.
- ملاحظات التدقيق الأولية في miniaudio.h.orig: **112** (اكتملت المراجعة الساكنة؛ جميع الملاحظات مفتوحة حتى الإصلاح والتحقق).
- ملاحظات التدقيق الفني في miniaudio_fader_tests.c: **3**.
- ملاحظات التدقيق الفني في wasapi_auto_diagnostic_test.cpp: **11**.
- ملاحظات التدقيق الفني في wasapi_diagnostic_test.cpp: **5**.
- ملاحظات التدقيق الفني في wasapi_smoke_test.cpp: **3**.
- ملاحظات مراجعة README_AR.md: **5**.
- ملاحظات مراجعة REVIEW_REPORT_AR.md: **5**.
- ملاحظات سجل تغييرات WASAPI_AUTO_V2_CHANGELOG_AR.md: **1**.
- ملاحظات سكربت run-windows-wasapi-diagnostic.sh: **3**.

## 23. سجل جلسات المراجعة

| التاريخ | الملف/النطاق | ما تم إنجازه | نتيجة الجلسة |
|---|---|---|---|
| 2027-01-01 | الجرد الأولي للمستودع | جرد شجرتي main وV3، مقارنة اختلافات الفروع، حصر الملفات والمخرجات. | اكتمل الجرد الأولي. |
| 2027-01-01 | MyProject/CMakeLists.txt | مراجعة الأسطر 1–98، تتبع targets وcompile definitions والاعتماديات، مراجعة حدود CTest وربط المصادر ذات الصلة. | اكتمل 100%؛ 7 ملاحظات فنية مسجلة، ولم يُعدّل الكود. |
| 2027-01-01 | MyProject/audio.h | مراجعة الأسطر 1–177 وربط SoundBuffer/VoiceHandle/Engine/ambient/stats بدوال التنفيذ في audio_dsp.cpp وaudio_engine.cpp وaudio_legacy.cpp وaudio_internal.h. | اكتمل 100% ساكناً؛ 20 ملاحظة فنية مسجلة، ولم يُعدّل الكود. |
| 2027-01-01 | MyProject/audio_internal.h | مراجعة الأسطر 1–175 وربط الذرات والطوابير والملكية ومخزن retirement وBackendHost بملفات engine/DSP/WASAPI/tests. | اكتمل 100% ساكناً؛ 8 ملاحظات فنية مسجلة، ولم يُعدّل الكود. |
| 2027-01-01 | MyProject/audio_engine.cpp | مراجعة الأسطر 1–636، وتتبع submit/drain/handles/retirement/voice stealing/ambient/mix/initialize/shutdown، وربط مسارات DSP وWASAPI والواجهة العامة. | اكتمل 100% ساكناً؛ 3 ملاحظات جديدة مسجلة، ولم يُعدّل الكود أو تُشغّل اختبارات تنفيذية. |
| 2027-01-01 | MyProject/audio_dsp.cpp | مراجعة الأسطر 1–155، والتحقق من sinc table والتطبيع والنطاقات والطور وفهرسة mono/stereo وPCM والـ spatial gains والـ limiter، ومقارنة اختبارات DSP الحالية. | اكتمل 100% ساكناً؛ 3 ملاحظات مسجلة، وفحص عددي لجميع صفوف sinc، دون تعديل الكود أو تشغيل اختبارات جديدة. |
| 2027-01-01 | MyProject/audio_legacy.cpp | مراجعة الأسطر 1–98، وتتبع تحويل PCM والواجهات القديمة وAmbientCache وLRU والتهيئة والإغلاق والـ rendering، ومقارنة `testLegacyApi()` وتتبع مسار WASAPI render. | اكتمل 100% ساكناً؛ 6 ملاحظات جديدة، وتوسيع CR-AUDIOH-0017، دون تعديل الكود أو تشغيل اختبارات تنفيذية. |
| 2027-01-01 | MyProject/audio_tests.cpp | مراجعة الأسطر 1–485، وفحص CHECK/CHECK_NEAR ومساعدات الإشارة وRMS وجميع اختبارات validation/DSP/spatial/engine/ambient/legacy، ومقارنة الفجوات بالملاحظات السابقة. | اكتمل 100% ساكناً؛ 3 ملاحظات جديدة، وتحديث رابط تغطية CR-INTERNAL-0008، دون تشغيل الاختبارات أو تعديل كود. |
| 2027-01-01 | MyProject/audio_wasapi.cpp | مراجعة الأسطر 1–395، وتتبع COM/endpoint notifications/format parsing وPCM serialization وخيط WASAPI ودورة stream والأحداث والاستعادة، مع فحص برامج smoke/diagnostic المرتبطة. | اكتمل 100% ساكناً؛ 4 ملاحظات جديدة، ولم تُشغّل اختبارات على جهاز Windows ولم يتغير كود التنفيذ. |
| 2027-01-01 | MyProject/miniaudio.h | قراءة النسخة الحالية والمرجع كاملين (99,554/99,516 سطراً)، ومقارنة كاملة بمحاذاة مناطق الإضافة؛ تحليل كتل fader ذات المؤشر السالب، `set_fade_ex`، helper توقيت engine، handoff الذري، وتبعيات CMake/الاختبار. | اكتملت المراجعة التفاضلية للتغييرات المحلية 100%؛ 6 ملاحظات فنية مسجلة. المقاطع غير المعدلة ثبت تطابقها الحرفي مع `.orig`؛ لم تُشغّل اختبارات ولم يُعدّل كود المكتبة. |
| 2027-01-01 | MyProject/miniaudio_fader_tests.c | مراجعة الأسطر 1–83، وفحص CHECK وinitFader وجميع حالات future/already-started/extreme offsets، والتحقق من CMake/CTest وتعريف MA_NO_ENGINE. | اكتمل 100% ساكناً؛ 3 ملاحظات جديدة، دون تشغيل الاختبارات أو تعديل كود الاختبار. |
| 2027-01-01 | MyProject/wasapi_auto_diagnostic_test.cpp | مراجعة الأسطر 1–613، وتتبع COM/MMDevice notifications وLogger وendpoint snapshots وjack capability وpeak meter وengine stats وتصنيف النتيجة والتنظيف، والتحقق من عقود callback الرسمية. | اكتمل 100% ساكناً؛ 10 ملاحظات فنية جديدة، ولم يُشغّل على Windows ولم يتغير كود الاختبار. |
| 2027-01-01 | MyProject/wasapi_diagnostic_test.cpp | مراجعة الأسطر 1–350، وتتبع initialize/playback والـ baseline والمراحل اليدوية الثلاث، one-shot probe وrecovery deltas وhealth/result/exit code والـ cleanup، ومقارنة نقاط التصميم مع V3 auto test. | اكتمل 100% ساكناً؛ 4 ملاحظات جديدة، وتوسيع CR-AUTODIAG-0009 وCR-INTERNAL-0006، دون تشغيل على Windows أو تعديل كود. |
| 2027-01-01 | MyProject/wasapi_smoke_test.cpp | مراجعة الأسطر 1–154، والتحقق من توليد PCM stereo/mono والحسابات والعينة، initialize، 2D/3D playback وupdateVoice وlow-pass، نافذة hot-swap وشروط final stats/exit code. | اكتمل 100% ساكناً؛ 3 ملاحظات جديدة، وتوسيع CR-DIAG-0004، دون تشغيل على Windows أو تعديل كود. |
| 2027-01-01 | MyProject/miniaudio.h.orig (مرحلة أولية) | التحقق من ترويسة الإصدار/الترخيص، مقارنة الملف مع upstream `mackron/miniaudio` ref `0.11.26`، وتصنيف مناطق الاختلاف؛ مراجعة MA_SIZE_MAX/checked-size helpers وOpenSL/notification helpers وCoreAudio tracking وحساب OSS، ثم تتبع native POSIX semaphore وjob queue في local/upstream. | اكتُشف أن `.orig` ليست نسخة pristine رغم banner v0.11.26؛ بدأت المراجعة التفصيلية لمجموعات التغييرات. 3 ملاحظات أولية مسجلة؛ الملف ما زال قيد الفحص. |
| 2027-01-01 | MyProject/miniaudio.h.orig (Windows WASAPI tranche) | مراجعة callbacks الخاصة بتغيير حالة الجهاز/default endpoint، وحماية rerouteLock، وWAVEFORMATEXTENSIBLE probing، ودورة start/stop/Reset/cleanup، ومقارنة النقاط الحساسة مع upstream 0.11.26 وعقود Microsoft. | أضيفت 5 ملاحظات أولية أخرى (CR-ORIG-0004..0008)، وفُصلت الحمايات المحلية السليمة عن العيوب الموروثة. الملف ما زال قيد الفحص ولم تُشغّل اختبارات. |
| 2027-01-01 | MyProject/miniaudio.h.orig (DirectSound + WinMM tranche) | مراجعة DirectSound buffer-size helpers وcapture/playback initialization وdata loop Lock/Unlock، ثم WinMM heap layout/headers/Prepare/Start/Stop/Read/Write/Uninit؛ مقارنة الفروق المحلية مع upstream `0.11.26`، وتتبع generic start-state rollback. | أضيفت 7 ملاحظات أولية (CR-ORIG-0009..0015)، كلها موروثة في المقاطع المتطابقة مع upstream؛ تحقّق سلامة hardening المحلي لحدود DWORD/size_t في المقاطع المفحوصة. الملف ما زال قيد الفحص ولم تُشغّل اختبارات. |
| 2027-01-01 | MyProject/miniaudio.h.orig (ALSA tranche) | مراجعة حساب poll descriptors + eventfd وترتيب الفهارس، poll/revents/wakeup/read/write، start/stop، والتهيئة المزدوجة مع تتبع generic device init failure؛ مقارنة start/stop/init/poll مع upstream `0.11.26` وتحقق عقود ALSA الرسمية. | أضيفت 4 ملاحظات أولية (CR-ORIG-0016..0019)، وتوسيع CR-ORIG-0008 ليشمل partial start في ALSA. كل العيوب المسجلة موروثة من upstream؛ حساب حجم poll descriptors المحلي سليم في الجزء المفحوص. الملف ما زال قيد الفحص ولم تُشغّل اختبارات. |
| 2027-01-01 | MyProject/miniaudio.h.orig (PulseAudio tranche) | مراجعة buffer attr size calculations، PCM byte/frame conversion، read/write callbacks، holes/peek/drop، begin_write/write contract، stream init error labels، cork/start/stop وmainloop data loop؛ مقارنة الفروق المحلية مع upstream `0.11.26` وتحقق وثائق PulseAudio. | أضيفت 3 ملاحظات أولية (CR-ORIG-0020..0022)، وتوسيع CR-ORIG-0008 ليشمل partial start في PulseAudio. local buffer attr/bpf hardening سليم؛ الملف ما زال قيد الفحص ولم تُشغّل اختبارات. |
| 2027-01-01 | MyProject/miniaudio.h.orig (JACK tranche) | مراجعة dynamic error callback global، helpers checked-size لـ PCM/port arrays، buffer-size callback، process callback، device init/start/stop وport enumeration/connection، ومقارنة مع upstream `0.11.26` وعقود JACK الرسمية. | أضيفت 5 ملاحظات أولية (CR-ORIG-0023..0027)، وفُصل التغيير المحلي global callback عن عيوب upstream. الملف ما زال قيد الفحص ولم تُشغّل اختبارات. |
| 2027-01-01 | MyProject/miniaudio.h.orig (CoreAudio tranche) | مراجعة process-global device tracking وlistener registration/removal، reentrant notifications، dynamic library lifetime، AudioUnit SetProperty/init/reinit/start/stop/uninit، AudioBufferList allocation/resize، input callback، stopEvent وCFString/AVAudioSession paths؛ مقارنة مع upstream `0.11.26` وعقود Apple. | أضيفت 13 ملاحظة أولية (CR-ORIG-0028..0040)، جميعها موروثة من upstream. local checked-size helpers لـ AudioBufferList/tracked-device array بدت سليمة. الملف ما زال قيد الفحص ولم تُشغّل اختبارات. |

| 2027-01-02 | MyProject/miniaudio.h.orig (Null + Web Audio tranche) | مراجعة Null init/operation thread/start/stop/uninit، ومقارنة دوال Null الأربع عشرة بالـ upstream؛ ثم Web Audio ScriptProcessor/AudioWorklets/getUserMedia/context listeners/uninit/Promise lifecycle، ومقارنة الدوال المعدلة مع upstream. | أضيفت 11 ملاحظة أولية (CR-ORIG-0066..0076)، وتوثيق checked-size المحلي السليم، مع تسجيل مخاطر browser/Emscripten التي تتطلب runtime validation. لم تُشغّل اختبارات Null أو Browser/Emscripten ولم يتغير كود مصدر. |
| 2027-01-02 | MyProject/miniaudio.h.orig (Decoders tranche) | مراجعة decoder wrapper/init/read/seek/full decode، وWAV 24-bit conversion، وFLAC prediction/Rice/seek، وMP3 frame matching/end tags/PCM conversion، وstb_vorbis push/pull/read/seek؛ مقارنة الدوال المتغيرة مع upstream 0.11.26 والتحقق من عقود FLAC وAPEv2 وstb_vorbis. | أضيفت 3 ملاحظات أولية (CR-ORIG-0077..0079): FLAC 64-bit prediction truncation وVorbis null-output forward seek وint sample-count overflow. تم توثيق إصلاحات محلية سليمة في decoder/WAV/FLAC/MP3؛ لم تُشغّل اختبارات ولم يتغير كود مصدر. |
| 2027-01-02 | MyProject/miniaudio.h.orig (Resource Manager tranche) | مراجعة init/uninit والـ job queue/worker threads، وBST/refcount والتسجيل، وData Buffer/Decoder/Connector، وData Stream pages/map/unmap/seek، ومعالجات الوظائف؛ مقارنة المسارات ذات الصلة مع upstream 0.11.26. | أضيفت 14 ملاحظة أولية (CR-ORIG-0080..0093) تشمل rollback/queue-full/order gaps، notification init، أخطاء stream read/seek، وتصادم hash الاسم؛ تم توثيق checked-size والصفحات/cleanup/order hardening المحلي السليم. لم تُشغّل اختبارات أو بناء ولم يتغير كود مصدر. |
| 2027-01-02 | MyProject/miniaudio.h.orig (Node Graph tranche) | مراجعة stack/checked-size والـ graph init/read/time، وInput/Output Bus attach/detach والتزامن، وnode heap/init/uninit/state/time، وعقد Data Source/Splitter/filters/delay؛ مقارنة الفروق مع upstream 0.11.26. | أضيفت 5 ملاحظات أولية (CR-ORIG-0094..0098) تشمل نقل attachment تحت قفل الحافلة الخطأ، السماح بدورات recursive، تسرب heaps المرشحات عند فشل node init، وقبول states غير صالحة ونقص null guards. تم توثيق checked-size والـ stack والـ graph clock hardening المحلي السليم؛ لم تُشغّل اختبارات أو بناء ولم يتغير كود مصدر. |
| 2027-01-02 | MyProject/miniaudio.h.orig (Engine tranche) | مراجعة Engine node processing/init/uninit، وengine/device/resource-manager lifecycle، والمستمعين، وتشغيل الأصوات المضمنة، وsound/data-source init، والـ seek/time/fade/pitch/range والـ sound-group wrappers؛ مقارنة الدوال المتغيرة مع upstream 0.11.26. | أضيفت 10 ملاحظات أولية (CR-ORIG-0099..0108): تسرب موارد عند فشل attach، خطأ اختيار listener الافتراضي، اختلاف وحدة ساعة seek، فقد طلب seek/fade عند التزامن، ابتلاع seek failure، نقص null guards، قبول pitch غير منتهٍ، وتجاهل range/loop validation. تم توثيق local time-conversion hardening وتنظيف RM عند فشل start كتحسينات؛ لم تُشغّل اختبارات أو بناء ولم يتغير كود مصدر. |
| 2027-01-02 | MyProject/miniaudio.h.orig (Auto Generated tranche) | مطابقة أجسام دوال `dr_wav` و`dr_flac` و`dr_mp3` مع upstream 0.11.26؛ فحص AIFF SSND وWAVE RIFF/LIST metadata، FLAC predictor/Rice/SIMD/seek، وMP3 frame sync وID3v1/APEv2/Lyrics3v2 وfloat-to-s16؛ مع التمييز بين دوال MP3 ذات الأسماء المتشابهة. | أضيفت 4 ملاحظات أولية (CR-ORIG-0109..0112): حساب AIFF SSND/حجم رأسها، تضييق seek count في LIST، شرط RIFF أدنى فارغ، وفحص fileSize metadata غير المرتبط بموضع cursor. تم توثيق التغييرات المحلية السليمة في WAV/FLAC/MP3، ولم تتكرر CR-ORIG-0077. لم تُشغّل اختبارات أو بناء ولم يتغير كود مصدر. |
| 2027-01-01 | MyProject/miniaudio.h.orig (AAudio + OpenSL tranche) | مراجعة stream builder/init/uninit، error callbacks وreroute jobs، device start/stop، OpenSL buffer queues وformat enumeration وPCM mapping وglobal engine/library lifetime؛ مقارنة مع upstream 0.11.26 ومراجعة عقود Android NDK. | أضيفت 14 ملاحظة أولية (CR-ORIG-0052..0065)، منها partial-init leak وduplex reroute/rollback في AAudio، وformat/rate/start-stop/queue lifecycle/race في OpenSL. تمت مراجعة التغييرات المحلية الخاصة بالـ checked buffer sizing؛ لم تُشغّل اختبارات Android ولم يتغير كود مصدر. |
| 2027-01-01 | MyProject/miniaudio.h.orig (sndio + OpenBSD audio4 + OSS tranche) | مراجعة device info وread/write/start/stop وcontext dynamic linking وduplex init، تنسيق audio_swpar والـ period units، OSS format masks وfragment request، parser للـ device IDs؛ مقارنة المواضع ذات الصلة مع upstream `0.11.26` وعقود OpenBSD/OSS الرسمية. | أضيفت 11 ملاحظة أولية (CR-ORIG-0041..0051)، وامتدت CR-ORIG-0018 لتشمل sndio وOSS. لم يظهر regression محلي جديد في المجموعة؛ التحسينات المحلية checked-size بدت سليمة في النطاق. الملف ما زال قيد الفحص ولم تُشغّل اختبارات أو يُعدّل كود مصدر. |
| 2027-01-02 | MyProject/README_AR.md | مراجعة الأسطر 1–79 ومطابقة ادعاءات المكونات والاعتماد على miniaudio وتعليمات البناء وسلامة PCM ومسارات تشخيص WASAPI مع CMake والمصادر وسكربت التشغيل وسجلات Windows المتاحة. | اكتملت المراجعة الساكنة 100%؛ أضيفت 5 ملاحظات CR-README-0001..0005، ووُسّع INV-0002 لتوثيق تعارض V2/V3 في سجل التشغيل. لم يُعدّل README أو أي ملف مصدر، ولم تُشغّل اختبارات جديدة. |
| 2027-01-02 | MyProject/REVIEW_REPORT_AR.md | مراجعة الأسطر 1–106 ومطابقة الإصلاحات المعلنة مع REPAIR_CHANGES.diff والكود والاختبارات؛ مراجعة ادعاءات miniaudio والبناء وCI ونتائج Linux/Windows وسجل الأرشيف. | اكتملت المراجعة الساكنة 100%؛ أضيفت 5 ملاحظات CR-REPORT-0001..0005، وتم ربط ملاحظات PCM ومسار اختبار WASAPI بالملاحظات السابقة دون تكرار جذرها. لم يُعدّل التقرير أو ملفات المصدر، ولم تُشغّل اختبارات جديدة. |
| 2027-01-02 | WASAPI_AUTO_V2_CHANGELOG_AR.md | مطابقة جميع ادعاءات changelog مع مصدر V2 على main SHA 03221f7893a8، وملف audio_wasapi.cpp وسجلات البناء والتشغيل. | اكتملت المراجعة؛ أضيفت CR-V2CHANGE-0001 حول عدم قدرة V2 على معرفة ما إذا كان التعريف يدعم كشف وجود القابس؛ رُبطت ادعاءات CI/Linux/Peak Meter بالملاحظات الموجودة. |
| 2027-01-02 | WASAPI_AUTO_V3_CHANGELOG_AR.md | مطابقة IKsJackDescription2 وJackCapabilities وتصنيف UNKNOWN/UNRELIABLE وINCONCLUSIVE مع مصدر V3 SHA 162355022b35 وسجل 205244. | اكتملت المراجعة؛ لم تضاف ملاحظة مكررة، وتم توسيع CR-AUTODIAG-0004 بدليل property-only false positive في نتيجة V3. |
| 2027-01-02 | tools/README_WINDOWS_TEST_AR.md وtools/run-windows-wasapi-diagnostic.sh | مراجعة دليل Windows كاملاً (116 سطراً) وسكربت التشغيل (158 سطراً)، ومطابقة الأوامر والـ targets والـ CTest والملخص مع سجلات Windows. | اكتملت المراجعة؛ أضيفت CR-SCRIPT-0001..0003، وتم توسيع CR-README-0001 لتوثيق التباس الاختبار التفاعلي مقابل الآلي. |
| 2027-01-02 | ملفات patch/diff والبصمات والأصول المرجعية النصية | مراجعة V2 MinGW patch وREPAIR_CHANGES.diff وpatch.log وORIGINAL_ARCHIVE_SHA256 وPROJECT_SHA256SUMS وreference_artifacts README/SHA256SUMS. | اكتملت المراجعة النصية؛ تمت مطابقة إصلاحات التقرير الستة. بقي التحقق المستقل من archive entries والبصمات الفعلية للأصول الثنائية مفتوحاً؛ راجع CR-REPORT-0001 و0003 و0004 وINV-0004. |
| 2027-01-02 | أدلة تشغيل WASAPI على main والفرع الحالي | مراجعة الملخصات المتاحة وملفات runtime الأساسية لجولات 184050 و190635 و195720 و200541 و203846 و203948 و204714 و205244. | خمس جولات لها summary مكتمل وثلاث محاولات غير مكتملة؛ النتائج والقيود مفصلة في القسم 30. بعض ملفات bundle والـ build artifacts الثنائية لم تُفحص سطراً بسطر ولا تُحتسب ضمن 27 ملفاً مكتملاً. |
| 2027-01-02 | مخرجات CMake/Ninja المولّدة (الدفعة 1: 19 ملفاً) | مراجعة CMakeCache وcompiler/system metadata وCompilerId templates وConfigureLog وNinja graph وCTest/Dart/install metadata وسجل LastTest. | اكتملت مراجعة 19/45 ملفاً مولّداً؛ تأكدت إعدادات Windows x64 وGCC/G++ 16.2.0 وC11/C++17 الفعليين، ووجدت LastTest.log موثقاً 10,690 check دون فشل؛ لم تُشغّل اختبارات جديدة ولم تتغير ملفات المصدر. |
| 2027-01-02 | Object/Executable في جذر MyProject (8 عناصر) — الفحص الأولي | فحص COFF/PE headers وAMD64 architecture وsections/imports وبعض compiler/runtime strings؛ مقارنة Blob SHAs مع reference_artifacts وbuild outputs. | اكتمل الفحص الجنائي الأولي فقط في هذه الجلسة التاريخية؛ واستُكمل لاحقاً في المجموعة K/القسم 38، مع إبقاء قيد provenance في INV-0005. لم يُشغّل أي ملف. |
| 2027-01-02 | reference_artifacts/ (10 ملفات) | قراءة README وmanifest وسحب الثنائيات الثمانية والتحقق الحسابي من SHA-256 لكل العناصر التسعة في القائمة، ومطابقة قيم README/manifest في PROJECT_SHA256SUMS. | اكتملت المجموعة 10/10؛ 9/9 إدخالات المرجع و10/10 إدخالات المشروع الخاصة بالمجموعة تطابقت؛ بقي provenance من MyProject.rar غير محسوم؛ لم تُشغّل أي ملفات. |
| 2027-01-02 | نتائج الاختبارات الإضافية على main — الجولات 203846/203948/204714/205244 (33 ملفاً) | مراجعة البيئة وconfigure/build وCTest وruntime وPnP snapshots وbundles؛ فصل V2 وV3 والتحقق من Capture/property notifications وPeak Meter attribution. | اكتملت المجموعة J 33/33؛ أُضيف CR-AUTODIAG-0011 ووُسّع CR-AUTODIAG-0004؛ لم تُشغّل اختبارات جديدة ولم تتغير ملفات مصدر. |
| 2027-01-02 | ثنائيات جذر MyProject — المجموعة K (8 ملفات) | إعادة فحص COFF/PE metadata وsymbols/imports/debug sections والـ timestamps؛ مراجعة Git histories للنسخ الجذرية والمرجعية والمصادر؛ مطابقة SHA-256 وBlob SHAs وتتبع CMake/build.ninja وLastTest.log. | اكتملت المراجعة الساكنة 8/8 وفق نوعها. ثبت تطابقها بايتياً مع reference_artifacts، لكن source/build provenance والأرشيف الأصلي غير مثبتين؛ بقي INV-0005 مفتوحاً. لم يتم تشغيل ملفات أو build/CTest جديدة ولم تتغير ملفات المصدر. |
| 2027-01-02 | نتائج اختبارات branch V3 — الجولات 184050/190635/195720/200541 (27 ملفاً) | مراجعة البيئة وPnP وconfigure/build وCTest وV1 interactive runtime وV2 auto runtime وsummary/upload bundle؛ مطابقة المصادر ذات الصلة وتدفق مراحل D/S. | أُغلقت 27/27 ملفاً؛ أضيفت CR-DIAG-0005 حول السماح بتسجيل reconnect بعد skip disconnect؛ تم توثيق 2 build failures ونتيجتي V1/V2 غير حاسمتين للـ hotplug؛ لا اختبارات جديدة ولا تغييرات source. |
| 2027-01-02 | مخرجات CMake/Ninja المولّدة (الدفعة 2: 26 ملفاً) | تحليل بقية ABI/CompilerId PE probes، وجميع COFF objects، وملفات قواعد Ninja والـ cache marker، ومكتبات GNU archives، وملفات PE النهائية. | اكتملت مراجعة 45/45 من build/؛ ثبت فصل native/headless وربط اختبارات audio_tests بمكتبة Headless؛ لم يتم تشغيل أي ملف أو اختبار ولم تتغير المصادر. |

## 24. قواعد الحفاظ على السجل

1. لا نحذف الملاحظات بعد الإصلاح؛ نحدّث الحالة ونضيف دليلاً على الإصلاح.
2. لا تعني حالة [x] أن جميع ملاحظات الملف قد أُصلحت؛ إنها تعني أن مراجعة الملف وتسجيل كل ما أمكن إثباته قد اكتملت.
3. إذا تغير ملف بعد فحصه, تعود حالته إلى **قيد الفحص** أو **لم يبدأ** بحسب حجم التغيير، ويُسجل Blob SHA الجديد.
4. لا نعلن اكتمال ملف اعتماداً على نجاح البناء وحده.
5. لا ندمج تغييرات على `main` أو PR V3 أثناء مرحلة الجرد والمراجعة إلا بقرار منفصل موثق.
6. لا ننتقل إلى إعداد V4 حتى ننتهي من تدقيق الملفات ذات الصلة، وفرز الملاحظات، وتحديد الإصلاحات والتحقق المطلوب.


## 25. المراجعة الساكنة لـ README_AR.md

**هوية الملف:** MyProject/README_AR.md  
**Blob SHA:** 4f9c938bcde660ce78e329d739d154b07cd0f5c2  
**النطاق:** الأسطر 1–79 كاملة.  
**الحالة:** اكتملت المراجعة الساكنة 100%.  
**النتيجة:** 5 ملاحظات توثيقية جديدة (CR-README-0001..0005). لا تثبت هذه الملاحظات خللاً في محرك الصوت بذاتها؛ لكنها تكشف مواضع قد تؤدي إلى تشغيل اختبار غير مقصود، أو تفسير غير صحيح للنتيجة، أو فهم غير دقيق لعقد الذاكرة وقياس الجاك/الإشارة.

### 25.1 خلاصة المطابقة

- تطابق وصف CMake 3.20+ وC11/C++17 مع CMakeLists.txt، كما تطابق تهيئة WASAPI على Windows ووضع offline rendering على الأنظمة غير Windows مع تعريفات البناء.
- تتضمن CMakeLists.txt أهداف wasapi_smoke_test وwasapi_diagnostic_test وwasapi_auto_diagnostic_test على Windows، لكنها تسجل في CTest اختبارين فقط: audio_engine_tests وminiaudio_fader_tests.
- سكربت tools/run-windows-wasapi-diagnostic.sh يبني أهداف التشخيص الثلاثة والاختبارين غير المتصلين، ثم يشغّل CTest ويشغّل wasapi_auto_diagnostic_test.exe فقط. لا يشغّل wasapi_diagnostic_test.exe التفاعلي ولا wasapi_smoke_test.exe.
- لم يظهر تضمين مباشر لـ miniaudio.h في audio.h أو audio_internal.h أو ملفات audio_*.cpp أو audio_tests.cpp المفحوصة. يستخدم محرك المشروع المخصص مسار WASAPI مستقلاً، بينما اختبار fader يختبر الترويسة منفصلاً.
- عنوانا miniaudio.h وminiaudio.h.orig يحملان علامة الإصدار v0.11.26. هذا يؤكد الإصدار المعلن في رأسي الملفين، لكنه لا يثبت وحده منشأ كل ملف أو أن .orig نسخة upstream نظيفة.
- وصف patch.log كسجل تاريخي صحيح في حدود ما ظهر من محتواه؛ فهو يتضمن مخرجات أداة patch مثل patching file وHunk succeeded، وليس ملف patch موحداً مستقلاً قابلاً لإعادة التطبيق.
- عقد SoundBufferView يذكر صراحةً أن overloads تنسخ PCM على خيط المستدعي قبل الرجوع، والتنفيذ ينسخ البيانات إلى SoundBuffer. لذلك لا يلزم إبقاء PCM الأصلي حياً أو ثابتاً طوال فترة تشغيل الصوت العادي عبر View overload. لكن cache registration وlegacy ambient cache يستخدمان عنوان المصدر وأبعاده كهوية؛ وإعادة استخدام العنوان نفسه لمحتوى مختلف لها خطر مستقل مسجل في CR-AUDIOH-0017.
- فحص الجاك في V3 صحيح في اشتراط JACKDESC2_PRESENCE_DETECT_CAPABILITY قبل تفسير IsConnected. لكن طريقة جمع البيانات أضيق مما قد يفهم من الصياغة الحالية: يجري الاستعلام عن مقابس جهاز الإخراج الافتراضي لدور eConsole أثناء عينات المراقبة، وليس عبر callback خاص بكل جاك في كل endpoint.
- نتيجة Windows الموجودة في المسار test-results/windows-wasapi-20270101-200541/ هي نتيجة V2؛ يبدأ سجل runtime فيها بـ TEST_FORMAT=WASAPI_AUTO_DIAGNOSTIC_V2. المصدر الحالي على فرع المراجعة يطبع V3. تمت إضافة هذه الحقيقة إلى INV-0002، ويجب عدم استعمال هذه الجولة كدليل V3.

### 25.2 سجل الملاحظات

| المعرّف | الموقع | التصنيف / الأولوية / الثقة | الدليل والتحفظ والأثر | الإصلاح المبدئي والتحقق | الحالة |
|---|---|---|---|---|---|
| CR-README-0001 | README الأسطر 48–56 و71–77؛ tools/run-windows-wasapi-diagnostic.sh؛ CMakeLists.txt | التباس في وصف مسار الاختبار / متوسطة / مؤكدة | يعرض README أولاً wasapi_diagnostic_test.cpp بوصفه اختباراً تفاعلياً، ثم يوجه القارئ إلى السكربت نفسه. لكن السكربت يبني wasapi_diagnostic_test ولا يشغله؛ التنفيذ الفعلي بعد CTest هو wasapi_auto_diagnostic_test.exe فقط. كما أن wasapi_smoke_test.exe يُبنى ولا يُشغّل، وCTest ينفذ اختبارين offline فقط. قد يظن القارئ أن الأمر المذكور سينفذ مراحل D/S اليدوية، أو أن السكربت شغّل smoke test. | افصل تعليمات الاختبار التفاعلي عن الآلي. أضف أمراً صريحاً لتشغيل build/windows-wasapi-diagnostic/wasapi_diagnostic_test.exe بعد البناء، واذكر أن السكربت الحالي يشغّل الاختبار الآلي V3 وCTest فقط، وأن smoke test يُبنى فقط ما لم يُشغّل صراحةً. عند مراجعة tools/README_WINDOWS_TEST_AR.md، طابق تعليماته مع السلوك الفعلي للسكربت. تحقق لاحقاً بتشغيل كل مسار منفصلاً وتوثيق ملف السجل الناتج. | مفتوحة — توثيق وإجراءات تشغيل. |
| CR-README-0002 | README السطر 39؛ audio.h تعليق SoundBufferView؛ audio_engine.cpp دالة resolve() وoverloads الخاصة بـ View؛ audio_dsp.cpp نسخ PCM؛ audio_internal.h SoundKey | صياغة قد تعطي عقد عمر/ثبات أوسع من التنفيذ / منخفضة / مؤكدة | عبارة الحفاظ على ثبات PCM طوال استخدام SoundBufferView قد تُفهم على أن بيانات المصدر يجب أن تبقى ثابتة طوال التشغيل. الواجهة والتنفيذ يثبتان أن View overload ينسخ PCM تزامنياً قبل الرجوع؛ المطلوب أن تكون البيانات صالحة للقراءة أثناء النداء فقط في هذا المسار. التحفظ: registerLegacySound وخرائط الهوية تستخدم pointer + count + rate + channels، وlegacy AmbientCache يستخدم pointer + bytes، لذلك إعادة استخدام العنوان نفسه لمحتوى آخر قد تعيد بيانات مخزنة قديمة. هذا الجانب موثق أصلاً في CR-AUDIOH-0017 وCR-LEGACY-0002/0003 ولا نكرر جذره كعيب جديد هنا. | أعد صياغة الفقرة لتفصل بين عمر المصدر أثناء النسخ وبين هوية cache: View العادي يحتاج buffer صالحاً خلال النداء؛ وبعد النسخ يملك المحرك النسخة. أما التسجيل/cache فيحتاج سياسة هوية وإبطال صريحة، ويجب عدم إعادة استخدام pointer key لمحتوى مختلف قبل unregister/clear أو تحديث آلية الهوية. اختبر buffer يتغير بعد رجوع play عبر View لإثبات استقلال النسخة، واختبر إعادة استخدام عنوان cache للتأكد من invalidation. | مفتوحة — توضيح عقد API مع إحالة إلى ملاحظة تنفيذية قائمة. |
| CR-README-0003 | README الأسطر 65–67 و79؛ wasapi_auto_diagnostic_test.cpp دوال getJackTelemetry() وgetDefaultEndpointPeak() وlogEngine() وحلقة المراقبة | تعميم غير دقيق لنطاق/تواتر رصد الجاك / متوسطة / مؤكدة | getDefaultEndpointPeak() يحصل على default render endpoint لدور eConsole ثم يستدعي getJackTelemetry() لهذا الجهاز وحده. يجري logEngine() أثناء baseline وكل عينة زمنية تقريباً مرة بالثانية. لا يوجد اشتراك مستقل في callback لكل تغيّر jack، ولا تُستعلم مقابس جميع Render Endpoints. بالتالي لا يصح الوعد بأن كل تغيّر jack يبلّغ عنه التعريف سيسجل تلقائياً؛ قد يفوت البرنامج تغيّراً عابراً يحدث بين عينتين، أو تغيراً على endpoint غير الافتراضي/غير eConsole. إشعارات IMMNotificationClient تخص endpoint state/add/remove/default/property وليست إشعاراً عاماً لكل jack. | وضّح أن jack telemetry تخص جهاز eConsole الافتراضي وتُسحب دورياً أثناء المراقبة، وأنها لا تضمن التقاط كل انتقال عابر. إن كان المطلوب تغطية أوسع، فادرس تعداد جميع endpoints النشطة وجمع الجاك لكل واحد، مع مراعاة الكلفة والموارد وأخطاء تعريفات الأجهزة؛ ولا تعد بوجود jack event callback عام قبل إثبات توفره. تحقق بجهازين أو أكثر وبانتقال أقصر من فترة العينة. | مفتوحة — حدود تغطية القياس والتوثيق. |
| CR-README-0004 | README السطر 79؛ IAudioMeterInformation::GetPeakValue | وصف موضع القياس باعتباره ثابتاً في كل العتاد / متوسطة / مؤكدة وفق وثائق API | القول إن Peak Meter يقيس دائماً داخل Windows قبل المحول/المقبس أوسع من عقد الواجهة. وثائق Microsoft تذكر أن الواجهة تستخدم peak meter عتادياً إذا كان المحول يوفره، وإلا ينفذ Windows Audio Engine مقياساً برمجياً؛ وGetPeakValue يعيد القيمة القصوى خلال فترة الجهاز السابقة. لا يثبت أي من المسارين وحده أن الصوت وصل فعلياً إلى سماعة أو كان مسموعاً. | استبدل تحديد موضع القياس المطلق بصياغة تقول إن نقطة القياس تعتمد على تنفيذ المحول/المسار، وقد تكون عتادية أو برمجية، وإن Peak Meter لا يثبت خروج الصوت من السماعة أو سماعه. تحقق من نص API الرسمي عند أي تحديث لاحق: https://learn.microsoft.com/en-us/windows/win32/api/endpointvolume/nn-endpointvolume-iaudiometerinformation و https://learn.microsoft.com/en-us/windows/win32/api/endpointvolume/nf-endpointvolume-iaudiometerinformation-getpeakvalue. | مفتوحة — دقة الوصف الفني. |
| CR-README-0005 | README السطر 77؛ السكربت عند حساب OVERALL_RESULT؛ wasapi_auto_diagnostic_test.cpp شرط healthy وAUTOMATIC_RESULT | احتمال تفسير نجاح الاختبار الأساسي كنجاح hot-plug/recovery / متوسطة / مؤكدة | السكربت يكتب OVERALL_RESULT=BASIC_TESTS_PASS عندما تنتهي اختبارات CTest وملف auto diagnostic بكود خروج صفر. لكن البرنامج الآلي يعيد 0 إذا كانت حالة المحرك الأساسية سليمة: initialized/backendRunning/renderedFrames/droppedCommands. يمكن أن تكون AUTOMATIC_RESULT=INCONCLUSIVE_NO_OS_TRANSITION_OBSERVED_DURING_WINDOW مع ذلك، لأن عدم حدوث انتقال endpoint لا يجعل البرنامج يعيد فشلاً. لذلك عبارة BASIC_TESTS_PASS لا تعني أن hot-plug أو recovery اختُبر أو نجح. كما أن سجل الجولة الحالية في مجلد 20270101-200541 هو V2، وليس V3. | أضف وصفاً صريحاً لمستويات النتيجة: نجاح CTest/التهيئة/استمرار backend هو نجاح أساسي؛ انتقال endpoint/recovery له نتيجة مستقلة، وINCONCLUSIVE ليست PASS لاختبار hot-plug. يفضل أيضاً أن يحتفظ الملخص بحقول منفصلة لتجنب اختزال النتيجة في OVERALL_RESULT واحد. تحقق بحالة لا يحدث فيها انتقال، وحالة transition دون recovery، وحالة transition يتبعه recovery، وتحقق من تفسير كل واحدة. | مفتوحة — دلالة النتائج وإمكان إساءة تفسيرها. |

### 25.3 تحفظات مفتوحة وليست أخطاء مثبتة

1. README يقول إن النسخة مراجعة ومصححة من MyProject.rar، ويصف miniaudio.h.orig وبعض الملفات الثنائية بأنها من الأرشيف. لم تتم في هذه الجولة مطابقة هذه الادعاءات مع الأرشيف الأصلي نفسه. يجب التحقق منها عند مراجعة ORIGINAL_ARCHIVE_SHA256.txt وREPAIR_CHANGES.diff وreference_artifacts/ وسجل الاستعادة؛ لا نصنفها حالياً كادعاءات خاطئة.
2. تطابق banner الإصدار v0.11.26 في رأسي miniaudio.h وminiaudio.h.orig لا يثبت أن .orig نسخة upstream pristine؛ سجل القسم 20 يبين وجود اختلافات محلية وموروثة. يجب إبقاء معنى كلمة «الأصلي» مقصوراً على ملف المقارنة الوارد في الأرشيف حتى تكتمل مطابقة provenance.
3. لم تُشغّل أي أوامر بناء أو CTest أو WASAPI في جلسة مراجعة README هذه. نتائج Windows المخزنة هي أدلة تاريخية، ويجب ربط كل واحدة بمصدرها ونسخة test binary قبل الاستناد إليها.
4. عند إغلاق مراجعة README لم تكن وثيقة tools/README_WINDOWS_TEST_AR.md قد خضعت بعد لمراجعة مستقلة؛ اكتملت تلك المراجعة لاحقاً في القسم 29، وأُبقي هذا السطر كتسلسل تاريخي.
5. لا يعني إغلاق README أن المشكلات التي تشير إليها قد أُصلحت؛ هذا إغلاق للمراجعة الساكنة والتوثيق فقط، وجميع الملاحظات الخمس مفتوحة.

### 25.4 حدود المراجعة والإغلاق

تمت مطابقة ادعاءات README مع CMakeLists.txt وواجهات audio.h والبنية الداخلية والتنفيذ ومسارات WASAPI وسكربت التشغيل وسجل V2 الموجود. لم يُجر تدقيق جديد لكل ملف مصدر؛ استُخدمت الملفات التي سبق إغلاق مراجعتها كأدلة مرجعية. لم تُجر اختبارات تنفيذية أو اختبار عتاد في هذه الجلسة. Blob README لم يتغير، ولم يُعدّل أي ملف مصدر.

## 26. المراجعة الساكنة لـ REVIEW_REPORT_AR.md

**هوية الملف:** MyProject/REVIEW_REPORT_AR.md  
**Blob SHA:** 7edb82cfa5396024c9507e03e6723884b6b4e0e2  
**التاريخ المدوّن في التقرير:** 2027-01-01  
**النطاق:** الأسطر 1–106 كاملة.  
**الحالة:** اكتملت المراجعة الساكنة 100%.  
**النتيجة:** 5 ملاحظات جديدة (CR-REPORT-0001..0005)، بالإضافة إلى ربط مواضع من التقرير بالملاحظات السابقة CR-README-0001/0002 وCR-SMOKE-0001..0003 دون إنشاء ملاحظات مكررة لجذور سبق توثيقها.

### 26.1 خلاصة المطابقة مع الإصلاحات والمصدر

- تمت مطابقة قائمة الإصلاحات الستة في التقرير مع REPAIR_CHANGES.diff والمصدر الحالي. تغييرات flushOneShotsPending وnull-owner ambient موجودة في audio_engine.cpp؛ ومعالجة bad_alloc/length_error موجودة في SoundBuffer::create وregisterLegacySound؛ وفحص نتيجة resolve قبل إرسال ambient موجود؛ وتحسينات إنشاء/حجز الأصوات والتحقق من updateVoice موجودة في wasapi_smoke_test.cpp.
- testRecoveryFlushWithoutQueuedCommands() وtestAmbientNullOwnerClearsSafely() موجودان في audio_tests.cpp. لكنهما اختبارات داخلية مباشرة لـ Engine::Impl؛ لا ينشئان COM أو WASAPI stream، ولا ينفذان إزالة/إعادة توصيل endpoint. يثبت الأول سلوك drain عند وجود علامة recovery flush، ولا يثبت وحده دورة recovery الفعلية على Windows. توجد ملاحظة نطاق هذا الاختبار بالفعل ضمن ملاحظات تغطية الاختبارات السابقة.
- معالجة SoundBuffer::create وregisterLegacySound تبدو موجودة في الكود، لكن التقرير لا يرفق اختبار fault-injection يفرض bad_alloc/length_error لإثبات مسارات الفشل. هذا نقص في دليل التحقق، وليس دليلاً على أن المعالجة البرمجية غير موجودة.
- تعديل wasapi_smoke_test.cpp موجود في REPAIR_CHANGES.diff والمصدر؛ لكن المراجعة السابقة للملف وثقت أن نافذة hot-swap لا تتحقق من انتقال endpoint أو زيادة deviceRecoveries، وأن شرط النتيجة النهائي لا يتحقق من استمرار backend. راجع CR-SMOKE-0001..0003. لذلك تعبير «تقوية الاختبار» صحيح في حدود فحوص الإنشاء وحجز المقابض وتحديث الصوت، ولا يعني أن اختبار hot-swap أصبح اختباراً حاسماً.
- التقرير يذكر أن wasapi_smoke_test أضيف إلى CMake ليُبنى على Windows، وهذا صحيح على مستوى target. لكن CMake يسجل اختبارين فقط في CTest، ولا يشغّل smoke/interactive WASAPI تلقائياً؛ راجع CR-CMAKE-0003. كما أن وصف تشغيل الاختبار التفاعلي والسكربت في نهاية التقرير يعيد الالتباس الذي سجلناه في CR-README-0001: السكربت الحالي يبني wasapi_diagnostic_test لكنه يشغّل wasapi_auto_diagnostic_test.exe، ولا يشغّل البرنامج التفاعلي أو smoke test.
- فقرة miniaudio تعرض الإصدار المعلن v0.11.26، وذكر خمسة مواضع/كتل diff لا يتعارض بالضرورة مع وجود ست ملاحظات فنية؛ قد تحتوي كتلة تعديل واحدة أكثر من مسألة. لم أعدّ الأعداد متناقضة دون إعادة حساب مناطق diff نفسها، وهي مسألة يمكن ربطها عند مراجعة ملفات patch والبصمات.
- الادعاء بوجود رسالة Ignoring the trailing garbage في patch.log صحيح؛ توجد الرسالة عند السطر 233. وصف patch.log كسجل مخرجات تاريخي لا كملف تصحيح قابل لإعادة التطبيق متسق مع طبيعة محتواه.

### 26.2 سجل الملاحظات

| المعرّف | الموقع | التصنيف / الأولوية / الثقة | الدليل والتحفظ والأثر | الإصلاح المبدئي والتحقق | الحالة |
|---|---|---|---|---|---|
| CR-REPORT-0001 | التقرير السطر 81؛ PROJECT_SHA256SUMS.txt السطر 1؛ شجرة Git للمستودع على comprehensive-code-review وwasapi-auto-v3-jack-capability وmain | ادعاء CI غير موجود في المراجعة الحالية / متوسطة إلى عالية / مؤكدة بالنسبة إلى الفروع المفحوصة | يقول التقرير إن GitHub Actions workflow أُضيف على Ubuntu وWindows لتشغيل البناء والاختبارات. لكن فحص شجرة Git الكاملة للفروع الثلاثة المذكورة لا يُظهر .github/workflows/ci.yml في جذر المستودع أو MyProject/.github/workflows/ci.yml، ولا يظهر ملف workflow بديل. في الوقت نفسه يسجل PROJECT_SHA256SUMS.txt مسار .github/workflows/ci.yml وبصمة له، ما يوحي بأن manifest يعود إلى حالة أخرى أو أن الملف لم يُرفع/أُزيل لاحقاً. لذلك لا نستطيع اعتبار وجود CI فعال على هذين النظامين حقيقة مثبتة في الفرع الحالي، ولا يوجد في هذا الفرع ملف workflow يمكن تدقيقه أو ربطه بنتائج Actions. هذا لا يثبت أن الملف لم يوجد في أي نسخة تاريخية؛ احتمال وجوده في snapshot سابق يبقى مفتوحاً. | استرجع workflow المطابق للبصمة أو أنشئ واحداً موثقاً، ثم تأكد من وجوده في شجرة Git الحالية، وأضف رابط/معرف تشغيل workflow وcommit SHA إلى سجل النتائج. إذا لم يعد workflow موجوداً، صحح التقرير ليقول إنه كان مخططاً أو موجوداً في snapshot سابق، وحدّث PROJECT_SHA256SUMS.txt بعد حسم النطاق. لا نعتبر مجرد CMake target دليلاً على CI. | مفتوحة — يلزم حسم حالة CI ومطابقة manifest. |
| CR-REPORT-0002 | التقرير السطر 88؛ audio.h تعليق SoundBufferView؛ audio_engine.cpp resolve()/View overloads؛ audio_dsp.cpp SoundBuffer::create؛ مع CR-README-0002 | وصف واسع أكثر من عقد عمر PCM الفعلي / منخفضة / مؤكدة | يقول التقرير إن المؤشرات في SoundBufferView وlegacy cache تعتمد على بقاء المصدر ثابتاً أثناء تشغيله. هذا يجمع حالتين مختلفتين: تعليق audio.h يوضح أن View overloads تنسخ PCM على خيط المستدعي قبل الرجوع، وresolve() يستدعي SoundBuffer::create الذي ينسخ العناصر إلى vector مملوكة؛ لذلك لا يلزم أن يظل مصدر View العادي ثابتاً طوال عمر الصوت بعد عودة الاستدعاء. الخطر الحقيقي المتبقي يخص مفاتيح cache التي تستخدم عنوان المصدر وأبعاده، وإعادة استخدام العنوان لمحتوى مختلف؛ وهو موثق في CR-AUDIOH-0017 وCR-LEGACY-0002/0003 وCR-README-0002. | استبدل النص بتقسيم صريح: مصدر View يجب أن يكون صالحاً للقراءة طوال استدعاء API الذي ينسخه؛ بعد ذلك يعتمد تشغيل الصوت على SoundBuffer المملوك. أما التسجيل وcache فيحتاجان عقد هوية/invalidation منفصلاً، مع منع إعادة استخدام pointer key لمحتوى مختلف قبل إبطال الإدخال. احتفظ بالإحالات إلى الملاحظات السابقة، ولا تكرر إصلاحها كأنها مشكلة واحدة غير محددة. | مفتوحة — تصحيح دقة التوثيق. |
| CR-REPORT-0003 | التقرير الأسطر 63–75 و103–105؛ ملفات MyProject/test-results؛ audio_tests.cpp اختبارات recovery والـ ambient | نتائج اختبار لا يمكن إعادة التحقق منها بالكامل من الآثار المحفوظة / متوسطة / مؤكدة كفجوة توثيق، لا كدليل فشل | يذكر التقرير تجميع Linux C11/C++17، وعدم وجود تحذيرات مع مجموعة flags محددة، و10,680 فحصاً بلا إخفاق، ونجاح ASan+UBSan+LeakSanitizer، ونجاح اختبار fader. لكن مجلد test-results المحفوظ في الفرع الحالي يحتوي جولات Windows WASAPI فقط؛ ولا توجد فيه سجلات Linux للبناء أو CTest أو sanitizers أو الأمر الدقيق المستخدم لتجميع الترويسة. توجد الآن `Testing/Temporary/LastTest.log` في شجرة build، Blob `4a1181f0b9e59b33cef2c78c34a65f1b38a03678`، وتعرض تشغيل Windows مؤرخاً في 2027-01-01 الساعة 20:05 مع `Tests: 10690, Failures: 0` لاختبارات audio_engine، ونجاح miniaudio_fader_tests. هذه نتيجة Windows منفصلة عن ادعاء Linux البالغ 10,680؛ لا تثبت ذلك الادعاء ولا تناقضه مباشرةً ما دام التشغيل والبيئة مختلفين. ولا تزال سجلات Linux/ASan/UBSan/LSan وأمر البناء الدقيق غير متاحة. كذلك الاختباران المسميان في إصلاحي recovery وnull ambient يستعملان Engine::Impl مباشرةً ولا يشغّلان WASAPI. لا أقول إن النتائج لم تحدث؛ أقول فقط إن التقرير وحده لا يوفر ما يكفي لإعادة إنتاجها أو تدقيق بيئتها ونسخة المصدر. | أرفق logs أصلية للبناء والاختبارات وsanitizers، مع commit SHA وBlob SHA للملفات والمترجم وإصداره وOS/architecture وخيارات البناء وأمر التشغيل وملخص exit status. افصل نتائج unit/internal invariants عن integration/hardware tests، وأضف fault-injection للاختبارات التي تدعي تغطية مسارات OOM. لا تُسقط أو تستبدل أي نتيجة تاريخية قبل توثيق أصلها. | مفتوحة — حفظ الأدلة وإمكانية إعادة الإنتاج. |
| CR-REPORT-0004 | التقرير السطر 7؛ ORIGINAL_ARCHIVE_SHA256.txt؛ PROJECT_SHA256SUMS.txt؛ شجرة Git الحالية | عدد مدخلات الأرشيف لا يمكن تدقيقه من الأدلة المرفقة / معلوماتية / غير محسومة | يقول التقرير إنه استخرج 19 مدخلاً من RAR5. يوجد ملف ORIGINAL_ARCHIVE_SHA256.txt يذكر SHA-256 للأرشيف باسم MyProject.rar، لكن ملف RAR نفسه غير موجود في شجرة المستودع الحالية، ولا توجد قائمة ناتجة من unrar/7z تسجل أسماء المدخلات وأحجامها أو تربط كل مدخل بالملف الناتج. البصمة تثبت هوية بايتات ملف إذا توفر للمقارنة، لكنها لا تعرض قائمة محتوياته. لذلك لا أستطيع تأكيد عدد 19 أو نفيه من هذه الجولة. | أضف سجل استخراج غير قابل للالتباس: اسم الأرشيف وبصمته، أداة وإصدار الاستخراج، قائمة الملفات الأصلية، الأحجام والبصمات، وما إذا كانت هناك مجلدات/إدخالات متداخلة. اربط كل ملف مصدر مستخرج بنظيره الحالي أو سجل سبب استبعاده. يمكن إبقاء الأرشيف خارج Git إذا كانت هناك اعتبارات حجم/ملكية، لكن يجب حفظ manifest قابل للتحقق. | مفتوحة — provenance يحتاج سجل استخراج. |
| CR-REPORT-0005 | التقرير السطر 55؛ REPAIR_CHANGES.diff الأسطر 211–226؛ wasapi_smoke_test.cpp الدالتان makeStereoPingPong() وmakeMonoPulse() | تعميم جزئي في وصف حراس معدل العينة وحجم البيانات / منخفضة / مؤكدة في نطاق الكود الحالي | وصف التقرير الرفض المبكر بأنه يشمل معدل/حجم بيانات غير صالح. فعلياً makeStereoPingPong() يرفض rate=0 وframes<2 وframes>SIZE_MAX/2، بينما makeMonoPulse() يرفض rate=0 وframes=0 فقط. كلاهما يمرر المعدل إلى SoundBuffer::create() بعد إنشاء vector؛ وهذا المصنع يرفض معدل العينة الأعلى من kMaxSourceSampleRate، لكن بعد أن تكون ذاكرة بيانات الاختبار قد خُصصت. الدالتان static داخليتان وتستعملان حالياً قيمتين ثابتتين 48000 و22050 وعدد إطارات ثابتاً؛ لذلك لا يوجد دليل على خلل تشغيل حالي من هذه النقطة، لكن لا ينبغي وصفهما كحراس شاملين لأي معدل/حجم عشوائي. | ضيّق وصف التقرير إلى الحالات التي تفحصها الدوال فعلياً، أو وسّع الحراس لاحقاً إلى sample-rate range وvector::max_size/حد عملي للذاكرة ومعالجة bad_alloc/length_error قبل إنشاء PCM. إن بقيت helpers داخلية ثابتة المعاملات، وثّق أن مدخلاتها محددة من داخل الاختبار وليست API عامة. تحقق بمدخلات حدية عبر اختبار helper قابل للاستدعاء، دون تخصيصات ضخمة فعلية. | مفتوحة — نطاق الوصف والحراسة. |

### 26.3 تحفظات زمنية ومنهجية

1. التقرير مؤرخ في 2027-01-01، ويصف بيئة مراجعة Linux لم يتوفر فيها Windows SDK أو MinGW أو جهاز Windows. هذا توصيف لبيئة المراجعة الأصلية، وليس تناقضاً بحد ذاته مع سجلات Windows التي ظهرت لاحقاً في المستودع من بيئة MSYS2 UCRT64. يجب إبقاء البيئتين منفصلتين عند جمع النتائج.
2. توجد سجلات Windows لاحقة تؤكد نجاح البناء/الاختبارات الأساسية في تلك البيئة، لكن سجل الجولة 20270101-200541 يحمل TEST_FORMAT=WASAPI_AUTO_DIAGNOSTIC_V2، بينما المصدر الحالي على فرع المراجعة يطبع V3. لا ترفع تلك النتيجة إلى دليل V3؛ راجع INV-0002 وCR-README-0005.
3. يذكر التقرير compiler flags ونتائج الاختبارات دون command line كامل أو commit SHA محدد في متن التقرير. قد تكون هذه تفاصيل صحيحة محفوظة خارج المستودع، لذلك نصنفها فجوة traceability لا ادعاءً كاذباً.
4. ذكر خمسة مواضع/كتل diff في miniaudio.h لا يتعارض وحده مع تسجيل ست ملاحظات فنية؛ عدد مناطق diff ليس بالضرورة عدد مسائل تقنية. لا نغير الرقم قبل إعادة مطابقة الـ hunks حرفياً.
5. لا يثبت نجاح اختبارات fader أو محرك offline في Linux سلامة WASAPI أو صحة كل backend؛ التقرير نفسه يقر بهذا الحد. كما أن فشل/نجاح smoke test لا يثبت سماع الصوت الفيزيائي، وفق CR-SMOKE-0003.

### 26.4 حدود المراجعة والإغلاق

تمت مطابقة إصلاحات التقرير الستة مع REPAIR_CHANGES.diff والكود الحالي، ومراجعة ادعاءات البيئة والبناء وCI والاختبارات والأرشيف وسلامة PCM. لم تُشغّل أي اختبارات أو أوامر استخراج في هذه الجولة؛ اعتمدت المراجعة على ملفات GitHub الحالية وسجلات النتائج المحفوظة. لم يتغير REVIEW_REPORT_AR.md أو أي ملف مصدر. جميع الملاحظات الخمس مفتوحة حتى توفير الأدلة أو تعديل الصياغة أو التحقق المطلوب.
## 27. المراجعة الساكنة لـ WASAPI_AUTO_V2_CHANGELOG_AR.md

**الهوية:** MyProject/WASAPI_AUTO_V2_CHANGELOG_AR.md
**Blob SHA:** 5fa6e2cf3a736aea3c009394c0d6f3b41a8f3c60 — الملف متطابق على main وcomprehensive-code-review.
**النطاق:** الأسطر 1–35 كاملة.
**مصدر المطابقة:** مصدر V2 على main، Blob SHA 03221f7893a8338c3320f44ad11667d23a9eea7f؛ ومصدر V3 على comprehensive-code-review للمقارنة فقط.

### 27.1 مطابقة ادعاءات V2

| ادعاء سجل التغييرات | نتيجة المطابقة |
|---|---|
| اختبار آلي مدته الافتراضية 120 ثانية دون مطالبات إدخال | صحيح؛ main يطبع WASAPI_AUTO_DIAGNOSTIC_V2 ويستخدم 120 ثانية افتراضياً، مع إمكانية تمرير مدة من سطر الأوامر. حد المدة والتحقق من argv مرتبطان بـ CR-AUTODIAG-0010. |
| تعداد Render Endpoints النشطة وغير النشطة وتسجيل الحالة والاسم والمعرف | موجود في logEndpoints باستخدام DEVICE_STATEMASK_ALL. |
| قراءة default endpoint للأدوار الثلاثة | موجودة للأدوار eConsole وeMultimedia وeCommunications. |
| إشعارات IMMNotificationClient للإضافة والإزالة والحالة والافتراضي والخصائص | موجودة؛ لكن الأحداث والـ flows المختلفة تدخل عدادات عامة، ما يفسد الاستدلال النهائي كما في CR-AUTODIAG-0004. |
| Peak Meter مرة كل ثانية | موجود عبر IAudioMeterInformation؛ لكنه يخص default render endpoint لدور eConsole، وليس كل endpoints. دلالة نقطة القياس وحدود الإثبات الفيزيائي في CR-README-0004. |
| 440 Hz loop و523.25 Hz one-shot لمدة 60 ثانية بدءاً من الثانية 20 | متطابق مع المصدر؛ حقل ONE_SHOT_PROBE_WAS_QUEUED يثبت queueing فقط، لا السماع الفيزيائي. |
| IDeviceTopology وIKsJackDescription وKSJACK_DESCRIPTION::IsConnected | موجودة في V2؛ لكن المصدر لا يستخدم IKsJackDescription2 ولا يقرأ JackCapabilities. لذلك لا يستطيع V2 تحديد ما إذا كان التعريف يعلن دعماً فعلياً لاكتشاف وجود القابس. |
| تسجيل مؤشرات المحرك | موجود ويشمل renderedFrames وactiveVoices وdeviceRecoveries وdroppedCommands وbackend health. |
| السكربت يبني ويشغل الاختبار الآلي ويجمع PnP والخدمات | صحيح من حيث بناء auto target وتشغيله وجمع snapshots؛ لكنه يبني wasapi_diagnostic_test وwasapi_smoke_test ولا يشغلهما. هذا يلتقي مع CR-README-0001. |
| إنشاء 07_upload_this.txt | موجود بعد الوصول إلى نهاية مسار السكربت الطبيعي؛ مسارات الفشل المبكر في configure/build قد تتوقف قبل توليد الحزمة، كما حدث في الجولة 203846 عند configure. |
| إصلاح DeviceNotifier ليتفاعل مع تغير حالة endpoint الحالي أو إزالته | السلوك موجود في audio_wasapi.cpp الحالي: OnDeviceStateChanged وOnDeviceRemoved يستدعيان signalIfCurrent، وOnDefaultDeviceChanged يتعامل مع eRender/eConsole. لكن تاريخ الملف المتاح لا يحفظ نسخة سابقة أو commit تفصيلياً يثبت شكل العيب قبل الإصلاح؛ راجع INV-0004. |

### 27.2 الملاحظة الجديدة

| المعرّف | الموقع | التصنيف / الأولوية | الدليل والأثر | الإجراء المقترح | الحالة |
|---|---|---|---|---|---|
| CR-V2CHANGE-0001 | سجل V2، الفقرة الخاصة بـ IKsJackDescription وIsConnected؛ مصدر V2 getJackTelemetry() | حدود استدلال jack غير قابلة للحسم في V2 / معلوماتية إلى متوسطة | صياغة سجل التغييرات صحيحة من حيث المبدأ عندما تقول إن IsConnected لا يكون دليلاً مادياً إلا إذا دعم التعريف jack-presence detection؛ لكن V2 نفسه لا يستعلم عن IKsJackDescription2 ولا عن JACKDESC2_PRESENCE_DETECT_CAPABILITY، ولذلك لا يستطيع سجل V2 تحديد ما إذا كان الشرط متحققاً في الجهاز الجاري اختباره. قيمة IsConnected في V2 تبقى قيمة خاماً غير موثوقة عند غياب معلومات القدرة. أظهرت نتيجة V3 في 205244 أن واجهة Desc2 كانت متاحة، لكن JackCapabilities=0 وPresenceDetectionSupported=NO بينما IsConnected=1 لكل jack؛ وصُنفت الحالة UNRELIABLE_NO_PRESENCE_DETECTION. | أبقِ V2 مرجعاً تاريخياً، ولا تستعمل IsConnected في سجلاته لإثبات توصيل مادي. استخدم V3 أو أحدث للتحقق من capability، مع إبقاء معنى UNRELIABLE/UNKNOWN منفصلاً عن PRESENT/NOT_PRESENT. | مفتوحة — قيد إصدار لا يزول إلا بتغيير نسخة التشخيص أو توضيح التفسير. |

### 27.3 ربط ادعاءات V2 بسجلات أخرى

- ادعاء وجود GitHub Actions مع Windows build job لا يمكن إثباته من شجرة الفروع الحالية؛ المسار مذكور في PROJECT_SHA256SUMS.txt لكنه غير موجود في شجرة الفروع المفحوصة. يحكمه CR-REPORT-0001، ولا نكرر جذره.
- ادعاءات نجاح Linux configure/build وCTest 2/2 في changelog لم تُرفق معها سجلات Linux قابلة لإعادة الإنتاج في مجلد النتائج؛ يحكمها CR-REPORT-0003.
- وصف Peak Meter كقياس قبل المخرج المادي أوسع من العقد الذي يمكن إثباته؛ يحكمه CR-README-0004.
- لا نخلط مصدر V2 على main بنتائج V3؛ السجلات 200541 و203948 و204714 تحمل V2 صراحةً، وسجل 205244 يحمل V3.

---

## 28. المراجعة الساكنة لـ WASAPI_AUTO_V3_CHANGELOG_AR.md

**الهوية:** MyProject/WASAPI_AUTO_V3_CHANGELOG_AR.md
**Blob SHA:** 41f40e17673dc0fc7825af69b7c4e478a61afb15.
**النطاق:** الأسطر 1–33 كاملة.
**مصدر المطابقة:** MyProject/wasapi_auto_diagnostic_test.cpp على comprehensive-code-review، Blob SHA 162355022b359d9110878518e810d9b0ee0765c9.

### 28.1 مطابقة ادعاءات V3

- علامة TEST_FORMAT=WASAPI_AUTO_DIAGNOSTIC_V3 موجودة.
- بعد الوصول إلى adapter part، يحاول المصدر Activate لـ IKsJackDescription2، ويقرأ jack count وKSJACK_DESCRIPTION2 لكل index متاح.
- يقرأ JackCapabilities ويختبر البت 0x1 لتحديد دعم presence detection. لا يفسر IsConnected كوجود مادي إلا إذا نجح استعلام Desc2 وكان البت مفعلاً.
- الحالات PRESENT وNOT_PRESENT وUNRELIABLE_NO_PRESENCE_DETECTION وUNKNOWN موجودة ومتماسكة مع وصف changelog.
- يحتفظ المصدر ببيانات ConnectionType وGeoLocation وPortConnection، ويسجل حالة Desc2 وعدد المقابس ونتيجة مقارنة العددين.
- مصدر V3 يغير حالة عدم رصد أي إشعار إلى INCONCLUSIVE_NO_OS_TRANSITION_OBSERVED_DURING_WINDOW؛ هذا التغيير موجود في المصدر، وBASIC_RESULT منفصل عن AUTOMATIC_RESULT.
- سكربت النتائج يستخرج T0_BASELINE إلى summary باستخدام نمط البحث الذي يطابق وجود هذا السطر ذي الطابع الزمني.
- لا يغير البرنامج Default Device ولا يعطل أجهزة؛ فصل القابس الفعلي يبقى إجراءً خارجياً لا ينفذه الاختبار.
- ملاحظة Peak Meter يجب أن تظل مؤهلة وفق CR-README-0004؛ لا نفترض أن التنفيذ دائماً software-only داخل Audio Engine.

### 28.2 نتيجة Windows V3 المحفوظة — الجولة 205244

السجل 205244 يحمل TEST_FORMAT=WASAPI_AUTO_DIAGNOSTIC_V3، ويدل ملخصه على نجاح CTest 2/2 وخروج الاختبار الآلي بكود صفر ونجاح التهيئة واستمرار backend. لكن هذا لا يثبت hot-plug/recovery:

- OS_NOTIFICATION_COUNTS: stateChanged=0، added=0، removed=0، defaultChanged=0، propertyChanged=460.
- DEFAULT_CONSOLE_ID_CHANGED=0.
- FINAL_DEVICE_RECOVERIES=0.
- AUTOMATIC_RESULT=OS_TRANSITION_OBSERVED_RECOVERY_NOT_CONFIRMED.
- T0_BASELINE: IKsJackDescription2 متاحة وعددها 3 ويطابق عدد الواجهة الأولى؛ JackCapabilities=0 لكل المقابس، PresenceDetectionSupported=NO، PhysicalPresence=UNRELIABLE_NO_PRESENCE_DETECTION، مع IsConnected=1.

النتيجة تؤكد أن V3 صحح تفسير jack capability في هذا التعريف. لكنها تؤكد أيضاً مشكلة CR-AUTODIAG-0004: 460 property notifications وحدها، مع صفر state/add/remove/default، أدت إلى وصف النتيجة بأنها OS transition. لذلك V3 لم يحسم بعد صحة تصنيف الانتقال أو recovery.

**حدود الإثبات:** السجل يحمل banner V3 ومسار تشغيل يشير إلى checkout باسم Librarys-Sources-Code-V3؛ لكنه لا يضم commit SHA دقيقاً للمصدر أو SHA-256 للملف التنفيذي. تعامل معه كدليل تشغيل V3 محفوظ، مع بقاء ربطه الدقيق ببصمة مصدر/تنفيذي محدداً للمستقبل عبر INV-0002.

---

## 29. المراجعة الساكنة لدليل Windows وسكربت التشغيل

### 29.1 دليل Windows

**الملف:** MyProject/tools/README_WINDOWS_TEST_AR.md
**Blob SHA:** 3736bacffa2132a463a580a80d921d7c2f72fb3d
**النطاق:** 116 سطراً كاملة.

الدليل يجمع وصفين مختلفين في وثيقة واحدة: خطوات تشغيل تفاعلية تتطلب D/S وتغيير default endpoint وفصل/إعادة توصيل الجهاز، ثم قسم لاحق يشرح V3 الآلي دون مطالبات. أما السكربت الذي يشير إليه الدليل فيشغّل auto diagnostic فقط ولا يشغّل البرنامج التفاعلي. هذه هي نفس المشكلة المسجلة في CR-README-0001، وتم توسيعها هنا لتشمل دليل Windows نفسه. يلزم فصل أمر تشغيل الاختبار التفاعلي عن أمر تشغيل V3 الآلي، وعدم وصف السكربت الواحد بأنه ينفذ كلا المسارين.

الدليل يشرح معنى backendRunning وrenderedFrames وdeviceRecoveries وdroppedCommands وHOTSWAP_RESULT، ويحذر من أن Peak Meter لا يثبت وصول الصوت للأذن وأن فصل 3.5mm قد لا يولد تغيير endpoint. هذه الحدود صحيحة في الجوهر، على أن وصف موضع Peak Meter يبقى خاضعاً لـ CR-README-0004.

### 29.2 سكربت التشغيل

**الملف:** MyProject/tools/run-windows-wasapi-diagnostic.sh
**Blob SHA:** 82f4def96297ddd7d0a43350992f362d87115163
**النطاق:** 158 سطراً كاملة.

السكربت يثبت وجود cmake وninja وg++، ثم يتحقق من ناتج g++ -dumpmachine. بعد ذلك يسمح بتمرير CC وCXX إلى CMake، ويستخدم مجلد بناء ثابتاً داخل المشروع. يبني خمسة targets: wasapi_auto_diagnostic_test وwasapi_diagnostic_test وwasapi_smoke_test وaudio_tests وminiaudio_fader_tests؛ يشغّل CTest ثم ينفذ wasapi_auto_diagnostic_test.exe فقط لمدة 120 ثانية. ويجمع لقطات PnP والخدمات قبل وبعد، ثم ينشئ summary و07_upload_this.txt إذا وصل التنفيذ إلى نهاية السكربت الطبيعي.

### 29.3 ملاحظات السكربت الجديدة

| المعرّف | الموقع | التصنيف / الأولوية | الدليل والأثر | الإجراء المقترح | الحالة |
|---|---|---|---|---|---|
| CR-SCRIPT-0001 | run-windows-wasapi-diagnostic.sh: فحص TARGET ثم إعداد CMAKE_C_COMPILER وCMAKE_CXX_COMPILER | فحص compiler لا يطابق compiler المختار فعلياً / متوسطة | الفحص يجري دائماً على g++ الموجود في PATH، لكن CMake يستعمل CC وCXX إذا كانا مضبوطين. إذا عُيّن CXX أو CC إلى مترجم آخر، فقد ينجح فحص g++ بينما لا يكون المترجم الفعلي MinGW أو لا يطابق البيئة المقصودة. كما لا يجري فحص target للمترجم المحدد في CC. | حل اسم المترجم الفعلي بعد تطبيق overrides، ثم نفّذ -dumpmachine عليه لكل من C وC++، أو ارفض override غير مطابق مع رسالة صريحة. سجّل مسار compiler الفعلي وtarget في ENV_LOG. | مفتوحة — فحص بيئة غير متطابق مع اختيار CMake. |
| CR-SCRIPT-0002 | كتلة بناء SUMMARY التي تستعمل grep مع ^(AUTOMATIC_RESULT|OS_ENDPOINT_NOTIFICATION_OBSERVED|WINDOWS_ENDPOINT_SIGNAL_OBSERVED|FINAL_DEVICE_RECOVERIES|ONE_SHOT_PROBE_WAS_QUEUED|MAX_ENDPOINT_PEAK_OBSERVED)= | استخراج حقول الملخص لا يطابق شكل سجل runtime / منخفضة | سجلات runtime تبدأ بطابع زمني ثم separator ثم اسم الحقل. لذلك أنماط grep التي تشترط بداية السطر بـ AUTOMATIC_RESULT أو غيره لا تطابق هذه السجلات. يوجد grep سابق غير anchored يلتقط بعض الحقول لكن لا يلتقط جميع الحقول المقصودة؛ لذلك summary يفتقد مثلاً OS_ENDPOINT_NOTIFICATION_OBSERVED وWINDOWS_ENDPOINT_SIGNAL_OBSERVED وONE_SHOT_PROBE_WAS_QUEUED وMAX_ENDPOINT_PEAK_OBSERVED كسطور قيم مستقلة. الملخص المحفوظ 205244 يعرض AUTOMATIC_RESULT في قسم Runtime key results، لكنه لا يعرض كل الحقول التي أراد السكربت استخراجها في القسم الثاني. | عدّل النمط ليقبل الطابع الزمني والـ separator قبل اسم الحقل، أو حوّل runtime log إلى حقول key/value قبل التصفية. أضف اختباراً بسيطاً على سجل تمثيلي بطابع زمني، وتحقق أن الحقول الستة تظهر في summary. | مفتوحة — نقص موثوقية summary لا يغير نتيجة البرنامج لكنه يحذف أدلة مفيدة. |
| CR-SCRIPT-0003 | BUILD_DIR الثابت وCMake configure؛ سجل 203846 | لا يعالج السكربت cache من مجلد مصدر منقول/منسوخ / متوسطة | في جولة 203846 كان الجذر الحالي Desktop/MyProjects بينما CMakeCache داخل build يشير إلى Desktop/MyProject. سجّل CMake اختلاف binary directory وsource directory ثم أنهى configure. لم يُنتج هذا المسار build أو CTest أو runtime أو summary أو upload bundle. السكربت لا يتحقق مسبقاً من CMAKE_HOME_DIRECTORY المحفوظ في cache ولا يوفر مسار تعافٍ واضحاً؛ ووجود build directory منسوخ مع المشروع يجعل الجولة تتوقف. | افحص CMakeCache قبل configure وقارن CMAKE_HOME_DIRECTORY بالجذر الحالي. عند عدم التطابق، أوقف التنفيذ برسالة دقيقة مع أمر تنظيف يدوي آمن، أو استخدم build directory منفصلاً خاصاً بمسار checkout. لا تحذف مجلد بناء قائم تلقائياً دون إظهار ما سيُحذف والحصول على موافقة المستخدم. | مفتوحة — قابلية نقل المشروع وإعادة التشغيل. |

### 29.4 ملاحظات تشغيلية مثبتة وليست أخطاء إضافية

- وجود set -Eeuo pipefail يجعل فشل configure أو build يوقف السكربت قبل التقاط snapshots النهائية وإنتاج summary وbundle. ملفات 190635 و195720 و203846 تؤكد أن حالات الفشل قد تُترك بأدلة جزئية فقط؛ هذا سلوك fail-fast، لكنه يجب أن يكون واضحاً في تعليمات جمع الأدلة.
- PowerShell وGet-PnpDevice يستخدمان مساراً احتياطياً أو يسمحان بمتابعة الخطأ؛ لذلك لا تعتبر لقطة الأجهزة كاملة لمجرد وجود ملف snapshot.
- CTest في الجولات المحفوظة يشغل audio_engine_tests وminiaudio_fader_tests فقط. لا يسجل wasapi_diagnostic_test ولا wasapi_smoke_test ولا wasapi_auto_diagnostic_test كاختبارات CTest.
- بناء wasapi_diagnostic_test وwasapi_smoke_test لا يعني تشغيلهما؛ التنفيذ الفعلي في السكربت هو auto test وحده.
- OVERALL_RESULT=BASIC_TESTS_PASS وصف لنجاح CTest وخروج auto process بكود صفر، وليس حكماً مستقلاً على نجاح hot-plug أو device recovery؛ راجع CR-README-0005.

---

## 30. مراجعة ملفات الإصلاح والبصمات والأصول المرجعية وسجلات التشغيل

### 30.1 ملفات الإصلاح والبصمات

| الملف | ما تمت مراجعته | ما ثبت وما بقي مفتوحاً |
|---|---|---|
| MyProject_WASAPI_V2_MinGW_Build_Fix_v2.patch، Blob 73cd991b4897، 58 سطراً | فحصت تعريف MinGW-only لـ IAudioMeterInformation، وترتيب vtable، وIID محلي، واستعمال IID بدلاً من __uuidof، وإضافة default لحالات enum. | التغييرات متوافقة مع shim الظاهر في مصدر V2 الحالي. سجلا 190635 و195720 يحتويان فشل build بسبب incomplete IAudioMeterInformation وتحذيرات enum_count؛ سجلات الجولات اللاحقة المكتملة خرجت بنجاح. لم نشغّل patch أو نختبره مجدداً في هذه المراجعة. |
| REPAIR_CHANGES.diff، Blob ef2b5045f9ab، 279 سطراً | فحصت تغييرات audio_dsp.cpp وaudio_engine.cpp وaudio_tests.cpp وwasapi_smoke_test.cpp، وطوبقت الإصلاحات الستة في REVIEW_REPORT_AR.md مع المصدر الحالي. | التغييرات الستة موجودة في المصدر الحالي، لكن regression tests الداخلية لا تثبت WASAPI recovery فعلياً، ولا يوجد fault injection يثبت bad_alloc/length_error؛ راجع القسم 26 وCR-SMOKE/CR-INTERNAL. |
| patch.log، Blob 796b560f7cb0، 507 سطور | سجل نتائج تطبيق patches، offsets، fuzz وبعض Hunk succeeded، ورسالة Hmm... Ignoring the trailing garbage عند السطر 233. | هو log تاريخي للأداة لا patch موحد قابل لإعادة التطبيق. وجود hunks ناجحة لا يثبت وحده إعادة إنتاج النتيجة على نسخة المصدر الحالية. |
| ORIGINAL_ARCHIVE_SHA256.txt، Blob d5a0d8dce147 | يحتوي سطر SHA-256 واحداً للأرشيف MyProject.rar: a590890266998940a67cfe989a346712c8e488b5e4e2d8267cdf7266f350ff4f. | الأرشيف نفسه غير موجود في الشجرة المفحوصة ولا يوجد listing لمدخلاته. CR-REPORT-0004 يبقى مفتوحاً. |
| PROJECT_SHA256SUMS.txt، Blob 88532399b73f | يحتوي manifest ملفات المشروع، بينها بصمة لمسار .github/workflows/ci.yml وreference_artifacts. | المسار .github/workflows/ci.yml غير موجود في أشجار الفروع المفحوصة، ما يتطلب حسم تاريخ manifest وفق CR-REPORT-0001. تم التحقق من 10 إدخالات تخص reference_artifacts؛ بقية إدخالات manifest لم تُعد حسابها جميعاً. |
| reference_artifacts/README_AR.md وSHA256SUMS.txt | تمت قراءة الوصف وقائمة البصمات التسع (README + 8 binaries) وحساب SHA-256 الفعلي لكل ملف. | تطابقت جميع 9 قيم مع reference SHA256SUMS.txt، كما تطابقت بصمة الملفين README_AR.md وSHA256SUMS.txt مع PROJECT_SHA256SUMS.txt. وبما أن الثنائيات الثمانية في جذر MyProject مطابقة بايتياً لنسخ reference، فإنها تطابق البصمات نفسها أيضاً. يبقى ادعاء أن الملفات منقولة من MyProject.rar دون تعديل غير قابل للتحقق حتى يتوفر الأرشيف أو manifest استخراج موثوق. |

### 30.2 سجل نتائج Windows المتاحة

| الجولة | إصدار الاختبار / الحالة | ما تثبته السجلات | ما لا تثبته |
|---|---|---|---|
| 184050 | اختبار تفاعلي سابق؛ BASIC_RESULT=PASS؛ HOTSWAP_RESULT=INCONCLUSIVE_NO_RECOVERY_COUNTER | CTest وخرج البرنامج الأساسي صفر. سجل الملخص أن مرحلة فصل endpoint تخطاها المستخدم وأن recovery بقي صفراً. | لا يثبت نجاح hot-swap أو recovery؛ الفصل لم يُنفذ فعلياً وفق transcript. |
| 190635 | Build failure | فشل تجميع wasapi_auto_diagnostic_test.cpp بسبب incomplete IAudioMeterInformation؛ ظهرت أيضاً تحذيرات enum_count. | لا توجد نتيجة runtime أو CTest لهذه الجولة. |
| 195720 | Build failure | تكرر خطأ IAudioMeterInformation incomplete والتحذيرات نفسها. | لا توجد نتيجة runtime أو CTest لهذه الجولة. |
| 200541 | V2 auto، 120 ثانية | engine initialized، backendRunning=1، peak observed=0.092804، أخطاء backend صفر، notifications صفر، recovery صفر؛ BASIC_RESULT=PASS وAUTOMATIC_RESULT=PASS_NO_OS_TRANSITION_OBSERVED_DURING_WINDOW. | ليس اختبار V3، ولا hot-plug ناجحاً؛ لم يُرصد انتقال للنظام. |
| 203846 | Configure failure | MSYS2 UCRT64 وGCC/G++ 16.2.0 وCMake 4.5.2؛ CMake رفض cache لأن مسار البناء/source السابق Desktop/MyProject يختلف عن الجذر الحالي Desktop/MyProjects. | لا build ولا CTest ولا WASAPI runtime؛ هذا ليس فشل backend. |
| 203948 | V2 auto، 120 ثانية | notifications كلها صفر، endpoint count بقي 1، default console لم يتغير، recovery صفر؛ BASIC_RESULT=PASS وAUTOMATIC_RESULT=PASS_NO_OS_TRANSITION_OBSERVED_DURING_WINDOW. | لا يثبت انتقال endpoint أو recovery. |
| 204714 | V2 auto، 120 ثانية | stateChanged=5 وdefaultChanged=15 وpropertyChanged=386؛ ظهرت أحداث CAPTURE صريحة؛ default console ID لم يتغير وrecovery صفر؛ AUTOMATIC_RESULT=OS_TRANSITION_OBSERVED_RECOVERY_NOT_CONFIRMED. | لا يثبت أن جهاز Render الذي يستخدمه المحرك انتقل أو أن recovery حدث؛ يدعم false positive في CR-AUTODIAG-0004. |
| 205244 | V3 auto، 120 ثانية | state/add/remove/default كلها صفر وpropertyChanged=460؛ default console ID لم يتغير وrecovery صفر؛ Desc2 متاحة، JackCapabilities=0 وIsConnected=1 مع PhysicalPresence=UNRELIABLE_NO_PRESENCE_DETECTION. | لا يثبت hot-plug أو recovery أو سماع الصوت؛ كما يكشف false positive في classifier عند الاعتماد على property-only events. |

**الخلاصة التنفيذية للأدلة:** الجولات المكتملة التي وصلتنا تثبت نجاح البناء/التشغيل الأساسي في بعض بيئات Windows ونجاح اختباري CTest offline، لكنها لا تقدم دليلاً مؤكداً على استعادة WASAPI بعد فصل/إعادة توصيل Endpoint. لا يوجد سجل Linux محفوظ يمكنه إعادة تدقيق نتائج sanitizer/10,680 checks الواردة في التقرير، ولا workflow CI في الشجرة الحالية يمكن فحصه. ولا تثبت Peak Meter أو renderedFrames أن الصوت سُمع فيزيائياً. جميع هذه الحدود تظل مفتوحة في الملاحظات المشار إليها.

---

## 31. المرجع الموحد المعتمد — طريقة العمل والحالة الحالية

### 31.1 سلطة هذا السجل

من تاريخ هذا التحديث، MyProject/CODE_REVIEW_LOG_AR.md هو **المصدر الوحيد المعتمد** للحالة الحالية للمشروع من ناحية:

1. معرّفات الملاحظات والأخطاء والقيود والمخاطر.
2. حالة كل ملاحظة: مفتوحة، قيد التحليل، حل متفق عليه، قيد الإصلاح، تم الإصلاح، تم التحقق، مؤجلة، أو مرفوضة مع السبب.
3. قرارات التصميم والأسباب والبدائل المرفوضة.
4. سجل الأدلة: branch وcommit وBlob SHA وملف السجل ونتيجة الاختبار وحدود الاستدلال.
5. ترتيب العمل التالي ومعايير إغلاق كل نقطة.

تبقى README_AR.md وREVIEW_REPORT_AR.md وسجلا WASAPI V2/V3 ودليل Windows وملفات patch وdiff وسجلات التشغيل محفوظة؛ وظيفتها تقديم سياق تاريخي أو شرح أو مادة إثبات. لا تُحدّث حالة issue أو خطة العمل في تلك الملفات بالتوازي. عند اختلافها مع هذا السجل، تُراجع أدلتها ويُحدّث هذا السجل أولاً، مع عدم تغيير النص التاريخي الأصلي إلا في مراجعة توثيقية منفصلة معتمدة.

### 31.2 خط الأساس الحالي

- المستودع: mrkalthenroyman/Librarys-Sources-Code.
- فرع هذا السجل: comprehensive-code-review.
- HEAD قبل commit هذا التحديث: c6e4ee7d2c6f5b1f4dd0c564da39756ec1a7937f.
- main HEAD وقت الجرد: 1554d3783f087062e2b32345dd614fa12a6ac3ef.
- مصدر V2 على main: wasapi_auto_diagnostic_test.cpp Blob 03221f7893a8338c3320f44ad11667d23a9eea7f.
- مصدر V3 على comprehensive-code-review: wasapi_auto_diagnostic_test.cpp Blob 162355022b359d9110878518e810d9b0ee0765c9.
- WASAPI_AUTO_V2_CHANGELOG_AR.md Blob 5fa6e2cf3a736aea3c009394c0d6f3b41a8f3c60.
- WASAPI_AUTO_V3_CHANGELOG_AR.md Blob 41f40e17673dc0fc7825af69b7c4e478a61afb15.
- أي تغيير في المصدر بعد هذا الخط الأساس يعيد فتح مراجعة الملف المتغير ويستلزم تسجيل Blob SHA جديد وسبب التغيير.

### 31.3 الأعداد المعتمدة

- الملفات والعناصر الفريدة في الجرد: 148.
- ما اكتملت مراجعته وفق معيار نوعه: 148 (100%).
- ما هو قيد الفحص: 0.
- ما لم تبدأ مراجعته: 0.
- مخرجات البناء المولّدة التي تمت مراجعتها: 45 / 45 (100%).
- الملاحظات الفنية: 208؛ منها 96 خارج miniaudio.h.orig و112 ضمن miniaudio.h.orig.
- الملاحظات الجديدة في هذا التحديث: CR-V2CHANGE-0001 وCR-SCRIPT-0001..0003 وCR-DIAG-0005 وCR-AUTODIAG-0011.
- تم توسيع CR-AUTODIAG-0004 وINV-0001 وINV-0002 وINV-0003 وINV-0005؛ وأضيفت INV-0004 وINV-0006. يسجل INV-0006 إصلاح بنية سجل CR-ORIG-0003 في القسم 39.
- لم يُصلح أو يُعدّل أي ملف مصدر في هذا التحديث. لا تُغلق الملاحظة لمجرد وجود patch أو نجاح اختبار عام؛ يجب تسجيل الإصلاح في المصدر ثم ربطه باختبار محدد ونتيجة محفوظة.

### 31.4 حقائق فنية متفق عليها حالياً

1. V2 وV3 إصداران مختلفان من اختبار WASAPI الآلي؛ كل نتيجة تُفسر حسب TEST_FORMAT ومصدرها الفعلي.
2. V2 يستطيع تسجيل IsConnected لكنه لا يعرف من السجل ما إذا كان التعريف يدعم physical jack presence detection؛ V3 أضاف capability check.
3. V3 يميز no-notification عن PASS، لكنه ما زال يصنف property-only events كأنها Endpoint transition؛ CR-AUTODIAG-0004 يمنع اعتماد نتيجة transition حتى يُصلح هذا المسار.
4. إشعارات CAPTURE أو أدوار غير eConsole لا يجوز استخدامها كدليل على انتقال Render endpoint الذي يخدم محرك الصوت.
5. زيادة renderedFrames أو backendRunning دليل على جوانب من التشغيل البرمجي؛ وPeak Meter يقيس نشاط endpoint/stream ولا ينسبه إلى جلسة محركنا دون loopback/session attribution. لا يثبت أي منها سماع الصوت فيزيائياً.
6. نتائج CTest الحالية تغطي audio_engine_tests وminiaudio_fader_tests فقط؛ لا يوجد WASAPI integration/hot-plug test مسجل في CTest.
7. تشغيل auto diagnostic لمدة 120 ثانية من دون تغيير فعلي في endpoint لا يختبر recovery؛ النتيجة حينها inconclusive بالنسبة إلى hot-plug.
8. لا يزال وجود CI workflow ومحتوى الأرشيف الأصلي غير مثبتين في الشجرة الحالية؛ أما SHA manifests الخاصة بـ reference_artifacts فقد تم التحقق من محتواها حسابياً. لا تخلط بين سلامة بصمات الملفات وبين إثبات provenance من الأرشيف.
9. سجلات التشغيل وملفات bundle أدلة تاريخية مرتبطة بنسخة build بعينها؛ لا تعمم نتائجها على commit آخر.

### 31.5 ترتيب العمل المعتمد من السجل

الخطوة التالية ليست إعادة كتابة الاختبار بالكامل قبل حسم جذور التصنيف. الترتيب المعتمد للعمل عند استئناف الإصلاحات هو:

1. معالجة صحة مراقبة WASAPI والتصنيف وإثبات الإشارة: CR-AUTODIAG-0001 و0002 و0004 و0005 و0006 و0011؛ فصل callback collection عن I/O، منع الاستثناءات من عبور COM، فصل properties عن الانتقالات، فلترة flow/role/endpoint، وربط recovery زمنياً بالحدث.
2. معالجة قابلية تكرار البناء وسكربت Windows: CR-SCRIPT-0001..0003 وCR-README-0001؛ التحقق من compiler الفعلي، تصحيح ملخص الحقول، ووضع تعامل واضح مع CMakeCache المنقول.
3. معالجة cleanup والموارد والسجلات: CR-AUTODIAG-0007 و0008 و0009، ثم CR-AUTODIAG-0010 لمدخل المدة.
4. ضبط التوثيق وحدود الاستدلال: CR-V2CHANGE-0001 وCR-README-0003..0005 وCR-REPORT-0001 و0003 و0004.
5. معالجة تدفق الاختبار التفاعلي وCR-DIAG-0005 لضمان أن phase 3 لا يمكن تسجيلها كإعادة توصيل إذا تم تخطي phase 2؛ ثم متابعة بقية الملاحظات المفتوحة في المحرك وminiaudio بحسب الأولوية والخطورة، مع عدم إهمال الملاحظات الـ112 في miniaudio.h.orig.
6. بعد الإصلاح، نفّذ unit tests ثم CTest ثم Windows build ثم اختبارات WASAPI موجهة على جهاز فعلي. لا تُعلن recovery أو physical jack detection مثبتاً إلا عندما ينتج الاختبار حدثاً محدداً ويربطه بمؤشر recovery أو capability مدعوم.

### 31.6 شروط تحديث المرجع وإغلاق الملاحظة

كل جلسة لاحقة تضيف أو تعدل في هذا الملف:
- تاريخ التغيير وملف/وظيفة/نطاق الأسطر.
- branch وcommit SHA وBlob SHA للمصدر قبل/بعد.
- المعرّفات المتأثرة، مع عدم إعادة استخدام أي ID.
- سبب اختيار الحل، والبدائل التي رُفضت إن كانت مهمة.
- الاختبارات التي أُجريت فعلاً، والأوامر والبيئة وexit status والسجلات.
- ما لم يُختبر وما بقي غير مؤكد.
- commit خاص بالسجل أو الإصلاح، والتحقق من الملفات التي تغيرت فعلياً.

لا تعتبر عبارة PASS كافية لإغلاق قضية؛ يجب أن يثبت الاختبار السلوك المطلوب نفسه. لا تحذف أدلة الفشل السابقة، ولا تستبدل سجل تشغيل قديم بنتيجة أحدث، ولا تدمج V2 وV3 في نتيجة واحدة.
---

## 32. مراجعة الدفعة الأولى من مخرجات CMake/Ninja المولّدة

**النطاق:** 19 ملفاً نصياً/تعريفياً من أصل 45 ملفاً في `MyProject/build/windows-wasapi-diagnostic/`. لا تشمل هذه الدفعة ملفات Object أو Executable أو مكتبات static؛ تلك الملفات تبقى عناصر منفصلة غير مفحوصة.

### 32.1 ملفات ومخرجات تمت مراجعتها

| الملف | Blob SHA المختصر | نتيجة الفحص |
|---|---|---|
| CMakeCache.txt | c0264c564eba | إعداد Debug، Generator=Ninja، اسم المشروع MyProjectAudio، ومسارات source/build مطلقة إلى `Desktop/MyProject`، وأدوات CMake/MSYS2 UCRT64 محددة محلياً. `CMAKE_C_COMPILER` و`CMAKE_CXX_COMPILER` مخزنان كـ UNINITIALIZED=gcc/g++، لكن ملفات compiler المولّدة وسجل configure يثبتان أن CMake حلّهما إلى gcc.exe/g++.exe الفعليين؛ لا نعتبر نوع UNINITIALIZED وحده فشل مترجم. |
| CMakeCCompiler.cmake | f45ddeb6869b | C compiler GNU 16.2.0؛ منصة MinGW؛ target x86_64؛ 8-byte pointers وLittle Endian. C23 هو computed default للمترجم وليس معيار build الفعلي. |
| CMakeCXXCompiler.cmake | aca52a59b825 | C++ compiler GNU 16.2.0؛ منصة MinGW؛ target x86_64؛ 8-byte pointers وLittle Endian. C++20 هو computed default للمترجم وليس معيار build الفعلي. |
| CMakeRCCompiler.cmake | f0b371e7e9bd | resource compiler هو windres من MSYS2 UCRT64؛ بيانات تعريف مولّدة ولا تظهر مشكلة مستقلة. |
| CMakeSystem.cmake | 4a4b1fe93e5e | Host/System Windows 10.0.19045، AMD64، وCMAKE_CROSSCOMPILING=FALSE؛ هذا بناء Windows native x64 وليس cross-compilation من Linux. |
| CompilerIdC/CMakeCCompilerId.c | baf4c90096dd | قالب تحديد المترجم القياسي المولّد من CMake 4.5.2؛ لا يحتوي منطق مشروع مخصصاً. |
| CompilerIdCXX/CMakeCXXCompilerId.cpp | 5f5d4357e092 | قالب تحديد المترجم القياسي المولّد من CMake 4.5.2؛ لا يحتوي منطق مشروع مخصصاً. |
| CMakeConfigureLog.yaml | e46d87863733 | 2,052 سطراً من سجل configure؛ توثّق نجاح compiler identification وABI checks، ووجود gcc 16.2.0 وg++ 16.2.0 وwindres والهدف x86_64-w64-mingw32. لا يحتوي هذا السجل وحده نتيجة بناء targets الخاصة بالمشروع. |
| CTestScript.cmake | 1f6449560de3 | سكربت dashboard قياسي مولّد؛ يحتوي مسارات source/build مطلقة. يحدد CTEST_CONFIGURATION_TYPE=Release بينما CMakeCache/build.ninja يستخدمان Debug؛ لم نجد دليلاً على تشغيل هذا dashboard script في إجراءات التشغيل المسجلة، فلا نعامل الاختلاف كفشل في تشغيل CTest المباشر، لكن يجب ضبطه إن استُخدم Dashboard مستقبلاً. |
| InstallScripts.json | 54f1ddf880c3 | يشير إلى cmake_install.cmake بمسار مطلق محلي. |
| TargetDirectories.txt | f199a2c9e5f1 | يسرد targets الفعلية للمشروع، إضافة إلى targets CTest القياسية مثل Experimental/Nightly/Continuous؛ الأخيرة ليست اختبارات WASAPI منفصلة. |
| CTestTestfile.cmake | 86af6d4feaba | يسجل اختبارين فقط: audio_engine_tests وminiaudio_fader_tests. لا يسجل wasapi_auto_diagnostic_test أو wasapi_diagnostic_test أو wasapi_smoke_test. |
| DartConfiguration.tcl | cf79df38b176 | إعدادات dashboard محلية: source/build path وMSYS2 tool paths وCompilerVersion 16.2.0 وTimeOut 1500؛ BuildName=Win32-ninja اسم dashboard ولا يغير معمارية x86_64 المثبتة في Compiler/System files. |
| CTestCostData.txt | d4060b2261d1 | يسجل زمناً تقديرياً لاختبارين (0.167751 و0.0110381)؛ لا يقدم بنفسه عدد assertions أو نتيجة نجاح مستقلة. |
| LastTest.log | 4a1181f0b9e5 | سجل CTest بتاريخ 2027-01-01 20:05. خرج audio_engine_tests يعرض `Tests: 10690, Failures: 0`، وminiaudio_fader_tests يعرض PASS و0 failures. هذه نتيجة Windows محفوظة مرتبطة ببناء هذه اللقطة؛ لا تثبت ادعاء Linux المنفصل 10,680 ولا نتائج sanitizer. |
| LastTestRun/*.stamp (ملفان) | e69de29bb2d1 | ملفا stamp فارغان (Git empty blob)؛ لا يحملان بيانات اختبار إضافية. |
| cmake_install.cmake | 4274b39a8c41 | سكربت تثبيت قياسي مرتبط بمسارات مطلقة، ويحدد install prefix الافتراضي `C:/Program Files (x86)/MyProjectAudio`. لا تظهر في النص أوامر file(INSTALL) فعلية، لذلك لا يثبت وجود ملفات تثبيت مهيأة. |
| build.ninja | f7218829489e | 869 سطراً من build graph مولّد؛ المسارات مطلقة إلى checkout القديم. يثبت أن compile flags الفعلية لهذه اللقطة كانت C++ `-std=c++17 -Wall -Wextra -Wpedantic`، وC `-std=c11 -Wall -Wextra -Wpedantic -O0`. كما يوضح أن `audio_tests.exe` يرتبط بـ `libaudio_engine_headless.a`، وأن `wasapi_auto_diagnostic_test.exe` يرتبط بـ `libaudio_engine.a` و`propsys`، وأن smoke/interactive/auto targets موجودة للبناء لكنها ليست مسجلة في CTest. |

### 32.2 استنتاجات البناء والاختبار

1. لا يوجد تناقض بين computed default C23/C++20 في compiler metadata وبين C11/C++17 في المشروع؛ ملفات build.ninja تعرض خيارات `-std=c11` و`-std=c++17` صراحةً. يجب عدم الاستدلال على standard الفعلي من CMAKE_C*_STANDARD_COMPUTED_DEFAULT.
2. ملفات CMakeCache وbuild.ninja وCTest/Dart/Install references مرتبطة بمسار checkout محلي قديم؛ نقل المجلد أو نسخ مجلد build إلى مسار آخر يعيد مشكلة 203846. هذا يؤكد CR-SCRIPT-0003 وINV-0001 ولا يحتاج معرف issue جديداً.
3. ملفات build المولّدة تظهر compiler path ثابتاً إلى MSYS2 UCRT64 وإصدار GCC/G++ 16.2.0؛ لذلك لا يمكن استعمال هذه المخرجات كإعداد بناء عام أو cross-platform toolchain.
4. سجل LastTest.log يقدم دليلاً تاريخياً أدق من ملخص CTest: 10,690 assertion/check من audio_engine_tests دون فشل، وfader PASS. هذه الجولة لا تختبر WASAPI hot-plug لأن CTestTestfile.cmake لا يسجل سوى الاختبارين offline.
5. مجموعة flags في هذه اللقطة تقتصر على Wall/Wextra/Wpedantic وO0 لملف C الاختباري؛ لا تشمل كامل strict-warning profile الذي نحتاج اعتماده لاحقاً، ولا sanitizer. لم ننفذ build أو test أثناء هذه المراجعة.
6. CTestScript/DartConfiguration ملفات dashboard المولّدة، ولا يوجد دليل في السجلات على تشغيلها. اختلاف Release فيها عن Debug في build cache يسجل كتحفظ عند استخدام Dashboard مستقبلاً، وليس كفشل مرصود في CTest المباشر.
7. `cmake_install.cmake` لا يحتوي أوامر INSTALL فعلية في هذه اللقطة؛ install prefix وحده لا يثبت وجود packaging/install target منتج.

### 32.3 حدود الدفعة

- لم نفحص بعد 26 من 45 ملفاً مولّداً في build/: تتضمن ABI probe executables، Object files، static libraries، main test executables، وبعض metadata الإضافية.
- لم نعد حساب SHA-256 للملفات الثنائية ولم نستخرج PE/COFF headers لهذه الدفعة؛ لا يوجد ادعاء بأنها متطابقة مع المصدر الحالي دون هذا الفحص.
- لم نشغّل CMake أو Ninja أو CTest في هذه الجولة؛ النتائج أعلاه قراءة لمخرجات محفوظة في المستودع.
- لم يطرأ أي تعديل على ملفات المصدر أو إعدادات البناء. لا نوصي بحذف build/ حتى نحسم سياسة حفظ logs/manifest ثم نسجل قراراً منفصلاً.

### 32.4 تحديث الملاحظات المرتبطة

- تم توسيع INV-0001 لذكر أن 19/45 من ملفات build تمت مراجعتها وأن المسارات المطلقة تمنع نقل هذه المخرجات كما هي.
- تدعم هذه الدفعة CR-SCRIPT-0003 بمثال CMakeCache الفعلي، ولا تنشئ ملاحظة مكررة.
- تم تحديث CR-REPORT-0003 في القسم 26 لربط `LastTest.log` بنتيجة Windows المسجلة 10,690، مع إبقاء ادعاءات Linux وsanitizer غير قابلة لإعادة التحقق حتى توفير سجلاتها.
- لا توجد ملاحظات فنية جديدة؛ عدد الملاحظات يبقى 206.

---

---

## 33. الفحص الجنائي الأولي لملفات Object/Executable في جذر المشروع — 8 عناصر قيد الفحص

**النطاق:** فحص binary metadata عبر Git base64 bytes دون تشغيل أي ملف. تم تحليل headers الخاصة بـ COFF/PE وarchitecture وsections/import tables وبعض compiler/runtime strings. هذه مراجعة منشأ/بنية أولية وليست مراجعة تنفيذية أو إثباتاً لصحة الكود الذي جرى ربطه.

### 33.1 نتائج COFF object

| الملف | Git Blob SHA المختصر | النتيجة البنيوية |
|---|---|---|
| audio_dsp.o | 93c812a4a4a6 | COFF AMD64 (machine 0x8664)، 20,382 bytes، 44 sections، 150 symbols، timestamp=0. |
| audio_engine.o | d02fb1d4b649 | COFF AMD64، 55,461 bytes، 41 sections، 266 symbols، timestamp=0. تظهر الرموز المرتبطة بـ Engine وambient وSoundKey. |
| audio_legacy.o | b90c4d0e2c16 | COFF AMD64، 13,652 bytes، 19 sections، 110 symbols، timestamp=0. |
| audio_wasapi.o | 9c6faec25b8f | COFF AMD64، 23,366 bytes، 35 sections، 192 symbols، timestamp=0. تظهر بيانات RTTI/COM types مثل IMMNotificationClient وIAudioClient. |

### 33.2 نتائج PE Executable

| الملف | Git Blob SHA المختصر | النتيجة البنيوية |
|---|---|---|
| audio_tests.exe | 029fb964c45e | PE32+ AMD64، Console subsystem، 9 sections، Linker 2.47، timestamp 2027-01-01T15:42:34Z. Imports تشمل libgcc_s_seh-1.dll وlibstdc++-6.dll وlibwinpthread-1.dll. يحتوي string test harness Tests: %d, Failures: %d. |
| audio_tests_audit.exe | 6c268acd3d4a | PE32+ AMD64، Console، 18 sections، Linker 2.47، timestamp 2027-01-01T15:32:48Z. string build metadata: GNU C++17 16.2.0، `-g -O1 -std=c++17`، ومسارات UCRT64. لم يظهر target بهذا الاسم في CMakeLists/build.ninja؛ نحتاج command line/provenance منفصلاً. |
| audio_tests_san.exe | 82e7a20c45c7 | PE32+ AMD64، Console، 14 sections، Linker 14.0، timestamp 2027-01-01T15:33:00Z. Imports تشمل `libclang_rt.asan_dynamic-x86_64.dll` و`libc++.dll`، وتظهر الرموز `__asan_*` وبعض `__ubsan_handle_*`؛ strings تكشف مسارات `C:/msys64/clang64/`. يختلف toolchain/runtime عن ملفات GCC/UCRT64. لا توجد log أو exit status يثبت تشغيله؛ ولا يثبت الملف وحده LeakSanitizer. |
| wasapi_smoke_test.exe | c8d1426e4e8e | PE32+ AMD64، Console، 9 sections، Linker 2.47، timestamp 2027-01-01T15:42:47Z. Imports تشمل ole32.dll وlibgcc_s_seh-1.dll وlibstdc++-6.dll وlibwinpthread-1.dll. |

### 33.3 مطابقة النسخ المكررة ومخرجات build/

- لكل واحد من الثنائيات الثمانية أعلاه، Git Blob SHA في جذر MyProject مطابق تماماً لـ Git Blob SHA للملف المناظر داخل reference_artifacts/. إذن النسختان متطابقتان بايتياً؛ وقد طابقت SHA-256 المحسوبة لكل reference artifact القيم المسجلة في القائمتين. لا يثبت ذلك وحده مصدر النقل من الأرشيف.
- المخرجات المناظرة داخل `build/` تختلف في Blob SHA عن ملفات الجذر: `audio_dsp.cpp.obj`، `audio_engine.cpp.obj`، `audio_legacy.cpp.obj`، `audio_wasapi.cpp.obj`، `audio_tests.exe` و`wasapi_smoke_test.exe`. لا نعتبر النسخة الجذرية بديلة مباشرة لمخرجات build الحالية؛ قد تعود إلى عملية بناء/مصدر/flags مختلفة.
- وجود GCC Rev7 وRev8 strings في بعض PE GCC binaries لا يكفي لإثبات أن وحدات الترجمة بُنيت بإصدارات مختلفة؛ فقد ظهرت العلامتان نفسيهما في بعض executables المولّدة حالياً من CMake. لا نعدّ ذلك finding أو دليل ABI defect من دون object-level provenance مستقل.
- `audio_tests_san.exe` لا يطابق بيئة CMake Ninja المولدة التي تستخدم UCRT64 GCC؛ إنه بناء منفصل من CLANG64 باستخدام libc++ وDynamic ASan وبعض UBSan instrumentation. لا ننسبه إلى سجل LastTest أو إلى ادعاء Linux sanitizers.

### 33.4 ما يلزم لإغلاق الفحص

1. ربط كل ملف ثنائي بـ source commit/Blob SHA، compiler executable/version، command line، target، build time/log وSHA-256 مستقل.
2. **تم التحقق من SHA256SUMS لـ reference_artifacts:** جميع 9 entries (README + 8 binaries) تطابق SHA-256 المحسوب، كما أن SHA256 لملف القائمة نفسها يطابق PROJECT_SHA256SUMS.txt. يبقى provenance من الأرشيف غير محسوم.
3. تحديد ما إذا كان `audio_tests_audit.exe` و`audio_tests_san.exe` ما زالا مطلوبين، وما الاختلاف الدقيق في flags والاختبارات التي كانا مخصصين لها؛ لا تشغّلهما في مرحلة المراجعة الحالية.
4. مطابقة root .o/exe مع نظائر build/ والنسخ الواردة من الأرشيف إن توفر MyProject.rar أو manifest استخراج موثوق.
5. عدم حذف النسخ المكررة قبل اتخاذ قرار أرشفة منفصل؛ قد يكون التكرار مقصوداً كحفظ للمخرجات الأصلية.

**الحالة:** العناصر الثمانية `[~]` قيد الفحص، وليست مكتملة؛ لم نشغّل أي executable أو نستخدم disassembler لتنفيذ الكود، ولم نغيّر أي مصدر.

### 33.5 ربط ملفات الجذر بأول commit upload

تم فحص commit `422217b3c031df362df2be298ec43f3cda5b2241` عبر GitHub commit metadata وtree. تظهر قائمة الملفات المتغيرة أن الملفات المصدرية الأساسية، والترويسات، والاختبارات، وملفات `.o` و`.exe`، وملف البصمات، وسجلات التشغيل الأولى، وملفات الإصلاح/التوثيق، كلها أضيفت في commit واحد برسالة `Add files via upload` بتاريخ 2027-01-01 18:24:41Z. ولا تظهر في تاريخ Git السابق لكل واحد من الثنائيات الثمانية إلا هذه الإضافة الأولية؛ لم نجد commit أقدم يضيف artifact ثم commits منفصلة للمصدر أو العكس.

لا يوفر commit هذا command line أو أسماء compiler لكل ملف أو source commit منفصلاً. كما أن PE timestamp fields المسجلة في الملفات التنفيذية تعطي حقول linker timestamp مختلفة (15:32:48Z لـ audit، و15:33:00Z لـ san، و15:42:34Z لـ audio_tests، و15:42:47Z لـ smoke)، لكنها metadata داخل PE وليست دليلاً مستقلاً على زمن البناء الموثوق أو على source snapshot؛ قد تتأثر بإعدادات reproducible/deterministic builds أو طريقة إنتاج الملف. لذلك لا نستنتج علاقة سببية بين هذا الوقت وملف مصدر بعينه.

وتبيّن أن PROJECT_SHA256SUMS.txt يتضمن إدخالات `reference_artifacts/audio_*.o` و`reference_artifacts/*.exe`، لكنه لا يسجل مسارات الملفات المناظرة في جذر `MyProject/`. وبما أن Blob SHAs متطابقة بين كل زوج root/reference، فإن manifest يغطي محتوى النسخ الموجودة تحت reference_artifacts فقط من حيث المسار؛ ولا يثبت أن SHA256 المسجل أُعيد حسابه على النسخ الثنائية أو أنه صحيح حتى يتم التحقق الحسابي لاحقاً.

**النتيجة:** يبقى INV-0005 قيداً على provenance وإدارة التكرار وليس finding برمجياً مؤكداً. لا حذف ولا إعادة تسمية ولا استبدال للثنائيات في هذه المرحلة. يظل المطلوب توفير command lines/build logs أو بيان استخراج موثوق يربط كل artifact بالمصدر والـ toolchain، ثم التحقق من manifest hashes.

---

## 34. مراجعة بقية مخرجات CMake/Ninja المولّدة — إغلاق مجموعة build/ (45/45)

**النطاق:** تمت مراجعة العناصر الـ26 المتبقية من ملفات `build/windows-wasapi-diagnostic/` باستخدام قراءة metadata والـ COFF/PE/archive structure دون تشغيل أي executable أو library. بهذا اكتملت المراجعة الساكنة لكل ملفات هذه المجموعة وعددها 45/45.

### 34.1 ملفات Compiler ABI وCompilerId

- `CMakeDetermineCompilerABI_C.bin` و`CMakeDetermineCompilerABI_CXX.bin` ملفان PE32+ AMD64 Console، linker 2.47؛ لا يمثلان تطبيقات المشروع بل probes مولّدة أثناء اكتشاف ABI من CMake.
- `CompilerIdC/a.exe` و`CompilerIdCXX/a.exe` كذلك PE32+ AMD64 Console، linker 2.47؛ نواتج مولّدة لتحديد هوية compiler/target/language mode. سجل `CMakeConfigureLog.yaml` يثبت نجاح compiler identification وABI checks، ولا نحتاج تشغيلها يدوياً.
- `cmake.check_cache` ملف مولّد للتحقق من تبعية CMakeCache ولا يتضمن إعداداً مستقلاً أو منطق مشروع.
- `rules.ninja` يحدد أوامر compile/link بصورة صريحة إلى `C:/msys64/ucrt64/bin/gcc.exe` و`g++.exe` وأدوات CMake/AR/Ranlib. هي قواعد مولّدة ومقيدة بالبيئة المحلية، وليست ملف toolchain قابل للنقل.

### 34.2 COFF Object files للمحرك والاختبارات

| المجموعة | الملف | الحجم | Sections / symbols | ما يثبته الفحص |
|---|---|---:|---:|---|
| audio_engine | audio_dsp.cpp.obj | 341,192 | 602 / 1,574 | COFF AMD64؛ GNU C++17 16.2.0؛ يحتوي DWARF debug sections ومسارات source/include مطلقة. |
| audio_engine | audio_engine.cpp.obj | 1,057,322 | 1,500 / 3,926 | COFF AMD64؛ GNU C++17 16.2.0؛ Engine object مع debug info. |
| audio_engine | audio_legacy.cpp.obj | 125,223 | 147 / 469 | COFF AMD64؛ GNU C++17 16.2.0. |
| audio_engine | audio_wasapi.cpp.obj | 617,418 | 630 / 1,885 | COFF AMD64؛ native WASAPI object، GNU C++17 16.2.0. |
| audio_engine_headless | audio_dsp.cpp.obj | 341,192 | 602 / 1,574 | Blob SHA مطابق تماماً للنسخة في audio_engine؛ لا يظهر تغير في هذا translation unit من macro. |
| audio_engine_headless | audio_engine.cpp.obj | 1,057,430 | 1,500 / 3,926 | COFF AMD64؛ يختلف Blob SHA والحجم عن native engine object بمقدار 108 bytes. |
| audio_engine_headless | audio_legacy.cpp.obj | 125,223 | 147 / 469 | COFF AMD64؛ يختلف Blob SHA عن native object رغم تساوي الحجم وعدد sections/symbols. |
| audio_engine_headless | audio_wasapi.cpp.obj | 238,490 | 47 / 137 | COFF AMD64؛ أصغر كثيراً من native WASAPI object (617,418 bytes و1,885 symbols)، ومتسق مع compile define الخاص بـ Headless. |
| audio_tests | audio_tests.cpp.obj | 674,555 | 971 / 2,541 | COFF AMD64؛ GNU C++17 16.2.0؛ build graph يمرر `AUDIO_EXTERNAL_BACKEND` لهذا target. |
| miniaudio_fader_tests | miniaudio_fader_tests.c.obj | 2,029,478 | 15 / 3,506 | COFF AMD64؛ GNU C11 16.2.0 مع `-O0` وDWARF debug information. |
| wasapi_auto_diagnostic_test | wasapi_auto_diagnostic_test.cpp.obj | 794,687 | 1,215 / 3,336 | COFF AMD64؛ GNU C++17 16.2.0، source path محفوظ في debug info. |
| wasapi_diagnostic_test | wasapi_diagnostic_test.cpp.obj | 437,034 | 685 / 1,829 | COFF AMD64؛ GNU C++17 16.2.0. |
| wasapi_smoke_test | wasapi_smoke_test.cpp.obj | 181,580 | 287 / 759 | COFF AMD64؛ GNU C++17 16.2.0. |

### 34.3 مكتبتا المحرك الثابتتان

- `libaudio_engine.a` هي GNU/COFF archive بحجم 2,200,668 bytes وتحتوي أربعة members: `audio_engine.cpp.obj` (1,057,322)، `audio_dsp.cpp.obj` (341,192)، `audio_legacy.cpp.obj` (125,223)، `audio_wasapi.cpp.obj` (617,418).
- `libaudio_engine_headless.a` هي GNU/COFF archive بحجم 1,813,690 bytes وتحتوي أربعة members: `audio_engine.cpp.obj` (1,057,430)، `audio_dsp.cpp.obj` (341,192)، `audio_legacy.cpp.obj` (125,223)، `audio_wasapi.cpp.obj` (238,490).
- `build.ninja` يبين أن `audio_engine_headless` و`audio_tests` يبنيان مع `-DAUDIO_EXTERNAL_BACKEND`، بينما `audio_engine` يبني backend الأصلي. `audio_tests.exe` يرتبط بـ `libaudio_engine_headless.a`؛ أما WASAPI auto/manual/smoke targets فترتبط بـ `libaudio_engine.a`.
- كون `audio_dsp.cpp.obj` متطابقاً بين الأرشيفين، مع اختلاف engine/legacy/wasapi objects، لا يبدو خطأ بذاته؛ تختلف الوحدات فقط حيث تؤثر تعريفات البناء/المسار. الاختلاف الكبير في WASAPI object متوافق مع headless backend، ولا يثبت خللاً تنفيذياً.

### 34.4 ملفات PE النهائية

| الملف | الحجم | البنية والاعتماديات |
|---|---:|---|
| audio_tests.exe | 1,728,113 | PE32+ AMD64 Console، 17 sections، linker 2.47؛ يستورد libstdc++/libgcc/libwinpthread وWindows CRT؛ يرتبط بمسار Headless. |
| miniaudio_fader_tests.exe | 1,779,422 | PE32+ AMD64 Console، 17 sections، linker 2.47؛ C11 test executable، لا يستورد libstdc++ أو libwinpthread. |
| wasapi_auto_diagnostic_test.exe | 2,581,774 | PE32+ AMD64 Console، 17 sections؛ imports تشمل ole32 وMinGW runtimes. |
| wasapi_diagnostic_test.exe | 1,827,821 | PE32+ AMD64 Console، 17 sections؛ imports تشمل ole32 وMinGW runtimes. |
| wasapi_smoke_test.exe | 1,667,000 | PE32+ AMD64 Console، 17 sections؛ imports تشمل ole32 وMinGW runtimes. |

**قيد النشر:** هذه الملفات التنفيذية ليست standalone في بيئة Windows نظيفة؛ بعضُها يعتمد على `libstdc++-6.dll` و`libgcc_s_seh-1.dll` و`libwinpthread-1.dll` إضافة إلى UCRT/Windows system DLLs. هذا متوقع في بناء MSYS2 ديناميكي ولا يعد عيباً إذا شُغّلت ضمن بيئة MSYS2 المناسبة؛ لكنه شرط توزيع/تشغيل يجب أخذه في الاعتبار إذا صارت هذه البرامج أدوات مستقلة خارج بيئة التطوير.

### 34.5 التقييم والحدود

1. فصل native/headless واضح في build graph، وارتباط `audio_tests.exe` بمكتبة Headless يمنع الحاجة إلى جهاز صوت لاختبارات المحرك offline؛ أما اختبارات WASAPI فتستخدم المكتبة الأصلية. لا يظهر خلل في بنية الربط من هذه الملفات وحدها.
2. جميع COFF objects في build/ تحمل machine AMD64 وtimestamp=0، وتحتوي معظم C++ objects على DWARF info. لا نستخدم timestamp=0 لإثبات زمن البناء؛ هذا شائع مع deterministic/reproducible COFF outputs.
3. جميع PE executables في هذه المجموعة PE32+ AMD64 Console. Compiler ABI/CompilerId binaries هي probes مولّدة، وليست اختبارات مشروع أو أدلة على تشغيل WASAPI.
4. Import tables تكشف اعتماد برامج C++ على MinGW runtime DLLs وWASAPI tools على ole32. لا يوجد هنا packaging/deployment manifest يضمن توفير هذه DLLs خارج MSYS2.
5. لم تُشغّل أي binaries أو اختبارات؛ هذه مراجعة بنيوية للملفات/metadata فقط. نجاح LastTest.log يبقى نتيجة تاريخية منفصلة موثقة في القسم 32.
6. لا تُغلق ملاحظات الكود أو مشاكل WASAPI بسبب اكتمال فحص مخرجات build؛ هذا إغلاق لجرد artifacts فقط.

### 34.6 إغلاق مجموعة build/

**اكتملت مراجعة 45/45 ملفاً مولّداً تحت `MyProject/build/windows-wasapi-diagnostic/` وفق معيار نوع كل ملف.** بقيت الملفات الثمانية في جذر المشروع `[~]` لأن provenance/command lines الخاصة بها لم تُحسم، وبقيت 68 عنصراً آخر خارج هذه المجموعة لم تبدأ مراجعتها. لا توجد ملاحظة فنية جديدة نتيجة فحص هذه الدفعة؛ إجمالي الملاحظات يبقى 206.

---

## 35. مراجعة الأصول المرجعية والتحقق الحسابي من SHA-256 — إغلاق المجموعة H (10/10)

**النطاق:** MyProject/reference_artifacts/README_AR.md وSHA256SUMS.txt وثمانية ملفات Object/Executable. تمت قراءة المحتوى النصي وسحب bytes الثنائية بصيغة Base64 ثم حساب SHA-256 مباشرةً داخل بيئة المراجعة، دون تشغيل الملفات.

### 35.1 سلامة manifest المرجعي

- ملف `reference_artifacts/SHA256SUMS.txt` يحتوي 9 إدخالات: README_AR.md وثمانية ملفات ثنائية.
- تطابقت SHA-256 المحسوبة فعلياً مع جميع القيم التسع دون استثناء.
- بصمة SHA-256 المحسوبة لـ `reference_artifacts/SHA256SUMS.txt` نفسها تطابقت مع الإدخال الخاص بها في `PROJECT_SHA256SUMS.txt`.
- بصمة README المحسوبة تطابقت مع قيمتها في المرجعين.
- لكل binary من الثمانية، تطابقت SHA-256 المحسوبة مع reference SHA256SUMS ومع PROJECT_SHA256SUMS؛ وملف الجذر المناظر مطابق بايتياً في Git Blob SHA، لذلك يحمل المحتوى نفسه.

### 35.2 نتيجة كل أصل

| الأصل المرجعي | الحجم بالبايت | SHA-256 المحسوبة | نتيجة المرجعين |
|---|---:|---|---|
| audio_dsp.o | 20,382 | `b9b2a1e39d094600fcae667528018e86d315f0aa566aac01ad71736c66f278dc` | PASS / PASS |
| audio_engine.o | 55,461 | `4277b08ba62107e1af0b434b13383ec39daa3d0e1acf6ad722bf659d4e4c774c` | PASS / PASS |
| audio_legacy.o | 13,652 | `260f0f3b0ae4c29e328e5ed86392f051fb65882508e9193f3d5dc658f59d72ea` | PASS / PASS |
| audio_tests.exe | 159,156 | `dac85f59608e914fddc8436d35b30fb5ccc1d7b9ebec9a3a8a002312bd5d0500` | PASS / PASS |
| audio_tests_audit.exe | 1,367,104 | `b0e2df51750174360365f50304793aded45c855f5fe0491c803e409bbb648236` | PASS / PASS |
| audio_tests_san.exe | 1,139,200 | `601cb8c20046b1a185afd9d172d442b1d45c43d7cb30b55cfcd1a19a0a2a55a8` | PASS / PASS |
| audio_wasapi.o | 23,366 | `c1e86f43c4adf2aacb1102edd39a00ef7e18e36ed62f23d314f143a7623d6370` | PASS / PASS |
| wasapi_smoke_test.exe | 169,072 | `1d80862fe2ead8aad65e5a4f6b2abda1b93cdd59fa1e34c04908401c4fc365d2` | PASS / PASS |

**PASS / PASS** تعني أن SHA-256 المحسوبة تطابق manifest المرجعي وPROJECT_SHA256SUMS.txt. لا تعني أن الملف التنفيذي يعمل أو أن كود المصدر الذي بُني منه مطابق للنسخة الحالية.

### 35.3 حدود التحقق

- اكتملت سلامة البايتات مقابل manifests؛ لكن لم يُعثر على `MyProject.rar` نفسه أو قائمة استخراج موثوقة، لذلك لا نثبت أن هذه هي الملفات الأصلية من الأرشيف أو أنها لم تُعدّل قبل إدراجها.
- لا يربط التحقق الحسابي هذه الثنائيات بـ source commit أو compile command؛ قيد provenance في INV-0005 ما زال مفتوحاً.
- لم يُشغّل أي من الملفات الثنائية، ولا تُعد نتائج SHA-256 اختباراً وظيفياً أو سلامة تنفيذية.
- تم التحقق من 10/10 عناصر في مجموعة reference_artifacts، وبذلك أُغلقت مراجعتها وفق معيار النوع؛ وتظل أصول الجذر الثمانية قيد الفحص من ناحية provenance لا من ناحية checksum.

**النتيجة:** المجموعة H مكتملة 10/10. لا توجد ملاحظة فنية جديدة؛ إجمالي الملاحظات يبقى 206.

---

## 36. مراجعة نتائج الاختبارات المحفوظة على فرع V3 — المجموعة I (27/27)

**النطاق:** 27 ملفاً موزعة على جولات 184050 و190635 و195720 و200541. تمت قراءة سجلات البيئة ولقطات الأجهزة وCMake configure/build وCTest وWASAPI runtime وconsole transcript والملخصات وupload bundle. لا تمثل هذه المراجعة تشغيل اختبارات جديدة؛ إنها تحليل أدلة تاريخية محفوظة.

### 36.1 الجولة 20270101-184050 — WASAPI Diagnostic V1 التفاعلي

- البيئة: MSYS2 UCRT64، GCC/G++ Rev8 16.2.0، CMake 4.5.2، target `x86_64-w64-mingw32`، Windows 10 Pro 19045 x64.
- CMake configure اكتمل، وbuild سجل 18 خطوة ناجحة شملت `audio_engine` و`audio_engine_headless` و`audio_tests.exe` و`wasapi_smoke_test.exe` و`wasapi_diagnostic_test.exe` و`miniaudio_fader_tests.exe`.
- CTest سجل نجاح الاختبارين offline فقط: `audio_engine_tests` و`miniaudio_fader_tests` (2/2). لم يشغل CTest أي اختبار WASAPI.
- runtime وconsole transcript يحملان `TEST_FORMAT=WASAPI_DIAGNOSTIC_V1`. تم تهيئة backend على 48kHz وظل backendRunning=1، renderedFrames يتزايد، droppedCommands=0 وأخطاء backend صفر.
- Phase 1 وُسمت USER_ACTION_COMPLETED بعد تبديل default endpoint بحسب إدخال المستخدم، لكن recovery delta=0. قبل/بعد snapshots النهائية تعرضان نفس أجهزة الصوت النشطة/الأسماء؛ هذا لا ينفي احتمال تبديل مؤقت ثم الرجوع، لكنه لا يقدم دليلاً مستقلاً على الجهاز الذي كان default أثناء المرحلة.
- في PHASE_2 اختار المستخدم S؛ فسجل الاختبار `USER_ACTION_SKIPPED` وألغى one-shot probe. لم يحدث disconnect ولا recovery في هذه المرحلة.
- بعد تخطي disconnect، أكمل المستخدم PHASE_3 بإدخال D؛ فسجل البرنامج `USER_ACTION_COMPLETED phase=PHASE_3_ENDPOINT_RECONNECT` وشغّل monitor باسم `AFTER_ENDPOINT_RECONNECT`. لا يوجد disconnect سابق في هذه الجولة ليُعاد توصيله. هذه الحالة تثبت gap في آلة المراحل، وسُجلت في CR-DIAG-0005.
- phase recovery deltas كلها صفر؛ `RECOVERY_COUNT=0`؛ `BASIC_RESULT=PASS`؛ `HOTSWAP_RESULT=INCONCLUSIVE_NO_RECOVERY_COUNTER`؛ final backend running=1 وأخطاء صفر. لذلك الجولة لا تثبت hot-swap أو recovery.

### 36.2 الجولة 20270101-190635 — فشل بناء مبكر

- البيئة Windows/MSYS2 UCRT64 نفسها، GCC/G++ 16.2.0 وCMake 4.5.2؛ snapshot قبل build أُخذ.
- configure مرّ في السجل المختصر ثم فشل build عند `wasapi_auto_diagnostic_test.cpp.obj`.
- ظهرت تحذيرات switch لعدم معالجة `ERole_enum_count` و`EDataFlow_enum_count`، ثم أخطاء `invalid use of incomplete type 'struct IAudioMeterInformation'` عند السطرين 319 و79 من نسخة المصدر التي بُنيت.
- Ninja أنهى البناء بعد فشل الهدف؛ لا توجد سجلات CTest أو WASAPI runtime أو snapshot بعد التشغيل أو summary/bundle في هذه الجولة. هذا ليس فشلاً في تشغيل backend؛ البرنامج لم يصل إلى مرحلة التشغيل.

### 36.3 الجولة 20270101-195720 — تكرار فشل IAudioMeterInformation

- البيئة نفسها؛ configure اكتمل في 19 سطراً وأظهر GNU 16.2.0 ونجاح compiler ABI checks.
- بدأ Ninja 20 خطوة، وتم تجميع عدد من objects والمكتبات والأهداف قبل أن يفشل `wasapi_auto_diagnostic_test.cpp.obj` بالتحذيرات والأخطاء نفسها المتعلقة بـ `IAudioMeterInformation` غير المكتملة.
- لا توجد سجلات CTest أو WASAPI runtime أو summary في هذه الجولة. تكرار الخطأ يتسق مع مشكلة MinGW header/shim التي استهدفتها لاحقاً `MyProject_WASAPI_V2_MinGW_Build_Fix_v2.patch`، لكن لا نعزو نجاح جولة لاحقة إلى patch وحده دون command-line/source linkage كافٍ.

### 36.4 الجولة 20270101-200541 — WASAPI Auto V2

- البيئة: MSYS2 UCRT64، GCC/G++ Rev8 16.2.0، CMake 4.5.2، Windows 10 x64، target `x86_64-w64-mingw32`.
- build log المحفوظ ثلاث أسطر فقط ويعرض linking لـ `miniaudio_fader_tests.exe` و`wasapi_diagnostic_test.exe`. سكربت التشغيل يطلب بناء auto diagnostic أيضاً، لكن عدم ظهور target في هذا incremental log قد يعني أنه up-to-date؛ لا يثبت أن الملف لم يُبنَ في invocation، ولا يثبت بصمة executable التي أنتجت runtime. هذه فجوة traceability مرتبطة بـ INV-0002.
- CTest: `audio_engine_tests` و`miniaudio_fader_tests` فقط، 2/2 passed.
- runtime 565 سطراً يحمل `TEST_FORMAT=WASAPI_AUTO_DIAGNOSTIC_V2` و`DURATION_SECONDS=120`. تم تعداد أربعة Render Endpoints؛ endpoint واحد فقط نشط وهو Speakers (Realtek High Definition Audio)، وجميع الأدوار الثلاثة تشير إليه.
- التشغيل: Engine initialized؛ 440-Hz loop tone؛ one-shot 523.25Hz مدته 60 ثانية تم queue له عند الثانية 20. الملخص يسجل peak observed=0.092804، backendRunning=1، أخطاء backend صفر، droppedCommands صفر.
- نهاية الرصد: `stateChanged=0 added=0 removed=0 defaultChanged=0 propertyChanged=0`؛ activeBefore=1 وactiveAfter=1؛ default Console ID لم يتغير؛ FINAL_DEVICE_RECOVERIES=0؛ `AUTOMATIC_RESULT=PASS_NO_OS_TRANSITION_OBSERVED_DURING_WINDOW`؛ `BASIC_RESULT=PASS`.
- لقطة الأجهزة قبل/بعد لها 98 سطراً؛ بعد حذف سطر CapturedAt تطابقتا بالكامل (97 سطراً متطابقة). بقي endpoint Realtek النشط وخدمات Audiosrv/AudioEndpointBuilder بحالة Running. لا يثبت ذلك أن صوتاً مسموعاً فيزيائياً أو hotplug جرى اختباره.
- `04_console_transcript.txt` يحمل Git Blob SHA نفسها لسجل runtime `03_wasapi_auto_runtime.txt`؛ إذن هما نسخة واحدة بالبايتات وليسا دليلاً مستقلاً مزدوجاً.
- `07_upload_this.txt` يجمع 9 ملفات فردية من البيئة حتى summary، ولا يضم نفسه. هو حزمة نقل مريحة لا مصدر اختبار جديد. وجود runtime وtranscript في الحزمة يكرر المحتوى نفسه كما في الملفات الفردية.

### 36.5 ملاحظات على المقارنة بين الجولات

1. `184050` دليل V1 التفاعلي؛ `200541` دليل V2 الآلي؛ لا يجوز دمجهما أو استخدام أحدهما لإثبات سلوك الآخر أو V3.
2. `190635` و`195720` مرحلتا build failure على MinGW بسبب IAudioMeterInformation incomplete؛ لم تنفذا tests أو backend.
3. نتائج CTest 2/2 لا تتضمن WASAPI integration أو smoke test؛ تلك أهداف بنيت/قد تبنى خارج CTest.
4. `OVERALL_RESULT=BASIC_TESTS_PASS` و`BASIC_RESULT=PASS` تعنيان سلامة التشغيل الأساسية المحددة في harness فقط، ولا تثبتان transition أو recovery أو السماع الفيزيائي.
5. في 200541، `TEST_FORMAT=V2` هو المرجع لتحديد إصدار الاختبار، بصرف النظر عن أن هذه السجلات محفوظة داخل فرع يحمل مصدر V3.
6. لم تُجر أي عمليات بناء أو تشغيل أثناء مراجعة هذه الملفات؛ كل النتائج أعلاه هي قراءة سجلات تاريخية.

### 36.6 حالة ملفات المجموعة

تم إغلاق مراجعة 27/27 ملفاً في inventory group I وفق نوع كل ملف. جميع ملفات البيئة والـ configure/build والـ runtime والـ transcript والـ snapshots والـ summary والـ upload bundle أصبحت `[x]`. لم يطرأ تغيير على ملفات النتائج الأصلية.

### 36.7 ملاحظة جديدة على آلة اختبار V1

| المعرّف | الموقع | التصنيف / الأولوية | الدليل والأثر | المعالجة المقترحة | الحالة |
|---|---|---|---|---|---|
| CR-DIAG-0005 | 293–319 في `wasapi_diagnostic_test.cpp`؛ تشغيل V1 `184050` | مرحلة إعادة التوصيل قد تُسجّل مكتملة دون مرحلة فصل سابقة / منخفضة | إذا اختار المستخدم `S` في PHASE_2، يوقف الاختبار one-shot ويكتب `PHASE_2_DISCONNECT_SKIPPED`، لكنه يستمر إلى PHASE_3 ويقبل `D` كـ `USER_ACTION_COMPLETED phase=PHASE_3_ENDPOINT_RECONNECT` ثم يسجل snapshots باسم `AFTER_ENDPOINT_RECONNECT` ويحسُب recovery delta. التعليمات تقول للمستخدم أن يختار `S` إذا تخطى الفصل، لكن الكود لا يفرض ذلك ولا يمنع حالة انتقال غير صالحة. سجل 184050 يثبت وقوعها: Phase2 skipped، one-shot cancelled، ثم Phase3 completed، بينما لم يحدث فصل سابق في هذا التشغيل؛ recovery ظل صفراً والنتيجة النهائية INCONCLUSIVE، لذا لا نعد هذه الجولة نجاحاً كاذباً، لكن سجل المرحلة الثالثة يصف إجراءً لم تسبقه مرحلة فصل موثقة وقد يضلل التحليل اللاحق. | نمذج مراحل الاختبار كآلة حالات. عند تخطي PHASE_2، اجعل PHASE_3 skipped تلقائياً أو ارفض `D` برسالة تشرح أن إعادة التوصيل غير صالحة دون فصل سابق. سجل `PHASE_3_NOT_APPLICABLE` منفصلاً عن `PHASE_3_RECONNECT_SKIPPED`، ولا تسجل AFTER_ENDPOINT_RECONNECT في هذه الحالة. أضف تحققاً ثابتاً لترتيب phase transitions، واختبر completed/skip/error combinations. | مفتوحة — نزاهة تسلسل المراحل والسجل. |

**الخلاصة:** أضيفت ملاحظة فنية واحدة جديدة `CR-DIAG-0005`؛ لم يُغلق أي finding سابق، ولم تُشغّل اختبارات جديدة. العدد الفني أصبح 207 (95 خارج `.orig` + 112 داخلها).

---

## 37. مراجعة نتائج الاختبارات الإضافية على main — المجموعة J (33/33)

**النطاق:** 33 ملفاً من الجولات 203846 و203948 و204714 و205244. هذه النتائج موجودة على `main` فقط؛ تم تحديد الإصدار من `TEST_FORMAT` ومسار المشروع وسجل البناء، وليس من اسم الفرع الذي يحتويها. لم يتم تشغيل أي اختبار جديد.

### 37.1 الجولة 203846 — فشل configure بسبب CMakeCache من مسار مختلف

- MSYS2 UCRT64 وGCC/G++ Rev8 16.2.0 وCMake 4.5.2، Windows 10.0.19045. المسار الحالي `Desktop/MyProjects` بينما CMakeCache يشير إلى `Desktop/MyProject`.
- فشل configure بسبب اختلاف source directory وbinary/cache directory. لا build أو CTest أو runtime أو summary/bundle. هذا فشل تهيئة بسبب cache منقول، وليس فشل compiler أو WASAPI؛ راجع INV-0003 وCR-SCRIPT-0003.

### 37.2 الجولة 203948 — V2 دون إشعارات

- `TEST_FORMAT=WASAPI_AUTO_DIAGNOSTIC_V2`، 120 ثانية؛ configure ناجح، وbuild log يعرض `ninja: no work to do.` فقط، فلا يثبت إعادة ترجمة auto executable في هذه الجولة. CTest 2/2 فقط.
- stateChanged/add/remove/default/property كلها صفر؛ activeBefore=1 وactiveAfter=1؛ default Console ID لم يتغير؛ recovery=0؛ peak max=0.092804؛ BASIC_RESULT=PASS وAUTOMATIC_RESULT=PASS_NO_OS_TRANSITION_OBSERVED_DURING_WINDOW.
- فرق طول PnP snapshots (100 مقابل 98 سطراً) ناتج عن wrapping لقيم PNPDeviceID؛ بعد توحيد الالتفاف تتطابق بيانات الأجهزة. runtime وconsole transcript متطابقان بايتياً؛ upload bundle يجمع الملفات الفردية.

### 37.3 الجولة 204714 — V2 وأحداث Capture لا Render

- `TEST_FORMAT=WASAPI_AUTO_DIAGNOSTIC_V2`؛ build `ninja: no work to do.` وCTest 2/2.
- stateChanged=5 وdefaultChanged=15 وpropertyChanged=386. تفاصيل callbacks تشير إلى `flow=CAPTURE` للأدوار الثلاثة على endpoint ID `{0.0.1...1851BB7A-FE92-47C2-AE9A-EE7C16293F51}`.
- لقطة الأجهزة بعد التشغيل أضافت `Microphone (Realtek High Definition Audio)`، بينما بقي `Speakers (Realtek High Definition Audio)` Render endpoint النشط الوحيد؛ default Console ID لم يتغير وrecovery=0.
- النتيجة `OS_TRANSITION_OBSERVED_RECOVERY_NOT_CONFIRMED` مع `BASIC_RESULT=PASS`. هذا تغيير/إشعار Capture، لا دليل على انتقال Render أو recovery؛ يثبت مثالاً عملياً إضافياً لـ CR-AUTODIAG-0004.
- Peak max=1.0 في بعض العينات، ومنها SAMPLE_16 قبل one-shot؛ لا يمكن إسناده إلى نغمة الاختبار وحدها لأن meter على مستوى endpoint، راجع CR-AUTODIAG-0011.
- runtime وconsole transcript متطابقان بايتياً، والـ bundle يعيد تضمين الملفات الفردية.

### 37.4 الجولة 205244 — V3 وproperty-only false positive

- MSYS2 UCRT64/GCC-G++ Rev8 16.2.0، Windows 10 x64، checkout `Librarys-Sources-Code-V3/MyProject`. CMake configure نجح، وسجل build يعرض 20 خطوة تشمل compile/link لـ V3 auto target؛ CTest 2/2.
- `TEST_FORMAT=WASAPI_AUTO_DIAGNOSTIC_V3`، 120 ثانية؛ engine initialized وbackendRunning=1 دون backend errors.
- stateChanged/add/remove/default كلها صفر، وpropertyChanged=460؛ default Console ID لم يتغير وrecovery=0، لكن المصنف أعلن `OS_TRANSITION_OBSERVED_RECOVERY_NOT_CONFIRMED` بسبب احتساب property-only notifications؛ راجع CR-AUTODIAG-0004.
- Jack Desc2 متاحة بثلاثة jacks، لكن JackCapabilities=0 لكلها، PresenceDetectionSupported=NO، PhysicalPresence=UNRELIABLE_NO_PRESENCE_DETECTION رغم IsConnected=1.
- before/after PnP snapshots متطابقتان؛ runtime وconsole transcript متطابقان بالـ SHA؛ upload bundle يكرر الملفات الفردية. Peak max=1.0 لا يثبت أن engine tone هو المصدر، راجع CR-AUTODIAG-0011.

### 37.5 الاستنتاجات المقارنة

1. 203948 و204714 هما V2؛ 205244 هو V3، و`TEST_FORMAT` هو علامة الإصدار الحاسمة.
2. 203948 لم يرصد إشعارات أو recovery؛ 204714 سجل Capture notifications لا Render؛ 205244 سجل property-only notifications أدت إلى false positive.
3. سجل build في 205244 يثبت compile/link صريحاً لـ V3 auto target؛ سجلات V2 تظهر `ninja: no work to do.`، لذلك provenance للـ executable المستخدم هناك غير محسوم.
4. CTest 2/2 يغطي offline tests فقط ولا يثبت WASAPI hot-plug.
5. snapshots وruntime logs وconsole transcript وupload bundles ليست أدلة مستقلة عندما تكون البيانات مكررة.
6. Peak Meter لا يحدد مصدر النشاط على endpoint؛ راجع CR-AUTODIAG-0011.

### 37.6 إغلاق المجموعة

تمت مراجعة 33/33 ملفاً في group J وفق نوع كل ملف؛ وأصبحت مجموعتا النتائج I وJ مكتملتين 60/60. لا تُعد هذه المراجعة اختباراً تنفيذياً جديداً.

### 37.7 نتيجة الملاحظة الجديدة

أضيفت `CR-AUTODIAG-0011` إلى جدول ملاحظات `wasapi_auto_diagnostic_test.cpp`: `IAudioMeterInformation` يقيس نشاط endpoint ولا يعزل جلسة محرك الصوت نفسه. لا تستخدم `WINDOWS_ENDPOINT_SIGNAL_OBSERVED` كدليل على وصول نغمة الاختبار إلا بعد loopback/session attribution والتحقق من التردد أو التوقيع.

**الخلاصة:** أضيف finding واحد `CR-AUTODIAG-0011`، ووُسّع CR-AUTODIAG-0004 بدليل Capture endpoint؛ لم تُشغّل اختبارات جديدة ولم تتغير ملفات المصدر.


---

## 38. إغلاق الفحص الساكن لثنائيات الجذر — المجموعة K (8/8)

**النطاق وطريقة الفحص:** تمت مراجعة الملفات الثمانية في جذر `MyProject/` وفق معيار نوع الملف، باستخدام Git Blob SHA وGit commit history، وبيانات PE/COFF وsections/symbol tables/imports/debug metadata وبعض compiler/runtime strings، ومقارنتها بنظائرها في `reference_artifacts/` و`build/windows-wasapi-diagnostic/`. سُحبت البيانات الثنائية عبر GitHub بصيغة Base64 وحُللت كبيانات فقط. لم يُشغّل أي executable أو object، ولم يُنفذ build أو CTest أو runtime test، ولم تتغير أي ملفات مصدر أو إعدادات بناء.

### 38.1 تاريخ الرفع وسلسلة المنشأ

- ظهرت أصول `reference_artifacts/` أولاً في commit `461afd615f2ad4b5dc717dee6de0c428694d6c3f` بتاريخ `2027-01-01 18:22:57Z` ورسالة `Add files via upload`؛ ويضم commit نفسه README وSHA256SUMS والثنائيات الثمانية، إضافة إلى مخرجات build المولّدة.
- ظهرت ملفات الجذر الثمانية مع ملفات المصدر الأساسية و`CMakeLists.txt` والتوثيق وسجلات التشغيل الأولى في commit واحد `422217b3c031df362df2be298ec43f3cda5b2241` بتاريخ `2027-01-01 18:24:41Z` ورسالة `Add files via upload`. يعرض تاريخ Git لكل من الملفات الثمانية ولكل ملفات المصدر الأساسية التي راجعناها هذا الرفع الأول، ولا يعرض commits مستقلة لاحقة لهذه المسارات.
- يصف `reference_artifacts/README_AR.md` الملفات بأنها نُقلت من جذر الأرشيف الأصلي دون تعديل، ومخصصة للمقارنة، وتمثل مخرجات ما قبل الإصلاح. هذا وصف محفوظ في المستودع وليس إثباتاً مستقلاً لسلسلة الحيازة.
- لا يوجد `MyProject.rar` في شجرة المستودع؛ الموجود هو بصمة معلنة فقط في `ORIGINAL_ARCHIVE_SHA256.txt`. لذلك لم نتمكن من التحقق من أن الثنائيات هي فعلاً محتويات ذلك الأرشيف أو من مطابقة بصمته.
- لا يسجل Git commit أو manifest لكل ثنائي أمر البناء الدقيق أو compiler executable/version لكل translation unit أو source revision مستقل أو build log يربط الملف بالمدخلات. الرفع المشترك للمصدر والثنائيات في commit واحد لا يثبت بذاته علاقة البناء بينهما.

### 38.2 مطابقة البصمات والتكرار

- الملفات الثمانية في الجذر لها Git Blob SHA مطابق تماماً للملفات الثمانية المناظرة في `reference_artifacts/`؛ أي أن كل زوج متطابق بايتياً.
- سبق التحقق الحسابي في القسم 35 من SHA-256 للثنائيات المرجعية الثمانية، وطابقت قيم `reference_artifacts/SHA256SUMS.txt` و`PROJECT_SHA256SUMS.txt`. وبما أن نسخ الجذر متطابقة بايتياً معها، فإن محتواها يحمل القيم نفسها.
- `PROJECT_SHA256SUMS.txt` يسجل مسارات النسخ المرجعية ولا يسجل مسارات ملفات الجذر الثمانية مباشرةً. لا نخلط بين تطابق المحتوى وبين وجود إدخال manifest مستقل لكل مسار.
- كل نظير متاح داخل `build/` مختلف في Git Blob SHA والحجم. وتحتوي أغلب مخرجات CMake على DWARF/debug data ومسارات محلية، في حين لا تحتوي ملفات COFF الجذرية على أقسام debug. هذه فروق متوقعة بين ملفات أرشيفية مرجعية وبين مخرجات build الحالية، ولا تثبت بمفردها فساد الأصل أو عدم مطابقته للمصدر.

### 38.3 ملفات COFF object الأربعة

| الملف | البنية التي تم التحقق منها | ما تدعمه البيانات |
|---|---|---|
| `audio_dsp.o` | COFF AMD64، 44 sections، 150 symbol-table entries، 20,382 bytes، timestamp=0، بلا DWARF/debug sections. | يحتوي رموز DSP مثل `buildSincTable` و`sampleChannel` و`sampleSincChannel` و`computeSpatialInternal` و`softLimitSample`. |
| `audio_engine.o` | COFF AMD64، 41 sections، 266 symbol-table entries، 55,461 bytes، timestamp=0، بلا debug sections. | يحتوي رموز Engine/Impl للمزج وإدارة الأصوات والمستمع والـ ambient والتهيئة والإغلاق، إضافة إلى مراجع التزامن. |
| `audio_legacy.o` | COFF AMD64، 19 sections، 110 symbol-table entries، 13,652 bytes، timestamp=0، بلا debug sections. | يحتوي أغلفة الواجهة القديمة مثل `InitAudioSystem` و`AudioStop` و`Audio_RenderFrames`، ويربطها برموز المحرك؛ وجود الاسم `InitDirectSound` في wrapper لا يثبت بحد ذاته استخدام DirectSound API. |
| `audio_wasapi.o` | COFF AMD64، 35 sections، 192 symbol-table entries، 23,366 bytes، timestamp=0، بلا debug sections. | تظهر رموز COM/WASAPI مثل `IMMNotificationClient` و`IAudioClient` و`IAudioRenderClient` و`MMDeviceEnumerator`، مع استدعاءات COM/Windows اللازمة؛ هو object للمسار الأصلي وليس Headless stub. |

جميع قيم COFF timestamp تساوي صفراً؛ لذلك لا يمكن استخدام هذه الحقول لتأريخ عملية البناء. ولا توجد نتيجة هنا تفحص صحة التعليمات الآلية أو سلامة تنفيذ الدوال؛ لا يمكن استنتاج ذلك دون تحليل كود ثنائي مخصص ثم اختبارات ملائمة.

### 38.4 ملفات PE التنفيذية الأربعة

| الملف | خصائص PE والاعتماديات | حدود الدليل |
|---|---|---|
| `audio_tests.exe` | PE32+ AMD64، Console، 9 sections، 159,156 bytes، timestamp `2027-01-01 15:42:34Z`، MinGW/GCC runtime imports، ولا يظهر `ole32.dll`. | يحتوي أسماء ملفات مصدر المحرك والاختبار، لكن لا توجد debug directory تربط كل وحدة بعملية البناء. وهو مختلف عن `build/.../audio_tests.exe` الذي شغّله سجل CTest. |
| `audio_tests_audit.exe` | PE32+ AMD64، Console، 18 sections، 1,367,104 bytes، timestamp `2027-01-01 15:32:48Z`، DWARF/source paths تحت UCRT64، metadata `GNU C++17 16.2.0 -g -O1 -std=c++17`. | لا يوجد target بهذا الاسم في CMakeLists/build.ninja ولا سجل تشغيل معروف يثبت نتائج audit أو exit status. |
| `audio_tests_san.exe` | PE32+ AMD64، Console، 14 sections، 1,139,200 bytes، timestamp `2027-01-01 15:33:00Z`، imports تشمل `libclang_rt.asan_dynamic-x86_64.dll` و`libc++.dll`، مع ASan وبعض UBSan handler symbols ومسارات Clang64. | artifact مبني عبر toolchain مختلف عن UCRT64 GCC. لا يوجد target CMake أو تشغيل موثق؛ لا يثبت binary وحده نجاح ASan/UBSan ولا تفعيل LeakSanitizer أو سلامة الذاكرة عند التنفيذ. |
| `wasapi_smoke_test.exe` | PE32+ AMD64، Console، 9 sections، 169,072 bytes، timestamp `2027-01-01 15:42:47Z`، imports تشمل `ole32.dll` وMinGW/GCC runtime. | metadata متوافقة مع اختبار native WASAPI؛ لكنها لا تثبت تشغيل هذا binary بعينه أو نجاح smoke test له. |

حقول PE timestamp metadata وليست دليلاً موثوقاً مستقلاً على زمن الإنشاء أو source snapshot. كما ظهرت GCC Rev7 وRev8 marker strings معاً في بعض executables الجذرية وبعض executables المولّدة حالياً من CMake؛ لذا لا نعدّ هذا وحده دليلاً على خلط compiler objects أو مشكلة ABI.

### 38.5 علاقتها بأهداف البناء وسجلات الاختبار

- يعرّف `CMakeLists.txt` أهداف `audio_tests` و`wasapi_smoke_test`، لكنه لا يعرّف `audio_tests_audit` أو `audio_tests_san`. ولا يظهر لهذين الاسمين target معروف في `build.ninja`؛ لذلك نحتفظ بهما كـ artifacts منفصلة لا ننسبها إلى CMake build الحالي.
- يربط build graph الحالي `audio_tests` بمكتبة `audio_engine_headless`، بينما تربط أهداف WASAPI مثل `wasapi_smoke_test` بالمكتبة الأصلية `audio_engine`. أما `audio_wasapi.o` الجذري فيحتوي فعلياً رموز WASAPI، ولا يشبه Headless stub المولّد.
- يختلف `MyProject/audio_tests.exe` عن `MyProject/build/windows-wasapi-diagnostic/audio_tests.exe` في Blob SHA والحجم. ويظهر `Testing/Temporary/LastTest.log` مسار التنفيذ صراحةً كـ `C:/Users/Mr Kalthen Roy Man/Desktop/MyProject/build/windows-wasapi-diagnostic/audio_tests.exe`؛ لذلك لا ننسب نتيجة 10,690 checks التاريخية إلى ملف الجذر أو إلى `audio_tests_audit.exe` أو `audio_tests_san.exe`.
- لا توجد في المواد المحفوظة log/exit status موثقة لكل واحد من executables الجذرية الثمانية، ولا نملك دليلاً على تشغيل audit أو sanitizer binary. لا تخلط بين وجود runtime imports/handlers وبين أن الأداة نُفذت بنجاح.
- ملفات GCC التنفيذية تعتمد على MinGW runtime DLLs مثل `libstdc++-6.dll` و`libgcc_s_seh-1.dll` و`libwinpthread-1.dll`؛ ونسخة sanitizer تعتمد على Clang libc++ وDynamic ASan runtime. هذا قيد بيئة/توزيع يجب أخذه في الحسبان عند تشغيلها مستقبلاً خارج بيئة MSYS2 المناسبة، وليس عيباً برمجياً مؤكداً في سياق حفظها كأصول مرجعية.

### 38.6 القرار وإغلاق المجموعة K

1. تمت مراجعة **8/8** من ملفات الجذر وفق نوعها: أربعة COFF objects وأربعة PE executables. لذلك تتحول علامات الجرد في القسم F إلى `[x]` ويصبح إجمالي الجرد **148/148 (100%)**.
2. هذا الإغلاق يخص الفحص البنيوي/الجنائي للـ artifacts فقط. لا يثبت مصدرها من `MyProject.rar` ولا أوامر بنائها أو أنها نُفذت؛ تبقى هذه القيود مفتوحة تحت `INV-0005`، ولا تُغلق إلا بتوفير الأرشيف الأصلي أو manifest استخراج موثوق وbuild commands/logs تربط كل artifact بالـ source/toolchain.
3. لا نضيف finding برمجياً جديداً من هذه المجموعة؛ إجمالي findings يبقى **208** (96 خارج `.orig` و112 داخل `.orig`). و`INV-0005` قيد provenance/أرشفة وليس عيباً تقنياً مؤكداً.
4. لا نحذف أو نستبدل أو نعيد تسمية أي من الثنائيات الجذرية أو المرجعية. قرار الاحتفاظ بها أو نقلها يجب أن يكون تغيير أرشفة منفصلاً بعد حفظ provenance.
5. لم يُشغّل build أو CTest أو أي executable أو sanitizer، ولم تتغير ملفات source أو CMake أو tests. ستتم اختبارات Windows الموجهة لاحقاً بعد انتهاء المراجعة الشاملة.

**الخلاصة:** اكتملت المجموعة K بمراجعة 8/8، واكتمل جرد العناصر الـ148 وفق معيار نوع كل عنصر. تبقى الملاحظات الفنية الـ208 مفتوحة وقيد المعالجة اللاحقة، ويبقى إثبات منشأ الثنائيات الجذرية قيداً مفتوحاً في `INV-0005`.

---

## 39. مراجعة ترابط الملاحظات الـ208 وتوحيد أولويات المعالجة

> **ملاحظة زمنية:** يعكس هذا القسم لقطة المراجعة عند 208 ملاحظات (96 خارج `.orig` و112 داخلها) كما كانت في commit `7842a945`. حدّث القسم 40 العدد إلى 209، ثم أضاف القسم 41 ثلاث ملاحظات مستقلة؛ لذلك أصبحت الأعداد الحالية 212 (96 + 116)، وتُعدّ أرقام الأولويات في القسم 41 هي الأحدث.

**الهدف:** تحليل الملاحظات كمنظومة مترابطة، وتحديد جذور الخلل المشتركة والاعتماديات بين المسارات، والفصل بين الملاحظات المتشابهة التي ليست تكراراً. هذا القسم خريطة عمل تمهيدية قبل تصميم الإصلاحات؛ ولا يمثل إصلاحاً للمصدر أو إغلاقاً لأي finding.

### 39.1 سلامة الجرد والتوزيع

- عدد المعرّفات الفنية الفريدة هو **208**: منها **96** خارج miniaudio.h.orig و**112** داخلها. يظهر CR-DIAG-0005 مرتين في أسطر الجدول لأنه أعيد عرضه داخل قسم أدلة المجموعة I، لكنه معرّف واحد ولا يُحسب مرتين.
- الملاحظات الـ112 في miniaudio.h.orig ليست كلها من نوع واحد: تضم أخطاء موروثة من upstream 0.11.26، وتعديلات محلية أدخلت سلوكاً جديداً، وإضافات محلية لم تُكمل التحقق، وحدوداً تتطلب بيئة خاصة. وجود العيب في upstream لا يعفي النسخة المرشحة من إصلاحه إذا كان ضمن نطاق دعمها.
- لا تمثل الأعداد التالية 208 عيباً مؤكداً قابلاً للإصلاح؛ فهي تشمل عيوباً مؤكدة، ومخاطر مشروطة، وفجوات اختبار، وقيود API/منصات، وملاحظات توثيق ومنشأ.

| الأولوية المسجلة حالياً | العدد | ملاحظة |
|---|---:|---|
| عالية | 36 | تتطلب فرزاً مبكراً بحسب أثر الذاكرة والتزامن وتعطل العملية وشروط التفعيل. |
| متوسطة إلى عالية | 33 | تُعامل ضمن موجة المعالجة المبكرة إذا كان مسارها ضمن منصات الدعم. |
| متوسطة | 68 | تُرتّب بعد حسم الاعتماديات والأسباب المشتركة. |
| منخفضة إلى متوسطة | 19 | غالباً عقد API أو حالات حدية أو قيود منصة تحتاج قراراً. |
| منخفضة | 45 | تحسينات وتحصين وتوثيق؛ لا تسبق إصلاحات السلامة. |
| معلوماتية | 3 | حدود موثقة لا تعني بالضرورة وجود خلل تشغيلي. |
| معلوماتية إلى منخفضة | 2 | تحسينات أو عقود داخلية منخفضة الأثر. |
| معلوماتية إلى متوسطة | 1 | قيد متعلق بنسخة V2 وحدود telemetry. |
| غير محددة صراحةً | 1 | CR-ORIG-0076؛ تحتاج تحديد أولوية بعد حسم عقد Emscripten وعمر Worklet scope/stack. |
| **الإجمالي** | **208** | لا توجد أولوية حرجة مسجلة حالياً؛ لا يعني ذلك عدم وجود مخاطر عالية الأثر. |

### 39.2 خريطة النطاقات داخل miniaudio.h.orig

| نطاق المعرّفات | المجموعة | محور الترابط |
|---|---|---|
| CR-ORIG-0001..0008 | primitives المشتركة وsemaphore وWASAPI/duplex | النوع الفعلي لكائن المزامنة، فشل تهيئته، معاملة reroute وrollback بدء duplex. |
| CR-ORIG-0009..0015 | DirectSound وWinMM | صلاحية نتائج/مؤشرات capture، ودورة حياة headers والـ buffers وrollback/stop. |
| CR-ORIG-0016..0022 | ALSA وPulseAudio | أخطاء poll/wakeup، إيقاف/بدء duplex، وفقدان أخطاء stream/mainloop. |
| CR-ORIG-0023..0040 | JACK وCoreAudio | callbacks العامة، سعة port arrays، إعادة ضبط buffer، teardown، وإتاحة callbacks/الموارد في مسارات real-time. |
| CR-ORIG-0041..0051 | sndio وOpenBSD audio4 وOSS | تسرب handles، دلالات start/stop، frame/byte units، صيغ PCM وparsing. |
| CR-ORIG-0052..0065 | AAudio وOpenSL/ES | التهيئة الجزئية، duplex reroute/stop، إدارة buffers والـ drain ومزامنة callbacks. |
| CR-ORIG-0066..0076 | Null وWeb Audio | event/semaphore lifecycle، الإذن غير المتزامن، تحرير MediaStream/context، وWorklet lifetime. |
| CR-ORIG-0077..0079 | FLAC/Vorbis | دقة الحسابات وحدود seek/frame/sample. |
| CR-ORIG-0080..0093 | Resource Manager | التهيئة والعمال وطابور jobs وترتيب التنفيذ والصفحات والـ seek وتحرير الموارد وهوية المورد. |
| CR-ORIG-0094..0098 | Node Graph | صحة linked lists، منع الدورات، rollback لعقد DSP والتحقق من state/null. |
| CR-ORIG-0099..0108 | Engine | ملكية الصوت، listeners، ساعة seek، mailbox للـ seek/fade، ونتائج range/loop/pitch. |
| CR-ORIG-0109..0112 | dr_wav / AIFF / RIFF | طول chunks، offsets، حدود الملف، والتحويلات العددية الكبيرة. |

### 39.3 جذور مشتركة وعلاقات الاعتماد

| عائلة السبب | الملاحظات المرتبطة | العلاقة الصحيحة وترتيب الحسم |
|---|---|---|
| **سلامة مزامنة الطلبات بين control thread وaudio thread** | CR-MINIAUDIO-0001، CR-MINIAUDIO-0003، CR-ORIG-0102، CR-ORIG-0108، ومعها CR-MINIAUDIO-0005 وCR-FADETEST-0001..0003 | CR-MINIAUDIO-0001 وCR-ORIG-0108 يصفان النمط نفسه تقريباً في نسختين/ملفين: نشر مجموعة حقول fade ثم مسح sentinel دون إثبات أن المستهلك يقرّ الإصدار نفسه. يلزم تصميم mailbox/version protocol واحد ثم تطبيقه على كل نسخة ذات صلة. CR-ORIG-0102 هو النمط نفسه في seek لكنه قناة مستقلة؛ لا يُغلق بمجرد إصلاح fade. CR-MINIAUDIO-0003 تصادم sentinel مستقل في عقد المدخلات، ويجب حله مع تصميم حالة pending. لا يمكن اعتماد الاختبارات الحالية وحدها قبل إصلاح فجوة ترجمة engine في CR-MINIAUDIO-0005 وتصحيح مسارات فشل test harness. |
| **Semaphore وjob queue وResource Manager** | CR-ORIG-0001..0003، CR-ORIG-0080..0093، والارتباط المباشر بـ CR-ORIG-0099 | ابدأ بتصحيح storage/type ونتائج تهيئة semaphore، ثم ثبّت عقد نجاح/فشل queue post وworker stop/join، ثم أصلح callers التي تغيّر ownership/state قبل أن تضمن جدولة job. CR-ORIG-0081 (فشل إنشاء worker لاحق مع بقاء العمال السابقين) يعتمد عليه مسار Engine في CR-ORIG-0099: لا يجوز تحرير manager بعد فشل init قبل إيقاف العمال الذين قد يستعملونه. CR-ORIG-0082 (quit post عند queue ممتلئ) مختلف عن فشل thread creation، لكنه يحتاج آلية stop لا تعتمد على slot عادي. CR-ORIG-0085..0092 نتائج متعددة لفشل جدولة التحرير/الـ map/unmap/seek/requeue؛ تعالج بعد تعريف queue semantics موحدة، مع rollback خاص بكل عملية. |
| **Rollback في دورة حياة backend/duplex** | CR-ORIG-0008، CR-ORIG-0013..0015، CR-ORIG-0018، CR-ORIG-0024، CR-ORIG-0032..0038، CR-ORIG-0052..0060، CR-ORIG-0066..0071 | المبدأ المشترك هو عدم إعلان init/start/stop كعملية ذرية إذا نجح نصفها فقط. لكن CR-ORIG-0008 يخص فشل start بعد بدء طرف، بينما CR-ORIG-0018 يخص فشل init بعد إنشاء موارد capture؛ ليسا duplicate ويحتاج كل منهما rollback بمرحلة lifecycle مختلفة. يجب توحيد قواعد ملكية الموارد وflags الخاصة بالنجاح الجزئي، ثم تطبيقها في كل backend وعدم افتراض أن generic wrapper ينظف ما أنشأه backend. |
| **Callbacks وreal-time وreentrancy** | CR-AUDIOH-0001، CR-INTERNAL-0001..0004، CR-ORIG-0029، CR-ORIG-0034، CR-ORIG-0061، CR-ORIG-0073، CR-AUTODIAG-0001..0002 | لا تجمع هذه كلها في إصلاح واحد: منها user callback تحت lock، ومنها تخصيص/تحرير داخل real-time callback، ومنها data race، ومنها خطر teardown غير مثبت، ومنها COM callbacks حاجبة/قابلة لرمي الاستثناء. المعيار المشترك هو تحديد ما يُسمح به داخل callback، وضمان quiescence قبل تحرير الذاكرة، ومنع الاستثناءات/الأقفال/IO غير المسموح بها بحسب عقد كل API. CR-ORIG-0073 يبقى احتمالاً يحتاج تحققاً على إصدار Emscripten/browser المستهدف، وليس use-after-free مثبتاً حالياً. |
| **Device reroute واكتشاف التغير** | CR-ORIG-0004..0006، CR-ORIG-0008، CR-WASAPI-0001، INV-0004 | CR-ORIG-0005 يتطلب transaction lock كامل حول stop/reroute/start، وCR-ORIG-0006 يخص role filter، وCR-WASAPI-0001 يخص إعادة اكتشاف/إزالة endpoint في محرك المشروع. هذه مسارات متجاورة لكنها ليست نفس العيب. يجب ألا يُستنتج نجاح reroute من وجود notification فقط. |
| **نزاهة نتائج WASAPI التشخيصية** | CR-AUTODIAG-0004..0006، CR-AUTODIAG-0011، CR-DIAG-0002..0005، CR-SMOKE-0001..0003، CR-README-0001/0003..0005، CR-REPORT-0003، CR-SCRIPT-0002، CR-CMAKE-0003 | هذه أربعة مستويات منفصلة: تصنيف event على أنه Render transition؛ ربطه زمنياً بسبب/recovery؛ اتساق نافذة جمع الأحداث مع baseline/final؛ وإثبات أن meter يسجل نغمة المحرك لا تطبيقاً آخر على endpoint. ثم تأتي حدود smoke/audibility والـ phase state machine والتوثيق/summary. إصلاح false positive في CR-AUTODIAG-0004 وحده لا يحل إثبات الصوت أو recovery. |
| **هوية البيانات والـ cache وعمر PCM** | CR-AUDIOH-0017، CR-LEGACY-0002..0003، CR-README-0002، CR-REPORT-0002، مع CR-ORIG-0093 | افصل بين عمر المصدر الذي يتم نسخه خلال API call، وهو مختلف عن عمر SoundBuffer المملوك، وبين cache identity التي تعتمد على pointer/hash. CR-AUDIOH-0017 وlegacy cache يمكن أن يعيدا محتوى قديماً عند إعادة استخدام العنوان؛ CR-LEGACY-0002 ميزانية ذاكرة، و0003 كلفة نسخ، وليسا نفس مشكلة الهوية. CR-ORIG-0093 تصادم hash لمعرف مورد آخر، لا يُدمج تلقائياً مع pointer-key cache. |
| **Graph topology ودورة حياة العقد** | CR-ORIG-0094..0098، CR-ORIG-0099 | CR-ORIG-0094 يربط output bus بقائمة/قفل bus خاطئ أثناء النقل؛ CR-ORIG-0096 يسمح بدورة recursive؛ وهما invariantان مختلفان. CR-ORIG-0095 rollback لتخصيص DSP node. يجب تثبيت topology/attach/detach invariants قبل الاعتماد على attach داخل Engine. |
| **الوحدات والأحجام وصيغ الصوت** | CR-ENGINE-0003، CR-DSP-0001..0003، CR-ORIG-0007، 0011، 0044، 0046، 0047، 0049..0057، 0077..0079، 0101، 0105، 0109..0112 | الجذر المشترك هو دقة التمثيل والتحويل (frames/bytes/samples/sec، signed/unsigned، حجم chunk المتبقي مقابل حجم الملف). لكنه ليس دليلاً على خلل واحد مشترك؛ يجب إضافة invariants واضحة لكل API/format، مع checked arithmetic وحدود تحويل صريحة. CR-ORIG-0101 خطأ timebase بعد seek، بينما 0102 سباق فقد الطلب و0103 ابتلاع نتيجة seek؛ لا تدمجها بسبب وجود كلمة seek. |
| **عقود API والتحقق من المدخلات** | CR-AUDIOH-0002..0016، CR-ORIG-0097..0098، 0104..0107، CR-TEST-0001..0003 | وحّد سياسة قبول NULL/enum/NaN/Inf/range/loop، وميّز بين نتائج getters وsetters وعمليات async. اختبارات NaN/Inf الحالية نفسها تحتاج تقوية؛ لا تعتمد على assertion يسمح لـ NaN أو يقرأ مخرجات بعد فشل العملية. |
| **البناء والتغطية والتوثيق والمنشأ** | CR-CMAKE-0001..0007، CR-MINIAUDIO-0005، CR-FADETEST-0001..0003، CR-DSP-0001، CR-WASAPI-0004، CR-SCRIPT-0001..0003، CR-README-0001..0005، CR-REPORT-0001..0005، CR-V2CHANGE-0001، INV-0001..0006 | يجب أن تسبق اختبارات كل إصلاح قابلية ترجمة الجزء المعني فعلاً، وأن يكون source commit وbinary hash والـ toolchain والـ command line محفوظة. نتيجة CTest الحالية لا تغطي WASAPI ولا تثبت تشغيل كل binaries. الوثائق لا تُصلح الخلل التنفيذي، لكنها تمنع ادعاء نجاح غير مدعوم وتوفر provenance. |

### 39.4 ترتيب المعالجة المقترح بالاعتماديات

هذا ترتيب تصميم/إصلاح مقترح، وليس أمراً بتنفيذ الإصلاح الآن. قد تتوازى بعض الأعمال بعد تثبيت العقود، لكن لا نتجاوز الاعتماد السابق:

1. **تثبيت primitives والتزامن:** حسم نوع/ملكية semaphore في CR-ORIG-0001، عقد القيمة في 0002، وفشل تهيئة queue في 0003؛ ثم تحديد نموذج موحد لطلب control→audio thread (generation/sequence أو command queue بلا mutex على audio callback) لمجموعة fade/seek. يجب فصل sentinel validation عن atomic snapshot/ack.
2. **Resource Manager وjob queue:** إصلاح إنشاء العمال/إيقافهم، فشل quit dispatch، وإخفاق post/notification مع rollback لحالة المورد؛ ركّز على CR-ORIG-0080..0092. هذه المرحلة تسبق التحقق من cleanup في Engine لأن CR-ORIG-0081 يمكن أن يترك عاملاً يستخدم manager بعد فشل init، وهو ما يتقاطع مباشرةً مع CR-ORIG-0099.
3. **معاملات backend lifecycle:** وضع سياسة عامة للـ partial init/start/stop ثم تطبيقها على WASAPI/DirectSound/WinMM/ALSA/PulseAudio/JACK/CoreAudio/sndio/audio4/OSS/AAudio/OpenSL/Null/Web Audio. اختبر rollback لكل طرف duplex ولكل مورد بحسب ما تم تهيئته؛ لا تفترض أن فشل generic init/start ينظف backend تلقائياً.
4. **Node Graph:** تثبيت قواعد attach/detach وقوائم buses والأقفال ومنع cycles ثم rollback عقد DSP (CR-ORIG-0094..0098). يجب أن تسبق هذه المعالجة الاعتماد على attach داخل Engine.
5. **Engine وAPI المشترك:** معالجة CR-ORIG-0099..0108 بعد أساس Resource Manager/Node Graph، مع الفصل بين listener default، وحدة الساعة، mailbox seek، إظهار فشل seek، null guards، finite pitch، range/loop results، وmailbox fade. عالج في الوقت نفسه النسخة الحالية من fade في CR-MINIAUDIO-0001..0003، ولا تنس فجوة compile/test في CR-MINIAUDIO-0005.
6. **دقة PCM/DSP والـ decoders:** عالج frame/byte/sample units، sample-rate conversion، overflow وchunk boundaries (ومنها CR-ORIG-0109..0112 وCR-ORIG-0077..0079) مع اختبارات malformed inputs وlarge-file وmulti-rate.
7. **مراقبة WASAPI وصحة التشخيص:** بعد إصلاح backend/device state، افصل notification عن transition، واربط الحدث بالـ endpoint/render role وبنافذة زمنية وبـ recovery counter؛ ثم افصل endpoint peak عن signal attribution واختبر loopback. أصلح state machine في الاختبار التفاعلي، ثم summary parser، وبعد ذلك صحح README/report/changelog لتصف ما يقيسه البرنامج فقط.
8. **إغلاق فجوات البناء والتغطية والتوثيق:** compile-only targets للمسارات التي لا يغطيها الاختبار الحالي، تقوية test harness وNaN/Inf assertions، توثيق toolchain/command lines، وحدود CI وCTest. تؤجل الاختبارات الفعلية إلى جلسة Windows المخطط لها وبعد إكمال المراجعة.

### 39.5 قرارات منع التكرار وسلامة الاستنتاج

- لا ندمج CR-MINIAUDIO-0001 مع CR-ORIG-0108 في سجل واحد: هما آلية متشابهة في ملفين/نسختين، ويجب أن يثبت الفحص أن الإصلاح يغطي الملف المرشح لا النسخة المرجعية فقط. كما أن CR-ORIG-0102 مشكلة mailbox أخرى للـ seek وليست تكراراً لـ fade.
- لا ندمج CR-ORIG-0008 مع CR-ORIG-0018: الأول failure أثناء **start** بعد نجاح طرف، والثاني failure أثناء **init** بعد تخصيص موارد طرف capture.
- لا ندمج CR-ORIG-0081 و0082: الأول فشل إنشاء worker بعد إنشاء workers سابقة؛ والثاني فشل إرسال quit عند shutdown. هما يحتاجان آلية إيقاف متينة واحدة لكنهما مسارا فشل مستقلان.
- لا ندمج CR-ORIG-0094 مع 0096: الأول خطأ detach/lock/list ownership عند نقل output bus؛ والثاني قبول cycle قد يؤدي إلى recursion غير محدود.
- لا نعامل CR-AUTODIAG-0004/0005/0006/0011 على أنها ملاحظة واحدة: صلاحية event classification، وسببية recovery، واتساق نافذة القياس، ونسبة peak إلى إشارة محرك الاختبار أربعة شروط مستقلة لصحة الاستنتاج.
- لا نعد CR-ORIG-0073 عيب use-after-free مثبتاً؛ يبقى خطراً محتملاً إلى أن يثبت عقد destroy/quiescence في Emscripten/browser المستهدف. ولا نعد الاحتفاظ بـ stack في CR-ORIG-0076 تسرباً مؤكداً قبل حسم عقد Worklet scope وعمر الصفحة.
- لا نغلق الملاحظات الموثقة كقيود (مثل CR-CMAKE-0003 وCR-AUDIOH-0017 وCR-AUDIOH-0020) بمجرد إعادة صياغتها؛ يتطلب الأمر قرار API/سياسة واضحة، أو توثيق سبب إبقائها كقيد مقبول.

### 39.6 تصحيح سجل المراجعة

كان صف CR-ORIG-0003 ينتهي بعد حقل الأولوية فقط؛ أما الدليل والحل وحالة inherited/open فكانت ملحقة بنهاية صف CR-ORIG-0008. تم نقل النص إلى صف CR-ORIG-0003 وإعادة CR-ORIG-0008 إلى حدوده الصحيحة. تحققنا من وجود ستة حقول لكل من الصفين ومن بقاء المعرّفات الـ208 دون إضافة finding فني أو حذف واحد. سُجل هذا الخلل الداخلي وإصلاحه في INV-0006.

**الخلاصة:** أصبحت لدينا خريطة اعتماديات وأولوية عملية للملاحظات الـ208. الأولوية ليست حسب ترتيب المعرّفات أو عددها، بل حسب سلامة الذاكرة والتزامن، وملكية الموارد، وصحة state transitions، ثم صحة البيانات والـ decoder/API، ثم نزاهة الاختبارات والتوثيق. لم تُعدّل ملفات المصدر أو CMake أو الاختبارات، ولم يُنفذ build أو CTest أو أي executable.

---

## 40. التدقيق المعمق لـ semaphore وjob queue (CR-ORIG-0001..0003)

**النطاق:** تتبّع تعريف ma_semaphore وفروعه المنصّية، وعمليات init/wait/release/uninit، ثم ma_job_queue_init_preallocated() وعمليات queue downstream حتى Resource Manager. أُضيفت ملاحظة مستقلة عن حد تمثيل slot اكتُشفت أثناء تتبع queue (CR-ORIG-0113). هذا تدقيق ساكن فقط؛ لم يُعدّل المصدر ولم يُشغّل build أو CTest أو executable.

### 40.1 مصفوفة التفعيل حسب المنصة والـ macros

| الإعداد | تنفيذ semaphore الفعلي | أثره على النتائج |
|---|---|---|
| Linux مع threading مفعّل، وبدون MA_NO_NATIVE_SEMAPHORE | MA_USE_NATIVE_SEMAPHORE؛ يستخدم sem_t داخل مساحة ma_semaphore.lock. | يفعّل مشكلة نوع التخزين في CR-ORIG-0001، ويستخدم تحويل int إلى unsigned int في CR-ORIG-0002. |
| Linux مع MA_NO_NATIVE_SEMAPHORE | pthread mutex + condition variable. | يتجنب مسار sem_t المحلي، لكنه يبقي غياب توحيد التحقق من initialValue، كما أن تنفيذ الانتظار الاحتياطي يخزن القيمة كـ int. |
| POSIX غير Linux مع threading مفعّل | pthread mutex + condition variable. | ينطبق اختلاف سلوك القيمة السالبة بين fallback وWindows. |
| Windows مع threading مفعّل | CreateSemaphore() وhandle أصلي. | لا ينطبق تخزين sem_t، لكن فشل إنشاء handle يُعاد من ma_semaphore_init() ويُبتلع لاحقاً في job queue. |
| MA_NO_THREADING | لا يُبنى مسار semaphore العامل؛ ويُجبر Resource Manager افتراضياً على non-blocking مع jobThreadCount=0. | لا ينطبق CR-ORIG-0001/0002 على primitive غير موجود في هذا البناء؛ أما طلب queue blocking فيُرفض بـ MA_INVALID_OPERATION. |
| Linux مع MA_NO_PTHREAD_IN_HEADER | يتحول ma_pthread_mutex_t في واجهة miniaudio إلى union ثابت الحجم (char[40] مع محاذاة ma_uint64). | هذا لا يجعل مساحة lock كائناً من نوع sem_t؛ تبقى ملاحظة النوع في CR-ORIG-0001 قائمة. |

### 40.2 CR-ORIG-0001 — تخزين native semaphore في عضو غير معلن كـ sem_t

- المسار مفعّل افتراضياً على Linux عندما تكون threading مفعّلة ولا يعرّف المستهلك MA_NO_NATIVE_SEMAPHORE؛ يضيف include لـ semaphore.h ويعرّف MA_USE_NATIVE_SEMAPHORE (السطر 12,010–12,014 في miniaudio.h الحالي).
- ma_semaphore يعلن lock كـ ma_pthread_mutex_t (4,496–4,502)، لكن التنفيذ يمرّر &pSemaphore->lock إلى sem_init/sem_wait/sem_post/sem_destroy بعد cast إلى sem_t* (18,364–18,401). عضو البنية لا يتغير نوعه الفعلي بسبب cast.
- فحوص sizeof(sem_t) <= sizeof(ma_pthread_mutex_t) وoffset-based alignment عند 18,351–18,354 تتحقق من الحجم والمحاذاة فقط؛ لا تثبت توافق النوع أو أن العضو كائن sem_t. وفي وضع MA_NO_PTHREAD_IN_HEADER يكون العضو union تخزين ثابتاً، وليس sem_t أيضاً.
- بمقارنة الدالة مع upstream mackron/miniaudio tag 0.11.26 (commit blob b8f61372d97c88b54b97227a5d1d60902726b8e4)، يستخدم upstream pthread mutex + condition variable ولا يحتوي MA_USE_NATIVE_SEMAPHORE. إذن native storage تغيير محلي، وليس عيباً موروثاً من ذلك الإصدار.
- مرجع اللغة: C11 committee draft N1570، §6.5p6–7، يعرّف effective type للوصول إلى قيمة object بالـ declared type ويقيد أنواع lvalue المسموح بها؛ فحص الحجم والمحاذاة لا يعالج هذا التعارض (N1570: https://nepsweb.co.uk/langstand/isoC/WG14/n1570.pdf).

**قرار التدقيق:** يبقى finding عالي الأولوية. لا أعتبره مجرد تحذير ABI أو مسألة حجم؛ العقد الفعلي للكائن الذي يتلقى عمليات sem_* لا يطابق نوع العضو المعلن. يلزم تصميم تخزين semaphore صحيح النوع على Linux، مع قرار صريح بشأن الحفاظ على layout العام بدلاً من الاعتماد على cast إلى مساحة mutex.

### 40.3 CR-ORIG-0002 — initialValue دون عقد تحقق موحد

- التوقيع العام MA_API ma_semaphore_init(int initialValue, ...) يجعلها واجهة يمكن أن يستدعيها المستهلك، وليس helper داخلياً لا يرى إلا قيماً ثابتة.
- في native Linux يتحول الوسيط إلى (unsigned int)initialValue قبل sem_init() (18,364). قيمة سالبة تتحول إلى قيمة unsigned كبيرة، وقد يرفضها sem_init() لأن القيمة تتجاوز SEM_VALUE_MAX؛ وتعيد الدالة خطأ النظام بدلاً من تطبيق معنى موحد للقيمة السالبة.
- في pthread fallback تُخزّن القيمة كما هي في pSemaphore->value (18,416)، بينما ينتظر ma_semaphore_wait__posix() فقط عندما تكون القيمة مساوية للصفر ثم ينقصها (18,451–18,456). لذلك القيمة السالبة لا تنتج سلوك انتظار مكافئاً لـ native path.
- في Windows يُحوّل الوسيط إلى LONG ويمرر إلى CreateSemaphore() (18,580–18,585)، وتعيد الدالة خطأ إذا فشل إنشاء الـ handle. لا يوجد تحقق موحد في طبقة API قبل اختيار backend.
- استدعاءات miniaudio الداخلية التي راجعتها تمرر 0 أو 1 (queue، Null device، وWASAPI command semaphore)؛ لم أجد internal caller يمرر قيمة سالبة. لذلك تصنيف الملاحظة يخص عقد API العام واتساق المنصات، ولا يعني وجود مسار داخلي معروف يمرر قيمة خاطئة.
- توضح مواصفة POSIX أن sem_init() قد يفشل إذا تجاوزت القيمة SEM_VALUE_MAX، وأن استخدام semaphore لاحقاً يكون بعد نجاح التهيئة (POSIX sem_init: https://manpages.ubuntu.com/manpages/resolute/man3/sem_init.3posix.html).

**قرار التدقيق:** تبقى الملاحظة منخفضة إلى متوسطة. يلزم تعريف نطاق القيم المقبولة بشكل صريح والتحقق من initialValue >= 0 قبل dispatch إلى backend، ثم توحيد كيفية التعامل مع الحد الأعلى/فشل الإنشاء. لا أضيف finding مستقلاً لعدم وجود caller داخلي سالب حالياً.

### 40.4 CR-ORIG-0003 — فشل تهيئة semaphore لا يمنع إعلان queue جاهزاً

سلسلة التحكم المؤكدة في المصدر:

1. ma_job_queue_init_preallocated() يصفّر pQueue، يهيّئ slot allocator، ثم يستدعي ma_semaphore_init(0, &pQueue->sem) عندما يكون الطابور blocking؛ لكن النتيجة لا تُحفظ ولا تُفحص (قرابة 19,702–19,724 في .orig). بعد ذلك يخصص dummy head ويعيد MA_SUCCESS.
2. ma_job_queue_init() لا يرى فشلاً لأن الدالة السابقة أعادت النجاح؛ فيضع _ownsHeap=MA_TRUE ويعلن queue ناجزاً.
3. ma_job_queue_uninit() يستدعي ma_semaphore_uninit() اعتماداً على flag blocking فقط، ولا يوجد flag مستقل يثبت أن semaphore init نجح. لذلك قد يُدمّر primitive غير مهيأ.
4. ma_job_queue_post() يتجاهل نتيجة ma_semaphore_release() بعد ربط job بالقائمة، وma_job_queue_next() يتجاهل نتيجة ma_semaphore_wait() قبل فحص القائمة؛ وبذلك لا تُنقل أخطاء primitive إلى مستهلك queue، وقد تعود العملية بنتيجة لا تشرح فشل الإشارة أو الانتظار.
5. إعداد Resource Manager الافتراضي يحدد jobThreadCount=1 وflags=0؛ ويُهيّئ queue بـ jobQueueConfig.flags=0، أي blocking. بعد ذلك ينشئ worker. حلقة العامل تنهي نفسها عندما تعيد ma_resource_manager_next_job() أي نتيجة غير MA_SUCCESS. لذلك إذا عاد wait بخطأ وتم تجاهله ثم وجد queue فارغاً وأعاد MA_NO_DATA_AVAILABLE، ينهي العامل الحلقة. أما سلوك primitive غير المهيأ نفسه فقد يختلف حسب backend؛ لا أزعم نتيجة runtime موحدة من التحليل الساكن وحده.

المواصفة المرجعية تذكر أن sem_init() يجب أن ينجح قبل استخدام semaphore، وأن sem_destroy() مخصص لـ semaphore سبق تهيئته بـ sem_init() (POSIX sem_init: https://manpages.ubuntu.com/manpages/resolute/man3/sem_init.3posix.html؛ Linux sem_destroy: https://www.kernel.org/pub/linux/docs/man-pages/book/man-pages-6.11.pdf).

**المنشأ:** تجاهل نتيجة ma_semaphore_init() داخل queue موجود في upstream 0.11.26 نفسه؛ native semaphore المحلي ليس أصل هذا العيب، لكنه يضيف backend آخر يمكن أن يفشل وتُبتلع نتيجته في المسار نفسه.

**قرار التدقيق:** تبقى الملاحظة متوسطة. يجب فحص نتيجة init وإرجاعها قبل نشر queue، وتنظيف slot allocator والـ heap عند الفشل، وتمييز semaphore المهيأ عن غير المهيأ حتى لا يستدعي uninit primitive لم ينجح init له. ويجب حسم سياسة فشل release/wait حتى لا يُعلن نجاح post أو يعاد empty queue بينما فشلت عملية الإشارة/الانتظار. لا تدمج هذه الملاحظة مع CR-ORIG-0081 (فشل إنشاء عامل بعد إنشاء عامل سابق) أو CR-ORIG-0082 (فشل إرسال quit عند shutdown)، لأن مراحل الفشل مختلفة.

### 40.5 CR-ORIG-0113 — حد slot في job queue أضيق من سعة allocator

أثناء تتبع job queue ظهرت فجوة مستقلة عن semaphore:

- ma_slot_allocator_config.capacity وma_slot_allocator.capacity من نوع ma_uint32 (6,741 و6,752–6,758)، كما أن ma_slot_allocator_alloc() يبني token من slotIndex ذي 32 bit (19,389–19,398).
- ma_job.breakup.slot معلن ma_uint16 (6,811–6,817)، وma_job_extract_slot() يعيد ma_uint16 بعد اقتطاع أقل 16 bit (19,471–19,474).
- ma_job_queue_get_heap_layout() لا يتحقق إلا من capacity != 0 ولا يفرض سقفاً متوافقاً مع عرض slot (19,619–19,625). لاحقاً تستخدم ma_job_queue_post() نتيجة ma_job_extract_slot(slot) مباشرةً كفهرس لـ pJobs (19,813–19,816)، ويستخدم ma_job_queue_next() الاستخراج نفسه للقراءة وتحريك head (19,900–19,913).
- لأن allocator يستهلك slot 0 كـ dummy head، فإن capacity=65,536 يسمح بوصول فهرس 65,535. هذا الفهرس قابل للتمثيل في المسار الافتراضي المحمي بالقفل؛ لكن في المسار التجريبي lock-free يمكن أن يلتبس مؤقتاً مع sentinel 0xFFFF أثناء نافذة ما بين نشر next وتحديث tail، لأن الفحص ينظر إلى أقل 16 bit فقط. أما capacity=65,537 أو أكثر فتسمح بالوصول إلى index=65,536؛ وهذا أول فهرس لا يمكن تمثيله في ma_uint16، فيُقتطع إلى 0 عند الفهرسة، فيتسبب في alias مع dummy slot. لذلك الحد المحافظ المشترك للوضعين هو capacity<=65,535، بينما يمكن للوضع الافتراضي وحده قبول 65,536 إذا بقي محمياً بالقفل.
- تمت مطابقة البنية مع upstream 0.11.26؛ تعريف slot 16-bit وفحص capacity الذي يرفض الصفر فقط موجودان هناك أيضاً. هذا عيب موروث، لا تغيير محلي في هذه النسخة.

**قرار التدقيق:** تصنيف منخفض إلى متوسط لأن التفعيل يتطلب سعة كبيرة والوصول إلى الخانات العليا، لكنه خلل بنيوي في عقد public config. إما فرض capacity <= UINT16_MAX بوضوح، أو ترقية جميع تمثيلات slot وعمليات الاستخراج والمقارنة وsentinel إلى عرض موحد. يجب أن تشمل اختبارات الحدود 65,535 و65,536 و65,537 وأن تغطي المسارين الافتراضي والتجريبي؛ لم تُنفذ هذه الاختبارات الآن.

### 40.6 الأعداد الحالية وقرارات عدم التكرار

- أصبح عدد المعرّفات الفنية الفريدة **209**: 96 خارج miniaudio.h.orig و113 داخلها. أُضيف معرّف فني واحد فقط هنا (CR-ORIG-0113)؛ أما التدقيق المعمق لـ CR-ORIG-0001..0003 فقد وسّع الأدلة والاعتماديات ولم يضف أرقاماً مكررة.
- التوزيع الحالي حسب الأولوية المسجلة: عالية 36؛ متوسطة إلى عالية 33؛ متوسطة 68؛ منخفضة إلى متوسطة 20؛ منخفضة 45؛ معلوماتية 3؛ معلوماتية إلى منخفضة 2؛ معلوماتية إلى متوسطة 1؛ غير محددة 1. مجموعها 209.
- تبقى CR-ORIG-0001 محلية عالية الأولوية؛ CR-ORIG-0002 عقد API/اتساق منصات منخفض إلى متوسط؛ CR-ORIG-0003 فشل lifecycle موروث متوسط؛ وCR-ORIG-0113 حد سعة/تمثيل موروث منخفض إلى متوسط.
- لا نضيف finding منفصلاً عن تجاهل نتائج ma_job_queue_post/next هنا؛ فهي تضخّم أثر فشل semaphore init ضمن CR-ORIG-0003، ويجب مراجعتها مجدداً عند تصميم عقد queue. ولا نخلطها مع عيوب Resource Manager في 0081/0082.
- لا توجد تعديلات على miniaudio.h أو .orig أو CMake أو الاختبارات، ولم يُشغّل build أو CTest أو أي executable. نتائج التحقق المنصّي وfault injection واختبارات السعة تبقى مطلوبة في مرحلة الاختبار على Windows والمنصات الأخرى.

**الخلاصة:** حُسمت القراءة الساكنة الأولية لهذه المجموعة مع فصل واضح بين خطأ نوع التخزين المحلي، واختلاف عقد initialValue، وفشل تهيئة queue الموروث، وحد سعة slot المستقل. لا يُعدّ أي من ذلك إصلاحاً منفذاً؛ الخطوة التالية بعد اكتمال مراجعة بقية الملاحظات هي تصميم عقد semaphore/queue موحد ثم تنفيذ الإصلاحات واختبار مسارات الفشل على المنصات المستهدفة.

---

## 41. التدقيق التفصيلي لـ Resource Manager وjob queue (CR-ORIG-0080..0093)

**النطاق:** مراجعة تهيئة Resource Manager وإغلاقه، custom decoding backends، inline notifications، ملكية Data Buffer nodes، Data Buffer cleanup، Data Stream lifecycle، page refill، seek، execution ordering، إعادة إدراج jobs، ثم الهوية بالـ hash. تمت مراجعة المصدر MyProject/miniaudio.h.orig عند Blob SHA 02d2a91841fbc1650f655457420434f6924a4745 ومقارنته بـ upstream mackron/miniaudio 0.11.26 عند commit/blob b8f61372d97c88b54b97227a5d1d60902726b8e4. التحليل ساكن؛ لم يُشغّل build أو CTest أو executable.

### 41.1 نتيجة التحقق من الملاحظات القائمة

| المعرّف | نتيجة إعادة التدقيق | قرار الحالة |
|---|---|---|
| CR-ORIG-0080 | فحص مؤشر config القديم بدلاً من المؤشر المحلي الناتج عن ma_malloc ما زال قائماً. عند فشل التخصيص يكون مؤشر config غير NULL إذا قدم العميل مصفوفة، فيتجاوز فرع الخطأ ثم ينسخ إلى المؤشر المحلي NULL. | صحيحة ومفتوحة؛ عيب موروث. |
| CR-ORIG-0081 | عند فشل إنشاء worker لاحق، ينظف مسار الخطأ mutex والطابور دون إرسال stop أو انتظار العمال الذين نجح إنشاؤهم سابقاً. | صحيحة ومفتوحة؛ خطر worker orphan/use-after-free موروث. |
| CR-ORIG-0082 | uninit يتجاهل نتيجة إرسال QUIT الأول، ثم ينتظر جميع العمال. امتلاء الطابور قد يمنع إدخال marker ويترك العمال محجوبين. | صحيحة ومفتوحة؛ موروثة. |
| CR-ORIG-0083 | موارد init التي نجحت قبل أي return لاحق لا تنظف دائماً. أبرزها log الداخلي ومصفوفة custom backends بعد تخصيصها، في مسارات flags/queue/mutex/thread failure. | صحيحة ومفتوحة؛ موروثة. |
| CR-ORIG-0084 | استدعاءات inline notification init الأربعة عند 72,957 و73,446 و74,209 و74,307 تتجاهل نتيجة التهيئة؛ بينما فحص النتيجة عند 73,632 موجود وصحيح. | صحيحة ومفتوحة؛ موروثة. |
| CR-ORIG-0085 | عند refCount=0 وnode result=MA_BUSY تزال العقدة من BST ويُحجز execution order قبل post. إذا فشل post تبقى العقدة غير متاحة وخارج الشجرة ولا يتم تحريرها. كما أن data_buffer_uninit_internal يتجاهل نتيجة node_unacquire. | صحيحة ومفتوحة؛ موروثة في مسار الفشل. |
| CR-ORIG-0086 | فرع Data Buffer uninit غير المكتمل يغير الحالة إلى MA_UNAVAILABLE ويحجز execution order قبل post؛ فشل post لا يسترجع الحالة أو order. | صحيحة ومفتوحة؛ موروثة. |
| CR-ORIG-0087 | Data Stream uninit يتجاهل نتيجتي notification init وjob post ثم ينتظر event ويرجع MA_SUCCESS. | صحيحة ومفتوحة؛ موروثة. |
| CR-ORIG-0088 | fill_page يسجل framesRead ويجعل الصفحة valid حتى عند خطأ decoder؛ load stream يفرض MA_SUCCESS بعد fill_pages، وpage job لا يمرر خطأ القراءة. | صحيحة ومفتوحة؛ موروثة. |
| CR-ORIG-0089 | نتيجتا decoder seek في initial load وseek job لا تُفحصان، وتستمر تعبئة الصفحات مع الحالة المنطقية الجديدة حتى عند فشل seek. | صحيحة ومفتوحة؛ موروثة. |
| CR-ORIG-0090 | unmap يغير absoluteCursor/page validity/current page ويحجز order قبل post؛ فشل post لا يعيد هذه الحالة. | صحيحة ومفتوحة؛ موروثة. |
| CR-ORIG-0091 | stream seek يرفع seekCounter ويغير cursor/pages ويحجز order قبل post؛ فشل post يبقي stream في busy state ويترك order gap. | صحيحة ومفتوحة؛ موروثة. |
| CR-ORIG-0092 | عدة handlers تعيد نشر jobs الخارجة عن execution order؛ إذا فشل re-post يعاد الخطأ إلى job thread لكن worker يهمل نتيجة ma_job_process، فتضيع الوظيفة المحجوز لها order. | صحيحة ومفتوحة؛ موروثة. |
| CR-ORIG-0093 | العقدة لا تحفظ إلا hashedName32، والـ BST يعامل hash المتطابق كهوية المورد دون مقارنة الاسم الأصلي. | صحيحة ومفتوحة؛ قيد تصميم موروث. |

### 41.2 تهيئة Resource Manager وإغلاقه: 0080..0084

**CR-ORIG-0080 — فحص المؤشر الخطأ بعد تخصيص custom backend array**

المسار عند 72,196–72,210 ينسخ config من pConfig قبل الدخول في شرط custom backend. بعد ذلك يخصص ppCustomDecodingBackendVTables محلياً عند 72,200، لكن شرط الفشل عند 72,201 يفحص pResourceManager->config.ppCustomDecodingBackendVTables، وهو المؤشر الذي بقي من pConfig، وليس المؤشر المحلي. إذا فشل ma_malloc بينما كان مؤشر المستدعي غير NULL، يتجاوز الكود فرع OOM ثم ينفذ MA_COPY_MEMORY إلى المؤشر المحلي NULL. الخطأ في فحص المؤشر نفسه وليس في نوع allocator.

**CR-ORIG-0081 — rollback ناقص عند إنشاء workers بالتتابع**

بعد تهيئة queue وdataBufferBSTLock ينشئ init الخيوط في حلقة. إذا نجح إنشاء الخيط الأول ثم فشل إنشاء الثاني، يستدعي مسار الخطأ ma_mutex_uninit وma_job_queue_uninit ويعيد الخطأ دون إيقاف/انتظار العامل الأول. هذا العامل قد يكون محجوباً داخل ma_job_queue_next أو قد يستمر في الوصول إلى pResourceManager. لأن init لم يرجع نجاحاً، لا يستطيع المستدعي الاعتماد على ma_resource_manager_uninit لتنظيف الحالة الجزئية. هذه المشكلة منفصلة عن فشل إرسال QUIT أثناء الإغلاق في 0082.

**CR-ORIG-0082 — فشل إرسال QUIT الأول**

ma_resource_manager_uninit ينفذ ma_resource_manager_post_job_quit دون فحص النتيجة، ثم ينفذ ma_thread_wait لكل worker. ما دام queue محدود السعة، فإن وجوده ممتلئاً وقت shutdown يجعل post يرجع MA_OUT_OF_MEMORY؛ وبعد أن ينهي العمال jobs المتاحة يعودون إلى انتظار queue، بينما الخيط الذي ينفذ uninit ينتظرهم بلا إيقاظ بديل. لا يمكن اعتبار نجاح join مضموناً لمجرد استدعاء ma_thread_wait.

**CR-ORIG-0083 — cleanup للتهيئة الجزئية**

تُنشأ ma_log الداخلية قبل فحص جميع flags وقبل تهيئة queue/mutex/threads. عودات الخطأ اللاحقة لا تستدعي ma_log_uninit. كذلك، إذا نجح تخصيص custom backend array ثم فشلت ma_mutex_init أو ma_thread_create، فإن مسار rollback ينظف queue/lock بحسب المرحلة لكنه لا يحرر مصفوفة backends ولا log الداخلية. فشل queue init يترك log الداخلية أيضاً. لم أعدّ defaultVFS مورداً heap متسرباً هنا: ma_default_vfs_init عند 63,669–63,686 يملأ callbacks وينسخ allocation callbacks ولا ينشئ heap allocation يحتاج uninit. لذلك يبقى نطاق هذه الملاحظة هو log ومصفوفة backends وما ثبت من موارد التزامن.

**CR-ORIG-0084 — inline notification init**

helper ma_resource_manager_inline_notification_init يعيد نتيجة event init عندما تكون threading مفعلة، لكن callsites عند 72,957 و73,446 و74,209 و74,307 لا تحفظ النتيجة. بعض المسارات تستدعي wait ثم uninit على الحدث، وأخرى تستدعي uninit حتى إذا كان job processing قد فشل. إذا فشل event init فقد يحدث signal/wait/destroy على event لم يكتمل إنشاؤه. المقابل عند 73,632 يفحص النتيجة ويرجع الخطأ، وهو النموذج الصحيح. helper inline_notification_wait نفسه يعيد void ويخفي نتيجة event wait؛ لذلك ينبغي أن تكون نتيجة wait قابلة للتمرير إلى caller بدلاً من افتراض نجاحها.

### 41.3 ملكية العقد وData Buffer: 0085..0086

**CR-ORIG-0085 — إزالة عقدة Busy قبل ضمان جدولة تحريرها**

node_unacquire ينقص refCount تحت BST lock، وإذا أصبح صفراً يزيل العقدة من الشجرة. إذا كانت نتيجتها MA_BUSY، يغيرها إلى MA_UNAVAILABLE ويحجز order ثم ينشر FREE_DATA_BUFFER_NODE. إذا فشل post، لا تعاد العقدة إلى BST ولا تحفظ في pending-free list ولا ينفذ free بديل؛ تصبح العقدة غير قابلة للوصول من delete_all_data_buffer_nodes. ويزيد الأثر أن data_buffer_uninit_internal يتجاهل نتيجة node_unacquire ثم يعيد MA_SUCCESS.

**تصحيح مهم في وضع النسخة المحلية:** وجدت في .orig انتظاراً صريحاً في الفرع الآخر، عندما تكون node result ليست MA_BUSY: ينتظر executionPointer حتى يساوي executionCounter قبل free عند 73,778–73,789. هذا تحسين محلي غير موجود في upstream، ويعالج سباق تحرير العقدة بينما page job سابق ما زال يستخدمها. لا يغلق ذلك الحالة الأساسية في CR-ORIG-0085، لأنها تحدث في فرع MA_BUSY بعد إزالة العقدة وفشل post.

**CR-ORIG-0086 — order gap عند فشل Data Buffer free post**

في المسار غير المكتمل، يضع uninit حالة pDataBuffer في MA_UNAVAILABLE، يحجز execution order عبر data_buffer_next_execution_order، ثم ينشر FREE_DATA_BUFFER. إذا فشل post، يعيد الخطأ لكنه لا يعيد حالة الكائن أو executionCounter. إعادة المحاولة تحصل على order لاحق، فيما executionPointer ينتظر الأمر الأول المفقود؛ لذلك لا يكفي مجرد إعادة استدعاء uninit بعد تفريغ queue. هذه مرحلة مختلفة عن فشل node-level FREE_DATA_BUFFER_NODE في 0085.

### 41.4 Data Stream lifecycle والصفحات والـ seek: 0087..0091

**CR-ORIG-0087 — Data Stream uninit**

عند 74,291–74,319 يضع uninit النتيجة MA_UNAVAILABLE، ويتجاهل خطأ inline notification init، ويحجز order، ويتجاهل خطأ post، ثم ينتظر freeEvent ويرجع MA_SUCCESS. إذا كان worker mode وpost فشل، لا يوجد من سيشير event فيعلق المستدعي. أما في self-managed polling فقد ينهي inline_notification_wait عند عدم وجود jobs ويرجع uninit نجاحاً رغم أن decoder/page buffer ما زالا قائمين. كذلك لا تسترجع الحالة unavailable أو order المحجوز عند فشل post.

**CR-ORIG-0088 — decoder read errors تصبح EOF**

fill_page يخزن نتيجة ma_data_source_read_pcm_frames، لكنه لا يميز إلا MA_AT_END أو قراءة أقل من page size؛ ثم يحدث isDecoderAtEnd وpageFrameCount ويجعل الصفحة valid. في initial load تستدعى fill_pages ثم يضبط load_data_stream result إلى MA_SUCCESS دون فحص النتيجة السابقة. وفي page job تكون fill_page void، فلا توجد وسيلة لتمرير خطأ decoder/VFS إلى job result أو stream result. بالتالي يمكن إخفاء MA_IO_ERROR أو MA_INVALID_FILE باعتبارها نهاية طبيعية للصفحة/الملف.

**CR-ORIG-0089 — seek الداخلي للـ Decoder**

load_data_stream عند 75,638 وseek_data_stream عند 75,764 يستدعيان ma_decoder_seek_to_pcm_frame دون حفظ النتيجة. initial load يستمر بملء الصفحات ثم يفرض النجاح؛ runtime seek يعيد تعبئة الصفحات ويخفض seekCounter حتى لو لم يتحرك decoder. يصبح absoluteCursor ممثلاً للهدف بينما decoder يقرأ من موضعه السابق.

**CR-ORIG-0090 — page rollover غير ذري**

unmap يضيف frameCount إلى absoluteCursor، يحجز execution order، يبطل الصفحة، ويبدل relativeCursor/currentPageIndex قبل post. إذا فشل enqueue تبقى الصفحة invalid والمؤشرات قد انتقلت، ولا توجد job لإعادة تعبئتها ولا rollback للـ order. القراءة نفسها قد تكون نسخت frames إلى output قبل أن يرجع unmap الخطأ.

**CR-ORIG-0091 — فشل جدولة seek**

seek يرفع seekCounter ويحدث absoluteCursor وrelativeCursor/currentPageIndex ويلغي صلاحية الصفحتين وEOF قبل نشر SEEK_DATA_STREAM. إذا فشل post لا يُخفض seekCounter ولا تعاد حالة الصفحتين أو cursor، كما يبقى execution order محجوزاً. map/read يرجعان MA_BUSY باستمرار، ومحاولة seek جديدة تحجز order آخر بعد الفجوة.

### 41.5 إعادة إدراج jobs وهوية الموارد: 0092..0093

**CR-ORIG-0092 — requeue عند الوصول خارج ترتيب التنفيذ**

عدة handlers تقارن job.order مع executionPointer، وإذا لم يتطابقا تعيد نشر job نفسه. يمكن أن يسحب worker ثانٍ وظيفة لاحقة بينما worker أول ما زال يعالج الوظيفة السابقة. إذا فشل re-post بسبب نفاد slots، تعود النتيجة من ma_job_process لكن ma_resource_manager_job_thread لا يفحصها. تبقى الوظيفة ذات order مفقود، وبالتالي لا تتقدم executionPointer للأوامر اللاحقة. هذه ليست ملاحظة عن مجرد وجود عدة workers؛ المشكلة أن requeue نفسها ليست مضمونة وأن failure غير معالج.

**CR-ORIG-0093 — hash هوية المورد**

بنية node تحتفظ hashedName32 فقط، وعمليات BST insert/search تقارن هذا المفتاح. لا تحتفظ node بالاسم الأصلي أو canonical path للتحقق بعد hash match. إذا تصادم مساران مختلفان في hash 32-bit، يعاد استخدام node موجودة ويزداد refCount بدلاً من تحميل المورد الثاني. التوسيع إلى 64-bit يقلل احتمال التصادم لكنه لا يثبت تطابق المورد؛ المطلوب مقارنة الاسم الكامل أو إدارة collision bucket.

### 41.6 نتائج إضافية اكتُشفت أثناء التدقيق

#### CR-ORIG-0114 — تحرير مؤشر custom backend غير مملوك عند count=0

- config يتم نسخه shallow إلى pResourceManager->config في بداية init.
- النسخ العميق لمصفوفة custom backend يحدث فقط إذا كان pointer غير NULL والعدد أكبر من صفر.
- إذا كان pointer غير NULL والعدد صفر، لا يخصص Resource Manager نسخة، فيبقى مؤشر المستدعي كما هو داخل pResourceManager->config.
- uninit ينفذ ma_free لهذا المؤشر دون ownership flag أو اختبار للعدد.
- لذلك يمكن لمسار init/uninit ناجح مع مصفوفة static أو stack ومقدار count=0 أن يحاول تحرير ذاكرة لم يخصصها Resource Manager. هذه مشكلة ملكية منفصلة عن CR-ORIG-0080 الذي يخص فشل ma_malloc أثناء نسخ مصفوفة بعدد موجب.

**قرار المعالجة:** ارفض تركيبة pointer non-NULL/count=0، أو صفّر مؤشر النسخة الداخلية في هذه الحالة، والأفضل استخدام ownership flag صريح؛ لا يُحرر إلا pointer أنشأه Resource Manager.

#### CR-ORIG-0115 — سعة queue الفعلية أقل من capacity الموثق

- عقد queue يصف capacity بأنه maximum number of jobs.
- init يعطي slot allocator نفس capacity ثم يخصص slot واحداً دائماً للـ dummy head عند 19,720.
- كل job حقيقي يحتاج slot من allocator؛ بالتالي المتاح للوظائف هو capacity-1.
- capacity=1 مقبول لأن التحقق يرفض الصفر فقط، لكن allocator لا يملك أي slot متاح بعد إنشاء dummy head، لذلك لا يمكن قبول أي job. في Resource Manager يمكن أن ينجح init بهذه القيمة رغم أن كل عمليات post ستفشل.

**قرار المعالجة:** إما تخصيص capacity+1 خانات داخلية مع checked arithmetic مع الاحتفاظ بـ capacity كعدد jobs usable، أو توثيق أن capacity تشمل dummy وفرض حد أدنى 2. الاختبارات ينبغي أن تثبت السعة الفعلية عند 1 و2 وN.

#### CR-ORIG-0116 — فشل إعادة نشر QUIT بعد أن يستهلكه worker

ma_job_queue_next يحرر slot الرأس القديم عند dequeue، ثم إذا كان job من نوع QUIT يستدعي ma_job_queue_post لإعادة وضعه حتى تراه بقية العمال. هذه العملية غير ذرية: slot الذي تحرر يمكن أن يستحوذ عليه producer متزامن بين free وإعادة نشر QUIT، لأن ma_job_queue_post يخصص slot قبل دخوله قفل الطابور. إذا حدث ذلك وفشل repost، يتجاهل ma_job_queue_next النتيجة ويعيد MA_CANCELLED، فيخرج العامل الحالي ولا يبقى QUIT marker في queue. بقية العمال قد تكمل الوظائف المتاحة ثم تعود إلى wait إلى الأبد، فيعلق ma_resource_manager_uninit أثناء join.

**التمييز عن CR-ORIG-0082:** 0082 يفشل فيه إرسال QUIT الأول من Resource Manager. أما 0116 فينجح الإرسال الأول ويُستهلك marker، ثم يفشل نشره ثانية لتوزيعه على العمال الباقين.

**قرار المعالجة:** لا تعتمد على re-post للـ quit marker عبر slot عادي متاح للمنتجين. استخدم stop flag/generation مع wakeup مضمون أو عداد عمال متبقٍ أو slot/primitive مخصص للإيقاف؛ وتعامل مع نتيجة كل محاولة. اختبار التحقق يحتاج 2+ workers وproducer ينشر job متابعة بالتزامن مع استهلاك QUIT.

### 41.7 ملاحظات لم تُرفع إلى findings جديدة

- راجعت حساب حجم custom backend array: الضرب بين sizeof(pointer) وcustomDecodingBackendCount غير محمي من overflow على 32-bit. لا أضيف له finding مستقلاً هنا لأن صلاحية pointer/count تعتمد أيضاً على أن يقدم caller مصفوفة حقيقية تحتوي العدد المعلن؛ لكن فحص SIZE_MAX قبل الضرب hardening مفيد خصوصاً للمنصات 32-bit.
- في node-acquire مع WAIT_INIT، ينفذ المسار ma_job_process inline بينما لا يزال المستدعي داخل BST critical section. هذا يوسع مدة القفل عبر decoder/VFS work، ويمكن أن يسبب reentrancy deadlock إذا أعاد custom VFS/decoder callback الدخول إلى Resource Manager. لم أرفعه كعيب مؤكد لأن عقد إعادة الدخول لهذه callbacks يحتاج تحققاً/قراراً منفصلاً؛ لكنه يستحق تضمينه في تصميم Resource Manager لاحقاً.
- لم أخلط فشل QUIT الأول 0082 مع فشل إعادة نشر QUIT 0116، ولا دمجت فقدان node-level cleanup في 0085 مع Data Buffer order gap في 0086 أو Stream order gaps في 0090/0091.

### 41.8 المنشأ والتوزيع الحالي

- المعرّفات الفنية الفريدة الآن **212**: 96 خارج miniaudio.h.orig و116 داخلها (CR-ORIG-0001..0116).
- الأعداد حسب الأولوية المسجلة: عالية 37؛ متوسطة إلى عالية 33؛ متوسطة 68؛ منخفضة إلى متوسطة 22؛ منخفضة 45؛ معلوماتية 3؛ معلوماتية إلى منخفضة 2؛ معلوماتية إلى متوسطة 1؛ غير محددة 1. المجموع 212.
- تظل CR-ORIG-0080..0093 مفتوحة؛ التدقيق أكدها ولم يغلقها.
- CR-ORIG-0114 و0115 و0116 ملاحظات موروثة من upstream 0.11.26. تمت مقارنة دوال queue init/next، وResource Manager init/uninit، وData Stream uninit/unmap؛ وكانت bodies المطابقة متطابقة مع upstream. أما node_unacquire في النسخة المحلية فيحتوي انتظار executionPointer/Counter إضافياً في الفرع غير Busy، وهو تحسين محلي لا يلغي مسار الفشل الأساسي في 0085.
- أرقام 209 في القسم 40 هي لقطة وقت ذلك القسم؛ القسم 41 هو أحدث إحصاء بعد إضافة 3 findings.
- لم تُعدّل أي ملفات source أو CMake أو tests، ولم يُشغّل build أو CTest أو executable. جميع إصلاحات السجل مقترحات فقط وتحتاج تنفيذ واختبار fault injection متعدد العمال وعلى 32/64-bit لاحقاً.

**الخلاصة:** اكتملت إعادة تدقيق Resource Manager/queue وتأكيد findings 0080..0093. اتضح أن مركز المخاطر هو عدم جعل enqueue/order/state/ownership معاملة ذرية، وأن shutdown يعتمد على marker قابل للفشل في إعادة النشر. أضيفت ثلاث نتائج مستقلة حول ملكية custom backends، وسعة queue الفعلية، ونشر QUIT إلى بقية workers. الخطوة التالية هي تثبيت عقد job queue والإيقاف أولاً، ثم تصميم rollback لكل عمليات Data Buffer/Data Stream قبل تنفيذ أي إصلاح.

---

## 42. الخطة الرئيسية لإصلاح MyProject — Master Repair Plan v1.0

**الحالة:** معتمدة كخريطة العمل الرئيسية للانتقال من المراجعة الساكنة إلى الإصلاح الشامل، ثم الاختبارات التنفيذية المتكاملة.  
**تاريخ إعداد الخطة:** 2027-01-02.  
**المستودع:** mrkalthenroyman/Librarys-Sources-Code.  
**فرع الأساس:** comprehensive-code-review.  
**Commit الأساس:** d7d8f0722dbafcd39e8a18a7a92e4d4da698ae22 — Audit Resource Manager lifecycle and job queue.  
**Blob السجل قبل إضافة الخطة:** 3224fd68430ec02457d7650467aca30f729b90ea.  
**Blob CMakeLists.txt عند إعداد الخطة:** 3341a76515b713f34a4f7a6bc0b29f5762cc9de3.  
**Blob miniaudio.h عند خط الأساس:** 28fb95cfcbb529a30fa4a5c77b3f9dfbe031ef47.  
**Blob miniaudio.h.orig عند خط الأساس:** 02d2a91841fbc1650f655457420434f6924a4745.

### 42.1 الهدف والقرار المعتمد

الهدف هو معالجة المشكلات والقيود وفجوات الاختبار والوثائق المسجلة في MyProject كمنظومة واحدة مترابطة، ثم إجراء مراجعة ساكنة نهائية لجميع التغييرات، وبعد ذلك فقط تشغيل البناء والاختبارات التنفيذية المتكاملة. لا نعتمد أسلوب التوقف لاختبار كل ملف فور تعديله؛ لأن آثار بعض التغييرات لا تظهر إلا عند تفاعل عدة ملفات أو subsystems، ولأن الاختبار الوسيط قد يدفعنا إلى التنقل بين ملفات لم تُحسم عقودها المشتركة بعد.

**تسلسل العمل المعتمد:**

1. حسم التصنيف والتصميم والاعتماديات لكل ملاحظة.
2. تنفيذ التصحيحات المعتمدة على مستوى الحزم المترابطة، مع تسجيل تغييرات كل حزمة.
3. إكمال تعديلات الاختبارات وCMake وأدوات التشغيل والتوثيق اللازمة، من دون تشغيلها بعد.
4. إجراء مراجعة ساكنة تكاملية للتغييرات عبر المشروع كله، وإغلاق كل تعارض أو ملاحظة مفتوحة أو قرار غير محسوم.
5. تثبيت commit مرشح للاختبار وتسجيل بصمته وبيئة اختباره.
6. تنفيذ البناء والاختبارات المتكاملة، ثم تسجيل المشكلات الجديدة وإصلاحها وإعادة التحقق.

هذه الخطة لا تفترض أن الملاحظات الـ212 كلها عيوب كود مؤكدة. كل ملاحظة يجب أن تحصل على قرار قابل للتدقيق: إصلاح برمجي، أو تغيير عقد/API، أو إضافة اختبار، أو توثيق قيد مقبول، أو استكمال دليل ومنشأ، أو إعادة تصنيف مبررة. لا تُجرى تغييرات لمجرد تحويل كل ملاحظة إلى diff.

### 42.2 خط الأساس والنطاق

- الجرد السابق مكتمل: 148/148 عنصراً وفق معيار الفحص المناسب لنوعه. هذا يعني اكتمال المراجعة الساكنة والجرد، وليس إصلاح المحتوى أو إثبات منشأ كل artifact.
- عدد المعرّفات الفنية الفريدة المعتمد في أحدث قسم هو **212**: 96 خارج miniaudio.h.orig و116 ضمنها.
- التوزيع حسب أحدث أولوية مسجلة في القسم 41: عالية 37؛ متوسطة إلى عالية 33؛ متوسطة 68؛ منخفضة إلى متوسطة 22؛ منخفضة 45؛ معلوماتية 3؛ معلوماتية إلى منخفضة 2؛ معلوماتية إلى متوسطة 1؛ غير محددة 1.
- الأعداد السابقة تصف الأولوية المدونة، ولا تحل محل فرز المخاطر أو شروط التفعيل والمنصات أثناء تصميم كل إصلاح.
- CMake الحالي يعرّف مكتبة audio_engine ومكتبة audio_engine_headless، ويبني audio_tests وminiaudio_fader_tests، ويعرّف على Windows اختبارات WASAPI الثلاثة: wasapi_smoke_test وwasapi_diagnostic_test وwasapi_auto_diagnostic_test. يسجل CTest حالياً audio_engine_tests وminiaudio_fader_tests فقط. يجب الحفاظ على هذا الفصل وفهم الغرض من كل target قبل تغيير الربط أو التسجيل.
- نتائج البناء والاختبارات المحفوظة في test-results وbuild/ هي أدلة تاريخية مرتبطة بالـ commit والبيئة التي أنتجتها؛ لا تعتبر تحققاً من أي تصحيح سيُنفذ بعد خط الأساس الحالي.
- INV-0001..INV-0006 قيود/سجلات جرد ومنشأ مستقلة عن عداد findings الـ212؛ لا تضاف إلى عددها ولا تُغلق تلقائياً عند إصلاح الكود.

**حدود ملفات miniaudio:**

- MyProject/miniaudio.h هو ملف التنفيذ/التكامل المرشح الذي تستهدفه تغييرات المكتبة داخل المشروع.
- MyProject/miniaudio.h.orig مرجع مقارنة محفوظ؛ يبقى للقراءة فقط ولا تُطبق عليه إصلاحات المشروع.
- يجب فحص كل إصلاح مقترح مقابل النسخة الفعلية miniaudio.h، لا افتراض أن كل نتيجة مسجلة في .orig موجودة بالصيغة نفسها في الملف المرشح.
- ma-fork 1.2 والتصحيحات المستقلة خارج MyProject لا تُدمج تلقائياً ضمن هذه الخطة. تبقى 1.2 مستقلة؛ ولا يكون إصدار 1.3 شرطاً لاستمرار إصلاح MyProject. أي تصحيح خارجي يُقترح نقله يجب توثيق منشئه، ومقارنته بالكود الحالي وupstream، وفحص تعارضه واعتمادياته، ثم اتخاذ قرار مستقل بشأنه.

### 42.3 قواعد التنفيذ غير القابلة للتجاوز

1. **لا تشغيل قبل إغلاق الإصلاح الشامل:** لا build، ولا CMake configure، ولا CTest، ولا تشغيل executable أو test binary أو sanitizer أثناء حزم الإصلاح. يسمح بالقراءة والمقارنة والتحليل الساكن وتعديل ملفات الاختبار وCMake وأدوات التشغيل، لكن لا يسمح بتنفيذها.
2. **المصدر المرجعي لا يُستبدل عشوائياً:** لا تستبدل miniaudio.h كاملاً بـ upstream أو ma-fork، ولا تنقل patch لمجرد أنه يطبق فرقاً سابقاً؛ كل نقل يجب أن يحافظ على تغييرات المشروع المعتمدة ويحل التعارضات صراحة.
3. **الملاحظات لا تُغلق بالتعديل وحده:** تنفيذ تعديل يغير حالة الملاحظة إلى «مطبق — بانتظار المراجعة الساكنة»، وبعد المراجعة إلى «مراجع ساكناً — بانتظار الاختبار». لا تصبح «متحققاً منها» قبل وجود نتيجة اختبار مناسبة مرتبطة بالـ commit.
4. **القيود والمخاطر المشروطة لا تتحول إلى bugs مؤكدة:** نحافظ على درجة اليقين وشروط التفعيل والمنصة لكل finding. مثال ذلك CR-ORIG-0073 وCR-ORIG-0076، اللذان يحتاجان إثبات عقد البيئة المستهدفة، ولا يصح وصفهما كـ use-after-free أو leak مؤكد قبل ذلك.
5. **لا دمج للأسباب المتشابهة دون إثبات:** تبقى الملاحظات ذات مراحل الفشل المختلفة منفصلة، حتى لو اشتركت في primitive أو subsystem واحد؛ خصوصاً init مقابل start، وفشل enqueue الأول مقابل فشل إعادة النشر، وفقدان ملكية node مقابل order gap في buffer/stream.
6. **لا تعديلات واسعة غير مرتبطة:** كل تغيير source يجب أن يرتبط بمعرف finding أو قرار تصميمي موثق، مع تحديد الملفات المتأثرة والآثار الجانبية المتوقعة.
7. **الحفاظ على التتبع:** تسجل commits منطقية حسب الحزمة أو مجموعة التغييرات، مع إبقاء إعادة التراجع ممكنة. لا يشترط commit لكل ملف، ولا يعني التقسيم إلى commits أننا نشغّل الاختبارات بينها.
8. **عدم الكتابة فوق الأدلة التاريخية:** لا نعدل سجلات التشغيل القديمة أو manifests أو reference_artifacts لإظهار نتائج جديدة. تحفظ نتائج الاختبارات المستقبلية في مجلد جلسة جديد مع ربطها بالـ commit الفعلي.
9. **التغطية ليست نجاحاً تنفيذياً:** إضافة test case أو CMake target لا تغلق finding قبل تشغيله لاحقاً ورؤية نتيجته. وكذلك نجاح CTest لا يثبت سلامة WASAPI أو جميع backends.

### 42.4 حزم الإصلاح الرئيسية وتغطية المعرّفات

تُسند كل finding إلى حزمة رئيسية واحدة في الجدول التالي منعاً لازدواج عدّها. قد تذكر حزم أخرى معرفاً باعتباره dependency أو test linkage، لكن مالك الإصلاح الأساسي يظل الحزمة المسندة إليه.

| الحزمة | النطاق والمسؤولية الأساسية | المعرّفات المسندة | العدد |
|---|---|---|---:|
| RP-01 | عقود الواجهة العامة والداخلية، primitives المشتركة، التزامن والملكية في واجهات Audio Engine | CR-AUDIOH-0001..0020؛ CR-INTERNAL-0001..0008؛ CR-ORIG-0001..0002 | 30 |
| RP-02 | Job Queue وSemaphore consumers وResource Manager والعمال والـ jobs والـ data buffers/streams | CR-ORIG-0003؛ CR-ORIG-0080..0093؛ CR-ORIG-0113..0116 | 19 |
| RP-03 | دورة حياة backends متعددة المنصات، init/start/stop/uninit، duplex، reroute، callbacks والموارد الأصلية | CR-ORIG-0004..0076 | 73 |
| RP-04 | Node Graph topology، data sources، decoder boundaries، FLAC/Vorbis وWAV/AIFF/RIFF | CR-ORIG-0077..0079؛ CR-ORIG-0094..0098؛ CR-ORIG-0109..0112 | 12 |
| RP-05 | Engine الداخلي في miniaudio، ملكية الصوت والـ listeners والوقت وseek/fade handoff والاختبارات الخاصة به | CR-ORIG-0099..0108؛ CR-MINIAUDIO-0001..0006؛ CR-FADETEST-0001..0003 | 19 |
| RP-06 | محرك المشروع المخصص: API/handles، Engine lifecycle، DSP، legacy layer، cache وPCM ownership | CR-ENGINE-0001..0003؛ CR-DSP-0001..0003؛ CR-LEGACY-0001..0006 | 12 |
| RP-07 | WASAPI داخل محرك المشروع، تشخيص الأجهزة، الاختبارات التفاعلية والآلية وقياس endpoint | CR-WASAPI-0001..0004؛ CR-AUTODIAG-0001..0011؛ CR-DIAG-0001..0005؛ CR-SMOKE-0001..0003 | 23 |
| RP-08 | بناء المشروع واختباراته وأدوات التشغيل والتوثيق وادعاءات النتائج والمنشأ | CR-CMAKE-0001..0007؛ CR-TEST-0001..0003؛ CR-SCRIPT-0001..0003؛ CR-README-0001..0005؛ CR-REPORT-0001..0005؛ CR-V2CHANGE-0001 | 24 |
| **المجموع** | **تغطية المعرّفات الفريدة دون تكرار** | **جميع CR المعتمدة في الأقسام السابقة** | **212** |

#### RP-01 — عقود الواجهات والتزامن والأساس المشترك

**الهدف:** تثبيت ما تعنيه الواجهات العامة والداخلية، وحدود الملكية والعمر، ودلالات النجاح والفشل، والأنواع والأحجام على المنصات المختلفة، قبل بناء مسارات أعلى اعتماداً عليها.

محاور التصميم:
- حسم نوع التخزين الصحيح للـ semaphore على Linux وتوافقه مع تعريف البنية العامة، وعدم الاعتماد على cast لا يحول نوع الكائن.
- توحيد التحقق من initialValue ونتائج init/release/wait، وضمان ألا يعلن أي مكون نجاح التهيئة إذا فشل primitive داخلي.
- مراجعة عقود audio.h وaudio_internal.h، خصوصاً concurrency، والـ handles، والـ fallback، والتوقيت، والـ telemetry، وقواعد البيانات/الـ PCM.
- تثبيت سياسة واضحة لـ callbacks وreal-time: ما يمكن أن يحدث داخل callback، وما يجب تأجيله، وكيفية ضمان quiescence قبل تحرير الموارد.
- حسم API input validation وNULL/enums/range والحالات الرقمية والـ frame units، وتحديد أي القيم ترجعها getters عند الفشل.
- توثيق القيود المتعمدة بدلاً من تركها افتراضات ضمنية.

**بوابة الخروج:** عقد موثق لكل primitive وواجهة متأثرة؛ نتائج أخطاء متسقة؛ قرارات ملكية وعمر واضحة؛ ومراجعة ساكنة لكل call sites المتأثرة. لا نبدأ RP-02 قبل تثبيت semaphore ونتائج التهيئة اللازمة له.

#### RP-02 — Job Queue وResource Manager

**الهدف:** جعل نشر الوظائف وإيقاف العمال وإدارة حالة الموارد متسقة تحت النجاح والفشل، دون الاعتماد على queue slot عادي كآلية إيقاف وحيدة إذا كان قابلاً للنفاد.

محاور التصميم:
- تحديد السعة الفعلية للـ queue، وتمثيل slot، وdummy head، ومنع alias/off-by-one.
- تصميم startup transactional للعمال: إذا فشل إنشاء عامل لاحق، يجب إيقاف العمال السابقين وانتظارهم قبل تحرير أي بنية أو primitive يستخدمونها.
- تصميم shutdown لا يمكن أن يعلق بسبب امتلاء queue أو فشل إعادة نشر QUIT. يجب أن تكون wakeup/stop semantics مضمونة وقابلة للتدقيق.
- إظهار نتائج post/requeue للـ caller أو وجود مسار موثوق لاسترداد الوظيفة؛ لا يجوز إسقاط error وإبقاء execution order منتظراً لوظيفة ضائعة.
- جعل تغييرات ownership/state/order معاملة متسقة: إما ضمان enqueue ثم commit للحالة، أو rollback كامل عند الفشل، أو وجود pending-operation state موثق وقابل للاسترداد.
- مراجعة custom decoding backend ownership، node identity/hash collisions، notification init وwait، وسلوك decoder read/seek داخل stream pages.
- فحص overflow في حساب array allocations كتحصين مستقل حتى لو لم يُرفع finding منفصل.

**بوابة الخروج:** مصفوفة lifecycle تغطي init success/partial failure/uninit، وqueue full، وpost failure، وworker creation failure، وmulti-worker stop، وout-of-order requeue، وdecoder failure، وretry. يجب أن تظل كل حالات execution order قابلة للتقدم أو تنتهي بخطأ معلوم لا بحالة معلقة. ترتبط CR-ORIG-0081 وCR-ORIG-0099 بملكية Engine للـ Resource Manager؛ لذلك لا نعتبر cleanup Engine مكتملاً قبل هذه الحزمة.

#### RP-03 — دورة حياة backends متعددة المنصات

**الهدف:** توحيد مبادئ partial-init/start/stop/teardown مع احترام اختلاف عقود API الأصلية لكل backend، لا فرض تطبيق واحد غير ملائم على الجميع.

التقسيم الداخلي:
- Windows: WASAPI العام في miniaudio، DirectSound، WinMM، ownership للـ headers/buffers، ونتائج reset/unprepare/close.
- POSIX: ALSA وPulseAudio وJACK وsndio وaudio4 وOSS؛ poll/wakeup، stream state، handles، port arrays، callbacks وإدارة الـ mainloop.
- Apple: CoreAudio listeners، mutexes، callback lifetime، tracking والتخلص من الموارد.
- Android: AAudio وOpenSL/ES، partial initialization، buffer queues، duplex، callbacks والـ drain.
- Null/Web Audio: event/semaphore lifecycle، permissions غير المتزامنة، MediaStream/AudioContext، Worklet scope وstack lifetime.
- الحالات المشتركة: reroute، default-device tracking، capture/playback duplex، ونتائج stop/start errors.

**قواعد خاصة:** لا ندمج فشل init مع فشل start؛ ولا نعد notification دليلاً على نجاح reroute؛ ولا نعتبر resource محرراً لمجرد استدعاء close إذا لم تثبت ملكية driver/OS انتهاءها. يجب توثيق macros التي تفعل كل مسار، والمنصات التي لم تتوفر بيئة تحقق لها.

**بوابة الخروج:** لكل backend ضمن نطاق الدعم جدول موارد وخطوات init/start/stop/uninit، مع rollback واضح لكل نقطة فشل، وتوثيق ما هو مؤكد وما يحتاج toolchain أو جهازاً فعلياً لاحقاً.

#### RP-04 — Node Graph وData Sources وDecoders

**الهدف:** تثبيت invariants البنية graph وحدود البيانات قبل الاعتماد عليها من Engine أو streams.

محاور التصميم:
- صحة linked lists وownership locks عند attach/detach ونقل output buses.
- منع الدورات أو كشفها قبل الوصول إلى processing recursion.
- rollback للعقد القياسية وDSP nodes عند فشل التخصيص أو التسجيل.
- التحقق من حالات initialState وNULL guards في واجهات العقد.
- توحيد وحدات frames/bytes/samples وchecked arithmetic في data sources وFLAC/Vorbis.
- إصلاح حدود chunks والـ offsets والـ remaining bytes في WAV/AIFF/RIFF، مع رفض malformed/truncated inputs قبل استعمال بياناتها.
- ربط هذا العمل بـ RP-02: decoder page read/seek failures يجب أن تنتقل إلى حالة stream صحيحة لا إلى success زائف.

**بوابة الخروج:** invariants للـ graph، وفشل attach/detach دون فساد topology، وحدود decoder موثقة، وحسابات آمنة عند الملفات الكبيرة والـ chunks المبتورة. لا تُختبر ملفات malformed فعلياً قبل بوابة الاختبار النهائية، لكن تُجهز حالات الاختبار المطلوبة ضمن RP-08.

#### RP-05 — miniaudio Engine وSeek/Fade integration

**الهدف:** معالجة دورة حياة الأصوات والـ listeners والساعة ومزامنة الطلبات بين control thread وaudio thread، مع عدم إدخال regression في النسخة المرشحة.

محاور التصميم:
- cleanup عند فشل إنشاء الصوت المضمن أو attach، بعد تثبيت RP-02 وRP-04.
- اختيار listener الافتراضي وتغيير pinned/closest بصورة صحيحة.
- فصل source-frame timebase عن output-frame/node timebase.
- تصميم mailbox/sequence/generation coherent للـ seek والـ fade؛ كل طلب يجب أن يُستهلك مرة واحدة، وألا يمحو consumer طلباً أحدث.
- فصل نتيجة قبول الطلب غير المتزامن عن نتيجة التنفيذ الفعلي، وعدم ابتلاع decoder seek failures.
- التحقق من cursor output pointers وNULL guards وfinite pitch، وفحص نتائج range/loop.
- إصلاح تصادم sentinel مع قيمة عامة صالحة وسياسة time scheduling.
- مراجعة التغييرات المحلية في miniaudio.h مقابل miniaudio.h.orig وupstream 0.11.26، ونقل التصحيح إلى الملف المرشح فقط بعد إثبات انطباقه.
- ربط CR-MINIAUDIO-0001/0003 وCR-ORIG-0108 ضمن بروتوكول fade واحد من حيث التصميم، مع إبقائها findings منفصلة لكونها في ملفات/نسخ مختلفة. وينطبق الأمر نفسه على seek في CR-ORIG-0102.
- حسم compile coverage في CR-MINIAUDIO-0005، وسلامة test harness في CR-FADETEST-0001..0003 قبل الاختبار النهائي.

**بوابة الخروج:** بروتوكول موثق للطلب والإقرار والنتيجة؛ وحدات زمنية معلومة؛ rollback صحيح عند الفشل؛ ومراجعة source diff لكل موضع في miniaudio.h. لا تعتبر سلامة atomic field مفردة دليلاً على اتساق payload متعددة الحقول.

#### RP-06 — محرك المشروع المخصص وDSP وLegacy

**الهدف:** جعل محرك المشروع الخاص متوافقاً مع عقود RP-01 ومع دورة الحياة والـ backend والـ graph في الحزم السابقة.

محاور التصميم:
- توافق واجهة audio.h مع التنفيذ الفعلي في audio_engine.cpp وaudio_legacy.cpp.
- سلامة إنشاء backend والتعامل مع bad_alloc/exception boundaries ومسارات فشل startup.
- ضمان أن update accepted يُطبق فعلاً أو تُعاد نتيجة رفض/إلغاء واضحة.
- checked arithmetic لإعدادات distance/time/range والـ PCM frame counts.
- مراجعة sinc/resampling behavior، واختبار جودة interpolation والطور دون تغيير أرقام أو coefficients بلا معيار قياس.
- جعل cache identity والعمر والـ invalidation واضحين؛ pointer equality وحده ليس هوية asset ثابتة.
- فصل ميزانية الذاكرة عن عدد cache entries، وقياس كلفة one-shot copies قبل أي optimization.
- توضيح قيود legacy render ومنع concurrent mixing إذا لم يكن ذلك مسموحاً بالعقد.
- إبقاء القيود/التحسينات منخفضة الأولوية منفصلة عن عيوب الصحة والسلامة.

**بوابة الخروج:** واجهة المشروع ومصادره متوافقة، وملكية PCM/cache معروفة، ولا توجد عملية تقبل أوامر ثم تتجاهلها بصمت، مع وجود اختبارات مناسبة مضافة ضمن RP-08.

#### RP-07 — WASAPI في محرك المشروع وصحة التشخيص

**الهدف:** فصل صحة backend الفعلية عن جودة أدوات التشخيص، حتى لا نعتبر وصول notification أو peak meter وحده دليلاً على نجاح الجهاز أو التعافي أو سماع إشارة المحرك.

محاور التصميم:
- مراجعة endpoint discovery/removal/state transition والـ reroute في audio_wasapi.cpp.
- وضع حدود زمنية وانتظار startup واضح وعدم ترك diagnostic ينتظر إلى الأبد.
- ضمان cleanup لموارد COM في كل مسارات OOM/exception، وعدم تحرير observer قبل نجاح إلغاء التسجيل أو وجود سياسة lifetime آمنة.
- جعل callbacks لا تحجب ولا ترمي استثناءً عبر COM boundary.
- تصنيف notification حسب endpoint/flow/role/property/event، وعدم اعتبار capture/property-only حدثاً كأنه render endpoint transition.
- ربط الحدث بالزمن وبـ recovery state machine، وفصل observed notification عن proven transition وعن successful recovery.
- التمييز بين endpoint peak وAudio Engine test-tone attribution؛ عند الحاجة نستخدم loopback/correlation بدلاً من نسبة أي peak إلى المحرك.
- تصحيح مراحل الاختبار التفاعلي، والـ one-shot timing، وskip/completed transitions، وشرط final health.
- جعل logger وsummary parser يبلغان عن فشل الكتابة أو فقدان السجلات.

**بوابة الخروج:** لا تصدر أداة التشخيص PASS لخاصية لم تثبتها؛ ويكون لكل status معنى واضح، ولكل مرحلة انتقال صحيحة، ولكل نتيجة أدلة خام وسجل تفسير. تبقى الاختبارات التي تتطلب تغيير جهاز فعلي/فصل كابل مرتبطة بالتجهيز المتاح لاحقاً.

#### RP-08 — CMake والاختبارات وأدوات التشغيل والتوثيق والمنشأ

**الهدف:** تجهيز المشروع ليكون قابلاً للتحقق وإعادة إنتاج الأدلة بعد تنفيذ إصلاحات المصدر.

محاور العمل:
- حسم تصميم أهداف CMake وفصل native عن headless، وتقليل تسريب definitions/include paths، وتجنب تكرار source lists غير الضروري.
- الحفاظ على Windows native test targets وعدم الخلط بينها وبين CTest offline targets.
- إصلاح فشل setup ومسارات assertions التي تقبل NaN أو تقرأ output غير صالح، وإضافة invariants وnegative-path tests.
- إضافة حالات اختبار مُعدة مسبقاً للحزم الأخرى: allocation failure، queue full، worker start/stop، decoder malformed input، graph cycle، seek/fade interleaving، sample-rate mismatch، device reroute، diagnostics parser وstate machine.
- إصلاح فحص compiler/cache paths في script، وتقوية parsing وsummary دون إسقاط أدلة.
- مزامنة README والتقرير وV2/V3 changelogs مع التنفيذ الفعلي فقط؛ لا توصف قدرات أو نتائج غير مثبتة.
- حسم ادعاءات CI وملفات archive manifests وsource/build provenance ضمن INV-0001..0006 وCR-REPORT findings. لا تنشأ ادعاءات CI جديدة قبل وجود workflow ونتائج مرتبطة بالـ commit.
- حفظ كل الاختبارات المقترحة في مصادر test files أو ملفات دعم موثقة، ولكن لا تُشغّل في هذه المرحلة.

**بوابة الخروج:** targets وأدوات التشغيل والاختبارات والوثائق متسقة مع المصدر النهائي، ولا توجد test harness defects تمنع الوثوق بالنتيجة. جميع test commands المتوقعة موثقة قبل أول تشغيل.

### 42.5 الاعتماديات وترتيب الإنجاز

الترتيب الأساسي هو:

**RP-01 → RP-02 → RP-03 → RP-04 → RP-05 → RP-06 → RP-07 → RP-08 → Static Integration Gate → Integrated Test Gate**

التفسير والاعتماديات الإضافية:

- RP-01 يسبق RP-02 لأن queue يعتمد على primitive صحيح ونتيجة init موثوقة.
- RP-02 يسبق cleanup النهائي في RP-05؛ CR-ORIG-0081 قد يترك workers يستخدمون Resource Manager بعد فشل init، ويرتبط ذلك مباشرةً بـ CR-ORIG-0099.
- RP-03 يحتاج عقود partial lifecycle من RP-01. يمكن تحليل backends بالتوازي ذهنياً مع RP-02، لكن لا تعتمد تغييراتها قبل ثبات قواعد الملكية والrollback العامة.
- RP-04 يعتمد على RP-02 في data-stream jobs، ويجب أن يسبق اعتماد Engine على attach/topology.
- RP-05 يعتمد على Resource Manager وNode Graph، ويتشارك mailbox/fade design مع findings في النسخة المرشحة.
- RP-06 يعتمد على RP-01 وعلى قرارات backend/graph/engine ذات الصلة.
- RP-07 يعتمد على lifecycle/backend state من RP-03 وRP-06؛ صحة telemetry لا تصلح backend broken state.
- RP-08 يُجهز test cases وCMake/docs أثناء تنفيذ الحزم عند الحاجة، لكن لا يفتح بوابة التشغيل. إغلاقه النهائي يتم بعد استقرار واجهات الحزم.
- يمكن إعادة ترتيب مسألة داخل حزمة إذا أثبت الدليل اعتماداً جديداً؛ لكن يجب توثيق السبب وتحديث الجدول قبل التنفيذ، لا القفز بين الملفات بسبب نتيجة runtime لم تحدث بعد.

### 42.6 دورة العمل داخل كل حزمة

قبل تعديل أي source في الحزمة:

1. استخراج جميع findings المسندة إليها وقراءة سياقها الأصلي، لا الاكتفاء بعنوان أو priority.
2. جلب blobs الحالية لكل الملفات المتأثرة والتحقق من أنها لم تتغير عن baseline أو تسجيل تغيرها.
3. بناء dependency map للـ functions/types/callers/callbacks/ownership ومسارات الخطأ.
4. وضع design decision واضح يتضمن invariants وسلوك failure/rollback وAPI compatibility والمنصات المستهدفة.
5. حصر كل ملف source/header/CMake/test/doc الذي سيتغير، وكل ملف يجب عدم تغييره.
6. حسم findings المتشابهة ومنع التكرار دون دمج failure paths مستقلة.
7. تنفيذ التصحيحات المرتبطة بالحزمة مع commits منطقية وسجل تغيير يذكر المعرفات.
8. فحص static diff كاملاً ومقارنة مواضع miniaudio مع المرجع، وتتبع كل caller/consumer المتأثر.
9. نقل الحالة إلى «مراجع ساكناً — ينتظر الاختبار» فقط بعد التأكد من أن التغييرات لا تكسر العقود المجاورة.
10. الانتقال للحزمة التالية بعد توثيق النتيجة والاعتماديات المفتوحة.

### 42.7 بوابة الإغلاق الساكن الشامل قبل الاختبار

لا يبدأ أي بناء أو تشغيل حتى تتحقق الشروط جميعاً:

- لكل معرف من الـ212 قرار نهائي مسجل؛ لا تبقى finding بلا owner أو disposition.
- كل إصلاح معتمد نُفذ في الملف الصحيح، وكل قيد مقبول موثق بمبرراته وحدود دعمه.
- جميع تغييرات المصدر والترويسات وCMake والاختبارات والأدوات والوثائق راجعت ساكناً، وليس فقط diff الملف الذي بدأ منه الإصلاح.
- لا توجد تعارضات أو duplicate implementations أو stale declarations أو mismatched ownership/lifecycle contracts.
- كل function/API تغيرت تمت مراجعة callers وcallees والـ callbacks ومسارات النجاح والفشل والتنظيف الخاصة بها.
- راجعنا target graph وربط native/headless وcompile definitions وpublic/private include/link interfaces بعد تغييرات CMake.
- صارت كل test cases المطلوبة موجودة أو موثقة كمتعذرة مع سبب؛ لا يوجد اعتماد على test source غير مترجم أو assertion غير موثوق.
- جرى تحديث المخطط والعدادات والحالة وربط ملفات المصدر بآخر Blob SHAs.
- يثبت سجل الإغلاق أن مراجعة التكامل انتهت على commit واحد ثابت، وأنه لا توجد تغييرات غير مسجلة في working scope.

عند تحققها فقط نسجل **STATIC_REPAIR_COMPLETE** ونسمح ببدء بوابة الاختبارات.

### 42.8 خطة الاختبار التنفيذي بعد الإغلاق

يبدأ الاختبار بإنشاء جلسة جديدة لا تستبدل النتائج التاريخية، ويحتوي سجلها على: commit SHA، branch، OS/build number، architecture، compiler/version، CMake/Ninja/CTest versions، options/macros، commands الكاملة، exit codes، hashes للـ binaries، logs الخام، وملخص لا يخفي الفشل أو skipped/inconclusive.

تتضمن الخطة النهائية - بحسب الأدوات والمنصات المتاحة - المحاور التالية:

1. **Configure/build:** clean configure ثم بناء targets الأصلية وHeadless واختبارات المكتبة وأدوات WASAPI، مع الاحتفاظ بسجلات كل target.
2. **Unit/offline:** CTest والاختبارات المنفردة، وإثبات أن كل executable الجاري اختباره بُني من commit الحالي لا من artifact قديم.
3. **Fault injection/lifecycle:** تخصيص يفشل، queue full، partial worker creation، shutdown مع producer نشط، notification failures، resource rollback، COM failures، backend partial init/start/stop.
4. **Concurrency/real-time:** تداخل control/audio requests، seek/fade generation، callback constraints، node graph attach/detach، multi-worker ordering، teardown/quiescence.
5. **Data/decoder:** malformed/truncated WAV/AIFF/RIFF، FLAC/Vorbis boundaries، large sizes، offset/padding، overflow، seek/read failure، mixed sample rates.
6. **DSP/Engine:** resampling accuracy/phase، timing، listener selection، pitch finite range، range/loop application، cache identity/ownership، one-shot and ambient paths.
7. **Windows native audio:** WASAPI device initialization، endpoint removal/reconnect، default-device changes، capture/playback/duplex حيث ينطبق، smoke test، automated diagnostics، interactive test عند الحاجة، وتحديد ما إذا كان الصوت مسموعاً لا مجرد وجود peak.
8. **Platform coverage:** compile/target matrix للمسارات المفعلة في Linux/Windows/macOS/iOS/Android/Web وغيرها ضمن نطاق الدعم الفعلي. ما يحتاج جهازاً أو SDK غير متاح يسجل كـ not run مع السبب، لا كنجاح.
9. **Sanitizers/static tooling:** تشغيل الأدوات الملائمة بعد تحديد compiler/runtime الفعلي، مع عدم استنتاج نجاح sanitizer من وجود imports أو symbols داخل binary.
10. **Regression:** بعد إصلاح أي مشكلة تظهر في هذه المرحلة، يعاد الاختبار المستهدف ثم المجموعة المتأثرة، ثم regression set الكامل المناسب قبل إعلان الثبات.

**قاعدة النتائج:** كل تشغيل يحصل على نتيجة منفصلة: PASS أو FAIL أو INCONCLUSIVE أو SKIPPED أو NOT RUN. لا ندمج النجاح الأساسي مع نجاح hot-plug/recovery، ولا نعتبر peak endpoint دليلاً على أن إشارة الاختبار هي مصدره.

### 42.9 إدارة المشكلات الجديدة بعد الاختبار

- تبقى معرّفات CR الحالية ثابتة ولا يعاد استعمالها.
- كل مشكلة جديدة لها finding ID جديد، ووصف إعادة إنتاج، والـ commit المتأثر، والبيئة، والسجل الخام، والأثر، والتصنيف ودرجة اليقين.
- لا ننسب المشكلة إلى آخر ملف تم تعديله دون تحليل السبب.
- نحدد هل المشكلة regression من تصحيح جديد، أو عيباً سابقاً لم تكشفه المراجعة، أو قيد بيئة/driver، أو خللاً في أداة الاختبار.
- نصلح مجموعة الأسباب المتصلة، ثم نعيد الاختبارات المتأثرة؛ لا نكتفي بإعادة اختبار الحالة التي ظهر فيها العرض فقط.
- إذا استدعى الإصلاح تغيير عقد مشترك، نعيد فتح كل الحزم المعتمدة على ذلك العقد ونراجعها ساكناً.

### 42.10 تعريف النجاح النهائي

يُعتبر مشروع MyProject قد اجتاز دورة الإصلاح والتحقق عندما:

- تمت تسوية كل finding بقرار موثق، ولم تبقَ إصلاحات لازمة مخفية تحت حالة «معلوماتية» أو «منخفضة».
- اكتملت مراجعة التغييرات الساكنة وأصبحت نتيجة STATIC_REPAIR_COMPLETE مثبتة على commit معروف.
- نجح البناء والاختبارات المحددة لكل target/منصة متاحة، أو سجلت القيود غير المنفذة بوضوح دون ادعاء نجاح.
- عولجت كل FAILs وregressions أو قُبلت بقيود مبررة ومحددة.
- أصبح سجل النتائج قابلاً لإعادة الإنتاج، ويربط كل نتيجة بالمصدر والـ binary والـ toolchain والـ command الفعلي.
- حُدث هذا السجل ليعكس الحالة النهائية، مع إبقاء الأدلة التاريخية كما هي.

**الحالة عند اعتماد هذه الخطة:** التخطيط الرئيسي موثق؛ لا توجد إصلاحات source منفذة بموجب هذه الخطة بعد؛ لم يُشغّل build أو CMake configure أو CTest أو أي executable أثناء إعدادها. أول عمل تنفيذي لاحق يبدأ بـ RP-01: إغلاق تصميم عقود الواجهة والتزامن قبل تغيير المصدر.



---

## 43. RP-01 — تصميم عقود الواجهات والتزامن والأساس المشترك

**الحالة:** اكتمل خط التصميم الأولي لـ RP-01؛ التنفيذ لم يبدأ.  
**تاريخ التصميم:** 2027-01-02.  
**مرجع الخطة:** القسم 42، Master Repair Plan v1.0.  
**نطاق findings المملوك للحزمة:** 30 معرفاً فريداً: CR-AUDIOH-0001..0020، CR-INTERNAL-0001..0008، CR-ORIG-0001..0002.  
**اعتماد خارجي:** CR-ORIG-0003 أصبح مملوكاً لـ RP-02 لأن موضع الخلل المباشر هو تهيئة Job Queue واستهلاك نتيجة semaphore؛ تعتمد معالجته على عقد semaphore الذي يحسمه RP-01.  
**خط الأساس:** commit c3dc5f7cfb0e10cd70dc327cb67c72758f3b15dd.

### 43.1 بصمات المصدر التي تمت مراجعتها

| الملف | Blob SHA عند التصميم | الاستخدام في RP-01 |
|---|---|---|
| MyProject/audio.h | ec701a6b1041c8d9b87bdca7ad56cf04862792ab | الواجهة العامة، البيانات، handles، الإعدادات، الصوت المحيطي وlegacy API. |
| MyProject/audio_internal.h | bc38693e1eceb02c7d7cd1b942c82046200b1c23 | Impl، commands، handles، updates، ownership، atomics وretirement. |
| MyProject/audio_engine.cpp | 19af4ca5631954a071daafd5e37c81cfbdd301b3 | تنفيذ الواجهة، تخصيص handles، نشر الأوامر، تحرير المالكين، المزج والإحصاءات. |
| MyProject/audio_dsp.cpp | b188e90c85dc19832b90d0580a5b7df3dcc40963 | إنشاء SoundBuffer والتحقق والحسابات التي تعتمد على حجم PCM. |
| MyProject/audio_legacy.cpp | 1dd208a7abea7ccfe57fc3289dbfb91dc7b29933 | cache القديم، صيغة PCM وتكامل legacy lifecycle. |
| MyProject/audio_tests.cpp | 0e786a4a5258dfc99d29ac1b937598623078bff8 | التغطية الحالية، بما فيها test seams التي تنشئ Impl مباشرة. |
| MyProject/audio_wasapi.cpp | f54294777d3c8b070fe033f575f6ddbbef776828 | استهلاك mix من worker، دورة حياة backend ومصنع Impl. |
| MyProject/miniaudio.h | 28fb95cfcbb529a30fa4a5c77b3f9dfbe031ef47 | semaphore storage وتهيئة/انتظار/إشارة POSIX. |
| MyProject/CMakeLists.txt | 3341a76515b713f34a4f7a6bc0b29f5762cc9de3 | فصل native/headless والاختبارات وأهداف البناء. |
| MyProject/miniaudio_fader_tests.c | 12f0a972752e37da115c06e5453d9caa6fed5f57 | اختبار C حالي يعرّف MA_NO_DEVICE_IO وMA_NO_ENGINE؛ لا يغطي عقد semaphore أو Job Queue. |

هذه البصمات تثبت ما تمت قراءته عند إعداد التصميم فقط. يجب جلب Blob SHAs جديدة قبل أي تعديل؛ إذا تغير ملف، يعاد تقييم مواضع التصميم المرتبطة به.

### 43.2 تصحيح ملكية الملاحظات بين RP-01 وRP-02

كان جدول القسم 42.4 يضع CR-ORIG-0003 ضمن RP-01 بسبب ارتباطه بفشل semaphore init. بعد تتبع مسار التنفيذ اتضح أن:

- RP-01 يملك عقد primitive نفسه: صحة التخزين، القيم المقبولة، ونتائج semaphore init/wait/release.
- CR-ORIG-0003 يثبت أن ma_job_queue_init_preallocated() يتجاهل نتيجة primitive، ثم يعلن queue ناجزاً؛ كما أن queue uninit/post/next لا تتعامل مع فشل semaphore وفق عقد موحد.
- لذلك يصبح مالك الإصلاح الأساسي CR-ORIG-0003 هو RP-02، مع dependency إلزامي على قرار semaphore في RP-01.

تم تصحيح جدول القسم 42.4: RP-01 أصبح 30 معرفاً وRP-02 أصبح 19، وبقي المجموع 212 دون حذف أو تكرار.

### 43.3 القرارات التصميمية المستهدفة

#### D-01 — SoundBuffer immutable ownership وهوية البيانات

**الملاحظات:** CR-AUDIOH-0001، CR-AUDIOH-0009، CR-AUDIOH-0014، CR-AUDIOH-0017، مع العلاقة الداخلية إلى SoundKey.

**القرار المستهدف:**

1. تحويل SoundBuffer من struct ذي أعضاء عامة قابلة للتغيير إلى class نهائية ذات constructor وPCM storage خاصين.
2. الإنشاء العام الوحيد يكون factory مثل SoundBuffer::create() ويعيد SoundBufferPtr، أي shared_ptr<const SoundBuffer>. لا يحصل المستهلك على shared_ptr<SoundBuffer> قابل للتعديل ولا على vector قابلة للتعديل.
3. توفير accessors للقراءة فقط: data، sampleCount، sampleRate، channels، frameCount، وview. لا تكشف API مرجعاً mutable إلى PCM.
4. تبقى SoundBufferView واجهة borrowed input: يجب أن تكون بياناتها صالحة طوال مدة استدعاء API فقط، ويجري نسخها إلى SoundBuffer مملوك قبل عودة الاستدعاء. لا يحتفظ المحرك بمؤشر PCM المستعار.
5. توحيد شروط valid/create: القنوات 1 أو 2، sampleCount غير صفرية ومقسومة على عدد القنوات، sample rate ضمن الحد، والحجم لا يتجاوز حد ptrdiff/vector الذي يعتمد عليه DSP. يعيد frameCount صفراً عندما تكون البيانات غير صالحة، بدلاً من إرجاع قسمة مبتورة.
6. تعتمد هوية الصوت المحيطي على هوية SoundBuffer المملوك، لا على مساواة عنوان PCM الخام وحده. يبقى التسجيل الاختياري عبر registerLegacySound cache صريحاً: البيانات المسجلة immutable حتى unregisterLegacySound. بعد unregister يجب أن يؤدي resolve التالي إلى كائن SoundBuffer جديد وهوية جديدة.
7. إزالة الاعتماد على مقارنة PCM source pointer باعتباره دليلاً وحيداً على أن الصوت هو الأصل نفسه. يضاف مسار واضح لإبطال legacy ambient cache عندما يعاد استخدام عنوان المصدر أو تتغير محتوياته؛ ويجب أن يؤدي الإبطال إلى إنشاء SoundBuffer object جديد بحيث لا يعيد مسار ambient استخدام المالك القديم.
8. تُراجع Legacy AmbientCache مع هذا العقد في الحزمة RP-06؛ لا يكفي مسح cache وحده إذا بقيت مقارنة identity القديمة تعيد المالك النشط السابق.

**السبب:** shared_ptr<const T> لا يمنع وجود mutable alias إذا كان T نفسه public ويمكن إنشاء shared_ptr<T> آخر. إخفاء التخزين ومنع إنشاء mutable owner يعالج السبب بدلاً من نسخ PCM احتياطياً عند كل تسليم.

**اختبارات مطلوبة لاحقاً:** compile-time API checks تثبت أن الوصول إلى البيانات const، ومحاولات إنشاء/تعديل غير مسموحة من consumer test؛ أحجام حدية حول PTRDIFF_MAX؛ metadata invalid؛ تعديل source buffer بعد رجوع View API والتأكد أن المالك الداخلي لا يتغير؛ unregister/re-register للعنوان نفسه؛ وإبطال legacy cache ثم التأكد من أن ambient يستخدم الكائن الجديد.

#### D-02 — VoiceHandle مرتبط بالمحرك ومقاوم لـ ABA

**الملاحظات:** CR-AUDIOH-0002 وCR-INTERNAL-0004.

**القرار المستهدف:**

1. يصبح VoiceHandle رمزاً معتماً منطقياً يتضمن هوية Engine instance بالإضافة إلى slot/generation للصوت. لا تكفي قيمة id منفردة مشتركة بين كل المحركات.
2. تُنشأ هوية Engine instance monotonic وفريدة ضمن العملية عند إنشاء Impl، وتستخدم في API control-side فقط؛ لا تدخل في الحسابات الذرية داخل خيط المزج.
3. يستبدل تخصيص id المتزايد 32-bit بنموذج slots مع generation لكل slot. الحالة الذرية لكل slot تكون 32-bit وتضم generation وحالة الصوت، مع status bits محددة لحالات free/live/stop/immediate-stop.
4. لا يعاد استخدام generation بعد التفافه. عند بلوغ slot الحد الأعلى، يُعلّم exhausted ولا يعاد تخصيصه؛ يمكن لبقية slots الاستمرار. لا نعيد next generation إلى الصفر ولا نسمح لمقبض قديم بأن يطابق صوتاً جديداً.
5. يحتفظ Engine::Impl بترتيب generations عبر shutdown/initialize؛ لا يعاد ضبطها عند إعادة التهيئة.
6. تتحقق stop/update APIs من engine identity أولاً، ثم من slot/generation/status. تبقى قيمة handle القديمة غير صالحة بعد انتهاء الصوت أو انتهاء عمر المحرك.
7. تبقى Engine غير قابلة للنقل صراحةً في هذا الإصدار؛ ينص header على حذف copy وmove operations. هذا يمنع تغيير owner identity أو نقل backend/thread lifetime ضمن عقد غير مطلوب حالياً.

**السبب:** engine cookie يحل خلط مقبض محرك مع محرك آخر، وgeneration per-slot يحل ABA من دون الاعتماد على atomic 64-bit في مسار render. التقاعد الدائم للـ slot عند استنفاد generation يمنع الالتفاف الصامت.

**اختبارات مطلوبة لاحقاً:** محركان متزامنان مع تبادل المقابض؛ handle من محرك بعد shutdown/reinitialize؛ stale handle بعد إعادة استخدام slot؛ إجبار generation قرب الحد الأعلى عبر test access محدود؛ والتأكد من رفض المقبض القديم دون إيقاف الصوت الجديد.

#### D-03 — نقل ملكية PCM من shared_ptr داخل خيط الصوت إلى Owner Pool ثابت

**الملاحظات:** CR-INTERNAL-0002 وCR-INTERNAL-0003، مع علاقة مباشرة بـ D-01.

**القرار المستهدف:**

استبدال retired SPSC shared_ptr ring الحالية بمخزن مالكين ثابت السعة preallocated Owner Pool، لأن مسار fallback الحالي قد ينفذ p.reset() داخل خيط المزج وقد لا يوازن outstanding.

- يضم المخزن kOwners سجلاً ثابتاً لكل SoundBuffer owner. يحتوي كل سجل shared_ptr<const SoundBuffer> وatomic state بحجم 32-bit وgeneration.
- الحالات المسموحة: Free → Live → Retired → Free. زيادة generation تحصل عند تخصيص سجل جديد، ولا يعاد تدوير generation بعد الحد الأقصى.
- submit على خيط التحكم يخصص Owner slot بعد فحص queue capacity وقبل نشر Command. فشل التخصيص يعيد رفضاً واضحاً ويزيد droppedCommands؛ لا ينشر command بلا owner.
- Command وVoice وVoiceUpdate لا تحتفظ بـ shared_ptr في البنية التي يعالجها خيط المزج؛ تحمل owner token/slot-generation فقط. تبقى shared_ptr محفوظة في Owner Pool.
- خيط المزج يقرأ buffer من owner slot وهو Live، وعند انتهاء الاستخدام ينفذ انتقالاً ذرياً Live → Retired فقط. لا ينسخ shared_ptr ولا ينقص refcount ولا ينفذ destructor/free.
- collectGarbage يعمل على خيط التحكم؛ يكتشف السجلات Retired، وينقل shared_ptr منها إلى batch محلي، ويجعل slot Free بعد نقل المرجع، ثم ينفذ destruction خارج القفل وعلى خيط التجميع.
- collectMutex يضمن وجود collector واحد. commandMutex ينسق تخصيص slots وتحريك shared_ptr في collector. خيط المزج لا يأخذ أياً من هذين القفلين.
- ترتيب الأقفال ثابت: collector يأخذ collectMutex ثم commandMutex؛ submit لا يستدعي collect أثناء امتلاكه commandMutex، وrender لا يأخذ أي قفل. لا نسمح بإضافة مسار عكسي.
- يبقى حد المالكين kOwners سقفاً واضحاً؛ إذا امتلأ pool يرفض submit على خيط التحكم. لا يوجد fallback يحرر آخر مرجع على خيط المزج، ولا يُخفض outstanding إلا عند إعادة owner record من Retired إلى Free.
- pendingReclaims يصبح عداداً مستقلاً لعدد السجلات Retired، لا فرق مؤشري read/write.

**السبب:** هذا التصميم يحذف الحاجة إلى الاعتماد على أن ring لن يمتلئ في كل الظروف، ويجعل lifetime/reclamation انتقال حالة لكل owner. كما يقلل وجود shared_ptr داخل command/voice structures ويمنع destructor من الحدوث عند reset في render thread.

**قيود يجب إثباتها في المراجعة الساكنة:** owner token لا يُستخدم بعد Retired؛ كل command accepted يملك token واحداً؛ كل token ينتقل إلى Retired مرة واحدة؛ collector لا يقرأ/ينقل buffer قبل release transition؛ shutdown يوقف backend أولاً ثم ي retirement لكل command/voice قبل collect؛ وassets map تبقى ملكية مستقلة لا تخلط مع owner count.

**اختبارات مطلوبة لاحقاً:** pool full؛ rejected command؛ retire/collect متزامن؛ collector واحد ومتعدد callers؛ ضغط أوامر وvoices وambient؛ shutdown مع أوامر معلقة؛ التأكد من تحرير كل owner على خيط غير render؛ وقياس outstanding/pendingReclaims بعد كل مسار.

#### D-04 — عقد atomics وreal-time telemetry دون atomic64 blocking

**الملاحظات:** CR-INTERNAL-0001 وCR-INTERNAL-0005 وCR-INTERNAL-0006، مع CR-INTERNAL-0008 للتغطية.

**القرار المستهدف:**

1. إزالة atomic<uint64_t> من العمليات التي ينفذها render thread، بدلاً من افتراض أنها lock-free على كل ABI. D-02 يجعل handle state ذرياً 32-bit، وD-03 يجعل owner state 32-bit.
2. استخدام atomic 32-bit لحالة slot/generation، droppedCommands، وعدادات/حقول telemetry التي يمكن تمثيلها أو تشبيعها عند حد معلوم.
3. عداد renderedFrames يبقى 64-bit في API، لكن تخزينه الداخلي يكون 32-bit halves مع sequence counter 32-bit: كاتب واحد هو render thread، وreader على control thread يعيد القراءة إذا تغير sequence أو كان odd. reset يحدث فقط بعد إيقاف المستهلك وبحسب lifecycle serialization.
4. BackendError يخزن stage وnativeCode وoccurrences في حقول 32-bit محمية بمنهج sequence snapshot: كاتب واحد بحسب عقد backend الحالي؛ القارئ يعيد المحاولة حتى يقرأ snapshot متسقاً. occurrences الداخلي saturating 32-bit ويعرض كـ uint64 في الواجهة.
5. droppedCommands عداد telemetry لا يسمح بالالتفاف الصامت؛ يستخدم عداداً 32-bit saturating ثم يوسع إلى uint64 في EngineStats.
6. تضاف static assertions/feature checks لأنواع atomics المستخدمة فعلياً في render path: uint32_t وsize_t وfloat. إذا لم تكن lock-free على target يطلب منه build/configuration رفض تشغيل real-time backend أو اعتماد implementation بديل موثق، لا استخدام mutex مخفي في الخيط الصوتي.
7. يبقى EngineStats snapshot تقريبياً عبر عدة حقول مستقلة، ولا يدعى أنه transactionally consistent. BackendError وحده يحصل على snapshot متسق لأن stage/code/count مكونات واقعة واحدة.
8. يبقى UpdateBank::dirty index من uint16_t مع static_assert يثبت أن kOwners لا يتجاوز مجال الفهرس؛ إذا تغير حجم pool مستقبلاً يُعدل النوع أو الثابت معاً.
9. لا تقلل سعات commands/updates/owners الحالية لمجرد وجود تكلفة ذاكرة نظرية؛ تقاس sizeof(Impl) على ABI المستهدفة بعد التنفيذ، ثم يتخذ قرار مستقل.

**السبب:** lock-free خاصية implementation/ABI وليست نتيجة تلقائية لاستخدام std::atomic. لا نريد أن يكتسب audio thread قفلاً داخلياً بسبب 64-bit atomic على 32-bit targets.

**اختبارات مطلوبة لاحقاً:** build-time lock-free checks على كل toolchain؛ عداد frames عند عبور 32-bit boundary؛ reader متزامن مع writer؛ BackendError snapshots أثناء تحديث الخطأ؛ saturating dropped count؛ dirty-index boundaries؛ وقياس sizeof(Impl) لكل ABI.

#### D-05 — ListenerState مصدر حقيقة واحد

**الملاحظة:** CR-AUDIOH-0005.

**القرار المستهدف:** ListenerState العامة تخزن position وyawRadians وpitchRadians فقط. لا يطلب من العميل تحديث sin/cos بالتوازي، ولا نقبل حقولاً مشتقة قابلة للتعارض. داخل Impl يحتفظ المحرك بـ ListenerTransform مشتق، ويحسب cos/sin مرة واحدة عند قبول listener update قبل استخدامه في مزج الأصوات. computeSpatialGains يحول ListenerState العامة إلى transform محلي مرة واحدة لكل استدعاء.

**اختبارات مطلوبة لاحقاً:** تغيير yaw وحده؛ تغيير pitch وحده؛ زوايا الحدود؛ non-finite input؛ ومقارنة computeSpatialGains مع المسار الداخلي للمحرك عند الوضعية نفسها.

#### D-06 — AudioConfig وEnums والحدود الرقمية

**الملاحظات:** CR-AUDIOH-0003 وCR-AUDIOH-0004 وCR-AUDIOH-0012 وCR-AUDIOH-0013 وCR-AUDIOH-0019.

**القرار المستهدف:**

- default useOsBackend يكون صحيحاً فقط في Windows production target الذي يبني WASAPI، وخاطئاً في non-Windows أو AUDIO_EXTERNAL_BACKEND/headless target. يعتمد هذا على PUBLIC compile definitions التي تصل إلى المستهلك عبر CMake target. يوثق اختيار backend صراحة.
- إضافة constants مسماة للحدود الحالية: output sample rate 8000..192000، source sample rate max 384000، maxVoices 1..256، pitch 0.01..16، volume 0..4، والقنوات المدعومة 1 أو 2. يبقى kMaxVoices alias أو default واضحاً، ويضاف absolute maximum منفصل.
- validate ResampleQuality وSpatialMode عند initialize/setter؛ configuration غير صالح يرفض ولا يتحول بصمت إلى enum آخر. setters ذات النتيجة تعيد false عند enum invalid.
- توثيق أن volume يقبل finite ويقص إلى [0,4]؛ pitch يرفض non-finite وخارج [0.01,16]؛ position/listener يجب أن تكون finite؛ master volume يحول non-finite إلى الصفر حسب السياسة الحالية أو يرفض عبر API جديد واضح.
- تحديث تعليق Environment Low Pass: bypass عندما cutoff <= 0 أو cutoff >= 0.45 × outputSampleRate الفعلي؛ لا يستخدم حد ثابت 20,000 Hz.
- توثيق ما يرفض وما يقص وما يعامل كـ bypass كي لا تتغير دلالة API باختلاف قراءة التنفيذ.

**اختبارات مطلوبة لاحقاً:** config defaults في Windows production وWindows headless وnon-Windows؛ enum casts خارج النطاق؛ حدود كل رقم على الحد وما قبله وبعده؛ cutoff عبر معدلات خرج مختلفة؛ وcompile-time checks للثوابت.

#### D-07 — نتيجة قبول الأوامر غير المتزامنة وسياسة Ambient موحدة

**الملاحظات:** CR-AUDIOH-0007 وCR-AUDIOH-0018.

**القرار المستهدف:**

- تبقى الدوال void الحالية كـ compatibility wrappers، وتضاف واجهات try... ترجع bool للعمليات التي يمكن أن يرفضها command queue: resample quality، spatial mode، air absorption، listener، ambient set/clear، وstopAll عند الحاجة.
- true يعني أن الأمر قُبل للنشر أو حُفظ في emergency path، ولا يعني أن خيط المزج طبقه بالفعل؛ التطبيق الفعلي يحدث عند render/drain اللاحق. يوثق هذا الفرق بجانب كل API.
- تبقى setMasterVolume وsetEnvironmentLowPass عمليات atomic direct ولا توصف بأنها queued.
- توحّد ambient overloads: بيانات صالحة تقبل؛ null/invalid input لا يمسح الصوت الحالي ضمنياً، بل يرفض ويحافظ على الحالة؛ clearAmbient2D/3D هو الطريق الصريح للمسح.
- stopAll وClear يحتفظان بمسار الطوارئ الحالي عند امتلاء command bank، ويعد ذلك accepted فقط إذا تم حفظ الأمر فعلاً في حالة الطوارئ.
- tryStopVoice يبقى فحصاً لحيوية المقبض ونشر حالة stop ذرية؛ لا نخلط مع accepted command semantics.

**اختبارات مطلوبة لاحقاً:** command queue saturation لكل أمر؛ التحقق من bool result؛ emergency Stop/Clear؛ عدم اختفاء ambient عند input invalid؛ وتوثيق متى يصبح الأمر مرئياً في render.

#### D-08 — دلالة EngineStats

**الملاحظة:** CR-AUDIOH-0008.

**القرار المستهدف:** الحفاظ على معنى activeVoices الحالي كعدد الأصوات العادية/المسارات غير ambient حفاظاً على التوافق، وإضافة activeAmbientVoices وactiveTotalVoices. يوثق أن activeVoices لا يشمل ambient slots، وأن هذه telemetry تُحدث بعد render block وليست snapshot لحظية ذرية.

**اختبارات مطلوبة لاحقاً:** regular only؛ ambient only؛ regular + ambient؛ أصوات fade-out/tails؛ وتطابق total مع المكونات وفق التعريف.

#### D-09 — تنظيم سطح API والـ PIMPL والـ macros وlegacy docs

**الملاحظات:** CR-AUDIOH-0006 وCR-AUDIOH-0010 وCR-AUDIOH-0011 وCR-AUDIOH-0015 وCR-AUDIOH-0016 وCR-AUDIOH-0019 وCR-AUDIOH-0020، مع الحاجة إلى الحفاظ على التوافق.

**القرار المستهدف:**

1. نقل Engine::Impl إلى private declaration. يمنح BackendFactory وEngineTestAccess فقط صلاحية الوصول؛ يعاد تنظيم createOsBackend free function إلى factory داخلي صديق، وتنقل الاختبارات التي تنشئ Impl مباشرة إلى test access محدود في audio_tests.cpp.
2. تبقى Engine غير قابلة للنسخ أو النقل صراحةً؛ لا نضيف move operations دون طلب معماري يبررها واختبارات lifecycle.
3. إضافة [[nodiscard]] إلى initialize وplay2D/play3D وupdateVoice وregisterLegacySound وtry... results التي يجب عادةً عدم تجاهلها.
4. توفير constants داخل namespace للأحجام والحدود بدلاً من الاعتماد على macros العامة. تبقى MAX_CHANNEL/MAX_RADIUS/MIN_RADIUS macros legacy محمية بـ ifndef وبقيم integer literal صالحة لـ preprocessor. لا نكسر أسماء التوافق القديمة في نفس الإصلاح إلا إذا ثبت عدم وجود مستهلك لها.
5. توثيق legacy PCM format: signed 16-bit mono، 22050 Hz، lengthBytes موجب ومضاعف لـ 2، ومخرجات Audio_RenderFrames هي stereo interleaved int16. يوضح أن short يجب أن يكون 16-bit على المنصة المعنية.
6. إبقاء pragma once ضمن toolchains المعتمدة MSVC/GCC/Clang؛ لا نغيره لمجرد أنه غير معياري طالما لا يوجد target compiler غير داعم. إذا أضيف include guard فيمكن عمل ذلك كتحسين portability دون تغيير السلوك.
7. قرار move: explicit delete وتوثيق non-movable في هذه النسخة بدلاً من إضافة move غير ضروري.
8. لا نغير ABI/API names دون حصر callsites داخل المستودع وتوثيق أثر المصدر/الربط. عند الحاجة إلى استبدال API عامة، نفضل إضافة بديل وإبقاء wrapper توافقياً ما دام ذلك لا يترك عقدين متناقضين.

**اختبارات مطلوبة لاحقاً:** public consumer compile test؛ تضمين headers مع تعريفات MAX_* مسبقاً؛ nodiscard warnings؛ legacy format invalid lengths؛ وعدم قدرة consumer على تسمية Engine::Impl أو تعديل SoundBuffer storage.

#### D-10 — Semaphore POSIX storage وعقد initialValue

**الملاحظات:** CR-ORIG-0001 وCR-ORIG-0002.

**القرار المستهدف:**

- الاحتفاظ بهدف native Linux semaphore، لأن sem_post غير الحاجب مهم لمسار job notification الذي قد يُستدعى من audio thread؛ لا نلغي optimization تلقائياً لصالح mutex/condition variable.
- عدم استخدام مساحة member معلنة كـ ma_pthread_mutex_t بوصفها sem_t عبر cast. يصبح التخزين typed فعلياً: union داخلي يحتوي ma_pthread_mutex_t mutex وsem_t native، ويستخدم كل backend عنوان العضو الصحيح. يبقى fallback portable على pthread mutex/condition variable عند MA_NO_NATIVE_SEMAPHORE.
- فحوص compile-time تقارن الحجم والمحاذاة للـ union مع التخزين الحالي حتى لا يتغير layout بصمت. إذا تعذر الحفاظ على الحجم/المحاذاة على ABI معين، يختار build ذلك ABI للـ fallback أو يعلن التغيير صراحة؛ لا يتجاوز الفحص بالـ cast.
- ma_semaphore_init يرفض initialValue السالب قبل dispatch وقبل تحويله إلى unsigned. القيم الموجبة التي تتجاوز حد OS semaphore يرفضها backend بنتيجة واضحة ولا يعلن success.
- توثيق أن كل استعمال/wait/release/uninit مشروط بنجاح init. نتائج init يجب أن تصل إلى مالك lifecycle؛ CR-ORIG-0003 يجعل RP-02 مسؤولاً عن فحص نتيجة init داخل Job Queue وعن rollback وعدم uninit لـ semaphore غير مهيأ.
- نتائج release/wait تبقى جزءاً من عقد queue في RP-02؛ لا تعتبر نجاح نشر job مؤكداً إذا فشل wakeup primitive.

**اختبارات مطلوبة لاحقاً:** POSIX native path؛ POSIX fallback path عبر MA_NO_NATIVE_SEMAPHORE؛ initialValue سالب وصفر وقيمة موجبة وحد OS؛ failure injection لsem_init؛ layout assertions؛ وعدم استدعاء uninit بعد init failure. على Windows تُراجع CreateSemaphore behavior بما يطابق التحقق المشترك.

### 43.4 تغطية findings في RP-01

| المعرّف | قرار التصميم الأساسي | حالة التصميم |
|---|---|---|
| CR-AUDIOH-0001 | D-01 immutable SoundBuffer | محدد |
| CR-AUDIOH-0002 | D-02 engine-bound handle | محدد |
| CR-AUDIOH-0003 | D-06 low-pass threshold contract | محدد |
| CR-AUDIOH-0004 | D-06 target-aware backend default | محدد |
| CR-AUDIOH-0005 | D-05 ListenerState single source | محدد |
| CR-AUDIOH-0006 | D-09 guarded legacy macros | محدد |
| CR-AUDIOH-0007 | D-07 observable async command acceptance | محدد |
| CR-AUDIOH-0008 | D-08 explicit active voice counters | محدد |
| CR-AUDIOH-0009 | D-01 unified PCM size validity | محدد |
| CR-AUDIOH-0010 | D-09 private Impl and friend access | محدد |
| CR-AUDIOH-0011 | D-09 explicitly non-movable Engine | محدد |
| CR-AUDIOH-0012 | D-06 enum validation | محدد |
| CR-AUDIOH-0013 | D-06 named limits and validation docs | محدد |
| CR-AUDIOH-0014 | D-01 invalid frameCount returns zero | محدد |
| CR-AUDIOH-0015 | D-09 nodiscard result APIs | محدد |
| CR-AUDIOH-0016 | D-09 legacy PCM contract | محدد |
| CR-AUDIOH-0017 | D-01 immutable asset identity and cache invalidation | محدد |
| CR-AUDIOH-0018 | D-07 uniform ambient rejection/clear policy | محدد |
| CR-AUDIOH-0019 | D-06 default versus absolute voice limits | محدد |
| CR-AUDIOH-0020 | D-09 retain pragma once for current toolchains | موثق؛ لا تغيير مطلوب حالياً |
| CR-INTERNAL-0001 | D-04 lock-free render atomics | محدد |
| CR-INTERNAL-0002 | D-03 replace SPSC shared_ptr retire ring | محدد |
| CR-INTERNAL-0003 | D-03 Owner Pool no render-thread destruction | محدد |
| CR-INTERNAL-0004 | D-02 per-slot generation; no wrap reuse | محدد |
| CR-INTERNAL-0005 | D-04 dirty index static assertion | محدد |
| CR-INTERNAL-0006 | D-04 coherent BackendError snapshot | محدد |
| CR-INTERNAL-0007 | D-04 measure Impl footprint before tuning | قرار قياس؛ لا تقليل سعة مسبق |
| CR-INTERNAL-0008 | D-04/D-12 invariant and platform tests | محدد |
| CR-ORIG-0001 | D-10 typed sem_t union storage | محدد |
| CR-ORIG-0002 | D-10 non-negative semaphore initial value | محدد |

### 43.5 الملفات المتوقع أن تتأثر عند التنفيذ

| الملف | سبب التغيير المتوقع |
|---|---|
| MyProject/audio.h | SoundBuffer/VoiceHandle/ListenerState/AudioConfig/EngineStats وAPI status/docs/macros وPIMPL visibility. |
| MyProject/audio_internal.h | Owner Pool، owner tokens، handle slot/generation، listener transform، atomic counters، test/backend friends. |
| MyProject/audio_engine.cpp | owner allocation/retire/collect، command ownership، handle state، listener updates، try APIs، stats وerror snapshot. |
| MyProject/audio_dsp.cpp | الوصول read-only إلى SoundBuffer والـ unified validity/frameCount checks. |
| MyProject/audio_legacy.cpp | cache invalidation، SoundBuffer accessor changes، legacy contract and initialization behavior. |
| MyProject/audio_wasapi.cpp | استخدام BackendFactory الداخلي إذا أخفي Impl، والتحقق من عدم إدخال lock في mix/worker. |
| MyProject/audio_tests.cpp | نقل test access، وتعزيز اختبارات ownership/handles/listener/commands/stats. |
| MyProject/miniaudio.h | typed native semaphore storage، initialValue validation، وفحوص layout. |
| MyProject/CMakeLists.txt | compile-only/test targets عند الحاجة لاختبار native/fallback semaphore أو public header contracts. |
| MyProject/README_AR.md | توثيق API defaults والملكية والقيود بعد استقرار التنفيذ؛ يظل تحديث الوثائق ضمن الإغلاق النهائي لـ RP-08. |

**ملفات لا تعدّل في RP-01:** MyProject/miniaudio.h.orig مرجع قراءة فقط؛ لا تُستبدل به miniaudio.h ولا تُطبق إصلاحات عليه. لا تعدّل سجلات التشغيل أو reference_artifacts التاريخية.

### 43.6 ترتيب التنفيذ داخل RP-01

يكون التنفيذ بهذا التسلسل، مع بقاء الاختبارات غير مشغلة حتى إغلاق جميع الحزم كما يطلب القسم 42:

1. D-10 semaphore storage/input contract، مع توثيق أن CR-ORIG-0003 سيُنفذ في RP-02.
2. D-01 SoundBuffer immutability، validity، owner identity/cache contract.
3. D-02 handle engine identity وslot/generation.
4. D-03 Owner Pool ونقل تحرير shared_ptr إلى collectGarbage.
5. D-04 counters/atomics وBackendError snapshot وcompile-time lock-free requirements.
6. D-05 ListenerState.
7. D-06 Config defaults/enums/numeric limits.
8. D-07 try APIs وambient semantics.
9. D-08 EngineStats semantics.
10. D-09 PIMPL/macro/nodiscard/legacy documentation.
11. تحديث tests وCMake compile coverage داخل نفس مرحلة الإصلاح، دون تشغيل.

يمكن تنفيذ بعض التغييرات المرتبطة في commit واحد إذا كانت تتطلب تعديل structs وcallers معاً؛ لا نفصل تغييراً يجعل المشروع في حالة غير متسقة بين headers والimplementation. بعد اكتمال التعديلات، تراجع جميع الملفات المتأثرة معاً.

### 43.7 بوابة إغلاق تصميم RP-01

لا تبدأ تعديلات المصدر قبل التحقق من البنود التالية في جولة تنفيذ مستقلة:

- حُسم تمثيل OwnerToken وHandleToken وعلاقة Engine cookie بالـ slot/generation.
- حُدد انتقال Owner Pool بدقة، ومن يملك shared_ptr في كل حالة، ومن يحرره وعلى أي thread.
- جرى إثبات عدم وجود shared_ptr destruction أو تخصيص أو mutex acquisition في render path بعد إعادة التصميم.
- اتضحت جميع حالات rejected command وowner pool full وcommand queue full وكيفية توازن العدادات.
- ثبت أن per-slot generation لا يلتف، وأن Engine identity لا يعاد استخدامه ضمن عمر العملية.
- حُددت memory ordering المطلوبة لكل atomic transition، لا مجرد استخدام acquire/release بصورة عامة.
- حُددت شروط الكاتب الواحد لعداد frames وBackendError sequence snapshot، وأي تغيير يجعل الكاتب متعدد يجب أن يعاد تصميمه.
- حُسم ما إذا كان تغيير SoundBuffer وVoiceHandle وListenerState متوافقاً مع جميع call sites المعروفة؛ أي تغيير مصدر/ABI يذكر صراحة.
- حُسم typed semaphore union مع layout assertions لكل compiler/ABI فعلي، وخطة fallback عند عدم تحققها.
- أصبح لكل من الـ30 finding قرار إصلاح أو توثيق/إبقاء مبرر، ولا توجد نتيجة مصنفة على أنها bug مؤكدة لمجرد كونها risk مشروطاً.

بعد اجتياز هذه البوابة يمكن بدء تعديل المصدر ضمن RP-01. لا يعني ذلك تشغيل الاختبارات؛ تبقى بوابة الاختبارات مؤجلة حتى إغلاق RP-01..RP-08 والمراجعة الساكنة التكاملية.

**الحالة عند نهاية جلسة التصميم:** RP-01 لديه تصميم مستهدف موثق وتغطية كاملة للمعرفات الثلاثين. لم يُعدّل أي source/header/CMake/test file، ولم يُشغّل CMake configure أو build أو CTest أو أي executable. بقيت تفاصيل memory ordering، layout assertions، owner-pool integration، ومراجعة جميع call sites لتُتحقق أثناء التنفيذ الساكن وقبل الإغلاق.



---

## 44. الحسم التنفيذي النهائي لعقود RP-01 — Owner Pool وHandle Generation وMemory Ordering

**الحالة:** حُسم التصميم النظري المستهدف لهذه العقود. لم يبدأ تنفيذ المصدر.  
**تاريخ الحسم:** 2027-01-02.  
**المرجع الأعلى:** هذا القسم يحسم التفاصيل التي تركها القسم 43 مفتوحة، ويعلو على أي وصف أولي مختلف فيه ضمن D-02 وD-03 وD-04 وD-10.  
**خط الأساس:** commit 03907b0a976c1299db41cf07bf035d19c3ff9b16.  
**نطاق القرار:** CR-AUDIOH-0001/0002/0005/0007/0008/0017، CR-INTERNAL-0001..0006/0008، CR-ORIG-0001/0002.  
**قاعدة عامة:** كل ما يلي تصميم ملزم للتنفيذ والمراجعة الساكنة، وليس ادعاءً بأن الكود الحالي يطبقه.

### 44.1 القرار النهائي المختصر

1. **Owner lifetime:** مخزن ثابت OwnerPool سعته kOwners=4096. يحتفظ هذا المخزن وحده بـ shared_ptr<const SoundBuffer> لكل owner token. لا تحتوي Command أو Voice أي shared_ptr.
2. **Reclamation:** يبقى طابور SPSC للاسترداد، لكنه ينقل OwnerToken فقط، وليس shared_ptr. سعة الحلقة kOwners+1، أي kOwners إدخالات فعلية كحد أقصى. توجد حالة استرداد احتياطية RetiredScan إذا تعذر إدخال token في الحلقة بسبب قراءة مؤشر قديمة أو امتلاء غير متوقع.
3. **Handle identity:** كل VoiceHandle يحمل EngineCookie فريداً ضمن العملية، ورقم slot، وgeneration لذلك slot. لا يحمل ID متزايداً عاماً يعاد استخدامه عند الالتفاف.
4. **Generation:** لا يلتف ولا يعاد إلى الصفر. إذا استنفد slot عداده، يصبح Exhausted ولا يعود إلى قائمة الخانات المتاحة.
5. **Render atomics:** كل حالة ذرية يتعامل معها render تكون std::atomic<uint32_t> فقط، بعد إثبات is_always_lock_free في كل ABI مستهدف. لا تستخدم atomic 64-bit أو atomic size_t أو atomic float أو shared_ptr operations أو mutex في مسار المزج.
6. **Counters:** يعاد تصميم عداد frames ذي 64-bit المعروض للمستخدم على هيئة snapshot من ثلاثة atomic 32-bit مع version protocol وعمليات seq_cst. أما BackendError فيحمى بقفل atomic_flag صغير خارج مسار المزج؛ وتظل بقية حقول EngineStats قياسات تقريبية غير متزامنة ذرياً.
7. **Semaphore:** يحتفظ Linux بمسار sem_t الأصلي، ولكن عبر عضو union معلن فعلياً من النوع sem_t، لا عن طريق cast لمساحة ma_pthread_mutex_t. يتحقق initialValue قبل اختيار backend. تظل معالجة فشل init داخل Job Queue مسؤولية RP-02 عبر CR-ORIG-0003.

### 44.2 OwnerPool — البنية والملكية

#### 44.2.1 البيانات المسموح بها

التصميم البنيوي الملزم:

- OwnerToken: فهرس slot من نوع uint16_t وgeneration من نوع uint32_t. لا يتضمن مؤشراً ولا ملكية.
- OwnerSlot: يحتوي shared_ptr<const SoundBuffer> owner وconst SoundBuffer* data وatomic<uint32_t> state.
- OwnerPool: يحتوي مصفوفة ثابتة من kOwners سجلاً، وقائمة slots الحرة، وطابور tokens للاسترداد، ومؤشرات الطابور، وعدّاد pending reclaims.
- Command وVoice: يحتفظ كل منهما بـ OwnerToken فقط. نقل الملكية من command إلى voice هو نقل token بسيط لا ينفذ refcount operation.
- SoundBuffer يجب أن يكون immutable فعلياً وفق D-01؛ لأن raw pointer الذي يقرأه render لا يكون آمناً إذا كان PCM قابلاً للتعديل بالتوازي.

لا يسمح لمسار render بقراءة OwnerSlot::owner أو نسخها أو نقلها أو إتلافها. المسموح له هو التحقق من state ثم قراءة OwnerSlot::data الخام فقط، بينما يظل slot في حالة Live.

#### 44.2.2 حالات OwnerSlot

تحجز أقل 3 bits من كلمة state للحالة، وتستخدم البتات العليا للـ generation:

stateWord = (generation << 3) | state

| الحالة | القيمة | المعنى |
|---|---:|---|
| Free | 0 | لا يوجد owner؛ slot موجود في قائمة الخانات الحرة. |
| Live | 1 | owner وdata منشوران، وهناك command أو voice يملك token. |
| RetiredQueued | 2 | انتهى الاستخدام في render، وتم/سيتم إدخال token إلى retire queue. |
| RetiredScan | 3 | انتهى الاستخدام، لكن لم يوضع token في الحلقة؛ يسترد بالفحص على control thread. |
| Exhausted | 4 | استُنفد generation؛ لا يعاد استخدام slot. |

الحد الأعلى للـ generation هو (UINT32_MAX >> 3)، أي 29 bit. يبدأ slot بـ generation صفر وFree. عند التخصيص يزيد generation مرة واحدة قبل نشر Live. إذا انتهى آخر owner عند generation الأقصى، يحوله collector إلى Exhausted بدلاً من Free.

#### 44.2.3 تخصيص owner

يحدث التخصيص على control thread فقط وتحت commandMutex:

1. افحص قبول command capacity أولاً حتى لا تخصص owner لعملية سترفض بسبب امتلاء command bank.
2. احجز slot من free-slot stack.
3. تأكد أن state يطابق Free وأن owner فارغ.
4. انقل shared_ptr إلى OwnerSlot::owner، وضع OwnerSlot::data = owner.get().
5. انشر Live(generation) بعملية store ذات memory_order_release.
6. ضع OwnerToken في command bank تحت القفل نفسه.
7. بعد قبول command لا تبقَ نسخة shared_ptr داخل Command.

إذا فشل تخصيص owner، يعاد command failure إلى المستدعي على control thread، وتُسترجع أي handle حُجزت ولم تُنشر. إذا كان سبب الفشل أن slots الحرة نفدت بينما pendingReclaims أكبر من صفر، يسمح بمحاولة جمع واحدة خارج commandMutex ثم إعادة المحاولة؛ لا يستدعي submit collector وهو ممسك بالقفل.

free-slot stack ومحتوى shared_ptr في OwnerSlot محصوران في control/collector ومحميان بـ commandMutex. لا يعد OwnerPool lock-free ككل؛ المطلوب أن يكون تفاعل render معه lock-free ولا ينتظر قفلاً.

#### 44.2.4 قراءة owner في render

- يحمل كل command/voice token لا مؤشر shared_ptr.
- قبل استخدام PCM، يتحقق render من OwnerSlot::state باستخدام memory_order_acquire، ويتأكد من تطابق generation وأن الحالة Live.
- بعد نجاح التحقق يقرأ data ويستخدم SoundBuffer طوال مقطع المزج الحالي.
- لا يجوز للcollector تغيير data أو owner في حالة Live.
- إذا لم يطابق token state/generation، فلا يُفك المرجع ولا يُستعمل pointer؛ يسجل invariant failure ويعالج voice كحالة غير صالحة دون تحرير owner slot الخاص بجيل آخر.

#### 44.2.5 Retire queue واسترداد الذاكرة

يبقى طابور حلقي SPSC، لكن محتواه OwnerToken لا shared_ptr:

- المصفوفة حجمها kOwners+1، ومؤشرا القراءة/الكتابة atomic<uint32_t>.
- السعة الفعلية للحلقة kOwners بسبب خانة التمييز بين full/empty.
- المنتج الاعتيادي الوحيد هو render thread؛ المستهلك الوحيد collector المحمي بـ collectMutex.
- أثناء shutdown، وبعد إيقاف backend وjoin، يمكن لخيط shutdown أن يصبح المنتج الوحيد بالتتابع؛ لا يسمح بتزامن المنتجين.
- عند انتهاء آخر استخدام للمالك، يزيل render token من Voice/Command محلياً ثم ينقل slot من Live إلى RetiredQueued أو RetiredScan. بعد نشر retire لا يقرأ PCM ولا raw pointer لذلك token مرة أخرى.
- بعد كتابة token في الحلقة، ينشر writeIndex باستخدام release. يقرأ collector writeIndex باستخدام acquire قبل قراءة queue entries.
- إذا ظهر الطابور ممتلئاً، أو كانت قيمة read index التي رآها المنتج قديمة، ينقل slot إلى RetiredScan ويضع scanPending. لا يستدعي reset أو destructor للـ shared_ptr في render. يفحص collector هذه الحالات على control thread.
- بموجب invariant أن لكل slot token واحداً ولا يعاد استخدام slot قبل reclamation، لا يمكن أن يوجد أكثر من kOwners retirement tokens غير مستردة. لذلك RetiredScan مسار أمان احتياطي لا مسار تشغيل اعتيادي.

#### 44.2.6 collector وإرجاع slot

collectGarbage():

1. يأخذ collectMutex لضمان وجود collector واحد.
2. يقرأ retire queue ويجمع tokens على دفعات محدودة.
3. يأخذ commandMutex لمعالجة سجلات OwnerSlot وقائمة free slots؛ ترتيب الأقفال ثابت: collectMutex ثم commandMutex.
4. يتحقق من تطابق generation والحالة RetiredQueued/RetiredScan.
5. ينقل shared_ptr من السجل إلى batch محلي، ويمسح raw pointer.
6. يحول slot إلى Free ويعيده إلى free-slot stack، أو إلى Exhausted إذا انتهى generation.
7. يحدث readIndex بعد امتلاك collector للـ references وعدم بقاء أي قارئ render للـ owner.
8. يحرر commandMutex ثم يدمر batch على collector/control thread، وليس داخل render.
9. ينقص pending reclaim count لكل token تمت معالجته.

لا يأخذ render collectMutex. ودالة drain() تبقي commandMutex من نوع try-lock؛ إذا كان collector يمسكه لا ينتظر render، بل يؤجل drain إلى block لاحق.

#### 44.2.7 shutdown وinvariants

بعد إيقاف backend وانتظار الخيط:

- تصبح عملية shutdown هي المسؤولة عن retire لجميع owner tokens الموجودة في command banks والأصوات والـ ambient slots.
- لا يبقى أي render reader للـ data الخام.
- يجمع shutdown كل RetiredQueued وRetiredScan حتى يصبح pending count صفراً.
- يجب أن تكون جميع slots Free أو Exhausted، ولا يجوز أن تبقى Live.
- يمسح legacy asset cache وفق lifecycle الخاص به، لكنه لا يخلط مراجع assets map مع owner tokens؛ كل منهما ملكية مستقلة.
- لا يتم إنقاص أي owner counter لمجرد إسقاط command؛ كل token ينتقل مرة واحدة فقط إلى reclamation.

#### 44.2.8 قرار هوية ambient وPCM source

OwnerPool يحل lifetime للـ SoundBuffer المملوك؛ لكنه لا يجعل عنوان SoundBufferView::samples هوية asset سليمة تلقائياً.

- SoundBufferPtr يستخدم هوية كائن SoundBuffer المملوك؛ استبدال المحتوى ينشئ SoundBuffer جديداً وبالتالي هوية جديدة.
- SoundBufferView يبقى borrowed input ينسخ PCM عند API boundary. لأغراض compatibility، مطابقة ambient عبر source pointer/metadata لا تصح إلا إذا ضمن المستدعي ثبات بيانات المصدر طوال مدة استخدام الهوية. عند تغيير المحتوى في العنوان نفسه يجب clear/invalidate أو استخدام SoundBufferPtr جديد.
- registerLegacySound cache يتطلب unregister قبل إعادة استخدام عنوان المصدر؛ وLegacy AmbientCache يحتاج invalidation صريحاً عند إعادة التهيئة وتغيير المصدر. إصلاح دورة حياة cache القديمة يظل ضمن RP-06، ولا يدعي OwnerPool أنه حل وحده CR-AUDIOH-0017.

### 44.3 Handle Generation وEngine identity

#### 44.3.1 HandleToken الداخلي

يحتوي كل صوت على HandleToken { slot, generation }. لا يخزن render ID متزايداً 32-bit ثم يحسب slot باستخدام modulo؛ بل يستخدم slot مباشرةً مع generation.

HandleSlot::state هو atomic<uint32_t> بنفس نمط 3 state bits و29 generation bits:

| الحالة | القيمة | السلوك |
|---|---:|---|
| Free | 0 | slot صالح للتخصيص إن لم يستنفد generation. |
| Live | 1 | الصوت قابل للتحديث والإيقاف. |
| StopRequested | 2 | يطلب render fade/stop طبيعي. |
| ImmediateStop | 3 | يطلب render reset فوري. |
| Exhausted | 4 | لا يعاد استخدام slot. |

- تخصيص slot يحدث تحت commandMutex على control thread. يفحص المخصص حتى kOwners slots، وهو حد ثابت صغير ويشبه مسح المعرفات في التنفيذ الحالي.
- عند التخصيص يرفع generation ثم ينشر Live.
- requestStop ينتقل بـ CAS من Live إلى StopRequested أو ImmediateStop، ويمكن ترقية StopRequested إلى ImmediateStop. إذا انتهى الصوت أولاً وأصبح Free، يرجع الطلب false.
- render يقرأ state بـ acquire. StopRequested يضع target=0، وImmediateStop يؤدي إلى reset.
- releaseHandle ينقل generation الحالي إلى Free بعد توقف استخدامه، أو إلى Exhausted في generation الأقصى. يستخدم CAS واحداً/إعادة محاولة محدودة لأن تغيرات الحالة الممكنة محصورة في Live→Stop→Immediate→Free.
- لا يعاد ضبط generation خلال shutdown/initialize. إعادة تهيئة Engine لا تجعل stale handle صالحاً مرة ثانية.

#### 44.3.2 EngineCookie العام

VoiceHandle العام يصبح opaque ويحتوي:

- EngineCookie 64-bit.
- slot index.
- generation.

يوضع cookie في Engine::Impl عند الإنشاء، باستخدام عداد monotonic عالمي من نوع uint64 على مسار إنشاء Engine فقط. يتوقف تخصيص cookies عند exhaustion ولا يلتف إلى قيمة سبق استخدامها. لا يقرأ render cookie ولا ينفذ atomic64 بسببه.

Engine::stopVoice وtryStopVoice وupdateVoice تتحقق من cookie أولاً، ثم slot/generation/status. مقبض صادر من Engine مختلف لا يمكن أن يتحكم بصوت آخر حتى لو تطابق slot وgeneration. Engine يظل غير قابل للنسخ أو النقل؛ cookie ثابت خلال حياته.

Voice وCommand لا يحملان cookie؛ يخزنان HandleToken الداخلي فقط. بذلك تبقى المقارنة العامة خارج render، وحالة الصوت في render 32-bit.

### 44.4 Memory ordering — قواعد ملزمة

#### 44.4.1 قائمة الذرات داخل/قرب مسار المزج

يجب إزالة أو استبدال الآتي من التنفيذ الحالي:

| الحقل/النوع الحالي | القرار |
|---|---|
| handles: atomic<uint64_t> | استبدالها بحالات HandleSlot من atomic<uint32_t>. |
| readIndex/writeIndex: atomic<size_t> | تحويلهما إلى atomic<uint32_t>. |
| outstanding: atomic<size_t> | إزالته؛ يحل محله free-owner stack تحت commandMutex وpending reclaim counter من 32-bit. |
| initialized/running/flushOneShotsPending: atomic<bool> | تخزين حالات 0/1 داخل atomic<uint32_t>. |
| master/envCutoffHz: atomic<float> | تخزين bit representation داخل atomic<uint32_t>، مع memcpy عند الحدود وstatic_assert لحجم float. |
| active/stolen: atomic<size_t> | تحويلهما إلى atomic<uint32_t>؛ القيم الداخلية محدودة أو saturating. |
| frames: atomic<uint64_t> | استبداله بـ writer-local uint64 وFrameCounter snapshot من 3 حقول atomic32. |
| dropped: atomic<uint64_t> | عداد 32-bit saturating؛ بعد OwnerPool لا يوجد fallback عادي يرفع dropped من render. |
| recoveries/rate | تبقيان 32-bit، مع التحقق من lock-free المطلوب. |
| errorInfo/errorCount: atomic<uint64_t> | استبدالهما ببنية BackendError محمية بـ atomic_flag lock خارج مسار المزج. |
| nextId: atomic<uint32_t> | إزالته لصالح slot/generation. |
| EngineCookie generator | يجوز أن يبقى 64-bit لأنه يستخدم عند إنشاء Engine فقط وليس في render. |

كل نوع atomic آخر يظهر في مسار المزج يجب أن يضاف إلى هذه القائمة قبل اعتماده؛ لا تعتبر القائمة إذناً بإدخال atomic جديد غير مدروس.

#### 44.4.2 شرط lock-free للـ primitive الذري

- يضاف static_assert(std::atomic<std::uint32_t>::is_always_lock_free) في المسار C++17 الذي يستخدمه Audio Engine.
- إذا فشل الشرط على ABI مستهدف، لا يُسمح بتعطيل static_assert أو إخفاء المشكلة؛ إما يعاد تصميم primitive على ذلك ABI، أو يستبعد backend real-time من هذا الهدف ويعلن القيد صراحة.
- std::atomic_flag مضمون lock-free وفق معيار C++، لكنه يستخدم فقط لقفل BackendError غير المستخدم في المزج. كونه lock-free لا يجعله wait-free؛ لذلك لا يدخل في audio callback.
- لا يستخدم std::atomic<float> أو std::atomic<size_t> في render دون إثبات خاص بهما؛ قرارنا الحالي يحول الحاجة إلى 32-bit atomics موحدة.

#### 44.4.3 OwnerSlot publication/reclamation

| العملية | Memory order | السبب |
|---|---|---|
| كتابة owner وdata قبل Live | كتابة عادية على control تحت commandMutex | لم يتم نشر slot بعد. |
| نشر Live | release store | ينشر pointer والملكية قبل أن يقرأهما render. |
| فحص Live/generation في render | acquire load | يكتسب writes التي سبقت نشر Live. |
| Live→RetiredQueued/RetiredScan | release أو acq_rel CAS | يمنع collector من الاسترداد قبل انتهاء استخدام render للـ pointer. |
| نشر queue write index | release store | ينشر token المكتوب في الحلقة. |
| قراءة queue write index | acquire load | يضمن رؤية token قبل قراءته. |
| نشر read index بعد reclamation | release store | يخبر المنتج أن مواقع الحلقة أصبحت متاحة. |
| قراءة read index في المنتج | acquire load | يمنع إعادة استخدام خانة قبل إعلان collector تحريرها. |
| Retired→Free/Exhausted | release store | ينشر إتمام نقل owner وإزالة raw pointer. |
| telemetry counters | relaxed حيث لا تستخدم للحماية | الحالة/queue هي مصدر صحة lifetime وليست العدادات. |

تظل تعديلات shared_ptr وfree-slot stack محمية بـ commandMutex؛ لا تحاول atomic memory order وحدها جعل shared_ptr object قابلاً للقراءة/الكتابة المتزامنة.

#### 44.4.4 HandleSlot publication/state

- تخصيص Live: release store بعد تثبيت generation.
- قراءة handle state في render أو control: acquire.
- requestStop: CAS بنجاح acq_rel وفشل acquire؛ لأن العملية تقرأ الحالة السابقة وتبدل status.
- releaseHandle: CAS بنجاح release أو acq_rel مع إعادة فحص generation/status عند الفشل.
- تخصيص slot يقرأ Free بـ acquire قبل نشر generation الجديدة.
- generation والحالة في word ذري واحد؛ لا توجد نافذة يمكن أن يقرأ فيها مستهلك generation جديداً وحالة قديمة من كائنين منفصلين.

#### 44.4.5 Command banks وlifecycle flags

- يبقى commandMutex هو وسيلة نشر command payloads وبنكي updates. يحرر producer القفل بعد الكتابة؛ drain() يستخدم try-lock ولا ينتظر.
- initialized ينشر بعد اكتمال إعداد config/voices بـ release، ويقرأه render بـ acquire.
- shutdown ينشر false بـ release، ثم يوقف backend وينتظر worker join قبل تنظيف أي state. يبقى شرط serialize الخارجي لدورة حياة Engine سارياً.
- لا ينفذ render allocation أو blocking lock أو shared_ptr refcount/destructor؛ إذا لم يستطع أخذ commandMutex يتأخر drain إلى block آخر.
- running وعدادات الحالة التي تستخدم للعرض فقط يمكن أن تكون relaxed، ما لم تستخدم في قرار lifetime؛ أي استخدام أمني/عمراني لها يستلزم إعادة تقييم ordering.

### 44.5 عداد renderedFrames — Snapshot آمن من 32-bit atomics

std::atomic<uint64_t> الحالي يكتب من render وقد لا يكون lock-free على كل ABI. يستبدل بالآتي:

- renderedFramesWriter قيمة uint64 عادية لا يكتبها إلا render thread، وتُصفّر فقط بعد توقف backend وتحت lifecycle serialization.
- snapshot يتكون من atomic<uint32_t> version وlow وhigh.
- عند نشر قيمة جديدة: ينشر الكاتب version فردياً، ثم low/high، ثم version زوجياً. جميع العمليات على هذه الحقول تستخدم memory_order_seq_cst.
- القارئ يقرأ version1؛ إذا كانت فردية يعيد المحاولة؛ ثم يقرأ low/high؛ ثم يقرأ version2. يقبل القيمة فقط إذا تطابق الإصداران وكانا زوجيين؛ وإلا يعيد المحاولة.
- جميع حقول payload ذرية 32-bit؛ لا توجد قراءة/كتابة متزامنة لحقول عادية، وبالتالي لا توجد data race مخفية خلف sequence counter.
- version لا يسمح بأن يحدث أكثر من 2^31 تحديثاً كاملاً بين قراءتي version داخل محاولة واحدة؛ إذا أصبح هذا الحد واقعياً بسبب تغيير دورية render أو تصميم snapshot، يجب زيادة/إعادة تصميم البروتوكول قبل اعتماد التغيير.
- بقية EngineStats، مثل active/stolen/recoveries/dropped، تظل best-effort fields مقروءة كل على حدة، ولا يدعي API أنها لقطة ذرية موحدة.

استخدام seq_cst هنا مقصود لتسهيل إثبات snapshot المتماسك من خلال الترتيب الكلي لعمليات seq_cst. لا يستبدل بخلط relaxed/acquire/release قبل تقديم برهان مكافئ ومراجعة memory-model مستقلة.

### 44.6 BackendError — خارج render path

يستبدل التخزين المعبأ في atomic64 ببنية BackendError عادية محمية بـ std::atomic_flag:

- recordError() يأخذ test_and_set(acquire)، يحدّث stage/nativeCode/occurrences، ثم clear(release).
- getBackendError() يأخذ القفل نفسه، ينسخ الحقول الثلاثة، ثم يحرره.
- occurrences يتشبع عند UINT64_MAX.
- لا تستعمل هذه الحماية في mix() أو mixVoice() أو أي callback صوتي. كل callsites الحالية في init/backend error handling/diagnostics يجب إعادة تدقيقها أثناء التنفيذ للتأكد من هذا الشرط.
- القفل قصير ولا ينفذ allocation أو IO. spin-wait مقبول هنا فقط لأن المسار ليس real-time audio path؛ إذا ظهر callsite من callback، يجب نقله إلى مسار مؤجل بدلاً من استخدام القفل.

بهذا تصبح CR-INTERNAL-0006 لقطة BackendError متماسكة، دون الحاجة إلى atomic64 في render.

### 44.7 POSIX semaphore — typed union وعقد القيمة

#### 44.7.1 التخزين

- يحتفظ Linux بالـ native sem_t كي يبقى sem_post() متاحاً في المسارات التي قد تنشر job من خيط الصوت.
- لا يستخدم sem_t* cast إلى عنوان ma_pthread_mutex_t.
- ينقل اكتشاف/تضمين semaphore.h وتعريف MA_USE_NATIVE_SEMAPHORE إلى موضع يسبق تعريف ma_semaphore حتى يتاح النوع عند بناء storage.
- يعرف storage كـ union typed يحتوي ma_pthread_mutex_t mutex وsem_t native عند تفعيل native path. يستخدم كل implementation العضو الموافق لنوعه فقط: .native في native، و.mutex في fallback.
- تبقى condition variable في البنية فقط إذا كان مطلوباً الحفاظ على layout المشترك للـ fallback. لا يتعامل native path معها.
- تضاف compile-time size/alignment/layout assertions. إذا لم يتحقق layout المطلوب على ABI، لا يتجاوز الفشل عبر cast؛ يستخدم MA_NO_NATIVE_SEMAPHORE fallback أو يسجل ABI layout change صراحة بعد قرار مستقل.
- يجب التعامل مع active union member وعمر sem_t بصورة صحيحة في C وC++17، بما في ذلك بدء lifetime للعضو native عند الحاجة قبل sem_init().

#### 44.7.2 قيمة البداية والنتيجة

- initialValue < 0 يرفض كـ MA_INVALID_ARGS قبل أي تحويل إلى unsigned أو استدعاء OS.
- يرفض backend القيمة التي تتجاوز الحد المدعوم لديه؛ لا يعلن success إذا فشل sem_init أو CreateSemaphore.
- لا يسمح بـ wait/release/uninit على semaphore لم ينجح init له.
- CR-ORIG-0003 يظل في RP-02: يجب أن يفحص Job Queue نتيجة ma_semaphore_init، وينظف موارد queue الجزئية، ويحتفظ بحالة تهيئة تميز semaphore الذي يجوز uninit له. كما يجب أن يقرر queue ماذا يفعل إذا فشل wait/release بعد التهيئة.
- CR-ORIG-0001/0002 ضمن RP-01؛ CR-ORIG-0003 ليس مكرراً لهما لأن موضع الفشل هو caller lifecycle في Job Queue.

### 44.8 تغطية الاختبارات المطلوبة عند بوابة التنفيذ النهائية

لا تُشغّل الاختبارات الآن؛ تسجل هذه الحالات ضمن مصادر الاختبار استعداداً للمرحلة التنفيذية المتكاملة:

**OwnerPool**
- جميع حالات Free→Live→RetiredQueued→Free.
- Live→RetiredScan→Free عند محاكاة queue full/stale read index.
- رفض owner allocation عند امتلاء الـ pool، وإعادة المحاولة بعد collect.
- إثبات أن command/voice لا يحتويان shared_ptr وأن destructor/reclaim يحدث على collector thread لا render.
- shutdown مع commands pending وvoices وambient slots.
- عدم تحرير owner عند token generation mismatch، مع تسجيل invariant failure.
- ضغط producer/render/collector مع التحقق من أن كل token يحرر مرة واحدة ولا يعلق slot.

**Handle generation**
- محركان مع تبادل handles.
- stale handle بعد انتهاء الصوت وإعادة استخدام slot.
- stale handle عبر shutdown/initialize على نفس Engine.
- generation قريب من maximum وتحويل slot إلى Exhausted دون wrap.
- StopRequested ثم ImmediateStop، والتنافس مع انتهاء الصوت.
- رفض أي update/stop بcookie غير مطابق.

**Atomics**
- static_assert للـ atomic32 lock-free لكل compiler/ABI مستهدف.
- اختبار FrameCounter عبر عبور low32 boundary مع قارئ متزامن.
- تحقق من عدم وجود atomic64/atomic size_t/atomic float في render call graph.
- concurrency stress وThreadSanitizer حيث تتوفر البيئة، مع بقاء عدم استبدال fault-injection باختبارات ضغط عشوائية.
- BackendError multi-writer snapshot واختبار occurrences saturation، خارج render path.

**Semaphore**
- Linux native وLinux fallback وPOSIX fallback، وWindows CreateSemaphore.
- initialValue سالب وصفر وموجب والحد الأعلى وفشل init injection.
- إثبات عدم تنفيذ uninit بعد فشل init.
- layout checks على كل ABI/تعريفات MA_NO_PTHREAD_IN_HEADER ذات الصلة.

### 44.9 ترتيب التنفيذ بعد الحسم

1. تثبيت token/state definitions والثوابت وstatic assertions في audio_internal.h.
2. نقل ملكية Command/Voice من shared_ptr إلى OwnerToken، ثم OwnerPool والـ retire index queue والـ collector.
3. تحويل handles إلى slots/generation وإضافة EngineCookie والتحقق في public API.
4. تحديث mixVoice/reset/beginVoice/apply/drain/shutdown ومراجعة كل مسارات نقل/تقاعد owner token.
5. تحويل atomics في render وتطبيق FrameCounter snapshot وBackendError guard.
6. إكمال SoundBuffer immutable accessors وListenerState single-source، ثم تعديل جميع callers في dsp/legacy/WASAPI/tests.
7. تنفيذ typed POSIX semaphore storage وinitialValue validation، ثم تسليم CR-ORIG-0003 إلى RP-02.
8. مراجعة ساكنة شاملة لجميع callsites وmemory orders وownership transitions.
9. لا يبدأ build/CTest/executable حتى إغلاق RP-01..RP-08 وبوابة Static Integration Gate في القسم 42.

### 44.10 مراجع نموذج الذاكرة

- C++17 draft N4640: std::atomic<T>::is_always_lock_free خاصية implementation-defined؛ لذلك يستخدم static_assert على atomic32 بدلاً من افتراض lock-free لكل ABI: https://dci.dci-gitlab.cines.fr/webextranet/_downloads/ff370440f111a21d6c1e44de2fdcfff4/CPP_2017_n4640.pdf
- C++17 draft N4640: عمليات atomic_flag يجب أن تكون lock-free.
- cppreference — std::atomic: https://en.cppreference.com/w/cpp/atomic/atomic
- cppreference — std::atomic_flag: https://en.cppreference.com/w/cpp/atomic/atomic_flag
- cppreference — std::memory_order وseq_cst total order: https://en.cppreference.com/w/cpp/atomic/memory_order

**الحالة النهائية لهذا الحسم:** OwnerPool + token-only retire queue + RetiredScan fallback محدد؛ HandleToken/EngineCookie/generation exhaustion محددة؛ atomic32 lock-free gate وmemory-order transitions محددة؛ FrameCounter snapshot محدد؛ BackendError lock خارج render محدد؛ semaphore typed union محدد؛ ولم يتم تعديل أي source/header/CMake/test file أو تشغيل أي build/CTest/executable. التنفيذ الفعلي يبدأ بعد اعتماد هذه التفاصيل في جولة RP-01 التنفيذية، مع جلب Blob SHAs جديدة قبل التعديل.



## 45. تنفيذ RP-01 — الدفعة الأولى: OwnerPool وHandle Generation والواجهات المرتبطة

**تاريخ التنفيذ:** 2027-01-02  
**الفرع:** `comprehensive-code-review`  
**Commit التنفيذ:** `c6a502b455cb36422f1370f7fcde5b395639ebeb`  
**الرابط:** https://github.com/mrkalthenroyman/Librarys-Sources-Code/commit/c6a502b455cb36422f1370f7fcde5b395639ebeb

هذه أول دفعة تنفيذ مصدرية فعلية ضمن RP-01. نُقلت التغييرات من التصميم في القسمين 43 و44 إلى ملفات المشروع، لكنها **لا تعني إغلاق RP-01** ولا اجتياز بوابة المراجعة الساكنة التكاملية.

### 45.1 الملفات التي عُدّلت

اقتصر Commit على الملفات الخمسة التالية، وجميعها تحت مجلد `MyProject/`:

| الملف | Blob SHA بعد التعديل |
|---|---|
| `audio.h` | `0fecf988adedf891481ddcc550077280e263f38d` |
| `audio_internal.h` | `25ae4d174e921218cc53a45a55aebd8617ecfb4d` |
| `audio_engine.cpp` | `185dfc3ea4027f711f7b39be2fab7ce30119bfff` |
| `audio_dsp.cpp` | `469708b46b39768cc99d9a80eae739d17f67f256` |
| `audio_tests.cpp` | `54870df6c42269ff0e7a726a35f5c03ef5fa2e4b` |

لم يتغير `miniaudio.h` أو `miniaudio.h.orig` أو `CMakeLists.txt` أو WASAPI/legacy sources في هذا الـCommit.

### 45.2 ما نُفّذ في الكود

**أولاً — SoundBuffer غير قابل للتعديل بعد الإنشاء**
- تحولت `SoundBuffer` من بنية ذات حقول عامة قابلة للتعديل إلى صنف نهائي ذي تخزين خاص.
- أصبحت واجهة القراءة عبر `data()` و`sampleCount()` و`sampleRate()` و`channels()` و`samples() const`.
- مُنعت عمليات النسخ والنقل على كائن `SoundBuffer` نفسه، وبقي الإنشاء عبر factory يعيد `shared_ptr<const SoundBuffer>`.
- وُحّد تحقق `frameCount()` مع شروط صلاحية القنوات ومعدل العينة وحجم PCM.
- أُبقي `SoundBufferView` واجهة إدخال مستعارة؛ أما النسخ إلى كائن المالك فيتم على جهة استدعاء API.

**ثانياً — نقل ملكية الصوت إلى OwnerPool**
- أضيفت `OwnerToken` و`OwnerSlot` وحالات `Free/Live/RetiredQueued/RetiredScan/Exhausted`.
- أضيف مخزن ثابت بسعة `kOwners = 4096`، مع جيل مكوّن من 29 بت وثلاثة بتات للحالة.
- أصبحت `Command` و`Voice` تحملان رموز الملكية فقط؛ لم تعد حقول `shared_ptr` موجودة داخلهما.
- انتقلت مراجع `shared_ptr<const SoundBuffer>` الفعلية إلى `OwnerSlot`، بينما يستخدم مسار المزج مؤشراً خاماً لا يُقرأ إلا بعد التحقق من الرمز والحالة.
- أصبح طابور الاسترداد ينقل `OwnerToken` داخل حلقة ذات فهارس دائرية 32-bit، مع `RetiredScan` كمسار احتياطي.
- أضيف `pendingReclaims` لقياس عمليات الاسترداد المعلقة، ويُحدّث العداد لكل من المسار العادي ومسار الفحص.
- ينقل Collector الملكية إلى batch محلي ويفرغ المراجع خارج `commandMutex`، كي لا يحدث تدمير المالك أثناء مسار المزج.

**ثالثاً — مقابض الجيل وهوية المحرك**
- استُبدل رقم `id` القديم بـ `HandleToken{slot, generation}` داخل المحرك.
- أصبحت `VoiceHandle` العامة تحمل `engineCookie` و`slot` و`generation`.
- يُنشأ Cookie من عداد عالمي رتيب 64-bit عند بناء `Engine::Impl`، ولا يسمح العداد بالالتفاف.
- تُخصص خانات المقابض بمسح محدود، وتُحدّث الحالة بواسطة CAS على كلمة 32-bit واحدة.
- تتحقق عمليات الإيقاف والتحديث من Cookie المحرك والجيل والحالة؛ لذلك يرفض المحرك مقابض محرك آخر والمقابض القديمة بعد إعادة استخدام الخانة.
- تُحفظ أجيال الخانات عبر `shutdown()/initialize()`، وتنتقل الخانة إلى `Exhausted` عند بلوغ الحد الأقصى بدلاً من إعادة الجيل إلى الصفر.
- حُذفت بنية `nextId` القديمة.

**رابعاً — ListenerState وDSP**
- أصبح `ListenerState` يحفظ الموضع وYaw وPitch فقط كمصدر الحقيقة.
- أضيفت `ListenerBasis` داخل الطبقة الداخلية.
- تُحسب قيم الجيب وجيب التمام عند استقبال تحديث المستمع على جهة التحكم، وتُنقل مع أمر المستمع؛ لا تُحسب داخل `apply()` على مسار المزج.
- عُدلت دوال DSP لتقرأ واجهة `SoundBuffer` غير القابلة للتعديل وتستقبل الأساس الداخلي المشتق.

**خامساً — سلوك Ambient والـAPI**
- لم يعد إدخال `SoundBufferView` غير الصالح يمسح صوت Ambient النشط ضمنياً؛ يبقى الصوت السابق كما هو.
- بقي المسح الصريح عبر `clearAmbient2D/3D` أو تمرير المؤشر الفارغ في overload الخاص بالمالك.
- عُدلت مسارات Play وAmbient وreset وdrain وshutdown لتسليم الرموز أو تقاعدها في نقاط دورة الحياة المقابلة.
- صُرّح صراحةً بأن `Engine` غير قابل للنقل.

### 45.3 اختبارات أضيفت ولم تُشغّل

أضيفت/عُدلت حالات اختبار مصدرية لتغطي:
- ملكية Ambient token وعدم إبطال المالك عند clear request الفارغ.
- إعادة استخدام خانة OwnerPool مع زيادة generation ورفض الرمز القديم.
- إعادة استخدام خانة Handle مع زيادة generation ورفض Stop للرمز القديم.
- رفض مقبض محرك آخر في `tryStopVoice` و`updateVoice`.
- رفض المقبض القديم بعد `shutdown()/initialize()` على المحرك نفسه.

**حالة هذه الاختبارات:** أضيفت إلى `audio_tests.cpp` فقط. لم يُنفذ compile أو تشغيل للاختبارات حتى الآن.

### 45.4 مراجعة ساكنة بعد التعديل

تمت إعادة قراءة الملفات الخمسة من الفرع بعد النشر والتحقق من:
- وجود الملفات الخمسة الصحيحة داخل `MyProject/`، دون إنشاء نسخ عرضية في جذر المستودع.
- خلو `Command` و`Voice` من `SoundBufferPtr`.
- إزالة استعمالات `id/handleState/nextId/outstanding` القديمة من دورة المقابض في `audio_engine.cpp`.
- استخدام OwnerToken داخل طابور الاسترداد وفهارس 32-bit دائرية.
- توافق توقيع `computeSpatialInternal` بين internal header وDSP.
- نقل حساب ListenerBasis بعيداً عن `apply()` في مسار المزج.
- وجود اختبارات إعادة استخدام الجيل ورفض المقابض غير المطابقة.

هذه فحوص مصدرية/نصية وليست إثباتاً لصحة الترجمة أو سلوك التزامن التنفيذي.

### 45.5 ما لا يزال مفتوحاً داخل RP-01

هذه الدفعة لا تنفذ بعد بقية تحويلات نموذج الذاكرة المحسومة في القسم 44، ومنها:
- استبدال الذرات `atomic<bool>` و`atomic<float>` و`atomic<size_t>` في مسار الصوت بتمثيل 32-bit المحدد.
- تنفيذ `FrameCounter` ذي version/low/high بدلاً من عداد 64-bit المباشر.
- تحويل عدادات `dropped` والإحصاءات ذات الصلة إلى تمثيل bounded/saturating مناسب.
- تنفيذ حماية `BackendError` خارج مسار المزج باستخدام `atomic_flag`، ومراجعة كل callsites.
- تنفيذ typed POSIX semaphore storage والتحقق من `initialValue`، وفق قرار القسم 44.
- استكمال مراجعة حالات الفشل والاسترداد والذاكرة والتزامن، وإغلاق بقية findings المملوكة لـ RP-01.

تبقى هذه النقاط ضمن RP-01 أو في موضعها المعتمد ضمن RP-02؛ لا يُعاد تصنيفها على أنها مكتملة بسبب هذه الدفعة.

### 45.6 بوابة الاختبارات والحالة

- لم يتم تشغيل CMake configure أو Build أو CTest أو أي executable أو sanitizer.
- لم تُعدّل نتائج الاختبار السابقة أو ملفاتها.
- لم تتغير حزم RP-02 إلى RP-08 في هذا الـCommit.
- حالة التنفيذ: **الدفعة الأولى من RP-01 مطبقة على ملفات المصدر وموجودة في الفرع؛ مراجعتها الساكنة الأولية موثقة؛ لم تُختبر تنفيذياً؛ RP-01 ما زالت مفتوحة.**



## 46. تنفيذ RP-01 — الدفعة الثانية: RT Atomics وFrameCounter وBackendErrorState

**تاريخ التنفيذ:** 2027-01-02  
**الفرع:** `comprehensive-code-review`  
**Commit التنفيذ:** `8e3983c4f803bc5de7867fe5fdc7e83bf8629116`  
**الرابط:** https://github.com/mrkalthenroyman/Librarys-Sources-Code/commit/8e3983c4f803bc5de7867fe5fdc7e83bf8629116

تستكمل هذه الدفعة جزءاً من قرارات نموذج الذاكرة في القسم 44. وهي لا تغلق RP-01؛ ما زالت هناك أجزاء واجهات/تزامن ومراجعة callsites لم تُحسم بعد.

### 46.1 الملفات المعدلة

| الملف | Blob SHA بعد التعديل |
|---|---|
| `audio.h` | `4c6d01c9a1a9ec6f89402640d9d7551404541b17` |
| `audio_internal.h` | `452c62847c5444b45dac2834fc40c78997e49e05` |
| `audio_engine.cpp` | `d4645ccd6321336dafeca4aa32a89b35087f0a36` |
| `audio_tests.cpp` | `3bf9dae0cc1eb9ae76bd3781dc3cf75de2e5ed71` |

لم تتغير ملفات `audio_dsp.cpp` أو `audio_legacy.cpp` أو `audio_wasapi.cpp` أو `CMakeLists.txt` في هذا الـCommit.

### 46.2 تحويل الذرات في Engine::Impl

استُبدلت أنواع الذرات ذات العرض/الخصائص غير المطلوبة لمسار المزج:

- `initialized` و`running` و`flushOneShotsPending`: من `atomic<bool>` إلى `atomic<uint32_t>` بقيم 0/1.
- `master` و`envCutoffHz`: من `atomic<float>` إلى `masterBits` و`envCutoffBits` من نوع `atomic<uint32_t>`.
- `active` و`stolen`: من `atomic<size_t>` إلى `atomic<uint32_t>`. حد `maxVoices` الحالي يجعل عدد الأصوات النشطة ضمن المجال؛ عدادات telemetry أصبحت bounded.
- `dropped` و`recoveries`: أصبحت 32-bit مع زيادة saturating لا تلتف بعد `UINT32_MAX`.
- بقي `rate` وعدادات حالات الملكية/المقابض 32-bit.
- أزيل `errorInfo/errorCount` القديمان من تمثيل `Impl`.

تُحوّل قيم float إلى/من تمثيل binary32 عبر `memcpy` داخل `floatToBits/floatFromBits`، مع فحص compile-time بأن `float` حجمه 32-bit ويدعم IEEE-754. لم تعد قراءة master أو cutoff تعتمد على atomic float.

### 46.3 FrameCounter

أضيفت بنية `FrameCounter`:
- `writerValue` قيمة 64-bit عادية يكتبها خيط المزج الوحيد.
- `version` و`low` و`high` ذرات 32-bit.
- ينشر الكاتب نسخة odd، ثم الجزأين low/high، ثم نسخة even؛ وتقرأ الجهة الأخرى فقط إذا كانت النسختان متطابقتين وeven.
- جميع حقول payload ذرية، لذلك لا توجد data race مخفية خلف seqlock.
- تستخدم عمليات النشر والقراءة `memory_order_seq_cst` كما حُسم في القسم 44.
- أضيف تشبع آمن عند الحد الأعلى لـ `uint64_t`.
- إعادة الضبط لا تحدث إلا بعد إيقاف backend/خيط المزج وفق تسلسل lifecycle؛ و`getStats()` يقرأ حقول snapshot الذرية فقط.

يظل بروتوكول version معتمداً على عدم حدوث \(2^{31}\) عملية نشر كاملة أثناء محاولة قراءة واحدة؛ هذا القيد محفوظ في تعليق الكود.

### 46.4 BackendErrorState

استُبدل التخزين المنفصل لـ `errorInfo/errorCount` ببنية `BackendErrorState`:
- تحمي `atomic_flag` الحقول العادية `stage/nativeCode/occurrences`.
- `record()` و`reset()` و`snapshot()` تستخدم acquire/release على الحارس.
- عداد occurrences يتشبع عند `UINT64_MAX`.
- تعيد `getBackendError()` لقطة متماسكة للحقول الثلاثة بدلاً من قراءة مرحلتين ذريتين مستقلتين قد تنتميان إلى تحديثين مختلفين.
- تقتصر استدعاءات تسجيل الأخطاء على التهيئة وخيط backend ومسارات التشخيص؛ لا يُستدعى الحارس من `mix()` أو `mixVoice()` أو callback صوتي. يجب الحفاظ على هذا القيد عند إضافة callsites جديدة.

### 46.5 تغييرات API والاختبارات المصدرية

- حدث تعليق `setEnvironmentLowPass()` ليتوافق مع شرط bypass الفعلي: عند `0.45 × outputSampleRate` أو أعلى، بدلاً من الرقم الثابت القديم.
- أضيف `testRealtimeCounterPrimitives()` لتغطية عبور حد low32، وتشبع عداد الإطارات وعداد 32-bit، والتحويل ذهاباً وإياباً لقيمة float.
- أضيف `testBackendErrorSnapshot()` لتغطية تماسك stage/code/occurrences وتشبع occurrences.
- حدث اختبار recovery flush ليتعامل مع تمثيل العلم 32-bit.

**هذه الاختبارات لم تُشغّل.** هي تعديلات مصدرية فقط، وسيجري تنفيذها عند بوابة الاختبارات المتكاملة بعد إغلاق كل حزم الإصلاح.

### 46.6 مراجعة ساكنة والتحقق

بعد إنشاء Commit، أُعيد جلب الملفات الأربعة من الفرع وتأكدنا من:
- عدم وجود `atomic<bool>` أو `atomic<float>` أو `atomic<size_t>` أو `atomic<uint64_t>` ضمن حقول `Engine::Impl`/internal state.
- بقاء الذرات المشتركة في الحالة الداخلية من نوع 32-bit، مع `atomic_flag` لحماية تشخيصات الخطأ خارج مسار المزج.
- اختفاء `errorInfo/errorCount` و`envCutoffHz/master` وعمليات `fetch_add` القديمة للعدادات التي جرى تحويلها.
- أن `FrameCounter` يستعمل payload ذرياً كاملاً ويعيد القراءة عند اختلاف version أو كونها odd.
- أن `BackendErrorState` يصدر snapshot تحت الحارس.
- عدم وجود استخدام لـ `BackendErrorState` داخل جسم `mix()`؛ وتبقى استدعاءات تسجيل أخطاء WASAPI على خيط backend.

**استثناء مقصود:** `gNextEngineCookie` ما زال يستخدم `atomic<uint64_t>` عالمياً عند إنشاء `Engine::Impl` فقط؛ ليس حقلاً داخل حالة المزج، ولا يُقرأ أو يُكتب من render path، كما تقرر في القسم 44.

هذه مراجعة ساكنة/نصية وليست إثباتاً لترجمة المشروع أو خلوه من سباقات البيانات تنفيذياً.

### 46.7 حالة RP-01 وبوابة الاختبارات

- لم يتم تشغيل CMake configure أو Build أو CTest أو executable أو sanitizer.
- لم تُعدّل ملفات نتائج الاختبارات السابقة.
- لم تُغيّر هذه الدفعة ملفات RP-02 إلى RP-08.
- الحالة: **دفعة RT atomics مطبقة وموثقة على الفرع؛ الاختبارات مضافة ولم تُشغّل؛ RP-01 ما زالت مفتوحة.**



## 47. RP-01 — إضافة اختبارات التزامن وعقد Semaphore

**تاريخ التعديل:** 2027-01-02  
**الفرع:** `comprehensive-code-review`  
**Commit المصدر/الاختبارات:** `fad16a051449131cdb6d7e5ff4d0494b7964c0db` ثم `56b9052c571af9083de850fb39acea131fd1f830` ثم `b3ca266f4fd8b153a682348bf680112a774ae0b4`

هذه الدفعة توسع الاختبارات المصدرية المتعلقة بقرارات RP-01. لا تتضمن تشغيل الاختبارات، ولا تعني إغلاق RP-01.

### 47.1 اختبارات Semaphore الجديدة

أُضيف ملفا اختبار مستقلان:

| الملف | Blob SHA الحالي |
|---|---|
| `miniaudio_semaphore_tests.c` | `de8c2b198f73a5f451cbcc32954c7fb5ab5a83eb` |
| `miniaudio_semaphore_tests.cpp` | `3ae7509691a3fa13cbf9c3e45658bedcbbd02ffc` |

تغطي الحالات:
- رفض `initialValue < 0` بنتيجة `MA_INVALID_ARGS`.
- التأكد من أن الرفض المبكر لا يغيّر حقل `value` في تخزين POSIX.
- رفض مؤشر semaphore الفارغ.
- تهيئة semaphore بصفر، ثم release/wait، ثم uninit بعد نجاح التهيئة.
- تهيئة بقيمة موجبة، ثم wait، ثم uninit.
- اختبار C++ منفصل لتغطية مسار عمر عضو الاتحاد native عند تنفيذ التهيئة.

لم تُضف هذه الملفات إلى CMake بعد؛ يظل تسجيل native/fallback variants ضمن RP-08. لم تُشغّل.

### 47.2 اختبارات تزامن FrameCounter وBackendErrorState

عُدّل `audio_tests.cpp` لإضافة:
- `testFrameCounterConcurrentSnapshots()`: كاتب واحد ينشر عداد الإطارات بالتزامن مع قارئ يلتقط snapshots، ويفحص عدم تراجع القيمة أو تجاوزها للعدد المنشور.
- `testBackendErrorConcurrentWritersAndReader()`: أربعة كتّاب متزامنون مع قارئ snapshots، مع فحص رتابة occurrences واتساق stage/nativeCode، والتحقق من العدد النهائي للسجلات.

**Blob SHA الحالي:** `ed3ff9bd3ac13cebebac8083b455c64739c5f99d`

هذه اختبارات مصدرية فقط. لم يتم تشغيلها أو ترجمتها أو فحصها بواسطة TSAN.

### 47.3 حالة تنفيذ إصلاح Semaphore في miniaudio.h

لم يُعدّل `MyProject/miniaudio.h` في هذه الدفعة، ولا تزال بصمته `28fb95cfcbb529a30fa4a5c77b3f9dfbe031ef47`. لذلك تبقى المشكلات المصدرية التالية مفتوحة:
- كشف `MA_USE_NATIVE_SEMAPHORE` وتعريف `sem_t` يحدثان حالياً في قسم implementation بعد تعريف `ma_semaphore` العام؛ يجب نقل الكشف والتضمين إلى ما قبل typedef.
- تخزين POSIX native الحالي يعيد تفسير مساحة `ma_pthread_mutex_t` إلى `sem_t*`؛ لم يُستبدل بعد باتحاد typed storage.
- فحوص الحجم والمحاذاة الحالية لا تثبت تطابق layout العام بصورة كاملة.
- لا توجد بعد معالجة صريحة لعمر عضو الاتحاد في C++17.
- لم يُضف بعد فحص `initialValue < 0` قبل التحويل إلى unsigned.
- لم تُراجع بعد دورة حياة Job Queue كي لا تنفذ wait/release/uninit بعد فشل init؛ هذه المعالجة المباشرة لـ `CR-ORIG-0003` تبقى ضمن RP-02.

جرى إعداد تعديل مصدر لـ `miniaudio.h`، لكن الملف كبير (نحو 4.25 MB) وتعذر إرسال النسخة الكاملة المعدلة عبر واجهة تحديث GitHub المتاحة في هذه الجلسة؛ أعادت المحاولات خطأ نقل ولم تنشئ Commit أو تغيّر الملف. لا تُسجل هذه التصحيحات باعتبارها مطبقة.

### 47.4 بوابة التنفيذ والحالة

- اختبارات Semaphore الجديدة لم تُسجل في CMake بعد، ولم تُشغّل.
- اختبارات التزامن الجديدة في `audio_tests.cpp` لم تُشغّل.
- لم يتم CMake configure أو Build أو CTest أو executable أو sanitizer.
- حالة RP-01: **اختبارات إضافية أُنشئت؛ تصحيح typed POSIX semaphore في miniaudio.h ما زال غير مطبق؛ الحزمة مفتوحة.**


## 48. RP-01 — عدادات Ambient المنفصلة وواجهات قبول الأوامر غير المتزامنة

**تاريخ التنفيذ:** 2027-01-02  
**الفرع:** `comprehensive-code-review`  
**Commits المصدرية:**
- Ambient statistics: `5853347870073cc3905c46d9f3239202a08f80c4`
- Asynchronous try APIs: `8b637fe6c5029b76e15b261af551d4a792891245`

### 48.1 فصل إحصاءات Ambient عن الأصوات العادية

عُدلت الملفات `audio.h` و`audio_internal.h` و`audio_engine.cpp` و`audio_tests.cpp` لإضافة:
- `EngineStats::activeAmbient2D`
- `EngineStats::activeAmbient3D`
- عدادين ذريين داخليين من نوع `uint32_t`.
- حساب أعداد القنوات النشطة في خيط المزج فقط، ثم نشرها في العدادات الذرية.
- قراءة القيم من `getStats()`، وتصفيـرها عند initialize وshutdown.

**المحافظة على العقد القديم:** ظل `activeVoices` يحصي الأصوات العادية فقط ولا يضم أصوات Ambient. بذلك أضيفت الإحصاءات دون تغيير معنى العداد الموجود.

أضيف الاختبار `testAmbientStatsSeparateFromRegularVoices()` للتحقق من أن تشغيل Ambient 2D و3D يرفع العدادات المنفصلة، بينما يبقى `activeVoices == 0`، ثم تعود عدادات Ambient إلى الصفر بعد clear/stop الفوري.

### 48.2 واجهات try* لقبول الأوامر غير المتزامنة

عُدلت الملفات الأربعة نفسها في Commit لاحق لإظهار نتيجة قبول الطلب بدلاً من إخفائها خلف واجهات `void`.

أضيفت واجهات:
- `tryStopAll()`
- `trySetResampleQuality()`
- `trySetSpatialMode()`
- `trySetAirAbsorption()`
- `trySetListener()` overloads
- `trySetAmbient2D()` و`trySetAmbient3D()` overloads
- `tryClearAmbient2D()` و`tryClearAmbient3D()`

وأصبحت واجهات `void` القديمة wrappers تستدعي واجهة `try*` المقابلة وتتجاهل النتيجة صراحةً للحفاظ على التوافق.

**معنى القيمة المرجعة:**
- `true` يعني أن الطلب قُبل ووُضع في command queue أو سُجل عبر emergency path عند امتلاء الطابور.
- لا تعني `true` أن خيط المزج عالج الأمر بالفعل أو أن تأثيره أصبح مسموعاً.
- `false` تعني أن الطلب غير صالح أو لم يُقبل، مثل عدم تهيئة المحرك أو امتلاء الطابور لأمر لا يملك emergency path.

الطلب الذي يحفظ أحدث قيمة للمستمع يستعمل مسار `listenerPending` المحمي، وتُرجع واجهته `true` عند حفظ القيم في حالة الانتظار.

### 48.3 التحقق من الإعدادات والمدخلات

- أضيفت `isValidResampleQuality()` و`isValidSpatialMode()` للتحقق من القيم العددية الفعلية للـenum، بدلاً من قبول أي قيمة cast.
- ترفض `initialize()` الآن قيم enum غير الصحيحة و`masterVolume` غير المحدود finite.
- ترفض واجهات `trySetListener` الموضع/الزوايا غير finite.
- تتحقق `trySetAmbient3D` من صلاحية الموضع.
- تعيد واجهات Ambient القيمة false عند غياب المالك أو فساد العرض أو فشل قبول الأمر.
- لا يؤدي تمرير `SoundBufferPtr{}` أو `SoundBufferView` غير صالح إلى مسح صوت Ambient الحالي؛ المسح الصريح يظل عبر `tryClearAmbient2D/3D` أو الدوال القديمة المناظرة.

### 48.4 الاختبارات المصدرية الجديدة

أضيفت إلى `audio_tests.cpp`:
- `testTryApiAcceptanceAndValidation()`: قبول قيم enum الصحيحة، رفض قيم enum غير المعرفة، قبول/رفض تحديث المستمع، وقبول stop.
- `testInvalidAmbientDoesNotClearExistingVoice()`: يشغل Ambient ثم يتحقق من أن view غير صالح أو مالكاً فارغاً عبر `trySet*` أو موضعاً غير صالح لا يمسح الصوت الحالي؛ كما يتحقق من أن overload القديم `void` مع `SoundBufferPtr{}` ينفذ clear متوافقاً مع السلوك التاريخي.
- `testEmergencyCommandAcceptance()`: ملء طابور الأوامر، والتحقق من رفض أمر عادي إضافي، مع قبول `tryStopAll` و`tryClearAmbient2D` عبر emergency path.

جميع هذه الاختبارات أضيفت إلى ملف المصدر فقط ولم تُشغّل.

### 48.5 مراجعة ساكنة بعد النشر

أُعيد جلب الملفات من الفرع بعد Commit واجهات `try*` وتأكدنا من:
- وجود التصريحات والتنفيذات الجديدة في المواضع المقصودة.
- تطابق نوع الإرجاع بين `Engine::Impl` وواجهات `Engine` العامة.
- إرجاع `submit()` مباشرةً في مسارات قبول الأوامر.
- بقاء واجهات التوافق القديمة وتوجيهها إلى `try*`.
- عدم اعتبار المالك الفارغ طلب clear ضمنياً.
- وجود اختبارات القيم غير الصالحة وامتلاء الطابور.
- وجود عدادات Ambient المستقلة وفصلها عن `activeVoices`.

هذه مراجعة ساكنة وليست دليلاً على أن الشيفرة تُترجم أو أن سلوك الطوابير والتزامن صحيح تنفيذياً.

### 48.6 الحالة والقيود المتبقية

- لم يتم تشغيل CMake configure أو Build أو CTest أو أي executable أو sanitizer.
- لم تُسجل اختبارات Semaphore في CMake بعد؛ ذلك ضمن RP-08.
- لم يُنفذ بعد تغيير typed POSIX semaphore داخل `miniaudio.h`؛ قيد تحديث الملف الكبير وخطوات الإصلاح المفتوحة موثقة في القسم 47.
- لا تزال مراجعة بقية عقود RP-01 وملكية الذاكرة وmemory ordering مطلوبة قبل إعلان إغلاق الحزمة.

الحالة: **عدادات Ambient وواجهات try* مطبقة وموثقة؛ الاختبارات مضافة ولم تُشغّل؛ RP-01 ما زالت مفتوحة.**


## 49. RP-01 — إخفاء Engine::Impl واستكمال عقد الواجهة العامة (D-09)

**تاريخ التنفيذ:** 2027-01-02  
**الفرع:** `comprehensive-code-review`  
**Commits المرتبطة:**
- Guard legacy audio compatibility macros: `0ec7ccfd2bd604f995ef7bd4546a24d1c2018949`
- Private implementation / nodiscard / PCM contract: `8746cc3b1fc50089ae7d0dbc5a2c9c3415b0b19f`
**الرابط:** https://github.com/mrkalthenroyman/Librarys-Sources-Code/commit/8746cc3b1fc50089ae7d0dbc5a2c9c3415b0b19f

### 49.1 إخفاء Implementation عن الواجهة العامة

- أزيل تصريح `Engine::Impl` من القسم العام في `audio.h` ونُقل إلى القسم الخاص من `Engine`.
- أضيف `detail::EngineTestAccess` كصديق محدود، ويعرّف في `audio_internal.h` alias داخلياً إلى النوع الخاص.
- أصبح تصريح factory الخاص بـ WASAPI، وتنفيذ WASAPI، واختبارات `audio_tests.cpp` تستخدم `EngineTestAccess::Impl` بدلاً من تسمية `Engine::Impl` مباشرة.
- بقي تعريف النوع وتنفيذ أعضائه في `audio_engine.cpp`، ولم يتغير عضو التخزين الفعلي للمحرك: ما زال `std::unique_ptr<Impl>`.

هذا تغيير في إمكانية الوصول والتغليف وليس إعادة تصميم لتخطيط كائن `Engine` أو تغييراً مقصوداً في حجم/موضع عضو pImpl.

### 49.2 تقوية إهمال النتائج

أضيفت `[[nodiscard]]` إلى:
- `SoundBuffer::create()`
- `Engine::initialize()`
- `Engine::collectGarbage()`
- جميع overloads الخاصة بـ `Engine::play2D()/play3D()`
- `Engine::registerLegacySound()`

وكانت `try*` و`updateVoice()` موسومة مسبقاً بـ `[[nodiscard]]`. عُدّل اختبار تشغيل 3D الذي كان يتجاهل المقبض ليستهلك النتيجة صراحةً.

### 49.3 توثيق PCM القديم واختبارات نوع المحرك

أضيف إلى `audio.h` توثيق للواجهات القديمة:
- `lengthBytes` يجب أن يكون موجباً وزوجياً.
- البيانات Signed 16-bit mono بمعدل المصدر الافتراضي 22050 Hz.
- `AddVoice*` ينسخ PCM أثناء الاستدعاء؛ يجب أن تبقى الذاكرة قابلة للقراءة حتى عودة الاستدعاء.
- `SetAmbient*` يحتفظ بنسخ PCM في cache يستخدم عنوان المصدر وعدد البايتات كهوية؛ يجب عدم تغيير البيانات أو إعادة استخدام العنوان لمقطع مختلف قبل مسح cache عبر `ShutdownAudioSystem()`.

أضيفت static assertions في `audio_tests.cpp` لتأكيد أن `Engine` غير قابل للنسخ أو النقل أو الإسناد بالنقل. ظلت اختبارات OwnerPool الكامل ومسار `RetiredScan` واستنفاد generation موجودة بعد هذا التعديل.

### 49.4 حماية macros التوافق القديمة

في Commit `0ec7ccfd2bd604f995ef7bd4546a24d1c2018949` أصبحت تعريفات `MAX_CHANNEL` و`MAX_RADIUS` و`MIN_RADIUS` في `audio.h` محاطة بـ `#ifndef`، بحيث لا تستبدل macros التي يعرّفها التطبيق مسبقاً.

أضيفت إلى `audio_tests.cpp` تعريفات مسبقة بقيم مختلفة ثم `static_assert` للتحقق من أن تضمين الترويسة لا يغيّرها.

### 49.5 مراجعة ساكنة بعد النشر

أُعيد جلب الملفات الأربعة من الفرع والتحقق من:
- عدم وجود تصريح عام لـ `Engine::Impl` في `audio.h`.
- وجود تعريف `EngineTestAccess` الصديق في internal header.
- عدم بقاء استعمال مباشر لـ `Engine::Impl` في `audio_wasapi.cpp` أو `audio_tests.cpp`.
- انتقال تصريحات factory وWASAPI إلى alias الداخلي.
- وجود `[[nodiscard]]` على واجهات النتائج والمقابض المحددة.
- بقاء اختبارات OwnerPool-full وgeneration-exhaustion، واختبار عدم تحريك `Engine`.
- وجود فحوص macros التي يعرّفها التطبيق قبل تضمين الترويسة.

هذه مراجعة مصدرية فقط؛ لم يُثبت بعد أن جميع وحدات C++ تترجم مع private nested type، ولم تُشغّل اختبارات أو أدوات بناء.

### 49.6 توضيح null-as-clear في الواجهة القديمة

صُححت صياغة القسم 48 لتفصل عقدين مختلفين:
- `trySetAmbient2D/3D(SoundBufferPtr{})` يرفض الطلب ويترك الصوت الحالي كما هو.
- overloads القديمة `void setAmbient2D/3D(const SoundBufferPtr&)` تحافظ على sentinel التاريخي: المالك الفارغ يعني طلب clear صريحاً.

لا ينطبق هذا الاستثناء على `SoundBufferView` غير الصالح أو على واجهات `trySet*`.

### 49.7 الحالة

- لم يتم CMake configure أو Build أو CTest أو تشغيل executable أو sanitizer.
- لم تتغير `miniaudio.h` أو `miniaudio.h.orig` في هذا الـCommit.
- تصحيح typed POSIX semaphore ما زال مفتوحاً بسبب تعذر تحديث الملف الكبير عبر واجهة GitHub الحالية.
- الحالة: **تغليف Impl وعقد nodiscard وحماية macros وتوثيق PCM مطبقة؛ المراجعة الساكنة الأولية تمت؛ RP-01 ما زالت مفتوحة وتحتاج مراجعة تكاملية واختبارات لاحقة.**


## 50. RP-01 — جعل AudioConfig target-aware وتوحيد الحدود الرقمية (D-06)

**تاريخ التنفيذ:** 2027-01-02  
**Commit المصدر:** `b86022ba490816bb1d9e2cda30b186da82d3dc3d`  
**الفرع:** `comprehensive-code-review`

### 50.1 default خاص بمنصة وهدف البناء

أضيف `kDefaultUseOsBackend` في `audio.h`:
- `true` فقط إذا كان البناء على Windows ولم يُعرّف `AUDIO_EXTERNAL_BACKEND`.
- `false` على الأنظمة الأخرى، وعلى Windows headless/external.

وأصبح:
`AudioConfig::useOsBackend = kDefaultUseOsBackend`.

يتفق ذلك مع CMake الحالي:
- `audio_engine` على Windows native لا يعرّف `AUDIO_EXTERNAL_BACKEND`، ولذلك يختار WASAPI افتراضياً.
- `audio_engine` على المنصات غير Windows يعرّف `AUDIO_EXTERNAL_BACKEND`.
- `audio_engine_headless` يعرّف `AUDIO_EXTERNAL_BACKEND` على كل المنصات، بما فيها Windows CI.

بذلك لم يعد إنشاء `AudioConfig{}` افتراضياً على Linux أو على headless يطلب backend يرفضه المحرك لاحقاً.

### 50.2 الحدود المسماة

أضيفت ثوابت API في `audio.h`:
- `kMinOutputSampleRate` و`kMaxOutputSampleRate`.
- `kMinConfiguredVoices` و`kMaxConfiguredVoices`، مع الاحتفاظ بـ `kMaxVoices` كعدد افتراضي.
- `kMaxAudioGain`.
- `kMinVoicePitch` و`kMaxVoicePitch`.
- `kLowPassBypassNyquistRatio`.

استُخدمت هذه الثوابت في `Engine::initialize()` وعمليات play/update وmaster/ambient gain وlow-pass bypass بدلاً من تكرار literals في `audio_engine.cpp`.

وُثقت حدود `AudioConfig` بجوار الحقول: مجال معدل الخرج، ومجال عدد الأصوات، واشتراط finite لـ masterVolume مع clamp إلى الحد المسموح.

### 50.3 الاختبارات المصدرية

أضيف `testAudioConfigTargetDefaultsAndLimits()` في `audio_tests.cpp` لتغطية:
- توافق `AudioConfig{}.useOsBackend` مع `kDefaultUseOsBackend` ومع platform/target compile definitions.
- القيم الافتراضية لمعدل الإخراج وعدد الأصوات.
- رفض معدل إخراج أقل من الحد الأدنى أو أكبر من الأعلى.
- رفض عدد أصوات دون الحد الأدنى أو فوق الحد الأعلى.
- رفض masterVolume غير finite.
- رفض قيم enum غير صالحة.
- قبول حدود معدل الإخراج الدنيا والعليا مع الحد الأدنى والأعلى المسموحين لعدد الأصوات على headless engine.

لم يُشغّل الاختبار ولم يُترجم.

### 50.4 مراجعة ساكنة

أُعيد جلب الملفات الثلاثة من الـCommit وتأكدنا من:
- أن الافتراضي يتحكم به `AUDIO_EXTERNAL_BACKEND` و`_WIN32`، لا قيمة ثابتة واحدة لكل الأنظمة.
- أن CMake الحالي ينشر `AUDIO_EXTERNAL_BACKEND` في الأهداف المقابلة.
- أن شروط validation وعمليات gain/pitch/low-pass تستخدم الحدود المسماة.
- إزالة literals المستهدفة من مواضع التنفيذ التي عولجت.

هذه مراجعة مصدرية؛ لم يتم بناء أي هدف لإثبات تعريفات compile-time أو سلوك المنصات تنفيذياً.

### 50.5 الحالة

- لم يتم CMake configure أو Build أو CTest أو executable أو sanitizer.
- لم تُغيّر حزم RP-02 إلى RP-08.
- ما زال typed POSIX semaphore في `miniaudio.h` غير مطبق، كما هو موثق في القسم 47.
- الحالة: **D-06 target defaults والحدود الرقمية مطبقة وموثقة؛ RP-01 ما زالت مفتوحة بسبب D-10 وبوابة المراجعة الساكنة التكاملية.**


## 51. RP-01 — استكمال D-06: توحيد كسب DSP وفصل معدل WASAPI الفعلي عن حد AudioConfig

**تاريخ التنفيذ:** 2027-01-02  
**الفرع:** `comprehensive-code-review`  
**Commit المصدر:** `2a54ac2a3e20bc7556b206054a06b2a3ea7beb9d`

### 51.1 توحيد حد الكسب

- استُبدل الحد الثابت `bounded(volume, 0, 4)` في `audio_dsp.cpp` بالثابت `kMaxAudioGain`.
- أصبح مسار spatial وnon-spatial يستخدم سقف الكسب نفسه الذي تستخدمه play/ambient/master في `audio_engine.cpp`.
- صحح تعليق `AudioConfig::masterVolume` ليذكر أن القيمة يجب أن تكون finite، وأنها تُقص إلى المجال الكامل `[0, kMaxAudioGain]`؛ وليس فقط أن القيم الأعلى من الحد تُقص.

### 51.2 التمييز بين المعدل المطلوب ومعدل endpoint

- أصبح تعليق `AudioConfig::outputSampleRate` يصف المجال `[kMinOutputSampleRate, kMaxOutputSampleRate]` بوصفه مجال المعدل المطلوب/offline.
- أضيف `detail::kMaxWasapiMixSampleRate = 384000` لتمثيل سقف صيغة الخرج التي يقبلها parser في WASAPI بصورة مستقلة عن حد الطلب العام `kMaxOutputSampleRate = 192000`.
- استعمل `parseFormat()` الآن `kMinOutputSampleRate` و`kMaxWasapiMixSampleRate` بدلاً من أرقام literals.
- يبقى WASAPI قادراً على اعتماد mix format الفعلي للـendpoint، ويحدث `EngineStats::outputSampleRate` عبر `setOutputSampleRate()` بعد بدء الـstream. لذلك قد تكون القيمة الفعلية أعلى من سقف المعدل الذي يطلبه المستخدم عبر إعداد offline/manual.

هذا الفصل مقصود: حد التهيئة الذي يختاره التطبيق ليس هو نفسه حد صيغة الجهاز التي يكتشفها backend native.

### 51.3 توسيع الاختبارات المصدرية

وُسّع `testAudioConfigTargetDefaultsAndLimits()` ليغطي:
- رفض `minRadius` عندما تكون NaN أو سالبة.
- رفض `fadeStartDistance` عندما تكون NaN أو سالبة.
- رفض `fadeRange` عندما تكون صفراً أو NaN.
- رفض `attenuationRef` عندما تكون صفراً أو سالبة أو لا نهائية.
- رفض `masterVolume` عندما تكون لا نهائية.
- قبول `masterVolume` finite فوق الحد مع قص القيمة الفعلية إلى `kMaxAudioGain`.
- قبول `masterVolume` finite سالبة مع قص القيمة الفعلية إلى الصفر.
- رفض طلب `useOsBackend=true` في البناء الذي لا يوفّر native backend.

**لم تُشغّل هذه الاختبارات ولم تُترجم.** هي إضافات مصدرية أُعدت لبوابة الاختبارات المتكاملة اللاحقة.

### 51.4 الملفات وبصماتها بعد النشر

| الملف | Blob SHA |
|---|---|
| `audio.h` | `996ab21a516230ff885ae52c9d694e999cb10ed2` |
| `audio_internal.h` | `0a9f13f98d95ce449d8bc7f41dc53428a224ade7` |
| `audio_dsp.cpp` | `3f808c0d3d5c70078e3dca413dba7c9e2a0ca377` |
| `audio_wasapi.cpp` | `398666c73f1133557522ba39a352ba68fa37fa6c` |
| `audio_tests.cpp` | `2a74d238a537669b34245832925d18f361b0943e` |

### 51.5 المراجعة الساكنة والحالة

أُعيد جلب الملفات الخمسة من الفرع وتأكدنا من:
- استخدام `kMaxAudioGain` في DSP بدلاً من الحد الرقمي المتكرر.
- استخدام سقف WASAPI المسمى داخل `parseFormat()`.
- بقاء الحد العام لمعدل `AudioConfig` منفصلاً عن معدل mix الفعلي للـendpoint.
- وجود حالات اختبار لمجالات الهندسة والكسب والقيم غير المنتهية وتوفر backend.

لم يتم CMake configure أو Build أو CTest أو تشغيل executable أو sanitizer. لم تتغير حزم RP-02 إلى RP-08 في هذا الـCommit.

الحالة: **اكتمل توحيد حدود D-06 على مستوى المصدر والاختبارات المعدة؛ RP-01 ما زالت مفتوحة بسبب D-10 ومراجعة الإغلاق الساكنة التكاملية.**


## 52. RP-01 — استكمال D-08، وقياس Impl، وتصحيح توافق MAX_* مع preprocessor

**تاريخ التنفيذ:** 2027-01-02  
**الفرع:** `comprehensive-code-review`

### 52.1 استكمال دلالة EngineStats (D-08)

**Commits المصدرية:**
- إضافة العدادات التجميعية: `6dc043bc9c3ae37377781679ae2325e32f60a053`
- تقوية حالات الاختبار regular/ambient/tails: `93ea07e767254542a29bfd1b74dbda89b05d9159`
- ضمان وجود tail حي عند الاختبار: `5cb931962fc741941dee2a1749e58d065946a699`

أضيف إلى `EngineStats`:
- `activeAmbientVoices`: مجموع ambient 2D و3D.
- `activeTotalVoices`: مجموع الأصوات العادية وambient.

مع الإبقاء على الحقول التفصيلية `activeAmbient2D` و`activeAmbient3D`، ومعنى `activeVoices` القديم: regular voices بما فيها tails، دون احتساب ambient slots.

تُحسب المجاميع في نهاية render block وتُنشر في ذرات `uint32_t`؛ ويقرأها `getStats()` كعدادات telemetry تقريبية متزامنة بشكل مستقل، ولا يدعي API أن جميع حقول EngineStats لقطة transactionally consistent واحدة.

### 52.2 استكمال اختبارات حالات EngineStats

وُسّع `testAmbientStatsSeparateFromRegularVoices()` ليغطي:
1. ambient-only: `activeVoices == 0`، وambient counts ومجموعها و`activeTotalVoices`.
2. regular-only ضمن `testEngineLifecycleAndPlayback()`: لا ambient، و`activeTotalVoices == activeVoices`.
3. mixed: regular + ambient، والتحقق من `activeTotalVoices == activeVoices + activeAmbientVoices`.
4. fading stolen tail: يشغل الاختبار الصوت الأول ويمنحه render block لرفع envelope قبل سرقته؛ ثم يتحقق من وجود regular main voice وtail حي مع ambient channels.
5. stop/fade ثم immediate stop: التحقق من بقاء علاقة المجموع صحيحة أثناء fade، ثم رجوع جميع العدادات إلى الصفر بعد الإيقاف الفوري.

لم تُشغّل هذه الاختبارات.

### 52.3 مقياس حجم Engine::Impl — CR-INTERNAL-0007

أضيف `testEngineImplFootprintMetric()` إلى `audio_tests.cpp`:
- يحسب `sizeof(EngineTestAccess::Impl)` عبر test-access الداخلي.
- يطبع الحجم بالبايت أثناء تشغيل الاختبار.
- لا يغير سعات commands أو updates أو owners، ولا يقللها قبل توفر قياسات واقعية.

هذه إضافة أداة قياس، وليست قياساً مكتملًا. لا توجد قيمة فعلية موثوقة حتى الآن لأن الاختبارات لم تُترجم أو تُشغّل على أي ABI. يجب جمع النتائج لاحقاً على Windows x64 و32-bit وARM المستهدف، ثم اتخاذ قرار مستقل حول عدد مثيلات المحرك والضغط على الذاكرة. لا نستخدم حجم ABI واحداً لاستنتاج الأحجام على بقية المنصات.

### 52.4 تصحيح MAX_CHANNEL ليكون preprocessor-safe — استكمال D-09

**Commit:** `29199e1d2e365eb93b1317e19388a6a2af1c7932`

- بقيت الماكروز `MAX_CHANNEL` و`MAX_RADIUS` و`MIN_RADIUS` محمية بـ `#ifndef`.
- تغير default `MAX_CHANNEL` من تعبير C++ `static_cast<int>(audio::kMaxVoices)` إلى integer literal `64`.
- أصبح default macro قابلاً للاستخدام في `#if`، كما يطلب D-09، مع الإبقاء على قيمة التوافق الافتراضية الحالية.
- أضيفت شروط `#if` في اختبار المستهلك للتأكد من أن القيم التي عرّفها التطبيق مسبقاً لا تستبدلها `audio.h`، وأنها قابلة للاستخدام في preprocessor expressions.
- بقي `MAX_RADIUS=6000` و`MIN_RADIUS=512` كقيم integer literals وحواجزها موجودة.

### 52.5 بصمات الملفات بعد آخر دفعة

| الملف | Blob SHA |
|---|---|
| `audio.h` | `38f6623f83d2374fc1855191906034a5c1bd6399` |
| `audio_internal.h` | `9e9b9b5fbefeeac2459b9bfce9ced4e6a9501c17` |
| `audio_engine.cpp` | `c22174611b7d54119adf25266de8019350970a7d` |
| `audio_tests.cpp` | `87ef076d78a7d54dde256dd9c78dd067cf6c5e17` |

### 52.6 الحالة

- أُكمل تنفيذ D-08 وفق العقد الأصلي مع الحفاظ على توافق `activeVoices`.
- أضيف مقياس `sizeof(Engine::Impl)`، لكن القياسات متعددة الـABI ما زالت pending إلى حين بوابة الاختبارات.
- أُصلح default `MAX_CHANNEL` ليكون literal صحيحاً للـpreprocessor.
- لم يتم Build أو CTest أو تشغيل أي executable أو sanitizer.
- ما زال D-10 الخاص بتخزين POSIX semaphore في `MyProject/miniaudio.h` غير مطبق؛ لم تتغير بصمة الملف الكبيرة.
- الحالة: **D-08 ووسيلة قياس CR-INTERNAL-0007 وتصحيح preprocessor ضمن D-09 مطبقة مصدرّياً؛ RP-01 لا تزال مفتوحة بسبب D-10 والمراجعة الساكنة التكاملية النهائية.**




## 53. RP-01 — استكمال إحصاءات الصوت والتوافق القديم وقياس حجم Impl

**تاريخ التنفيذ:** 2027-01-02  
**الفرع:** `comprehensive-code-review`  
**Commits المصدرية المرتبطة:**
- `6dc043bc9c3ae37377781679ae2325e32f60a053` — aggregate Ambient stats وImpl footprint metric.
- `29199e1d2e365eb93b1317e19388a6a2af1c7932` — جعل default `MAX_CHANNEL` صالحاً للـpreprocessor.
- `93ea07e767254542a29bfd1b74dbda89b05d9159` — تغطية regular/ambient/tails في الاختبارات.
- `5cb931962fc741941dee2a1749e58d065946a699` — ضمان وجود tail حي قبل قياسه.
- `be744c9780467f640301ad5d7b9e5e978ff56af3` — فحص عرض `short` وتوثيق خرج PCM.
- `6b4cb1e2d9d7f8d2d4afe74950822a8964a4fe62` — توضيح عقد إحصاءات النشاط وتنظيف include مكرر.

### 53.1 استكمال عقد EngineStats

أضيف إلى `EngineStats`:
- `activeAmbientVoices`: مجموع ambient 2D و3D.
- `activeTotalVoices`: مجموع الأصوات العادية وذيولها مع ambient slots.
- بقيت `activeAmbient2D` و`activeAmbient3D` متاحة كلٌّ على حدة.
- بقي `activeVoices` يعني الأصوات العادية وذيولها، دون Ambient.

أضيفت ملاحظة API بأن الإحصاءات telemetry snapshot تقريبي؛ العدادات المستقلة تُقرأ بعد تحديثات render وقد تمثل نقاطاً متجاورة من الإطارات. وتُحسب خانات النشاط بعد render block، وتشمل الخانات التي ما زالت في مرحلة fade-out حتى تصبح inactive فعلياً.

### 53.2 تغطية حالات الإحصاءات

وسّع `testAmbientStatsSeparateFromRegularVoices()` لتغطي:
- Ambient-only مع بقاء `activeVoices == 0` والتحقق من ambient combined/total.
- Mixed regular + ambient والتحقق من الجمع.
- Regular-only في اختبار دورة المحرك.
- Stolen voice tail بعد منح الصوت الأول render block لرفع envelope قبل نقله إلى tail.
- استمرار اتساق العدادات أثناء stop/fade، ثم رجوع العدادات كلها إلى الصفر بعد immediate stop.

أضيفت خطوة إعداد صريحة لإنشاء tail حي قبل فحصه، لتجنب اختبار tail افتراضي لم يحصل على envelope فعلي.

### 53.3 مقياس ذاكرة Engine::Impl

أضيف `testEngineImplFootprintMetric()`:
- يستخدم `sizeof(EngineTestAccess::Impl)`.
- يطبع الحجم بالبايت أثناء الاختبار.
- لا يغيّر سعات queues أو pools ولا يخفضها دون قياس.
- القيمة الفعلية لا تزال غير معروفة لأن الاختبارات لم تُترجم أو تُشغّل. يجب قياسها لاحقاً على x64 و32-bit وARM المستهدف، وعدم تعميم ABI واحد على البقية.

هذا المقياس أداة تشخيص لا اختبار صحة وظيفية.

### 53.4 توافق MAX_CHANNEL وshort في الواجهات القديمة

- أصبح default `MAX_CHANNEL` macro رقماً صحيحاً للـpreprocessor (`64`) بدلاً من التعبير `static_cast<int>(audio::kMaxVoices)` الذي لا يصلح داخل `#if`.
- ظلت الماكروز محمية بـ `#ifndef`، واختبارات المستهلك تتحقق من عدم استبدال قيم يعرّفها التطبيق قبل تضمين الترويسة.
- أضيف `static_assert(sizeof(short) == sizeof(std::int16_t))` لأن واجهات PCM القديمة تستقبل `short*` ثم تعيد تفسير العينات على أنها `int16_t`.
- وُثق أن `Audio_RenderFrames` ينتج PCM signed 16-bit stereo interleaved.

### 53.5 مراجعة سريعة للنتيجة

تمت إعادة قراءة `audio.h` و`audio_tests.cpp` و`audio_engine.cpp` و`audio_internal.h` من الفرع، وتأكدنا من:
- وجود حقلي Ambient aggregate وtotal في `EngineStats`.
- جمعهما من العدادات 32-bit في نهاية render block وإعادتهما عبر `getStats()`.
- بقاء اختبار Ambient-only والـmixed والـregular-only والـfading-tail.
- وجود اختبار footprint من دون تغيير السعات الثابتة.
- وجود فحص عرض `short` وتوثيق PCM16 stereo interleaved.
- إزالة تكرار `#include <cstdio>` من `audio_tests.cpp`.

### 53.6 الحالة

- لم يتم تشغيل CMake configure أو Build أو CTest أو أي executable أو sanitizer.
- لا توجد نتائج footprint فعلية متعددة الـABI حتى الآن.
- لم تتغير `miniaudio.h` أو `miniaudio.h.orig`.
- D-10 الخاص بالـtyped POSIX semaphore ما زال غير مطبق؛ عائق نقل الملف الكبير موثق في القسم 47.
- الحالة: **D-08 ووسيلة قياس Impl وتوافق MAX_CHANNEL/short وعدادات النشاط مكتملة مصدرّياً؛ RP-01 لا تزال مفتوحة بسبب D-10 والمراجعة الساكنة التكاملية النهائية.**

### 53.7 بصمات الملفات الحالية

| الملف | Blob SHA |
|---|---|
| `audio.h` | `be3b2e42b787b5345b4dd1c7f8967cfbedb76c05` |
| `audio_internal.h` | `9e9b9b5fbefeeac2459b9bfce9ced4e6a9501c17` |
| `audio_engine.cpp` | `c22174611b7d54119adf25266de8019350970a7d` |
| `audio_tests.cpp` | `fb57538a5f29560908a05a588ac951ea9401aca6` |


## 54. RP-01 — توحيد رفض مدخلات Ambient قبل نسخ PCM

**Commit:** `1e02031676488f840ea774ff2dc62c6d68c23885`

- أصبحت `trySetAmbient2D(const SoundBufferView&, float)` ترفض `volume` غير finite قبل استدعاء `resolve()`.
- أصبحت `trySetAmbient3D(const SoundBufferView&, const Vec3&, float)` تتحقق من PCM والموضع والكسب قبل `resolve()`.
- يمنع هذا إنشاء نسخة PCM مؤقتة غير لازمة عندما يكون الكسب NaN أو Infinity، ثم رفض الطلب في `Engine::Impl::ambient()`.
- بقيت واجهات `SoundBufferPtr` محمية أيضاً؛ حيث يرفض `Engine::Impl::ambient()` الكسب غير finite قبل قبول command.
- توسع `testInvalidAmbientDoesNotClearExistingVoice()` ليغطي NaN وInfinity في كسب view 2D و3D، ويتحقق من بقاء قناتي Ambient النشطتين كما هما بعد رفض الطلبات.

هذا استكمال لـD-07 وعقد الرفض الموحد: invalid input يعني false ولا يعني clear، والـclear يظل عبر واجهات clear الصريحة أو null sentinel الخاص بالـlegacy void overloads.

**الحالة:** التعديل والاختبارات المصدرية مطبقة؛ لم تُشغّل.



## 55. RP-01 — توثيق single-render-consumer ومراجعة اعتماديات الخيط

**Commit المصدر:** `f0063da644864b91eee7dbed3e9ff7560f166207`

أضيف توثيق صريح بجوار واجهات `renderFramesFloat/Int16`:
- هذه واجهات manual/offline ولا تستخدم إلا عندما يكون `AudioConfig::useOsBackend == false`.
- لا يجوز وجود أكثر من render caller واحد في الوقت نفسه.
- لا يجوز تشغيل render اليدوي بالتزامن مع renderer الأصلي لـWASAPI.
- سبب العقد أن command drain وowner-retirement SPSC وwriter الخاص بـ`FrameCounter` تعتمد single render consumer.

كما أضيف تعليق بجوار `AudioConfig::useOsBackend` يوضح أن backend الأصلي يصبح مالك render consumer عندما تكون القيمة true.

### 55.1 مراجعة CMake المرتبطة بالاختبارات

تمت قراءة `CMakeLists.txt` ساكناً:
- يكتشف المشروع `Threads` عبر `find_package(Threads REQUIRED)`.
- يربط `audio_engine_headless` مع `Threads::Threads` كاعتماد PUBLIC؛ لذلك يرث `audio_tests` الربط الذي تحتاجه اختبارات `std::thread`.
- يعرّف `audio_engine_headless` وهدف الاختبارات `AUDIO_EXTERNAL_BACKEND` بما يطابق default headless.
- ملفا `miniaudio_semaphore_tests.c/.cpp` موجودان في المستودع، لكنهما غير مسجلين في CMake بعد؛ تسجيلهما يظل ضمن RP-08، ولا تعد هذه الدفعة إغلاقاً له.

هذه مراجعة ساكنة لإعدادات المشروع فقط؛ لم يتم CMake configure أو Build أو linker invocation.

### 55.2 الحالة

- عقد single-render-consumer أصبح موثقاً في الواجهة العامة، ولا أضيف قفل render قد يغير خصائص RT.
- اعتماد `Threads::Threads` للاختبارات مؤكد في CMake.
- لا تزال قياسات `sizeof(Engine::Impl)` متعددة الـABI تنتظر تشغيل matrix الاختبارات بعد إغلاق الإصلاحات.
- typed POSIX semaphore داخل `miniaudio.h` ما زال غير مطبق.
- الحالة: **عقد render والتبعيات موثقة؛ RP-01 ما زالت مفتوحة بسبب D-10 والمراجعة الساكنة النهائية.**




## 56. RP-01 — أداة تطبيق محلية محروسة لإصلاح POSIX Semaphore (D-10)

**تاريخ الإضافة:** 2027-01-02  
**الفرع:** `comprehensive-code-review`  
**Commit الأداة:** `2b903906ba12db0fc47c493fd754f6fc688f475c`  
**الملف:** `MyProject/tools/apply_rp01_posix_semaphore_fix.py`  
**Blob SHA:** `07f23a448a890ffc92c7bee0f3c0330849de126a`

### 56.1 سبب الأداة

تعذر إرسال تحديث كامل لـ `MyProject/miniaudio.h` عبر واجهة GitHub المتاحة، بسبب حجم الملف (4,251,778 بايت؛ 99,554 سطراً) وأخطاء نقل HTTP/2 المتكررة. لم تنجح المحاولات في إنشاء Commit للملف، ولم تتغير بصمته.

بدلاً من الادعاء بأن D-10 طُبق، أضيفت أداة محلية تحضّر التعديل على نسخة المستودع المحلية نفسها، مع حواجز تمنع تطبيق patch على نسخة أخرى أو على نص لم تعد مواضعه مطابقة.

### 56.2 الحماية التي تنفذها الأداة

- تتحقق من Git blob SHA الأصلي: `28fb95cfcbb529a30fa4a5c77b3f9dfbe031ef47`.
- تشترط ظهور كل كتلة استبدال مرة واحدة بالضبط؛ أي اختلاف أو تكرار يوقف العملية قبل الكتابة.
- تملك خيار `--dry-run` للتحقق من البصمة وجميع مواضع patch دون تعديل الملف.
- تنشئ المحتوى المعدل كاملاً في الذاكرة، ثم تكتب ملفاً مؤقتاً وتستبدل الهدف ذرياً بعد نجاح كل التحققات.
- تضع كشف native semaphore وتضمين `<semaphore.h>` و`<errno.h>` و`<new>` قبل أول `extern "C"`.
- تضيف typed union للعضو `sem_t native` والعضو `ma_pthread_mutex_t mutex`، مع فحوص الحجم والمحاذاة وتطابق public layout.
- تستبدل casts الخاصة بـ `sem_init/destroy/wait/post` باستعمال `lock.native` مباشرةً، وتبدأ عمر عضو الاتحاد في C++ عبر placement new.
- تضيف رفض `initialValue < 0` في مسار POSIX native/fallback وWin32 والواجهة العامة قبل التحويل أو تعديل مساحة التخزين.

### 56.3 طريقة الاستخدام المحلي

من جذر المستودع:

```sh
python MyProject/tools/apply_rp01_posix_semaphore_fix.py --dry-run
python MyProject/tools/apply_rp01_posix_semaphore_fix.py
```

يجب أن يعرض الأمر الأول `DRY-RUN PASS` قبل تشغيل الأمر الثاني. بعد التطبيق، يجب مراجعة `git diff -- MyProject/miniaudio.h` والتأكد من أن التغيير اقتصر على D-10، ثم إرجاع Blob SHA الجديد حتى نتحقق من النتيجة ونوثقها ونواصل على النسخة نفسها.

### 56.4 الحالة الفعلية

- أداة التطبيق أضيفت إلى الفرع وأُعيد جلبها للتحقق من محتواها وبصمتها.
- لم أشغّل الأداة على نسخة محلية من المستودع في هذه الجلسة؛ لا يوجد مسار محلي مُثبت لملف GitHub في بيئة التنفيذ الحالية.
- لم يتغير `MyProject/miniaudio.h`، وما زال Blob SHA هو `28fb95cfcbb529a30fa4a5c77b3f9dfbe031ef47`.
- لم يُنفذ Build أو CTest أو أي executable.
- لذلك **D-10 لا يُعد مطبقاً بعد**؛ الذي اكتمل هو توفير أداة محلية محروسة لتطبيقه والتحقق منه، بانتظار تشغيلها على نسخة العمل المحلية ومراجعة diff الناتج.

الحالة: **مسار تطبيق D-10 أصبح جاهزاً، لكن RP-01 ما زالت مفتوحة إلى أن يتغير ملف miniaudio فعلياً وتُستكمل المراجعة الساكنة التكاملية.**


## 57. RP-01 — التحقق المسبق لـplay/ambient View قبل نسخ PCM

**تاريخ التنفيذ:** 2027-01-02  
**الفرع:** `comprehensive-code-review`

### 57.1 توحيد قواعد قبول play

**Commit:** `b7295bde7288d1bcb2bb6a23e66fb597fc8372e0`

أضيف `validPlayParameters()` لتكون قاعدة القبول المشتركة بين overloads المعتمدة على `SoundBufferView` و`SoundBufferPtr`:
- volume وpitch يجب أن يكونا finite.
- pitch ضمن `[kMinVoicePitch, kMaxVoicePitch]`.
- volume <= 0 يرفض للصوت غير المتكرر، بينما يسمح للصوت loop الصامت وفق العقد القديم.
- `Engine::Impl::play()` نفسه يستخدم helper ذاته حتى لا تتباين شروط القبول بين overloads.

أصبحت `play2D/3D(SoundBufferView)` تتحقق قبل `resolve()` من:
- أن المحرك مهيأ.
- صلاحية `SoundBufferView`.
- finite/range لقيم volume وpitch.
- finite للموضع في 3D.

وبذلك لا تنشئ نسخة PCM لطلب تشغيل سيُرفض لاحقاً بسبب معلمات غير صالحة أو محرك غير مهيأ. وتظل `submit()` هي الحارس النهائي ضد تغير lifecycle/queue state بعد الفحص الأولي.

أضيف `testPlayViewRejectsInvalidRequestBeforeAcceptance()` ليغطي view غير صالح، NaN وInfinity، volume الصفر للصوت غير loop، pitch غير صالح، الموضع غير finite، رفض التشغيل قبل initialize، مع التحقق من استمرار قبول loop ذي volume صفر وإمكانية إيقافه.

### 57.2 رفض Ambient View قبل النسخ عندما يكون المحرك غير مهيأ

**Commit:** `d228e9e03c4784b1ddd78e685394a33fc90ed1f7`

أضيف فحص `initialized.load(std::memory_order_acquire)` في بداية:
- `trySetAmbient2D(const SoundBufferView&, float)`
- `trySetAmbient3D(const SoundBufferView&, const Vec3&, float)`

ثم تلي ذلك فحوص view/position/volume، ثم `resolve()`. لا ينسخ PCM قبل التأكد من أن الطلب يمكن تقديمه إلى محرك مهيأ؛ ويبقى `submit()` مسؤولاً عن التحقق النهائي إذا تغيرت الحالة بعد الفحص.

أضيفت إلى `testInvalidAmbientDoesNotClearExistingVoice()` حالات استدعاء واجهتي Ambient View على محرك غير مهيأ، والتحقق من رفضها وعدم تغيير إحصاءات Ambient.

### 57.3 فحص مسارات retirement وatomic/error callsites

تم تتبع كل مواضع `retire()` و`collect()` و`submit()` في `audio_engine.cpp` و`audio_internal.h`:
- retirement يأتي من معالجة الأوامر والمزج/إعادة تعيين Voice، أو من `shutdown()` بعد إيقاف الـbackend.
- لم يظهر استدعاء لـ `retire()` من `submit()`; عند رفض الطلب يبقى `shared_ptr` المحلي بملكية خيط التحكم ويُدمر هناك.
- `collect()` هو المستهلك الوحيد لحلقة التقاعد؛ يأخذ `collectMutex` ثم `commandMutex`، ويحرك المالكين إلى batch ثم يدمرهم بعد تحرير `commandMutex`.
- انتقال producer من render thread إلى shutdown thread مشروط بإيقاف/انضمام backend أولاً، وبالتزامن الخارجي لعمليات lifecycle مع الاستدعاءات الأخرى.
- الحقول الذرية داخل `Engine::Impl` كلها `atomic<uint32_t>`; الذرة 64-bit الوحيدة داخل `audio_engine.cpp` هي عداد إنشاء EngineCookie، المستخدم في constructor/control path فقط.
- `BackendErrorState` يستخدم `atomic_flag`، ولم يظهر callsite مباشر من `mix()` أو `mixVoice()`; استدعاءات التسجيل في WASAPI تقع في مسارات الحالة/الخطأ خارج جسم المزج.

هذا فحص ساكن للمواقع والعلاقات، وليس إثباتاً تنفيذياً لـSPSC أو memory ordering. كما يجب أن يبقى عقد single-render-consumer وتسلسل lifecycle سارياً.

### 57.4 الملفات وبصماتها

| الملف | Blob SHA |
|---|---|
| `audio_engine.cpp` | `7e5a13fceaa17611548efff72cfafbd08848e3b2` |
| `audio_tests.cpp` | `a8378c119eaba5f087b0e48ab57104a89c277c1f` |
| `audio_internal.h` | `9e9b9b5fbefeeac2459b9bfce9ced4e6a9501c17` |

### 57.5 الحالة

- دفعتا التحقق المسبق لـplay/ambient مطبقتان ومضافت لهما اختبارات مصدرية.
- لم تُشغّل الاختبارات ولم يتم Build/CTest أو sanitizer.
- لا تزال قياسات `sizeof(Engine::Impl)` على ABIs متعددة تنتظر بوابة الاختبارات.
- لم يتغير `miniaudio.h`؛ بقي D-10 بحاجة إلى تطبيق الأداة المحلية المحروسة على نسخة عمل محلية ومراجعة diff.
- الحالة: **تحقق View قبل نسخ PCM وفحص callsites الأولي لـSPSC/atomics مكتملان؛ RP-01 ما زالت مفتوحة بسبب تطبيق D-10 والمراجعة الساكنة التكاملية النهائية.**


## 58. RP-01 — توسيع اختبارات سباقات Handle وSPSC وتشبع dropped counter

**Commit:** `c58c8bbdd36cd305aa11e24f21377332b95282e4` و`18449cc2745b9e800164d503934974a14717b1ea`  
**الملف:** `audio_tests.cpp`  
**Blob SHA بعد الدفعة:** `db9f98fc5fe25890a5255ee9ec515e57ff9f0779`

### 58.1 سباق إيقاف المقبض مع تحريره

أضيف `testHandleStopReleaseRace()`:
- ينشئ HandleToken واحداً.
- يشغل خيطاً يكرر `requestStop(token, immediate)` مع التبديل بين graceful وimmediate.
- يشغل خيطاً آخر يكرر `releaseHandle(token)`.
- يتحقق من أن الحالة النهائية Free، وأن المقبض القديم لا يقبل stop بعد التحرير، وأن كل استدعاءات stop صُنفت accepted/rejected دون فقد عداد.

هذا اختبار CAS/state-transition متزامن استعداداً لتشغيل TSAN، وليس نتيجة تنفيذية حالية.

### 58.2 اختبار SPSC retirement/collection المتزامن

أضيف `testOwnerPoolConcurrentSpscRetireCollect()`:
- يملأ جميع خانات OwnerPool تحت `commandMutex` ويحفظ الرموز.
- ينتج خيط واحد عمليات `retire()` على جميع الرموز.
- يستهلك خيط واحد عمليات `collect()` حتى يكتمل المنتج ويصبح `pendingReclaims == 0`.
- يتحقق من استرداد كامل الخانات وعدم بقاء pending tokens.

هذا الاختبار يترجم عقد producer/consumer الوحيد إلى حمل متزامن، مع بقاء اختبار سابق منفصل يغطي الامتلاء ومسار `RetiredScan`.

### 58.3 اختبار ترقية StopRequested إلى ImmediateStop

عُدّل `testHandleGenerationReuse()` ليختبر التسلسل:
`Live → StopRequested → ImmediateStop → Free`.

وهذا يختبر مباشرةً أن طلب immediate يستطيع ترقية graceful stop، وأن الحالة لا تتراجع إلى حالة أضعف.

### 58.4 اختبار تشبع dropped counter عبر command queue

أضيف `testDroppedCommandCounterSaturates()`:
- يملأ command queue حتى `kCommands`.
- يضع عداد `dropped` عند `UINT32_MAX - 1`.
- يحاول إدخال أمر عادي في queue ممتلئ، ويتحقق من بلوغ العداد `UINT32_MAX`.
- يكرر الرفض ويتحقق من عدم الالتفاف.

وبذلك لا يقتصر اختبار التشبع على helper العامة؛ بل يمر عبر مسار رفض command الفعلي.

### 58.5 الحالة

- الاختبارات المصدرية مضافة ومسجلة في نقطة تشغيل الاختبارات.
- لم تُشغّل ولم يُجر Build أو CTest أو TSAN.
- لا تتغير سعات OwnerPool أو command queue.
- ما زال D-10 الخاص بـtyped POSIX semaphore يعتمد على تشغيل أداة التطبيق المحلية المحروسة على نسخة المستودع المحلية، ثم مراجعة diff وبصمة الملف.
- الحالة: **تم توسيع تغطية RP-01 لحالات handle race وSPSC producer/consumer وStop upgrade وdropped saturation؛ RP-01 ما زالت مفتوحة حتى تطبيق D-10 وإتمام المراجعة الساكنة التكاملية.**


## 59. RP-01 — تقوية شرط توافق نوع Legacy PCM مع int16_t

**Commit:** `bf08695342471c0cccbd20bde02756d24abe1020`  
**الملف:** `MyProject/audio.h`  
**Blob SHA:** `396d87def23cca03b5d6342aef31edfe67a8c131`

كانت الحماية السابقة تكتفي بـ:
`sizeof(short) == sizeof(std::int16_t)`.

لكن واجهات Legacy PCM تعيد تفسير `short*` إلى `std::int16_t*` في `legacyView()`، كما تعيد تفسير خرج `Audio_RenderFrames` بالطريقة نفسها. تساوي الحجم وحده لا يثبت تطابق النوع الفعلي الذي يعتمد عليه هذا التحويل.

لذلك:
- أضيف `<type_traits>` إلى `audio.h`.
- أصبح الشرط compile-time يجمع بين تساوي الحجم و`std::is_same<short, std::int16_t>::value`.
- وُضح بجوار عقد Legacy PCM أن المطابقة النوعية، لا الحجم وحده، مطلوبة للواجهات القديمة.

هذا لا يغير واجهات الدوال أو أحجام الوسائط؛ بل يجعل افتراض الـABI الذي تحتاجه التحويلات صريحاً. إذا فشل على منصة ما، يجب تنفيذ تحويل PCM صريح عبر نسخة/‏`memcpy` بدلاً من إسكات assertion.

لم يتم Build أو compile-only check لهذا الشرط؛ التغيير مصدرّي ومضاف إلى بوابة التحقق اللاحقة.

الحالة: **شرط نوع Legacy PCM أصبح مثبتاً وقت الترجمة؛ RP-01 لا تزال مفتوحة بسبب D-10 والمراجعة الساكنة التكاملية النهائية.**




## 60. RP-01 — فرض single-render-consumer في واجهات المزج اليدوي

**تاريخ التنفيذ:** 2027-01-02  
**الفرع:** `comprehensive-code-review`  
**Commit المصدر:** `53152d80699795d0109b6ebc44f53fe9a758a829`

### 60.1 المشكلة التي عالجها التغيير

كان عقد `audio.h` يطلب:
- عدم استدعاء `renderFramesFloat/Int16` عند استخدام native OS backend.
- عدم وجود أكثر من render consumer واحد لأن command drain وطابور تقاعد OwnerPool يعتمدان على مستهلك واحد.

لكن الواجهتين العامتين كانتا تستدعيان `Impl::mix()` مباشرة، دون فرض الشرط برمجياً. وكان ذلك يسمح باستدعاء يدوي غير صحيح مع WASAPI، أو باستدعاءين يدويين متداخلين من خيطين مختلفين، ما قد يسبب وصولاً متزامناً إلى voice arrays والـcommand drain وطابور retirement.

### 60.2 التنفيذ

أضيفت `detail::ManualRenderLease`:
- تستخدم `atomic_flag.test_and_set(memory_order_acquire)` لمحاولة أخذ lease واحدة دون انتظار أو spin.
- تعيد `acquired() == false` فوراً إذا كان مستهلك آخر يملك lease.
- يحرر destructor العلم باستخدام `memory_order_release` عند خروج الاستدعاء.
- لا تنفذ أي تخصيص أو قفل mutex أو انتظار.

أضيف داخل `Engine::Impl` علم واحد مشترك `manualRenderInProgress`، وتستخدمه دالتا:
- `renderFramesFloat()`
- `renderFramesInt16()`

قبل المزج تتحقق كل دالة من صحة المخرج والحجم ومن أن `config.useOsBackend == false`، ثم تحاول أخذ lease. إذا كان native backend مفعلاً أو تعذر أخذ lease، تعود الدالة فوراً دون لمس buffer الإخراج. ويظل lease محجوزاً طوال تحويل PCM16 بالكامل، بما في ذلك كل دفعات scratch الداخلية، لا لكل chunk منفرداً.

### 60.3 الاختبار المصدرّي

أضيف `testManualRenderLeaseRejectsOverlappingConsumers()` إلى `audio_tests.cpp`:
- أول lease تحصل على العلم.
- lease ثانية وثالثة أثناء امتلاكه ترفضان فوراً.
- بعد خروج المالك الأول، تنجح lease جديدة.

هذا الاختبار يتحقق من primitive التزامن نفسها. كما أُعيد جلب مصدر الاختبارات للتأكد من بقاء اختبارات `testHandleStopReleaseRace()` و`testOwnerPoolConcurrentSpscRetireCollect()` السابقة.

### 60.4 مراجعة ساكنة بعد النشر

أُعيد جلب الملفات الأربعة من الفرع وتأكدنا من:
- وجود helper وعضو العلم الواحد في `Engine::Impl`.
- استخدام lease نفسها داخل كل من float وPCM16 render entrypoints.
- رفض الاستدعاء عندما `useOsBackend` صحيح.
- رفض الاستدعاء المتداخل دون انتظار.
- عدم كتابة أي بيانات إلى output buffer في مسار الرفض.
- وجود تعليق API يصف الرفض وعدم تغيير المخرج.
- تسجيل اختبار lease في `main()` مع بقاء اختبارات OwnerPool وHandle race.
- بقاء تغيير `SoundBufferView::valid()` الأخير الذي يضيف `std::vector<int16_t>::max_size()` مع اختباره.

هذه مراجعة مصدرية؛ لم يتم compile أو تشغيل الاختبار، ولا تثبت وحدها سلوك كل backend فعلياً. يجب اختبار native-backend rejection وتداخل المستهلكين لاحقاً ضمن بوابة الاختبارات المتكاملة.

### 60.5 الملفات وبصماتها

| الملف | Blob SHA |
|---|---|
| `audio.h` | `5ce996135a1c7c4f6a576095b0c19599e0b60f9f` |
| `audio_internal.h` | `23a80f78f451dab3842f83a82c3a87085dc964f1` |
| `audio_engine.cpp` | `994dc4020fc6a885df863ae4c94ae799cf7cb9ff` |
| `audio_tests.cpp` | `3de4a09c4193865a8f1c534bf66fd1b3d0a4dd2f` |

### 60.6 الحالة

- لم يتم CMake configure أو Build أو CTest أو تشغيل executable أو sanitizer.
- لم تتغير `miniaudio.h` أو `miniaudio.h.orig`.
- D-10 ما زال يعتمد على تشغيل أداة التطبيق المحلية المحروسة الموثقة في القسم 56 على نسخة المستودع المحلية، ثم مراجعة diff وبصمة الملف.
- الحالة: **single-render-consumer أصبح مفروضاً في واجهات المزج اليدوي؛ RP-01 ما زالت مفتوحة بسبب D-10 والمراجعة الساكنة التكاملية النهائية.**




## 61. RP-01 / RP-08 — جعل اختبارات Semaphore لا تعلق عند فشل release

**Commit:** `dba059f43ff3e6d52c74f227b90c86f5180680cd`  
**الملفات:**
- `MyProject/miniaudio_semaphore_tests.c`
- `MyProject/miniaudio_semaphore_tests.cpp`

### 61.1 المشكلة

كان اختبار semaphore ذي القيمة الابتدائية صفر يستدعي عمليتي `release` ثم عمليتي `wait` بصورة غير مشروطة. إذا فشل أحد عمليتي release، فقد يستهلك wait أول الإشارة الوحيدة ثم يبقى wait الثاني محجوباً بلا حد. وكان اختبار C++ يتبع النمط نفسه لعملية release واحدة ثم wait مباشرة.

هذا يجعل فشل العملية التي نريد قياسها يتحول إلى تعليق في test runner، بدلاً من ظهور failure قابل للتشخيص.

### 61.2 المعالجة

- في اختبار C، تُحفظ نتيجتا release في متغيرين مستقلين، ويُنفذ زوج wait فقط إذا نجحت عمليتا release معاً.
- في اختبار C++، لا ينفذ wait إلا إذا نجحت release السابقة.
- يظل `ma_semaphore_uninit()` يُستدعى بعد نجاح init، حتى عندما يفشل release؛ ولا يُستدعى بعد فشل init.
- لم نستخدم timeout مصطنعاً أو نغيّر دلالة API؛ فقط منعنا الانتقال إلى blocking wait إذا لم تكن الإشارة المقابلة قد سُجلت بنجاح.

### 61.3 التحقق والحالة

أُعيد جلب الملفين من الفرع بعد النشر، وتأكدنا من وجود guards حول عمليات wait ومن بقاء uninit في مسارات init الناجحة.

لم تُشغّل الاختبارات، ولم يتم بناء C أو C++، ولم يتم CMake configure أو CTest. هذا تصحيح لسلامة test harness وليس نتيجة تحقق تنفيذية من native أو fallback semaphore.

الحالة: **أصبحت اختبارات semaphore مقاومة لتعليق ناتج عن فشل release؛ لا يزال D-10 غير مطبق داخل miniaudio.h، ولا تزال اختبارات semaphore غير مسجلة في CMake حتى حزمة RP-08.**
