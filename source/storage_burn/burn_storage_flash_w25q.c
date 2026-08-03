/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	flash
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#include "header.h"



UCHAR8 storage_flash_w25q_buf[4096];

#if 0
/************************************************************************************************
* Functional 	:	storage_flash init
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
UCHAR8 burn_storage_flash_extern_spi_read_write_byte(UCHAR8 tx_data)
{		
	UINT16 retry=0;	

	//检查指定的SPI标志位设置与否:发送缓存空标志位
	while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET) 
	{
		retry++;
		if(retry>200)
		{
			return 0;
		}
	}

	//通过外设SPIx发送一个数据
	SPI_I2S_SendData(SPI1, tx_data);
	retry=0;

	while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET)
	{
		retry++;
		if(retry>200)
		{
			return 0;
		}
	}
	
	return SPI_I2S_ReceiveData(SPI1); 	
	
}

#else

/************************************************************************************************
* Functional 	:	storage_flash init
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
UCHAR8 burn_storage_flash_extern_spi_read_write_byte(UCHAR8 tx_data)
{		
	//UCHAR8 rx_data;
		
	while((SPI1->SR &SPI_I2S_FLAG_TXE)==RESET);
	SPI1->DR = tx_data;
	while((SPI1->SR &SPI_I2S_FLAG_RXNE)==RESET);
	//rx_data = SPI1->DR;  

	
	return SPI1->DR; 	
	
}

#endif

	
/************************************************************************************************
* Functional 	:	storage_flash sr
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
UCHAR8 burn_storage_flash_extern_w25q_read_sr(void) 
{  
	UCHAR8 byte=0;   

	// 读取W25QXX的状态寄存器
	// BIT7   6    5   4     3     2    1      0
	// SPR   RV  TB BP2 BP1 BP0 WEL BUSY
	// SPR:默认0,状态寄存器保护位,配合WP使用
	// TB,BP2,BP1,BP0:FLASH区域写保护设置
	// WEL:写使能锁定
	// BUSY:忙标记位(1,忙;0,空闲)
	// 默认:0x00

	BURN_FLASH_SPI_W25Q_CS_L;    
	
	//发送读取状态寄存器命令
	burn_storage_flash_extern_spi_read_write_byte(BURN_FLASH_SPI_W25Q_READ_STATUS_REG);     
	byte = burn_storage_flash_extern_spi_read_write_byte(0Xff); 
	
	BURN_FLASH_SPI_W25Q_CS_H;  
	
	return byte;   
	
} 

/************************************************************************************************
* Functional 	:	storage_flash sr
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void burn_storage_flash_extern_w25q_write_sr(UCHAR8 sr)   
{  
	
	//写W25QXX状态寄存器
	//只有SPR,TB,BP2,BP1,BP0(bit 7,5,4,3,2)可以写!!!
	BURN_FLASH_SPI_W25Q_CS_L;              
	
	//发送写取状态寄存器命令    
	burn_storage_flash_extern_spi_read_write_byte(BURN_FLASH_SPI_W25Q_WRITE_STATUS_REG);
	burn_storage_flash_extern_spi_read_write_byte(sr);   
	
	BURN_FLASH_SPI_W25Q_CS_H;                           
	
}   

/************************************************************************************************
* Functional 	:	storage_flash write_enable
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void burn_storage_flash_extern_w25q_write_enable(void)   
{
	//W25QXX写使能	
	//将WEL置位 

	BURN_FLASH_SPI_W25Q_CS_L;          
	
	//发送写使能 
    	burn_storage_flash_extern_spi_read_write_byte(BURN_FLASH_SPI_W25Q_WRITE_ENABLE); 	 
	
	BURN_FLASH_SPI_W25Q_CS_H;  
	
} 

/************************************************************************************************
* Functional 	:	storage_flash write_disable
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void burn_storage_flash_extern_w25q_write_disable(void)    
{  
	//W25QXX写禁止	
	//将WEL清零  
	
	BURN_FLASH_SPI_W25Q_CS_L; 
	
	//发送写禁止指令    
   	burn_storage_flash_extern_spi_read_write_byte(BURN_FLASH_SPI_W25Q_WRITE_DISABLE);  
	
	BURN_FLASH_SPI_W25Q_CS_H;    
	
} 

/************************************************************************************************
* Functional 	:	storage_flash wait busy 
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void burn_storage_flash_extern_w25q_wait_busy(void)  
{   
	
	//等待空闲
	// 等待BUSY位清空
	while(( burn_storage_flash_extern_w25q_read_sr()&0x01) ==0x01 );
	
} 


/************************************************************************************************
* Functional 	:	storage_flash read id
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
UINT16 burn_storage_flash_extern_w25q_chip_read_id(void)
{
	UINT16 temp = 0;

	//发送读取ID命令
	BURN_FLASH_SPI_W25Q_CS_L;	
	
	burn_storage_flash_extern_spi_read_write_byte(0x90);	    
	burn_storage_flash_extern_spi_read_write_byte(0x00); 	    
	burn_storage_flash_extern_spi_read_write_byte(0x00); 	    
	burn_storage_flash_extern_spi_read_write_byte(0x00); 	 			   
	temp |= burn_storage_flash_extern_spi_read_write_byte(0xFF)<<8;  
	temp |= burn_storage_flash_extern_spi_read_write_byte(0xFF);	 
	
	BURN_FLASH_SPI_W25Q_CS_H;	
	
	return temp;
}

/************************************************************************************************
* Functional 	:	storage_flash read 
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void burn_storage_flash_extern_w25q_read(UCHAR8 *p_buf , UINT32 read_addr, UINT16 read_len)
{
	UINT16 i;   

	// 读取1024k 时间为 1156ms

	//读取SPI FLASH  
	//在指定地址开始读取指定长度的数据
	//pBuffer:数据存储区
	//ReadAddr:开始读取的地址(24bit)
	//NumByteToRead:要读取的字节数(最大65535)

	BURN_FLASH_SPI_W25Q_CS_L;                          

	//发送读取命令   
	burn_storage_flash_extern_spi_read_write_byte(BURN_FLASH_SPI_W25Q_READ_DATA);     

	//发送24bit地址 
	burn_storage_flash_extern_spi_read_write_byte((UCHAR8)((read_addr)>>16));  	   
	burn_storage_flash_extern_spi_read_write_byte((UCHAR8)((read_addr)>>8));   
	burn_storage_flash_extern_spi_read_write_byte((UCHAR8)read_addr); 
	
	for(i=0;i<read_len;i++)
	{ 
		//p_buf[i]=storage_flash_extern_spi_read_write_byte(0XFF);   

		while((SPI1->SR &SPI_I2S_FLAG_TXE)==RESET);
		SPI1->DR = 0xFF;
		while((SPI1->SR &SPI_I2S_FLAG_RXNE)==RESET);
		p_buf[i] = SPI1->DR;  
		
	}
	
	BURN_FLASH_SPI_W25Q_CS_H;  
	
}

/************************************************************************************************
* Functional 	:	storage_flash write page
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void burn_storage_flash_extern_w25q_write_page(UCHAR8 *p_buf , UINT32 write_addr, UINT16 write_len)
{
	UINT16 i;  
	UCHAR8 ret;

	WARN_NOUSER(ret);
	//SPI在一页(0~65535)内写入少于256个字节的数据
	//在指定地址开始写入最大256字节的数据
	//pBuffer:数据存储区
	//WriteAddr:开始写入的地址(24bit)
	//NumByteToWrite:要写入的字节数(最大256),该数不应该超过该页的剩余字节数!!!	

	//SET WEL 
	burn_storage_flash_extern_w25q_write_enable();                  	
	BURN_FLASH_SPI_W25Q_CS_L;  

	//发送写页命令 
	burn_storage_flash_extern_spi_read_write_byte(BURN_FLASH_SPI_W25Q_PAGE_PROGRAM);    
	//发送24bit地址    
	burn_storage_flash_extern_spi_read_write_byte((UCHAR8)((write_addr)>>16)); 	
	burn_storage_flash_extern_spi_read_write_byte((UCHAR8)((write_addr)>>8));   
	burn_storage_flash_extern_spi_read_write_byte((UCHAR8)write_addr);   
	for(i=0;i<write_len;i++)
	{
		//storage_flash_extern_spi_read_write_byte(p_buf[i]);
		while((SPI1->SR &SPI_I2S_FLAG_TXE)==RESET);
		SPI1->DR = p_buf[i];
		while((SPI1->SR &SPI_I2S_FLAG_RXNE)==RESET);
		ret = SPI1->DR;  
	}
	BURN_FLASH_SPI_W25Q_CS_H;   
	
	//等待写入结束
	burn_storage_flash_extern_w25q_wait_busy();	
	
} 

/************************************************************************************************
* Functional 	:	storage_flash write no check
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void burn_storage_flash_extern_w25q_write_no_check(UCHAR8 *p_buf , UINT32 write_addr, UINT16 write_len) 
{ 			 		 
	UINT16 page_remain;	 


	// 写1024k 耗时2696ms
	
	//无检验写SPI FLASH 
	//必须确保所写的地址范围内的数据全部为0XFF,否则在非0XFF处写入的数据将失败!
	//具有自动换页功能 
	//在指定地址开始写入指定长度的数据,但是要确保地址不越界!
	//pBuffer:数据存储区
	//WriteAddr:开始写入的地址(24bit)
	//NumByteToWrite:要写入的字节数(最大65535)
	//CHECK OK

	//单页剩余的字节数	
	page_remain=256-write_addr%256; 
	
	if(write_len<=page_remain)
	{
		//不大于256个字节
		page_remain=write_len;
	}
	
	while(1)
	{	
		// 读写一个PAGE
		burn_storage_flash_extern_w25q_write_page(p_buf,write_addr,page_remain);
		
		if(write_len==page_remain)
		{
			break;//写入结束了
		}
	 	else //NumByteToWrite>pageremain
		{
			p_buf += page_remain;
			write_addr+=page_remain;	

			//减去已经写入了的字节数
			write_len-=page_remain;	
			
			if(write_len>256)
			{
				//一次可以写入256个字节
				page_remain = 256; 
			}
			else 
			{
				page_remain = write_len; 	 
			}
		}
	}
   
} 

/************************************************************************************************
* Functional 	:	storage_flash write 
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void burn_storage_flash_extern_w25q_write(UCHAR8 *p_buf , UINT32 write_addr, UINT16 write_len) 		 
{ 
	UINT32 sec_pos;
	UINT16 sec_offst;
	UINT16 sec_remain;	   
 	UINT16 i;    
	UCHAR8 * w25q_buf;	  

	//写SPI FLASH  
	//在指定地址开始写入指定长度的数据
	//该函数带擦除操作!
	//pBuffer:数据存储区
	//WriteAddr:开始写入的地址(24bit)						
	//NumByteToWrite:要写入的字节数(最大65535)   


   	w25q_buf=storage_flash_w25q_buf;	  

	//扇区地址 和偏移 
 	sec_pos = write_addr/4096;
	sec_offst = write_addr%4096;//在扇区内的偏移
	sec_remain = 4096-sec_offst;//扇区剩余空间大小   

 	TRACE_WP("burn_addr:%08X,nb:%d\r\n",write_addr,write_len);

	//不大于4096个字节
 	if(write_len <= sec_remain)
	{
		sec_remain = write_len;
 	}
	
	while(1) 
	{	
		//读出整个扇区的内容
		burn_storage_flash_extern_w25q_read(w25q_buf,sec_pos*4096,4096);
		//校验数据
		for(i=0;i<sec_remain;i++)
		{
			if(w25q_buf[sec_offst+i]!=0XFF)
			{
				//需要擦除  
				break;	  
			}
		}

		//需要擦除
		if(i<sec_remain)
		{
			//擦除这个扇区
			burn_storage_flash_extern_w25q_erase_sector(sec_pos);	
			//复制
			for(i=0;i<sec_remain;i++)	   		
			{
				w25q_buf[i+sec_offst]=p_buf[i];	  
			}
			
			//写入整个扇区 
			burn_storage_flash_extern_w25q_write_no_check(w25q_buf,sec_pos*4096,4096); 

		}
		else 
		{
			//写已经擦除了的,直接写入扇区剩余区间. 
			burn_storage_flash_extern_w25q_write_no_check(p_buf,write_addr,sec_remain);				   
		}
		
		if(write_len==sec_remain)
		{
			//写入结束了
			break;
		}
		else
		{
			//写入未结束

			//扇区地址增1
			//偏移位置为0 	 
			sec_pos++;
			sec_offst=0;

		   	p_buf+=sec_remain;  				//指针偏移
			write_addr+=sec_remain;				//写地址偏移	   
		   	write_len-=sec_remain;			//字节数递减
			if(write_len>4096)
			{
				sec_remain=4096;//下一个扇区还是写不完
			}
			else 
			{
				sec_remain=write_len;		//下一个扇区可以写完了
			}
			
		}	 
	}
	
}


/************************************************************************************************
* Functional 	:	storage_flash erase 
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void burn_storage_flash_extern_w25q_erase_chip(void) 	
{    
	//擦除整个芯片		  
	//等待时间超长...


	burn_storage_flash_extern_w25q_write_enable();                 	 	
	burn_storage_flash_extern_w25q_wait_busy();  
	
	BURN_FLASH_SPI_W25Q_CS_L;     
	
	//发送片擦除命令  
	burn_storage_flash_extern_spi_read_write_byte(BURN_FLASH_SPI_W25Q_CHIP_ERASE);    
	
	BURN_FLASH_SPI_W25Q_CS_H;   
	
	//等待芯片擦除结束
	burn_storage_flash_extern_w25q_wait_busy();   
	
}   

/************************************************************************************************
* Functional 	:	storage_flash erase 
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void burn_storage_flash_extern_w25q_erase_sector(UINT32 erase_addr) 	 
{  

	//擦除一个扇区
	//Dst_Addr:扇区地址 根据实际容量设置
	//擦除一个山区的最少时间:150ms

	TRACE_WP("burn_fe:%08X\r\n",erase_addr);	  
	erase_addr *= 4096;
	burn_storage_flash_extern_w25q_write_enable();                  	//SET WEL 	 
	burn_storage_flash_extern_w25q_wait_busy();   
	BURN_FLASH_SPI_W25Q_CS_L;                          

	//发送扇区擦除指令 
	burn_storage_flash_extern_spi_read_write_byte(BURN_FLASH_SPI_W25Q_SECTOR_ERASE);     
	//发送24bit地址    
	burn_storage_flash_extern_spi_read_write_byte((UCHAR8)((erase_addr)>>16));  	
	burn_storage_flash_extern_spi_read_write_byte((UCHAR8)((erase_addr)>>8));   
	burn_storage_flash_extern_spi_read_write_byte((UCHAR8)erase_addr);  
	
	BURN_FLASH_SPI_W25Q_CS_H;                            

	//等待擦除完成
	burn_storage_flash_extern_w25q_wait_busy();   				   		
	
}  

/************************************************************************************************
* Functional 	:	storage_flash checksum 
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
UINT32 burn_storage_flash_extern_file_check(UINT32 file_len)
{
	UINT32 sum=0;
	UINT32 i,j;
	UINT32 addr;
	UINT32 flash_rx_len=0;

	sum = 0;
	flash_rx_len=0;

	// flash 数据读取
	for(i=0;i<256;i++)
	{
		addr = i*4096;
		burn_storage_flash_extern_w25q_read(storage_flash_w25q_buf, addr , 4096);
		for(j=0;j<4096;j++)
		{
			// 判断是否达到文件长度
			if( flash_rx_len>= file_len )
			{
				break;
			}

			// 先判断长度，再执行和校验
			sum += storage_flash_w25q_buf[j];
			flash_rx_len++;
		}
		
		if( flash_rx_len>= file_len )
		{
			break;
		}
		
	}
	
	TRACE_WP("burn_check,sum=%08x,len=%d\r\n",sum,file_len);
	
	return (sum&0xffffffff);
}


/************************************************************************************************
* Functional 	:	storage_flash init
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void burn_storage_flash_extern_w25q_init(void)
{
	UINT16 read_w25q_chip_id;
	UCHAR8 i;
//	UINT32 read_check_sum;

	
	
	spi1_extern_spi1_init();

	us_nop_delay(10);

	for(i=0;i<10;i++)
	{
		// 获取 read id
		read_w25q_chip_id = burn_storage_flash_extern_w25q_chip_read_id();
		if( read_w25q_chip_id == BURN_STORAGE_FLASH_ID_W25Q32 )
		{
			break;
		}

		us_nop_delay(10);
	}

	if( i >= 10)
	{
		TRACE_WP("ERROR burn_storage No fine device_id read=%04X,%d\r\n",read_w25q_chip_id,i);
		return ;	
	}
	else
	{
		TRACE_WP("Success burn_storage fine device_id read=%04X,%d\r\n",read_w25q_chip_id,i);
	}

	// burn_read_flash file len=419892,check=033149D4
	// Burn data len:419892 check sum=033149D4
	//read_check_sum = burn_storage_flash_extern_file_check(419892);
	//TRACE_WP("Burn data len:419892 check sum=%08X\r\n",read_check_sum);
	
}




