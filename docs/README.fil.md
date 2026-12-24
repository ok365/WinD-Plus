[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | Filipino | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Isang magaan na utility sa Windows na nagko-customize ng kilos ng **`Win + D`** sa mga multi-monitor setup.

- **Opisyal na Website**: https://it365.janqi.com/win-d-plus/
- **GitHub Repository**: https://github.com/ok365/WinD-Plus

Bilang default, ang pagpindot ng `Win + D` sa Windows ay nagmi-minimize ng mga window sa **lahat** ng monitor. Pinapayagan ka ng **WinD-Plus** na limitahan ang `Win + D` sa monitor lamang na ginagamit mo at ibalik ito sa muling pagpindot.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Mga Tampok

- **Tatlong Mapagpipiliang Mode**
  1. **Monitor ng Aktibong Window**: Nagmi-minimize/nagbabalik lamang sa monitor na may naka-focus na window.
  2. **Monitor ng Cursor**: Nagmi-minimize/nagbabalik lamang sa monitor sa ilalim ng mouse cursor.
  3. **Default ng Windows**: Pinapadaan ang `Win + D` sa native na kilos ng Windows.
- **Auto-Bypass sa Iisang Monitor**: Kapag isang monitor lang ang nakakonekta, direktang pinapasa ang `Win + D` sa Windows.
- **Smart Restore**: Pinapanatili ang focus sa desktop pagkatapos mag-minimize upang maibalik ang tamang monitor sa pangalawang pagpindot.
- **30 Built-in na Wika**: Awtomatikong tinutukoy ang wika ng Windows (English bilang fallback) at maaaring palitan sa settings.
- **Tray at Modernong UI**: Left-click upang ipakita/itago ang settings; right-click para sa pagpalit ng mode, pag-pause, pagbukas ng app folder, at startup.
- **Portable at Maliit**: Gawa sa native C++ (Win32 API) at static `/MT` runtime, iisang `.exe` na wala pang 1 MB. Walang nililikhang `config.ini` hangga't walang binabagong setting (naka-save katabi ng `.exe` o sa `%APPDATA%\WinD-Plus\config.ini`).
- **Update Check**: Tahimik na chine-check ang GitHub Releases sa pagbukas at nagpapakita ng clickable na abiso kung may bagong bersyon.

## Paggamit

1. I-download ang `WinD-Plus.exe` mula sa [Releases](https://github.com/ok365/WinD-Plus/releases) o sa [Opisyal na Website](https://it365.janqi.com/win-d-plus/).
2. Patakbuhin ang `WinD-Plus.exe` (hindi kailangan ng installation).
3. Piliin ang nais na `Win + D` mode gamit ang system tray icon o settings window.

## Pag-build mula sa Source

Mga Kinakailangan:
- Windows (10 / 11 inirerekomenda; gumagana sa Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (para i-convert ang `assets/icon.svg` sa `icon.ico` gamit ang `@resvg/resvg-js`)

```powershell
# 1. I-convert ang SVG icon sa multi-size ICO
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. I-configure at i-build ang Release (static /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Makikita ang output file sa `build/WinD-Plus.exe`.

## Lisensya at Pagkilala

Ang proyektong ito ay lisensyado sa ilalim ng **GNU General Public License v3.0 (GPL-3.0)** — tingnan ang [LICENSE](../LICENSE) para sa detalye.

- Pinapayagan ang komersyal na paggamit.
- Ang anumang pagbabago o muling pamamahagi (kabilang ang mga compiled binary) **ay dapat manatiling open-source sa ilalim ng GPL-3.0** at **panatilihin ang pagkilala** sa orihinal na proyekto at opisyal na website: https://it365.janqi.com/win-d-plus/
