#ifndef POWER_MANAGEMENT_H
#define POWER_MANAGEMENT_H

#include <stdbool.h>
#include <stdint.h>

/* Power Management Configuration */
#define SLEEP_MODE_LIGHT 1
#define SLEEP_MODE_DEEP 2
#define WAKEUP_INTERVAL_MS 60000  // 1 minute

/* CPU frequency presets */
typedef enum {
    CPU_FREQ_LOW = 0,
    CPU_FREQ_HIGH = 1
} cpu_freq_t;

/* Function Prototypes */

bool power_management_init(void);
float get_battery_voltage(void);
void enter_deep_sleep(void);
void set_cpu_frequency(cpu_freq_t freq);
void reduce_sampling_rate(void);
void power_management_cleanup(void);

#endif /* POWER_MANAGEMENT_H */
