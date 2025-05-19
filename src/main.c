#include "ecosentinel.h"
#include "wifi_manager.h"
#include "sound_detection.h"
#include "camera.h"
#include "power_management.h"
#include "data_logger.h"
#include "device_sync.h"
#include "sensors.h"
#include "predictive_maintenance.h"
#include "solar_power.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "esp_sleep.h"
#include "nvs_flash.h"

static const char *TAG = "EcoSentinel";

/* Function declarations from core modules */
bool ecosentinel_init(void);
void ecosentinel_cleanup(void);
bool initialize_ai_models(void);
bool mqtt_publish_data(const sensor_data_t* data);
void send_mobile_notification(const char* type, float value);
void set_cpu_frequency(cpu_freq_t freq);
void reduce_sampling_rate(void);
bool sound_detection_active(void);
void check_mobile_connection(void);

/* Global Variables */
static volatile bool g_running = true;
static sensor_data_t g_sensor_data = {0};
static system_state_t g_system_state = SYSTEM_IDLE;
static component_health_t g_component_health = {0};
static float g_current_latitude = 0.0f;
static float g_current_longitude = 0.0f;
static char g_device_id[MAX_DEVICE_ID_LEN] = "ECO_SENTINEL_001";

/* Get current time in milliseconds */
static uint32_t get_current_ms(void) {
    return esp_timer_get_time() / 1000;
}

/* Main System Loop */
void system_loop(void *pvParameters) {
    while (g_running) {
        // Update WiFi connection
        wifi_update();
        
        // Update device synchronization
        update_device_sync();
        sync_device_data(&g_sensor_data);
        
        // Update solar power management
        update_solar_charging();
        
        // Check motion and sound sensors
        if (motion_detected() || sound_detection_active()) {
            g_system_state = SYSTEM_ACTIVE;
            
            // Enhanced sound detection handling
            if (sound_detection_active()) {
                ESP_LOGI(TAG, "Sound detected: %.1fdB", g_sensor_data.sound_level);
                send_mobile_notification("SoundAlert", g_sensor_data.sound_level);
            }
            
            // Read all sensor data
            if (read_all_sensors(&g_sensor_data)) {
                // Process camera frame if motion detected
                if (process_camera_frame() && detect_objects()) {
                    g_system_state = SYSTEM_ALERT;
                    
                    // Update geofencing and location
                    update_device_location(g_current_latitude, g_current_longitude);
                    send_mobile_notification("MotionAlert", g_sensor_data.motion_level);
                    
                    // Log and publish data
                    log_sensor_data(&g_sensor_data);
                    mqtt_publish_data(&g_sensor_data);
                }
                
                // Update predictive maintenance data
                update_maintenance_data(&g_sensor_data);
                if (get_component_health("main_sensor", &g_component_health)) {
                    if (g_component_health.maintenance_required) {
                        ESP_LOGI(TAG, "Maintenance required for %s (Health: %.1f%%)",
                               g_component_health.component_name,
                               g_component_health.health_score * 100);
                        mqtt_publish_data(&g_sensor_data);
                    }
                }
            }
            
            // Check environmental thresholds
            if (g_sensor_data.temperature > TEMP_HIGH_THRESHOLD) {
                ESP_LOGW(TAG, "High temperature alert: %.1f°C", g_sensor_data.temperature);
                mqtt_publish_data(&g_sensor_data);
            }
        } else {
            g_system_state = SYSTEM_IDLE;
            
            // Check battery status
            float battery_voltage = get_battery_voltage();
            float solar_voltage = get_solar_voltage();
            
            // Check if we should enter deep sleep
            if (battery_voltage < BATTERY_LOW_THRESHOLD && solar_voltage < 1.0f) {
                ESP_LOGI(TAG, "Low battery (%.2fV), entering deep sleep", battery_voltage);
                esp_deep_sleep_start();
            } else if (battery_voltage < BATTERY_LOW_THRESHOLD * 1.2) {
                // Reduce power consumption
                set_cpu_frequency(CPU_FREQ_LOW);
                reduce_sampling_rate();
            } else {
                // Normal operation
                set_cpu_frequency(CPU_FREQ_HIGH);
            }
        }
        
        // Periodic cloud sync
        sync_to_cloud();
        
        // Mobile app heartbeat check
        check_mobile_connection();
        
        // Small delay to prevent CPU hogging
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    
    vTaskDelete(NULL);
}

void app_main(void) {
    ESP_LOGI(TAG, "Initializing EcoSentinel 360...");
    
    // Initialize NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    
    // Initialize system components
    if (!ecosentinel_init()) {
        ESP_LOGE(TAG, "Failed to initialize system");
        return;
    }
    
    // Initialize WiFi
    if (!wifi_init()) {
        ESP_LOGE(TAG, "Failed to initialize WiFi");
        ecosentinel_cleanup();
        return;
    }
    
    // Connect to WiFi network
    if (!wifi_connect("EcoSentinel_Network", "password")) {
        ESP_LOGW(TAG, "Failed to connect to WiFi network");
        // Continue anyway, will retry later
    }
    
    // Initialize device synchronization
    if (!device_sync_init(g_device_id)) {
        ESP_LOGE(TAG, "Failed to initialize device sync");
        ecosentinel_cleanup();
        return;
    }
    
    // Initialize predictive maintenance
    if (!predictive_maintenance_init()) {
        ESP_LOGE(TAG, "Failed to initialize predictive maintenance");
        ecosentinel_cleanup();
        return;
    }
    
    // Initialize sensors
    if (!sensor_init_all()) {
        ESP_LOGE(TAG, "Failed to initialize sensors");
        ecosentinel_cleanup();
        return;
    }
    
    // Initialize data logger
    if (!data_logger_init()) {
        ESP_LOGE(TAG, "Failed to initialize data logger");
        ecosentinel_cleanup();
        return;
    }
    
    // Initialize sound detection
    if (!sound_detection_init()) {
        ESP_LOGE(TAG, "Failed to initialize sound detection");
        ecosentinel_cleanup();
        return;
    }
    
    // Initialize power management
    if (!power_management_init()) {
        ESP_LOGE(TAG, "Failed to initialize power management");
        ecosentinel_cleanup();
        return;
    }
    
    // Initialize solar power
    if (!solar_power_init()) {
        ESP_LOGW(TAG, "Failed to initialize solar power");
        // Continue anyway, may be running on battery only
    }
    
    // Initialize camera
    if (!camera_init()) {
        ESP_LOGE(TAG, "Failed to initialize camera");
        ecosentinel_cleanup();
        return;
    }
    
    // Initialize AI models
    if (!initialize_ai_models()) {
        ESP_LOGE(TAG, "Failed to initialize AI models");
        ecosentinel_cleanup();
        return;
    }
    
    // Connect to MQTT broker
    if (!mqtt_connect("localhost", 1883)) {
        ESP_LOGE(TAG, "Failed to connect to MQTT broker");
        ecosentinel_cleanup();
        return;
    }
    
    ESP_LOGI(TAG, "System initialized successfully");
    
    // Create main system task
    xTaskCreate(system_loop, "system_loop", 8192, NULL, 5, NULL);
}