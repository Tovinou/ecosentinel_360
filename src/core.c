#include "ecosentinel.h"
#include <stdio.h>
#include "esp_timer.h"

// Provide project-wide basic init/cleanup and helpers

bool ecosentinel_init(void) {
    // Placeholder for system-wide initialization
    return true;
}

void ecosentinel_cleanup(void) {
    // Placeholder for system-wide cleanup
}

void sync_to_cloud(void) {
    // Placeholder: trigger background cloud sync tasks
}

// Public millisecond timer helper
uint32_t get_current_ms(void) {
    // esp_timer_get_time returns microseconds
    return (uint32_t)(esp_timer_get_time() / 1000);
}

