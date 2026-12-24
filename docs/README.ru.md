[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | Русский | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Лёгкая утилита для Windows, которая настраивает поведение **`Win + D`** при работе с несколькими мониторами.

- **Официальный сайт**: https://it365.janqi.com/win-d-plus/
- **Репозиторий GitHub**: https://github.com/ok365/WinD-Plus

По умолчанию нажатие `Win + D` в Windows сворачивает окна на **всех** мониторах. **WinD-Plus** позволяет ограничить действие `Win + D` только тем монитором, с которым вы работаете, и повторным нажатием восстановить его окна.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Возможности

- **Три переключаемых режима**
  1. **Монитор активного окна**: Сворачивает/восстанавливает только экран с активным окном.
  2. **Монитор под курсором**: Сворачивает/восстанавливает только экран под указателем мыши.
  3. **Стандарт Windows**: Передаёт `Win + D` стандартному обработчику Windows.
- **Автопропуск для одного монитора**: Если подключён только один монитор, `Win + D` работает штатно через Windows.
- **Умное восстановление**: Сохраняет фокус на рабочем столе после сворачивания, чтобы повторное нажатие `Win + D` восстановило тот же монитор.
- **30 встроенных языков**: Автоматически определяет язык Windows (по умолчанию английский) и позволяет переключить его в настройках.
- **Трей и современный интерфейс**: Левый клик открывает/скрывает окно; правый клик даёт быстрый выбор режима, паузу, открытие папки программы и автозапуск.
- **Портативность и компактность**: Написано на C++ (Win32 API) со статической линковкой (`/MT`), один `.exe` файл менее 1 МБ. `config.ini` не создаётся, пока вы не измените настройки (сохраняется рядом с `.exe` или в `%APPDATA%\WinD-Plus\config.ini`).
- **Проверка обновлений**: Тихо проверяет GitHub Releases при запуске и показывает кликабельное уведомление при выходе новой версии.

## Использование

1. Скачайте `WinD-Plus.exe` со страницы [Releases](https://github.com/ok365/WinD-Plus/releases) или [официального сайта](https://it365.janqi.com/win-d-plus/).
2. Запустите `WinD-Plus.exe` (установка не требуется).
3. Выберите нужный режим через значок в трее или окно настроек.

## Сборка из исходников

Требования:
- Windows (рекомендуется 10 / 11; поддерживается Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (для конвертации `assets/icon.svg` в `icon.ico` через `@resvg/resvg-js`)

```powershell
# 1. Конвертировать SVG-иконку в многоразмерный ICO
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Настроить и собрать Release (статический /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Готовый файл будет находиться в `build/WinD-Plus.exe`.

## Лицензия и указание авторства

Проект распространяется под лицензией **GNU General Public License v3.0 (GPL-3.0)** — подробнее в файле [LICENSE](../LICENSE).

- Коммерческое использование разрешено.
- Любая модификация или распространение (включая скомпилированные бинарные файлы) **должны оставаться открытыми под GPL-3.0** и **сохранять указание авторства и ссылку на официальный сайт**: https://it365.janqi.com/win-d-plus/
