#include "includes.h"

/*

KEY1   PA0   按下 1 
KEY2   PA8   按下 0
KEY3   PB10  按下 0 
初始化函数 
void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct);
外设时钟使能
void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);
*/

void  KEY_init(void)
{
	 GPIO_InitTypeDef GPIO_InitStruct1;// 定义结构体变量
	 // 开时钟
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB, ENABLE);
	 // 配置管脚
	 // 结构体变量成员赋值
	 GPIO_InitStruct1.GPIO_Pin =GPIO_Pin_0|GPIO_Pin_8;
	 GPIO_InitStruct1.GPIO_Mode =GPIO_Mode_IN_FLOATING; 
	 GPIO_Init(GPIOA, &GPIO_InitStruct1);
	
	 GPIO_InitStruct1.GPIO_Pin =GPIO_Pin_10 ;
	 GPIO_InitStruct1.GPIO_Mode =GPIO_Mode_IN_FLOATING; 
	 GPIO_Init(GPIOB, &GPIO_InitStruct1);
	
}

/**********************************
函数名：Get_keyvalue
函数参数：无
函数返回值：得到的按键值
函数功能：得到按键值
***********************************/
int Get_keyvalue(void)
{
	 if(KEY1==1)
	 {
		 while(KEY1==1);
		 return 1;
	 }
	 else if(KEY2==0)
	 {
		 while(KEY2==0);
		 return 2;
	 }
	 else if(KEY3==0)
	 {
		 while(KEY3==0);
		 return 3;
	 }
	 else
		 return 0;
	 
}


