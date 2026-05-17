#include "includes.h"

/*
void SysTick_CLKSourceConfig(uint32_t SysTick_CLKSource)
*/

/********************************
函数名：   Delay_ms
函数参数： int x_ms
函数返回值：无
函数功能：毫秒延时
*********************************/
void Delay_ms(int x_ms)
{
	// 设置时钟源
	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
	//设置重装载值
	SysTick->LOAD = 9000*x_ms;
	SysTick->VAL =0;       //重装载
	//打开计数器
	SysTick->CTRL |= (1<<0);
	//等待计数完成
	while( !(SysTick->CTRL & (1<<16)) );
	//关闭计数器
	SysTick->CTRL &=~(1<<0);
}
/********************************
函数名：   Delay_us
函数参数： int x_us
函数返回值：无
函数功能：微秒延时
*********************************/
void Delay_us(int x_us)
{
	// 设置时钟源
	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
	//设置重装载值
	SysTick->LOAD = 9*x_us;
	SysTick->VAL =0;       //重装载
	//打开计数器
	SysTick->CTRL |= (1<<0);
	//等待计数完成
	while( !(SysTick->CTRL & (1<<16)) );
	//关闭计数器
	SysTick->CTRL &=~(1<<0);
}


