#pragma once
#include <string>

enum class DesktopMode : int {
    ActiveWindowMonitor = 0,
    CursorMonitor = 1,
    WindowsDefault = 2
};

struct AppConfig {
    DesktopMode mode = DesktopMode::ActiveWindowMonitor;
    bool enabled = true;
    bool autoStart = false;
    std::string languageCode;
    bool languageOverridden = false;
};

AppConfig LoadConfig();
void SaveConfig(const AppConfig& config);
bool SetAutoStart(bool enable);
bool IsAutoStartEnabled();
