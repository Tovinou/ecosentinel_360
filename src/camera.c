#include "ecosentinel.h"
#include <stdio.h>
#include <string.h>

/* OV2640 Camera settings */
#define CAMERA_WIDTH 320
#define CAMERA_HEIGHT 240
#define CAMERA_FPS 30
#define JPEG_QUALITY 10  // Lower value means higher compression
#define RTSP_PORT 8554

/* Static variables */
static bool camera_initialized = false;
static uint8_t* frame_buffer = NULL;
static size_t frame_buffer_size = 0;

/* Local function prototypes */
static bool init_ov2640(void);
static bool start_rtsp_server(void);
static bool compress_frame_jpeg(const uint8_t* raw_frame, size_t raw_size,
                              uint8_t** jpeg_frame, size_t* jpeg_size);

/* Initialize camera module */
bool camera_init(void) {
    printf("Initializing camera module...\n");
    
    // Initialize OV2640 camera
    if (!init_ov2640()) {
        fprintf(stderr, "Failed to initialize OV2640 camera\n");
        return false;
    }
    
    // Allocate frame buffer
    frame_buffer_size = CAMERA_WIDTH * CAMERA_HEIGHT * 3;  // RGB888 format
    frame_buffer = (uint8_t*)malloc(frame_buffer_size);
    if (!frame_buffer) {
        fprintf(stderr, "Failed to allocate frame buffer\n");
        return false;
    }
    
    // Start RTSP server
    if (!start_rtsp_server()) {
        fprintf(stderr, "Failed to start RTSP server\n");
        free(frame_buffer);
        return false;
    }
    
    camera_initialized = true;
    return true;
}

/* Capture a single frame */
uint8_t* capture_camera_frame(void) {
    if (!camera_initialized) {
        fprintf(stderr, "Camera not initialized\n");
        return NULL;
    }
    
    // Capture raw frame from OV2640
    if (!ov2640_capture_frame(frame_buffer, frame_buffer_size)) {
        fprintf(stderr, "Failed to capture frame from camera\n");
        return NULL;
    }
    
    return frame_buffer;
}

/* Initialize OV2640 camera sensor */
static bool init_ov2640(void) {
    // Configure I2C for camera control
    if (!i2c_init()) {
        return false;
    }
    
    // Reset camera
    if (!ov2640_reset()) {
        return false;
    }
    
    // Configure camera settings
    if (!ov2640_set_format(CAMERA_WIDTH, CAMERA_HEIGHT)) {
        return false;
    }
    
    if (!ov2640_set_framerate(CAMERA_FPS)) {
        return false;
    }
    
    return true;
}

/* Start RTSP streaming server */
static bool start_rtsp_server(void) {
    // Initialize RTSP server
    if (!rtsp_server_init(RTSP_PORT)) {
        return false;
    }
    
    // Start server thread
    if (!rtsp_server_start()) {
        return false;
    }
    
    printf("RTSP server started on port %d\n", RTSP_PORT);
    return true;
}

/* Compress raw frame to JPEG */
static bool compress_frame_jpeg(const uint8_t* raw_frame, size_t raw_size,
                              uint8_t** jpeg_frame, size_t* jpeg_size) {
    // Initialize JPEG compression
    if (!jpeg_init()) {
        return false;
    }
    
    // Set compression quality
    if (!jpeg_set_quality(JPEG_QUALITY)) {
        return false;
    }
    
    // Compress frame
    if (!jpeg_compress(raw_frame, raw_size, jpeg_frame, jpeg_size)) {
        return false;
    }
    
    return true;
}

/* Cleanup camera resources */
void camera_cleanup(void) {
    if (camera_initialized) {
        // Stop RTSP server
        rtsp_server_stop();
        rtsp_server_cleanup();
        
        // Free frame buffer
        if (frame_buffer) {
            free(frame_buffer);
            frame_buffer = NULL;
        }
        
        // Cleanup camera
        ov2640_cleanup();
        i2c_cleanup();
        
        camera_initialized = false;
    }
}