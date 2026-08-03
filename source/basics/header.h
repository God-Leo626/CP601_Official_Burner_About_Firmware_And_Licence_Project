/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	herad  
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/
#ifndef __HEADER_H__
#define __HEADER_H__



// 标准c语言库函数头文件
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>


// 头文件引入
// 用户自定义头文件
#include "typedef_define.h"
#include "trace_debug.h"


// LIB 头文件
#include "stm32f10x.h"
#include "stm32f10x_it.h"
#include "stm32f10x_conf.h"
#include "stm32f10x_tim.h"
#include "stm32f10x_flash.h"

// basics 头文件
#include "str_handle.h"
#include "inside_flash_drv.h"
#include "protocol_crc16.h"
#include "protocol_msg.h"


// usb 驱动
#include "usb_lib.h"
#include "usb_prop.h"
#include "usb_desc.h"
#include "usb_pwr.h"

// usb 应用
#include "usb_drv.h"
#include "usbTxRx.h" 
#include "usb_msg.h"


// IAP DFU
#include "iap_dfu_guide.h"
#include "iap_dfu_msg.h"


// 用户头文件
#include "init.h"
#include "gpio_drv.h"
#include "timer_drv.h"
#include "uart_drv.h"
#include "generic_key.h"
// FLASH
#include "spi_drv.h"
#include "burn_storage_flash_w25q.h"
#include "data_storage_flash_w25q.h"
#include "data_info_file.h"

// AT指令部分
#include "eflash_boot_loader_40m_file.h"
#include "at_uart_fifo_drv.h"
#include "isp_cmd_handle.h"
#include "at_cmd_handle.h"





#endif





