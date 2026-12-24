[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | 日本語 | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

マルチモニター環境で **`Win + D`** の動作をカスタマイズする軽量な Windows ユーティリティです。

- **公式サイト**：https://it365.janqi.com/win-d-plus/
- **GitHub リポジトリ**：https://github.com/ok365/WinD-Plus

Windows では通常 `Win + D` を押すと**すべてのモニター**がデスクトップ表示になります。**WinD-Plus** を使うと、作業中のモニターだけを対象に最小化・復元でき、他の画面に影響を与えません。

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## 主な機能

- **3つの切り替え可能なモード**
  1. **アクティブウィンドウのモニター**：現在フォーカスがあるウィンドウを含むモニターのみを最小化・復元します。
  2. **カーソルのあるモニター**：マウスカーソルが乗っているモニターのみを最小化・復元します。
  3. **Windows 標準**：上書きせず、Windows 本来の全モニター同時最小化を使用します。
- **シングルモニター自動バイパス**：モニターが1台のみ接続されている場合は、自動的に Windows 標準の `Win + D` に任せます。
- **スマート復元**：最小化後にデスクトップへフォーカスを保持するため、続けてもう一度 `Win + D` を押しても別のモニターが誤って最小化されません。
- **30言語内蔵**：Windows の表示言語を自動判別し（未対応言語は英語）、設定画面から手動で切り替えられます。
- **トレイ＆モダン設定画面**：トレイアイコンの左クリックで設定画面を表示/非表示、右クリックメニューからモード変更、一時停止、プログラムフォルダーを開く、自動起動などを操作できます。
- **ポータブル＆軽量**：ネイティブ C++（Win32 API）と静的 MSVC ランタイム（`/MT`）で構築された 1MB 未満の単一 `.exe`。設定を変更するまで `config.ini` は作成されず、変更時は実行ファイルと同階層（書き込み不可の場合は `%APPDATA%\WinD-Plus\config.ini`）に保存されます。
- **自動アップデート確認**：起動時にバックグラウンドで GitHub Releases を確認し、新バージョンがある場合は設定画面とトレイメニューでお知らせします。

## 使い方

1. [Releases](https://github.com/ok365/WinD-Plus/releases) ページまたは [公式サイト](https://it365.janqi.com/win-d-plus/) から `WinD-Plus.exe` をダウンロードします。
2. `WinD-Plus.exe` を実行します（インストール不要）。
3. トレイアイコンまたは設定画面から好みの `Win + D` モードを選択します。

## ソースからビルド

必要環境：
- Windows（Windows 10 / 11 推奨、Windows 7+ 対応）
- CMake 3.20+
- MSVC（Visual Studio Build Tools）
- Node.js 22+（`@resvg/resvg-js` で `assets/icon.svg` を `icon.ico` に変換するため）

```powershell
# 1. SVG アイコンをマルチサイズ ICO に変換
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Release ビルド（静的リンク /MT）
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

出力バイナリは `build/WinD-Plus.exe` に生成されます。

## ライセンスとクレジット表記

本プロジェクトは **GNU General Public License v3.0 (GPL-3.0)** のもとで公開されています。詳細は [LICENSE](../LICENSE) をご覧ください。

- 商用利用が可能です。
- 改変や再配布（コンパイル済みバイナリを含む）を行う場合は、**GPL-3.0 のもとでソースコードを開示**し、**原著作者および公式サイトへのクレジット表記を保持する必要があります**：https://it365.janqi.com/win-d-plus/
