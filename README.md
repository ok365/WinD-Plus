# WinD-Plus (`WinD-Plus.exe`)

A lightweight, zero-dependency Windows utility that customizes **`Win + D`** behavior on multi-monitor setups.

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
- **Tray & Settings UI**: Left-click the tray icon to toggle the settings window; right-click for quick mode switching, pause/resume, and startup options.
- **Portable & Tiny**: Built with native C++ (Win32 API) and static MSVC runtime (`/MT`). Single `.exe` under 1 MB, no `.NET` or VC++ redistributable required, settings saved locally in `config.ini`.

## Usage

1. Download `WinD-Plus.exe` from the [Releases](https://github.com/ok365/WinD-Plus/releases) page.
2. Run `WinD-Plus.exe` (no installation needed).
3. Use the system tray icon or settings window to choose your preferred `Win + D` mode.

## Build from Source

Requirements:
- Windows 10 / 11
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
