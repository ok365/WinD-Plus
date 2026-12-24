[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | Polski | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Lekkie narzędzie dla systemu Windows dostosowujące działanie skrótu **`Win + D`** na konfiguracjach wielomonitorowych.

- **Oficjalna strona**: https://it365.janqi.com/win-d-plus/
- **Repozytorium GitHub**: https://github.com/ok365/WinD-Plus

Domyślnie naciśnięcie `Win + D` w systemie Windows minimalizuje okna na **wszystkich** monitorach. **WinD-Plus** pozwala ograniczyć `Win + D` tylko do monitora, na którym aktualnie pracujesz, a ponowne naciśnięcie przywraca te okna.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Funkcje

- **Trzy tryby do wyboru**
  1. **Monitor aktywnego okna**: Minimalizuje/przywraca tylko monitor z aktywnym oknem.
  2. **Monitor kursora**: Minimalizuje/przywraca tylko monitor pod kursorem myszy.
  3. **Domyślnie dla Windows**: Przekazuje `Win + D` do domyślnego zachowania systemu Windows.
- **Automatyczne pomijanie przy jednym monitorze**: Gdy podłączony jest tylko jeden monitor, `Win + D` działa natywnie.
- **Inteligentne przywracanie**: Utrzymuje fokus na pulpicie po zminimalizowaniu, dzięki czemu drugie `Win + D` przywraca właściwy monitor.
- **30 wbudowanych języków**: Automatycznie wykrywa język systemu Windows (domyślnie angielski) z możliwością zmiany w ustawieniach.
- **Zasobnik i nowoczesny interfejs**: Lewy klik na ikonę pokazuje/ukrywa ustawienia; prawy klik pozwala zmienić tryb, wstrzymać działanie, otworzyć folder aplikacji lub ustawić autostart.
- **Przenośny i mały**: Natywny C++ (Win32 API) ze statycznym runtime MSVC (`/MT`), pojedynczy plik `.exe` poniżej 1 MB. Plik `config.ini` tworzony jest dopiero po zmianie ustawień (obok `.exe` lub w `%APPDATA%\WinD-Plus\config.ini`).
- **Sprawdzanie aktualizacji**: Cicho sprawdza GitHub Releases przy uruchomieniu i wyświetla klikalne powiadomienie w oknie i menu zasobnika.

## Użycie

1. Pobierz `WinD-Plus.exe` ze strony [Releases](https://github.com/ok365/WinD-Plus/releases) lub [oficjalnej strony](https://it365.janqi.com/win-d-plus/).
2. Uruchom `WinD-Plus.exe` (bez instalacji).
3. Wybierz preferowany tryb z menu zasobnika lub okna ustawień.

## Kompilacja ze źródeł

Wymagania:
- Windows (zalecany 10 / 11; obsługuje Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (do konwersji `assets/icon.svg` na `icon.ico` przez `@resvg/resvg-js`)

```powershell
# 1. Konwersja ikony SVG do ICO
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Konfiguracja i kompilacja Release (statyczne /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Plik wynikowy znajduje się w `build/WinD-Plus.exe`.

## Licencja i autorstwo

Projekt jest objęty licencją **GNU General Public License v3.0 (GPL-3.0)** — szczegóły w pliku [LICENSE](../LICENSE).

- Dozwolone jest użycie komercyjne.
- Każda modyfikacja lub redystrybucja (w tym skompilowane pliki binarne) **musi pozostać open-source na licencji GPL-3.0** i **zachować informację o autorstwie oraz link do oficjalnej strony**: https://it365.janqi.com/win-d-plus/
