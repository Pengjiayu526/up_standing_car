/*
 *  MSPM0G3507 平衡小车 — 主程序
 *  移植自 STM32F103C8T6 标准库版本
 */

#include "sys.h"

int main(void)
{
    /* 1. SysConfig 生成的初始化 (时钟/GPIO/PWM/UART/编码器) */
    SYSCFG_DL_init();

    /* 2. 模块初始化 */
    MPU_Init();           /* MPU6050 基础初始化 */
    mpu_dmp_init();       /* DMP 姿态解算初始化 */

    Encoder_Init();       /* 编码器中断使能 */
    Motor_Init();         /* 电机方向引脚 */

    /* 3. 启动 PWM 定时器 (左=CC0/PA12, 右=CC1/PA13) */
    DL_TimerG_startCounter(PWM_0_INST);

    /* 4. 启动编码器捕获定时器 */
    DL_TimerG_startCounter(ENCAM_LEFT_INST);
    DL_TimerG_startCounter(ENCAM_RIGHT_INST);

    /* 5. 主循环 — PID 控制在 MPU6050 INT 中断(GROUP1_IRQHandler)中执行 */
    while (1) {
        /* 可在此添加调试输出、OLED 刷新等 */
    }
}
