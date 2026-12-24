[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | Kiswahili | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Zana nyepesi ya Windows inayobadilisha tabia ya mkato wa **`Win + D`** kwenye mifumo yenye skrini nyingi.

- **Tovuti Rasmi**: https://it365.janqi.com/win-d-plus/
- **Hazina ya GitHub**: https://github.com/ok365/WinD-Plus

Kwa chaguo-msingi, kubonyeza `Win + D` kwenye Windows hupunguza madirisha kwenye skrini **zote**. **WinD-Plus** hukuwezesha kudhibiti `Win + D` kwa skrini unayofanyia kazi pekee na kuyarejesha kwa kubonyeza tena.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Vipengele

- **Hali Tatu za Kubadilisha**
  1. **Skrini ya Dirisha Amilifu**: Hupunguza/hurejesha skrini yenye dirisha linalolengwa pekee.
  2. **Skrini ya Kielekezi**: Hupunguza/hurejesha skrini iliyo chini ya kielekezi cha kipanya pekee.
  3. **Chaguo-msingi la Windows**: Hupitisha `Win + D` kwa tabia ya kawaida ya Windows.
- **Kuruka Kiotomatiki kwa Skrini Moja**: Ikiwa skrini moja tu imeunganishwa, `Win + D` hutumika moja kwa moja kupitia Windows.
- **Urejeshaji Mahiri**: Huhifadhi lengo kwenye eneo-kazi baada ya kupunguza ili kubonyeza tena `Win + D` kurejeshe skrini hiyo hiyo.
- **Lugha 30 Ndani Yake**: Hutambua lugha ya Windows kiotomatiki (Kiingereza kama mbadala) na inaweza kubadilishwa kwenye mipangilio.
- **Trei na UI ya Kisasa**: Bofya kushoto kufungua/kuficha mipangilio; bofya kulia kubadili hali, kusitisha, kufungua folda au kuanza na Windows.
- **Inayobebeka na Ndogo**: Imejengwa kwa C++ asilia (Win32 API) na `/MT` tuli, faili moja ya `.exe` chini ya MB 1. Hakuna `config.ini` inayoundwa hadi ubadilishe mpangilio (huhifadhiwa karibu na `.exe` au `%APPDATA%\WinD-Plus\config.ini`).
- **Ukaguzi wa Sasisho**: Hukagua GitHub Releases kimyakimya na kuonyesha arifa toleo jipya linapopatikana.

## Matumizi

1. Pakua `WinD-Plus.exe` kutoka [Releases](https://github.com/ok365/WinD-Plus/releases) au [Tovuti Rasmi](https://it365.janqi.com/win-d-plus/).
2. Endesha `WinD-Plus.exe` (haihitaji usakinishaji).
3. Chagua hali unayopendelea kutoka kwenye aikoni ya trei au dirisha la mipangilio.

## Kujenga kutoka Chanzo

Mahitaji:
- Windows (10 / 11 inapendekezwa; inasaidia Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (kwa kubadilisha `assets/icon.svg` kuwa `icon.ico` kupitia `@resvg/resvg-js`)

```powershell
# 1. Badilisha aikoni ya SVG kuwa ICO ya ukubwa mbalimbali
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Sanidi na ujenge Release (/MT tuli)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Faili itapatikana katika `build/WinD-Plus.exe`.

## Leseni na Utambuzi

Mradi huu umepewa leseni chini ya **GNU General Public License v3.0 (GPL-3.0)** — angalia [LICENSE](../LICENSE) kwa maelezo.

- Matumizi ya kibiashara yanaruhusiwa.
- Mabadiliko yoyote au usambazaji upya (pamoja na faili zilizoundwa) **lazima yabaki chanzo-wazi chini ya GPL-3.0** na **kuhifadhi utambuzi wa mwandishi asilia na tovuti rasmi**: https://it365.janqi.com/win-d-plus/
