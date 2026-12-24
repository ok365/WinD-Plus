[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | हिन्दी | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

मल्टी-मॉनिटर सेटअप पर **`Win + D`** के व्यवहार को कस्टमाइज़ करने वाला एक हल्का Windows टूल।

- **आधिकारिक वेबसाइट**: https://it365.janqi.com/win-d-plus/
- **GitHub रिपॉज़िटरी**: https://github.com/ok365/WinD-Plus

डिफ़ॉल्ट रूप से Windows में `Win + D` दबाने पर **सभी** मॉनिटर की विंडो मिनिमाइज़ हो जाती हैं। **WinD-Plus** के ज़रिए आप `Win + D` को केवल अपने वर्तमान मॉनिटर तक सीमित रख सकते हैं और दोबारा दबाकर उन्हें वापस ला सकते हैं।

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## मुख्य विशेषताएँ

- **तीन बदलने योग्य मोड**
  1. **सक्रिय विंडो मॉनिटर**: केवल फ़ोकस की गई विंडो वाले मॉनिटर को मिनिमाइज़/रीस्टोर करता है।
  2. **कर्सर मॉनिटर**: केवल माउस कर्सर के नीचे स्थित मॉनिटर को मिनिमाइज़/रीस्टोर करता है।
  3. **Windows डिफ़ॉल्ट**: `Win + D` को सामान्य Windows व्यवहार पर छोड़ देता है।
- **सिंगल-मॉनिटर ऑटो-बाईपास**: जब केवल एक मॉनिटर जुड़ा हो, तो `Win + D` सीधे Windows द्वारा हैंडल होता है।
- **स्मार्ट रीस्टोर**: मिनिमाइज़ करने के बाद डेस्कटॉप फ़ोकस बनाए रखता है ताकि दूसरी बार `Win + D` दबाने पर वही मॉनिटर रीस्टोर हो।
- **30 अंतर्निहित भाषाएँ**: Windows की भाषा अपने आप पहचानता है (असमर्थित होने पर अंग्रेज़ी) और सेटिंग्स में बदला जा सकता है।
- **ट्रे और आधुनिक UI**: बायाँ क्लिक से सेटिंग्स खोलें/छिपाएँ; दायाँ क्लिक से मोड बदलें, रोकें, ऐप फ़ोल्डर खोलें या स्टार्टअप सेट करें।
- **पोर्टेबल और छोटा**: नेटिव C++ (Win32 API) और स्टैटिक `/MT` के साथ 1 MB से कम का सिंगल `.exe`। बदलाव करने पर ही `config.ini` बनता है (`.exe` के पास या `%APPDATA%\WinD-Plus\config.ini` में)।
- **अपडेट जांच**: स्टार्टअप पर चुपचाप GitHub Releases की जांच करता है और नया वर्ज़न आने पर सूचना दिखाता है।

## उपयोग कैसे करें

1. [Releases](https://github.com/ok365/WinD-Plus/releases) पेज या [आधिकारिक वेबसाइट](https://it365.janqi.com/win-d-plus/) से `WinD-Plus.exe` डाउनलोड करें।
2. `WinD-Plus.exe` चलाएँ (इंस्टॉलेशन की आवश्यकता नहीं)।
3. सिस्टम ट्रे या सेटिंग्स विंडो से अपना पसंदीदा `Win + D` मोड चुनें।

## सोर्स से बिल्ड करें

आवश्यकताएँ:
- Windows (10 / 11 अनुशंसित; Windows 7+ समर्थित)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (`@resvg/resvg-js` द्वारा `assets/icon.svg` को `icon.ico` में बदलने हेतु)

```powershell
# 1. SVG आइकन को मल्टी-साइज़ ICO में बदलें
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Release कॉन्फ़िगर और बिल्ड करें (स्टैटिक /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

आउटपुट बाइनरी `build/WinD-Plus.exe` पर बनेगी।

## लाइसेंस और श्रेय

यह प्रोजेक्ट **GNU General Public License v3.0 (GPL-3.0)** के अंतर्गत लाइसेंस प्राप्त है — विवरण के लिए [LICENSE](../LICENSE) देखें।

- व्यावसायिक उपयोग की अनुमति है।
- किसी भी संशोधन या पुनर्वितरण (संकलित बाइनरी सहित) **को GPL-3.0 के तहत ओपन-सोर्स रहना होगा** और **मूल प्रोजेक्ट व आधिकारिक वेबसाइट का श्रेय बनाए रखना होगा**: https://it365.janqi.com/win-d-plus/
