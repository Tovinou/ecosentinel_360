#include "mobile.h"
#include <stdio.h>

void send_mobile_notification(const char* type, float value) {
    printf("[MOBILE] Notification: %s = %.2f\n", type, value);
}

void check_mobile_connection(void) {
    // Stub: periodically check link to mobile app/backend
}

