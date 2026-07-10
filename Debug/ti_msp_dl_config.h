/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define CPUCLK_FREQ                                                     32000000



/* Defines for PWM_0 */
#define PWM_0_INST                                                         TIMG0
#define PWM_0_INST_IRQHandler                                   TIMG0_IRQHandler
#define PWM_0_INST_INT_IRQN                                     (TIMG0_INT_IRQn)
#define PWM_0_INST_CLK_FREQ                                              1280000
/* GPIO defines for channel 0 */
#define GPIO_PWM_0_C0_PORT                                                 GPIOA
#define GPIO_PWM_0_C0_PIN                                         DL_GPIO_PIN_12
#define GPIO_PWM_0_C0_IOMUX                                      (IOMUX_PINCM34)
#define GPIO_PWM_0_C0_IOMUX_FUNC                     IOMUX_PINCM34_PF_TIMG0_CCP0
#define GPIO_PWM_0_C0_IDX                                    DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_PWM_0_C1_PORT                                                 GPIOA
#define GPIO_PWM_0_C1_PIN                                         DL_GPIO_PIN_13
#define GPIO_PWM_0_C1_IOMUX                                      (IOMUX_PINCM35)
#define GPIO_PWM_0_C1_IOMUX_FUNC                     IOMUX_PINCM35_PF_TIMG0_CCP1
#define GPIO_PWM_0_C1_IDX                                    DL_TIMER_CC_1_INDEX



/* Defines for ENCAM_LEFT */
#define ENCAM_LEFT_INST                                                  (TIMG7)
#define ENCAM_LEFT_INST_IRQHandler                              TIMG7_IRQHandler
#define ENCAM_LEFT_INST_INT_IRQN                                (TIMG7_INT_IRQn)
#define ENCAM_LEFT_INST_LOAD_VALUE                                      (31999U)
/* GPIO defines for channel 0 */
#define GPIO_ENCAM_LEFT_C0_PORT                                            GPIOA
#define GPIO_ENCAM_LEFT_C0_PIN                                    DL_GPIO_PIN_17
#define GPIO_ENCAM_LEFT_C0_IOMUX                                 (IOMUX_PINCM39)
#define GPIO_ENCAM_LEFT_C0_IOMUX_FUNC                IOMUX_PINCM39_PF_TIMG7_CCP0

/* Defines for ENCAM_RIGHT */
#define ENCAM_RIGHT_INST                                                 (TIMG8)
#define ENCAM_RIGHT_INST_IRQHandler                             TIMG8_IRQHandler
#define ENCAM_RIGHT_INST_INT_IRQN                               (TIMG8_INT_IRQn)
#define ENCAM_RIGHT_INST_LOAD_VALUE                                     (31999U)
/* GPIO defines for channel 0 */
#define GPIO_ENCAM_RIGHT_C0_PORT                                           GPIOA
#define GPIO_ENCAM_RIGHT_C0_PIN                                    DL_GPIO_PIN_1
#define GPIO_ENCAM_RIGHT_C0_IOMUX                                 (IOMUX_PINCM2)
#define GPIO_ENCAM_RIGHT_C0_IOMUX_FUNC                IOMUX_PINCM2_PF_TIMG8_CCP0





/* Defines for UART_0 */
#define UART_0_INST                                                        UART0
#define UART_0_INST_FREQUENCY                                           32000000
#define UART_0_INST_IRQHandler                                  UART0_IRQHandler
#define UART_0_INST_INT_IRQN                                      UART0_INT_IRQn
#define GPIO_UART_0_RX_PORT                                                GPIOA
#define GPIO_UART_0_TX_PORT                                                GPIOA
#define GPIO_UART_0_RX_PIN                                        DL_GPIO_PIN_11
#define GPIO_UART_0_TX_PIN                                        DL_GPIO_PIN_10
#define GPIO_UART_0_IOMUX_RX                                     (IOMUX_PINCM22)
#define GPIO_UART_0_IOMUX_TX                                     (IOMUX_PINCM21)
#define GPIO_UART_0_IOMUX_RX_FUNC                      IOMUX_PINCM22_PF_UART0_RX
#define GPIO_UART_0_IOMUX_TX_FUNC                      IOMUX_PINCM21_PF_UART0_TX
#define UART_0_BAUD_RATE                                                (115200)
#define UART_0_IBRD_32_MHZ_115200_BAUD                                      (17)
#define UART_0_FBRD_32_MHZ_115200_BAUD                                      (23)





/* Port definition for Pin Group LED */
#define LED_PORT                                                         (GPIOB)

/* Defines for PIN_22: GPIOB.22 with pinCMx 50 on package pin 21 */
#define LED_PIN_22_PIN                                          (DL_GPIO_PIN_22)
#define LED_PIN_22_IOMUX                                         (IOMUX_PINCM50)
/* Defines for AIN1: GPIOB.16 with pinCMx 33 on package pin 4 */
#define MOTOR_AIN1_PORT                                                  (GPIOB)
#define MOTOR_AIN1_PIN                                          (DL_GPIO_PIN_16)
#define MOTOR_AIN1_IOMUX                                         (IOMUX_PINCM33)
/* Defines for AIN2: GPIOA.14 with pinCMx 36 on package pin 7 */
#define MOTOR_AIN2_PORT                                                  (GPIOA)
#define MOTOR_AIN2_PIN                                          (DL_GPIO_PIN_14)
#define MOTOR_AIN2_IOMUX                                         (IOMUX_PINCM36)
/* Defines for BIN1: GPIOA.15 with pinCMx 37 on package pin 8 */
#define MOTOR_BIN1_PORT                                                  (GPIOA)
#define MOTOR_BIN1_PIN                                          (DL_GPIO_PIN_15)
#define MOTOR_BIN1_IOMUX                                         (IOMUX_PINCM37)
/* Defines for BIN2: GPIOA.16 with pinCMx 38 on package pin 9 */
#define MOTOR_BIN2_PORT                                                  (GPIOA)
#define MOTOR_BIN2_PIN                                          (DL_GPIO_PIN_16)
#define MOTOR_BIN2_IOMUX                                         (IOMUX_PINCM38)
/* Defines for MPU_SCL: GPIOA.18 with pinCMx 40 on package pin 11 */
#define MPU6050_MPU_SCL_PORT                                             (GPIOA)
#define MPU6050_MPU_SCL_PIN                                     (DL_GPIO_PIN_18)
#define MPU6050_MPU_SCL_IOMUX                                    (IOMUX_PINCM40)
/* Defines for MPU_SDA: GPIOB.17 with pinCMx 43 on package pin 14 */
#define MPU6050_MPU_SDA_PORT                                             (GPIOB)
#define MPU6050_MPU_SDA_PIN                                     (DL_GPIO_PIN_17)
#define MPU6050_MPU_SDA_IOMUX                                    (IOMUX_PINCM43)
/* Defines for MPU_INT: GPIOB.15 with pinCMx 32 on package pin 3 */
#define MPU6050_MPU_INT_PORT                                             (GPIOB)
// pins affected by this interrupt request:["MPU_INT"]
#define MPU6050_INT_IRQN                                        (GPIOB_INT_IRQn)
#define MPU6050_INT_IIDX                        (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define MPU6050_MPU_INT_IIDX                                (DL_GPIO_IIDX_DIO15)
#define MPU6050_MPU_INT_PIN                                     (DL_GPIO_PIN_15)
#define MPU6050_MPU_INT_IOMUX                                    (IOMUX_PINCM32)
/* Port definition for Pin Group OLED */
#define OLED_PORT                                                        (GPIOB)

/* Defines for OLED_SCL: GPIOB.18 with pinCMx 44 on package pin 15 */
#define OLED_OLED_SCL_PIN                                       (DL_GPIO_PIN_18)
#define OLED_OLED_SCL_IOMUX                                      (IOMUX_PINCM44)
/* Defines for OLED_SDA: GPIOB.19 with pinCMx 45 on package pin 16 */
#define OLED_OLED_SDA_PIN                                       (DL_GPIO_PIN_19)
#define OLED_OLED_SDA_IOMUX                                      (IOMUX_PINCM45)
/* Port definition for Pin Group ENC_B */
#define ENC_B_PORT                                                       (GPIOB)

/* Defines for L_B: GPIOB.14 with pinCMx 31 on package pin 2 */
#define ENC_B_L_B_PIN                                           (DL_GPIO_PIN_14)
#define ENC_B_L_B_IOMUX                                          (IOMUX_PINCM31)
/* Defines for R_B: GPIOB.13 with pinCMx 30 on package pin 1 */
#define ENC_B_R_B_PIN                                           (DL_GPIO_PIN_13)
#define ENC_B_R_B_IOMUX                                          (IOMUX_PINCM30)




/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_PWM_0_init(void);
void SYSCFG_DL_ENCAM_LEFT_init(void);
void SYSCFG_DL_ENCAM_RIGHT_init(void);
void SYSCFG_DL_UART_0_init(void);

void SYSCFG_DL_SYSTICK_init(void);

bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
