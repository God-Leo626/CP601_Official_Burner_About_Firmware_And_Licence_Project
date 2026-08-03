// // UTF -8


// typedef struct 
// {
//     UINT32 page_number;     //PGAE页数 一页42条数据
//     UINT32 data_number;     //数据已经烧录数目
//     UINT32 page_position;   //数据的位置
//     UCHAR8 mac[10];
//     UCHAR8 license[10];
// }STORAGE_LICENSE;


// static UCHAR8 PrvReadFlahPageLicense(STORAGE_LICENSE *s_data)
// {
//     UCHAR8 i = 0;
//     TRACE_WP("\r\n page_number = %d \r\n",s_data->page_number);
//     TRACE_WP("\r\n page_position = %d \r\n",s_data->page_position); 
//     TRACE_WP("\r\n data_number = %d \r\n",s_data->data_number);

//     data_storage_flash_extern_w25q_read(  (UCHAR8 *)&g_page_data_burn , s_data->page_number*4096  ,sizeof(PAGE_DATA_BURN_INFO) );

//     for(i = 0; i < 10 ; i++)
//     {
//         s_data->mac[i] = g_page_data_burn.burn_data_info[s_data->page_position].chip_id[i];
//         TRACE_WP("MAC: \r\n",s_data->mac[i]); 
//         if(i < 5)
//         {
//             s_data->license[i] = g_page_data_burn.burn_data_info[s_data->page_position].device_id[i];
//             TRACE_WP("licesne: \r\n", s_data->license[i]); 
//         }  
//     }
// }





// UCHAR8 at_cmd_extern_check_license( void )
// {
//     STORAGE_LICENSE already_burn;
//     STORAGE_LICENSE will_burn;
//     UCHAR8 i = 0;

//     TRACE_WP("\r\n ***** ************************************ ***** \r\n");
//     TRACE_WP("\r\n ***** into at_cmd_extern_check_license ***** \r\n");

//     already_burn.data_number = system_run_ram.record_data_info.record_now_used - 1;
//     TRACE_WP("\r\n last_burn_data_number = %d \r\n",already_burn.data_number);

//     already_burn.page_number =  (already_burn.data_number)/42;
// 	already_burn.page_position = (already_burn.data_number)%42;

 

//     memset(g_page_data_burn,0,sizeof(PAGE_DATA_BURN_INFO));
//     //也就是刚刚烧录的是一页的最后一个数据
//     if(already_burn.page_position == 42)
//     {
//         //表示是最后一条数据
//         if(system_run_ram.record_data_info.record_now_used == system_run_ram.record_data_info.record_total_count)
//         {
//             PrvReadFlahPageLicense(&already_burn);
//             for(i  = 0 ; i  < 4 ; i ++)
//             {
//                 if(already_burn.mac[i] != system_run_ram.dev_work_state.chip_id[i])
//                 {
//                     TRACE_WP(" already_burn.mac[%d] = %02x \r\n",i,already_burn.mac[i]);
//                     TRACE_WP(" chip_id[%d] = %02x \r\n",i,chip_id[i]);
//                     return RETURN_ERROR;
//                 }
//             }
//         }



//         else       
//         {
//             info_page + 1;

//         }
    
        
//     }
//     else
//     {


//     }

   

//     //使用过后的标志为0x01
//     if(g_page_data_burn.burn_data_info[i].used_enable == 0Xff )
// 	{ 
// 		TRACE_WP("\r\n info_page = %d \r\n",info_page);
//         TRACE_WP("\r\n i = %d \r\n",i); 
// 	}
//     else()
//     {
//          TRACE_WP("\r\n NEXT_DATA ERROR \r\n"); 
//         TRACE_WP("\r\n g_page_data_burn.burn_data_info[i].used_enable = %d \r\n",g_page_data_burn.burn_data_info[i].used_enable); 
//         return RETURN_ERROR;
//     }
    

//     TRACE_WP("\r\n ***** ************************************ ***** \r\n");
// }
 