#include "ecosentinel.h"
#include <stdio.h>
#include <string.h>
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

/* WiFi Configuration */
#define MAX_SSID_LENGTH 32
#define MAX_PASSWORD_LENGTH 64
#define MAX_RETRY_ATTEMPTS 5
#define RETRY_DELAY_MS 5000
#define CONNECTION_TIMEOUT_MS 30000

/* WiFi Status */
typedef enum {
    WIFI_STATUS_DISCONNECTED,
    WIFI_STATUS_CONNECTING,
    WIFI_STATUS_CONNECTED,
    WIFI_STATUS_ERROR
} wifi_status_t;

/* Static Variables */
static wifi_status_t current_status = WIFI_STATUS_DISCONNECTED;
static char current_ssid[MAX_SSID_LENGTH] = "";
static char current_password[MAX_PASSWORD_LENGTH] = "";
static uint32_t last_connection_attempt = 0;
static uint8_t connection_retry_count = 0;
static bool wifi_initialized = false;
static EventGroupHandle_t wifi_event_group;
#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT      BIT1

/* Local Function Prototypes */
static void wifi_event_handler(void* arg, esp_event_base_t event_base,
                             int32_t event_id, void* event_data);
static uint32_t get_current_ms(void);

/* Initialize WiFi Module */
bool wifi_init(void) {
    if (wifi_initialized) {
        return true;
    }
    
    // Initialize TCP/IP adapter
    ESP_ERROR_CHECK(esp_netif_init());
    
    // Create default event loop
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    
    // Create default WiFi station
    esp_netif_create_default_wifi_sta();
    
    // Initialize WiFi
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    
    // Create event group
    wifi_event_group = xEventGroupCreate();
    
    // Register event handler
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, 
                                             &wifi_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP,
                                             &wifi_event_handler, NULL));
    
    // Set WiFi mode
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    
    wifi_initialized = true;
    return true;
}

/* Connect to WiFi Network */
bool wifi_connect(void) {
    if (!wifi_initialized || current_ssid[0] == '\0') {
        return false;
    }
    
    uint32_t current_time = get_current_ms();
    if (current_time - last_connection_attempt < RETRY_DELAY_MS) {
        return false;
    }
    
    last_connection_attempt = current_time;
    current_status = WIFI_STATUS_CONNECTING;
    
    // Configure WiFi
    wifi_config_t wifi_config = {0};
    strncpy((char*)wifi_config.sta.ssid, current_ssid, sizeof(wifi_config.sta.ssid));
    strncpy((char*)wifi_config.sta.password, current_password, sizeof(wifi_config.sta.password));
    
    // Start WiFi connection
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_ERROR_CHECK(esp_wifi_connect());
    
    // Wait for connection with timeout
    EventBits_t bits = xEventGroupWaitBits(wifi_event_group,
                                          WIFI_CONNECTED_BIT | WIFI_FAIL_BIT,
                                          pdFALSE,
                                          pdFALSE,
                                          CONNECTION_TIMEOUT_MS / portTICK_PERIOD_MS);
    
    if (bits & WIFI_CONNECTED_BIT) {
        current_status = WIFI_STATUS_CONNECTED;
        connection_retry_count = 0;
        ESP_LOGI("WIFI", "Connected to WiFi network: %s", current_ssid);
        return true;
    } else if (bits & WIFI_FAIL_BIT) {
        current_status = WIFI_STATUS_ERROR;
        ESP_LOGE("WIFI", "Failed to connect to WiFi network");
        return false;
    }
    
    return false;
}

/* Disconnect from WiFi Network */
void wifi_disconnect(void) {
    if (current_status == WIFI_STATUS_CONNECTED) {
        ESP_ERROR_CHECK(esp_wifi_disconnect());
        ESP_ERROR_CHECK(esp_wifi_stop());
        current_status = WIFI_STATUS_DISCONNECTED;
        current_ssid[0] = '\0';
        current_password[0] = '\0';
        ESP_LOGI("WIFI", "Disconnected from WiFi network");
    }
}

/* Get Current WiFi Status */
wifi_status_t wifi_get_status(void) {
    return current_status;
}

/* Update WiFi Connection */
bool wifi_update(void) {
    if (!wifi_initialized) {
        return false;
    }
    
    // Check if reconnection is needed
    if (current_status == WIFI_STATUS_DISCONNECTED && 
        current_ssid[0] != '\0') {
        uint32_t current_time = get_current_ms();
        
        // Attempt reconnection after delay
        if (current_time - last_connection_attempt >= RETRY_DELAY_MS) {
            ESP_LOGI("WIFI", "Attempting to reconnect to WiFi...");
            wifi_connect();
        }
    }
    
    return (current_status == WIFI_STATUS_CONNECTED);
}

/* WiFi Event Handler */
static void wifi_event_handler(void* arg, esp_event_base_t event_base,
                             int32_t event_id, void* event_data) {
    if (event_base == WIFI_EVENT) {
        switch (event_id) {
            case WIFI_EVENT_STA_START:
                ESP_LOGI("WIFI", "WiFi station started");
                break;
            case WIFI_EVENT_STA_STOP:
                ESP_LOGI("WIFI", "WiFi station stopped");
                break;
            case WIFI_EVENT_STA_CONNECTED:
                ESP_LOGI("WIFI", "Connected to WiFi network");
                break;
            case WIFI_EVENT_STA_DISCONNECTED:
                ESP_LOGI("WIFI", "Disconnected from WiFi network");
                xEventGroupClearBits(wifi_event_group, WIFI_CONNECTED_BIT);
                xEventGroupSetBits(wifi_event_group, WIFI_FAIL_BIT);
                current_status = WIFI_STATUS_DISCONNECTED;
                break;
        }
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGI("WIFI", "Got IP: " IPSTR, IP2STR(&event->ip_info.ip));
        xEventGroupSetBits(wifi_event_group, WIFI_CONNECTED_BIT);
        xEventGroupClearBits(wifi_event_group, WIFI_FAIL_BIT);
        current_status = WIFI_STATUS_CONNECTED;
    }
}

/* Get Current Time in Milliseconds */
static uint32_t get_current_ms(void) {
    return (uint32_t)(esp_timer_get_time() / 1000);
}

/* Set WiFi credentials */
bool wifi_set_credentials(const char* ssid, const char* password) {
    if (!ssid || !password) {
        return false;
    }
    
    strncpy(current_ssid, ssid, MAX_SSID_LENGTH - 1);
    current_ssid[MAX_SSID_LENGTH - 1] = '\0';
    
    strncpy(current_password, password, MAX_PASSWORD_LENGTH - 1);
    current_password[MAX_PASSWORD_LENGTH - 1] = '\0';
    
    return true;
}

/* Get WiFi connection status */
bool wifi_is_connected(void) {
    return current_status == WIFI_STATUS_CONNECTED;
}

/* Get WiFi signal strength */
int8_t wifi_get_signal_strength(void) {
    wifi_ap_record_t ap_info;
    if (esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK) {
        return ap_info.rssi;
    }
    return 0;
}