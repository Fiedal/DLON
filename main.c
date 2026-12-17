#include <stdio.h>

#include "mpu.h"

int main() {
  stdio_init_all();
  mpu6050_setup();

  int16_t acceleration[3], gyro[3];
  int64_t last_sample_us = 0;

  while (1) {
    while(!sample_ready) {tight_loop_contents();}
    sample_ready = false;

    int64_t dt = sample_us - last_sample_us;
    last_sample_us = sample_us;

    mpu6050_read(acceleration, gyro);

    printf("%lld Acc. X = %10d, Y = %10d, Z = %10d ", dt, acceleration[0], acceleration[1], acceleration[2]);
    printf("Gyro. X = %10d, Y = %10d, Z = %10d\r", gyro[0], gyro[1], gyro[2]);
  }
}

