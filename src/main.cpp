#include "app_info.h"
#include "config.h"
#include "i18n.h"
#include "resource.h"
#include "update_checker.h"
#include "window_manager.h"

#include <windows.h>
#include <shellapi.h>
#include <commctrl.h>
#include <string>

namespace {

constexpr UINT WM_APP_TRAY = WM_APP + 1;
constexpr UINT WM_APP_TOGGLE_DESKTOP = WM_APP + 2;
constexpr UINT WM_APP_SHOW_WINDOW = WM_APP + 3;
constexpr UINT WM_APP_UPDATE_FOUND = WM_APP + 4;
constexpr UINT kTrayIconId = 1;

HINSTANCE g_hInst = nullptr;
HWND g_mainHwnd = nullptr;
HHOOK g_keyboardHook = nullptr;
UINT g_taskbarCreatedMsg = 0;
HFONT g_titleFont = nullptr;
HICON g_headerIcon = nullptr;

AppConfig g_config;
WindowManager g_windowManager;
NOTIFYICONDATAW g_nid = {};
std::wstring g_latestVersion;

void SendDummyKeyToSuppressStartMenu() {
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = 0xFF;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = 0xFF;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

bool IsWinKeyPressed() {
    return (GetAsyncKeyState(VK_LWIN) & 0x8000) != 0 ||
           (GetAsyncKeyState(VK_RWIN) & 0x8000) != 0;
}

bool IsOtherModifierPressed() {
    return (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0 ||
           (GetAsyncKeyState(VK_MENU) & 0x8000) != 0 ||
           (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
}

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN)) {
        const auto* kbd = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        const bool isInjected = (kbd->flags & LLKHF_INJECTED) != 0;

        if (!isInjected && kbd->vkCode == 'D' && IsWinKeyPressed() && !IsOtherModifierPressed()) {
            if (g_config.enabled && g_config.mode != DesktopMode::WindowsDefault &&
                GetSystemMetrics(SM_CMONITORS) > 1) {
                SendDummyKeyToSuppressStartMenu();
                if (g_mainHwnd != nullptr) {
                    PostMessageW(g_mainHwnd, WM_APP_TOGGLE_DESKTOP, 0, 0);
                }
                return 1; // Swallow Win+D so Windows does not minimize all monitors.
            }
        }
    }
    return CallNextHookEx(g_keyboardHook, nCode, wParam, lParam);
}

void AddTrayIcon(HWND hwnd) {
    ZeroMemory(&g_nid, sizeof(g_nid));
    g_nid.cbSize = sizeof(NOTIFYICONDATAW);
    g_nid.hWnd = hwnd;
    g_nid.uID = kTrayIconId;
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    g_nid.uCallbackMessage = WM_APP_TRAY;
    g_nid.hIcon = static_cast<HICON>(LoadImageW(
        g_hInst, MAKEINTRESOURCEW(IDI_APP_ICON), IMAGE_ICON,
        GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR));
    if (g_nid.hIcon == nullptr) {
        g_nid.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    }
    wcsncpy_s(g_nid.szTip, APP_TITLE_W, _TRUNCATE);
    Shell_NotifyIconW(NIM_ADD, &g_nid);
}

void UpdateTrayTooltip() {
    if (g_nid.hWnd == nullptr) {
        return;
    }
    const LangStrings& lang = GetLangStrings(g_config.languageCode);
    std::wstring tip = APP_TITLE_W;
    if (!g_latestVersion.empty()) {
        tip += std::wstring(lang.trayTipNewPrefix) + g_latestVersion + L")";
    }
    wcsncpy_s(g_nid.szTip, tip.c_str(), _TRUNCATE);
    g_nid.uFlags = NIF_TIP;
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
}

void RemoveTrayIcon() {
    if (g_nid.hWnd != nullptr) {
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
    }
}

void UpdateStatusLabel(HWND hwnd) {
    const LangStrings& lang = GetLangStrings(g_config.languageCode);
    std::wstring status = lang.statusPrefix;
    if (!g_config.enabled) {
        status += lang.statusPaused;
    } else {
        switch (g_config.mode) {
            case DesktopMode::ActiveWindowMonitor:
                status += lang.statusActiveWin;
                break;
            case DesktopMode::CursorMonitor:
                status += lang.statusCursor;
                break;
            case DesktopMode::WindowsDefault:
                status += lang.statusDefault;
                break;
        }
    }
    SetDlgItemTextW(hwnd, IDC_LBL_STATUS, status.c_str());
}

void UpdateBannerText(HWND hwnd) {
    if (g_latestVersion.empty()) {
        return;
    }
    const LangStrings& lang = GetLangStrings(g_config.languageCode);
    std::wstring linkText =
        std::wstring(lang.updateBannerPrefix) + L" " + g_latestVersion +
        L" <a href=\"https://it365.janqi.com/win-d-plus/\">" +
        lang.updateBannerLink + L"</a>";
    SetDlgItemTextW(hwnd, IDC_LINK_UPDATE, linkText.c_str());
    ShowWindow(GetDlgItem(hwnd, IDC_LINK_UPDATE), SW_SHOW);
}

void ApplyLanguage(HWND hwnd) {
    const LangStrings& lang = GetLangStrings(g_config.languageCode);
    SetDlgItemTextW(hwnd, IDC_APP_DESC, lang.appDesc);

    std::wstring codeLink = std::wstring(L"<a href=\"https://github.com/ok365/WinD-Plus\">") + lang.linkCode + L"</a>";
    std::wstring webLink = std::wstring(L"<a href=\"https://it365.janqi.com/win-d-plus/\">") + lang.linkWebsite + L"</a>";
    SetDlgItemTextW(hwnd, IDC_LINK_GITHUB, codeLink.c_str());
    SetDlgItemTextW(hwnd, IDC_LINK_WEBSITE, webLink.c_str());

    SetDlgItemTextW(hwnd, IDC_GROUP_MODE, lang.groupMode);
    SetDlgItemTextW(hwnd, IDC_RADIO_ACTIVE_WIN, lang.radioActiveWin);
    SetDlgItemTextW(hwnd, IDC_RADIO_CURSOR, lang.radioCursor);
    SetDlgItemTextW(hwnd, IDC_RADIO_DEFAULT, lang.radioDefault);
    SetDlgItemTextW(hwnd, IDC_CHK_ENABLED, lang.chkEnabled);
    SetDlgItemTextW(hwnd, IDC_CHK_AUTOSTART, lang.chkAutoStart);
    SetDlgItemTextW(hwnd, IDC_LBL_LANGUAGE, lang.lblLanguage);
    SetDlgItemTextW(hwnd, IDC_BTN_HIDE, lang.btnHide);
    SetDlgItemTextW(hwnd, IDC_BTN_EXIT, lang.btnExit);

    UpdateStatusLabel(hwnd);
    UpdateBannerText(hwnd);
    UpdateTrayTooltip();
    InvalidateRect(hwnd, nullptr, TRUE);
}

void InitLanguageCombo(HWND hwnd) {
    HWND combo = GetDlgItem(hwnd, IDC_COMBO_LANGUAGE);
    if (combo == nullptr) {
        return;
    }
    const auto& langs = GetAllLanguages();
    int selectedIdx = 0;
    for (int i = 0; i < static_cast<int>(langs.size()); ++i) {
        SendMessageW(combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(langs[i]->displayName));
        if (g_config.languageCode == langs[i]->code) {
            selectedIdx = i;
        }
    }
    SendMessageW(combo, CB_SETCURSEL, static_cast<WPARAM>(selectedIdx), 0);
}

void SyncDialogControls(HWND hwnd) {
    CheckRadioButton(
        hwnd,
        IDC_RADIO_ACTIVE_WIN,
        IDC_RADIO_DEFAULT,
        g_config.mode == DesktopMode::ActiveWindowMonitor ? IDC_RADIO_ACTIVE_WIN :
        g_config.mode == DesktopMode::CursorMonitor ? IDC_RADIO_CURSOR : IDC_RADIO_DEFAULT
    );
    CheckDlgButton(hwnd, IDC_CHK_ENABLED, g_config.enabled ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(hwnd, IDC_CHK_AUTOSTART, g_config.autoStart ? BST_CHECKED : BST_UNCHECKED);
    UpdateStatusLabel(hwnd);
}

void ShowSettingsWindow(HWND hwnd) {
    ShowWindow(hwnd, SW_RESTORE);
    ShowWindow(hwnd, SW_SHOW);
    SetForegroundWindow(hwnd);
}

void HideSettingsWindow(HWND hwnd) {
    ShowWindow(hwnd, SW_HIDE);
}

void ToggleSettingsWindow(HWND hwnd) {
    if (IsWindowVisible(hwnd) && !IsIconic(hwnd)) {
        HideSettingsWindow(hwnd);
    } else {
        ShowSettingsWindow(hwnd);
    }
}

void ShowTrayMenu(HWND hwnd) {
    HMENU menu = CreatePopupMenu();
    if (menu == nullptr) {
        return;
    }

    const LangStrings& lang = GetLangStrings(g_config.languageCode);
    const bool visible = IsWindowVisible(hwnd) && !IsIconic(hwnd);
    AppendMenuW(menu, MF_STRING, IDM_TRAY_TOGGLE_WINDOW, visible ? lang.trayHideSettings : lang.trayShowSettings);
    if (!g_latestVersion.empty()) {
        std::wstring updateText = std::wstring(lang.trayUpdatePrefix) + g_latestVersion + lang.trayUpdateSuffix;
        AppendMenuW(menu, MF_STRING, IDM_TRAY_UPDATE, updateText.c_str());
    }
    AppendMenuW(menu, MF_STRING, IDM_TRAY_WEBSITE, lang.trayWebsite);
    AppendMenuW(menu, MF_STRING, IDM_TRAY_GITHUB, lang.traySourceCode);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    AppendMenuW(menu, MF_STRING | (g_config.mode == DesktopMode::ActiveWindowMonitor ? MF_CHECKED : 0),
                IDM_TRAY_MODE_ACTIVE, lang.trayMode1);
    AppendMenuW(menu, MF_STRING | (g_config.mode == DesktopMode::CursorMonitor ? MF_CHECKED : 0),
                IDM_TRAY_MODE_CURSOR, lang.trayMode2);
    AppendMenuW(menu, MF_STRING | (g_config.mode == DesktopMode::WindowsDefault ? MF_CHECKED : 0),
                IDM_TRAY_MODE_DEFAULT, lang.trayMode3);

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | (g_config.enabled ? MF_CHECKED : 0),
                IDM_TRAY_ENABLED, lang.chkEnabled);
    AppendMenuW(menu, MF_STRING | (g_config.autoStart ? MF_CHECKED : 0),
                IDM_TRAY_AUTOSTART, lang.chkAutoStart);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, IDM_TRAY_OPEN_DIR, lang.trayOpenDir);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, IDM_TRAY_EXIT, lang.btnExit);

    POINT pt = {};
    GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    TrackPopupMenu(menu, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, pt.x, pt.y, 0, hwnd, nullptr);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
}

void ApplyModeChange(HWND hwnd, DesktopMode mode) {
    if (g_config.mode != mode) {
        g_config.mode = mode;
        g_windowManager.ClearHistory();
        SaveConfig(g_config);
        SyncDialogControls(hwnd);
    }
}

void ToggleEnabled(HWND hwnd) {
    g_config.enabled = !g_config.enabled;
    g_windowManager.ClearHistory();
    SaveConfig(g_config);
    SyncDialogControls(hwnd);
}

void ToggleAutoStart(HWND hwnd) {
    bool target = !g_config.autoStart;
    if (SetAutoStart(target)) {
        g_config.autoStart = target;
        SyncDialogControls(hwnd);
    }
}

void OpenAppDirectory() {
    wchar_t exePath[MAX_PATH] = {};
    if (GetModuleFileNameW(nullptr, exePath, MAX_PATH) == 0) {
        return;
    }
    std::wstring path(exePath);
    size_t pos = path.find_last_of(L"\\/");
    if (pos != std::wstring::npos) {
        std::wstring dir = path.substr(0, pos);
        ShellExecuteW(nullptr, L"open", dir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    }
}

INT_PTR CALLBACK SettingsDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    (void)lParam;
    if (g_taskbarCreatedMsg != 0 && msg == g_taskbarCreatedMsg) {
        AddTrayIcon(hwnd);
        return TRUE;
    }

    switch (msg) {
        case WM_INITDIALOG: {
            g_mainHwnd = hwnd;
            SetWindowTextW(hwnd, APP_TITLE_W);

            HDC hdc = GetDC(hwnd);
            int dpiY = hdc != nullptr ? GetDeviceCaps(hdc, LOGPIXELSY) : 96;
            if (hdc != nullptr) {
                ReleaseDC(hwnd, hdc);
            }

            int titleHeight = -MulDiv(13, dpiY, 72);
            g_titleFont = CreateFontW(
                titleHeight, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            if (g_titleFont != nullptr) {
                SendDlgItemMessageW(hwnd, IDC_APP_TITLE, WM_SETFONT, reinterpret_cast<WPARAM>(g_titleFont), TRUE);
            }

            int headerIconSize = MulDiv(36, dpiY, 96);
            g_headerIcon = static_cast<HICON>(LoadImageW(
                g_hInst, MAKEINTRESOURCEW(IDI_APP_ICON), IMAGE_ICON,
                headerIconSize, headerIconSize, LR_DEFAULTCOLOR));
            if (g_headerIcon != nullptr) {
                SendDlgItemMessageW(hwnd, IDC_APP_ICON, STM_SETICON, reinterpret_cast<LPARAM>(g_headerIcon), 0);
            }

            HICON hBigIcon = static_cast<HICON>(LoadImageW(
                g_hInst, MAKEINTRESOURCEW(IDI_APP_ICON), IMAGE_ICON,
                GetSystemMetrics(SM_CXICON), GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR));
            HICON hSmallIcon = static_cast<HICON>(LoadImageW(
                g_hInst, MAKEINTRESOURCEW(IDI_APP_ICON), IMAGE_ICON,
                GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR));
            SendMessageW(hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(hBigIcon ? hBigIcon : LoadIconW(nullptr, IDI_APPLICATION)));
            SendMessageW(hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(hSmallIcon ? hSmallIcon : LoadIconW(nullptr, IDI_APPLICATION)));
            AddTrayIcon(hwnd);
            InitLanguageCombo(hwnd);
            SyncDialogControls(hwnd);
            ApplyLanguage(hwnd);
            StartAsyncUpdateCheck(hwnd, WM_APP_UPDATE_FOUND);
            return TRUE;
        }

        case WM_CTLCOLORSTATIC: {
            HDC hdcStatic = reinterpret_cast<HDC>(wParam);
            HWND hwndCtrl = reinterpret_cast<HWND>(lParam);
            int ctrlId = GetDlgCtrlID(hwndCtrl);
            if (ctrlId == IDC_APP_TITLE) {
                SetTextColor(hdcStatic, RGB(24, 32, 48));
                SetBkMode(hdcStatic, TRANSPARENT);
                return reinterpret_cast<INT_PTR>(GetSysColorBrush(COLOR_3DFACE));
            }
            if (ctrlId == IDC_APP_DESC || ctrlId == IDC_LBL_STATUS) {
                SetTextColor(hdcStatic, RGB(96, 104, 118));
                SetBkMode(hdcStatic, TRANSPARENT);
                return reinterpret_cast<INT_PTR>(GetSysColorBrush(COLOR_3DFACE));
            }
            break;
        }

        case WM_APP_TRAY: {
            UINT trayEvent = LOWORD(lParam);
            if (trayEvent == WM_LBUTTONUP) {
                ToggleSettingsWindow(hwnd);
            } else if (trayEvent == WM_RBUTTONUP || trayEvent == WM_CONTEXTMENU) {
                ShowTrayMenu(hwnd);
            }
            return TRUE;
        }

        case WM_APP_TOGGLE_DESKTOP: {
            g_windowManager.ToggleDesktopForMode(g_config.mode, hwnd);
            return TRUE;
        }

        case WM_APP_SHOW_WINDOW: {
            ShowSettingsWindow(hwnd);
            return TRUE;
        }

        case WM_APP_UPDATE_FOUND: {
            auto* ver = reinterpret_cast<std::wstring*>(lParam);
            if (ver != nullptr) {
                g_latestVersion = *ver;
                delete ver;
                UpdateBannerText(hwnd);
                UpdateTrayTooltip();
            }
            return TRUE;
        }

        case WM_TIMER: {
            if (wParam == 1001) {
                KillTimer(hwnd, 1001);
                g_windowManager.EnsureDesktopFocusIfMinimized();
            }
            return TRUE;
        }

        case WM_NOTIFY: {
            const auto* nmhdr = reinterpret_cast<const NMHDR*>(lParam);
            if (nmhdr != nullptr && (nmhdr->code == NM_CLICK || nmhdr->code == NM_RETURN)) {
                if (nmhdr->idFrom == IDC_LINK_WEBSITE ||
                    nmhdr->idFrom == IDC_LINK_FOOTER ||
                    nmhdr->idFrom == IDC_LINK_UPDATE) {
                    ShellExecuteW(nullptr, L"open", APP_WEBSITE_URL, nullptr, nullptr, SW_SHOWNORMAL);
                    return TRUE;
                }
                if (nmhdr->idFrom == IDC_LINK_GITHUB) {
                    ShellExecuteW(nullptr, L"open", APP_GITHUB_URL, nullptr, nullptr, SW_SHOWNORMAL);
                    return TRUE;
                }
            }
            break;
        }

        case WM_COMMAND: {
            const WORD id = LOWORD(wParam);
            switch (id) {
                case IDC_RADIO_ACTIVE_WIN:
                case IDM_TRAY_MODE_ACTIVE:
                    ApplyModeChange(hwnd, DesktopMode::ActiveWindowMonitor);
                    return TRUE;

                case IDC_RADIO_CURSOR:
                case IDM_TRAY_MODE_CURSOR:
                    ApplyModeChange(hwnd, DesktopMode::CursorMonitor);
                    return TRUE;

                case IDC_RADIO_DEFAULT:
                case IDM_TRAY_MODE_DEFAULT:
                    ApplyModeChange(hwnd, DesktopMode::WindowsDefault);
                    return TRUE;

                case IDC_CHK_ENABLED:
                    g_config.enabled = (IsDlgButtonChecked(hwnd, IDC_CHK_ENABLED) == BST_CHECKED);
                    g_windowManager.ClearHistory();
                    SaveConfig(g_config);
                    UpdateStatusLabel(hwnd);
                    return TRUE;

                case IDM_TRAY_ENABLED:
                    ToggleEnabled(hwnd);
                    return TRUE;

                case IDC_CHK_AUTOSTART: {
                    bool target = (IsDlgButtonChecked(hwnd, IDC_CHK_AUTOSTART) == BST_CHECKED);
                    if (SetAutoStart(target)) {
                        g_config.autoStart = target;
                    } else {
                        CheckDlgButton(hwnd, IDC_CHK_AUTOSTART, g_config.autoStart ? BST_CHECKED : BST_UNCHECKED);
                    }
                    return TRUE;
                }

                case IDM_TRAY_AUTOSTART:
                    ToggleAutoStart(hwnd);
                    return TRUE;

                case IDM_TRAY_TOGGLE_WINDOW:
                    ToggleSettingsWindow(hwnd);
                    return TRUE;

                case IDM_TRAY_WEBSITE:
                case IDM_TRAY_UPDATE:
                    ShellExecuteW(nullptr, L"open", APP_WEBSITE_URL, nullptr, nullptr, SW_SHOWNORMAL);
                    return TRUE;

                case IDM_TRAY_GITHUB:
                    ShellExecuteW(nullptr, L"open", APP_GITHUB_URL, nullptr, nullptr, SW_SHOWNORMAL);
                    return TRUE;

                case IDM_TRAY_OPEN_DIR:
                    OpenAppDirectory();
                    return TRUE;

                case IDC_COMBO_LANGUAGE:
                    if (HIWORD(wParam) == CBN_SELCHANGE) {
                        HWND combo = GetDlgItem(hwnd, IDC_COMBO_LANGUAGE);
                        int idx = static_cast<int>(SendMessageW(combo, CB_GETCURSEL, 0, 0));
                        const auto& langs = GetAllLanguages();
                        if (idx >= 0 && idx < static_cast<int>(langs.size())) {
                            g_config.languageCode = langs[idx]->code;
                            g_config.languageOverridden = true;
                            SaveConfig(g_config);
                            ApplyLanguage(hwnd);
                        }
                    }
                    return TRUE;

                case IDC_BTN_HIDE:
                    HideSettingsWindow(hwnd);
                    return TRUE;

                case IDC_BTN_EXIT:
                case IDM_TRAY_EXIT:
                    DestroyWindow(hwnd);
                    return TRUE;
            }
            break;
        }

        case WM_CLOSE:
            HideSettingsWindow(hwnd);
            return TRUE;

        case WM_DESTROY:
            RemoveTrayIcon();
            if (g_titleFont != nullptr) {
                DeleteObject(g_titleFont);
                g_titleFont = nullptr;
            }
            if (g_headerIcon != nullptr) {
                DestroyIcon(g_headerIcon);
                g_headerIcon = nullptr;
            }
            PostQuitMessage(0);
            return TRUE;
    }

    return FALSE;
}

} // namespace

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int) {
    HANDLE mutex = CreateMutexW(nullptr, TRUE, APP_MUTEX_NAME);
    if (mutex != nullptr && GetLastError() == ERROR_ALREADY_EXISTS) {
        HWND existing = FindWindowW(nullptr, APP_TITLE_W);
        if (existing != nullptr) {
            PostMessageW(existing, WM_APP_SHOW_WINDOW, 0, 0);
        }
        CloseHandle(mutex);
        return 0;
    }

    g_hInst = hInstance;
    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_STANDARD_CLASSES | ICC_LINK_CLASS};
    InitCommonControlsEx(&icc);

    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");
    g_config = LoadConfig();

    HWND hwnd = CreateDialogParamW(
        hInstance,
        MAKEINTRESOURCEW(IDD_SETTINGS_DIALOG),
        nullptr,
        SettingsDlgProc,
        0
    );
    if (hwnd == nullptr) {
        if (mutex != nullptr) {
            CloseHandle(mutex);
        }
        return 1;
    }

    // Start hidden in tray if launched with "--minimized", otherwise show settings window on first launch.
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    bool startMinimized = false;
    if (argv != nullptr) {
        for (int i = 1; i < argc; ++i) {
            if (wcscmp(argv[i], L"--minimized") == 0) {
                startMinimized = true;
                break;
            }
        }
        LocalFree(argv);
    }

    if (!startMinimized) {
        ShowSettingsWindow(hwnd);
    }

    g_keyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, hInstance, 0);

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(hwnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    if (g_keyboardHook != nullptr) {
        UnhookWindowsHookEx(g_keyboardHook);
        g_keyboardHook = nullptr;
    }
    if (mutex != nullptr) {
        CloseHandle(mutex);
    }
    return static_cast<int>(msg.wParam);
}
