/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	at handle
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef __AT_CMD_HANDLE_H__
#define __AT_CMD_HANDLE_H__

#include "header.h"




// ÿһ��ATָ��������ʱ��
#define  AT_CMD_INTERVAL_TIME_OUT					2200

// ��ָ�����̶�
#define  AT_CMD_ANALYSIS_BUF_LEN					1024

// AT ָ������ṹ��
typedef struct _AT_CMD_ANALYSIS_ST_
{
	
	UINT32 end_at_time;
	UINT32 at_len;
	UCHAR8 at_buf[AT_CMD_ANALYSIS_BUF_LEN];
} AT_CMD_ANALYSIS;


extern AT_CMD_ANALYSIS g_at_analysis;

// ��������
void at_cmd_extern_tx_string( UCHAR8 * p_str );
void at_cmd_extern_tx_cmd( UCHAR8 * p_tx_buf, UINT16 len );

UCHAR8 at_cmd_extern_analysis_special_cmd_find( void );
UCHAR8 at_cmd_extern_analysis_uart_fifo( UCHAR8 tmp);

void at_cmd_extern_reset_dev_state( void );
void at_cmd_extern_into_factory_handle(void);


void at_cmd_extern_pkt_main_handle(void);


void bouffalo_isp_extern_device_start_burn(void);
void bouffalo_isp_extern_device_end_burn(void);
void bouffalo_isp_extern_device_fail_burn( void );



#endif


