#include "motor.h"

/* 电机初始化 — GPIO 已由 SysConfig 初始化 */
void Motor_Init(void)
{
    /* 引脚方向已由 SysConfig 的 SYSCFG_DL_GPIO_init() 配置 */
    /* 无需额外初始化 */
}

/* PWM 限幅 */
void Limit(int *motoA, int *motoB)
{
    if (*motoA > PWM_MAX) *motoA = PWM_MAX;
    if (*motoA < PWM_MIN) *motoA = PWM_MIN;

    if (*motoB > PWM_MAX) *motoB = PWM_MAX;
    if (*motoB < PWM_MIN) *motoB = PWM_MIN;
}

/* 绝对值 */
int GFP_abs(int p)
{
    return (p > 0) ? p : (-p);
}

/* 装载 PWM 值到电机驱动 */
/* moto1: 左电机, moto2: 右电机 (正值=正转, 负值=反转) */
void Load(int moto1, int moto2)
{
    /* 左电机方向 */
    if (moto1 > 0) { Ain1_H(); Ain2_L(); }
    else           { Ain1_L(); Ain2_H(); }

    /* 左电机 PWM — TIMG0 CC0 (PA12) */
    DL_TimerG_setCaptureCompareValue(PWM_0_INST,
        GFP_abs(moto1), DL_TIMER_CC_0_INDEX);

    /* 右电机方向 */
    if (moto2 > 0) { Bin1_H(); Bin2_L(); }
    else           { Bin1_L(); Bin2_H(); }

    /* 右电机 PWM — TIMG0 CC1 (PA13) */
    DL_TimerG_setCaptureCompareValue(PWM_0_INST,
        GFP_abs(moto2), DL_TIMER_CC_1_INDEX);
}

/* 倾倒保护 — 角度偏差大于 60° 时停车 */
char PWM_Zero = 0, stop = 0;
void Stop(float *Med_Jiaodu, float *Jiaodu)
{
    if (GFP_abs(*Jiaodu - *Med_Jiaodu) > 60) {
        Load(PWM_Zero, PWM_Zero);
        stop = 1;
    }
}
