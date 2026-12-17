#include <stdio.h>

#include "mpu.h"
#include "ekf.h"

int main() {
  stdio_init_all();
  mpu6050_init();

  int16_t acceleration[3], gyro[3];
  int64_t last_sample_us = 0;
  float accel_rad[2];
  float gyro_rad_ps[2];
  int64_t dt;

  int64_t loop_start;
  bool error=false;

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

      accel_to_rad(acceleration, accel_rad);
      gyro_to_rad_per_s(gyro, gyro_rad_ps);

      printf("Acc. pitch = %10f, roll = %10f", rad_to_deg(PITCH(accel_rad)), rad_to_deg(ROLL(accel_rad)));
      printf("Gyro. pitch = %10f, roll = %10f\r", rad_to_deg(PITCH(gyro_rad_ps)), rad_to_deg(ROLL(gyro_rad_ps)));

      loop_start = time_us_64();
    }
  }
}
