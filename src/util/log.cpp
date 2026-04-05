#include "log.h"
#include <cstdarg>
#include <cstdio>

namespace velovoice {

static LogLevel g_log_level = LogLevel::WARN;

void SetLogLevel(LogLevel level) {
    g_log_level = level;
}

LogLevel GetLogLevel() {
    return g_log_level;
}

void LogMsg(LogLevel level, const char* fmt, ...) {
    if (level > g_log_level) return;

    const char* prefix = "";
    switch (level) {
        case LogLevel::ERROR: prefix = "[ERROR] "; break;
        case LogLevel::WARN:  prefix = "[WARN]  "; break;
        case LogLevel::INFO:  prefix = "[INFO]  "; break;
        case LogLevel::DEBUG: prefix = "[DEBUG] "; break;
        default: break;
    }

    fprintf(stderr, "%s", prefix);

    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);

    fprintf(stderr, "\n");
}

} // namespace velovoice
