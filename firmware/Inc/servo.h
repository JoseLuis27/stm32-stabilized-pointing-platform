/*
 * servo.h
 *
 *  Created on: Nov 29, 2026
 *      Author: joseluis
 */

#ifndef SERVO_H_
#define SERVO_H_

void servo_update_ccr(const int32_t *axes, uint16_t *roll_ccr, uint16_t *pitch_ccr);

#endif /* SERVO_H_ */
