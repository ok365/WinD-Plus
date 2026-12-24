[English](../README.md) | [中文](README.zh.md) | [繁體](README.zh-tw.md) | [日本語](README.ja.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Italiano](README.it.md) | [Português](README.pt.md) | 한국어 | [Polski](README.pl.md) | [Türkçe](README.tr.md) | [Русский](README.ru.md) | [العربية](README.ar.md) | [हिन्दी](README.hi.md) | [Bahasa Indonesia](README.id.md) | [Tiếng Việt](README.vi.md) | [ไทย](README.th.md) | [Filipino](README.fil.md) | [Bahasa Melayu](README.ms.md) | [فارسی](README.fa.md) | [Українська](README.uk.md) | [Oʻzbekcha](README.uz.md) | [Kiswahili](README.sw.md) | [አማርኛ](README.am.md) | [မြန်မာဘာသာ](README.my.md) | [اردو](README.ur.md) | [தமிழ்](README.ta.md) | [తెలుగు](README.te.md) | [বাংলা](README.bn.md)

# WinD-Plus (`WinD-Plus.exe`)

다중 모니터 환경에서 **`Win + D`** 단축키 동작을 사용자 지정할 수 있는 가벼운 Windows 유틸리티입니다.

- **공식 웹사이트**: https://it365.janqi.com/win-d-plus/
- **GitHub 저장소**: https://github.com/ok365/WinD-Plus

기본적으로 Windows에서 `Win + D`를 누르면 **모든 모니터**의 창이 최소화됩니다. **WinD-Plus**를 사용하면 현재 작업 중인 모니터만 바탕 화면으로 전환하고 다시 눌러 복원할 수 있습니다.

![WinD-Plus](images/WinD-Plus.exe--preview-en.png)

## 주요 기능

- **3가지 전환 가능한 모드**
  1. **활성 창 모니터**: 현재 포커스된 창이 있는 모니터만 최소화/복원합니다.
  2. **커서 위치 모니터**: 마우스 커서가 위치한 모니터만 최소화/복원합니다.
  3. **Windows 기본 동작**: 가로채지 않고 Windows 기본 `Win + D` 동작을 사용합니다.
- **단일 모니터 자동 우회**: 모니터가 1개만 연결된 경우 Windows 기본 `Win + D`로 바로 전달합니다.
- **스마트 복원**: 최소화 후 바탕 화면 포커스를 유지하여, 연속으로 `Win + D`를 눌러도 다른 모니터를 실수로 최소화하지 않습니다.
- **30개 언어 내장**: Windows 표시 언어를 자동 감지하며(미지원 시 영어) 설정 화면에서 변경할 수 있습니다.
- **트레이 및 모던 설정 UI**: 트레이 아이콘 왼쪽 클릭으로 설정 창 표시/숨기기, 오른쪽 클릭으로 모드 전환, 일시 중지, 폴더 열기, 시작 프로그램 등록이 가능합니다.
- **포터블 및 초경량**: 네이티브 C++(Win32 API) 및 정적 MSVC 런타임(`/MT`)으로 빌드된 1MB 미만의 단일 `.exe`입니다. 설정을 변경하기 전에는 `config.ini`를 생성하지 않으며, 변경 시 실행 파일 옆 또는 `%APPDATA%\WinD-Plus\config.ini`에 저장됩니다.
- **업데이트 확인**: 시작 시 GitHub Releases를 조용히 확인하고 새 버전이 있으면 UI와 트레이 메뉴에 알림을 표시합니다.

## 사용 방법

1. [Releases](https://github.com/ok365/WinD-Plus/releases) 페이지 또는 [공식 웹사이트](https://it365.janqi.com/win-d-plus/)에서 `WinD-Plus.exe`를 다운로드합니다.
2. `WinD-Plus.exe`를 실행합니다(설치 불필요).
3. 시스템 트레이 아이콘이나 설정 창에서 원하는 `Win + D` 모드를 선택합니다.

## 소스에서 빌드

요구 사항:
- Windows (Windows 10 / 11 권장, Windows 7+ 지원)
- CMake 3.20+
- MSVC (Visual Studio Build Tools)
- Node.js 22+ (`@resvg/resvg-js`로 `assets/icon.svg`를 `icon.ico`로 변환)

```powershell
# 1. SVG 아이콘을 멀티 사이즈 ICO로 변환
npm install --prefix scripts --no-save @resvg/resvg-js@2.6.2
node scripts/svg-to-ico.mjs assets/icon.svg build/icon.ico

# 2. Release 구성 및 빌드 (정적 /MT)
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

빌드된 파일은 `build/WinD-Plus.exe`에 생성됩니다.

## 라이선스 및 출처 표기

이 프로젝트는 **GNU General Public License v3.0 (GPL-3.0)** 라이선스를 따릅니다. 자세한 내용은 [LICENSE](../LICENSE)를 참조하세요.

- 상업적 이용이 허용됩니다.
- 수정 또는 재배포(컴파일된 바이너리 포함) 시 **반드시 GPL-3.0으로 소스를 공개**해야 하며 **원작자 및 공식 웹사이트 출처를 유지**해야 합니다: https://it365.janqi.com/win-d-plus/
