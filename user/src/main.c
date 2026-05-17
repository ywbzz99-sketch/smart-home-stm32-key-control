#include "includes.h"




int main(void)
{
	int flag=-1;
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//中断分组
	// 72M  实现 800us 中断定时
	TIM2_init(800,72);
	Step_init();//步进电机初始化
	StopStepMotor();//电机停止 初始态
	DC_Motor_init();//直流电机初始化
	RGB_init();// RGB初始化
	DHT11_Pin_Init( );//温湿度初始化
	OLED_Init();// 显示屏初始化
	KEY_init(); // 按键初始化
	LCD_Disstring(0,1,"欢迎使用云家居控制系统");
	Delay_ms(1000);
	Delay_ms(1000);
	OLED_CLear(0);
	
	while(1)
	{
		  Menu_init();
		  flag =Key_Contorl_flag();
		  switch(flag)
			{
				case 0: 
					OLED_CLear(0);
					Step_KeyContorl();
				  OLED_CLear(0);
				  break;
				case 2:
					OLED_CLear(0);
					Moter_KeyContorl();
				  OLED_CLear(0);
				  break;
				case 4:
					OLED_CLear(0);
					RGB_KeyContorl();
				  OLED_CLear(0);
				  break;
				case 6:
					OLED_CLear(0);
					DHT11_KeyContorl();
				  OLED_CLear(0);
				  break;
			}
	}
}
