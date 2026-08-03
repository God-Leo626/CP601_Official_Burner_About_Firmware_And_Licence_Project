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

#include "Header.h"





// ISP 指令解析结构体
ISP_CMD_ANALYSIS g_isp_analysis;

/************************************************************************************************
* 功能描述： 	
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    创建
**************************************************************************************************/
void isp_cmd_extern_tx_string( UCHAR8 * p_str )
{
	uart_extern_burn_and_at_uart_tx_buf( p_str, strlen( (CHAR8 *)p_str ) );
}

/************************************************************************************************
* 功能描述： 	
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    创建
**************************************************************************************************/
void isp_cmd_extern_tx_cmd( UCHAR8 * p_tx_buf, UINT16 len )
{
	uart_extern_burn_and_at_uart_tx_buf( p_tx_buf, len );
}

/************************************************************************************************
* 功能描述： 	
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    创建
**************************************************************************************************/
void isp_cmd_extern_clear_g_isp_analysis( void )
{
	memset( &g_isp_analysis, 0, sizeof(ISP_CMD_ANALYSIS) );
}


/************************************************************************************************
* 功能描述： 	
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
UCHAR8 isp_bootload_extern_find_cmd_error( void )
{

	// AT 指令异常判断
	system_run_ram.burn_bl_fail_tick++;
	if(system_run_ram.burn_bl_fail_tick >= 3 )
	{
		TRACE_WP("[isp_bootload]isp_bootload error more than %d timers \r\n",system_run_ram.burn_bl_fail_tick);
		bouffalo_isp_extern_device_fail_burn();
	} 
	
	return RETURN_SUCCESS;
}





/************************************************************************************************
* 功能描述： 	
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
UCHAR8 isp_bootload_extern_find_cmd_time_out( void )
{
	
	// AT 指令异常判断
	system_run_ram.burn_bl_fail_tick++;
	if(system_run_ram.burn_bl_fail_tick >= 3 )
	{
		TRACE_WP("[isp_bootload]isp_bootload error more than %d timers \r\n",system_run_ram.burn_bl_fail_tick);
		bouffalo_isp_extern_device_fail_burn();
	}
	
	return RETURN_SUCCESS;
}




void precise_delay_ms(uint32_t time)
{
	uint32_t delay_time = time * 10;
	TIM3->CNT = 0;
	while (TIM3->CNT <= delay_time)
	{
	}
}





UCHAR8 isp_cmd_extern_start_burn( void )
{
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 p_tx_buf[32];
	UINT16 tx_len;
	int i;
	TRACE_WP("IN isp_cmd_extern_start_burn\r\n");	
	uart_extern_burn_and_at_uart_close();	
	ms_nop_delay(200);
	EXTERNAL_POWER_OFF;
	ms_nop_delay(200);


	//拉低控制 官方烧录器 启动烧录
	MACHINE_CONTROL_START_H;
	ms_nop_delay(50);
	MACHINE_CONTROL_START_L;

	
	
	EXTERNAL_POWER_OFF;

	ms_nop_delay(1500);
	//触发开始后 该ON 引脚的电平会拉高
	if(GPIO_ReadInputDataBit(MACHINE_ON_PIN) != 1 )
	{
		// 解析失败
		TRACE_WP("GPIO_ReadInputDataBit(MACHINE_ON_PIN) != \r\n");
		isp_bootload_extern_find_cmd_error();
	}

	// 查看是否获取成功
	for(i=0;i<500;i++)
	{
		while(1)
		{
			// 表示还在烧录中
			if ( GPIO_ReadInputDataBit(MACHINE_ON_PIN) == 1)	
			{
				break;		
			}
			// 表示烧录结果出来了
			ms_nop_delay(200);

			TRACE_WP("ok_pin_level  = %d \r\n",GPIO_ReadInputDataBit(MACHINE_OK_PIN));
			TRACE_WP("ng_pin_level  = %d \r\n",GPIO_ReadInputDataBit(MACHINE_NG_PIN));
			TRACE_WP("on_pin_level  = %d \r\n",GPIO_ReadInputDataBit(MACHINE_ON_PIN));

			TRACE_WP("system_run_ram.chip_burn_state.burn_ok  = %d \r\n",system_run_ram.chip_burn_state.burn_ok);
			TRACE_WP("system_run_ram.chip_burn_state.burn_error  = %d \r\n",system_run_ram.chip_burn_state.burn_error);

			if((system_run_ram.chip_burn_state.burn_ok  == 1) && ( GPIO_ReadInputDataBit(MACHINE_OK_PIN) == 1) &&  ( GPIO_ReadInputDataBit(MACHINE_NG_PIN) == 0))
			{
				TRACE_WP("***************************  isp_cmd_extern_start_burn success *************************\r\n");	
				system_run_ram.burn_bl_fail_tick = 0;
				system_run_ram.chip_burn_state.burn_start_sign = 1;
				return RETURN_SUCCESS;
			}
			else
			{
				TRACE_WP("[AA]Time out BURN ERROR\r\n");
				bouffalo_isp_extern_device_fail_burn();
				uart_fifo_extern_clear_fifo();
				isp_cmd_extern_clear_g_isp_analysis();
				return RETURN_ERROR;
			}
		}
		// 无效指令直接返回
		if(i % 20 == 0)
		{
			TRACE_WP("%d s*\r\n",i/20);
		}
		precise_delay_ms(50);
	}
	// 超时解析失败
	TRACE_WP("[ISP]Time out Bootload chip info\r\n");
	bouffalo_isp_extern_device_fail_burn();
	uart_fifo_extern_clear_fifo();
	isp_cmd_extern_clear_g_isp_analysis();
	return RETURN_ERROR;
}





#define ISP_CMD_MAIN_HANDLE
/************************************************************************************************
* 功能描述： 	处理收到的数据 从串口缓冲提取一条指令,并且立刻处理
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void isp_cmd_extern_pkt_main_handle(void)
{

#if DEBUG_TEST == 0
	UCHAR8 ret;
	if(!system_run_ram.chip_burn_state.burn_start_sign)
	{
		isp_cmd_extern_start_burn();
		return;
	}
#endif
	// 切换为AT 检测模式
	system_run_ram.wait_chip_work_mode = 2;
	memset( (void *)(&system_run_ram.dev_work_state), 0 , sizeof(DEV_WORK_STATE) );
	uart_extern_burn_and_at_uart_close();
	EXTERNAL_POWER_OFF;
	ms_nop_delay(200);
	uart_extern_burn_and_at_uart_init( BURN_AND_AT_CMD_BAUD );
	EXTERNAL_POWER_ON;
	uart_fifo_extern_clear_fifo();
	isp_cmd_extern_clear_g_isp_analysis();
	TRACE_WP("in here\r\n");
}
#define END_ISP_CMD



