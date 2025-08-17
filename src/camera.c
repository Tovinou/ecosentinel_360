#include "ecosentinel.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

/* Simple camera stubs */
#define CAMERA_WIDTH 320
#define CAMERA_HEIGHT 240

static bool camera_initialized = false;
static uint8_t* frame_buffer = NULL;
static size_t frame_buffer_size = 0;

bool camera_init(void) {
    printf("Initializing camera module (stub) ...\n");
    frame_buffer_size = CAMERA_WIDTH * CAMERA_HEIGHT * 3;
    frame_buffer = (uint8_t*)malloc(frame_buffer_size);
    if (!frame_buffer) {
        fprintf(stderr, "Failed to allocate frame buffer\n");
        return false;
    }
    memset(frame_buffer, 0x80, frame_buffer_size);
    camera_initialized = true;
    return true;
}

uint8_t* capture_camera_frame(void) {
    if (!camera_initialized) {
        fprintf(stderr, "Camera not initialized\n");
        return NULL;
    }
    return frame_buffer;
}

void camera_cleanup(void) {
    if (camera_initialized) {
        if (frame_buffer) {
            free(frame_buffer);
            frame_buffer = NULL;
        }
        camera_initialized = false;
    }
}
