/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	uart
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
* 功能描述： 	使能所有串口时钟
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void uart_extern_usart_periph_clock_init( void )
{
	
	// 使能时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
	//RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4, ENABLE);	
	//RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART5, ENABLE);
	
}


#ifdef BURN_AND_AT

/************************************************************************************************
* 功能描述： 	初始化调试口，设置波特率
* 输入参数：   	baudrate 串口波特率
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void uart_extern_burn_and_at_uart_init(UINT32 baudrate)
{
	UINT16 tmp;
	USART_InitTypeDef uart_cfg;
	NVIC_InitTypeDef NVIC_InitStructure;


	// 使能时钟在 uart_extern_usart_periph_clock_init 函数完成

	// 初始化串口配置结构体
	USART_StructInit( &uart_cfg );										
	uart_cfg.USART_BaudRate = baudrate;								
	USART_Init( BURN_AND_AT, &uart_cfg );									

	// 使能串口工作
	// 关闭发送和接收中断
	USART_Cmd(BURN_AND_AT, ENABLE);									
	USART_ITConfig(BURN_AND_AT, USART_IT_RXNE|USART_IT_TXE, DISABLE);	
	
	// 空读两次，清除串口接收缓冲
	tmp = USART_ReceiveData(BURN_AND_AT);
	tmp += USART_ReceiveData(BURN_AND_AT);

	// 中断配置
	NVIC_InitStructure.NVIC_IRQChannel = BURN_AND_AT_IRQ;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;				
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	// 启用接收中断
	USART_ITConfig(BURN_AND_AT, USART_IT_RXNE, ENABLE);	
}


/************************************************************************************************
* 功能描述： 	串口关闭
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void uart_extern_burn_and_at_uart_close(void)
{
	UINT16 tmp;
	
	
	NVIC_InitTypeDef NVIC_InitStructure;

	// Enable the USART1 Interrupt 
	NVIC_InitStructure.NVIC_IRQChannel = BURN_AND_AT_IRQ;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;			
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);


	// 关闭发送和接收中断
	USART_ITConfig(BURN_AND_AT, USART_IT_RXNE|USART_IT_TXE, DISABLE);
	USART_Cmd(BURN_AND_AT,DISABLE);									
		
	
	// 空读两次，清除串口接收缓冲
	tmp = USART_ReceiveData(BURN_AND_AT);
	tmp += USART_ReceiveData(BURN_AND_AT);
	USART_DeInit( BURN_AND_AT );							

	//TRACE_WP("[UART]uart_extern_burn_and_at_uart_close\r\n");

}



/************************************************************************************************
* 功能描述： 	中断回调函数
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void uart_IRQ_interrupt_burn_and_at_uart_handle( void )
{
	UCHAR8 tmp;
	
	//WARN_NOUSER(tmp);
	if (USART_GetITStatus(BURN_AND_AT, USART_IT_RXNE) != RESET)	
	{
		// 接收到数据
		tmp = USART_ReceiveData( BURN_AND_AT );
		uart_fifo_extern_rx_isr(tmp); 
		//TRACE_WP("%02X ",tmp);
		// 清除中断标志
		USART_ClearITPendingBit( BURN_AND_AT, USART_IT_RXNE );				
	}
	// ORE缓冲溢出错误（必须处理，否则会使程序不停进入串口中断）
	if (USART_GetFlagStatus(BURN_AND_AT, USART_FLAG_ORE) != RESET)		
	{
		// 先读SR，后读DR，清除ORE状态
		tmp = BURN_AND_AT->SR;
		tmp = BURN_AND_AT->DR;
		TRACE_WP("ORE =%02x",tmp);
	}
	
}
/************************************************************************************************
* 功能描述： 	APP_UART 发送数据函数
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void uart_extern_burn_and_at_uart_tx_buf(UCHAR8 * p_tx_buf, UINT16 len )
{
	UINT16 count = len;

	while ( count-- )
	{
		// 数据写入串口发送缓冲
		USART_SendData( BURN_AND_AT, *p_tx_buf++ );	
		// 等待发送结束
		while( RESET == USART_GetFlagStatus( BURN_AND_AT, USART_FLAG_TC ) );	
	}
}

#endif



#ifdef EXTERNAL_AT

/************************************************************************************************
* 功能描述： 	初始化调试口，设置波特率
* 输入参数：   	baudrate 串口波特率
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void uart_extern_external_at_uart_init(UINT32 baudrate)
{
	UINT16 tmp;
	USART_InitTypeDef uart_cfg;
	NVIC_InitTypeDef NVIC_InitStructure;


	// 使能时钟在 uart_extern_usart_periph_clock_init 函数完成

	// 初始化串口配置结构体
	USART_StructInit( &uart_cfg );										
	uart_cfg.USART_BaudRate = baudrate;								
	USART_Init( EXTERNAL_AT, &uart_cfg );									

	// 使能串口工作
	// 关闭发送和接收中断
	USART_Cmd(EXTERNAL_AT, ENABLE);									
	USART_ITConfig(EXTERNAL_AT, USART_IT_RXNE|USART_IT_TXE, DISABLE);	
	
	// 空读两次，清除串口接收缓冲
	tmp = USART_ReceiveData(EXTERNAL_AT);
	tmp += USART_ReceiveData(EXTERNAL_AT);

	// 中断配置
	NVIC_InitStructure.NVIC_IRQChannel = EXTERNAL_AT_IRQ;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;				
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	// 启用接收中断
	USART_ITConfig(EXTERNAL_AT, USART_IT_RXNE, ENABLE);	
}

/************************************************************************************************
* 功能描述： 	中断回调函数
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void uart_IRQ_interrupt_external_at_uart_handle( void )
{
	UCHAR8 tmp;
	
	WARN_NOUSER(tmp);
	if (USART_GetITStatus(EXTERNAL_AT, USART_IT_RXNE) != RESET)	
	{
		// 接收到数据
		tmp = USART_ReceiveData( EXTERNAL_AT );
		// 清除中断标志
		USART_ClearITPendingBit( EXTERNAL_AT, USART_IT_RXNE );				
	}
	if (USART_GetITStatus(EXTERNAL_AT, USART_IT_TXE) != RESET)	
	{
		// 发送缓冲就绪,数据发送处理函数
		// 清除中断标志
		USART_ClearITPendingBit( EXTERNAL_AT, USART_IT_TXE );				
	}
	// ORE缓冲溢出错误（必须处理，否则会使程序不停进入串口中断）
	if (USART_GetFlagStatus(EXTERNAL_AT, USART_FLAG_ORE) != RESET)		
	{
		// 先读SR，后读DR，清除ORE状态
		tmp = EXTERNAL_AT->SR;
		tmp = EXTERNAL_AT->DR;
		TRACE_WP("ORE =%02x",tmp);
	}
	
}
/************************************************************************************************
* 功能描述： 	APP_UART 发送数据函数
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void uart_extern_external_at_uart_tx_buf(UCHAR8 * p_tx_buf, UINT16 len )
{
	UINT16 count = len;


	while ( count-- )
	{
		// 数据写入串口发送缓冲
		USART_SendData( EXTERNAL_AT, *p_tx_buf++ );	
		// 等待发送结束
		while( RESET == USART_GetFlagStatus( EXTERNAL_AT, USART_FLAG_TC ) );	
	}
}

#endif



#ifndef NOTRACE


/************************************************************************************************
* 功能描述： 	初始化调试口，设置波特率
* 输入参数：   	baudrate 串口波特率
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void uart_extern_debug_uart_init(UINT32 baudrate)
{
	USART_InitTypeDef uart_cfg;


	// 使能时钟在 uart_extern_usart_periph_clock_init 函数完成

	// 初始化串口配置结构体
	USART_StructInit( &uart_cfg );										
	uart_cfg.USART_BaudRate = baudrate;								
	USART_Init( DEBUG, &uart_cfg );									

	// 使能串口工作
	// 关闭发送和接收中断
	USART_Cmd(DEBUG, ENABLE);									
	USART_ITConfig(DEBUG, USART_IT_RXNE|USART_IT_TXE, DISABLE);	
	
}


#endif

































