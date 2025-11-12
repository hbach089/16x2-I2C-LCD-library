/*
 * UART.h
 *
 *  Created on: Nov 6, 2025
 *      Author: hadib
 */

#ifndef UART_H_
#define UART_H_

#include "peripherals.h"

void USART_init(USART_TypeReg*);
uint8_t USART_read(USART_TypeReg*);
void USART_write(USART_TypeReg*,uint8_t);

#endif /* UART_H_ */
