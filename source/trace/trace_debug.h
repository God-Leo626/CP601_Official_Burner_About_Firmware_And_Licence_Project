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

#ifndef _TRACE_DEBUG_H_
#define _TRACE_DEBUG_H_

#include "header.h"



// 调试信息输出格式 附带 文件名称、程序名称、行号
#define	DYN_TRACE_FILE_FUNC_LINE				0X01
#define	DYN_TRACE_NOFILE_FUNC_LINE			0X02
#define	DYN_TRACE_FILE_NOFUNC_LINE			0X03
#define	DYN_TRACE_ONLY_WARNING				0X0F

		
// 各类PSF 模块宏定义
// 0: PSF -B01   0185 模块 硬件串口0    9600
#define PSF_MODE_B01_0185 						0
// 1: PSF -B04   0485 模块 硬件串口0    9600
#define PSF_MODE_B04_0485 						1
// 2: PSF -BLA   LA85 模块 硬件串口0    9600
#define PSF_MODE_BLA_LA85 						2
// 3: PSF -BHA   01TH 模块 硬件串口0    9600
#define PSF_MODE_BHA_01TH						3
// 4: PSF -BTA   TA85 模块 硬件串口0    9600
#define PSF_MODE_BTA_TA85						4
// 5: PSF -BRA   BG85 模块 模拟串口1    9600
#define PSF_MODE_BRA_BG85						5
// 6: PSF -B67   01P76 模块模拟串口1    4800
#define PSF_MODE_B67_1P76						6
// 7: PSF -BRB   DB85 模块 模拟串口1    19200
#define PSF_MODE_BRB_DB85						7



// 当前选用模块Currently selected module
#define CURR_SELECTED_MODULE					PSF_MODE_B01_0185	  		


// 启动 UI bmp 显示
#define	UI_BMP_DATA_SAVE
// 填充数据,未注释 使用配置地址 ， 注释 使用程序分配地址
//#define   FIX_UI_ADDR 


//#undef NOTRACE 
//#define NOTRACE 

// 调试信息输出风格
#define DYN_TRACES 		DYN_TRACE_FILE_NOFUNC_LINE


extern UCHAR8	debug_usb_tx[256];
extern UCHAR8	debug_usb_len;

#if defined(NOTRACE)

// 发布模式
// 关闭调试 不输出调试信息
#define TRACE(str,...)        			{ 	}
#define TRACE_DEBUG(str,...)       	{	}
#define TRACE_WARNING(str,...)      	{ 	}               
#define TRACE_ERROR(str,...)       	{ 	}

#define TRACE_WP(...)    { }


#else

// 调试模式
// 按需求输出调试数据

#if ( DYN_TRACES ==  DYN_TRACE_FILE_FUNC_LINE )
#define TRACE(str,...)  				{	printf("%s::%s::%d:\t"str"\r\n",  __FILE__ , __FUNCTION__, __LINE__, ##__VA_ARGS__);		}
#define TRACE_DEBUG(str,...)     	{	printf("-D-%s::%s::%d:\t"str"\r\n",  __FILE__ , __FUNCTION__, __LINE__, ##__VA_ARGS__);	}
#define TRACE_WARNING(str,...)   	{	printf("-W-%s::%s::%d:\t"str"\r\n",  __FILE__ , __FUNCTION__, __LINE__, ##__VA_ARGS__);	}              
#elif ( DYN_TRACES ==  DYN_TRACE_NOFILE_FUNC_LINE )
#define TRACE(str,...)  				{	printf("%s::%d:\t"str"\r\n" , __FUNCTION__, __LINE__, ##__VA_ARGS__);		}
#define TRACE_DEBUG(str,...)     	{	printf("-D-%s::%d:\t"str"\r\n",   __FUNCTION__, __LINE__, ##__VA_ARGS__);	}
#define TRACE_WARNING(str,...)   	{	printf("-W-%s::%d:\t"str"\r\n",   __FUNCTION__, __LINE__, ##__VA_ARGS__);	}  
#elif ( DYN_TRACES ==  DYN_TRACE_FILE_NOFUNC_LINE )
#define TRACE(str,...)  				{	printf("%s::%d:\t"str"\r\n",  __FILE__, __LINE__, ##__VA_ARGS__);		}
#define TRACE_DEBUG(str,...)     	{	printf("-D-%s::%d:\t"str"\r\n",  __FILE__ ,  __LINE__, ##__VA_ARGS__);	}
#define TRACE_WARNING(str,...)   	{	printf("-W-%s::%d:\t"str"\r\n",  __FILE__ ,  __LINE__, ##__VA_ARGS__);	}  
#elif ( DYN_TRACES ==  DYN_TRACE_ONLY_WARNING )
#define TRACE(str,...)  				{	}
#define TRACE_DEBUG(str,...)     	{	}
#define TRACE_WARNING(str,...)   	{	printf("-W-%s::%s::%d:\t"str"\r\n",  __FILE__ , __FUNCTION__, __LINE__, ##__VA_ARGS__);	}     
#endif

// 错误信息，只要是非发布版本必须以以下方式打印
#define TRACE_ERROR(str,...)      	{	printf("-E-%s::%d:\t"str"\r\n",  __FILE__ , __LINE__, ##__VA_ARGS__);		}
#define TRACE_WP(...)    			{ 	printf(__VA_ARGS__); 	}

#endif

#define TRACE_INFO	TRACE


#endif //#ifndef TRACE_H

