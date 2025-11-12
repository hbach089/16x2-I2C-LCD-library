/*
 * Timer.c
 *
 *  Created on: Nov 7, 2025
 *      Author: hadib
 */

#include "Timer.h"

void TIM6_init(TIM_TypeReg*TIMx){
	RCC->APB1ENR|=(1<<4);
	TIMx->CR1|=TIM_CR1_CEN;
	TIMx->PSC=8000-1;
	TIMx->ARR=2-1;
	TIMx->EGR|=TIM_EGR_UG;
	TIMx->SR=~TIM_SR_UIF;

//	RCC->APB1ENR|=(1<<4);
//	TIMx->CR1|=TIM_CR1_CEN;
//	TIMx->PSC=8000-1;
//	TIMx->ARR=2-1;
//	TIMx->EGR|=TIM_EGR_UG;
//	TIMx->SR=~TIM_SR_UIF;
}

void delayMs(uint16_t ms){
	for(uint16_t i=0;i<ms;i++){
		TIM6->CNT=0;
		while(!(TIM6->SR & TIM_SR_UIF));
		TIM6->SR=~TIM_SR_UIF;
	}
}

