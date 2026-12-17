#ifndef EKF_H
#define EKF_H

#include <stdint.h>

// state x = [roll, pitch] (in rad)
#define ROLL(X) (X[0])
#define PITCH(X) (X[1])

struct kalman {
  float x[2];

  float P[4];
  float Q[4];
  float R[4];
};

void accel_to_rad(int16_t accel[3], float state[2]);
void gyro_to_rad_per_s(int16_t gyro[3], float state[2]);

static inline float rad_to_deg(float rad) {
  return rad * 57.2957795f;
}

static inline float deg_to_rad(float deg) {
  return deg * 0.0174532925f;
}

#endif /* EKF_H */

