#ifndef CAMERA_H
#define CAMERA_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Camera Configuration */
#define CAMERA_RESOLUTION_WIDTH 640
#define CAMERA_RESOLUTION_HEIGHT 480
#define CAMERA_FPS 15

/* Function Prototypes */

/**
 * Initialize the camera module
 * @return true if initialization successful, false otherwise
 */
bool camera_init(void);

/**
 * Capture a frame from the camera
 * @return pointer to frame buffer if captured successfully, NULL otherwise
 */
uint8_t* capture_camera_frame(void);

/**
 * Clean up camera resources
 */
void camera_cleanup(void);

#endif /* CAMERA_H */
