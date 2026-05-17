#include "includes.h"

/*

初始化函数 
void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct);
外设时钟使能
void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);
*/

void  LED_init(void)
{
	 GPIO_InitTypeDef GPIO_InitStruct1;// 定义结构体变量
	 // 开时钟
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB, ENABLE);
	 // 配置管脚
	 // 结构体变量成员赋值
	 GPIO_InitStruct1.GPIO_Pin =GPIO_Pin_11;
	 GPIO_InitStruct1.GPIO_Speed =GPIO_Speed_50MHz;
	 GPIO_InitStruct1.GPIO_Mode =GPIO_Mode_Out_PP; 
	 GPIO_Init(GPIOA, &GPIO_InitStruct1);
	
	 GPIO_InitStruct1.GPIO_Pin =GPIO_Pin_11 | GPIO_Pin_14;
	 GPIO_InitStruct1.GPIO_Speed =GPIO_Speed_50MHz;
	 GPIO_InitStruct1.GPIO_Mode =GPIO_Mode_Out_PP; 
	 GPIO_Init(GPIOB, &GPIO_InitStruct1);
	
	
}