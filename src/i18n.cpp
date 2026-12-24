#include "i18n.h"
#include <windows.h>
#include <algorithm>
#include <cctype>

namespace {

const LangStrings kEn = {
    "en", L"English",
    L"Win+D shortcut customization && behavior utility",
    L"Code", L"Website",
    L"Win+D Shortcut Behavior",
    L"Active Window Monitor (focused monitor only)",
    L"Cursor Monitor (monitor under mouse cursor)",
    L"Windows Default (minimize all monitors)",
    L"Enable Win+D Override",
    L"Run at Windows Startup",
    L"Language:",
    L"Status: ",
    L"Paused (using Windows default Win+D)",
    L"Active - Focused Window Monitor",
    L"Active - Cursor Monitor",
    L"Active - Windows Default",
    L"New version", L"Download at website",
    L"Minimize to Tray", L"Exit",
    L"Show Settings", L"Hide Settings",
    L"New version ", L" - Download",
    L"Website", L"Source Code",
    L"Mode 1: Active Window Monitor",
    L"Mode 2: Cursor Monitor",
    L"Mode 3: Windows Default",
    L"Open App Folder",
    L" (New: "
};

const LangStrings kZh = {
    "zh", L"中文",
    L"Win+D 快捷键自定义、行为修改工具",
    L"开源", L"官网",
    L"Win+D 快捷键行为",
    L"活动窗口所在显示器（仅最小化/恢复当前焦点屏幕）",
    L"鼠标所在显示器（仅最小化/恢复鼠标指针所在屏幕）",
    L"Windows 原始行为（全部显示器回到桌面）",
    L"启用 Win+D 接管",
    L"开机自启动",
    L"界面语言：",
    L"状态：",
    L"已暂停接管（使用系统默认 Win+D）",
    L"运行中 - 活动窗口所在显示器",
    L"运行中 - 鼠标所在显示器",
    L"运行中 - Windows 原始行为",
    L"发现新版本", L"前往官网下载",
    L"最小化到托盘", L"退出程序",
    L"显示设置窗口", L"隐藏设置窗口",
    L"发现新版本 ", L" - 前往下载",
    L"官方网站", L"开源代码",
    L"模式 1：活动窗口所在显示器",
    L"模式 2：鼠标所在显示器",
    L"模式 3：Windows 原始行为",
    L"打开程序所在目录",
    L"（新版本: "
};

const LangStrings kZhTw = {
    "zh-tw", L"繁體",
    L"Win+D 快速鍵自訂與行為修改工具",
    L"原始碼", L"官網",
    L"Win+D 快速鍵行為",
    L"作用中視窗所在螢幕（僅最小化/還原焦點螢幕）",
    L"滑鼠游標所在螢幕（僅最小化/還原指標所在螢幕）",
    L"Windows 預設行為（所有螢幕回到桌面）",
    L"啟用 Win+D 接管",
    L"開機自動啟動",
    L"介面語言：",
    L"狀態：",
    L"已暫停接管（使用系統預設 Win+D）",
    L"執行中 - 作用中視窗所在螢幕",
    L"執行中 - 滑鼠游標所在螢幕",
    L"執行中 - Windows 預設行為",
    L"發現新版本", L"前往官網下載",
    L"最小化至系統匣", L"結束程式",
    L"顯示設定視窗", L"隱藏設定視窗",
    L"發現新版本 ", L" - 前往下載",
    L"官方網站", L"開源程式碼",
    L"模式 1：作用中視窗所在螢幕",
    L"模式 2：滑鼠游標所在螢幕",
    L"模式 3：Windows 預設行為",
    L"開啟程式資料夾",
    L"（新版本: "
};

const LangStrings kJa = {
    "ja", L"日本語",
    L"Win+D ショートカット動作カスタマイズツール",
    L"ソース", L"公式サイト",
    L"Win+D ショートカットの動作",
    L"アクティブウィンドウのモニター（フォーカス中の画面のみ）",
    L"カーソルのあるモニター（マウス位置の画面のみ）",
    L"Windows 標準（すべてのモニターを最小化）",
    L"Win+D の上書きを有効にする",
    L"Windows 起動時に自動実行",
    L"表示言語：",
    L"状態：",
    L"一時停止中（Windows 標準の Win+D を使用）",
    L"有効 - アクティブウィンドウのモニター",
    L"有効 - カーソルのあるモニター",
    L"有効 - Windows 標準",
    L"新しいバージョン", L"公式サイトからダウンロード",
    L"トレイに最小化", L"終了",
    L"設定を表示", L"設定を隠す",
    L"新バージョン ", L" - ダウンロード",
    L"公式サイト", L"ソースコード",
    L"モード 1：アクティブウィンドウのモニター",
    L"モード 2：カーソルのあるモニター",
    L"モード 3：Windows 標準",
    L"アプリフォルダーを開く",
    L" (最新: "
};

const LangStrings kDe = {
    "de", L"Deutsch",
    L"Win+D-Tastenkürzel anpassen && Verhalten steuern",
    L"Quellcode", L"Website",
    L"Verhalten von Win+D",
    L"Monitor des aktiven Fensters (nur fokussierter Bildschirm)",
    L"Monitor unter dem Mauszeiger (nur Mausbildschirm)",
    L"Windows-Standard (alle Bildschirme minimieren)",
    L"Win+D-Anpassung aktivieren",
    L"Mit Windows starten",
    L"Sprache:",
    L"Status: ",
    L"Pausiert (Windows-Standard Win+D)",
    L"Aktiv - Monitor des aktiven Fensters",
    L"Aktiv - Monitor unter dem Mauszeiger",
    L"Aktiv - Windows-Standard",
    L"Neue Version", L"Auf der Website herunterladen",
    L"In Tray minimieren", L"Beenden",
    L"Einstellungen anzeigen", L"Einstellungen ausblenden",
    L"Neue Version ", L" - Herunterladen",
    L"Website", L"Quellcode",
    L"Modus 1: Monitor des aktiven Fensters",
    L"Modus 2: Monitor unter dem Mauszeiger",
    L"Modus 3: Windows-Standard",
    L"Programmordner öffnen",
    L" (Neu: "
};

const LangStrings kFr = {
    "fr", L"Français",
    L"Personnalisation et contrôle du raccourci Win+D",
    L"Code", L"Site web",
    L"Comportement de Win+D",
    L"Écran de la fenêtre active (écran focalisé uniquement)",
    L"Écran sous le curseur (écran de la souris uniquement)",
    L"Comportement Windows par défaut (tous les écrans)",
    L"Activer le remplacement de Win+D",
    L"Lancer au démarrage de Windows",
    L"Langue :",
    L"Statut : ",
    L"En pause (Win+D par défaut de Windows)",
    L"Actif - Écran de la fenêtre active",
    L"Actif - Écran sous le curseur",
    L"Actif - Défaut Windows",
    L"Nouvelle version", L"Télécharger sur le site",
    L"Réduire dans la barre", L"Quitter",
    L"Afficher les paramètres", L"Masquer les paramètres",
    L"Nouvelle version ", L" - Télécharger",
    L"Site officiel", L"Code source",
    L"Mode 1 : Écran de la fenêtre active",
    L"Mode 2 : Écran sous le curseur",
    L"Mode 3 : Défaut Windows",
    L"Ouvrir le dossier de l'app",
    L" (Nouveau : "
};

const LangStrings kEs = {
    "es", L"Español",
    L"Personalización y control del atajo Win+D",
    L"Código", L"Sitio web",
    L"Comportamiento de Win+D",
    L"Monitor de la ventana activa (solo pantalla enfocada)",
    L"Monitor del cursor (solo pantalla bajo el ratón)",
    L"Predeterminado de Windows (minimizar todos)",
    L"Activar reemplazo de Win+D",
    L"Ejecutar al iniciar Windows",
    L"Idioma:",
    L"Estado: ",
    L"Pausado (Win+D predeterminado de Windows)",
    L"Activo - Monitor de la ventana activa",
    L"Activo - Monitor del cursor",
    L"Activo - Predeterminado de Windows",
    L"Nueva versión", L"Descargar en el sitio web",
    L"Minimizar a la bandeja", L"Salir",
    L"Mostrar configuración", L"Ocultar configuración",
    L"Nueva versión ", L" - Descargar",
    L"Sitio web", L"Código fuente",
    L"Modo 1: Monitor de la ventana activa",
    L"Modo 2: Monitor del cursor",
    L"Modo 3: Predeterminado de Windows",
    L"Abrir carpeta del programa",
    L" (Nueva: "
};

const LangStrings kIt = {
    "it", L"Italiano",
    L"Personalizzazione e comportamento scorciatoia Win+D",
    L"Codice", L"Sito web",
    L"Comportamento di Win+D",
    L"Monitor della finestra attiva (solo schermo attivo)",
    L"Monitor del cursore (solo schermo sotto il mouse)",
    L"Predefinito di Windows (riduci tutti gli schermi)",
    L"Attiva sostituzione Win+D",
    L"Avvia con Windows",
    L"Lingua:",
    L"Stato: ",
    L"In pausa (Win+D predefinito di Windows)",
    L"Attivo - Monitor finestra attiva",
    L"Attivo - Monitor del cursore",
    L"Attivo - Predefinito Windows",
    L"Nuova versione", L"Scarica dal sito",
    L"Riduci a icona", L"Esci",
    L"Mostra impostazioni", L"Nascondi impostazioni",
    L"Nuova versione ", L" - Scarica",
    L"Sito web", L"Codice sorgente",
    L"Modalità 1: Monitor finestra attiva",
    L"Modalità 2: Monitor del cursore",
    L"Modalità 3: Predefinito Windows",
    L"Apri cartella programma",
    L" (Nuova: "
};

const LangStrings kPt = {
    "pt", L"Português",
    L"Personalização e comportamento do atalho Win+D",
    L"Código", L"Site",
    L"Comportamento do Win+D",
    L"Monitor da janela ativa (apenas tela em foco)",
    L"Monitor do cursor (apenas tela sob o mouse)",
    L"Padrão do Windows (minimizar todos os monitores)",
    L"Ativar substituição do Win+D",
    L"Iniciar com o Windows",
    L"Idioma:",
    L"Estado: ",
    L"Pausado (Win+D padrão do Windows)",
    L"Ativo - Monitor da janela ativa",
    L"Ativo - Monitor do cursor",
    L"Ativo - Padrão do Windows",
    L"Nova versão", L"Baixar no site",
    L"Minimizar para bandeja", L"Sair",
    L"Mostrar configurações", L"Ocultar configurações",
    L"Nova versão ", L" - Baixar",
    L"Site oficial", L"Código-fonte",
    L"Modo 1: Monitor da janela ativa",
    L"Modo 2: Monitor do cursor",
    L"Modo 3: Padrão do Windows",
    L"Abrir pasta do programa",
    L" (Nova: "
};

const LangStrings kKo = {
    "ko", L"한국어",
    L"Win+D 단축키 동작 사용자 지정 도구",
    L"코드", L"웹사이트",
    L"Win+D 단축키 동작",
    L"활성 창 모니터 (포커스된 화면만 최소화/복원)",
    L"커서 위치 모니터 (마우스 포인터 화면만 최소화/복원)",
    L"Windows 기본 동작 (모든 모니터 최소화)",
    L"Win+D 재정의 사용",
    L"Windows 시작 시 자동 실행",
    L"언어:",
    L"상태: ",
    L"일시 중지됨 (Windows 기본 Win+D 사용)",
    L"실행 중 - 활성 창 모니터",
    L"실행 중 - 커서 위치 모니터",
    L"실행 중 - Windows 기본 동작",
    L"새 버전", L"웹사이트에서 다운로드",
    L"트레이로 최소화", L"종료",
    L"설정 표시", L"설정 숨기기",
    L"새 버전 ", L" - 다운로드",
    L"웹사이트", L"소스 코드",
    L"모드 1: 활성 창 모니터",
    L"모드 2: 커서 위치 모니터",
    L"모드 3: Windows 기본 동작",
    L"프로그램 폴더 열기",
    L" (새 버전: "
};

const LangStrings kPl = {
    "pl", L"Polski",
    L"Dostosowanie skrótu Win+D i jego zachowania",
    L"Kod", L"Strona",
    L"Zachowanie skrótu Win+D",
    L"Monitor aktywnego okna (tylko aktywny ekran)",
    L"Monitor kursora (ekran pod wskaźnikiem myszy)",
    L"Domyślnie dla Windows (minimalizuj wszystkie)",
    L"Włącz nadpisywanie Win+D",
    L"Uruchamiaj z systemem Windows",
    L"Język:",
    L"Status: ",
    L"Wstrzymano (domyślny Win+D Windows)",
    L"Aktywny - Monitor aktywnego okna",
    L"Aktywny - Monitor kursora",
    L"Aktywny - Domyślnie Windows",
    L"Nowa wersja", L"Pobierz ze strony",
    L"Minimalizuj do zasobnika", L"Zakończ",
    L"Pokaż ustawienia", L"Ukryj ustawienia",
    L"Nowa wersja ", L" - Pobierz",
    L"Strona WWW", L"Kod źródłowy",
    L"Tryb 1: Monitor aktywnego okna",
    L"Tryb 2: Monitor kursora",
    L"Tryb 3: Domyślnie Windows",
    L"Otwórz folder aplikacji",
    L" (Nowa: "
};

const LangStrings kTr = {
    "tr", L"Türkçe",
    L"Win+D kısayol özelleştirme ve davranış aracı",
    L"Kod", L"Web Sitesi",
    L"Win+D Kısayol Davranışı",
    L"Etkin Pencere Monitörü (yalnızca odaklı ekran)",
    L"İmleç Monitörü (fare imlecinin altındaki ekran)",
    L"Windows Varsayılanı (tüm monitörleri küçült)",
    L"Win+D Geçersiz Kılmayı Etkinleştir",
    L"Windows Başlangıcında Çalıştır",
    L"Dil:",
    L"Durum: ",
    L"Duraklatıldı (Windows varsayılan Win+D)",
    L"Etkin - Etkin Pencere Monitörü",
    L"Etkin - İmleç Monitörü",
    L"Etkin - Windows Varsayılanı",
    L"Yeni sürüm", L"Web sitesinden indir",
    L"Tepsiye Küçült", L"Çıkış",
    L"Ayarları Göster", L"Ayarları Gizle",
    L"Yeni sürüm ", L" - İndir",
    L"Web Sitesi", L"Kaynak Kodu",
    L"Mod 1: Etkin Pencere Monitörü",
    L"Mod 2: İmleç Monitörü",
    L"Mod 3: Windows Varsayılanı",
    L"Uygulama Klasörünü Aç",
    L" (Yeni: "
};

const LangStrings kRu = {
    "ru", L"Русский",
    L"Настройка поведения сочетания клавиш Win+D",
    L"Код", L"Сайт",
    L"Поведение Win+D",
    L"Монитор активного окна (только текущий экран)",
    L"Монитор под курсором (экран под указателем мыши)",
    L"Стандарт Windows (свернуть все мониторы)",
    L"Включить перехват Win+D",
    L"Запускать вместе с Windows",
    L"Язык:",
    L"Статус: ",
    L"Пауза (стандартный Win+D Windows)",
    L"Активно - Монитор активного окна",
    L"Активно - Монитор под курсором",
    L"Активно - Стандарт Windows",
    L"Новая версия", L"Скачать на сайте",
    L"Свернуть в трей", L"Выход",
    L"Показать настройки", L"Скрыть настройки",
    L"Новая версия ", L" - Скачать",
    L"Веб-сайт", L"Исходный код",
    L"Режим 1: Монитор активного окна",
    L"Режим 2: Монитор под курсором",
    L"Режим 3: Стандарт Windows",
    L"Открыть папку программы",
    L" (Нов.: "
};

const LangStrings kAr = {
    "ar", L"العربية",
    L"أداة تخصيص وتعديل سلوك اختصار Win+D",
    L"الكود", L"الموقع",
    L"سلوك اختصار Win+D",
    L"شاشة النافذة النشطة (الشاشة المركّز عليها فقط)",
    L"شاشة المؤشر (الشاشة تحت مؤشر الفأرة فقط)",
    L"افتراضي Windows (تصغير جميع الشاشات)",
    L"تفعيل تخصيص Win+D",
    L"التشغيل مع بدء Windows",
    L"اللغة:",
    L"الحالة: ",
    L"متوقف مؤقتاً (استخدام Win+D الافتراضي)",
    L"نشط - شاشة النافذة النشطة",
    L"نشط - شاشة المؤشر",
    L"نشط - افتراضي Windows",
    L"إصدار جديد", L"التنزيل من الموقع",
    L"تصغير إلى العلبة", L"خروج",
    L"إظهار الإعدادات", L"إخفاء الإعدادات",
    L"إصدار جديد ", L" - تنزيل",
    L"الموقع الرسمي", L"الكود المصدري",
    L"الوضع 1: شاشة النافذة النشطة",
    L"الوضع 2: شاشة المؤشر",
    L"الوضع 3: افتراضي Windows",
    L"فتح مجلد البرنامج",
    L" (جديد: "
};

const LangStrings kHi = {
    "hi", L"हिन्दी",
    L"Win+D शॉर्टकट कस्टमाइज़ेशन और व्यवहार टूल",
    L"कोड", L"वेबसाइट",
    L"Win+D शॉर्टकट व्यवहार",
    L"सक्रिय विंडो मॉनिटर (केवल फ़ोकस स्क्रीन)",
    L"कर्सर मॉनिटर (माउस पॉइंटर वाली स्क्रीन)",
    L"Windows डिफ़ॉल्ट (सभी मॉनिटर मिनिमाइज़ करें)",
    L"Win+D ओवरराइड सक्षम करें",
    L"Windows स्टार्टअप पर चलाएँ",
    L"भाषा:",
    L"स्थिति: ",
    L"रोका गया (Windows डिफ़ॉल्ट Win+D)",
    L"सक्रिय - सक्रिय विंडो मॉनिटर",
    L"सक्रिय - कर्सर मॉनिटर",
    L"सक्रिय - Windows डिफ़ॉल्ट",
    L"नया संस्करण", L"वेबसाइट से डाउनलोड करें",
    L"ट्रे में छोटा करें", L"बाहर निकलें",
    L"सेटिंग्स दिखाएँ", L"सेटिंग्स छिपाएँ",
    L"नया संस्करण ", L" - डाउनलोड",
    L"वेबसाइट", L"स्रोत कोड",
    L"मोड 1: सक्रिय विंडो मॉनिटर",
    L"मोड 2: कर्सर मॉनिटर",
    L"मोड 3: Windows डिफ़ॉल्ट",
    L"ऐप फ़ोल्डर खोलें",
    L" (नया: "
};

const LangStrings kId = {
    "id", L"Bahasa Indonesia",
    L"Alat kustomisasi && perilaku pintasan Win+D",
    L"Kode", L"Situs Web",
    L"Perilaku Pintasan Win+D",
    L"Monitor Jendela Aktif (hanya layar yang fokus)",
    L"Monitor Kursor (layar di bawah kursor mouse)",
    L"Default Windows (minimalkan semua monitor)",
    L"Aktifkan Penggantian Win+D",
    L"Jalankan saat Windows Mulai",
    L"Bahasa:",
    L"Status: ",
    L"Dijeda (menggunakan Win+D bawaan Windows)",
    L"Aktif - Monitor Jendela Aktif",
    L"Aktif - Monitor Kursor",
    L"Aktif - Default Windows",
    L"Versi baru", L"Unduh di situs web",
    L"Perkecil ke Baki", L"Keluar",
    L"Tampilkan Pengaturan", L"Sembunyikan Pengaturan",
    L"Versi baru ", L" - Unduh",
    L"Situs Web", L"Kode Sumber",
    L"Mode 1: Monitor Jendela Aktif",
    L"Mode 2: Monitor Kursor",
    L"Mode 3: Default Windows",
    L"Buka Folder Aplikasi",
    L" (Baru: "
};

const LangStrings kVi = {
    "vi", L"Tiếng Việt",
    L"Công cụ tùy chỉnh hành vi phím tắt Win+D",
    L"Mã nguồn", L"Trang web",
    L"Hành vi phím tắt Win+D",
    L"Màn hình cửa sổ đang mở (chỉ màn hình đang chọn)",
    L"Màn hình con trỏ chuột (màn hình dưới con trỏ)",
    L"Mặc định Windows (thu nhỏ tất cả màn hình)",
    L"Bật ghi đè Win+D",
    L"Chạy cùng Windows khi khởi động",
    L"Ngôn ngữ:",
    L"Trạng thái: ",
    L"Tạm dừng (dùng Win+D mặc định của Windows)",
    L"Đang chạy - Màn hình cửa sổ đang mở",
    L"Đang chạy - Màn hình con trỏ chuột",
    L"Đang chạy - Mặc định Windows",
    L"Phiên bản mới", L"Tải về tại trang web",
    L"Thu nhỏ vào khay", L"Thoát",
    L"Hiện cài đặt", L"Ẩn cài đặt",
    L"Phiên bản mới ", L" - Tải về",
    L"Trang web", L"Mã nguồn",
    L"Chế độ 1: Màn hình cửa sổ đang mở",
    L"Chế độ 2: Màn hình con trỏ chuột",
    L"Chế độ 3: Mặc định Windows",
    L"Mở thư mục ứng dụng",
    L" (Mới: "
};

const LangStrings kTh = {
    "th", L"ไทย",
    L"เครื่องมือปรับแต่งการทำงานของปุ่มลัด Win+D",
    L"โค้ด", L"เว็บไซต์",
    L"การทำงานของปุ่มลัด Win+D",
    L"จอภาพของหน้าต่างที่ใช้งานอยู่ (เฉพาะจอที่โฟกัส)",
    L"จอภาพที่เคอร์เซอร์เมาส์อยู่ (เฉพาะจอใต้เมาส์)",
    L"ค่าเริ่มต้นของ Windows (ย่อทุกหน้าจอ)",
    L"เปิดใช้งานการแทนที่ Win+D",
    L"เริ่มทำงานพร้อม Windows",
    L"ภาษา:",
    L"สถานะ: ",
    L"หยุดชั่วคราว (ใช้ Win+D ปกติของ Windows)",
    L"ทำงานอยู่ - จอของหน้าต่างที่ใช้งาน",
    L"ทำงานอยู่ - จอที่เคอร์เซอร์อยู่",
    L"ทำงานอยู่ - ค่าเริ่มต้น Windows",
    L"มีเวอร์ชันใหม่", L"ดาวน์โหลดที่เว็บไซต์",
    L"ย่อลงถาดระบบ", L"ออก",
    L"แสดงการตั้งค่า", L"ซ่อนการตั้งค่า",
    L"เวอร์ชันใหม่ ", L" - ดาวน์โหลด",
    L"เว็บไซต์", L"ซอร์สโค้ด",
    L"โหมด 1: จอของหน้าต่างที่ใช้งาน",
    L"โหมด 2: จอที่เคอร์เซอร์อยู่",
    L"โหมด 3: ค่าเริ่มต้น Windows",
    L"เปิดโฟลเดอร์โปรแกรม",
    L" (ใหม่: "
};

const LangStrings kFil = {
    "fil", L"Filipino",
    L"Tool para i-customize ang kilos ng Win+D",
    L"Code", L"Website",
    L"Kilos ng Win+D Shortcut",
    L"Monitor ng Aktibong Window (naka-focus na screen lang)",
    L"Monitor ng Cursor (screen sa ilalim ng mouse)",
    L"Default ng Windows (i-minimize lahat ng monitor)",
    L"I-enable ang Win+D Override",
    L"Patakbuhin pag-start ng Windows",
    L"Wika:",
    L"Katayuan: ",
    L"Naka-pause (gamit ang default na Win+D)",
    L"Aktibo - Monitor ng Aktibong Window",
    L"Aktibo - Monitor ng Cursor",
    L"Aktibo - Default ng Windows",
    L"Bagong bersyon", L"I-download sa website",
    L"I-minimize sa Tray", L"Lumabas",
    L"Ipakita ang Settings", L"Itago ang Settings",
    L"Bagong bersyon ", L" - I-download",
    L"Website", L"Source Code",
    L"Mode 1: Monitor ng Aktibong Window",
    L"Mode 2: Monitor ng Cursor",
    L"Mode 3: Default ng Windows",
    L"Buksan ang App Folder",
    L" (Bago: "
};

const LangStrings kMs = {
    "ms", L"Bahasa Melayu",
    L"Utiliti penyesuaian && kelakuan pintasan Win+D",
    L"Kod", L"Laman Web",
    L"Kelakuan Pintasan Win+D",
    L"Monitor Tetingkap Aktif (skrin difokuskan sahaja)",
    L"Monitor Kursor (skrin di bawah tetikus)",
    L"Lalai Windows (minimumkan semua monitor)",
    L"Dayakan Penggantian Win+D",
    L"Jalankan semasa Windows Bermula",
    L"Bahasa:",
    L"Status: ",
    L"Dijeda (guna Win+D lalai Windows)",
    L"Aktif - Monitor Tetingkap Aktif",
    L"Aktif - Monitor Kursor",
    L"Aktif - Lalai Windows",
    L"Versi baharu", L"Muat turun di laman web",
    L"Minimumkan ke Dulang", L"Keluar",
    L"Papar Tetapan", L"Sembunyi Tetapan",
    L"Versi baharu ", L" - Muat turun",
    L"Laman Web", L"Kod Sumber",
    L"Mod 1: Monitor Tetingkap Aktif",
    L"Mod 2: Monitor Kursor",
    L"Mod 3: Lalai Windows",
    L"Buka Folder Aplikasi",
    L" (Baharu: "
};

const LangStrings kFa = {
    "fa", L"فارسی",
    L"ابزار شخصی‌سازی و تغییر عملکرد میانبر Win+D",
    L"کد", L"وب‌سایت",
    L"عملکرد میانبر Win+D",
    L"نمایشگر پنجره فعال (فقط صفحه دارای فوکوس)",
    L"نمایشگر نشانگر (صفحه زیر نشانگر ماوس)",
    L"پیش‌فرض ویندوز (کوچک‌کردن همه نمایشگرها)",
    L"فعال‌سازی جایگزینی Win+D",
    L"اجرا هنگام راه‌اندازی ویندوز",
    L"زبان:",
    L"وضعیت: ",
    L"متوقف (استفاده از Win+D پیش‌فرض)",
    L"فعال - نمایشگر پنجره فعال",
    L"فعال - نمایشگر نشانگر",
    L"فعال - پیش‌فرض ویندوز",
    L"نسخه جدید", L"دانلود از وب‌سایت",
    L"کوچک‌کردن در سینی", L"خروج",
    L"نمایش تنظیمات", L"مخفی‌کردن تنظیمات",
    L"نسخه جدید ", L" - دانلود",
    L"وب‌سایت", L"کد منبع",
    L"حالت ۱: نمایشگر پنجره فعال",
    L"حالت ۲: نمایشگر نشانگر",
    L"حالت ۳: پیش‌فرض ویندوز",
    L"باز کردن پوشه برنامه",
    L" (جدید: "
};

const LangStrings kUk = {
    "uk", L"Українська",
    L"Налаштування поведінки комбінації клавіш Win+D",
    L"Код", L"Сайт",
    L"Поведінка Win+D",
    L"Монітор активного вікна (лише поточний екран)",
    L"Монітор під курсором (екран під вказівником миші)",
    L"Стандарт Windows (згорнути всі монітори)",
    L"Увімкнути перехоплення Win+D",
    L"Запускати разом із Windows",
    L"Мова:",
    L"Статус: ",
    L"Призупинено (стандартний Win+D Windows)",
    L"Активно - Монітор активного вікна",
    L"Активно - Монітор під курсором",
    L"Активно - Стандарт Windows",
    L"Нова версія", L"Завантажити на сайті",
    L"Згорнути в трей", L"Вихід",
    L"Показати налаштування", L"Приховати налаштування",
    L"Нова версія ", L" - Завантажити",
    L"Вебсайт", L"Вихідний код",
    L"Режим 1: Монітор активного вікна",
    L"Режим 2: Монітор під курсором",
    L"Режим 3: Стандарт Windows",
    L"Відкрити теку програми",
    L" (Нова: "
};

const LangStrings kUz = {
    "uz", L"Oʻzbekcha",
    L"Win+D tugmalar birikmasini sozlash vositasi",
    L"Kod", L"Veb-sayt",
    L"Win+D tugmasi harakati",
    L"Faol oyna monitori (faqat fokuslangan ekran)",
    L"Kursor monitori (sichqoncha ostidagi ekran)",
    L"Windows standarti (barcha ekranlarni yig'ish)",
    L"Win+D almashtirishni yoqish",
    L"Windows bilan birga ishga tushirish",
    L"Til:",
    L"Holat: ",
    L"To'xtatilgan (Windows standart Win+D)",
    L"Faol - Faol oyna monitori",
    L"Faol - Kursor monitori",
    L"Faol - Windows standarti",
    L"Yangi versiya", L"Saytdan yuklab olish",
    L"Treyga yashirish", L"Chiqish",
    L"Sozlamalarni ko'rsatish", L"Sozlamalarni yashirish",
    L"Yangi versiya ", L" - Yuklab olish",
    L"Veb-sayt", L"Manba kodi",
    L"1-rejim: Faol oyna monitori",
    L"2-rejim: Kursor monitori",
    L"3-rejim: Windows standarti",
    L"Ilova papkasini ochish",
    L" (Yangi: "
};

const LangStrings kSw = {
    "sw", L"Kiswahili",
    L"Zana ya kubadilisha tabia ya mkato wa Win+D",
    L"Msimbo", L"Tovuti",
    L"Tabia ya Mkato wa Win+D",
    L"Skrini ya Dirisha Amilifu (skrini yenye lengo tu)",
    L"Skrini ya Kielekezi (skrini chini ya kipanya)",
    L"Chaguo-msingi la Windows (punguza skrini zote)",
    L"Wezesha Mbadala wa Win+D",
    L"Endesha Windows Inapoanza",
    L"Lugha:",
    L"Hali: ",
    L"Imesimamishwa (Win+D ya kawaida ya Windows)",
    L"Inafanya kazi - Skrini ya Dirisha Amilifu",
    L"Inafanya kazi - Skrini ya Kielekezi",
    L"Inafanya kazi - Chaguo-msingi la Windows",
    L"Toleo jipya", L"Pakua kwenye tovuti",
    L"Ficha kwenye Trei", L"Toka",
    L"Onyesha Mipangilio", L"Ficha Mipangilio",
    L"Toleo jipya ", L" - Pakua",
    L"Tovuti", L"Msimbo Chanzo",
    L"Hali 1: Skrini ya Dirisha Amilifu",
    L"Hali 2: Skrini ya Kielekezi",
    L"Hali 3: Chaguo-msingi la Windows",
    L"Fungua Folda ya Programu",
    L" (Mpya: "
};

const LangStrings kAm = {
    "am", L"አማርኛ",
    L"የ Win+D አቋራጭ ባህሪ ማስተካከያ መሣሪያ",
    L"ኮድ", L"ድረ-ገጽ",
    L"የ Win+D አቋራጭ ባህሪ",
    L"የነቃ መስኮት ማሳያ (ትኩረት ያለበት ስክሪን ብቻ)",
    L"የጠቋሚ ማሳያ (ከመዳፊያው በታች ያለው ስክሪን)",
    L"የ Windows ነባሪ (ሁሉንም ማሳያዎች አሳንስ)",
    L"የ Win+D መተካትን አንቃ",
    L"Windows ሲጀምር አስጀምር",
    L"ቋንቋ:",
    L"ሁኔታ: ",
    L"ቆሟል (የ Windows ነባሪ Win+D)",
    L"ንቁ - የነቃ መስኮት ማሳያ",
    L"ንቁ - የጠቋሚ ማሳያ",
    L"ንቁ - የ Windows ነባሪ",
    L"አዲስ ስሪት", L"ከድረ-ገጽ ያውርዱ",
    L"ወደ ትሪ አሳንስ", L"ውጣ",
    L"ቅንብሮችን አሳይ", L"ቅንብሮችን ደብቅ",
    L"አዲስ ስሪት ", L" - አውርድ",
    L"ድረ-ገጽ", L"ምንጭ ኮድ",
    L"ሁኔታ 1: የነቃ መስኮት ማሳያ",
    L"ሁኔታ 2: የጠቋሚ ማሳያ",
    L"ሁኔታ 3: የ Windows ነባሪ",
    L"የመተግበሪያ አቃፊ ክፈት",
    L" (አዲስ: "
};

const LangStrings kMy = {
    "my", L"မြန်မာဘာသာ",
    L"Win+D ဖြတ်လမ်းခလုတ် ပြုပြင်ရေးကိရိယာ",
    L"ကုဒ်", L"ဝဘ်ဆိုက်",
    L"Win+D ဖြတ်လမ်းခလုတ် အမူအကျင့်",
    L"လက်ရှိဝင်းဒိုး မော်နီတာ (အာရုံစိုက်ထားသော မျက်နှာပြင်သာ)",
    L"ကာဆာ မော်နီတာ (မောက်စ်အောက်ရှိ မျက်နှာပြင်)",
    L"Windows မူလအတိုင်း (မော်နီတာအားလုံး ချုံ့မည်)",
    L"Win+D အစားထိုးမှုကို ဖွင့်မည်",
    L"Windows စတင်ချိန်တွင် ဖွင့်မည်",
    L"ဘာသာစကား:",
    L"အခြေအနေ: ",
    L"ခေတ္တရပ်ထားသည် (Windows မူလ Win+D)",
    L"အသုံးပြုနေသည် - လက်ရှိဝင်းဒိုး မော်နီတာ",
    L"အသုံးပြုနေသည် - ကာဆာ မော်နီတာ",
    L"အသုံးပြုနေသည် - Windows မူလ",
    L"ဗားရှင်းအသစ်", L"ဝဘ်ဆိုက်တွင် ဒေါင်းလုဒ်လုပ်ရန်",
    L"Tray သို့ ချုံ့မည်", L"ထွက်မည်",
    L"ဆက်တင်များ ပြရန်", L"ဆက်တင်များ ဝှက်ရန်",
    L"ဗားရှင်းအသစ် ", L" - ဒေါင်းလုဒ်",
    L"ဝဘ်ဆိုက်", L"ရင်းမြစ်ကုဒ်",
    L"မုဒ် ၁: လက်ရှိဝင်းဒိုး မော်နီတာ",
    L"မုဒ် ၂: ကာဆာ မော်နီတာ",
    L"မုဒ် ၃: Windows မူလ",
    L"အက်ပ်ဖိုင်တွဲ ဖွင့်ရန်",
    L" (အသစ်: "
};

const LangStrings kUr = {
    "ur", L"اردو",
    L"Win+D شارٹ کٹ کے رویے کو تبدیل کرنے کا ٹول",
    L"کوڈ", L"ویب سائٹ",
    L"Win+D شارٹ کٹ کا رویہ",
    L"فعال ونڈو مانیٹر (صرف فوکس اسکرین)",
    L"کرسر مانیٹر (ماؤس کے نیچے والی اسکرین)",
    L"Windows ڈیفالٹ (تمام مانیٹرز کو چھوٹا کریں)",
    L"Win+D تبدیلی فعال کریں",
    L"Windows کے ساتھ شروع کریں",
    L"زبان:",
    L"حالت: ",
    L"موقوف (Windows کا ڈیفالٹ Win+D)",
    L"فعال - فعال ونڈو مانیٹر",
    L"فعال - کرسر مانیٹر",
    L"فعال - Windows ڈیفالٹ",
    L"نیا ورژن", L"ویب سائٹ سے ڈاؤن لوڈ کریں",
    L"ٹرے میں چھوٹا کریں", L"بند کریں",
    L"ترتیبات دکھائیں", L"ترتیبات چھپائیں",
    L"نیا ورژن ", L" - ڈاؤن لوڈ",
    L"ویب سائٹ", L"سورس کوڈ",
    L"موڈ 1: فعال ونڈو مانیٹر",
    L"موڈ 2: کرسر مانیٹر",
    L"موڈ 3: Windows ڈیفالٹ",
    L"ایپ فولڈر کھولیں",
    L" (نیا: "
};

const LangStrings kTa = {
    "ta", L"தமிழ்",
    L"Win+D குறுக்குவழி செயல்பாடு மாற்றும் கருவி",
    L"குறியீடு", L"இணையதளம்",
    L"Win+D குறுக்குவழி செயல்பாடு",
    L"செயலில் உள்ள சாளரத் திரை (கவனம் உள்ள திரை மட்டும்)",
    L"சுட்டி சுட்டும் திரை (மவுஸ் உள்ள திரை மட்டும்)",
    L"Windows இயல்புநிலை (அனைத்துத் திரைகளையும் சிறிதாக்கு)",
    L"Win+D மாற்றத்தை இயக்கு",
    L"Windows தொடக்கத்தில் இயக்கு",
    L"மொழி:",
    L"நிலை: ",
    L"இடைநிறுத்தப்பட்டது (Windows இயல்புநிலை Win+D)",
    L"செயலில் - செயலில் உள்ள சாளரத் திரை",
    L"செயலில் - சுட்டி சுட்டும் திரை",
    L"செயலில் - Windows இயல்புநிலை",
    L"புதிய பதிப்பு", L"இணையதளத்தில் பதிவிறக்கவும்",
    L"ட்ரேயில் சிறிதாக்கு", L"வெளியேறு",
    L"அமைப்புகளைக் காட்டு", L"அமைப்புகளை மறை",
    L"புதிய பதிப்பு ", L" - பதிவிறக்கு",
    L"இணையதளம்", L"மூலக் குறியீடு",
    L"முறை 1: செயலில் உள்ள சாளரத் திரை",
    L"முறை 2: சுட்டி சுட்டும் திரை",
    L"முறை 3: Windows இயல்புநிலை",
    L"செயலி கோப்புறையைத் திற",
    L" (புதியது: "
};

const LangStrings kTe = {
    "te", L"తెలుగు",
    L"Win+D షార్ట్‌కట్ ప్రవర్తన మార్పు సాధనం",
    L"కోడ్", L"వెబ్‌సైట్",
    L"Win+D షార్ట్‌కట్ ప్రవర్తన",
    L"యాక్టివ్ విండో మానిటర్ (ఫోకస్ ఉన్న స్క్రీన్ మాత్రమే)",
    L"కర్సర్ మానిటర్ (మౌస్ పాయింటర్ ఉన్న స్క్రీన్)",
    L"Windows డిఫాల్ట్ (అన్ని మానిటర్లను చిన్నది చేయి)",
    L"Win+D ఓవర్‌రైడ్‌ను ప్రారంభించు",
    L"Windows ప్రారంభంలో రన్ చేయి",
    L"భాష:",
    L"స్థితి: ",
    L"పాజ్ చేయబడింది (Windows డిఫాల్ట్ Win+D)",
    L"యాక్టివ్ - యాక్టివ్ విండో మానిటర్",
    L"యాక్టివ్ - కర్సర్ మానిటర్",
    L"యాక్టివ్ - Windows డిఫాల్ట్",
    L"కొత్త వెర్షన్", L"వెబ్‌సైట్‌లో డౌన్‌లోడ్ చేయండి",
    L"ట్రేకు తగ్గించు", L"నిష్క్రమించు",
    L"సెట్టింగ్‌లు చూపు", L"సెట్టింగ్‌లు దాచు",
    L"కొత్త వెర్షన్ ", L" - డౌన్‌లోడ్",
    L"వెబ్‌సైట్", L"సోర్స్ కోడ్",
    L"మోడ్ 1: యాక్టివ్ విండో మానిటర్",
    L"మోడ్ 2: కర్సర్ మానిటర్",
    L"మోడ్ 3: Windows డిఫాల్ట్",
    L"యాప్ ఫోల్డర్ తెరువు",
    L" (కొత్తది: "
};

const LangStrings kBn = {
    "bn", L"বাংলা",
    L"Win+D শর্টকাট আচরণ পরিবর্তনের টুল",
    L"কোড", L"ওয়েবসাইট",
    L"Win+D শর্টকাট আচরণ",
    L"সক্রিয় উইন্ডো মনিটর (শুধু ফোকাস থাকা স্ক্রিন)",
    L"কার্সার মনিটর (মাউস পয়েন্টারের নিচের স্ক্রিন)",
    L"Windows ডিফল্ট (সব মনিটর ছোট করুন)",
    L"Win+D ওভাররাইড চালু করুন",
    L"Windows শুরুর সাথে চালু করুন",
    L"ভাষা:",
    L"অবস্থা: ",
    L"বিরতি (Windows ডিফল্ট Win+D ব্যবহৃত হচ্ছে)",
    L"সক্রিয় - সক্রিয় উইন্ডো মনিটর",
    L"সক্রিয় - কার্সার মনিটর",
    L"সক্রিয় - Windows ডিফল্ট",
    L"নতুন সংস্করণ", L"ওয়েবসাইট থেকে ডাউনলোড করুন",
    L"ট্রেতে ছোট করুন", L"প্রস্থান",
    L"সেটিংস দেখান", L"সেটিংস লুকান",
    L"নতুন সংস্করণ ", L" - ডাউনলোড",
    L"ওয়েবসাইট", L"সোর্স কোড",
    L"মোড ১: সক্রিয় উইন্ডো মনিটর",
    L"মোড ২: কার্সার মনিটর",
    L"মোড ৩: Windows ডিফল্ট",
    L"অ্যাপ ফোল্ডার খুলুন",
    L" (নতুন: "
};

const std::vector<const LangStrings*> kAllLanguages = {
    &kEn, &kZh, &kZhTw, &kJa, &kDe, &kFr, &kEs, &kIt, &kPt, &kKo,
    &kPl, &kTr, &kRu, &kAr, &kHi, &kId, &kVi, &kTh, &kFil, &kMs,
    &kFa, &kUk, &kUz, &kSw, &kAm, &kMy, &kUr, &kTa, &kTe, &kBn
};

std::string ToLowerAscii(std::wstring wstr) {
    std::string out;
    out.reserve(wstr.size());
    for (wchar_t ch : wstr) {
        if (ch >= L'A' && ch <= L'Z') {
            out.push_back(static_cast<char>(ch - L'A' + L'a'));
        } else if (ch < 128) {
            out.push_back(static_cast<char>(ch));
        }
    }
    return out;
}

} // namespace

const std::vector<const LangStrings*>& GetAllLanguages() {
    return kAllLanguages;
}

const LangStrings& GetLangStrings(const std::string& code) {
    for (const auto* lang : kAllLanguages) {
        if (code == lang->code) {
            return *lang;
        }
    }
    return kEn;
}

std::string DetectSystemLanguage() {
    wchar_t localeBuf[LOCALE_NAME_MAX_LENGTH] = {};
    if (GetUserDefaultLocaleName(localeBuf, LOCALE_NAME_MAX_LENGTH) <= 0) {
        return "en";
    }
    std::string loc = ToLowerAscii(localeBuf);
    if (loc.rfind("zh-tw", 0) == 0 || loc.rfind("zh-hk", 0) == 0 ||
        loc.rfind("zh-mo", 0) == 0 || loc.rfind("zh-hant", 0) == 0) {
        return "zh-tw";
    }
    if (loc.rfind("zh", 0) == 0) {
        return "zh";
    }

    size_t dash = loc.find('-');
    std::string primary = (dash == std::string::npos) ? loc : loc.substr(0, dash);
    if (primary == "tl") {
        primary = "fil";
    } else if (primary == "in") {
        primary = "id";
    }

    for (const auto* lang : kAllLanguages) {
        if (primary == lang->code) {
            return lang->code;
        }
    }
    return "en";
}
