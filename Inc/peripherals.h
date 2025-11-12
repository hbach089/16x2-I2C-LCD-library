/*
 * peripherals.H
 *
 *  Created on: Nov 6, 2025
 *      Author: hadib
 */

#ifndef PERIPHERALS_H_
#define PERIPHERALS_H_

#include <stdint.h>
#include <math.h>
#include <string.h>


#define APB1_BASE_ADDRESS 0x40000000
#define APB2_BASE_ADDRESS 0x40010000
#define AHB1_BASE_ADDRESS 0x40020000

#define GPIOA_BASE_ADDRESS (AHB1_BASE_ADDRESS)
#define GPIOB_BASE_ADDRESS (AHB1_BASE_ADDRESS+0x0400)
#define GPIOC_BASE_ADDRESS (AHB1_BASE_ADDRESS+0x0800)

#define I2C1_BASE_ADDRESS (APB1_BASE_ADDRESS+0x5400)

#define TIM6_BASE_ADDRESS (APB1_BASE_ADDRESS+0x1000)

#define USART2_BASE_ADDRESS (APB1_BASE_ADDRESS+0X4400)

#define RCC_BASE_ADDRESS (AHB1_BASE_ADDRESS+0x3800)

typedef struct{
	uint32_t MODER;
	uint32_t OTYPER;
	uint32_t OSPEEDR;
	uint32_t PUPDR;
	uint32_t IDR;
	uint32_t ODR;
	uint32_t BSRR;
	uint32_t LCKR;
	uint32_t AFR[2];
}GPIO_TypeReg;

typedef struct{
	uint32_t CR1;
	uint32_t CR2;
	uint32_t RESERVED1;
	uint32_t DIER;
	uint32_t SR;
	uint32_t EGR;
	uint32_t RESERVED2[3];
	uint32_t CNT;
	uint32_t PSC;
	uint32_t ARR;
}TIM_TypeReg;

typedef struct{
	uint32_t CR1;
	uint32_t CR2;
	uint32_t OAR1;
	uint32_t OAR2;
	uint32_t DR;
	uint32_t SR1;
	uint32_t SR2;
	uint32_t CCR;
	uint32_t TRISE;
	uint32_t FLTR;
}I2C_RegType;

typedef struct{
	uint32_t SR;
	uint32_t DR;
	uint32_t BRR;
	uint32_t CR1;
	uint32_t CR2;
	uint32_t CR3;
	uint32_t GTPR;
}USART_TypeReg;

typedef struct{
	uint32_t CR;
	uint32_t PLLCFGR;
	uint32_t CFGR;
	uint32_t CIR;
	uint32_t AHB1RSTR;
	uint32_t AHB2RSTR;
	uint32_t AHB3RSTR;
	uint32_t RESERVED1;
	uint32_t APB1RSTR;
	uint32_t APB2RSTR;
	uint32_t RESERVED2[2];
	uint32_t AHB1ENR;
	uint32_t AHB2ENR;
	uint32_t AHB3ENR;
	uint32_t RESERVED3;
	uint32_t APB1ENR;
	uint32_t APB2ENR;
	uint32_t RESERVED4[2];
	uint32_t AHB1LPENR;
	uint32_t AHB2LPENR;
	uint32_t AHB3LPENR;
	uint32_t RESERVED5;
	uint32_t APB1LPENR;
	uint32_t APB2LPENR;
	uint32_t RESERVED6[2];
	uint32_t BDCR;
	uint32_t CSR;
	uint32_t RESERVED7[2];
	uint32_t SSCGR;
	uint32_t PLLI2SCFGR;
	uint32_t PLLSAICFGR;
	uint32_t DCKCFGR;
	uint32_t CKGATENR;
	uint32_t DCKCFGR2;
}RCC_TypeReg;

#define GPIOA ((GPIO_TypeReg*)GPIOA_BASE_ADDRESS)
#define GPIOB ((GPIO_TypeReg*)GPIOB_BASE_ADDRESS)
#define GPIOC ((GPIO_TypeReg*)GPIOC_BASE_ADDRESS)

#define TIM6 ((TIM_TypeReg*)TIM6_BASE_ADDRESS)

#define I2C1 ((I2C_RegType*)I2C1_BASE_ADDRESS)

#define USART2 ((USART_TypeReg*)USART2_BASE_ADDRESS)

#define RCC ((RCC_TypeReg*)RCC_BASE_ADDRESS)

/////////////////////////////////////////////////////////////////

#define USART_SR_RXNE 1<<5
#define USART_SR_TC 1<<6
#define USART_SR_TXE 1<<7

#define TIM_CR1_CEN (1<<0)
#define TIM_CR1_CEN (1<<0)
#define TIM_SR_UIF (1<<0)
#define TIM_EGR_UG (1<<0)

#define USART_CR1_RE 1<<2
#define USART_CR1_TE 1<<3
#define USART_CR1_UE 1<<13


#define GPIO_MODER_INPUT 0b00
#define GPIO_MODER_GPO 0b01
#define GPIO_MODER_AF 0b10
#define GPIO_MODER_ANLG 0b11

#define OSPEEDR_LOW  0
#define OSPEEDR_MED  1
#define OSPEEDR_FAST 2
#define OSPEEDR_HIGH 3

#define AFH_I2C1 0b0100
#define AFL_USART2 0b0111

#define RCC_GPIOAEN 0
#define RCC_GPIOBEN 1
#define RCC_USART2EN 17


#define _1BITMASK 1
#define _2BITMASK 3
#define _4BITMASK 15

#define I2C_CR1_PE (1<<0)
#define I2C_CR1_SWRST (1<<15)
#define I2C_SR1_SB (1<<0)
#define I2C_SR1_ADDR (1<<1)
#define I2C_SR1_TxE (1<<7)
#define I2C_SR1_BTF (1<<2)
#define I2C_CR1_START (1<<8)
#define I2C_CR1_STOP (1<<9)

#define PUPDR_NO_Push_Pull 0
#define PUPDR_PULL_UP 1
#define PUPDR_PULL_DOWN 2

#define OTYPER_PP 0
#define OTYPER_OD 1

/////////////////////////////////////////////////////////////////

#define GPIO_RCC_CLK_ENABLE(num) do{RCC->AHB1ENR|=1<<num;}while(0)
#define USART_RCC_CLK_ENABLE(num) do{RCC->APB1ENR|=(1<<num);}while(0)

#endif /* PERIPHERALS_H_ */
