/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	Sys  init 
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef __DATA_STORAGE_FLASH_W25Q_H__
#define __DATA_STORAGE_FLASH_W25Q_H__

#include "header.h"


//SPI flash W25X系列/ Q 系列芯片列表	   
#define DATA_STORAGE_FLASH_ID_W25Q80 				0XEF13 	
#define DATA_STORAGE_FLASH_ID_W25Q16 				0XEF14
#define DATA_STORAGE_FLASH_ID_W25Q32 				0XEF15
#define DATA_STORAGE_FLASH_ID_W25Q64 				0XEF16
#define DATA_STORAGE_FLASH_ID_W25Q128				0XEF17



// Flash SPI CS 管脚定义
#define DATA_FLASH_CS									GPIOB,GPIO_Pin_12
#define DATA_FLASH_CS2									GPIOC,GPIO_Pin_6

#define DATA_FLASH_SPI_W25Q_CS_L						GPIO_ResetBits( DATA_FLASH_CS );GPIO_SetBits( DATA_FLASH_CS2 );
#define DATA_FLASH_SPI_W25Q_CS_H						GPIO_SetBits( DATA_FLASH_CS );


#define DATA_FLASH_SPI_W25Q_CS2_L					GPIO_ResetBits( DATA_FLASH_CS2 );GPIO_SetBits( DATA_FLASH_CS );
#define DATA_FLASH_SPI_W25Q_CS2_H					GPIO_SetBits( DATA_FLASH_CS2 );


// DATA_FLASH spi 指令表
#define DATA_FLASH_SPI_W25Q_WRITE_ENABLE			0X06
#define DATA_FLASH_SPI_W25Q_WRITE_DISABLE			0X04
#define DATA_FLASH_SPI_W25Q_READ_STATUS_REG		0X05
#define DATA_FLASH_SPI_W25Q_WRITE_STATUS_REG		0X01

#define DATA_FLASH_SPI_W25Q_READ_DATA				0X03
#define DATA_FLASH_SPI_W25Q_FAST_READ_DATA			0X0B
#define DATA_FLASH_SPI_W25Q_FAST_READ_DUAL			0X3B

#define DATA_FLASH_SPI_W25Q_PAGE_PROGRAM			0X02
#define DATA_FLASH_SPI_W25Q_BLOCK_ERASE				0XD8
#define DATA_FLASH_SPI_W25Q_SECTOR_ERASE			0X20

#define DATA_FLASH_SPI_W25Q_CHIP_ERASE				0XC7
#define DATA_FLASH_SPI_W25Q_POWER_DOWN			0XB9
#define DATA_FLASH_SPI_W25Q_RELESE_POWER_DOWN	0XAB

#define DATA_FLASH_SPI_W25Q_DEVICE_ID				0XAB
#define DATA_FLASH_SPI_W25Q_MANUFACT_DEVICE_ID		0X90
#define DATA_FLASH_SPI_W25Q_DEDEC_DEVICE_ID		0X9F


extern UCHAR8 storage_flash_w25q_buf[4096];

UINT16 data_storage_flash_extern_w25q_chip_read_id(void);
void data_storage_flash_extern_w25q_read(UCHAR8 *p_buf , UINT32 read_addr, UINT16 read_len);
void data_storage_flash_extern_w25q_write_page(UCHAR8 *p_buf , UINT32 write_addr, UINT16 write_len);
void data_storage_flash_extern_w25q_write_no_check(UCHAR8 *p_buf , UINT32 write_addr, UINT16 write_len);
void data_storage_flash_extern_w25q_write(UCHAR8 *p_buf , UINT32 write_addr, UINT16 write_len);
void data_storage_flash_extern_w25q_erase_chip(void); 	
void data_storage_flash_extern_w25q_erase_sector(UINT32 erase_addr);
UINT32 data_storage_flash_extern_file_check(UINT32 file_len);
void data_storage_flash_extern_w25q_init(void);


#endif

