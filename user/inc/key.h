#ifndef KEY_H
#define KEY_H

//uint8_t GPIO_ReadInputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
//KEY1   PA0   按下 1 


#define KEY1  GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0)
//KEY2   PA8   按下 0
#define KEY2  GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_8)
//KEY3   PB10  按下 0 
#define KEY3  GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_10)
void  KEY_init(void);
int Get_keyvalue(void);

#endif
