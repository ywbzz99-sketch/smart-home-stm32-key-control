#include "includes.h"

void DATA_OUTPUT(void)
{
	 GPIO_InitTypeDef GPIO_InitStruct1;// 定义结构体变量
	// 配置管脚
	 // 结构体变量成员赋值
	 GPIO_InitStruct1.GPIO_Pin =GPIO_Pin_3 ;
	 GPIO_InitStruct1.GPIO_Speed =GPIO_Speed_50MHz;
	 GPIO_InitStruct1.GPIO_Mode =GPIO_Mode_Out_PP; // 开漏输出
	 GPIO_Init(GPIOB, &GPIO_InitStruct1);
}

void DATA_INPUT(void)
{
	 GPIO_InitTypeDef GPIO_InitStruct1;// 定义结构体变量
	 // 配置管脚
	 // 结构体变量成员赋值
	 GPIO_InitStruct1.GPIO_Pin =GPIO_Pin_3 ;
	 GPIO_InitStruct1.GPIO_Mode =GPIO_Mode_IN_FLOATING; // 开漏输出
	 GPIO_Init(GPIOB, &GPIO_InitStruct1);
}

/*
DHT11管脚初始化
*/
void DHT11_Pin_Init(void)
{	
	 GPIO_InitTypeDef GPIO_InitStruct1;// 定义结构体变量
	 
	 
	//激活GPIOB、AFIO时钟
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_AFIO | RCC_APB2Periph_GPIOB, ENABLE);
	//取消SWJ的JTRST的映射
	GPIO_PinRemapConfig (GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	
	// 配置管脚
	 // 结构体变量成员赋值
	 GPIO_InitStruct1.GPIO_Pin =GPIO_Pin_3;
	 GPIO_InitStruct1.GPIO_Speed =GPIO_Speed_50MHz;
	 GPIO_InitStruct1.GPIO_Mode =GPIO_Mode_Out_OD; 
	 GPIO_Init(GPIOB, &GPIO_InitStruct1);
	
	//传感器上电后，要等待 1s 以越过不稳定状态在此期间无需发送任何指令
	Delay_ms(500);
	Delay_ms(500);
	SEND_DATA_H;//空闲状态
}

/*
主机发送起始信号并结束起始信号
*/
void DHT11_Start(void)
{
	SEND_DATA_L;//发送起始信号
	Delay_ms(18);
	SEND_DATA_H;//结束起始信号
}

/*
主机读取响应
返回值：0表示有响应  1表示无响应
*/
u8 Get_Ack(void)
{
	u8 cnt=0;//超时计数
	while(REV_DATA==1)//等待响应
	{
		Delay_us(2);
		if(++cnt>=25)
		{
			return 1;
		}
	}
	
	while(REV_DATA==0);//等待80us的响应信号结束
	while(REV_DATA==1);//等待80us的高电平结束
	
	return 0;
}

/*
读取DHT11 1个字节数据
*/
u8 Read_DHT11_Byte(void)
{
	u8 i;
	u8 data=0;
	for(i=0;i<8;i++)
	{
		while(REV_DATA==0);//等待50us的低电平时间结束
		Delay_us(40);
		data<<=1;//空出最低位
		if(REV_DATA)
		{
			data |=1;
		}
		while(REV_DATA==1);//如果是数据1，等待70us的高电平时间结束
	}
	
	return data;
}



/*
获取DHT11温湿度值
参数说明：做输出参数，温度和湿度
返回值：0表示数据正确  1表示数据错误  2响应超时
*/
u8 Get_DHT11_Data(float* temp,float* humi)
{
	u8 RH_H,RH_L,TEMP_H,TEMP_L,CHECK;
	
	//DATA_OUTPUT( );//输出方向
	DHT11_Start();
	//DATA_INPUT( );//输入方向	
	SEND_DATA_H;
	if(1==Get_Ack( ))//读取响应
	{
		return 2;
	}
	
	//--------读取数据
	RH_H= Read_DHT11_Byte( );
	RH_L= Read_DHT11_Byte( );
	TEMP_H= Read_DHT11_Byte( );
	TEMP_L= Read_DHT11_Byte( );
	CHECK= Read_DHT11_Byte( );
	
	//结束读取
	//DATA_OUTPUT( );//输出方向
	SEND_DATA_H;
	Delay_us(50);
	
	//判断数据是否正确
	if(CHECK!=((RH_H+RH_L+TEMP_H+TEMP_L)&0xFF))
	{
		return 1;
	}

	*temp=TEMP_H*1.0;
	*temp+=TEMP_L/10.0;
	*humi=RH_H*1.0;
	*humi+=RH_L/10.0;
	
	return 0;
}

