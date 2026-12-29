/*
 * DWT.c
 *
 *  Created on: Nov 10, 2026
 *      Author: joseluis
 */
#include <stdint.h>
#include "stm32f446xx.h"

// 16 MHz
#define SYSTEM_CLOCK_HZ (16000000U)
#define CYCLES_PER_US (SYSTEM_CLOCK_HZ/1000000U)
#define CYCLES_PER_MS (SYSTEM_CLOCK_HZ/1000U)



void dwt_init(void){
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	DWT->CYCCNT = 0;
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void dwt_delay_us(uint32_t us){;
	uint32_t start_cycle = DWT->CYCCNT;
	uint32_t delay_cycles = us * CYCLES_PER_US;
	while((DWT->CYCCNT - start_cycle) < delay_cycles){}
}

void dwt_start(uint32_t *start){
	*start = DWT->CYCCNT;
}

float dwt_elapsed_s(uint32_t *start){
	uint32_t end = DWT->CYCCNT;
	float elapsed = (float)((end - *start)/SYSTEM_CLOCK_HZ);
	*start = end;
	return elapsed;
}
