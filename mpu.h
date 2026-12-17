#ifndef MPU_H
#define MPU_H

#include "pico/stdlib.h"
#include "hardware/i2c.h"

void mpu6050_setup();
void mpu6050_read(int16_t accel[3], int16_t gyro[3]);

#endif /* MPU_H */

