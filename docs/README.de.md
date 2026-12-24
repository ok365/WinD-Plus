[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | Deutsch | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Ein schlankes Windows-Dienstprogramm zur Anpassung des **`Win + D`**-Verhaltens auf Multi-Monitor-Systemen.

- **Offizielle Website**: https://it365.janqi.com/win-d-plus/
- **GitHub-Repository**: https://github.com/ok365/WinD-Plus

Standardmäßig minimiert `Win + D` unter Windows die Fenster auf **allen** Monitoren gleichzeitig. Mit **WinD-Plus** beschränken Sie `Win + D` auf den aktuell genutzten Bildschirm – ein weiterer Druck auf `Win + D` stellt die Fenster wieder her.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Funktionen

- **Drei umschaltbare Modi**
  1. **Monitor des aktiven Fensters**: Minimiert/stellt nur den Bildschirm wieder her, auf dem sich das fokussierte Fenster befindet.
  2. **Monitor unter dem Mauszeiger**: Minimiert/stellt nur den Bildschirm unter dem Mauszeiger wieder her.
  3. **Windows-Standard**: Leitet `Win + D` unverändert an das Standardverhalten von Windows weiter.
- **Automatischer Einzelmonitor-Bypass**: Bei nur einem angeschlossenen Monitor wird `Win + D` direkt an Windows durchgereicht.
- **Intelligente Wiederherstellung**: Hält den Fokus nach dem Minimieren auf dem Desktop, sodass ein zweites `Win + D` den minimierten Monitor sauber wiederherstellt.
- **30 integrierte Sprachen**: Erkennt die Windows-Anzeigesprache automatisch (Fallback auf Englisch) und lässt sich in den Einstellungen umschalten.
- **Tray & moderne Oberfläche**: Linksklick auf das Tray-Symbol öffnet/schließt die Einstellungen; Rechtsklick bietet Moduswahl, Pause, Programmordner öffnen und Autostart.
- **Portabel & Kompakt**: Mit nativem C++ (Win32 API) und statischer MSVC-Runtime (`/MT`) unter 1 MB groß. Keine `config.ini`, solange nichts geändert wird (bei Änderungen im Programmordner oder schreibgeschützt unter `%APPDATA%\WinD-Plus\config.ini`).
- **Update-Prüfung**: Prüft beim Start still GitHub Releases und zeigt bei neuen Versionen einen klickbaren Hinweis in UI und Tray-Menü an.

## Verwendung

1. Laden Sie `WinD-Plus.exe` von der [Releases](https://github.com/ok365/WinD-Plus/releases)-Seite oder der [offiziellen Website](https://it365.janqi.com/win-d-plus/) herunter.
2. Starten Sie `WinD-Plus.exe` direkt (keine Installation nötig).
3. Wählen Sie über das Tray-Symbol oder das Einstellungsfenster Ihren gewünschten Modus.

## Aus dem Quellcode kompilieren

Voraussetzungen:
- Windows (10 / 11 empfohlen; Windows 7+ unterstützt)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (zur Umwandlung von `assets/icon.svg` in `icon.ico` via `@resvg/resvg-js`)

```powershell
# 1. SVG-Icon in Multi-Size-ICO konvertieren
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Release konfigurieren & bauen (statisch /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Die fertige Datei liegt unter `build/WinD-Plus.exe`.

## Lizenz & Namensnennung

Dieses Projekt steht unter der **GNU General Public License v3.0 (GPL-3.0)** – Details siehe [LICENSE](../LICENSE).

- Kommerzielle Nutzung ist erlaubt.
- Jede Änderung oder Weiterverbreitung (einschließlich kompilierter Binärdateien) **muss unter GPL-3.0 Open Source bleiben** und **die Namensnennung sowie den Link zur offiziellen Website beibehalten**: https://it365.janqi.com/win-d-plus/
