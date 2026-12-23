#include "window_manager.h"
#include <dwmapi.h>
#include <algorithm>
#include <cwchar>

namespace {

constexpr UINT_PTR kTimerRefocusDesktop = 1001;

void ForceFocusToDesktop() {
    HWND shellWnd = GetShellWindow();
    if (shellWnd == nullptr) {
        return;
    }
    HWND fg = GetForegroundWindow();
    if (fg == shellWnd) {
        return;
    }

    DWORD fgThread = fg != nullptr ? GetWindowThreadProcessId(fg, nullptr) : 0;
    DWORD curThread = GetCurrentThreadId();
    if (fgThread != 0 && fgThread != curThread) {
        AttachThreadInput(curThread, fgThread, TRUE);
        SetForegroundWindow(shellWnd);
        AttachThreadInput(curThread, fgThread, FALSE);
    } else {
        SetForegroundWindow(shellWnd);
    }
}

bool IsSystemShellClass(HWND hwnd) {
    wchar_t className[128] = {};
    if (GetClassNameW(hwnd, className, 128) == 0) {
        return false;
    }
    return wcscmp(className, L"Progman") == 0 ||
           wcscmp(className, L"WorkerW") == 0 ||
           wcscmp(className, L"Shell_TrayWnd") == 0 ||
           wcscmp(className, L"Shell_SecondaryTrayWnd") == 0;
}

bool IsWindowCloaked(HWND hwnd) {
    BOOL cloaked = FALSE;
    HRESULT hr = DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    return SUCCEEDED(hr) && cloaked != FALSE;
}

bool IsEligibleAppWindow(HWND hwnd, HWND selfHwnd) {
    if (!IsWindow(hwnd) || hwnd == selfHwnd) {
        return false;
    }
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return false;
    }
    if (IsSystemShellClass(hwnd) || IsWindowCloaked(hwnd)) {
        return false;
    }

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((exStyle & WS_EX_TOOLWINDOW) && !(exStyle & WS_EX_APPWINDOW)) {
        return false;
    }
    if (exStyle & WS_EX_NOACTIVATE) {
        return false;
    }

    // Skip owned popups unless explicitly marked as app windows.
    if (GetWindow(hwnd, GW_OWNER) != nullptr && !(exStyle & WS_EX_APPWINDOW)) {
        return false;
    }

    RECT rect = {};
    if (!GetWindowRect(hwnd, &rect) || rect.right <= rect.left || rect.bottom <= rect.top) {
        return false;
    }

    return true;
}

struct EnumContext {
    HMONITOR targetMonitor;
    HWND selfHwnd;
    std::vector<HWND>* results;
};

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<EnumContext*>(lParam);
    if (!IsEligibleAppWindow(hwnd, ctx->selfHwnd)) {
        return TRUE;
    }
    HMONITOR winMonitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (winMonitor == ctx->targetMonitor) {
        ctx->results->push_back(hwnd);
    }
    return TRUE;
}

} // namespace

void WindowManager::ClearHistory() {
    minimizedHistory_.clear();
    lastMinimizedMonitor_ = nullptr;
}

HMONITOR WindowManager::ResolveTargetMonitor(DesktopMode mode, HWND selfHwnd) const {
    if (mode == DesktopMode::CursorMonitor) {
        POINT pt = {};
        if (GetCursorPos(&pt)) {
            return MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        }
    }

    HWND fg = GetForegroundWindow();
    if (fg != nullptr && fg != selfHwnd && !IsSystemShellClass(fg)) {
        return MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
    }

    // If focus is on desktop/taskbar (e.g. right after minimizing a monitor), prefer restoring that monitor.
    if (lastMinimizedMonitor_ != nullptr) {
        auto it = minimizedHistory_.find(lastMinimizedMonitor_);
        if (it != minimizedHistory_.end() && !it->second.empty()) {
            return lastMinimizedMonitor_;
        }
    }

    POINT pt = {};
    GetCursorPos(&pt);
    return MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
}

std::vector<HWND> WindowManager::CollectMonitorWindows(HMONITOR targetMonitor, HWND selfHwnd) const {
    std::vector<HWND> windows;
    EnumContext ctx{targetMonitor, selfHwnd, &windows};
    EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&ctx));
    return windows;
}

void WindowManager::EnsureDesktopFocusIfMinimized() {
    if (lastMinimizedMonitor_ != nullptr) {
        ForceFocusToDesktop();
    }
}

void WindowManager::ToggleDesktopForMode(DesktopMode mode, HWND selfHwnd) {
    HMONITOR targetMonitor = ResolveTargetMonitor(mode, selfHwnd);
    if (targetMonitor == nullptr) {
        return;
    }

    std::vector<HWND> activeWindows = CollectMonitorWindows(targetMonitor, selfHwnd);
    if (!activeWindows.empty()) {
        // Minimize currently visible windows on the target monitor and save them for restore.
        for (HWND hwnd : activeWindows) {
            ShowWindowAsync(hwnd, SW_MINIMIZE);
        }
        minimizedHistory_[targetMonitor] = std::move(activeWindows);
        lastMinimizedMonitor_ = targetMonitor;

        // Move focus to desktop shell in ActiveWindowMonitor mode, and re-assert after 80ms
        // because ShowWindowAsync completes asynchronously and Windows may shift focus to another monitor.
        if (mode == DesktopMode::ActiveWindowMonitor) {
            ForceFocusToDesktop();
            if (selfHwnd != nullptr) {
                SetTimer(selfHwnd, kTimerRefocusDesktop, 80, nullptr);
            }
        }
        return;
    }

    auto it = minimizedHistory_.find(targetMonitor);
    if (it == minimizedHistory_.end() || it->second.empty()) {
        return;
    }

    if (selfHwnd != nullptr) {
        KillTimer(selfHwnd, kTimerRefocusDesktop);
    }

    // Restore in reverse order so the top-most window stays on top.
    const auto& saved = it->second;
    for (auto rit = saved.rbegin(); rit != saved.rend(); ++rit) {
        HWND hwnd = *rit;
        if (IsWindow(hwnd) && IsIconic(hwnd)) {
            ShowWindowAsync(hwnd, SW_RESTORE);
        }
    }
    minimizedHistory_.erase(it);
    if (lastMinimizedMonitor_ == targetMonitor) {
        lastMinimizedMonitor_ = nullptr;
    }
}
