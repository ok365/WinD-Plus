[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | Bahasa Melayu | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Utiliti Windows ringan yang menyesuaikan kelakuan **`Win + D`** pada tetapan berbilang monitor.

- **Laman Web Rasmi**: https://it365.janqi.com/win-d-plus/
- **Repositori GitHub**: https://github.com/ok365/WinD-Plus

Secara lalai, menekan `Win + D` di Windows akan meminimumkan tetingkap pada **semua** monitor. **WinD-Plus** membolehkan anda mengehadkan `Win + D` kepada monitor yang sedang digunakan sahaja dan memulihkannya apabila ditekan semula.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Ciri-ciri

- **Tiga Mod Boleh Tukar**
  1. **Monitor Tetingkap Aktif**: Meminimumkan/memulihkan monitor dengan tetingkap yang difokuskan sahaja.
  2. **Monitor Kursor**: Meminimumkan/memulihkan monitor di bawah penunjuk tetikus sahaja.
  3. **Lalai Windows**: Meneruskan `Win + D` kepada kelakuan asal Windows.
- **Pintas Automatik Monitor Tunggal**: Apabila hanya satu monitor disambungkan, `Win + D` dikendalikan terus oleh Windows.
- **Pemulihan Pintar**: Mengekalkan fokus desktop selepas meminimumkan supaya tekanan kedua memulihkan monitor yang sama.
- **30 Bahasa Terbina Dalam**: Mengesan bahasa Windows secara automatik (Inggeris sebagai sandaran) dan boleh ditukar dalam tetapan.
- **Dulang Sistem & UI Moden**: Klik kiri untuk papar/sembunyi tetapan; klik kanan untuk tukar mod, jeda, buka folder aplikasi dan mula bersama Windows.
- **Mudah Alih & Kecil**: Dibina dengan C++ asli (Win32 API) dan runtime statik (`/MT`), `.exe` tunggal di bawah 1 MB. Tiada `config.ini` dicipta melainkan anda menukar tetapan (disimpan di sebelah `.exe` atau `%APPDATA%\WinD-Plus\config.ini`).
- **Semakan Kemas Kini**: Menyemak GitHub Releases secara senyap semasa permulaan dan memaparkan notis jika versi baharu tersedia.

## Cara Penggunaan

1. Muat turun `WinD-Plus.exe` dari halaman [Releases](https://github.com/ok365/WinD-Plus/releases) atau [Laman Web Rasmi](https://it365.janqi.com/win-d-plus/).
2. Jalankan `WinD-Plus.exe` (tiada pemasangan diperlukan).
3. Pilih mod `Win + D` pilihan anda melalui ikon dulang sistem atau tetingkap tetapan.

## Bina daripada Sumber

Keperluan:
- Windows (10 / 11 disyorkan; menyokong Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (untuk menukar `assets/icon.svg` kepada `icon.ico` melalui `@resvg/resvg-js`)

```powershell
# 1. Tukar ikon SVG kepada ICO berbilang saiz
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Konfigurasi & bina Release (statik /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Fail binari terhasil terletak di `build/WinD-Plus.exe`.

## Lesen & Atribusi

Projek ini dilesenkan di bawah **GNU General Public License v3.0 (GPL-3.0)** — lihat [LICENSE](../LICENSE) untuk butiran.

- Penggunaan komersial dibenarkan.
- Sebarang pengubahsuaian atau pengedaran semula (termasuk binari terkompil) **mesti kekal sumber terbuka di bawah GPL-3.0** dan **mengekalkan atribusi** kepada projek asal serta laman web rasmi: https://it365.janqi.com/win-d-plus/
