/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* 文件名称：	IAP DFU guide
* 内容摘要：	iap
* 文件标识：	无
* 其它说明：	

* 当前版本：	V1.0
*
*修改日期        	版本号              	修改人         		修改内容
* ----------------------------------------------------------------------------------
* 20200519                     V1.0                           Alex                              创建
************************************************************************************/

#ifndef 	_IAP_DFU_GUIDE_H_
#define	_IAP_DFU_GUIDE_H_

#include "header.h"




// 此文件用于存储在内部flash 的升级

// 升级状态宏
// 升级成功，等待升级
#define IAP_STATE_WAITE_FOR_UPGRADE						0xED900001
// FW 已经使用，已经完成升级completed
#define IAP_STATE_UPGRADE_COMPLETED						0xDE080002


// 引导状态描述
// 引导过程升级成功
#define IAP_GUIDE_SUCCESS									0
// 引导程序已经完成
#define IAP_GUIDE_COMPLETED								1
// 引导过程中读取state 错误
#define IAP_GUIDE_STATE_ERROR								2
// 引导过程中FALSH 错误
#define IAP_GUIDE_FLASH_ERROR								3
// 引导过程中FALSH 错误
#define IAP_GUIDE_LEN_ERROR								4
// 引导过程中校验错误
#define IAP_GUIDE_PROVING_ERROR							5



// 定义IAP 的起始标志位其含义是3.1415926535897932384
// 1415926535897932384 = 0x13A661AEB83EE260  取 0x13A661AE 0xB83EE260
#define IAP_DFU_PROVING_START								0x13A661AE
#define IAP_DFU_PROVING_END								0xB83EE260

typedef struct __IAP_DFU_STATE_MEMORY_H__
{
	UINT32 proving_start;				// 起始校验位，防止数据不完整

	UINT32 iap_fw_state;				// 内置flash 中程序状态标志
	UINT32 iap_fw_len;				// 本次升级程序长度
	UINT32 iap_fw_sum;				// 本次升级和校验
	
	UINT32 res_u32;					// 保留
	UCHAR8 sha256_u8[128];			// 保留sha256
	UCHAR8 res_u8[128];				// 保留

	UINT32 proving_end;				// 结束校验位，防止数据不完整
}IAP_DFU_STATE_MEMORY;



// iap 已经被替代，IAP 升级成功修改state
UCHAR8 iap_dfu_extern_guide_program_state_iap_replace( UINT32 state,UINT32 file_len,UINT32 file_sum);
// 校验IAP 写入到APP 部分的flash 是否相同
UCHAR8 iap_dfu_extern_updata_app_firmware_check( UINT32 fw_len, UINT32 check_sum );
// 从外部Flash 中读取MCU 程序，写入MCU 内部Flash中
UCHAR8 iap_dfu_extern_guide_program_inside_flash( UINT32 fw_len ) ;
// 引导MCU 程序
UCHAR8 iap_dfu_extern_guide_program_space_updata( void ) ;
// 查看是否为可用的MCU 程序
UCHAR8 iap_dfu_extern_inspect_addr_has_fw( UINT32 * app_run_addr ) ;
// 查看是否需要进行程序更新
void iap_dfu_extern_inspect_mcu_fw_updata( void );





#endif 



