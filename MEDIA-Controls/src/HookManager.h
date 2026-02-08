#pragma once
#include <windows.h>

class HookManager {
public:
    static HookManager& Get() {
        static HookManager instance;
        return instance;
    }

    bool Install();
    void Uninstall();
    bool IsActive() const { return m_hook != NULL; }

private:
    HookManager() = default;
    ~HookManager();

    static LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);
    
    HHOOK m_hook = NULL;
};
