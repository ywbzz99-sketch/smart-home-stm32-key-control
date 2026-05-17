#ifndef  DHT11_H
#define  DHT11_H



#define SEND_DATA_H GPIO_SetBits(GPIOB, GPIO_Pin_3)
#define SEND_DATA_L GPIO_ResetBits(GPIOB, GPIO_Pin_3)
 
#define REV_DATA  GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_3)
void DATA_OUTPUT(void);
void DATA_OUTPUT(void);
void DHT11_Pin_Init(void);
u8 Get_DHT11_Data(float* temp,float* humi);

#endif 
