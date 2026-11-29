/*
 * timer.c
 *
 *  Created on: Nov 8, 2026
 *      Author: joseluis
 */

#include <stdint.h>
#include <assert.h>
#include "stm32f446xx.h"
#include "dwt.h"





static volatile uint16_t tick_count = 0;


void tim6_set_psc(uint16_t value){
	TIM6->PSC &= ~TIM_PSC_PSC_Msk;
	TIM6->PSC |= value;
}

void tim6_set_arr(uint16_t value){
	TIM6->ARR &= ~TIM_ARR_ARR_Msk;
	TIM6->ARR |= value;
}

void tim3_set_psc(uint16_t value){
	TIM3->PSC &= ~TIM_PSC_PSC_Msk;
	TIM3->PSC |= value;
}

void tim3_set_arr(uint16_t value){
	TIM3->ARR &= ~TIM_ARR_ARR_Msk;
	TIM3->ARR |= value;
}

void tim3_set_ccr1(uint16_t duty_cycle){
	TIM3->CCR1 &= ~TIM_CCR1_CCR1_Msk;
	TIM3->CCR1 |= duty_cycle;
}

void tim3_set_ccr2(uint16_t duty_cycle){
	TIM3->CCR2 &= ~TIM_CCR2_CCR2_Msk;
	TIM3->CCR2 |= duty_cycle;
}


// 1 is pwm mode 1 and 2 is pwm mode 2.
void tim3_ccmr1_pwm_config(uint8_t mode){
	//choosing pwm mode 110 is mode 1; 111 is mode 2
	assert(mode > 0 && mode < 3 && "Choose 1 or 2 for PWM mode.");
	TIM3->CCMR1 &= ~TIM_CCMR1_OC1M_Msk;
	TIM3->CCMR1 |= ((mode+5) << TIM_CCMR1_OC1M_Pos);
	TIM3->CCMR1 &= ~TIM_CCMR1_OC2M_Msk;
	TIM3->CCMR1 |= ((mode+5) << TIM_CCMR1_OC2M_Pos);
	// setting the preload register
	TIM3->CCMR1 |= TIM_CCMR1_OC1PE;
	TIM3->CCMR1 |= TIM_CCMR1_OC2PE;
}

void tim3_ccmr2_pwm_config(uint8_t mode){
	//choosing pwm mode 110 is mode 1; 111 is mode 2
	assert(mode > 0 && mode < 3 && "Choose 1 or 2 for PWM mode.");
	TIM3->CCMR2 &= ~TIM_CCMR2_OC3M_Msk;
	TIM3->CCMR2 |= ((mode+5) << TIM_CCMR2_OC3M_Pos);
	// setting the preload register
	TIM3->CCMR2 |= TIM_CCMR2_OC3PE;
}

void tim3_set_arpe_ug_bits(void){
	TIM3->CR1 |= TIM_CR1_ARPE;
	TIM3->EGR |= TIM_EGR_UG;
}

void tim3_ch1_polarity(uint8_t polarity){
	assert(polarity < 2 && "Choose 0 for active high or 1 for active low.");
	TIM3->CCER |= (polarity << TIM_CCER_CC1P_Pos);
}

void tim3_ch2_polarity(uint8_t polarity){
	assert(polarity < 2 && "Choose 0 for active high or 1 for active low.");
	TIM3->CCER |= (polarity << TIM_CCER_CC2P_Pos);
}
void tim3_ch1_enable_output(void){
	TIM3->CCER |= TIM_CCER_CC1E;
}
void tim3_ch2_enable_output(void){
	TIM3->CCER |= TIM_CCER_CC2E;
}

void tim3_gpio_init(void){
	GPIOC->MODER &= ~(GPIO_MODER_MODER6_Msk | GPIO_MODER_MODER7_Msk);
	// AF mode
	GPIOC->MODER |= GPIO_MODER_MODER6_1 | GPIO_MODER_MODER7_1;
	GPIOC->AFR[0] &= ~(GPIO_AFRL_AFSEL6_Msk | GPIO_AFRL_AFSEL7_Msk);
	// setting PC6 and PC7 to AF2
	GPIOC->AFR[0] |= (2 << GPIO_AFRL_AFSEL6_Pos) | (2 << GPIO_AFRL_AFSEL7_Pos);

}

void tim3_pwm_init(void){
	tim3_set_psc((7 << 0));
	tim3_set_arr((0x9C40 << 0));

	tim3_ccmr1_pwm_config(1);

	tim3_set_arpe_ug_bits();

	tim3_ch1_polarity(0);
	tim3_ch2_polarity(0);

	tim3_ch1_enable_output();
	tim3_ch2_enable_output();
}

void timer_init(void){
	//turning on tim6 and tim3 clock and GPIOC clock
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
	RCC->APB1ENR |= RCC_APB1ENR_TIM6EN;
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

	tim3_gpio_init();
	tim3_pwm_init();

	//setting psc to 0 so we get 1
	tim6_set_psc((0 << 0));
	//setting arr to 31,999 so we get 32000
	tim6_set_arr((0x7CFF << 0));
	// setting the update interrupt
	TIM6->DIER |= TIM_DIER_UIE;
	// turning on NVIC_ISER1 at position 22 since ISER1 ranges from bits [31:0]
	// which are respectively for interrupt 32-63. 54 is the position for TIM6_DAC.
	NVIC_EnableIRQ(TIM6_DAC_IRQn);

	TIM6->CR1 |= TIM_CR1_CEN;
	TIM3->CR1 |= TIM_CR1_CEN;
}

void tim3_pwm_ccr(void){

	for(uint8_t i = 0; i < 3; i++){
		uint16_t duty_cycle = 2000 + 1000*i;
		tim3_set_ccr1(duty_cycle);
		tim3_set_ccr2(duty_cycle);
		dwt_delay_us(2000000);
	}
}

uint16_t tim6_read_tick_count(void){
	return tick_count;
}

void TIM6_DAC_IRQHandler(void){
	TIM6->SR &= ~TIM_SR_UIF;
	tick_count++;
}
