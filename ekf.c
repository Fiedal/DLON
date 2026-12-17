#include <math.h>

#include "ekf.h"
#include "mpu.h"

void accel_to_rad(int16_t accel[3], float state[2]) {
  float ax = accel[0] / mpu_ACCEL_LSB_PER_G;
  float ay = accel[1] / mpu_ACCEL_LSB_PER_G;
  float az = accel[2] / mpu_ACCEL_LSB_PER_G;

  ROLL(state) = atan2f(ax, az);
  PITCH(state) = atan2f(ay, az);
}

void gyro_to_rad_per_s(int16_t gyro[3], float state[2]) {
  float gx = -gyro[1] / mpu_GYRO_LSB_PER_DPS;
  float gy = gyro[0] / mpu_GYRO_LSB_PER_DPS;

  ROLL(state)  = deg_to_rad(gx);
  PITCH(state) = deg_to_rad(gy);
}
