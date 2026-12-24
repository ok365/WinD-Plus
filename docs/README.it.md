[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | Italiano | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Una leggera utility per Windows che personalizza il comportamento di **`Win + D`** su configurazioni multi-monitor.

- **Sito ufficiale**: https://it365.janqi.com/win-d-plus/
- **Repository GitHub**: https://github.com/ok365/WinD-Plus

Per impostazione predefinita, premendo `Win + D` su Windows vengono ridotte a icona le finestre su **tutti** i monitor. **WinD-Plus** ti consente di limitare `Win + D` solo al monitor su cui stai lavorando e di ripristinarle premendo nuovamente `Win + D`.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Funzionalità

- **Tre modalità selezionabili**
  1. **Monitor della finestra attiva**: Riduce/ripristina solo il monitor contenente la finestra attiva.
  2. **Monitor del cursore**: Riduce/ripristina solo il monitor sotto il puntatore del mouse.
  3. **Predefinito di Windows**: Lascia agire il comportamento nativo di Windows.
- **Esclusione automatica con monitor singolo**: Con un solo monitor collegato, `Win + D` viene gestito direttamente da Windows.
- **Ripristino intelligente**: Mantiene il focus sul desktop dopo la riduzione a icona, evitando di coinvolgere altri schermi alla seconda pressione.
- **30 lingue integrate**: Rileva automaticamente la lingua di Windows (inglese come fallback) e permette di cambiarla dalle impostazioni.
- **Tray e interfaccia moderna**: Clic sinistro per mostrare/nascondere le impostazioni; clic destro per cambiare modalità, mettere in pausa, aprire la cartella o avviare con Windows.
- **Portatile e compatto**: Scritto in C++ nativo (Win32 API) con runtime statico (`/MT`). Singolo `.exe` sotto 1 MB. Nessun `config.ini` creato finché non modifichi un'impostazione (salvato accanto al `.exe` o in `%APPDATA%\WinD-Plus\config.ini`).
- **Controllo aggiornamenti**: Verifica silenziosamente GitHub Releases all'avvio e mostra un avviso cliccabile se è disponibile una nuova versione.

## Utilizzo

1. Scarica `WinD-Plus.exe` da [Releases](https://github.com/ok365/WinD-Plus/releases) o dal [sito ufficiale](https://it365.janqi.com/win-d-plus/).
2. Avvia `WinD-Plus.exe` (nessuna installazione richiesta).
3. Scegli la modalità `Win + D` preferita dalla barra delle applicazioni o dalla finestra impostazioni.

## Compilazione da sorgente

Requisiti:
- Windows (10 / 11 consigliato; supporta Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (per convertire `assets/icon.svg` in `icon.ico` con `@resvg/resvg-js`)

```powershell
# 1. Converti l'icona SVG in ICO multi-risoluzione
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Configura e compila Release (statico /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

L'eseguibile sarà generato in `build/WinD-Plus.exe`.

## Licenza e attribuzione

Questo progetto è rilasciato sotto licenza **GNU General Public License v3.0 (GPL-3.0)** — vedi [LICENSE](../LICENSE).

- L'uso commerciale è consentito.
- Qualsiasi modifica o ridistribuzione (inclusi i file binari) **deve rimanere open-source sotto GPL-3.0** e **mantenere l'attribuzione** al progetto originale e al sito ufficiale: https://it365.janqi.com/win-d-plus/
