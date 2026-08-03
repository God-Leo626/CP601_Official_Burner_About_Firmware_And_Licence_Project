/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	DATA INFO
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



char sha256_used_buf[256];
UCHAR8 json_sha256_buf[256];

/************************************************************************************************
* Functional 	:	data info init
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:	该函数耗时约3.025ms ， 不建议执行文件操作
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void data_info_sha25_cal(const UCHAR8 * str, UINT32 length, UCHAR8 * sha256)
{
	char *pp, *ppend;
	
	long l, i, W[64], T1, T2, A, B, C, D, E, F, G, H, H0, H1, H2, H3, H4, H5, H6, H7;

	H0 = 0x6a09e667, H1 = 0xbb67ae85, H2 = 0x3c6ef372, H3 = 0xa54ff53a;
	H4 = 0x510e527f, H5 = 0x9b05688c, H6 = 0x1f83d9ab, H7 = 0x5be0cd19;

	long K[64] = 
	{
		0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
		0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
		0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
		0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
		0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
		0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
		0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
		0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
	};

	

	l = length + ((length % 64 > 56) ? (128 - length % 64) : (64 - length % 64));

	pp = sha256_used_buf;
	//TRACE_WP("sha 256 len=%d,file_len=%d\r\n",l,length);
	/*if (!(pp = (char*)malloc((unsigned long)l))) 
	{
		TRACE_WP("ERROR FOR malloc \r\n");
		return ;
	}*/

	for (i = 0; i < length; pp[i + 3 - 2 * (i % 4)] = str[i], i++);

	for (pp[i + 3 - 2 * (i % 4)] = 128, i++; i < l; pp[i + 3 - 2 * (i % 4)] = 0, i++);

	*((long*)(pp + l - 4)) = length << 3;
	*((long*)(pp + l - 8)) = length >> 29;

	for (ppend = pp + l; pp < ppend; pp += 64)
	{
		for (i = 0; i < 16; W[i] = ((long*)pp)[i], i++);

		for (i = 16; i < 64; W[i] = (SHA256_O1(W[i - 2]) + W[i - 7] + SHA256_O0(W[i - 15]) + W[i - 16]), i++);

		A = H0, B = H1, C = H2, D = H3, E = H4, F = H5, G = H6, H = H7;

		for (i = 0; i < 64; i++)
		{
			T1 = H + SHA256_E1(E) + SHA256_Ch(E, F, G) + K[i] + W[i];
			T2 = SHA256_E0(A) + SHA256_Maj(A, B, C);
			H = G, G = F, F = E, E = D + T1, D = C, C = B, B = A, A = T1 + T2;
		}

		H0 += A, H1 += B, H2 += C, H3 += D, H4 += E, H5 += F, H6 += G, H7 += H;
	}

	free(pp - l);

	//sprintf(sha256, "%08X%08X%08X%08X%08X%08X%08X%08X", H0, H1, H2, H3, H4, H5, H6, H7);

	int tx_len;
	UINT32 tmp;
	
	tx_len = 0;
	
	tmp = H0;
	sha256[tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
	sha256[tx_len++] = (UCHAR8)(tmp&0x00ff);

	tmp = H1;
	sha256[tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
	sha256[tx_len++] = (UCHAR8)(tmp&0x00ff);

	tmp = H2;
	sha256[tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
	sha256[tx_len++] = (UCHAR8)(tmp&0x00ff);

	tmp = H3;
	sha256[tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
	sha256[tx_len++] = (UCHAR8)(tmp&0x00ff);

	tmp = H4;
	sha256[tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
	sha256[tx_len++] = (UCHAR8)(tmp&0x00ff);

	tmp = H5;
	sha256[tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
	sha256[tx_len++] = (UCHAR8)(tmp&0x00ff);

	tmp = H6;
	sha256[tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
	sha256[tx_len++] = (UCHAR8)(tmp&0x00ff);

	tmp = H7;
	sha256[tx_len++] = (UCHAR8)((tmp>>24)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>16)&0x00ff);
	sha256[tx_len++] = (UCHAR8)((tmp>>8)&0x00ff);
	sha256[tx_len++] = (UCHAR8)(tmp&0x00ff);

	//TRACE_WP("\r\nsha256:%08X%08X%08X%08X%08X%08X%08X%08X\r\n", H0, H1, H2, H3, H4, H5, H6, H7);

	return ;

}


/************************************************************************************************
* Functional 	:	data info init
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void data_info_file_extern_setting_specified_param(UINT32 index ,UCHAR8 used,UINT32 unix,UCHAR8 *p_chip_id)
{

	UINT32 tmp;
	UINT32 param_page;
	UINT32 param_offset;
	UINT32 param_write_addr;

	UCHAR8 param_buf[32];

	UINT32 i;


	// 判断
	if(p_chip_id == NULL)
	{
		return ;
	}

	// 计数写入页
	param_page = index/42;
	// 计算数据偏移
	param_offset = (index%42)*sizeof(DEVICE_BURN_DATA_INFO);
	// 计算实际地址
	param_write_addr = param_page*4096 + param_offset;

	TRACE_WP("index=%d,pade=%d,offset=%d,addr=%08X\r\n", index , param_page, param_offset, param_write_addr);
	// 准备存储数据

	// 设置chip ID
	for(i=0;i<16;i++)
	{
		param_buf[i] = 0;
	}

	for(i=0;i<4;i++)
	{
		param_buf[i] =  p_chip_id[i];
	}
	

	// 设置unix 时间戳
	tmp = unix;
	param_buf[16+0] = (UCHAR8)(tmp&0x00ff);
	param_buf[16+1] = (UCHAR8)((tmp>>8)&0x00ff);
	param_buf[16+2] = (UCHAR8)((tmp>>16)&0x00ff);
	param_buf[16+3] = (UCHAR8)((tmp>>24)&0x00ff);

	// 设置使用标志位
	if( used == 1 )
	{
		param_buf[20] = 0X01;
	}
	else
	{
		param_buf[20] = 0xFF;
		return ;
	}

	data_storage_flash_extern_w25q_write( param_buf , param_write_addr , 21 );
	//data_storage_flash_extern_w25q_write( &param_buf[20] , param_write_addr+20 , 1 );

}

/************************************************************************************************
* Functional 	:	data info init
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void data_info_file_extern_read_one_page_info(UINT32 read_page)
{
	int i;

	// 获取数据
	data_storage_flash_extern_w25q_read(  (UCHAR8 *)&g_page_data_burn , read_page* 4096  ,sizeof(PAGE_DATA_BURN_INFO) );

	// 展示数据
	for(i=0;i<42;i++)
	{

		if(g_page_data_burn.burn_data_info[i].device_id[0]!=0x10)
		{ 
			TRACE_WP("ERROR find device ERROR at=%d,count=%d \r\n", i ,i);
			break;
		}

		TRACE_WP("%d::used_enable=%02x,unix=%d,%08X ",i , g_page_data_burn.burn_data_info[i].used_enable,
					g_page_data_burn.burn_data_info[i].unix_time,g_page_data_burn.burn_data_info[i].license_uiid);

		TRACE_WP("chip_id=%02x%02x%02x%02x-%02x%02x%02x%02x-%02x%02x%02x%02x-%02x%02x%02x%02x ",
				g_page_data_burn.burn_data_info[i].chip_id[0],g_page_data_burn.burn_data_info[i].chip_id[1],
				g_page_data_burn.burn_data_info[i].chip_id[2],g_page_data_burn.burn_data_info[i].chip_id[3],
				g_page_data_burn.burn_data_info[i].chip_id[4],g_page_data_burn.burn_data_info[i].chip_id[5],
				g_page_data_burn.burn_data_info[i].chip_id[6],g_page_data_burn.burn_data_info[i].chip_id[7],
				g_page_data_burn.burn_data_info[i].chip_id[8],g_page_data_burn.burn_data_info[i].chip_id[9],
				g_page_data_burn.burn_data_info[i].chip_id[10],g_page_data_burn.burn_data_info[i].chip_id[11],
				g_page_data_burn.burn_data_info[i].chip_id[12],g_page_data_burn.burn_data_info[i].chip_id[13],
				g_page_data_burn.burn_data_info[i].chip_id[14],g_page_data_burn.burn_data_info[i].chip_id[15]);
		
		TRACE_WP("device_id=%02x%02x%02x%02x%02x ",
				g_page_data_burn.burn_data_info[i].device_id[0],g_page_data_burn.burn_data_info[i].device_id[1],
				g_page_data_burn.burn_data_info[i].device_id[2],g_page_data_burn.burn_data_info[i].device_id[3],
				g_page_data_burn.burn_data_info[i].device_id[4]);

		TRACE_WP("factory_apikey=%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x ",
				g_page_data_burn.burn_data_info[i].factory_apikey[0],g_page_data_burn.burn_data_info[i].factory_apikey[1],
				g_page_data_burn.burn_data_info[i].factory_apikey[2],g_page_data_burn.burn_data_info[i].factory_apikey[3],
				g_page_data_burn.burn_data_info[i].factory_apikey[4],g_page_data_burn.burn_data_info[i].factory_apikey[5],
				g_page_data_burn.burn_data_info[i].factory_apikey[6],g_page_data_burn.burn_data_info[i].factory_apikey[7],
				g_page_data_burn.burn_data_info[i].factory_apikey[8],g_page_data_burn.burn_data_info[i].factory_apikey[9],
				g_page_data_burn.burn_data_info[i].factory_apikey[10],g_page_data_burn.burn_data_info[i].factory_apikey[11],
				g_page_data_burn.burn_data_info[i].factory_apikey[12],g_page_data_burn.burn_data_info[i].factory_apikey[13],
				g_page_data_burn.burn_data_info[i].factory_apikey[14],g_page_data_burn.burn_data_info[i].factory_apikey[15]);
		
		TRACE_WP("sta_mac=%02x:%02x:%02x:%02x:%02x:%02x ",
 				g_page_data_burn.burn_data_info[i].sta_mac[0],g_page_data_burn.burn_data_info[i].sta_mac[1],
 				g_page_data_burn.burn_data_info[i].sta_mac[2],g_page_data_burn.burn_data_info[i].sta_mac[3],
 				g_page_data_burn.burn_data_info[i].sta_mac[4],g_page_data_burn.burn_data_info[i].sta_mac[5]);
		TRACE_WP("ap_mac=%02x:%02x:%02x:%02x:%02x:%02x ",
 				g_page_data_burn.burn_data_info[i].sap_mac[0],g_page_data_burn.burn_data_info[i].sap_mac[1],
 				g_page_data_burn.burn_data_info[i].sap_mac[2],g_page_data_burn.burn_data_info[i].sap_mac[3],
 				g_page_data_burn.burn_data_info[i].sap_mac[4],g_page_data_burn.burn_data_info[i].sap_mac[5]);
		
		TRACE_WP("device_mode=%c%c%c%c%c%c%c%c%c%c \r\n",
 				g_page_data_burn.burn_data_info[i].device_mode[0],g_page_data_burn.burn_data_info[i].device_mode[1],
 				g_page_data_burn.burn_data_info[i].device_mode[2],g_page_data_burn.burn_data_info[i].device_mode[3],
 				g_page_data_burn.burn_data_info[i].device_mode[4],g_page_data_burn.burn_data_info[i].device_mode[5],
 				g_page_data_burn.burn_data_info[i].device_mode[6],g_page_data_burn.burn_data_info[i].device_mode[7],
 				g_page_data_burn.burn_data_info[i].device_mode[8],g_page_data_burn.burn_data_info[i].device_mode[9]);

		
	}

	
}

/************************************************************************************************
* Functional 	:	data info init
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
UINT32 data_info_file_extern_read_one_data_for_json(UCHAR8 *deviceID,UCHAR8 *apikey , UCHAR8 *sta_mac)
{
	int k = 0;
	static UINT32 i;	
	int j=0;
	UINT32 get_index_info;
	int len;
	


	get_index_info = data_info_file_extern_read_one_data_info();
	if(get_index_info == 0xffffffff)
	{
		// 不可用参数
		return 0xffffffff;
	}

	i = (get_index_info)%42;

	if(g_page_data_burn.burn_data_info[i].license_uiid == 0xFFFFFFFF )
	{
		g_page_data_burn.burn_data_info[i].license_uiid = 77;
	}

	
	for(k = 0; k < 5 ; k++)
	{
		deviceID[k] = g_page_data_burn.burn_data_info[i].device_id[k];
	}


	for(k = 0; k < 16 ; k++)
	{
		apikey[k] = g_page_data_burn.burn_data_info[i].factory_apikey[k];
	}

	for(k = 0; k < 6 ; k++)
	{
		sta_mac[k] = g_page_data_burn.burn_data_info[i].sta_mac[k];
	}

	return get_index_info;
	
}


/************************************************************************************************
* Functional 	:	data info get_valid_data_info
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
//在FLASH中查询可用的数据
UINT32 data_info_file_extern_get_valid_data_info(void)
{
	UINT32 info_page;
//	UINT32 max_page;
	UINT32 tmp_count;
//	UINT32 page_index;
	UINT32 i;
	
	// 判断是否达到最大count 
	if( system_run_ram.record_data_info.record_now_used >= system_run_ram.record_data_info.record_total_count )
	{
		// 无效参数， 达到最大count
		// 判断是否需要执行数据烧录
		if( system_run_ram.uart_burn_data)
		{
			// 需烧录数据
			system_run_ram.burn_state |= 0x80;
			TRACE_WP("ERROR AT FILE IS ALL USED \r\n");
		}
		else
		{
			// 无需烧录数据
			TRACE_WP("NOT BURN DATA IN \r\n");
		}

		TRACE_WP("ERROR GET valid info ,but now used=%d,total=%d\r\n",
				system_run_ram.record_data_info.record_now_used, system_run_ram.record_data_info.record_total_count);
		return 0xffffffff;
	}

	// 可以使用count
	tmp_count = system_run_ram.record_data_info.record_now_used;
	// 获取page 和index
	info_page =  (tmp_count)/42;
	i = (tmp_count)%42;

	//TRACE_WP("get_valid tmp_count=%d,page=%d,index=%d\r\n",tmp_count,info_page,i);
	// 读取信息
	data_storage_flash_extern_w25q_read(  (UCHAR8 *)&g_page_data_burn , info_page*4096  ,sizeof(PAGE_DATA_BURN_INFO) );

	// 是否可以使用判断
	if(g_page_data_burn.burn_data_info[i].used_enable == 0xff )
	{ 
		// 指定index 可以使用

		//TRACE_WP("get_valid_data_info index=%d\r\n",tmp_count);
		return tmp_count;
	}

	// 先查询最后page
	for(i=0;i<42;i++)
	{
		// 是否可以使用判断
		if(g_page_data_burn.burn_data_info[i].used_enable ==0xff)
		{ 
			// 找到指定可以使用的info
			if(g_page_data_burn.burn_data_info[i].device_id[0]!=0x10)
			{
				break;	
			}
		}
	}

	if(i >= 42)
	{
		// 都无法使用
		tmp_count = (info_page+1)*42;
		if( tmp_count <= system_run_ram.record_data_info.record_total_count)
		{
			system_run_ram.record_data_info.record_now_used = tmp_count;
			TRACE_WP("#ERROR $$ GET valid info , cannot be used  now used=%d,total=%d\r\n",
				system_run_ram.record_data_info.record_now_used, system_run_ram.record_data_info.record_total_count);
			return 0xfffffffe;
		}
		else
		{
			system_run_ram.record_data_info.record_now_used = system_run_ram.record_data_info.record_total_count; 

			// 判断是否需要执行数据烧录
			if( system_run_ram.uart_burn_data)
			{
				// 需烧录数据
				system_run_ram.burn_state |= 0x80;
				TRACE_WP("ERROR AT FILE IS ALL USED \r\n");
			}
			else
			{
				// 无需烧录数据
				TRACE_WP("NOT BURN DATA IN \r\n");
			}

			TRACE_WP("ERROR 11 GET valid info ,but now used=%d,total=%d\r\n",
				system_run_ram.record_data_info.record_now_used, system_run_ram.record_data_info.record_total_count);
			return 0xfffffffe;
		}
		
	}
	else
	{
		// 第2 ~ 41 可以使用
		if(info_page>0)
		{
			tmp_count = (info_page-1)*42 + i;
		}
		else
		{
			tmp_count = 0 + i;
		}

		system_run_ram.record_data_info.record_now_used = tmp_count;
		TRACE_WP(" 222 get_valid_data_info index=%d\r\n",tmp_count);
		return tmp_count;
	}

}


/************************************************************************************************
* Functional 	:	data info get_valid_data_info
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
UINT32 data_info_file_extern_read_one_data_info(void)
{
	UINT32 i;
	UINT32 tmp_ret;
	
	// 判断是否达到最大count 
	if( system_run_ram.record_data_info.record_now_used >= system_run_ram.record_data_info.record_total_count )
	{
		// 无效参数， 达到最大count
		// 判断是否需要执行数据烧录
		if( system_run_ram.uart_burn_data)
		{
			// 需烧录数据
			system_run_ram.burn_state |= 0x80;
			TRACE_WP("ERROR AT FILE IS ALL USED \r\n");
		}
		else
		{
			// 无需烧录数据
			TRACE_WP("NOT BURN DATA IN \r\n");
		}

		TRACE_WP("ERROR read_one_data_info  ,but now used=%d,total=%d\r\n",
				system_run_ram.record_data_info.record_now_used, system_run_ram.record_data_info.record_total_count);
		return 0xffffffff;
	}

	for(i=0;i<100;i++)
	{
		// 获取指定id
		tmp_ret = data_info_file_extern_get_valid_data_info();
		if(tmp_ret == 0xffffffff)
		{
			return 0xffffffff;
		}
		else if(tmp_ret == 0xfffffffe)
		{
			
		}
		else
		{
			//TRACE_WP("used valid data count =%d\r\n",tmp_ret);
			return tmp_ret;
		}
	}

	// 无效参数， 达到最大count
	// 判断是否需要执行数据烧录
	if( system_run_ram.uart_burn_data)
	{
		// 需烧录数据
		system_run_ram.burn_state |= 0x80;
		TRACE_WP("ERROR AT FILE IS ALL USED \r\n");
	}
	else
	{
		// 无需烧录数据
		TRACE_WP("NOT BURN DATA IN \r\n");
	}

	TRACE_WP("ERROR 2222 read_one_data_info  ,but now used=%d,total=%d\r\n",
			system_run_ram.record_data_info.record_now_used, system_run_ram.record_data_info.record_total_count);
	return 0xffffffff;
	

}


/************************************************************************************************
* Functional 	:	data info boot_record
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void data_info_file_extern_data_info_boot_record(void)
{
	UINT32 info_page;
	UINT32 tmp_count;
	UINT32 page_index;
	UINT32 i;
	UCHAR8 is_last_page_used=0;
	
	system_run_ram.record_data_info.record_now_used = 0;
	system_run_ram.record_data_info.record_already_used_count = 0;
	system_run_ram.record_data_info.record_total_count = 0;

	// 计算file 中 data 域内的最大 info 个数
	info_page = (data_load_info.upgrade_file_len+4095)/4096;
	if( info_page > 0 )
	{
		info_page = info_page - 1;
	}
	else
	{
		info_page = 0;
	}

	TRACE_WP("file len=%d,page=%d\r\n",data_load_info.upgrade_file_len,info_page);
	
	// 展示page 
	//data_info_file_extern_read_one_page_info(info_page);
	
	// 读取最后一页
	data_storage_flash_extern_w25q_read(  (UCHAR8 *)&g_page_data_burn , info_page*4096  ,sizeof(PAGE_DATA_BURN_INFO) );
	// 识别最后一个page 可用data info 数量
	for(i=0;i<42;i++)
	{
		// id 判断
		if(g_page_data_burn.burn_data_info[i].device_id[0]!=0x10)
		{ 
			TRACE_WP("last boot record find at page=%d,index=%d %d\r\n", info_page ,i , (info_page)*42+i);
			// 不可以使用直接退出，默认连续可用
			break;
		}
	}
	tmp_count = i;
	
	// 计算总数据
	system_run_ram.record_data_info.record_total_count = (info_page)*42 + tmp_count;

	TRACE_WP("data info boot record find at page=%d,index=%d, total=%d\r\n", info_page ,tmp_count , system_run_ram.record_data_info.record_total_count);

	// 遍历查询可用now count

	// 先查询最后page
	for(i=0;i<42;i++)
	{
		// 是否可以使用判断
		if(g_page_data_burn.burn_data_info[i].used_enable == 0xff )
		{ 
			// 找到指定可以使用的info
			break;
		}
	}

	// 仅一页
	if(info_page == 0)
	{
		if(i>=42)
		{
			// 都无法使用
			system_run_ram.record_data_info.record_now_used = system_run_ram.record_data_info.record_total_count;
			system_run_ram.record_data_info.record_already_used_count = system_run_ram.record_data_info.record_total_count;

			// 完成引导
			// 判断是否需要执行数据烧录
			if( system_run_ram.uart_burn_data)
			{
				// 需烧录数据
				system_run_ram.burn_state |= 0x80;
				TRACE_WP("ERROR AT FILE IS ALL USED %d\r\n",system_run_ram.uart_burn_data);
			}
			else
			{
				// 无需烧录数据
				TRACE_WP("NOT BURN DATA IN  %d\r\n",system_run_ram.uart_burn_data);
			}

			TRACE_WP("one page record ERROR no find used info at last page,already used=%d,total=%d\r\n",
				system_run_ram.record_data_info.record_now_used , system_run_ram.record_data_info.record_total_count);
			
			return ;
		}
		else
		{
			// 第2 ~ 41 可以使用
			system_run_ram.record_data_info.record_now_used = (info_page)*42 + i;
			system_run_ram.record_data_info.record_already_used_count = system_run_ram.record_data_info.record_now_used;

			// 完成引导
			TRACE_WP("one page record SUCCESS ,find used info at last page,already used=%d,total=%d\r\n",
				system_run_ram.record_data_info.record_now_used , system_run_ram.record_data_info.record_total_count);
			
			return ;
		}
		
//		return ;
		
	}

	is_last_page_used = 0;
	if(i==0)
	{
		// 第一条可以使用

		// 准备遍历数据域
		is_last_page_used = 1;
	
	}
	else if(i>=42)
	{
		// 都无法使用
		system_run_ram.record_data_info.record_now_used = system_run_ram.record_data_info.record_total_count;
		system_run_ram.record_data_info.record_already_used_count = system_run_ram.record_data_info.record_total_count;

		// 完成引导
		// 判断是否需要执行数据烧录
		if( system_run_ram.uart_burn_data)
		{
			// 需烧录数据
			system_run_ram.burn_state |= 0x80;
			TRACE_WP("ERROR AT FILE IS ALL USED \r\n");
		}
		else
		{
			// 无需烧录数据
			TRACE_WP("NOT BURN DATA IN \r\n");
		}

		TRACE_WP("record ERROR no find used info at last page,already used=%d,total=%d\r\n",
			system_run_ram.record_data_info.record_now_used , system_run_ram.record_data_info.record_total_count);
		
		return ;
	}
	else
	{
		// 第2 ~ 41 可以使用
		system_run_ram.record_data_info.record_now_used = (info_page)*42 + i;
		system_run_ram.record_data_info.record_already_used_count = system_run_ram.record_data_info.record_now_used;

		// 完成引导
		TRACE_WP("record SUCCESS ,find used info at last page,already used=%d,total=%d\r\n",
			system_run_ram.record_data_info.record_now_used , system_run_ram.record_data_info.record_total_count);
		
		return ;
	}

	// 遍历数据域 查找可以使用page
	for(page_index=0;page_index<info_page;page_index++)
	{
		
		// 读取信息
		data_storage_flash_extern_w25q_read(  (UCHAR8 *)&g_page_data_burn , page_index*4096  ,sizeof(PAGE_DATA_BURN_INFO) );
		//TRACE_WP("page %d::::\r\n",page_index);
		//data_info_file_extern_read_one_page_info(page_index);
		// 先查询最后page
		for(i=0;i<42;i++)
		{
			// 是否可以使用判断
			if(g_page_data_burn.burn_data_info[i].used_enable ==0xff)
			{ 
				// 找到指定可以使用的info
				break;
			}
		}

		if(i==0)
		{
			// 第一条可以使用
			system_run_ram.record_data_info.record_now_used = (page_index)*42 + i;
			system_run_ram.record_data_info.record_already_used_count = system_run_ram.record_data_info.record_now_used;

			// 完成引导
			TRACE_WP("record SUCCESS ,find used info at %d page,already used=%d,total=%d\r\n",page_index,
					system_run_ram.record_data_info.record_now_used , system_run_ram.record_data_info.record_total_count);

			return;
		}
		else if(i>=42)
		{
			// 都无法使用
			// 继续遍历
		}
		else
		{
			// 第2 ~ 41 可以使用
			system_run_ram.record_data_info.record_now_used = (page_index)*42 + i;
			system_run_ram.record_data_info.record_already_used_count = system_run_ram.record_data_info.record_now_used;

			// 完成引导
			TRACE_WP("2 record SUCCESS ,find used info at %d page,already used=%d,total=%d\r\n",page_index,
					system_run_ram.record_data_info.record_now_used , system_run_ram.record_data_info.record_total_count);

			// 完成引导
			
			return ;
		}
	}	

	// 最后一页
	if(is_last_page_used)
	{
		// 第2 ~ 41 可以使用
		system_run_ram.record_data_info.record_now_used = (page_index)*42 ;
		system_run_ram.record_data_info.record_already_used_count = system_run_ram.record_data_info.record_now_used;
 
		// 完成引导
		TRACE_WP("3 record SUCCESS ,find used info at %d page,already used=%d,total=%d\r\n",page_index,
				system_run_ram.record_data_info.record_now_used , system_run_ram.record_data_info.record_total_count);

		// 完成引导
		
		return ;
	}
	// 完成遍历 均无法使用
	// 都无法使用
	system_run_ram.record_data_info.record_now_used = system_run_ram.record_data_info.record_total_count;
	system_run_ram.record_data_info.record_already_used_count = system_run_ram.record_data_info.record_total_count;

	// 完成引导
	// 判断是否需要执行数据烧录
	if( system_run_ram.uart_burn_data)
	{
		// 需烧录数据
		system_run_ram.burn_state |= 0x80;
		TRACE_WP("ERROR AT FILE IS ALL USED \r\n");
	}
	else
	{
		// 无需烧录数据
		TRACE_WP("NOT BURN DATA IN \r\n");
	}

	TRACE_WP("record ERROR ,find used info at %d page,already used=%d,total=%d\r\n",page_index,
					system_run_ram.record_data_info.record_now_used , system_run_ram.record_data_info.record_total_count);
	
	return ;
	
}

/************************************************************************************************
* Functional 	:	data info init
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void data_info_file_extern_read_init(void)
{
	UCHAR8 chip_id[32]={0xFF};

	chip_id[0] = 0X08;
	chip_id[1] = 0X35;
	chip_id[2] = 0XFE;
	chip_id[3] = 0X05;
	data_info_file_extern_setting_specified_param(0, 1 , 1564108715 ,  chip_id );
	chip_id[3] = 0X06;
	data_info_file_extern_setting_specified_param(1, 1 , 1564108725 ,  chip_id );
	chip_id[3] = 0X07;
	data_info_file_extern_setting_specified_param(2, 1 , 1564108738 ,  chip_id );
	data_info_file_extern_read_one_page_info(0);
	
			
	
}





