/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	uart FIFO
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef __UART_FIFO_DRV_H__
#define __UART_FIFO_DRV_H__

#include "header.h"





// 缓冲区最大数据长度
#define UART_FIFO_RX_BUFFER_LEN					5120
// 数据接收list 结构体
typedef struct _UART_FIFO_RX_BUF_
{
	int wpos;
	int rpos;
	int count;
	int r_count;
	UCHAR8 buf[UART_FIFO_RX_BUFFER_LEN];
} UART_FIFO_RX;





// 处理函数
void uart_fifo_extern_rx_isr( UCHAR8 rxd );
void uart_fifo_extern_clear_fifo( void );
int uart_fifo_extern_get_fifo_count( void );
UCHAR8 uart_fifo_extern_get_rx_dat( void );




#endif

