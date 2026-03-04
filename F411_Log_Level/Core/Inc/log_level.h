#ifndef LOG_LEVEL_H
#define LOG_LEVEL_H

#include <stdio.h>

// Log levels
#define LOG_LEVEL_DEBUG 0
#define LOG_LEVEL_INFO  1
#define LOG_LEVEL_WARN  2
#define LOG_LEVEL_ERROR 3
#define LOG_LEVEL_NONE  4

// Global log level (runtime adjustable)
extern int current_log_level;
extern int log_use_color;   // flag to enable/disable colors

// API
void set_log_level(int level);
void set_log_level_from_string(const char* level_str);
void set_log_color_enabled(int enabled);

// ANSI color codes
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"

// Core macro with optional colors
#define LOG(level, tag, color, fmt, ...) \
    do { \
        if (level >= current_log_level) { \
            if (log_use_color) { \
                printf("%s[%s] %s:%d: " fmt "%s\r\n", \
                       color, tag, __FILE__, __LINE__, ##__VA_ARGS__, COLOR_RESET); \
            } else { \
                printf("[%s] %s:%d: " fmt "\r\n", \
                       tag, __FILE__, __LINE__, ##__VA_ARGS__); \
            } \
        } \
    } while (0)

// Convenience wrappers
#define DEBUG_LOG(fmt, ...) LOG(LOG_LEVEL_DEBUG, "DEBUG", COLOR_BLUE, fmt, ##__VA_ARGS__)
#define INFO_LOG(fmt, ...)  LOG(LOG_LEVEL_INFO,  "INFO ", COLOR_GREEN, fmt, ##__VA_ARGS__)
#define WARN_LOG(fmt, ...)  LOG(LOG_LEVEL_WARN,  "WARN ", COLOR_YELLOW, fmt, ##__VA_ARGS__)
#define ERROR_LOG(fmt, ...) LOG(LOG_LEVEL_ERROR, "ERROR", COLOR_RED, fmt, ##__VA_ARGS__)

#endif // LOG_LEVEL_H
