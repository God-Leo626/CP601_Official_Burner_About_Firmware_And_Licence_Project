/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	gpio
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


/************************************************************************************************
* Functional 	:	System GPIO Initialization
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void gpio_extern_system_driver_init(void)
{
	unsigned int i;
	
	GPIO_InitTypeDef gpio_cfg_a[] = { GPIO_CFG_A };
	GPIO_InitTypeDef gpio_cfg_b[] = { GPIO_CFG_B };
	GPIO_InitTypeDef gpio_cfg_c[] = { GPIO_CFG_C };
	GPIO_InitTypeDef gpio_cfg_d[] = { GPIO_CFG_D };



	//GPIO SYSTEM CLOCK
	RCC_APB2PeriphClockCmd(	RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB |
								RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD |
								RCC_APB2Periph_AFIO  , ENABLE);
	
	GPIO_DeInit(GPIOA);
	GPIO_DeInit(GPIOB);
	GPIO_DeInit(GPIOC);
	GPIO_DeInit(GPIOD);


	// Reframming IO to prohibit JTAG debugging
	GPIO_PinRemapConfig( GPIO_Remap_SWJ_JTAGDisable, ENABLE );

	for ( i=0; i<(sizeof(gpio_cfg_a)/sizeof(GPIO_InitTypeDef)); i++)
	{
		GPIO_Init( GPIOA, &gpio_cfg_a[i] );
	}

	for ( i=0; i<(sizeof(gpio_cfg_b)/sizeof(GPIO_InitTypeDef)); i++)
	{
		GPIO_Init( GPIOB, &gpio_cfg_b[i] );
	}

	for ( i=0; i<(sizeof(gpio_cfg_c)/sizeof(GPIO_InitTypeDef)); i++)
	{
		GPIO_Init( GPIOC, &gpio_cfg_c[i] );
	}

	for ( i=0; i<(sizeof(gpio_cfg_d)/sizeof(GPIO_InitTypeDef)); i++)
	{
		GPIO_Init( GPIOD, &gpio_cfg_d[i] );
	}


    
}


/************************************************************************************************
* Functional 	:	LED GPIO operation  Flash
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void gpio_extern_led_system_flash(void)
{
	static UCHAR8 g_led_on;
	
	if (0 == g_led_on)
	{
		g_led_on = 1;
		GPIO_SetBits( EXTERNAL_SYS_LEN );
	}
	else
	{
		g_led_on = 0;
		GPIO_ResetBits( EXTERNAL_SYS_LEN );
	}
}



// /************************************************************************************************
// * Functional 	:	LED GPIO operation  Flash
// * Input		:   	None
// * Output		:	None
// * Return 		: 	None
// * Notes		:
// * Modification	:   
// * Modification date		Ver		       	Name		 		Modify 
// *  ----------------------------------------------------------------------------
// * 20190703		       V1.0 			 Alex		       	Establish
// **************************************************************************************************/
// void gpio_extern_key_short_down_handle(void)
// {


// 	if(system_run_ram.burn_state)
// 	{
// 		// 关闭所有灯状态
// 		// 异常状态
// 		EXTERNAL_LED_ON_H;
// 		EXTERNAL_LED_OK_L;
// 		EXTERNAL_LED_NG_H;
// 		TRACE_WP("[KEY]Start burn ERROR flash  state=%d\r\n",system_run_ram.burn_state);
		
// 		return ;
// 	}

// 	TRACE_WP("[KEY]gpio_extern_key_short_down_handle\r\n");
// 	bouffalo_isp_extern_device_start_burn();
	
// 	return;
// }




// /************************************************************************************************
// * Functional 	:	System key  Initialization
// * Input		:   	None
// * Output		:	None
// * Return 		: 	None
// * Notes		:
// * Modification	:   
// * Modification date		Ver		       	Name		 		Modify 
// *  ----------------------------------------------------------------------------
// * 20190703		       V1.0 			 Alex		       	Establish
// **************************************************************************************************/
// void gpio_extern_key_mark_handle(void)
// {
// 	static UCHAR8 KeyDat=0;
	
	
// 	if ( 0==GPIO_ReadInputDataBit( EXTERNAL_BURN_KEY_START ) )
// 	{
// 		//有按键按下
// 		if(KeyDat & 0x01)
// 		{
// 			if(system_run_ram.sys_key.key_down_time > KEYDOWNMINTIME)
// 			{
// 				system_run_ram.sys_key.key_mask=KEYDOWN;
// 				//按键按下有效
// 				if(system_run_ram.sys_key.key_down_time > KEYDOWNLONGTIME)
// 				{
// 					system_run_ram.sys_key.key_mask=KEYLONGDOWN;
	
// 				}	
// 			}
// 			else
// 			{
// 				system_run_ram.sys_key.key_mask=KEYUNKNOW ;
// 			}
// 		}
// 		else
// 		{
// 			KeyDat |= 0x01;
// 			system_run_ram.sys_key.en =TRUE;
// 			system_run_ram.sys_key.key_down_time=0;
// 			system_run_ram.sys_key.key_mask=KEYUNKNOW ;
// 		}
// 	}
// 	else
// 	{
// 		//无按下按下，或者按键弹起
// 		if(KeyDat & 0x01)
// 		{
// 			KeyDat &= ~0x01;
// 			if(system_run_ram.sys_key.key_mask==KEYDOWN)
// 			{
// 				//按键按下有效
// 				// 短按键处理
				
// 				gpio_extern_key_short_down_handle();
// 				TRACE_WP("[gpio]START_KEY KEY UP 1 :%d \r\n", system_run_ram.sys_key.key_mask);
// 				system_run_ram.sys_key.key_mask=KEYUNKNOW;
// 			}
// 			if(system_run_ram.sys_key.key_mask==KEYLONGDOWN)
// 			{
// 				//按键按下有效

// 				TRACE_WP("[gpio]START_KEY KEY UP 1  KEYLONGDOWN:%d\r\n", system_run_ram.sys_key.key_mask);
// 				system_run_ram.sys_key.key_mask=KEYUNKNOW;
// 			}
// 		}
// 	}

	
	

	
// }




