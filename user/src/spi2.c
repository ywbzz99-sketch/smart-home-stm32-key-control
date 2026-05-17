#include "includes.h"

//SPI2引脚初始化
//PB13 -- SPI2_CLK
//PB15 -- SPI2_MOSI
void SPI2_pin_init(void)
{
	//定义GPIO核心结构体变量
	GPIO_InitTypeDef gpio_InitStruct;
	
	//激活GPIOB时钟
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOB,ENABLE);   

	//分别配置PB13、PB15复用推挽输出
	gpio_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP ;
	gpio_InitStruct.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_15 ;
	gpio_InitStruct.GPIO_Speed = GPIO_Speed_50MHz ;
	GPIO_Init (GPIOB, &gpio_InitStruct);
	
}

//SPI2初始化
void SPI2_init(void)
{
	//定义SPI核心结构体变量
	SPI_InitTypeDef spi_InitStruct;
	
	//SPI2引脚初始化
	SPI2_pin_init();
	
	//激活SPI2时钟
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_SPI2, ENABLE);
	
	//SPI2初始化：基于操作对象属性
	spi_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2 ;//分频
	spi_InitStruct.SPI_CPHA = SPI_CPHA_1Edge ;//第一个边沿采样
	spi_InitStruct.SPI_CPOL = SPI_CPOL_Low ;//空闲为低电平
	spi_InitStruct.SPI_CRCPolynomial = 7 ;//CRC 可任意-不写亦可
	spi_InitStruct.SPI_DataSize = SPI_DataSize_8b ; //8位数据位
	spi_InitStruct.SPI_Direction = SPI_Direction_2Lines_FullDuplex ;//双线双向
	spi_InitStruct.SPI_FirstBit = SPI_FirstBit_MSB ;//MSB在前
	spi_InitStruct.SPI_Mode = SPI_Mode_Master ;//主SPI
	spi_InitStruct.SPI_NSS = SPI_NSS_Soft ;//软件管理
	SPI_Init (SPI2, &spi_InitStruct);
	//使能SPI2
	SPI_Cmd (SPI2, ENABLE);
}

//SPI2发送单字节函数
void SPI2_SendByte(u8 data)
{
	//等待上次发送完成
	while(SPI_I2S_GetFlagStatus (SPI2, SPI_I2S_FLAG_TXE) != SET);
	//装载本次待发送的数据
	SPI_I2S_SendData (SPI2, data);
	//等待本次发送完成
	while(SPI_I2S_GetFlagStatus (SPI2, SPI_I2S_FLAG_TXE) != SET);
}
