#include "includes.h"

/*

初始化函数 
void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct);
外设时钟使能
void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);
*/
/*
Din – RGB_DATA – PB9
Cin – RGB_CLK – PB8
*/
void  RGB_init(void)
{
	 GPIO_InitTypeDef GPIO_InitStruct1;// 定义结构体变量
	 // 开时钟
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	 // 配置管脚
	 // 结构体变量成员赋值
	
	 GPIO_InitStruct1.GPIO_Pin =GPIO_Pin_8 | GPIO_Pin_9;
	 GPIO_InitStruct1.GPIO_Speed =GPIO_Speed_50MHz;
	 GPIO_InitStruct1.GPIO_Mode =GPIO_Mode_Out_PP; 
	 GPIO_Init(GPIOB, &GPIO_InitStruct1);
	
}



/*****************************
函数名：Make_32bit_Color_Data
函数参数：无
函数返回值：无
函数功能：RGB颜色灰度数据
函数描述：
  
*****************************/
u32 Make_32bit_Color_Data(u8 r,u8 g,u8 b) 
{                                        
	u32 temp=0;
	
	temp |=(u32)0x3<<30; //2个标志位1
	temp |= (((~b)&0xc0)>>6)<<28;  //temp |= ((~b)&0xc0)<<22;
	temp |= (((~g)&0xc0)>>6)<<26;	 //temp |= ((~g)&0xc0)<<20;	
	temp |= (((~r)&0xc0)>>6)<<24;	 //temp |= ((~r)&0xc0)<<18;	
	temp |= b<<16;
	temp |= g<<8;
	temp |= r<<0;
	
	return temp;
}

/*****************************
函数名：RGB_Send_32bit_Data
函数参数：u32 data  灰度数据
函数返回值：无
函数功能：RGB颜色灰度数据 时序传递 
函数描述：
  数据先于时钟--高位在前
*****************************/
void RGB_Send_32bit_Data(u32 data)
{
	u8 i;
	for(i=0;i<32;i++)
	{
		
		if(data&(0x80000000>>i))//准备一位数据   
		{
			  GRB_data_H;
		}
		else
		{
			  GRB_data_L;
		}	
		RGB_CLK_L;//CLK产生上升沿
		Delay_us(1);
		RGB_CLK_H;//CLK产生上升沿
		Delay_us(1);
	}
}


/*****************************
函数名：RGB_Color_Control
函数参数：u8 r,u8 g,u8 b 颜色值
函数返回值：无
函数功能：实现开发板对应RGB灯的颜色显示
函数描述：

*****************************/
void RGB_Color_Control(u8 r,u8 g,u8 b)
{
	u32 color_data;
	// 得到颜色值
	color_data= Make_32bit_Color_Data(r,g,b) ;
	// 先传入32个0 起始振
	RGB_Send_32bit_Data(0);
	// 在传入32位灰度数据 
	RGB_Send_32bit_Data(color_data);
	
}