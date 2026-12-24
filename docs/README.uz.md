[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | Oʻzbekcha | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Koʻp monitorli tizimlarda **`Win + D`** tugmalar birikmasining ishlashini moslashtiruvchi yengil Windows dasturi.

- **Rasmiy veb-sayt**: https://it365.janqi.com/win-d-plus/
- **GitHub ombori**: https://github.com/ok365/WinD-Plus

Odatiy boʻlib Windows'da `Win + D` bosilganda **barcha** monitorlardagi oynalar yigʻiladi. **WinD-Plus** yordamida `Win + D` taʼsirini faqat oʻzingiz ishlayotgan monitor bilan cheklashingiz va qayta bosib tiklashingiz mumkin.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Imkoniyatlar

- **Almashtiriladigan uchta rejim**
  1. **Faol oyna monitori**: Faqat fokuslangan oyna joylashgan monitorni yigʻadi/tiklaydi.
  2. **Kursor monitori**: Faqat sichqoncha kursori ostidagi monitorni yigʻadi/tiklaydi.
  3. **Windows standarti**: `Win + D` ni Windows'ning asl holatiga uzatadi.
- **Yagona monitorda avtomatik oʻtkazib yuborish**: Faqat bitta monitor ulangan boʻlsa, `Win + D` Windows orqali ishlaydi.
- **Aqlli tiklash**: Yigʻilgandan keyin fokusni ish stolida saqlab qoladi, shunda ikkinchi `Win + D` bosilganda oʻsha monitor tiklanadi.
- **30 ta oʻrnatilgan til**: Windows tilini avtomatik aniqlaydi (qoʻllab-quvvatlanmasa inglizcha) va sozlamalarda oʻzgartirish mumkin.
- **Trey va zamonaviy interfeys**: Chap tugma bilan sozlamalarni ochish/yashirish; oʻng tugma bilan rejim tanlash, pauza, dastur papkasini ochish va avtoyuklash.
- **Portativ va ixcham**: Sof C++ (Win32 API) va statik (`/MT`) bilan tuzilgan 1 MB dan kichik yagona `.exe`. Sozlamalar oʻzgartirilmaguncha `config.ini` yaratilmaydi (`.exe` yonida yoki `%APPDATA%\WinD-Plus\config.ini` da saqlanadi).
- **Yangilanishni tekshirish**: Ishga tushganda GitHub Releases'ni jim tekshiradi va yangi versiya boʻlsa xabar beradi.

## Foydalanish

1. `WinD-Plus.exe` ni [Releases](https://github.com/ok365/WinD-Plus/releases) sahifasidan yoki [rasmiy saytdan](https://it365.janqi.com/win-d-plus/) yuklab oling.
2. `WinD-Plus.exe` ni ishga tushiring (oʻrnatish talab qilinmaydi).
3. Tizim treyi belgisi yoki sozlamalar oynasi orqali kerakli rejimni tanlang.

## Manba koddan yigʻish

Talablar:
- Windows (10 / 11 tavsiya etiladi; Windows 7+ qoʻllab-quvvatlanadi)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (`@resvg/resvg-js` orqali `assets/icon.svg` ni `icon.ico` ga aylantirish uchun)

```powershell
# 1. SVG belgisini koʻp oʻlchamli ICO ga aylantirish
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Release versiyasini sozlash va yigʻish (statik /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Tayyor fayl `build/WinD-Plus.exe` manzilida boʻladi.

## Litsenziya va mualliflik

Ushbu loyiha **GNU General Public License v3.0 (GPL-3.0)** litsenziyasi ostida tarqatiladi — batafsil [LICENSE](../LICENSE) faylida.

- Tijoriy foydalanishga ruxsat beriladi.
- Har qanday oʻzgartirish yoki qayta tarqatish (kompilyatsiya qilingan fayllar ham) **GPL-3.0 ostida ochiq kodli boʻlib qolishi** va **asl loyiha hamda rasmiy veb-sayt havolasini saqlashi shart**: https://it365.janqi.com/win-d-plus/
