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

#ifndef __SPI_DRV_H__
#define __SPI_DRV_H__


void spi1_extern_spi1_init(void);
void spi1_rw_buffer(UCHAR8 *p_cmd_buf, UINT16 cmd_len,UCHAR8 *p_data_buf, UINT16 data_len);
UCHAR8 spi1_write_buf(UINT16 npcs, UCHAR8 * p_cmd_buf,UINT16 cmd_len,UCHAR8 * p_data_buf,UINT16 data_len);

void spi2_extern_spi2_init(void);
void spi2_rw_buffer(UCHAR8 *p_cmd_buf, UINT16 cmd_len,UCHAR8 *p_data_buf, UINT16 data_len);
UCHAR8 spi2_write_buf(UINT16 npcs, UCHAR8 * p_cmd_buf,UINT16 cmd_len,UCHAR8 * p_data_buf,UINT16 data_len);



void spi3_extern_spi3_init(void);
void spi3_extern_spi3_close(void);
void spi3_extern_trans_data( UINT16 dat_size, UCHAR8 * p_buff );
void spi3_rw_buffer(UCHAR8 *p_cmd_buf, UINT16 cmd_len,UCHAR8 *p_data_buf, UINT16 data_len);
UCHAR8 spi3_write_buf(UINT16 npcs, UCHAR8 * p_cmd_buf,UINT16 cmd_len,UCHAR8 * p_data_buf,UINT16 data_len);


#endif


