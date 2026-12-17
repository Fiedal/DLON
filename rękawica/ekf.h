#ifndef EKF_H
#define EKF_H

#include <stdint.h>

// state x = [roll, pitch] (in rad)
#define ROLL(X) (X[0])
#define PITCH(X) (X[1])

#define M2(X,a,b) (X[(a)*2+(b)])
#define M3(X,a,b) (X[(a)*3+(b)])

#define ROLL_GYRO_VAR 1e-3
#define ROLL_GYRO_BIAS 0.3

#define PITCH_GYRO_VAR 1e-3
#define PITCH_GYRO_BIAS -3.7

#define ACCEL_VAR 1e-4

struct kalman {
  float measured_gyro_bias;
  float measured_gyro_var;
  float measured_accel_var;

  float angle;
  float bias;

  float Q_angle;
  float Q_bias;

  float P[4];
};

void kalman_init(struct kalman* k_roll, struct kalman* k_pitch, float state[2]);

void predict(struct kalman* k, float gyro, float dt_s);

void update(struct kalman* k, float accel);

void accel_to_rad(const int16_t accel[3], float state[2]);
void gyro_to_rad_per_s(const int16_t gyro[3], float state[2]);

static inline float rad_to_deg(float rad) {
  return rad * 57.2957795;
}

static inline float deg_to_rad(float deg) {
  return deg * 0.0174532925;
}

#endif /* EKF_H */

