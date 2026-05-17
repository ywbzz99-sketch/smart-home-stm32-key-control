#include "includes.h"


/*
函数功能：OELD控制器初始化
参数说明：
注意事项：
*/
void OLED_Init(void)
{
	SPI2_init();
	OLED_pin_init();//管脚初始化
	//复位
	RES_H;
  Delay_ms(100);
  RES_L;
  Delay_ms(100);
  RES_H;
  Delay_ms(100); 
	
  OLED_WR_Byte(OLED_CMD,0xAE); //关闭显示
  OLED_WR_Byte(OLED_CMD,0xD5); //设置时钟分频因子,震荡频率
  OLED_WR_Byte(OLED_CMD,80);   //[3:0],分频因子;[7:4],震荡频率
  OLED_WR_Byte(OLED_CMD,0xA8); //设置驱动路数
  OLED_WR_Byte(OLED_CMD,0X3F); //默认0X3F(1/64)
  OLED_WR_Byte(OLED_CMD,0xD3); //设置显示偏移
  OLED_WR_Byte(OLED_CMD,0X00); //默认为0

  OLED_WR_Byte(OLED_CMD,0x40); //设置显示开始行 [5:0],行数.

  OLED_WR_Byte(OLED_CMD,0x8D); //电荷泵设置
  OLED_WR_Byte(OLED_CMD,0x14); //bit2，开启/关闭
  OLED_WR_Byte(OLED_CMD,0x20); //设置内存地址模式
  OLED_WR_Byte(OLED_CMD,0x02); //[1:0],00，列地址模式;01，行地址模式;10,页地址模式;默认10;
  OLED_WR_Byte(OLED_CMD,0xA1); //段重定义设置,bit0:0,0->0;1,0->127;
  OLED_WR_Byte(OLED_CMD,0xC8); //设置COM扫描方向;bit3:0,普通模式;1,重定义模式 COM[N-1]->COM0;N:驱动路数
  OLED_WR_Byte(OLED_CMD,0xDA); //设置COM硬件引脚配置
  OLED_WR_Byte(OLED_CMD,0x12); //[5:4]配置

  OLED_WR_Byte(OLED_CMD,0x81); //对比度设置
  OLED_WR_Byte(OLED_CMD,0xEF); //1~255;默认0X7F (亮度设置,越大越亮)
  OLED_WR_Byte(OLED_CMD,0xD9); //设置预充电周期
  OLED_WR_Byte(OLED_CMD,0xf1); //[3:0],PHASE 1;[7:4],PHASE 2;
  OLED_WR_Byte(OLED_CMD,0xDB); //设置VCOMH 电压倍率
  OLED_WR_Byte(OLED_CMD,0x30); //[6:4] 000,0.65*vcc;001,0.77*vcc;011,0.83*vcc;

  OLED_WR_Byte(OLED_CMD,0xA4); //全局显示开启;bit0:1,开启;0,关闭;(白屏/黑屏)
  OLED_WR_Byte(OLED_CMD,0xA6); //设置显示方式;bit0:1,反相显示;0,正常显示
  OLED_WR_Byte(OLED_CMD,0xAF); //开启显示
	
	OLED_CLear(0x00);//清屏
}

//OLED引脚初始化
//OLED_CS			PB7
//OLED_RES		PB6
//OLED_D/C		PB12
void OLED_pin_init(void)
{
	//定义GPIO核心结构体变量
	GPIO_InitTypeDef gpio_InitStruct;
	//激活GPIOB时钟
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOB,ENABLE);   

	//分别配置PB7、PB6、PB12 推挽输出
	gpio_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP ;
	gpio_InitStruct.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_12;
	gpio_InitStruct.GPIO_Speed = GPIO_Speed_10MHz ;
	GPIO_Init (GPIOB, &gpio_InitStruct);
	
	//CS 和RES初始输出高电平
	GPIO_SetBits (GPIOB, GPIO_Pin_6 | GPIO_Pin_7);
}

//往OLED写入一个字节
//若opt == 0，表示传入命令
//若opt == 1，表示传入数据
void OLED_WR_Byte(u8 opt,u8 data)
{
	//拉低CS，选中芯片
	CS_L;
	//根据参数，决定传入内容
	if(opt)
	{
		DC_H;
	}
	else
	{
		DC_L;
	}
	//传入内容
	SPI2_SendByte(data);
	//CS拉高，释放芯片
	CS_H;
}


/*
函数功能：OLED清屏
参数说明：
注意事项：
*/
void OLED_CLear(u8 data)
{
	u8 i,j;
	for(i=0;i<8;i++)
	{
		//设置页地址
		OLED_WR_Byte(OLED_CMD,0xB0+i);
		//设置列地址
		OLED_WR_Byte(OLED_CMD,0x10);//高位
		OLED_WR_Byte(OLED_CMD,0x00);//低位
		for(j=0;j<128;j++)
		{
			OLED_WR_Byte(OLED_DATA,data);
		}
	}
}



/*********************
函数名：OLED_clearAny
函数参数：
char x_star x_end  列起始   行结束   0--127
char y_star y_end  行起始   列结束     0---7  
函数功能：

*****************/
void OLED_clearAny(char x_star,char x_end,char y_star ,char y_end)  
{  
	u8 i,n;		    
	for(i=y_star;i<y_end;i++)  //8页
	{  
		OLED_WR_Byte (OLED_CMD,0xb0+i);    //设置页地址（0~7）
		//从第0列开始
		OLED_WR_Byte(OLED_CMD, ((x_star&0xf0)>>4)|0x10);//设置显示位置—列高地址
	  OLED_WR_Byte(OLED_CMD,(x_star&0x0f));   
		for(n=x_star; n<=x_end; n++)
		{
			OLED_WR_Byte(OLED_DATA,0); 
		}
	} 
}    
/******************************
* 函数名    ：   OLED_setPos
* 功能描述  ：  设置光标
* 参数说明  ：  
X: 列坐标  0----127
Y: 页坐标  0----7
* 返回值说明：   none                   
************************************/
void OLED_setPos(unsigned char x, unsigned char y) 
{ 
	
	OLED_WR_Byte(OLED_CMD,0xb0+y); //设置页地址
	OLED_WR_Byte(OLED_CMD, ((x&0xf0)>>4)|0x10);//设置显示位置—列高地址
	OLED_WR_Byte(OLED_CMD,(x&0x0f)); 
}  


/********************************************************************
函数名：LCD_Dis16x16hz
函数参数：
      u8 x_start        u8 y_start         u8 *str
      列开始位置     起始页开始位置        汉字字模数组
函数返回值：无
函数功能：显示16*16的汉字
y_start :范围 0--7
x_start：范围 0---127
占2页空间,每页16列
*********************************************************************/
void  LCD_Dis16x16hz(u8 x_start,u8 y_start,u8 *str)
{
	u8 i;
	//第一页 
	OLED_setPos(x_start,y_start);	//设置起始位置光标
	for(i=0;i<16;i++)
	{
			OLED_WR_Byte(OLED_DATA,*str++);
	}	
	//第二页
	OLED_setPos(x_start,y_start+1);	
	for(i=0;i<16;i++)
	{	
		OLED_WR_Byte(OLED_DATA,*str++);
		
	}		
}

/********************************************************************
函数名：LCD_Dis24x24hz
函数参数：
      u8 x_start        u8 y_start         u8 *str
      列开始位置     起始页开始位置        汉字字模数组
函数返回值：无
函数功能：显示24*24的汉字
y_start :范围 0--7
x_start：范围 0---127
占3页空间,每页24列
*********************************************************************/
void  LCD_Dis24x24hz(u8 x_start,u8 y_start,u8 *str)
{
	u8 i;
	//第一页
	OLED_setPos(x_start,y_start);	//设置起始位置光标 
	for(i=0;i<24;i++)
	{
			OLED_WR_Byte(OLED_DATA,*str++);		
	}	
	//第二页
	OLED_setPos(x_start,y_start+1);	
	for(i=0;i<24;i++)
	{	
		OLED_WR_Byte(OLED_DATA,*str++);
	}		
	//第三页
	OLED_setPos(x_start,y_start+2);	
	for(i=0;i<24;i++)
	{	
		OLED_WR_Byte(OLED_DATA,*str++);		
	}		
}
/********************************************************************
函数名：LCD_Dis32x32hz
函数参数：
      u8 x_start        u8 y_start         u8 *str
      列开始位置     起始页开始位置        汉字字模数组
函数返回值：无
函数功能：显示32*32的汉字
y_start :范围 0--7
x_start：范围 0---127
占4页空间,每页32列
*********************************************************************/
void  LCD_Dis32x32hz(u8 x_start,u8 y_start,u8 *str)
{
	u8 i;
	//第一页
	OLED_setPos(x_start,y_start);	//设置起始位置光标 
	for(i=0;i<32;i++)
	{
			OLED_WR_Byte(OLED_DATA,*str++);		
	}	
	//第二页
	OLED_setPos(x_start,y_start+1);	
	for(i=0;i<32;i++)
	{	
		OLED_WR_Byte(OLED_DATA,*str++);	
	}		
	//第三页
	OLED_setPos(x_start,y_start+2);	
	for(i=0;i<32;i++)
	{	
		OLED_WR_Byte(OLED_DATA,*str++);		
	}	
  //第四页
	OLED_setPos(x_start,y_start+3);	
	for(i=0;i<32;i++)
	{	
		OLED_WR_Byte(OLED_DATA,*str++);		
	}		
}



/********************************************************************
函数名：LCD_DisPic
函数参数：
      u8 x_start        u8 y_start     u8 width        u8 high      u8 *str
      列开始位置       起始页开始位置    图片宽度       图片高度     图片数组
函数返回值：无
函数功能：显示任意大小的图片
最大尺寸  :128 *64
 宽度范围<=128
 高度范围 <=64 保证高度是8的倍数
*********************************************************************/
void LCD_DisPic(u8 x_start ,u8 y_start,u8 width,u8 high , u8 *str)
{
	int i,j;
	for(i=y_start;i<(high-1)/8+y_start+1;i++)//页数
	{
		OLED_setPos(x_start,i);//每换一页设置光标
    for(j=0;j<width;j++)//每页的列数
		{      
			OLED_WR_Byte(OLED_DATA,*str++);	    	
		}
	}
}



/********************************************************************
函数名：LCD_Dis16x16ch
函数参数：
      u8 x_start        u8 y_start         u8 *str
      列开始位置     起始页开始位置        字符字模数组
函数返回值：无
函数功能：显示16*16的字符
y_start :范围 0--7
x_start：范围 0---127
占2页空间,每页8列
*********************************************************************/
void  LCD_Dis16x16ch(u8 x_start,u8 y_start,u8 *str)
{
	u8 i;
	//第一页 
	OLED_setPos(x_start,y_start);	//设置起始位置光标
	for(i=0;i<8;i++)
	{
			OLED_WR_Byte(OLED_DATA,*str++);		
	}	
	//第二页
	OLED_setPos(x_start,y_start+1);	
	for(i=0;i<8;i++)
	{	
		 OLED_WR_Byte(OLED_DATA,*str++);	
	}		
}

/********************************************************************
函数名：LCD_Dis24x24ch
函数参数：
      u8 x_start        u8 y_start         u8 *str
      列开始位置     起始页开始位置        字符字模数组
函数返回值：无
函数功能：显示24*24的字符
y_start :范围 0--7
x_start：范围 0---127
占3页空间,每页12列
*********************************************************************/
void  LCD_Dis24x24ch(u8 x_start,u8 y_start,u8 *str)
{
	u8 i;
	//第一页 
	OLED_setPos(x_start,y_start);	//设置起始位置光标
	for(i=0;i<12;i++)
	{
			OLED_WR_Byte(OLED_DATA,*str++);		
	}	
	//第二页
	OLED_setPos(x_start,y_start+1);	
	for(i=0;i<12;i++)
	{	
		OLED_WR_Byte(OLED_DATA,*str++);	
	}		
	//第三页
	OLED_setPos(x_start,y_start+2);	
	for(i=0;i<12;i++)
	{	
		OLED_WR_Byte(OLED_DATA,*str++);	
	}		
}

/********************************************************************
函数名：LCD_Dis32x32ch
函数参数：
      u8 x_start        u8 y_start         u8 *str
      列开始位置     起始页开始位置        字符字模数组
函数返回值：无
函数功能：显示32*32的字符
y_start :范围 0--7
x_start：范围 0---127
占4页空间,每页16列
*********************************************************************/
void  LCD_Dis32x32ch(u8 x_start,u8 y_start,u8 *str)
{
	u8 i;
	//第一页 
	OLED_setPos(x_start,y_start);	//设置起始位置光标
	for(i=0;i<16;i++)
	{
			OLED_WR_Byte(OLED_DATA,*str++);			
	}	
	//第二页
	OLED_setPos(x_start,y_start+1);	
	for(i=0;i<16;i++)
	{	
		OLED_WR_Byte(OLED_DATA,*str++);	
	}		
	//第三页
	OLED_setPos(x_start,y_start+2);	
	for(i=0;i<16;i++)
	{	
		OLED_WR_Byte(OLED_DATA,*str++);	
	}	
  //第四页
	OLED_setPos(x_start,y_start+3);	
	for(i=0;i<16;i++)
	{	
		OLED_WR_Byte(OLED_DATA,*str++);	
	}		
}


/********************************************************************
函数名：LCD_Disstring
函数参数：
    u8 x_start        u8 y_start           u8 *str
       列开始位置     起始页开始位置        字符串数组
函数返回值：无
函数功能：显示字符串：汉字&字符组合
*********************************************************************/
void LCD_Disstring(u8 x_start,u8 y_start,u8 *str)
{
	u16 i;
	while(*str !='\0')//字符串不结束
	{
		//汉字 汉字在内存中以GB2312存储，一个汉字占
		//两个字节，每个字节都大于 0xa0
		if(*str >0xa0 && *(str+1)>0xa0)//判断显示的是汉字
		{
			//在自定义的字符库中查找字符
			for(i=0;i<strlen(hz_index);i+=2)
			{
				 //判断要显示的字符是否存在 在 字库中存在
				 if(*str ==hz_index[i]  && *(str+1) ==hz_index[i+1])
				 {
					 //调用汉字显示函数
					 LCD_Dis16x16hz(x_start,y_start,&hz_table[i*16]);
					 //显示后，不需要接着查找
					 break;
				 }
			}
			str +=2;
			
			x_start +=16;//自己调整间隔 最小16
			if(x_start>127)
			{
				y_start +=2;  //行显示
				x_start =0;   //列显示
			}
		}
		//字符  字符在内存中以ASCLL存储，一个字符占
		//一个字节，常用字符 从 空格---取反 ' ' --'~'  32---126
		if(*str >=' ' && *str <='~')  //显示的是字符
		{
			//在自定义的字符库中查找字符
			for(i=0;i<strlen(ch_index);i++)
			{
				 //判断要显示的字符是否存在
				 if(*str ==ch_index[i])
				 {
					 //调用字符显示函数
					 LCD_Dis16x16ch( x_start, y_start,&ch_table[i*16]);
					 //显示后，不需要接着查找
					 break;
				 }
			}
			str ++;	
			x_start +=8;//自己调整间隔
			if(x_start>127)
			{
				y_start +=2;
				x_start =0;
			}
		}
	}
}
