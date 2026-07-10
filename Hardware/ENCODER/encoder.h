#ifndef _ENCODER_H
#define _ENCODER_H

#include "sys.h"

/* 编码器全局变量 */
extern int Encoder_Left, Encoder_Right;

void Encoder_Init(void);
int  Read_Speed(int motor);  /* motor: 0=左, 1=右 */

#endif
