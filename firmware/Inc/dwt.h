/*
 * demcr.h
 *
 *  Created on: Nov 10, 2026
 *      Author: joseluis
 */

#ifndef DWT_H_
#define DWT_H_

void dwt_init(void);

void dwt_delay_us(uint32_t us);

void dwt_start(float *start);

float dwt_elapsed_s(float *start);

#endif /* DWT_H_ */
