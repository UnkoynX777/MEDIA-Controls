#include "SettingsWindow.h"
#include "Config.h"
#include "Logger.h"
#include <commctrl.h>

#define ID_BTN_PLAYPAUSE 101
#define ID_BTN_NEXT      102
#define ID_BTN_PREV      103
#define ID_BTN_VOLUP     104
#define ID_BTN_VOLDOWN   105
#define ID_BTN_SAVE      106
#define ID_BTN_CANCEL    107
#define ID_LBL_STATUS    108

Action SettingsWindow::m_recordingAction = Action::None;
bool SettingsWindow::m_isRecording = false;

KeyBinding& GetBindingRef(Action a) {
    static KeyBinding dummy;
    return dummy;
}

int GetButtonID(Action a) {
    switch(a) {
        case Action::PlayPause: return ID_BTN_PLAYPAUSE;
        case Action::SkipForward: return ID_BTN_NEXT;
        case Action::SkipBackward: return ID_BTN_PREV;
        case Action::VolumeUp: return ID_BTN_VOLUP;
        case Action::VolumeDown: return ID_BTN_VOLDOWN;
        default: return 0;
    }
}

Action GetActionID(int id) {
    switch(id) {
        case ID_BTN_PLAYPAUSE: return Action::PlayPause;
        case ID_BTN_NEXT: return Action::SkipForward;
        case ID_BTN_PREV: return Action::SkipBackward;
        case ID_BTN_VOLUP: return Action::VolumeUp;
        case ID_BTN_VOLDOWN: return Action::VolumeDown;
        default: return Action::None;
    }
}

std::map<Action, KeyBinding> tempBindings;

void SettingsWindow::Show(HINSTANCE hInstance) {
    tempBindings[Action::PlayPause] = Config::Get().GetKeyForAction(Action::PlayPause);
    tempBindings[Action::SkipForward] = Config::Get().GetKeyForAction(Action::SkipForward);
    tempBindings[Action::SkipBackward] = Config::Get().GetKeyForAction(Action::SkipBackward);
    tempBindings[Action::VolumeUp] = Config::Get().GetKeyForAction(Action::VolumeUp);
    tempBindings[Action::VolumeDown] = Config::Get().GetKeyForAction(Action::VolumeDown);

    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = DlgProc;
    wc.hInstance = hInstance;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.lpszClassName = TEXT("SettingsWnd");
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    RegisterClassEx(&wc);
    
    int width = 400;
    int height = 350;
    
    HWND hwnd = CreateWindowEx(WS_EX_DLGMODALFRAME | WS_EX_TOPMOST, TEXT("SettingsWnd"), TEXT("Shortcut Settings"), 
        WS_VISIBLE | WS_SYSMENU | WS_CAPTION, 
        (GetSystemMetrics(SM_CXSCREEN) - width)/2, 
        (GetSystemMetrics(SM_CYSCREEN) - height)/2, 
        width, height, NULL, NULL, hInstance, NULL);

    MSG msg;
    BOOL bRet;
    while(IsWindow(hwnd)) {
        bRet = GetMessage(&msg, NULL, 0, 0);
        if (bRet > 0) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        } else {
            break;
        }
    }
}

std::string SettingsWindow::GetKeyName(KeyBinding kb) {
    std::string s = "";
    if (kb.modifiers & MOD_CONTROL) s += "Ctrl + ";
    if (kb.modifiers & MOD_ALT) s += "Alt + ";
    if (kb.modifiers & MOD_SHIFT) s += "Shift + ";
    if (kb.modifiers & MOD_WIN) s += "Win + ";
    
    char keyName[128];
    if (kb.vkCode != 0) {
        UINT scanCode = MapVirtualKey(kb.vkCode, MAPVK_VK_TO_VSC);
        switch (kb.vkCode) {
            case VK_LEFT: strcpy_s(keyName, "Left"); break;
            case VK_RIGHT: strcpy_s(keyName, "Right"); break;
            case VK_UP: strcpy_s(keyName, "Up"); break;
            case VK_DOWN: strcpy_s(keyName, "Down"); break;
            case VK_SPACE: strcpy_s(keyName, "Space"); break;
            default:
                if (GetKeyNameTextA(scanCode << 16, keyName, sizeof(keyName)) == 0) {
                    if (kb.vkCode >= 'A' && kb.vkCode <= 'Z') {
                        keyName[0] = (char)kb.vkCode;
                        keyName[1] = 0;
                    } else {
                        sprintf_s(keyName, "VK_%d", kb.vkCode);
                    }
                }
        }
        s += keyName;
    } else {
        s += "None";
    }
    return s;
}

void SettingsWindow::UpdateButtonText(HWND hwnd) {
    auto SetText = [&](int id, Action a) {
        std::string text = GetKeyName(tempBindings[a]);
        // Convert to wstring
        int len = MultiByteToWideChar(CP_ACP, 0, text.c_str(), -1, NULL, 0);
        std::wstring wText(len, 0);
        MultiByteToWideChar(CP_ACP, 0, text.c_str(), -1, &wText[0], len);
        
        SetWindowTextW(GetDlgItem(hwnd, id), wText.c_str());
    };
    
    SetText(ID_BTN_PLAYPAUSE, Action::PlayPause);
    SetText(ID_BTN_NEXT, Action::SkipForward);
    SetText(ID_BTN_PREV, Action::SkipBackward);
    SetText(ID_BTN_VOLUP, Action::VolumeUp);
    SetText(ID_BTN_VOLDOWN, Action::VolumeDown);
}

LRESULT CALLBACK SettingsWindow::DlgProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch(uMsg) {
        case WM_CREATE: {
            int y = 20;
            auto CreateControl = [&](const char* label, int btnId) {
                // We need to convert char* to wstring because project is Unicode
                int len = MultiByteToWideChar(CP_ACP, 0, label, -1, NULL, 0);
                std::wstring wLabel(len, 0);
                MultiByteToWideChar(CP_ACP, 0, label, -1, &wLabel[0], len);
                
                CreateWindowW(L"STATIC", wLabel.c_str(), WS_CHILD | WS_VISIBLE, 20, y, 100, 20, hwnd, NULL, NULL, NULL);
                CreateWindowW(L"BUTTON", L"...", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 130, y, 200, 25, hwnd, (HMENU)(INT_PTR)btnId, NULL, NULL);
                y += 40;
            };
            
            CreateControl("Play/Pause:", ID_BTN_PLAYPAUSE);
            CreateControl("Next:", ID_BTN_NEXT);
            CreateControl("Previous:", ID_BTN_PREV);
            CreateControl("Vol Up:", ID_BTN_VOLUP);
            CreateControl("Vol Down:", ID_BTN_VOLDOWN);
            
            y += 20;
            CreateWindowW(L"STATIC", L"Click button then press new keys...", WS_CHILD | WS_VISIBLE, 20, y, 300, 20, hwnd, (HMENU)ID_LBL_STATUS, NULL, NULL);
            y += 30;
            
            CreateWindowW(L"BUTTON", L"Save", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 80, y, 100, 30, hwnd, (HMENU)ID_BTN_SAVE, NULL, NULL);
            CreateWindowW(L"BUTTON", L"Cancel", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 200, y, 100, 30, hwnd, (HMENU)ID_BTN_CANCEL, NULL, NULL);
            
            UpdateButtonText(hwnd);
            break;
        }
        
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            
            if (id == ID_BTN_SAVE) {
                Config::Get().SetKeyBinding(Action::PlayPause, tempBindings[Action::PlayPause]);
                Config::Get().SetKeyBinding(Action::SkipForward, tempBindings[Action::SkipForward]);
                Config::Get().SetKeyBinding(Action::SkipBackward, tempBindings[Action::SkipBackward]);
                Config::Get().SetKeyBinding(Action::VolumeUp, tempBindings[Action::VolumeUp]);
                Config::Get().SetKeyBinding(Action::VolumeDown, tempBindings[Action::VolumeDown]);
                
                Config::Get().Save();
                
                DestroyWindow(hwnd);
            }
            else if (id == ID_BTN_CANCEL) {
                DestroyWindow(hwnd);
            }
            else {
                Action a = GetActionID(id);
                if (a != Action::None) {
                    m_isRecording = true;
                    m_recordingAction = a;
                    SetWindowTextW(GetDlgItem(hwnd, ID_LBL_STATUS), L"Press new key combination...");
                    SetWindowTextW(GetDlgItem(hwnd, id), L"Press keys...");
                    SetFocus(hwnd);
                }
            }
            break;
        }
        
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN: {
            if (m_isRecording) {
                int vk = (int)wParam;
                
                if (vk == VK_CONTROL || vk == VK_MENU || vk == VK_SHIFT || vk == VK_LWIN || vk == VK_RWIN)
                    return 0;
                
                UINT mods = 0;
                if (GetAsyncKeyState(VK_MENU) & 0x8000) mods |= MOD_ALT;
                if (GetAsyncKeyState(VK_CONTROL) & 0x8000) mods |= MOD_CONTROL;
                if (GetAsyncKeyState(VK_SHIFT) & 0x8000) mods |= MOD_SHIFT;
                if ((GetAsyncKeyState(VK_LWIN) & 0x8000) || (GetAsyncKeyState(VK_RWIN) & 0x8000)) mods |= MOD_WIN;
                
                tempBindings[m_recordingAction] = { (UINT)vk, mods };
                
                m_isRecording = false;
                m_recordingAction = Action::None;
                
                SetWindowTextW(GetDlgItem(hwnd, ID_LBL_STATUS), L"Key recorded.");
                UpdateButtonText(hwnd);
            }
            break;
        }
            
        case WM_CLOSE:
            DestroyWindow(hwnd);
            break;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
