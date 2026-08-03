/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	Sys  init 
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef __DATA_INFO_FILE_H__
#define __DATA_INFO_FILE_H__

#include "header.h"



// sha256 �㷨
#define SHA256_ROTL(a,b) 		(((a>>(32-b))&(0x7fffffff>>(31-b)))|(a<<b))
#define SHA256_SR(a,b) 			((a>>b)&(0x7fffffff>>(b-1)))
#define SHA256_Ch(x,y,z) 			((x&y)^((~x)&z))
#define SHA256_Maj(x,y,z) 		((x&y)^(x&z)^(y&z))
#define SHA256_E0(x) 			(SHA256_ROTL(x,30)^SHA256_ROTL(x,19)^SHA256_ROTL(x,10))
#define SHA256_E1(x) 			(SHA256_ROTL(x,26)^SHA256_ROTL(x,21)^SHA256_ROTL(x,7))
#define SHA256_O0(x) 			(SHA256_ROTL(x,25)^SHA256_ROTL(x,14)^SHA256_SR(x,3))
#define SHA256_O1(x) 			(SHA256_ROTL(x,15)^SHA256_ROTL(x,13)^SHA256_SR(x,10))



void data_info_sha25_cal(const UCHAR8 * str, UINT32 length, UCHAR8 * sha256);

void data_info_file_extern_setting_specified_param(UINT32 index ,UCHAR8 used,UINT32 unix,UCHAR8 *p_chip_id);
void data_info_file_extern_read_one_page_info(UINT32 read_page);
UINT32 data_info_file_extern_read_one_data_for_json(UCHAR8 *deviceID,UCHAR8 *apikey , UCHAR8 *sta_mac);

UINT32 data_info_file_extern_get_valid_data_info(void);
UINT32 data_info_file_extern_read_one_data_info(void);
void data_info_file_extern_data_info_boot_record(void);
void data_info_file_extern_read_init(void);


#endif

