/**********************************************************************************
*Copyright (c) 2016, Jimtch.ltd
*All rights reserved.
*
* 文件名称：	SPI
* 内容摘要：	系统SPI 驱动
* 文件标识：	无
* 其它说明：	

* 当前版本：	V1.0
*
*修改日期        	版本号              	修改人         		修改内容
* -----------------------------------------------------------------
* 20160316               V1.0                         Alex                       创建
************************************************************************************/
#include "Header.h"


SPI_InitTypeDef  SPI_InitStructure;


#if 1



/************************************************************************************************
* 功能描述： 	SPI 初始化
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void spi1_extern_spi1_init()
{
  	SPI_InitTypeDef  SPI_InitStructure;


	RCC_APB2PeriphClockCmd(	RCC_APB2Periph_SPI1,  ENABLE );//SPI1时钟使能 	

	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;  //设置SPI单向或者双向的数据模式:SPI设置为双线双向全双工
	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;		//设置SPI工作模式:设置为主SPI
	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;		//设置SPI的数据大小:SPI发送接收8位帧结构
	SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;		//串行同步时钟的空闲状态为高电平
	SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;	//串行同步时钟的第二个跳变沿（上升或下降）数据被采样
	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;		//NSS信号由硬件（NSS管脚）还是软件（使用SSI位）管理:内部NSS信号有SSI位控制
	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;		//定义波特率预分频的值:波特率预分频值为256
	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;	//指定数据传输从MSB位还是LSB位开始:数据传输从MSB位开始
	SPI_InitStructure.SPI_CRCPolynomial = 7;	//CRC值计算的多项式
	SPI_Init(SPI1, &SPI_InitStructure);  //根据SPI_InitStruct中指定的参数初始化外设SPIx寄存器
 
	SPI_Cmd(SPI1, ENABLE); //使能SPI外设
	
}


/************************************************************************************************
* 功能描述： 	传输SPI数据,不使用DMA
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void spi1_extern_trans_data( UINT16 dat_size, UCHAR8 * p_buff )
{
	UINT16 tx_cnt=0;
	UINT16 wt_us=0;

	SPI_I2S_ReceiveData(SPI1);

	while( tx_cnt<dat_size)
	{
		#if 1
		
		while ( wt_us<100 )
		{
			if (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) != RESET)
			{
				wt_us = 0;
				break;
			}
			//us_nop_delay(1);
			wt_us++;
		}
		

		SPI_I2S_SendData(SPI1, p_buff[tx_cnt]);
		
		while ( wt_us<100 )  
		{
			if (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) != RESET)
			{
				break;
			}
			//us_nop_delay(1); 
			wt_us++;
		}

		
		p_buff[tx_cnt] = SPI_I2S_ReceiveData(SPI1);  
		tx_cnt++;

		
		#else

		
		while((SPI1->SR &SPI_I2S_FLAG_TXE)==RESET);
		SPI1->DR = p_buff[tx_cnt];
		while((SPI1->SR &SPI_I2S_FLAG_RXNE)==RESET);
		p_buff[tx_cnt] = SPI1->DR;  
		tx_cnt++;
 

		#endif
		
		
	}


}

/************************************************************************************************
* 功能描述： 	传输SPI数据,读写
* 输入参数：   	
                 p_cmd_buf: 命令数据指针		
                 cmd_len: 命令数据长度		
                 p_data_buf: 可选附加参数指针
                 data_len: 可选附加参数长度
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void spi1_rw_buffer(UCHAR8 *p_cmd_buf, UINT16 cmd_len,UCHAR8 *p_data_buf, UINT16 data_len)
{

	//TRACE("CMD1=%02X,len=%d",p_cmd_buf[0],cmd_len);
	spi1_extern_trans_data( cmd_len, p_cmd_buf );
	//TRACE("CMD2=%02X,len=%d",p_cmd_buf[0],cmd_len);
	if ( p_data_buf!=NULL )
	{
		if ( data_len>0 )
		{
			spi1_extern_trans_data( data_len, p_data_buf );
			return;
		}
	}
	
}

/************************************************************************************************
* 功能描述： 	spi 写
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
UCHAR8 spi1_write_buf(UINT16 npcs, UCHAR8 * p_cmd_buf,UINT16 cmd_len,UCHAR8 * p_data_buf,UINT16 data_len)
{
	SPI_Cmd(SPI1, ENABLE);
//	spi1_static_cs_enable(npcs);
	
	//TRACE("WRITE cmd=%02X,cmd len=%d,data=%02X,len=%d",p_cmd_buf[0],cmd_len , p_data_buf[0] , data_len);
	spi1_rw_buffer(p_cmd_buf,cmd_len,p_data_buf,data_len);
	//TRACE("WRITE END cmd=%02X,cmd len=%d,data=%02X,len=%d",p_cmd_buf[0],cmd_len , p_data_buf[0] , data_len);
//	spi1_static_cs_disable(npcs);
	
	SPI_Cmd(SPI1, DISABLE);
	return 1;
}



#endif


#if 1


/************************************************************************************************
* 功能描述： 	SPI 初始化
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void spi2_extern_spi2_init()
{

	SPI_InitTypeDef  SPI_InitStructure;


	RCC_APB1PeriphClockCmd( RCC_APB1Periph_SPI2, ENABLE );
	

	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;		// 2线全双工
	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;					// 主机模式
	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;					// 8位模式
	SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;						// 时钟空闲时为高电平
	SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;					// 时钟第2个边沿时采样数据
	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;						// 软件控制片选信号
	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;	// 时钟分频72M/8=9M
	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;					// 高位在前
	SPI_InitStructure.SPI_CRCPolynomial = 7;
	SPI_Init(SPI2, &SPI_InitStructure);	
	// 初始化SPI2
	SPI_Cmd(SPI2, ENABLE);

	
}


/************************************************************************************************
* 功能描述： 	传输SPI数据,不使用DMA
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void spi2_extern_trans_data( UINT16 dat_size, UCHAR8 * p_buff )
{


#if 1
	UINT16 i;
	
	for(i=0;i<dat_size;i++)
	{
		while((SPI2->SR &SPI_I2S_FLAG_TXE)==RESET);
		SPI2->DR = p_buff[i];
		while((SPI2->SR &SPI_I2S_FLAG_RXNE)==RESET);
		p_buff[i] = SPI2->DR; 
	}

#else		
	UINT16 tx_cnt=0;
	UINT16 wt_us=0;
	
	SPI_I2S_ReceiveData(SPI2);

	while( tx_cnt<dat_size)
	{
		while ( wt_us<100 )
		{
			if (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_TXE) != RESET)
			{
				wt_us = 0;
				break;
			}
			//__nop__delay();
			wt_us++;
		}

		SPI_I2S_SendData(SPI2, p_buff[tx_cnt]);
		
		while ( wt_us<100 )  
		{
			if (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) != RESET)
			{
				break;
			}
			//__nop__delay(); 
			wt_us++;
		}
		
		p_buff[tx_cnt] = SPI_I2S_ReceiveData(SPI2);  
		
		tx_cnt++;
	}
#endif

}

/************************************************************************************************
* 功能描述： 	传输SPI数据,读写
* 输入参数：   	
                 p_cmd_buf: 命令数据指针		
                 cmd_len: 命令数据长度		
                 p_data_buf: 可选附加参数指针
                 data_len: 可选附加参数长度
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void spi2_rw_buffer(UCHAR8 *p_cmd_buf, UINT16 cmd_len,UCHAR8 *p_data_buf, UINT16 data_len)
{

	//TRACE("CMD1=%02X,len=%d",p_cmd_buf[0],cmd_len);
	spi2_extern_trans_data( cmd_len, p_cmd_buf );
	//TRACE("CMD2=%02X,len=%d",p_cmd_buf[0],cmd_len);
	if ( p_data_buf!=NULL )
	{
		if ( data_len>0 )
		{
			spi2_extern_trans_data( data_len, p_data_buf );
			return;
		}
	}
	
}

/************************************************************************************************
* 功能描述： 	spi 写
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
UCHAR8 spi2_write_buf(UINT16 npcs, UCHAR8 * p_cmd_buf,UINT16 cmd_len,UCHAR8 * p_data_buf,UINT16 data_len)
{
	SPI_Cmd(SPI2, ENABLE);
	
	
	//TRACE("WRITE cmd=%02X,cmd len=%d,data=%02X,len=%d",p_cmd_buf[0],cmd_len , p_data_buf[0] , data_len);
	spi2_rw_buffer(p_cmd_buf,cmd_len,p_data_buf,data_len);
	//TRACE("WRITE END cmd=%02X,cmd len=%d,data=%02X,len=%d",p_cmd_buf[0],cmd_len , p_data_buf[0] , data_len);
	//spi2_static_cs_disable(npcs);

	SPI_Cmd(SPI2, DISABLE);
	
	return 1;
}


#endif



#if 1


/************************************************************************************************
* 功能描述： 	SPI 初始化
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void spi3_extern_spi3_init(void)
{

	SPI_InitTypeDef  SPI_InitStructure;


	RCC_APB1PeriphClockCmd( RCC_APB1Periph_SPI3, ENABLE );
	

	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;		// 2线全双工
	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;					// 主机模式
	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;					// 8位模式
	SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;						// 时钟空闲时为低电平
	SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;					// 时钟第1个边沿时采样数据
	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;						// 软件控制片选信号
	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_8;	// 时钟分频72M/8=9M
	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;					// 高位在前
	SPI_InitStructure.SPI_CRCPolynomial = 7;
	
	SPI_Init(SPI3, &SPI_InitStructure);	

	// 初始化SPI2
	SPI_Cmd(SPI3, ENABLE);

	


	
}

/************************************************************************************************
* 功能描述： 	SPI 初始化
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void spi3_extern_spi3_close(void)
{


	RCC_APB1PeriphClockCmd( RCC_APB1Periph_SPI3, DISABLE );

	SPI_Cmd(SPI3, DISABLE);
	SPI_I2S_DeInit(SPI3);
	
	
}


/************************************************************************************************
* 功能描述： 	传输SPI数据,不使用DMA
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void spi3_extern_trans_data( UINT16 dat_size, UCHAR8 * p_buff )
{


	
#if 0
	UINT16 i;
	
	for(i=0;i<dat_size;i++)
	{
		while((SPI3->SR &SPI_I2S_FLAG_TXE)==RESET);
		SPI3->DR = p_buff[i];
		while((SPI3->SR &SPI_I2S_FLAG_RXNE)==RESET);
		p_buff[i] = SPI3->DR; 
	}

#else		
	UINT16 tx_cnt=0;
	UINT16 wt_us=0;
	
	SPI_I2S_ReceiveData(SPI3);

	while( tx_cnt<dat_size)
	{
		while ( wt_us<100 )
		{
			if (SPI_I2S_GetFlagStatus(SPI3, SPI_I2S_FLAG_TXE) != RESET)
			{
				wt_us = 0;
				break;
			}
			//__nop__delay();
			wt_us++;
		}

		SPI_I2S_SendData(SPI3, p_buff[tx_cnt]);
		
		while ( wt_us<100 )  
		{
			if (SPI_I2S_GetFlagStatus(SPI3, SPI_I2S_FLAG_RXNE) != RESET)
			{
				break;
			}
			//__nop__delay(); 
			wt_us++;
		}
		
		p_buff[tx_cnt] = SPI_I2S_ReceiveData(SPI3);  
		
		tx_cnt++;
	}
#endif



}

/************************************************************************************************
* 功能描述： 	传输SPI数据,读写
* 输入参数：   	
                 p_cmd_buf: 命令数据指针		
                 cmd_len: 命令数据长度		
                 p_data_buf: 可选附加参数指针
                 data_len: 可选附加参数长度
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void spi3_rw_buffer(UCHAR8 *p_cmd_buf, UINT16 cmd_len,UCHAR8 *p_data_buf, UINT16 data_len)
{

	//TRACE("CMD1=%02X,len=%d",p_cmd_buf[0],cmd_len);
	spi3_extern_trans_data( cmd_len, p_cmd_buf );
	//TRACE("CMD2=%02X,len=%d",p_cmd_buf[0],cmd_len);
	if ( p_data_buf!=NULL )
	{
		if ( data_len>0 )
		{
			spi3_extern_trans_data( data_len, p_data_buf );
			return;
		}
	}
	
}

/************************************************************************************************
* 功能描述： 	spi 写
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
UCHAR8 spi3_write_buf(UINT16 npcs, UCHAR8 * p_cmd_buf,UINT16 cmd_len,UCHAR8 * p_data_buf,UINT16 data_len)
{
	
	SPI_Cmd(SPI3, ENABLE);
	

	
	//TRACE("WRITE cmd=%02X,cmd len=%d,data=%02X,len=%d",p_cmd_buf[0],cmd_len , p_data_buf[0] , data_len);
	spi3_rw_buffer(p_cmd_buf,cmd_len,p_data_buf,data_len);
	//TRACE("WRITE END cmd=%02X,cmd len=%d,data=%02X,len=%d",p_cmd_buf[0],cmd_len , p_data_buf[0] , data_len);
	


	SPI_Cmd(SPI3, DISABLE);
	
	return 1;
}


#endif


