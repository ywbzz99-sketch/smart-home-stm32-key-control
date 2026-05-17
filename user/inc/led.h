#ifndef LED_H
#define LED_H
//PB11
#define LED1_ON   GPIO_SetBits(GPIOB, GPIO_Pin_11);
#define LED1_OFF  GPIO_ResetBits(GPIOB, GPIO_Pin_11);

//PB14
#define LED2_ON   GPIO_SetBits(GPIOB, GPIO_Pin_14);
#define LED2_OFF  GPIO_ResetBits(GPIOB, GPIO_Pin_14);
//PA11
#define LED3_ON   GPIO_SetBits(GPIOA, GPIO_Pin_11);
#define LED3_OFF  GPIO_ResetBits(GPIOA, GPIO_Pin_11);
void  LED_init(void);


#endif
