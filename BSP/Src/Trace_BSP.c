#include "Trace_BSP.h"
#include "ti_msp_dl_config.h"

uint8_t Trace_Get_Pin_Data(void){
    uint8_t Data = 0;
    if(DL_GPIO_readPins(GPIO_Trace_Trace_1_PORT, GPIO_Trace_Trace_1_PIN)) Data |= 1 << 0;
    if(DL_GPIO_readPins(GPIO_Trace_Trace_2_PORT, GPIO_Trace_Trace_2_PIN)) Data |= 1 << 1;
    if(DL_GPIO_readPins(GPIO_Trace_Trace_3_PORT, GPIO_Trace_Trace_3_PIN)) Data |= 1 << 2;
    if(DL_GPIO_readPins(GPIO_Trace_Trace_4_PORT, GPIO_Trace_Trace_4_PIN)) Data |= 1 << 3;    
    if(DL_GPIO_readPins(GPIO_Trace_Trace_5_PORT, GPIO_Trace_Trace_5_PIN)) Data |= 1 << 4;
    if(DL_GPIO_readPins(GPIO_Trace_Trace_6_PORT, GPIO_Trace_Trace_6_PIN)) Data |= 1 << 5;
    if(DL_GPIO_readPins(GPIO_Trace_Trace_7_PORT, GPIO_Trace_Trace_7_PIN)) Data |= 1 << 6;
    if(DL_GPIO_readPins(GPIO_Trace_Trace_8_PORT, GPIO_Trace_Trace_8_PIN)) Data |= 1 << 7;
    return Data;
}