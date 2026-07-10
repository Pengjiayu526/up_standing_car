#include "mpuiic.h"
#include "delay.h"

/* MPU I2C 延时 (约 2us) */
void MPU_IIC_Delay(void)
{
    delay_us(2);
}

/* I2C 初始化 — GPIO 已由 SysConfig 的 SYSCFG_DL_GPIO_init() 完成 */
void MPU_IIC_Init(void)
{
    /* SysConfig 已将 MPU_SCL(PA18) 和 MPU_SDA(PB17) 初始化为输出高电平 */
    /* 无需额外初始化 */
}

/* 产生 I2C 起始信号 */
void MPU_IIC_Start(void)
{
    MPU_SDA_OUT();      // SDA 输出
    MPU_IIC_SDA_H();
    MPU_IIC_SCL_H();
    MPU_IIC_Delay();
    MPU_IIC_SDA_L();    // START: SCL 高电平时, SDA 从高到低
    MPU_IIC_Delay();
    MPU_IIC_SCL_L();    // 拉低 SCL, 准备发送数据
}

/* 产生 I2C 停止信号 */
void MPU_IIC_Stop(void)
{
    MPU_SDA_OUT();
    MPU_IIC_SCL_L();
    MPU_IIC_SDA_L();
    MPU_IIC_Delay();
    MPU_IIC_SCL_H();
    MPU_IIC_SDA_H();    // STOP: SCL 高电平时, SDA 从低到高
    MPU_IIC_Delay();
}

/* 等待从机应答 */
/* 返回值: 1=应答失败, 0=应答成功 */
u8 MPU_IIC_Wait_Ack(void)
{
    u8 ucErrTime = 0;
    MPU_SDA_IN();       // SDA 输入
    MPU_IIC_SDA_H();
    MPU_IIC_Delay();
    MPU_IIC_SCL_H();
    MPU_IIC_Delay();
    while (MPU_READ_SDA) {
        ucErrTime++;
        if (ucErrTime > 250) {
            MPU_IIC_Stop();
            return 1;
        }
    }
    MPU_IIC_SCL_L();
    return 0;
}

/* 发送 ACK 应答 */
void MPU_IIC_Ack(void)
{
    MPU_IIC_SCL_L();
    MPU_SDA_OUT();
    MPU_IIC_SDA_L();
    MPU_IIC_Delay();
    MPU_IIC_SCL_H();
    MPU_IIC_Delay();
    MPU_IIC_SCL_L();
}

/* 发送 NACK 非应答 */
void MPU_IIC_NAck(void)
{
    MPU_IIC_SCL_L();
    MPU_SDA_OUT();
    MPU_IIC_SDA_H();
    MPU_IIC_Delay();
    MPU_IIC_SCL_H();
    MPU_IIC_Delay();
    MPU_IIC_SCL_L();
}

/* I2C 发送一个字节 */
void MPU_IIC_Send_Byte(u8 txd)
{
    u8 t;
    MPU_SDA_OUT();
    MPU_IIC_SCL_L();        // 拉低时钟, 开始传输
    for (t = 0; t < 8; t++) {
        if (txd & 0x80)
            MPU_IIC_SDA_H();
        else
            MPU_IIC_SDA_L();
        txd <<= 1;
        MPU_IIC_SCL_H();
        MPU_IIC_Delay();
        MPU_IIC_SCL_L();
        MPU_IIC_Delay();
    }
}

/* I2C 读取一个字节 */
/* ack=1 发送 ACK, ack=0 发送 NACK */
u8 MPU_IIC_Read_Byte(unsigned char ack)
{
    unsigned char i, receive = 0;
    MPU_SDA_IN();           // SDA 输入
    for (i = 0; i < 8; i++) {
        MPU_IIC_SCL_L();
        MPU_IIC_Delay();
        MPU_IIC_SCL_H();
        receive <<= 1;
        if (MPU_READ_SDA)
            receive++;
        MPU_IIC_Delay();
    }
    if (!ack)
        MPU_IIC_NAck();
    else
        MPU_IIC_Ack();
    return receive;
}
