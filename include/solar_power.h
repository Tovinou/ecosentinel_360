#ifndef SOLAR_POWER_H
#define SOLAR_POWER_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

bool solar_power_init(void);
float get_solar_voltage(void);
float get_charging_current(void);
void update_solar_charging(void);

#ifdef __cplusplus
}
#endif

#endif // SOLAR_POWER_H

