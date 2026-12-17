#ifndef MPU_H
#define MPU_H

#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/gpio.h"

#define mpu_INT_PIN 15

#define mpu_i2c_addr 0x68
#define mpu_timeout_us 500

#define mpu_PWR_MGMT_1 0x6B
#define mpu_PWR_MGMT_2 0x6C
#define mpu_SMPLRT_DIV 0x19
#define mpu_CONFIG 0x1A
#define mpu_GYRO_CONFIG 0x1B
#define mpu_ACCEL_CONFIG 0x1C
#define mpu_INT_PIN_CFG 0x37
#define mpu_INT_ENABLE 0x38

#define mpu_ACCEL_LSB_PER_G 16384.0f
#define mpu_GYRO_LSB_PER_DPS 32.8f

extern volatile int64_t sample_us;
extern volatile bool sample_ready;

void mpu6050_init();
void mpu6050_reset();
bool mpu6050_read(int16_t accel[3], int16_t gyro[3]);

#endif /* MPU_H */

