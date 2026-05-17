#include "includes.h"



/*
USART_Init 根据 USART_InitStruct 中指定的参数初始化外设 USARTx 寄存器
USART_Cmd 使能或者失能 USART 外设
USART_ITConfig 使能或者失能指定的 USART 中断
USART_SendData 通过外设 USARTx 发送单个数据
USART_ReceiveData 返回 USARTx 最近接收到的数据
USART_GetFlagStatus 检查指定的 USART 标志位设置与否
USART_ClearFlag 清除 USARTx 的待处理标志位
USART_GetITStatus 检查指定的 USART 中断发生与否
USART_ClearITPendingBit 清除 USARTx 的中断待处理位
*/

//USART1引脚初始化
//USART1_TX(PA9) , USART1_RX(PA10)
void USART1_pin_init(void)
{
	//定义GPIO核心结构体变量
	GPIO_InitTypeDef gpio_InitStruct;
	//激活GPIOA的时钟
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA, ENABLE);
	//先将PA9配置为推挽复用输出
	gpio_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP ;
	gpio_InitStruct.GPIO_Pin = GPIO_Pin_9 ;
	gpio_InitStruct.GPIO_Speed = GPIO_Speed_10MHz ; 
	GPIO_Init (GPIOA, &gpio_InitStruct);
	//再将PA10配置为浮空输入
	gpio_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING ;
	gpio_InitStruct.GPIO_Pin = GPIO_Pin_10 ;
	gpio_InitStruct.GPIO_Speed = GPIO_Speed_10MHz ; 
	GPIO_Init (GPIOA, &gpio_InitStruct);
}

//USART1初始化
void USART1_init(u32 baud)
{
	//定义USART核心结构体变量
	USART_InitTypeDef usart_InitStruct;
	NVIC_InitTypeDef  NVIC_InitStruct1;
	//USART1引脚初始化
	USART1_pin_init();
	
	//激活USART1的时钟
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_USART1, ENABLE);
	
	//USART1的通信协议配置
	usart_InitStruct.USART_BaudRate = baud ;
	usart_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None ;
	usart_InitStruct.USART_Mode = USART_Mode_Rx  | USART_Mode_Tx ;
	usart_InitStruct.USART_Parity = USART_Parity_No ;
	usart_InitStruct.USART_StopBits = USART_StopBits_1 ;
	usart_InitStruct.USART_WordLength = USART_WordLength_8b ;

	USART_Init (USART1, &usart_InitStruct);
	
	// 接收中断使能
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
	NVIC_InitStruct1.NVIC_IRQChannel  =USART1_IRQn;
	NVIC_InitStruct1.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct1.NVIC_IRQChannelSubPriority=2;
	NVIC_InitStruct1.NVIC_IRQChannelCmd =ENABLE;
	NVIC_Init(&NVIC_InitStruct1);
	//USART1的使能
	USART_Cmd (USART1, ENABLE);
}

//USART1发送单字节
void USART1_SendByte(u8 data)
{
	//等待上次发送完毕
	while(USART_GetFlagStatus (USART1, USART_FLAG_TC) != SET);
	//准备本次发送的数据
	USART_SendData (USART1, data);
	//等待本次发送完毕
	while(USART_GetFlagStatus (USART1, USART_FLAG_TC) != SET);
}

//USART1发送字符串
void USART1_SendStr(u8 *str)
{
	while(*str!='\0')
	{
		USART1_SendByte(*str);
		str++;
	}
	
}


//USART1接收单字节
u8 USART1_ReceiveByte( void)
{
	u8 data; 
	//等待接收到数据
	while(USART_GetFlagStatus (USART1, USART_FLAG_RXNE) != SET);
	//读取本次接收的数据
	data =USART_ReceiveData (USART1);
	return data; 
}


/*****************************
函数名：USART1_Receivestring
函数参数：u8 *buf :接收到的数据

函数返回值：无
函数功能：实现串口1接收一个字符串
函数描述：
用户自定义结束标志
*****************************/  
void USART1_Receivestring(u8 *buf)
{
	 u8 ch; 
	 while(1)
	 {
		  ch =USART1_ReceiveByte();
		 //判断接收到的是否是结束标志
		 if(ch ==' ' || ch =='\r' || ch=='\n')
		 {
			 break;
		 }
		 *buf =ch;
		 buf++;
	 }
	 *buf ='\0';//添加一个结束标志 
}


#pragma import(__use_no_semihosting_swi) //取消半主机状态

struct __FILE { int handle; /* Add whatever you need here */ };
FILE __stdout;

int fputc(int ch, FILE *f) {
	USART1_SendByte(ch);
  return (ch);
}
int ferror(FILE *f) {
  /* Your implementation of ferror */
  return EOF;
}

void _ttywrch(int ch) {
  USART1_SendByte(ch);
}


// 中断服务函数

void  USART1_IRQHandler(void)
{
	 static  u8 buf[10]={0};
	 static u8 i=0;
	 if(USART_GetITStatus(USART1, USART_IT_RXNE)==SET)
	 {
		  USART_ClearFlag(USART1, USART_FLAG_RXNE);
		  //读取本次接收的数据
	    buf[i++]=USART_ReceiveData (USART1);  
      if(strncmp(buf,"LED1_ON",7)==0)
			{
				LED1_ON;
				i=0;
				memset(buf,0,10);
			}
      if(strncmp(buf,"LED2_ON",7)==0)
			{
				LED2_ON;
				i=0;
				memset(buf,0,10);
			}				
	 }
}
