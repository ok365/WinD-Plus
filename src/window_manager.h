#pragma once
#include "config.h"
#include <windows.h>
#include <unordered_map>
#include <vector>

class WindowManager {
public:
    void ToggleDesktopForMode(DesktopMode mode, HWND selfHwnd);
    void ClearHistory();
    void EnsureDesktopFocusIfMinimized();

private:
    HMONITOR ResolveTargetMonitor(DesktopMode mode, HWND selfHwnd) const;
    std::vector<HWND> CollectMonitorWindows(HMONITOR targetMonitor, HWND selfHwnd) const;

    // Stores windows minimized by this tool per monitor so pressing Win+D again restores them.
    std::unordered_map<HMONITOR, std::vector<HWND>> minimizedHistory_;
    HMONITOR lastMinimizedMonitor_ = nullptr;
};
