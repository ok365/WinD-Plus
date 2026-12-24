[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | తెలుగు | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

మల్టీ-మానిటర్ సెటప్‌లలో **`Win + D`** ప్రవర్తనను అనుకూలీకరించే తేలికపాటి Windows యుటిలిటీ.

- **అధికారిక వెబ్‌సైట్**: https://it365.janqi.com/win-d-plus/
- **GitHub రిపోజిటరీ**: https://github.com/ok365/WinD-Plus

డిఫాల్ట్‌గా Windows లో `Win + D` నొక్కితే **అన్ని** మానిటర్లలోని విండోలు చిన్నవవుతాయి. **WinD-Plus** ద్వారా మీరు ప్రస్తుతం పని చేస్తున్న మానిటర్‌కు మాత్రమే `Win + D` పరిమితం చేసి, మళ్లీ నొక్కి వాటిని పునరుద్ధరించవచ్చు.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## ఫీచర్లు

- **మార్చగలిగే మూడు మోడ్‌లు**
  1. **యాక్టివ్ విండో మానిటర్**: ఫోకస్ ఉన్న విండో గల మానిటర్‌ను మాత్రమే చిన్నది చేస్తుంది/పునరుద్ధరిస్తుంది.
  2. **కర్సర్ మానిటర్**: మౌస్ కర్సర్ కింద ఉన్న మానిటర్‌ను మాత్రమే చిన్నది చేస్తుంది/పునరుద్ధరిస్తుంది.
  3. **Windows డిఫాల్ట్**: Windows అసలు `Win + D` ప్రవర్తనకు వదిలివేస్తుంది.
- **సింగిల్-మానిటర్ ఆటో-బైపాస్**: ఒకే మానిటర్ కనెక్ట్ అయి ఉన్నప్పుడు `Win + D` నేరుగా Windows ద్వారా పనిచేస్తుంది.
- **స్మార్ట్ రిస్టోర్**: చిన్నది చేసిన తర్వాత డెస్క్‌టాప్ ఫోకస్‌ను నిలుపుతుంది, కాబట్టి రెండవసారి `Win + D` నొక్కితే అదే మానిటర్ పునరుద్ధరించబడుతుంది.
- **30 అంతర్నిర్మిత భాషలు**: Windows భాషను స్వయంచాలకంగా గుర్తిస్తుంది (లేకపోతే ఇంగ్లీష్) మరియు సెట్టింగ్‌లలో మార్చుకోవచ్చు.
- **ట్రే & ఆధునిక UI**: ఎడమ క్లిక్‌తో సెట్టింగ్‌లను చూపండి/దాచండి; కుడి క్లిక్‌తో మోడ్ మార్పు, పాజ్, యాప్ ఫోల్డర్ తెరవడం మరియు స్టార్టప్ ఎంపికలు ఉంటాయి.
- **పోర్టబుల్ & చిన్నది**: నేటివ్ C++ (Win32 API) మరియు స్టాటిక్ `/MT` తో 1 MB లోపు సింగిల్ `.exe` ఫైల్. సెట్టింగ్ మార్చే వరకు `config.ini` సృష్టించబడదు (`.exe` పక్కన లేదా `%APPDATA%\WinD-Plus\config.ini` లో సేవ్ అవుతుంది).
- **అప్‌డేట్ తనిఖీ**: ప్రారంభంలో GitHub Releases ను నిశ్శబ్దంగా తనిఖీ చేసి, కొత్త వెర్షన్ ఉంటే నోటిఫికేషన్ చూపుతుంది.

## ఉపయోగించడం ఎలా

1. [Releases](https://github.com/ok365/WinD-Plus/releases) పేజీ లేదా [అధికారిక వెబ్‌సైట్](https://it365.janqi.com/win-d-plus/) నుండి `WinD-Plus.exe` డౌన్‌లోడ్ చేయండి.
2. `WinD-Plus.exe` రన్ చేయండి (ఇన్‌స్టాలేషన్ అవసరం లేదు).
3. సిస్టమ్ ట్రే ఐకాన్ లేదా సెట్టింగ్‌ల విండో నుండి మీకు నచ్చిన `Win + D` మోడ్‌ను ఎంచుకోండి.

## సోర్స్ కోడ్ నుండి బిల్డ్ చేయడం

అవసరాలు:
- Windows (10 / 11 సిఫార్సు; Windows 7+ మద్దతు)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (`@resvg/resvg-js` ద్వారా `assets/icon.svg` ను `icon.ico` గా మార్చడానికి)

```powershell
# 1. SVG ఐకాన్‌ను మల్టీ-సైజ్ ICO గా మార్చండి
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Release కాన్ఫిగర్ చేసి బిల్డ్ చేయండి (స్టాటిక్ /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

అవుట్‌పుట్ ఫైల్ `build/WinD-Plus.exe` వద్ద ఉంటుంది.

## లైసెన్స్ & ఆట్రిబ్యూషన్

ఈ ప్రాజెక్ట్ **GNU General Public License v3.0 (GPL-3.0)** కింద లైసెన్స్ పొందింది — వివరాల కోసం [LICENSE](../LICENSE) చూడండి.

- వాణిజ్య ఉపయోగం అనుమతించబడుతుంది.
- ఏదైనా మార్పు లేదా పునఃపంపిణీ (కంపైల్ చేసిన బైనరీలతో సహా) **GPL-3.0 కింద ఓపెన్ సోర్స్‌గా ఉండాలి** మరియు **అసలు ప్రాజెక్ట్ & అధికారిక వెబ్‌సైట్ లింక్‌ను కొనసాగించాలి**: https://it365.janqi.com/win-d-plus/
