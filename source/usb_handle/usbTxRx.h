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

#ifndef __USBTXRX_H__
#define __USBTXRX_H__

#define DATABUFFERSIZE			64


#define SYS_TMP_BUFF_SIZE		(1056+512)




extern volatile UCHAR8 usb_rx_end;
extern volatile UCHAR8 usb_tx_end;


void usb_extern_start_connect_init(void);
void usb_charge_state_rx_tx_handle(void);

void USBStartTrans(void);

UCHAR8 usb_extern_txrx_send_buf(UCHAR8 *p_buf,UINT16 len);

void UsbSendMsgPkt( UINT32 msg_length, UCHAR8 * p_msg_dat  );

UCHAR8 SaveUsbMsgData(UCHAR8 * p_rx_dat, UINT16 data_len);

void UsbDataReceived(unsigned int unused,
                            unsigned char status,
                            unsigned int received,
                            unsigned int remaining);

void UsbTransFinished(unsigned int p_argument,
                            unsigned char status,
                            unsigned int transferred,
                            unsigned int remaining);

void TestUsbWr(void);

void UsbGetReceivedData(void);
void USBRxHandle(void);
void UsbStartReceive(void);

#endif

