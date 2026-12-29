/*
 * attitude.c
 *
 *  Created on: Dec 23, 2026
 *      Author: joseluis
 */


#include <math.h>
#include <stdint.h>

#define RAD_TO_DEG (57.2957795f)
// LPF alpha
#define ACCEL_LPF_ALPHA (0.1f)
#define COMP_ALPHA (0.98f)
#define NUM_OF_AXES (3U)



static inline float attitude_comp_calc(float gyro, float accel){
	return COMP_ALPHA * gyro + (1.0f - COMP_ALPHA) * accel;
}

float attitude_roll(float y, float z){
	return atan2f(y,z) * RAD_TO_DEG;
}

float attitude_pitch(float x, float y, float z){
	return atan2f(-x,sqrtf(y * y + z * z)) * RAD_TO_DEG;
}


void attitude_accel_lpf(float *curr_out, float *prev_out, float *roll_angle, float *pitch_angle){
	for(uint8_t i = 0;  i < NUM_OF_AXES; i++){
		float new_out = (ACCEL_LPF_ALPHA * curr_out[i]) + ((1 - ACCEL_LPF_ALPHA) * (prev_out[i]));
		prev_out[i] = new_out;
	}
	*roll_angle = attitude_roll(prev_out[1], prev_out[2]);
	*pitch_angle = attitude_pitch(prev_out[0],prev_out[1], prev_out[2]);
}

void attitude_comp(float *measured_accel, float *measured_gyro, float *roll_angle, float *pitch_angle, float dt){
	//converting to mdps per ms to dps per second
	float gyro_roll = *roll_angle + measured_gyro[0] * dt;
	float gyro_pitch = *pitch_angle + measured_gyro[1] * dt;
	float accel_roll = attitude_roll(measured_accel[1], measured_accel[2]);
	float accel_pitch = attitude_pitch(measured_accel[0],measured_accel[1], measured_accel[2]);

	*roll_angle = attitude_comp_calc(gyro_roll, accel_roll);
	*pitch_angle = attitude_comp_calc(gyro_pitch, accel_pitch);

}

