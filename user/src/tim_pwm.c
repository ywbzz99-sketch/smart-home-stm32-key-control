#include "includes.h"

/*
GPIO_PinRemapConfig 改变指定管脚的映射
TIM_TimeBaseInit 根据 TIM_TimeBaseInitStruct 中指定的参数初始化 TIMx 的时间基数单位

TIM_OC4Init(TIM_TypeDef* TIMx, TIM_OCInitTypeDef* TIM_OCInitStruct)
void TIM_SetCompare4(TIM_TypeDef* TIMx, u16 Compare4)
TIM_OC2PreloadConfig
*/

void TIM_Pwm_init(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct1;
	TIM_OCInitTypeDef  TIM_OCInitStruct1;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseInitStruct1;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB|RCC_APB2Periph_AFIO, ENABLE);
	// 把tim2_ch4从PA3 重映射到 PB11
	GPIO_PinRemapConfig(GPIO_FullRemap_TIM2, ENABLE);
	
	
	// 把 PB11配置成 tim2_ch4 功能
	GPIO_InitStruct1.GPIO_Pin =GPIO_Pin_11;
	GPIO_InitStruct1.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_InitStruct1.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_Init(GPIOB, &GPIO_InitStruct1);

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	//初始化定时器
	TIM_TimeBaseInitStruct1.TIM_Prescaler =0;
	TIM_TimeBaseInitStruct1.TIM_CounterMode =TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct1.TIM_Period=900;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct1);
	// tim2_ch4 PWM输出通道配置
	TIM_OCInitStruct1.TIM_OCMode =TIM_OCMode_PWM1;
	TIM_OCInitStruct1.TIM_OutputState=TIM_OutputState_Enable;
	TIM_OCInitStruct1.TIM_OCPolarity =TIM_OCPolarity_High;
	TIM_OC4Init(TIM2, &TIM_OCInitStruct1);
	TIM_OC2PreloadConfig(TIM2, TIM_OCPreload_Enable); //使能预装载寄存器
	// 设置比较值
	TIM_SetCompare4(TIM2, 50);
	//使能定时器
	TIM_Cmd(TIM2,ENABLE);
}