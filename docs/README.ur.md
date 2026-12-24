[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | اردو | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

ملٹی مانیٹر سیٹ اپس پر **`Win + D`** شارٹ کٹ کے رویے کو حسبِ ضرورت بنانے والا ایک ہلکا پھلکا Windows ٹول۔

- **آفیشل ویب سائٹ**: https://it365.janqi.com/win-d-plus/
- **GitHub ریپوزٹری**: https://github.com/ok365/WinD-Plus

عام طور پر Windows میں `Win + D` دبانے سے **تمام** مانیٹرز کی ونڈوز چھوٹی ہو جاتی ہیں۔ **WinD-Plus** کی مدد سے آپ `Win + D` کو صرف اُس مانیٹر تک محدود کر سکتے ہیں جس پر آپ کام کر رہے ہیں اور دوبارہ دبا کر اسے بحال کر سکتے ہیں۔

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## خصوصیات

- **تین قابلِ تبدیلی موڈز**
  1. **فعال ونڈو مانیٹر**: صرف فوکس کی گئی ونڈو والے مانیٹر کو چھوٹا/بحال کرتا ہے۔
  2. **کرسر مانیٹر**: صرف ماؤس کرسر کے نیچے موجود مانیٹر کو چھوٹا/بحال کرتا ہے۔
  3. **Windows ڈیفالٹ**: `Win + D` کو Windows کے اصل رویے پر چھوڑ دیتا ہے۔
- **سنگل مانیٹر پر خودکار بائی پاس**: اگر صرف ایک مانیٹر جڑا ہو تو `Win + D` براہِ راست Windows سنبھالتا ہے۔
- **سمارٹ بحالی**: چھوٹا کرنے کے بعد ڈیسک ٹاپ پر فوکس برقرار رکھتا ہے تاکہ دوسری بار `Win + D` دبانے پر وہی مانیٹر بحال ہو۔
- **30 بلٹ ان زبانیں**: Windows کی زبان خودکار طریقے سے پہچانتا ہے (عدم دستیابی پر انگریزی) اور سیٹنگز سے تبدیل کی جا سکتی ہے۔
- **سسٹم ٹرے اور جدید UI**: بائیں کلک سے سیٹنگز دکھائیں/چھپائیں؛ دائیں کلک سے موڈ بدلیں، موقوف کریں، ایپ فولڈر کھولیں یا اسٹارٹ اپ سیٹ کریں۔
- **پورٹیبل اور مختصر**: مقامی C++ (Win32 API) اور سٹیٹک `/MT` کے ساتھ 1 MB سے کم کی ایک `.exe` فائل۔ جب تک کوئی سیٹنگ تبدیل نہ کی جائے `config.ini` نہیں بنتی (`.exe` کے پاس یا `%APPDATA%\WinD-Plus\config.ini` میں محفوظ ہوتی ہے)۔
- **اپ ڈیٹ چیک**: شروع ہوتے وقت خاموشی سے GitHub Releases چیک کرتا ہے اور نیا ورژن آنے پر اطلاع دیتا ہے۔

## استعمال کا طریقہ

1. [Releases](https://github.com/ok365/WinD-Plus/releases) صفحے یا [آفیشل ویب سائٹ](https://it365.janqi.com/win-d-plus/) سے `WinD-Plus.exe` ڈاؤن لوڈ کریں۔
2. `WinD-Plus.exe` چلائیں (انسٹالیشن کی ضرورت نہیں)۔
3. سسٹم ٹرے آئیکن یا سیٹنگز ونڈو سے اپنا پسندیدہ `Win + D` موڈ منتخب کریں۔

## سورس کوڈ سے بلڈ کرنا

ضروریات:
- Windows (10 / 11 تجویز کردہ؛ Windows 7+ کی سپورٹ)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (`@resvg/resvg-js` کے ذریعے `assets/icon.svg` کو `icon.ico` میں تبدیل کرنے کے لیے)

```powershell
# 1. SVG آئیکن کو ملٹی سائز ICO میں تبدیل کریں
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Release کنفیگر اور بلڈ کریں (سٹیٹک /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

تیار فائل `build/WinD-Plus.exe` پر ہو گی۔

## لائسنس اور انتساب

یہ پروجیکٹ **GNU General Public License v3.0 (GPL-3.0)** کے تحت لائسنس یافتہ ہے — تفصیلات کے لیے [LICENSE](../LICENSE) دیکھیں۔

- تجارتی استعمال کی اجازت ہے۔
- کسی بھی ترمیم یا دوبارہ تقسیم (بشمول مرتب شدہ بائنریز) **کو GPL-3.0 کے تحت اوپن سورس رہنا ہوگا** اور **اصل پروجیکٹ و آفیشل ویب سائٹ کا حوالہ برقرار رکھنا ہوگا**: https://it365.janqi.com/win-d-plus/
