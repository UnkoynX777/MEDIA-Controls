#include "HookManager.h"
#include "Config.h"
#include "PlayerController.h"
#include "Logger.h"
#include <iostream>
#include <string>

HookManager::~HookManager() {
    Uninstall();
}

bool HookManager::Install() {
    if (m_hook) return true;

    m_hook = SetWindowsHookEx(WH_KEYBOARD_LL, LowLevelKeyboardProc, GetModuleHandle(NULL), 0);
    if (!m_hook) {
        Logger::Get().LogError("Failed to install keyboard hook: " + std::to_string(GetLastError()));
        return false;
    }
    Logger::Get().Log("Keyboard hook installed.");
    return true;
}

void HookManager::Uninstall() {
    if (m_hook) {
        UnhookWindowsHookEx(m_hook);
        m_hook = NULL;
        Logger::Get().Log("Keyboard hook uninstalled.");
    }
}

LRESULT CALLBACK HookManager::LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
            KBDLLHOOKSTRUCT* pKey = (KBDLLHOOKSTRUCT*)lParam;
            
            UINT currentMods = 0;
            if ((GetAsyncKeyState(VK_MENU) & 0x8000)) currentMods |= MOD_ALT;
            if ((GetAsyncKeyState(VK_CONTROL) & 0x8000)) currentMods |= MOD_CONTROL;
            if ((GetAsyncKeyState(VK_SHIFT) & 0x8000)) currentMods |= MOD_SHIFT;
            if ((GetAsyncKeyState(VK_LWIN) & 0x8000) || (GetAsyncKeyState(VK_RWIN) & 0x8000)) currentMods |= MOD_WIN;

            Action action = Config::Get().GetActionForKey(pKey->vkCode, currentMods);
            
            if (action != Action::None) {
                Logger::Get().Log("Action detected: " + std::to_string((int)action));
                
                PlayerController::Execute(action);
                
                if (currentMods != 0) {
                     return 1;
                }
            }
        }
    }
    return CallNextHookEx(NULL, nCode, wParam, lParam);
}
