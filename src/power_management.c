#include "ecosentinel.h"
#include "power_management.h"
#include <Arduino.h>
#include "driver/adc.h"
#include "esp_sleep.h"
#include "driver/gpio.h"

/* Power management settings */
#define ADC_BATTERY_CHANNEL ADC1_CHANNEL_0
#define BATTERY_VOLTAGE_DIVIDER 2.0f
#define DEEP_SLEEP_WAKEUP_PIN 0
#define POWER_CHECK_INTERVAL_MS 1000
#define BATTERY_FULL_THRESHOLD 4.1f  // Volts
#define BATTERY_CRITICAL_THRESHOLD 3.0f  // Volts

/* Static variables */
static bool power_initialized = false;
static float last_battery_voltage = 0.0f;
static uint32_t last_voltage_check = 0;

/* Local function prototypes */
static bool init_adc(void);

/* Initialize power management */
bool power_management_init(void) {
    if (power_initialized) {
        return true;
    }

    // Initialize ADC
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(ADC_BATTERY_CHANNEL, ADC_ATTEN_DB_12);

    // Initialize wake-up pin
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << DEEP_SLEEP_WAKEUP_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);

    power_initialized = true;
    return true;
}

/* Get current battery voltage */
float get_battery_voltage(void) {
    if (!power_initialized) {
        return 0.0f;
    }

    uint32_t adc_value = adc1_get_raw(ADC_BATTERY_CHANNEL);
    float voltage = (adc_value * 3.3f) / 4095.0f;
    return voltage * BATTERY_VOLTAGE_DIVIDER;
}

/* Enter deep sleep mode */
void enter_deep_sleep(void) {
    // Configure wake-up sources
    esp_sleep_enable_ext0_wakeup(DEEP_SLEEP_WAKEUP_PIN, 0);

    // Enter deep sleep
    esp_deep_sleep_start();
}

/* Set CPU frequency preset */
void set_cpu_frequency(cpu_freq_t freq) {
    // Note: On ESP32 Arduino, dynamic freq scaling is limited; this is a stub.
    (void)freq;
}

/* Reduce sampling rate to save power */
void reduce_sampling_rate(void) {
    // Stub: Implement logic to reduce sensor sampling rates if needed.
}

/* Wake up from deep sleep */
void wake_up(void) {
    // Nothing to do here as ESP32 automatically wakes up
}

/* Check and manage power status */
bool check_power_status(void) {
    float voltage = get_battery_voltage();
    return voltage >= BATTERY_LOW_THRESHOLD;
}

/* Manage power state based on current conditions */
void manage_power_state(void) {
    float voltage = get_battery_voltage();

    if (voltage <= BATTERY_CRITICAL_THRESHOLD) {
        enter_deep_sleep();
    }
}

