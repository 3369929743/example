#include "Serial.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

static UART_Regs* const Serial_Map[] = {
    #define X(Index, Instance) Instance,
    SERIAL_LIST
    #undef X
};

static IRQn_Type Serial_IRQN[] = {
    #define X(Index, Instance) UART##Index##_INT_IRQn,
    SERIAL_LIST
    #undef X
};

#define Serial_Num (sizeof(Serial_Map) / sizeof(Serial_Map[0]))

static Serial_t *Serial_Instance[Serial_Num];

static inline void Serial_StartTransmit(Serial_t *Serial)
{
    Serial->Tx_isBusy = 1;

    /* 先填充一次 FIFO，制造后续下降穿过阈值的条件 */
    while (!DL_UART_isTXFIFOFull(Serial->uart) &&
           Serial->Tx_Count < Serial->Tx_buffer_size)
    {
        DL_UART_transmitData(
            Serial->uart,
            Serial->Tx_buffer[Serial->Tx_Count]);

        Serial->Tx_Count++;
    }

    /* 数据全部装进硬件 FIFO，不需要再等 TX FIFO 中断 */
    if (Serial->Tx_Count >= Serial->Tx_buffer_size)
    {
        Serial->Tx_Count  = 0;
        Serial->Tx_isBusy = 0;

        if (Serial->TxCallback != NULL)
        {
            Serial->TxCallback(Serial);
        }
    }
    else
    {
        /* FIFO 后续下降到阈值时，进入中断继续填充 */
        DL_UART_enableInterrupt(
            Serial->uart,
            DL_UART_INTERRUPT_TX);
    }
}

void Serial_Receive_IT(Serial_t *Serial){
    if(Serial == NULL) return;
    DL_UART_enableInterrupt(Serial->uart, DL_UART_INTERRUPT_RX);
}

void Serial_Init(Serial_t *Serial, Serial_Num_e Num){
    if(Serial == NULL) return;
    Serial->uart = Serial_Map[Num];
    Serial->Tx_isBusy = 0;
    Serial->Tx_buffer_size = 0;
    Serial_Instance[Num] = Serial;

    NVIC_EnableIRQ(Serial_IRQN[Num]);
}

void Serial_SendByte(Serial_t *Serial, uint8_t Byte){
    if(Serial == NULL) return;
    while(Serial->Tx_isBusy);
    Serial_SendArray(Serial, &Byte, 1);
}

uint8_t Serial_SendArray(Serial_t *Serial, uint8_t *Array, uint16_t Size){
    if(Serial == NULL) return 0;
    if(Size > SERIAL_TX_BUFFER_SIZE){
        Size = SERIAL_TX_BUFFER_SIZE;
        return 1;
    }
    while(Serial->Tx_isBusy);
    Serial->Tx_buffer_size = Size;
    Serial->Tx_Count = 0;
    memcpy(Serial->Tx_buffer, Array, Size);
    Serial_StartTransmit(Serial);
    return 0;
}

uint8_t Serial_SendString(Serial_t *Serial, const char *String){
    if(Serial == NULL) return 0;
    uint16_t Size = strlen(String);
    if(Size > SERIAL_TX_BUFFER_SIZE){
        Size = SERIAL_TX_BUFFER_SIZE;
        return 1;
    }
    while(Serial->Tx_isBusy);
    Serial->Tx_buffer_size = Size;
    Serial->Tx_Count = 0;
    memcpy(Serial->Tx_buffer, String, Size);
    Serial_StartTransmit(Serial);
    return 0;
}

void Serial_Printf(Serial_t *Serial, char *Format, ...)
{
    if(Serial == NULL) return;
    while(Serial->Tx_isBusy);
    va_list Args;
    va_start(Args, Format);
    uint16_t Size = vsnprintf((char *)Serial->Tx_buffer, (int)SERIAL_TX_BUFFER_SIZE, Format, Args);
    if(Size >= SERIAL_TX_BUFFER_SIZE)
    {
        Size = SERIAL_TX_BUFFER_SIZE - 1;
    }
    Serial->Tx_buffer_size = Size;
    Serial->Tx_Count = 0;
    Serial_StartTransmit(Serial);
    va_end(Args);
}

void Serial_SetRxCallback(Serial_t *Serial, void (*RxCallback)(struct Serial_Struct *Serial, uint8_t Data)){
    if(Serial == NULL) return;
    Serial->RxCallback = RxCallback;
}

void Serial_SetTxCallback(Serial_t *Serial, void (*TxCallback)(struct Serial_Struct *Serial)){
    if(Serial == NULL) return;
    Serial->TxCallback = TxCallback;
}

void Serial_IRQHandler(Serial_t *Serial){
    if(Serial == NULL) return;
    uint32_t Interrupt = DL_UART_getPendingInterrupt(Serial->uart);
    switch (Interrupt) {
        case DL_UART_IIDX_RX :
            while(!DL_UART_isRXFIFOEmpty(Serial->uart)){
                uint16_t Data = DL_UART_receiveData(Serial->uart);
                if(Serial->RxCallback != NULL){
                    Serial->RxCallback(Serial, Data);
                }
            }
            break;
        // case DL_UART_IIDX_RX_TIMEOUT_ERROR :
        //     while(!DL_UART_isRXFIFOEmpty(Serial->uart)){
        //         uint16_t Data = DL_UART_receiveData(Serial->uart);
        //         if(Serial->RxCallback != NULL){
        //             Serial->RxCallback(Serial, Data);
        //         }
        //     }
        //     break;
        case DL_UART_IIDX_TX :
            while(!DL_UART_isTXFIFOFull(Serial->uart) && (Serial->Tx_Count < Serial->Tx_buffer_size)){
                DL_UART_transmitData(Serial->uart, Serial->Tx_buffer[Serial->Tx_Count]);
                Serial->Tx_Count++;
            }
            if(Serial->Tx_Count >= Serial->Tx_buffer_size){
                DL_UART_disableInterrupt(Serial->uart, DL_UART_INTERRUPT_TX);
                Serial->Tx_Count = 0;
                Serial->Tx_isBusy = 0;
                if(Serial->TxCallback != NULL){
                    Serial->TxCallback(Serial);
                }
            }
            break;
        default:
            break;
    }
}

#define X(Index, Instance) void UART##Index##_IRQHandler(void){ \
    Serial_IRQHandler(Serial_Instance[Index]);                 \
}                                                               
SERIAL_LIST 
#undef X