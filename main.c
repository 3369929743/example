/*
 * Copyright (c) 2021, Texas Instruments Incorporated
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

#include "ti_msp_dl_config.h"
#include "Key.h"
#include "DO_Device.h"
#include "Serial.h"
#include "OLED.h"
#include "math.h"
#include "SoftTimer.h"
#include "Blue.h"

Key_t key_User;
DO_Device_t LED_User;
uint8_t i;
SoftTimer_t Timer;
uint8_t Blue_Data[33];
volatile uint8_t Blue_RxFlag = 0;
volatile uint16_t Blue_RxLen = 0;


void Key_Event_Handler(Key_t *Key, Key_Event_e Event){
    switch (Event) {
        case KEY_EVENT_ONCE_PRESS:
            break;
        case KEY_EVENT_DOUBLE_PRESS:
            break;
        case KEY_EVENT_LONG_PRESS:
            break;
        case KEY_EVENT_LONG_PRESS_REPEAT:
            break;
        default:
            break;
    }
}

int main(void)
{
    SYSCFG_DL_init();
    OLED_Init();
    Key_Init(&key_User, KEY_LEVEL_LOW);
    Key_SetEventCallback(&key_User, Key_Event_Handler);
    NVIC_EnableIRQ(TIMER_0_INST_INT_IRQN);
    OLED_ShowString(1, 1, "Hello World!");
    Blue_Init();
    SoftTimer_Init(&Timer, SOFTTIMER_MODE_PERIODIC, 100);
    SoftTimer_Start(&Timer);

    while (1) {
        Key_Trigger_Event(&key_User);
        
        if(SoftTimer_Trigger(&Timer)){
            uint16_t rxLen = Blue_Receive_RawData(Blue_Data, sizeof(Blue_Data));
            if(rxLen > 0){
                DO_Device_ON(&LED_User);
                uint16_t j;
                for(j = 0; j < rxLen; j++){
                    OLED_ShowHexNum(2, 1 + j * 3, Blue_Data[j], 2);
                }
            }
        }
    }
}

void TIMER_0_INST_IRQHandler(void){
    switch (DL_Timer_getPendingInterrupt(TIMER_0_INST)) {
        case DL_TIMER_IIDX_ZERO:
            Key_Tick(&key_User, !! DL_GPIO_readPins(GPIO_Keys_PORT, GPIO_Keys_User_Key_PIN));
            DO_Device_Tick(&LED_User);
            SoftTimer_Update(&Timer);
            break;
        default:
            break;
    }
}