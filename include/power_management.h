#ifndef POWER_MANAGEMENT_H
#define POWER_MANAGEMENT_H

#include <stdbool.h>
#include <stdint.h>

/* Power Management Configuration */
#define SLEEP_MODE_LIGHT 1
#define SLEEP_MODE_DEEP 2
#define WAKEUP_INTERVAL_MS 60000  // 1 minute

/* Function Prototypes */

/**
 * Initialize the power management module
 * @return true if initialization successful, false otherwise
 */
bool power_management_init(void);

/**
 * Enter deep sleep mode to conserve power
 */
void enter_deep_sleep(void);

/**
 * Set CPU frequency to manage power consumption
 * @param freq CPU frequency in MHz
 */
void set_cpu_frequency(uint32_t freq);

/**
 * Reduce sensor sampling rate to conserve power
 */
void reduce_sampling_rate(void);

/**
 * Clean up power management resources
 */
void power_management_cleanup(void);

#endif /* POWER_MANAGEMENT_H */