/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	time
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



volatile UINT32  time_system_now_time;


void TIM3_Int_Init(uint16_t arr,uint16_t psc)
{
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); //时钟使能
	
	//定时器TIM3初始化
	TIM_TimeBaseStructure.TIM_Period = arr; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	
	TIM_TimeBaseStructure.TIM_Prescaler =psc; //设置用来作为TIMx时钟频率除数的预分频值
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure); //根据指定的参数初始化TIMx的时间基数单位

	TIM_Cmd(TIM3, ENABLE);  //使能TIMx					 
}





/************************************************************************************************
* Functional 	:	Nop delay  Obstructive system delay function
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
__ASM void __nop__delay(void)
{
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	nop
	bx lr
}
 






/************************************************************************************************
* Functional 	:	Obstructive system delay function, please note when using
* Input		:   	Delay time
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void us_nop_delay(UINT32 ustime)
{
	while ( ustime-- )
	{
		__nop__delay();
		__nop__delay();
	}
}


/************************************************************************************************
* 功能描述： 	阻塞性系统延时函数，使用时请注意
* 输入参数：   	ustime: 延时时长
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void ms_nop_delay(UINT32 ustime)
{
	while ( ustime-- )
	{
		us_nop_delay(1000);
	}
}


/************************************************************************************************
* Functional 	:	Get now sys unix time 
* Input		:   	Delay time
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
UINT32 time_extern_system_get_now_time(void)
{
	UINT32 now_time;

	now_time = time_system_now_time/1000;
		
	return now_time;
}

/************************************************************************************************
* Functional 	:	Get now sys unix time 
* Input		:   	Delay time
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void time_extern_system_set_now_time(UINT32 now_time )
{

	time_system_now_time = now_time*100;
		
	return ;
}


/************************************************************************************************
* Functional 	:	Initialization system timer Tim tick
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void init_extern_system_time_tick_init()
{
	UINT32 error;

	// Initialization system clock beat is 1000US
	error = SysTick_Config( SystemFrequency / (1000000/1000) );
	if (error)
	{ 
		/* Capture error */ 
		TRACE_ERROR("SysTick_Config \r\n");
		while (1);
	}
}

/************************************************************************************************
* Functional 	:	Tim tick interrupt callback function of system timer
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void init_IRQ_time_tick_handle()
{
	static UINT32	time_1s;
	static UINT32	time_100ms;


	// 系统时钟自增加
	time_system_now_time++;


	generic_key_extern_timer_1ms_handle();
	
	if(	time_100ms++ ==  99	)
	{
		// system 100ms EVENT
		time_100ms = 0;
		sys_work_info |= SYSTEM_FLAG_100MS_EVENT;
		
		// 烧录事件
		if( system_run_ram.en_burn_bl_chip )
		{
			system_run_ram.burn_time_out_tick++; 
			if( system_run_ram.burn_time_out_tick >= 250 )
			{
				// 烧录超时判断30秒
				TRACE_WP("[time out]bouffalo burn time out %d s\r\n",system_run_ram.burn_time_out_tick/10);
				bouffalo_isp_extern_device_fail_burn();
			}
		}
	}

	if(	time_1s++ ==  500	)
	{
		time_1s = 0;
	}

}


