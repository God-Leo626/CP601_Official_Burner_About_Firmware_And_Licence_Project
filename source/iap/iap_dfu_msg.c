/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* 文件名称：	IAP DFU msg
* 内容摘要：	iap
* 文件标识：	无
* 其它说明：	

* 当前版本：	V1.0
*
*修改日期        	版本号              	修改人         		修改内容
* ----------------------------------------------------------------------------------
* 20200519                     V1.0                           Alex                              创建
************************************************************************************/

#include "header.h"






// 在程序升级信息
static IAP_UPGRADE_INFO s_iap_info;

/************************************************************************************************
* 功能描述： 	IAP 程序升级前的初始化检查
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
UCHAR8 iap_msg_extern_upgrade_info_init( UINT32 upgrade_file_len)
{

	// 升级长度判断
	if( upgrade_file_len >  MEMORY_INSIDE_IAP_FW_MAX_SIZE )
	{
		// 文件长度过长
		TRACE_WP("[iap msg]guide state len ERROR len:%d,STOP upgrade\r\n", upgrade_file_len );

		// 结束测试
		s_iap_info.iap_state = IAP_UPGRADE_INFO_STATE_END;
		return RETURN_ERROR;
	}

	// 擦除状态判断
	if( s_iap_info.inside_flash_erase_state > IAP_INSIDE_INFO_FLASH_ERASE_COMPLETE )
	{
		// 擦除完成后已经写入了数据
		// 重新擦除
		s_iap_info.inside_flash_erase_state = IAP_INSIDE_INFO_FLASH_NO_ERASE;
	}

	// 准备升级, 清除状态
	s_iap_info.iap_state = IAP_UPGRADE_INFO_STATE_START;
	s_iap_info.actual_upgrade_len = 0;
	s_iap_info.actual_msg_count = 0;

	return RETURN_SUCCESS;
}


/************************************************************************************************
* 功能描述： 	校验写入到IAP  部分的flash 是否相同
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200518		    	   V1.0 			          Alex		             创建
**************************************************************************************************/
UCHAR8 iap_msg_extern_updata_iap_firmware_check( UINT32 fw_len, UINT32 check_sum )
{
	UINT32 i;
	UINT32 sum;
	UINT32 app_start_addr;
	
	UCHAR8 tmp_buf[4];
	UINT32 *p_app_read_int = (UINT32 *)tmp_buf;


	// 配置和校验首地址
	app_start_addr = MEMORY_IAP_FW_START_ADDR;

	// 启动和校验
	sum=0;
	for ( i = 0; i<fw_len; i+= 4 )
	{
		*p_app_read_int = *(UINT32*)(app_start_addr);
		sum += tmp_buf[0] + tmp_buf[1] + tmp_buf[2] + tmp_buf[3];
		app_start_addr += 4;
	}

	// 和校验值判断
	if ( check_sum == sum )
	{
		TRACE_WP("[iap msg]program inside flash check sum SUCCESS\r\n");
		return RETURN_SUCCESS;
	}
	else
	{
		TRACE_WP("[iap msg]program inside flash check sum ERROR iap:%08X,read:%08X\r\n",sum,check_sum);
		return RETURN_ERROR;
	}
	
}

#define IAP_DEV_INFO

/************************************************************************************************
* 功能描述： 	在程序升级设备信息获取
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void iap_msg_extern_upgrade_dev_info( 	UCHAR8 * p_msg_dat, UINT32 msg_len, 
  												UCHAR8 * p_tx_buff,	UINT32 *p_tx_len )
{

	UINT32 tx_len;
	UINT32 rx_len;
	UINT32 opt_code;  
	UINT32 unix_time;  
	UINT32 tmp;

	UCHAR8 i;
	UCHAR8 buf[32];


	// 设置命令码默认设置应答成功
	p_tx_buff[ IAP_PROTOCOL_CMD ] = IAP_MSG_CMD_DEV_INFO;
	p_tx_buff[ IAP_PROTOCOL_ACK ] = IAP_ACK_OK;


	// 执行PDU 写入位置设置
	tx_len = IAP_PROTOCOL_PDU;
	rx_len = IAP_PROTOCOL_PDU;

	// 获取操作码
	opt_code = U8TU32(p_msg_dat[rx_len], p_msg_dat[rx_len+1],p_msg_dat[rx_len+2], p_msg_dat[rx_len+3]);
	rx_len += 4;
	// 获取UNIX 时间
	unix_time = U8TU32(p_msg_dat[rx_len], p_msg_dat[rx_len+1],p_msg_dat[rx_len+2], p_msg_dat[rx_len+3]);
	rx_len += 4;
	TRACE_WP("[iap_msg]upgrade dev info,opt code:%08X,unix:%d\r\n",opt_code,unix_time);
	
	// 操作码匹配
	if( IAP_OPERATION_CODE == opt_code )
	{
		// 有效操作码
		// 允许进行内置操作
		// 设置设备时间
		time_extern_system_set_now_time(unix_time);	
		system_run_ram.rtc_time_unix = unix_time;
	}

	// unix time
	tmp = system_run_ram.rtc_time_unix;
	p_tx_buff[tx_len++]  = (UCHAR8)((tmp>>24)&0x00ff);
	p_tx_buff[tx_len++]  = (UCHAR8)((tmp>>16)&0x00ff);
	p_tx_buff[tx_len++]  = (UCHAR8)((tmp>>8)&0x00ff);
	p_tx_buff[tx_len++]  = (UCHAR8)(tmp&0x00ff);

	// 设备序列号
	tmp = system_run_ram.device_id;
	p_tx_buff[tx_len++]  = (UCHAR8)((tmp>>24)&0x00ff);
	p_tx_buff[tx_len++]  = (UCHAR8)((tmp>>16)&0x00ff);
	p_tx_buff[tx_len++]  = (UCHAR8)((tmp>>8)&0x00ff);
	p_tx_buff[tx_len++]  = (UCHAR8)(tmp&0x00ff);


	// 程序版本配置
	memset( (void * )buf, 0x00 ,32);
	sprintf((char*)buf,"%s\r\n",SOFTWARE_VER  );
	for(i=0;i<32;i++)
	{
		p_tx_buff[tx_len++] = buf[i];
	}

	// 编译时间
	memset( (void * )buf, 0x00 ,32);
	sprintf((char*)buf,"%s,%s\r\n" ,__DATE__,__TIME__ );
	for(i=0;i<32;i++)
	{
		p_tx_buff[tx_len++] = buf[i];
	}

	// 保留数据
	p_tx_buff[tx_len++] = 0;
	p_tx_buff[tx_len++] = 0;
	p_tx_buff[tx_len++] = 0;
	p_tx_buff[tx_len++] = 0;
	
	*p_tx_len = tx_len;
	
}


// 下为flash 内部编程操作
#define PROGRAM_IAP_MSG

/************************************************************************************************
* 功能描述： 	IAP 写入升级文件开始
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200516		    V1.0 			        Alex		    创建
**************************************************************************************************/
void iap_msg_extern_upgrade_start_up( 	UCHAR8 * p_msg_dat, UINT32 msg_len, 
  												UCHAR8 * p_tx_buff,	UINT32 *p_tx_len )
{
	UCHAR8 ret;
	UINT32 tx_len;
	UINT32 rx_len;
	UINT32 preamble_code;  


	// 设置命令码默认设置应答成功
	p_tx_buff[ IAP_PROTOCOL_CMD ] = IAP_MSG_CMD_START_UP;
	p_tx_buff[ IAP_PROTOCOL_ACK ] = IAP_ACK_OK;


	// 执行PDU 写入位置设置
	tx_len = IAP_PROTOCOL_PDU;
	rx_len = IAP_PROTOCOL_PDU;

	// 获取前导码
	preamble_code = U8TU32(p_msg_dat[rx_len], p_msg_dat[rx_len+1],p_msg_dat[rx_len+2], p_msg_dat[rx_len+3]);
	rx_len += 4;
	TRACE_WP("[iap_msg]upgrade start up,preamble code:%08X\r\n",preamble_code);
	
	// 前导码匹配
	if( IAP_PREAMBLE_CODE == preamble_code )
	{
		// 有效前导数据

		// 获取本次升级要求包数量及校验值
		s_iap_info.require_msg_count = U8TU32(p_msg_dat[rx_len], p_msg_dat[rx_len+1], 
								p_msg_dat[rx_len+2], p_msg_dat[rx_len+3]);
		rx_len += 4;
		s_iap_info.require_upgrade_len = U8TU32(p_msg_dat[rx_len], p_msg_dat[rx_len+1], 
								p_msg_dat[rx_len+2], p_msg_dat[rx_len+3]);
		rx_len += 4;
		s_iap_info.require_check_sum = U8TU32(p_msg_dat[rx_len], p_msg_dat[rx_len+1], 
								p_msg_dat[rx_len+2], p_msg_dat[rx_len+3]);
		rx_len += 4;

		TRACE_WP("[iap msg]upgrade file info:pkt_count=%d,file len=%d,check sum=%08X\r\n",
				s_iap_info.require_msg_count,s_iap_info.require_upgrade_len,s_iap_info.require_check_sum);

		// 初始化升级信息
		ret = iap_msg_extern_upgrade_info_init( s_iap_info.require_upgrade_len );	
		if(ret == RETURN_ERROR)
		{
			// 需升级文件数据长度异常返回错误
			p_tx_buff[ IAP_PROTOCOL_ACK ] = IAP_ACK_PDU_LEN_ERROR;
		}
		else
		{
			TRACE_WP("[iap msg]upgrade flash erase state:%d\r\n",s_iap_info.inside_flash_erase_state);
			if( s_iap_info.inside_flash_erase_state != IAP_INSIDE_INFO_FLASH_ERASE_COMPLETE )
			{
				// 未完成flash 擦除操作，重新擦除flash 
				inside_extern_flash_erase( MEMORY_IAP_FW_START_ADDR , s_iap_info.require_upgrade_len );
				s_iap_info.inside_flash_erase_state = IAP_INSIDE_INFO_FLASH_ERASE_COMPLETE;
				TRACE_WP("[iap msg]upgrade erase flash SUCCESS len:%d\r\n",s_iap_info.require_upgrade_len);
			}
		}
		
	}
	else
	{
		// 无效前导数据包返回错误
		TRACE_WP("[iap_msg]upgrade start up,preamble code ERROR:%08X\r\n",preamble_code);
		p_tx_buff[IAP_PROTOCOL_ACK] = IAP_ACK_PDU_PARA_ERROR;
	}

	// 无应答数据
	p_tx_buff[tx_len++] = 0;
	p_tx_buff[tx_len++] = 0;
	p_tx_buff[tx_len++] = 0;
	p_tx_buff[tx_len++] = 0;
	
	*p_tx_len = tx_len;
	
}


/************************************************************************************************
* 功能描述： 	IAP 在程序升级写入数据
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void iap_msg_extern_upgrade_write_data( UCHAR8 * p_msg_dat, UINT32 msg_len, 
  												UCHAR8 * p_tx_buff,	UINT32 *p_tx_len )
{
	UCHAR8 ret;
	UINT32 tx_len;
	UINT32 rx_len;
	UINT32 tmp;
	UINT32 pack_data_len;
	UINT32 current_pack_index;

	// 写入IAP flash 中
	UCHAR8 *p_dat = NULL;
	UINT32 write_len;
	UINT32 write_addr;

	
	// 设置命令码默认设置应答成功
	p_tx_buff[ IAP_PROTOCOL_CMD ] = IAP_MSG_CMD_WRITE_DATA;
	p_tx_buff[ IAP_PROTOCOL_ACK ] = IAP_ACK_OK;


	// 执行PDU 写入位置设置
	tx_len = IAP_PROTOCOL_PDU;
	rx_len = IAP_PROTOCOL_PDU;

	// 获取当前烧录index
	current_pack_index = U8TU32(p_msg_dat[rx_len], p_msg_dat[rx_len+1],p_msg_dat[rx_len+2], p_msg_dat[rx_len+3]);
	rx_len += 4;
	TRACE_WP("[iap_msg]upgrade write data,Current package No:%d\r\n",current_pack_index);

	// 判断当前包序号与程序处理包序号是否一致
	if( current_pack_index == ( s_iap_info.actual_msg_count + 1 ) )
	{
		// 包序号符合预期
		// 本包数据可用，获取包数据长度
		pack_data_len =  U8TU32(p_msg_dat[rx_len], p_msg_dat[rx_len+1],
									p_msg_dat[rx_len+2], p_msg_dat[rx_len+3]);
		rx_len += 4;
		TRACE_WP("[iap_msg]upgrade write data,pack data len:%d\r\n",pack_data_len);

		// 长度判断
		if( pack_data_len <= IAP_ONE_PACKAGE_MAXIMUM_LEN )
		{
			// 长度比对符合要求

			// 计算写入flash 地址
			write_addr = (MEMORY_IAP_FW_START_ADDR + ( current_pack_index - 1 )*( IAP_ONE_PACKAGE_MAXIMUM_LEN) );

			// 准备写入flash 数据
			p_dat = &p_msg_dat[rx_len];
			s_iap_info.actual_upgrade_len += pack_data_len;

			// 循环写入flash 数据
			while ( pack_data_len > 0 )
			{
				// 计数需写入数据
				write_len = ( pack_data_len >INSIDE_MCU_FLASH_PAGE_SIZE) ? INSIDE_MCU_FLASH_PAGE_SIZE : pack_data_len;

				// 写入数据
				ret = inside_extern_flash_write( write_addr,  p_dat ,  write_len );
				us_nop_delay(100);
				if( ret == RETURN_ERROR )
				{
					// 写入flash 异常
					TRACE_WP("[iap msg]program write inside flash ERROR addr:%08X\r\n",write_addr);
					p_tx_buff[ IAP_PROTOCOL_ACK ] = IAP_ACK_EE_ERROR;
					break;
				}

				// 指针后移计算剩余长度
				write_addr += write_len;
				p_dat += write_len;		
				pack_data_len -= write_len;		
			}

			// 判断是否异常退出
			if( p_tx_buff[ IAP_PROTOCOL_ACK ] == IAP_ACK_OK)
			{
				// 本包数据已处理，等待下一包数据
				s_iap_info.actual_msg_count++;
			}

			// 修改flash 存储状态
			if( s_iap_info.inside_flash_erase_state == IAP_INSIDE_INFO_FLASH_ERASE_COMPLETE )
			{
				// 擦除flash  状态被修改，部分flash 被写入
				s_iap_info.inside_flash_erase_state = IAP_INSIDE_INFO_FLASH_ERASE_WRITE;
			}
			
		}
		else
		{
			// 长度异常
			TRACE_WP("[iap_msg]upgrade write data,ERROR pack data len:%d\r\n",pack_data_len);
			p_tx_buff[ IAP_PROTOCOL_ACK ] = IAP_ACK_PDU_LEN_ERROR;
		}
	}
	else
	{
		// 包序号异常
		TRACE_WP("[iap_msg]upgrade write data,ERROR Current package No:%d,Need package No:%d\r\n",
						current_pack_index , ( s_iap_info.actual_msg_count + 1 ) );
		p_tx_buff[IAP_PROTOCOL_ACK] = IAP_ACK_PDU_PARA_ERROR;
	}

	// 应答期望包计数
	tmp =  s_iap_info.actual_msg_count;
	p_tx_buff[tx_len++]  = (UCHAR8)((tmp>>24)&0x00ff);
	p_tx_buff[tx_len++]  = (UCHAR8)((tmp>>16)&0x00ff);
	p_tx_buff[tx_len++]  = (UCHAR8)((tmp>>8)&0x00ff);
	p_tx_buff[tx_len++]  = (UCHAR8)(tmp&0x00ff);

	*p_tx_len = tx_len;

	
}


/************************************************************************************************
* 功能描述： 	IAP 完成在程序升级
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void iap_msg_extern_upgrade_complete_end( UCHAR8 * p_msg_dat, UINT32 msg_len, 
  												UCHAR8 * p_tx_buff,	UINT32 *p_tx_len )
{
	UCHAR8 ret;
	UINT32 tx_len;
	UINT32 rx_len;
	UINT32 preamble_code;  


	// 设置命令码默认设置应答成功
	p_tx_buff[ IAP_PROTOCOL_CMD ] = IAP_MSG_CMD_COMPLETE_END;
	p_tx_buff[ IAP_PROTOCOL_ACK ] = IAP_ACK_OK;


	// 执行PDU 写入位置设置
	tx_len = IAP_PROTOCOL_PDU;
	rx_len = IAP_PROTOCOL_PDU;

	// 获取前导码
	preamble_code = U8TU32(p_msg_dat[rx_len], p_msg_dat[rx_len+1],p_msg_dat[rx_len+2], p_msg_dat[rx_len+3]);
	rx_len += 4;
	TRACE_WP("[iap_msg]upgrade complete end,preamble code:%08X\r\n",preamble_code);
	
	// 前导码匹配
	if( IAP_POSTERIOR_CODE == preamble_code )
	{
		// 有效前导数据

		// 实际写入长度比对
		if( s_iap_info.actual_upgrade_len  == s_iap_info.require_upgrade_len )
		{
			// 数据长度一致
			// 获取文件校验和
			s_iap_info.require_check_sum = U8TU32(p_msg_dat[rx_len], p_msg_dat[rx_len+1], 
									p_msg_dat[rx_len+2], p_msg_dat[rx_len+3]);
			rx_len += 4;
			
			// 校验和比对
			ret = iap_msg_extern_updata_iap_firmware_check( s_iap_info.require_upgrade_len, s_iap_info.require_check_sum );
			if( ret ==  RETURN_SUCCESS )
			{
				// 校验OK，完成数据升级
				// 记录program 状态更新
				ret = iap_dfu_extern_guide_program_state_iap_replace(IAP_STATE_WAITE_FOR_UPGRADE,
									s_iap_info.require_upgrade_len , s_iap_info.require_check_sum );
				if(ret == RETURN_SUCCESS)
				{
					TRACE_WP("[iap_msg]upgrade complete end,program state SUCCESS\r\n" );		
					sys_work_info |= SYSTEM_FLAG_MCU_RELOAD;
				}
				else
				{
					// 写flash 失败
					TRACE_WP("[iap_msg]upgrade complete end,program state ERROR:%02X\r\n", ret );
					p_tx_buff[IAP_PROTOCOL_ACK] = IAP_ACK_PDU_PARA_ERROR;
				}

			}
			else
			{
				// 和校验失败
				TRACE_WP("[iap_msg]upgrade complete end,sum check ERROR\r\n");
				p_tx_buff[IAP_PROTOCOL_ACK] = IAP_ACK_PDU_PARA_ERROR;
			}
		}
		else
		{
			// 长度不匹配
			TRACE_WP("[iap_msg]upgrade complete end,file len ERROR actual:%d,require:%d\r\n",
						s_iap_info.actual_upgrade_len,s_iap_info.require_upgrade_len);
			p_tx_buff[IAP_PROTOCOL_ACK] = IAP_ACK_PDU_LEN_ERROR;
		}
	
		
	}
	else
	{
		// 无效前导数据包返回错误
		TRACE_WP("[iap_msg]upgrade complete end,preamble code ERROR:%08X\r\n",preamble_code);
		p_tx_buff[IAP_PROTOCOL_ACK] = IAP_ACK_PDU_PARA_ERROR;
	}

	// 无应答数据
	p_tx_buff[tx_len++] = 0;
	p_tx_buff[tx_len++] = 0;
	p_tx_buff[tx_len++] = 0;
	p_tx_buff[tx_len++] = 0;

	*p_tx_len = tx_len;
	
}


#define IAP_DFU_PKT_HANDLE

/************************************************************************************************
* 功能描述： 	在程序升级协议处理程序入口
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void iap_msg_extern_package_handle( UCHAR8 * p_msg_dat, UINT32 msg_len, 
  										UCHAR8 * p_tx_buff,	UINT32 *p_tx_len )
{

	
	TRACE_WP("[iap msg]package cmd:%02X,package len:%d\r\n",p_msg_dat[IAP_PROTOCOL_CMD] ,msg_len);

	// 判断是否需要应答
	if ( IAP_ACK_APP_SEND  == p_msg_dat[USB_MSG_PROTOCOL_ACK] )
	{

		// 应答包的命令字
		p_tx_buff[IAP_PROTOCOL_CMD] = p_msg_dat[IAP_PROTOCOL_ACK];
		
		// 处理应答包命令
		switch ( p_msg_dat[IAP_PROTOCOL_CMD] )
		{
			case IAP_MSG_CMD_DEV_INFO:    
				// 获取设备信息	
				iap_msg_extern_upgrade_dev_info( p_msg_dat, msg_len, usb_msg_tx_buff , p_tx_len );
				break;

			case IAP_MSG_CMD_START_UP:
				// IAP 写入升级文件开始
				iap_msg_extern_upgrade_start_up( p_msg_dat, msg_len, usb_msg_tx_buff , p_tx_len );
				break;
			case IAP_MSG_CMD_WRITE_DATA:
				// IAP 在程序升级写入数据
				iap_msg_extern_upgrade_write_data( p_msg_dat, msg_len, usb_msg_tx_buff , p_tx_len );
				break;
			case IAP_MSG_CMD_COMPLETE_END:
				// IAP 完成在程序升级
				iap_msg_extern_upgrade_complete_end( p_msg_dat, msg_len, usb_msg_tx_buff , p_tx_len );
				break;

		}
		
	}

}



