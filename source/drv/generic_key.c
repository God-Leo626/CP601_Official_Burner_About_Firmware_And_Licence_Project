/**********************************************************************************
* 文件名称:		generic_key.c
* 内容摘要:		按键函数
* 其它说明:     改文件用于实现按键功能
                使用时     先运行初始化函数   generic_key_extern_init()
                然后将generic_key_extern_timer_1ms_handle()函数放在系统时钟中断函数中（或者开个1ms的定时器中断）
                在主程序中循环执行generic_key_extern_monitor_handle(); //如果主程序任务过多 该函数也可以放在定时器中断中 不过一般10ms运行一次就行

* 当前版本:		V1.0

*修改日期			版本号			修改人			修改内容
-----------------------------------------------------------------
2021_5_12			V1.0			WHP              改进
************************************************************************************/
#include "generic_key.h"



/* USER CODE INCLUDE */
#include "Header.h"
/* USER CODE INCLUDE END */


/************************************************************************************************
* 结构体名称: 	KEY_MONITOR_MARK_STRUCT
* 功能 描述 : 	按键监测结构体
*
* 成    员:     key_down_sign:     按键按下的标志
*           	key_event:         该按键此时的事件
*           	key_down_time:     按键按下的时间

* 其它说明:	    无

*修改日期			版本号			修改人			修改内容
-----------------------------------------------------------------
2021_5_12			V1.0			WHP              创建
************************************************************************************/

typedef struct _KEY_MONITOR_MARK_STRUCT_
{
	unsigned char 		key_down_sign;			/* 按键按下状态 */
	unsigned char 		key_event;				/* 按键事件 */
	unsigned short int  key_down_time;	  		/* 按下时间 */

}KEY_MONITOR_MARK_STRUCT;

// 按键结构体
static KEY_MONITOR_MARK_STRUCT	  key_monitor_struct_buf[MAX_KEY_COUNT_NUM];    /* 按键事件数目 */


/************************************************************************************************
* 结构体名称: 	KEY_QUEUE
* 功能 描述:    按键队列
*
* 成    员:    	unsigned char queue[30]			: 按键序列缓冲, 保存10个按键
				unsigned char count	    		:  按键的个数
				unsigned char ri				:  写入位置
				unsigned char wi				:  读取位置
				unsigned char last_key			:  最后一个按键键值

* 其它说明:	无

* 修改记录:
*修改日期			版本号			修改人			修改内容
-----------------------------------------------------------------
2021_5_12			V1.0			WHP              创建
************************************************************************************/
typedef struct  _KEY_QUEUE_ST_T_
{
	unsigned char queue[30];	// 按键序列缓冲, 保存10个按键
	unsigned char count;	    // 按键的个数
	unsigned char ri;			// 写入位置
	unsigned char wi;			// 读取位置
	unsigned char last_key;		// 最后一个按键键值

	unsigned char switch_onoff[MAX_SWITCH_COUNT_NUM];
} KEY_QUEUE;

// 消息队列结构体
static KEY_QUEUE  	key_q;


/************************************************************************************************
* 函数名称:		generic_key_extern_init()
* 功能描述:		按键初始化事件
* 输入参数:		无

* 输出参数:		无

* 返 回 值: 	无

* 其它说明:	    使用该文件的函数 必须调用该初始化函数
				 		
* 修改记录:
* 修改日期			版本号			修改人			修改内容
*  ----------------------------------------------------------------------------
 2021_5_12			V1.0			WHP              创建
**************************************************************************************************/
void generic_key_extern_init(void)
{
	unsigned char i;

	for (i=0; i<MAX_KEY_COUNT_NUM; i++)
	{
		key_monitor_struct_buf[i].key_down_sign = KEY_DOWM_SIGN_NO;
		key_monitor_struct_buf[i].key_event = KEY_EVENT_UNKNOW;
		key_monitor_struct_buf[i].key_down_time = 0;
	}

	// SWITCH
	for(i=0;i<MAX_SWITCH_COUNT_NUM;i++)
	{
		key_q.switch_onoff[i] = 0xff;
	}
}



/************************************************************************************************
* 函数名称:		generic_key_extern_timer_1ms_handle()
* 功能描述:		按键ms 级定时事件
* 输入参数:		无

* 输出参数:		无

* 返 回 值: 	无

* 其它说明:	    该函数要运行在1ms的定时器中断中
				 		
* 修改记录:
* 修改日期			版本号			修改人			修改内容
*  ----------------------------------------------------------------------------
 2021_5_12			V1.0			WHP              创建
**************************************************************************************************/
void generic_key_extern_timer_1ms_handle(void)
{
	unsigned char i;
	static unsigned char ok_time;
	static unsigned char ng_time;
	for (i = 0; i < MAX_KEY_COUNT_NUM; i++)
	{
		if( key_monitor_struct_buf[i].key_down_sign )
		{
			key_monitor_struct_buf[i].key_down_time++;  //按键按下的时间自加
		}
	}

	
	if(system_run_ram.wait_chip_work_mode == 1)
	{

		if(GPIO_ReadInputDataBit(MACHINE_OK_PIN) == 1)
		{
			ok_time++;	
			if(ok_time >= 100)
			{
				system_run_ram.chip_burn_state.burn_ok  = 1;		
			}
		}
		else
		{
			ok_time = 0;
		}

		if(GPIO_ReadInputDataBit(MACHINE_NG_PIN) == 1)
		{
			ng_time++;	
			if(ng_time >= 100)
			{
				system_run_ram.chip_burn_state.burn_error  = 1;		
			}
		}
		else
		{
			ng_time = 0;
		}
	}
}




/* USER CODE BEGIN 1 */

/************************************************************************************************
* 函数名称:		generic_key_static_hal_key_read()
* 功能描述:		该函数用于读取每个端口的电平
* 输入参数:		input_key_label 输入的要读取的key编号

* 输出参数:		无

* 返 回 值: 	返回读取的电平信号

* 其它说明:	    不同平台自己配置  保证读取的电平有效即可
				 		
* 修改记录:
* 修改日期			版本号			修改人			修改内容
*  ----------------------------------------------------------------------------
 2021_5_12			V1.0			WHP              创建
**************************************************************************************************/
static unsigned char generic_key_static_hal_key_read(unsigned char input_key_label)
{

   if ( input_key_label == 0 )
   {
	  return GPIO_ReadInputDataBit(EXTERNAL_BURN_KEY_START);
   }
}

/* USER CODE END 1 */




/* USER CODE BEGIN 2 */

/************************************************************************************************
* 函数名称:		generic_key_static_key_short_down_handle()
* 功能描述:		按键短按时执行的处理函数
* 输入参数:		input_key_label 输入执行的key编号

* 输出参数:		无

* 返 回 值: 	无

* 其它说明:	    不同平台自己配置  保证读取的电平有效即可
				 		
* 修改记录:
* 修改日期			版本号			修改人			修改内容
*  ----------------------------------------------------------------------------
 2021_5_12			V1.0			WHP              创建
**************************************************************************************************/


void generic_key_static_key_short_down_handle(unsigned char input_key_label) //按键短按的执行函数
{
	if ( input_key_label == 0 )
	{
		TRACE_WP("[KEY]gpio_extern_key_short_down_handle\r\n");
		bouffalo_isp_extern_device_start_burn();
	}
}

/* USER CODE END 2 */





/* USER CODE BEGIN 4 */
/************************************************************************************************
* 函数名称:		generic_key_static_key_short_down_handle()
* 功能描述:		按键短按时执行的处理函数
* 输入参数:		input_key_label 输入执行的key编号

* 输出参数:		无

* 返 回 值: 	无

* 其它说明:	    不同平台自己配置  保证读取的电平有效即可
				 		
* 修改记录:
* 修改日期			版本号			修改人			修改内容
*  ----------------------------------------------------------------------------
 2021_5_12			V1.0			WHP              创建
**************************************************************************************************/
void generic_key_static_key_long_down_handle(unsigned char input_key_label) //按键长的执行函数
{

}



/************************************************************************************************
* 函数名称:		generic_key_extern_monitor_handle()
* 功能描述:		按键监测
* 输入参数:		无

* 输出参数:		无

* 返 回 值: 	无

* 其它说明:	    系统定时器10ms也会调用一次
				 		
* 修改记录:
* 修改日期			版本号			修改人			修改内容
*  ----------------------------------------------------------------------------
 2021_5_12			V1.0			WHP              创建
**************************************************************************************************/
void generic_key_extern_monitor_handle(void) //系统定时器10ms也会调用一次
{

	unsigned char i;

	for (i=0; i<MAX_KEY_COUNT_NUM; i++) 
	{
		if (0 == generic_key_static_hal_key_read(i) ) //连续读取每个按键IO口的状态
		{
			
			// 键按下
			if( key_monitor_struct_buf[i].key_down_sign == KEY_DOWM_SIGN_OK )
			{
				// 原已经检测按下
				//TRACE_WP("Key Already press %d\r\n",i);
				if( key_monitor_struct_buf[i].key_down_time >= KEY_DOWN_MIN_TIME) //按下的时间判断 在滴答定时器里面key_down_time会自加
				{
					//按键按下有效
					if( key_monitor_struct_buf[i].key_down_time > KEY_DOWN_LONG_TIME) //长按
					{
						if(key_monitor_struct_buf[i].key_event != KEY_EVENT_LONG_DOWN ) //按键的事件为长按事件
						{
							//printf("Key KEY_DOWN_LONG_TIME %d\r\n",key_monitor_struct_buf[i].key_down_time);

							key_monitor_struct_buf[i].key_event = KEY_EVENT_LONG_DOWN;
						}

						if( key_monitor_struct_buf[i].key_down_time >= 60000) //如果长按的时间过长 也按照长按处理
						{
							key_monitor_struct_buf[i].key_down_time = 60000;
						}
					}
					else //按下开关 但是没有长按
					{
						if(key_monitor_struct_buf[i].key_event == KEY_EVENT_UNKNOW )
						{
							key_monitor_struct_buf[i].key_event = KEY_EVENT_DOWN; //按下的事件为开关按下事件
						}
					}
				}
				else
				{
					key_monitor_struct_buf[i].key_event = KEY_EVENT_UNKNOW ; //未确定事件 按下时间太短
				}
			}
			else 
			{ 
				// 原未检测到按下
				//TRACE_WP("Key First press %d\r\n",i);
				//put_key_code(i+0x20);
				key_monitor_struct_buf[i].key_down_sign = KEY_DOWM_SIGN_OK;
				key_monitor_struct_buf[i].key_down_time = 0;
				key_monitor_struct_buf[i].key_event = KEY_EVENT_UNKNOW ; //未确定事件
			}
		}
		else //按键未按下   只要按键没有按下程序会时刻的执行下面的内容
		{
			//TRACE_WP("Key Already no press %d\r\n",i);
			if( key_monitor_struct_buf[i].key_down_sign == KEY_DOWM_SIGN_OK ) //判断之前是否按下 然后现在松开按键
			{
				key_monitor_struct_buf[i].key_down_sign = KEY_DOWM_SIGN_NO; //先清除按键状态
				
				if( key_monitor_struct_buf[i].key_event == KEY_EVENT_DOWN) //判断按键的时间 如果为短按
				{
					//put_key_code(i+0x10);
					TRACE_WP("UP KEY DOWN:%d,%d\r\n", i , key_monitor_struct_buf[i].key_down_time); //打印出按下的时间
					generic_key_static_key_short_down_handle( i );  //执行相应的函数
				}
	
				key_monitor_struct_buf[i].key_down_time = 0;              /* 清除标志 */
				key_monitor_struct_buf[i].key_event = KEY_EVENT_UNKNOW;   /* 清除标志 */
			}
			
		}
	}

}






