#include <stdio.h>
#include <time.h>

// Define log levels
#define LOG_LEVEL_DEBUG 0
#define LOG_LEVEL_INFO  1
#define LOG_LEVEL_WARN  2
#define LOG_LEVEL_ERROR 3
#define LOG_LEVEL_NONE  4   // disables all logs

// Global variable for current log level (runtime adjustable)
static int current_log_level = LOG_LEVEL_DEBUG;

// Helper: timestamp
static inline const char* log_timestamp() {
    static char buffer[32];
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", t);
    return buffer;
}

// Core macro
#define LOG(level, tag, fmt, ...) \
    do { \
        if (level >= current_log_level) { \
            printf("[%s] %s %s:%d: " fmt "\r\n", tag, log_timestamp(), __FILE__, __LINE__, ##__VA_ARGS__); \
        } \
    } while (0)

// Convenience wrappers
#define DEBUG_LOG(fmt, ...) LOG(LOG_LEVEL_DEBUG, "DEBUG", fmt, ##__VA_ARGS__)
#define INFO_LOG(fmt, ...)  LOG(LOG_LEVEL_INFO,  "INFO ", fmt, ##__VA_ARGS__)
#define WARN_LOG(fmt, ...)  LOG(LOG_LEVEL_WARN,  "WARN ", fmt, ##__VA_ARGS__)
#define ERROR_LOG(fmt, ...) LOG(LOG_LEVEL_ERROR, "ERROR", fmt, ##__VA_ARGS__)

// Function to change log level at runtime
void set_log_level(int level) {
    if (level >= LOG_LEVEL_DEBUG && level <= LOG_LEVEL_NONE) {
        current_log_level = level;
    }
}
//------------MAIN FUNCTION------------------------------------
int main() {
    int value = 42;

    DEBUG_LOG("Debugging value=%d", value);
    INFO_LOG("System initialized");

    // Change log level at runtime
    set_log_level(LOG_LEVEL_WARN);

    DEBUG_LOG("This will NOT be printed");
    INFO_LOG("This will NOT be printed");
    WARN_LOG("Low memory detected");
    ERROR_LOG("File not found: %s", "config.txt");

    return 0;
}