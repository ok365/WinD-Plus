[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | فارسی | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

یک ابزار سبک برای ویندوز جهت شخصی‌سازی عملکرد میانبر **`Win + D`** در سیستم‌های چندنمایشگره.

- **وب‌سایت رسمی**: https://it365.janqi.com/win-d-plus/
- **مخزن GitHub**: https://github.com/ok365/WinD-Plus

به‌طور پیش‌فرض، فشردن `Win + D` در ویندوز پنجره‌های **همه** نمایشگرها را کوچک می‌کند. **WinD-Plus** به شما امکان می‌دهد `Win + D` را فقط به نمایشگری که در آن کار می‌کنید محدود کرده و با فشردن مجدد پنجره‌ها را بازیابی کنید.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## امکانات

- **سه حالت قابل تغییر**
  1. **نمایشگر پنجره فعال**: فقط نمایشگر دارای پنجره فعال را کوچک یا بازیابی می‌کند.
  2. **نمایشگر نشانگر**: فقط نمایشگر زیر نشانگر ماوس را کوچک یا بازیابی می‌کند.
  3. **پیش‌فرض ویندوز**: عملکرد اصلی ویندوز را حفظ می‌کند.
- **عبور خودکار در تک‌نمایشگر**: اگر فقط یک نمایشگر متصل باشد، `Win + D` مستقیماً توسط ویندوز پردازش می‌شود.
- **بازیابی هوشمند**: پس از کوچک‌کردن، فوکوس را روی دسکتاپ نگه می‌دارد تا با فشردن مجدد، همان نمایشگر بازیابی شود.
- **۳۰ زبان داخلی**: زبان ویندوز را به‌طور خودکار تشخیص می‌دهد (انگلیسی به‌عنوان پیش‌فرض) و در تنظیمات قابل تغییر است.
- **سینی سیستم و رابط مدرن**: کلیک چپ برای نمایش/مخفی کردن تنظیمات؛ کلیک راست برای تغییر حالت، توقف موقت، باز کردن پوشه برنامه و اجرا در شروع ویندوز.
- **قابل حمل و کم‌حجم**: ساخته‌شده با C++ بومی (Win32 API) و زمان اجرای استاتیک (`/MT`) در یک فایل `.exe` زیر ۱ مگابایت. تا زمانی که تنظیمی را تغییر ندهید فایل `config.ini` ایجاد نمی‌شود (کنار `.exe` یا در `%APPDATA%\WinD-Plus\config.ini` ذخیره می‌شود).
- **بررسی به‌روزرسانی**: هنگام اجرا به‌صورت بی‌صدا GitHub Releases را بررسی کرده و در صورت وجود نسخه جدید اطلاع‌رسانی می‌کند.

## روش استفاده

1. فایل `WinD-Plus.exe` را از صفحه [Releases](https://github.com/ok365/WinD-Plus/releases) یا [وب‌سایت رسمی](https://it365.janqi.com/win-d-plus/) دانلود کنید.
2. `WinD-Plus.exe` را اجرا کنید (بدون نیاز به نصب).
3. از طریق آیکون سینی سیستم یا پنجره تنظیمات حالت دلخواه خود را انتخاب کنید.

## کامپایل از سورس

پیش‌نیازها:
- Windows (۱۰ / ۱۱ توصیه می‌شود؛ سازگار با ویندوز ۷ به بالا)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (برای تبدیل `assets/icon.svg` به `icon.ico` با `@resvg/resvg-js`)

```powershell
# 1. تبدیل آیکون SVG به ICO چنداندازه
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. پیکربندی و ساخت نسخه Release (استاتیک /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

فایل خروجی در مسیر `build/WinD-Plus.exe` ساخته می‌شود.

## مجوز و ذکر منبع

این پروژه تحت مجوز **GNU General Public License v3.0 (GPL-3.0)** منتشر شده است — برای جزئیات فایل [LICENSE](../LICENSE) را ببینید.

- استفاده تجاری مجاز است.
- هرگونه تغییر یا بازتوزیع (از جمله فایل‌های باینری کامپایل‌شده) **باید تحت GPL-3.0 متن‌باز باقی بماند** و **نام پروژه اصلی و لینک وب‌سایت رسمی حفظ شود**: https://it365.janqi.com/win-d-plus/
