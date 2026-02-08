#include <windows.h>
#include "Logger.h"
#include "Config.h"
#include "HookManager.h"
#include "TrayIcon.h"
#include "Utils.h"
#include <exception>
#include <string>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    try {
        CreateMutexW(0, FALSE, L"Local\\MediaControlsMutex");
        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            MessageBoxW(NULL, L"Media Controls is already running.", L"Error", MB_OK | MB_ICONERROR);
            return 1;
        }

        std::string exePath = GetExecutablePath();
        Logger::Get().Init(exePath + "\\debug.log");
        Logger::Get().Log("Application starting...");

        Config::Get().Load("config.ini");

        TrayIcon tray;
        if (!tray.Init(hInstance)) {
            Logger::Get().LogError("Failed to create tray icon.");
            MessageBoxW(NULL, L"Failed to initialize Tray Icon.", L"Error", MB_OK | MB_ICONERROR);
            return 1;
        }

        if (!HookManager::Get().Install()) {
            Logger::Get().LogError("Failed to install hooks.");
            MessageBoxW(NULL, L"Failed to install keyboard hooks.", L"Error", MB_OK | MB_ICONERROR);
            return 1;
        }

        Logger::Get().Log("System initialized. Entering message loop.");

        MSG msg;
        while (GetMessage(&msg, NULL, 0, 0)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        HookManager::Get().Uninstall();
        tray.Cleanup();
        Logger::Get().Log("Application exited.");

        return (int)msg.wParam;
    }
    catch (const std::exception& e) {
        std::string err = std::string("Fatal Error: ") + e.what();
        int len = MultiByteToWideChar(CP_ACP, 0, err.c_str(), -1, NULL, 0);
        std::wstring wErr(len, 0);
        MultiByteToWideChar(CP_ACP, 0, err.c_str(), -1, &wErr[0], len);
        MessageBoxW(NULL, wErr.c_str(), L"Crash", MB_OK | MB_ICONERROR);
        return -1;
    }
    catch (...) {
        MessageBoxW(NULL, L"Unknown Fatal Error", L"Crash", MB_OK | MB_ICONERROR);
        return -1;
    }
}
