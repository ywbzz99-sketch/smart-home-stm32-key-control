#ifndef RGB_H
#define RGB_H


//Cin 每 RGB_CLK 每 PB8
#define RGB_CLK_H  GPIO_SetBits(GPIOB, GPIO_Pin_8)
#define RGB_CLK_L  GPIO_ResetBits(GPIOB, GPIO_Pin_8)


//Din 每 RGB_DATA 每 PB9
#define GRB_data_H  GPIO_SetBits(GPIOB, GPIO_Pin_9)
#define GRB_data_L  GPIO_ResetBits(GPIOB, GPIO_Pin_9)


void RGB_LED_Pin_Init(void);
void RGB_Color_Control(u8 r,u8 g,u8 b);
u32 Make_32bit_Color_Data(u8 r,u8 g,u8 b);
void  RGB_init(void);


#endif
