#ifndef SOUND_DETECTION_H
#define SOUND_DETECTION_H

#include <stdint.h>
#include <stdbool.h>

/* Sound Detection Configuration */
#define SOUND_SAMPLE_RATE 16000  // Hz

/* Function Prototypes */

/**
 * @brief Initialize the sound detection module
 * @return true if initialization was successful, false otherwise
 */
bool sound_detection_init(void);

/**
 * @brief Read the current sound level in decibels
 * @return Sound level in dB (0-120 range)
 */
int16_t read_sound_level(void);

/**
 * @brief Check if sound detection is active (above threshold)
 * @return true if sound level is above threshold, false otherwise
 */
bool sound_detection_active(void);

/**
 * @brief Get the last recorded sound level
 * @return Last recorded sound level in dB
 */
int16_t get_last_sound_level(void);

/**
 * @brief Set the sound alert threshold
 * @param threshold New threshold value in dB
 * @return true if threshold was set successfully, false otherwise
 */
bool set_sound_threshold(int16_t threshold);

#endif /* SOUND_DETECTION_H */