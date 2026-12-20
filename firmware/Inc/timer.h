/*
 * timer.h
 *
 *  Created on: Nov 8, 2026
 *      Author: joseluis
 */

#ifndef TIMER_H_
#define TIMER_H_

void timer_init(void);

uint16_t tim6_read_tick_count(void);

void tim3_set_ch1_duty_cycle(uint16_t *duty_cycle);

void tim3_set_ch2_duty_cycle(uint16_t *duty_cycle);

#endif /* TIMER_H_ */
