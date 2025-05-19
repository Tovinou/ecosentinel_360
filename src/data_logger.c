#include "ecosentinel.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

/* Local definitions */
#define LOG_DIRECTORY "logs"
#define MAX_FILENAME_LEN 128
#define MAX_LINE_LEN 256
#define SYNC_INTERVAL_MS 300000  // Sync every 5 minutes

/* Static variables */
static FILE* log_file = NULL;
static char current_log_file[MAX_FILENAME_LEN];
static uint32_t last_sync_time = 0;

/* Local function prototypes */
static bool create_log_directory(void);
static bool rotate_log_file(void);
static bool upload_to_cloud(const char* filename);
static uint32_t get_current_ms(void);

/* Initialize data logger */
bool data_logger_init(void) {
    // Create log directory if it doesn't exist
    if (!create_log_directory()) {
        fprintf(stderr, "Failed to create log directory\n");
        return false;
    }
    
    // Create initial log file
    if (!rotate_log_file()) {
        fprintf(stderr, "Failed to create log file\n");
        return false;
    }
    
    return true;
}

/* Log sensor data */
bool log_sensor_data(const sensor_data_t* data) {
    if (!log_file) {
        fprintf(stderr, "Log file not initialized\n");
        return false;
    }
    
    // Format timestamp
    char timestamp[32];
    struct tm* timeinfo = localtime(&data->timestamp);
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    // Write data to log file
    fprintf(log_file, "%s,%.2f,%.2f,%.2f,%u,%u,%d\n",
            timestamp,
            data->temperature,
            data->humidity,
            data->battery_voltage,
            data->motion_level,
            data->distance_cm,
            data->sound_level);
    
    // Flush to ensure data is written
    fflush(log_file);
    
    return true;
}

/* Sync data to cloud */
bool sync_to_cloud(void) {
    uint32_t current_time = get_current_ms();
    
    // Check if it's time to sync
    if (current_time - last_sync_time >= SYNC_INTERVAL_MS) {
        // Close current log file
        if (log_file) {
            fclose(log_file);
            log_file = NULL;
        }
        
        // Upload current log file
        if (!upload_to_cloud(current_log_file)) {
            fprintf(stderr, "Failed to upload log file\n");
            return false;
        }
        
        // Create new log file
        if (!rotate_log_file()) {
            fprintf(stderr, "Failed to rotate log file\n");
            return false;
        }
        
        last_sync_time = current_time;
    }
    
    return true;
}

/* Create log directory */
static bool create_log_directory(void) {
    struct stat st = {0};
    
    if (stat(LOG_DIRECTORY, &st) == -1) {
        #ifdef _WIN32
        return mkdir(LOG_DIRECTORY) == 0;
        #else
        return mkdir(LOG_DIRECTORY, 0755) == 0;
        #endif
    }
    
    return true;
}

/* Rotate log file */
static bool rotate_log_file(void) {
    time_t now = time(NULL);
    struct tm* timeinfo = localtime(&now);
    
    // Generate new filename with timestamp
    snprintf(current_log_file, MAX_FILENAME_LEN,
             "%s/log_%04d%02d%02d_%02d%02d%02d.csv",
             LOG_DIRECTORY,
             timeinfo->tm_year + 1900,
             timeinfo->tm_mon + 1,
             timeinfo->tm_mday,
             timeinfo->tm_hour,
             timeinfo->tm_min,
             timeinfo->tm_sec);
    
    // Open new log file
    log_file = fopen(current_log_file, "w");
    if (!log_file) {
        return false;
    }
    
    // Write CSV header
    fprintf(log_file, "timestamp,temperature,humidity,battery_voltage,motion_level,distance_cm,sound_level\n");
    
    return true;
}

/* Upload log file to cloud storage */
static bool upload_to_cloud(const char* filename) {
    // TODO: Implement cloud upload logic (AWS S3, Google Drive, etc.)
    printf("Uploading %s to cloud storage...\n", filename);
    return true;
}

/* Get current time in milliseconds */
static uint32_t get_current_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}