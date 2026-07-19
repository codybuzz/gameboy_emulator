#ifndef _LOGGER_H
#define _LOGGER_H

#ifndef LOG_LEVEL
    #define LOG_LEVEL 0
#endif

#include <format>
#include <iostream>
#include <string_view>

enum LogLevel {
    LOG_ERROR = 1,
    LOG_WARNING = 2,
    LOG_INFO = 3,
    LOG_DEBUG = 4
};

// Compile-time check to strip code entirely if LOG_LEVEL is less than level
template<LogLevel Level, typename... Args>
void log_message(std::string_view tag, std::format_string<Args...> fmt, Args&&... args) {
    std::string formatted_msg = std::format(fmt, std::forward<Args>(args)...);

    if constexpr (LOG_LEVEL >= Level) {
        if constexpr (Level == LOG_ERROR) std::cerr << "[ERROR] [" << tag << "] " << formatted_msg << "\n";
        else if constexpr (Level == LOG_WARNING) std::cout << "[WARNING] [" << tag << "] " << formatted_msg << "\n";
        else if constexpr (Level == LOG_INFO) std::cout << "[INFO] [" << tag << "] " << formatted_msg << "\n";
        else if constexpr (Level == LOG_DEBUG) std::cout << "[DEBUG] [" << tag << "] " << formatted_msg << "\n";
    }
}

#define LOG_ERROR(tag, fmt, ...)   log_message<LOG_ERROR>(tag, fmt, ##__VA_ARGS__)
#define LOG_WARNING(tag, fmt, ...) log_message<LOG_WARNING>(tag, fmt, ##__VA_ARGS__)
#define LOG_INFO(tag, fmt, ...)    log_message<LOG_INFO>(tag, fmt, ##__VA_ARGS__)
#define LOG_DEBUG(tag, fmt, ...)    log_message<LOG_DEBUG>(tag, fmt, ##__VA_ARGS__)

#endif // _LOGGER_H
