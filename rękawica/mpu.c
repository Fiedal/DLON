#include "mpu.h"

volatile int64_t sample_us;
volatile bool sample_ready;

static void mpu_int_isr(uint gpio, uint32_t events) {
  sample_us = time_us_64();
  sample_ready = true;
}

void mpu6050_init() {
  // interrupt setup 
  gpio_init(mpu_INT_PIN);
  gpio_set_dir(mpu_INT_PIN, GPIO_IN);
  gpio_set_irq_enabled_with_callback(mpu_INT_PIN, GPIO_IRQ_EDGE_RISE, true, mpu_int_isr);

  // i2c setup
  i2c_init(i2c_default, 400 * 1000);
  gpio_set_function(PICO_DEFAULT_I2C_SDA_PIN, GPIO_FUNC_I2C);
  gpio_set_function(PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C);
  gpio_pull_up(PICO_DEFAULT_I2C_SDA_PIN);
  gpio_pull_up(PICO_DEFAULT_I2C_SCL_PIN);

  sleep_ms(10);
  mpu6050_reset();
}

void mpu6050_reset() {
  uint8_t buf[] = {mpu_PWR_MGMT_1, 0x80};
  i2c_write_blocking(i2c_default, mpu_i2c_addr, buf, 2, false);
  sleep_ms(100);

  // Setup
  buf[0] = mpu_PWR_MGMT_1;
  buf[1] = 1 << 3; // disable temperature sensor
  buf[1] |= 1; // set clock to PLL with X axis gyroscope reference
  i2c_write_blocking(i2c_default, mpu_i2c_addr, buf, 2, true); 

  buf[0] = mpu_SMPLRT_DIV;
  buf[1] = 9; // set sample rate to 100hz
  i2c_write_blocking(i2c_default, mpu_i2c_addr, buf, 2, true); 

  buf[0] = mpu_CONFIG;
  buf[1] = 3; // set DLPF 44/42 hz
  i2c_write_blocking(i2c_default, mpu_i2c_addr, buf, 2, true); 

  buf[0] = mpu_GYRO_CONFIG;
  buf[1] = 2 << 3; // set +- 1000 deg/s
  i2c_write_blocking(i2c_default, mpu_i2c_addr, buf, 2, true); 

  buf[0] = mpu_INT_PIN_CFG;
  buf[1] = 1 << 4; // reset interrupt on any read
  i2c_write_blocking(i2c_default, mpu_i2c_addr, buf, 2, true); 

  buf[0] = mpu_INT_ENABLE;
  buf[1] = 1; // enable interrupt on data ready
  i2c_write_blocking(i2c_default, mpu_i2c_addr, buf, 2, false); 
}

bool mpu6050_read(int16_t accel[3], int16_t gyro[3]) {
  uint8_t buffer_accel[6];
  uint8_t buffer_gyro[6];
  int ret;

  // read accel
  uint8_t addr = 0x3B;
  i2c_write_blocking(i2c_default, mpu_i2c_addr, &addr, 1, true);
  ret = i2c_read_timeout_us(i2c_default, mpu_i2c_addr, buffer_accel, 6, true, mpu_timeout_us);
  if(ret != 6)
    return 1;

  // read gyro
  addr = 0x43;
  i2c_write_blocking(i2c_default, mpu_i2c_addr, &addr, 1, true);
  ret = i2c_read_timeout_us(i2c_default, mpu_i2c_addr, buffer_gyro, 6, false, mpu_timeout_us);
  if(ret != 6)
    return 1;

  for (int i = 0; i < 3; i++) {
    accel[i] = (buffer_accel[i * 2] << 8 | buffer_accel[(i * 2) + 1]);
  }

  for (int i = 0; i < 3; i++) {
    gyro[i] = (buffer_gyro[i * 2] << 8 | buffer_gyro[(i * 2) + 1]);;
  }

  return 0;
}
