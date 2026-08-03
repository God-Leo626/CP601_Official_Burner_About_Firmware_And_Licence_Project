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

#ifndef __ISP_CMD_HANDLE_H__
#define __ISP_CMD_HANDLE_H__

#include "header.h"




// ��ָ�����̶�
#define  ISP_CMD_ANALYSIS_BUF_LEN					512

// isp ����ģʽ
#define ISP_RCV_MODE_OK							1
#define ISP_RCV_MODE_FL							5

// ISP ָ������ṹ��
typedef struct _ISP_CMD_ANALYSIS_ST_
{
	UCHAR8 isp_mode;
	UCHAR8 isp_need_len;

	UCHAR8 res1;
	UCHAR8 res2;
	UINT32 isp_len;
	UCHAR8 isp_buf[ISP_CMD_ANALYSIS_BUF_LEN];
} ISP_CMD_ANALYSIS;


extern ISP_CMD_ANALYSIS g_isp_analysis;



void isp_cmd_extern_clear_g_isp_analysis( void );

void isp_cmd_extern_pkt_main_handle(void);

void precise_delay_ms(uint32_t time);
#endif



