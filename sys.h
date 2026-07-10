#ifndef __SYS_H
#define __SYS_H

#include "ti_msp_dl_config.h"
#include "delay.h"

/* STM32 兼容类型别名 */
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;

/* 公共 C 库头文件 */
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

/* ---------- 硬件模块头文件 ---------- */
#include "mpuiic.h"
#include "mpu6050.h"
#include "inv_mpu.h"
#include "inv_mpu_dmp_motion_driver.h"
#include "Hardware/MOTOR/motor.h"
#include "Hardware/ENCODER/encoder.h"
#include "Hardware/CONTROL/control.h"

#endif
