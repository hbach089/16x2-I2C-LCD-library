/*
 * lcd_driver.c
 *
 *  Created on: Sep 13, 2025
 *      Author: hadib
 */

#include "lcd_driver.h"
//#include "Timer.h"


void write8bits(uint8_t data){
	uint8_t pulse[2];

	pulse[0]=data|BACKLIGHT|ENABLE;
	pulse[1]=data|BACKLIGHT;
	for(uint8_t i=0;i<2;i++){
		i2c_write(pulse[i],LCD_ADDRESS);
		delayMs(1);
	}
}

void LCD_init(){
	I2C_Init(I2C1);
	TIM6_init(TIM6);
	delayMs(15);
	write8bits(0x30);
	delayMs(5);
	write8bits(0x30);
	delayMs(1);
	write8bits(0x30);
	delayMs(5);
	write8bits(0x20);
	delayMs(1);


	//function set | 2 lines | 5x8 dots | 4 bit mode
	lcd_send_cmd(0x28);
	delayMs(1);

	// display control | display on
	lcd_send_cmd(0x08|0x04);
	delayMs(1);

	//clear screen
	lcd_send_cmd(0x01);
	delayMs(3);

	//entry mode set | entry left
	lcd_send_cmd(0x04|0x02);
	delayMs(4);

	// home (cursor top left)
	lcd_send_cmd(0x02);
	delayMs(5);
}

void lcd_send_cmd(uint8_t cmd){
	lcd_SendTo_Screen(cmd,0);
}

void lcd_send_data(uint8_t data){
	lcd_SendTo_Screen(data,1);
}

void lcd_SendTo_Screen(uint8_t data,uint8_t RS){
	uint8_t u_nibble=(data & 0xF0);
	uint8_t l_nibble=(data<<4) & 0xF0;

	uint8_t pulse[4];

	pulse[0]=u_nibble|ENABLE|BACKLIGHT|RS;
	pulse[1]=u_nibble|BACKLIGHT|RS;
	pulse[2]=l_nibble|ENABLE|BACKLIGHT|RS;
	pulse[3]=l_nibble|BACKLIGHT|RS;

	for(uint8_t i=0;i<4;i++){
		i2c_write(pulse[i],LCD_ADDRESS);
		delayMs(2);
	}
}


void lcd_printStr(const char str[]){
	while(*str){
		lcd_send_data(*str++);
	}
}

void lcd_LinePicker(uint8_t line){
	if(line<=1){
		lcd_send_cmd(0x80);
	}
	else{
		lcd_send_cmd(0xC0);
	}
}
void lcd_clear(){
	lcd_send_cmd(CLEARSCREEN);
}
