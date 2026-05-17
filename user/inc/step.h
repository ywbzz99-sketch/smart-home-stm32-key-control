#ifndef STEP_H
#define STEP_H


#define LEFT_MODE    0
#define RIGHT_MODE   1
#define STOP_MODE    2
/*
PA7     A+
PA6     A-
PA5     B+
PA4     B-
*/
//节拍1
#define BAT1 GPIO_SetBits(GPIOA, GPIO_Pin_7);GPIO_ResetBits(GPIOA, GPIO_Pin_6);GPIO_ResetBits(GPIOA, GPIO_Pin_5);GPIO_SetBits(GPIOA, GPIO_Pin_4);
//节拍2
#define BAT2 GPIO_ResetBits(GPIOA, GPIO_Pin_7);GPIO_SetBits(GPIOA, GPIO_Pin_6);GPIO_ResetBits(GPIOA, GPIO_Pin_5);GPIO_SetBits(GPIOA, GPIO_Pin_4);
//节拍3
#define BAT3 GPIO_ResetBits(GPIOA, GPIO_Pin_7);GPIO_SetBits(GPIOA, GPIO_Pin_6);GPIO_SetBits(GPIOA, GPIO_Pin_5);GPIO_ResetBits(GPIOA, GPIO_Pin_4);
//节拍4
#define BAT4 GPIO_SetBits(GPIOA, GPIO_Pin_7);GPIO_ResetBits(GPIOA, GPIO_Pin_6);GPIO_SetBits(GPIOA, GPIO_Pin_5);GPIO_ResetBits(GPIOA, GPIO_Pin_4);
void  Step_init(void);
void RunStepMotor(u8 run_mode);
void StopStepMotor(void);
#endif
