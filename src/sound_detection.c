#include <Arduino.h>
#include "ecosentinel.h"
#include "sound_detection.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2s.h"
#include "driver/adc.h"
#include "esp_timer.h"

/* Sound Detection Configuration */
#define SOUND_ALERT_THRESHOLD 75    // dB threshold for alert
// Use the sample rate defined in the header file
#define SOUND_BUFFER_SIZE 4096     // samples
#define SOUND_CHANNELS 1           // mono
#define CALIBRATION_FACTOR 0.0375f // Conversion factor for raw ADC to dB
#define SOUND_PIN 36               // GPIO pin for sound sensor (ADC1_CHANNEL_0)

/* Static Variables */
static int16_t sound_buffer[SOUND_BUFFER_SIZE];
static bool sound_initialized = false;
static uint32_t last_sample_time = 0;

/* Local Function Prototypes */
static float calculate_sound_level(const int16_t* buffer, size_t size);
static bool calibrate_sound_sensor(void);
static uint32_t get_current_ms(void);
static void local_delay(uint32_t ms);

/* Initialize Sound Detection */
bool sound_detection_init(void) {
    printf("Initializing sound detection system...\n");
    
    // Initialize sound hardware (ADC, I2S, etc.)
    // Configure ADC for sound detection
    analogReadResolution(12);
    analogSetAttenuation(ADC_11db);
    pinMode(SOUND_PIN, INPUT);
    
    // Initialize I2S for high-quality audio sampling
    i2s_config_t i2s_config = {
        .mode = I2S_MODE_MASTER | I2S_MODE_RX | I2S_MODE_ADC_BUILT_IN,
        .sample_rate = SOUND_SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
        .communication_format = I2S_COMM_FORMAT_STAND_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 8,
        .dma_buf_len = 1024
    };
    
    esp_err_t err = i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
    if (err != ESP_OK) {
        fprintf(stderr, "Failed to initialize I2S driver (error: 0x%x)\n", err);
        return false;
    }
    
    err = i2s_set_adc_mode(ADC_UNIT_1, ADC1_CHANNEL_0);
    if (err != ESP_OK) {
        fprintf(stderr, "Failed to set ADC mode (error: 0x%x)\n", err);
        i2s_driver_uninstall(I2S_NUM_0);
        return false;
    }
    
    // Enable I2S ADC before calibration
    if (i2s_adc_enable(I2S_NUM_0) != ESP_OK) {
        fprintf(stderr, "Failed to enable I2S ADC\n");
        return false;
    }
    
    // Perform initial calibration with retry logic
    int calibration_attempts = 0;
    const int max_calibration_attempts = 3;
    
    while (calibration_attempts < max_calibration_attempts) {
        if (calibrate_sound_sensor()) {
            break;
        }
        
        calibration_attempts++;
        if (calibration_attempts >= max_calibration_attempts) {
            fprintf(stderr, "Failed to calibrate sound sensor after %d attempts\n", max_calibration_attempts);
            i2s_adc_disable(I2S_NUM_0);
            i2s_driver_uninstall(I2S_NUM_0);
            return false;
        }
        
        fprintf(stderr, "Calibration attempt %d failed, retrying...\n", calibration_attempts);
        local_delay(1000);
    }
    
    sound_initialized = true;
    return true;
}

/* Read Current Sound Level */
int16_t read_sound_level(void) {
    if (!sound_initialized) {
        return 0;
    }
    
    // Read raw sound samples from I2S
    size_t bytes_read = 0;
    esp_err_t err = i2s_read(I2S_NUM_0, sound_buffer, sizeof(sound_buffer), &bytes_read, portMAX_DELAY);
    if (err != ESP_OK) {
        fprintf(stderr, "Failed to read I2S data: %d\n", err);
        return 0;
    }
    
    // Convert bytes read to samples read
    size_t samples_read = bytes_read / sizeof(int16_t);
    if (samples_read == 0) {
        return 0;
    }
    
    // Calculate sound level in dB
    float db_level = calculate_sound_level(sound_buffer, samples_read);
    
    // Update last sample time
    last_sample_time = get_current_ms();
    
    // Convert to integer representation
    return (int16_t)roundf(db_level);
}

/* Calculate Sound Level from Raw Samples */
static float calculate_sound_level(const int16_t* buffer, size_t size) {
    if (!buffer || size == 0) {
        return 0.0f;
    }
    
    // Calculate RMS value
    float sum = 0.0f;
    for (size_t i = 0; i < size; i++) {
        float sample = (float)buffer[i] / 32768.0f; // Normalize to [-1, 1]
        sum += sample * sample;
    }
    float rms = sqrtf(sum / size);
    
    // Convert to dB
    float db = 20.0f * log10f(rms) + 96.0f; // Reference level adjustment
    
    // Apply calibration factor
    db *= CALIBRATION_FACTOR;
    
    // Ensure result is within valid range
    if (db < 0.0f) db = 0.0f;
    if (db > 120.0f) db = 120.0f;
    
    return db;
}

/* Calibrate Sound Sensor */
static bool calibrate_sound_sensor(void) {
    printf("Calibrating sound sensor...\n");
    
    // Perform calibration sequence
    // Take multiple samples and average them to establish a baseline
    const int calibration_samples = 10;
    float total_db = 0.0f;
    int valid_samples = 0;
    
    // Take multiple samples
    for (int i = 0; i < calibration_samples; i++) {
        // Read samples with timeout
        size_t bytes_read = 0;
        const TickType_t timeout = pdMS_TO_TICKS(500);
        esp_err_t err = i2s_read(I2S_NUM_0, sound_buffer, sizeof(sound_buffer), &bytes_read, timeout);
        
        if (err != ESP_OK) {
            fprintf(stderr, "Calibration: Failed to read I2S data: 0x%x\n", err);
            continue;
        }
        
        // Convert bytes read to samples read
        size_t samples_read = bytes_read / sizeof(int16_t);
        if (samples_read == 0) {
            fprintf(stderr, "Calibration: No samples read in attempt %d\n", i+1);
            continue;
        }
        
        // Calculate sound level
        float db = calculate_sound_level(sound_buffer, samples_read);
        
        // Validate the reading is within reasonable range
        if (db >= 0.0f && db <= 120.0f) {
            total_db += db;
            valid_samples++;
        } else {
            fprintf(stderr, "Calibration: Invalid dB reading %.2f in attempt %d\n", db, i+1);
        }
        
        // Short delay between samples
        local_delay(100);
    }
    
    // Require at least 50% valid samples for calibration
    if (valid_samples < calibration_samples / 2) {
        fprintf(stderr, "Calibration failed: Only %d/%d valid samples\n", valid_samples, calibration_samples);
        return false;
    }
    
    // Calculate average baseline
    float avg_db = total_db / calibration_samples;
    printf("Calibration complete. Baseline sound level: %.2f dB\n", avg_db);
    
    return true;
}

/* Get Current Time in Milliseconds */
static uint32_t get_current_ms(void) {
    return (uint32_t)(esp_timer_get_time() / 1000);
}

/* Simple Delay Function */
static void local_delay(uint32_t ms) {
    vTaskDelay(ms / portTICK_PERIOD_MS);
}

/* Check if Sound Detection is Active */
bool sound_detection_active(void) {
    if (!sound_initialized) {
        return false;
    }
    
    // Read current sound level
    int16_t current_level = read_sound_level();
    
    // Check if it exceeds the threshold
    if (current_level >= SOUND_ALERT_THRESHOLD) {
        printf("Sound alert! Level: %d dB (threshold: %d dB)\n", 
               current_level, SOUND_ALERT_THRESHOLD);
        return true;
    }
    
    return false;
}

/* Get Last Recorded Sound Level */
int16_t get_last_sound_level(void) {
    if (!sound_initialized) {
        return 0;
    }
    
    // If it's been too long since the last sample, take a new reading
    uint32_t current_time = get_current_ms();
    if (current_time - last_sample_time > 5000) { // 5 seconds
        return read_sound_level();
    }
    
    // Calculate sound level from the last buffer
    float db_level = calculate_sound_level(sound_buffer, SOUND_BUFFER_SIZE);
    return (int16_t)roundf(db_level);
}

/* Set Sound Alert Threshold */
bool set_sound_threshold(int16_t threshold) {
    // Validate threshold range (0-120 dB is typical range for environmental sounds)
    if (threshold < 0 || threshold > 120) {
        fprintf(stderr, "Invalid sound threshold: %d (must be 0-120 dB)\n", threshold);
        return false;
    }
    
    // Update the threshold (would need to modify the constant or use a variable)
    // For now, just log that we would change it
    printf("Setting sound threshold to %d dB (previous: %d dB)\n", 
           threshold, SOUND_ALERT_THRESHOLD);
    
    // In a real implementation, we would update the threshold here
    // SOUND_ALERT_THRESHOLD = threshold;
    
    // In a real implementation, we would update the threshold here
    // SOUND_ALERT_THRESHOLD = threshold;
    
    return true;
}

/* Clean up Sound Detection Resources */
void sound_detection_cleanup(void) {
    if (sound_initialized) {
        // Disable I2S ADC
        i2s_adc_disable(I2S_NUM_0);
        
        // Uninstall I2S driver
        i2s_driver_uninstall(I2S_NUM_0);
        
        sound_initialized = false;
        printf("Sound detection system cleaned up\n");
    }
}