/*
 * servo.c
 *
 *  Created on: Nov 29, 2026
 *      Author: joseluis
 */

#include <stdint.h>
#include <math.h>
#include "attitude.h"
#include "stm32f446xx.h"

#define PULSE_WIDTH_MIN (2000.0f)
#define ANGLE_MIN (-90.0f)
#define ANGLE_MAX (90.0f)


static inline float clampf(float v, float lo, float hi){
	return v < lo ? lo : (v > hi ? hi : v);
}

// angle to pulse mapping
static inline uint16_t servo_angle_to_pulse(float angle){
	angle = clampf(angle, ANGLE_MIN, ANGLE_MAX);
	return (uint16_t)(PULSE_WIDTH_MIN + ((angle-ANGLE_MIN) * PULSE_WIDTH_MIN)/(ANGLE_MAX - ANGLE_MIN));
}



void servo_update_ccr(float *roll_angle, float *pitch_angle, uint16_t *roll_ccr, uint16_t *pitch_ccr){


	*roll_ccr = servo_angle_to_pulse(*roll_angle);
	*pitch_ccr = servo_angle_to_pulse(*pitch_angle);
}

