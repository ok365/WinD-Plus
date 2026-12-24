[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | العربية | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

أداة خفيفة لنظام Windows لتخصيص سلوك اختصار **`Win + D`** في إعدادات الشاشات المتعددة.

- **الموقع الرسمي**: https://it365.janqi.com/win-d-plus/
- **مستودع GitHub**: https://github.com/ok365/WinD-Plus

افتراضياً، يؤدي الضغط على `Win + D` إلى تصغير النوافذ في **جميع** الشاشات. يتيح لك **WinD-Plus** قصر تأثير `Win + D` على الشاشة التي تعمل عليها فقط، والضغط مرة أخرى لاستعادة نوافذها.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## المميزات

- **ثلاثة أوضاع قابلة للتبديل**
  1. **شاشة النافذة النشطة**: تصغير/استعادة الشاشة التي تحتوي على النافذة المركّز عليها فقط.
  2. **شاشة المؤشر**: تصغير/استعادة الشاشة الموجودة أسفل مؤشر الفأرة فقط.
  3. **افتراضي Windows**: تمرير `Win + D` للسلوك الأصلي لنظام Windows.
- **تجاوز تلقائي للشاشة الواحدة**: عند توصيل شاشة واحدة فقط، يعمل `Win + D` بشكل طبيعي عبر Windows.
- **استعادة ذكية**: يحافظ على التركيز على سطح المكتب بعد التصغير لتجنب التأثير على الشاشات الأخرى عند الضغط مجدداً.
- **30 لغة مدمجة**: يكتشف لغة عرض Windows تلقائياً (الإنجليزية كبديل افتراضي) مع إمكانية التبديل من الإعدادات.
- **علبة النظام وواجهة حديثة**: نقرة يسار لعرض/إخفاء الإعدادات؛ نقرة يمين لتبديل الوضع، الإيقاف المؤقت، فتح مجلد البرنامج، والتشغيل التلقائي.
- **محمول وخفيف**: مبني بلغة C++ الأصلية (Win32 API) ووقت تشغيل ثابت (`/MT`) بملف `.exe` واحد أقل من 1 ميجابايت. لا ينشئ `config.ini` إلا عند تغيير الإعدادات (يُحفظ بجانب `.exe` أو في `%APPDATA%\WinD-Plus\config.ini`).
- **التحقق من التحديثات**: يتحقق بصمت من GitHub Releases عند التشغيل ويعرض إشعاراً قابلاً للنقر عند توفر إصدار جديد.

## الاستخدام

1. قم بتنزيل `WinD-Plus.exe` من صفحة [Releases](https://github.com/ok365/WinD-Plus/releases) أو [الموقع الرسمي](https://it365.janqi.com/win-d-plus/).
2. شغّل `WinD-Plus.exe` مباشرة (لا يحتاج لتثبيت).
3. اختر وضع `Win + D` المفضل لديك من أيقونة علبة النظام أو نافذة الإعدادات.

## البناء من المصدر

المتطلبات:
- Windows (يوصى بـ 10 / 11؛ يدعم Windows 7+)
- CMake 3.20+
- MSVC (أدوات بناء Visual Studio)
- Node.js 22+ (لتحويل `assets/icon.svg` إلى `icon.ico` عبر `@resvg/resvg-js`)

```powershell
# 1. تحويل أيقونة SVG إلى ICO متعدد الأحجام
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. تهيئة وبناء نسخة Release (ربط ثابت /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

سيكون الملف الناتج في `build/WinD-Plus.exe`.

## الترخيص والإسناد

هذا المشروع مرخص بموجب **GNU General Public License v3.0 (GPL-3.0)** — راجع ملف [LICENSE](../LICENSE) للتفاصيل.

- الاستخدام التجاري مسموح به.
- أي تعديل أو إعادة توزيع (بما في ذلك الملفات التنفيذية) **يجب أن يبقى مفتوح المصدر تحت GPL-3.0** مع **الاحتفاظ بذكر المؤلف ورابط الموقع الرسمي**: https://it365.janqi.com/win-d-plus/
