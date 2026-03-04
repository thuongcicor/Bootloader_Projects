#include "log_level.h"

int main(void) {
    HAL_Init();
    // UART init code here...

    // Disable colors if your terminal doesn’t support ANSI
    set_log_color_enabled(0);

    INFO_LOG("System booting...");
    DEBUG_LOG("Debugging value=%d", 42);

    set_log_level(LOG_LEVEL_WARN);

    WARN_LOG("Low memory warning");
    ERROR_LOG("File not found: %s", "config.txt");

    while (1) {
        // main loop
    }
}