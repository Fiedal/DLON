#include <stdio.h>
#include <math.h>

#include "mpu.h"

void accel_to_pich_roll(int16_t accel[3], float pich_roll_rad[2]) {
  float ax = accel[0] / mpu_ACCEL_LSB_PER_G;
  float ay = accel[1] / mpu_ACCEL_LSB_PER_G;
  float az = accel[2] / mpu_ACCEL_LSB_PER_G;

  pich_roll_rad[0] = atan2f(ax, az);
  pich_roll_rad[1] = atan2f(ay, az);
}

int main() {
  stdio_init_all();
  mpu6050_init();

  int16_t acceleration[3], gyro[2];
  int64_t last_sample_us = 0;
  float accel_rad[2];
  int64_t dt;

  int64_t loop_start;
  bool error=false;
  uint faults=0;

  while (1) {
    if(error) {
      mpu6050_reset();
      error = false;
      last_sample_us = 0;
      loop_start = time_us_64();
    }

    if(!sample_ready) {
      if(time_us_64() - loop_start > 20000) {
        error = true;
      }
    } else {
      sample_ready = false;

      if(last_sample_us == 0)
        dt = 0;
      else
        dt = sample_us - last_sample_us;

      last_sample_us = sample_us;

      if(mpu6050_read(acceleration, gyro)) {
        error = true;
        continue;
      }

      accel_to_pich_roll(acceleration, accel_rad);

      printf("%u Acc. pich = %10f, roll = %10f", faults, accel_rad[0] * 57.2957795f, accel_rad[1] * 57.2957795f);
      printf("Gyro. X = %10d, Y = %10d\r", gyro[0], gyro[1]);

      loop_start = time_us_64();
    }
  }
}
