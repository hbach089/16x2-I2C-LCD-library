/*
 * I2C.c
 *
 *  Created on: Nov 6, 2025
 *      Author: hadib
 */


#include "I2C.h"

void I2C_Init(I2C_RegType*I2Cx){
	RCC->APB1ENR|=(1<<21);

	// Reset the peripheral (set followed by reset to achieve this)
	I2Cx->CR1|=I2C_CR1_SWRST;
	I2Cx->CR1&=~I2C_CR1_SWRST;

	// Set peripheral clock frequency
	I2Cx->CR2=(16<<0);

	// Set SCL clock
	I2Cx->CCR=(80<<0);

	// Set rise time
	I2Cx->TRISE=(17<<0);

	//Enable peripheral
	I2Cx->CR1|=I2C_CR1_PE;
}

void i2c_write(uint8_t data,uint8_t lcd_address){
	uint32_t temp;

	//Wait for Peripheral to be ready
	I2C1->CR1|=I2C_CR1_START;
	while(!(I2C1->SR1 & I2C_SR1_SB));

	//read the SR1 register to clear I2C_SR1_SB bit
	temp=I2C1->SR1;

	// Wait for address to be transfered
	I2C1->DR=lcd_address;
	while(!(I2C1->SR1 & I2C_SR1_ADDR));

	//read the SR1 & SR2 registers to clear I2C_SR1_ADDR bit
	temp=I2C1->SR1;temp=I2C1->SR2;

	// Wait for data to be transfered
	while(!(I2C1->SR1 & I2C_SR1_TxE));
	I2C1->DR=data;
	while(!(I2C1->SR1 & I2C_SR1_BTF));

	//The transfer is complete
	I2C1->CR1|=I2C_CR1_STOP;
}

