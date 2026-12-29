/*
 * attitude.h
 *
 *  Created on: Dec 23, 2026
 *      Author: joseluis
 */

#ifndef ATTITUDE_H_
#define ATTITUDE_H_

void attitude_accel_lpf(float *curr_out, float *prev_out, float *roll_angle, float *pitch_angle);
float attitude_roll(float y, float z);
float attitude_pitch(float x, float y, float z);
void attitude_comp(float *measured_accel, float *measured_gyro, float *roll_angle, float *pitch_angle, float dt);
#endif /* ATTITUDE_H_ */
