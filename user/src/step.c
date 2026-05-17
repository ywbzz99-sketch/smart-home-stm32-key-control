#include "includes.h"

/*

初始化函数 
void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct);
外设时钟使能
void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);
*/


/*
PA7     A+
PA6     A-
PA5     B+
PA4     B-

*/
void  Step_init(void)
{
	 GPIO_InitTypeDef GPIO_InitStruct1;// 定义结构体变量
	 // 开时钟
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	 // 配置管脚
	 // 结构体变量成员赋值
	 GPIO_InitStruct1.GPIO_Pin =GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7;
	 GPIO_InitStruct1.GPIO_Speed =GPIO_Speed_50MHz;
	 GPIO_InitStruct1.GPIO_Mode =GPIO_Mode_Out_PP; 
	 GPIO_Init(GPIOA, &GPIO_InitStruct1);
	
	 // 刚开始全部输出低电平
	 GPIO_ResetBits(GPIOA, GPIO_Pin_4);
	 GPIO_ResetBits(GPIOA, GPIO_Pin_5);
	 GPIO_ResetBits(GPIOA, GPIO_Pin_6);
	 GPIO_ResetBits(GPIOA, GPIO_Pin_7);
}


/*
更新节拍函数
参数说明：LEFT_MODE/RIGHT_MODE
*/
void RunStepMotor(u8 run_mode)
{
	static u8 cnt=0;
	
	cnt++;
	if(RIGHT_MODE==run_mode)//从左到右  12341234....
	{
		switch(cnt)
		{
			case 1:BAT1;break;
			case 2:BAT2; break;
			case 3:BAT3; break;
			case 4:BAT4; break;
			default :break;
		}
	}
	else if(LEFT_MODE==run_mode)//从右往左   43214321....
	{
		switch(cnt)
		{
			case 1:BAT4; break;
			case 2:BAT3; break;
			case 3:BAT2; break;
			case 4:BAT1; break;
			default :break;
		}
		
	}
	else if(STOP_MODE==run_mode)// 停止
	{
		StopStepMotor();
	}

	cnt=cnt%4;		
}
void StopStepMotor(void)
{
	  // 刚开始全部输出低电平
	 GPIO_ResetBits(GPIOA, GPIO_Pin_4);
	 GPIO_ResetBits(GPIOA, GPIO_Pin_5);
	 GPIO_ResetBits(GPIOA, GPIO_Pin_6);
	 GPIO_ResetBits(GPIOA, GPIO_Pin_7);
}
//中断服务函数
void  TIM2_IRQHandler(void)
{	 
	 if(TIM_GetITStatus(TIM2, TIM_IT_Update)==SET)
	 {
		  // 清除中断标志
		 TIM_ClearFlag(TIM2, TIM_FLAG_Update);
     RunStepMotor(step_flag);		 
	 }
}