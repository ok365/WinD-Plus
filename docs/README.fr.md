[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | Français | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Un utilitaire Windows léger permettant de personnaliser le comportement de **`Win + D`** sur les configurations multi-écrans.

- **Site officiel** : https://it365.janqi.com/win-d-plus/
- **Dépôt GitHub** : https://github.com/ok365/WinD-Plus

Par défaut, `Win + D` réduit les fenêtres sur **tous** les écrans. **WinD-Plus** vous permet de limiter `Win + D` uniquement à l'écran sur lequel vous travaillez, et d'appuyer à nouveau pour restaurer ses fenêtres.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Fonctionnalités

- **Trois modes au choix**
  1. **Écran de la fenêtre active** : Réduit/restaure uniquement l'écran contenant la fenêtre active.
  2. **Écran sous le curseur** : Réduit/restaure uniquement l'écran situé sous le pointeur de la souris.
  3. **Comportement Windows par défaut** : Laisse `Win + D` agir nativement sur tous les écrans.
- **Contournement automatique mono-écran** : Passe directement `Win + D` à Windows lorsqu'un seul écran est connecté.
- **Restauration intelligente** : Conserve le focus sur le bureau après la réduction afin qu'un second `Win + D` restaure proprement l'écran concerné.
- **30 langues intégrées** : Détecte automatiquement la langue de Windows (anglais par défaut sinon) avec changement manuel dans les paramètres.
- **Barre système & interface moderne** : Clic gauche sur l'icône pour afficher/masquer les paramètres ; clic droit pour changer de mode, mettre en pause, ouvrir le dossier ou activer au démarrage.
- **Portable & léger** : Développé en C++ natif (Win32 API) avec runtime statique (`/MT`). Exécutable unique de moins de 1 Mo. Aucun `config.ini` créé tant qu'aucun réglage n'est modifié (enregistré à côté du `.exe` ou dans `%APPDATA%\WinD-Plus\config.ini`).
- **Vérification des mises à jour** : Vérifie discrètement GitHub Releases au démarrage et affiche un lien cliquable si une nouvelle version est disponible.

## Utilisation

1. Téléchargez `WinD-Plus.exe` depuis [Releases](https://github.com/ok365/WinD-Plus/releases) ou le [site officiel](https://it365.janqi.com/win-d-plus/).
2. Lancez `WinD-Plus.exe` (aucune installation requise).
3. Choisissez votre mode `Win + D` via l'icône de la barre système ou la fenêtre de paramètres.

## Compiler depuis les sources

Prérequis :
- Windows (10 / 11 recommandé ; compatible Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (pour convertir `assets/icon.svg` en `icon.ico` via `@resvg/resvg-js`)

```powershell
# 1. Convertir l'icône SVG en ICO multi-tailles
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Configurer et compiler en Release (statique /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Le binaire généré se trouve dans `build/WinD-Plus.exe`.

## Licence & Attribution

Ce projet est sous licence **GNU General Public License v3.0 (GPL-3.0)** — voir le fichier [LICENSE](../LICENSE).

- L'utilisation commerciale est autorisée.
- Toute modification ou redistribution (y compris sous forme binaire) **doit rester open-source sous GPL-3.0** et **conserver la mention de l'auteur ainsi que le lien vers le site officiel** : https://it365.janqi.com/win-d-plus/
