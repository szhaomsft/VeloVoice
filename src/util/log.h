#pragma once
#include <cstdio>

namespace velovoice {

enum class LogLevel {
    NONE = 0,
    ERROR = 1,
    WARN = 2,
    INFO = 3,
    DEBUG = 4,
};

void SetLogLevel(LogLevel level);
LogLevel GetLogLevel();

void LogMsg(LogLevel level, const char* fmt, ...);

#define LOG_ERROR(...) ::velovoice::LogMsg(::velovoice::LogLevel::ERROR, __VA_ARGS__)
#define LOG_WARN(...)  ::velovoice::LogMsg(::velovoice::LogLevel::WARN, __VA_ARGS__)
#define LOG_INFO(...)  ::velovoice::LogMsg(::velovoice::LogLevel::INFO, __VA_ARGS__)
#define LOG_DEBUG(...) ::velovoice::LogMsg(::velovoice::LogLevel::DEBUG, __VA_ARGS__)

} // namespace velovoice
