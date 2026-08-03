/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* 文件名称：	usb msg
* 内容摘要：	usb msg
* 文件标识：	无
* 其它说明：	

* 当前版本：	V1.0
*
*修改日期        	版本号              	修改人         		修改内容
* -----------------------------------------------------------------
* 20200519               V1.0                         Alex                       创建
************************************************************************************/

#include "header.h"


// 数据发送
static UCHAR8 usb_tx_dat[USB_MSG_TX_BUFFER_LEN];
UCHAR8 usb_msg_tx_buff[USB_MSG_TX_BUFFER_LEN];

// USB数据接收结构体
static UART_MSG_APP_PKT usb_rx_dat;


/************************************************************************************************
* 功能描述： 	数据包校验
* 输入参数：   	pkt: 接收到的转义后数据
* 输出参数：	无
* 返回值     ： 	0: 无效数据包，1:有效数据包；
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160324		    V1.0 			        Alex		    创建
**************************************************************************************************/
UCHAR8  usb_extern_msg_check(UCHAR8 *p_msg_dat, UINT32 msg_len)
{
	UINT16  tmp;
	UINT16  crc_check;

	
	tmp = U8TU16( p_msg_dat[ USB_MSG_PROTOCOL_LEN_H] ,  p_msg_dat[ USB_MSG_PROTOCOL_LEN_L]   );

	if(tmp != msg_len)
	{
		// 数据长度不匹配
		TRACE("len_error read=%d,len=%d",tmp,msg_len );
		return 0;
	}

	tmp = U8TU16( p_msg_dat[  msg_len - 2] , p_msg_dat[  msg_len -1]  );
	
	crc_check = protocol_extern_ccitt_crc16_calculation( p_msg_dat , msg_len - 2 , PROTOCOL_INITIAL_VAL );

	if(crc_check != tmp)
	{
		// crc 校验失败
		TRACE("crc_error read=%04X,check=%04X", tmp, crc_check);
		//usb_msg_extern_pkt_crc_error( p_msg_dat[MSG_PROTOCOL_CMD], crc_check);
		usb_msg_extern_pkt_crc_error( 0, 0);
		return 0;
	}

	return 1;

}


/************************************************************************************************
* 功能描述： 	转义保存USB收到的数据
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  usb_extern_get_debug_msg_pkt(UCHAR8 tmp)
{
	static UCHAR8 usb_pkt_flag = 0x00;
	UCHAR8 ret;

	if ( 0 == usb_pkt_flag)
	{
		//等待包分隔标志
		if ( USB_PKT_FLAG == tmp )
		{
			usb_pkt_flag = 1;
			usb_rx_dat.lenth = 0;
		}
	} 
	else
	{
		if ( 2 == usb_pkt_flag )
		{
			//前一个收到的字符是转义字符
			if ( USB_SHIFT_FLAG_PKT == tmp )
			{
				usb_rx_dat.dat[usb_rx_dat.lenth] = USB_PKT_FLAG;
				usb_rx_dat.lenth++;
			}
			else if ( USB_SHIFT_FLAG_SHIFT == tmp )
			{
				usb_rx_dat.dat[usb_rx_dat.lenth] = USB_SHIFT_FLAG;
				usb_rx_dat.lenth++;
			}
			usb_pkt_flag = 1;
		}
		else if ( USB_PKT_FLAG == tmp )
		{
			//收到了分隔标志
			if ( usb_rx_dat.lenth>= USB_MSG_PKT_HEAD_SIZE )
			{
				//收到完整数据包
				ret = usb_extern_msg_check( usb_rx_dat.dat , usb_rx_dat.lenth );
				if( ret == 1 )
				{
					// 包校验成功
					usb_rx_dat.lenth = usb_rx_dat.lenth - 2;
					//TRACE("read pkt len=%d",usb_rx_dat.lenth);
					usb_msg_extern_pkt_handle( usb_rx_dat.dat , usb_rx_dat.lenth );
					//rx_pkt_counts++;
					usb_pkt_flag = 0;
					return  ;
				}
				else
				{
					// 无效数据包
					usb_rx_dat.lenth=0;
				}
				
			}
			else
			{
				//以新收到这个作为包头，前面收到的数据都去掉
				usb_rx_dat.lenth=0;
			}
		}
		else
		{
			if ( USB_SHIFT_FLAG == tmp )
			{
				usb_pkt_flag = 2;	
			}
			else
			{
				usb_pkt_flag = 1;
				usb_rx_dat.dat[usb_rx_dat.lenth] = tmp;
				usb_rx_dat.lenth++;
				//长度检查
				if (usb_rx_dat.lenth >= UART_MSG_RX_BUFFER_LEN-10 )
				{
					//数据包长度超过了允许长度，丢弃
					usb_pkt_flag = 0;
					usb_rx_dat.lenth = 0; 
					TRACE_INFO("usb RCVR Len more 2048...\r\n");
				}
			}
		}
	}

	return  ;
	
}



/************************************************************************************************
* 功能描述： 	usb 数据发送
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_static_send_conv_dat_by_usb( UINT32 msg_length, UCHAR8 * p_msg_dat  )
{
	UINT32 i,len;
	UCHAR8 tmp;
	
	(void)(tmp);
	//TRACE_INFO("Sv send pkt lenth is :%d\r\n",msg_length);

	//写入消息包起始标志
	len = 0;

	usb_tx_dat[len++] = USB_PKT_FLAG;

	//写入消息包数据(包括CRC)，对转义字符进行转换
	for ( i=0; i<msg_length; i++ )
	{
		
		switch(p_msg_dat[i])
		{
			case USB_PKT_FLAG:
				usb_tx_dat[len++] = USB_SHIFT_FLAG;
				usb_tx_dat[len++] = 0x7D;
				break;
			case USB_SHIFT_FLAG:
				usb_tx_dat[len++] = USB_SHIFT_FLAG;
				usb_tx_dat[len++] = 0x5D;
				break;
			default :
				usb_tx_dat[len++] = p_msg_dat[i];
				break;
		}
	}

	//写入消息包结束标志
	usb_tx_dat[len++] = USB_PKT_FLAG;

	if (len > 0)
	{
		//写入转义后的消息包长度(包括起始和结束字符)
		tmp=usb_extern_txrx_send_buf( usb_tx_dat, len);
	}
	
}


/************************************************************************************************
* 功能描述： 	usb crc 校验入口
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_extern_send_pkt_by_usb( UINT32 tx_len, UCHAR8 * p_msg_dat )
{

	UINT16 crc_val;

	//TRACE_INFO("Wifi SpendMsgPkt:%d %d\r\n",tx_len,WorkSysParamSt.WorkMode_st);

	// 约17000个时钟周期  256us	

	p_msg_dat[USB_MSG_PROTOCOL_LEN_H] = (tx_len+2)/256;
	p_msg_dat[USB_MSG_PROTOCOL_LEN_L] = (tx_len+2)%256;
	// 计算CRC值      
	crc_val = protocol_extern_ccitt_crc16_calculation( p_msg_dat , tx_len , PROTOCOL_INITIAL_VAL );
	//TRACE_INFO("CRC :%04X\r\n",crc_val);
	p_msg_dat[tx_len++] = (UCHAR8)((crc_val>>8)&0x00ff);
	p_msg_dat[tx_len++] = (UCHAR8)(crc_val&0x00ff);

	
	usb_msg_static_send_conv_dat_by_usb( tx_len, p_msg_dat );


}



/************************************************************************************************
* 功能描述： 	消息包命令:未知命令
* 输入参数：   	
	msg_length: 消息包的长度，不包括CRC
	p_msg_dat: 指向存放消息包的缓冲指针
	p_tx_buff: 指向应答包缓冲区指针
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_extern_pkt_unknow_cmd( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;


	p_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_EE_ERROR;

	p_tx_buff[msg_tx_len++] = 0;
	p_tx_buff[msg_tx_len++] = 0;
	p_tx_buff[msg_tx_len++] = 0;
	p_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, p_tx_buff );
	
}

/************************************************************************************************
* 功能描述： 	CRC错误校正包
* 输入参数：   	
	msg_length: 消息包的长度，不包括CRC
	p_msg_dat: 指向存放消息包的缓冲指针
	p_tx_buff: 指向应答包缓冲区指针
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_extern_pkt_crc_error(  UCHAR8  cmd,  UINT16 crc )
{
	UINT32 msg_tx_len;
	
	// 应答包的命令字
	usb_msg_tx_buff[USB_MSG_PROTOCOL_CMD ] = cmd;

	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_CRC_ERROR;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;

	usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((crc>>8)&0x00ff);
	usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(crc&0x00ff);


	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	设备发现
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_static_device_find( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;
	UINT32 msg_rx_len;
	UINT32 tmp;
	UCHAR8 buf[64]={0};
	UCHAR8 i;
	

	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;
	// unix time
	tmp = U8TU32(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1], p_msg_dat[msg_rx_len+2], p_msg_dat[msg_rx_len+3]);
	msg_rx_len += 4;
	system_run_ram.rtc_time_unix = tmp;
	TRACE_WP("find get unix=%d\r\n",system_run_ram.rtc_time_unix);

	// 应答信息
	p_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	
	// unix time
	tmp = system_run_ram.rtc_time_unix;
	p_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
	p_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
	p_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
	p_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

	// 设备序列号
	tmp = system_run_ram.device_id;
	p_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
	p_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
	p_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
	p_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);


	sprintf((char*)buf,"%s,%s%s\r\n",SOFTWARE_VER ,__DATE__,__TIME__ );

	for(i=0;i<64;i++)
	{
		p_tx_buff[msg_tx_len++] = buf[i];
	}
	TRACE_WP("Device find recv,len=%d\r\n",msg_tx_len);
	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, p_tx_buff );
	
}


#define BURN_ESP_UPGRADE_WRITE

/************************************************************************************************
* 功能描述： 	burn file 开始前的检查
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
static UCHAR8 burn_fw_static_iap_start_check(unsigned long file_len)
{
	
	// 启动升级
	system_run_ram.burn_iap.upgrade_start = 1;

	// 判断最大数据长度
	if ( file_len > BURN_FW_MAX_FILE_LEN )
	{
		system_run_ram.burn_iap.upgrade_start = 0;
		TRACE_WP("burn_fw_static_iap_start_check LEN=%d\r\n",file_len);
		return 0XFF;
	}

	// 判断flash 操作
	if(system_run_ram.burn_iap.upgrade_flash_erase==2)
	{
		system_run_ram.burn_iap.upgrade_flash_erase  = 0;
	}

	// 清除包计数及文件长度
	system_run_ram.burn_iap.upgrade_pkt_index	= 0;
	system_run_ram.burn_iap.upgrade_start = 1;
	system_run_ram.burn_iap.read_upgrade_file_len=0;
	
	return 0;
}


/************************************************************************************************
* 功能描述： 	IAP开始
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_extern_burn_fw_write_start( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;
	UINT32 msg_rx_len;
	UINT32 tmp;
	
	// 前置校验码
	UINT16 read_pre_check_code;
	UINT16 read_file_pkt_count;
	UINT32 read_file_len;

	UCHAR8	read_data_burn_flag;
	UCHAR8	read_soft_uart_flag;
	
	UCHAR8 ret;
	UCHAR8 i;

	//UCHAR8 *p = (UCHAR8 *)&system_run_ram.burn_iap.rf_setting;
	
	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_PRE_CHECK_CODE)
	{
		// 前置校验码有效
		
		// 文件数据包长度
		read_file_pkt_count = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
		msg_rx_len += 2;
		
		// 获取文件数据长度
		tmp = U8TU32(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1], p_msg_dat[msg_rx_len+2], p_msg_dat[msg_rx_len+3]);
		msg_rx_len += 4;
		read_file_len = tmp;

		read_data_burn_flag = p_msg_dat[msg_rx_len++];
		if( (read_data_burn_flag==0x50) || (read_data_burn_flag==0xA0) )
		{
			// 数据有效
			system_run_ram.burn_iap.data_burn_flag = read_data_burn_flag;
			TRACE_WP("burn data=%02X\r\n",system_run_ram.burn_iap.data_burn_flag);
		}
		else
		{
			TRACE_WP("read_data_burn_flag ERROR=%02X\r\n",read_data_burn_flag);
			usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_CMD_NOT_EXE;
		}
		
		read_soft_uart_flag = p_msg_dat[msg_rx_len++];
		if( (read_soft_uart_flag==0x51) || (read_soft_uart_flag==0xA1) )
		{
			// 数据有效
			system_run_ram.burn_iap.soft_uart_flag = read_soft_uart_flag;
			TRACE_WP("soft_uart_flag=%02X\r\n",system_run_ram.burn_iap.soft_uart_flag);
		}
		else
		{
			TRACE_WP("read_soft_uart_flag ERROR=%02X\r\n",read_soft_uart_flag);
			usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_CMD_NOT_EXE;
		}
		
		// 文件摘要
		for(i=0;i<32;i++)
		{
			system_run_ram.burn_iap.file_des_sha256[i] = p_msg_dat[msg_rx_len++];
			if( msg_rx_len >= msg_length )
			{
				break;
			}
		}
		system_run_ram.burn_iap.file_des_sha256[i] = 0;

		for(i=0;i<32;i++)
		{
			 system_run_ram.burn_iap.file_des_info[i] = p_msg_dat[msg_rx_len++];
		}
		system_run_ram.burn_iap.file_des_info[i] = 0;

		// 获取实际文件长度
		system_run_ram.burn_iap.actual_file_len = U8TU32(
			system_run_ram.burn_iap.file_des_info[0], system_run_ram.burn_iap.file_des_info[1], 
			system_run_ram.burn_iap.file_des_info[2], system_run_ram.burn_iap.file_des_info[3]);

		TRACE_WP("burn fw count=%d,file len=%d,actual_file_len=%d\r\n",read_file_pkt_count,read_file_len,
			system_run_ram.burn_iap.actual_file_len );
		// 文件摘要
		TRACE_WP("SHA256::");
		for(i=0;i<32;i++)
		{
			TRACE_WP("%02X",system_run_ram.burn_iap.file_des_sha256[i] );	
		}
		TRACE_WP("\r\n");	
		
		ret = burn_fw_static_iap_start_check(read_file_len);
		if(ret == 0xff)
		{
			// burn fw iap 校验失败
			usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_CMD_NOT_EXE;
		}
		else
		{
			// 设置文件长度包计数
			system_run_ram.burn_iap.upgrade_pkt_count = read_file_pkt_count;
			system_run_ram.burn_iap.upgrade_file_len = read_file_len;
			
			// 是否需要数据擦除
			TRACE_WP("burn_iap.upgrade_flash_erase=%d\r\n",system_run_ram.burn_iap.upgrade_flash_erase);
			if(system_run_ram.burn_iap.upgrade_flash_erase!=1)
			{
				// 擦除芯片数据
				burn_storage_flash_extern_w25q_erase_chip();
				system_run_ram.burn_iap.upgrade_flash_erase = 1;
			}
			TRACE_WP("burn_iap erase end\r\n");
		}
		
	}
	else
	{
		// 无效前置码
		TRACE_WP("start pre check in BURN fw ERROR read=%04X\r\n", read_pre_check_code);
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	IAP data
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  usb_msg_extern_burn_fw_write_data( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 	msg_tx_len;
	UINT32	msg_rx_len;
	
	// 获取文件数据
	UINT16    read_pkt_index;
	UINT16	read_data_len;
	
	UINT32 	wr_addr = BURN_FW_UPGRADE_START_ADDR;
	UINT32 	wr_len;
	UCHAR8	*p_dat=NULL;
	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;
	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取当前index
	read_pkt_index = U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
	msg_rx_len += 2;
	
	if( read_pkt_index == (system_run_ram.burn_iap.upgrade_pkt_index + 1 ) )
	{
		read_data_len =  U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
		msg_rx_len += 2;
		
		// 判定最大升级包长度
		if(read_data_len <= BURN_FW_UPGRADE_PAGE_SIZE)
		{
			// 切换擦除模式
			if(system_run_ram.burn_iap.upgrade_flash_erase==1)
			{
				system_run_ram.burn_iap.upgrade_flash_erase = 2;
			}

			// 设置写入地址
			wr_addr = (BURN_FW_UPGRADE_START_ADDR + (read_pkt_index-1)*( BURN_FW_UPGRADE_PAGE_SIZE) )  ;
			TRACE_WP("pkt_no=%d,len=%d,addr=%08x.\r\n", read_pkt_index,read_data_len,wr_addr);

			// 设置写入数据源
			p_dat = &p_msg_dat[msg_rx_len];

			// 读取文件长度增加
			system_run_ram.burn_iap.read_upgrade_file_len += read_data_len;

			// 执行数据 PAGE 写入
			while ( read_data_len>0 )
			{
				// 分页写入
				wr_len = (read_data_len>BURN_FW_UPGRADE_PAGE_SIZE) ? BURN_FW_UPGRADE_PAGE_SIZE : read_data_len;
				
				// 写入数据
				burn_storage_flash_extern_w25q_write_no_check(p_dat, wr_addr, (UINT16)wr_len);
				
				wr_addr += wr_len;
				// 指针后移
				p_dat += wr_len;	
				// 计算剩余长度
				read_data_len -= wr_len;		
			}

			// 包下移
			system_run_ram.burn_iap.upgrade_pkt_index++;
			
		}
		else
		{
			// PAGE 异常
			TRACE_WP("dat len err read_pkt_index=%d,data_len=%d,index=%d\r\n",read_pkt_index,read_data_len,system_run_ram.burn_iap.upgrade_pkt_index);
			usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;

		}
	}
	else
	{
		// pkt index 异常
		TRACE_WP("BURN IAP pkt index err read_pkt_index=%d,index=%d\r\n",read_pkt_index,system_run_ram.burn_iap.upgrade_pkt_index);
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
		
	}

	// 数据应答
	usb_msg_tx_buff[msg_tx_len++] = system_run_ram.burn_iap.upgrade_pkt_index/256;
	usb_msg_tx_buff[msg_tx_len++] = system_run_ram.burn_iap.upgrade_pkt_index%256;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	IAP end
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  usb_msg_extern_burn_fw_write_end( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;
	UINT32 msg_rx_len;
	UINT32 tmp;

	UCHAR8 i;

	// 后置引导码
	UINT16 read_post_check_code;
	// 读取文件和校验值
	UINT32 read_file_check_sum;

	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取后置校验码
	read_post_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_post_check_code == BURN_FW_POST_CHECK_CODE)
	{
		// 有效后导数据

		// 数据保留
		msg_rx_len += 2;
		
		// 获取文件校验值 
		tmp = U8TU32(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1], p_msg_dat[msg_rx_len+2], p_msg_dat[msg_rx_len+3]);
		msg_rx_len += 4;
		read_file_check_sum = tmp;

		system_run_ram.burn_iap.upgrade_check_sum = burn_storage_flash_extern_file_check(system_run_ram.burn_iap.upgrade_file_len);
		TRACE_WP("updata end check_sum=%08X,read_sum=%08X,read len=%d,file_len=%d\r\n",system_run_ram.burn_iap.upgrade_check_sum,
			read_file_check_sum,system_run_ram.burn_iap.read_upgrade_file_len,system_run_ram.burn_iap.upgrade_file_len);

		if( read_file_check_sum == system_run_ram.burn_iap.upgrade_check_sum )
		{
			if(system_run_ram.burn_iap.read_upgrade_file_len  == system_run_ram.burn_iap.upgrade_file_len)
			{
				// 校验OK，完成数据升级
				TRACE_WP("UPDATE SUCESS file len=%d\r\n",system_run_ram.burn_iap.read_upgrade_file_len);

				// 准备存储数据
				burn_load_info.upgrade_file_len = system_run_ram.burn_iap.upgrade_file_len;
				burn_load_info.upgrade_check_sum = system_run_ram.burn_iap.upgrade_check_sum;
				burn_load_info.actual_file_len = system_run_ram.burn_iap.actual_file_len;

				burn_load_info.data_burn_flag = system_run_ram.burn_iap.data_burn_flag;
				burn_load_info.soft_uart_flag = system_run_ram.burn_iap.soft_uart_flag;
				
				// 文件摘要
				for(i=0;i<32;i++)
				{
					burn_load_info.file_des_sha256[i] = system_run_ram.burn_iap.file_des_sha256[i];
					burn_load_info.file_des_info[i] = system_run_ram.burn_iap.file_des_info[i];
				}
				burn_load_info.file_des_sha256[i] = 0;
				burn_load_info.file_des_info[i] = 0;

				init_extern_burn_write_flash_data();
				
				TRACE_WP("burn SAVE UPGRADE FILE END ,,, RST device actual:%d\r\n",burn_load_info.actual_file_len);

				// 写入完成，重新启动
				sys_work_info |= SYSTEM_FLAG_MCU_RELOAD;
				
			}
			else
			{
				usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_CMD_NOT_EXE;
			}
		}
		else
		{
			usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_CMD_NOT_EXE;
		}
	
		
	}
	else
	{
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}

	// 数据应答
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}


#define BURN_ESP_UPGRADE_READ

/************************************************************************************************
* 功能描述： 	IAP开始
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_extern_burn_fw_read_start( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;
	UINT32 msg_rx_len;
	UINT32 tmp;
	
	// 前置校验码
	UINT16 read_pre_check_code;

	UCHAR8 i;
	
	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_PRE_CHECK_CODE)
	{
		// 前置校验码有效
		
		// 反馈前置引导码
		tmp = read_pre_check_code;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		// 包个数
		tmp = (burn_load_info.upgrade_file_len+4095)/4096;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		TRACE_WP("read burn_fw_start PKT=%d,len=%d\r\n", tmp , burn_load_info.upgrade_file_len);
		// 文件长度
		tmp = burn_load_info.upgrade_file_len;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		
		// 文件摘要
		for(i=0;i<64;i++)
		{
			usb_msg_tx_buff[msg_tx_len++] = burn_load_info.file_des_info[i];
		}

		// 启动数据传输

		system_run_ram.burn_iap.upgrade_start = 1;

		// 包计数
		system_run_ram.burn_iap.upgrade_pkt_index	= 0;
		system_run_ram.burn_iap.upgrade_pkt_count = (burn_load_info.upgrade_file_len+4095)/4096;

		// 文件长度及校验
		system_run_ram.burn_iap.read_upgrade_file_len=0;
		system_run_ram.burn_iap.upgrade_file_len = burn_load_info.upgrade_file_len;
		system_run_ram.burn_iap.upgrade_check_sum = burn_load_info.upgrade_check_sum;
		system_run_ram.burn_iap.upgrade_flash_erase = 0;
				
	}
	else
	{
		// 无效前置码
		TRACE_WP("file_read_fw_start BURN fw ERROR read=%04X\r\n", read_pre_check_code);
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	IAP data
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  usb_msg_extern_burn_fw_read_data( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 	msg_tx_len;
	UINT32	msg_rx_len;
	UINT32 	tmp;
	
	// 获取文件数据
	UINT16    read_pkt_index;
	UINT16	read_data_len;
	
	UINT32 	wr_addr = BURN_FW_UPGRADE_START_ADDR;
	UINT32 	wr_len;
	UCHAR8	*p_dat=NULL;
	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;
	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取当前index
	read_pkt_index = U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
	msg_rx_len += 2;

	// 包序号比对
	if( read_pkt_index == (system_run_ram.burn_iap.upgrade_pkt_index + 1 ) )
	{

		// 读取长度为一个PAGE
		read_data_len = BURN_FW_UPGRADE_PAGE_SIZE;
		
		// 设置读取地址
		wr_addr = (BURN_FW_UPGRADE_START_ADDR + (read_pkt_index-1)*( BURN_FW_UPGRADE_PAGE_SIZE) )  ;

		// 读取文件长度增加
		system_run_ram.burn_iap.read_upgrade_file_len += read_data_len;

		// 文件长度非4096 倍数
		if(system_run_ram.burn_iap.read_upgrade_file_len > system_run_ram.burn_iap.upgrade_file_len)
		{
			// 回弹长度
			system_run_ram.burn_iap.read_upgrade_file_len = system_run_ram.burn_iap.read_upgrade_file_len-read_data_len;

			// 计算需要长度
			read_data_len = system_run_ram.burn_iap.upgrade_file_len - system_run_ram.burn_iap.read_upgrade_file_len;
			
			// 读取文件长度增加
			system_run_ram.burn_iap.read_upgrade_file_len += read_data_len;
			
			TRACE_WP("....burn not one page,len=%d,file len=%d\r\n",read_data_len,system_run_ram.burn_iap.upgrade_file_len);
		}

		// 包序号
		tmp = read_pkt_index;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		// 包长度
		tmp = read_data_len;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		TRACE_WP("burn pkt_no=%d,len=%d,addr=%08x.msg_tx_len=%d\r\n", read_pkt_index,read_data_len,wr_addr,system_run_ram.burn_iap.read_upgrade_file_len);


		// 设置写入数据源
		p_dat = &usb_msg_tx_buff[msg_tx_len];

		// 设置长度
		msg_tx_len += read_data_len;
		
		// 执行数据 PAGE 写入
		while ( read_data_len>0 )
		{
			// 分页写入
			wr_len = (read_data_len>BURN_FW_UPGRADE_PAGE_SIZE) ? BURN_FW_UPGRADE_PAGE_SIZE : read_data_len;
			
			// 读取数据
			burn_storage_flash_extern_w25q_read(p_dat,wr_addr,(UINT16)wr_len);
			
			wr_addr += wr_len;
			// 指针后移
			p_dat += wr_len;	
			// 计算剩余长度
			read_data_len -= wr_len;		
		}

		
		// 包下移
		system_run_ram.burn_iap.upgrade_pkt_index++;
			
		
	}
	else
	{
		// pkt index 异常
		TRACE_WP("file_read_fw_data BURN err read_pkt_index=%d,index=%d\r\n",read_pkt_index,system_run_ram.burn_iap.upgrade_pkt_index);
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}
 

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	file read end
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  usb_msg_extern_burn_fw_read_end( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;
	UINT32 msg_rx_len;
	UINT32 tmp;
	
	// 后置引导码
	UINT16 read_post_check_code;


	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取后置校验码
	read_post_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_post_check_code == BURN_FW_POST_CHECK_CODE)
	{
		// 有效后导数据

		// 数据保留
		msg_rx_len += 2;
		
		// 反馈后置校验码
		tmp = read_post_check_code;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		// 包个数
		tmp = (burn_load_info.upgrade_file_len+4095)/4096;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		// 文件长度
		tmp = burn_load_info.upgrade_check_sum;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		
	}
	else
	{
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}

	// 数据应答
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}



/************************************************************************************************
* 功能描述： 	erase
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_extern_burn_flash_erase( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;
	UINT32 msg_rx_len;
	
	// 前置校验码
	UINT16 read_pre_check_code;

	WARN_NOUSER(msg_tx_len);
	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_FLASH_ERASE_CODE )
	{
		// 前置校验码有效
		
		// 是否需要数据擦除
		TRACE_WP("burn_flash_erase =%d\r\n",system_run_ram.burn_iap.upgrade_flash_erase);
		// 擦除芯片数据
		burn_storage_flash_extern_w25q_erase_chip();
		system_run_ram.burn_iap.upgrade_flash_erase = 1;
		
	}
	else
	{
		// 无效前置码
		TRACE_WP("burn_flash_erase BURN fw ERROR read=%04X\r\n", read_pre_check_code);
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}



#define DATA_ESP_UPGRADE_WRITE

/************************************************************************************************
* 功能描述： 	data file 开始前的检查
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
static UCHAR8 datafile_static_iap_start_check(unsigned long file_len)
{
	
	// 启动升级
	system_run_ram.data_iap.upgrade_start = 1;

	// 判断最大数据长度
	if ( file_len > DATA_FILE_MAX_FILE_LEN )
	{
		system_run_ram.data_iap.upgrade_start = 0;

		TRACE_WP("datafile_static_iap_start_check LEN=%d\r\n",file_len);
		return 0XFF;
	}

	// 判断flash 操作
	if(system_run_ram.data_iap.upgrade_flash_erase==2)
	{
		system_run_ram.data_iap.upgrade_flash_erase  = 0;
	}

	// 清除包计数及文件长度
	system_run_ram.data_iap.upgrade_pkt_index	= 0;
	system_run_ram.data_iap.upgrade_start = 1;
	system_run_ram.data_iap.read_upgrade_file_len=0;
	
	return 0;
}


/************************************************************************************************
* 功能描述： 	data 开始
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_extern_datafile_write_start( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;
	UINT32 msg_rx_len;
	UINT32 tmp;
	
	// 前置校验码
	UINT16 read_pre_check_code;
	UINT16 read_file_pkt_count;
	UINT32 read_file_len;
	
	UCHAR8 ret;
	UCHAR8 i;
	
	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_PRE_CHECK_CODE)
	{
		// 前置校验码有效
		
		// 文件数据包长度
		read_file_pkt_count = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
		msg_rx_len += 2;
		
		// 获取文件数据长度
		tmp = U8TU32(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1], p_msg_dat[msg_rx_len+2], p_msg_dat[msg_rx_len+3]);
		msg_rx_len += 4;
		read_file_len = tmp;

		// 文件摘要
		for(i=0;i<64;i++)
		{
			system_run_ram.data_iap.file_des_info[i] = p_msg_dat[msg_rx_len++];
			if( msg_rx_len >= msg_length )
			{
				break;
			}
		}
		system_run_ram.data_iap.file_des_info[i] = 0;


		TRACE_WP("data fw count=%d,file len=%d,file info=%s\r\n",read_file_pkt_count,read_file_len,
			system_run_ram.data_iap.file_des_info);
		
		ret = datafile_static_iap_start_check(read_file_len);
		if(ret == 0xff)
		{
			// burn fw iap 校验失败
			usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_CMD_NOT_EXE;
		}
		else
		{
			// 设置文件长度包计数
			system_run_ram.data_iap.upgrade_pkt_count = read_file_pkt_count;
			system_run_ram.data_iap.upgrade_file_len = read_file_len;
			
			// 是否需要数据擦除
			TRACE_WP("data_iap.upgrade_flash_erase=%d\r\n",system_run_ram.data_iap.upgrade_flash_erase);
			if(system_run_ram.data_iap.upgrade_flash_erase!=1)
			{
				// 擦除芯片数据
				data_storage_flash_extern_w25q_erase_chip();
				system_run_ram.data_iap.upgrade_flash_erase = 1;
			}
			TRACE_WP("burn_iap erase end\r\n");
		}
		
	}
	else
	{
		// 无效前置码
		TRACE_WP("start pre check in data fw ERROR read=%04X\r\n", read_pre_check_code);
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	data  data
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  usb_msg_extern_datafile_write_data( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 	msg_tx_len;
	UINT32	msg_rx_len;
	
	// 获取文件数据
	UINT16    read_pkt_index;
	UINT16	read_data_len;
	
	UINT32 	wr_addr = BURN_FW_UPGRADE_START_ADDR;
	UINT32 	wr_len;
	UCHAR8	*p_dat=NULL;
	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;
	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取当前index
	read_pkt_index = U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
	msg_rx_len += 2;
	
	if( read_pkt_index == (system_run_ram.data_iap.upgrade_pkt_index + 1 ) )
	{
		read_data_len =  U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
		msg_rx_len += 2;
		
		// 判定最大升级包长度
		if(read_data_len <= BURN_FW_UPGRADE_PAGE_SIZE)
		{
			// 切换擦除模式
			if(system_run_ram.data_iap.upgrade_flash_erase==1)
			{
				system_run_ram.data_iap.upgrade_flash_erase = 2;
			}

			// 设置写入地址
			wr_addr = (BURN_FW_UPGRADE_START_ADDR + (read_pkt_index-1)*( BURN_FW_UPGRADE_PAGE_SIZE) )  ;
			//TRACE_WP("pkt_no=%d,len=%d,addr=%08x.\r\n", read_pkt_index,read_data_len,wr_addr);

			// 设置写入数据源
			p_dat = &p_msg_dat[msg_rx_len];

			// 读取文件长度增加
			system_run_ram.data_iap.read_upgrade_file_len += read_data_len;

			// 执行数据 PAGE 写入
			while ( read_data_len>0 )
			{
				// 分页写入
				wr_len = (read_data_len>BURN_FW_UPGRADE_PAGE_SIZE) ? BURN_FW_UPGRADE_PAGE_SIZE : read_data_len;
				
				// 写入数据
				data_storage_flash_extern_w25q_write_no_check(p_dat, wr_addr, (UINT16)wr_len);
				
				wr_addr += wr_len;
				// 指针后移
				p_dat += wr_len;	
				// 计算剩余长度
				read_data_len -= wr_len;		
			}

			// 包下移
			system_run_ram.data_iap.upgrade_pkt_index++;
			
		}
		else
		{
			// PAGE 异常
			TRACE_WP("data dat len err read_pkt_index=%d,data_len=%d,index=%d\r\n",read_pkt_index,read_data_len,system_run_ram.data_iap.upgrade_pkt_index);
			usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
		}
	}
	else
	{
		// pkt index 异常
		TRACE_WP("data IAP pkt index err read_pkt_index=%d,index=%d\r\n",read_pkt_index,system_run_ram.data_iap.upgrade_pkt_index);
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}

	// 数据应答
	usb_msg_tx_buff[msg_tx_len++] = system_run_ram.data_iap.upgrade_pkt_index/256;
	usb_msg_tx_buff[msg_tx_len++] = system_run_ram.data_iap.upgrade_pkt_index%256;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	data end
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  usb_msg_extern_datafile_write_end( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;
	UINT32 msg_rx_len;
	UINT32 tmp;

	UCHAR8 i;

	// 后置引导码
	UINT16 read_post_check_code;
	// 读取文件和校验值
	UINT32 read_file_check_sum;

	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取后置校验码
	read_post_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_post_check_code == BURN_FW_POST_CHECK_CODE)
	{
		// 有效后导数据

		// 数据保留
		msg_rx_len += 2;
		
		// 获取文件校验值 
		tmp = U8TU32(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1], p_msg_dat[msg_rx_len+2], p_msg_dat[msg_rx_len+3]);
		msg_rx_len += 4;
		read_file_check_sum = tmp;

		system_run_ram.data_iap.upgrade_check_sum = data_storage_flash_extern_file_check(system_run_ram.data_iap.upgrade_file_len);
		TRACE_WP("data updata end check_sum=%08X,read_sum=%08X,read len=%d,file_len=%d\r\n",system_run_ram.data_iap.upgrade_check_sum,
			read_file_check_sum,system_run_ram.data_iap.read_upgrade_file_len,system_run_ram.data_iap.upgrade_file_len);

		if( read_file_check_sum == system_run_ram.data_iap.upgrade_check_sum )
		{
			if(system_run_ram.data_iap.read_upgrade_file_len  == system_run_ram.data_iap.upgrade_file_len)
			{
				// 校验OK，完成数据升级
				TRACE_WP("data UPDATE SUCESS file len=%d\r\n",system_run_ram.data_iap.read_upgrade_file_len);

				// 准备存储数据
				data_load_info.upgrade_file_len = system_run_ram.data_iap.upgrade_file_len;
				data_load_info.upgrade_check_sum = system_run_ram.data_iap.upgrade_check_sum;

				// 文件摘要
				for(i=0;i<64;i++)
				{
					data_load_info.file_des_info[i] = system_run_ram.data_iap.file_des_info[i];
				}
			
				// 写入数据
				init_extern_data_write_flash_data();
				
				TRACE_WP("data SAVE UPGRADE FILE END  ,,, RST device\r\n");

				// 写入完成，重新启动
				sys_work_info |= SYSTEM_FLAG_MCU_RELOAD;
				
			}
			else
			{
				usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_CMD_NOT_EXE;
			}
		}
		else
		{
			usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_CMD_NOT_EXE;
		}
	
		
	}
	else
	{
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}

	// 数据应答
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}


#define BURN_ESP_UPGRADE_READ

/************************************************************************************************
* 功能描述： 	data 开始
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_extern_datafile_read_start( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;
	UINT32 msg_rx_len;
	UINT32 tmp;
	
	// 前置校验码
	UINT16 read_pre_check_code;

	UCHAR8 i;
	
	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_PRE_CHECK_CODE)
	{
		// 前置校验码有效
		
		// 反馈前置引导码
		tmp = read_pre_check_code;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		// 包个数
		tmp = (data_load_info.upgrade_file_len+4095)/4096;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		TRACE_WP("read data_fw_start PKT=%d,len=%d\r\n", tmp , data_load_info.upgrade_file_len);
		// 文件长度
		tmp = data_load_info.upgrade_file_len;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		
		// 文件摘要
		for(i=0;i<64;i++)
		{
			usb_msg_tx_buff[msg_tx_len++] = data_load_info.file_des_info[i];
		}

		// 启动数据传输

		system_run_ram.data_iap.upgrade_start = 1;

		// 包计数
		system_run_ram.data_iap.upgrade_pkt_index	= 0;
		system_run_ram.data_iap.upgrade_pkt_count = (data_load_info.upgrade_file_len+4095)/4096;

		// 文件长度及校验
		system_run_ram.data_iap.read_upgrade_file_len=0;
		system_run_ram.data_iap.upgrade_file_len = data_load_info.upgrade_file_len;
		system_run_ram.data_iap.upgrade_check_sum = data_load_info.upgrade_check_sum;
		system_run_ram.data_iap.upgrade_flash_erase = 0;
				
	}
	else
	{
		// 无效前置码
		TRACE_WP("file_read_fw_start BURN fw ERROR read=%04X\r\n", read_pre_check_code);
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	data data
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  usb_msg_extern_datafile_read_data( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 	msg_tx_len;
	UINT32	msg_rx_len;
	UINT32 	tmp;
	
	// 获取文件数据
	UINT16    read_pkt_index;
	UINT16	read_data_len;
	
	UINT32 	wr_addr = BURN_FW_UPGRADE_START_ADDR;
	UINT32 	wr_len;
	UCHAR8	*p_dat=NULL;
	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;
	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取当前index
	read_pkt_index = U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
	msg_rx_len += 2;

	// 包序号比对
	if( read_pkt_index == (system_run_ram.data_iap.upgrade_pkt_index + 1 ) )
	{

		// 读取长度为一个PAGE
		read_data_len = BURN_FW_UPGRADE_PAGE_SIZE;
		
		// 设置读取地址
		wr_addr = (BURN_FW_UPGRADE_START_ADDR + (read_pkt_index-1)*( BURN_FW_UPGRADE_PAGE_SIZE) )  ;

		// 读取文件长度增加
		system_run_ram.data_iap.read_upgrade_file_len += read_data_len;

		// 文件长度非4096 倍数
		if(system_run_ram.data_iap.read_upgrade_file_len > system_run_ram.data_iap.upgrade_file_len)
		{
			// 回弹长度
			system_run_ram.data_iap.read_upgrade_file_len = system_run_ram.data_iap.read_upgrade_file_len-read_data_len;

			// 计算需要长度
			read_data_len = system_run_ram.data_iap.upgrade_file_len - system_run_ram.data_iap.read_upgrade_file_len;
			
			// 读取文件长度增加
			system_run_ram.data_iap.read_upgrade_file_len += read_data_len;
			
			TRACE_WP("....data not one page,len=%d\r\n",read_data_len);
		}

		// 包序号
		tmp = read_pkt_index;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		// 包长度
		tmp = read_data_len;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		TRACE_WP("data pkt_no=%d,len=%d,addr=%08x.msg_tx_len=%d\r\n", read_pkt_index,read_data_len,wr_addr,system_run_ram.data_iap.read_upgrade_file_len);


		// 设置写入数据源
		p_dat = &usb_msg_tx_buff[msg_tx_len];

		// 设置长度
		msg_tx_len += read_data_len;
		
		// 执行数据 PAGE 写入
		while ( read_data_len>0 )
		{
			// 分页写入
			wr_len = (read_data_len>BURN_FW_UPGRADE_PAGE_SIZE) ? BURN_FW_UPGRADE_PAGE_SIZE : read_data_len;
			
			// 读取数据
			data_storage_flash_extern_w25q_read(p_dat,wr_addr,(UINT16)wr_len);
			
			wr_addr += wr_len;
			// 指针后移
			p_dat += wr_len;	
			// 计算剩余长度
			read_data_len -= wr_len;		
		}

		
		// 包下移
		system_run_ram.data_iap.upgrade_pkt_index++;
			
		
	}
	else
	{
		// pkt index 异常
		TRACE_WP("datafile_read_fw_data BURN err read_pkt_index=%d,index=%d\r\n",read_pkt_index,system_run_ram.data_iap.upgrade_pkt_index);
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}
 

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	data file read end
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  usb_msg_extern_datafile_read_end( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;
	UINT32 msg_rx_len;
	UINT32 tmp;
	
	// 后置引导码
	UINT16 read_post_check_code;


	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取后置校验码
	read_post_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_post_check_code == BURN_FW_POST_CHECK_CODE)
	{
		// 有效后导数据

		// 数据保留
		msg_rx_len += 2;

		data_load_info.upgrade_check_sum = data_storage_flash_extern_file_check(system_run_ram.data_iap.upgrade_file_len);
		
		// 反馈后置校验码
		tmp = read_post_check_code;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		// 包个数
		tmp = (data_load_info.upgrade_file_len+4095)/4096;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);

		// 文件check sum
		tmp = data_load_info.upgrade_check_sum;
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
		usb_msg_tx_buff[msg_tx_len++] = (UCHAR8)(tmp&0x00ff);
		TRACE_WP("datafile_read_end check sum=%08X\r\n",data_load_info.upgrade_check_sum);
		
	}
	else
	{
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}

	// 数据应答
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}



/************************************************************************************************
* 功能描述： 	erase
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_extern_data_flash_erase( UINT16 msg_length, UCHAR8 * p_msg_dat, UCHAR8 * p_tx_buff )
{
	UINT32 msg_tx_len;
	UINT32 msg_rx_len;
	
	// 前置校验码
	UINT16 read_pre_check_code;

	WARN_NOUSER(msg_tx_len);
	
	// 应答信息
	usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_OK;

	msg_tx_len = USB_MSG_PKT_HEAD_SIZE;
	msg_rx_len = USB_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_FLASH_ERASE_CODE )
	{
		// 前置校验码有效
		
		// 是否需要数据擦除
		TRACE_WP("data_flash_erase =%d\r\n",system_run_ram.burn_iap.upgrade_flash_erase);
		// 擦除芯片数据
		data_storage_flash_extern_w25q_erase_chip();
		system_run_ram.data_iap.upgrade_flash_erase = 1;
		
	}
	else
	{
		// 无效前置码
		TRACE_WP("data_flash_erase file ERROR read=%04X\r\n", read_pre_check_code);
		usb_msg_tx_buff[USB_MSG_PROTOCOL_ACK] = USB_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	usb_msg_tx_buff[msg_tx_len++] = 0;
	usb_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	usb_msg_extern_send_pkt_by_usb( msg_tx_len, usb_msg_tx_buff );
	
}







#define USB_MSG_PKT_HANDLE

/************************************************************************************************
* 功能描述： 	MSG处理程序入口
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void usb_msg_extern_pkt_handle(UCHAR8 *p_msg_dat, UINT32 msg_len)
{
	UINT32 tx_len;

	
	
	TRACE_WP(" usb msg len=%d ,cmd=%02X,ACK=%02X\r\n",msg_len, 
		p_msg_dat[USB_MSG_PROTOCOL_CMD]  ,p_msg_dat[USB_MSG_PROTOCOL_ACK]);

	if ( USB_MSG_ACK_APP_SEND  == p_msg_dat[USB_MSG_PROTOCOL_ACK] )
	{

		// 应答包的命令字
		usb_msg_tx_buff[USB_MSG_PROTOCOL_CMD] = p_msg_dat[USB_MSG_PROTOCOL_CMD];
		
		// 处理应答包命令
		switch ( p_msg_dat[USB_MSG_PROTOCOL_CMD] )
		{
		
			// 设备信息获取		
			case USB_MSG_CMD_DEVICE_FIND:      		
				usb_msg_static_device_find(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;

			// BURN ESP UPGRADE WRITE
			case USB_MSG_CMD_BURN_FW_W_START:
				// 文件写入
				usb_msg_extern_burn_fw_write_start(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			case USB_MSG_CMD_BURN_FW_W_DATA:
				usb_msg_extern_burn_fw_write_data(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			case USB_MSG_CMD_BURN_FW_W_END:
				usb_msg_extern_burn_fw_write_end(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			// BURN ESP UPGRADE READ
			case USB_MSG_CMD_BURN_FW_R_START:
				// 文件读取
				usb_msg_extern_burn_fw_read_start(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			case USB_MSG_CMD_BURN_FW_R_DATA:
				usb_msg_extern_burn_fw_read_data(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			case USB_MSG_CMD_BURN_FW_R_END:
				usb_msg_extern_burn_fw_read_end(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			// BURN ESP UPGRADE FLASH ERASE 
			case USB_MSG_CMD_BURN_FLASH_ERASE:
				// 启动flash 擦除
				usb_msg_extern_burn_flash_erase(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;	

			// DATA file  WRITE
			case USB_MSG_CMD_DATA_W_START:
				// 文件写入
				usb_msg_extern_datafile_write_start(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			case USB_MSG_CMD_DATA_W_DATA:
				usb_msg_extern_datafile_write_data(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			case USB_MSG_CMD_DATA_W_END:
				usb_msg_extern_datafile_write_end(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			// DATA FILE UPGRADE READ
			case USB_MSG_CMD_DATA_R_START:
				// 文件读取
				usb_msg_extern_datafile_read_start(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			case USB_MSG_CMD_DATA_R_DATA:
				usb_msg_extern_datafile_read_data(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			case USB_MSG_CMD_DATA_R_END:
				usb_msg_extern_datafile_read_end(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
			// DATA FLASH ERASE 
			case USB_MSG_CMD_DATA_FLASH_ERASE:
				// 启动flash 擦除
				usb_msg_extern_data_flash_erase(msg_len, p_msg_dat, usb_msg_tx_buff);
				break;
				

			// IAP 相关指令
			case IAP_MSG_CMD_DEV_INFO:
			case IAP_MSG_CMD_START_UP:
			case IAP_MSG_CMD_WRITE_DATA:
			case IAP_MSG_CMD_COMPLETE_END:
				// IAP 程序处理函数
				iap_msg_extern_package_handle( p_msg_dat, msg_len, usb_msg_tx_buff , &tx_len );
				// 发送应答包
				usb_msg_extern_send_pkt_by_usb( tx_len, usb_msg_tx_buff );
				break;		
				
	
			default:
				usb_msg_extern_pkt_unknow_cmd( msg_len, p_msg_dat, usb_msg_tx_buff );
				break;
		}
		
	}

}






