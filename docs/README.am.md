[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | አማርኛ | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

በብዙ ማሳያዎች ላይ የ **`Win + D`** አቋራጭ ባህሪን የሚያስተካክል ቀላል የ Windows መሣሪያ።

- **ይፋዊ ድረ-ገጽ**: https://it365.janqi.com/win-d-plus/
- **GitHub ማከማቻ**: https://github.com/ok365/WinD-Plus

በነባሪነት በ Windows ላይ `Win + D` ሲጫኑ በ**ሁሉም** ማሳያዎች ላይ ያሉ መስኮቶች ይቀንሳሉ። **WinD-Plus** `Win + D` ን በሚሰሩበት ማሳያ ላይ ብቻ እንዲተገበር እና ሲጫኑ እንደገና እንዲመለስ ያስችልዎታል።

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## ዋና ባህሪያት

- **ሶስት የሚቀያየሩ ሁነታዎች**
  1. **የነቃ መስኮት ማሳያ**: ትኩረት ያለበት መስኮት ያለበትን ማሳያ ብቻ ያሳንሳል/ይመልሳል።
  2. **የጠቋሚ ማሳያ**: ከመዳፊያው በታች ያለውን ማሳያ ብቻ ያሳንሳል/ይመልሳል።
  3. **የ Windows ነባሪ**: `Win + D` ን ወደ መደበኛው የ Windows ባህሪ ያሳልፋል።
- **ለነጠላ ማሳያ ራስ-ሰር ማለፊያ**: አንድ ማሳያ ብቻ ከተገናኘ `Win + D` በቀጥታ በ Windows ይስተናገዳል።
- **ብልህ መመለስ**: ካሳነሱ በኋላ ትኩረቱን በዴስክቶፕ ላይ ስለሚያቆይ ሁለተኛው `Win + D` ያንኑ ማሳያ ይመልሳል።
- **30 አብሮገነብ ቋንቋዎች**: የ Windows ቋንቋን በራስ-ሰር ይለያል (ካልተደገፈ እንግሊዝኛ) እና ከቅንብሮች መቀየር ይቻላል።
- **ትሪ እና ዘመናዊ ገጽታ**: ግራ ጠቅታ ቅንብሮችን ያሳያል/ይደብቃል፤ ቀኝ ጠቅታ ሁነታ መቀየር፣ ማቆም፣ አቃፊ መክፈት እና ከ Windows ጋር ማስጀመር ይሰጣል።
- **ተንቀሳቃሽ እና ትንሽ**: በ C++ (Win32 API) እና ስታቲክ `/MT` የተገነባ ከ 1 ሜባ በታች ነጠላ `.exe`። ቅንብር ካልቀየሩ `config.ini` አይፈጠርም (ከ `.exe` ጎን ወይም `%APPDATA%\WinD-Plus\config.ini` ውስጥ ይቀመጣል)።
- **የዝማኔ ፍተሻ**: ሲጀምር GitHub Releases ን በጸጥታ ይፈትሻል እና አዲስ ስሪት ካለ ያሳውቃል።

## አጠቃቀም

1. `WinD-Plus.exe` ን ከ [Releases](https://github.com/ok365/WinD-Plus/releases) ወይም ከ[ይፋዊው ድረ-ገጽ](https://it365.janqi.com/win-d-plus/) ያውርዱ።
2. `WinD-Plus.exe` ን ያስጀምሩ (መጫን አያስፈልግም)።
3. ከስርዓት ትሪው ወይም ከቅንብሮች መስኮቱ የሚፈልጉትን `Win + D` ሁነታ ይምረጡ።

## ከምንጭ ኮድ መገንባት

መስፈርቶች:
- Windows (10 / 11 ይመከራል፤ Windows 7+ ይደግፋል)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (`assets/icon.svg` ን በ `@resvg/resvg-js` ወደ `icon.ico` ለመቀየር)

```powershell
# 1. SVG አዶን ወደ ባለብዙ መጠን ICO ቀይር
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Release አዋቅር እና ገንባ (ስታቲክ /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

የተገነባው ፋይል `build/WinD-Plus.exe` ላይ ይገኛል።

## ፈቃድ እና እውቅና

ይህ ፕሮጀክት በ **GNU General Public License v3.0 (GPL-3.0)** ፈቃድ ስር ነው — ለዝርዝር [LICENSE](../LICENSE) ን ይመልከቱ።

- ለንግድ አገልግሎት መጠቀም ይፈቀዳል።
- ማንኛውም ማሻሻያ ወይም ዳግም ማሰራጨት (የተገነቡ ፋይሎችን ጨምሮ) **በ GPL-3.0 ስር ክፍት ምንጭ ሆኖ መቆየት** እና **የዋናውን ፕሮጀክት እና ይፋዊ ድረ-ገጽ እውቅና መጠበቅ አለበት**: https://it365.janqi.com/win-d-plus/
