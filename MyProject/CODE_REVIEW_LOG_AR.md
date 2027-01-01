# سجل المراجعة الشاملة للكود — MyProject

> **حالة السجل:** جرد أولي مكتمل، والمراجعة الفنية لم تبدأ بعد. لا توجد أي علامة فحص 100% حتى الآن.

## 1. هدف السجل وقاعدة الاكتمال

هذا السجل هو مرجع تتبع شامل لكل ملف ظهر داخل `MyProject/` في لقطتي المستودع المحددتين أدناه. الغرض منه منع فقدان أي ملف أثناء التدقيق، وتحديد ما تم فحصه وما يجري فحصه وما لم يبدأ فحصه.

لا توضع علامة **مفحوص 100%** إلا بعد استيفاء كل ما ينطبق على نوع الملف: قراءة المحتوى كاملاً؛ فحصه من البداية إلى النهاية؛ ربطه بالملفات والواجهات التي يعتمد عليها؛ تسجيل الملاحظات والقيود والمخاطر والتحذيرات والاقتراحات والحلول في هذا السجل؛ وتحديد الأسئلة أو الاختبارات التي بقيت مفتوحة. بالنسبة للملفات الثنائية أو المولّدة، يكون الفحص المناسب هو التحقق من النوع والمنشأ والبصمة وعلاقته بمصدر البناء وإمكانية إعادة توليده، وليس ادعاء مراجعة أسطر غير موجودة.

## 2. حالات الفحص وتعريفها

| الحالة | العلامة | التعريف |
|---|---|---|
| لم يبدأ | `[ ]` | أُدرج الملف في الجرد ولم تبدأ مراجعته. |
| قيد الفحص | `[~]` | بدأت المراجعة، لكنها لم تغطِّ الملف وكل علاقاته بعد. |
| مفحوص 100% | `[x]` | استُوفيت قائمة الاكتمال المناسبة لنوع الملف وسُجلت النتائج. |
| متعذر/يحتاج مادة إضافية | `[!]` | لا يمكن إغلاق الفحص دون ملف أصلي أو سجل أو بيئة أو معلومة إضافية. |
| مستثنى مع سبب | `[-]` | تقرر عدم تدقيقه فنياً بعد توثيق السبب، مثل ملف مكرر/مخرج مؤقت؛ لا يُعد ذلك فحصاً 100%. |

**قاعدة مهمة:** اكتمال الجرد لا يعني اكتمال مراجعة أي ملف. كل العناصر في القوائم أدناه تبدأ بحالة **غير مفحوص**.

## 3. نطاق المستودع واللقطات المرجعية

المستودع: `mrkalthenroyman/Librarys-Sources-Code`  
المجلد: `MyProject/`  

| المرجع | Commit | الملفات داخل MyProject | المجلدات داخل MyProject | الغرض |
|---|---|---:|---:|---|
| فرع V3 المرشح للمراجعة | `f83add6016cd8eb4accc031f5fb01ad9fe3b4b21` | 115 | 24 | خط أساس الشيفرة الذي يحمل تعديلات V3. |
| فرع main | `67f3a7ce76f08cc59d950367939379bc53b886f1` | 147 | 28 | يحتوي نتائج الاختبارات الأحدث، لكنه ما زال يحمل نسخة V2 من بعض ملفات مصدر V3. |

**قرار نطاق المراجعة:** سنراجع الشيفرة الأساسية على `wasapi-auto-v3-jack-capability` لأنه الفرع الذي يحتوي فعلياً على كود V3 وPR Draft #1. سنحتفظ بنتائج الاختبارات الإضافية الموجودة على `main` ضمن جرد الأدلة، ولن نخلطها بنسخة الشيفرة على `main`. لا نعدّ هذا القرار دمجاً أو تغييراً لـ `main` أو PR #1.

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
| الشيفرة المصدرية والترويسات | 15 | 0% — غير مفحوص |
| إعداد البناء | 1 | 0% — غير مفحوص |
| التوثيق وسجلات القرارات السابقة | 5 | 0% — غير مفحوص |
| أدوات التشغيل | 1 | 0% — غير مفحوص |
| ملفات الإصلاح والبصمات والتاريخ | 5 | 0% — غير مفحوص |
| ملفات Object/Executable في جذر المشروع | 8 | 0% — غير مفحوص |
| نواتج البناء المولّدة داخل build/ | 45 | 0% — غير مفحوص |
| الأصول المرجعية | 10 | 0% — غير مفحوص |
| نتائج الاختبارات الموجودة على فرع V3 | 27 | 0% — غير مفحوص |
| نتائج إضافية على main | 33 | 0% — غير مفحوص |
| **الإجمالي الفريد عبر اللقطتين** | **148** | **0% مراجعة فنية** |

> بعض العناصر ملفات ثنائية أو مولّدة؛ تُغلق مراجعتها وفق معيار مناسب لنوعها، ولا تُحتسب قراءة سطرية لها. الملفات الأربعة ذات المحتوى المختلف تمثل نسختين يجب مقارنتهما، لا مسارين منفصلين.

## 6. قائمة الملفات التفصيلية

### A. الشيفرة المصدرية والترويسات

ملفات C/C++ والترويسات، بما فيها نسختا miniaudio للمقارنة.

- [ ] `MyProject/audio.h` — **غير مفحوص** (0%) — Blob: `ec701a6b1041`
- [ ] `MyProject/audio_dsp.cpp` — **غير مفحوص** (0%) — Blob: `b188e90c85dc`
- [ ] `MyProject/audio_engine.cpp` — **غير مفحوص** (0%) — Blob: `19af4ca56319`
- [ ] `MyProject/audio_internal.h` — **غير مفحوص** (0%) — Blob: `bc38693e1ece`
- [ ] `MyProject/audio_legacy.cpp` — **غير مفحوص** (0%) — Blob: `1dd208a7abea`
- [ ] `MyProject/audio_tests.cpp` — **غير مفحوص** (0%) — Blob: `0e786a4a5258`
- [ ] `MyProject/audio_wasapi.cpp` — **غير مفحوص** (0%) — Blob: `f54294777d3c`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CompilerIdC/CMakeCCompilerId.c` — **غير مفحوص** (0%) — Blob: `baf4c90096dd`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CompilerIdCXX/CMakeCXXCompilerId.cpp` — **غير مفحوص** (0%) — Blob: `5f5d4357e092`
- [ ] `MyProject/miniaudio.h` — **غير مفحوص** (0%) — Blob: `28fb95cfcbb5`
- [ ] `MyProject/miniaudio.h.orig` — **غير مفحوص** (0%) — Blob: `02d2a91841fb`
- [ ] `MyProject/miniaudio_fader_tests.c` — **غير مفحوص** (0%) — Blob: `12f0a972752e`
- [ ] `MyProject/wasapi_auto_diagnostic_test.cpp` — **غير مفحوص** (0%) — Blob: `162355022b35`
- [ ] `MyProject/wasapi_diagnostic_test.cpp` — **غير مفحوص** (0%) — Blob: `207f903d7cde`
- [ ] `MyProject/wasapi_smoke_test.cpp` — **غير مفحوص** (0%) — Blob: `62467caefeca`

### B. إعداد البناء

إعدادات CMake التي تتحكم في أهداف البناء والاختبارات.

- [ ] `MyProject/CMakeLists.txt` — **غير مفحوص** (0%) — Blob: `3341a76515b7`

### C. التوثيق وسجلات القرارات السابقة

وثائق المشروع وتقارير المراجعة وسجلات إصدارات الاختبار.

- [ ] `MyProject/README_AR.md` — **غير مفحوص** (0%) — Blob: `4f9c938bcde6`
- [ ] `MyProject/REVIEW_REPORT_AR.md` — **غير مفحوص** (0%) — Blob: `7edb82cfa539`
- [ ] `MyProject/WASAPI_AUTO_V2_CHANGELOG_AR.md` — **غير مفحوص** (0%) — Blob: `5fa6e2cf3a73`
- [ ] `MyProject/WASAPI_AUTO_V3_CHANGELOG_AR.md` — **غير مفحوص** (0%) — Blob: `41f40e17673d`
- [ ] `MyProject/tools/README_WINDOWS_TEST_AR.md` — **غير مفحوص** (0%) — Blob: `3736bacffa21`

### D. أدوات التشغيل

السكربتات التنفيذية وأدوات إجراء الاختبارات.

- [ ] `MyProject/tools/run-windows-wasapi-diagnostic.sh` — **غير مفحوص** (0%) — Blob: `82f4def96297`

### E. ملفات الإصلاح والبصمات والتاريخ

ملفات patch/diff والبصمات وسجل التصحيحات. سنراجع صلاحيتها وسياقها؛ وجودها لا يعني أنها قابلة للتطبيق حالياً.

- [ ] `MyProject/MyProject_WASAPI_V2_MinGW_Build_Fix_v2.patch` — **غير مفحوص** (0%) — Blob: `73cd991b4897`
- [ ] `MyProject/ORIGINAL_ARCHIVE_SHA256.txt` — **غير مفحوص** (0%) — Blob: `d5a0d8dce147`
- [ ] `MyProject/PROJECT_SHA256SUMS.txt` — **غير مفحوص** (0%) — Blob: `88532399b73f`
- [ ] `MyProject/REPAIR_CHANGES.diff` — **غير مفحوص** (0%) — Blob: `ef2b5045f9ab`
- [ ] `MyProject/patch.log` — **غير مفحوص** (0%) — Blob: `796b560f7cb0`

### F. ملفات Object/Executable في جذر المشروع

نواتج تنفيذية/ثنائية موجودة في جذر المشروع. لا تعامل كمصدر نصي؛ يراجع منشؤها وبصماتها ومدى الحاجة إلى تتبعها.

- [ ] `MyProject/audio_dsp.o` — **غير مفحوص** (0%) — Blob: `93c812a4a4a6`
- [ ] `MyProject/audio_engine.o` — **غير مفحوص** (0%) — Blob: `d02fb1d4b649`
- [ ] `MyProject/audio_legacy.o` — **غير مفحوص** (0%) — Blob: `b90c4d0e2c16`
- [ ] `MyProject/audio_tests.exe` — **غير مفحوص** (0%) — Blob: `029fb964c45e`
- [ ] `MyProject/audio_tests_audit.exe` — **غير مفحوص** (0%) — Blob: `6c268acd3d4a`
- [ ] `MyProject/audio_tests_san.exe` — **غير مفحوص** (0%) — Blob: `82e7a20c45c7`
- [ ] `MyProject/audio_wasapi.o` — **غير مفحوص** (0%) — Blob: `9c6faec25b8f`
- [ ] `MyProject/wasapi_smoke_test.exe` — **غير مفحوص** (0%) — Blob: `c8d1426e4e8e`

### G. نواتج البناء المولّدة داخل build/

ملفات CMake/Ninja وملفات object وexecutables وسجلات CTest المولّدة. تخضع لمراجعة مصدرها وقابليتها لإعادة التوليد، لا لتدقيق سطر برمجي يدوي.

- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeCache.txt` — **غير مفحوص** (0%) — Blob: `c0264c564eba`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeCCompiler.cmake` — **غير مفحوص** (0%) — Blob: `f45ddeb6869b`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeCXXCompiler.cmake` — **غير مفحوص** (0%) — Blob: `aca52a59b825`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeDetermineCompilerABI_C.bin` — **غير مفحوص** (0%) — Blob: `87cffb74b27e`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeDetermineCompilerABI_CXX.bin` — **غير مفحوص** (0%) — Blob: `78d33a143ecf`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeRCCompiler.cmake` — **غير مفحوص** (0%) — Blob: `f0b371e7e9bd`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CMakeSystem.cmake` — **غير مفحوص** (0%) — Blob: `4a4b1fe93e5e`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CompilerIdC/CMakeCCompilerId.c` — **غير مفحوص** (0%) — Blob: `baf4c90096dd`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CompilerIdC/a.exe` — **غير مفحوص** (0%) — Blob: `f397d962e908`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CompilerIdCXX/CMakeCXXCompilerId.cpp` — **غير مفحوص** (0%) — Blob: `5f5d4357e092`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/4.5.2/CompilerIdCXX/a.exe` — **غير مفحوص** (0%) — Blob: `574f54028264`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/CMakeConfigureLog.yaml` — **غير مفحوص** (0%) — Blob: `e46d87863733`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/CTestScript.cmake` — **غير مفحوص** (0%) — Blob: `1f6449560de3`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/InstallScripts.json` — **غير مفحوص** (0%) — Blob: `54f1ddf880c3`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/TargetDirectories.txt` — **غير مفحوص** (0%) — Blob: `f199a2c9e5f1`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine.dir/audio_dsp.cpp.obj` — **غير مفحوص** (0%) — Blob: `5e3ac568628a`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine.dir/audio_engine.cpp.obj` — **غير مفحوص** (0%) — Blob: `7a20572dac7f`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine.dir/audio_legacy.cpp.obj` — **غير مفحوص** (0%) — Blob: `216751cddb69`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine.dir/audio_wasapi.cpp.obj` — **غير مفحوص** (0%) — Blob: `ca42e05d8c7d`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine_headless.dir/audio_dsp.cpp.obj` — **غير مفحوص** (0%) — Blob: `5e3ac568628a`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine_headless.dir/audio_engine.cpp.obj` — **غير مفحوص** (0%) — Blob: `7b09f67ab8f0`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine_headless.dir/audio_legacy.cpp.obj` — **غير مفحوص** (0%) — Blob: `33066f4bca3f`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_engine_headless.dir/audio_wasapi.cpp.obj` — **غير مفحوص** (0%) — Blob: `3a58ef39156e`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/audio_tests.dir/audio_tests.cpp.obj` — **غير مفحوص** (0%) — Blob: `aac3bd2b40a0`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/cmake.check_cache` — **غير مفحوص** (0%) — Blob: `56c437b9b7ac`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/miniaudio_fader_tests.dir/miniaudio_fader_tests.c.obj` — **غير مفحوص** (0%) — Blob: `cda70e7ed51f`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/rules.ninja` — **غير مفحوص** (0%) — Blob: `ecbf670d7b73`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/wasapi_auto_diagnostic_test.dir/wasapi_auto_diagnostic_test.cpp.obj` — **غير مفحوص** (0%) — Blob: `f613bca15dc1`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/wasapi_diagnostic_test.dir/wasapi_diagnostic_test.cpp.obj` — **غير مفحوص** (0%) — Blob: `7dd53b8d4431`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CMakeFiles/wasapi_smoke_test.dir/wasapi_smoke_test.cpp.obj` — **غير مفحوص** (0%) — Blob: `2480d3dcb0fd`
- [ ] `MyProject/build/windows-wasapi-diagnostic/CTestTestfile.cmake` — **غير مفحوص** (0%) — Blob: `86af6d4feaba`
- [ ] `MyProject/build/windows-wasapi-diagnostic/DartConfiguration.tcl` — **غير مفحوص** (0%) — Blob: `cf79df38b176`
- [ ] `MyProject/build/windows-wasapi-diagnostic/Testing/Temporary/CTestCostData.txt` — **غير مفحوص** (0%) — Blob: `d4060b2261d1`
- [ ] `MyProject/build/windows-wasapi-diagnostic/Testing/Temporary/LastTest.log` — **غير مفحوص** (0%) — Blob: `4a1181f0b9e5`
- [ ] `MyProject/build/windows-wasapi-diagnostic/Testing/Temporary/LastTestRun/cdc50d26bb4b89118d998b5f5d843a21.stamp` — **غير مفحوص** (0%) — Blob: `e69de29bb2d1`
- [ ] `MyProject/build/windows-wasapi-diagnostic/Testing/Temporary/LastTestRun/da37b6489af27208cf42a614be224afc.stamp` — **غير مفحوص** (0%) — Blob: `e69de29bb2d1`
- [ ] `MyProject/build/windows-wasapi-diagnostic/audio_tests.exe` — **غير مفحوص** (0%) — Blob: `97e4b3f0b6d3`
- [ ] `MyProject/build/windows-wasapi-diagnostic/build.ninja` — **غير مفحوص** (0%) — Blob: `f7218829489e`
- [ ] `MyProject/build/windows-wasapi-diagnostic/cmake_install.cmake` — **غير مفحوص** (0%) — Blob: `4274b39a8c41`
- [ ] `MyProject/build/windows-wasapi-diagnostic/libaudio_engine.a` — **غير مفحوص** (0%) — Blob: `d19aaad90b31`
- [ ] `MyProject/build/windows-wasapi-diagnostic/libaudio_engine_headless.a` — **غير مفحوص** (0%) — Blob: `4de6c0e1d6d0`
- [ ] `MyProject/build/windows-wasapi-diagnostic/miniaudio_fader_tests.exe` — **غير مفحوص** (0%) — Blob: `4ab0ab791d1a`
- [ ] `MyProject/build/windows-wasapi-diagnostic/wasapi_auto_diagnostic_test.exe` — **غير مفحوص** (0%) — Blob: `53c0f9d4a070`
- [ ] `MyProject/build/windows-wasapi-diagnostic/wasapi_diagnostic_test.exe` — **غير مفحوص** (0%) — Blob: `1a9b15b45f72`
- [ ] `MyProject/build/windows-wasapi-diagnostic/wasapi_smoke_test.exe` — **غير مفحوص** (0%) — Blob: `9a58e8776948`

### H. الأصول المرجعية

ملفات محفوظة للمقارنة المرجعية، بما فيها artifacts ثنائية وملف تعريف/بصمات.

- [ ] `MyProject/reference_artifacts/README_AR.md` — **غير مفحوص** (0%) — Blob: `9f674db8ef53`
- [ ] `MyProject/reference_artifacts/SHA256SUMS.txt` — **غير مفحوص** (0%) — Blob: `8ae675cdbf6b`
- [ ] `MyProject/reference_artifacts/audio_dsp.o` — **غير مفحوص** (0%) — Blob: `93c812a4a4a6`
- [ ] `MyProject/reference_artifacts/audio_engine.o` — **غير مفحوص** (0%) — Blob: `d02fb1d4b649`
- [ ] `MyProject/reference_artifacts/audio_legacy.o` — **غير مفحوص** (0%) — Blob: `b90c4d0e2c16`
- [ ] `MyProject/reference_artifacts/audio_tests.exe` — **غير مفحوص** (0%) — Blob: `029fb964c45e`
- [ ] `MyProject/reference_artifacts/audio_tests_audit.exe` — **غير مفحوص** (0%) — Blob: `6c268acd3d4a`
- [ ] `MyProject/reference_artifacts/audio_tests_san.exe` — **غير مفحوص** (0%) — Blob: `82e7a20c45c7`
- [ ] `MyProject/reference_artifacts/audio_wasapi.o` — **غير مفحوص** (0%) — Blob: `9c6faec25b8f`
- [ ] `MyProject/reference_artifacts/wasapi_smoke_test.exe` — **غير مفحوص** (0%) — Blob: `c8d1426e4e8e`

### I. نتائج الاختبارات الموجودة على فرع V3

سجلات البيئة والبناء والتشغيل والملخصات المرفوعة على فرع V3.

- [ ] `MyProject/test-results/windows-wasapi-20270101-184050/00_environment.txt` — **غير مفحوص** (0%) — Blob: `a673e17a67a6`
- [ ] `MyProject/test-results/windows-wasapi-20270101-184050/01_audio_devices_before.txt` — **غير مفحوص** (0%) — Blob: `1c8144cc4fae`
- [ ] `MyProject/test-results/windows-wasapi-20270101-184050/01_build.txt` — **غير مفحوص** (0%) — Blob: `94efe730fdc4`
- [ ] `MyProject/test-results/windows-wasapi-20270101-184050/01_cmake_configure.txt` — **غير مفحوص** (0%) — Blob: `1d87c4fe9142`
- [ ] `MyProject/test-results/windows-wasapi-20270101-184050/02_offline_tests.txt` — **غير مفحوص** (0%) — Blob: `27f4f68087bb`
- [ ] `MyProject/test-results/windows-wasapi-20270101-184050/03_wasapi_runtime.txt` — **غير مفحوص** (0%) — Blob: `729fd721c802`
- [ ] `MyProject/test-results/windows-wasapi-20270101-184050/04_console_transcript.txt` — **غير مفحوص** (0%) — Blob: `560dc3495768`
- [ ] `MyProject/test-results/windows-wasapi-20270101-184050/05_audio_devices_after.txt` — **غير مفحوص** (0%) — Blob: `8f09d5fc6d14`
- [ ] `MyProject/test-results/windows-wasapi-20270101-184050/06_summary.txt` — **غير مفحوص** (0%) — Blob: `6743d3771014`
- [ ] `MyProject/test-results/windows-wasapi-20270101-190635/00_environment.txt` — **غير مفحوص** (0%) — Blob: `93883251b192`
- [ ] `MyProject/test-results/windows-wasapi-20270101-190635/01_audio_devices_before.txt` — **غير مفحوص** (0%) — Blob: `76267aa8a3f4`
- [ ] `MyProject/test-results/windows-wasapi-20270101-190635/01_build.txt` — **غير مفحوص** (0%) — Blob: `17da7c3a154d`
- [ ] `MyProject/test-results/windows-wasapi-20270101-190635/01_cmake_configure.txt` — **غير مفحوص** (0%) — Blob: `c7fc79d7a823`
- [ ] `MyProject/test-results/windows-wasapi-20270101-195720/00_environment.txt` — **غير مفحوص** (0%) — Blob: `51785b765e68`
- [ ] `MyProject/test-results/windows-wasapi-20270101-195720/01_audio_devices_before.txt` — **غير مفحوص** (0%) — Blob: `761272414982`
- [ ] `MyProject/test-results/windows-wasapi-20270101-195720/01_build.txt` — **غير مفحوص** (0%) — Blob: `29982bf03445`
- [ ] `MyProject/test-results/windows-wasapi-20270101-195720/01_cmake_configure.txt` — **غير مفحوص** (0%) — Blob: `1db9d6709d5f`
- [ ] `MyProject/test-results/windows-wasapi-20270101-200541/00_environment.txt` — **غير مفحوص** (0%) — Blob: `454efa08933e`
- [ ] `MyProject/test-results/windows-wasapi-20270101-200541/01_audio_devices_before.txt` — **غير مفحوص** (0%) — Blob: `67e48e6be615`
- [ ] `MyProject/test-results/windows-wasapi-20270101-200541/01_build.txt` — **غير مفحوص** (0%) — Blob: `ac1e57f74d72`
- [ ] `MyProject/test-results/windows-wasapi-20270101-200541/01_cmake_configure.txt` — **غير مفحوص** (0%) — Blob: `c7fc79d7a823`
- [ ] `MyProject/test-results/windows-wasapi-20270101-200541/02_offline_tests.txt` — **غير مفحوص** (0%) — Blob: `72faff781c66`
- [ ] `MyProject/test-results/windows-wasapi-20270101-200541/03_wasapi_auto_runtime.txt` — **غير مفحوص** (0%) — Blob: `8f2acdcacca6`
- [ ] `MyProject/test-results/windows-wasapi-20270101-200541/04_console_transcript.txt` — **غير مفحوص** (0%) — Blob: `8f2acdcacca6`
- [ ] `MyProject/test-results/windows-wasapi-20270101-200541/05_audio_devices_after.txt` — **غير مفحوص** (0%) — Blob: `486793f2188e`
- [ ] `MyProject/test-results/windows-wasapi-20270101-200541/06_summary.txt` — **غير مفحوص** (0%) — Blob: `1ad384b82537`
- [ ] `MyProject/test-results/windows-wasapi-20270101-200541/07_upload_this.txt` — **غير مفحوص** (0%) — Blob: `7ec5eb90fda2`

### J. ملفات نتائج الاختبار الموجودة فقط على main (33 ملفاً)

هذه الملفات ليست ضمن لقطة فرع V3، لكنها جزء من مواد المشروع الحالية ويجب فحصها وربطها بنسخ المصدر التي أنتجتها.

- [ ] `MyProject/test-results/windows-wasapi-20270101-203846/00_environment.txt` — **غير مفحوص** (0%) — main Blob: `6cfcb8fbfd7b`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203846/01_audio_devices_before.txt` — **غير مفحوص** (0%) — main Blob: `50a56f5dd8d4`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203846/01_cmake_configure.txt` — **غير مفحوص** (0%) — main Blob: `f918b9dcceb0`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203948/00_environment.txt` — **غير مفحوص** (0%) — main Blob: `6a37835ece45`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203948/01_audio_devices_before.txt` — **غير مفحوص** (0%) — main Blob: `4ed07688fbe6`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203948/01_build.txt` — **غير مفحوص** (0%) — main Blob: `4e3039a28047`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203948/01_cmake_configure.txt` — **غير مفحوص** (0%) — main Blob: `4fe659bdf975`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203948/02_offline_tests.txt` — **غير مفحوص** (0%) — main Blob: `6e628ca6c0c6`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203948/03_wasapi_auto_runtime.txt` — **غير مفحوص** (0%) — main Blob: `c6101eaee818`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203948/04_console_transcript.txt` — **غير مفحوص** (0%) — main Blob: `c6101eaee818`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203948/05_audio_devices_after.txt` — **غير مفحوص** (0%) — main Blob: `74ef46e3e3c0`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203948/06_summary.txt` — **غير مفحوص** (0%) — main Blob: `003c1850d866`
- [ ] `MyProject/test-results/windows-wasapi-20270101-203948/07_upload_this.txt` — **غير مفحوص** (0%) — main Blob: `23ffa2cfb414`
- [ ] `MyProject/test-results/windows-wasapi-20270101-204714/00_environment.txt` — **غير مفحوص** (0%) — main Blob: `410bd463219c`
- [ ] `MyProject/test-results/windows-wasapi-20270101-204714/01_audio_devices_before.txt` — **غير مفحوص** (0%) — main Blob: `14c392f2ab26`
- [ ] `MyProject/test-results/windows-wasapi-20270101-204714/01_build.txt` — **غير مفحوص** (0%) — main Blob: `4e3039a28047`
- [ ] `MyProject/test-results/windows-wasapi-20270101-204714/01_cmake_configure.txt` — **غير مفحوص** (0%) — main Blob: `c7fc79d7a823`
- [ ] `MyProject/test-results/windows-wasapi-20270101-204714/02_offline_tests.txt` — **غير مفحوص** (0%) — main Blob: `850a90e0c829`
- [ ] `MyProject/test-results/windows-wasapi-20270101-204714/03_wasapi_auto_runtime.txt` — **غير مفحوص** (0%) — main Blob: `a842e41979c9`
- [ ] `MyProject/test-results/windows-wasapi-20270101-204714/04_console_transcript.txt` — **غير مفحوص** (0%) — main Blob: `a842e41979c9`
- [ ] `MyProject/test-results/windows-wasapi-20270101-204714/05_audio_devices_after.txt` — **غير مفحوص** (0%) — main Blob: `cc8b9b392409`
- [ ] `MyProject/test-results/windows-wasapi-20270101-204714/06_summary.txt` — **غير مفحوص** (0%) — main Blob: `b147f21ecfb6`
- [ ] `MyProject/test-results/windows-wasapi-20270101-204714/07_upload_this.txt` — **غير مفحوص** (0%) — main Blob: `462c8f7b7110`
- [ ] `MyProject/test-results/windows-wasapi-20270101-205244/00_environment.txt` — **غير مفحوص** (0%) — main Blob: `d8c6456a4244`
- [ ] `MyProject/test-results/windows-wasapi-20270101-205244/01_audio_devices_before.txt` — **غير مفحوص** (0%) — main Blob: `4a08163f97a2`
- [ ] `MyProject/test-results/windows-wasapi-20270101-205244/01_build.txt` — **غير مفحوص** (0%) — main Blob: `b65be4cb28bc`
- [ ] `MyProject/test-results/windows-wasapi-20270101-205244/01_cmake_configure.txt` — **غير مفحوص** (0%) — main Blob: `405cee0cb617`
- [ ] `MyProject/test-results/windows-wasapi-20270101-205244/02_offline_tests.txt` — **غير مفحوص** (0%) — main Blob: `b45f45a2d8f3`
- [ ] `MyProject/test-results/windows-wasapi-20270101-205244/03_wasapi_auto_runtime.txt` — **غير مفحوص** (0%) — main Blob: `202f936bf465`
- [ ] `MyProject/test-results/windows-wasapi-20270101-205244/04_console_transcript.txt` — **غير مفحوص** (0%) — main Blob: `202f936bf465`
- [ ] `MyProject/test-results/windows-wasapi-20270101-205244/05_audio_devices_after.txt` — **غير مفحوص** (0%) — main Blob: `6cd3f291ebd8`
- [ ] `MyProject/test-results/windows-wasapi-20270101-205244/06_summary.txt` — **غير مفحوص** (0%) — main Blob: `854f35275758`
- [ ] `MyProject/test-results/windows-wasapi-20270101-205244/07_upload_this.txt` — **غير مفحوص** (0%) — main Blob: `9b606f84566a`

## 7. سجل الملاحظات والعيوب والقرارات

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

### الملاحظات الأولية الناتجة عن الجرد فقط

- **INV-0001 — ملفات بناء مولّدة متتبعة داخل المستودع:** يوجد 45 ملفاً تحت `MyProject/build/windows-wasapi-diagnostic/` في لقطة V3، إضافة إلى ملفات object/executable في جذر المشروع وأصول مرجعية ثنائية. هذه ملاحظة جرد وليست حكماً نهائياً بأنها خطأ؛ سنفحص الحاجة إليها، وسياسة .gitignore، وقابلية إعادة البناء، وحجم المستودع قبل اقتراح أي حذف.
- **INV-0002 — انقسام V2/V3 بين الفروع:** `main` يحتفظ بمصدر V2 في ملف التشخيص الآلي، بينما فرع V3 هو الذي يحتوي كود فحص `IKsJackDescription2`. وفي المقابل رُفعت نتائج جولة V3 الأخيرة إلى main. يلزم إبقاء ربط الاختبار بالمصدر الذي أنتجه دقيقاً.
- **INV-0003 — نتائج اختبار غير مكتملة في إحدى المجلدات:** مجلد `203846` على main يحتوي ثلاثة ملفات فقط بحسب الجرد؛ لا نفترض أنه سجل اختبار كامل. سنحدد لاحقاً هل هو تشغيل مقطوع أم رفع جزئي.

## 8. عدادات التقدم

- الملفات الفريدة المدرجة: **148 / 148**.
- ملفات مفحوصة 100%: **0 / 148**.
- ملفات قيد الفحص: **0**.
- ملفات لم يبدأ فحصها: **148**.
- ملاحظات جرد أولية مسجلة: **3**.

## 9. سجل جلسات المراجعة

| التاريخ | الملف/النطاق | ما تم إنجازه | نتيجة الجلسة |
|---|---|---|---|
| 2027-01-01 | الجرد الأولي للمستودع | جرد شجرتي main وV3، مقارنة اختلافات الفروع، حصر الملفات والمخرجات. | اكتمل الجرد الأولي؛ لم تبدأ المراجعة الفنية للملفات. |

## 10. قواعد الحفاظ على السجل

1. لا نحذف الملاحظات بعد الإصلاح؛ نحدّث الحالة ونضيف دليلاً على الإصلاح.
2. إذا تغير ملف بعد فحصه، تعود حالته إلى **قيد الفحص** أو **لم يبدأ** بحسب حجم التغيير، ويُسجل Blob SHA الجديد.
3. لا نعلن اكتمال ملف اعتماداً على نجاح البناء وحده.
4. لا ندمج تغييرات على `main` أو PR V3 أثناء مرحلة الجرد والمراجعة إلا بقرار منفصل موثق.
5. لا ننتقل إلى إعداد V4 حتى ننتهي من تدقيق الملفات ذات الصلة، وفرز الملاحظات، وتحديد الإصلاحات والتحقق المطلوب.
