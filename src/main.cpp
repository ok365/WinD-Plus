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
HFONT g_sectionFont = nullptr;
HFONT g_subFont = nullptr;
HICON g_headerIcon = nullptr;
HBRUSH g_bgBrush = nullptr;
HBRUSH g_whiteBrush = nullptr;

AppConfig g_config;
WindowManager g_windowManager;
NOTIFYICONDATAW g_nid = {};
std::wstring g_latestVersion;

RECT DluToPxRect(HWND hwnd, int left, int top, int right, int bottom) {
    RECT rc{left, top, right, bottom};
    MapDialogRect(hwnd, &rc);
    return rc;
}

void DrawRoundedCard(HDC hdc, const RECT& rc, int radius, COLORREF fillColor, COLORREF borderColor) {
    HBRUSH brush = CreateSolidBrush(fillColor);
    HPEN pen = CreatePen(PS_SOLID, 1, borderColor);
    HGDIOBJ oldBrush = SelectObject(hdc, brush);
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, radius, radius);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

void DrawCustomButton(const DRAWITEMSTRUCT* dis, bool isPrimary) {
    if (dis == nullptr) {
        return;
    }
    HDC hdc = dis->hDC;
    RECT rc = dis->rcItem;
    bool pressed = (dis->itemState & ODS_SELECTED) != 0;
    bool focused = (dis->itemState & ODS_FOCUS) != 0;

    // Paint outer background with footer white so rounded corners look clean.
    FillRect(hdc, &rc, g_whiteBrush);

    COLORREF fill = isPrimary
        ? (pressed ? RGB(0, 84, 158) : RGB(0, 103, 192))
        : (pressed ? RGB(241, 245, 249) : RGB(255, 255, 255));
    COLORREF border = isPrimary
        ? (focused ? RGB(0, 64, 128) : fill)
        : (focused ? RGB(100, 116, 139) : RGB(203, 213, 225));
    COLORREF textColor = isPrimary ? RGB(255, 255, 255) : RGB(30, 41, 59);

    int radius = 10;
    DrawRoundedCard(hdc, rc, radius, fill, border);

    wchar_t text[128] = {};
    GetWindowTextW(dis->hwndItem, text, 128);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, textColor);
    HFONT dlgFont = reinterpret_cast<HFONT>(SendMessageW(dis->hwndItem, WM_GETFONT, 0, 0));
    HGDIOBJ oldFont = dlgFont != nullptr ? SelectObject(hdc, dlgFont) : nullptr;
    DrawTextW(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    if (oldFont != nullptr) {
        SelectObject(hdc, oldFont);
    }
}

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
    std::wstring status = L"\x25CF ";
    status += lang.statusPrefix;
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

void UpdateHeaderLinksLayout(HWND hwnd, const LangStrings& lang) {
    HWND linkCtrl = GetDlgItem(hwnd, IDC_LINK_HEADER);
    if (linkCtrl == nullptr) {
        return;
    }

    std::wstring headerHtml =
        std::wstring(L"<a href=\"https://github.com/ok365/WinD-Plus\">") + lang.linkCode +
        L"</a>   <a href=\"https://it365.janqi.com/win-d-plus/\">" + lang.linkWebsite + L"</a>";
    SetWindowTextW(linkCtrl, headerHtml.c_str());

    std::wstring plainText = std::wstring(lang.linkCode) + L"   " + lang.linkWebsite;
    HDC hdc = GetDC(linkCtrl);
    int textWidth = 0;
    if (hdc != nullptr) {
        HFONT font = reinterpret_cast<HFONT>(SendMessageW(linkCtrl, WM_GETFONT, 0, 0));
        HGDIOBJ oldFont = font != nullptr ? SelectObject(hdc, font) : nullptr;
        SIZE sz = {};
        if (GetTextExtentPoint32W(hdc, plainText.c_str(), static_cast<int>(plainText.size()), &sz)) {
            textWidth = sz.cx + 6;
        }
        if (oldFont != nullptr) {
            SelectObject(hdc, oldFont);
        }
        ReleaseDC(linkCtrl, hdc);
    }

    if (textWidth > 0) {
        RECT anchor = DluToPxRect(hwnd, 176, 14, 306, 26);
        int maxWidth = anchor.right - anchor.left;
        if (textWidth > maxWidth) {
            textWidth = maxWidth;
        }
        SetWindowPos(
            linkCtrl, nullptr,
            anchor.right - textWidth, anchor.top,
            textWidth, anchor.bottom - anchor.top,
            SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void ApplyLanguage(HWND hwnd) {
    const LangStrings& lang = GetLangStrings(g_config.languageCode);
    SetDlgItemTextW(hwnd, IDC_APP_DESC, lang.appDesc);
    UpdateHeaderLinksLayout(hwnd, lang);

    SetDlgItemTextW(hwnd, IDC_LBL_MODE_TITLE, lang.groupMode);
    SetDlgItemTextW(hwnd, IDC_RADIO_ACTIVE_WIN, lang.radioActiveWin);
    SetDlgItemTextW(hwnd, IDC_RADIO_ACTIVE_SUB, lang.radioActiveWinSub);
    SetDlgItemTextW(hwnd, IDC_RADIO_CURSOR, lang.radioCursor);
    SetDlgItemTextW(hwnd, IDC_RADIO_CURSOR_SUB, lang.radioCursorSub);
    SetDlgItemTextW(hwnd, IDC_RADIO_DEFAULT, lang.radioDefault);
    SetDlgItemTextW(hwnd, IDC_RADIO_DEFAULT_SUB, lang.radioDefaultSub);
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

int GetSelectedRadioId() {
    switch (g_config.mode) {
        case DesktopMode::ActiveWindowMonitor:
            return IDC_RADIO_ACTIVE_WIN;
        case DesktopMode::CursorMonitor:
            return IDC_RADIO_CURSOR;
        case DesktopMode::WindowsDefault:
            return IDC_RADIO_DEFAULT;
    }
    return IDC_RADIO_ACTIVE_WIN;
}

void SyncDialogControls(HWND hwnd) {
    CheckRadioButton(
        hwnd,
        IDC_RADIO_ACTIVE_WIN,
        IDC_RADIO_DEFAULT,
        GetSelectedRadioId()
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
        InvalidateRect(hwnd, nullptr, TRUE);
    }
}

void ToggleEnabled(HWND hwnd) {
    g_config.enabled = !g_config.enabled;
    g_windowManager.ClearHistory();
    SaveConfig(g_config);
    SyncDialogControls(hwnd);
    InvalidateRect(hwnd, nullptr, TRUE);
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

bool IsOnWhiteSurface(int ctrlId) {
    return ctrlId == IDC_APP_ICON ||
           ctrlId == IDC_APP_TITLE ||
           ctrlId == IDC_APP_DESC ||
           ctrlId == IDC_LINK_HEADER ||
           ctrlId == IDC_LBL_MODE_TITLE ||
           ctrlId == IDC_RADIO_ACTIVE_WIN ||
           ctrlId == IDC_RADIO_ACTIVE_SUB ||
           ctrlId == IDC_RADIO_CURSOR ||
           ctrlId == IDC_RADIO_CURSOR_SUB ||
           ctrlId == IDC_RADIO_DEFAULT ||
           ctrlId == IDC_RADIO_DEFAULT_SUB ||
           ctrlId == IDC_CHK_ENABLED ||
           ctrlId == IDC_CHK_AUTOSTART ||
           ctrlId == IDC_LBL_LANGUAGE ||
           ctrlId == IDC_LINK_FOOTER;
}

INT_PTR CALLBACK SettingsDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_taskbarCreatedMsg != 0 && msg == g_taskbarCreatedMsg) {
        AddTrayIcon(hwnd);
        UpdateTrayTooltip();
        return TRUE;
    }

    switch (msg) {
        case WM_INITDIALOG: {
            g_mainHwnd = hwnd;
            SetWindowTextW(hwnd, APP_TITLE_W);

            g_bgBrush = CreateSolidBrush(RGB(244, 246, 249));
            g_whiteBrush = CreateSolidBrush(RGB(255, 255, 255));

            HDC hdc = GetDC(hwnd);
            int dpiY = hdc != nullptr ? GetDeviceCaps(hdc, LOGPIXELSY) : 96;
            if (hdc != nullptr) {
                ReleaseDC(hwnd, hdc);
            }

            g_titleFont = CreateFontW(
                -MulDiv(15, dpiY, 72), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Microsoft YaHei UI");
            if (g_titleFont != nullptr) {
                SendDlgItemMessageW(hwnd, IDC_APP_TITLE, WM_SETFONT, reinterpret_cast<WPARAM>(g_titleFont), TRUE);
            }

            g_sectionFont = CreateFontW(
                -MulDiv(9, dpiY, 72), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Microsoft YaHei UI");
            if (g_sectionFont != nullptr) {
                SendDlgItemMessageW(hwnd, IDC_LBL_MODE_TITLE, WM_SETFONT, reinterpret_cast<WPARAM>(g_sectionFont), TRUE);
            }

            g_subFont = CreateFontW(
                -MulDiv(8, dpiY, 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Microsoft YaHei UI");
            if (g_subFont != nullptr) {
                SendDlgItemMessageW(hwnd, IDC_APP_DESC, WM_SETFONT, reinterpret_cast<WPARAM>(g_subFont), TRUE);
                SendDlgItemMessageW(hwnd, IDC_RADIO_ACTIVE_SUB, WM_SETFONT, reinterpret_cast<WPARAM>(g_subFont), TRUE);
                SendDlgItemMessageW(hwnd, IDC_RADIO_CURSOR_SUB, WM_SETFONT, reinterpret_cast<WPARAM>(g_subFont), TRUE);
                SendDlgItemMessageW(hwnd, IDC_RADIO_DEFAULT_SUB, WM_SETFONT, reinterpret_cast<WPARAM>(g_subFont), TRUE);
                SendDlgItemMessageW(hwnd, IDC_LBL_STATUS, WM_SETFONT, reinterpret_cast<WPARAM>(g_subFont), TRUE);
            }

            int headerIconSize = MulDiv(58, dpiY, 96);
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

            // Set initial focus on the active mode radio button instead of top-right links.
            SetFocus(GetDlgItem(hwnd, GetSelectedRadioId()));
            return FALSE;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps = {};
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT client = {};
            GetClientRect(hwnd, &client);

            FillRect(hdc, &client, g_bgBrush);

            RECT headerRc = DluToPxRect(hwnd, 0, 0, 320, 56);
            headerRc.right = client.right;
            FillRect(hdc, &headerRc, g_whiteBrush);

            RECT card1 = DluToPxRect(hwnd, 14, 63, 306, 175);
            DrawRoundedCard(hdc, card1, 10, RGB(255, 255, 255), RGB(226, 232, 240));

            RECT card2 = DluToPxRect(hwnd, 14, 183, 306, 234);
            DrawRoundedCard(hdc, card2, 10, RGB(255, 255, 255), RGB(226, 232, 240));

            RECT footerRc = DluToPxRect(hwnd, 0, 269, 320, 306);
            footerRc.right = client.right;
            footerRc.bottom = client.bottom;
            FillRect(hdc, &footerRc, g_whiteBrush);

            HPEN borderPen = CreatePen(PS_SOLID, 1, RGB(226, 232, 240));
            HGDIOBJ oldPen = SelectObject(hdc, borderPen);
            MoveToEx(hdc, 0, headerRc.bottom, nullptr);
            LineTo(hdc, client.right, headerRc.bottom);
            MoveToEx(hdc, 0, footerRc.top, nullptr);
            LineTo(hdc, client.right, footerRc.top);
            SelectObject(hdc, oldPen);
            DeleteObject(borderPen);

            EndPaint(hwnd, &ps);
            return TRUE;
        }

        case WM_CTLCOLORDLG:
            return reinterpret_cast<INT_PTR>(g_bgBrush);

        case WM_CTLCOLORBTN: {
            HWND hwndCtrl = reinterpret_cast<HWND>(lParam);
            int ctrlId = GetDlgCtrlID(hwndCtrl);
            if (IsOnWhiteSurface(ctrlId)) {
                return reinterpret_cast<INT_PTR>(g_whiteBrush);
            }
            return reinterpret_cast<INT_PTR>(g_bgBrush);
        }

        case WM_CTLCOLORSTATIC: {
            HDC hdcStatic = reinterpret_cast<HDC>(wParam);
            HWND hwndCtrl = reinterpret_cast<HWND>(lParam);
            int ctrlId = GetDlgCtrlID(hwndCtrl);

            if (ctrlId == IDC_APP_TITLE || ctrlId == IDC_LBL_MODE_TITLE ||
                ctrlId == IDC_LBL_LANGUAGE || ctrlId == IDC_RADIO_ACTIVE_WIN ||
                ctrlId == IDC_RADIO_CURSOR || ctrlId == IDC_RADIO_DEFAULT ||
                ctrlId == IDC_CHK_ENABLED || ctrlId == IDC_CHK_AUTOSTART) {
                SetTextColor(hdcStatic, RGB(24, 32, 46));
            } else if (ctrlId == IDC_APP_DESC || ctrlId == IDC_RADIO_ACTIVE_SUB ||
                       ctrlId == IDC_RADIO_CURSOR_SUB || ctrlId == IDC_RADIO_DEFAULT_SUB) {
                SetTextColor(hdcStatic, RGB(107, 114, 128));
            } else if (ctrlId == IDC_LBL_STATUS) {
                SetTextColor(hdcStatic, g_config.enabled ? RGB(21, 128, 61) : RGB(107, 114, 128));
            }

            if (IsOnWhiteSurface(ctrlId)) {
                SetBkColor(hdcStatic, RGB(255, 255, 255));
                return reinterpret_cast<INT_PTR>(g_whiteBrush);
            }
            SetBkColor(hdcStatic, RGB(244, 246, 249));
            return reinterpret_cast<INT_PTR>(g_bgBrush);
        }

        case WM_DRAWITEM: {
            const auto* dis = reinterpret_cast<const DRAWITEMSTRUCT*>(lParam);
            if (dis != nullptr && (dis->CtlID == IDC_BTN_HIDE || dis->CtlID == IDC_BTN_EXIT)) {
                DrawCustomButton(dis, dis->CtlID == IDC_BTN_HIDE);
                return TRUE;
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
                if (nmhdr->idFrom == IDC_LINK_HEADER) {
                    const auto* nmlink = reinterpret_cast<const NMLINK*>(lParam);
                    const wchar_t* targetUrl = (nmlink->item.iLink == 0) ? APP_GITHUB_URL : APP_WEBSITE_URL;
                    ShellExecuteW(nullptr, L"open", targetUrl, nullptr, nullptr, SW_SHOWNORMAL);
                    return TRUE;
                }
                if (nmhdr->idFrom == IDC_LINK_FOOTER || nmhdr->idFrom == IDC_LINK_UPDATE) {
                    ShellExecuteW(nullptr, L"open", APP_WEBSITE_URL, nullptr, nullptr, SW_SHOWNORMAL);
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
                    InvalidateRect(GetDlgItem(hwnd, IDC_LBL_STATUS), nullptr, TRUE);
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
            }
            break;
        }

        case WM_CLOSE:
            HideSettingsWindow(hwnd);
            return TRUE;

        case WM_DESTROY:
            RemoveTrayIcon();
            if (g_titleFont != nullptr) { DeleteObject(g_titleFont); g_titleFont = nullptr; }
            if (g_sectionFont != nullptr) { DeleteObject(g_sectionFont); g_sectionFont = nullptr; }
            if (g_subFont != nullptr) { DeleteObject(g_subFont); g_subFont = nullptr; }
            if (g_headerIcon != nullptr) { DestroyIcon(g_headerIcon); g_headerIcon = nullptr; }
            if (g_bgBrush != nullptr) { DeleteObject(g_bgBrush); g_bgBrush = nullptr; }
            if (g_whiteBrush != nullptr) { DeleteObject(g_whiteBrush); g_whiteBrush = nullptr; }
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
