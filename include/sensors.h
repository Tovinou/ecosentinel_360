#ifndef SENSORS_H
#define SENSORS_H

#include <stdbool.h>
#include "ecosentinel.h"

#ifdef __cplusplus
extern "C" {
#endif

bool sensor_init_all(void);
bool read_all_sensors(sensor_data_t* data);
bool motion_detected(void);

#ifdef __cplusplus
}
#endif

#endif // SENSORS_H

