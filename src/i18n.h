#pragma once
#include <string>
#include <vector>

struct LangStrings {
    const char* code;
    const wchar_t* displayName;

    // Settings dialog UI
    const wchar_t* appDesc;
    const wchar_t* linkCode;
    const wchar_t* linkWebsite;
    const wchar_t* groupMode;
    const wchar_t* radioActiveWin;
    const wchar_t* radioActiveWinSub;
    const wchar_t* radioCursor;
    const wchar_t* radioCursorSub;
    const wchar_t* radioDefault;
    const wchar_t* radioDefaultSub;
    const wchar_t* chkEnabled;
    const wchar_t* chkAutoStart;
    const wchar_t* lblLanguage;
    const wchar_t* statusPrefix;
    const wchar_t* statusPaused;
    const wchar_t* statusActiveWin;
    const wchar_t* statusCursor;
    const wchar_t* statusDefault;
    const wchar_t* updateBannerPrefix;
    const wchar_t* updateBannerLink;
    const wchar_t* btnHide;
    const wchar_t* btnExit;

    // System tray menu & tooltip
    const wchar_t* trayShowSettings;
    const wchar_t* trayHideSettings;
    const wchar_t* trayUpdatePrefix;
    const wchar_t* trayUpdateSuffix;
    const wchar_t* trayWebsite;
    const wchar_t* traySourceCode;
    const wchar_t* trayMode1;
    const wchar_t* trayMode2;
    const wchar_t* trayMode3;
    const wchar_t* trayOpenDir;
    const wchar_t* trayTipNewPrefix;
};

const std::vector<const LangStrings*>& GetAllLanguages();
const LangStrings& GetLangStrings(const std::string& code);
std::string DetectSystemLanguage();
