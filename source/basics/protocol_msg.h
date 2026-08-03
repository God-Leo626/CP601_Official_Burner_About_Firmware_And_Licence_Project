/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	协议处理MSG
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20200516		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef _PROTOCOL_MSG_H_
#define _PROTOCOL_MSG_H_



// 协议解析及转义
// 包起始标志位
#define PROTOCOL_PKT_FLAG											0x7E
// 包转义标志位
#define PROTOCOL_SHIFT_FLAG										0x5E
// 7e 转义标志
#define PROTOCOL_SHIFT_FLAG_PKT									0x7D
// 5e 转义标志
#define PROTOCOL_SHIFT_FLAG_SHIFT									0x5D



// 协议定义
// 协议偏移量
#define PROTOCOL_OFFSET_LEN_H										0
#define PROTOCOL_OFFSET_LEN_L										1
#define PROTOCOL_OFFSET_CMD										2
#define PROTOCOL_OFFSET_ACK										3
#define PROTOCOL_OFFSET_PDU										4

// 最小包长度
#define PROTOCOL_PACKAGE_MIN_SIZE 								(PROTOCOL_OFFSET_PDU)

// 设备信息获取
// 获取设备信息
#define PROTOCOL_MSG_CMD_DEV_INFO								0X05

// 在程序烧录命令编码
// 启动在程序烧录命令码
#define PROTOCOL_MSG_CMD_START_UP								0X06
// 在程序烧录数据命令码
#define PROTOCOL_MSG_CMD_WRITE_DATA							0X07
// 在程序烧录完成命令码
#define PROTOCOL_MSG_CMD_COMPLETE_END							0X08



// ACK 应答码
// APP下发指令，需要设备应答
#define PROTOCOL_ACK_APP_SEND									0XFF
// 设备上报数据，无需应答
#define PROTOCOL_ACK_UPDATA										0X80
// 处理成功
#define PROTOCOL_ACK_OK											0X00
// 协议包长度错误
#define PROTOCOL_ACK_LEN_ERROR									0X01
// 协议包crc错误
#define PROTOCOL_ACK_CRC_ERROR									0X02
// 未知命令（无此命令）
#define PROTOCOL_ACK_NO_CMD										0X03
// 协议包PDU 长度异常
#define PROTOCOL_ACK_PDU_LEN_ERROR								0X04
// 协议包PDU 参数异常
#define PROTOCOL_ACK_PDU_PARA_ERROR								0X05
// 命令无法执行
#define PROTOCOL_ACK_CMD_NOT_EXE								0X06
// 硬件异常
#define PROTOCOL_ACK_EE_ERROR									0X07
// 在程序升级 PKT 错误
#define PROTOCOL_ACK_UPDATA_PKT_ERROR							0X0A
// 其他错误
#define PROTOCOL_ACK_OTHER_ERROR									0X0F
// 未知错误
#define PROTOCOL_ACK_NO_DEF_ERROR								0X10



// 操作码定义, 用于设备操作
#define PROTOCOL_OPERATION_CODE									0xB8D62405

// 前导码用于IAP 升级 素数1000000000000000003 = 0x0DE0B6B3A7640003
#define PROTOCOL_PREAMBLE_CODE									0xA7640003
// 后导码用于IAP 升级
#define PROTOCOL_POSTERIOR_CODE									0x0DE0B6B3


// 协议解析结构体
// 升级最大包长度
#define PROTOCOL_IAP_ONE_PACKAGE_MAXIMUM_LEN					1024
// 协议最大包长
#define PROTOCOL_PACKAGE_MAX_LEN									4096

// 数据接收list 结构体
typedef struct _PROTOCOL_MSG_PACKAGE_H_
{
	UCHAR8	buff[PROTOCOL_PACKAGE_MAX_LEN];						// 数据缓冲区
	UINT32	len;													// 数据长度
	UINT32	pkt_flag;	
}PROTOCOL_MSG_PACKAGE;



// 协议缓冲区
//extern PROTOCOL_MSG_PACKAGE protocol_msg;
//extern UCHAR8 protocol_tx_msg_buff[PROTOCOL_PACKAGE_MAX_LEN];


// 协议数据转换
UINT32 protocol_extern_package_buff_convert(UCHAR8 *p_dst_buff, UCHAR8 *p_str_buff, UINT32 str_len);
// 协议数据包发送
UCHAR8 protocol_extern_package_send(UCHAR8 *p_msg_buff, UINT32 msg_len);


// 协议数据包校验
UCHAR8 protocol_extern_package_msg_check(UCHAR8 *p_msg_dat, UINT32 msg_len);
// 协议数据接收及转义处理
UCHAR8 protocol_extern_receive_package_msg_handle( UCHAR8 recv_tmp,
                                      	UCHAR8 *p_msg_buff, UINT32 *p_msg_len,UINT32 *p_recv_pkt_flag,
                                      	LP_PROTOCOL_RUNNING_FUNC_HANLE   lp_protocol_func_handle  );







#endif




