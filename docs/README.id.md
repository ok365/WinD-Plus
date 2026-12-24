[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | Bahasa Indonesia | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Utilitas Windows ringan untuk menyesuaikan perilaku **`Win + D`** pada konfigurasi multi-monitor.

- **Situs Resmi**: https://it365.janqi.com/win-d-plus/
- **Repositori GitHub**: https://github.com/ok365/WinD-Plus

Secara bawaan, menekan `Win + D` di Windows akan meminimalkan jendela di **semua** monitor. **WinD-Plus** membatasi `Win + D` hanya pada monitor yang sedang Anda gunakan, dan menekan ulang akan memulihkan jendelanya.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Fitur

- **Tiga Mode yang Dapat Dipilih**
  1. **Monitor Jendela Aktif**: Meminimalkan/memulihkan hanya monitor yang memiliki jendela aktif.
  2. **Monitor Kursor**: Meminimalkan/memulihkan hanya monitor di bawah kursor mouse.
  3. **Default Windows**: Meneruskan `Win + D` ke perilaku bawaan Windows.
- **Bypass Otomatis Monitor Tunggal**: Jika hanya satu monitor terhubung, `Win + D` diteruskan langsung ke Windows.
- **Pemulihan Cerdas**: Menjaga fokus desktop setelah meminimalkan sehingga `Win + D` kedua memulihkan monitor yang sama.
- **30 Bahasa Bawaan**: Mendeteksi bahasa Windows secara otomatis (Inggris sebagai cadangan) dan dapat diubah di pengaturan.
- **Baki Sistem & UI Modern**: Klik kiri untuk membuka/menyembunyikan pengaturan; klik kanan untuk ganti mode, jeda, buka folder aplikasi, dan jalankan saat startup.
- **Portabel & Kecil**: Dibangun dengan C++ natif (Win32 API) dan runtime statis (`/MT`), `.exe` tunggal di bawah 1 MB. Tidak membuat `config.ini` sampai Anda mengubah pengaturan (disimpan di samping `.exe` atau `%APPDATA%\WinD-Plus\config.ini`).
- **Cek Pembaruan**: Diam-diam memeriksa GitHub Releases saat dijalankan dan menampilkan notifikasi jika tersedia versi baru.

## Cara Menggunakan

1. Unduh `WinD-Plus.exe` dari halaman [Releases](https://github.com/ok365/WinD-Plus/releases) atau [Situs Resmi](https://it365.janqi.com/win-d-plus/).
2. Jalankan `WinD-Plus.exe` (tanpa instalasi).
3. Pilih mode `Win + D` melalui ikon baki sistem atau jendela pengaturan.

## Kompilasi dari Sumber

Persyaratan:
- Windows (disarankan 10 / 11; mendukung Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (untuk mengonversi `assets/icon.svg` menjadi `icon.ico` via `@resvg/resvg-js`)

```powershell
# 1. Konversi ikon SVG ke ICO multi-ukuran
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Konfigurasi & build Release (statis /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

File hasil kompilasi berada di `build/WinD-Plus.exe`.

## Lisensi & Atribusi

Proyek ini dilisensikan di bawah **GNU General Public License v3.0 (GPL-3.0)** — lihat [LICENSE](../LICENSE) untuk detailnya.

- Penggunaan komersial diperbolehkan.
- Setiap modifikasi atau distribusi ulang (termasuk biner terkompilasi) **harus tetap open-source di bawah GPL-3.0** dan **mempertahankan atribusi** ke proyek asli serta situs web resmi: https://it365.janqi.com/win-d-plus/
