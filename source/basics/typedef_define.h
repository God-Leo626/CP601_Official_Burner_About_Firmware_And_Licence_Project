/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	重定义 typedef data
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef  _TYPEDEF_DEFINE_H_
#define   _TYPEDEF_DEFINE_H_



// 宏定义类型
typedef unsigned char					UCHAR8;
typedef char							CHAR8;
typedef unsigned short					UINT16;
typedef short							INT16;
typedef unsigned int					UINT32;
typedef int							INT32;
typedef unsigned long long				UINT64;
typedef long long						INT64;
typedef signed int						BOOL;
typedef float							FLOAT32;

typedef unsigned int 					size_t;



//  定义宏NULL
#define NULL							0
#define b_TRUE						(-1)
#define b_FALSE						(0)


// 成功失败定义
#define RETURN_SUCCESS				0
#define RETURN_ERROR				1

// 字符串转换 UCHAR8 转换成其他
#define U8TU16( A ,  B  )				( ( (UINT16)(A)<<8 ) | (UINT16)(B))
#define U8TU16LTH( A ,  B  )			( ( (UINT16)(B)<<8 ) | (UINT16)(A))
#define U8TI16( A ,  B  )				( ( (INT16)(A)<<8 ) | (INT16)(B))
#define U8TU32( A,  B  , C , D )			(  ( (UINT32)(A)<<24 ) | ( (UINT32)(B)<<16 ) | ( (UINT32)(C)<<8 ) | ( (UINT32)(D) ) )
#define U8TU32LTH( A,  B  , C , D )		(  ( (UINT32)(D)<<24 ) | ( (UINT32)(C)<<16 ) | ( (UINT32)(B)<<8 ) | ( (UINT32)(A) ) )


// 字符串转换 U32 TO UCHAR8 
#define 	U32_TO_U8_1ST(A)       		(UCHAR8)((A)& 0xFF)            
#define 	U32_TO_U8_2ST(A)       		(UCHAR8)(((A)& 0xFF00) >> 8)  
#define 	U32_TO_U8_3ST(A)       		(UCHAR8)(((A)& 0xFF0000) >> 16)  
#define 	U32_TO_U8_4ST(A)       		(UCHAR8)(((A)& 0xFF000000) >> 24)



// 消除未使用的参数 产生的警告信息
#define WARN_NOUSER(X)  			( (void)(X) )



// 程序iap bootload running func 函数定义
typedef void (*P_APP_RUNNING_FUNC_HANLE)( void);
typedef P_APP_RUNNING_FUNC_HANLE 	LP_APP_RUNNING_FUNC_HANLE;

// 协议包处理函数定义
typedef void (*P_PROTOCOL_RUNNING_FUNC_HANLE)( UCHAR8 * buff,UINT32 msg_len);
typedef P_PROTOCOL_RUNNING_FUNC_HANLE 	LP_PROTOCOL_RUNNING_FUNC_HANLE;


// 常用函数
extern int sprintf( char *buffer, const char *format, ... );
extern double sqrt(double);
extern size_t strlen ( const char * str );
extern void *memcpy(void * dest, const void * src, size_t);
extern void *memset(void *s, int ch, unsigned n);		
extern void *malloc(unsigned int num_bytes);
extern void free(void *ptr);



#endif   



