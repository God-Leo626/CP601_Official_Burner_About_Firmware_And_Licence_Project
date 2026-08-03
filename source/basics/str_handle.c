/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* ÎÄ¼þÃû³Æ£º	
* ÄÚÈÝÕªÒª£º	iap
* ÎÄ¼þ±êÊ¶£º	ÎÞ
* ÆäËüËµÃ÷£º	

* µ±Ç°°æ±¾£º	V1.0
*
*ÐÞ¸ÄÈÕÆÚ        	°æ±¾ºÅ              	ÐÞ¸ÄÈË         		ÐÞ¸ÄÄÚÈÝ
* ----------------------------------------------------------------------------------
* 20200519                     V1.0                           Alex                              ´´½¨
************************************************************************************/
#include "header.h"




/***************************************************************
 Name: StrGetLength
 Params: [p_str:×Ö·û´®Ö¸Õë]£¬×Ö·û´®ÒÔ'\0'½áÎ²
 Return: ×Ö·û´®³¤¶È£¬²»°üº¬'\0'
 Description: È¡µÃ×Ö·û´®³¤¶È
***************************************************************/
UCHAR8 StrGetLength( UCHAR8 * p_str )
{
	UCHAR8 len=0;
	while( *p_str++ )	// ×Ö·ûÏàÍ¬
	{
		len++;
	}
	return len;
}


/***************************************************************
 Name: CmpString
 Params: [p_str1:×Ö·û´®1Ö¸Õë] [p_str2:×Ö·û´®2Ö¸Õë]£¬×Ö·û´®ÒÔ'\0'½áÎ²
 Return: 0-×Ö·û´®ÏàÍ¬£¬1-×Ö·û´®²»Í¬
 Description: ±È½ÏÁ½¸ö×Ö·û´®ÊÇ·ñÒ»Ñù
***************************************************************/
UCHAR8 CmpString( UCHAR8 * p_str1, UCHAR8 * p_str2 )
{
	while( (*p_str1) == (*p_str2) )	// ×Ö·ûÏàÍ
	{
		if ( (*p_str1) == NULL )	// ×Ö·û´®½áÊø
		{
			return 0;	// È«²¿ÏàÍ¬
		}
		p_str1++;
		p_str2++;
	}
	return 1;
}

/***************************************************************
 Name: IsLetterChar
 Params: [ch:×Ö·ûASCIIÖµ]
 Return: b_TRUE-ÕÒµ½Ó¢ÎÄASCII×ÖÄ¸b_FALSE-Ã»ÕÒµ½
 Description: ÅÐ¶Ï×Ö·ûÊÇ·ñÊÇÒ»¸öÓ¢ÎÄASCII×ÖÄ¸
***************************************************************/
BOOL IsLetterChar( char ch )
{
	if ((ch>='a')&&(ch<='z'))
	{
		return b_TRUE;
	}
	if ((ch>='A')&&(ch<='Z'))
	{
		return b_TRUE;
	}
	return b_FALSE;
}

/***************************************************************
 Name: CmpString
 Params: [ch:×Ö·ûASCIIÖµ]
 Return: 0-×Ö·û´®ÏàÍ¬£¬1-×Ö·û´®²»Í¬
 Description: ÅÐ¶Ï×Ö·ûÊÇ·ñÊÇÒ»¸öÓ¢ÎÄASCII×ÖÄ¸
***************************************************************/
BOOL IsAscNumber( char ch )
{
	if ((ch>='0')&&(ch<='9'))
	{
		return b_TRUE;
	}
	return b_FALSE;
}

/***************************************************************
 Name: StrFindFirstNumber
 Params: [p_str:×Ö·û´®Ö¸Õë,'\0'½áÎ²] [to_find:Òª²éÕÒµÄ×Ö·û]
 Return: [µÚÒ»¸öÊý×Ö³öÏÖµÄÎ»ÖÃÖ¸Õë£¬ÕÒ²»µ½Êý×ÖÔò·µ»ØNULL]
 Description: Ñ°ÕÒ×Ö·û´®ÖÐ²éÕÒÄ³¸ö×Ö·ûµÚÒ»´Î³öÏÖµÄÎ»ÖÃ
***************************************************************/
UCHAR8 * StrFindFirstIndex( UCHAR8 * p_str, UCHAR8 to_find )
{
	while( *p_str )
	{
		if (*p_str==to_find )
		{
			return p_str;
		}
		p_str++;
	}
	return NULL;
}

/***************************************************************
 Name: StrFindFirstLetter
 Params: [p_str:×Ö·û´®Ö¸Õë,'\0'½áÎ²]
 Return: [µÚÒ»¸ö×ÖÄ¸³öÏÖµÄÎ»ÖÃÖ¸Õë£¬ÕÒ²»µ½×ÖÄ¸Ôò·µ»ØNULL]
 Description: Ñ°ÕÒ×Ö·û´®ÖÐµÚÒ»¸öÓ¢ÎÄASCII×ÖÄ¸³öÏÖµÄÎ»ÖÃ
***************************************************************/
UCHAR8 * StrFindFirstLetter( UCHAR8 * p_str )
{
	while( *p_str )
	{
		if ( b_TRUE==IsLetterChar(*p_str) )
		{
			return p_str;
		}
		p_str++;
	}
	return NULL;
}

/***************************************************************
 Name: StrFindFirstNumber
 Params: [p_str:×Ö·û´®Ö¸Õë,'\0'½áÎ²]
 Return: [µÚÒ»¸öÊý×Ö³öÏÖµÄÎ»ÖÃÖ¸Õë£¬ÕÒ²»µ½Êý×ÖÔò·µ»ØNULL]
 Description: Ñ°ÕÒ×Ö·û´®ÖÐµÚÒ»¸öASCIIÊý×Ö³öÏÖµÄÎ»ÖÃ
***************************************************************/
UCHAR8 * StrFindFirstNumber( UCHAR8 * p_str )
{
	while( *p_str )
	{
		if ( (*p_str>='0') && (*p_str<='9') )
		{
			return p_str;
		}
		p_str++;
	}
	return NULL;
}

/***************************************************************
 Name: StrFindSubString
 Params: [p_str:×Ö·û´®Ö¸Õë,'\0'½áÎ²] [p_sub_str:Òª²éÕÒµÄ×Ö·û´®Ö¸Õë,'\0'½áÎ²]
 Return: [´ý²éÕÒµÄ×Ö·û´®µÚÒ»´Î³öÏÖµÄÎ»ÖÃÖ¸Õë£¬ÕÒ²»µ½Êý×ÖÔò·µ»ØNULL]
 Description: Ñ°ÕÒ×Ö·û´®ÖÐÒ»¸öÖ¸¶¨×Ö·û´®³öÏÖµÄÎ»ÖÃ
***************************************************************/
UCHAR8 * StrFindSubString( UCHAR8 * p_str, UCHAR8 * p_sub_str )
{
	UINT16 i;
	
	while( *p_str )
	{
		i = 0;
		while (( p_str[i]!=0 )&&( p_str[i] == p_sub_str[i] ))
		{
			if ( p_sub_str[i+1]==0 )
			{
				return p_str;
			}
			i++;
		}
		p_str++;
	}
	return NULL;
}



/***************************************************************
 Name: StrGetSubString
 Params: 
 	[p_str:×Ö·û´®Ö¸Õë,'\0'½áÎ²] 
	[p_sub:´æ·Å×Ó×Ö·û´®µÄÖ¸Õë] 
	[start_ch:ÆðÊ¼×Ö·û×Ö·û]
	[end_ch:½áÊø×Ö·û]
 Return: [×Ó×Ö·û´®³¤¶È£¬0±íÊ¾ÕÒ²»µ½ÓÐÐ§×Ö·û´®]
 Description: ÔÚ×Ö·û´®ÖÐ²éÕÒÒÔstart_ch¿ªÍ·£¬end_ch½áÎ²µÄ×Ö·û´®£¬±£´æµ½p_subÖ¸ÏòµÄµØÖ·ÖÐ£¬µÃµ½µÄ×Ó×Ö·û´®²»°üÀ¨start_chºÍend_ch
***************************************************************/
UCHAR8 StrGetSubString( UCHAR8 * p_str, UCHAR8 * p_sub, UCHAR8 start_ch, UCHAR8 end_ch )
{
	UCHAR8 len = 0;
	
	while( *p_str )
	{
		if (*p_str==start_ch )
		{
			p_str++;
			while( *p_str )
			{
				if (*p_str==end_ch )
				{
					if ( len>0 )
					{
						p_sub[len] = 0;
					}
					return len;
				}
				p_sub[len++] = *p_str++;
			}
			return 0;
		}
		p_str++;
	}
	
	return 0;
}

/***************************************************************
 Name: StrGetSubUntil
 Params: 
 	[p_str:×Ö·û´®Ö¸Õë,'\0'½áÎ²] 
	[p_sub:´æ·Å×Ó×Ö·û´®µÄÖ¸Õë] 
	[end_ch:½áÊø×Ö·û]
	[max_len:×î´óÌáÈ¡³¤¶È£¬0±íÊ¾ÎÞÏÞÖÆ]
 Return: [×Ó×Ö·û´®³¤¶È£¬0±íÊ¾ÕÒ²»µ½ÓÐÐ§×Ö·û´®]
 Description: ÔÚ×Ö·û´®ÖÐ½ØÈ¡×Ö·û´®±£´æµ½p_subÖ¸ÏòµÄµØÖ·ÖÐ£¬Óöµ½'\0'¡¢end_ch»ò³¤¶È³¬¹ýmax_lenÔò½áÊø£¬µÃµ½µÄ×Ó×Ö·û´®²»°üÀ¨end_ch
***************************************************************/
UCHAR8 StrGetSubUntil( UCHAR8 * p_str, UCHAR8 * p_sub, UCHAR8 end_ch, UCHAR8 max_len )
{
	UCHAR8 len = 0;

	if ( 0==max_len ) max_len = 255;
	
	while( *p_str )
	{
		if ( (*p_str==end_ch ) || ( len >= max_len ) )
		{
			p_sub[len] = 0;
			return len;
		}
		p_sub[len++] = *p_str++;
	}
	return 0;
}

/***************************************************************
 Name: ConvStr2Int
 Params: [str:×Ö·û´®£¬'\0'½áÎ²£¬µÚÒ»¸ö×Ö·ûÒªÎªÊý×Ö×Ö·û£¬·ñÔò·µ»Ø0] [len:³¤¶È,1~255]
 Return: [×ª»»µÃµ½µÄÊýÖµ]
 Description: ×Ö·û´®×ªÎªÕûÊýÖµ£¬Óöµ½·ÇÊý×Ö×Ö·ûÔò·µ»Ø×ª»»µÄÖµ£¬Èç"1234ABCD"·µ»Ø1234£¬"CC123"·µ»Ø0
***************************************************************/
UINT32 ConvStr2Int( UCHAR8 * str, UCHAR8 len )
{
	UINT32 val = 0;
	while ( len-- )
	{
		if ( (*str>='0') && (*str<='9') )
		{
			val = val*10+(*str-'0');
		}
		else
		{
			break;
		}
		str++;
	}
	return val;
}

/***************************************************************
 Name: ConvStr2Float
 Params: [str:×Ö·û´®£¬'\0'½áÎ²£¬µÚÒ»¸ö×Ö·ûÒªÎªÊý×Ö×Ö·û£¬·ñÔò·µ»Ø0] [len:³¤¶È,1~255]
 Return: [×ª»»µÃµ½µÄÊýÖµ]
 Description: ×Ö·û´®×ªÎª¸¡µãÊý£¬Óöµ½·ÇÊý×Ö×Ö·ûÔò·µ»Ø×ª»»µÄÖµ£¬Èç"12.34ABCD"·µ»Ø12.34£¬"CC123"·µ»Ø0
***************************************************************/
FLOAT32 ConvStr2Float( UCHAR8 * str, UCHAR8 len )
{
	UINT32 dev = 0;
	INT32 val = 0;
	UCHAR8 sign = 0;		// ·ûºÅÎ»: 0-ÕýÊý£¬1-¸ºÊý

	if (NULL==*str)
	{
		return 0;
	}

	if ( '-' == *str )	// ¸ºÊý
	{
		sign = 1;
	}

	while ( len-- )
	{
		if ( (*str>='0') && (*str<='9') )
		{
			val = val*10+(*str-'0');

			if ( 0 != dev )
			{
				dev *= 10;
			}
		}
		else if ( (0==dev) && ('.'==*str) )	// µÚÒ»´ÎÓöµ½Ð¡Êýµã
		{
			dev = 1;
		}
		else
		{
			break;
		}
		str++;
	}

	if ( 0==dev )
	{
		dev = 1;
	}

	if ( 0!=sign )
	{
		val = 0-val;
	}

	return (FLOAT32)val/dev;

}


/***************************************************************
 Name: ConvStr2Float
 Params: [str:×Ö·û´®£¬'\0'½áÎ²£¬µÚÒ»¸ö×Ö·ûÒªÎªÊý×Ö×Ö·û£¬·ñÔò·µ»Ø0] [len:³¤¶È,1~255]
 Return: [×ª»»µÃµ½µÄÊýÖµ]
 Description: ×Ö·û´®×ªÎª¸¡µãÊý£¬Óöµ½·ÇÊý×Ö×Ö·ûÔò·µ»Ø×ª»»µÄÖµ£¬Èç"12.34ABCD"·µ»Ø12.34£¬"CC123"·µ»Ø0
***************************************************************/
int conv_str_to_double( UCHAR8 * str, UCHAR8 len ,double *d_val)
{
	double dev = 0;
	double val = 0;
	UCHAR8 sign = 0;		// ·ûºÅÎ»: 0-ÕýÊý£¬1-¸ºÊý

	if (NULL==*str)
	{
		return -1;
	}

	if ( '-' == *str )	// ¸ºÊý
	{
		sign = 1;
	}

	while ( len-- )
	{
		if ( (*str>='0') && (*str<='9') )
		{
			val = val*10+(*str-'0');

			if ( 0 != dev )
			{
				dev *= 10;
			}
		}
		else if ( (0==dev) && ('.'==*str) )	// µÚÒ»´ÎÓöµ½Ð¡Êýµã
		{
			dev = 1;
		}
		else
		{
			break;
		}
		str++;
	}

	if ( 0==dev )
	{
		dev = 1;
	}

	if ( 0!=sign )
	{
		val = 0-val;
	}
	//(*d_val) = (double)val/1.0/dev;
	//TRACE_WP("   val=%.1f,dev=%.1f,val=%.9f\r\n",val,dev,*d_val)
	(*d_val) = (double)val/1.0/dev;
	return 0;

}


/***************************************************************
 Name: ConvStr2Int
 Params: [str:×Ö·û´®£¬'\0'½áÎ²£¬µÚÒ»¸ö×Ö·ûÒªÎªÊý×Ö×Ö·û£¬·ñÔò·µ»Ø0] [len:³¤¶È,1~255]
 Return: [×ª»»µÃµ½µÄÊýÖµ]
 Description: 16½øÖÆ×Ö·û´®×ªÎªÕûÊýÖµ£¬Óöµ½·ÇÊ®Áù½øÖÆ×Ö·ûÔò·µ»Ø×ª»»µÄÖµ£¬Èç"A2F"·µ»Ø2607£¬"SE123"·µ»Ø0
***************************************************************/
UINT32 ConvHex2Int( UCHAR8 * str, UCHAR8 len )
{
	UINT32 val = 0;
	while ( len-- )
	{
		if ( (*str>='0') && (*str<='9') )
		{
			val = val*16+(*str-'0');
		}
		else if ( (*str>='A') && (*str<='F') )
		{
			val = val*16+(*str-'A'+10);
		}
		else
		{
			break;
		}
		str++;
	}
	return val;
}

/***************************************************************
 Name: ConvStr2IP
 Params: [str:IPµØÖ·×Ö·û´®£¬'\0'½áÎ²] [ip:IPÊý×éÖ¸Õë]
 Return: [×ª»»×´Ì¬: 0-ÎÞÐ§IPµØÖ·, 1-×ª»»Íê³É]
 Description: ½«IP×Ö·û´®"seg1.seg2.seg3.seg4"×ª»»³ÉÊý×é,Ã¿¸öÊý×éÔªËØ±íÊ¾Ò»¸öIP×Ö¶Î:ip[0]¶ÔÓ¦seg1
***************************************************************/
UCHAR8 ConvStr2IP( UCHAR8* str, UCHAR8* ip )
{
	UCHAR8 *p;

	// ¶¨Î»µ½µÚÒ»¸ö×Ö¶Î¿ªÊ¼Î»ÖÃ
	p = StrFindFirstNumber(str);
	if ( p==NULL ) return 0;
	ip[0] = ConvStr2Int( p, 3 );		// IP¶Î1
	
	p = StrFindFirstIndex( p, '.' );		// ·Ö¸ô·û
	if ( p==NULL ) return 0;

	// ¶¨Î»µ½µÚ¶þ¸ö×Ö¶Î¿ªÊ¼Î»ÖÃ
	p++;
	ip[1] = ConvStr2Int( p, 3 );		// IP¶Î2

	p = StrFindFirstIndex( p, '.' );		// ·Ö¸ô·û
	if ( p==NULL ) return 0;

	// ¶¨Î»µ½µÚÈý¸ö×Ö¶Î¿ªÊ¼Î»ÖÃ
	p++;
	ip[2] = ConvStr2Int( p, 3 );		// IP¶Î3

	p = StrFindFirstIndex( p, '.' );		// ·Ö¸ô·û
	if ( p==NULL ) return 0;

	// ¶¨Î»µ½µÚËÄ¸ö×Ö¶Î¿ªÊ¼Î»ÖÃ
	p++;
	ip[3] = ConvStr2Int( p, 3 );		// IP¶Î4

	return 1;
}

/***************************************************************
 Name: Asc2Int
 Params: [asc:ASCII×Ö·û±íÊ¾µÄ°¢À­²®Êý×Ö£¬'0'~'9']
 Return: [×Ö·ûµÄÊýÖµ]
 Description: ½«ASCII×Ö·û±íÊ¾µÄµ¥¸öÊý×Ö×ª»¯³ÉÊýÖµ
***************************************************************/
UCHAR8 Asc2Int( CHAR8 asc )
{
	if ( (asc>='0') && (asc<='9') )
	{
		return (asc-'0');
	}
	return 0;
}

/***************************************************************
 Name: Hex2Asc
 Params: [hex:ASCII×Ö·û±íÊ¾µÄ°¢À­²®Êý×Ö£¬0x0~0x0F]
 Return: [×Ö·ûµÄÊýÖµ]
 Description: ½«HexÊý×Ö×ª³ÉASC×Ö·û£¬0x0->'0', 0xA->'A'
***************************************************************/
UCHAR8 Hex2Asc( UCHAR8 hex )
{
	hex &= 0x0F;

	if ( hex>=10 )
	{
		return ('A'+(hex-10));
	}
	else
	{
		return ('0'+hex);
	}
}


/***************************************************************
 Name: ConvBcd2Int
 Params: [bcd:BCD±àÂë00~99]
 Return: [×Ö·ûµÄÊýÖµ]
 Description: ½«BCDÂë×ªÎªÕûÊýÖµ
***************************************************************/
UCHAR8 ConvBcd2Int( UCHAR8 bcd )
{
	if ( (bcd>>4)>9 ) return 0;
	if ( (bcd&0x0F)>9 ) return 0;
	return (bcd>>4)*10 + (bcd&0x0f);
}


/***************************************************************
 Name: 
 Params: 
 Return: 
 Description: 
***************************************************************/
UINT16 SysNullString( UCHAR8 * p_str )
{
	*p_str = 0;
	return 0;
}


/***************************************************************
 Name: 
 Params: 
 Return: 
 Description: 
***************************************************************/
UCHAR8 check_sum_for_buf(UCHAR8 * buf, int len )
{
	UCHAR8 check_tmp;
	int i;
	
	check_tmp = 0;
	for (i=0;i<len;i++)
	{
		check_tmp += buf[i];
	}

	return check_tmp;

}

