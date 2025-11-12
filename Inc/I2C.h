/*
 * I2C.h
 *
 *  Created on: Nov 6, 2025
 *      Author: hadib
 */

#ifndef I2C_H_
#define I2C_H_

#include "peripherals.h"

void I2C_Init(I2C_RegType*);
void i2c_write(uint8_t,uint8_t);

#endif /* I2C_H_ */
