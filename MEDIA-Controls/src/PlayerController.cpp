#include "PlayerController.h"
#include "Logger.h"
#include <vector>
#include <algorithm>
#include <string>

HWND FindPlayerWindow() {
    static HWND foundHwnd = NULL;
    
    if (foundHwnd && IsWindow(foundHwnd)) {
        return foundHwnd;
    }

    foundHwnd = NULL;

    EnumWindows([](HWND hwnd, LPARAM lParam) -> BOOL {
        if (!IsWindowVisible(hwnd)) return TRUE;

        char title[256];
        GetWindowTextA(hwnd, title, sizeof(title));
        std::string sTitle(title);
        
        char className[256];
        GetClassNameA(hwnd, className, sizeof(className));
        std::string sClass(className);

        if (sTitle.find("VLC") != std::string::npos || 
            sTitle.find("Media Player Classic") != std::string::npos ||
            sClass == "WMPlayerApp" ||
            sClass == "MediaPlayerClassicW") {
            
            HWND* pTarget = (HWND*)lParam;
            *pTarget = hwnd;
            return FALSE;
        }
        return TRUE;
    }, (LPARAM)&foundHwnd);

    return foundHwnd;
}

void PlayerController::Execute(Action action) {
    HWND hPlayer = FindPlayerWindow();
    
    if (!hPlayer) {
        Logger::Get().Log("No specific player window found. Sending global command.");
        hPlayer = GetForegroundWindow();
    } else {
        Logger::Get().Log("Targeting player window: " + std::to_string((long long)hPlayer));
    }

    switch (action) {
        case Action::PlayPause:
            SendMessage(hPlayer, WM_APPCOMMAND, 0, MAKELPARAM(0, 14));
            break;
        case Action::VolumeUp:
            SendMessage(hPlayer, WM_APPCOMMAND, 0, MAKELPARAM(0, 10));
            break;
        case Action::VolumeDown:
            SendMessage(hPlayer, WM_APPCOMMAND, 0, MAKELPARAM(0, 9));
            break;
        case Action::SkipForward:
            SendMessage(hPlayer, WM_APPCOMMAND, 0, MAKELPARAM(0, 11));
            break;
        case Action::SkipBackward:
            SendMessage(hPlayer, WM_APPCOMMAND, 0, MAKELPARAM(0, 12));
            break;
        default:
            break;
    }
}
