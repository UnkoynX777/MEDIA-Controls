#pragma once
#include <string>
#include <fstream>
#include <mutex>
#include <windows.h>

class Logger {
public:
    static Logger& Get() {
        static Logger instance;
        return instance;
    }

    void Init(const std::string& filename);
    void Log(const std::string& message);
    void LogError(const std::string& message);

private:
    Logger() = default;
    ~Logger();
    
    std::ofstream m_file;
    std::mutex m_mutex;
};
