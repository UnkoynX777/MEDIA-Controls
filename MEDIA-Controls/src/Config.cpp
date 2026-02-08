#include "Config.h"
#include <windows.h>
#include <iostream>
#include "Utils.h"

Config::Config() {
    m_bindings[Action::PlayPause] = { 'W', MOD_ALT };
    m_bindings[Action::SkipForward] = { 'E', MOD_ALT };
    m_bindings[Action::SkipBackward] = { 'Q', MOD_ALT };
    m_bindings[Action::VolumeUp] = { VK_UP, MOD_ALT };
    m_bindings[Action::VolumeDown] = { VK_DOWN, MOD_ALT };
}

void Config::Load(const std::string& filename) {
    m_filename = filename;
    std::string exePath = GetExecutablePath();
    std::string fullPath = exePath + "\\" + filename;

    auto ReadBinding = [&](const char* keyName, const char* modName, KeyBinding defaultVal) -> KeyBinding {
        KeyBinding kb;
        kb.vkCode = GetPrivateProfileIntA("Shortcuts", keyName, defaultVal.vkCode, fullPath.c_str());
        kb.modifiers = GetPrivateProfileIntA("Shortcuts", modName, defaultVal.modifiers, fullPath.c_str());
        return kb;
    };

    m_bindings[Action::PlayPause] = ReadBinding("PlayPause_Key", "PlayPause_Mod", { 'W', MOD_ALT });
    m_bindings[Action::SkipForward] = ReadBinding("SkipForward_Key", "SkipForward_Mod", { 'E', MOD_ALT });
    m_bindings[Action::SkipBackward] = ReadBinding("SkipBackward_Key", "SkipBackward_Mod", { 'Q', MOD_ALT });
    m_bindings[Action::VolumeUp] = ReadBinding("VolumeUp_Key", "VolumeUp_Mod", { VK_UP, MOD_ALT });
    m_bindings[Action::VolumeDown] = ReadBinding("VolumeDown_Key", "VolumeDown_Mod", { VK_DOWN, MOD_ALT });
}

void Config::Save() {
    std::string exePath = GetExecutablePath();
    std::string fullPath = exePath + "\\" + m_filename;
    
    auto WriteBinding = [&](const char* keyName, const char* modName, KeyBinding kb) {
        WritePrivateProfileStringA("Shortcuts", keyName, std::to_string(kb.vkCode).c_str(), fullPath.c_str());
        WritePrivateProfileStringA("Shortcuts", modName, std::to_string(kb.modifiers).c_str(), fullPath.c_str());
    };

    WriteBinding("PlayPause_Key", "PlayPause_Mod", m_bindings[Action::PlayPause]);
    WriteBinding("SkipForward_Key", "SkipForward_Mod", m_bindings[Action::SkipForward]);
    WriteBinding("SkipBackward_Key", "SkipBackward_Mod", m_bindings[Action::SkipBackward]);
    WriteBinding("VolumeUp_Key", "VolumeUp_Mod", m_bindings[Action::VolumeUp]);
    WriteBinding("VolumeDown_Key", "VolumeDown_Mod", m_bindings[Action::VolumeDown]);
}

KeyBinding Config::GetKeyForAction(Action action) {
    if (m_bindings.find(action) != m_bindings.end()) {
        return m_bindings[action];
    }
    return { 0, 0 };
}

void Config::SetKeyBinding(Action action, KeyBinding kb) {
    m_bindings[action] = kb;
}

Action Config::GetActionForKey(DWORD vkCode, DWORD modifiers) {
    for (const auto& pair : m_bindings) {
        if (pair.second.vkCode == vkCode) {
            if (pair.second.modifiers == modifiers) {
                return pair.first;
            }
        }
    }
    return Action::None;
}

bool Config::CheckModifiers(UINT requiredMods) {
    bool alt = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
    bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    bool shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    bool win = (GetAsyncKeyState(VK_LWIN) & 0x8000) != 0 || (GetAsyncKeyState(VK_RWIN) & 0x8000) != 0;
    
    UINT currentMods = 0;
    if (alt) currentMods |= MOD_ALT;
    if (ctrl) currentMods |= MOD_CONTROL;
    if (shift) currentMods |= MOD_SHIFT;
    if (win) currentMods |= MOD_WIN;
    
    return currentMods == requiredMods;
}
