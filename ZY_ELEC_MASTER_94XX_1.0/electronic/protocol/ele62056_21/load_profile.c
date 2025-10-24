#include "main.h"


int load_profile_period = 60; //load_profile默认周期


uint8_t loadprofile_init_flag = 0;
bool loadprofile_configure_init_setting(void)
{
	// 第一组
	if (loadprofile_init_flag == 0)
	{
		memset(&flash_MainData.flash_loadprofile_configure, 0, sizeof(flash_MainData.flash_loadprofile_configure));
		uint8_t loadprofile_configure1_init[159] = {0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB2, 0x30, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x33, 0xB4, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB4, 0xB8, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB1, 0xC6, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x33, 0x33, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB4, 0xB7, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
												   };
		memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data1, &loadprofile_configure1_init[0], 158);
		loadprofile_init_flag ++;
		return false;
	}
	// 第二组
	else if (loadprofile_init_flag == 1)
	{
		uint8_t loadprofile_configure2_init[199] = {0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB2, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB2, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB2, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB2, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
												   };
		memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data2, &loadprofile_configure2_init[0], 198);
		loadprofile_init_flag ++;
		return false;
	}
	// 第三组
	else if (loadprofile_init_flag == 2)
	{
		uint8_t loadprofile_configure3_init[199] = {0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
											0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
											0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
											0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
											0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
											0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB4, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
											0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB4, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
											0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB4, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
											0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB4, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
										   };
		memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data3, &loadprofile_configure3_init[0], 198);
		loadprofile_init_flag ++;
		return false;
	}
	// 第四组
	else if (loadprofile_init_flag == 3)
	{
		uint8_t loadprofile_configure4_init[111] = {0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x44, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB2, 0xB1, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x33, 0x35, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
													0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB4, 0x39, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
												   };
		memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4, &loadprofile_configure4_init[0], 110);
		loadprofile_init_flag ++;
		FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_configure);
		Delay_ms(10);
		FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_configure);	
		return false;
	}
	else if (loadprofile_init_flag == 4)
	{
		memset(&flash_MainData.loadprofile_number_of_items, 0, sizeof(flash_MainData.loadprofile_number_of_items));
		FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_number_of_items);
		FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items);
		
		 //load_profile time initial
		uint8_t load_profile_setting_time_init[8] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x36, 0x30};
		memcpy(flash_MainData.loadprofile_capture_period.capture_period, &load_profile_setting_time_init, 8);
		FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_capture_period);
		FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_capture_period);
	}
	
	
    if(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4[0] == 0x30
            && flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4[109] == 0x30
            && flash_MainData.loadprofile_number_of_items.number_of_items == 0
            && flash_MainData.loadprofile_number_of_items.number_of_items_max == 0
            && flash_MainData.loadprofile_capture_period.capture_period[0] == 0x30
            && flash_MainData.loadprofile_capture_period.capture_period[7] == 0x30)
    {
        return true;
    }
    else
    {
		loadprofile_init_flag = 0;
        return false;
    }	
	
	
	
	
	
	


//    WDT_Clear();
//    memset(&flash_MainData.flash_loadprofile_configure, 0, sizeof(flash_MainData.flash_loadprofile_configure));
//    uint8_t loadprofile_configure1_init[159] = {0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB2, 0x30, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x33, 0xB4, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB4, 0xB8, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB1, 0xC6, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x33, 0x33, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB4, 0xB7, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
//                                               };
//    memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data1, &loadprofile_configure1_init[0], 158);
////											WDT_Clear();
////								      FLASH_DataLayer_operation(flash_MAINDATA_WRITE,DATALAYER_OPERATION_loadprofile_configure);
//    //WDT_Clear();
//    //FLASH_DataLayer_operation(flash_MAINDATA_READ,DATALAYER_OPERATION_loadprofile_configure);
//    free(loadprofile_configure1_init);
//	Delay_ms(10);
//    WDT_Clear();
//    uint8_t loadprofile_configure2_init[199] = {0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB1, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB2, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB2, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB2, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB2, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
//                                               };
//    memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data2, &loadprofile_configure2_init[0], 198);
////											FLASH_DataLayer_operation(flash_MAINDATA_WRITE,DATALAYER_OPERATION_loadprofile_configure);
////											WDT_Clear();
//    //FLASH_DataLayer_operation(flash_MAINDATA_READ,DATALAYER_OPERATION_loadprofile_configure);
//    free(loadprofile_configure2_init);
//	Delay_ms(10);

//    WDT_Clear();
//    uint8_t loadprofile_configure3_init[199] = {0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x33, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB4, 0x30, 0xB8, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB4, 0x30, 0xB8, 0x30, 0xB1, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB4, 0x30, 0xB8, 0x30, 0xB2, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0xB4, 0x30, 0xB8, 0x30, 0x33, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
//                                               };
//    memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data3, &loadprofile_configure3_init[0], 198);
////											FLASH_DataLayer_operation(flash_MAINDATA_WRITE,DATALAYER_OPERATION_loadprofile_configure);
////											WDT_Clear();
//    //FLASH_DataLayer_operation(flash_MAINDATA_READ,DATALAYER_OPERATION_loadprofile_configure);
//    free(loadprofile_configure3_init);
//	Delay_ms(10);

//    WDT_Clear();
//    uint8_t loadprofile_configure4_init[111] = {0x30, 0x30, 0x30, 0xB8, 0x30, 0x30, 0x30, 0x30, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x30, 0x44, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB2, 0xB1, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0x33, 0x35, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30,
//                                                0x30, 0x30, 0x30, 0x33, 0x30, 0xB1, 0x30, 0x30, 0xB4, 0x39, 0x30, 0xB7, 0x30, 0x30, 0xC6, 0xC6, 0x30, 0xB2, 0x30, 0x30, 0x30, 0x30, '\0'
//                                               };
//    memcpy(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4, &loadprofile_configure4_init[0], 110);
//	free(loadprofile_configure4_init);
//	Delay_ms(10);										   
//    FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_configure);
//    //WDT_Clear();
//    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_configure);
//    WDT_Clear();
//    memset(&flash_MainData.loadprofile_number_of_items, 0, sizeof(flash_MainData.loadprofile_number_of_items));
//    FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_number_of_items);
//    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items);
//    WDT_Clear();

//    //load_profile time initial
//    uint8_t load_profile_setting_time_init[8] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x36, 0x30};
//    memcpy(flash_MainData.loadprofile_capture_period.capture_period, &load_profile_setting_time_init, 8);
//    FLASH_DataLayer_operation(flash_MAINDATA_WRITE, DATALAYER_OPERATION_loadprofile_capture_period);
//    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_capture_period);

//    if(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4[0] == 0x30
//            && flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4[109] == 0x30
//            && flash_MainData.loadprofile_number_of_items.number_of_items == 0
//            && flash_MainData.loadprofile_number_of_items.number_of_items_max == 0
//            && flash_MainData.loadprofile_capture_period.capture_period[0] == 0x30
//            && flash_MainData.loadprofile_capture_period.capture_period[7] == 0x30)
//    {
//        return true;
//    }
//    else
//    {
//        return false;
//    }

}




//void profile_reset() //loadprofile清零
//{
//
//	    memset(&flash_MainData.loadprofile_number_of_items, 0, sizeof(flash_MainData.loadprofile_number_of_items));
//      FLASH_DataLayer_operation(flash_MAINDATA_WRITE,DATALAYER_OPERATION_loadprofile_number_of_items); //读出索引值
//
//	     for(int i=1;i<3;i++)
//			 {
//					WDT_Clear();
//					uint8_t data[100]={0x00};
//					uint32_t flash_address = 1000 + (i - 1) * 100;
//	        flash_Write(data,flash_address,100);
//			 }
//			 WDT_Clear();
//
//

//}


// 从 flash 读取指定条数的数据
void read_data_from_flash(uint32_t items, uint32_t eeprom_base_addr, uint32_t subregion_size, uint8_t *loadprofile_read_buffer, uint16_t buffer_index)
{
    uint32_t flash_address = eeprom_base_addr + (items - 1) * subregion_size;
    uint8_t data[subregion_size];

    // 从 falsh 读取数据
    flash_Read(data, flash_address, subregion_size);

    for(uint8_t i = 0; i < subregion_size; i++)
    {
        if(data[i] < 0x30)
        {
            for(uint8_t i = 0; i < subregion_size; i++)
            {
                data[i] = 0x30;
            }

            break;
        }

    }

//    uart0_SendBuf(data,subregion_size);
//		uint8_t b[1]={0x22};
//		uart0_SendBuf(b,1);
    // 将读取的数据复制到缓冲区
    memcpy(loadprofile_read_buffer + buffer_index, data, subregion_size);
}


void process_loadprofile_configure(uint32_t items, uint8_t *loadprofile_read_buffer, uint16_t *loadprofile_buffer_index, uint32_t loadprofile_configure_combined)
{
    switch(loadprofile_configure_combined)
    {
        case 0x30B13002:
        {
//									          uint8_t B[3]={0x11,0x11,0x11};
//		                        uart0_SendBuf(B,3);
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1000, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;

        }
        break;

        case 0x30B1B802:
        {
//									          uint8_t B[3]={0x22,0x22,0x22};
//		                        uart0_SendBuf(B,3);
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 105640, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;


        }
        break;

        case 0x30B1B812:
        {
//									          uint8_t B[3]={0x33,0x33,0x33};
//		                        uart0_SendBuf(B,3);
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 140520, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B1B822:
        {
//									           uint8_t B[3]={0x44,0x44,0x44};
//		                        uart0_SendBuf(B,3);
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 175400, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B1B832:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 210280, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B1B842:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 245160, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B2B802:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 280040, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;


        }
        break;

        case 0x30B2B812:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 314920, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B2B822:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 349800, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B2B832:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 384680, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B2B842:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 419560, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x3033B802:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 454440, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;


        }
        break;

        case 0x3033B812:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 489320, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x3033B822:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 524200, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x3033B832:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 559080, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x3033B842:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 593960, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B4B802:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 628840, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;


        }
        break;

        case 0x30B4B812:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 663720, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B4B822:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 698600, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B4B832:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 733480, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B4B842:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 768360, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;


        case 0x30B13602:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 803240, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;


        }
        break;

        case 0x30B13605:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 838120, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;


        }
        break;

        case 0x30B13612:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 942760, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B13615:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 977640, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30B13622:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1082280, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B13625:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1117160, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30B13632:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1221800, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;


        }
        break;

        case 0x30B13635:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1256680, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30B13642:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1361320, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B13645:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1396200, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30B23602:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1500840, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B23605:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1535720, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;


        }
        break;

        case 0x30B23612:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1640360, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B23615:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1675240, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30B23622:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1779880, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B23625:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1814760, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30B23632:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1919400, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;


        }
        break;

        case 0x30B23635:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 1954280, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30B23642:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2058920, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B23645:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2093800, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30333602:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2198440, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30333605:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2233320, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;


        }
        break;

        case 0x30333612:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2337960, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30333615:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2372840, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30333622:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2477480, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30333625:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2512360, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30333632:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2617000, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;


        }
        break;

        case 0x30333635:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2651880, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30333642:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2756520, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30333645:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2791400, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30B43602:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2896040, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B43605:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 2930920, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;


        }
        break;

        case 0x30B43612:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3035560, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B43615:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3070440, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30B43622:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3175080, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B43625:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3209960, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30B43632:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3314600, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;


        }
        break;

        case 0x30B43635:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3349480, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0x30B43642:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3454120, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30B43645:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3489000, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 24;
        }
        break;

        case 0xB230B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3523880, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;


        }
        break;

        case 0x33B4B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3558760, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;


        }
        break;

        case 0xB4B8B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3593640, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0xB1C6B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3628520, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x3333B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3663400, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0xB4B7B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3698280, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30C6B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3733160, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0xB233B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3768040, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x33B7B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3802920, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0xB442B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3837800, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x30C5B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3872680, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x3044B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3907560, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0xB2B1B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3942440, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x3335B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 3977320, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0xB439B702:
        {
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 4012200, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

        case 0x36303632:
        {
            //log_print(0x05,);
            // 读取该数据项在当前月份的数据
            read_data_from_flash(items, 4047080, 8, loadprofile_read_buffer, *loadprofile_buffer_index);
            // 更新缓冲区索引
            *loadprofile_buffer_index += 8;
        }
        break;

    }

}

// 读取指定数据项的数据
void read_selected_data_from_flash1(uint32_t items, uint8_t *loadprofile_read_buffer, uint16_t *loadprofile_buffer_index)
{
    int nonZeroCount = countNonZeroElements(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data1, 198, 0x00);//数组中非零元素个数
    int num_loadprofile_functions =  nonZeroCount / 22;
    uint8_t loadprofile_configure_data[22];
    //billing_data_t billing_store_data_t;
    // 重置缓冲区索引
    *loadprofile_buffer_index = 0;

    for (int j = 0; j < num_loadprofile_functions; j++)    // 要读取的数据项的个数
    {
        memcpy(loadprofile_configure_data, &flash_MainData.flash_loadprofile_configure.loadprofile_configure_data1[j * 22], 22);

//						  uint8_t A[3]={0x88,0x88,0x88};
//		       uart0_SendBuf(A,3);
//						uart0_SendBuf(loadprofile_configure_data,22);
//							 uint8_t B[3]={0x77,0x77,0x77};
//		       uart0_SendBuf(B,3);
        // 提取低四位
        uint8_t low_nibble1 = (loadprofile_configure_data[8] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble2 = loadprofile_configure_data[8] & 0x0F; // 0x02
        uint8_t low_nibble3 = (loadprofile_configure_data[9] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble4 = loadprofile_configure_data[9] & 0x0F; // 0x02
        uint8_t low_nibble5 = (loadprofile_configure_data[11] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble6 = loadprofile_configure_data[11] & 0x0F; // 0x02
        uint8_t low_nibble7 = loadprofile_configure_data[13] & 0x0F; // 0x05
        uint8_t low_nibble8 = loadprofile_configure_data[17] & 0x0F; // 0x06




        // 拼接低四位
        uint32_t loadprofile_configure_combined = (low_nibble1 << 28) | (low_nibble2 << 24) | (low_nibble3 << 20) | (low_nibble4 << 16) | (low_nibble5 << 12) | (low_nibble6 << 8) |  (low_nibble7 << 4) | low_nibble8;

        process_loadprofile_configure(items, loadprofile_read_buffer, loadprofile_buffer_index, loadprofile_configure_combined);


    }
}



// 读取指定数据项的数据
void read_selected_data_from_flash2(uint32_t items, uint8_t *loadprofile_read_buffer, uint16_t *loadprofile_buffer_index)
{
    int nonZeroCount = countNonZeroElements(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data2, 198, 0x00);//数组中非零元素个数
    int num_loadprofile_functions =  nonZeroCount / 22;
    uint8_t loadprofile_configure_data[22];
    // 重置缓冲区索引
    *loadprofile_buffer_index = 0;

    for (int j = 0; j < num_loadprofile_functions; j++)    // 要读取的数据项的个数
    {
        memcpy(loadprofile_configure_data, &flash_MainData.flash_loadprofile_configure.loadprofile_configure_data2[j * 22], 22);

        // 提取低四位
        uint8_t low_nibble1 = (loadprofile_configure_data[8] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble2 = loadprofile_configure_data[8] & 0x0F; // 0x02
        uint8_t low_nibble3 = (loadprofile_configure_data[9] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble4 = loadprofile_configure_data[9] & 0x0F; // 0x02
        uint8_t low_nibble5 = (loadprofile_configure_data[11] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble6 = loadprofile_configure_data[11] & 0x0F; // 0x02
        uint8_t low_nibble7 = loadprofile_configure_data[13] & 0x0F; // 0x05
        uint8_t low_nibble8 = loadprofile_configure_data[17] & 0x0F; // 0x06


        // 拼接低四位
        uint32_t loadprofile_configure_combined = (low_nibble1 << 28) | (low_nibble2 << 24) | (low_nibble3 << 20) | (low_nibble4 << 16) | (low_nibble5 << 12) | (low_nibble6 << 8) |  (low_nibble7 << 4) | low_nibble8;

        process_loadprofile_configure(items, loadprofile_read_buffer, loadprofile_buffer_index, loadprofile_configure_combined);
    }
}



// 读取指定数据项的数据
void read_selected_data_from_flash3(uint32_t items, uint8_t *loadprofile_read_buffer, uint16_t *loadprofile_buffer_index)
{
    int nonZeroCount = countNonZeroElements(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data3, 198, 0x00);//数组中非零元素个数

    int num_loadprofile_functions =  nonZeroCount / 22;
    uint8_t loadprofile_configure_data[22];

    // 重置缓冲区索引
    *loadprofile_buffer_index = 0;

    for (int j = 0; j < num_loadprofile_functions; j++)    // 要读取的数据项的个数
    {
        memcpy(loadprofile_configure_data, &flash_MainData.flash_loadprofile_configure.loadprofile_configure_data3[j * 22], 22);

        // 提取低四位
        uint8_t low_nibble1 = (loadprofile_configure_data[8] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble2 = loadprofile_configure_data[8] & 0x0F; // 0x02
        uint8_t low_nibble3 = (loadprofile_configure_data[9] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble4 = loadprofile_configure_data[9] & 0x0F; // 0x02
        uint8_t low_nibble5 = (loadprofile_configure_data[11] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble6 = loadprofile_configure_data[11] & 0x0F; // 0x02
        uint8_t low_nibble7 = loadprofile_configure_data[13] & 0x0F; // 0x05
        uint8_t low_nibble8 = loadprofile_configure_data[17] & 0x0F; // 0x06

        // 拼接低四位
        uint32_t loadprofile_configure_combined = (low_nibble1 << 28) | (low_nibble2 << 24) | (low_nibble3 << 20) | (low_nibble4 << 16) | (low_nibble5 << 12) | (low_nibble6 << 8) |  (low_nibble7 << 4) | low_nibble8;

        process_loadprofile_configure(items, loadprofile_read_buffer, loadprofile_buffer_index, loadprofile_configure_combined);
    }
}

// 读取指定数据项的数据
void read_selected_data_from_flash4(uint32_t items, uint8_t *loadprofile_read_buffer, uint16_t *loadprofile_buffer_index)
{
    int nonZeroCount = countNonZeroElements(flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4, 198, 0x00);//数组中非零元素个数
    int num_loadprofile_functions =  nonZeroCount / 22;
    uint8_t loadprofile_configure_data[22];
    // 重置缓冲区索引
    *loadprofile_buffer_index = 0;

    for (int j = 0; j < num_loadprofile_functions; j++)    // 要读取的数据项的个数
    {
        memcpy(loadprofile_configure_data, &flash_MainData.flash_loadprofile_configure.loadprofile_configure_data4[j * 22], 22);
        // 提取低四位
        uint8_t low_nibble1 = (loadprofile_configure_data[8] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble2 = loadprofile_configure_data[8] & 0x0F; // 0x02
        uint8_t low_nibble3 = (loadprofile_configure_data[9] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble4 = loadprofile_configure_data[9] & 0x0F; // 0x02
        uint8_t low_nibble5 = (loadprofile_configure_data[11] & 0xF0) >> 4; // 0x02
        uint8_t low_nibble6 = loadprofile_configure_data[11] & 0x0F; // 0x02
        uint8_t low_nibble7 = loadprofile_configure_data[13] & 0x0F; // 0x05
        uint8_t low_nibble8 = loadprofile_configure_data[17] & 0x0F; // 0x06

        // 拼接低四位
        uint32_t loadprofile_configure_combined = (low_nibble1 << 28) | (low_nibble2 << 24) | (low_nibble3 << 20) | (low_nibble4 << 16) | (low_nibble5 << 12) | (low_nibble6 << 8) |  (low_nibble7 << 4) | low_nibble8;



        process_loadprofile_configure(items, loadprofile_read_buffer, loadprofile_buffer_index, loadprofile_configure_combined);
    }
}



// 将单个ASCII字符转换为对应的十六进制数字
uint8_t char_to_hex(char c)
{
    if (c >= '0' && c <= '9') return c - '0';

    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');

    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');

    // 如果不是有效的十六进制字符，返回0并处理错误
    return 0;
}

// 将ASCII字符数组转换为十进制整数
uint32_t ascii_hex_to_decimal(const uint8_t *ascii_hex, size_t length)
{
    uint32_t result = 0;

    for (size_t i = 0; i < length; ++i)
    {
        // 将ASCII字符转换为对应的十六进制数字
        uint8_t hex_digit = char_to_hex(ascii_hex[i]);
        // 移位并将当前数字添加到结果中
        result = (result << 4) | hex_digit;
    }

    return result;
}



uint32_t number_of_items = 0;
uint32_t number_of_items_max = 0;
void get_load_profile_read_once_data1(uint32_t current_items)
{
    uint8_t loadprofile_read_buffer[200] = {0x00};
    uint16_t loadprofile_buffer_index = 0;
    // 读取数据
    read_selected_data_from_flash1(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    outputVariableData(loadprofile_read_buffer, loadprofile_buffer_index);
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer));

}

void get_load_profile_read_once_data2(uint32_t current_items)
{
    uint8_t loadprofile_read_buffer[200] = {0x00};
    uint16_t loadprofile_buffer_index = 0;
    // 读取数据
    read_selected_data_from_flash2(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    outputVariableData(loadprofile_read_buffer, loadprofile_buffer_index);
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer));

}

void get_load_profile_read_once_data3(uint32_t current_items)
{
    uint8_t loadprofile_read_buffer[200] = {0x00};
    uint16_t loadprofile_buffer_index = 0;
    // 读取数据
    read_selected_data_from_flash3(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    outputVariableData(loadprofile_read_buffer, loadprofile_buffer_index);
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer));

}

void get_load_profile_read_once_data4(uint32_t current_items)
{
    uint8_t loadprofile_read_buffer[200] = {0x00};
    uint16_t loadprofile_buffer_index = 0;
    // 读取数据
    read_selected_data_from_flash4(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    outputVariableData(loadprofile_read_buffer, loadprofile_buffer_index);
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer));

}


void get_load_profile_read_twice_data1(uint32_t current_items)
{
    uint8_t loadprofile_read_buffer[200] = {0x00};
    uint16_t loadprofile_buffer_index = 0;
    uint8_t load_profile_store_data_twice[640];
    read_selected_data_from_flash1(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    WDT_Clear();
    uint16_t index1 = loadprofile_buffer_index;

    for(uint16_t i = 0; i < index1; i++)
    {
        load_profile_store_data_twice[i] = loadprofile_read_buffer[i];
    }

    current_items += 1;

    if(current_items > number_of_items_max - 1) //如果当前条数大于4360
    {
        current_items = 1;
    }

    loadprofile_buffer_index = 0;
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer) / sizeof(loadprofile_read_buffer[0]));

    read_selected_data_from_flash1(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    uint16_t index2 = loadprofile_buffer_index;
    uint16_t loadprofile_buffer_twice = index1 + index2;

    WDT_Clear();

    for(uint16_t i = 0; i < index2; i++, index1++)
    {

        load_profile_store_data_twice[index1] = loadprofile_read_buffer[i];
    }

    WDT_Clear();

    if(load_profile_remain_items == 2)
    {
        outputVariableData(load_profile_store_data_twice, loadprofile_buffer_twice);

    }
    else
    {
        outputVariableData3(load_profile_store_data_twice, loadprofile_buffer_twice);
    }

    WDT_Clear();
    loadprofile_buffer_twice = 0;
    memset(load_profile_store_data_twice, 0, sizeof(load_profile_store_data_twice) / sizeof(load_profile_store_data_twice[0]));
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer) / sizeof(loadprofile_read_buffer[0]));

}


void get_load_profile_read_twice_data2(uint32_t current_items)
{
    uint8_t loadprofile_read_buffer[200] = {0x00};
    uint16_t loadprofile_buffer_index = 0;
    uint8_t load_profile_store_data_twice[640];
    read_selected_data_from_flash2(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    WDT_Clear();
    uint16_t index1 = loadprofile_buffer_index;

    for(uint16_t i = 0; i < index1; i++)
    {
        load_profile_store_data_twice[i] = loadprofile_read_buffer[i];
    }

    current_items += 1;

    if(current_items > number_of_items_max - 1) //如果当前条数大于4360
    {
        current_items = 1;
    }

    loadprofile_buffer_index = 0;
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer) / sizeof(loadprofile_read_buffer[0]));

    read_selected_data_from_flash2(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    uint16_t index2 = loadprofile_buffer_index;
    uint16_t loadprofile_buffer_twice = index1 + index2;

    WDT_Clear();

    for(uint16_t i = 0; i < index2; i++, index1++)
    {

        load_profile_store_data_twice[index1] = loadprofile_read_buffer[i];
    }

    if(load_profile_remain_items == 2)
    {
        outputVariableData(load_profile_store_data_twice, loadprofile_buffer_twice);

    }
    else
    {
        outputVariableData3(load_profile_store_data_twice, loadprofile_buffer_twice);
    }

    loadprofile_buffer_twice = 0;
    memset(load_profile_store_data_twice, 0, sizeof(load_profile_store_data_twice) / sizeof(load_profile_store_data_twice[0]));
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer) / sizeof(loadprofile_read_buffer[0]));

}



void get_load_profile_read_twice_data3(uint32_t current_items)
{
    uint8_t loadprofile_read_buffer[200] = {0x00};
    uint16_t loadprofile_buffer_index = 0;
    uint8_t load_profile_store_data_twice[640];
    read_selected_data_from_flash3(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    WDT_Clear();
    uint16_t index1 = loadprofile_buffer_index;

    for(uint16_t i = 0; i < index1; i++)
    {
        load_profile_store_data_twice[i] = loadprofile_read_buffer[i];
    }

    current_items += 1;

    if(current_items > number_of_items_max - 1) //如果当前条数大于4360
    {
        current_items = 1;
    }

    loadprofile_buffer_index = 0;
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer) / sizeof(loadprofile_read_buffer[0]));

    read_selected_data_from_flash3(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    uint16_t index2 = loadprofile_buffer_index;
    uint16_t loadprofile_buffer_twice = index1 + index2;

    WDT_Clear();

    for(uint16_t i = 0; i < index2; i++, index1++)
    {

        load_profile_store_data_twice[index1] = loadprofile_read_buffer[i];
    }

    if(load_profile_remain_items == 2)
    {
        outputVariableData(load_profile_store_data_twice, loadprofile_buffer_twice);

    }
    else
    {
        outputVariableData3(load_profile_store_data_twice, loadprofile_buffer_twice);
    }

    loadprofile_buffer_twice = 0;
    memset(load_profile_store_data_twice, 0, sizeof(load_profile_store_data_twice) / sizeof(load_profile_store_data_twice[0]));
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer) / sizeof(loadprofile_read_buffer[0]));

}



void get_load_profile_read_twice_data4(uint32_t current_items)
{
    uint8_t loadprofile_read_buffer[200] = {0x00};
    uint16_t loadprofile_buffer_index = 0;
    uint8_t load_profile_store_data_twice[640];
    read_selected_data_from_flash4(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    WDT_Clear();
    uint16_t index1 = loadprofile_buffer_index;

    for(uint16_t i = 0; i < index1; i++)
    {
        load_profile_store_data_twice[i] = loadprofile_read_buffer[i];
    }

    current_items += 1;

    if(current_items > number_of_items_max - 1) //如果当前条数大于4360
    {
        current_items = 1;
    }

    loadprofile_buffer_index = 0;
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer) / sizeof(loadprofile_read_buffer[0]));

    read_selected_data_from_flash4(current_items, loadprofile_read_buffer, &loadprofile_buffer_index);
    uint16_t index2 = loadprofile_buffer_index;
    uint16_t loadprofile_buffer_twice = index1 + index2;

    WDT_Clear();

    for(uint16_t i = 0; i < index2; i++, index1++)
    {

        load_profile_store_data_twice[index1] = loadprofile_read_buffer[i];
    }

    if(load_profile_remain_items == 2)
    {
        outputVariableData(load_profile_store_data_twice, loadprofile_buffer_twice);

    }
    else
    {
        outputVariableData3(load_profile_store_data_twice, loadprofile_buffer_twice);
    }

    loadprofile_buffer_twice = 0;
    memset(load_profile_store_data_twice, 0, sizeof(load_profile_store_data_twice) / sizeof(load_profile_store_data_twice[0]));
    memset(loadprofile_read_buffer, 0, sizeof(loadprofile_read_buffer) / sizeof(loadprofile_read_buffer[0]));

}





uint8_t BILLING_RECV_06_FLAG;
//volatile uint32_t uw_Delay_wait_06_ms;

int wait_for_uart_response(uint8_t expected_byte)
{
    uw_Delay_wait_06_ms = 600;

    while (uw_Delay_wait_06_ms)
    {
        WDT_Clear();

        //Delay_ms(150);
        //uart0_SendBuf(uart_buf1,1);
        if (uart_buf1[0] == expected_byte)
        {
            memset(uart_buf1, 0, sizeof(uart_buf1));
            uw_Delay_wait_06_ms = 0;
            return 1; // 接收到预期的数据
        }

        WDT_Clear();
    }

    return 0; // 超时
}

uint8_t handle_single_load_profile1(uint32_t current_items)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_load_profile_read_once_data1(current_items);
        //Delay_ms(100);
        return 1;
    }
    else
    {

        return 0;
        //flag = 0; // 处理正常协议
    }
}


uint8_t handle_double_load_profile1(uint32_t current_items)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_load_profile_read_twice_data1(current_items);
        WDT_Clear();
        //Delay_ms(100);
        return 1;

    }
    else
    {
        return 0;
        // flag = 0; // 处理正常协议
    }
}


uint8_t handle_single_load_profile2(uint32_t current_items)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_load_profile_read_once_data2(current_items);
        //Delay_ms(100);
        return 1;
    }
    else
    {

        return 0;
        //flag = 0; // 处理正常协议
    }
}


uint8_t handle_double_load_profile2(uint32_t current_items)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_load_profile_read_twice_data2(current_items);
        WDT_Clear();
        //Delay_ms(100);
        return 1;

    }
    else
    {
        return 0;
        // flag = 0; // 处理正常协议
    }
}


uint8_t handle_single_load_profile3(uint32_t current_items)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_load_profile_read_once_data3(current_items);
        //Delay_ms(100);
        return 1;
    }
    else
    {

        return 0;
        //flag = 0; // 处理正常协议
    }
}


uint8_t handle_double_load_profile3(uint32_t current_items)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_load_profile_read_twice_data3(current_items);
        WDT_Clear();
        //Delay_ms(100);
        return 1;
    }
    else
    {
        return 0;
        // flag = 0; // 处理正常协议
    }
}


uint8_t handle_single_load_profile4(uint32_t current_items)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_load_profile_read_once_data4(current_items);
        //Delay_ms(100);
        return 1;
    }
    else
    {

        return 0;
        //flag = 0; // 处理正常协议
    }
}


uint8_t handle_double_load_profile4(uint32_t current_items)
{
    if (wait_for_uart_response(0x06))
    {
        WDT_Clear();
        get_load_profile_read_twice_data4(current_items);
        WDT_Clear();
        //Delay_ms(100);
        return 1;

    }
    else
    {
        return 0;
        // flag = 0; // 处理正常协议
    }
}

int load_profile_start_index = 1;
int load_profile_end_index = 1;


void get_load_profile_all_items1(void)
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }

    flag = 1;

    if(number_of_items_max < (load_profile_item_max + 1))
    {
        if (number_of_items == 1)    //只有一条
        {
            get_load_profile_read_once_data1(1);
        }
        else if (number_of_items >= 2)     //先读取两条
        {
            load_profile_remain_items = number_of_items;
            get_load_profile_read_twice_data1(1);
        }

        uint8_t time_out_cout = 0;

        for (int i = 2; i < number_of_items; i += 2)
        {
            WDT_Clear();
            load_profile_remain_items = number_of_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {

                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile1(i + 1)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile1(i + 1)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;


        load_profile_start_index = 1;
        load_profile_end_index = number_of_items;



    }

    else //已经存完
    {
        load_profile_start_index = 1;
        load_profile_end_index = number_of_items_max - 1;

        //当前的items在第一条和倒数第二条之间
        if(number_of_items + 1 < number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data1(number_of_items + 1);
            uint8_t time_out_cout = 0;

            for(int i = number_of_items + 2; i < number_of_items_max - 2; i += 2) //number_of_items_max-2的目的是防止 handle_double_load_profile(i+1);越界
            {
                load_profile_remain_items = number_of_items_max; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile1(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile1(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }

            time_out_cout = 0;

            for(int i = 1; i < number_of_items + 1; i += 2)
            {
                load_profile_remain_items = number_of_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile1(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile1(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }

            flag = 0;

        }

        //当前的items在倒数第2条            //flash_MainData.loadprofile_number_of_items.number_of_items_max=4361
        else if(number_of_items + 1 == number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data1(number_of_items + 1);
            uint8_t time_out_cout = 0;

            for(int i = 2; i < number_of_items + 1; i += 2)
            {
                load_profile_remain_items = number_of_items + 1 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile1(i)) == 1)
                        {
                            if((handle_double_load_profile1(i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                        }
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile1(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }


            }


            flag = 0;
        }
        //当前的items在倒数第1条
        else if(number_of_items + 1 > number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data1(1);
            uint8_t time_out_cout = 0;

            for(int i = 2; i < number_of_items + 1; i += 2)
            {
                load_profile_remain_items = number_of_items_max - 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile1(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile1(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }

            flag = 0;

        }


    }
}

void get_load_profile_specify_items1(void)
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    int load_profile_start_items = 0;
    int load_profile_end_items = 0;
    int load_profile_interval_items = 0;


    uint8_t start_number[5] = {DLMS62056_data_read.loadprofile_item_data[0], DLMS62056_data_read.loadprofile_item_data[1], DLMS62056_data_read.loadprofile_item_data[2], DLMS62056_data_read.loadprofile_item_data[3], DLMS62056_data_read.loadprofile_item_data[4]};
    load_profile_start_items = ((start_number[0] & 0x7F - 0x30) * 10000) + ((start_number[1] & 0x7F - 0x30) * 1000) + ((start_number[2] & 0x7F - 0x30) * 100) + ((start_number[3] & 0x7F - 0x30) * 10) + (start_number[4] & 0x7F - 0x30);

    uint8_t end_number[5] = {DLMS62056_data_read.loadprofile_item_data[5], DLMS62056_data_read.loadprofile_item_data[6], DLMS62056_data_read.loadprofile_item_data[7], DLMS62056_data_read.loadprofile_item_data[8], DLMS62056_data_read.loadprofile_item_data[9]};
    load_profile_end_items = ((end_number[0] & 0x7F - 0x30) * 10000) + ((end_number[1] & 0x7F - 0x30) * 1000) + ((end_number[2] & 0x7F - 0x30) * 100) + ((end_number[3] & 0x7F - 0x30) * 10) + (end_number[4] & 0x7F - 0x30);

    load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }

    flag = 1;

    //4360条数据还没有存完
    if(number_of_items_max < (load_profile_item_max + 1))
    {
        if(load_profile_start_items > number_of_items) //如果起始条数大于终止条数
        {
            load_profile_start_items = 0;
            load_profile_end_items = 0;
            load_profile_interval_items = 0;

        }

        if(load_profile_end_items > number_of_items) //如果终止条数大于终止条数
        {
            load_profile_end_items = number_of_items;
            load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;

        }

        load_profile_remain_items = load_profile_interval_items;

        //1
        if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
        {
            get_load_profile_read_once_data1(load_profile_start_items);
        }
        else if (load_profile_interval_items >= 2)     //先读取两条
        {
            get_load_profile_read_twice_data1(load_profile_start_items);

        }

        uint8_t time_out_cout = 0;

        for (int i = 2; i < load_profile_interval_items; i += 2)
        {

            load_profile_remain_items = load_profile_interval_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {
                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile1(load_profile_start_items + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();

                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile1(load_profile_start_items + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;
        load_profile_start_index = load_profile_start_items;
        load_profile_end_index = load_profile_end_items;

    }
    else  //4360条数已经存完 从起始条数的下一条开始
    {
        if(load_profile_start_items > number_of_items_max - 1) //如果起始条数大于终止条数
        {
            load_profile_start_items = 0;
            load_profile_end_items = 0;
            load_profile_interval_items = 0;

        }

        if(load_profile_end_items > number_of_items_max - 1) //如果终止条数大于终止条数
        {
            load_profile_end_items = number_of_items_max - 1;
            load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;

        }

        load_profile_start_index = load_profile_start_items;
        load_profile_end_index = load_profile_end_items;

        //第一种情况：如果当前条数加上起始条数小于最大条数 //此时间隔条数应该减1，因为比如当前条数是5，截止条数是10，应该去除当前的第五条，从第六条开始，即是5+（10-5）=10，不应该5+（10+1-5）=11
        // 此时flash_MainData.loadprofile_number_of_items.number_of_items_max=4361条
        if(number_of_items + load_profile_start_items < number_of_items_max - 1)
        {
            //1
            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data1(number_of_items + load_profile_start_items); //不用从起始条数的下一条开始了
                load_profile_interval_items = load_profile_interval_items - 1;
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_items;
                get_load_profile_read_twice_data1(number_of_items + load_profile_start_items);
                load_profile_interval_items = load_profile_interval_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_items; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(number_of_items + load_profile_start_items + i >= number_of_items_max - 1)
                {
                    break;
                }
                else
                {
                    if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                    {
                        if (load_profile_remain_items == 1)
                        {
                            if((handle_single_load_profile1(number_of_items + load_profile_start_items + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_items = load_profile_interval_items - 1;
                        }
                        else if (load_profile_remain_items >= 2)
                        {
                            if((handle_double_load_profile1(number_of_items + load_profile_start_items + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_items = load_profile_interval_items - 2;
                        }
                    }
                    else
                    {
                        break;
                    }
                }
            }

            for(int i = 1; i < load_profile_interval_items + 1; i += 2)
            {

                load_profile_remain_items = load_profile_interval_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile1(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile1(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }


        } //当前条数+起始条数+1=最大条数 （number_of_items+load_profile_start_items处于倒数第二条）
        else if(number_of_items + load_profile_start_items == number_of_items_max - 1)
        {
            load_profile_remain_items = load_profile_interval_items;

            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data1(1);
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                get_load_profile_read_twice_data1(1);
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile1(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile1(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }
            }


        }
        //number_of_items+load_profile_start_items处于倒数第1条
        else if(number_of_items + load_profile_start_items > number_of_items_max - 1)
        {
            load_profile_start_items = number_of_items + load_profile_start_items - (number_of_items_max - 1);

            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data1(load_profile_start_items);
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_items;
                get_load_profile_read_twice_data1(load_profile_start_items);
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {

                load_profile_remain_items = load_profile_interval_items - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile1(load_profile_start_items + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile1(load_profile_start_items + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }


        }



        flag = 0;
    }


}







// 读取指定数据项的数据
void read_loadprofile_time_data_from_flash(uint32_t items, uint8_t *loadprofile_read_buffer, uint16_t *loadprofile_buffer_index)
{
    // 重置缓冲区索引
    *loadprofile_buffer_index = 0;
    // 读取该数据项在当前月份的数据
    read_data_from_flash(items, 1000, 24, loadprofile_read_buffer, *loadprofile_buffer_index);
    *loadprofile_buffer_index += 24;
}


uint32_t get_loadprofile_store_time(uint32_t mid)
{
    uint8_t loadprofile_time_read_buffer[24] = {0x00};
    uint16_t loadprofile_buffer_index = 0;
    read_loadprofile_time_data_from_flash(mid + 1, loadprofile_time_read_buffer, &loadprofile_buffer_index); //mid加1是因为地址会减1

    uint8_t year1 = loadprofile_time_read_buffer[0] & 0x7F;
    uint8_t year2 = loadprofile_time_read_buffer[1] & 0x7F;
    uint8_t year3 = loadprofile_time_read_buffer[2] & 0x7F;
    uint8_t year4 = loadprofile_time_read_buffer[3] & 0x7F;
    uint8_t year_hex[] = {year1, year2, year3, year4};
    int year_length = sizeof(year_hex) / sizeof(year_hex[0]);
    // 转换为十进制
    uint32_t year = ascii_hex_to_decimal(year_hex, year_length);
    //log_print2(0X05,"year: %d",year);


    uint8_t month1 = loadprofile_time_read_buffer[4] & 0x7F;
    uint8_t month2 = loadprofile_time_read_buffer[5] & 0x7F;
    uint8_t month_hex[] = {month1, month2};
    int month_length = sizeof(month_hex) / sizeof(month_hex[0]);
    // 转换为十进制
    uint32_t month = ascii_hex_to_decimal(month_hex, month_length);

    uint8_t day1 = loadprofile_time_read_buffer[6] & 0x7F;
    uint8_t day2 = loadprofile_time_read_buffer[7] & 0x7F;
    uint8_t day_hex[] = {day1, day2};
    int day_length = sizeof(day_hex) / sizeof(day_hex[0]);
    // 转换为十进制
    uint32_t day = ascii_hex_to_decimal(day_hex, day_length);

    uint8_t hour1 = loadprofile_time_read_buffer[10] & 0x7F;
    uint8_t hour2 = loadprofile_time_read_buffer[11] & 0x7F;
    uint8_t hour_hex[] = {hour1, hour2};
    int hour_length = sizeof(hour_hex) / sizeof(hour_hex[0]);
    // 转换为十进制
    uint32_t hour = ascii_hex_to_decimal(hour_hex, hour_length);

    uint8_t minute1 = loadprofile_time_read_buffer[12] & 0x7F;
    uint8_t minute2 = loadprofile_time_read_buffer[13] & 0x7F;
    uint8_t minute_hex[] = {minute1, minute2};
    int minute_length = sizeof(minute_hex) / sizeof(minute_hex[0]);
    // 转换为十进制
    uint32_t minute = ascii_hex_to_decimal(minute_hex, minute_length);

    uint32_t loadprofile_store_time = year * 1000000 + month * 10000 + day * 100 + hour * 100 + minute;
    return loadprofile_store_time;
    //log_print(0X05,"loadprofile_store_time: %d",loadprofile_store_time);

}


// 二分查找索引位置
uint32_t binary_search_insert_position(uint32_t min_items, uint32_t max_items, uint32_t profile_configure_start_time)
{
    uint32_t left = min_items;
    uint32_t right = max_items;

    while (left < right)
    {
        uint32_t mid = left + (right - left) / 2;

        uint32_t loadprofile_store_time = get_loadprofile_store_time(mid);

        if (loadprofile_store_time == profile_configure_start_time)
        {
            return mid; // 找到目标，返回索引
        }
        else if (loadprofile_store_time < profile_configure_start_time)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    return left;
}


uint32_t loadprofile_end_time_item = 0;
uint32_t loadprofile_start_time_item = 0;
uint32_t load_profile_interval_time_items = 0;

uint32_t loadprofile_end_time_item1 = 0;
uint32_t loadprofile_start_time_item1 = 0;
uint32_t load_profile_interval_time_items1 = 0;
uint32_t loadprofile_end_time_item2 = 0;
uint32_t loadprofile_start_time_item2 = 0;
uint32_t load_profile_interval_time_items2 = 0;

void get_load_profile_specify_time1(void)
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }

    //起始年
    uint8_t flash_store_year_start[4] = {DLMS62056_data_read.loadprofile_date_data[0], DLMS62056_data_read.loadprofile_date_data[1], DLMS62056_data_read.loadprofile_date_data[2], DLMS62056_data_read.loadprofile_date_data[3]};
    uint32_t load_profile_start_year = ((flash_store_year_start[0] & 0x7F - 0x30) * 1000) + ((flash_store_year_start[1] & 0x7F - 0x30) * 100) + ((flash_store_year_start[2] & 0x7F - 0x30) * 10) + (flash_store_year_start[3] & 0x7F - 0x30);

    //起始月
    uint8_t flash_store_month_start[2] = {DLMS62056_data_read.loadprofile_date_data[4], DLMS62056_data_read.loadprofile_date_data[5]};
    uint32_t load_profile_start_month = ((flash_store_month_start[0] & 0x7F - 0x30) * 10) +  (flash_store_month_start[1] & 0x7F - 0x30);

    //起始日
    uint8_t flash_store_day_start[2] = {DLMS62056_data_read.loadprofile_date_data[6], DLMS62056_data_read.loadprofile_date_data[7]};
    uint32_t load_profile_start_day = ((flash_store_day_start[0] & 0x7F - 0x30) * 10) +  (flash_store_day_start[1] & 0x7F - 0x30);

    //起始时
    uint8_t flash_store_hour_start[2] = {DLMS62056_data_read.loadprofile_date_data[10], DLMS62056_data_read.loadprofile_date_data[11]};
    uint32_t load_profile_start_hour = ((flash_store_hour_start[0] & 0x7F - 0x30) * 10) +  (flash_store_hour_start[1] & 0x7F - 0x30);

    //起始分
    uint8_t flash_store_minute_start[2] = {DLMS62056_data_read.loadprofile_date_data[12], DLMS62056_data_read.loadprofile_date_data[13]};
    uint32_t load_profile_start_minute = ((flash_store_minute_start[0] & 0x7F - 0x30) * 10) +  (flash_store_minute_start[1] & 0x7F - 0x30);

    //起始节点
    uint32_t load_profile_start_time = load_profile_start_year * 1000000 + load_profile_start_month * 10000 + load_profile_start_day * 100 + load_profile_start_hour * 100 + load_profile_start_minute;

    //截止年
    uint8_t flash_store_year_end[4] = {DLMS62056_data_read.loadprofile_date_data[24], DLMS62056_data_read.loadprofile_date_data[25], DLMS62056_data_read.loadprofile_date_data[26], DLMS62056_data_read.loadprofile_date_data[27]};
    uint32_t load_profile_end_year = ((flash_store_year_end[0] & 0x7F - 0x30) * 1000) + ((flash_store_year_end[1] & 0x7F - 0x30) * 100) + ((flash_store_year_end[2] & 0x7F - 0x30) * 10) + (flash_store_year_end[3] & 0x7F - 0x30);

    //截止月
    uint8_t flash_store_month_end[4] = {DLMS62056_data_read.loadprofile_date_data[28], DLMS62056_data_read.loadprofile_date_data[29]};
    uint32_t load_profile_end_month = ((flash_store_month_end[0] & 0x7F - 0x30) * 10) + (flash_store_month_end[1] & 0x7F - 0x30);

    //截止日
    uint8_t flash_store_day_end[2] = {DLMS62056_data_read.loadprofile_date_data[30], DLMS62056_data_read.loadprofile_date_data[31]};
    uint32_t load_profile_end_day = ((flash_store_day_end[0] & 0x7F - 0x30) * 10) +  (flash_store_day_end[1] & 0x7F - 0x30);

    //截止时
    uint8_t flash_store_hour_end[2] = {DLMS62056_data_read.loadprofile_date_data[34], DLMS62056_data_read.loadprofile_date_data[35]};
    uint32_t load_profile_end_hour = ((flash_store_hour_end[0] & 0x7F - 0x30) * 10) +  (flash_store_hour_end[1] & 0x7F - 0x30);
    //log_print(0X05,"load_profile_end_hour: %d",load_profile_end_hour);

    //截止分
    uint8_t flash_store_minute_end[2] = {DLMS62056_data_read.loadprofile_date_data[36], DLMS62056_data_read.loadprofile_date_data[37]};
    uint32_t load_profile_end_minute = ((flash_store_minute_end[0] & 0x7F - 0x30) * 10) +  (flash_store_minute_end[1] & 0x7F - 0x30);

    //截止节点
    uint32_t load_profile_end_time = load_profile_end_year * 1000000 + load_profile_end_month * 10000 + load_profile_end_day * 100 + load_profile_end_hour * 100 + load_profile_end_minute;
    // log_print(0X05,"load_profile_start_time: %d",load_profile_start_time);
    //	 log_print(0X05,"load_profile_end_time: %d",load_profile_end_time);

    memset(DLMS62056_data_read.loadprofile_date_data, 0, sizeof(DLMS62056_data_read.loadprofile_date_data));


    flag = 1;

    if(number_of_items_max < (load_profile_item_max + 1))
    {
        // 查找起始位置
        loadprofile_start_time_item = binary_search_insert_position(1, number_of_items, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_time_item: %d",loadprofile_start_time_item);

        // 查找截止位置
        loadprofile_end_time_item = binary_search_insert_position(1, number_of_items, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_time_item: %d",loadprofile_end_time_item);

        load_profile_interval_time_items = loadprofile_end_time_item - loadprofile_start_time_item + 1;


        if(loadprofile_start_time_item > number_of_items) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item = 0;
            loadprofile_end_time_item = 0;
            load_profile_interval_time_items = 0;

        }

        if(loadprofile_end_time_item > number_of_items) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item = number_of_items;
            load_profile_interval_time_items = loadprofile_end_time_item  - loadprofile_start_time_item + 1;

        }

        load_profile_start_index = loadprofile_start_time_item;
        load_profile_end_index = loadprofile_end_time_item;

        //1
        if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
        {
            get_load_profile_read_once_data1(loadprofile_start_time_item);
        }
        else if (load_profile_interval_time_items >= 2)     //先读取两条
        {
            load_profile_remain_items = load_profile_interval_time_items;
            get_load_profile_read_twice_data1(loadprofile_start_time_item);
        }

        uint8_t time_out_cout = 0;

        for (int i = 2; i < load_profile_interval_time_items; i += 2)
        {
            load_profile_remain_items = load_profile_interval_time_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {
                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile1(loadprofile_start_time_item + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile1(loadprofile_start_time_item + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;

    }
    else  //数据满了
    {
        //loadprofile_start_time_item与loadprofile_start_item起始点不一样
        // 重新查找起始位置
        loadprofile_start_time_item2 = binary_search_insert_position(number_of_items + 1, number_of_items_max - 1, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_index: %d",loadprofile_start_index);
        // 重新查找截止位置
        loadprofile_end_time_item2 = binary_search_insert_position(number_of_items + 1, number_of_items_max - 1, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_index: %d",loadprofile_end_index);
        load_profile_interval_time_items2 = loadprofile_end_time_item2 - loadprofile_start_time_item2;
        //第一种情况：起始条数小于最大条数 //此时间隔条数应该减1，因为比如当前条数是5，截止条数是10，应该去除当前的第五条，从第六条开始，即是5+（10-5）=10，不应该5+（10+1-5）=11
        // 此时flash_MainData.loadprofile_number_of_items.number_of_items_max=4361条

        if(loadprofile_start_time_item2 > number_of_items_max - 1) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item2 = 0;
            loadprofile_end_time_item2 = 0;
            load_profile_interval_time_items2 = 0;

        }

        if(loadprofile_end_time_item2 > number_of_items_max - 1) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item2 = number_of_items_max - 1;
            load_profile_interval_time_items2 = loadprofile_end_time_item2  - loadprofile_start_time_item2 + 1;

        }



        // 从新查找起始位置（1到number_of_items查询的占多少条）
        loadprofile_start_time_item1 = binary_search_insert_position(1, number_of_items, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_index: %d",loadprofile_start_index);
        // 从新查找截止位置
        loadprofile_end_time_item1 = binary_search_insert_position(1, number_of_items, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_index: %d",loadprofile_end_index);
        load_profile_interval_time_items1 = loadprofile_end_time_item1 - loadprofile_start_time_item1;

        if(loadprofile_start_time_item1 > number_of_items) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item1 = 0;
            loadprofile_end_time_item1 = 0;
            load_profile_interval_time_items1 = 0;

        }

        if(loadprofile_end_time_item1 > number_of_items) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item1 = number_of_items;
            load_profile_interval_time_items1 = loadprofile_end_time_item1  - loadprofile_start_time_item1 + 1;

        }

        load_profile_start_index = loadprofile_start_time_item2 - number_of_items;
        load_profile_end_index = load_profile_start_index + load_profile_interval_time_items1;

        load_profile_interval_time_items = load_profile_interval_time_items1 + load_profile_interval_time_items2;

        if(loadprofile_start_time_item2 < number_of_items_max - 1)
        {

            //1
            if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data1(loadprofile_start_time_item2 + 1);
                load_profile_interval_time_items = load_profile_interval_time_items - 1;
            }
            else if (load_profile_interval_time_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_time_items;
                get_load_profile_read_twice_data1(loadprofile_start_time_item2 + 1);
                load_profile_interval_time_items = load_profile_interval_time_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_time_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_time_items; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(loadprofile_start_time_item2 + i >= number_of_items_max - 1) //此时不用考虑i=3，小于4的情况
                {
                    break;
                }
                else
                {
                    if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                    {
                        if (load_profile_remain_items == 1)
                        {
                            if((handle_single_load_profile1(loadprofile_start_time_item2 + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_time_items = load_profile_interval_time_items - 1;
                        }
                        else if (load_profile_remain_items >= 2)
                        {
                            if((handle_double_load_profile1(loadprofile_start_time_item2 + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_time_items = load_profile_interval_time_items - 2;
                        }
                    }
                    else
                    {
                        break;
                    }
                }

            }

            time_out_cout = 0;

            for(int i = 1; i < load_profile_interval_time_items + 1; i += 2)
            {

                load_profile_remain_items = load_profile_interval_time_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile1(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile1(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }



        } //起始条数=最大条数 （number_of_items+loadprofile_start_time_item处于倒数第二条）
        else if(loadprofile_start_time_item2 == number_of_items_max - 1)
        {
            if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数loadprofile_start_time_item开始
            {
                get_load_profile_read_once_data1(loadprofile_start_time_item1);
                load_profile_interval_time_items = load_profile_interval_time_items - 1;
            }
            else if (load_profile_interval_time_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_time_items;
                get_load_profile_read_twice_data1(loadprofile_start_time_item1);
                load_profile_interval_time_items = load_profile_interval_time_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_time_items + 2; i += 2)
            {
                load_profile_remain_items = load_profile_interval_time_items + 2 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile1(loadprofile_start_time_item1 + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile1(loadprofile_start_time_item1 + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }
            }


        }




        flag = 0;
    }

}



//********************************2********************************
void get_load_profile_all_items2(void)
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }


    flag = 1;

    if(number_of_items_max < (load_profile_item_max + 1))
    {
        if (number_of_items == 1)    //只有一条
        {
            get_load_profile_read_once_data2(1);
        }
        else if (number_of_items >= 2)     //先读取两条
        {
            load_profile_remain_items = number_of_items;
            get_load_profile_read_twice_data2(1);
        }

        uint8_t time_out_cout = 0;

        for (int i = 2; i < number_of_items; i += 2)
        {

            load_profile_remain_items = number_of_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {
                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile2(i + 1)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile2(i + 1)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;
        load_profile_start_index = 1;
        load_profile_end_index = number_of_items;

    }

    else //已经存完
    {
        load_profile_start_index = 1;
        load_profile_end_index = number_of_items_max - 1;

        //当前的items在第一条和倒数第二条之间
        if(number_of_items + 1 < number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data2(number_of_items + 1);
            uint8_t time_out_cout = 0;

            for(int i = number_of_items + 2; i < number_of_items_max - 2; i += 2) //number_of_items_max-2的目的是防止 handle_double_load_profile(i+1);越界
            {
                load_profile_remain_items = number_of_items_max; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile2(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile2(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }

            for(int i = 1; i < number_of_items + 1; i += 2)
            {

                load_profile_remain_items = number_of_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile2(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile2(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }

            flag = 0;
        }

        //当前的items在倒数第2条            //flash_MainData.loadprofile_number_of_items.number_of_items_max=4361
        else if(number_of_items + 1 == number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data2(number_of_items + 1);
            uint8_t time_out_cout = 0;

            for(int i = 2; i < number_of_items + 1; i += 2)
            {
                load_profile_remain_items = number_of_items + 1 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile2(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile2(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }


            }


            flag = 0;
        }
        //当前的items在倒数第1条
        else if(number_of_items + 1 > number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data2(1);
            uint8_t time_out_cout = 0;

            for(int i = 2; i < number_of_items + 1; i += 2)
            {
                load_profile_remain_items = number_of_items_max - 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile2(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile2(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }

            flag = 0;

        }


    }
}


void get_load_profile_specify_items2(void)
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }

    int load_profile_start_items = 0;
    int load_profile_end_items = 0;
    int load_profile_interval_items = 0;


    uint8_t start_number[5] = {DLMS62056_data_read.loadprofile_item_data[0], DLMS62056_data_read.loadprofile_item_data[1], DLMS62056_data_read.loadprofile_item_data[2], DLMS62056_data_read.loadprofile_item_data[3], DLMS62056_data_read.loadprofile_item_data[4]};
    load_profile_start_items = ((start_number[0] & 0x7F - 0x30) * 10000) + ((start_number[1] & 0x7F - 0x30) * 1000) + ((start_number[2] & 0x7F - 0x30) * 100) + ((start_number[3] & 0x7F - 0x30) * 10) + (start_number[4] & 0x7F - 0x30);

    uint8_t end_number[5] = {DLMS62056_data_read.loadprofile_item_data[5], DLMS62056_data_read.loadprofile_item_data[6], DLMS62056_data_read.loadprofile_item_data[7], DLMS62056_data_read.loadprofile_item_data[8], DLMS62056_data_read.loadprofile_item_data[9]};
    load_profile_end_items = ((end_number[0] & 0x7F - 0x30) * 10000) + ((end_number[1] & 0x7F - 0x30) * 1000) + ((end_number[2] & 0x7F - 0x30) * 100) + ((end_number[3] & 0x7F - 0x30) * 10) + (end_number[4] & 0x7F - 0x30);

    load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;



    flag = 1;

    //4360条数据还没有存完
    if(number_of_items_max < (load_profile_item_max + 1))
    {
        if(load_profile_start_items > number_of_items) //如果起始条数大于终止条数
        {
            load_profile_start_items = 0;
            load_profile_end_items = 0;
            load_profile_interval_items = 0;

        }

        if(load_profile_end_items > number_of_items) //如果终止条数大于终止条数
        {
            load_profile_end_items = number_of_items;
            load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;

        }

        load_profile_remain_items = load_profile_interval_items;

        //1
        if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
        {
            get_load_profile_read_once_data2(load_profile_start_items);
        }
        else if (load_profile_interval_items >= 2)     //先读取两条
        {
            get_load_profile_read_twice_data2(load_profile_start_items);

        }

        uint8_t time_out_cout = 0;

        for (int i = 2; i < load_profile_interval_items; i += 2)
        {

            load_profile_remain_items = load_profile_interval_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {
                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile2(load_profile_start_items + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile2(load_profile_start_items + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;
        load_profile_start_index = load_profile_start_items;
        load_profile_end_index = load_profile_end_items;

    }
    else  //4360条数已经存完 从起始条数的下一条开始
    {
        if(load_profile_start_items > number_of_items_max - 1) //如果起始条数大于终止条数
        {
            load_profile_start_items = 0;
            load_profile_end_items = 0;
            load_profile_interval_items = 0;

        }

        if(load_profile_end_items > number_of_items_max - 1) //如果终止条数大于终止条数
        {
            load_profile_end_items = number_of_items_max - 1;
            load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;

        }

        load_profile_start_index = load_profile_start_items;
        load_profile_end_index = load_profile_end_items;

        //第一种情况：如果当前条数加上起始条数小于最大条数 //此时间隔条数应该减1，因为比如当前条数是5，截止条数是10，应该去除当前的第五条，从第六条开始，即是5+（10-5）=10，不应该5+（10+1-5）=11
        // 此时flash_MainData.loadprofile_number_of_items.number_of_items_max=4361条
        if(number_of_items + load_profile_start_items < number_of_items_max - 1)
        {
            //1
            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data2(number_of_items + load_profile_start_items); //不用从起始条数的下一条开始了
                load_profile_interval_items = load_profile_interval_items - 1;
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_items;
                get_load_profile_read_twice_data2(number_of_items + load_profile_start_items);
                load_profile_interval_items = load_profile_interval_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_items; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(number_of_items + load_profile_start_items + i >= number_of_items_max - 1)
                {
                    break;
                }
                else
                {
                    if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                    {
                        if (load_profile_remain_items == 1)
                        {
                            if((handle_single_load_profile2(number_of_items + load_profile_start_items + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_items = load_profile_interval_items - 1;
                        }
                        else if (load_profile_remain_items >= 2)
                        {
                            if((handle_double_load_profile2(number_of_items + load_profile_start_items + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_items = load_profile_interval_items - 2;
                        }
                    }
                    else
                    {
                        break;
                    }
                }
            }

            for(int i = 1; i < load_profile_interval_items + 1; i += 2)
            {

                load_profile_remain_items = load_profile_interval_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile2(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile2(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }


        } //当前条数+起始条数+1=最大条数 （number_of_items+load_profile_start_items处于倒数第二条）
        else if(number_of_items + load_profile_start_items == number_of_items_max - 1)
        {
            load_profile_remain_items = load_profile_interval_items;

            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data2(1);
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                get_load_profile_read_twice_data2(1);
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile2(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile2(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }
            }


        }
        //number_of_items+load_profile_start_items处于倒数第1条
        else if(number_of_items + load_profile_start_items > number_of_items_max - 1)
        {
            load_profile_start_items = number_of_items + load_profile_start_items - (number_of_items_max - 1);

            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data2(load_profile_start_items);
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_items;
                get_load_profile_read_twice_data2(load_profile_start_items);
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {

                load_profile_remain_items = load_profile_interval_items - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile2(load_profile_start_items + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile2(load_profile_start_items + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }


        }



        flag = 0;
    }


}


void get_load_profile_specify_time2(void)
{

    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }

    //起始年
    uint8_t flash_store_year_start[4] = {DLMS62056_data_read.loadprofile_date_data[0], DLMS62056_data_read.loadprofile_date_data[1], DLMS62056_data_read.loadprofile_date_data[2], DLMS62056_data_read.loadprofile_date_data[3]};
    uint32_t load_profile_start_year = ((flash_store_year_start[0] & 0x7F - 0x30) * 1000) + ((flash_store_year_start[1] & 0x7F - 0x30) * 100) + ((flash_store_year_start[2] & 0x7F - 0x30) * 10) + (flash_store_year_start[3] & 0x7F - 0x30);

    //起始月
    uint8_t flash_store_month_start[2] = {DLMS62056_data_read.loadprofile_date_data[4], DLMS62056_data_read.loadprofile_date_data[5]};
    uint32_t load_profile_start_month = ((flash_store_month_start[0] & 0x7F - 0x30) * 10) +  (flash_store_month_start[1] & 0x7F - 0x30);

    //起始日
    uint8_t flash_store_day_start[2] = {DLMS62056_data_read.loadprofile_date_data[6], DLMS62056_data_read.loadprofile_date_data[7]};
    uint32_t load_profile_start_day = ((flash_store_day_start[0] & 0x7F - 0x30) * 10) +  (flash_store_day_start[1] & 0x7F - 0x30);

    //起始时
    uint8_t flash_store_hour_start[2] = {DLMS62056_data_read.loadprofile_date_data[10], DLMS62056_data_read.loadprofile_date_data[11]};
    uint32_t load_profile_start_hour = ((flash_store_hour_start[0] & 0x7F - 0x30) * 10) +  (flash_store_hour_start[1] & 0x7F - 0x30);

    //起始分
    uint8_t flash_store_minute_start[2] = {DLMS62056_data_read.loadprofile_date_data[12], DLMS62056_data_read.loadprofile_date_data[13]};
    uint32_t load_profile_start_minute = ((flash_store_minute_start[0] & 0x7F - 0x30) * 10) +  (flash_store_minute_start[1] & 0x7F - 0x30);

    //起始节点
    uint32_t load_profile_start_time = load_profile_start_year * 1000000 + load_profile_start_month * 10000 + load_profile_start_day * 100 + load_profile_start_hour * 100 + load_profile_start_minute;

    //截止年
    uint8_t flash_store_year_end[4] = {DLMS62056_data_read.loadprofile_date_data[24], DLMS62056_data_read.loadprofile_date_data[25], DLMS62056_data_read.loadprofile_date_data[26], DLMS62056_data_read.loadprofile_date_data[27]};
    uint32_t load_profile_end_year = ((flash_store_year_end[0] & 0x7F - 0x30) * 1000) + ((flash_store_year_end[1] & 0x7F - 0x30) * 100) + ((flash_store_year_end[2] & 0x7F - 0x30) * 10) + (flash_store_year_end[3] & 0x7F - 0x30);

    //截止月
    uint8_t flash_store_month_end[4] = {DLMS62056_data_read.loadprofile_date_data[28], DLMS62056_data_read.loadprofile_date_data[29]};
    uint32_t load_profile_end_month = ((flash_store_month_end[0] & 0x7F - 0x30) * 10) + (flash_store_month_end[1] & 0x7F - 0x30);

    //截止日
    uint8_t flash_store_day_end[2] = {DLMS62056_data_read.loadprofile_date_data[30], DLMS62056_data_read.loadprofile_date_data[31]};
    uint32_t load_profile_end_day = ((flash_store_day_end[0] & 0x7F - 0x30) * 10) +  (flash_store_day_end[1] & 0x7F - 0x30);

    //截止时
    uint8_t flash_store_hour_end[2] = {DLMS62056_data_read.loadprofile_date_data[34], DLMS62056_data_read.loadprofile_date_data[35]};
    uint32_t load_profile_end_hour = ((flash_store_hour_end[0] & 0x7F - 0x30) * 10) +  (flash_store_hour_end[1] & 0x7F - 0x30);
    //log_print(0X05,"load_profile_end_hour: %d",load_profile_end_hour);

    //截止分
    uint8_t flash_store_minute_end[2] = {DLMS62056_data_read.loadprofile_date_data[36], DLMS62056_data_read.loadprofile_date_data[37]};
    uint32_t load_profile_end_minute = ((flash_store_minute_end[0] & 0x7F - 0x30) * 10) +  (flash_store_minute_end[1] & 0x7F - 0x30);

    //截止节点
    uint32_t load_profile_end_time = load_profile_end_year * 1000000 + load_profile_end_month * 10000 + load_profile_end_day * 100 + load_profile_end_hour * 100 + load_profile_end_minute;
    // log_print(0X05,"load_profile_start_time: %d",load_profile_start_time);
    //	 log_print(0X05,"load_profile_end_time: %d",load_profile_end_time);

    memset(DLMS62056_data_read.loadprofile_date_data, 0, sizeof(DLMS62056_data_read.loadprofile_date_data));
    flag = 1;

    if(number_of_items_max < (load_profile_item_max + 1))
    {
        // 查找起始位置
        loadprofile_start_time_item = binary_search_insert_position(1, number_of_items, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_time_item: %d",loadprofile_start_time_item);

        // 查找截止位置
        loadprofile_end_time_item = binary_search_insert_position(1, number_of_items, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_time_item: %d",loadprofile_end_time_item);

        load_profile_interval_time_items = loadprofile_end_time_item - loadprofile_start_time_item + 1;


        if(loadprofile_start_time_item > number_of_items) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item = 0;
            loadprofile_end_time_item = 0;
            load_profile_interval_time_items = 0;

        }

        if(loadprofile_end_time_item > number_of_items) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item = number_of_items;
            load_profile_interval_time_items = loadprofile_end_time_item  - loadprofile_start_time_item + 1;

        }

        load_profile_start_index = loadprofile_start_time_item;
        load_profile_end_index = loadprofile_end_time_item;

        //1
        if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
        {
            get_load_profile_read_once_data2(loadprofile_start_time_item);
        }
        else if (load_profile_interval_time_items >= 2)     //先读取两条
        {
            load_profile_remain_items = load_profile_interval_time_items;
            get_load_profile_read_twice_data2(loadprofile_start_time_item);
        }

        uint8_t time_out_cout = 0;

        for (int i = 2; i < load_profile_interval_time_items; i += 2)
        {
            load_profile_remain_items = load_profile_interval_time_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {
                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile2(loadprofile_start_time_item + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile2(loadprofile_start_time_item + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;

    }
    else  //数据满了
    {
        //loadprofile_start_time_item与loadprofile_start_item起始点不一样
        // 重新查找起始位置
        loadprofile_start_time_item2 = binary_search_insert_position(number_of_items + 1, number_of_items_max - 1, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_index: %d",loadprofile_start_index);
        // 重新查找截止位置
        loadprofile_end_time_item2 = binary_search_insert_position(number_of_items + 1, number_of_items_max - 1, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_index: %d",loadprofile_end_index);
        load_profile_interval_time_items2 = loadprofile_end_time_item2 - loadprofile_start_time_item2;
        //第一种情况：起始条数小于最大条数 //此时间隔条数应该减1，因为比如当前条数是5，截止条数是10，应该去除当前的第五条，从第六条开始，即是5+（10-5）=10，不应该5+（10+1-5）=11
        // 此时flash_MainData.loadprofile_number_of_items.number_of_items_max=4361条

        if(loadprofile_start_time_item2 > number_of_items_max - 1) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item2 = 0;
            loadprofile_end_time_item2 = 0;
            load_profile_interval_time_items2 = 0;

        }

        if(loadprofile_end_time_item2 > number_of_items_max - 1) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item2 = number_of_items_max - 1;
            load_profile_interval_time_items2 = loadprofile_end_time_item2  - loadprofile_start_time_item2 + 1;

        }



        // 从新查找起始位置（1到number_of_items查询的占多少条）
        loadprofile_start_time_item1 = binary_search_insert_position(1, number_of_items, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_index: %d",loadprofile_start_index);
        // 从新查找截止位置
        loadprofile_end_time_item1 = binary_search_insert_position(1, number_of_items, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_index: %d",loadprofile_end_index);
        load_profile_interval_time_items1 = loadprofile_end_time_item1 - loadprofile_start_time_item1;

        if(loadprofile_start_time_item1 > number_of_items) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item1 = 0;
            loadprofile_end_time_item1 = 0;
            load_profile_interval_time_items1 = 0;

        }

        if(loadprofile_end_time_item1 > number_of_items) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item1 = number_of_items;
            load_profile_interval_time_items1 = loadprofile_end_time_item1  - loadprofile_start_time_item1 + 1;

        }

        load_profile_start_index = loadprofile_start_time_item2 - number_of_items;
        load_profile_end_index = load_profile_start_index + load_profile_interval_time_items1;

        load_profile_interval_time_items = load_profile_interval_time_items1 + load_profile_interval_time_items2;

        if(loadprofile_start_time_item2 < number_of_items_max - 1)
        {

            //1
            if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data2(loadprofile_start_time_item2 + 1);
                load_profile_interval_time_items = load_profile_interval_time_items - 1;
            }
            else if (load_profile_interval_time_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_time_items;
                get_load_profile_read_twice_data2(loadprofile_start_time_item2 + 1);
                load_profile_interval_time_items = load_profile_interval_time_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_time_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_time_items; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(loadprofile_start_time_item2 + i >= number_of_items_max - 1) //此时不用考虑i=3，小于4的情况
                {
                    break;
                }
                else
                {
                    if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                    {
                        if (load_profile_remain_items == 1)
                        {
                            if((handle_single_load_profile2(loadprofile_start_time_item2 + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_time_items = load_profile_interval_time_items - 1;
                        }
                        else if (load_profile_remain_items >= 2)
                        {
                            if((handle_double_load_profile2(loadprofile_start_time_item2 + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_time_items = load_profile_interval_time_items - 2;
                        }
                    }
                    else
                    {
                        break;
                    }
                }

            }

            for(int i = 1; i < load_profile_interval_time_items + 1; i += 2)
            {

                load_profile_remain_items = load_profile_interval_time_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile2(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile2(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }



        } //起始条数=最大条数 （number_of_items+loadprofile_start_time_item处于倒数第二条）
        else if(loadprofile_start_time_item2 == number_of_items_max - 1)
        {
            if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数loadprofile_start_time_item开始
            {
                get_load_profile_read_once_data2(loadprofile_start_time_item1);
                load_profile_interval_time_items = load_profile_interval_time_items - 1;
            }
            else if (load_profile_interval_time_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_time_items;
                get_load_profile_read_twice_data2(loadprofile_start_time_item1);
                load_profile_interval_time_items = load_profile_interval_time_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_time_items + 2; i += 2)
            {
                load_profile_remain_items = load_profile_interval_time_items + 2 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile2(loadprofile_start_time_item1 + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile2(loadprofile_start_time_item1 + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }
            }


        }




        flag = 0;
    }

}



//********************************3********************************
void get_load_profile_all_items3(void)
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }

    flag = 1;

    if(number_of_items_max < (load_profile_item_max + 1))
    {
        if (number_of_items == 1)    //只有一条
        {
            get_load_profile_read_once_data3(1);
        }
        else if (number_of_items >= 2)     //先读取两条
        {
            load_profile_remain_items = number_of_items;
            get_load_profile_read_twice_data3(1);
        }

        uint8_t time_out_cout = 0;

        for (int i = 2; i < number_of_items; i += 2)
        {

            load_profile_remain_items = number_of_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {
                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile3(i + 1)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile3(i + 1)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;
        load_profile_start_index = 1;
        load_profile_end_index = number_of_items;

    }

    else //已经存完
    {
        load_profile_start_index = 1;
        load_profile_end_index = number_of_items_max - 1;

        //当前的items在第一条和倒数第二条之间
        if(number_of_items + 1 < number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data3(number_of_items + 1);
            uint8_t time_out_cout = 0;

            for(int i = number_of_items + 2; i < number_of_items_max - 2; i += 2) //number_of_items_max-2的目的是防止 handle_double_load_profile(i+1);越界
            {
                load_profile_remain_items = number_of_items_max; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile3(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile3(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }

            for(int i = 1; i < number_of_items + 1; i += 2)
            {

                load_profile_remain_items = number_of_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile3(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile3(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }

            flag = 0;
        }

        //当前的items在倒数第2条            //flash_MainData.loadprofile_number_of_items.number_of_items_max=4361
        else if(number_of_items + 1 == number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data3(number_of_items + 1);
            uint8_t time_out_cout = 0;

            for(int i = 2; i < number_of_items + 1; i += 2)
            {
                load_profile_remain_items = number_of_items + 1 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile3(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile3(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }


            }


            flag = 0;
        }
        //当前的items在倒数第1条
        else if(number_of_items + 1 > number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data3(1);
            uint8_t time_out_cout = 0;

            for(int i = 2; i < number_of_items + 1; i += 2)
            {
                load_profile_remain_items = number_of_items_max - 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile3(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile3(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }

            flag = 0;

        }


    }
}


void get_load_profile_specify_items3(void)
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }

    int load_profile_start_items = 0;
    int load_profile_end_items = 0;
    int load_profile_interval_items = 0;


    uint8_t start_number[5] = {DLMS62056_data_read.loadprofile_item_data[0], DLMS62056_data_read.loadprofile_item_data[1], DLMS62056_data_read.loadprofile_item_data[2], DLMS62056_data_read.loadprofile_item_data[3], DLMS62056_data_read.loadprofile_item_data[4]};
    load_profile_start_items = ((start_number[0] & 0x7F - 0x30) * 10000) + ((start_number[1] & 0x7F - 0x30) * 1000) + ((start_number[2] & 0x7F - 0x30) * 100) + ((start_number[3] & 0x7F - 0x30) * 10) + (start_number[4] & 0x7F - 0x30);

    uint8_t end_number[5] = {DLMS62056_data_read.loadprofile_item_data[5], DLMS62056_data_read.loadprofile_item_data[6], DLMS62056_data_read.loadprofile_item_data[7], DLMS62056_data_read.loadprofile_item_data[8], DLMS62056_data_read.loadprofile_item_data[9]};
    load_profile_end_items = ((end_number[0] & 0x7F - 0x30) * 10000) + ((end_number[1] & 0x7F - 0x30) * 1000) + ((end_number[2] & 0x7F - 0x30) * 100) + ((end_number[3] & 0x7F - 0x30) * 10) + (end_number[4] & 0x7F - 0x30);

    load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;



    flag = 1;

    //4360条数据还没有存完
    if(number_of_items_max < (load_profile_item_max + 1))
    {
        if(load_profile_start_items > number_of_items) //如果起始条数大于终止条数
        {
            load_profile_start_items = 0;
            load_profile_end_items = 0;
            load_profile_interval_items = 0;

        }

        if(load_profile_end_items > number_of_items) //如果终止条数大于终止条数
        {
            load_profile_end_items = number_of_items;
            load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;

        }

        load_profile_remain_items = load_profile_interval_items;

        //1
        if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
        {
            get_load_profile_read_once_data3(load_profile_start_items);
        }
        else if (load_profile_interval_items >= 2)     //先读取两条
        {
            get_load_profile_read_twice_data3(load_profile_start_items);

        }

        uint8_t time_out_cout = 0;

        for (uint32_t i = 2; i < load_profile_interval_items; i += 2)
        {

            load_profile_remain_items = load_profile_interval_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {
                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile3(load_profile_start_items + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile3(load_profile_start_items + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;
        load_profile_start_index = load_profile_start_items;
        load_profile_end_index = load_profile_end_items;

    }
    else  //4360条数已经存完 从起始条数的下一条开始
    {
        if(load_profile_start_items > number_of_items_max - 1) //如果起始条数大于终止条数
        {
            load_profile_start_items = 0;
            load_profile_end_items = 0;
            load_profile_interval_items = 0;

        }

        if(load_profile_end_items > number_of_items_max - 1) //如果终止条数大于终止条数
        {
            load_profile_end_items = number_of_items_max - 1;
            load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;

        }

        load_profile_start_index = load_profile_start_items;
        load_profile_end_index = load_profile_end_items;

        //第一种情况：如果当前条数加上起始条数小于最大条数 //此时间隔条数应该减1，因为比如当前条数是5，截止条数是10，应该去除当前的第五条，从第六条开始，即是5+（10-5）=10，不应该5+（10+1-5）=11
        // 此时flash_MainData.loadprofile_number_of_items.number_of_items_max=4361条
        if(number_of_items + load_profile_start_items < number_of_items_max - 1)
        {
            //1
            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data3(number_of_items + load_profile_start_items); //不用从起始条数的下一条开始了
                load_profile_interval_items = load_profile_interval_items - 1;
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_items;
                get_load_profile_read_twice_data3(number_of_items + load_profile_start_items);
                load_profile_interval_items = load_profile_interval_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_items; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(number_of_items + load_profile_start_items + i >= number_of_items_max - 1)
                {
                    break;
                }
                else
                {
                    if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                    {
                        if (load_profile_remain_items == 1)
                        {
                            if((handle_single_load_profile3(number_of_items + load_profile_start_items + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_items = load_profile_interval_items - 1;
                        }
                        else if (load_profile_remain_items >= 2)
                        {
                            if((handle_double_load_profile3(number_of_items + load_profile_start_items + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_items = load_profile_interval_items - 2;
                        }
                    }
                    else
                    {
                        break;
                    }
                }
            }

            for(int i = 1; i < load_profile_interval_items + 1; i += 2)
            {

                load_profile_remain_items = load_profile_interval_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile3(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile3(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }


        } //当前条数+起始条数+1=最大条数 （number_of_items+load_profile_start_items处于倒数第二条）
        else if(number_of_items + load_profile_start_items == number_of_items_max - 1)
        {
            load_profile_remain_items = load_profile_interval_items;

            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data3(1);
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                get_load_profile_read_twice_data3(1);
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile3(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile3(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }
            }


        }
        //number_of_items+load_profile_start_items处于倒数第1条
        else if(number_of_items + load_profile_start_items > number_of_items_max - 1)
        {
            load_profile_start_items = number_of_items + load_profile_start_items - (number_of_items_max - 1);

            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data3(load_profile_start_items);
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_items;
                get_load_profile_read_twice_data3(load_profile_start_items);
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {

                load_profile_remain_items = load_profile_interval_items - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile3(load_profile_start_items + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile3(load_profile_start_items + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }


        }



        flag = 0;
    }


}


void get_load_profile_specify_time3(void)
{

    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }

    //起始年
    uint8_t flash_store_year_start[4] = {DLMS62056_data_read.loadprofile_date_data[0], DLMS62056_data_read.loadprofile_date_data[1], DLMS62056_data_read.loadprofile_date_data[2], DLMS62056_data_read.loadprofile_date_data[3]};
    uint32_t load_profile_start_year = ((flash_store_year_start[0] & 0x7F - 0x30) * 1000) + ((flash_store_year_start[1] & 0x7F - 0x30) * 100) + ((flash_store_year_start[2] & 0x7F - 0x30) * 10) + (flash_store_year_start[3] & 0x7F - 0x30);

    //起始月
    uint8_t flash_store_month_start[2] = {DLMS62056_data_read.loadprofile_date_data[4], DLMS62056_data_read.loadprofile_date_data[5]};
    uint32_t load_profile_start_month = ((flash_store_month_start[0] & 0x7F - 0x30) * 10) +  (flash_store_month_start[1] & 0x7F - 0x30);

    //起始日
    uint8_t flash_store_day_start[2] = {DLMS62056_data_read.loadprofile_date_data[6], DLMS62056_data_read.loadprofile_date_data[7]};
    uint32_t load_profile_start_day = ((flash_store_day_start[0] & 0x7F - 0x30) * 10) +  (flash_store_day_start[1] & 0x7F - 0x30);

    //起始时
    uint8_t flash_store_hour_start[2] = {DLMS62056_data_read.loadprofile_date_data[10], DLMS62056_data_read.loadprofile_date_data[11]};
    uint32_t load_profile_start_hour = ((flash_store_hour_start[0] & 0x7F - 0x30) * 10) +  (flash_store_hour_start[1] & 0x7F - 0x30);

    //起始分
    uint8_t flash_store_minute_start[2] = {DLMS62056_data_read.loadprofile_date_data[12], DLMS62056_data_read.loadprofile_date_data[13]};
    uint32_t load_profile_start_minute = ((flash_store_minute_start[0] & 0x7F - 0x30) * 10) +  (flash_store_minute_start[1] & 0x7F - 0x30);

    //起始节点
    uint32_t load_profile_start_time = load_profile_start_year * 1000000 + load_profile_start_month * 10000 + load_profile_start_day * 100 + load_profile_start_hour * 100 + load_profile_start_minute;

    //截止年
    uint8_t flash_store_year_end[4] = {DLMS62056_data_read.loadprofile_date_data[24], DLMS62056_data_read.loadprofile_date_data[25], DLMS62056_data_read.loadprofile_date_data[26], DLMS62056_data_read.loadprofile_date_data[27]};
    uint32_t load_profile_end_year = ((flash_store_year_end[0] & 0x7F - 0x30) * 1000) + ((flash_store_year_end[1] & 0x7F - 0x30) * 100) + ((flash_store_year_end[2] & 0x7F - 0x30) * 10) + (flash_store_year_end[3] & 0x7F - 0x30);

    //截止月
    uint8_t flash_store_month_end[4] = {DLMS62056_data_read.loadprofile_date_data[28], DLMS62056_data_read.loadprofile_date_data[29]};
    uint32_t load_profile_end_month = ((flash_store_month_end[0] & 0x7F - 0x30) * 10) + (flash_store_month_end[1] & 0x7F - 0x30);

    //截止日
    uint8_t flash_store_day_end[2] = {DLMS62056_data_read.loadprofile_date_data[30], DLMS62056_data_read.loadprofile_date_data[31]};
    uint32_t load_profile_end_day = ((flash_store_day_end[0] & 0x7F - 0x30) * 10) +  (flash_store_day_end[1] & 0x7F - 0x30);

    //截止时
    uint8_t flash_store_hour_end[2] = {DLMS62056_data_read.loadprofile_date_data[34], DLMS62056_data_read.loadprofile_date_data[35]};
    uint32_t load_profile_end_hour = ((flash_store_hour_end[0] & 0x7F - 0x30) * 10) +  (flash_store_hour_end[1] & 0x7F - 0x30);
    //log_print(0X05,"load_profile_end_hour: %d",load_profile_end_hour);

    //截止分
    uint8_t flash_store_minute_end[2] = {DLMS62056_data_read.loadprofile_date_data[36], DLMS62056_data_read.loadprofile_date_data[37]};
    uint32_t load_profile_end_minute = ((flash_store_minute_end[0] & 0x7F - 0x30) * 10) +  (flash_store_minute_end[1] & 0x7F - 0x30);

    //截止节点
    uint32_t load_profile_end_time = load_profile_end_year * 1000000 + load_profile_end_month * 10000 + load_profile_end_day * 100 + load_profile_end_hour * 100 + load_profile_end_minute;
    // log_print(0X05,"load_profile_start_time: %d",load_profile_start_time);
    //	 log_print(0X05,"load_profile_end_time: %d",load_profile_end_time);

    memset(DLMS62056_data_read.loadprofile_date_data, 0, sizeof(DLMS62056_data_read.loadprofile_date_data));
    flag = 1;

    if(number_of_items_max < (load_profile_item_max + 1))
    {
        // 查找起始位置
        loadprofile_start_time_item = binary_search_insert_position(1, number_of_items, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_time_item: %d",loadprofile_start_time_item);

        // 查找截止位置
        loadprofile_end_time_item = binary_search_insert_position(1, number_of_items, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_time_item: %d",loadprofile_end_time_item);

        load_profile_interval_time_items = loadprofile_end_time_item - loadprofile_start_time_item + 1;


        if(loadprofile_start_time_item > number_of_items) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item = 0;
            loadprofile_end_time_item = 0;
            load_profile_interval_time_items = 0;

        }

        if(loadprofile_end_time_item > number_of_items) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item = number_of_items;
            load_profile_interval_time_items = loadprofile_end_time_item  - loadprofile_start_time_item + 1;

        }

        load_profile_start_index = loadprofile_start_time_item;
        load_profile_end_index = loadprofile_end_time_item;

        //1
        if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
        {
            get_load_profile_read_once_data3(loadprofile_start_time_item);
        }
        else if (load_profile_interval_time_items >= 2)     //先读取两条
        {
            load_profile_remain_items = load_profile_interval_time_items;
            get_load_profile_read_twice_data3(loadprofile_start_time_item);
        }

        uint8_t time_out_cout = 0;

        for (int i = 2; i < load_profile_interval_time_items; i += 2)
        {
            load_profile_remain_items = load_profile_interval_time_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {
                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile3(loadprofile_start_time_item + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile3(loadprofile_start_time_item + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;

    }
    else  //数据满了
    {
        //loadprofile_start_time_item与loadprofile_start_item起始点不一样
        // 重新查找起始位置
        loadprofile_start_time_item2 = binary_search_insert_position(number_of_items + 1, number_of_items_max - 1, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_index: %d",loadprofile_start_index);
        // 重新查找截止位置
        loadprofile_end_time_item2 = binary_search_insert_position(number_of_items + 1, number_of_items_max - 1, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_index: %d",loadprofile_end_index);
        load_profile_interval_time_items2 = loadprofile_end_time_item2 - loadprofile_start_time_item2;
        //第一种情况：起始条数小于最大条数 //此时间隔条数应该减1，因为比如当前条数是5，截止条数是10，应该去除当前的第五条，从第六条开始，即是5+（10-5）=10，不应该5+（10+1-5）=11
        // 此时flash_MainData.loadprofile_number_of_items.number_of_items_max=4361条

        if(loadprofile_start_time_item2 > number_of_items_max - 1) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item2 = 0;
            loadprofile_end_time_item2 = 0;
            load_profile_interval_time_items2 = 0;

        }

        if(loadprofile_end_time_item2 > number_of_items_max - 1) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item2 = number_of_items_max - 1;
            load_profile_interval_time_items2 = loadprofile_end_time_item2  - loadprofile_start_time_item2 + 1;

        }



        // 从新查找起始位置（1到number_of_items查询的占多少条）
        loadprofile_start_time_item1 = binary_search_insert_position(1, number_of_items, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_index: %d",loadprofile_start_index);
        // 从新查找截止位置
        loadprofile_end_time_item1 = binary_search_insert_position(1, number_of_items, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_index: %d",loadprofile_end_index);
        load_profile_interval_time_items1 = loadprofile_end_time_item1 - loadprofile_start_time_item1;

        if(loadprofile_start_time_item1 > number_of_items) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item1 = 0;
            loadprofile_end_time_item1 = 0;
            load_profile_interval_time_items1 = 0;

        }

        if(loadprofile_end_time_item1 > number_of_items) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item1 = number_of_items;
            load_profile_interval_time_items1 = loadprofile_end_time_item1  - loadprofile_start_time_item1 + 1;

        }

        load_profile_start_index = loadprofile_start_time_item2 - number_of_items;
        load_profile_end_index = load_profile_start_index + load_profile_interval_time_items1;

        load_profile_interval_time_items = load_profile_interval_time_items1 + load_profile_interval_time_items2;

        if(loadprofile_start_time_item2 < number_of_items_max - 1)
        {

            //1
            if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data3(loadprofile_start_time_item2 + 1);
                load_profile_interval_time_items = load_profile_interval_time_items - 1;
            }
            else if (load_profile_interval_time_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_time_items;
                get_load_profile_read_twice_data3(loadprofile_start_time_item2 + 1);
                load_profile_interval_time_items = load_profile_interval_time_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_time_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_time_items; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(loadprofile_start_time_item2 + i >= number_of_items_max - 1) //此时不用考虑i=3，小于4的情况
                {
                    break;
                }
                else
                {
                    if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                    {
                        if (load_profile_remain_items == 1)
                        {
                            if((handle_single_load_profile3(loadprofile_start_time_item2 + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_time_items = load_profile_interval_time_items - 1;
                        }
                        else if (load_profile_remain_items >= 2)
                        {
                            if((handle_double_load_profile3(loadprofile_start_time_item2 + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_time_items = load_profile_interval_time_items - 2;
                        }
                    }
                    else
                    {
                        break;
                    }
                }

            }

            for(int i = 1; i < load_profile_interval_time_items + 1; i += 2)
            {

                load_profile_remain_items = load_profile_interval_time_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile3(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile3(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }



        } //起始条数=最大条数 （number_of_items+loadprofile_start_time_item处于倒数第二条）
        else if(loadprofile_start_time_item2 == number_of_items_max - 1)
        {
            if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数loadprofile_start_time_item开始
            {
                get_load_profile_read_once_data3(loadprofile_start_time_item1);
                load_profile_interval_time_items = load_profile_interval_time_items - 1;
            }
            else if (load_profile_interval_time_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_time_items;
                get_load_profile_read_twice_data3(loadprofile_start_time_item1);
                load_profile_interval_time_items = load_profile_interval_time_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_time_items + 2; i += 2)
            {
                load_profile_remain_items = load_profile_interval_time_items + 2 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile3(loadprofile_start_time_item1 + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile3(loadprofile_start_time_item1 + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }
            }


        }




        flag = 0;
    }

}



//********************************4********************************
void get_load_profile_all_items4(void)
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }

    flag = 1;

    if(number_of_items_max < (load_profile_item_max + 1))
    {
        if (number_of_items == 1)    //只有一条
        {
            get_load_profile_read_once_data4(1);
        }
        else if (number_of_items >= 2)     //先读取两条
        {
            load_profile_remain_items = number_of_items;
            get_load_profile_read_twice_data4(1);
        }

        uint8_t time_out_cout = 0;

        for (int i = 2; i < number_of_items; i += 2)
        {

            load_profile_remain_items = number_of_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {
                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile4(i + 1)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile4(i + 1)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;
        load_profile_start_index = 1;
        load_profile_end_index = number_of_items;

    }

    else //已经存完
    {
        load_profile_start_index = 1;
        load_profile_end_index = number_of_items_max - 1;

        //当前的items在第一条和倒数第二条之间
        if(number_of_items + 1 < number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data4(number_of_items + 1);
            uint8_t time_out_cout = 0;

            for(int i = number_of_items + 2; i < number_of_items_max - 2; i += 2) //number_of_items_max-2的目的是防止 handle_double_load_profile(i+1);越界
            {
                load_profile_remain_items = number_of_items_max; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile4(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile4(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }

            for(int i = 1; i < number_of_items + 1; i += 2)
            {

                load_profile_remain_items = number_of_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile4(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile4(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }

            flag = 0;
        }

        //当前的items在倒数第2条            //flash_MainData.loadprofile_number_of_items.number_of_items_max=4361
        else if(number_of_items + 1 == number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data4(number_of_items + 1);
            uint8_t time_out_cout = 0;

            for(int i = 2; i < number_of_items + 1; i += 2)
            {
                load_profile_remain_items = number_of_items + 1 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile4(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile4(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }


            }


            flag = 0;
        }
        //当前的items在倒数第1条
        else if(number_of_items + 1 > number_of_items_max - 1)
        {
            load_profile_remain_items = number_of_items_max;
            get_load_profile_read_twice_data4(1);
            uint8_t time_out_cout = 0;

            for(int i = 2; i < number_of_items + 1; i += 2)
            {
                load_profile_remain_items = number_of_items_max - 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile4(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile4(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }

            flag = 0;

        }


    }
}


void get_load_profile_specify_items4(void)
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }

    int load_profile_start_items = 0;
    int load_profile_end_items = 0;
    int load_profile_interval_items = 0;


    uint8_t start_number[5] = {DLMS62056_data_read.loadprofile_item_data[0], DLMS62056_data_read.loadprofile_item_data[1], DLMS62056_data_read.loadprofile_item_data[2], DLMS62056_data_read.loadprofile_item_data[3], DLMS62056_data_read.loadprofile_item_data[4]};
    load_profile_start_items = ((start_number[0] & 0x7F - 0x30) * 10000) + ((start_number[1] & 0x7F - 0x30) * 1000) + ((start_number[2] & 0x7F - 0x30) * 100) + ((start_number[3] & 0x7F - 0x30) * 10) + (start_number[4] & 0x7F - 0x30);

    uint8_t end_number[5] = {DLMS62056_data_read.loadprofile_item_data[5], DLMS62056_data_read.loadprofile_item_data[6], DLMS62056_data_read.loadprofile_item_data[7], DLMS62056_data_read.loadprofile_item_data[8], DLMS62056_data_read.loadprofile_item_data[9]};
    load_profile_end_items = ((end_number[0] & 0x7F - 0x30) * 10000) + ((end_number[1] & 0x7F - 0x30) * 1000) + ((end_number[2] & 0x7F - 0x30) * 100) + ((end_number[3] & 0x7F - 0x30) * 10) + (end_number[4] & 0x7F - 0x30);

    load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;



    flag = 1;

    //4360条数据还没有存完
    if(number_of_items_max < (load_profile_item_max + 1))
    {
        if(load_profile_start_items > number_of_items) //如果起始条数大于终止条数
        {
            load_profile_start_items = 0;
            load_profile_end_items = 0;
            load_profile_interval_items = 0;

        }

        if(load_profile_end_items > number_of_items) //如果终止条数大于终止条数
        {
            load_profile_end_items = number_of_items;
            load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;

        }

        load_profile_remain_items = load_profile_interval_items;

        //1
        if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
        {
            get_load_profile_read_once_data4(load_profile_start_items);
        }
        else if (load_profile_interval_items >= 2)     //先读取两条
        {
            get_load_profile_read_twice_data4(load_profile_start_items);

        }

        uint8_t time_out_cout = 0;

        for (int i = 2; i < load_profile_interval_items; i += 2)
        {

            load_profile_remain_items = load_profile_interval_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {
                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile4(load_profile_start_items + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile4(load_profile_start_items + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;
        load_profile_start_index = load_profile_start_items;
        load_profile_end_index = load_profile_end_items;

    }
    else  //4360条数已经存完 从起始条数的下一条开始
    {
        if(load_profile_start_items > number_of_items_max - 1) //如果起始条数大于终止条数
        {
            load_profile_start_items = 0;
            load_profile_end_items = 0;
            load_profile_interval_items = 0;

        }

        if(load_profile_end_items > number_of_items_max - 1) //如果终止条数大于终止条数
        {
            load_profile_end_items = number_of_items_max - 1;
            load_profile_interval_items = load_profile_end_items  - load_profile_start_items + 1;

        }

        load_profile_start_index = load_profile_start_items;
        load_profile_end_index = load_profile_end_items;

        //第一种情况：如果当前条数加上起始条数小于最大条数 //此时间隔条数应该减1，因为比如当前条数是5，截止条数是10，应该去除当前的第五条，从第六条开始，即是5+（10-5）=10，不应该5+（10+1-5）=11
        // 此时flash_MainData.loadprofile_number_of_items.number_of_items_max=4361条
        if(number_of_items + load_profile_start_items < number_of_items_max - 1)
        {
            //1
            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data4(number_of_items + load_profile_start_items); //不用从起始条数的下一条开始了
                load_profile_interval_items = load_profile_interval_items - 1;
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_items;
                get_load_profile_read_twice_data4(number_of_items + load_profile_start_items);
                load_profile_interval_items = load_profile_interval_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_items; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(number_of_items + load_profile_start_items + i >= number_of_items_max - 1)
                {
                    break;
                }
                else
                {
                    if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                    {
                        if (load_profile_remain_items == 1)
                        {
                            if((handle_single_load_profile4(number_of_items + load_profile_start_items + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_items = load_profile_interval_items - 1;
                        }
                        else if (load_profile_remain_items >= 2)
                        {
                            if((handle_double_load_profile4(number_of_items + load_profile_start_items + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_items = load_profile_interval_items - 2;
                        }
                    }
                    else
                    {
                        break;
                    }
                }
            }

            for(int i = 1; i < load_profile_interval_items + 1; i += 2)
            {

                load_profile_remain_items = load_profile_interval_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile4(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile4(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }


        } //当前条数+起始条数+1=最大条数 （number_of_items+load_profile_start_items处于倒数第二条）
        else if(number_of_items + load_profile_start_items == number_of_items_max - 1)
        {
            load_profile_remain_items = load_profile_interval_items;

            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data4(1);
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                get_load_profile_read_twice_data4(1);
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile4(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile4(i + 1)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }
            }


        }
        //number_of_items+load_profile_start_items处于倒数第1条
        else if(number_of_items + load_profile_start_items > number_of_items_max - 1)
        {
            load_profile_start_items = number_of_items + load_profile_start_items - (number_of_items_max - 1);

            if (load_profile_interval_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data4(load_profile_start_items);
            }
            else if (load_profile_interval_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_items;
                get_load_profile_read_twice_data4(load_profile_start_items);
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_items; i += 2)
            {

                load_profile_remain_items = load_profile_interval_items - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile4(load_profile_start_items + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile4(load_profile_start_items + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }



            }


        }



        flag = 0;
    }


}


void get_load_profile_specify_time4(void)
{
    FLASH_DataLayer_operation(flash_MAINDATA_READ, DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
    number_of_items = flash_MainData.loadprofile_number_of_items.number_of_items;
    number_of_items_max = flash_MainData.loadprofile_number_of_items.number_of_items_max;

    if(number_of_items_max == 0) //没有数据 ，直接返回
    {
        outputVariableData(NULL, 0);
        return;
    }

    //起始年
    uint8_t flash_store_year_start[4] = {DLMS62056_data_read.loadprofile_date_data[0], DLMS62056_data_read.loadprofile_date_data[1], DLMS62056_data_read.loadprofile_date_data[2], DLMS62056_data_read.loadprofile_date_data[3]};
    uint32_t load_profile_start_year = ((flash_store_year_start[0] & 0x7F - 0x30) * 1000) + ((flash_store_year_start[1] & 0x7F - 0x30) * 100) + ((flash_store_year_start[2] & 0x7F - 0x30) * 10) + (flash_store_year_start[3] & 0x7F - 0x30);

    //起始月
    uint8_t flash_store_month_start[2] = {DLMS62056_data_read.loadprofile_date_data[4], DLMS62056_data_read.loadprofile_date_data[5]};
    uint32_t load_profile_start_month = ((flash_store_month_start[0] & 0x7F - 0x30) * 10) +  (flash_store_month_start[1] & 0x7F - 0x30);

    //起始日
    uint8_t flash_store_day_start[2] = {DLMS62056_data_read.loadprofile_date_data[6], DLMS62056_data_read.loadprofile_date_data[7]};
    uint32_t load_profile_start_day = ((flash_store_day_start[0] & 0x7F - 0x30) * 10) +  (flash_store_day_start[1] & 0x7F - 0x30);

    //起始时
    uint8_t flash_store_hour_start[2] = {DLMS62056_data_read.loadprofile_date_data[10], DLMS62056_data_read.loadprofile_date_data[11]};
    uint32_t load_profile_start_hour = ((flash_store_hour_start[0] & 0x7F - 0x30) * 10) +  (flash_store_hour_start[1] & 0x7F - 0x30);

    //起始分
    uint8_t flash_store_minute_start[2] = {DLMS62056_data_read.loadprofile_date_data[12], DLMS62056_data_read.loadprofile_date_data[13]};
    uint32_t load_profile_start_minute = ((flash_store_minute_start[0] & 0x7F - 0x30) * 10) +  (flash_store_minute_start[1] & 0x7F - 0x30);

    //起始节点
    uint32_t load_profile_start_time = load_profile_start_year * 1000000 + load_profile_start_month * 10000 + load_profile_start_day * 100 + load_profile_start_hour * 100 + load_profile_start_minute;

    //截止年
    uint8_t flash_store_year_end[4] = {DLMS62056_data_read.loadprofile_date_data[24], DLMS62056_data_read.loadprofile_date_data[25], DLMS62056_data_read.loadprofile_date_data[26], DLMS62056_data_read.loadprofile_date_data[27]};
    uint32_t load_profile_end_year = ((flash_store_year_end[0] & 0x7F - 0x30) * 1000) + ((flash_store_year_end[1] & 0x7F - 0x30) * 100) + ((flash_store_year_end[2] & 0x7F - 0x30) * 10) + (flash_store_year_end[3] & 0x7F - 0x30);

    //截止月
    uint8_t flash_store_month_end[4] = {DLMS62056_data_read.loadprofile_date_data[28], DLMS62056_data_read.loadprofile_date_data[29]};
    uint32_t load_profile_end_month = ((flash_store_month_end[0] & 0x7F - 0x30) * 10) + (flash_store_month_end[1] & 0x7F - 0x30);

    //截止日
    uint8_t flash_store_day_end[2] = {DLMS62056_data_read.loadprofile_date_data[30], DLMS62056_data_read.loadprofile_date_data[31]};
    uint32_t load_profile_end_day = ((flash_store_day_end[0] & 0x7F - 0x30) * 10) +  (flash_store_day_end[1] & 0x7F - 0x30);

    //截止时
    uint8_t flash_store_hour_end[2] = {DLMS62056_data_read.loadprofile_date_data[34], DLMS62056_data_read.loadprofile_date_data[35]};
    uint32_t load_profile_end_hour = ((flash_store_hour_end[0] & 0x7F - 0x30) * 10) +  (flash_store_hour_end[1] & 0x7F - 0x30);
    //log_print(0X05,"load_profile_end_hour: %d",load_profile_end_hour);

    //截止分
    uint8_t flash_store_minute_end[2] = {DLMS62056_data_read.loadprofile_date_data[36], DLMS62056_data_read.loadprofile_date_data[37]};
    uint32_t load_profile_end_minute = ((flash_store_minute_end[0] & 0x7F - 0x30) * 10) +  (flash_store_minute_end[1] & 0x7F - 0x30);

    //截止节点
    uint32_t load_profile_end_time = load_profile_end_year * 1000000 + load_profile_end_month * 10000 + load_profile_end_day * 100 + load_profile_end_hour * 100 + load_profile_end_minute;
    // log_print(0X05,"load_profile_start_time: %d",load_profile_start_time);
    //	 log_print(0X05,"load_profile_end_time: %d",load_profile_end_time);

    memset(DLMS62056_data_read.loadprofile_date_data, 0, sizeof(DLMS62056_data_read.loadprofile_date_data));
    flag = 1;

    if(number_of_items_max < (load_profile_item_max + 1))
    {
        // 查找起始位置
        loadprofile_start_time_item = binary_search_insert_position(1, number_of_items, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_time_item: %d",loadprofile_start_time_item);

        // 查找截止位置
        loadprofile_end_time_item = binary_search_insert_position(1, number_of_items, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_time_item: %d",loadprofile_end_time_item);

        load_profile_interval_time_items = loadprofile_end_time_item - loadprofile_start_time_item + 1;


        if(loadprofile_start_time_item > number_of_items) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item = 0;
            loadprofile_end_time_item = 0;
            load_profile_interval_time_items = 0;

        }

        if(loadprofile_end_time_item > number_of_items) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item = number_of_items;
            load_profile_interval_time_items = loadprofile_end_time_item  - loadprofile_start_time_item + 1;

        }

        load_profile_start_index = loadprofile_start_time_item;
        load_profile_end_index = loadprofile_end_time_item;

        //1
        if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
        {
            get_load_profile_read_once_data4(loadprofile_start_time_item);
        }
        else if (load_profile_interval_time_items >= 2)     //先读取两条
        {
            load_profile_remain_items = load_profile_interval_time_items;
            get_load_profile_read_twice_data4(loadprofile_start_time_item);
        }

        uint8_t time_out_cout = 0;

        for (int i = 2; i < load_profile_interval_time_items; i += 2)
        {
            load_profile_remain_items = load_profile_interval_time_items - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

            if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
            {
                if (load_profile_remain_items == 1)
                {
                    if((handle_single_load_profile4(loadprofile_start_time_item + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
                else if (load_profile_remain_items >= 2)
                {
                    if((handle_double_load_profile4(loadprofile_start_time_item + i)) == 1)
                    {
                        time_out_cout = 0;
                    }
                    else
                    {
                        if(time_out_cout >= 5)
                        {
                            break;
                        }
                        else
                        {
                            i -= 2;
                            time_out_cout++;
                        }

                    }

                    WDT_Clear();
                }
            }
            else
            {
                break;
            }
        }

        flag = 0;

    }
    else  //数据满了
    {
        //loadprofile_start_time_item与loadprofile_start_item起始点不一样
        // 重新查找起始位置
        loadprofile_start_time_item2 = binary_search_insert_position(number_of_items + 1, number_of_items_max - 1, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_index: %d",loadprofile_start_index);
        // 重新查找截止位置
        loadprofile_end_time_item2 = binary_search_insert_position(number_of_items + 1, number_of_items_max - 1, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_index: %d",loadprofile_end_index);
        load_profile_interval_time_items2 = loadprofile_end_time_item2 - loadprofile_start_time_item2;
        //第一种情况：起始条数小于最大条数 //此时间隔条数应该减1，因为比如当前条数是5，截止条数是10，应该去除当前的第五条，从第六条开始，即是5+（10-5）=10，不应该5+（10+1-5）=11
        // 此时flash_MainData.loadprofile_number_of_items.number_of_items_max=4361条

        if(loadprofile_start_time_item2 > number_of_items_max - 1) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item2 = 0;
            loadprofile_end_time_item2 = 0;
            load_profile_interval_time_items2 = 0;

        }

        if(loadprofile_end_time_item2 > number_of_items_max - 1) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item2 = number_of_items_max - 1;
            load_profile_interval_time_items2 = loadprofile_end_time_item2  - loadprofile_start_time_item2 + 1;

        }



        // 从新查找起始位置（1到number_of_items查询的占多少条）
        loadprofile_start_time_item1 = binary_search_insert_position(1, number_of_items, load_profile_start_time);
        //log_print(0X05,"loadprofile_start_index: %d",loadprofile_start_index);
        // 从新查找截止位置
        loadprofile_end_time_item1 = binary_search_insert_position(1, number_of_items, load_profile_end_time);
        //log_print(0X05,"loadprofile_end_index: %d",loadprofile_end_index);
        load_profile_interval_time_items1 = loadprofile_end_time_item1 - loadprofile_start_time_item1;

        if(loadprofile_start_time_item1 > number_of_items) //如果起始条数大于终止条数
        {
            loadprofile_start_time_item1 = 0;
            loadprofile_end_time_item1 = 0;
            load_profile_interval_time_items1 = 0;

        }

        if(loadprofile_end_time_item1 > number_of_items) //如果终止条数大于终止条数
        {
            loadprofile_end_time_item1 = number_of_items;
            load_profile_interval_time_items1 = loadprofile_end_time_item1  - loadprofile_start_time_item1 + 1;

        }

        load_profile_start_index = loadprofile_start_time_item2 - number_of_items;
        load_profile_end_index = load_profile_start_index + load_profile_interval_time_items1;

        load_profile_interval_time_items = load_profile_interval_time_items1 + load_profile_interval_time_items2;

        if(loadprofile_start_time_item2 < number_of_items_max - 1)
        {

            //1
            if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数load_profile_start_items开始
            {
                get_load_profile_read_once_data4(loadprofile_start_time_item2 + 1);
                load_profile_interval_time_items = load_profile_interval_time_items - 1;
            }
            else if (load_profile_interval_time_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_time_items;
                get_load_profile_read_twice_data4(loadprofile_start_time_item2 + 1);
                load_profile_interval_time_items = load_profile_interval_time_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_time_items; i += 2)
            {
                load_profile_remain_items = load_profile_interval_time_items; //load_profile_remain_items =300的目的是，此时剩余条数不能为1或者2，因为数据还没有完，就以A9 03结尾了

                if(loadprofile_start_time_item2 + i >= number_of_items_max - 1) //此时不用考虑i=3，小于4的情况
                {
                    break;
                }
                else
                {
                    if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                    {
                        if (load_profile_remain_items == 1)
                        {
                            if((handle_single_load_profile4(loadprofile_start_time_item2 + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_time_items = load_profile_interval_time_items - 1;
                        }
                        else if (load_profile_remain_items >= 2)
                        {
                            if((handle_double_load_profile4(loadprofile_start_time_item2 + i)) == 1)
                            {
                                time_out_cout = 0;
                            }
                            else
                            {
                                if(time_out_cout >= 5)
                                {
                                    break;
                                }
                                else
                                {
                                    i -= 2;
                                    time_out_cout++;
                                }

                            }

                            WDT_Clear();
                            load_profile_interval_time_items = load_profile_interval_time_items - 2;
                        }
                    }
                    else
                    {
                        break;
                    }
                }

            }

            for(int i = 1; i < load_profile_interval_time_items + 1; i += 2)
            {

                load_profile_remain_items = load_profile_interval_time_items + 1 - i;

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile4(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile4(i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }

            }



        } //起始条数=最大条数 （number_of_items+loadprofile_start_time_item处于倒数第二条）
        else if(loadprofile_start_time_item2 == number_of_items_max - 1)
        {
            if (load_profile_interval_time_items == 1)  //只有一条  //从起始条数loadprofile_start_time_item开始
            {
                get_load_profile_read_once_data4(loadprofile_start_time_item1);
                load_profile_interval_time_items = load_profile_interval_time_items - 1;
            }
            else if (load_profile_interval_time_items >= 2)     //先读取两条
            {
                load_profile_remain_items = load_profile_interval_time_items;
                get_load_profile_read_twice_data4(loadprofile_start_time_item1);
                load_profile_interval_time_items = load_profile_interval_time_items - 2;
            }

            uint8_t time_out_cout = 0;

            for(int i = 2; i < load_profile_interval_time_items + 2; i += 2)
            {
                load_profile_remain_items = load_profile_interval_time_items + 2 - i; //比如现在第5条，则load_profile_remain_items=5-2=3，需要再写三条，3，4，5

                if(load_profile_remain_items == 1 || load_profile_remain_items >= 2)
                {
                    if (load_profile_remain_items == 1)
                    {
                        if((handle_single_load_profile4(loadprofile_start_time_item1 + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                    else if (load_profile_remain_items >= 2)
                    {
                        if((handle_double_load_profile4(loadprofile_start_time_item1 + i)) == 1)
                        {
                            time_out_cout = 0;
                        }
                        else
                        {
                            if(time_out_cout >= 5)
                            {
                                break;
                            }
                            else
                            {
                                i -= 2;
                                time_out_cout++;
                            }

                        }

                        WDT_Clear();
                    }
                }
                else
                {
                    break;
                }
            }


        }

        flag = 0;
    }

}


uint16_t test_count = 0;

//loadprofile定时任务
//void loadprofile_process(void){
//	if(test_count > 2){
//		return ;
//	}
//	if ( PMU_GetVDCINDropStatus() == 0 &&  SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0) {
//		if (uw_Delay_flash_data_storage_1ms == 0) {
//                WDT_Clear();
//                loadprofile_data_storage();
//                uw_Delay_flash_data_storage_1ms = 5000; //15分钟900000
//								test_count++;
//            }
//	}
//}



