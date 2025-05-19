#include "ecosentinel.h"
#include <Arduino.h>

#define PIR_TRIGGER_THRESHOLD 500
#define ULTRASONIC_MIN_DISTANCE 50  // cm
#define ULTRASONIC_MAX_DISTANCE 400 // cm

// Function declarations
static bool pir_sensor_init(void);
static bool ultrasonic_init(void);
static uint16_t read_pir_sensor(void);
static uint16_t read_ultrasonic_sensor(void);

bool motion_detection_init(void) {
    if (!pir_sensor_init()) {
        return false;
    }
    
    if (!ultrasonic_init()) {
        return false;
    }
    
    return true;
}

bool motion_detected(void) {
    static uint16_t distance_history[5] = {0};
    static uint8_t history_index = 0;
    
    uint16_t pir_value = read_pir_sensor();
    uint16_t distance = read_ultrasonic_sensor();
    
    // Update distance history
    distance_history[history_index] = distance;
    history_index = (history_index + 1) % 5;
    
    // Calculate average distance
    uint32_t avg_distance = 0;
    for (int i = 0; i < 5; i++) {
        avg_distance += distance_history[i];
    }
    avg_distance /= 5;
    
    // Check for motion
    if (pir_value > PIR_TRIGGER_THRESHOLD &&
        avg_distance < ULTRASONIC_MIN_DISTANCE) {
        return true;
    }
    
    return false;
}

// Implementation of helper functions
static bool pir_sensor_init(void) {
    // TODO: Implement PIR sensor initialization
    return true;
}

static bool ultrasonic_init(void) {
    // TODO: Implement ultrasonic sensor initialization
    return true;
}

static uint16_t read_pir_sensor(void) {
    // TODO: Implement PIR sensor reading
    return 0;
}

static uint16_t read_ultrasonic_sensor(void) {
    // TODO: Implement ultrasonic sensor reading
    return 0;
}