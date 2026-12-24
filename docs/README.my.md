[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | မြန်မာဘာသာ | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

မော်နီတာများစွာ ချိတ်ဆက်ထားသော Windows စနစ်များတွင် **`Win + D`** ဖြတ်လမ်းခလုတ်၏ အမူအကျင့်ကို စိတ်ကြိုက်ပြင်ဆင်နိုင်သော ပေါ့ပါးသည့် Windows အသုံးချပရိုဂရမ်တစ်ခုဖြစ်သည်။

- **တရားဝင် ဝဘ်ဆိုက်**: https://it365.janqi.com/win-d-plus/
- **GitHub Repository**: https://github.com/ok365/WinD-Plus

Windows တွင် ပုံမှန်အားဖြင့် `Win + D` နှိပ်ပါက မော်နီတာ**အားလုံး**ရှိ ဝင်းဒိုးများကို ချုံ့ပစ်ပါသည်။ **WinD-Plus** ဖြင့် သင်လက်ရှိအသုံးပြုနေသော မော်နီတာတစ်ခုတည်းကိုသာ Desktop သို့ပြောင်းနိုင်ပြီး ထပ်မံနှိပ်၍ ပြန်ဖော်နိုင်ပါသည်။

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## အဓိက လုပ်ဆောင်ချက်များ

- **ပြောင်းလဲအသုံးပြုနိုင်သော မုဒ် ၃ မျိုး**
  1. **လက်ရှိဝင်းဒိုး မော်နီတာ**: အာရုံစိုက်ထားသော ဝင်းဒိုးရှိသည့် မော်နီတာကိုသာ ချုံ့မည်/ပြန်ဖော်မည်။
  2. **ကာဆာ မော်နီတာ**: မောက်စ်ကာဆာအောက်ရှိ မော်နီတာကိုသာ ချုံ့မည်/ပြန်ဖော်မည်။
  3. **Windows မူလအတိုင်း**: Windows ၏ မူလ `Win + D` အတိုင်း လုပ်ဆောင်မည်။
- **မော်နီတာတစ်ခုတည်းဖြစ်ပါက အလိုအလျောက် ကျော်ဖြတ်ခြင်း**: မော်နီတာ ၁ လုံးသာ ချိတ်ဆက်ထားပါက Windows မူလအတိုင်း တိုက်ရိုက်အလုပ်လုပ်ပါသည်။
- **စမတ်ကျကျ ပြန်လည်ဖော်ခြင်း**: ချုံ့ပြီးနောက် Desktop တွင် Focus ကို ထိန်းထားပေးသဖြင့် ဒုတိယအကြိမ် `Win + D` နှိပ်ရာတွင် အခြားမော်နီတာကို မထိခိုက်စေပါ။
- **ဘာသာစကား ၃၀ ပါဝင်ခြင်း**: Windows စနစ်ဘာသာစကားကို အလိုအလျောက် သိရှိပြီး (မပါဝင်ပါက အင်္ဂလိပ်) ဆက်တင်မှ ပြောင်းလဲနိုင်ပါသည်။
- **Tray နှင့် ခေတ်မီ UI**: ဘယ်ကလစ်ဖြင့် ဆက်တင်ပြ/ဝှက်နိုင်ပြီး ညာကလစ်ဖြင့် မုဒ်ပြောင်းခြင်း၊ ခေတ္တရပ်ခြင်း၊ ဖိုင်တွဲဖွင့်ခြင်းနှင့် Windows စတင်ချိန် ဖွင့်ခြင်းတို့ ပြုလုပ်နိုင်သည်။
- **သယ်ဆောင်ရလွယ်ကူပြီး သေးငယ်ခြင်း**: Native C++ (Win32 API) နှင့် Static `/MT` ဖြင့် တည်ဆောက်ထားသော 1 MB အောက် ဖိုင်တစ်ခုတည်း `.exe` ဖြစ်သည်။ ဆက်တင်မပြောင်းမချင်း `config.ini` မဖန်တီးပါ (`.exe` ဘေး သို့မဟုတ် `%APPDATA%\WinD-Plus\config.ini` တွင် သိမ်းဆည်းသည်)။
- **အပ်ဒိတ်စစ်ဆေးခြင်း**: စတင်ချိန်တွင် GitHub Releases ကို တိတ်တဆိတ် စစ်ဆေးပြီး ဗားရှင်းအသစ်ရှိပါက အသိပေးချက်ပြသပါသည်။

## အသုံးပြုပုံ

1. [Releases](https://github.com/ok365/WinD-Plus/releases) စာမျက်နှာ သို့မဟုတ် [တရားဝင် ဝဘ်ဆိုက်](https://it365.janqi.com/win-d-plus/) မှ `WinD-Plus.exe` ကို ဒေါင်းလုဒ်လုပ်ပါ။
2. `WinD-Plus.exe` ကို ဖွင့်ပါ (တပ်ဆင်ရန် မလိုပါ)။
3. System Tray အိုင်ကွန် သို့မဟုတ် ဆက်တင်ဝင်းဒိုးမှ နှစ်သက်ရာ `Win + D` မုဒ်ကို ရွေးချယ်ပါ။

## Source Code မှ Build လုပ်ခြင်း

လိုအပ်ချက်များ:
- Windows (10 / 11 အကြံပြုသည်; Windows 7+ ထောက်ပံ့သည်)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (`@resvg/resvg-js` ဖြင့် `assets/icon.svg` ကို `icon.ico` သို့ ပြောင်းရန်)

```powershell
# 1. SVG အိုင်ကွန်ကို Multi-size ICO သို့ ပြောင်းလဲပါ
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Release ကို Configure နှင့် Build လုပ်ပါ (Static /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

ထွက်ရှိလာသော ဖိုင်သည် `build/WinD-Plus.exe` တွင် ရှိပါမည်။

## လိုင်စင်နှင့် အသိအမှတ်ပြုခြင်း

ဤပရောဂျက်ကို **GNU General Public License v3.0 (GPL-3.0)** အောက်တွင် ဖြန့်ချိထားသည် — အသေးစိတ်အတွက် [LICENSE](../LICENSE) ကို ကြည့်ပါ။

- စီးပွားရေးအရ အသုံးပြုခွင့် ရှိပါသည်။
- မည်သည့်ပြင်ဆင်မှု သို့မဟုတ် ပြန်လည်ဖြန့်ဝေမှုမဆို (Compile လုပ်ပြီးသား Binary များအပါအဝင်) **GPL-3.0 အောက်တွင် Open-Source အဖြစ် ဆက်လက်ထားရှိရမည်** ဖြစ်ပြီး **မူလပရောဂျက်နှင့် တရားဝင် ဝဘ်ဆိုက်လင့်ခ်ကို ချန်လှပ်မထားရပါ**: https://it365.janqi.com/win-d-plus/
