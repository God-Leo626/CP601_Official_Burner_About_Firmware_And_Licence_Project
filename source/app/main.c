/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	main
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



volatile UINT32 sys_work_info = 0;


/************************************************************************************************
* Functional 	:	HardFault_Handler
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void HardFault_Handler(void)
{
	UINT32 	r_psp,r_msp ;
	UINT32	* sp;
	
	WARN_NOUSER(r_psp);
	WARN_NOUSER(sp);

  	r_psp = __get_PSP(); 
  	r_msp = __get_MSP(); 
  	sp = (UINT32 *)r_msp;

  	TRACE_WP("[HardFault]hard fault psp=%08X,msp=%08X\r\n",r_psp,r_msp);

  	TRACE_WP("[HardFault]R0=%08X\r\n",*sp++);
  	TRACE_WP("[HardFault]R1=%08X\r\n",*sp++);
  	TRACE_WP("[HardFault]R2=%08X\r\n",*sp++);
  	TRACE_WP("[HardFault]R3=%08X\r\n",*sp++);
  	TRACE_WP("[HardFault]R12=%08X\r\n",*sp++);
  	TRACE_WP("[HardFault]LR=%08X\r\n",*sp++);
  	TRACE_WP("[HardFault]PC=%08X\r\n",*sp++);
  	TRACE_WP("[HardFault]PSR=%08X\r\n",*sp++);
	
	while (1)
	{
		
	}
}

/************************************************************************************************
* Functional 	:	Program Compilation Date Information
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void main_extern_sprintf_software_ver()
{

	// Program Compilation Date Information
	TRACE_WP("[main]mcu software :VER %s   %s,%s\r\n",SOFTWARE_VER, __DATE__, __TIME__);
	
}

/************************************************************************************************
* Functional 	:	Main application entry
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
int main()
{
	// device system init first befoure start
	init_extern_system_init();

	// Program Compilation Date Information
	main_extern_sprintf_software_ver();

	// 启动枚举
	usb_extern_start_connect_init();

	while (1)
	{
		// usb 事件
		usb_charge_state_rx_tx_handle(); 
		generic_key_extern_monitor_handle();

		// uart fifo 处理函数
		if(system_run_ram.wait_chip_work_mode == 1)
		{
			isp_cmd_extern_pkt_main_handle();
		}
		else if(system_run_ram.wait_chip_work_mode == 2)
		{
			at_cmd_extern_pkt_main_handle();
		}
		// 运行指示灯
    if ( SYSTEM_FLAG_1S_EVENT == (sys_work_info & SYSTEM_FLAG_1S_EVENT))
		{
			// 1000ms  event 
			sys_work_info &= (~SYSTEM_FLAG_1S_EVENT);
			gpio_extern_led_system_flash();
		}
		
		// 重启复位
		if ( SYSTEM_FLAG_MCU_RELOAD == (sys_work_info & SYSTEM_FLAG_MCU_RELOAD) )
		{
			sys_work_info = ~SYSTEM_FLAG_MCU_RELOAD;
			// 准备重启设备
			TRACE_WP("[main]device reload now,ready to rst MCU\r\n");
			init_extern_system_reset();	
		} 
	}
}

