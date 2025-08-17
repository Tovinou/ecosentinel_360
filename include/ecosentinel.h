#ifndef ECOSENTINEL_H
#define ECOSENTINEL_H

#include <stdbool.h>
#include <stdint.h>
#include <time.h>

#ifdef __cplusplus
#include <Arduino.h>
extern "C" {
#endif

/* Global configuration */
#define SENSOR_READ_INTERVAL         1000    // milliseconds
#define DEEP_SLEEP_TIMEOUT           300000  // 5 minutes
#define BATTERY_LOW_THRESHOLD        3.3f    // volts
#define BATTERY_CRITICAL_THRESHOLD   3.0f    // volts
#define MAX_SENSOR_NAME_LEN          32      // Maximum length for sensor/device names
#define MAX_DEVICE_ID_LEN            32

/* Environmental thresholds */
#define TEMP_HIGH_THRESHOLD          30.0f
#define HUMIDITY_HIGH_THRESHOLD      80.0f

/* System state enum used across modules */
typedef enum {
    SYSTEM_IDLE = 0,
    SYSTEM_ACTIVE = 1,
    SYSTEM_ALERT = 2,
    SYSTEM_ERROR = 3
} system_state_t;

/* Sensor data structure */
typedef struct {
    float temperature;
    float humidity;
    uint16_t motion_level;
    float distance_cm;
    float battery_voltage;
    uint16_t sound_level;
    uint16_t light_level;
    time_t timestamp;
} sensor_data_t;

/* Component health structure */
typedef struct {
    char component_name[32];
    float health_score;
    float failure_probability;
    bool maintenance_required;
    time_t estimated_maintenance_time;
} component_health_t;

/* Lightweight system info struct */
typedef struct {
    bool is_charging;
    bool is_deep_sleep;
    bool is_connected;
    uint32_t last_sync_time;
    uint32_t uptime;
} system_info_t;

/* Common helpers */
uint32_t get_current_ms(void);
void sync_to_cloud(void);

/* Power management functions */
float get_battery_voltage(void);
float get_solar_voltage(void);
float get_charging_current(void);

/* Component health functions */
bool get_component_health(const char* component_name, component_health_t* health);

#ifdef __cplusplus
}
#endif

#endif // ECOSENTINEL_H
