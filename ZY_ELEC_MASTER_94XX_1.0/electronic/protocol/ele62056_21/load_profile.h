#ifndef __LOAD_PROFILE_H
#define __LOAD_PROFILE_H
#include "v_stdio.h"
#include "datalayer.h"
#include "ele62056_21.h"
#include "load_profile.h"


#define load_profile_item_max 4360 //最大4360条数据，标书要求最大4360条数据

extern int load_profile_period;
extern int load_profile_start_index;
extern int load_profile_end_index;




void read_data_from_flash(uint32_t items, uint32_t eeprom_base_addr, uint32_t subregion_size, uint8_t *loadprofile_read_buffer, uint16_t buffer_index);
void read_selected_data_from_flash1(uint32_t items, uint8_t *loadprofile_read_buffer, uint16_t *loadprofile_buffer_index);
void read_selected_data_from_flash2(uint32_t items, uint8_t *loadprofile_read_buffer, uint16_t *loadprofile_buffer_index);
void read_selected_data_from_flash3(uint32_t items, uint8_t *loadprofile_read_buffer, uint16_t *loadprofile_buffer_index);
void read_selected_data_from_flash4(uint32_t items, uint8_t *loadprofile_read_buffer, uint16_t *loadprofile_buffer_index);
void get_load_profile_read_once_data1(uint32_t current_items);
void get_load_profile_read_once_data2(uint32_t current_items);
void get_load_profile_read_once_data3(uint32_t current_items);
void get_load_profile_read_once_data4(uint32_t current_items);
void get_load_profile_read_twice_data1(uint32_t current_items);
void get_load_profile_read_twice_data2(uint32_t current_items);
void get_load_profile_read_twice_data3(uint32_t current_items);
void get_load_profile_read_twice_data4(uint32_t current_items);
void get_load_profile_all_items(void);
void get_load_profile_specify_items(void);
void get_load_profile_specify_time(void);
void loadprofile_process(void);
//void profile_reset(void); //loadprofile清零
void get_load_profile_all_items1(void);
void get_load_profile_all_items2(void);
void get_load_profile_all_items3(void);
void get_load_profile_all_items4(void);
void get_load_profile_specify_items1(void);
void get_load_profile_specify_items2(void);
void get_load_profile_specify_items3(void);
void get_load_profile_specify_items4(void);
void get_load_profile_specify_time1(void);
void get_load_profile_specify_time2(void);
void get_load_profile_specify_time3(void);
void get_load_profile_specify_time4(void);
bool loadprofile_configure_init_setting(void);
	
#endif


