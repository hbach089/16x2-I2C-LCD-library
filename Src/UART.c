
#include "UART.h"


//Initialize USART peripheral
void USART_init(USART_TypeReg*USARTx){
	USART_RCC_CLK_ENABLE(RCC_USART2EN);

	//BAUD RATE divMantissa:
	uint16_t usart_mantissa=0x8;
	uint16_t usart_fraction=0xB;

	// Baud Rate of 115200 and Clock of 16Mhz
	USARTx->BRR=(usart_mantissa<<4 | usart_fraction<<0);
	USARTx->CR1=USART_CR1_RE|USART_CR1_TE|USART_CR1_UE;
}

//Read from USART
uint8_t USART_read(USART_TypeReg*USARTx){
	uint8_t data;

	while(!(USARTx->SR & USART_SR_RXNE));
	data=USARTx->DR;

	return data;
}

//Write to USART
void USART_write(USART_TypeReg*USARTx,uint8_t data){

//	if(data=='\r'){
//		uint8_t t[2];
//		sprintf(t,"\n\r");
//		for(uint8_t i=0;i<strlen(t);i++){
//			while(!(USARTx->SR & USART_SR_TXE));
//			USARTx->DR=t[i];
//		}
//	}

	while(!(USARTx->SR & USART_SR_TXE));
	USARTx->DR=data;
	while(!(USARTx->SR & USART_SR_TC));
}
