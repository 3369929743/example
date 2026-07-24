#ifndef __BLUE_H__
#define __BLUE_H__

#include <stdint.h>

#define BLUE_PACKET_BUFFER_SIZE 32U
#define BLUE_USER_DATA_SIZE 33U

typedef enum {
    BLUE_PARSE_IDLE = 0,
    BLUE_PARSE_DATA,
    BLUE_PARSE_OVERFLOW,
} Blue_Parse_Status_e;

void Blue_Init(void);
void Blue_Loop(void);

/* Returns 1 and copies a complete packet without '[' and ']'. */
uint8_t Blue_ReadPacket(uint8_t *data, uint16_t data_size, uint16_t *length);
uint8_t Blue_Get_RxPacketFlag(void);
uint16_t Blue_Receive_RawData(uint8_t *data, uint16_t max_len);

#endif