/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	mcu 内部flash 操作驱动文件
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20200516		       V1.0 			 Alex		       	Establish
************************************************************************************/

#include "Header.h"



/************************************************************************************************
* 功能描述： 	擦除内部flash 
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
UCHAR8 inside_extern_flash_erase( UINT32 strat_addr, UINT32 erase_size )
{
	UINT32 i;
	UINT32 page_cnt;
	FLASH_Status inside_flash_state;

	// 解锁FLASH 操作
	FLASH_Unlock();

	// 清除FLASH 标志位
	FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
	
	// 计算flash 包擦除计数
	page_cnt = (erase_size+INSIDE_MCU_FLASH_PAGE_SIZE-1)/INSIDE_MCU_FLASH_PAGE_SIZE;

	// 尝试擦除FLASH 
	inside_flash_state = FLASH_COMPLETE;
	for(i = 0; (i < page_cnt) && (inside_flash_state == FLASH_COMPLETE); i++)
	{
		inside_flash_state = FLASH_ErasePage( strat_addr + ( INSIDE_MCU_FLASH_PAGE_SIZE * i ) );
	}

	// 判断是否擦除成功
	if ( inside_flash_state != FLASH_COMPLETE )
	{
  		TRACE_ERROR("[inside flash]inside flash erase fail!!!\r\n");
		return RETURN_ERROR;
	}
	else
	{
		return RETURN_SUCCESS;
	}

}

/************************************************************************************************
* 功能描述： 	向内部flash 中写入数据
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
UCHAR8 inside_extern_flash_write( UINT32 start_addr, UCHAR8 * p_dat , UINT16 dat_len )
{

	UINT32 i;
	UINT32 wr_addr;
	UINT16 * p_wbuff = (UINT16*)p_dat;
	volatile FLASH_Status inside_flash_state;


	// 解锁FLASH 操作
	FLASH_Unlock();

	// 清除FLASH 标志位
	FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);

	//  FLASH Word program of data 0x15041979 at addresses defined by StartAddr and EndAddr
	i = 0;
	wr_addr = start_addr;
	inside_flash_state = FLASH_COMPLETE;
	while((i < dat_len) && (inside_flash_state == FLASH_COMPLETE))
	{
		inside_flash_state = FLASH_ProgramHalfWord(wr_addr, *p_wbuff++);
		wr_addr = wr_addr + 2;
		i+=2;
	}

	// 判断是否擦除成功
	if (inside_flash_state != FLASH_COMPLETE)
	{
  		TRACE_ERROR("[inside flash]inside flash write fail , at:%d,addr:%08X ;\r\n",i,wr_addr);
	}

	// Check the corectness of written data 
	i=0;
	wr_addr = start_addr;
	while (i < dat_len)
	{
		if((*(__IO UCHAR8*) wr_addr) != p_dat[i])
		{
			TRACE_ERROR("[inside flash]check inside flash write , fail at:%d,addr:%08X ;\r\n",i,wr_addr);
			return RETURN_ERROR;
		}
		wr_addr++;
		i++;
	}
	
	return RETURN_SUCCESS;
	
}

/************************************************************************************************
* 功能描述： 	从内部flash 中读取数据
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
int inside_extern_flash_read(UINT32 inside_read_addr, UCHAR8 *p_read_buf, INT32 inside_read_len) 
{
	int i = 0;

	// 读取flash 数据
	while(i < inside_read_len) 
	{
		*(p_read_buf + i) = *(__IO UCHAR8*)inside_read_addr++;
		 i++;
	}
	 
	return i;
	
}



