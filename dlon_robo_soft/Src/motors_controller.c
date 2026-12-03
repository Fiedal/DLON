#include "motors_controller.h"

/* Motor A: AIN1/AIN2, Motor B: BIN1/BIN2 (TB6612) */
void motors_set(motor_dir_t a, motor_dir_t b)
{
	HAL_GPIO_WritePin(AIN1_BRD_GPIO_Port, AIN1_BRD_Pin, (a == MOTOR_FWD) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(AIN2_BRD_GPIO_Port, AIN2_BRD_Pin, (a == MOTOR_BWD) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(BIN1_BRD_GPIO_Port, BIN1_BRD_Pin, (b == MOTOR_FWD) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(BIN2_BRD_GPIO_Port, BIN2_BRD_Pin, (b == MOTOR_BWD) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/* Motor A: duty_A, Motor B: duty_B*/
void motors_pwm(uint32_t duty_A, uint32_t duty_B)
{
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, duty_A);
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, duty_B);
}

/* Safe start up, motors turned on to 0*/
void motors_init()
{
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);

	motors_pwm(0, 0);
	motors_set(MOTOR_STOP, MOTOR_STOP);

	HAL_GPIO_WritePin(STBY_BRD_GPIO_Port, STBY_BRD_Pin, GPIO_PIN_RESET);
}

void motors_test_sequence()
{
	if (HAL_GPIO_ReadPin(USER_BUTTON_GPIO_PORT, USER_BUTTON_PIN) == GPIO_PIN_RESET)
	{
		HAL_GPIO_WritePin(STBY_BRD_GPIO_Port, STBY_BRD_Pin, GPIO_PIN_SET);

		// Jazda do przodu
		motors_set(MOTOR_FWD, MOTOR_FWD);
		motors_pwm(MOTOR_PWM_DUTY, MOTOR_PWM_DUTY);
		HAL_Delay(MOTOR_STEP_MS);

		// Jazda do tyłu
		motors_set(MOTOR_BWD, MOTOR_BWD);
		HAL_Delay(MOTOR_STEP_MS);

		// Obrócenie w pierwszą stronę (w miejscu: A do przodu, B do tyłu)
		motors_set(MOTOR_FWD, MOTOR_BWD);
		HAL_Delay(MOTOR_STEP_MS);

		// Obrócenie w drugą stronę (w miejscu: A do tyłu, B do przodu)
		motors_set(MOTOR_BWD, MOTOR_FWD);
		HAL_Delay(MOTOR_STEP_MS);

		// Stop
		motors_pwm(0, 0);
		motors_set(MOTOR_STOP, MOTOR_STOP);
		HAL_GPIO_WritePin(STBY_BRD_GPIO_Port, STBY_BRD_Pin, GPIO_PIN_RESET);

		while (HAL_GPIO_ReadPin(USER_BUTTON_GPIO_PORT, USER_BUTTON_PIN) == GPIO_PIN_RESET)
		{
		}
		HAL_Delay(50);
	}
}
