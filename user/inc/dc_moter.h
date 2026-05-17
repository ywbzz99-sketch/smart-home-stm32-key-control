#ifndef	DC_MOTOR_H
#define	DC_MOTOR_H


// 宏定义 方向控制
#define  ZHENG_RUN   1
#define  FAN_RUN     2
#define  STOP        3
void DC_Motor_init(void);
void  MOTOR_Control(u8 cmd, u16 speed);


#endif