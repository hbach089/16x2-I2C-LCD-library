/*
 * GPIO.c
 *
 *  Created on: Nov 12, 2025
 *      Author: hadib
 */

#include "GPIO.h"


//Initialize GPIO peripheral
void GPIO_init(GPIO_TypeReg*GPIOx,uint8_t pinNum,uint8_t otype,uint8_t af){
	if(GPIOx==GPIOA){
		GPIO_RCC_CLK_ENABLE(RCC_GPIOAEN);
	}
	else if(GPIOx==GPIOB){
		GPIO_RCC_CLK_ENABLE(RCC_GPIOBEN);
	}

	//Set alternate functionality for USART pins
	GPIOx->MODER&=~(_2BITMASK<<pinNum*2);
	GPIOx->MODER|=(GPIO_MODER_AF<<pinNum*2);

//	if(GPIOx!=GPIOA && pinNum!=2){
//		GPIOx->PUPDR|=(PUPDR_PULL_DOWN<<pinNum*2);
//	}

	if(otype==OTYPER_OD){
		GPIOx->OTYPER&=~(_1BITMASK<<pinNum);
		GPIOx->OTYPER|=(otype<<pinNum);
	}


	if(pinNum<=7){
		GPIOx->AFR[0]&=~(_4BITMASK<<pinNum*4);
		GPIOx->AFR[0]|=(af<<pinNum*4);
	}
	else{
		GPIOx->AFR[1]&=~(_4BITMASK<<pinNum%4*4);
		GPIOx->AFR[1]|=(af<<pinNum%4*4);
	}

}


