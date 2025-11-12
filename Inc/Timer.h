/*
 * Timer.h
 *
 *  Created on: Nov 7, 2025
 *      Author: hadib
 */

#ifndef TIMER_H_
#define TIMER_H_

#include "peripherals.h"

void TIM6_init(TIM_TypeReg*);
void delayMs(uint16_t);

#endif /* TIMER_H_ */
