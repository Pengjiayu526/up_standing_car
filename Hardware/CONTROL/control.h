#ifndef _CONTROL_H
#define _CONTROL_H

#include "sys.h"

/* PID 控制函数 */
int Vertical(float Med, float Angle, float gyro_Y);
int Velocity(int Target, int encoder_left, int encoder_right);
int Turn(int gyro_Z, int RC);

/* 蓝牙遥控标志 (暂未启用) */
extern u8 Fore, Back, Left, Right;

/* 控制输出 */
extern int Vertical_out, Velocity_out, Turn_out;

#endif
