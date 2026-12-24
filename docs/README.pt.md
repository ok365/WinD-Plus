[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | Português | [한국어](README.ko.md) | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

Um utilitário leve para Windows que personaliza o comportamento do **`Win + D`** em configurações com múltiplos monitores.

- **Site oficial**: https://it365.janqi.com/win-d-plus/
- **Repositório GitHub**: https://github.com/ok365/WinD-Plus

Por padrão, pressionar `Win + D` no Windows minimiza as janelas de **todos** os monitores. O **WinD-Plus** permite limitar o `Win + D` apenas ao monitor em que você está trabalhando e restaurá-lo ao pressionar novamente.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## Recursos

- **Três modos alternáveis**
  1. **Monitor da janela ativa**: Minimiza/restaura apenas o monitor que contém a janela em foco.
  2. **Monitor do cursor**: Minimiza/restaura apenas o monitor sob o cursor do mouse.
  3. **Padrão do Windows**: Passa o `Win + D` para o comportamento nativo do Windows.
- **Ignorar automaticamente em monitor único**: Quando apenas um monitor está conectado, o `Win + D` age nativamente.
- **Restauração inteligente**: Mantém o foco na área de trabalho após minimizar, garantindo que o segundo `Win + D` restaure o mesmo monitor.
- **30 idiomas integrados**: Detecta automaticamente o idioma do Windows (inglês como padrão alternativo) com troca manual nas configurações.
- **Bandeja e interface moderna**: Clique esquerdo para exibir/ocultar; clique direito para trocar modo, pausar, abrir pasta ou iniciar com o Windows.
- **Portátil e compacto**: C++ nativo (Win32 API) com runtime estático (`/MT`), `.exe` único abaixo de 1 MB. Não cria `config.ini` até que você altere alguma opção (salvo ao lado do `.exe` ou em `%APPDATA%\WinD-Plus\config.ini`).
- **Verificação de atualizações**: Verifica silenciosamente o GitHub Releases ao iniciar e exibe um aviso clicável quando há nova versão.

## Como usar

1. Baixe o `WinD-Plus.exe` em [Releases](https://github.com/ok365/WinD-Plus/releases) ou no [site oficial](https://it365.janqi.com/win-d-plus/).
2. Execute o `WinD-Plus.exe` (sem necessidade de instalação).
3. Escolha seu modo preferido pela bandeja do sistema ou janela de configurações.

## Compilar a partir do código-fonte

Requisitos:
- Windows (10 / 11 recomendado; compatível com Windows 7+)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (para converter `assets/icon.svg` em `icon.ico` via `@resvg/resvg-js`)

```powershell
# 1. Converter ícone SVG para ICO multi-resolução
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Configurar e compilar Release (estático /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

O binário gerado estará em `build/WinD-Plus.exe`.

## Licença e atribuição

Este projeto é licenciado sob a **GNU General Public License v3.0 (GPL-3.0)** — consulte [LICENSE](../LICENSE).

- Uso comercial é permitido.
- Qualquer modificação ou redistribuição (incluindo binários compilados) **deve permanecer open-source sob GPL-3.0** e **manter a atribuição** ao projeto original e site oficial: https://it365.janqi.com/win-d-plus/
