/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2023-10-16 14:06:25
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-03-22 10:56:49
 * @FilePath: \project\source\at_cmd\at_cmd_handle.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	at handle
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#include "Header.h"



// ATָ������ṹ��
AT_CMD_ANALYSIS g_at_analysis;
static volatile unsigned int now_license_used_index = 0;
/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    ����
**************************************************************************************************/
void at_cmd_extern_tx_string( UCHAR8 * p_str )
{
	uart_extern_burn_and_at_uart_tx_buf( p_str, strlen( (CHAR8 *)p_str ) );
}

/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    ����
**************************************************************************************************/
void at_cmd_extern_tx_cmd( UCHAR8 * p_tx_buf, UINT16 len )
{
	uart_extern_burn_and_at_uart_tx_buf( p_tx_buf, len );
}

/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    ����
**************************************************************************************************/
void at_cmd_extern_reset_dev_state( void )
{
	memset((void *)(&system_run_ram.dev_work_state), 0 , sizeof(DEV_WORK_STATE) );
}

/************************************************************************************************
* ���������� 	at ָ���������
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
// 返回0 的情况下 会退出缓存区数据的判断 所以返回0只有的得到想要的结果后才能返回
// 返回1 的情况下 会继续缓存区数据的判断 
UCHAR8 at_cmd_extern_analysis_special_cmd_find( void )
{
	UCHAR8 *p_fwver= NULL; 
	UCHAR8 *p_find_chip_id = NULL;
	UCHAR8 *p_chip_id   = NULL;

	UCHAR8 *p_find_license   = NULL;
	UCHAR8 *p_license   = NULL;

	static UCHAR8  find_fw_sign = 0;
	UCHAR8 i = 0;
	if(find_fw_sign == 0)
	{
		p_fwver =  StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("FWRF-"));
		if(p_fwver != NULL)
		{
			TRACE_WP("find fw  = %s ",p_fwver + strlen("FWRF-"));
			find_fw_sign = 1;
		}
		else
		{
			TRACE_WP("\r\n NO find fw \r\n");
			return 2;
		}
	}

	p_find_chip_id =  StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("R:") );
	if ( p_find_chip_id !=NULL )
	{
		memset(system_run_ram.dev_work_state.chip_id,0,sizeof(system_run_ram.dev_work_state.chip_id));
		p_chip_id = system_run_ram.dev_work_state.chip_id;
		sscanf(p_find_chip_id + 2,"%02x%02x%02x%02x",p_chip_id,p_chip_id+1,p_chip_id+2,p_chip_id+3 );
		TRACE_WP("MAC/ GUNMA /CHIPID= ");
		for(i = 0 ; i < 4; i++)
		{
			TRACE_WP("%02X ",*(system_run_ram.dev_work_state.chip_id+i));
		}
		TRACE_WP("\r\n");
	}



	p_find_license =  StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("N:") );
	if ( p_find_license !=NULL )
	{
		memset(system_run_ram.dev_work_state.read_license,0,sizeof(system_run_ram.dev_work_state.read_license));
		p_license = system_run_ram.dev_work_state.read_license;
		sscanf(p_find_license + 2,"%02x%02x%02x%02x%02x",p_license,p_license+1,p_license+2,p_license+3,p_license+4);
		TRACE_WP("license = ");
		for(i = 0 ; i < 5; i++)
		{
			TRACE_WP("%02X ",*(system_run_ram.dev_work_state.read_license+i));
		}
		TRACE_WP("\r\n");
		find_fw_sign = 0;
		if(system_run_ram.wait_chip_work_mode == 2)
		{
			system_run_ram.dev_work_state.pow_check_license_sign = 1;
			system_run_ram.dev_work_state.in_factory_mode = 1;
			return 1;
		}
	}

	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("ERROR") ) )	
	{
		// ָ��Ӧ���������
		return 2;
	}
	
	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("UNDEFINE") ) )	
	{
		// ָ��Ӧ���������
		return 2;
	}

	return 1;
}

/************************************************************************************************
* ���������� 	at ָ���������
* ���������   	
* ���������	��
* ����ֵ     �� 	0 : δ�ҵ�һ��������ָ���ָ��账��
					1 : �ҵ�һ�����ָ��
					2 : �ҵ�һ������ָ�����ָ�����ERROR ��UNDEFINE
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_analysis_uart_fifo( UCHAR8 tmp)
{
	UCHAR8 ret;
	UINT32 now_time;
	static UINT32 last_time;


	// AT ָ���������ʱ�ж�
	now_time = time_system_now_time;
	now_time = now_time-last_time;
	if ( now_time > AT_CMD_INTERVAL_TIME_OUT )
	{
		TRACE_WP("[Serial]clear at cmd buf time=%d,len=%d :%s\r\n",now_time,g_at_analysis.at_len,g_at_analysis.at_buf);
		g_at_analysis.at_len = 0;
		
	}
	last_time = time_system_now_time;

	if ( 0==g_at_analysis.at_len )	
	{
		if (( tmp>' ' )&&( tmp<0x80 ))		
		{
			g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;		
		}
	}
	else
	{
		// �������ݵ�AT����
		g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;			
		g_at_analysis.end_at_time = time_system_now_time;
		if ( ( tmp < ' ')||( tmp > 0x80 ) )	
		{
			g_at_analysis.at_buf[g_at_analysis.at_len-1] = '\0';		
			g_at_analysis.at_len = g_at_analysis.at_len - 1;		
			ret = at_cmd_extern_analysis_special_cmd_find();
			return ret;	
		}
		
		if ( g_at_analysis.at_len >= AT_CMD_ANALYSIS_BUF_LEN )	
		{
			g_at_analysis.at_len = 0;		
		}
	}

	return 0;
	
}


uint8_t factory_crc(uint8_t *buf,uint8_t len){
    uint8_t i = 0;
    uint8_t x = 0;
  
    for(i=0; i<len; i++){
        x = x^(*(buf+i));
    }
  
    return x;
}


static char BL702_static_verification_cmd(unsigned char *p_input_save_fifo_buf  , unsigned short int input_num)
{
    unsigned char i = 0;
    unsigned char fcs = 0;    //�Լ������У��ֵ
    unsigned char cmd_fcs = 0;//CMD�Ӷ�ȡ��У��ֵ
    unsigned char len = 0;    //CMD�ж�ȡ�����ݳ���
    for ( i = 0; i < input_num; i++)
    {
        //�ж�֡ͷ
        if(p_input_save_fifo_buf[i] == 0x7f) 
        {
           //�õ�����
           len = p_input_save_fifo_buf[i+1];
           //��ȡfcsУ��
           cmd_fcs = p_input_save_fifo_buf[i+len-1];
           //�Լ������У��ֵ
           fcs = factory_crc(&p_input_save_fifo_buf[i+1], len - 2);
        //    TRACE_WP("fcs = %x\r\n",fcs);
        //    TRACE_WP("len = %d\r\n", p_input_save_fifo_buf[i + 1]);
        //    TRACE_WP("cmd_fcs= %x\r\n",cmd_fcs);
           if(fcs == cmd_fcs)
           {
               //��ʾ�ɹ��ҵ����õ���Ϣ
        	  // p_find_cmd_position = &p_input_save_fifo_buf[i];
        	   return 1;
           }
        }
    }
  //  p_find_cmd_position = NULL;
    return 0;
}



UCHAR8 at_cmd_extern_analysis_special_find_hex_cmd( void )
{
	if ( BL702_static_verification_cmd( g_at_analysis.at_buf , g_at_analysis.at_len) == 1 )
	{
		return 1;
	}
	else
	{
		return 2; //���ض������������
	}
}



UCHAR8 at_cmd_extern_analysis_uart_fifo_hex_cmd( UCHAR8 tmp)
{
	UCHAR8 ret;
	UINT32 now_time;
	static UINT32 last_time;
	static UCHAR8 find_cmd_head_sign = 0;

	// AT ָ���������ʱ�ж�
	now_time = time_system_now_time;
	now_time = now_time-last_time;
	if ( now_time > AT_CMD_INTERVAL_TIME_OUT )
	{
		//TRACE_WP("[Serial]clear at cmd buf time=%d,len=%d :%s\r\n",now_time,g_at_analysis.at_len,g_at_analysis.at_buf);
		g_at_analysis.at_len = 0;
		find_cmd_head_sign = 0;
	}
	last_time = time_system_now_time;

	// AT����Ϊ��
	if ( (0 == find_cmd_head_sign) || (g_at_analysis.at_len == 0) )	
	{
		if(tmp == 0x7f)
		{
			g_at_analysis.at_len = 0;
			find_cmd_head_sign = 1;
			g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;
		}
	}
	else 
	{
		// �������ݵ�AT����
		g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;			
		g_at_analysis.end_at_time = time_system_now_time;
		// �յ������ַ�(ASCII�����ڿո���ǰ���ַ��������ո�)���ж�ΪAT�������
		if ( g_at_analysis.at_buf[1] == g_at_analysis.at_len )	
		{
			// ����ָ���
			ret = at_cmd_extern_analysis_special_find_hex_cmd();
			return ret;	
		}
		// AT������ �������ݣ����½���
		if ( g_at_analysis.at_len >= AT_CMD_ANALYSIS_BUF_LEN )	
		{
			find_cmd_head_sign = 0;
			//TRACE_WP("[AT CMD]lost at more len %d\r\n",AT_CMD_ANALYSIS_BUF_LEN);
			g_at_analysis.at_len = 0;		
		}
	}
	return 0;

}









#define AT_CMD_ERROR

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_find_cmd_error( void )
{

	// AT ָ���쳣�ж�
	system_run_ram.at_bl_chip_fail_tick++;
	if(system_run_ram.at_bl_chip_fail_tick >=3 )
	{
		TRACE_WP("[at]at cmd error more than %d timers \r\n",system_run_ram.at_bl_chip_fail_tick);
		bouffalo_isp_extern_device_fail_burn();
	}
	
	return RETURN_SUCCESS;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_find_cmd_time_out( void )
{
	
	// AT ָ���쳣�ж�
	system_run_ram.at_bl_chip_fail_tick++;
	if(system_run_ram.at_bl_chip_fail_tick >= 3 )
	{
		TRACE_WP("[at]at cmd error more than %d timers \r\n",system_run_ram.at_bl_chip_fail_tick);
		bouffalo_isp_extern_device_fail_burn();
	}
	return RETURN_SUCCESS;
}





UCHAR8 at_cmd_extern_read_dev_server_license_id( void )
{
	int i;
	UCHAR8 ret;
	UCHAR8 dat;

	
	//TRACE_WP("AT+SERVER_DEV_ID?\r\n");
	uart_fifo_extern_clear_fifo();
	at_cmd_extern_tx_string("AT+SERVER_DEV_ID?\r\n");
	us_nop_delay(10000);
	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==uart_fifo_extern_get_fifo_count() )	
			{
				// FIFO ��������
				break;		
			}
			// �ӽ��ջ����ȡһ���ַ�
			dat = uart_fifo_extern_get_rx_dat();	
			// Э�����
			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( ret == 1 )
			{
				if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("AT+SERVER_DEV_ID=1") ) )
				{
					TRACE_WP("[WAIT]len=%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );

					// server license ID ��ȡ�ɹ� �Ѿ���¼��license
					system_run_ram.dev_work_state.get_license_id = 1;
					system_run_ram.dev_work_state.license_id_state = 1;
					system_run_ram.at_bl_chip_fail_tick = 0;
					// Э�鴦����ɺ��������������ݰ�����
					g_at_analysis.at_len = 0;	
					return RETURN_SUCCESS;
				}
				else
				{  
					// ��δ��¼License ����
					// Э�鴦����ɺ��������������ݰ�����
					TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					at_cmd_extern_find_cmd_error();
					system_run_ram.dev_work_state.license_id_state = 3;
					system_run_ram.dev_work_state.get_license_id = 1;
					g_at_analysis.at_len = 0;	
					uart_fifo_extern_clear_fifo();
					return RETURN_ERROR;
				}
			}
			// ����error ��ɾ��license Ȼ��������¼
			else if( ret == 2 )
			{
				// ��֧��ָ��
				// Э�鴦����ɺ��������������ݰ�����
				TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				system_run_ram.dev_work_state.license_id_state = 2;
				system_run_ram.dev_work_state.get_license_id = 1;
				at_cmd_extern_find_cmd_error();
				g_at_analysis.at_len = 0;	
				uart_fifo_extern_clear_fifo();
				return RETURN_ERROR;
			}
		}
		// ��Чָ��ֱ�ӷ���
		us_nop_delay(50000);
	}

	// ָ�ʱ
	TRACE_WP("[AT]Time out AT cmd\r\n");
	at_cmd_extern_find_cmd_time_out();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
	
}

#define AT_WRITE_LICENSE

/************************************************************************************************
* ���������� 	 
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_write_dev_send_data_info(UCHAR8 *p_json_buf,UCHAR8 *p_json_sha256 , 
   						int json_len   , UINT32  used_index)
{
	UCHAR8 ret;
	UCHAR8 dat;
	int i,j;
	UCHAR8 chip_id[32];
	UCHAR8 *p_mac = NULL;			

	
	data_info_file_extern_setting_specified_param(now_license_used_index ,
	1, time_system_now_time , system_run_ram.dev_work_state.chip_id );

	
	// ִ���������
	if(now_license_used_index < system_run_ram.record_data_info.record_total_count )
	{
		system_run_ram.record_data_info.record_now_used = now_license_used_index+1;
	}
	else
	{
		// ��Ч������ �ﵽ���count
		// �ж��Ƿ���Ҫִ��������¼
		if( system_run_ram.uart_burn_data)
		{
			// ����¼����
			system_run_ram.burn_state |= 0x80;
			TRACE_WP("ERROR AT FILE IS ALL USED \r\n");
		}
		else
		{
			// ������¼����
			TRACE_WP("NOT BURN DATA IN \r\n");
		}
		
		system_run_ram.record_data_info.record_now_used = system_run_ram.record_data_info.record_total_count;
		return RETURN_SUCCESS;
	} 
	TRACE_WP("used_index =%d,record_now_used=%d,record_total=%d\r\n",now_license_used_index,
			system_run_ram.record_data_info.record_now_used, system_run_ram.record_data_info.record_total_count );
	system_run_ram.record_data_info.record_already_used_count = system_run_ram.record_data_info.record_now_used;
						
	return RETURN_SUCCESS;
}

 /**************************CRC32校验*******************************************
* Name: CRC-32 x32+x26+x23+x22+x16+x12+x11+x10+x8+x7+x5+x4+x2+x+1
* Poly: 0x4C11DB7
* Init: 0xFFFFFFF
* Refin: True
* Refout: True
* Xorout: 0xFFFFFFF
* Alias: CRC_32/ADCCP
* Use: WinRAR,ect.
*****************************************************************************/
uint32_t crc32(uint8_t *data, uint16_t length)
{
	uint8_t i;
	uint32_t crc = 0xffffffff; 	// Initial value
	while(length--)
	{
		crc ^= *data++;	 // crc ^= *data; data++;
		for (i = 0; i < 8; ++i)
		{
			if (crc & 1)
			crc = (crc >> 1) ^ 0xEDB88320;    // 0xEDB88320= reverse 0x04C11DB7
			else
			crc = (crc >> 1);
		}
	}
	return ~crc;
}  

UCHAR8 info_json_buf[512];
UCHAR8 info_json_sha256[100];
int info_json_len = 0;
/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_write_dev_server_license( void )
{
	UCHAR8 ret;
	UCHAR8 dat;
	int i,k;
	UCHAR8 buf[32];
	UCHAR8 seng_cmd_buf[50];
	UCHAR8 deviceID[10] = {0};
	UCHAR8 apikey[20] = {0};
	UCHAR8 sta_mac[10] = {0};
	UINT32 crc_data = {0};

	UINT32 used_index;
	int info_json_len;
	
	TRACE_WP( " AT  at_cmd_extern_write_dev_server_license \r\n");

	used_index = data_info_file_extern_read_one_data_for_json(deviceID,apikey,sta_mac);

	if( used_index == 0xffffffff )
	{
		// �쳣 ����

		return RETURN_ERROR;
	}
	now_license_used_index = used_index;

	memset(system_run_ram.dev_work_state.write_license,0,20);

	seng_cmd_buf[0] = 0x7f;
	seng_cmd_buf[1] = 0x25;
	seng_cmd_buf[2] = 0x03;
	seng_cmd_buf[3] = 0x09;
	seng_cmd_buf[4] = 0x80;

	for(k = 0 ; k < 5 ; k++)
	{
		seng_cmd_buf[5 + k] = deviceID[k];
		system_run_ram.dev_work_state.write_license[k] = deviceID[k];
	}

	for(k = 0 ; k < 16 ; k++)
	{
		seng_cmd_buf[10 + k] = apikey[k];
	}	

	for(k = 0 ; k < 6 ; k++)
	{
		seng_cmd_buf[26 + k] = sta_mac[k];
	}	
	crc_data = crc32(&seng_cmd_buf[5],27);

	seng_cmd_buf[32] = (crc_data >> 24) & 0x000000ff;
	seng_cmd_buf[33] = (crc_data >> 16) & 0x000000ff;
	seng_cmd_buf[34] = (crc_data >> 8) & 0x000000ff;
	seng_cmd_buf[35] = crc_data & 0x000000ff;
 

	seng_cmd_buf[0x24] = factory_crc(&seng_cmd_buf[1], seng_cmd_buf[1] - 2);	


	TRACE_WP("send_buf \r\n");

	for(k = 0 ; k < 0x25 ; k++)
	{
		TRACE_WP("%02x ",seng_cmd_buf[k]);
	}	
	TRACE_WP("\r\n");

	uart_fifo_extern_clear_fifo();

	at_cmd_extern_tx_cmd(seng_cmd_buf,seng_cmd_buf[1]);
	us_nop_delay(10000);
#if DEBUG_TEST == 0

	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==uart_fifo_extern_get_fifo_count() )	
			{
				// FIFO ��������
				break;		
			}

			// �ӽ��ջ����ȡһ���ַ�
			dat = uart_fifo_extern_get_rx_dat();	
		    TRACE_WP("0x%02x\r\n",dat);

			ret = at_cmd_extern_analysis_uart_fifo_hex_cmd(dat);
			if(ret == 1)
			{
				if( (g_at_analysis.at_buf[2] == 0x03) && (g_at_analysis.at_buf[3] ==  0x89) && ( g_at_analysis.at_buf[5] ==  0x00 ) )
				{			
					system_run_ram.dev_work_state.write_license_sign = 1;
					g_at_analysis.at_len = 0;	
					uart_fifo_extern_clear_fifo();
					return RETURN_SUCCESS;	
				}
				else
				{
					// Э�鴦����ɺ��������������ݰ�����
					TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					at_cmd_extern_find_cmd_error();
					g_at_analysis.at_len = 0;	
					uart_fifo_extern_clear_fifo();
					return RETURN_ERROR;
				}
			}
			else if( ret == 2 )
			{
				// Э�鴦����ɺ��������������ݰ�����
				TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				at_cmd_extern_find_cmd_error();
				g_at_analysis.at_len = 0;	
				uart_fifo_extern_clear_fifo();
				return RETURN_ERROR;
			}


		
		}
		// ��Чָ��ֱ�ӷ���
		us_nop_delay(50000);
	}
#else
		system_run_ram.dev_work_state.write_license_sign = 1;
		g_at_analysis.at_len = 0;	
		uart_fifo_extern_clear_fifo();
		return RETURN_SUCCESS;		
#endif
	// ָ�ʱ
	TRACE_WP("[AT]Time out AT cmd\r\n");
	at_cmd_extern_find_cmd_time_out();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
	
}








/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_check_license( void )
{
	int i,k;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 *p_read_license = system_run_ram.dev_work_state.read_license;
	UCHAR8 *p_write_licesne =  system_run_ram.dev_work_state.write_license;

	system_run_ram.dev_work_state.pow_check_license_sign = 0;
	at_cmd_extern_tx_string("at_cmd_extern_check_license\r\n");
	TRACE_WP("at_cmd_extern_check_license\r\n");
	uart_extern_burn_and_at_uart_close();
	EXTERNAL_POWER_OFF;
	ms_nop_delay(200);
	uart_extern_burn_and_at_uart_init( BURN_AND_AT_CMD_BAUD );
	EXTERNAL_POWER_ON;
	uart_fifo_extern_clear_fifo();
	isp_cmd_extern_clear_g_isp_analysis();
	us_nop_delay(10000);

	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==uart_fifo_extern_get_fifo_count() )	
			{
				// FIFO ��������
				break;		
			}

			// �ӽ��ջ����ȡһ���ַ�
			dat = uart_fifo_extern_get_rx_dat();	
			// Э�����
			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( system_run_ram.dev_work_state.pow_check_license_sign == 1 )
			{
				for(k = 0; k < 5 ;k++)
				{
					printf("read :%02x   write: %02x\r\n",p_read_license[k],p_write_licesne[k]);
					if(p_read_license[k] != p_write_licesne[k])	
					{
						break;
					}
				}

				if ( k >= 5 )
				{
					ret = at_cmd_extern_write_dev_send_data_info(info_json_buf,info_json_sha256, 
					info_json_len,now_license_used_index);
					if( ret == RETURN_SUCCESS )
					{
						TRACE_WP("[AT]Success Write data info %d\r\n",now_license_used_index);
						system_run_ram.dev_work_state.check_license  = 1;
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_SUCCESS;
					}
					else
					{
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
					}	
				}
				else
				{
					at_cmd_extern_find_cmd_error();
					g_at_analysis.at_len = 0;	
					uart_fifo_extern_clear_fifo();
					return RETURN_ERROR;
				}
			}
			else if( ret == 2 )
			{
				// Э�鴦����ɺ��������������ݰ�����
				TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				at_cmd_extern_find_cmd_error();
				g_at_analysis.at_len = 0;	
				uart_fifo_extern_clear_fifo();
				return RETURN_ERROR;
			}
		}
		// ��Чָ��ֱ�ӷ���
		us_nop_delay(50000);
	}

	// ָ�ʱ
	TRACE_WP("[AT]Time out AT cmd\r\n");
	at_cmd_extern_find_cmd_time_out();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}


/************************************************************************************************
* ���������� 	at ָ���������
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
void at_cmd_extern_into_factory_handle()
{
	UCHAR8 ret;

	if( !system_run_ram.dev_work_state.write_license_sign )
	{
		ret = at_cmd_extern_write_dev_server_license();
		if( ret != RETURN_SUCCESS )
		{
			return ;
		}
	}


	if( !system_run_ram.dev_work_state.check_license )
	{
		ret = at_cmd_extern_check_license();
		if( ret != RETURN_SUCCESS )
		{
			return ;
		}

	}
	bouffalo_isp_extern_device_end_burn();
	
	
}





#define AT_CMD_MAIN_HANDLE


/************************************************************************************************
* ���������� 	�����յ������� �Ӵ��ڻ�����ȡһ��ָ��,�������̴���
* ���������   	
* ���������	��
* ����ֵ     �� 	
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
void at_cmd_extern_pkt_main_handle(void)
{
	UCHAR8 dat;
	UCHAR8 ret;

	if( system_run_ram.dev_work_state.in_factory_mode )
	{
		at_cmd_extern_into_factory_handle();
	}
	else
	{
		while(1)
		{
			if ( 0==uart_fifo_extern_get_fifo_count() )	
			{
				break;		
			}
			dat = uart_fifo_extern_get_rx_dat();	
			TRACE_WP("%c %02x\r\n",dat,dat);

			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( ret == 0 )
			{
				return;
			}
			g_at_analysis.at_len = 0;

		}
	}

}




#define START_BURN_BL
/************************************************************************************************
* Functional 	:	
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void bouffalo_isp_extern_device_start_burn(void)
{

	// �ж�flash �Ƿ��쳣
	if(system_run_ram.burn_state)
	{
		TRACE_WP("[start]Start burn ERROR flash  state=%d\r\n",system_run_ram.burn_state);
		EXTERNAL_LED_ON_H;
		EXTERNAL_LED_OK_L;
		EXTERNAL_LED_NG_H;	
		return ;
	}
	
	// ��ʼ��¼
	LED_BURN_ON;

  MACHINE_CONTROL_START_L;
	// ����������¼
	system_run_ram.en_burn_bl_chip = 1;
	// ��¼�쳣����
	system_run_ram.burn_bl_fail_tick = 0;
	system_run_ram.at_bl_chip_fail_tick = 0;
	// ����ģʽ�л� 1  ��¼ģʽ  2  AT ָ��ģʽ
	system_run_ram.wait_chip_work_mode = 1;
	// ��ʱʱ��
	system_run_ram.burn_time_out_tick = 0;

	// �л�����
	uart_extern_burn_and_at_uart_close();
	us_nop_delay(20000);


	// ����Ĵ���
	memset( (void *)(&system_run_ram.chip_burn_state), 0 , sizeof(CHIP_BURN_STATE) );
}

/************************************************************************************************
* Functional 	:	
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void bouffalo_isp_extern_device_end_burn(void)
{


	// �����¼
	EXTERNAL_LED_ON_L;
	EXTERNAL_LED_OK_H;
	EXTERNAL_LED_NG_L;

	// ����������¼
	system_run_ram.en_burn_bl_chip = 0;
	// ��¼�쳣����
	system_run_ram.burn_bl_fail_tick = 0;
	system_run_ram.at_bl_chip_fail_tick = 0;
	// ����ģʽ�л� 1  ��¼ģʽ  2  AT ָ��ģʽ
	system_run_ram.wait_chip_work_mode = 0;
	// ��ʱʱ��
	system_run_ram.burn_time_out_tick = 0;

	system_run_ram.success_burn_num++;

	system_run_ram.chip_burn_state.end_at_cmd_time = time_system_now_time;
	TRACE_WP("######################################################################\r\n");
	TRACE_WP("[ISP]Success BURN BL Chip,All Burn Time is:%d ms , tick = %d , fail = %d\r\n",
		system_run_ram.chip_burn_state.end_at_cmd_time-system_run_ram.chip_burn_state.start_bootload_time,
		system_run_ram.success_burn_num,system_run_ram.fail_burn_num);
	TRACE_WP("Bootload \t erase flash \t Prog flash  \t Check flash \t sha256 (ms) \t   At cmd   \r\n");
	TRACE_WP(" %5d   \t   %5d     \t   %5d     \t   %5d     \t   %5d    \t   %5d   \t\r\n",
		system_run_ram.chip_burn_state.start_eflash_time-system_run_ram.chip_burn_state.start_bootload_time,
		system_run_ram.chip_burn_state.end_eflash_erase-system_run_ram.chip_burn_state.start_eflash_time,
		system_run_ram.chip_burn_state.end_eflash_prog-system_run_ram.chip_burn_state.end_eflash_erase,
		system_run_ram.chip_burn_state.end_eflash_check-system_run_ram.chip_burn_state.end_eflash_prog,
		system_run_ram.chip_burn_state.end_eflash_time-system_run_ram.chip_burn_state.end_eflash_check,
		system_run_ram.chip_burn_state.end_at_cmd_time-system_run_ram.chip_burn_state.end_eflash_time);	
	TRACE_WP("######################################################################\r\n");


	// �л�����
	uart_extern_burn_and_at_uart_close();
	us_nop_delay(20000);
	uart_extern_burn_and_at_uart_init( BURN_AND_AT_BURN_BAUD );
	us_nop_delay(20000);

	// ����Ĵ���
	memset( (void *)(&system_run_ram.chip_burn_state), 0 , sizeof(CHIP_BURN_STATE) );

	// ��λоƬ
	EXTERNAL_POWER_OFF;
	ms_nop_delay(10);

	TRACE_WP("[end]bouffalo_isp_extern_device_end_burn\r\n");
	//gpio_extern_key_short_down_handle();
	
}

/************************************************************************************************
* Functional 	:	
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void bouffalo_isp_extern_device_fail_burn( void )
{


	// ��¼ʧ��
	EXTERNAL_LED_ON_L;
	EXTERNAL_LED_OK_L;
	EXTERNAL_LED_NG_H;

	// ����������¼
	system_run_ram.en_burn_bl_chip = 0;
	// ��¼�쳣����
	system_run_ram.burn_bl_fail_tick = 0;
	system_run_ram.at_bl_chip_fail_tick = 0;
	// ����ģʽ�л� 1  ��¼ģʽ  2  AT ָ��ģʽ
	system_run_ram.wait_chip_work_mode = 0;
	// ��ʱʱ��
	system_run_ram.burn_time_out_tick = 0;

	system_run_ram.fail_burn_num++;

	system_run_ram.chip_burn_state.end_at_cmd_time = time_system_now_time;
	TRACE_WP("######################################################################\r\n");
	TRACE_WP("[ISP]Fail BURN BL Chip,All Burn Time is:%d ms , tick = %d , fail = %d\r\n",
		system_run_ram.chip_burn_state.end_at_cmd_time-system_run_ram.chip_burn_state.start_bootload_time,
		system_run_ram.success_burn_num,system_run_ram.fail_burn_num);
	TRACE_WP("Bootload \t erase flash \t Prog flash  \t Check flash \t sha256 (ms) \t   At cmd   \r\n");
	TRACE_WP(" %5d   \t   %5d     \t   %5d     \t   %5d     \t   %5d    \t   %5d   \t\r\n",
		system_run_ram.chip_burn_state.start_eflash_time-system_run_ram.chip_burn_state.start_bootload_time,
		system_run_ram.chip_burn_state.end_eflash_erase-system_run_ram.chip_burn_state.start_eflash_time,
		system_run_ram.chip_burn_state.end_eflash_prog-system_run_ram.chip_burn_state.end_eflash_erase,
		system_run_ram.chip_burn_state.end_eflash_check-system_run_ram.chip_burn_state.end_eflash_prog,
		system_run_ram.chip_burn_state.end_eflash_time-system_run_ram.chip_burn_state.end_eflash_check,
		system_run_ram.chip_burn_state.end_at_cmd_time-system_run_ram.chip_burn_state.end_eflash_time);	
	TRACE_WP("######################################################################\r\n");


	// �л�����
	uart_extern_burn_and_at_uart_close();
	us_nop_delay(20000);
	uart_extern_burn_and_at_uart_init( BURN_AND_AT_BURN_BAUD );
	us_nop_delay(20000);

	// ����Ĵ���
	memset( (void *)(&system_run_ram.chip_burn_state)  , 0 , sizeof(CHIP_BURN_STATE) );

	// ��λоƬ

	EXTERNAL_POWER_OFF;
	ms_nop_delay(10);
	
	TRACE_WP("####################\r\n"); 
	TRACE_WP(" Fail burn device \r\n");
	TRACE_WP("####################\r\n");

	//gpio_extern_key_short_down_handle();
	
}




