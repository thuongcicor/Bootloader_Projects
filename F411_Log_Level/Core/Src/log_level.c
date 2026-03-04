#include "log_level.h"
#include "stm32f4xx_hal.h"   // or your MCU HAL header
#include <string.h>
#include <stdlib.h>

// UART handle (defined elsewhere, e.g., in main.c)
extern UART_HandleTypeDef huart2;

// Defaults
int current_log_level = LOG_LEVEL_INFO;
int log_use_color = 1;   // enabled by default

// Retarget printf to UART
int _write(int file, char *ptr, int len) {
    HAL_UART_Transmit(&huart2, (uint8_t *)ptr, len, 100);
    return len;
}

// Runtime setter
void set_log_level(int level) {
    if (level >= LOG_LEVEL_DEBUG && level <= LOG_LEVEL_NONE) {
        current_log_level = level;
    }
}

// Runtime setter from string
void set_log_level_from_string(const char* level_str) {
    if (!level_str) return;
    if (strcasecmp(level_str, "DEBUG") == 0) current_log_level = LOG_LEVEL_DEBUG;
    else if (strcasecmp(level_str, "INFO") == 0) current_log_level = LOG_LEVEL_INFO;
    else if (strcasecmp(level_str, "WARN") == 0) current_log_level = LOG_LEVEL_WARN;
    else if (strcasecmp(level_str, "ERROR") == 0) current_log_level = LOG_LEVEL_ERROR;
    else if (strcasecmp(level_str, "NONE") == 0) current_log_level = LOG_LEVEL_NONE;
}

// Enable/disable colors
void set_log_color_enabled(int enabled) {
    log_use_color = enabled ? 1 : 0;
}
