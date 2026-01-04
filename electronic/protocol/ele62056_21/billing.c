#include "main.h"


//void billing_data_reset() //15000-25000
//{
//	   
//	     memset(&MainData.billing_index, 0, sizeof(MainData.billing_index));
//       DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_billing_index);
//				 uint8_t billing_data[500] = {0};
//				int offset = 0;
//				WDT_Clear();
//				for(int i = 0; i < 20; i++)
//				{
//					eeprom_write(BILLING_ADDR + offset , billing_data , 500 );
//					offset += 500;
//					WDT_Clear();
//				}
//			
//			
//}

//billing_config默认配置初始化
bool billing_default_config_init(void){
	                     memset(&MainData.billing_index,0,sizeof(MainData.billing_index));
											 DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_billing_index);
										   DataLayer_operation(MAINDATA_READ,DATALAYER_OPERATION_billing_index);
	                    memset(&MainData.billing_configure.billing_configure_data,0,sizeof(MainData.billing_configure.billing_configure_data));
											uint8_t billing_configure_init[billing_data_max_size] = {0x30,0x30,0x30,0xB8,0x30,0x30,0x30,0x30,0x30,0xB1,0x30,0x30,0x30,0x30,0xC6,0xC6,0x30,0xB2,0x30,0x30,0x30,0x30,
												                                     0x30,0x30,0x30,0x33,0x30,0xB1,0x30,0x30,0x30,0xB1,0x30,0xB8,0x30,0x30,0xC6,0xC6,0x30,0xB2,0x30,0x30,0x30,0x30,
											                                       0x30,0x30,0x30,0x33,0x30,0xB1,0x30,0x30,0x30,0xB2,0x30,0xB8,0x30,0x30,0xC6,0xC6,0x30,0xB2,0x30,0x30,0x30,0x30,
											                                       0x30,0x30,0x30,0x33,0x30,0xB1,0x30,0x30,0x30,0x33,0x30,0xB8,0x30,0x30,0xC6,0xC6,0x30,0xB2,0x30,0x30,0x30,0x30,
											                                       0x30,0x30,0x30,0x33,0x30,0xB1,0x30,0x30,0x30,0xB4,0x30,0xB8,0x30,0x30,0xC6,0xC6,0x30,0xB2,0x30,0x30,0x30,0x30,
											                                       0x30,0x30,0x30,0xB4,0x30,0xB1,0x30,0x30,0x30,0xB1,0x30,0x36,0x30,0x30,0xC6,0xC6,0x30,0xB2,0x30,0x30,0x30,0x30, 
                                                             0x30,0x30,0x30,0xB4,0x30,0xB1,0x30,0x30,0x30,0xB1,0x30,0x36,0x30,0x30,0xC6,0xC6,0x30,0x35,0x30,0x30,0x30,0x30,
											                                       0x30,0x30,0x30,0xB4,0x30,0xB1,0x30,0x30,0x30,0xB2,0x30,0x36,0x30,0x30,0xC6,0xC6,0x30,0xB2,0x30,0x30,0x30,0x30, 
                                                             0x30,0x30,0x30,0xB4,0x30,0xB1,0x30,0x30,0x30,0xB2,0x30,0x36,0x30,0x30,0xC6,0xC6,0x30,0x35,0x30,0x30,0x30,0x30,
																														 0x30,0x30,0x30,0xB4,0x30,0xB1,0x30,0x30,0x30,0x33,0x30,0x36,0x30,0x30,0xC6,0xC6,0x30,0xB2,0x30,0x30,0x30,0x30,
																														 0x30,0x30,0x30,0xB4,0x30,0xB1,0x30,0x30,0x30,0x33,0x30,0x36,0x30,0x30,0xC6,0xC6,0x30,0x35,0x30,0x30,0x30,0x30,
																														 0x30,0x30,0x30,0xB4,0x30,0xB1,0x30,0x30,0x30,0xB4,0x30,0x36,0x30,0x30,0xC6,0xC6,0x30,0xB2,0x30,0x30,0x30,0x30,
																														 0x30,0x30,0x30,0xB4,0x30,0xB1,0x30,0x30,0x30,0xB4,0x30,0x36,0x30,0x30,0xC6,0xC6,0x30,0x35,0x30,0x30,0x30,0x30,'\0'};
	memcpy(&MainData.billing_configure.billing_configure_data,&billing_configure_init[0],billing_data_max_size);
	free(billing_configure_init);		
													
	WDT_Clear();
	DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_Billing_configure);
	WDT_Clear();
	DataLayer_operation(MAINDATA_READ,DATALAYER_OPERATION_Billing_configure);
	
	if(MainData.billing_configure.billing_configure_data[0] == 0x30 
		&& MainData.billing_configure.billing_configure_data[285] == 0x30){
		return true;
	}else{
		return false;
	}
}



// 存储数据到 EEPROM
void billing_store_data_write_to_eeprom(uint8_t num, uint8_t *data, uint8_t data_len, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
//    uint16_t eeprom_address = eeprom_base_addr + (num - 1) * subregion_size;
		uint16_t eeprom_address = eeprom_base_addr + num * subregion_size;
    DataLayer_storage_write(eeprom_address, data, data_len);
//		uint8_t buf[24];
//		uint8_t buf1[2] = {0x0A,0x0D};
	
		//DataLayer_storage_read(eeprom_address,buf,data_len);
//		uart0_SendBuf(buf,data_len);
//		uart0_SendBuf(buf1,data_len);
		
//		log_print2(0X05,"%d,",eeprom_base_addr);
//		for(int i=0;i<data_len;i++){
//			log_print2(0X05,"%02X ",buf[i]);
//			
//		}
//	  uart1_SendData('\r');
//    uart1_SendData('\n');
}


void date_time_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
	  transfer_time_2_str();
	  int hour = hex_to_decimal(MainData.end_of_billing.end_of_billing_data[10],MainData.end_of_billing.end_of_billing_data[11]);//小时
		int day = hex_to_decimal(MainData.end_of_billing.end_of_billing_data[6],MainData.end_of_billing.end_of_billing_data[7]);//天
//		log_print2(0X05,"hour:%d",hour);
//		uart1_SendData('\r');
//    uart1_SendData('\n');
	  uint8_t settle_hour[3]={0};
		uint8_t settle_day[3]={0};
    if(hour >=0 && hour<=23){
				char hex_str60[3]; // 存储转换后的十六进制字符串
				sprintf(hex_str60, "%02X", hour); // 将十进制数转换为四位十六进制字符串  "14"	
				
				WDT_Clear();
				for (int i = 0; i < strlen(hex_str60); i++) 
				{
							// 将十六进制字符转换为对应的 ASCII 码  30 45
							settle_hour[i] = (uint8_t)hex_str60[i];
				}
				WDT_Clear();
		}	
		
		if(day >=1 && day<=31){
				char hex_str60[3]; // 存储转换后的十六进制字符串
				sprintf(hex_str60, "%02X", day); // 将十进制数转换为四位十六进制字符串  "14"	
				
				WDT_Clear();
				for (int i = 0; i < strlen(hex_str60); i++) 
				{
							// 将十六进制字符转换为对应的 ASCII 码  30 45
							settle_day[i] = (uint8_t)hex_str60[i];
				}
				WDT_Clear();
		}	
    uint8_t maxdemand_date_time_data[24] ={tm_year[0],tm_year[1],tm_year[2],tm_year[3],tm_month[0],tm_month[1],settle_day[0],settle_day[1],
						                              0x30,0xB1,settle_hour[0],settle_hour[1],0x30,0x30,0x30,0x30,
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
    for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
        billing_store_data_t->billing_data[*billing_data_size] = maxdemand_date_time_data[n];
    }
    //uart0_SendBuf(billing_store_data_t->billing_data,24);
		//log_print2(0X05,"data_size:%d",*billing_data_size);
    // 确保数据长度匹配
    if (*billing_data_size == 24) {
        billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
    }
		memset(billing_store_data_t->billing_data, 0,24);
}



void positive_active_max_demand_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
	        MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
					DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
					int positive_active_max_demand_int = maximum_demand_power_data.total_power.MD/100;
					uint8_t positive_active_max_demand_data[8];
					char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'

					// 将整数转换为十六进制字符串
					sprintf(hex_string, "%08X", positive_active_max_demand_int);

					// 将十六进制字符串转换为字节数组
					for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
							positive_active_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
					}

					for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
							billing_store_data_t->billing_data[*billing_data_size] = positive_active_max_demand_data[n];
					}
					//uart0_SendBuf(billing_store_data_t->billing_data,24);
					// 确保数据长度匹配
					if (*billing_data_size == 8) {
							billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
					}
					memset(billing_store_data_t->billing_data, 0,8);
}


void positive_active_max_demand_time_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
	             MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	             DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
               max_demand_transfer_time(maximum_demand_power_data.total_power.year,maximum_demand_power_data.total_power.month,
							                          maximum_demand_power_data.total_power.day,maximum_demand_power_data.total_power.hour,
							                          maximum_demand_power_data.total_power.minute,maximum_demand_power_data.total_power.second);
	             uint8_t positive_active_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_active_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}


void positive_active_max_demand_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
								int positive_active_T1_max_demand_int = maximum_demand_power_data.total_power_r1.MD/100;;  // 示例数据
	              uint8_t positive_active_T1_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_T1_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_T1_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_active_T1_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void positive_active_max_demand_time_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r1.year,maximum_demand_power_data.total_power_r1.month,
								                         maximum_demand_power_data.total_power_r1.day,maximum_demand_power_data.total_power_r1.hour,
								                         maximum_demand_power_data.total_power_r1.minute,maximum_demand_power_data.total_power_r1.second);
	              uint8_t positive_active_T1_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_active_T1_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}

void positive_active_max_demand_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
								int positive_active_T2_max_demand_int = maximum_demand_power_data.total_power_r2.MD/100;;  // 示例数据
	              uint8_t positive_active_T2_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_T2_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_T2_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_active_T2_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void positive_active_max_demand_time_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                 
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r2.year,maximum_demand_power_data.total_power_r2.month,
								                         maximum_demand_power_data.total_power_r2.day,maximum_demand_power_data.total_power_r2.hour,
								                         maximum_demand_power_data.total_power_r2.minute,maximum_demand_power_data.total_power_r2.second);
	              uint8_t positive_active_T2_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_active_T2_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}




void positive_active_max_demand_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
								int positive_active_T3_max_demand_int = maximum_demand_power_data.total_power_r3.MD/100;;  // 示例数据
	              uint8_t positive_active_T3_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_T3_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_T3_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_active_T3_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void positive_active_max_demand_time_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r3.year,maximum_demand_power_data.total_power_r3.month,
								                         maximum_demand_power_data.total_power_r3.day,maximum_demand_power_data.total_power_r3.hour,
								                         maximum_demand_power_data.total_power_r3.minute,maximum_demand_power_data.total_power_r3.second);
	              uint8_t positive_active_T3_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_active_T3_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}





void positive_active_max_demand_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
								int positive_active_T4_max_demand_int = maximum_demand_power_data.total_power_r4.MD/100;;  // 示例数据
	              uint8_t positive_active_T4_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_T4_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_T4_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_active_T4_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void positive_active_max_demand_time_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	               MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r4.year,maximum_demand_power_data.total_power_r4.month,
								                         maximum_demand_power_data.total_power_r4.day,maximum_demand_power_data.total_power_r4.hour,
								                         maximum_demand_power_data.total_power_r4.minute,maximum_demand_power_data.total_power_r4.second);
	              uint8_t positive_active_T4_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_active_T4_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}

void opositive_active_max_demand_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                 MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
								 int opositive_active_max_demand_int = maximum_demand_power_data.total_power.MD/100;
	               uint8_t opositive_active_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_active_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_active_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_active_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void opositive_active_max_demand_time_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                 MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power.year,maximum_demand_power_data.total_power.month,
								                         maximum_demand_power_data.total_power.day,maximum_demand_power_data.total_power.hour,
								                         maximum_demand_power_data.total_power.minute,maximum_demand_power_data.total_power.second);
								 
								 uint8_t opositive_active_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_active_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}




void opositive_active_max_demand_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
								int opositive_active_T1_max_demand_int = maximum_demand_power_data.total_power_r1.MD/100;
	               uint8_t opositive_active_T1_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_active_T1_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_active_T1_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_active_T1_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void opositive_active_max_demand_time_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	               MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r1.year,maximum_demand_power_data.total_power_r1.month,
								                         maximum_demand_power_data.total_power_r1.day,maximum_demand_power_data.total_power_r1.hour,
								                         maximum_demand_power_data.total_power_r1.minute,maximum_demand_power_data.total_power_r1.second);
								 
								 uint8_t opositive_active_T1_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_active_T1_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}

void opositive_active_max_demand_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
								int opositive_active_T2_max_demand_int = maximum_demand_power_data.total_power_r2.MD/100;
	              uint8_t opositive_active_T2_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_active_T2_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_active_T2_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_active_T2_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void opositive_active_max_demand_time_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	               MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r2.year,maximum_demand_power_data.total_power_r2.month,
								                         maximum_demand_power_data.total_power_r2.day,maximum_demand_power_data.total_power_r2.hour,
								                         maximum_demand_power_data.total_power_r2.minute,maximum_demand_power_data.total_power_r2.second);
								 
								 uint8_t opositive_active_T2_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_active_T2_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}




void opositive_active_max_demand_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
								int opositive_active_T3_max_demand_int = maximum_demand_power_data.total_power_r3.MD/100;
	              uint8_t opositive_active_T3_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'

								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_active_T3_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_active_T3_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_active_T3_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void opositive_active_max_demand_time_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	               MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r3.year,maximum_demand_power_data.total_power_r3.month,
								                         maximum_demand_power_data.total_power_r3.day,maximum_demand_power_data.total_power_r3.hour,
								                         maximum_demand_power_data.total_power_r3.minute,maximum_demand_power_data.total_power_r3.second);
								 
								 uint8_t opositive_active_T3_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_active_T3_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}





void opositive_active_max_demand_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
								int opositive_active_T4_max_demand_int = maximum_demand_power_data.total_power_r4.MD/100;
	               uint8_t opositive_active_T4_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'

								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_active_T4_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_active_T4_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_active_T4_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void opositive_active_max_demand_time_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	               MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r4.year,maximum_demand_power_data.total_power_r4.month,
								                         maximum_demand_power_data.total_power_r4.day,maximum_demand_power_data.total_power_r4.hour,
								                         maximum_demand_power_data.total_power_r4.minute,maximum_demand_power_data.total_power_r4.second);
								 
								 uint8_t opositive_active_T4_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_active_T4_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}



void positive_reactive_max_demand_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
								int positive_reactive_max_demand_int = maximum_demand_power_data.total_power.MD/100;
	               uint8_t positive_reactive_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_reactive_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_reactive_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_reactive_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void positive_reactive_max_demand_time_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                 
	               MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power.year,maximum_demand_power_data.total_power.month,
								                         maximum_demand_power_data.total_power.day,maximum_demand_power_data.total_power.hour,
								                         maximum_demand_power_data.total_power.minute,maximum_demand_power_data.total_power.second);
								 
								 uint8_t positive_reactive_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_reactive_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}



void positive_reactive_max_demand_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
								int positive_reactive_T1_max_demand_int = maximum_demand_power_data.total_power_r1.MD/100;
	              uint8_t positive_reactive_T1_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_reactive_T1_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_reactive_T1_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_reactive_T1_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void positive_reactive_max_demand_time_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
               
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r1.year,maximum_demand_power_data.total_power_r1.month,
								                         maximum_demand_power_data.total_power_r1.day,maximum_demand_power_data.total_power_r1.hour,
								                         maximum_demand_power_data.total_power_r1.minute,maximum_demand_power_data.total_power_r1.second);
								 
								 uint8_t positive_reactive_T1_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_reactive_T1_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}

void positive_reactive_max_demand_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
								int positive_reactive_T2_max_demand_int = maximum_demand_power_data.total_power_r2.MD/100;
	              uint8_t positive_reactive_T2_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_reactive_T2_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_reactive_T2_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_reactive_T2_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void positive_reactive_max_demand_time_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r2.year,maximum_demand_power_data.total_power_r2.month,
								                         maximum_demand_power_data.total_power_r2.day,maximum_demand_power_data.total_power_r2.hour,
								                         maximum_demand_power_data.total_power_r2.minute,maximum_demand_power_data.total_power_r2.second);
								 
								 uint8_t positive_reactive_T2_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_reactive_T2_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}




void positive_reactive_max_demand_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                 MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
								int positive_reactive_T3_max_demand_int = maximum_demand_power_data.total_power_r3.MD/100;
	               uint8_t positive_reactive_T3_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_reactive_T3_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_reactive_T3_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_reactive_T3_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void positive_reactive_max_demand_time_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r3.year,maximum_demand_power_data.total_power_r3.month,
								                         maximum_demand_power_data.total_power_r3.day,maximum_demand_power_data.total_power_r3.hour,
								                         maximum_demand_power_data.total_power_r3.minute,maximum_demand_power_data.total_power_r3.second);
								 
								 uint8_t positive_reactive_T3_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_reactive_T3_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}





void positive_reactive_max_demand_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                 MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
								int positive_reactive_T4_max_demand_int = maximum_demand_power_data.total_power_r4.MD/100;
	               uint8_t positive_reactive_T4_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'

								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_reactive_T4_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_reactive_T4_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_reactive_T4_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void positive_reactive_max_demand_time_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r4.year,maximum_demand_power_data.total_power_r4.month,
								                         maximum_demand_power_data.total_power_r4.day,maximum_demand_power_data.total_power_r4.hour,
								                         maximum_demand_power_data.total_power_r4.minute,maximum_demand_power_data.total_power_r4.second);
								 
								 uint8_t positive_reactive_T4_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = positive_reactive_T4_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}

void opositive_reactive_max_demand_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                 MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
								 int opositive_reactive_max_demand_int = maximum_demand_power_data.total_power.MD/100;
	               uint8_t opositive_reactive_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_reactive_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_reactive_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_reactive_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void opositive_reactive_max_demand_time_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	               MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power.year,maximum_demand_power_data.total_power.month,
								                         maximum_demand_power_data.total_power.day,maximum_demand_power_data.total_power.hour,
								                         maximum_demand_power_data.total_power.minute,maximum_demand_power_data.total_power.second);
								 
								 uint8_t opositive_reactive_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_reactive_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}




void opositive_reactive_max_demand_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                 MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
								 int opositive_reactive_T1_max_demand_int = maximum_demand_power_data.total_power_r1.MD/100;
	               uint8_t opositive_reactive_T1_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_reactive_T1_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_reactive_T1_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_reactive_T1_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void opositive_reactive_max_demand_time_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r1.year,maximum_demand_power_data.total_power_r1.month,
								                         maximum_demand_power_data.total_power_r1.day,maximum_demand_power_data.total_power_r1.hour,
								                         maximum_demand_power_data.total_power_r1.minute,maximum_demand_power_data.total_power_r1.second);
								 
								 uint8_t opositive_reactive_T1_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_reactive_T1_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}

void opositive_reactive_max_demand_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                 MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
								 int opositive_reactive_T2_max_demand_int = maximum_demand_power_data.total_power_r2.MD/100;
	              uint8_t opositive_reactive_T2_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_reactive_T2_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_reactive_T2_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_reactive_T2_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void opositive_reactive_max_demand_time_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	             MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r2.year,maximum_demand_power_data.total_power_r2.month,
								                         maximum_demand_power_data.total_power_r2.day,maximum_demand_power_data.total_power_r2.hour,
								                         maximum_demand_power_data.total_power_r2.minute,maximum_demand_power_data.total_power_r2.second);
								 
								 uint8_t opositive_reactive_T2_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_reactive_T2_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}




void opositive_reactive_max_demand_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
								 int opositive_reactive_T3_max_demand_int = maximum_demand_power_data.total_power_r3.MD/100;
	              uint8_t opositive_reactive_T3_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
							
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_reactive_T3_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_reactive_T3_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_reactive_T3_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void opositive_reactive_max_demand_time_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r3.year,maximum_demand_power_data.total_power_r3.month,
								                         maximum_demand_power_data.total_power_r3.day,maximum_demand_power_data.total_power_r3.hour,
								                         maximum_demand_power_data.total_power_r3.minute,maximum_demand_power_data.total_power_r3.second);
								 
								 uint8_t opositive_reactive_T3_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_reactive_T3_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}





void opositive_reactive_max_demand_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
								 int opositive_reactive_T4_max_demand_int = maximum_demand_power_data.total_power_r4.MD/100;
	              uint8_t opositive_reactive_T4_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_reactive_T4_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_reactive_T4_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_reactive_T4_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
}

void opositive_reactive_max_demand_time_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
    
	               MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								 DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
	               max_demand_transfer_time(maximum_demand_power_data.total_power_r4.year,maximum_demand_power_data.total_power_r4.month,
								                         maximum_demand_power_data.total_power_r4.day,maximum_demand_power_data.total_power_r4.hour,
								                         maximum_demand_power_data.total_power_r4.minute,maximum_demand_power_data.total_power_r4.second);
								 
								 uint8_t opositive_reactive_T4_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*billing_data_size)++) {
										billing_store_data_t->billing_data[*billing_data_size] = opositive_reactive_T4_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 24) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,24);
}







void positive_active_energy_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_active_total_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void positive_active_energy_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_active_rate1_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void positive_active_energy_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_active_rate2_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void positive_active_energy_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_active_rate3_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void positive_active_energy_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_active_rate4_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}



void opositive_active_energy_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_active_total_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void opositive_active_energy_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_active_rate1_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void opositive_active_energy_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_active_rate2_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
}


void opositive_active_energy_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
	             //........................................1.8.0.energy...........................................
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_active_rate3_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void opositive_active_energy_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_active_rate4_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}




void positive_reactive_energy_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_reactive_total_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void positive_reactive_energy_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_reactive_rate1_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void positive_reactive_energy_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_reactive_rate2_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void positive_reactive_energy_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_reactive_rate3_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void positive_reactive_energy_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_reactive_rate4_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
}



void opositive_reactive_energy_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_reactive_total_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void opositive_reactive_energy_T1_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_reactive_rate1_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void opositive_reactive_energy_T2_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_reactive_rate2_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void opositive_reactive_energy_T3_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_reactive_rate3_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
}


void opositive_reactive_energy_T4_function(billing_data_t *billing_store_data_t, uint8_t *billing_data_size, uint8_t month, uint16_t eeprom_base_addr, uint16_t subregion_size)
{
								uint8_t positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_reactive_rate4_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*billing_data_size)++)
						{
								 billing_store_data_t->billing_data[*billing_data_size]  = positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*billing_data_size == 8) {
										billing_store_data_write_to_eeprom(month, billing_store_data_t->billing_data, *billing_data_size, eeprom_base_addr, subregion_size);
								}
								memset(billing_store_data_t->billing_data, 0,8);
	
	
}


void billing_data_storage(void)
{  

								  BillingFunction_t billing_function_map[] = {{{0x01}, date_time_function,15000,24},
																															{{0x02}, positive_active_max_demand_function,15288,8},																						
																															{{0x03}, positive_active_max_demand_time_function,15384,24},
																															{{0x04}, positive_active_max_demand_T1_function,15672,8},
																															{{0x05}, positive_active_max_demand_time_T1_function,15768,24},
																															{{0x06}, positive_active_max_demand_T2_function,16056,8},
																															{{0x07}, positive_active_max_demand_time_T2_function,16152,24},
																															{{0x08}, positive_active_max_demand_T3_function,16440,8},
																															{{0x09}, positive_active_max_demand_time_T3_function,16536,24},
																															{{0x10}, positive_active_max_demand_T4_function,16824,8},
																															{{0x11}, positive_active_max_demand_time_T4_function,16920,24},
																															{{0x12}, opositive_active_max_demand_function,17208,8},																						
																															{{0x13}, opositive_active_max_demand_time_function,17304,24},
																															{{0x14}, opositive_active_max_demand_T1_function,17592,8},
																															{{0x15}, opositive_active_max_demand_time_T1_function,17688,24},
																															{{0x16}, opositive_active_max_demand_T2_function,17976,8},
																															{{0x17}, opositive_active_max_demand_time_T2_function,18072,24},
																															{{0x18}, opositive_active_max_demand_T3_function,18360,8},
																															{{0x19}, opositive_active_max_demand_time_T3_function,18456,24},
																															{{0x20}, opositive_active_max_demand_T4_function,18744,8},
																															{{0x21}, opositive_active_max_demand_time_T4_function,18840,24},
																															{{0x22},positive_reactive_max_demand_function,19128,8},																						
																															{{0x23},positive_reactive_max_demand_time_function,19224,24},
																															{{0x24},positive_reactive_max_demand_T1_function,19512,8},
 		 																										  		{{0x25},positive_reactive_max_demand_time_T1_function,19608,24},
																															{{0x26},positive_reactive_max_demand_T2_function,19896,8},
																															{{0x27},positive_reactive_max_demand_time_T2_function,19992,24},
																															{{0x28},positive_reactive_max_demand_T3_function,20280,8},
																															{{0x29},positive_reactive_max_demand_time_T3_function,20376,24},
																															{{0x30},positive_reactive_max_demand_T4_function,20568,8},
																															{{0x31},positive_reactive_max_demand_time_T4_function,20664,24},
																															{{0x32},opositive_reactive_max_demand_function,20952,8},																						
																															{{0x33},opositive_reactive_max_demand_time_function,21048,24},
																															{{0x34},opositive_reactive_max_demand_T1_function,21336,8},
																															{{0x35},opositive_reactive_max_demand_time_T1_function,21432,24},
																															{{0x36},opositive_reactive_max_demand_T2_function,21720,8},
																															{{0x37},opositive_reactive_max_demand_time_T2_function,21816,24},
																															{{0x38},opositive_reactive_max_demand_T3_function,22104,8},
																															{{0x39},opositive_reactive_max_demand_time_T3_function,22200,24},
																															{{0x40},opositive_reactive_max_demand_T4_function,22488,8},
																															{{0x41}, opositive_reactive_max_demand_time_T4_function,22584,24},
																															{{0x42},positive_active_energy_function,22872,8},
																															{{0x43},positive_active_energy_T1_function,22968,8},
																															{{0x44},positive_active_energy_T2_function,23064,8},
																															{{0x45},positive_active_energy_T3_function,23160,8},
																															{{0x46},positive_active_energy_T4_function,23256,8},
																															{{0x47},opositive_active_energy_function,23352,8},
																															{{0x48},opositive_active_energy_T1_function,23448,8},
																															{{0x49},opositive_active_energy_T2_function,23544,8},
																															{{0x50},opositive_active_energy_T3_function,23640,8},
																															{{0x51},opositive_active_energy_T4_function,23736,8},
																															{{0x52},positive_reactive_energy_function,23832,8},
																															{{0x53},positive_reactive_energy_T1_function,23928,8},
																															{{0x54},positive_reactive_energy_T2_function,24024,8},
																															{{0x55}, positive_reactive_energy_T3_function,24120,8},
																															{{0x56}, positive_reactive_energy_T4_function,24216,8},
																															{{0x57}, opositive_reactive_energy_function,24312,8},
																															{{0x58}, opositive_reactive_energy_T1_function,24408,8},
																															{{0x59}, opositive_reactive_energy_T2_function,24504,8},
																															{{0x60}, opositive_reactive_energy_T3_function,24600,8},
																															{{0x61}, opositive_reactive_energy_T4_function,24696,8},
																		
																};
								 
						
																
						//log_print2(0X05,"bill_0:%d",MainData.billing_index.billing_month_index);
			      if(MainData.billing_index.billing_month_index >= 12)
						{	// 如果条数是50 ， index恢复0 ， sum = 51
								MainData.billing_index.billing_month_index = 0;
								MainData.billing_index.billing_month_total_index=13;
					  }
						
						//log_print2(0X05,"bill_2:%d",sizeof(billing_function_map) / sizeof(billing_function_map[0]));										
						// 遍历每个数据项并存储数据
					 for (size_t i = 0; i < sizeof(billing_function_map) / sizeof(billing_function_map[0]); i++) {
									WDT_Clear();
									BillingFunction_t *func = &billing_function_map[i];

									// 分配缓冲区
									billing_data_t billing_store_data_t;
									uint8_t billing_data_size = 0;

									// 调用相应函数生成数据，并传入当前月份和其他必要参数  //当前月
									WDT_Clear();
									func->billing_function(&billing_store_data_t, &billing_data_size, MainData.billing_index.billing_month_index, func->eeprom_offset, func->subregion_size);
									WDT_Clear();
					}		
					 
					
					// 加之前， index + 1 
			       MainData.billing_index.billing_month_index++;
						//log_print2(0X05,"bill_1:%d",MainData.billing_index.billing_month_index);
						 if(MainData.billing_index.billing_month_total_index<13)
						 {	// 如果没满， 总条数 + 1 ， 满了不执行
//							  uint8_t B[2] = {0X55,0x55};
//                uart0_SendBuf(B,2);
								MainData.billing_index.billing_month_total_index++;
						 }
					
          DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_billing_index); //存储长度				
					DataLayer_operation(MAINDATA_READ,DATALAYER_OPERATION_billing_index); //读出索引值
					
}													

//uint8_t billing_iscreate = 0;//指定日期是否已经生成

//检查billing生成情况，type:0小时，1：分钟，2：验证是否已生成过, 3:天
bool check_billing_iscreate(uint8_t type){
	char hex_str50[3]; // 存储转换后的字符串14
	if(type == 0){//小时
		int hour_bill = hex_to_decimal(MainData.end_of_billing.end_of_billing_data[10],MainData.end_of_billing.end_of_billing_data[11]);
		//hour.......................................................................................
    uint8_t dec_hour = MainData.mytmstruct.tm_hour;  
    
		sprintf(hex_str50, "%02X", dec_hour); // 将16进制数14转换为字符串'14'	
		// 将字符串转换为整数
		int8_t now_hour = atoi(hex_str50);
		//log_print2(0X05,"hour:%d",now_hour,hour_bill);
		if(now_hour > hour_bill){
				return true;
		}
	}else if(type == 1){//秒
		int min_bill = 0;
		//min.......................................................................................
    uint8_t dec_min = MainData.mytmstruct.tm_min;  
		sprintf(hex_str50, "%02X", dec_min); // 将16进制数14转换为字符串'14'	
		// 将字符串转换为整数
		int8_t now_min = atoi(hex_str50);
		//log_print2(0X05,"min:%d",now_min,min_bill);
		if(now_min > min_bill){
				return true;
		}
	}else if(type == 2){//是否已生成过billing数据
		//变更epprom上billing存储的月份值 
		uint8_t dec_month = MainData.mytmstruct.tm_mon;  
		sprintf(hex_str50, "%02X", dec_month); // 将16进制数14转换为字符串'14'	
		// 将字符串转换为整数
		int8_t num3 = atoi(hex_str50);//月份
		int8_t now_mon = (num3 - 1) > 0?(num3 -1):12;
		//log_print2(0X05,"day:%d,%d,%d",num3,now_mon,MainData.billing_month);
		if( MainData.billing_month == 0){//还未生成，新表月份默认为0
			return false;
		}else if(MainData.billing_month == now_mon){//上一个月billing数据已生成
			return true;
		}
	}else if(type == 3){//天
		int min_bill = 0;
		//min.......................................................................................
    uint8_t dec_day = MainData.mytmstruct.tm_mday;  
		sprintf(hex_str50, "%02X", dec_day); // 将16进制数14转换为字符串'14'	
		// 将字符串转换为整数
		int8_t now_day = atoi(hex_str50);
		
		int endof_billing_day = hex_to_decimal(MainData.end_of_billing.end_of_billing_data[6],MainData.end_of_billing.end_of_billing_data[7]);
		
		if(now_day > endof_billing_day){//当前日大于设定的日
			return true;
		}
		
	}
	
	return false;
		
}
	

// 检查是否需要存储数据
bool need_to_store_data(uint8_t day0, uint8_t day1,uint8_t hour0, uint8_t hour1) {
	if(check_billing_iscreate(2)==true){//上个月已生成过，则不检查，跳过
		//log_print2(0X05,"created");
		return false;
	}else{//上个月还未生成
		// 检查日期
		//log_print2(0X05,"bill:%02X,%02X,%02X,%02X",MainData.end_of_billing.end_of_billing_data[6],MainData.end_of_billing.end_of_billing_data[7],day0,day1);
		if (MainData.end_of_billing.end_of_billing_data[6] == day0 && MainData.end_of_billing.end_of_billing_data[7] == day1) {//先检查日期满足结算要求
			//log_print2(0X05,"bill_h:%02X,%02X,%02X,%02X",MainData.end_of_billing.end_of_billing_data[10],MainData.end_of_billing.end_of_billing_data[11],hour0,hour1);
			if (MainData.end_of_billing.end_of_billing_data[10] == hour0 && MainData.end_of_billing.end_of_billing_data[11] == hour1) {//再检查小时满足结算要求
				
				if(MainData.mytmstruct.tm_min == 0){//整点整分
						//log_print2(0X05,"create_min");
						return true;
				}else if(check_billing_iscreate(1)){//超时未生成
						//log_print2(0X05,"create_min_timeout");
						return true;
				}
			}else if(check_billing_iscreate(0)){//今天未生成，补充生成
					//log_print2(0X05,"create_hour");
					return true;
			}
		}else if(check_billing_iscreate(3) && MainData.billing_month != 0){//当前月未生成且日期大于设定日期且不是新表,立刻生成一条
			//log_print2(0X05,"create_day");
			return true;
		}
	}
	
  return false;
	
}

void data_of_billing_storage(void)
{
                 
			 if (need_to_store_data(tm_day[0],tm_day[1],tm_hour[0],tm_hour[1])){
					  billing_data_storage();
						WDT_Clear();
						//变更epprom上billing存储的月份值 
						uint8_t dec_month = MainData.mytmstruct.tm_mon;  
						char hex_str10[3]; // 存储转换后的字符串14
						sprintf(hex_str10, "%02X", dec_month); // 将16进制数14转换为字符串'14'	
						// 将字符串转换为整数
						int8_t num3 = atoi(hex_str10);//月份
						
						//存储到epprom中
						MainData.billing_month = num3 - 1>0?num3 - 1:12;
						DataLayer_operation(MAINDATA_WRITE,DATALAYER_OPERATION_billing_month);
						uw_Delay_billing_1ms = 60000;//延时1分钟
						
				 //log_print2(0X05,"billing_create_done:%d,%d",MainData.billing_index.billing_month_index,MainData.billing_index.billing_month_total_index);
						WDT_Clear();
			 }

 }

//billing定时任务
void billing_process(void){
	if ( PMU_GetVDCINDropStatus() == 0 &&  SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0) { 
		if (uw_Delay_billing_1ms == 0) {
			WDT_Clear();
			// 计算协议时间
			transfer_time_2_str();
			data_of_billing_storage();
			//uw_Delay_billing_1ms = 3600000;
									//uw_Delay_billing_1ms = 3600000;
		}
	}
}




