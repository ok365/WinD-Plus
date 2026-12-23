#include "config.h"
#include <windows.h>
#include <string>

namespace {

constexpr wchar_t kRunKeyPath[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
constexpr wchar_t kRunValueName[] = L"WinD";
constexpr wchar_t kIniSection[] = L"Settings";

std::wstring GetExePath() {
    wchar_t path[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    return path;
}

std::wstring GetConfigFilePath() {
    std::wstring exePath = GetExePath();
    size_t pos = exePath.find_last_of(L"\\/");
    if (pos == std::wstring::npos) {
        return L"config.ini";
    }
    return exePath.substr(0, pos + 1) + L"config.ini";
}

} // namespace

AppConfig LoadConfig() {
    AppConfig cfg;
    std::wstring iniPath = GetConfigFilePath();

    int modeVal = GetPrivateProfileIntW(kIniSection, L"Mode", 0, iniPath.c_str());
    if (modeVal < 0 || modeVal > 2) {
        modeVal = 0;
    }
    cfg.mode = static_cast<DesktopMode>(modeVal);
    cfg.enabled = GetPrivateProfileIntW(kIniSection, L"Enabled", 1, iniPath.c_str()) != 0;
    cfg.autoStart = IsAutoStartEnabled();
    return cfg;
}

void SaveConfig(const AppConfig& config) {
    std::wstring iniPath = GetConfigFilePath();
    wchar_t buf[16] = {};

    wsprintfW(buf, L"%d", static_cast<int>(config.mode));
    WritePrivateProfileStringW(kIniSection, L"Mode", buf, iniPath.c_str());

    wsprintfW(buf, L"%d", config.enabled ? 1 : 0);
    WritePrivateProfileStringW(kIniSection, L"Enabled", buf, iniPath.c_str());
}

bool IsAutoStartEnabled() {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kRunKeyPath, 0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        return false;
    }
    wchar_t val[MAX_PATH] = {};
    DWORD size = sizeof(val);
    DWORD type = 0;
    LONG res = RegQueryValueExW(hKey, kRunValueName, nullptr, &type, reinterpret_cast<LPBYTE>(val), &size);
    RegCloseKey(hKey);
    return res == ERROR_SUCCESS && (type == REG_SZ || type == REG_EXPAND_SZ);
}

bool SetAutoStart(bool enable) {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kRunKeyPath, 0, KEY_SET_VALUE, &hKey) != ERROR_SUCCESS) {
        return false;
    }
    LONG res = ERROR_SUCCESS;
    if (enable) {
        std::wstring cmd = L"\"" + GetExePath() + L"\"";
        DWORD bytes = static_cast<DWORD>((cmd.size() + 1) * sizeof(wchar_t));
        res = RegSetValueExW(hKey, kRunValueName, 0, REG_SZ, reinterpret_cast<const BYTE*>(cmd.c_str()), bytes);
    } else {
        res = RegDeleteValueW(hKey, kRunValueName);
        if (res == ERROR_FILE_NOT_FOUND) {
            res = ERROR_SUCCESS;
        }
    }
    RegCloseKey(hKey);
    return res == ERROR_SUCCESS;
}
