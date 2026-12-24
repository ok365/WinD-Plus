[English](../README.md) | 中文 | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus（`WinD-Plus.exe`）

一款轻量的 Windows 多显示器工具，用于自定义 **`Win + D`** 的显示桌面行为。

- **官方网站**：https://it365.janqi.com/win-d-plus/
- **GitHub 仓库**：https://github.com/ok365/WinD-Plus

Windows 默认按下 `Win + D` 会将**所有显示器**同时切回桌面。**WinD-Plus** 可以只对当前工作的显示器执行“显示/恢复桌面”，再次按下 `Win + D` 即可恢复刚才最小化的窗口，互不干扰其他屏幕。

![WinD-Plus](images/WinD-Plus.exe--preview-zh.png)

## 核心特性

- **三种行为模式可随时切换**
  1. **活动窗口所在显示器**：仅最小化或恢复当前拥有输入焦点的窗口所在的屏幕。
  2. **鼠标所在显示器**：仅最小化或恢复当前鼠标指针所在的屏幕。
  3. **Windows 原始行为**：不接管，保留系统原生所有屏幕同时最小化。
- **单显示器自动放行**：当只连接了 1 台显示器时，自动放行给 Windows 原生 `Win + D` 处理。
- **智能恢复焦点**：在活动窗口模式下最小化后保持桌面焦点，避免紧接着再次按 `Win + D` 时误伤其他显示器。
- **内置 30 种语言**：启动时自动匹配 Windows 系统语言（不支持时回退英文），也可在设置界面手动切换。
- **托盘与现代设置界面**：左键单击托盘图标可快速显示/隐藏设置窗口；右键菜单支持切换模式、暂停接管、开机自启、打开程序所在目录等。
- **纯绿色单文件**：使用原生 C++（Win32 API）与静态链接运行库（`/MT`）构建，单个 `.exe` 不足 1 MB，无需安装 `.NET` 或 VC++ 运行库；用户未改设置前不生成任何配置文件，修改后优先保存在同级目录 `config.ini`（无写权限时自动回退到 `%APPDATA%\WinD-Plus\config.ini`）。
- **静默版本检测**：启动时在后台检查 GitHub Releases，发现新版本会在界面和托盘菜单中提示并支持一键前往官网下载。

## 使用方法

1. 从 [Releases](https://github.com/ok365/WinD-Plus/releases) 页面或 [官方网站](https://it365.janqi.com/win-d-plus/) 下载 `WinD-Plus.exe`。
2. 双击运行 `WinD-Plus.exe`（绿色免安装）。
3. 通过设置界面或系统托盘图标选择你习惯的 `Win + D` 模式。

## 从源码编译

环境要求：
- Windows（推荐 Windows 10 / 11，兼容 Windows 7+）
- CMake 3.20+
- MSVC（Visual Studio 生成工具）
- Node.js 22+（用于通过 `@resvg/resvg-js` 将 `assets/icon.svg` 转为 `icon.ico`）

```powershell
# 1. 将 SVG 图标转换为多尺寸 ICO
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. 配置并编译 Release 版本（静态链接 /MT）
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

编译产物位于 `build/WinD-Plus.exe`。

## 开源协议与署名说明

本项目采用 **GNU General Public License v3.0 (GPL-3.0)** 开源协议，详见 [LICENSE](../LICENSE)。

- 允许商业使用；
- 任何修改或再分发（包含编译后的二进制程序）**必须同样以 GPL-3.0 协议开源**，且**必须保留原作者署名及官方网站链接**：https://it365.janqi.com/win-d-plus/
