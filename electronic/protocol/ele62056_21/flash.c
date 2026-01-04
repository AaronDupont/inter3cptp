#include "main.h"
#include "flash.h"

uint8_t flash_size =0; //flash profile中数据存储的个数

//uint8_t buff[24];

// 存储数据到 EEPROM
void loadprofile_store_data_write_to_eeprom(uint32_t items, uint8_t *data, uint16_t data_len, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
    uint32_t flash_address = flash_base_addr + items  * flash_subregion_size;
	  flash_Write(data,flash_address,data_len);
//	 flash_Read(buff,105640,8);
//	 uart0_SendBuf(buff,24);
	   //memset(buff,0,sizeof(buff));
		
//		log_print2(0X05,"%d, ",flash_base_addr);
//		for(int i=0;i<data_len;i++){
//			log_print2(0X05,"%02X ",data[i]);
//			
//		}
//	  uart1_SendData('\r');
//    uart1_SendData('\n');
	
}



void loadprofile_date_time_function(loadprofile_data_t *loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	  transfer_time_2_str();
    uint8_t loadprofile_date_time_data[24] ={tm_year[0],tm_year[1],tm_year[2],tm_year[3],tm_month[0],tm_month[1],tm_day[0],tm_day[1],
						                              0x30,0xB1,tm_hour[0],tm_hour[1],tm_minute[0],tm_minute[1],tm_sec[0],tm_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
    for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
        loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = loadprofile_date_time_data[n];
    }
    //uart0_SendBuf(billing_store_data_t->billing_data,24);
    // 确保数据长度匹配
    if (*loadprofile_data_size == 24) {
        loadprofile_store_data_write_to_eeprom(items, loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
    }
		memset(loadprofile_store_data_t->loadprofile_data, 0,24);
}




void loadprofile_positive_active_energy_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              uint8_t loadprofile_positive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_active_total_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_positive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_positive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}


void loadprofile_positive_active_energy_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_positive_active_T1_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_active_rate1_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_positive_active_T1_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_positive_active_T1_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}

void loadprofile_positive_active_energy_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_positive_active_T2_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_active_rate2_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_positive_active_T2_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_positive_active_T2_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}


void loadprofile_positive_active_energy_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_positive_active_T3_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_active_rate3_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_positive_active_T3_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_positive_active_T3_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}

void loadprofile_positive_active_energy_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	            uint8_t loadprofile_positive_active_T4_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_active_rate4_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_positive_active_T4_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_positive_active_T4_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}


void loadprofile_opositive_active_energy_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_opositive_active_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_active_total_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_opositive_active_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_opositive_active_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}


void loadprofile_opositive_active_energy_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_opositive_active_TI_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_active_rate1_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_opositive_active_TI_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_opositive_active_TI_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}

void loadprofile_opositive_active_energy_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_opositive_active_T2_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_active_rate2_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_opositive_active_T2_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_opositive_active_T2_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}


void loadprofile_opositive_active_energy_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_opositive_active_T3_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_active_rate3_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_opositive_active_T3_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_opositive_active_T3_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}

void loadprofile_opositive_active_energy_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_opositive_active_T4_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_active_rate4_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_opositive_active_T4_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_opositive_active_T4_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}



void loadprofile_positive_reactive_energy_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_positive_reactive_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_reactive_rate1_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_positive_reactive_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_positive_reactive_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}


void loadprofile_positive_reactive_energy_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_positive_reactive_T1_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_reactive_rate1_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_positive_reactive_T1_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_positive_reactive_T1_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}

void loadprofile_positive_reactive_energy_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_positive_reactive_T2_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_reactive_rate2_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_positive_reactive_T2_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_positive_reactive_T2_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}


void loadprofile_positive_reactive_energy_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_positive_reactive_T3_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_reactive_rate3_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_positive_reactive_T3_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_positive_reactive_T3_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}

void loadprofile_positive_reactive_energy_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_positive_reactive_T4_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.positive_reactive_rate4_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_positive_reactive_T4_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_positive_reactive_T4_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}


void loadprofile_opositive_reactive_energy_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	               uint8_t loadprofile_opositive_reactive_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_reactive_total_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_opositive_reactive_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_opositive_reactive_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}


void loadprofile_opositive_reactive_energy_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_opositive_reactive_T1_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_reactive_rate1_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_opositive_reactive_T1_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_opositive_reactive_T1_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}

void loadprofile_opositive_reactive_energy_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_opositive_reactive_T2_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_reactive_rate2_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_opositive_reactive_T2_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_opositive_reactive_T2_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}


void loadprofile_opositive_reactive_energy_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              uint8_t loadprofile_opositive_reactive_T3_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_reactive_rate3_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_opositive_reactive_T3_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_opositive_reactive_T3_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}

void loadprofile_opositive_reactive_energy_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             uint8_t loadprofile_opositive_reactive_T4_energy_data[8];
	              char hex_string[9];
								int positive_active_energy_int = EM_DATA.opositive_reactive_rate4_power*10; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_active_energy_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_opositive_reactive_T4_energy_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_opositive_reactive_T4_energy_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
	
	
}




void loadprofile_positive_active_max_demand_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	        MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
					DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
					int positive_active_max_demand_int = maximum_demand_power_data.total_power.MD/100;
					//log_print(0X05,"P11:%d\r\n",positive_active_max_demand_int);
					uint8_t positive_active_max_demand_data[8];
					char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'

					// 将整数转换为十六进制字符串
					sprintf(hex_string, "%08X", positive_active_max_demand_int);

					// 将十六进制字符串转换为字节数组
					for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
							positive_active_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
					}

					for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
							flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_active_max_demand_data[n];
					}
					//uart0_SendBuf(billing_store_data_t->billing_data,24);
					// 确保数据长度匹配
					if (*loadprofile_data_size == 8) {
							loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}


void loadprofile_positive_active_max_demand_time_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	             DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
               max_demand_transfer_time(maximum_demand_power_data.total_power.year,maximum_demand_power_data.total_power.month,
							                          maximum_demand_power_data.total_power.day,maximum_demand_power_data.total_power.hour,
							                          maximum_demand_power_data.total_power.minute,maximum_demand_power_data.total_power.second);
	             uint8_t positive_active_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										  flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_active_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}




void loadprofile_positive_active_max_demand_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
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

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_active_T1_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_positive_active_max_demand_time_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r1.year,maximum_demand_power_data.total_power_r1.month,
								                         maximum_demand_power_data.total_power_r1.day,maximum_demand_power_data.total_power_r1.hour,
								                         maximum_demand_power_data.total_power_r1.minute,maximum_demand_power_data.total_power_r1.second);
	              uint8_t positive_active_T1_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_active_T1_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}



void loadprofile_positive_active_max_demand_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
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

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_active_T2_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_positive_active_max_demand_time_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r2.year,maximum_demand_power_data.total_power_r2.month,
								                         maximum_demand_power_data.total_power_r2.day,maximum_demand_power_data.total_power_r2.hour,
								                         maximum_demand_power_data.total_power_r2.minute,maximum_demand_power_data.total_power_r2.second);
	              uint8_t positive_active_T2_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_active_T2_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}


void loadprofile_positive_active_max_demand_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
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

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_active_T3_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_positive_active_max_demand_time_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r3.year,maximum_demand_power_data.total_power_r3.month,
								                         maximum_demand_power_data.total_power_r3.day,maximum_demand_power_data.total_power_r3.hour,
								                         maximum_demand_power_data.total_power_r3.minute,maximum_demand_power_data.total_power_r3.second);
	              uint8_t positive_active_T3_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_active_T3_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}


void loadprofile_positive_active_max_demand_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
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

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_active_T4_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_positive_active_max_demand_time_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r4.year,maximum_demand_power_data.total_power_r4.month,
								                         maximum_demand_power_data.total_power_r4.day,maximum_demand_power_data.total_power_r4.hour,
								                         maximum_demand_power_data.total_power_r4.minute,maximum_demand_power_data.total_power_r4.second);
	              uint8_t positive_active_T4_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_active_T4_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}



void loadprofile_opositive_active_max_demand_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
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

					for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
							flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_active_max_demand_data[n];
					}
					//uart0_SendBuf(billing_store_data_t->billing_data,24);
					// 确保数据长度匹配
					if (*loadprofile_data_size == 8) {
							loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}


void loadprofile_opositive_active_max_demand_time_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	             DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
               max_demand_transfer_time(maximum_demand_power_data.total_power.year,maximum_demand_power_data.total_power.month,
							                          maximum_demand_power_data.total_power.day,maximum_demand_power_data.total_power.hour,
							                          maximum_demand_power_data.total_power.minute,maximum_demand_power_data.total_power.second);
	             uint8_t opositive_active_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										  flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_active_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}




void loadprofile_opositive_active_max_demand_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
								int opositive_active_T1_max_demand_int = maximum_demand_power_data.total_power_r1.MD/100;;  // 示例数据
	              uint8_t opositive_active_T1_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_active_T1_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_active_T1_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_active_T1_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_opositive_active_max_demand_time_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r1.year,maximum_demand_power_data.total_power_r1.month,
								                         maximum_demand_power_data.total_power_r1.day,maximum_demand_power_data.total_power_r1.hour,
								                         maximum_demand_power_data.total_power_r1.minute,maximum_demand_power_data.total_power_r1.second);
	              uint8_t opositive_active_T1_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_active_T1_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}



void loadprofile_opositive_active_max_demand_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
								int opositive_active_T2_max_demand_int = maximum_demand_power_data.total_power_r2.MD/100;;  // 示例数据
	              uint8_t opositive_active_T2_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_active_T2_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_active_T2_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_active_T2_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_opositive_active_max_demand_time_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r2.year,maximum_demand_power_data.total_power_r2.month,
								                         maximum_demand_power_data.total_power_r2.day,maximum_demand_power_data.total_power_r2.hour,
								                         maximum_demand_power_data.total_power_r2.minute,maximum_demand_power_data.total_power_r2.second);
	              uint8_t opositive_active_T2_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_active_T2_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}


void loadprofile_opositive_active_max_demand_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
								int opositive_active_T3_max_demand_int = maximum_demand_power_data.total_power_r3.MD/100;;  // 示例数据
	              uint8_t opositive_active_T3_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_active_T3_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_active_T3_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_active_T3_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_opositive_active_max_demand_time_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r3.year,maximum_demand_power_data.total_power_r3.month,
								                         maximum_demand_power_data.total_power_r3.day,maximum_demand_power_data.total_power_r3.hour,
								                         maximum_demand_power_data.total_power_r3.minute,maximum_demand_power_data.total_power_r3.second);
	              uint8_t opositive_active_T3_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_active_T3_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}


void loadprofile_opositive_active_max_demand_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
								int opositive_active_T4_max_demand_int = maximum_demand_power_data.total_power_r4.MD/100;;  // 示例数据
	              uint8_t opositive_active_T4_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_active_T4_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_active_T4_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_active_T4_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_opositive_active_max_demand_time_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r4.year,maximum_demand_power_data.total_power_r4.month,
								                         maximum_demand_power_data.total_power_r4.day,maximum_demand_power_data.total_power_r4.hour,
								                         maximum_demand_power_data.total_power_r4.minute,maximum_demand_power_data.total_power_r4.second);
	              uint8_t opositive_active_T4_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_active_T4_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}



void loadprofile_positive_reactive_max_demand_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	        MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
					DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
					int positive_reactive_max_demand_int = maximum_demand_power_data.total_power.MD/100;
					uint8_t positive_reactive_max_demand_data[8];
					char hex_string[9];  // 用于positive_reactive_存放十六进制字符串，最大长度为8个字符加'\0'

					// 将整数转换为十六进制字符串
					sprintf(hex_string, "%08X", positive_reactive_max_demand_int);

					// 将十六进制字符串转换为字节数组
					for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
							positive_reactive_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
					}

					for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
							flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_reactive_max_demand_data[n];
					}
					//uart0_SendBuf(billing_store_data_t->billing_data,24);
					// 确保数据长度匹配
					if (*loadprofile_data_size == 8) {
							loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}


void loadprofile_positive_reactive_max_demand_time_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	             DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
               max_demand_transfer_time(maximum_demand_power_data.total_power.year,maximum_demand_power_data.total_power.month,
							                          maximum_demand_power_data.total_power.day,maximum_demand_power_data.total_power.hour,
							                          maximum_demand_power_data.total_power.minute,maximum_demand_power_data.total_power.second);
	             uint8_t positive_reactive_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										  flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_reactive_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// positive_reactive_
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}




void loadprofile_positive_reactive_max_demand_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
								int positive_reactive_T1_max_demand_int = maximum_demand_power_data.total_power_r1.MD/100;;  // 示例数据
	              uint8_t positive_reactive_T1_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_reactive_T1_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_reactive_T1_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_reactive_T1_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_positive_reactive_max_demand_time_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r1.year,maximum_demand_power_data.total_power_r1.month,
								                         maximum_demand_power_data.total_power_r1.day,maximum_demand_power_data.total_power_r1.hour,
								                         maximum_demand_power_data.total_power_r1.minute,maximum_demand_power_data.total_power_r1.second);
	              uint8_t positive_reactive_T1_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_reactive_T1_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}



void loadprofile_positive_reactive_max_demand_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
								int positive_reactive_T2_max_demand_int = maximum_demand_power_data.total_power_r2.MD/100;;  // 示例数据
	              uint8_t positive_reactive_T2_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_reactive_T2_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_reactive_T2_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_reactive_T2_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_positive_reactive_max_demand_time_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r2.year,maximum_demand_power_data.total_power_r2.month,
								                         maximum_demand_power_data.total_power_r2.day,maximum_demand_power_data.total_power_r2.hour,
								                         maximum_demand_power_data.total_power_r2.minute,maximum_demand_power_data.total_power_r2.second);
	              uint8_t positive_reactive_T2_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_reactive_T2_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}


void loadprofile_positive_reactive_max_demand_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
								int positive_reactive_T3_max_demand_int = maximum_demand_power_data.total_power_r3.MD/100;;  // 示例数据
	              uint8_t positive_reactive_T3_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_reactive_T3_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_reactive_T3_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_reactive_T3_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_positive_reactive_max_demand_time_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r3.year,maximum_demand_power_data.total_power_r3.month,
								                         maximum_demand_power_data.total_power_r3.day,maximum_demand_power_data.total_power_r3.hour,
								                         maximum_demand_power_data.total_power_r3.minute,maximum_demand_power_data.total_power_r3.second);
	              uint8_t positive_reactive_T3_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_reactive_T3_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}


void loadprofile_positive_reactive_max_demand_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
								int positive_reactive_T4_max_demand_int = maximum_demand_power_data.total_power_r4.MD/100;;  // 示例数据
	              uint8_t positive_reactive_T4_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", positive_reactive_T4_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										positive_reactive_T4_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_reactive_T4_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_positive_reactive_max_demand_time_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r4.year,maximum_demand_power_data.total_power_r4.month,
								                         maximum_demand_power_data.total_power_r4.day,maximum_demand_power_data.total_power_r4.hour,
								                         maximum_demand_power_data.total_power_r4.minute,maximum_demand_power_data.total_power_r4.second);
	              uint8_t positive_reactive_T4_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = positive_reactive_T4_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}



void loadprofile_opositive_reactive_max_demand_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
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

					for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
							flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_reactive_max_demand_data[n];
					}
					//uart0_SendBuf(billing_store_data_t->billing_data,24);
					// 确保数据长度匹配
					if (*loadprofile_data_size == 8) {
							loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}


void loadprofile_opositive_reactive_max_demand_time_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	             MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	             DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
               max_demand_transfer_time(maximum_demand_power_data.total_power.year,maximum_demand_power_data.total_power.month,
							                          maximum_demand_power_data.total_power.day,maximum_demand_power_data.total_power.hour,
							                          maximum_demand_power_data.total_power.minute,maximum_demand_power_data.total_power.second);
	             uint8_t opositive_reactive_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										  flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_reactive_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}




void loadprofile_opositive_reactive_max_demand_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
								int opositive_reactive_T1_max_demand_int = maximum_demand_power_data.total_power_r1.MD/100;;  // 示例数据
	              uint8_t opositive_reactive_T1_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_reactive_T1_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_reactive_T1_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_reactive_T1_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_opositive_reactive_max_demand_time_T1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r1.year,maximum_demand_power_data.total_power_r1.month,
								                         maximum_demand_power_data.total_power_r1.day,maximum_demand_power_data.total_power_r1.hour,
								                         maximum_demand_power_data.total_power_r1.minute,maximum_demand_power_data.total_power_r1.second);
	              uint8_t opositive_reactive_T1_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_reactive_T1_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}



void loadprofile_opositive_reactive_max_demand_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
								int opositive_reactive_T2_max_demand_int = maximum_demand_power_data.total_power_r2.MD/100;;  // 示例数据
	              uint8_t opositive_reactive_T2_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_reactive_T2_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_reactive_T2_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_reactive_T2_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_opositive_reactive_max_demand_time_T2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r2.year,maximum_demand_power_data.total_power_r2.month,
								                         maximum_demand_power_data.total_power_r2.day,maximum_demand_power_data.total_power_r2.hour,
								                         maximum_demand_power_data.total_power_r2.minute,maximum_demand_power_data.total_power_r2.second);
	              uint8_t opositive_reactive_T2_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_reactive_T2_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}


void loadprofile_opositive_reactive_max_demand_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
								int opositive_reactive_T3_max_demand_int = maximum_demand_power_data.total_power_r3.MD/100;;  // 示例数据
	              uint8_t opositive_reactive_T3_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_reactive_T3_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_reactive_T3_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_reactive_T3_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_opositive_reactive_max_demand_time_T3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r3.year,maximum_demand_power_data.total_power_r3.month,
								                         maximum_demand_power_data.total_power_r3.day,maximum_demand_power_data.total_power_r3.hour,
								                         maximum_demand_power_data.total_power_r3.minute,maximum_demand_power_data.total_power_r3.second);
	              uint8_t opositive_reactive_T3_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_reactive_T3_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}


void loadprofile_opositive_reactive_max_demand_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
	              MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
								DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
								int opositive_reactive_T4_max_demand_int = maximum_demand_power_data.total_power_r4.MD/100;;  // 示例数据
	              uint8_t opositive_reactive_T4_max_demand_data[8];
								char hex_string[9];  // 用于存放十六进制字符串，最大长度为8个字符加'\0'
								// 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", opositive_reactive_T4_max_demand_int);

								// 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										opositive_reactive_T4_max_demand_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

								for (uint8_t n = 0; n < 8; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_reactive_T4_max_demand_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
					}
					memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_opositive_reactive_max_demand_time_T4_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
                MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
	              DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &maximum_demand_power_data);
                max_demand_transfer_time(maximum_demand_power_data.total_power_r4.year,maximum_demand_power_data.total_power_r4.month,
								                         maximum_demand_power_data.total_power_r4.day,maximum_demand_power_data.total_power_r4.hour,
								                         maximum_demand_power_data.total_power_r4.minute,maximum_demand_power_data.total_power_r4.second);
	              uint8_t opositive_reactive_T4_maxdemand_date_time_data[24] ={maxdemand_year[0],maxdemand_year[1],maxdemand_year[2],maxdemand_year[3],maxdemand_month[0],maxdemand_month[1],maxdemand_day[0],maxdemand_day[1],
						                              0x30,0xB1,maxdemand_hour[0],maxdemand_hour[1],maxdemand_minute[0],maxdemand_minute[1],maxdemand_sec[0],maxdemand_sec[1],
						                               0x30,0x30,0x30,0x31,0xB7,0xB8,0x30,0x30};
								for (uint8_t n = 0; n < 24; n++, (*loadprofile_data_size)++) {
										flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size] = opositive_reactive_T4_maxdemand_date_time_data[n];
								}
								//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 24) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,24);
}



void loadprofile_voltage_L1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_voltage_L1_data[8];
	              char hex_string[9];
								int voltage_L1_int = EM_VALUE.A_Phase_parameter.Va*1000; 
	            //log_print(0X05,"P12:%d\r\n",voltage_L1_int);
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", voltage_L1_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_voltage_L1_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_voltage_L1_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_voltage_L2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_voltage_L2_data[8];
	              char hex_string[9];
								int voltage_L2_int = EM_VALUE.B_Phase_parameter.Vb*1000; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", voltage_L2_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_voltage_L2_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_voltage_L2_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}
 
void loadprofile_voltage_L3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_voltage_L3_data[8];
	              char hex_string[9];
								int voltage_L3_int = EM_VALUE.C_Phase_parameter.Vc*1000; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", voltage_L3_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_voltage_L3_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_voltage_L3_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}


void loadprofile_current_L1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_current_L1_data[8];
	              char hex_string[9];
								int current_L1_int = EM_VALUE.A_Phase_parameter.Ia*1000; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", current_L1_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_current_L1_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_current_L1_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}
 
void loadprofile_current_L2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_current_L2_data[8];
	              char hex_string[9];
								int current_L2_int = EM_VALUE.B_Phase_parameter.Ib*1000; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", current_L2_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_current_L2_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_current_L2_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}


void loadprofile_current_L3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_current_L3_data[8];
	              char hex_string[9];
								int current_L3_int = EM_VALUE.C_Phase_parameter.Ic*1000; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", current_L3_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_current_L3_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_current_L3_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}


void loadprofile_total_active_power_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_total_active_power_data[8];
	              char hex_string[9];
								int total_active_power_int = ((EM_VALUE.A_Phase_parameter.Pa+EM_VALUE.B_Phase_parameter.Pb+EM_VALUE.C_Phase_parameter.Pc));
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", total_active_power_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_total_active_power_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_total_active_power_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}


void loadprofile_active_power_L1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

                uint8_t loadprofile_active_power_L1_data[8];
	              char hex_string[9];
	              int active_power_L1_int=0;
	              if(EM_VALUE.A_Phase_parameter.Pa<9999)
								{
								     active_power_L1_int = EM_VALUE.A_Phase_parameter.Pa;
	              }
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", active_power_L1_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_active_power_L1_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_active_power_L1_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_active_power_L2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_active_power_L2_data[8];
	              char hex_string[9];
	
	              int active_power_L2_int=0;
	              if(EM_VALUE.B_Phase_parameter.Pb<9999)
								{
								     active_power_L2_int = EM_VALUE.B_Phase_parameter.Pb;
	              }
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", active_power_L2_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_active_power_L2_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_active_power_L2_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_active_power_L3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_active_power_L3_data[8];
	              char hex_string[9];
	              int active_power_L3_int=0;
	              if(EM_VALUE.C_Phase_parameter.Pc<9999)
								{
								     active_power_L3_int = EM_VALUE.C_Phase_parameter.Pc;
	              }
								
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", active_power_L3_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_active_power_L3_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_active_power_L3_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_frequency_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_frequency_data[8];
	              char hex_string[9];
	
	
	              float_t frequency = (EM_VALUE.A_Phase_parameter.a_frequency > EM_VALUE.B_Phase_parameter.b_frequency) ? 
	                                           ((EM_VALUE.A_Phase_parameter.a_frequency > EM_VALUE.C_Phase_parameter.c_frequency) ? 
	                                            EM_VALUE.A_Phase_parameter.a_frequency : EM_VALUE.C_Phase_parameter.c_frequency) : ((EM_VALUE.B_Phase_parameter.b_frequency > EM_VALUE.C_Phase_parameter.c_frequency) ? EM_VALUE.B_Phase_parameter.b_frequency : EM_VALUE.C_Phase_parameter.c_frequency);
	              
								int frequency_int = frequency*1000; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", frequency_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_frequency_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_frequency_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_power_factor_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_power_factor_data[8];
	              char hex_string[9];
								int power_factor_int = ((EM_VALUE.A_Phase_parameter.a_active_powerfactor+EM_VALUE.B_Phase_parameter.b_active_powerfactor+EM_VALUE.C_Phase_parameter.c_active_powerfactor)/3)*100; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", power_factor_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_power_factor_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_power_factor_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_power_factor_L1_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_power_factor_L1_data[8];
	              char hex_string[9];
								int power_factor_L1_int = EM_VALUE.A_Phase_parameter.a_active_powerfactor*1000; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", power_factor_L1_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_power_factor_L1_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_power_factor_L1_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_power_factor_L2_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{

               uint8_t loadprofile_power_factor_L2_data[8];
	              char hex_string[9];
								int power_factor_L2_int = EM_VALUE.B_Phase_parameter.b_active_powerfactor*1000; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", power_factor_L2_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_power_factor_L2_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_power_factor_L2_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_power_factor_L3_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
               uint8_t loadprofile_power_factor_L3_data[8];
	              char hex_string[9];
								int power_factor_L3_int = EM_VALUE.C_Phase_parameter.c_active_powerfactor*1000; 
	
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", power_factor_L3_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_power_factor_L3_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_power_factor_L3_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

void loadprofile_battery_voltage_function(loadprofile_data_t *flash_loadprofile_store_data_t, uint16_t *loadprofile_data_size, uint32_t items, uint32_t flash_base_addr, uint32_t flash_subregion_size)
{
               uint8_t loadprofile_battery_voltage_data[8];
	              char hex_string[9];  //bat2_vdd
								int battery_voltage_int = bat2_vdd*1000; 
	              //log_print(0X05,"battery_voltage_int: %d",battery_voltage_int);
	              // 将整数转换为十六进制字符串
								sprintf(hex_string, "%08X", battery_voltage_int);
                // 将十六进制字符串转换为字节数组
								for (uint8_t i = 0, j = 0; i < 8; i++, j++) {
										loadprofile_battery_voltage_data[j] = hex_string[i] - '0' + 0x30;  // 将ASCII码转换为对应的十六进制字节
								}

						for (uint8_t n = 0; n < 8; n++,(*loadprofile_data_size)++)
						{
								 flash_loadprofile_store_data_t->loadprofile_data[*loadprofile_data_size]  = loadprofile_battery_voltage_data[n];
						}
						//uart0_SendBuf(billing_store_data_t->billing_data,24);
								// 确保数据长度匹配
								if (*loadprofile_data_size == 8) {
										loadprofile_store_data_write_to_eeprom(items, flash_loadprofile_store_data_t->loadprofile_data, *loadprofile_data_size, flash_base_addr, flash_subregion_size);
								}
								memset(flash_loadprofile_store_data_t->loadprofile_data, 0,8);
}

FLASH_LOADPROFILE_Function_t load_profile_function_map[] = {{{0x01}, loadprofile_date_time_function,1000,24},
				                                                      {{0x02},loadprofile_positive_active_energy_function,105640,8},
																															{{0x03},loadprofile_positive_active_energy_T1_function,140520,8},
																															{{0x04},loadprofile_positive_active_energy_T2_function,175400,8},
																															{{0x05},loadprofile_positive_active_energy_T3_function,210280,8},
																															{{0x06},loadprofile_positive_active_energy_T4_function,245160,8},
																															{{0x07},loadprofile_opositive_active_energy_function,280040,8},
																															{{0x08},loadprofile_opositive_active_energy_T1_function,314920,8},
																															{{0x09},loadprofile_opositive_active_energy_T2_function,349800,8},
																															{{0x10},loadprofile_opositive_active_energy_T3_function,384680,8},
																															{{0x11},loadprofile_opositive_active_energy_T4_function,419560,8},
																															{{0x12},loadprofile_positive_reactive_energy_function,454440,8},
																															{{0x13},loadprofile_positive_reactive_energy_T1_function,489320,8},
																															{{0x14},loadprofile_positive_reactive_energy_T2_function,524200,8},
																															{{0x15}, loadprofile_positive_reactive_energy_T3_function,559080,8},
																															{{0x16}, loadprofile_positive_reactive_energy_T4_function,593960,8},
																															{{0x17}, loadprofile_opositive_reactive_energy_function,628840,8},
																															{{0x18}, loadprofile_opositive_reactive_energy_T1_function,663720,8},
																															{{0x19}, loadprofile_opositive_reactive_energy_T2_function,698600,8},
																															{{0x20}, loadprofile_opositive_reactive_energy_T3_function,733480,8},
																															{{0x21}, loadprofile_opositive_reactive_energy_T4_function,768360,8},
																															{{0x22}, loadprofile_positive_active_max_demand_function,803240,8},																						
																															{{0x23}, loadprofile_positive_active_max_demand_time_function,838120,24},
																															{{0x24}, loadprofile_positive_active_max_demand_T1_function,942760,8},
																															{{0x25}, loadprofile_positive_active_max_demand_time_T1_function,977640,24},
																															{{0x26}, loadprofile_positive_active_max_demand_T2_function,1082280,8},
																															{{0x27}, loadprofile_positive_active_max_demand_time_T2_function,1117160,24},
																															{{0x28}, loadprofile_positive_active_max_demand_T3_function,1221800,8},
																															{{0x29}, loadprofile_positive_active_max_demand_time_T3_function,1256680,24},
																															{{0x30}, loadprofile_positive_active_max_demand_T4_function,1361320,8},
																															{{0x31}, loadprofile_positive_active_max_demand_time_T4_function,1396200,24},
																															{{0x32}, loadprofile_opositive_active_max_demand_function,1500840,8},																						
																															{{0x33}, loadprofile_opositive_active_max_demand_time_function,1535720,24},
																															{{0x34}, loadprofile_opositive_active_max_demand_T1_function,1640360,8},
																															{{0x35}, loadprofile_opositive_active_max_demand_time_T1_function,1675240,24},
																															{{0x36}, loadprofile_opositive_active_max_demand_T2_function,1779880,8},
																															{{0x37}, loadprofile_opositive_active_max_demand_time_T2_function,1814760,24},
																															{{0x38}, loadprofile_opositive_active_max_demand_T3_function,1919400,8},
																															{{0x39}, loadprofile_opositive_active_max_demand_time_T3_function,1954280,24},
																															{{0x40}, loadprofile_opositive_active_max_demand_T4_function,2058920,8},
																															{{0x41}, loadprofile_opositive_active_max_demand_time_T4_function,2093800,24},
																															{{0x42},loadprofile_positive_reactive_max_demand_function,2198440,8},																						
																															{{0x43},loadprofile_positive_reactive_max_demand_time_function,2233320,24},
																															{{0x44},loadprofile_positive_reactive_max_demand_T1_function,2337960,8},
 		 																										  		{{0x45},loadprofile_positive_reactive_max_demand_time_T1_function,2372840,24},
																															{{0x46},loadprofile_positive_reactive_max_demand_T2_function,2477480,8},
																															{{0x47},loadprofile_positive_reactive_max_demand_time_T2_function,2512360,24},
																															{{0x48},loadprofile_positive_reactive_max_demand_T3_function,2617000,8},
																															{{0x49},loadprofile_positive_reactive_max_demand_time_T3_function,2651880,24},
																															{{0x50},loadprofile_positive_reactive_max_demand_T4_function,2756520,8},
																															{{0x51},loadprofile_positive_reactive_max_demand_time_T4_function,2791400,24},
																															{{0x52},loadprofile_opositive_reactive_max_demand_function,2896040,8},																						
																															{{0x53},loadprofile_opositive_reactive_max_demand_time_function,2930920,24},
																															{{0x54},loadprofile_opositive_reactive_max_demand_T1_function,3035560,8},
																															{{0x55},loadprofile_opositive_reactive_max_demand_time_T1_function,3070440,24},
																															{{0x56},loadprofile_opositive_reactive_max_demand_T2_function,3175080,8},
																															{{0x57},loadprofile_opositive_reactive_max_demand_time_T2_function,3209960,24},
																															{{0x58},loadprofile_opositive_reactive_max_demand_T3_function,3314600,8},
																															{{0x59},loadprofile_opositive_reactive_max_demand_time_T3_function,3349480,24},
																															{{0x60},loadprofile_opositive_reactive_max_demand_T4_function,3454120,8},
																															{{0x61}, loadprofile_opositive_reactive_max_demand_time_T4_function,3489000,24},
																															{{0x62}, loadprofile_voltage_L1_function,3523880,8},
																															{{0x63}, loadprofile_voltage_L2_function,3558760,8},
																															{{0x64}, loadprofile_voltage_L3_function,3593640,8},
																															{{0x65}, loadprofile_current_L1_function,3628520,8},
																															{{0x66}, loadprofile_current_L2_function,3663400,8},
																															{{0x67}, loadprofile_current_L3_function,3698280,8},
																															{{0x68}, loadprofile_total_active_power_function,3733160,8},
																															{{0x69}, loadprofile_active_power_L1_function,3768040,8},
																															{{0x70}, loadprofile_active_power_L2_function,3802920,8},
																															{{0x71}, loadprofile_active_power_L3_function,3837800,8},
																															{{0x72}, loadprofile_frequency_function,3872680,8},
																															{{0x73}, loadprofile_power_factor_function,3907560,8},
																															{{0x74}, loadprofile_power_factor_L1_function,3942440,8},
																															{{0x75}, loadprofile_power_factor_L2_function,3977320,8},
																															{{0x76}, loadprofile_power_factor_L3_function,4012200,8},
																															{{0x77}, loadprofile_battery_voltage_function,4047080,8},
                                                              
																};


int current_function_index =0;
int load_profile_function_map_count=0;
 void loadprofile_data_storage(void)
{

            
	           //log_print2(0X05,"C: %d",flash_MainData.loadprofile_number_of_items.number_of_items);
						//log_print2(0X05,"load1:%d",flash_MainData.loadprofile_number_of_items.number_of_items);
						if(flash_MainData.loadprofile_number_of_items.number_of_items >= load_profile_item_max)
						{	// 如果条数是50 ， index恢复0 ， sum = 51
								flash_MainData.loadprofile_number_of_items.number_of_items = 0;
								flash_MainData.loadprofile_number_of_items.number_of_items_max=load_profile_item_max+1;
						}
						
						//log_print2(0X05,"load11:%d",current_function_index);
           // 遍历每个数据项并存储数据
							FLASH_LOADPROFILE_Function_t *loadprofile_func = &load_profile_function_map[current_function_index];

							// 分配缓冲区
							loadprofile_data_t loadprofile_data;
							uint16_t loadprofile_data_size = 0;

							// 调用相应函数生成数据，并传入当前月份和其他必要参数  //当前月
							loadprofile_func->loadprofile_function(&loadprofile_data, &loadprofile_data_size, flash_MainData.loadprofile_number_of_items.number_of_items, loadprofile_func->flash_offset, loadprofile_func->flash_subregion_size);
					  	

					 
							load_profile_function_map_count = 	sizeof(load_profile_function_map) / sizeof(load_profile_function_map[0]);	 								
							// 更新当前函数索引
              current_function_index = (current_function_index + 1) % load_profile_function_map_count;	
             
							//log_print2(0X05,"load2:%d",current_function_index);
							//4360                                             
							if(current_function_index==0)	
							{							
													//log_print2(0X05,"load3:%d",flash_MainData.loadprofile_number_of_items.number_of_items);
												 // 加之前， index + 1 
												 flash_MainData.loadprofile_number_of_items.number_of_items++;
												 if(flash_MainData.loadprofile_number_of_items.number_of_items_max<(load_profile_item_max+1))
												 {	// 如果没满， 总条数 + 1 ， 满了不执行
														 flash_MainData.loadprofile_number_of_items.number_of_items_max++;
														 
												 }
												 int temporary_number_of_items =  flash_MainData.loadprofile_number_of_items.number_of_items;
												 int temporary_number_of_items_max =  flash_MainData.loadprofile_number_of_items.number_of_items_max;
												 //log_print2(0X05,"load3:%d",flash_MainData.loadprofile_number_of_items.number_of_items_max);
												 FLASH_DataLayer_operation(flash_MAINDATA_WRITE,DATALAYER_OPERATION_loadprofile_number_of_items); //存储条数
												 //uw_Delay_flash_data_storage_1ms= 60000 * load_profile_period; //load profile软件设置间隔时间
												 //uw_Delay_flash_data_storage_1ms= 60000 * 4; //load profile软件设置间隔时间
												 FLASH_DataLayer_operation(flash_MAINDATA_READ,DATALAYER_OPERATION_loadprofile_number_of_items); //读出条数
												 if(flash_MainData.loadprofile_number_of_items.number_of_items>load_profile_item_max+1 || flash_MainData.loadprofile_number_of_items.number_of_items_max>load_profile_item_max+1)
												 {
																	 flash_MainData.loadprofile_number_of_items.number_of_items = temporary_number_of_items;
																	 flash_MainData.loadprofile_number_of_items.number_of_items_max = temporary_number_of_items;
												 }
												 uw_Delay_flash_data_storage_1ms = 60000 * load_profile_period; //load profile软件设置间隔时间
						 }	
						   
				   
					 //log_print2(0X05,"P:%d,%d\r\n",flash_MainData.loadprofile_number_of_items.number_of_items,flash_MainData.loadprofile_number_of_items.number_of_items_max);
          
					
}

