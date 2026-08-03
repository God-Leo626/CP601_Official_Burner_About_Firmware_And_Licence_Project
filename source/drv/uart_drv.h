/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	uart
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef __UART_DRV_H__
#define __UART_DRV_H__

#include "header.h"





// �ξ�����485 A
#define BURN_AND_AT									USART1
#define BURN_AND_AT_IRQ								USART1_IRQn
#define BURN_AND_AT_BURN_BAUD						115200
#define BURN_AND_AT_FAST_BAUD						115200
#define BURN_AND_AT_CMD_BAUD						115200

// �ⲿAT ����2
#define EXTERNAL_AT									USART2
#define EXTERNAL_AT_IRQ								USART2_IRQn
#define EXTERNAL_AT_BAUD							115200


// ���Դ���
#define DEBUG										UART4
#define DEBUG_IRQ									UART4_IRQn
#define DEBUG_BAUD									2000000






// ����ʹ��
void uart_extern_usart_periph_clock_init( void );

// burn_and_at �ӿ�
void uart_extern_burn_and_at_uart_init(UINT32 baudrate);
void uart_extern_burn_and_at_uart_close(void);
void uart_IRQ_interrupt_burn_and_at_uart_handle( void );
void uart_extern_burn_and_at_uart_tx_buf(UCHAR8 * p_tx_buf, UINT16 len );

// external_at �ӿ� 
void uart_extern_external_at_uart_init(UINT32 baudrate);
void uart_IRQ_interrupt_external_at_uart_handle( void );
void uart_extern_external_at_uart_tx_buf(UCHAR8 * p_tx_buf, UINT16 len );

// ���Դ���DEBUG
void uart_extern_debug_uart_init(UINT32 baudrate);







#endif

