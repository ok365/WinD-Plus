[English](../README.md) | [中文](README.zh.md) | 繁體 | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus（`WinD-Plus.exe`）

一款輕量的 Windows 多螢幕工具，用於自訂 **`Win + D`** 的顯示桌面行為。

- **官方網站**：https://it365.janqi.com/win-d-plus/
- **GitHub 倉庫**：https://github.com/ok365/WinD-Plus

Windows 預設按下 `Win + D` 會將**所有螢幕**同時切換回桌面。**WinD-Plus** 可以只對目前正在工作的螢幕執行「顯示/還原桌面」，再次按下 `Win + D` 即可還原剛才最小化的視窗，互不干擾其他螢幕。

![WinD-Plus](images/WinD-Plus.exe--preview-zh.png)

## 核心特性

- **三種行為模式可隨時切換**
  1. **作用中視窗所在螢幕**：僅最小化或還原目前擁有輸入焦點的視窗所在的螢幕。
  2. **滑鼠游標所在螢幕**：僅最小化或還原目前滑鼠游標所在的螢幕。
  3. **Windows 預設行為**：不接管，保留系統原生所有螢幕同時最小化的行為。
- **單螢幕自動放行**：當只連接 1 台螢幕時，自動放行交由 Windows 原生 `Win + D` 處理。
- **智慧還原焦點**：在作用中視窗模式下最小化後保持桌面焦點，避免緊接著再次按 `Win + D` 時誤觸其他螢幕。
- **內建 30 種語言**：啟動時自動比對 Windows 系統語言（不支援時回退英文），也可在設定介面手動切換。
- **系統匣與現代設定介面**：左鍵單擊系統匣圖示可快速顯示/隱藏設定視窗；右鍵選單支援切換模式、暫停接管、開機自動啟動、開啟程式所在資料夾等。
- **純綠色單檔**：使用原生 C++（Win32 API）與靜態連結執行庫（`/MT`）建置，單一 `.exe` 不足 1 MB，無需安裝 `.NET` 或 VC++ 執行環境；使用者未變更設定前不會產生任何設定檔，修改後優先儲存在同級目錄 `config.ini`（無寫入權限時自動回退至 `%APPDATA%\WinD-Plus\config.ini`）。
- **靜默版本檢測**：啟動時在背景檢查 GitHub Releases，發現新版本會在介面和系統匣選單中提示並支援一鍵前往官網下載。

## 使用方法

1. 從 [Releases](https://github.com/ok365/WinD-Plus/releases) 頁面或 [官方網站](https://it365.janqi.com/win-d-plus/) 下載 `WinD-Plus.exe`。
2. 雙擊執行 `WinD-Plus.exe`（綠色免安裝）。
3. 透過設定介面或系統匣圖示選擇你習慣的 `Win + D` 模式。

## 從原始碼編譯

環境需求：
- Windows（推薦 Windows 10 / 11，相容 Windows 7+）
- CMake 3.20+
- MSVC（Visual Studio 建置工具）
- Node.js 22+（用於透過 `@resvg/resvg-js` 將 `assets/icon.svg` 轉為 `icon.ico`）

```powershell
# 1. 將 SVG 圖示轉換為多尺寸 ICO
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. 設定並編譯 Release 版本（靜態連結 /MT）
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

編譯產物位於 `build/WinD-Plus.exe`。

## 開源協議與署名說明

本專案採用 **GNU General Public License v3.0 (GPL-3.0)** 開源協議，詳見 [LICENSE](../LICENSE)。

- 允許商業使用；
- 任何修改或再分發（包含編譯後的二進位程式）**必須同樣以 GPL-3.0 協議開源**，且**必須保留原作者署名及官方網站連結**：https://it365.janqi.com/win-d-plus/
