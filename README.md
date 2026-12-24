English | [中文](docs/README.zh.md) | [繁體](docs/README.zh-tw.md) | [日本語](docs/README.ja.md) | [Deutsch](docs/README.de.md) | [Français](docs/README.fr.md) | [Español](docs/README.es.md) | [Italiano](docs/README.it.md) | [Português](docs/README.pt.md) | [한국어](docs/README.ko.md) | [Polski](docs/README.pl.md) | [Türkçe](docs/README.tr.md) | [Русский](docs/README.ru.md) | [العربية](docs/README.ar.md) | [हिन्दी](docs/README.hi.md) | [Bahasa Indonesia](docs/README.id.md) | [Tiếng Việt](docs/README.vi.md) | [ไทย](docs/README.th.md) | [Filipino](docs/README.fil.md) | [Bahasa Melayu](docs/README.ms.md) | [فارسی](docs/README.fa.md) | [Українська](docs/README.uk.md) | [Oʻzbekcha](docs/README.uz.md) | [Kiswahili](docs/README.sw.md) | [አማርኛ](docs/README.am.md) | [မြန်မာဘာသာ](docs/README.my.md) | [اردو](docs/README.ur.md) | [தமிழ்](docs/README.ta.md) | [తెలుగు](docs/README.te.md) | [বাংলা](docs/README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

A lightweight Windows utility that customizes **`Win + D`** behavior on multi-monitor setups.

- **Official Website**: https://it365.janqi.com/win-d-plus/
- **GitHub Repository**: https://github.com/ok365/WinD-Plus

By default, pressing `Win + D` on Windows minimizes windows across **all** monitors. **WinD-Plus** lets you limit `Win + D` to only the monitor you are actually working on — and press `Win + D` again to restore those windows.

## Features

- **Three Switchable Modes**
  1. **Active Window Monitor**: Minimizes/restores only the monitor containing the currently focused window.
  2. **Cursor Monitor**: Minimizes/restores only the monitor under the mouse cursor.
  3. **Windows Default**: Passes `Win + D` through to the native Windows behavior.
- **Single-Monitor Auto-Bypass**: Automatically passes `Win + D` to Windows natively when only one monitor is connected.
- **Smart Restore**: Preserves desktop focus after minimizing so a second `Win + D` cleanly restores the minimized monitor instead of affecting other displays.
- **30 Built-in Languages**: Automatically detects your Windows display language (with English fallback) and supports switching in the settings UI.
- **Tray & Settings UI**: Left-click the tray icon to toggle the settings window; right-click for quick mode switching, pause/resume, app folder access, and startup options.
- **On-Demand Config & Portable**: Built with native C++ (Win32 API) and static MSVC runtime (`/MT`). Single `.exe` under 1 MB, no `.NET` or VC++ redistributable required. No `config.ini` is created unless you change a setting (saved next to the `.exe`, or `%APPDATA%\WinD-Plus\config.ini` if read-only).
- **Update Check**: Quietly checks GitHub Releases on startup and shows a clickable notice in the UI and tray menu when a new version is available.

## Usage

1. Download `WinD-Plus.exe` from the [Releases](https://github.com/ok365/WinD-Plus/releases) page or [Official Website](https://it365.janqi.com/win-d-plus/).
2. Run `WinD-Plus.exe` (no installation needed).
3. Use the system tray icon or settings window to choose your preferred `Win + D` mode.

## Build from Source

Requirements:
- Windows (10 / 11 recommended; supports Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (for converting `assets/icon.svg` to `icon.ico` via `@resvg/resvg-js`)

```powershell
# 1. Convert SVG icon to multi-size ICO
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Configure & build Release (static /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The output binary will be at `build/WinD-Plus.exe`.

## License & Attribution

This project is licensed under the **GNU General Public License v3.0 (GPL-3.0)** — see the [LICENSE](LICENSE) file for details.

- Commercial use is permitted.
- Any modification or redistribution (including compiled binaries) **must remain open-source under GPL-3.0** and **must retain attribution** to the original project and official website: https://it365.janqi.com/win-d-plus/
