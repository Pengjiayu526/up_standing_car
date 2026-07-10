#include "control.h"
#include "mpu6050.h"
#include "Hardware/ENCODER/encoder.h"
#include "Hardware/MOTOR/motor.h"

/* ---------- PID 参数 (与原 STM32 完全一致) ---------- */
float Med_Angle    = 0;      /* 机械中值角 */
float Target_Speed = 0;      /* 目标速度 */
float Turn_Speed   = 0;      /* 转向速度 */

float Vertical_Kp  = -400;
float Vertical_Kd  = -1.92;
float Velocity_Kp  = -0.44;
float Velocity_Ki  = -0.0022;
float Turn_Kd      = 0.6;
float Turn_Kp      = 20;

#define SPEED_Y  40
#define SPEED_Z  100

/* ---------- 全局变量 ---------- */
int   PWM_MAX = 7200, PWM_MIN = -7200;
int   MOTO1, MOTO2;
int   Vertical_out, Velocity_out, Turn_out;
u8    Fore, Back, Left, Right;
float Pitch, Roll, Yaw;
short gyrox, gyroy, gyroz;
short aacx, aacy, aacz;

/* 超声波距离 (暂未使用) */
int length;

/* ---------- MPU6050 DMP 中断服务函数 ---------- */
/* 对应 PB15 下降沿触发, GPIOB 属于 GROUP1 */
void GROUP1_IRQHandler(void)
{
    int PWM_out;

    /* 检查是否是 PB15 (MPU_INT) 触发的中断 */
    if (DL_GPIO_getPendingInterrupt(MPU6050_MPU_INT_PORT) &
        MPU6050_MPU_INT_PIN) {

        DL_GPIO_clearInterruptStatus(MPU6050_MPU_INT_PORT,
            MPU6050_MPU_INT_PIN);

        /* 1. 采集编码器速度 & MPU6050 角度 */
        Encoder_Left  = -Read_Speed(0);  /* 左轮取反 (安装方向) */
        Encoder_Right =  Read_Speed(1);

        mpu_dmp_get_data(&Roll, &Pitch, &Yaw);
        MPU_Get_Gyroscope(&gyroy, &gyrox, &gyroz);
        MPU_Get_Accelerometer(&aacx, &aacy, &aacz);

        /* 2. 蓝牙遥控逻辑 (暂不启用, 保留框架) */
        /* 无蓝牙遥控时 Target_Speed 和 Turn_Speed 保持为 0 */

        /* 3. 三环 PID 计算 */
        Velocity_out = Velocity(Target_Speed, Encoder_Left, Encoder_Right);
        Vertical_out = Vertical(Velocity_out + Med_Angle, Pitch, gyroy);
        Turn_out     = Turn(gyroz, Turn_Speed);

        PWM_out = Vertical_out;

        /* 4. 差速输出到电机 */
        MOTO1 = PWM_out - Turn_out;   /* 左电机 */
        MOTO2 = PWM_out + Turn_out;   /* 右电机 */
        Limit(&MOTO1, &MOTO2);
        Load(MOTO1, MOTO2);

        /* 5. 倾倒保护 */
        Stop(&Med_Angle, &Pitch);
    }
}

/* ---------- 直立环 PD ---------- */
/* Med: 机械中值, Angle: 当前角度, gyro_Y: Y轴角速度 */
int Vertical(float Med, float Angle, float gyro_Y)
{
    return (int)(Vertical_Kp * (Angle - Med) + Vertical_Kd * (gyro_Y - 0));
}

/* ---------- 速度环 PI ---------- */
/* Target: 目标速度, encoder_left/right: 编码器读数 */
int Velocity(int Target, int encoder_left, int encoder_right)
{
    static int Encoder_S, EnC_Err_Lowout_last;
    int PWM_out, Encoder_Err, EnC_Err_Lowout;
    float a = 0.7;

    /* 1. 速度偏差 */
    Encoder_Err = (encoder_left + encoder_right) - Target;

    /* 2. 低通滤波 */
    EnC_Err_Lowout = (1 - a) * Encoder_Err + a * EnC_Err_Lowout_last;
    EnC_Err_Lowout_last = EnC_Err_Lowout;

    /* 3. 积分 */
    Encoder_S += EnC_Err_Lowout;

    /* 4. 积分限幅 */
    if (Encoder_S > 20000)  Encoder_S = 20000;
    if (Encoder_S < -20000) Encoder_S = -20000;

    /* 停车清零 */
    if (stop == 1) { Encoder_S = 0; stop = 0; }

    /* 5. 输出 */
    PWM_out = Velocity_Kp * EnC_Err_Lowout + Velocity_Ki * Encoder_S;
    return PWM_out;
}

/* ---------- 转向环 PD ---------- */
/* gyro_Z: Z轴角速度, RC: 遥控转向值 */
int Turn(int gyro_Z, int RC)
{
    return (int)(Turn_Kd * gyro_Z + Turn_Kp * RC);
}
