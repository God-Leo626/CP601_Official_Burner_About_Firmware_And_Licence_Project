/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* 文件名称：	IAP DFU msgmsg
* 内容摘要：	iap
* 文件标识：	无
* 其它说明：	

* 当前版本：	V1.0
*
*修改日期        	版本号              	修改人         		修改内容
* ----------------------------------------------------------------------------------
* 20200519                     V1.0                           Alex                              创建
************************************************************************************/

#ifndef 	_IAP_DFU_MSG_H_
#define	_IAP_DFU_MSG_H_

#include "header.h"




// 在程序升级每一包最大长度
#define IAP_ONE_PACKAGE_MAXIMUM_LEN						1024




// 在程序升级协议定义
// IAP 协议偏移量
#define IAP_PROTOCOL_LEN_H								0
#define IAP_PROTOCOL_LEN_L									1
#define IAP_PROTOCOL_CMD									2
#define IAP_PROTOCOL_ACK									3
#define IAP_PROTOCOL_PDU									4



// 设备信息获取
// 获取设备信息
#define IAP_MSG_CMD_DEV_INFO								0X05
// IAP 命令编码
// 启动烧录命令码
#define IAP_MSG_CMD_START_UP								0X06
// 启动烧录数据命令码
#define IAP_MSG_CMD_WRITE_DATA							0X07
// 启动烧录完成命令码
#define IAP_MSG_CMD_COMPLETE_END							0X08




// ACK 应答码
// APP下发指令，需要设备应答
#define IAP_ACK_APP_SEND									0XFF
// 设备上报数据，无需应答
#define IAP_ACK_UPDATA										0X80
// 处理成功
#define IAP_ACK_OK											0X00
// 协议包长度错误
#define IAP_ACK_LEN_ERROR									0X01
// 协议包crc错误
#define IAP_ACK_CRC_ERROR									0X02
// 未知命令（无此命令）
#define IAP_ACK_NO_CMD										0X03
// 协议包PDU 长度异常
#define IAP_ACK_PDU_LEN_ERROR								0X04
// 协议包PDU 参数异常
#define IAP_ACK_PDU_PARA_ERROR							0X05
// 命令无法执行
#define IAP_ACK_CMD_NOT_EXE								0X06
// 硬件异常
#define IAP_ACK_EE_ERROR									0X07
// 在程序升级 PKT 错误
#define IAP_ACK_UPDATA_PKT_ERROR							0X0A
// 其他错误
#define IAP_ACK_OTHER_ERROR								0X0F
// 未知错误
#define IAP_ACK_NO_DEF_ERROR								0X10





// 操作码定义, 用于设备操作
#define IAP_OPERATION_CODE								0xB8D62405
// 前导码用于IAP 升级 素数1000000000000000003 = 0x0DE0B6B3A7640003
#define IAP_PREAMBLE_CODE									0xA7640003
// 后导码用于IAP 升级
#define IAP_POSTERIOR_CODE									0x0DE0B6B3


// 用于程序升级的信息
// iap 启动状态
#define IAP_UPGRADE_INFO_STATE_END						0
#define IAP_UPGRADE_INFO_STATE_START						1

// IAP flash 擦除状态
// 未擦除
#define IAP_INSIDE_INFO_FLASH_NO_ERASE					0
// 擦除完成
#define IAP_INSIDE_INFO_FLASH_ERASE_COMPLETE			1
// 开始写入
#define IAP_INSIDE_INFO_FLASH_ERASE_WRITE				2

typedef struct __IAP_UPGRADE_INFO_H_ 
{

	UCHAR8 iap_state;						// IAP 升级程序状态
	UCHAR8 inside_flash_erase_state;			// IAP 擦除flash 记录
	UCHAR8 res_8[2];

	UINT32 actual_upgrade_len;				// 实际接收到升级长度
	UINT32 actual_msg_count;				// 升级接收到包计数 1 开始

	UINT32 require_upgrade_len;				// 本次升级要求长度
	UINT32 require_msg_count;				// 本次升级要求包数量
	UINT32 require_check_sum;				// 本次升级校验和长度

	UINT32 res_u32;							// 保留
	UCHAR8 sha256_u8[128];					// 保留sha256
	UCHAR8 res_u8[128];						// 保留

}IAP_UPGRADE_INFO;




// IAP 程序升级前的初始化检查
UCHAR8 iap_msg_extern_upgrade_info_init( UINT32 upgrade_file_len);
// 校验写入到IAP  部分的flash 是否相同
UCHAR8 iap_msg_extern_updata_iap_firmware_check( UINT32 fw_len, UINT32 check_sum );


// 在程序升级设备信息获取
void iap_msg_extern_upgrade_dev_info( 	UCHAR8 * p_msg_dat, UINT32 msg_len, 
  												UCHAR8 * p_tx_buff,	UINT32 *p_tx_len );
// IAP 写入升级文件开始
void iap_msg_extern_upgrade_start_up( UCHAR8 * p_msg_dat, UINT32 msg_len, 
                                                                                      	UCHAR8 * p_tx_buff ,UINT32 *p_tx_len );
// IAP 在程序升级写入数据
void iap_msg_extern_upgrade_write_data( UCHAR8 * p_msg_dat, UINT32 msg_len, 
                                                                                      	UCHAR8 * p_tx_buff ,UINT32 *p_tx_len );
// IAP 完成在程序升级
void iap_msg_extern_upgrade_complete_end( UCHAR8 * p_msg_dat, UINT32 msg_len, 
                                                                                      	UCHAR8 * p_tx_buff ,UINT32 *p_tx_len );


// 在程序升级协议处理程序入口
void iap_msg_extern_package_handle( UCHAR8 * p_msg_dat, UINT32 msg_len, 
  										UCHAR8 * p_tx_buff,	UINT32 *p_tx_len );





#endif 




