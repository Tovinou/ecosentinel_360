#ifndef DEVICE_SYNC_H
#define DEVICE_SYNC_H

#include "ecosentinel.h"
#include <stdbool.h>
#include <stdint.h>
#include <time.h>

/* Device States */
#ifndef SYSTEM_ACTIVE
#define SYSTEM_ACTIVE 0
#endif

#ifndef SYSTEM_STANDBY
#define SYSTEM_STANDBY 1
#endif

#ifndef SYSTEM_ERROR
#define SYSTEM_ERROR 2
#endif

/* Device Status Structure */
typedef struct {
    char device_id[MAX_SENSOR_NAME_LEN];
    float latitude;
    float longitude;
    int state;  // Using int instead of enum to match the defined constants
    time_t last_sync;
    bool is_primary;
    uint8_t beacon_rssi;
} device_status_t;

/* Conflict Record Structure */
typedef struct {
    char device_id[MAX_SENSOR_NAME_LEN];
    time_t timestamp;
    sensor_data_t local_data;
    sensor_data_t remote_data;
    bool resolved;
};  // Added missing semicolon here

/* Function declarations */
bool device_sync_init(void);
bool update_device_sync(void);
bool sync_device_data(const sensor_data_t* local_data);
bool update_device_location(float latitude, float longitude);
void device_sync_wait(void);
void device_sync_signal(void);

#endif // DEVICE_SYNC_H