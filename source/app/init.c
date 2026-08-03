/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	Sys  init 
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




SYSTEM_RUN_RAM	system_run_ram;
BURNFILE_FLASH_BURN_INFO_LOAD	  burn_load_info;
DATAFILE_FLASH_BURN_INFO_LOAD	  data_load_info;
PAGE_DATA_BURN_INFO  g_page_data_burn;

/************************************************************************************************
* Functional 	:	System reset
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void init_extern_system_reset()
{
	UINT32	i;

	
	i = 0;
	TRACE_WP("[init]init_extern_system_reset start dealy...\r\n");
	
	while(1)
	{
		i++;
		us_nop_delay(100);
		if ( i>5000 )		
		{
			// delay for 1500
			TRACE_WP("[init]init_extern_system_reset start...\r\n");
			
			RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
			NVIC_SystemReset();

			// Upgrade Successful, Reset Loader
			while(1);
			
		}
	}
	
}


/************************************************************************************************
* Functional 	:	Get the unique ID of the device   Chip ID
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
UINT32	init_extern_system_get_lock_id(void)
{
	UINT32	cpu_id[3];
	UINT32	lock_code;

	// Get CPU unique ID
	cpu_id[0] = *(vu32*)(0x1ffff7e8);
	cpu_id[1] = *(vu32*)(0x1ffff7ec);
	cpu_id[2] = *(vu32*)(0x1ffff7f0);
	
	// Encryption algorithm, very simple encryption algorithm
	lock_code = ( cpu_id[0]>>1 )+( cpu_id[1]>>2 )+( cpu_id[2]>>3 );
	
	return lock_code;
	
} 

    
/************************************************************************************************
* Functional 	:	Setting Flash Data of Device
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
UCHAR8  init_extern_burn_write_flash_data(void)
{
	UCHAR8	ret;

	burn_load_info.check_start = MCU_INFO_CHECH_START;
	burn_load_info.check_end = MCU_INFO_CHECH_END;

	// 优先擦除数据
	ret = inside_extern_flash_erase(FLASH_BURN_INFO_ADDR , sizeof(BURNFILE_FLASH_BURN_INFO_LOAD));
	if(ret != RETURN_SUCCESS )
	{
		TRACE_WP("burn inside_extern_flash_erase Fail\r\n");
		return 0;
	}

	// 写入数据
	ret = inside_extern_flash_write(FLASH_BURN_INFO_ADDR , (UCHAR8 *)(&burn_load_info ) ,
					sizeof(BURNFILE_FLASH_BURN_INFO_LOAD) );
	if(ret == RETURN_SUCCESS)
	{
		TRACE_WP("burn_write_flash WRITE ok\r\n");
		return 1;
	}
	else
	{
		TRACE_WP("burn_write_flash WRITE error\r\n");
		return 0;
	}
	
}



/************************************************************************************************
* Functional 	:	Getting Flash Data of Device
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void init_extern_burn_read_flash_data(void)
{
	int	ret;
	int i;
	
	ret = inside_extern_flash_read(FLASH_BURN_INFO_ADDR , (UCHAR8 *)(&burn_load_info ) ,  
			sizeof(BURNFILE_FLASH_BURN_INFO_LOAD) );
	if( ret == sizeof(BURNFILE_FLASH_BURN_INFO_LOAD) )
	{
		// Flash lamp Success
		if( ( burn_load_info.check_start == MCU_INFO_CHECH_START ) && (burn_load_info.check_end == MCU_INFO_CHECH_END )  )
		{
			// 判断是否需要烧录数据
			if(burn_load_info.data_burn_flag==0x50)
			{
				// 需要烧录数据
				system_run_ram.uart_burn_data = 1;
			}
			else if(burn_load_info.data_burn_flag==0xA0)
			{
				// 无需烧录数据
				TRACE_WP("!!!NOT BURN DATA IN \r\n");
				system_run_ram.uart_burn_data = 0;
			}
			else
			{
				TRACE_WP("###data_burn_flag ERROR =%02X\r\n",burn_load_info.data_burn_flag);
				// 配置错误
				system_run_ram.burn_state |= 0x08;
			}

			// 判断是否使用模拟串口
			if(burn_load_info.soft_uart_flag==0x51)
			{
				system_run_ram.used_soft_uart = 0;
			}
			else if(burn_load_info.soft_uart_flag==0xA1)
			{
				system_run_ram.used_soft_uart = 1;
			}
			else
			{
				TRACE_WP("###soft_uart_flag ERROR =%02X\r\n",burn_load_info.soft_uart_flag);
				// 配置错误
				system_run_ram.burn_state |= 0x08;
			}

				
			TRACE_WP("burn_read_flash BURN data=%02X,SOFT UART=%02X,%d\r\n",
				burn_load_info.data_burn_flag,burn_load_info.soft_uart_flag,system_run_ram.used_soft_uart);
			
			// 读取数据成功
			TRACE_WP("burn_read_flash file len=%d,check=%04X,actual len=%d\r\n",burn_load_info.upgrade_file_len,
					burn_load_info.upgrade_check_sum,burn_load_info.actual_file_len);
			TRACE_WP("SHA256::");
			for(i=0;i<32;i++)
			{
				TRACE_WP("%02X",burn_load_info.file_des_sha256[i] );	
			}
			TRACE_WP("\r\n");	
		
			return ;
		}
		else
		{
			// 读取数据失败
			TRACE_WP("burn_read_flash CHECK error\r\n");
		}
	}
	else
	{
		// read data exception
		TRACE_WP("burn_read_flash get flash error %d\r\n",ret);
	}

	// 配置默认
	burn_load_info.upgrade_check_sum = 0x00000001;
	burn_load_info.upgrade_file_len = 0;
	
	// 记录失败
	system_run_ram.burn_state |= 0x01;
	TRACE_WP("#######ERROR burn_read_flash strat=%04X,end=%04X#######\r\n",
				burn_load_info.check_start,burn_load_info.check_end);
	us_nop_delay(200000);
	

	
}   

/************************************************************************************************
* Functional 	:	Setting Flash Data of Device
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
UCHAR8  init_extern_data_write_flash_data(void)
{
	UCHAR8	ret;

	data_load_info.check_start = MCU_INFO_CHECH_START;
	data_load_info.check_end = MCU_INFO_CHECH_END;

	// 优先擦除数据
	ret = inside_extern_flash_erase(FLASH_DATA_INFO_ADDR , sizeof(DATAFILE_FLASH_BURN_INFO_LOAD));
	if(ret != RETURN_SUCCESS )
	{
		TRACE_WP("data inside_extern_flash_erase Fail\r\n");
		return 0;
	}

	// 写入数据
	ret = inside_extern_flash_write(FLASH_DATA_INFO_ADDR ,	(UCHAR8 *)(&data_load_info ) ,
					 sizeof(DATAFILE_FLASH_BURN_INFO_LOAD) );
	if(ret == RETURN_SUCCESS )
	{
		TRACE_WP("data_write_flash_data WRITE ok\r\n");
		return 1;
	}
	else
	{
		TRACE_WP("data_write_flash_data WRITE error\r\n");
		return 0;
	}
	
}



/************************************************************************************************
* Functional 	:	Getting Flash Data of Device
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void init_extern_data_read_flash_data(void)
{
	int	ret;
	int i;

	// data read check sum 无效，由于数据一直在做修改
	ret = inside_extern_flash_read(FLASH_DATA_INFO_ADDR , (UCHAR8 *)(&data_load_info ) ,  
			sizeof(DATAFILE_FLASH_BURN_INFO_LOAD) );
	if( ret == sizeof(DATAFILE_FLASH_BURN_INFO_LOAD) )
	{
		// Flash lamp Success
		if( ( data_load_info.check_start == MCU_INFO_CHECH_START ) && (data_load_info.check_end == MCU_INFO_CHECH_END )  )
		{
						// 判断是否需要烧录数据
			
			system_run_ram.uart_burn_data = 1;
		
			// 数据获取成功
			TRACE_WP("data_read_flash file len=%d,check=%04X\r\n",data_load_info.upgrade_file_len,data_load_info.upgrade_check_sum);
			
			return ;	
		}
		else
		{
			// 数据异常
			TRACE_WP("data_read_flash CHECK error\r\n");
		}
	}
	else
	{
		// read data exception
		TRACE_WP("data_read_flash get flash error %d\r\n",ret);
	}

	// 配置默认
	data_load_info.upgrade_check_sum = 0x00000001;
	data_load_info.upgrade_file_len = 0;

	// 记录异常
	system_run_ram.burn_state |= 0x10;
	TRACE_WP("#######ERROR data_read_flash strat=%04X,end=%04X#######\r\n",
				data_load_info.check_start,data_load_info.check_end);
	us_nop_delay(200000);
	

	
}   




/************************************************************************************************
* Functional 	:	System Initialization
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void init_extern_system_init(void)
{
	UINT32 read_check_sum;
	int i;
	
	// System Clock Configuration
	// At present, the system clock is HSE, and the HSE is 16MHZ instead of 8MHZ.
	// The main system clock is 72MHZ
	// 晶振如果是16 M 则HSE_Value 必须设置为16000000 
	// 位于STM32F103X.H      定义宏  USED_HSE_16M
	// 否则I2C UART 会出现异常
	SystemInit(); 

	// If BOOTLOAD boot is started, the interrupt vector is redirected.
	// You need to redirect the interrupt vector if bootload boot is not used
	// Note the code and program in keil options IROM1
	// Actually, the location is changed from 0x8008000 to 0x8000000.
	// Set the Vector Table base location at 0x08008000 
	
	//NVIC_SetVectorTable(NVIC_VectTab_FLASH, 0x8000);


	// System GPIO initialization configuration
	gpio_extern_system_driver_init();

	generic_key_extern_init();
	LED_BURN_INIT;	


	//EXTERNAL_POWER_ON;
	EXTERNAL_POWER_OFF;

	MACHINE_CONTROL_START_L;


	// flash cs clear
	BURN_FLASH_SPI_W25Q_CS_H;
	DATA_FLASH_SPI_W25Q_CS_H;
	DATA_FLASH_SPI_W25Q_CS2_H;

	
	// 使能串口时钟
	uart_extern_usart_periph_clock_init();
	

	uart_extern_debug_uart_init( DEBUG_BAUD   );
	uart_extern_burn_and_at_uart_init( BURN_AND_AT_CMD_BAUD );

	
	// Clock tick timer initialization
	us_nop_delay(1000);
	TRACE_WP("[init]init_extern_system_init start...\r\n");
	
	// 初始化系统定时器 时钟滴答
	init_extern_system_time_tick_init();
	TRACE_WP("[init]init_system_time_tick...\r\n");
	
		// 默认device id  获取芯片ID
	system_run_ram.device_id = init_extern_system_get_lock_id();
	TRACE_WP("[init]init_extern_system_get_lock_id:[%08X]\r\n",system_run_ram.device_id);



	// 默认状态正常
	system_run_ram.burn_state = 0;

	init_extern_data_read_flash_data();


	// 初始化数据域
	data_storage_flash_extern_w25q_init();

	TIM3_Int_Init(9999,7199);
	
	// 判断flash 是否异常
	if(system_run_ram.burn_state)
	{
		TRACE_WP("ERROR flash  state=%d\r\n",system_run_ram.burn_state);
		
		// 异常状态
		EXTERNAL_LED_ON_H;
		EXTERNAL_LED_OK_L;
		EXTERNAL_LED_NG_H;
		
		return ;
	}


	// 构建flash 引导
	data_info_file_extern_data_info_boot_record();
	// 怕的是否存在可用data info
	if( system_run_ram.record_data_info.record_now_used >= system_run_ram.record_data_info.record_total_count )
	{
		if( system_run_ram.uart_burn_data)
		{
			// 需烧录数据
			system_run_ram.burn_state |= 0x80;
			TRACE_WP("ERROR AT FILE IS ALL USED %d\r\n",system_run_ram.uart_burn_data);
		}
		else
		{
			// 无需烧录数据
			TRACE_WP("NOT BURN DATA IN  %d\r\n",system_run_ram.uart_burn_data);
		}

	}

	TRACE_WP("boot record info used=%d,total=%d\r\n",system_run_ram.record_data_info.record_now_used,
		system_run_ram.record_data_info.record_total_count );
	
	
	// 判断是否存在数据异常
	if(system_run_ram.burn_state)
	{
		TRACE_WP("ERROR file burn state=%d\r\n",system_run_ram.burn_state);

		// 关闭所有灯状态
		EXTERNAL_LED_ON_H;
		EXTERNAL_LED_NG_H;
		EXTERNAL_LED_NG_H;
	}
	else
	{
		// 关闭所有灯状态
		EXTERNAL_LED_ON_L;
		EXTERNAL_LED_OK_L;
		EXTERNAL_LED_NG_H;
	}	
	

}

