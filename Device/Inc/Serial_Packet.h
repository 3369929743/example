#ifndef __SERIAL_PACKET_H__
#define __SERIAL_PACKET_H__

#include "Serial_Stream.h"

typedef enum{
    SERIAL_PACKET_IDLE = 0,
    SERIAL_PACKET_DATA = 1
}Serial_Packet_State_e;

typedef struct{
    Serial_Stream_t *Serial_Stream;

    uint8_t *Packet_Buf;
    uint16_t Buf_Size;
    uint16_t Packet_Length;
    volatile uint8_t Packet_Ready;
    Serial_Packet_State_e State;
}Serial_Packet_t;

void Serial_Packet_Init(Serial_Packet_t *Packet, Serial_Stream_t *Serial_Stream, uint8_t *Packet_Buf, uint16_t Buf_Size);
void Serial_Packet_Loop(Serial_Packet_t *Packet);
uint16_t Serial_Packet_Read(Serial_Packet_t *Packet, uint8_t *Data, uint16_t Data_Size);
uint8_t Serial_Packet_GetReadyFlag(Serial_Packet_t *Packet);
uint16_t Serial_Packet_ReadRaw(Serial_Packet_t *Packet, uint8_t *Data, uint16_t Max_Length);

#endif
