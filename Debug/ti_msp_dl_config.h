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



#define CPUCLK_FREQ                                                     80000000
/* Defines for SYSPLL_ERR_01 Workaround */
/* Represent 1.000 as 1000 */
#define FLOAT_TO_INT_SCALE                                               (1000U)
#define FCC_EXPECTED_RATIO                                                  2500
#define FCC_UPPER_BOUND                       (FCC_EXPECTED_RATIO * (1 + 0.003))
#define FCC_LOWER_BOUND                       (FCC_EXPECTED_RATIO * (1 - 0.003))

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);


/* Defines for TIMER_0 */
#define TIMER_0_INST                                                     (TIMA0)
#define TIMER_0_INST_IRQHandler                                 TIMA0_IRQHandler
#define TIMER_0_INST_INT_IRQN                                   (TIMA0_INT_IRQn)
#define TIMER_0_INST_LOAD_VALUE                                          (9999U)



/* Defines for UART_Blue */
#define UART_Blue_INST                                                     UART0
#define UART_Blue_INST_FREQUENCY                                        40000000
#define UART_Blue_INST_IRQHandler                               UART0_IRQHandler
#define UART_Blue_INST_INT_IRQN                                   UART0_INT_IRQn
#define GPIO_UART_Blue_RX_PORT                                             GPIOA
#define GPIO_UART_Blue_TX_PORT                                             GPIOA
#define GPIO_UART_Blue_RX_PIN                                     DL_GPIO_PIN_11
#define GPIO_UART_Blue_TX_PIN                                     DL_GPIO_PIN_10
#define GPIO_UART_Blue_IOMUX_RX                                  (IOMUX_PINCM22)
#define GPIO_UART_Blue_IOMUX_TX                                  (IOMUX_PINCM21)
#define GPIO_UART_Blue_IOMUX_RX_FUNC                   IOMUX_PINCM22_PF_UART0_RX
#define GPIO_UART_Blue_IOMUX_TX_FUNC                   IOMUX_PINCM21_PF_UART0_TX
#define UART_Blue_BAUD_RATE                                               (9600)
#define UART_Blue_IBRD_40_MHZ_9600_BAUD                                    (260)
#define UART_Blue_FBRD_40_MHZ_9600_BAUD                                     (27)
/* Defines for UART_K230 */
#define UART_K230_INST                                                     UART1
#define UART_K230_INST_FREQUENCY                                        10000000
#define UART_K230_INST_IRQHandler                               UART1_IRQHandler
#define UART_K230_INST_INT_IRQN                                   UART1_INT_IRQn
#define GPIO_UART_K230_RX_PORT                                             GPIOB
#define GPIO_UART_K230_TX_PORT                                             GPIOB
#define GPIO_UART_K230_RX_PIN                                      DL_GPIO_PIN_5
#define GPIO_UART_K230_TX_PIN                                      DL_GPIO_PIN_6
#define GPIO_UART_K230_IOMUX_RX                                  (IOMUX_PINCM18)
#define GPIO_UART_K230_IOMUX_TX                                  (IOMUX_PINCM23)
#define GPIO_UART_K230_IOMUX_RX_FUNC                   IOMUX_PINCM18_PF_UART1_RX
#define GPIO_UART_K230_IOMUX_TX_FUNC                   IOMUX_PINCM23_PF_UART1_TX
#define UART_K230_BAUD_RATE                                             (115200)
#define UART_K230_IBRD_10_MHZ_115200_BAUD                                    (5)
#define UART_K230_FBRD_10_MHZ_115200_BAUD                                   (27)





/* Port definition for Pin Group GPIO_Keys */
#define GPIO_Keys_PORT                                                   (GPIOB)

/* Defines for User_Key: GPIOB.21 with pinCMx 49 on package pin 20 */
#define GPIO_Keys_User_Key_PIN                                  (DL_GPIO_PIN_21)
#define GPIO_Keys_User_Key_IOMUX                                 (IOMUX_PINCM49)
/* Port definition for Pin Group GPIO_LEDS */
#define GPIO_LEDS_PORT                                                   (GPIOB)

/* Defines for User_LED: GPIOB.22 with pinCMx 50 on package pin 21 */
#define GPIO_LEDS_User_LED_PIN                                  (DL_GPIO_PIN_22)
#define GPIO_LEDS_User_LED_IOMUX                                 (IOMUX_PINCM50)
/* Defines for Trace_1: GPIOA.3 with pinCMx 8 on package pin 43 */
#define GPIO_Trace_Trace_1_PORT                                          (GPIOA)
#define GPIO_Trace_Trace_1_PIN                                   (DL_GPIO_PIN_3)
#define GPIO_Trace_Trace_1_IOMUX                                  (IOMUX_PINCM8)
/* Defines for Trace_2: GPIOA.4 with pinCMx 9 on package pin 44 */
#define GPIO_Trace_Trace_2_PORT                                          (GPIOA)
#define GPIO_Trace_Trace_2_PIN                                   (DL_GPIO_PIN_4)
#define GPIO_Trace_Trace_2_IOMUX                                  (IOMUX_PINCM9)
/* Defines for Trace_3: GPIOA.5 with pinCMx 10 on package pin 45 */
#define GPIO_Trace_Trace_3_PORT                                          (GPIOA)
#define GPIO_Trace_Trace_3_PIN                                   (DL_GPIO_PIN_5)
#define GPIO_Trace_Trace_3_IOMUX                                 (IOMUX_PINCM10)
/* Defines for Trace_4: GPIOA.6 with pinCMx 11 on package pin 46 */
#define GPIO_Trace_Trace_4_PORT                                          (GPIOA)
#define GPIO_Trace_Trace_4_PIN                                   (DL_GPIO_PIN_6)
#define GPIO_Trace_Trace_4_IOMUX                                 (IOMUX_PINCM11)
/* Defines for Trace_5: GPIOA.7 with pinCMx 14 on package pin 49 */
#define GPIO_Trace_Trace_5_PORT                                          (GPIOA)
#define GPIO_Trace_Trace_5_PIN                                   (DL_GPIO_PIN_7)
#define GPIO_Trace_Trace_5_IOMUX                                 (IOMUX_PINCM14)
/* Defines for Trace_6: GPIOA.8 with pinCMx 19 on package pin 54 */
#define GPIO_Trace_Trace_6_PORT                                          (GPIOA)
#define GPIO_Trace_Trace_6_PIN                                   (DL_GPIO_PIN_8)
#define GPIO_Trace_Trace_6_IOMUX                                 (IOMUX_PINCM19)
/* Defines for Trace_7: GPIOA.9 with pinCMx 20 on package pin 55 */
#define GPIO_Trace_Trace_7_PORT                                          (GPIOA)
#define GPIO_Trace_Trace_7_PIN                                   (DL_GPIO_PIN_9)
#define GPIO_Trace_Trace_7_IOMUX                                 (IOMUX_PINCM20)
/* Defines for Trace_8: GPIOB.10 with pinCMx 27 on package pin 62 */
#define GPIO_Trace_Trace_8_PORT                                          (GPIOB)
#define GPIO_Trace_Trace_8_PIN                                  (DL_GPIO_PIN_10)
#define GPIO_Trace_Trace_8_IOMUX                                 (IOMUX_PINCM27)
/* Port definition for Pin Group GPIO_OLED */
#define GPIO_OLED_PORT                                                   (GPIOB)

/* Defines for OLED_SCL: GPIOB.9 with pinCMx 26 on package pin 61 */
#define GPIO_OLED_OLED_SCL_PIN                                   (DL_GPIO_PIN_9)
#define GPIO_OLED_OLED_SCL_IOMUX                                 (IOMUX_PINCM26)
/* Defines for OLED_SDA: GPIOB.8 with pinCMx 25 on package pin 60 */
#define GPIO_OLED_OLED_SDA_PIN                                   (DL_GPIO_PIN_8)
#define GPIO_OLED_OLED_SDA_IOMUX                                 (IOMUX_PINCM25)


/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);
void SYSCFG_DL_TIMER_0_init(void);
void SYSCFG_DL_UART_Blue_init(void);
void SYSCFG_DL_UART_K230_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
