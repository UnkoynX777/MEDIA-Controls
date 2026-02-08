#pragma once
#include <windows.h>
#include <shellapi.h>
#include <string>
#include <functional>

#define WM_TRAYICON (WM_USER + 1)
#define ID_TRAY_EXIT 1001
#define ID_TRAY_TOGGLE 1002
#define ID_TRAY_SETTINGS 1003

class TrayIcon {
public:
    TrayIcon();
    ~TrayIcon();

    bool Init(HINSTANCE hInstance);
    void Cleanup();
    void UpdateTooltip(const std::string& text);

private:
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    void ShowContextMenu(HWND hwnd, POINT pt);

    HWND m_hwnd;
    NOTIFYICONDATAW m_nid;
    bool m_enabled = true;
};
