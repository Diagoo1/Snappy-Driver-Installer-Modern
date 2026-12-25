<div align="center">

<img src="docs/images/banner.png" alt="Snappy Driver Installer Modern" width="460">

# Snappy Driver Installer Modern · مدير تعريفات الأجهزة

**محرك سنابي في برنامج أهدى.**
بيفحص جهازك بمحرك المطابقة بتاع SDIO، ويقارن تعريفاتك بالمكتبة، ويثبّت اللي تختاره بس.

**[قبل وبعد: الموقع ←](https://diagoo1.github.io/Snappy-Driver-Installer-Modern/?lang=ar)**

<p><a href="README.md"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/lang-en-off.png" alt="English" height="32"></a><a href="README_AR.md"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/lang-ar-on.png" alt="العربية" height="32"></a></p>

<p>
  <a href="https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/releases/download/v0.23.14/SnappyDriverInstaller.exe"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/get-setup-ar.png" alt="تحميل البرنامج" height="58"></a>
  <a href="https://diagoo1.github.io/Snappy-Driver-Installer-Modern/?lang=ar"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/website-ar.png" alt="الموقع" height="58"></a>
</p>
<p>
  <img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/windows-ar.png" alt="Windows XP – 11" height="32">
  <a href="https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/releases/tag/v0.23.14"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/release-ar.png" alt="آخر إصدار" height="32"></a>
  <a href="https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/releases"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/downloads-ar.png" alt="التحميلات" height="32"></a>
  <br>
  <img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/languages-ar.png" alt="40 لغة" height="32">
  <a href="LICENSE-GPL-3.0.txt"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/license-ar.png" alt="GPL-3.0" height="32"></a>
</p>

</div>

<p align="center"><img src="docs/images/hero-ar.jpg" alt="Snappy Driver Installer Modern" width="900"></p>

<div dir="rtl">

> **نسخة بيتا عامة، الإصدار 0.23.14.** برنامج مستقل وليس سنابي الرسمي. التثبيت الفعلي للتعريفات ونسخ ويندوز الأقدم لسه محتاجين تجارب: [اللي اتجرب](docs/VALIDATION.md).

## المميزات

| | |
|---|---|
| 🧩 **التعريفات** | الأجهزة حسب نوعها، ومعاها إصدارك وحالته. افتح الجهاز وقارن الإصدارات اللي في مكتبتك. |
| 🎯 **الترشيحات** | قائمة قصيرة بأفضل اختيارات المحرك، أو كل المطابقات بالفلاتر اللي تحبها. |
| ✅ **مراجعة الأول** | مفيش حاجة بتتثبت قبل ما تشوف القائمة وتأكدها. |
| ↩️ **رجوع** | يقدر يطلب نقطة استعادة من ويندوز، ويحفظ نسخة متأكد منها من كل تعريف بيبدّله (فيستا وأحدث). |
| 📦 **مكتبتك القديمة** | بيتعرف على مجلدات SDI وSDIO لوحده، والفحص ما بيغيّرش فهارسها. |
| 🌐 **التنزيل** | بيقارن الحزم اللي على النت باللي عندك، مع السرعة والوقت المتبقي والإيقاف والاستكمال. |
| 🩺 **تشخيص الجهاز** | المعالج والذاكرة واللوحة الأم والبايوس والأجهزة في كروت. واحفظ تقرير. |
| 🧰 **الأدوات** | نسخ التعريفات واستخراجها، وإصلاح الفهارس، ومكتبة USB محمولة، وأدوات ويندوز. |
| 🎨 **شكلك** | مودرن كلر أو فاتح أو داكن أو تلقائي، بأي لون أو تدرّج. |
| 🌍 **أربعين لغة** | العربية من اليمين للشمال والإنجليزية كاملين، وباقي اللغات لسه فيها كلام بالإنجليزي. |
| 🔄 **التحديث** | بيلاقي الإصدار الجديد من هنا وينزّله لما توافق. |

## التشغيل

1. نزّل **[SnappyDriverInstaller.exe](https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/releases/download/v0.23.14/SnappyDriverInstaller.exe)**. ملف واحد، من غير تثبيت ولا ملفات DLL.
2. حطه جنب مكتبة التعريفات بتاعتك، جنب مجلدات `drivers` و`indexes`، أو اختار المجلدات من البرنامج.
3. افتحه وافحص وراجع قبل ما تأكد. معندكش مكتبة؟ نزّل الحزم اللي محتاجها من صفحة **حزم التعريفات**.

| محتاج | |
|---|---|
| **ويندوز** | متجهز من XP لحد 11، ‏32 و64 بت. اتجرب على ويندوز 11 بس لحد دلوقتي |
| **مكتبة** | مكتبة SDI أو SDIO، أو اتصال بالإنترنت. التعريفات مش جوه الملف |

> **ممكن ويندوز يقول "Windows protected your PC"** لأن الملف مش موقّع بشهادة مدفوعة. اتأكد إنك نزّلته من هنا، وقارن SHA-256 باللي في [صفحة الإصدار](https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/releases/tag/v0.23.14).

## نظرة من جوه

| | |
|---|---|
| <img src="docs/screenshots/ar-dark/01-drivers.png" alt="التعريفات" width="100%"> | <img src="docs/screenshots/ar-dark/02-driver-versions.png" alt="الإصدارات" width="100%"> |
| **التعريفات**: حسب النوع، وحالة كل جهاز | **الإصدارات**: اختيارات الجهاز الواحد |
| <img src="docs/screenshots/ar-light/03-diagnostics.png" alt="تشخيص الجهاز" width="100%"> | <img src="docs/screenshots/ar-light/06-settings-appearance.png" alt="المظهر" width="100%"> |
| **تشخيص الجهاز** | **المظهر** |

الصور ببيانات توضيحية. **[كل الصور ←](docs/GALLERY.md)**

## مهم تعرفه

- **المطابقة** بيعملها محرك Snappy Driver Installer Origin، وهو مدمج جوه البرنامج. النجوم معناها أولوية المطابقة، مش الجودة ولا الأمان.
- **لو طلبت نقطة استعادة وويندوز ما قدرش يعملها،** التثبيت بيقف ويعرض السبب الحقيقي.
- **إعادة تثبيت نفس الإصدار** محتاجة حزمة التعريف نفسها. اللي متثبت في ويندوز لوحده مش كفاية.
- **مش موجود:** نسخة ARM64 أصلية.
- **بياناتك على جهازك.** الإعدادات في سجل ويندوز، ومفيش حاجة عن جهازك بتترفع لوحدها.
- **حزم التعريفات اللي بتنزّلها بتتشارك** مع مستخدمين تانيين بالتورنت بسرعة محدودة، وتقدر تقفل ده من مركز التنزيل.

## كمان

[الدليل](docs/GUIDE_AR.md) · [التنزيل والتحديثات](docs/UPDATE_CENTER.md) · [الأوامر والسكربتات القديمة](docs/LEGACY_COMPATIBILITY_AR.md) · [البناء من السورس](docs/BUILDING.md) · [اللي اتجرب](docs/VALIDATION.md) · [سجل التغييرات](CHANGELOG.md) · [بلّغ عن مشكلة](https://github.com/Diagoo1/Snappy-Driver-Installer-Modern/issues/new?template=bug_report.yml)

## الدعم

لو البرنامج فادك، ⭐ على GitHub أو فنجان قهوة بيساعده يكمل.

<p align="center">
  <a href="https://paypal.me/Diagoo1"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/paypal-ar.png" alt="PayPal" height="58"></a>
  <a href="https://ko-fi.com/diagoo1"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/kofi-ar.png" alt="Ko-fi" height="58"></a>
</p>

## الحقوق

- الواجهة والربط والأيقونة: **طارق صادق · Diagoo1** · [تواصل](mailto:tarek.sadek44@gmail.com)
- محرك المطابقة والتثبيت: [Snappy Driver Installer Origin](https://www.glenn.delahoy.com/snappy-driver-installer-origin/) من Glenn Delahoy والمساهمين، ومبني على سنابي الأصلي. حقوقهم محفوظة، والمشروع ده مش تابع ليهم.
- الخط: [Sidra Pro](https://github.com/Orvana-Hotels/sidra-pro) (SIL OFL 1.1)
- الرخصة: [GPL-3.0](LICENSE-GPL-3.0.txt)، والأجزاء الخارجية برخصها: [التفاصيل](docs/licenses)

</div>

---
<p align="center"><a href="https://github.com/Diagoo1"><img src="https://raw.githubusercontent.com/Diagoo1/Snappy-Driver-Installer-Modern/badges/signature-ar.png" alt="Tarek Sadek" height="58"></a></p>
