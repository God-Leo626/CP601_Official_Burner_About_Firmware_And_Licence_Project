/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	trace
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


//#if defined(NOTRACE)

#ifdef __GNUC__
  	#define PUTCHAR_PROTOTYPE 	int __io_putchar(int ch)
#else
  	#define PUTCHAR_PROTOTYPE 	int fputc(int ch, FILE *f)
#endif 

/************************************************************************************************
* 功能描述： 	输出函数，printf函数的前置依赖
* 输入参数：   	ch : 期望输出的字符
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160224		    V1.0 			        Alex		    创建
**************************************************************************************************/
PUTCHAR_PROTOTYPE
{
	
	WARN_NOUSER( f );
	
	USART_SendData( DEBUG, ch );		// 数据写入串口发送缓冲
	while( RESET == USART_GetFlagStatus( DEBUG, USART_FLAG_TXE ) );	// 等待发送结束

	 
	
	return ch;

}

//#endif 

