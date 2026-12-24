[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | Español | [Italiano](README.it.md) | [Português](README.pt.md) | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Una utilidad ligera para Windows que personaliza el comportamiento de **`Win + D`** en configuraciones multimonitor.

- **Sitio web oficial**: https://it365.janqi.com/win-d-plus/
- **Repositorio de GitHub**: https://github.com/ok365/WinD-Plus

Por defecto, pulsar `Win + D` en Windows minimiza las ventanas de **todos** los monitores. **WinD-Plus** te permite limitar `Win + D` únicamente al monitor en el que estás trabajando y volver a pulsar `Win + D` para restaurarlas.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Características

- **Tres modos intercambiables**
  1. **Monitor de la ventana activa**: Minimiza/restaura solo el monitor que contiene la ventana enfocada.
  2. **Monitor del cursor**: Minimiza/restaura solo el monitor bajo el puntero del ratón.
  3. **Predeterminado de Windows**: Deja pasar `Win + D` al comportamiento nativo de Windows.
- **Omisión automática con un solo monitor**: Si solo hay un monitor conectado, `Win + D` funciona de forma nativa.
- **Restauración inteligente**: Mantiene el foco en el escritorio tras minimizar para que una segunda pulsación restaure el mismo monitor sin afectar a los demás.
- **30 idiomas integrados**: Detecta automáticamente el idioma de Windows (inglés por defecto si no es compatible) y permite cambiarlo en la interfaz.
- **Bandeja del sistema e interfaz moderna**: Clic izquierdo para mostrar/ocultar ajustes; clic derecho para cambiar de modo, pausar, abrir la carpeta o iniciar con Windows.
- **Portátil y diminuto**: Creado en C++ nativo (Win32 API) con runtime estático (`/MT`). Un único `.exe` de menos de 1 MB. No crea `config.ini` salvo que cambies un ajuste (se guarda junto al `.exe` o en `%APPDATA%\WinD-Plus\config.ini`).
- **Comprobación de actualizaciones**: Comprueba silenciosamente GitHub Releases al iniciar y muestra un aviso clicable si hay nueva versión.

## Uso

1. Descarga `WinD-Plus.exe` desde [Releases](https://github.com/ok365/WinD-Plus/releases) o el [sitio web oficial](https://it365.janqi.com/win-d-plus/).
2. Ejecuta `WinD-Plus.exe` (no requiere instalación).
3. Elige tu modo preferido desde la bandeja del sistema o la ventana de ajustes.

## Compilar desde el código fuente

Requisitos:
- Windows (10 / 11 recomendado; compatible con Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (para convertir `assets/icon.svg` a `icon.ico` mediante `@resvg/resvg-js`)

```powershell
# 1. Convertir el icono SVG a ICO multiresolución
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Configurar y compilar Release (estático /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

El binario resultante estará en `build/WinD-Plus.exe`.

## Licencia y atribución

Este proyecto está bajo la licencia **GNU General Public License v3.0 (GPL-3.0)** — consulta [LICENSE](../LICENSE) para más detalles.

- Se permite el uso comercial.
- Cualquier modificación o redistribución (incluidos binarios compilados) **debe mantenerse de código abierto bajo GPL-3.0** y **conservar la atribución** al proyecto original y su web oficial: https://it365.janqi.com/win-d-plus/
