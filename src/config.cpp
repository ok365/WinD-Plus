#include "config.h"
#include "i18n.h"
#include <windows.h>
#include <shlobj.h>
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

std::wstring GetLocalConfigFilePath() {
    std::wstring exePath = GetExePath();
    size_t pos = exePath.find_last_of(L"\\/");
    if (pos == std::wstring::npos) {
        return L"config.ini";
    }
    return exePath.substr(0, pos + 1) + L"config.ini";
}

std::wstring GetAppDataConfigDir() {
    wchar_t appData[MAX_PATH] = {};
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, appData))) {
        return std::wstring(appData) + L"\\WinD-Plus";
    }
    return {};
}

std::wstring GetAppDataConfigFilePath() {
    std::wstring dir = GetAppDataConfigDir();
    if (dir.empty()) {
        return {};
    }
    return dir + L"\\config.ini";
}

bool FileExists(const std::wstring& path) {
    if (path.empty()) {
        return false;
    }
    DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

std::string WideToUtf8(const std::wstring& wstr) {
    if (wstr.empty()) {
        return {};
    }
    int len = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), static_cast<int>(wstr.size()), nullptr, 0, nullptr, nullptr);
    if (len <= 0) {
        return {};
    }
    std::string out(static_cast<size_t>(len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), static_cast<int>(wstr.size()), out.data(), len, nullptr, nullptr);
    return out;
}

std::wstring Utf8ToWide(const std::string& str) {
    if (str.empty()) {
        return {};
    }
    int len = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), static_cast<int>(str.size()), nullptr, 0);
    if (len <= 0) {
        return {};
    }
    std::wstring out(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), static_cast<int>(str.size()), out.data(), len);
    return out;
}

bool WriteIniToPath(const std::wstring& iniPath, const AppConfig& config) {
    wchar_t buf[16] = {};
    wsprintfW(buf, L"%d", static_cast<int>(config.mode));
    if (!WritePrivateProfileStringW(kIniSection, L"Mode", buf, iniPath.c_str())) {
        return false;
    }

    wsprintfW(buf, L"%d", config.enabled ? 1 : 0);
    if (!WritePrivateProfileStringW(kIniSection, L"Enabled", buf, iniPath.c_str())) {
        return false;
    }

    if (config.languageOverridden) {
        std::wstring langW = Utf8ToWide(config.languageCode);
        if (!WritePrivateProfileStringW(kIniSection, L"Language", langW.c_str(), iniPath.c_str())) {
            return false;
        }
    }
    return true;
}

} // namespace

AppConfig LoadConfig() {
    AppConfig cfg;
    cfg.autoStart = IsAutoStartEnabled();
    cfg.languageCode = DetectSystemLanguage();

    std::wstring iniPath = GetLocalConfigFilePath();
    if (!FileExists(iniPath)) {
        std::wstring appDataIni = GetAppDataConfigFilePath();
        if (!FileExists(appDataIni)) {
            return cfg; // No config file exists yet; keep defaults without creating any file.
        }
        iniPath = appDataIni;
    }

    int modeVal = GetPrivateProfileIntW(kIniSection, L"Mode", 0, iniPath.c_str());
    if (modeVal < 0 || modeVal > 2) {
        modeVal = 0;
    }
    cfg.mode = static_cast<DesktopMode>(modeVal);
    cfg.enabled = GetPrivateProfileIntW(kIniSection, L"Enabled", 1, iniPath.c_str()) != 0;

    wchar_t langBuf[32] = {};
    DWORD langLen = GetPrivateProfileStringW(kIniSection, L"Language", L"", langBuf, 32, iniPath.c_str());
    if (langLen > 0) {
        cfg.languageCode = WideToUtf8(langBuf);
        cfg.languageOverridden = true;
    }
    return cfg;
}

void SaveConfig(const AppConfig& config) {
    std::wstring localIni = GetLocalConfigFilePath();
    if (WriteIniToPath(localIni, config)) {
        return;
    }

    // Fallback to %APPDATA%\WinD-Plus\config.ini if executable directory is not writable.
    std::wstring appDataDir = GetAppDataConfigDir();
    if (!appDataDir.empty()) {
        CreateDirectoryW(appDataDir.c_str(), nullptr);
        std::wstring appDataIni = GetAppDataConfigFilePath();
        WriteIniToPath(appDataIni, config);
    }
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
