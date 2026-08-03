/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	协议处理的CRC 16 
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20200516		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef _PROTOCOL_CRC16_H_
#define _PROTOCOL_CRC16_H_



// 协议使用的crc 计算初始值
#define PROTOCOL_INITIAL_VAL						0x1021	

// modbus 协议 crc 校验初始值
#define PROTOCOL_MODBUS_VAL						0xFFFF	

// 此函数用于计算协议部分CCITT CRC16 的校验值
UINT16 protocol_extern_ccitt_crc16_calculation(UCHAR8 * p_buff,UINT16 len,UINT16 initial_crc);
UINT16 protocol_extern_modbus_crc16_calculation(UCHAR8 * p_buff,UINT16 len,UINT16 initial_crc);




#endif




