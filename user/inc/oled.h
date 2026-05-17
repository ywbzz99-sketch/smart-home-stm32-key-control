#ifndef	OLED_H
#define	OLED_H


#define OLED_CMD			0
#define OLED_DATA			1

#define	CS_H		GPIO_SetBits (GPIOB,GPIO_Pin_7)
#define	CS_L		GPIO_ResetBits (GPIOB,GPIO_Pin_7)
#define	RES_H		GPIO_SetBits (GPIOB,GPIO_Pin_6)
#define	RES_L		GPIO_ResetBits (GPIOB,GPIO_Pin_6)
#define	DC_H		GPIO_SetBits (GPIOB,GPIO_Pin_12)
#define	DC_L		GPIO_ResetBits (GPIOB,GPIO_Pin_12)

void OLED_pin_init(void);

void OLED_WR_Byte(u8 opt,u8 data);
void OLED_CLear(u8 data);
void OLED_Init(void);

void OLED_clearAny(char x_star,char x_end,char y_star ,char y_end);
void OLED_setPos(unsigned char x, unsigned char y) ;

//ºº×ÖÏÔÊ¾º¯Êý
void  LCD_Dis16x16hz(u8 x_start,u8 y_start,u8 *str);
void  LCD_Dis24x24hz(u8 x_start,u8 y_start,u8 *str);
void  LCD_Dis32x32hz(u8 x_start,u8 y_start,u8 *str);
//Í¼Æ¬ÏÔÊ¾º¯Êý
void LCD_DisPic(u8 x_start ,u8 y_start,u8 width,u8 high , u8 *str);

//×Ö·ûÏÔÊ¾º¯Êý
void  LCD_Dis16x16ch(u8 x_start,u8 y_start,u8 *str);
void  LCD_Dis24x24ch(u8 x_start,u8 y_start,u8 *str);
void  LCD_Dis32x32ch(u8 x_start,u8 y_start,u8 *str);

//×Ö·û´®ÏÔÊ¾º¯Êý
void LCD_Disstring(u8 x_start,u8 y_start,u8 *str);

#endif