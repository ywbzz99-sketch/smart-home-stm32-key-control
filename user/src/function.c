#include "includes.h"


/********************************
函数名：Menu_init
函数参数：无
函数返回值：无
函数功能： 初始界面菜单显示函数
*********************************/
void Menu_init(void)
{
	 LCD_Disstring(40,0,"步进电机");
	 LCD_Disstring(40,2,"直流电机");
	 LCD_Disstring(40,4,"RGB彩灯");
	 LCD_Disstring(40,6,"温湿度");
	 
}

/********************************
函数名：Key_Contorl_flag
函数参数：无
函数返回值：int flag 
   返回哪种操作的标志
函数功能： 按键控制光标显示位置函数
*********************************/
int  Key_Contorl_flag(void)
{
	  int keyval=0;
	  static int i=0;
	  keyval= Get_keyvalue();
	  if(keyval==1)
		{
			OLED_clearAny(0,40,i ,i+2);
			i+=2;
			if(i>6)
			{
				i=0;
			}
		}
		else if(keyval==2)
		{
			OLED_clearAny(0,40,i ,i+2);
			i-=2;
			if(i<0)
			{
				i=6;
			}
		}
		else if(keyval==3)
		{
			 return i;
		}
		
		LCD_DisPic(0,i,40,16 , pic1);		
}

int step_flag=-1;// 转动标志
/********************************
函数名：Step_KeyContorl
函数参数：无
函数返回值：无
函数功能： 按键控制步进电机操作函数
*********************************/
void Step_KeyContorl(void)
{
	int keyval=0;
	LCD_Disstring(40,0,"KEY1: LEFT");
	LCD_Disstring(40,2,"KEY2: RIGHT");
	LCD_Disstring(40,4,"KEY3: STOP");
	while(1)
	{	
	  keyval= Get_keyvalue();
	  if(keyval==1)
		{
		    step_flag=LEFT_MODE;
		}
		else if(keyval==2)
		{
			step_flag=RIGHT_MODE;
		}
		else if(keyval==3)
		{
			 step_flag=STOP_MODE;
			 return ;
		}
	}
}

/********************************
函数名：Moter_KeyContorl
函数参数：无
函数返回值：无
函数功能： 按键控制直流电机操作函数
*********************************/
void Moter_KeyContorl(void)
{
	int keyval=0;
	u16 speed =10; 
	LCD_Disstring(8,0,"KEY1: ZHENG_RUN");
	LCD_Disstring(8,2,"KEY2: FAN_RUN");
	LCD_Disstring(8,4,"KEY3: STOP");
	while(1)
	{	
	   keyval= Get_keyvalue();
	   if(keyval==1)//KEY1 按下
		 {
				 MOTOR_Control(ZHENG_RUN,speed+=10);
		 }
		 if(keyval==2)//KEY2 按下
		 {
				 MOTOR_Control(FAN_RUN, speed+=10);
		 }
		 if(keyval==3)//KEY3 按下
		 {
				 MOTOR_Control(STOP, 0); 
			   return ;
		 }
		 if(speed >=1000)
				 speed =0; 
	}
}

/********************************
函数名：RGB_KeyContorl
函数参数：无
函数返回值：无
函数功能： 按键控制RGB操作函数
*********************************/
void RGB_KeyContorl(void)
{
	int keyval=0;
	u8 r=100,g=100,b=100; 
  LCD_Disstring(8,0,"KEY1: 色彩增加");
	LCD_Disstring(8,2,"KEY2: 色彩减弱");
	LCD_Disstring(8,4,"KEY3: STOP");
	while(1)
	{	
	   keyval= Get_keyvalue();
	   if(keyval==1)//KEY1 按下
		 {
				 r+=20;
         g+=20;
         b+=20;			 
		 }
		 if(keyval==2)//KEY2 按下
		 {
				 r-=20;
         g-=20;
         b-=20;		
		 }
		 if(keyval==3)//KEY3 按下
		 {
				RGB_Color_Control(100 , 48, 10 );//关闭灯
			
			   return ;
		 }
		 RGB_Color_Control(r , g, b );
		 Delay_ms(500);
	}
}
/********************************
函数名：DHT11_KeyContorl
函数参数：无
函数返回值：无
函数功能： 按键控制温湿度显示函数
*********************************/
void DHT11_KeyContorl(void)
{
	int ret=0;
	u8 buf1[30]={0};
	u8 buf2[30]={0};
	float temp, humi;


	while(1)
	{
		ret =Get_DHT11_Data(&temp,&humi);
		if(ret==0)
		{
			sprintf(buf1,"温度:%.2f  ",temp);
			sprintf(buf2,"湿度:%.2f",humi);
			LCD_Disstring(20,1,buf1);
			LCD_Disstring(20,3,buf2);
		}
		if((KEY1==1) ||(KEY2==0)||(KEY3==0))//KEY 按下
		{
			return ;
		}
		Delay_ms(500);
	
	}

}

