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
#include "Header.h"



// 协议缓冲区
//PROTOCOL_MSG_PACKAGE protocol_msg;
//UCHAR8 protocol_tx_msg_buff[PROTOCOL_PACKAGE_MAX_LEN];


// 协议数据发送
#define PROTOCOL_CONVERT_SEND

/************************************************************************************************
* 功能描述： 	协议数据转换
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	
* 其它说明：
* 修改记录：   
* 修改日期		版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200520		    	   V1.0 			          Alex		              创建
**************************************************************************************************/
UINT32 protocol_extern_package_buff_convert(UCHAR8 *p_dst_buff, UCHAR8 *p_str_buff, UINT32 str_len)
{
	UINT32 i;
	UINT32 dst_len;

	for ( i=0; i < str_len; i++)
	{
		if ( PROTOCOL_PKT_FLAG == p_str_buff[i] )
		{
			p_dst_buff[dst_len++] = PROTOCOL_SHIFT_FLAG;
			p_dst_buff[dst_len++] = PROTOCOL_SHIFT_FLAG_PKT;
		}
		else if ( PROTOCOL_SHIFT_FLAG == p_str_buff[i] )
		{
			p_dst_buff[dst_len++] = PROTOCOL_SHIFT_FLAG;
			p_dst_buff[dst_len++] = PROTOCOL_SHIFT_FLAG_SHIFT;
		}
		else
		{
			p_dst_buff[dst_len++] = p_str_buff[i];
		}
	}
	
	return dst_len;
	
}


/************************************************************************************************
* 功能描述： 	协议数据包发送
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	
* 其它说明：
* 修改记录：   
* 修改日期		版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200520		    	   V1.0 			          Alex		              创建
**************************************************************************************************/
UCHAR8 protocol_extern_package_send(UCHAR8 *p_msg_buff, UINT32 msg_len)
{
	UCHAR8 buf[PROTOCOL_PACKAGE_MAX_LEN] = {0};
	UCHAR8 crc_buf[2];
	UINT16 msg_crc_val;
	UINT32 send_len;


	// CRC 计算
	msg_crc_val = protocol_extern_ccitt_crc16_calculation( p_msg_buff , msg_len , PROTOCOL_INITIAL_VAL );
	crc_buf[0] = (msg_crc_val>>8)&0xff;
	crc_buf[1] = msg_crc_val&0xff;

	// 协议数据转换
	send_len = 0;
	buf[send_len] = PROTOCOL_PKT_FLAG;
	send_len += protocol_extern_package_buff_convert( &buf[send_len], p_msg_buff, msg_len);
	send_len += protocol_extern_package_buff_convert( &buf[send_len], crc_buf, 2);
	buf[send_len] = PROTOCOL_PKT_FLAG;
	
	//SerialPortSendData((char *)buf, send_len);

	return TRUE;
}

// 协议校验与协议数据处理
#define PROTOCOL_CHECK_RECV

/************************************************************************************************
* 功能描述： 	协议数据包校验
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	
* 其它说明：
* 修改记录：   
* 修改日期		版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200520		    	   V1.0 			          Alex		              创建
**************************************************************************************************/
UCHAR8 protocol_extern_package_msg_check(UCHAR8 *p_msg_buff, UINT32 msg_len)
{
	UINT16  tmp;
	UINT16  crc_check;

	// 数据包长度判断
	tmp = U8TU16( p_msg_buff[ PROTOCOL_OFFSET_LEN_H] ,  p_msg_buff[ PROTOCOL_OFFSET_LEN_L]   );
	if(tmp != msg_len)
	{
		// 数据长度不匹配
		TRACE_WP("[protocol]msg package check len ERROR,package len:%d,read len:%d\r\n",tmp,msg_len );
		return RETURN_ERROR;
	}

	// 获取crc 校验值
	tmp = U8TU16( p_msg_buff[  msg_len - 2] , p_msg_buff[  msg_len -1]  );
	// 计算协议包校验值
	crc_check = protocol_extern_ccitt_crc16_calculation( p_msg_buff , msg_len - 2 , PROTOCOL_INITIAL_VAL );
	// CRC 校验判断
	if(crc_check != tmp)
	{
		// crc 校验失败
		TRACE_WP("[protocol]msg package check CRC ERROR,package crc:%d,read crc:%d\r\n", tmp, crc_check );
		return RETURN_ERROR;
	}

	return RETURN_SUCCESS;

}


/************************************************************************************************
* 功能描述： 	协议数据接收及转义处理
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	
* 其它说明：
* 修改记录：   
* 修改日期		版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200520		    	   V1.0 			          Alex		              创建
**************************************************************************************************/
UCHAR8 protocol_extern_receive_package_msg_handle( UCHAR8 recv_tmp,
                                      	UCHAR8 *p_msg_buff, UINT32 *p_msg_len,UINT32 *p_recv_pkt_flag,
                                      	LP_PROTOCOL_RUNNING_FUNC_HANLE   lp_protocol_func_handle  )
{
	UCHAR8 ret;

	// 第一次获取数据
	if ( 0 == *p_recv_pkt_flag)
	{
		// 等待包分隔标志，等待协议标志位
		if ( PROTOCOL_PKT_FLAG == recv_tmp )
		{
			// 切换为常规数据清除缓冲区
			*p_recv_pkt_flag = 1;
			*p_msg_len = 0;
		}
	} 
	else
	{
		// 是否需要转义
		if ( 2 == *p_recv_pkt_flag )
		{
			//前一个收到的字符是转义字符
			// 执行协议转义反解码
			if ( PROTOCOL_SHIFT_FLAG_PKT == recv_tmp )
			{
				p_msg_buff[*p_msg_len] = PROTOCOL_PKT_FLAG;
				*p_msg_len++;
			}
			else if ( PROTOCOL_SHIFT_FLAG_SHIFT == recv_tmp )
			{
				p_msg_buff[*p_msg_len] = PROTOCOL_SHIFT_FLAG;
				*p_msg_len++;
			}

			// 切换为常规数据
			*p_recv_pkt_flag = 1;
		}
		else if ( PROTOCOL_PKT_FLAG == recv_tmp )
		{
			// 判断是否完成一帧协议数据
			// 数据长度是否满足一帧数据最基本要求
			if ( *p_msg_len >= PROTOCOL_PACKAGE_MIN_SIZE )
			{
				// 收到完整数据包，进行数据校验
				ret = protocol_extern_package_msg_check( p_msg_buff , *p_msg_len );
				if( ret == RETURN_SUCCESS )
				{
					// 包校验成功

					// 完整包处理函数，除去CRC 
					*p_msg_len = *p_msg_len - 2;

					// 获取到有效包，并且执行处理函数
					lp_protocol_func_handle( p_msg_buff, *p_msg_len );

					// 协议解析完成清除标志位
					*p_recv_pkt_flag = 0;
					
					return  RETURN_SUCCESS;
				}
				else
				{
					// 无效数据包
					// 协议解析完成清除标志位
					*p_msg_len = 0;
				}
				
			}
			else
			{
				//以新收到这个作为包头，前面收到的数据都去掉
				// 协议解析完成清除标志位
				*p_msg_len = 0;
			}
		}
		else
		{
			if ( PROTOCOL_SHIFT_FLAG == recv_tmp )
			{
				// 转义数据
				*p_recv_pkt_flag = 2;	
			}
			else
			{
				// 常规数据
				*p_recv_pkt_flag = 1;

				// 记录到缓冲区
				p_msg_buff[*p_msg_len] = recv_tmp;
				*p_msg_len++;
				
				//长度检查
				if ( *p_msg_len >= PROTOCOL_PACKAGE_MAX_LEN-10 )
				{
					//数据包长度超过了允许长度，丢弃
					// 协议解析完成清除标志位
					*p_recv_pkt_flag = 0;
					*p_msg_len = 0; 
					TRACE_INFO("[protocol]receive package but len ERROR,len:%d...\r\n",PROTOCOL_PACKAGE_MAX_LEN);
				}
			}
		}
		
	}

	return RETURN_ERROR;
	
}










































