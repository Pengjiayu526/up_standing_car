#ifndef _MOTOR_H
#define _MOTOR_H

#include "sys.h"

/* 电机方向引脚 — 由 SysConfig MOTOR 组定义 */
#define Ain1_H()   DL_GPIO_setPins(MOTOR_AIN1_PORT, MOTOR_AIN1_PIN)
#define Ain1_L()   DL_GPIO_clearPins(MOTOR_AIN1_PORT, MOTOR_AIN1_PIN)
#define Ain2_H()   DL_GPIO_setPins(MOTOR_AIN2_PORT, MOTOR_AIN2_PIN)
#define Ain2_L()   DL_GPIO_clearPins(MOTOR_AIN2_PORT, MOTOR_AIN2_PIN)

#define Bin1_H()   DL_GPIO_setPins(MOTOR_BIN1_PORT, MOTOR_BIN1_PIN)
#define Bin1_L()   DL_GPIO_clearPins(MOTOR_BIN1_PORT, MOTOR_BIN1_PIN)
#define Bin2_H()   DL_GPIO_setPins(MOTOR_BIN2_PORT, MOTOR_BIN2_PIN)
#define Bin2_L()   DL_GPIO_clearPins(MOTOR_BIN2_PORT, MOTOR_BIN2_PIN)

/* 全局变量 */
extern int PWM_MAX, PWM_MIN;
extern int MOTO1, MOTO2;
extern char PWM_Zero, stop;

void Motor_Init(void);
void Limit(int *motoA, int *motoB);
int  GFP_abs(int p);
void Load(int moto1, int moto2);
void Stop(float *Med_Jiaodu, float *Jiaodu);

#endif
