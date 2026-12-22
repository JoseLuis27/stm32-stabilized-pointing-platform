/*
 * led.c
 *
 *  Created on: Dec 21, 2026
 *      Author: joseluis
 */
#include <stdint.h>
#include "stm32f446xx.h"



void led_init(void){
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	GPIOA->MODER &= ~GPIO_MODER_MODER5_Msk;
	GPIOA->MODER |= GPIO_MODER_MODER5_0;
}

void led_on(void){
	GPIOA->BSRR = GPIO_BSRR_BS5;
}

void led_off(void){
	GPIOA->BSRR = GPIO_BSRR_BR5;
}

