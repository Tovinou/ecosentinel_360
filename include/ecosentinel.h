#ifndef ECOSENTINEL_H
#define ECOSENTINEL_H

#include <stdbool.h>
#include <stdint.h>
#include <time.h>

#ifdef __cplusplus
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
extern "C" {
#endif

/* System configuration */
#define SENSOR_READ_INTERVAL         1000    // milliseconds
#define DEEP_SLEEP_TIMEOUT           300000  // 5 minutes
#define BATTERY_LOW_THRESHOLD        3.3     // volts
#define BATTERY_CRITICAL_THRESHOLD   3.0     // volts
#define MAX_SENSOR_NAME_LEN          32      // Maximum length for sensor/device names

/* Device States */
typedef enum {
    SYSTEM_ACTIVE,
    SYSTEM_STANDBY,
    SYSTEM_ERROR
} device_state_t;

/* Sensor data structure */
typedef struct {
    float temperature;
    float humidity;
    uint16_t motion_level;
    float distance_cm;
    float battery_voltage;
    uint16_t sound_level;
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

/* System state structure */
typedef struct {
    bool is_charging;
    bool is_deep_sleep;
    bool is_connected;
    uint32_t last_sync_time;
    uint32_t uptime;
} system_state_t;

/* Power management functions */
bool power_management_init(void);
float get_battery_voltage(void);
void enter_deep_sleep(void);
void wake_up(void);
bool check_power_status(void);
void manage_power_state(void);

/* Solar power functions */
bool solar_power_init(void);
float get_solar_voltage(void);
float get_charging_current(void);
void update_solar_charging(void);

/* Sensor functions */
bool sensor_init_all(void);
bool read_all_sensors(sensor_data_t* data);
bool motion_detected(void);
bool sound_detected(void);

/* Predictive maintenance functions */
bool predictive_maintenance_init(void);
bool update_maintenance_data(const sensor_data_t* data);
bool get_component_health(const char* component_name, component_health_t* health);

/* Device synchronization functions */
bool device_sync_init(void);
bool update_device_sync(void);
bool sync_device_data(const sensor_data_t* local_data);
bool update_device_location(float latitude, float longitude);
void device_sync_wait(void);
void device_sync_signal(void);
bool init_ble_beacon(void);
bool scan_nearby_devices(void);
bool elect_primary_device(void);
bool get_remote_device_data(const char* device_id, sensor_data_t* data);
bool resolve_data_conflict(const char* device_id, const sensor_data_t* local, const sensor_data_t* remote);
bool update_geofence(float lat, float lon);
bool send_location_update(const char* device_id, float latitude, float longitude);
uint32_t get_current_ms(void);

/* Network functions */
bool wifi_connect(void);
bool mqtt_connect(void);
bool send_data_to_cloud(const sensor_data_t* data);
bool receive_commands_from_cloud(void);

/* System functions */
void system_init(void);
void system_update(void);
void system_shutdown(void);
const system_state_t* get_system_state(void);

#ifdef __cplusplus
}
#endif

#endif // ECOSENTINEL_H
