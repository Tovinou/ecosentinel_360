#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <stdbool.h>
#include <stdint.h>

/* WiFi Status */
typedef enum {
    WIFI_STATUS_DISCONNECTED,
    WIFI_STATUS_CONNECTING,
    WIFI_STATUS_CONNECTED,
    WIFI_STATUS_ERROR
} wifi_status_t;

/* Function Prototypes */

bool wifi_init(void);
bool wifi_connect(const char* ssid, const char* password);
void wifi_disconnect(void);
wifi_status_t wifi_get_status(void);
bool wifi_update(void);

/* Additional helpers */
bool wifi_set_credentials(const char* ssid, const char* password);
bool wifi_is_connected(void);
int8_t wifi_get_signal_strength(void);

#endif /* WIFI_MANAGER_H */
