/*
 * servo.c
 *
 *  Created on: Nov 29, 2026
 *      Author: joseluis
 */

#include <stdint.h>
#include <math.h>
#include "stm32f446xx.h"

#define PULSE_WIDTH_MIN (2000.0f)
#define ANGLE_MIN (-90.0f)
#define ANGLE_MAX (90.0f)
#define RAD_TO_DEG (57.2957795f)


static inline float clampf(float v, float lo, float hi){
	return v < lo ? lo : ( v > hi ? hi : v);
}

// angle to pulse mapping
static inline uint16_t servo_angle_to_pulse(float angle){
	angle = clampf(angle, ANGLE_MIN, ANGLE_MAX);
	return (uint16_t)(PULSE_WIDTH_MIN + ((angle-ANGLE_MIN) * PULSE_WIDTH_MIN)/(ANGLE_MAX - ANGLE_MIN));
}

static inline float servo_roll_angle(float y, float z){
	return atan2f(y,z) * RAD_TO_DEG;
}
static inline float servo_pitch_angle(float x, float y, float z){
	return atan2f(-x,sqrtf(y * y + z * z)) * RAD_TO_DEG;
}
void servo_update_ccr(const int32_t *axes, uint16_t *roll_ccr, uint16_t *pitch_ccr){
	float x = (float) axes[0];
	float y = (float) axes[1];
	float z = (float) axes[2];

	*roll_ccr = servo_angle_to_pulse(servo_roll_angle(y, z));
	*pitch_ccr = servo_angle_to_pulse(servo_pitch_angle(x, y, z));
}

