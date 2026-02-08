#include "TrayIcon.h"
#include "HookManager.h"
#include "Logger.h"
#include "SettingsWindow.h"

TrayIcon::TrayIcon() : m_hwnd(NULL), m_enabled(true) {
    ZeroMemory(&m_nid, sizeof(m_nid));
}

TrayIcon::~TrayIcon() {
    Cleanup();
}

bool TrayIcon::Init(HINSTANCE hInstance) {
    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"MediaControlsTray";

    RegisterClassExW(&wc);

    m_hwnd = CreateWindowExW(0, L"MediaControlsTray", L"Media Controls", 0, 0, 0, 0, 0, NULL, NULL, hInstance, this);
    
    if (!m_hwnd) return false;

    m_nid.cbSize = sizeof(m_nid);
    m_nid.hWnd = m_hwnd;
    m_nid.uID = 1;
    m_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    m_nid.uCallbackMessage = WM_TRAYICON;
    m_nid.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wcscpy_s(m_nid.szTip, 128, L"Media Controls (Active)");

    Shell_NotifyIconW(NIM_ADD, &m_nid);
    
    SetWindowLongPtr(m_hwnd, GWLP_USERDATA, (LONG_PTR)this);

    return true;
}

void TrayIcon::Cleanup() {
    if (m_hwnd) {
        Shell_NotifyIconW(NIM_DELETE, &m_nid);
        DestroyWindow(m_hwnd);
        m_hwnd = NULL;
    }
}

void TrayIcon::UpdateTooltip(const std::string& text) {
    if (m_hwnd) {
        int len = MultiByteToWideChar(CP_ACP, 0, text.c_str(), -1, NULL, 0);
        std::wstring wText(len, 0);
        MultiByteToWideChar(CP_ACP, 0, text.c_str(), -1, &wText[0], len);

        wcscpy_s(m_nid.szTip, 128, wText.c_str());
        Shell_NotifyIconW(NIM_MODIFY, &m_nid);
    }
}

void TrayIcon::ShowContextMenu(HWND hwnd, POINT pt) {
    HMENU hMenu = CreatePopupMenu();
    
    if (m_enabled) {
        AppendMenuW(hMenu, MF_STRING, ID_TRAY_TOGGLE, L"Disable Shortcuts");
    } else {
        AppendMenuW(hMenu, MF_STRING, ID_TRAY_TOGGLE, L"Enable Shortcuts");
    }
    
    AppendMenuW(hMenu, MF_STRING, ID_TRAY_SETTINGS, L"Settings...");
    AppendMenu(hMenu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(hMenu, MF_STRING, ID_TRAY_EXIT, L"Exit");

    SetForegroundWindow(hwnd);
    TrackPopupMenu(hMenu, TPM_BOTTOMALIGN | TPM_LEFTALIGN, pt.x, pt.y, 0, hwnd, NULL);
    DestroyMenu(hMenu);
}

LRESULT CALLBACK TrayIcon::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    TrayIcon* pTray = (TrayIcon*)GetWindowLongPtr(hwnd, GWLP_USERDATA);

    switch (uMsg) {
        case WM_TRAYICON:
            if (lParam == WM_RBUTTONUP) {
                POINT pt;
                GetCursorPos(&pt);
                if (pTray) pTray->ShowContextMenu(hwnd, pt);
            }
            break;

        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_TRAY_EXIT:
                    PostQuitMessage(0);
                    break;
                case ID_TRAY_SETTINGS:
                    SettingsWindow::Show((HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE));
                    break;
                case ID_TRAY_TOGGLE:
                    if (pTray) {
                        pTray->m_enabled = !pTray->m_enabled;
                        if (pTray->m_enabled) {
                            HookManager::Get().Install();
                            pTray->UpdateTooltip("Media Controls (Active)");
                            Logger::Get().Log("Shortcuts Enabled");
                        } else {
                            HookManager::Get().Uninstall();
                            pTray->UpdateTooltip("Media Controls (Disabled)");
                            Logger::Get().Log("Shortcuts Disabled");
                        }
                    }
                    break;
            }
            break;
            
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
            
        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}
