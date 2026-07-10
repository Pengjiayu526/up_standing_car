#include "encoder.h"

/* 编码器脉冲计数 (在中断中累加) */
static volatile int enc_left_cnt  = 0;
static volatile int enc_right_cnt = 0;

int Encoder_Left  = 0;
int Encoder_Right = 0;

/* 编码器初始化 */
void Encoder_Init(void)
{
    /* 定时器捕获已由 SysConfig 初始化，使能中断 */
    NVIC_EnableIRQ(ENCAM_LEFT_INST_INT_IRQN);
    NVIC_EnableIRQ(ENCAM_RIGHT_INST_INT_IRQN);
}

/* 读取速度并清零计数 (每 10ms 调用一次) */
int Read_Speed(int motor)
{
    int val;
    if (motor == 0) {
        val = enc_left_cnt;
        enc_left_cnt = 0;
    } else {
        val = enc_right_cnt;
        enc_right_cnt = 0;
    }
    return val;
}

/* 左编码器中断 — TIMG7 CCP0 下降沿 */
void TIMG7_IRQHandler(void)
{
    switch (DL_TimerG_getPendingInterrupt(ENCAM_LEFT_INST)) {
    case DL_TIMERG_IIDX_CC0_DN:
        /* 读 B 相电平判断方向 */
        if (DL_GPIO_readPins(ENC_B_PORT, ENC_B_L_B_PIN) != 0)
            enc_left_cnt++;
        else
            enc_left_cnt--;
        break;
    default:
        break;
    }
}

/* 右编码器中断 — TIMG8 CCP0 下降沿 */
void TIMG8_IRQHandler(void)
{
    switch (DL_TimerG_getPendingInterrupt(ENCAM_RIGHT_INST)) {
    case DL_TIMERG_IIDX_CC0_DN:
        if (DL_GPIO_readPins(ENC_B_PORT, ENC_B_R_B_PIN) != 0)
            enc_right_cnt++;
        else
            enc_right_cnt--;
        break;
    default:
        break;
    }
}
