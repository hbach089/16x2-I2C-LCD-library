/*
 * lcd_driver.h
 *
 *  Created on: Sep 13, 2025
 *      Author: hadib
 */

#ifndef LCD_DRIVER_H_
#define LCD_DRIVER_H_

#include <stdint.h>
#include "I2C.h"
#include "Timer.h"

//lcd
#define LCD_ADDRESS (0x27<<1)
#define ENABLE (1<<2)
#define BACKLIGHT (0x08)
#define CLEARSCREEN (0x01)

void LCD_init();
void lcd_send_cmd(uint8_t);
void lcd_send_data(uint8_t);
void lcd_SendTo_Screen(uint8_t,uint8_t);
void lcd_LinePicker(uint8_t);
void lcd_clear();
void lcd_printStr(const char []);


#endif /* LCD_DRIVER_H_ */
