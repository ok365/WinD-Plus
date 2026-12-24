[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | Türkçe | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Çoklu monitör kurulumlarında **`Win + D`** davranışını özelleştiren hafif bir Windows yardımcı programıdır.

- **Resmi Web Sitesi**: https://it365.janqi.com/win-d-plus/
- **GitHub Deposu**: https://github.com/ok365/WinD-Plus

Varsayılan olarak Windows'ta `Win + D` tuşlarına basmak **tüm** monitörlerdeki pencereleri küçültür. **WinD-Plus**, `Win + D` kısayolunu yalnızca çalıştığınız monitörle sınırlamanıza ve tekrar bastığınızda geri yüklemenize olanak tanır.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Özellikler

- **Üç Değiştirilebilir Mod**
  1. **Etkin Pencere Monitörü**: Yalnızca odaklı pencerenin bulunduğu monitörü küçültür/geri yükler.
  2. **İmleç Monitörü**: Yalnızca fare imlecinin altındaki monitörü küçültür/geri yükler.
  3. **Windows Varsayılanı**: `Win + D` tuşlarını yerel Windows davranışına bırakır.
- **Tek Monitörde Otomatik Atlama**: Yalnızca bir monitör bağlıysa `Win + D` doğrudan Windows tarafından işlenir.
- **Akıllı Geri Yükleme**: Küçültme sonrası masaüstü odağını korur, böylece ikinci `Win + D` basışında ilgili monitörü temiz şekilde geri yükler.
- **30 Dahili Dil**: Windows görüntüleme dilini otomatik algılar (desteklenmiyorsa İngilizce) ve ayarlar arayüzünden değiştirilebilir.
- **Sistem Tepsisi ve Modern Arayüz**: Ayarları açmak/gizlemek için sol tıklayın; mod değiştirme, duraklatma, uygulama klasörünü açma ve başlangıçta çalıştırma için sağ tıklayın.
- **Taşınabilir ve Küçük**: Yerel C++ (Win32 API) ve statik MSVC çalışma zamanı (`/MT`) ile 1 MB'ın altında tek `.exe`. Ayar değiştirilene kadar `config.ini` oluşturmaz (`.exe` yanında veya `%APPDATA%\WinD-Plus\config.ini` konumunda saklanır).
- **Güncelleme Kontrolü**: Başlangıçta GitHub Releases'i sessizce kontrol eder ve yeni sürüm varsa tıklanabilir bir bildirim gösterir.

## Kullanım

1. [Releases](https://github.com/ok365/WinD-Plus/releases) sayfasından veya [resmi web sitesinden](https://it365.janqi.com/win-d-plus/) `WinD-Plus.exe` dosyasını indirin.
2. `WinD-Plus.exe` dosyasını çalıştırın (kurulum gerekmez).
3. Sistem tepsisi simgesi veya ayarlar penceresinden tercih ettiğiniz modu seçin.

## Kaynaktan Derleme

Gereksinimler:
- Windows (10 / 11 önerilir; Windows 7+ desteklenir)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (`@resvg/resvg-js` ile `assets/icon.svg` dosyasını `icon.ico`'ya dönüştürmek için)

```powershell
# 1. SVG simgesini çok boyutlu ICO'ya dönüştürün
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Release yapılandırın ve derleyin (statik /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Çıktı dosyası `build/WinD-Plus.exe` konumunda oluşturulur.

## Lisans ve Atıf

Bu proje **GNU General Public License v3.0 (GPL-3.0)** kapsamında lisanslanmıştır — ayrıntılar için [LICENSE](../LICENSE) dosyasına bakın.

- Ticari kullanıma izin verilir.
- Her türlü değişiklik veya yeniden dağıtım (derlenmiş ikili dosyalar dahil) **GPL-3.0 altında açık kaynak kalmalı** ve **orijinal proje ile resmi web sitesi atfını korumalıdır**: https://it365.janqi.com/win-d-plus/
