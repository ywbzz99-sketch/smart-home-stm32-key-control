#ifndef USART1_H
#define USART1_H


void USART1_pin_init(void);
void USART1_init(u32 baud);


//∑¢ÀÕ
void USART1_SendByte(u8 data);
void USART1_SendStr(u8 *str);

//Ω” ’
u8 USART1_ReceiveByte( void);
void USART1_Receivestring(u8 *buf);
#endif
