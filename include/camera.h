#ifndef CAMERA_H
#define CAMERA_H

#include <stdbool.h>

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
 * @return true if frame captured successfully, false otherwise
 */
bool camera_capture_frame(void);

/**
 * Clean up camera resources
 */
void camera_cleanup(void);

#endif /* CAMERA_H */