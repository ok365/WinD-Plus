#include "update_checker.h"
#include "app_info.h"

#include <winhttp.h>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <string>
#include <vector>

namespace {

struct CheckParams {
    HWND notifyHwnd;
    UINT notifyMsg;
};

std::vector<int> ParseVersionParts(const std::string& ver) {
    std::vector<int> parts;
    size_t i = 0;
    if (i < ver.size() && (ver[i] == 'v' || ver[i] == 'V')) {
        ++i;
    }
    while (i < ver.size()) {
        if (std::isdigit(static_cast<unsigned char>(ver[i]))) {
            char* endPtr = nullptr;
            long val = std::strtol(ver.c_str() + i, &endPtr, 10);
            parts.push_back(static_cast<int>(val));
            i = static_cast<size_t>(endPtr - ver.c_str());
        } else if (ver[i] == '.') {
            ++i;
        } else {
            break; // Stop at pre-release suffix like -beta
        }
    }
    return parts;
}

bool IsRemoteVersionNewer(const std::string& remoteVer, const std::string& currentVer) {
    auto remote = ParseVersionParts(remoteVer);
    auto current = ParseVersionParts(currentVer);
    if (remote.empty()) {
        return false;
    }
    size_t n = std::max(remote.size(), current.size());
    remote.resize(n, 0);
    current.resize(n, 0);
    for (size_t i = 0; i < n; ++i) {
        if (remote[i] > current[i]) {
            return true;
        }
        if (remote[i] < current[i]) {
            return false;
        }
    }
    return false;
}

std::string ExtractJsonStringField(const std::string& json, const std::string& fieldName) {
    std::string key = "\"" + fieldName + "\"";
    size_t pos = json.find(key);
    if (pos == std::string::npos) {
        return {};
    }
    pos = json.find(':', pos + key.size());
    if (pos == std::string::npos) {
        return {};
    }
    pos = json.find('"', pos + 1);
    if (pos == std::string::npos) {
        return {};
    }
    size_t end = json.find('"', pos + 1);
    if (end == std::string::npos) {
        return {};
    }
    return json.substr(pos + 1, end - pos - 1);
}

std::wstring ToWide(const std::string& str) {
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

DWORD WINAPI UpdateCheckThreadProc(LPVOID lpParam) {
    auto* params = static_cast<CheckParams*>(lpParam);
    HWND notifyHwnd = params->notifyHwnd;
    UINT notifyMsg = params->notifyMsg;
    delete params;

    HINTERNET hSession = WinHttpOpen(
        APP_NAME_W L"/" APP_VERSION_W,
        WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS,
        0);
    if (hSession == nullptr) {
        return 0;
    }

    WinHttpSetTimeouts(hSession, 60000, 60000, 60000, 60000);

    HINTERNET hConnect = WinHttpConnect(hSession, L"api.github.com", INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (hConnect == nullptr) {
        WinHttpCloseHandle(hSession);
        return 0;
    }

    HINTERNET hRequest = WinHttpOpenRequest(
        hConnect,
        L"GET",
        L"/repos/ok365/WinD-Plus/releases/latest",
        nullptr,
        WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES,
        WINHTTP_FLAG_SECURE);
    if (hRequest == nullptr) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return 0;
    }

    WinHttpAddRequestHeaders(
        hRequest,
        L"Accept: application/vnd.github+json\r\n",
        static_cast<DWORD>(-1L),
        WINHTTP_ADDREQ_FLAG_ADD);

    std::string responseBody;
    if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(hRequest, nullptr)) {
        DWORD statusCode = 0;
        DWORD statusSize = sizeof(statusCode);
        WinHttpQueryHeaders(
            hRequest,
            WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            WINHTTP_HEADER_NAME_BY_INDEX,
            &statusCode,
            &statusSize,
            WINHTTP_NO_HEADER_INDEX);

        if (statusCode == 200) {
            DWORD bytesAvail = 0;
            while (WinHttpQueryDataAvailable(hRequest, &bytesAvail) && bytesAvail > 0) {
                std::string chunk(bytesAvail, '\0');
                DWORD bytesRead = 0;
                if (WinHttpReadData(hRequest, chunk.data(), bytesAvail, &bytesRead) && bytesRead > 0) {
                    chunk.resize(bytesRead);
                    responseBody += chunk;
                } else {
                    break;
                }
                if (responseBody.size() > 256 * 1024) {
                    break;
                }
            }
        }
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);

    if (!responseBody.empty()) {
        std::string tag = ExtractJsonStringField(responseBody, "tag_name");
        if (!tag.empty() && IsRemoteVersionNewer(tag, APP_VERSION_STR)) {
            if (tag[0] != 'v' && tag[0] != 'V') {
                tag = "v" + tag;
            }
            if (IsWindow(notifyHwnd)) {
                auto* wideVer = new std::wstring(ToWide(tag));
                if (!PostMessageW(notifyHwnd, notifyMsg, 0, reinterpret_cast<LPARAM>(wideVer))) {
                    delete wideVer;
                }
            }
        }
    }

    return 0;
}

} // namespace

void StartAsyncUpdateCheck(HWND notifyHwnd, UINT notifyMsg) {
    auto* params = new CheckParams{notifyHwnd, notifyMsg};
    HANDLE hThread = CreateThread(nullptr, 0, UpdateCheckThreadProc, params, 0, nullptr);
    if (hThread != nullptr) {
        CloseHandle(hThread);
    } else {
        delete params;
    }
}
