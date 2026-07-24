/**
 * ============================================================================
 * 蓝牙通信模块使用说明
 * ============================================================================
 * 
 * 【功能简介】
 *   本模块实现了一个基于串口的蓝牙数据包解析功能，通过状态机解析以'['开头、
 *   ']'结尾的数据帧格式。底层依赖Serial_Stream和FIFO模块实现数据缓冲。
 * 
 * 【数据包格式】
 *   发送端发送格式: [数据内容]
 *   示例: [Hello]  -> 解析后得到 "Hello"
 *   注意: 起始符'['和结束符']'不会包含在最终数据中
 * 
 * 【重要约束】
 *   1. 数据包最大长度为 BLUE_PACKET_BUFFER_SIZE - 1（默认31字节）
 *   2. 底层串口FIFO缓冲区大小为128字节
 *   3. 需要在串口中断中调用Serial_Stream的写入函数将数据送入FIFO
 * 
 * 【使用步骤】
 * 
 *   步骤1：包含头文件
 *   ```c
 *   #include "Blue.h"
 *   ```
 * 
 *   步骤2：系统初始化时调用Blue_Init
 *   ```c
 *   void System_Init(void)
 *   {
 *       // ... 其他初始化 ...
 *       Blue_Init();    // 初始化蓝牙模块
 *   }
 *   ```
 * 
 *   步骤3：在串口中断中将接收数据送入FIFO
 *   ```c
 *   // 注意：具体实现取决于Serial_Stream模块的接口
 *   void UART_RX_IRQHandler(void)
 *   {
 *       uint8_t data = UART_ReadDataRegister();
 *       // 将数据写入蓝牙模块的FIFO（通过Serial_Stream模块）
 *       Serial_Stream_WriteByte(&Serial_Stream_Blue, data);
 *   }
 *   ```
 * 
 *   步骤4：在主循环中调用Blue_Loop解析数据包
 *   ```c
 *   void main(void)
 *   {
 *       System_Init();
 *       
 *       while(1)
 *       {
 *           Blue_Loop();  // 解析接收到的蓝牙数据
 *           
 *           // ... 其他任务 ...
 *       }
 *   }
 *   ```
 * 
 *   步骤5：读取解析完成的数据包（两种方式）
 *   ```c
 *   // 方式1：先检查再读取（非阻塞）
 *   if(Blue_GetRxFlag())
 *   {
 *       uint8_t rxData[32];
 *       uint16_t length = 0;
 *       
 *       if(Blue_ReadPacket(rxData, sizeof(rxData), &length))
 *       {
 *           // 处理接收到的数据
 *           rxData[length] = '\0';  // 确保字符串结束
 *           ProcessBlueData(rxData, length);
 *       }
 *   }
 *   
 *   // 方式2：直接尝试读取
 *   uint8_t rxData[32];
 *   uint16_t length = 0;
 *   if(Blue_ReadPacket(rxData, sizeof(rxData), &length))
 *   {
 *       // 读取成功，处理数据
 *       ProcessBlueData(rxData, length);
 *   }
 *   ```
 * 
 * 【完整使用示例】
 *   ```c
 *   #include "Blue.h"
 *   
 *   void main(void)
 *   {
 *       uint8_t rxBuffer[BLUE_PACKET_BUFFER_SIZE];
 *       uint16_t rxLength = 0;
 *       
 *       // 系统初始化
 *       System_Clock_Init();
 *       UART_Init();
 *       Blue_Init();
 *       
 *       // 主循环
 *       while(1)
 *       {
 *           // 解析蓝牙数据
 *           Blue_Loop();
 *           
 *           // 检查是否有完整数据包
 *           if(Blue_GetRxFlag())
 *           {
 *               if(Blue_ReadPacket(rxBuffer, sizeof(rxBuffer), &rxLength))
 *               {
 *                   // 根据接收到的命令执行相应操作
 *                   if(strcmp((char*)rxBuffer, "LED_ON") == 0)
 *                   {
 *                       LED_On();
 *                   }
 *                   else if(strcmp((char*)rxBuffer, "LED_OFF") == 0)
 *                   {
 *                       LED_Off();
 *                   }
 *               }
 *           }
 *           
 *           // 其他任务...
 *       }
 *   }
 *   ```
 * 
 * 【注意事项】
 *   1. 数据包格式必须严格使用'['和']'作为起止符
 *   2. 如果在数据接收过程中遇到新的'['，会重新开始解析
 *   3. 数据溢出时（超过31字节），当前包会被丢弃并重新等待新包
 *   4. Blue_Loop()应在主循环中频繁调用以确保及时解析
 *   5. 读取数据包后会自动清除就绪标志，可继续接收下一包
 * 
 * ============================================================================
 */

#include "Blue.h"
#include "Serial_Stream.h"
#include "string.h"

static Serial_t Serial_Blue;
static FIFO_t FIFO_Blue;
static Serial_Stream_t Serial_Stream_Blue;
static uint8_t Blue_FIFO_Buff[128];

static uint8_t Blue_Packet_Buff[BLUE_PACKET_BUFFER_SIZE];
static uint16_t Blue_Packet_Length = 0;
static volatile uint8_t Blue_Packet_Ready;
static Blue_Parse_Status_e Blue_Parse_Status = BLUE_PARSE_IDLE;

static Serial_Stream_Confg_t Serial_Stream_Blue_Confg = {
    .Serial = &Serial_Blue,
    .FIFO = &FIFO_Blue,
    .FIFO_Buff = Blue_FIFO_Buff,
    .Serial_Num = Serial_0,
    .FIFO_Size = sizeof(Blue_FIFO_Buff),
};

static uint8_t Blue_Parse(void);

/**
 * @brief  初始化蓝牙通信模块
 * @param  None
 * @retval None
 * @note   该函数应在系统启动时调用一次，用于：
 *         - 重置数据包解析状态机
 *         - 清空用户数据缓冲区
 *         - 初始化底层串口流通信
 */
void Blue_Init(void)
{
    Blue_Packet_Length = 0;                     /* 初始化用户数据长度为0 */
    Blue_Packet_Ready = 0;                    /* 清除数据包就绪标志 */
    Blue_Parse_Status = BLUE_PARSE_IDLE;      /* 设置解析状态为空闲 */
    Blue_Packet_Buff[0] = '\0';                 /* 清空用户数据缓冲区 */
    Serial_Stream_Init(&Serial_Stream_Blue, &Serial_Stream_Blue_Confg);  /* 初始化串口流 */
}

/**
 * @brief  蓝牙数据包解析循环函数
 * @param  None
 * @retval None
 * @note   该函数应在主循环中周期性调用，持续从串口流中读取并解析数据，
 *         直到解析到一个完整的数据包（以'['开头、']'结尾）为止。
 *         当Blue_Packet_Ready标志置1时停止解析，等待上层读取数据包。
 */
void Blue_Loop(void)
{
    /* 持续解析直到数据包就绪或无数据可读 */
    while (!Blue_Packet_Ready && Blue_Parse()) {
    }
}

/**
 * @brief  读取已解析完成的蓝牙数据包
 * @param  data: 用于存储数据包的目标缓冲区指针
 * @param  data_size: 目标缓冲区大小
 * @param  length: 用于返回数据包实际长度的指针（可为NULL）
 * @retval 1: 读取成功, 0: 读取失败（无数据包或缓冲区不足）
 * @note   读取成功后会清除Blue_Packet_Ready标志，允许继续解析下一个数据包
 */
uint8_t Blue_ReadPacket(uint8_t *data, uint16_t data_size, uint16_t *length)
{
    uint16_t i;

    /* 检查数据包是否就绪、指针有效性以及目标缓冲区是否足够大 */
    if (!Blue_Packet_Ready || !data || data_size <= Blue_Packet_Length) {
        return 0;
    }

    /* 将解析好的数据复制到用户缓冲区 */
    for (i = 0; i <= Blue_Packet_Length; i++) {
        data[i] = Blue_Packet_Buff[i];
    }

    /* 返回数据包实际长度（如果提供了length指针） */
    if (length) {
        *length = Blue_Packet_Length;
    }

    Blue_Packet_Ready = 0;                    /* 清除就绪标志，允许继续解析下一包 */
    return 1;
}

/**
 * @brief  检查是否有蓝牙数据包待读取
 * @param  None
 * @retval 1: 有数据包就绪, 0: 无数据包
 * @note   该函数可用于非阻塞方式检查数据包状态，在调用Blue_ReadPacket之前可先调用此函数判断
 */
uint8_t Blue_Get_RxPacketFlag(void)
{
    return Blue_Packet_Ready;               /* 返回数据包就绪标志 */
}

/**
 * @brief  蓝牙数据包解析状态机（内部函数）
 * @param  None
 * @retval 1: 成功解析一个字节, 0: 无数据可读
 * @note   该函数实现了一个简单的状态机，用于解析以'['开头、']'结尾的数据包。
 *         状态转换：IDLE -> DATA -> IDLE（正常）或 DATA -> OVERFLOW -> IDLE（溢出）
 */
static uint8_t Blue_Parse(void)
{
    uint8_t byte;

    /* 从串口流中读取一个字节，无数据则返回 */
    if (!Serial_Stream_ReadByte(&Serial_Stream_Blue, &byte)) {
        return 0;
    }

    /* 状态1：空闲状态，等待起始符'[' */
    if (Blue_Parse_Status == BLUE_PARSE_IDLE) {
        if (byte == '[') {
            Blue_Packet_Length = 0;             /* 重置数据长度计数器 */
            Blue_Parse_Status = BLUE_PARSE_DATA;  /* 进入数据接收状态 */
        }
        return 1;
    }

    /* 状态2：在数据接收过程中遇到新的'['，重新开始解析 */
    if (byte == '[') {
        Blue_Packet_Length = 0;                 /* 重置数据长度计数器 */
        Blue_Parse_Status = BLUE_PARSE_DATA;  /* 重新开始数据接收 */
        return 1;
    }

    /* 状态3：遇到结束符']'，完成数据包解析 */
    if (byte == ']') {
        if (Blue_Parse_Status == BLUE_PARSE_DATA) {
            Blue_Packet_Buff[Blue_Packet_Length] = '\0';  /* 添加字符串结束符 */
            Blue_Packet_Ready = 1;            /* 标记数据包就绪 */
        }
        Blue_Parse_Status = BLUE_PARSE_IDLE;  /* 返回空闲状态 */
        return 1;
    }

    /* 状态4：数据接收状态，存储有效数据字节 */
    if (Blue_Parse_Status == BLUE_PARSE_DATA) {
        if (Blue_Packet_Length < (BLUE_PACKET_BUFFER_SIZE - 1U)) {
            Blue_Packet_Buff[Blue_Packet_Length++] = byte;  /* 存储数据并递增长度 */  
        } else {
            Blue_Packet_Length = 0;             /* 缓冲区溢出，重置 */
            Blue_Parse_Status = BLUE_PARSE_OVERFLOW;  /* 进入溢出状态 */
        }
    }

    return 1;
}

/**
 * @brief  纯数据接收函数（无协议解析）
 * @param  data: 用于存储接收数据的目标缓冲区指针
 * @param  max_len: 目标缓冲区最大可接收字节数
 * @retval 实际读取到的字节数（0表示无数据）
 * @note   该函数直接从串口流中读取原始数据，不做任何协议解析。
 *         适用于需要接收非标准格式数据或二进制数据的场景。
 *         调用前应确保已调用Blue_Init()初始化模块。
 */
uint16_t Blue_Receive_RawData(uint8_t *data, uint16_t max_len)
{
    uint16_t count = 0;

    if (!data || max_len == 0) {
        return 0;
    }

    while (count < max_len) {
        if (Serial_Stream_ReadByte(&Serial_Stream_Blue, &data[count])) {
            count++;
        } else {
            break;
        }
    }

    return count;
}