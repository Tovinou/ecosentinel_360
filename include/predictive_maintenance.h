#ifndef PREDICTIVE_MAINTENANCE_H
#define PREDICTIVE_MAINTENANCE_H

#include <stdbool.h>
#include "ecosentinel.h"

#ifdef __cplusplus
extern "C" {
#endif

bool predictive_maintenance_init(void);
bool update_maintenance_data(const sensor_data_t* data);
bool get_component_health(const char* component_name, component_health_t* health);

#ifdef __cplusplus
}
#endif

#endif // PREDICTIVE_MAINTENANCE_H

