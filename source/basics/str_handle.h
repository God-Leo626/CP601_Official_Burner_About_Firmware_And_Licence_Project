/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* 文件名称：	
* 内容摘要：	iap
* 文件标识：	无
* 其它说明：	

* 当前版本：	V1.0
*
*修改日期        	版本号              	修改人         		修改内容
* ----------------------------------------------------------------------------------
* 20200519                     V1.0                           Alex                              创建
************************************************************************************/
#ifndef _STR_HANDLE_H_
#define _STR_HANDLE_H_








// 接口函数

UCHAR8 StrGetLength( UCHAR8 * p_str );
UCHAR8 CmpString( UCHAR8 * p_str1, UCHAR8 * p_str2 );
BOOL IsLetterChar( char ch );
UCHAR8 * StrFindFirstIndex( UCHAR8 * p_str, UCHAR8 to_find );
UCHAR8 * StrFindFirstLetter( UCHAR8 * p_str );
UCHAR8 * StrFindFirstNumber( UCHAR8 * p_str );
UCHAR8 * StrFindSubString( UCHAR8 * p_str, UCHAR8 * p_sub_str );
UCHAR8 StrGetSubString( UCHAR8 * p_str, UCHAR8 * p_sub, UCHAR8 start_ch, UCHAR8 end_ch );
UCHAR8 StrGetSubUntil( UCHAR8 * p_str, UCHAR8 * p_sub, UCHAR8 end_ch, UCHAR8 max_len );
UINT32 ConvStr2Int( UCHAR8 * str, UCHAR8 len );
FLOAT32 ConvStr2Float( UCHAR8 * str, UCHAR8 len );
UINT32 ConvHex2Int( UCHAR8 * str, UCHAR8 len );
UCHAR8 Hex2Asc( UCHAR8 hex );
UCHAR8 Asc2Int( CHAR8 asc );
UCHAR8 ConvStr2IP( UCHAR8* str, UCHAR8* ip );


int conv_str_to_double( UCHAR8 * str, UCHAR8 len ,double *d_val);
UCHAR8 check_sum_for_buf(UCHAR8 * buf, int len );


#endif

