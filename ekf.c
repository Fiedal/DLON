#include <math.h>

#include "ekf.h"
#include "mpu.h"

void accel_to_rad(const int16_t accel[3], float state[2]) {
  float ax = accel[0] / mpu_ACCEL_LSB_PER_G;
  float ay = accel[1] / mpu_ACCEL_LSB_PER_G;
  float az = accel[2] / mpu_ACCEL_LSB_PER_G;

  ROLL(state) = atan2f(ax, az);
  PITCH(state) = atan2f(ay, az);
}

void gyro_to_rad_per_s(const int16_t gyro[3], float state[2]) {
  float gx = -gyro[1] / mpu_GYRO_LSB_PER_DPS;
  float gy = gyro[0] / mpu_GYRO_LSB_PER_DPS;

  ROLL(state)  = deg_to_rad(gx);
  PITCH(state) = deg_to_rad(gy);
}

/* F = [ 1 -dt
         0  1 ]
*/
static inline void predict_covariance(struct kalman* k, float dt_s) {
  const float a = M2(k->P, 0, 0);
  const float b = M2(k->P, 0, 1);
  const float c = M2(k->P, 1, 0);
  const float d = M2(k->P, 1, 1);

  M2(k->P, 0, 0) = a - dt_s * (b + c) + dt_s * dt_s * d + k->Q_angle;
  M2(k->P, 0, 1) = b - dt_s * d;
  M2(k->P, 1, 0) = c - dt_s * d;
  M2(k->P, 1, 1) = d + k->Q_bias;
}

void predict(struct kalman* k, float gyro, float dt_s) {
  k->angle += (gyro - k->bias) * dt_s;

  k->Q_angle = k->measured_gyro_var * dt_s * dt_s;
  k->Q_bias = k->measured_gyro_bias * k->measured_gyro_bias * dt_s;

  predict_covariance(k, dt_s);
}

void update(struct kalman* k, float meas_angle) {
  const float y = meas_angle - k->angle;
  const float S = M2(k->P, 0, 0) + k->measured_accel_var;

  const float K0 = M2(k->P, 0, 0) / S;
  const float K1 = M2(k->P, 1, 0) / S;

  k->angle += K0 * y;
  k->bias  += K1 * y;

  const float a = M2(k->P, 0, 0);
  const float b = M2(k->P, 0, 1);
  const float c = M2(k->P, 1, 0);
  const float d = M2(k->P, 1, 1);

  M2(k->P, 0, 0) = (1.0f - K0) * a;
  M2(k->P, 0, 1) = (1.0f - K0) * b;
  M2(k->P, 1, 0) = c - K1 * a;
  M2(k->P, 1, 1) = d - K1 * b;
}

void kalman_init(struct kalman* k_roll, struct kalman* k_pitch, float state[2]) {
  k_roll->angle = ROLL(state);
  k_roll->bias = deg_to_rad(ROLL_GYRO_BIAS);
  k_roll->measured_gyro_bias = deg_to_rad(ROLL_GYRO_BIAS);
  k_roll->measured_gyro_var = ROLL_GYRO_VAR;
  k_roll->measured_accel_var = ACCEL_VAR;

  M2(k_roll->P,0,0) = 1e-6;
  M2(k_roll->P,0,1) = 0;
  M2(k_roll->P,1,0) = 0;
  M2(k_roll->P,1,1) = 1e-6;

  k_pitch->angle = PITCH(state);
  k_pitch->bias = deg_to_rad(PITCH_GYRO_BIAS);
  k_pitch->measured_gyro_bias = deg_to_rad(PITCH_GYRO_BIAS);
  k_pitch->measured_gyro_var = PITCH_GYRO_VAR;
  k_pitch->measured_accel_var = ACCEL_VAR;

  M2(k_pitch->P,0,0) = 1e-6;
  M2(k_pitch->P,0,1) = 0;
  M2(k_pitch->P,1,0) = 0;
  M2(k_pitch->P,1,1) = 1e-6;
}
