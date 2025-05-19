#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <stdbool.h>

/* WiFi Status */
typedef enum {
    WIFI_STATUS_DISCONNECTED,
    WIFI_STATUS_CONNECTING,
    WIFI_STATUS_CONNECTED,
    WIFI_STATUS_ERROR
} wifi_status_t;

/* Function Prototypes */

/**
 * Initialize the WiFi module
 * @return true if initialization successful, false otherwise
 */
bool wifi_init(void);

/**
 * Connect to a WiFi network
 * @param ssid Network SSID
 * @param password Network password
 * @return true if connection successful, false otherwise
 */
bool wifi_connect(const char* ssid, const char* password);

/**
 * Disconnect from current WiFi network
 */
void wifi_disconnect(void);

/**
 * Get current WiFi connection status
 * @return Current WiFi status
 */
wifi_status_t wifi_get_status(void);

/**
 * Update WiFi connection state
 * @return true if connected, false otherwise
 */
bool wifi_update(void);

#endif /* WIFI_MANAGER_H */