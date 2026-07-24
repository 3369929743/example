#ifndef __SERIAL_H__
#define __SERIAL_H__

#include "ti_msp_dl_config.h"

#define SERIAL_TX_BUFFER_SIZE 128

#define SERIAL_LIST \
        X(0, UART0)      \
        X(1, UART1)      \
        X(2, UART2)      \
        X(3, UART3)      \

typedef enum {
    #define X(Index, Instance) Serial_##Index = Index,
    SERIAL_LIST
    #undef X
}Serial_Num_e;

typedef struct Serial_Struct{
    UART_Regs* uart;
    uint8_t Tx_buffer[SERIAL_TX_BUFFER_SIZE];
    volatile uint8_t Tx_isBusy;
    uint8_t *User_Data;
    volatile uint16_t Tx_Count;
    
    volatile uint16_t Tx_buffer_size;

    void *UserData;
    void (*RxCallback)(struct Serial_Struct *Serial, uint8_t Data);
    void (*TxCallback)(struct Serial_Struct *Serial);
}Serial_t;

void Serial_Init(Serial_t *Serial, Serial_Num_e Num);
void Serial_SendByte(Serial_t *Serial, uint8_t Byte);
uint8_t Serial_SendArray(Serial_t *Serial, uint8_t *Array, uint16_t Size);
uint8_t Serial_SendString(Serial_t *Serial, const char *String);
void Serial_Printf(Serial_t *Serial, char *Format, ...);
void Serial_SetRxCallback(Serial_t *Serial, void (*RxCallback)(struct Serial_Struct *Serial, uint8_t Data));
void Serial_SetTxCallback(Serial_t *Serial, void (*TxCallback)(struct Serial_Struct *Serial));
void Serial_Receive_IT(Serial_t *Serial);

#endif