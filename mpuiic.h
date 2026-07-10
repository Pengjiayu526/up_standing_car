#ifndef __MPUIIC_H
#define __MPUIIC_H
#include "sys.h"

/*
 * MPU6050 软件 I2C 引脚定义
 * 对应 SysConfig 中 MPU6050 引脚组的配置:
 *   MPU_SCL: PA18 (GPIOA, PIN_18)
 *   MPU_SDA: PB17 (GPIOB, PIN_17)
 */

/* SDA 方向切换 — 对应 SDK 2.10 的 DL_GPIO_enableOutput/disableOutput */
#define MPU_SDA_OUT() \
    DL_GPIO_enableOutput(MPU6050_MPU_SDA_PORT, MPU6050_MPU_SDA_PIN)

#define MPU_SDA_IN() \
    DL_GPIO_disableOutput(MPU6050_MPU_SDA_PORT, MPU6050_MPU_SDA_PIN)

/* IO 操作宏 */
#define MPU_IIC_SCL_H()   DL_GPIO_setPins(MPU6050_MPU_SCL_PORT, MPU6050_MPU_SCL_PIN)
#define MPU_IIC_SCL_L()   DL_GPIO_clearPins(MPU6050_MPU_SCL_PORT, MPU6050_MPU_SCL_PIN)

#define MPU_IIC_SDA_H()   DL_GPIO_setPins(MPU6050_MPU_SDA_PORT, MPU6050_MPU_SDA_PIN)
#define MPU_IIC_SDA_L()   DL_GPIO_clearPins(MPU6050_MPU_SDA_PORT, MPU6050_MPU_SDA_PIN)

#define MPU_READ_SDA      (DL_GPIO_readPins(MPU6050_MPU_SDA_PORT, MPU6050_MPU_SDA_PIN) != 0)

/* I2C 操作函数声明 */
void MPU_IIC_Delay(void);
void MPU_IIC_Init(void);
void MPU_IIC_Start(void);
void MPU_IIC_Stop(void);
void MPU_IIC_Send_Byte(u8 txd);
u8   MPU_IIC_Read_Byte(unsigned char ack);
u8   MPU_IIC_Wait_Ack(void);
void MPU_IIC_Ack(void);
void MPU_IIC_NAck(void);

void IMPU_IC_Write_One_Byte(u8 daddr, u8 addr, u8 data);
u8   MPU_IIC_Read_One_Byte(u8 daddr, u8 addr);

#endif
