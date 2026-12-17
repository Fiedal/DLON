#include <stdio.h>

#include "mpu.h"

int main() {
  stdio_init_all();
  mpu6050_setup();

  int16_t acceleration[3], gyro[3];

  while (1) {
    mpu6050_read(acceleration, gyro);

    printf("Acc. X = %10d, Y = %10d, Z = %10d ", acceleration[0], acceleration[1], acceleration[2]);
    printf("Gyro. X = %10d, Y = %10d, Z = %10d\r", gyro[0], gyro[1], gyro[2]);

    sleep_ms(100);
  }
}

