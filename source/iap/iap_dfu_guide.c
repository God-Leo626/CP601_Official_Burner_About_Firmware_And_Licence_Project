/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* 文件名称：	IAP DFU guide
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



// 下为flash 内部编程操作
#define PROGRAM_INSIDE_FLASH

/************************************************************************************************
* 功能描述： 	iap 已经被替代，IAP 升级成功修改state
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200518		    	   V1.0 			          Alex		             创建
**************************************************************************************************/
UCHAR8 iap_dfu_extern_guide_program_state_iap_replace( UINT32 state,UINT32 file_len,UINT32 file_sum) 
{
	UCHAR8 ret;
	IAP_DFU_STATE_MEMORY iap_state;
	
	// 存储结果
	iap_state.proving_start = IAP_DFU_PROVING_START;
	iap_state.proving_end = IAP_DFU_PROVING_END;
	
	// 更新状态位已完成
	iap_state.iap_fw_state = state;

	// 参数修改
	iap_state.iap_fw_len = file_len;
	iap_state.iap_fw_sum = file_sum;
	
	// 存储flash 中数据
	inside_extern_flash_erase(MEMORY_IAP_STATE_START_ADDR, sizeof( IAP_DFU_STATE_MEMORY ) );
	us_nop_delay(100);
	ret = inside_extern_flash_write( MEMORY_IAP_STATE_START_ADDR ,  
						(UCHAR8 * )&iap_state, sizeof( IAP_DFU_STATE_MEMORY ) );
	us_nop_delay(100);
	if( ret == RETURN_ERROR)
	{
		// flash 异常写入
		TRACE_WP("[iap dfu]guide program state iap replace:%02X\r\n", ret );
		return RETURN_ERROR;
	}

	// 记录state 完成
	TRACE_WP("[iap dfu]guide program replace write STATE SUCCESS:state:%08X,file len:%d,sum:%08X\r\n", 
				iap_state.iap_fw_state , iap_state.iap_fw_len , iap_state.iap_fw_sum );
	
	return RETURN_SUCCESS;	
}

/************************************************************************************************
* 功能描述： 	校验IAP 写入到APP 部分的flash 是否相同
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200518		    	   V1.0 			          Alex		             创建
**************************************************************************************************/
UCHAR8 iap_dfu_extern_updata_app_firmware_check( UINT32 fw_len, UINT32 check_sum )
{
	UINT32 i;
	UINT32 sum=0;
	UINT32 app_start_addr;
	
	UCHAR8 tmp_buf[4];
	UINT32 *p_app_read_int = (UINT32 *)tmp_buf;


	// 配置和校验首地址
	app_start_addr = MEMORY_APP_FW_START_ADDR;

	// 启动和校验
	for ( i = 0; i<fw_len; i+= 4 )
	{
		*p_app_read_int = *(UINT32*)(app_start_addr);
		sum += tmp_buf[0] + tmp_buf[1] + tmp_buf[2] + tmp_buf[3];
		app_start_addr += 4;
	}

	// 和校验值判断
	if ( check_sum == sum )
	{
		TRACE_WP("[iap dfu]program inside flash check sum SUCCESS\r\n");
		return RETURN_SUCCESS;
	}
	else
	{
		TRACE_WP("[iap dfu]program inside flash check sum ERROR app:%08X,iap:%08X\r\n",sum,check_sum);
		return RETURN_ERROR;
	}
	
}

/************************************************************************************************
* 功能描述： 	从外部Flash中读取MCU程序，写入MCU内部Flash 中
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200518		    	   V1.0 			          Alex		             创建
**************************************************************************************************/
UCHAR8 iap_dfu_extern_guide_program_inside_flash( UINT32 fw_len ) 
{
	UCHAR8 ret;
	UINT16 i;
	UINT16 read_byte;
	UINT32 guide_len;
	UINT32 app_start_addr;
	UINT32 iap_start_addr;
	UINT32 read_iap_check_sum ;

	// 定义写入缓冲区页操作缓冲区
	UCHAR8 p_flash_page[INSIDE_MCU_FLASH_PAGE_SIZE];


	// 地址定义
	app_start_addr = MEMORY_APP_FW_START_ADDR;
	iap_start_addr = MEMORY_IAP_FW_START_ADDR;
	// 写入长度和校验码清除
	guide_len = fw_len;
	read_iap_check_sum = 0;

	// 擦除APP 程序空间
	ret = inside_extern_flash_erase( MEMORY_APP_FW_START_ADDR, guide_len );
	if( ret == RETURN_ERROR )
	{
		// 擦除失败
		TRACE_WP("[iap dfu]program inside flash erase ERROR\r\n");
		return RETURN_ERROR;
	}

	// 尝试循环写入flash 
	TRACE_WP("[iap dfu]program inside flash start:%d\r\n",guide_len);
	while(guide_len)
	{
		// 单包长度不超过页page 长度
		read_byte = ( guide_len >= INSIDE_MCU_FLASH_PAGE_SIZE ) ? INSIDE_MCU_FLASH_PAGE_SIZE : guide_len;

		// 读取IAP 内置数据
		inside_extern_flash_read(iap_start_addr , p_flash_page , read_byte);
		
		//计算check_sum
		for ( i=0; i<read_byte; i++ )
		{
			read_iap_check_sum += p_flash_page[i];
		}
		
		// 写入APP 数据
		ret = inside_extern_flash_write(app_start_addr , p_flash_page , read_byte);
		if( ret == RETURN_ERROR )
		{
			// 写入flash 异常
			TRACE_WP("[iap dfu]program write inside flash ERROR addr:%08X\r\n",app_start_addr);
			return RETURN_ERROR;
		}

		// 写入数据长度转换
		guide_len -= read_byte;
		// 地址转换
		app_start_addr += read_byte;
		iap_start_addr += read_byte;

		TRACE_WP(".");
	}

	// 写入APP 的和校验
	ret = iap_dfu_extern_updata_app_firmware_check( fw_len, read_iap_check_sum );
	if( ret == RETURN_ERROR )
	{
		// 写入flash 异常校验失败
		TRACE_WP("[iap dfu]program write inside flash check sum ERROR:%08X\r\n",read_iap_check_sum);
		return RETURN_ERROR;
	}
	
	// 写入flash 完成，编程完成
	TRACE_WP("[iap dfu]program inside flash success:%08X\r\n",read_iap_check_sum);
	
	return RETURN_SUCCESS;
	
}



/************************************************************************************************
* 功能描述： 	引导MCU 程序
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200518		    	   V1.0 			          Alex		             创建
**************************************************************************************************/
UCHAR8 iap_dfu_extern_guide_program_space_updata( void ) 
{
	UCHAR8 ret;
	IAP_DFU_STATE_MEMORY iap_state;


	// 读取flash 中数据
	ret = inside_extern_flash_read( MEMORY_IAP_STATE_START_ADDR ,  
						(UCHAR8 * )&iap_state, sizeof( IAP_DFU_STATE_MEMORY ) );
	if( ret !=  sizeof( IAP_DFU_STATE_MEMORY ) )
	{
		// 读取存储flash 失败
		TRACE_WP("[iap dfu]guide inside flash read ERROR:%d\r\n",ret);
		return IAP_GUIDE_FLASH_ERROR;
	}

	// 读取内置flash 数据成功
	if( ( iap_state.proving_start != IAP_DFU_PROVING_START ) || (iap_state.proving_end != IAP_DFU_PROVING_END )  )
	{
		// 校验失败
		TRACE_WP("[iap dfu]guide state proving ERROR start:%08X,end:%08X\r\n",
					iap_state.proving_start , iap_state.proving_end);
		return IAP_GUIDE_PROVING_ERROR;
	}

	// 数据校验成功
	// 长度判断
	if( iap_state.iap_fw_len >  MEMORY_INSIDE_IAP_FW_MAX_SIZE )
	{
		// 文件长度过长
		TRACE_WP("[iap dfu]guide state len ERROR len:%d\r\n", iap_state.iap_fw_len );
		return IAP_GUIDE_LEN_ERROR;
	}

	if( iap_state.iap_fw_state == IAP_STATE_UPGRADE_COMPLETED )
	{
		// 已经完成升级
		TRACE_WP("[iap dfu]guide upgrade completed state:%08X\r\n", iap_state.iap_fw_state );
		return IAP_GUIDE_COMPLETED;
	}
	else if ( iap_state.iap_fw_state != IAP_STATE_WAITE_FOR_UPGRADE )
	{
		// 校验码异常
		TRACE_WP("[iap dfu]guide upgrade proving ERROR state:%08X\r\n", iap_state.iap_fw_state );
		return IAP_GUIDE_STATE_ERROR;
	}

	// 校验码为需引导程序
	// 尝试更新程序
	ret = iap_dfu_extern_guide_program_inside_flash( iap_state.iap_fw_len );
	if( ret != RETURN_SUCCESS )
	{
		// 引导程序失败
		TRACE_WP("[iap dfu]guide upgrade flash ERROR state:%02X\r\n", ret );
		return IAP_GUIDE_FLASH_ERROR;
	}
	
	// 引导程序成功
	// 存储结果
	iap_state.proving_start = IAP_DFU_PROVING_START;
	iap_state.proving_end = IAP_DFU_PROVING_END;
	// 更新状态位已完成
	iap_state.iap_fw_state = IAP_STATE_UPGRADE_COMPLETED;
	
	// 存储flash 中数据
	inside_extern_flash_erase(MEMORY_IAP_STATE_START_ADDR, sizeof( IAP_DFU_STATE_MEMORY ) );
	us_nop_delay(100);
	ret = inside_extern_flash_write( MEMORY_IAP_STATE_START_ADDR ,  
						(UCHAR8 * )&iap_state, sizeof( IAP_DFU_STATE_MEMORY ) );
	us_nop_delay(100);
	if( ret == RETURN_ERROR)
	{
		// flash 异常写入
		TRACE_WP("[iap dfu]guide upgrade write STATE flash ERROR state:%02X\r\n", ret );
		return IAP_GUIDE_FLASH_ERROR;
	}

	// 完整完成flash 引导
	
	return IAP_GUIDE_SUCCESS;

}



/************************************************************************************************
* 功能描述： 	查看是否为可用的MCU 程序
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200518		    	   V1.0 			          Alex		             创建
**************************************************************************************************/
UCHAR8 iap_dfu_extern_inspect_addr_has_fw( UINT32 * app_run_addr ) 
{

	// 查询地址判断是否是有效的程序空间
	if ( (app_run_addr[0] & 0x2FFE0000 ) != 0x20000000) 
	{
		// STM32  0x80000 程序起始位置为__initial_spTop  描述堆栈
		return RETURN_ERROR;
	}

	if ( app_run_addr[7]!=0xAA55AA55 )
	{
		// 松诺自定义的reserved 信息
		return RETURN_ERROR;
	}
	
	if ( app_run_addr[8]!=0x33CC33CC )
	{
		// 松诺自定义的reserved 信息
		return RETURN_ERROR;
	}
	
	if ( app_run_addr[9]!=0xA5C35A3C )
	{
		// 松诺自定义的reserved 信息
		return RETURN_ERROR;
	}
	
	if ( app_run_addr[10]!=0xFF00FF00 )
	{
		// 松诺自定义的reserved 信息
		return RETURN_ERROR;
	}

	// 程序空间可用
	return RETURN_SUCCESS;
}

/************************************************************************************************
* 功能描述： 	查看是否需要进行程序更新
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20200518		    	   V1.0 			          Alex		             创建
**************************************************************************************************/
void iap_dfu_extern_inspect_mcu_fw_updata( void )
{
	UCHAR8	ret;
	// 应用程序运作函数
	LP_APP_RUNNING_FUNC_HANLE app_run_func;

	// 引导程序空间
	ret = iap_dfu_extern_guide_program_space_updata();
	if( ( ret != IAP_GUIDE_COMPLETED ) && (  ret != IAP_GUIDE_SUCCESS ) )
	{
		// 无效的引导，引导过程异常
		TRACE_WP("[iap dfu]guide app_run_func ERROR:%02X\r\n",ret);
		return ;
	}
	
	// 完成mcu 引导，引导成功或引导完成
	TRACE_WP("[iap dfu]guide app_run_func success\r\n");

	// 查询是否存在程序于启动空间
	ret = iap_dfu_extern_inspect_addr_has_fw( (UINT32 *)MEMORY_APP_FW_START_ADDR );
	if ( RETURN_SUCCESS == ret )
	{  
		// 校验程序成功，准备跳转到APP 应用程序中
		// 定位应用程序起始位置
		app_run_func = (LP_APP_RUNNING_FUNC_HANLE) ( *(__IO UINT32*)(MEMORY_APP_FW_START_ADDR + 4) );
		TRACE_WP("[iap dfu]runing to app,begain app_run_func\r\n");
		__set_MSP(*(__IO UINT32*) MEMORY_APP_FW_START_ADDR);

		// 跳转应用程序
		app_run_func();
	}
	
	
}


