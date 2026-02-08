#pragma once
#include <windows.h>
#include "Config.h"

class PlayerController {
public:
    static void Execute(Action action);
private:
    static void SendAppCommand(int command);
    static void SendKeystroke(WORD vk);
};
