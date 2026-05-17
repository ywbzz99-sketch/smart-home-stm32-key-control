#include "includes.h"

/*
GPIO_EXTILineConfig(uint8_t GPIO_PortSource, uint8_t GPIO_PinSource);
EXTI_Init 根据 EXTI_InitStruct 中指定的参数初始化外设 EXTI 寄存器
EXTI_GetFlagStatus 检查指定的 EXTI 线路标志位设置与否
EXTI_ClearFlag 清除 EXTI 线路挂起标志位
NVIC_PriorityGroupConfig 设置优先级分组：先占优先级和从优先级
NVIC_Init 根据 NVIC_InitStruct 中指定的参数初始化外设 NVIC 寄存器
*/

void  EXIT_init(void)
{
	 EXTI_InitTypeDef  EXTI_InitStruct1;
	 EXTI_InitTypeDef  EXTI_InitStruct2;
	 EXTI_InitTypeDef  EXTI_InitStruct3;
	 NVIC_InitTypeDef  NVIC_InitStruct1;
	 NVIC_InitTypeDef  NVIC_InitStruct2;
	 NVIC_InitTypeDef  NVIC_InitStruct3;
	 KEY_init();
	 NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//中断分组
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);//服用外设时钟
	 //KEY1   PA0   EXTI0 按下 1 
	 GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource0);
	 EXTI_InitStruct1.EXTI_Line =EXTI_Line0;
	 EXTI_InitStruct1.EXTI_Mode =EXTI_Mode_Interrupt;
	 EXTI_InitStruct1.EXTI_Trigger=EXTI_Trigger_Rising;
	 EXTI_InitStruct1.EXTI_LineCmd =ENABLE;
	 EXTI_Init(&EXTI_InitStruct1);
	
	 NVIC_InitStruct1.NVIC_IRQChannel  =EXTI0_IRQn;
	 NVIC_InitStruct1.NVIC_IRQChannelPreemptionPriority=0;
	 NVIC_InitStruct1.NVIC_IRQChannelSubPriority=1;
	 NVIC_InitStruct1.NVIC_IRQChannelCmd =ENABLE;
	 NVIC_Init(&NVIC_InitStruct1);
	 //KEY2   PA8   按下 0
	 GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource8); 
	 EXTI_InitStruct2.EXTI_Line =EXTI_Line8;
	 EXTI_InitStruct2.EXTI_Mode =EXTI_Mode_Interrupt;
	 EXTI_InitStruct2.EXTI_Trigger=EXTI_Trigger_Falling;
	 EXTI_InitStruct2.EXTI_LineCmd =ENABLE;
	 EXTI_Init(&EXTI_InitStruct2);
	 
	 NVIC_InitStruct2.NVIC_IRQChannel  =EXTI9_5_IRQn;
	 NVIC_InitStruct2.NVIC_IRQChannelPreemptionPriority=0;
	 NVIC_InitStruct2.NVIC_IRQChannelSubPriority=2;
	 NVIC_InitStruct2.NVIC_IRQChannelCmd =ENABLE;
	 NVIC_Init(&NVIC_InitStruct2);
	
	 //KEY3   PB10  按下 0 
	 GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource10);
	 EXTI_InitStruct3.EXTI_Line =EXTI_Line10;
	 EXTI_InitStruct3.EXTI_Mode =EXTI_Mode_Interrupt;
	 EXTI_InitStruct3.EXTI_Trigger=EXTI_Trigger_Falling;
	 EXTI_InitStruct3.EXTI_LineCmd =ENABLE;
	 EXTI_Init(&EXTI_InitStruct3);
	 
	 NVIC_InitStruct3.NVIC_IRQChannel  =EXTI15_10_IRQn;
	 NVIC_InitStruct3.NVIC_IRQChannelPreemptionPriority=0;
	 NVIC_InitStruct3.NVIC_IRQChannelSubPriority=3;
	 NVIC_InitStruct3.NVIC_IRQChannelCmd =ENABLE;
	 NVIC_Init(&NVIC_InitStruct3);
}

//中断服务函数

void  EXTI0_IRQHandler(void)
{
	// 清中断标志
	EXTI_ClearFlag(EXTI_Line0);
	LED1_ON;
}

void  EXTI9_5_IRQHandler(void)// 8
{
	if(EXTI_GetFlagStatus(EXTI_Line8)==SET)
	{
		// 清中断标志
	  EXTI_ClearFlag(EXTI_Line8);
		LED2_ON;
	}
}

void  EXTI15_10_IRQHandler(void)
{
	if(EXTI_GetFlagStatus(EXTI_Line10)==SET)
	{
		// 清中断标志
	  EXTI_ClearFlag(EXTI_Line10);
		LED3_ON;
	}
}


