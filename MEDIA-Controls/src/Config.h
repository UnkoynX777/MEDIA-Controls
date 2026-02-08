#pragma once
#include <string>
#include <windows.h>
#include <map>

enum class Action {
    None,
    PlayPause,
    SkipForward,
    SkipBackward,
    VolumeUp,
    VolumeDown
};

struct KeyBinding {
    UINT vkCode;
    UINT modifiers;
};

class Config {
public:
    static Config& Get() {
        static Config instance;
        return instance;
    }

    void Load(const std::string& filename);
    void Save();
    KeyBinding GetKeyForAction(Action action);
    void SetKeyBinding(Action action, KeyBinding kb);
    Action GetActionForKey(DWORD vkCode, DWORD modifiers);
    
    static bool CheckModifiers(UINT requiredMods);

private:
    Config();
    std::string m_filename;
    std::map<Action, KeyBinding> m_bindings;
};
