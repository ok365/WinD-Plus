[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | বাংলা

# WinD-Plus (`WinD-Plus.exe`)

মাল্টি-মনিটর সেটআপে **`Win + D`** শর্টকাটের আচরণ কাস্টমাইজ করার একটি হালকা Windows ইউটিলিটি।

- **অফিশিয়াল ওয়েবসাইট**: https://it365.janqi.com/win-d-plus/
- **GitHub রিপোজিটরি**: https://github.com/ok365/WinD-Plus

ডিফল্টভাবে Windows-এ `Win + D` চাপলে **সব** মনিটরের উইন্ডো মিনিমাইজ হয়। **WinD-Plus** আপনাকে কেবল আপনার কাজের মনিটরটিতে `Win + D` সীমাবদ্ধ করতে এবং পুনরায় চেপে সেগুলো ফিরিয়ে আনতে দেয়।

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## বৈশিষ্ট্যসমূহ

- **পরিবর্তনযোগ্য তিনটি মোড**
  1. **সক্রিয় উইন্ডো মনিটর**: শুধুমাত্র ফোকাস থাকা উইন্ডোর মনিটরটি মিনিমাইজ/রিস্টোর করে।
  2. **কার্সার মনিটর**: শুধুমাত্র মাউস কার্সারের নিচের মনিটরটি মিনিমাইজ/রিস্টোর করে।
  3. **Windows ডিফল্ট**: `Win + D`-কে Windows-এর নিজস্ব আচরণে ছেড়ে দেয়।
- **একক মনিটরে স্বয়ংক্রিয় বাইপাস**: শুধুমাত্র একটি মনিটর যুক্ত থাকলে `Win + D` সরাসরি Windows দ্বারা পরিচালিত হয়।
- **স্মার্ট রিস্টোর**: মিনিমাইজ করার পর ডেস্কটপে ফোকাস ধরে রাখে যাতে দ্বিতীয়বার `Win + D` চাপলে সেই মনিটরই ফিরে আসে।
- **৩০টি অন্তর্নির্মিত ভাষা**: স্বয়ংক্রিয়ভাবে Windows-এর ভাষা শনাক্ত করে (সমর্থিত না হলে ইংরেজি) এবং সেটিংস থেকে পরিবর্তন করা যায়।
- **সিস্টেম ট্রে ও আধুনিক UI**: বাম ক্লিকে সেটিংস দেখান/লুকান; ডান ক্লিকে মোড পরিবর্তন, বিরতি, অ্যাপ ফোল্ডার খোলা ও স্টার্টআপ সেট করা যায়।
- **পোর্টেবল ও ছোট**: নেটিভ C++ (Win32 API) এবং স্ট্যাটিক `/MT` দিয়ে তৈরি ১ MB-এর কম একক `.exe`। সেটিংস পরিবর্তন না করা পর্যন্ত `config.ini` তৈরি হয় না (`.exe`-এর পাশে বা `%APPDATA%\WinD-Plus\config.ini`-তে সংরক্ষিত হয়)।
- **আপডেট যাচাই**: চালু হওয়ার সময় নীরবে GitHub Releases যাচাই করে এবং নতুন সংস্করণ থাকলে বিজ্ঞপ্তি দেখায়।

## ব্যবহারবিধি

1. [Releases](https://github.com/ok365/WinD-Plus/releases) পেজ বা [অফিশিয়াল ওয়েবসাইট](https://it365.janqi.com/win-d-plus/) থেকে `WinD-Plus.exe` ডাউনলোড করুন।
2. `WinD-Plus.exe` চালু করুন (ইনস্টলেশনের প্রয়োজন নেই)।
3. সিস্টেম ট্রে আইকন বা সেটিংস উইন্ডো থেকে পছন্দের `Win + D` মোড নির্বাচন করুন।

## সোর্স কোড থেকে বিল্ড

প্রয়োজনীয়তা:
- Windows (10 / 11 প্রস্তাবিত; Windows 7+ সমর্থিত)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (`@resvg/resvg-js` দিয়ে `assets/icon.svg`-কে `icon.ico`-তে রূপান্তর করতে)

```powershell
# 1. SVG আইকনকে মাল্টি-সাইজ ICO-তে রূপান্তর করুন
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Release কনফিগার ও বিল্ড করুন (স্ট্যাটিক /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

আউটপুট ফাইল `build/WinD-Plus.exe`-তে তৈরি হবে।

## লাইসেন্স ও স্বীকৃতি

এই প্রকল্পটি **GNU General Public License v3.0 (GPL-3.0)**-এর অধীনে লাইসেন্সপ্রাপ্ত — বিস্তারিত জানতে [LICENSE](../LICENSE) দেখুন।

- বাণিজ্যিক ব্যবহার অনুমোদিত।
- যেকোনো পরিবর্তন বা পুনঃবিতরণ (কম্পাইল করা বাইনারিসহ) **GPL-3.0-এর অধীনে ওপেন-সোর্স থাকতে হবে** এবং **মূল প্রকল্প ও অফিশিয়াল ওয়েবসাইটের স্বীকৃতি বজায় রাখতে হবে**: https://it365.janqi.com/win-d-plus/
