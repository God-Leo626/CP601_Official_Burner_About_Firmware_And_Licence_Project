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

#ifndef __INIT_H__
#define __INIT_H__



// SOFTWARE_VER , R : �����汾 D: ���԰汾
#define	SOFTWARE_VER					"CP601_LICENSE_V1.1" 
//ϵͳ����״̬


//当测试使用  主要是因为这个片子时OTP的 正式生产的时候 该值必须为0
#define	DEBUG_TEST     0


#define SYSTEM_FLAG_100MS_EVENT			(1<<0)		// ��ʱ��1���뵽ʱ�¼�
#define SYSTEM_FLAG_1S_EVENT			(1<<1)		// ��ʱ��1�뵽ʱ�¼�

#define SYSTEM_FLAG_MEASURE_EVENT		(1<<10)		// ��ʱ���ɼ���ʱ�¼�
#define SYSTEM_FLAG_AT_UPLOAD_EVENT		(1<<11)		// AT �����ϱ�

#define SYSTEM_FLAG_USB_WAIT_RX			(1<<17)		// USB�ȴ���������
#define SYSTEM_FLAG_USB_PKT_UNSEND		(1<<18)		// USB���ݵȴ����ͱ�־,����ǰ��λ��������ɺ�����?
#define SYSTEM_FLAG_USB_ONCE_RX			(1<<19)		// һ�����ݰ��жϺ�������ȡ����
#define SYSTEM_FLAG_USB_RX_END			(1<<20)		// ��USB���߽��յ�һ������֡

#define SYSTEM_FLAG_MCU_UPDATE			(1<<21)		// MCU������
#define SYSTEM_FLAG_MCU_RELOAD			(1<<22)		// MCU����������ɣ���������?

#define SYSTEM_FLAG_UART_MSG			(1<<25)		// UART MSG

#define SYSTEM_FLAG_MSG_CRC_EVENT		(1<<27)		// ��������У��
#define SYSTEM_FLAG_MSG_SEND_EVENT		(1<<28)		// �������ݷ���

#define SYSTEM_FLAG_SOFT_RESET			(1<<30)		// ִ��������λ



#define RETURN_SUCCESS 		0
#define RETURN_ERROR		1




#define KEYDOWN  							1
#define KEYUP   							2
#define KEYLONGDOWN   						4
#define KEYUNKNOW   						0

#define KEYDOWNMINTIME 						30
#define KEYDOWNLONGTIME 					2800

// �������ṹ��
typedef struct _KEY_SET_MARK_ST_
{
	UINT16  	key_down_time;
	UCHAR8 		key_mask;
	UCHAR8 		en;	
}SYS_KEY_MARK;

// AT ָ��״̬��־
typedef struct  _DEV_WORK_STATE_
{
	UCHAR8 in_factory_mode;				// �豸����ģʽ0 δ���빤��ģʽ��1 �Ѿ����빤��ģʽ
	UCHAR8 in_check_mode;

	// ��ȡ��ʼ������
	UCHAR8 get_fw_ver;					// 0 δ��ȡver  1 ��ȡ�ɹ�
	UCHAR8 get_license_id;				// 0 δ��ȡLicense�豸Ψһ��ʶ�� 1 ��ȡ�ɹ�
	UCHAR8 license_id_state;				// license �����Ƿ���Ч0 ��Ч  1 ��Ч 2  ������ 3 ��������
	UCHAR8 write_license_sign;				// дlicense ����
	UCHAR8 delete_license;				// ɾ��license ����


	UCHAR8 pow_check_license_sign;	
	UCHAR8 check_license;	
	UCHAR8 read_license[20];
	UCHAR8 chip_id[20];	
	UCHAR8 write_license[20];
 

}DEV_WORK_STATE;


// оƬ��¼״̬
typedef struct  _CHIP_BURN_STATE_
{
	// оƬ����ģʽ
	// 0 δ��ʼ�� 1  bootload ģʽ 2 ������¼ģʽ
	UCHAR8 burn_state;				
	UCHAR8 bootload_res1;
	UCHAR8 bootload_res2;
	
	// SEG BOOTLOAD 
	// ״̬λ
	// оƬ�Ƿ�ͬ��
	UCHAR8 bootload_sync;
	
	// ��ȡоƬinfo 
	UCHAR8 get_chip_info;
	// �Ƿ�����BootLoader header
	UCHAR8 set_bootload_header;
	// �Ƿ�����segment header
	UCHAR8 set_segment_header;
	// �Ƿ�������?
	UCHAR8 write_segment_data;
	
	// �Ƿ������¼У��?
	UCHAR8 check_chip_image;
	// �Ƿ�����image
	UCHAR8 run_image;
	// SEG BOOTLOAD �ļ���ǰ���ݰ�����
	UCHAR8 bootload_curr_pack_count;
	// SEG BOOTLOAD �ļ������ݰ�����
	UCHAR8 bootload_max_pack_count;
	
	// SEG BOOTLOAD �ļ��ܳ���
	UINT32 bootload_file_len;

	 // оƬchip id
	UINT32 chip_id_h7_4;
	UINT32 chip_id_l3_0;


	// EFLASH PROG
	// оƬ�Ƿ�ͬ��
	UCHAR8 eflash_sync;
	// ����FLASH �Ƿ����?
	UCHAR8 erase_eflash;
	// �Ƿ����EFLASH ��¼
	UCHAR8 prog_eflash_data;
	// �Ƿ����EFLASH У��
	UCHAR8 prog_eflash_check;
	// �Ƿ����SHA256 У��
	UCHAR8 prog_sha256_check;
	
	// eflash_prog �ļ���ǰ���ݰ�����
	UCHAR8 eflash_curr_pack_count;
	// eflash_prog �ļ������ݰ�����
	UCHAR8 eflash_max_pack_count;
	// eflash_prog ѹ���ļ��ܳ���
	UINT32 eflash_compress_file_len;
	// eflash_prog ʵ���ļ��ܳ���
	UINT32 eflash_actual_file_len;


	// ��ʼʱ��
	// ����ʱ��
	UINT32 start_bootload_time;
	// eflash
	UINT32 start_eflash_time;
	UINT32 end_eflash_erase;
	UINT32 end_eflash_prog;
	UINT32 end_eflash_check;
	UINT32 end_eflash_time;

	UINT32 end_at_cmd_time;

	UCHAR8  burn_start_sign;
	UCHAR8	burn_ok;
	UCHAR8	burn_error;


		
}CHIP_BURN_STATE;



// ����INFO ������¼
typedef struct _RECORD_DATA_INFO_BOOT_ST_
{
	// ��ǰʹ����������
	UINT32	record_now_used;    		//记录现在使用的数量
	UINT32	record_already_used_count;  //记录已经使用的数量
	UINT32	record_total_count;			//记录总量
}RECORD_DATA_INFO_BOOT;


// ������������
typedef struct _UPGRADE_IAP_PKT_ST_ 
{
	UCHAR8 upgrade_start;
	UCHAR8 read_start;
	UCHAR8 upgrade_flash_erase;
	UCHAR8 res;
	
	UINT16 upgrade_pkt_count;				// �����ļ�������
	UINT16 upgrade_pkt_index;				// ��ǰ�����ļ�������
	
	UINT32 upgrade_file_len;					// �����ļ�����
	UINT32 read_upgrade_file_len;				// �����ļ�����
	UINT32 upgrade_check_sum;				// �����ļ�����У��
	UINT32 actual_file_len;					// ʵ���ļ�����

	UCHAR8 data_burn_flag;					// ����д���־�? 0x50  ��Ҫд�룬0xA0 ����д��
	UCHAR8 soft_uart_flag;					// ����ѡ��0x51 8285 uart0 stm32 uart1 
											// 0xA1 8285 uart1 stm32 uart2
											
	UCHAR8 file_des_sha256[64];				// �ļ�������Ϣ
	UCHAR8 file_des_info[64];					// �ļ�������Ϣ


}UPGRADE_IAP_PKT;
//  ��ʼ����ram �ռ�
//  ϵͳ����ʱ��ram
typedef struct  _SYSTEM_RUN_RAM_ST_
{
	// UNIX ʱ���?
	UINT32 rtc_time_unix;
	UINT32 device_id;



	// ��¼���? 

	// ����״̬�����������豸����״̬������00���������У�
	// 01���̼����ȴ���02���̼�У�����?04���̼�FLASHӲ������; 
	// 10�����ݳ��ȴ���20������У�����?40������FLASHӲ������; 80������ʹ�����?; 
	// 0xFF��δ֪��������������
	UCHAR8 burn_state; 	
	UCHAR8 uart_burn_data;						// 1 ��Ҫ��¼���� 0 ������¼����
	UCHAR8 used_soft_uart;						// 1 ģ�⴮�� 0  ��׼����
	UCHAR8 res111;

	// �Ƿ�ʼ��¼
	UCHAR8 en_burn_bl_chip;
	// ��¼�쳣����
	UCHAR8 burn_bl_fail_tick;
	// AT ָ���쳣����
	UCHAR8 at_bl_chip_fail_tick;
	
	// ����ģʽ�л� 1 ��¼ģʽ  2 AT ָ��ģʽ
	UCHAR8 wait_chip_work_mode;

	// ��ʱʱ��
	UINT32 burn_time_out_tick;

	// eflash_prog ѹ���ļ�У��ֵ
	UINT32 bl_eflash_check_sum;
	// eflash_prog ѹ���ļ��ܳ���
	UINT32 bl_eflash_compress_file_len;
	// eflash_prog ʵ���ļ��ܳ���
	UINT32 bl_eflash_actual_file_len;
	// �ļ�sha256
	UCHAR8 bl_eflash_sha256[64];
	
	// �豸ϵͳ״̬
	DEV_WORK_STATE dev_work_state;

	// �豸ϵͳ״̬
	CHIP_BURN_STATE chip_burn_state;

	// ����ESP �ļ�����
	UPGRADE_IAP_PKT burn_iap;

	// ���������ļ�����
	UPGRADE_IAP_PKT data_iap;

	// �ɹ�����
	UINT32 success_burn_num;
	// ʧ�ܼ���
	UINT32 fail_burn_num;
	
	// ��¼���? 


	// DATA ������
	RECORD_DATA_INFO_BOOT record_data_info;


	// �����¼��ṹ��
	SYS_KEY_MARK sys_key;

		
}SYSTEM_RUN_RAM;




#define	MCU_INFO_CHECH_START				0X35e789f7
#define	MCU_INFO_CHECH_END				0Xcb8a59fc


// burn �����ļ��ṹ��
typedef struct  _BURNFILE_FLASH_BURN_INFO_LOAD_ST_
{

	UINT32 check_start;
	
	UINT32 upgrade_file_len;				// �ļ�����
	UINT32 upgrade_check_sum;				// У��ֵ
	UINT32 actual_file_len;					// ʵ���ļ�����	
	UCHAR8 data_burn_flag;					// ����д���־�? 0x50  ��Ҫд�룬0xA0 ����д��
	UCHAR8 soft_uart_flag;					// ����ѡ��0x51 8285 uart0 stm32 uart1 0xA1 8285 uart1 stm32 uart2
	UCHAR8 res1;
	UCHAR8 res2;
	UCHAR8 file_des_sha256[64];				// �ļ�������Ϣ
	UCHAR8 file_des_info[64];					// �ļ�������Ϣ
	
	
	UINT32 check_end;
	
}BURNFILE_FLASH_BURN_INFO_LOAD;


// �����ļ��ṹ��
typedef struct  _DATAFILE_FLASH_BURN_INFO_LOAD_ST_
{

	UINT32	check_start;
	
	UINT32	upgrade_file_len;				// �ļ�����
	UINT32	upgrade_check_sum;				// У��ֵ

	UCHAR8  file_des_info[64];					// �ļ�������Ϣ

	UINT32    check_end;
	
}DATAFILE_FLASH_BURN_INFO_LOAD;


// �����ļ��ṹ�� 96 B
typedef struct  _DEVICE_BURN_DATA_INFO_ST_
{
	
	UCHAR8 chip_id[16];							// �豸��chip id

	UINT32 unix_time;							// unix ʱ���?
	
	UCHAR8 used_enable;							// �Ƿ�ʹ��	 
	UCHAR8 device_id[5];							// �豸���к�

	UCHAR8 res_u8_1;
	UCHAR8 res_u8_2;							// ģ�����Ƴ���
	UCHAR8 device_mode[32];						// ģ������
	
	UCHAR8 factory_apikey[16];					// api key
	UCHAR8 sta_mac[6];							// sta ģʽ�µ�mac
	UCHAR8 sap_mac[6];							// AP ģʽ�µ�mac

	UINT32 license_uiid;							// license uiid 

	UINT32 res_u32_1;							// ����

}DEVICE_BURN_DATA_INFO;

// �����ļ��ṹ�� 96 B
typedef struct  _PAGE_DATA_BURN_INFO_ST_
{

	DEVICE_BURN_DATA_INFO	burn_data_info[42];	// д���豸��������	
	UCHAR8	buf[64];

}PAGE_DATA_BURN_INFO;



extern BURNFILE_FLASH_BURN_INFO_LOAD	  burn_load_info;
extern DATAFILE_FLASH_BURN_INFO_LOAD	  data_load_info;
extern PAGE_DATA_BURN_INFO  g_page_data_burn;
extern SYSTEM_RUN_RAM	system_run_ram;
extern volatile UINT32 sys_work_info;



// burn info
UCHAR8  init_extern_burn_write_flash_data(void);
void init_extern_burn_read_flash_data(void);

UCHAR8  init_extern_data_write_flash_data(void);
void init_extern_data_read_flash_data(void);

// ��ʼ��ϵͳ�豸
void init_extern_system_init(void);
void init_extern_system_reset(void);


#endif


