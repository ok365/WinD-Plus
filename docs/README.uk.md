[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | Українська | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Легка утиліта для Windows, яка налаштовує поведінку комбінації клавіш **`Win + D`** у багатомоніторних конфігураціях.

- **Офіційний вебсайт**: https://it365.janqi.com/win-d-plus/
- **Репозиторій GitHub**: https://github.com/ok365/WinD-Plus

Типово натискання `Win + D` у Windows згортає вікна на **всіх** моніторах. **WinD-Plus** дає змогу обмежити `Win + D` лише тим монітором, на якому ви працюєте, і повторним натисканням відновити його вікна.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Можливості

- **Три режими роботи**
  1. **Монітор активного вікна**: Згортає/відновлює лише екран із активним вікном.
  2. **Монітор під курсором**: Згортає/відновлює лише екран під вказівником миші.
  3. **Стандарт Windows**: Передає `Win + D` стандартній поведінці Windows.
- **Автопропуск для одного монітора**: Якщо підключено лише один монітор, `Win + D` працює напряму через Windows.
- **Розумне відновлення**: Зберігає фокус на робочому столі після згортання, щоб повторне натискання `Win + D` відновило той самий монітор.
- **30 вбудованих мов**: Автоматично визначає мову Windows (англійська за замовчуванням) із можливістю зміни в налаштуваннях.
- **Трей і сучасний інтерфейс**: Лівий клік відкриває/приховує налаштування; правий клік надає вибір режиму, паузу, відкриття теки програми та автозапуск.
- **Портативність і малий розмір**: Написано на C++ (Win32 API) зі статичним рантаймом (`/MT`), один `.exe` файл до 1 МБ. `config.ini` створюється лише після зміни параметрів (поруч із `.exe` або в `%APPDATA%\WinD-Plus\config.ini`).
- **Перевірка оновлень**: Тихо перевіряє GitHub Releases під час запуску та показує клікабельне сповіщення про нову версію.

## Використання

1. Завантажте `WinD-Plus.exe` зі сторінки [Releases](https://github.com/ok365/WinD-Plus/releases) або [офіційного сайту](https://it365.janqi.com/win-d-plus/).
2. Запустіть `WinD-Plus.exe` (встановлення не потрібне).
3. Виберіть потрібний режим через значок у треї або вікно налаштувань.

## Збірка з вихідного коду

Вимоги:
- Windows (рекомендовано 10 / 11; підтримка Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (для конвертації `assets/icon.svg` в `icon.ico` через `@resvg/resvg-js`)

```powershell
# 1. Конвертувати SVG-іконку в багаторозмірний ICO
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Налаштувати та зібрати Release (статичний /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Готовий файл буде в `build/WinD-Plus.exe`.

## Ліцензія та зазначення авторства

Проєкт ліцензовано за **GNU General Public License v3.0 (GPL-3.0)** — деталі у файлі [LICENSE](../LICENSE).

- Комерційне використання дозволено.
- Будь-які зміни або розповсюдження (включно зі скомпільованими бінарними файлами) **мають залишатися відкритими під GPL-3.0** та **зберігати зазначення авторства і посилання на офіційний сайт**: https://it365.janqi.com/win-d-plus/
