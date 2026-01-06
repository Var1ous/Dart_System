#ifndef _CRC_CHECK_H_
#define _CRC_CHECK_H_

#include <iostream>
#include <stdint.h>

#define SOF                               0xA5
#define FRAME_HEADER_LEN                  sizeof(FRAME_HEADER)
#define CMD_LEN                           2    //cmd_id bytes
#define CRC8_LEN                          1    //CRC8 bytes
#define CRC16_LEN                         2    //CRC16 bytes


#pragma pack(1) // #pragma pack(1)指令确保结构体成员之间紧凑地排列，没有填充字节。



typedef union {
    struct {
        uint16_t frame_head;		// 0xA55A
        float target_x;				// 目标x坐标
        float target_y;				// 目标y坐标
        float current_x;			// 当前x坐标
        float current_y;			// 当前y坐标
//        uint16_t crc16;				// 前面所有数据（包括帧头）的CRC16校验
    }data;
    unsigned char u_char8[18];

}DART_DATA;

#pragma pack()


/***********************************    ↓    DJI提供的CRC校检函数   ↓  ***********************************/

unsigned char Get_CRC8_Check_Sum(unsigned char *pchMessage, unsigned int dwLength, unsigned char ucCRC8);
unsigned int Verify_CRC8_Check_Sum(unsigned char *pchMessage, unsigned int dwLength);
void Append_CRC8_Check_Sum(unsigned char *pchMessage, unsigned int dwLength);
uint16_t Get_CRC16_Check_Sum(uint8_t *pchMessage, uint32_t dwLength, uint16_t wCRC);
uint32_t Verify_CRC16_Check_Sum(uint8_t *pchMessage, uint32_t dwLength);
void Append_CRC16_Check_Sum(uint8_t *pchMessage, uint32_t dwLength);\

/***********************************    ↑    DJI提供的CRC校检函数   ↑  ***********************************/


#endif
