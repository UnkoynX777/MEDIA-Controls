#pragma once
#include <windows.h>
#include <string>
#include "Config.h"

class SettingsWindow {
public:
    static void Show(HINSTANCE hInstance);

private:
    static LRESULT CALLBACK DlgProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    static void UpdateButtonText(HWND hwnd);
    static std::string GetKeyName(KeyBinding kb);
    
    static Action m_recordingAction;
    static bool m_isRecording;
};
