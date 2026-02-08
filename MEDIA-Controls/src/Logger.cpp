#include "Logger.h"
#include <iostream>
#include <ctime>
#include <sstream>

void Logger::Init(const std::string& filename) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_file.open(filename, std::ios::out | std::ios::app);
    if (m_file.is_open()) {
        m_file << "[INFO] Logger initialized.\n";
        m_file.flush();
    }
}

Logger::~Logger() {
    if (m_file.is_open()) {
        try {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_file << "[INFO] Logger shutting down.\n";
            m_file.close();
        } catch (...) {
        }
    }
}

void Logger::Log(const std::string& message) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::time_t now = std::time(nullptr);
    struct tm timeinfo;
    localtime_s(&timeinfo, &now);
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
    
    std::stringstream ss;
    ss << "[" << buf << "] [INFO] " << message << "\n";
    
    std::string finalMsg = ss.str();
    
    if (m_file.is_open()) {
        m_file << finalMsg;
        m_file.flush();
    }
    
    OutputDebugStringA(finalMsg.c_str());
}

void Logger::LogError(const std::string& message) {
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::time_t now = std::time(nullptr);
    struct tm timeinfo;
    localtime_s(&timeinfo, &now);
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
    
    std::stringstream ss;
    ss << "[" << buf << "] [ERROR] " << message << "\n";
    
    std::string finalMsg = ss.str();
    
    if (m_file.is_open()) {
        m_file << finalMsg;
        m_file.flush();
    }
    OutputDebugStringA(finalMsg.c_str());
}
