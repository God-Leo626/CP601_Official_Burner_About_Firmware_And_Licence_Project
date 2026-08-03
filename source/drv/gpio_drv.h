/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	gpio
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef __GPIO_DRV_H__
#define __GPIO_DRV_H__





/****************************A�˿ڵ�����**********************************/
#define PINS_SYS_INDICATOR_LED						{ GPIO_Pin_1, GPIO_Speed_10MHz, GPIO_Mode_Out_PP}
#define PINS_EXTERNAL_AT_UART2_TXD					{ GPIO_Pin_2, GPIO_Speed_50MHz, GPIO_Mode_AF_PP}
#define PINS_EXTERNAL_AT_UART2_RXD					{ GPIO_Pin_3, GPIO_Speed_50MHz, GPIO_Mode_IN_FLOATING}

#define PINS_PROGRAM_FLASH_SPI1_NSS					{ GPIO_Pin_4, GPIO_Speed_50MHz, GPIO_Mode_Out_PP }	
#define PINS_PROGRAM_FLASH_SPI1_SCLK				{ GPIO_Pin_5, GPIO_Speed_50MHz, GPIO_Mode_AF_PP }
#define PINS_PROGRAM_FLASH_SPI1_MISO				{ GPIO_Pin_6, GPIO_Speed_50MHz, GPIO_Mode_IPU }
#define PINS_PROGRAM_FLASH_SPI1_MOSI				{ GPIO_Pin_7, GPIO_Speed_50MHz, GPIO_Mode_AF_PP }	


#define PINS_BURN_AND_AT_UART1_TXD					{ GPIO_Pin_9, GPIO_Speed_50MHz, GPIO_Mode_AF_PP}
#define PINS_BURN_AND_AT_UART1_RXD					{ GPIO_Pin_10, GPIO_Speed_50MHz, GPIO_Mode_IN_FLOATING}

#define PINS_TRANSMISSION_USB_DM					{ GPIO_Pin_11, GPIO_Speed_50MHz, GPIO_Mode_AF_OD}
#define PINS_TRANSMISSION_USB_DP					{ GPIO_Pin_12, GPIO_Speed_50MHz, GPIO_Mode_Out_PP}


#define GPIO_CFG_A		\
			PINS_SYS_INDICATOR_LED,\
			PINS_EXTERNAL_AT_UART2_TXD,\
			PINS_EXTERNAL_AT_UART2_RXD,\
			PINS_PROGRAM_FLASH_SPI1_NSS,\
			PINS_PROGRAM_FLASH_SPI1_SCLK,\
			PINS_PROGRAM_FLASH_SPI1_MISO,\
			PINS_PROGRAM_FLASH_SPI1_MOSI,\
			PINS_BURN_AND_AT_UART1_TXD,\
			PINS_BURN_AND_AT_UART1_RXD,\
			PINS_TRANSMISSION_USB_DM,\
			PINS_TRANSMISSION_USB_DP,\

		
			


/****************************B�˿ڵ�����**********************************/
#define PINS_EXTERNAL_BURN_BL_BOOT_CHOOSE		{ GPIO_Pin_0, GPIO_Speed_50MHz, GPIO_Mode_IN_FLOATING }
#define PINS_EXTERNAL_BURN_BL_CHIP_EN			{ GPIO_Pin_1, GPIO_Speed_50MHz, GPIO_Mode_IN_FLOATING }


#define PINS_SYS_EXTERNAL_UART3_TXD				{ GPIO_Pin_10, GPIO_Speed_50MHz, GPIO_Mode_Out_PP }
#define PINS_SYS_EXTERNAL_UART3_RXD				{ GPIO_Pin_11, GPIO_Speed_50MHz, GPIO_Mode_Out_PP }

                                                
#define PINS_LISCENSE_DATA_FLASH_SPI2_CS1		{ GPIO_Pin_12, GPIO_Speed_50MHz, GPIO_Mode_Out_PP }	
#define PINS_LISCENSE_DATA_FLASH_SPI2_SCLK		{ GPIO_Pin_13, GPIO_Speed_50MHz, GPIO_Mode_AF_PP }
#define PINS_LISCENSE_DATA_FLASH_SPI2_MISO		{ GPIO_Pin_14, GPIO_Speed_50MHz, GPIO_Mode_AF_PP }
#define PINS_LISCENSE_DATA_FLASH_SPI2_MOSI		{ GPIO_Pin_15, GPIO_Speed_50MHz, GPIO_Mode_AF_PP }


#define GPIO_CFG_B  \
			PINS_EXTERNAL_BURN_BL_BOOT_CHOOSE,\
			PINS_EXTERNAL_BURN_BL_CHIP_EN,\
			PINS_SYS_EXTERNAL_UART3_TXD,\
			PINS_SYS_EXTERNAL_UART3_RXD,\
			PINS_LISCENSE_DATA_FLASH_SPI2_CS1,\
			PINS_LISCENSE_DATA_FLASH_SPI2_SCLK,\
			PINS_LISCENSE_DATA_FLASH_SPI2_MISO,\
			PINS_LISCENSE_DATA_FLASH_SPI2_MOSI,\
			
			
			

			
/**************************** C �˿ڵ�����**********************************/

#define PINS_BURN_INDICATOR_LED_ON				{ GPIO_Pin_0, GPIO_Speed_10MHz, GPIO_Mode_Out_PP}
#define PINS_BURN_INDICATOR_LED_OK				{ GPIO_Pin_1, GPIO_Speed_10MHz, GPIO_Mode_Out_PP}
#define PINS_BURN_INDICATOR_LED_NG				{ GPIO_Pin_2, GPIO_Speed_10MHz, GPIO_Mode_Out_PP}
#define PINS_BURN_INDICATOR_KEY_START			{ GPIO_Pin_3, GPIO_Speed_10MHz, GPIO_Mode_IPU}


#define PINS_LISCENSE_DATA_FLASH_SPI2_CS2		{ GPIO_Pin_6, GPIO_Speed_50MHz, GPIO_Mode_Out_PP}


#define PINS_TRANSMISSION_USB_SPEED				{ GPIO_Pin_7, GPIO_Speed_50MHz, GPIO_Mode_AF_OD}
#define PINS_TRANSMISSION_USB_SPEED_H			{ GPIO_Pin_7, GPIO_Speed_50MHz, GPIO_Mode_Out_PP}


#define PINS_SYS_DEBUG_UART4_TXD				{ GPIO_Pin_10, GPIO_Speed_50MHz, GPIO_Mode_AF_PP}
#define PINS_SYS_DEBUG_UART4_RXD				{ GPIO_Pin_11, GPIO_Speed_50MHz, GPIO_Mode_IN_FLOATING}



#define GPIO_CFG_C  \
			PINS_BURN_INDICATOR_LED_ON,\
			PINS_BURN_INDICATOR_LED_OK,\
			PINS_BURN_INDICATOR_LED_NG,\
			PINS_BURN_INDICATOR_KEY_START,\
			PINS_LISCENSE_DATA_FLASH_SPI2_CS2,\
			PINS_TRANSMISSION_USB_SPEED_H,\
			PINS_SYS_DEBUG_UART4_TXD,\
			PINS_SYS_DEBUG_UART4_RXD,\

			


/****************************D�˿ڵ�����**********************************/

#define PINS_EXTERNAL_BURN_POWER_CTR_CHIP		{ GPIO_Pin_2, GPIO_Speed_50MHz, GPIO_Mode_IN_FLOATING}


#define GPIO_CFG_D  	\
			PINS_EXTERNAL_BURN_POWER_CTR_CHIP,\



	
#define EXTERNAL_SYS_LEN						GPIOA,GPIO_Pin_1

// �������ذ���
#define EXTERNAL_BURN_KEY_START					GPIOC,GPIO_Pin_3	
#define MACHINE_OK_PIN							GPIOB,GPIO_Pin_0	
#define MACHINE_NG_PIN							GPIOB,GPIO_Pin_1	
#define MACHINE_ON_PIN							GPIOD,GPIO_Pin_2	



// �ⲿ��¼���綨��  �ǵð�J6���߶̽ӹ�ȥ			
#define EXTERNAL_POWER_CTL_PIN					GPIOB,GPIO_Pin_10  
#define EXTERNAL_POWER_ON						GPIO_SetBits( EXTERNAL_POWER_CTL_PIN )	
#define EXTERNAL_POWER_OFF						GPIO_ResetBits( EXTERNAL_POWER_CTL_PIN )


//控制开始的信号
#define MACHINE_START_PIN						GPIOB,GPIO_Pin_11	
#define MACHINE_CONTROL_START_H					GPIO_SetBits( MACHINE_START_PIN )	
#define MACHINE_CONTROL_START_L					GPIO_ResetBits( MACHINE_START_PIN )




// ��¼���չʾ���� �͵�ƽ��Ч
#define EXTERNAL_LED_ON_PIN						GPIOC,GPIO_Pin_0	
#define EXTERNAL_LED_ON_H						GPIO_ResetBits( EXTERNAL_LED_ON_PIN )	
#define EXTERNAL_LED_ON_L						GPIO_SetBits( EXTERNAL_LED_ON_PIN )
// ��¼���չʾ���� �͵�ƽ��Ч
#define EXTERNAL_LED_OK_PIN						GPIOC,GPIO_Pin_1
#define EXTERNAL_LED_OK_H						GPIO_ResetBits( EXTERNAL_LED_OK_PIN )	
#define EXTERNAL_LED_OK_L						GPIO_SetBits( EXTERNAL_LED_OK_PIN )
// ��¼���չʾ���� �͵�ƽ��Ч
#define EXTERNAL_LED_NG_PIN						GPIOC,GPIO_Pin_2	
#define EXTERNAL_LED_NG_H						GPIO_ResetBits( EXTERNAL_LED_NG_PIN )	
#define EXTERNAL_LED_NG_L						GPIO_SetBits( EXTERNAL_LED_NG_PIN )




//初始化
#define LED_BURN_INIT   \
		EXTERNAL_LED_ON_L;\
		EXTERNAL_LED_OK_L;\
		EXTERNAL_LED_NG_L

//正在烧录中
#define LED_BURN_ON	\
		EXTERNAL_LED_ON_H;\
		EXTERNAL_LED_OK_L;\
		EXTERNAL_LED_NG_L
//烧录完成
#define LED_BURN_OK \
		EXTERNAL_LED_ON_L;\
		EXTERNAL_LED_OK_H;\
		EXTERNAL_LED_NG_L
//烧录失败
#define LED_BURN_NG \
		EXTERNAL_LED_ON_L;\
		EXTERNAL_LED_OK_L;\
		EXTERNAL_LED_NG_H

		

// External support function describe
void gpio_extern_system_driver_init(void);
void gpio_extern_led_system_flash(void);

void gpio_extern_key_short_down_handle(void);
void gpio_extern_key_mark_handle(void);


#endif


