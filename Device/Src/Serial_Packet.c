#include "Serial_Packet.h"
#include "string.h"

void Serial_Packet_Init(Serial_Packet_t *Packet, Serial_Stream_t *Serial_Stream, uint8_t *Packet_Buf, uint16_t Buf_Size){
    if(!Packet || !Serial_Stream || !Packet_Buf || !Buf_Size) return;
    Packet->State = SERIAL_PACKET_IDLE;
    Packet->Packet_Ready = 0;
    Packet->Packet_Buf = Packet_Buf;
    Packet->Buf_Size = Buf_Size;
    Packet->Packet_Length = 0;
    Packet->Serial_Stream = Serial_Stream;
}

uint16_t Serial_Packet_Read(Serial_Packet_t *Packet, uint8_t *Data, uint16_t Data_Size){
    uint16_t Copy_Length = 0;
    if(!Packet || !Data || !Data_Size || !Packet->Packet_Ready) return 0;
    Copy_Length = Packet->Packet_Length;
    if(Data_Size <= Copy_Length){
        Copy_Length = Data_Size - 1;
    }
    memcpy(Data, Packet->Packet_Buf, Copy_Length);
    Data[Copy_Length] = '\0';
    Packet->Packet_Ready = 0;
    return Copy_Length;
}

uint8_t Serial_Packet_GetReadyFlag(Serial_Packet_t *Packet){
    return Packet->Packet_Ready;
}

static inline uint8_t Serial_Packet_Parse(Serial_Packet_t *Packet){
    uint8_t Byte = 0;
    if(!Serial_Stream_ReadByte(Packet->Serial_Stream, &Byte)) return 0;

    switch(Packet->State){
        case SERIAL_PACKET_IDLE:
            if(Byte == '['){
                Packet->State = SERIAL_PACKET_DATA;
                Packet->Packet_Length = 0;
            }
            break;
        case SERIAL_PACKET_DATA:
            if(Byte == ']'){
                Packet->State = SERIAL_PACKET_IDLE;
                Packet->Packet_Ready = 1;
                Packet->Packet_Buf[Packet->Packet_Length] = '\0';
            }
            else if(Byte == '['){
                Packet->Packet_Length = 0;
            }
            else{
                if(Packet->Packet_Length >= Packet->Buf_Size - 1) break;
                Packet->Packet_Buf[Packet->Packet_Length++] = Byte;
            }
            break;
        default:
            break;
    }
    return 1;
}

void Serial_Packet_Loop(Serial_Packet_t *Packet){
    while(!Packet->Packet_Ready && Serial_Packet_Parse(Packet)){

    }
}

uint16_t Serial_Packet_ReadRaw(Serial_Packet_t *Packet, uint8_t *Data, uint16_t Max_Length){
    uint16_t Count = 0;
    if(!Packet || !Data || !Max_Length) return 0;
    while(Count < Max_Length){
        if(Serial_Stream_ReadByte(Packet->Serial_Stream, &Data[Count])){
            Count++;
        }
        else{
            break;
        }
    }
    return Count;
}
