/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	mcu 内部flash 操作驱动文件
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20200516		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef _INSIDE_FLASH_DRV_H_
#define	_INSIDE_FLASH_DRV_H_

#include "Header.h"



// 内部MCU  FLASH 分页大小
// low-density devices  			PAGE   	1KB/page				32KB   Memory size
// medium-density devices  		PAGE   	1KB/page				128KB Memory size
// connectivity line devices  		PAGE   	2KB/page				256KB Memory size 
// high-density devices  		PAGE   	2KB/page				512KB Memory size
#define INSIDE_MCU_FLASH_PAGE_SIZE    						( (unsigned short)0x800 )



// 32KB  128KB 不支持flash 映射
#define STM32_MEMROY_SIZE_32_128KB						0			
#define STM32_MEMROY_SIZE_256KB							1
#define STM32_MEMROY_SIZE_512KB							2
#define STM32_MEMROY_SIZE_1024KB							3


// 内存映射表宏定义
#define MEMORY_MAP_TABLE									STM32_MEMROY_SIZE_512KB

// STM32 内存映射表
#if ( MEMORY_MAP_TABLE ==  STM32_MEMROY_SIZE_1024KB )
// 1024KB 内存映射

// 内置flash 中允许最大的升级程序大小(1024-4-16)/2
#define MEMORY_INSIDE_IAP_FW_MAX_SIZE					( 502*1024 )

// 定义bootloader 起始位置
#define MEMORY_BOOTLOAD_START_ADDR						( 0x08000000 )
// 定义bootloader  最大空间
#define MEMORY_BOOTLOAD_MAX_SIZE						( 16*1024 )

// 应用程序起始位置 
#define MEMORY_APP_FW_START_ADDR						( MEMORY_BOOTLOAD_MAX_SIZE + MEMORY_BOOTLOAD_START_ADDR )	
// 应用程序IAP 备份起始位置 
#define MEMORY_IAP_FW_START_ADDR						( MEMORY_INSIDE_IAP_FW_MAX_SIZE + MEMORY_APP_FW_START_ADDR )	
// 应用程序IAP 状态位置用于存储升级状态 2KB
#define MEMORY_IAP_STATE_START_ADDR						( MEMORY_INSIDE_IAP_FW_MAX_SIZE + MEMORY_IAP_FW_START_ADDR )

             
#elif ( MEMORY_MAP_TABLE ==  STM32_MEMROY_SIZE_512KB )
// 512KB 内存映射

// 内置flash 中允许最大的升级程序大小(512-4-16)/2
#define MEMORY_INSIDE_IAP_FW_MAX_SIZE					( 240*1024 )

// 定义bootloader 起始位置
#define MEMORY_BOOTLOAD_START_ADDR						( 0x08000000 )
// 定义bootloader  最大空间
#define MEMORY_BOOTLOAD_MAX_SIZE						( 16*1024 )

// 应用程序起始位置 
#define MEMORY_APP_FW_START_ADDR						( MEMORY_BOOTLOAD_MAX_SIZE + MEMORY_BOOTLOAD_START_ADDR )	
// 应用程序IAP 备份起始位置 
#define MEMORY_IAP_FW_START_ADDR						( MEMORY_INSIDE_IAP_FW_MAX_SIZE + MEMORY_APP_FW_START_ADDR )	
// 应用程序IAP 状态位置用于存储升级状态 2KB
#define MEMORY_IAP_STATE_START_ADDR						( MEMORY_INSIDE_IAP_FW_MAX_SIZE + MEMORY_IAP_FW_START_ADDR )


// DATA 文件信息状态位置 2k
#define FLASH_DATA_INFO_ADDR                       				(MEMORY_IAP_STATE_START_ADDR+4*1024)	

// BURN 文件信息状态位置 2k
#define FLASH_BURN_INFO_ADDR                       				(MEMORY_IAP_STATE_START_ADDR+8*1024)


#elif ( MEMORY_MAP_TABLE ==  STM32_MEMROY_SIZE_256KB )
// 256KB 内存映射

// 内置flash 中允许最大的升级程序大小(256-4-16)/2
#define MEMORY_INSIDE_IAP_FW_MAX_SIZE					( 118*1024 )

// 定义bootloader 起始位置
#define MEMORY_BOOTLOAD_START_ADDR						( 0x08000000 )
// 定义bootloader  最大空间
#define MEMORY_BOOTLOAD_MAX_SIZE						( 16*1024 )

// 应用程序起始位置 
#define MEMORY_APP_FW_START_ADDR						( MEMORY_BOOTLOAD_MAX_SIZE + MEMORY_BOOTLOAD_START_ADDR )	
// 应用程序IAP 备份起始位置 
#define MEMORY_IAP_FW_START_ADDR						( MEMORY_INSIDE_IAP_FW_MAX_SIZE + MEMORY_APP_FW_START_ADDR )	
// 应用程序IAP 状态位置用于存储升级状态 2KB
#define MEMORY_IAP_STATE_START_ADDR						( MEMORY_INSIDE_IAP_FW_MAX_SIZE + MEMORY_IAP_FW_START_ADDR )



#elif ( MEMORY_MAP_TABLE ==  STM32_MEMROY_SIZE_32_128KB )
// 32 128KB 内存映射

// 内置flash 中允许最大的升级程序大小(128-4-16)/2
#define MEMORY_INSIDE_IAP_FW_MAX_SIZE					( 54*1024 )

// 定义bootloader 起始位置
#define MEMORY_BOOTLOAD_START_ADDR						( 0x08000000 )
// 定义bootloader  最大空间
#define MEMORY_BOOTLOAD_MAX_SIZE						( 16*1024 )

// 应用程序起始位置 
#define MEMORY_APP_FW_START_ADDR						( MEMORY_BOOTLOAD_MAX_SIZE + MEMORY_BOOTLOAD_START_ADDR )	
// 应用程序IAP 备份起始位置 
#define MEMORY_IAP_FW_START_ADDR						( MEMORY_INSIDE_IAP_FW_MAX_SIZE + MEMORY_APP_FW_START_ADDR )	
// 应用程序IAP 状态位置用于存储升级状态 2KB
#define MEMORY_IAP_STATE_START_ADDR						( MEMORY_INSIDE_IAP_FW_MAX_SIZE + MEMORY_IAP_FW_START_ADDR )

     
#endif


// 程序重要参数记录区
#define MEMORY_COEFFICIENT_APP_START_ADDR				( MEMORY_IAP_STATE_START_ADDR + 4 )









// 擦除内部flash 
UCHAR8 inside_extern_flash_erase( UINT32 strat_addr, UINT32 erase_size );
// 向内部flash 中写入数据
UCHAR8 inside_extern_flash_write( UINT32 start_addr, UCHAR8 * p_dat , UINT16 dat_len );
// 从内部flash 中读取数据
int inside_extern_flash_read(UINT32 inside_read_addr, UCHAR8 *p_read_buf, INT32 inside_read_len);








#endif





