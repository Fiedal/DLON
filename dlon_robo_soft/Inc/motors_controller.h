#ifndef MOTORS_CONTROLLER_H
#define MOTORS_CONTROLLER_H

#include "main.h"
#include "tim.h"

// ARR = 999 => 400 = 40%, 1000 = 100% etc.
#define MOTOR_PWM_DUTY   400
#define MOTOR_STEP_MS    2000

typedef enum {
	MOTOR_STOP = 0,
	MOTOR_FWD,
	MOTOR_BWD
} motor_dir_t;

/* Motor A: AIN1/AIN2, Motor B: BIN1/BIN2 (TB6612) */
void motors_set(motor_dir_t a, motor_dir_t b);

/* Motor A: duty_A, Motor B: duty_B*/
void motors_pwm(uint32_t duty_A, uint32_t duty_B);

/* Safe start up, motors turned on to 0*/
void motors_init();

void motors_test_sequence();

#endif // MOTORS_CONTROLLER_H
