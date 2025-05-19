#ifndef DATA_LOGGER_H
#define DATA_LOGGER_H

#include <stdbool.h>
#include "ecosentinel.h"

/* Data Logger Configuration */
#define LOG_FILE_PATH "data/ecosentinel.log"
#define MAX_LOG_SIZE (1024 * 1024)  // 1MB
#define LOG_ROTATION_COUNT 5

/* Function Prototypes */

/**
 * Initialize the data logger module
 * @return true if initialization successful, false otherwise
 */
bool data_logger_init(void);

/**
 * Log sensor data to file
 * @param data Pointer to sensor data structure
 * @return true if logging successful, false otherwise
 */
bool log_sensor_data(const sensor_data_t* data);

/**
 * Clean up data logger resources
 */
void data_logger_cleanup(void);

#endif /* DATA_LOGGER_H */