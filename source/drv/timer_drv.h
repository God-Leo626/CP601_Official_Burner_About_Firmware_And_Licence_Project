/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2023-10-16 14:06:25
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2023-11-06 14:18:34
 * @FilePath: \project\source\drv\timer_drv.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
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

#ifndef __TIMER_DRV_H__
#define __TIMER_DRV_H__


// ϵͳʱ�䶨�ڣ���׼8 �ֽڣ�����1000 ��unix ʱ���
extern volatile UINT32  time_system_now_time;

void __nop__delay(void);
void us_nop_delay(UINT32 ustime);
void ms_nop_delay(UINT32 ustime);


// ����ϵͳʱ�䣬��ȡϵͳʱ��
UINT32 time_extern_system_get_now_time(void);
void time_extern_system_set_now_time(UINT32 now_time );

void init_IRQ_time_tick_handle(void);
void init_extern_system_time_tick_init(void);

void TIM3_Int_Init(uint16_t arr,uint16_t psc);



#endif

