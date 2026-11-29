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
void tim3_pwm_ccr(void);


#endif /* TIMER_H_ */
