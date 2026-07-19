#ifndef _LOGGER_H
#define _LOGGER_H

#ifndef LOG_LEVEL
    #define LOG_LEVEL 0
#endif

#include <iostream>
#include <string_view>
#include <source_location>

enum LogLevel {
    LOG_ERROR = 1,
    LOG_WARNING = 2,
    LOG_INFO = 3,
    LOG_DEBUG = 4
};

// Compile-time check to strip code entirely if LOG_LEVEL is less than level
template<LogLevel Level>
void log_message(std::string_view tag, std::string_view msg) {
    if constexpr (LOG_LEVEL >= Level) {
        if constexpr (Level == LOG_ERROR) std::cerr << "[ERROR] [" << tag << "] " << msg << "\n";
        else if constexpr (Level == LOG_WARNING) std::cout << "[WARNING] [" << tag << "] " << msg << "\n";
        else if constexpr (Level == LOG_INFO) std::cout << "[INFO] [" << tag << "] " << msg << "\n";
        else if constexpr (Level == LOG_DEBUG) std::cout << "[DEBUG] [" << tag << "] " << msg << "\n";
    }
}

#define LOG_ERROR(msg, tag) log_message<LOG_ERROR>(msg, tag)
#define LOG_WARNING(msg, tag) log_message<LOG_WARNING>(msg, tag)
#define LOG_INFO(msg, tag) log_message<LOG_INFO>(msg, tag)
#define LOG_DEBUG(msg, tag) log_message<LOG_DEBUG>(msg, tag)

#endif // _LOGGER_H
