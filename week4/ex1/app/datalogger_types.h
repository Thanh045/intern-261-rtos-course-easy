
#ifndef DATALOGGER_TYPES_H
#define DATALOGGER_TYPES_H

#include <stdint.h>

typedef struct {
    uint32_t timestamp;

    int16_t accel_x;
    int16_t accel_y;
    int16_t accel_z;

    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
} sensor_sample_t;

#endif /* DATALOGGER_TYPES_H */
