#include "includes.h"



/*
TIM_TimeBaseInit 根据 TIM_TimeBaseInitStruct 中指定的参数初始化 TIMx 的时间基数单位
TIM_Cmd 使能或者失能 TIMx 外设
TIM_ITConfig 使能或者失能指定的 TIM 中断

TIM_GetITStatus 检查指定的 TIM 中断发生与否
TIM_ClearFlag 清除 TIMx 的待处理标志位

72M 时钟 
*/
void TIM2_init(u16 arr,u16 psc)
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseInitStruct1;
	NVIC_InitTypeDef  NVIC_InitStruct1;
	//外设时钟使能
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	//初始化定时器
	TIM_TimeBaseInitStruct1.TIM_Prescaler =psc;
	TIM_TimeBaseInitStruct1.TIM_CounterMode =TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct1.TIM_Period=arr;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct1);
	//使能中断
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	
	NVIC_InitStruct1.NVIC_IRQChannel  =TIM2_IRQn;
	NVIC_InitStruct1.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct1.NVIC_IRQChannelSubPriority=2;
	NVIC_InitStruct1.NVIC_IRQChannelCmd =ENABLE;
	NVIC_Init(&NVIC_InitStruct1);
	
	//使能定时器
	TIM_Cmd(TIM2,ENABLE);
}




