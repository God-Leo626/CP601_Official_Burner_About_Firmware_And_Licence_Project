/**********************************************************************************
*Copyright (c) 2016, Jimtch.ltd
*All rights reserved.
*
* 文件名称：	usb
* 内容摘要：	USB 收发数据相关函数及结构
* 文件标识：	无
* 其它说明：	

* 当前版本：	V1.0
*
*修改日期        	版本号              	修改人         		修改内容
* -----------------------------------------------------------------
* 20160316               V1.0                         Alex                       创建
************************************************************************************/

#include "Header.h"



#define 	MIN(a, b)	((a < b) ? a : b)




//extern volatile UINT32 sys_work_info;


UCHAR8 USBState = 0;

UCHAR8 usbBuffer[DATABUFFERSIZE+DATABUFFERSIZE];

//UINT16 usb_remain_len;
//UINT16 usb_remain_start;

volatile UINT16 usb_rx_len;
volatile UCHAR8 usb_rx_end=1;		// USB接收到数据标志
volatile UCHAR8 usb_tx_end=1;		// USB数据已发送标志

//UCHAR8 port_open=0;


/*************************************************************
Name:    usb_extern_start_connect_init       
Description: USB 启动链接
Input:void          
Output:void
Return:void         
**************************************************************/
void usb_extern_start_connect_init(void)
{
	
	UsbDisConnect();
	
	InitUsb(); 
	// 启动USB 枚举
	UsbConnect(); 
	
}


/*************************************************************
Name:    USBChgStatus       
Description: USB状态转换；
Input:void          
Output:void
Return:void         
**************************************************************/
void usb_charge_state_rx_tx_handle(void)
{
	if ( 0==IsUsbConfigured() )
	{
		sys_work_info |= SYSTEM_FLAG_USB_RX_END;
		usb_rx_end = 0;
		sys_work_info &= (~SYSTEM_FLAG_USB_PKT_UNSEND);
		usb_tx_end = 0;
		
		return;
	}

	if ( usb_rx_end==1 )
	{
		sys_work_info |= SYSTEM_FLAG_USB_RX_END;
		usb_rx_end = 0;
	}

	if ( usb_tx_end==1 )
	{
		sys_work_info &= (~SYSTEM_FLAG_USB_PKT_UNSEND);
		usb_tx_end = 0;
	}

	if ( 1 == IsUsbConfigured() )
	{
		// 有USB数据包未发出  
		if ( SYSTEM_FLAG_USB_PKT_UNSEND != (sys_work_info & SYSTEM_FLAG_USB_PKT_UNSEND) )
		{
			// 数据发出后才处理新的数据
			if ( 0!=(sys_work_info & SYSTEM_FLAG_USB_RX_END) )
			{
				UsbGetReceivedData();
			}
		}
		// 接收完成，使能新的数据接收
		if ( 0 == (sys_work_info & SYSTEM_FLAG_USB_WAIT_RX) )
		{
			UsbStartReceive();
		} 
	}
	
}



//------------------------------------------------------------------------------
/// Callback invoked when data has been received on the USB.
//------------------------------------------------------------------------------
void UsbDataReceived(unsigned int unused,
                            unsigned char status,
                            unsigned int received,
                            unsigned int remaining)
{
	if (status == USBD_STATUS_SUCCESS)
	{		
		usb_rx_len = MIN(received, DATABUFFERSIZE);
	}
	else
	{
		usb_rx_len = 0;
	}

	usb_rx_end = 1;
	
}


void UsbGetReceivedData()
{
	UINT16	i;
	
	if ( usb_rx_len >0 )
	{
		for(i=0;i<usb_rx_len;i++)
		{
			usb_extern_get_debug_msg_pkt(usbBuffer[i]);
		}
	}

	// 清除等待接收数据标志
	sys_work_info &= (~SYSTEM_FLAG_USB_WAIT_RX);

	// 清除标志，重新使能接收
	sys_work_info &= (~SYSTEM_FLAG_USB_RX_END);
	
}

void UsbStartReceive()
{
	sys_work_info |= SYSTEM_FLAG_USB_WAIT_RX;
	
	//使能接收新的数据
	if ( USBD_STATUS_SUCCESS != CDCDSerialDriver_Read(usbBuffer, DATABUFFERSIZE, (TransferCallback)UsbDataReceived, 0) )
	{
		sys_work_info &= (~SYSTEM_FLAG_USB_WAIT_RX);
	}
	
}


/*************************************************************
Name:UsbTransFinished       
Description:USB数据发送完成回调函数
Input:
	p_argument: 送入的参数指针
	status: 状态
	transferred: 发送的数据长度
	remaining: 仍未发送的数据长度
Output:void         
Return:void         
**************************************************************/
void UsbTransFinished(unsigned int p_argument,
                            unsigned char status,
                            unsigned int transferred,
                            unsigned int remaining)
{
	usb_tx_end = 1;
	//TRACE_INFO_WP( "USBD Trans End" );
	if ( USBD_STATUS_SUCCESS == status )
	{
		//TRACE_INFO_WP("-OK")
	}
	else
	{
		//TRACE_INFO_WP("-Fail:%d", status );
	}
}



/*************************************************************
Name:USBStartTrans          
Description:开始发送
Input:void            
Output:void         
Return:void         
**************************************************************/
UCHAR8 usb_extern_txrx_send_buf(UCHAR8 *p_buf,UINT16 len)
{

	if ( 0==IsUsbConfigured() )
	{
		usb_tx_end = 1;
		return 0;
	}

	
	if (USBD_STATUS_SUCCESS == CDCDSerialDriver_Write(p_buf, len , (TransferCallback)UsbTransFinished, 0) )
	{
		//send_pack++;
		// 开始发送
		//TRACE_INFO_WP(".");
		return 1;
	}
	else
	{
		// 发送失败
		//sys_work_info &= (~SYSTEM_FLAG_USB_PKT_UNSEND);
		usb_tx_end = 1;
		return 0;
		//TRACE_INFO_WP("Fail.");
	}

	
}


