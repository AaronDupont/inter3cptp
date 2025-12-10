/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■maindata.c
****摘    要：■
****作	  者：■孙壮
****联系方式：■1xx xxxx xxxx
****更新记录：
******************************************************************************************************/
#include "datalayer.h"

MainData_t MainData;

// 8个区域的起始地址（对应之前的分配表）
const uint16_t area_start_addr[EEPROM_EM_AREA_NUM] = {
    EEPROM_EM_DATA_ADDR, 
    EEPROM_EM_DATA_ADDR + 1 * AREA_LEN , 
    EEPROM_EM_DATA_ADDR + 2 * AREA_LEN,
    EEPROM_EM_DATA_ADDR + 3 * AREA_LEN,
    EEPROM_EM_DATA_ADDR + 4 * AREA_LEN,
    EEPROM_EM_DATA_ADDR + 5 * AREA_LEN,
    EEPROM_EM_DATA_ADDR + 6 * AREA_LEN,	
    EEPROM_EM_DATA_ADDR + 7 * AREA_LEN,
};

uint32_t do_CRC(const uint8_t *new_data, size_t lenda);

// 轮换写入函数
void rotate_write_em_data(uint8_t* new_data) {
    Em_Eeprom_Data_t write_data;
	Em_Eeprom_Data_t tmp_data;
	uint16_t crc_stored = 0;
    uint8_t write_area_index = MainData.em_saveArea_index; // 写入eeprom的数据块索引
	uint8_t write_suc = 0;

    // 填充数据
    memcpy(write_data.data, new_data, EM_DATA_LEN);
  	uint16_t crc = do_CRC(new_data, EM_DATA_LEN);  // 计算CRC16
    write_data.crc[0] = (crc >> 8) & 0xFF;  // 高位字节先存
	write_data.crc[1] = crc & 0xFF;        // 低位字节后存 


    while(write_suc == 0)
    {
            write_area_index = MainData.em_saveArea_index;
            // 执行EEPROM写入
            eeprom_write(area_start_addr[write_area_index], (uint8_t*)&write_data, sizeof(Em_Eeprom_Data_t));
            // 读取刚写入的数据, 查看crc是否和计算的值一致

            eeprom_read(area_start_addr[write_area_index ], (uint8_t*)&tmp_data, sizeof(Em_Eeprom_Data_t));
        
            crc_stored = (tmp_data.crc[0] << 8) | tmp_data.crc[1];
        
            if(crc_stored == crc){ // 存储正常
                    MainData.em_saveArea_index =  (MainData.em_saveArea_index + 1) % EEPROM_EM_AREA_NUM;
                    write_suc = 1;
                    break;
            }else{
                    MainData.em_saveArea_index =  (MainData.em_saveArea_index + 1) % EEPROM_EM_AREA_NUM;
                    
                    Delay_ms(1000);	
                    WDT_Clear();
                    log_print2(LL_ALL , "save em data fail");
                    
            }
        
    }
	
    	
}

// 读取最新数据函数
uint8_t rotate_read_em_data(uint8_t* read_data) {

    Em_Eeprom_Data_t temp;
	uint16_t crc_stored;
    uint8_t  latest_data_index = (MainData.em_saveArea_index + EEPROM_EM_AREA_NUM - 1 ) % EEPROM_EM_AREA_NUM;
		
	// 读取最新的数据
	eeprom_read(area_start_addr[latest_data_index], (uint8_t*)&temp, sizeof(Em_Eeprom_Data_t));
    memcpy(read_data, temp.data, EM_DATA_LEN);
	
    return 1;  // 成功返回1，失败返回0（可扩展错误处理）
}

//保存电能, 更新全局对比计量数据变量
void save_emData(void)
{
    // 保存最新的计量数据
    rotate_write_em_data((uint8_t *)&EM_DATA);
    // 更新 历史的计量比对数据
    rotate_read_em_data((uint8_t *)&MainData.pre_saveem_data);

}
	


// 从eeprom中更新计量数据到全局变量
void  emData_init_fromEeprom(void)
{
	rotate_read_em_data((uint8_t *)&MainData.em_data);
	rotate_read_em_data((uint8_t *)&MainData.pre_saveem_data);
	
}


// 清除eeprom中全部数据块的计量数据
void clear_eeprm_emData(void)
{
		Em_Eeprom_Data_t write_data;
		memset(&write_data, 0, sizeof(Em_Eeprom_Data_t));
		
		// 先清零内存中的EM_DATA（即MainData.em_data）
		memset(&EM_DATA, 0, sizeof(em_data_t));
		memset(&MainData.pre_saveem_data, 0, sizeof(em_data_t));
		
		// 将清零后的数据复制到write_data，并计算CRC
		memcpy(write_data.data, &EM_DATA, EM_DATA_LEN);
		uint16_t crc = do_CRC(write_data.data, EM_DATA_LEN);
		write_data.crc[0] = (crc >> 8) & 0xFF;
		write_data.crc[1] = crc & 0xFF;
		
		// 8个区域的数据全部清空，使用清零后的数据写入
		for(int i =0 ; i< EEPROM_EM_AREA_NUM; i++)
		{
			eeprom_write(area_start_addr[i], (uint8_t*)&write_data, sizeof(Em_Eeprom_Data_t));
		}
		
		MainData.em_saveArea_index = 0;
		DataLayer_operation(MAINDATA_WRITE , DATALAYER_OPERATION_EM_SAVEAREA_INDEX);
		
		// 读取eeprom, 更新全局变量数据（此时读取的应该是清零后的数据）
		emData_init_fromEeprom();	
		
}

volatile uint16_t gui_alert_report_Event = 0;


/*-------------------------------------------------------
函数名：void DataLayer_operation_use_param(maindata_rw_t rw, EEPROM_PROTOCOL_DATA_T protocol_data , void * data_ptr)
描  述：新的存储eeprom数据的函数,
输  入：rw: eeprom 读写类型
				protocol_data: 保存的协议数据枚举
				data_ptr: 数据指针
返回值：无
创建者：Xiaye
-------------------------------------------------------*/
void DataLayer_operation_use_param(maindata_rw_t rw, EEPROM_PROTOCOL_DATA_T protocol_data, void *data_ptr)
{
    uint8_t buf[100];	// 数据缓冲区
    uint32_t addr;	// 数据地址
    uint32_t num;	// 字节个数
    uint8_t month_hex = ByteBCD2HEX(rTime.Month) ;	// 月份 的hex

    switch (protocol_data) {
    // 写正向有功功率最大需量 (包含 ALL 和 费率1 2 3 4下的)
    case MAXIMUM_FORWORD_ACTIVE_POWER:
        addr = PROC_BYTE_MAX_FOR_ACT_POWER; // 数据地址
        num = PROC_BYTE_MAX_FOR_ACT_POWER;	// 字节个数
        break;

    // 写反向有功功率最大需量 (包含 ALL 和 费率1 2 3 4下的)
    case MAXIMUM_REVERSE_ACTIVE_POWER:
        addr = PROC_ADDR_MAX_REVERSE_ACT_POWER; // 数据地址
        num = PROC_BYTE_MAX_REVERSE_ACT_POWER;	// 字节个数
        break;

    // 写正向无功功率最大需量 (包含 ALL 和 费率1 2 3 4下的)
    case MAXIMUM_FORWORD_REACTIVE_POWER:
        addr = PROC_ADDR_MAX_FOR_REACT_POWER; // 数据地址
        num = PROC_BYTE_MAX_FOR_REACT_POWER;	// 字节个数
        break;

    // 写反向无功功率最大需量 (包含 ALL 和 费率1 2 3 4下的)
    case MAXIMUM_REVERSE_REACTIVE_POWER:
        addr = PROC_ADDR_MAX_REVERSE_REACT_POWER; // 数据地址
        num  = PROC_BYTE_MAX_REVERSE_REACT_POWER;	// 字节个数
        break;

    /******************************/
    // 历史前1 月 正向有功
    case HIS_PRE1_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE1_MAX_FOR_ACT_POWER;   // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前1 月 反向有功
    case HIS_PRE1_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE1_MAX_REVE_ACT_POWER; // 数据地址 
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前1 月 正向无功
    case HIS_PRE1_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE1_MAX_FOR_REACT_POWER; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前1 月 反向无功
    case HIS_PRE1_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE1_MAX_REVE_REACT_POWER; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /******************************/
    // 历史前2 月 正向有功
    case HIS_PRE2_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE2_MAX_FOR_ACT_POWER;    // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前2 月 反向有功
    case HIS_PRE2_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE2_MAX_REVE_ACT_POWER  ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前2 月 正向无功
    case HIS_PRE2_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE2_MAX_FOR_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前2 月 反向无功
    case HIS_PRE2_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE2_MAX_REVE_REACT_POWER; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /******************************/
    // 历史前3 月 正向有功
    case HIS_PRE3_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE3_MAX_FOR_ACT_POWER;     // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前3 月 反向有功
    case HIS_PRE3_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE3_MAX_REVE_ACT_POWER  ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前3 月 正向无功
    case HIS_PRE3_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE3_MAX_FOR_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前3 月 反向无功
    case HIS_PRE3_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE3_MAX_REVE_REACT_POWER; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /******************************/
    // 历史前4 月 正向有功
    case HIS_PRE4_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE4_MAX_FOR_ACT_POWER ;    // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前4 月 反向有功
    case HIS_PRE4_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE4_MAX_REVE_ACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前4 月 正向无功
    case HIS_PRE4_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE4_MAX_FOR_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前4 月 反向无功
    case HIS_PRE4_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE4_MAX_REVE_REACT_POWER; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /******************************/
    // 历史前5 月 正向有功
    case HIS_PRE5_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE5_MAX_FOR_ACT_POWER;    // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前5 月 反向有功
    case HIS_PRE5_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE5_MAX_REVE_ACT_POWER; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前5 月 正向无功
    case HIS_PRE5_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE5_MAX_FOR_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前5 月 反向无功
    case HIS_PRE5_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE5_MAX_REVE_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /******************************/
    // 历史前6 月 正向有功
    case HIS_PRE6_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE6_MAX_FOR_ACT_POWER;    // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前6 月 反向有功
    case HIS_PRE6_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE6_MAX_REVE_ACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前6 月 正向无功
    case HIS_PRE6_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE6_MAX_FOR_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前6 月 反向无功
    case HIS_PRE6_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE6_MAX_REVE_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /******************************/
    // 历史前7 月 正向有功
    case HIS_PRE7_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE7_MAX_FOR_ACT_POWER;    // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前7 月 反向有功
    case HIS_PRE7_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE7_MAX_REVE_ACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前7 月 正向无功
    case HIS_PRE7_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE7_MAX_FOR_REACT_POWER  ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前7 月 反向无功
    case HIS_PRE7_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE7_MAX_REVE_REACT_POWER  ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /******************************/
    // 历史前8 月 正向有功
    case HIS_PRE8_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE8_MAX_FOR_ACT_POWER;    // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前8 月 反向有功
    case HIS_PRE8_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE8_MAX_REVE_ACT_POWER  ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前8 月 正向无功
    case HIS_PRE8_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE8_MAX_FOR_REACT_POWER  ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前8 月 反向无功
    case HIS_PRE8_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE8_MAX_REVE_REACT_POWER  ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /******************************/
    // 历史前9 月 正向有功
    case HIS_PRE9_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE9_MAX_FOR_ACT_POWER;    // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前9 月 反向有功
    case HIS_PRE9_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE9_MAX_REVE_ACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前9 月 正向无功
    case HIS_PRE9_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE9_MAX_FOR_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前9 月 反向无功
    case HIS_PRE9_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE9_MAX_REVE_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /******************************/
    // 历史前10 月 正向有功
    case HIS_PRE10_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE10_MAX_FOR_ACT_POWER;    // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前10 月 反向有功
    case HIS_PRE10_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE10_MAX_REVE_ACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前10 月 正向无功
    case HIS_PRE10_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE10_MAX_FOR_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前10 月 反向无功
    case HIS_PRE10_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE10_MAX_REVE_REACT_POWER  ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /******************************/
    // 历史前11 月 正向有功
    case HIS_PRE11_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE11_MAX_FOR_ACT_POWER;    // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前11 月 反向有功
    case HIS_PRE11_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE11_MAX_REVE_ACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前11 月 正向无功
    case HIS_PRE11_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE11_MAX_FOR_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前11 月 反向无功
    case HIS_PRE11_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE11_MAX_REVE_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /******************************/
    // 历史前12 月 正向有功
    case HIS_PRE12_MAX_FOR_ACT_POWER:
        addr = PROC_ADDR_PRE12_MAX_FOR_ACT_POWER;    // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前12 月 反向有功
    case HIS_PRE12_MAX_REVE_ACT_POWER:
        addr = PROC_ADDR_PRE12_MAX_REVE_ACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前12 月 正向无功
    case HIS_PRE12_MAX_FOR_REACT_POWER:
        addr = PROC_ADDR_PRE12_MAX_FOR_REACT_POWER   ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    // 历史前12 月 反向无功
    case HIS_PRE12_MAX_REVE_REACT_POWER:
        addr = PROC_ADDR_PRE12_MAX_REVE_REACT_POWER ; // 数据地址
        num  = MAX_DEMAND_STRUCT_SIZE;	// 字节个数
        break;

    /********************  energy   **********************/
    // 正向有功
    case FOR_ACTIVE_ENERGY:
        addr = FOR_ACTIVE_ENERGY_ADDR ;
        num = ENERGY_DATA_SIZE;
        break;

    // 反向有功
    case REVE_ACTIVE_ENERGY:
        addr = REVE_ACTIVE_ENERGY_ADDR;
        num = ENERGY_DATA_SIZE;
        break;

    // 正向无功
    case FOR_REACTIVE_ENERGY:
        addr = FOR_REACTIVE_ENERGY_ADDR;
        num = ENERGY_DATA_SIZE;
        break;

    // 反向无功
    case REVE_REACTIVE_ENERGY:
        addr = REVE_REACTIVE_ENERGY_ADDR;
        num = ENERGY_DATA_SIZE;
        break;
		
		// 无功第一象限
		case REACTIVE_ENERGY_QI:
				addr = REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
				// 无功第二象限
		case REACTIVE_ENERGY_QII:
				addr = REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
				// 无功第三象限
		case REACTIVE_ENERGY_QIII:
				addr = REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
				// 无功第四象限
		case REACTIVE_ENERGY_QIV:
				addr = REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		// pre1
		case HIS_PRE1_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE1_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE1_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE1_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE1_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE1_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE1_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE1_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE1_REACTIVE_ENERGY_QI:
				addr = HIS_PRE1_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE1_REACTIVE_ENERGY_QII:
				addr = HIS_PRE1_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE1_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE1_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE1_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE1_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
				// pre2
		case HIS_PRE2_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE2_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE2_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE2_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE2_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE2_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE2_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE2_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE2_REACTIVE_ENERGY_QI:
				addr = HIS_PRE2_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE2_REACTIVE_ENERGY_QII:
				addr = HIS_PRE2_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE2_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE2_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE2_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE2_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
						// pre3
		case HIS_PRE3_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE3_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE3_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE3_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE3_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE3_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE3_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE3_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE3_REACTIVE_ENERGY_QI:
				addr = HIS_PRE3_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE3_REACTIVE_ENERGY_QII:
				addr = HIS_PRE3_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE3_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE3_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE3_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE3_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
						// pre4
		case HIS_PRE4_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE4_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE4_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE4_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE4_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE4_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE4_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE4_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE4_REACTIVE_ENERGY_QI:
				addr = HIS_PRE4_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE4_REACTIVE_ENERGY_QII:
				addr = HIS_PRE4_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE4_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE4_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE4_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE4_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
						// pre5
		case HIS_PRE5_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE5_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE5_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE5_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE5_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE5_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE5_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE5_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE5_REACTIVE_ENERGY_QI:
				addr = HIS_PRE5_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE5_REACTIVE_ENERGY_QII:
				addr = HIS_PRE5_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE5_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE5_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE5_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE5_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
						// pre6
		case HIS_PRE6_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE6_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE6_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE6_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE6_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE6_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE6_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE6_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE6_REACTIVE_ENERGY_QI:
				addr = HIS_PRE6_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE6_REACTIVE_ENERGY_QII:
				addr = HIS_PRE6_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE6_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE6_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE6_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE6_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
								// pre7
		case HIS_PRE7_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE7_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE7_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE7_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE7_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE7_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE7_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE7_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE7_REACTIVE_ENERGY_QI:
				addr = HIS_PRE7_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE7_REACTIVE_ENERGY_QII:
				addr = HIS_PRE7_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE7_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE7_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE7_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE7_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		
								// pre8
		case HIS_PRE8_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE8_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE8_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE8_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE8_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE8_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE8_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE8_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE8_REACTIVE_ENERGY_QI:
				addr = HIS_PRE8_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE8_REACTIVE_ENERGY_QII:
				addr = HIS_PRE8_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE8_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE8_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE8_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE8_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		
								// pre9
		case HIS_PRE9_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE9_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE9_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE9_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE9_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE9_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE9_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE9_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE9_REACTIVE_ENERGY_QI:
				addr = HIS_PRE9_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE9_REACTIVE_ENERGY_QII:
				addr = HIS_PRE9_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE9_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE9_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE9_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE9_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
								// pre10
		case HIS_PRE10_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE10_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE10_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE10_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE10_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE10_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE10_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE10_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE10_REACTIVE_ENERGY_QI:
				addr = HIS_PRE10_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE10_REACTIVE_ENERGY_QII:
				addr = HIS_PRE10_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE10_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE10_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE10_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE10_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
								// pre11
		case HIS_PRE11_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE11_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE11_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE11_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE11_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE11_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE11_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE11_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE11_REACTIVE_ENERGY_QI:
				addr = HIS_PRE11_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE11_REACTIVE_ENERGY_QII:
				addr = HIS_PRE11_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE11_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE11_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE11_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE11_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
								// pre12
		case HIS_PRE12_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE12_FOR_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE12_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE12_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE12_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE12_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE12_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE12_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE12_REACTIVE_ENERGY_QI:
				addr = HIS_PRE12_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE12_REACTIVE_ENERGY_QII:
				addr = HIS_PRE12_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE12_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE12_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE12_REACTIVE_ENERGY_QIV:
				addr = HIS_PRE12_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		/*******************  上月累计总的energy    ********************/
		case HIS_PRE_MONTH_TOTAL_FOR_ACTIVE_ENERGY:
				addr = HIS_PRE_MONTH_TOTAL_FOR_ACTIVE_ENERGY_ADDR; 
				num  = ENERGY_DATA_SIZE	; 
			break;
		
		case HIS_PRE_MONTH_TOTAL_REVE_ACTIVE_ENERGY:
				addr = HIS_PRE_MONTH_TOTAL_REVE_ACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
				
				
		case HIS_PRE_MONTH_TOTAL_FOR_REACTIVE_ENERGY:
				addr = HIS_PRE_MONTH_TOTAL_FOR_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
				
		case HIS_PRE_MONTH_TOTAL_REVE_REACTIVE_ENERGY:
				addr = HIS_PRE_MONTH_TOTAL_REVE_REACTIVE_ENERGY_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
						
		case HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QI:
				addr = HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QI_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
								
								
		case HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QII:
				addr = HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
										
										
		case HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIII:
				addr = HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIII_ADDR;
				num  = ENERGY_DATA_SIZE	; 
			break;
												
												
		case HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIV: 
				addr = HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIV_ADDR;
				num  = ENERGY_DATA_SIZE	;  
			break;
		
		
    }

    switch (rw) {
    // 写
    case MAINDATA_WRITE:
        // 数据存储eerpom
        DataLayer_storage_write(addr + EEPROM_PROTOCOL_ADDR, (uint8_t *)data_ptr, num);
        break;

    // 读
    case MAINDATA_READ:
        // 读取eerpom数据
        DataLayer_storage_read(addr + EEPROM_PROTOCOL_ADDR, (uint8_t *)data_ptr, num);
        break;

    default:
        break;
    }

    return ;
}





/*****************************************************************************************************
函数名称：	uint8_t	DataLayer_operation(maindata_rw_t rw,DataLayer_operation_t operation)
函数功能：	数据层顶层写入
输入参数：	数据标识，数组指针
返回参数：	0/1    成功/失败
******************************************************************************************************/
uint8_t	DataLayer_operation(maindata_rw_t rw,DataLayer_operation_t operation)
{	
	uint8_t buf[DATALAYER_EEPROM_BYTES];
	uint32_t addr;
	uint32_t num;
	uint8_t ret;
	
	memset(buf,0,DATALAYER_EEPROM_BYTES);
	
	switch (rw)
	{
	case MAINDATA_READ:

		switch(operation)
		{
			// 表号
			case  DATALAYER_OPERATION_METER_INFO: 	
				addr = ((uint8_t *)&MainData.meter_info - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.meter_info);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);	
				memcpy(&MainData.meter_info,buf,num);

				break;

			// 校表参数
			case DATALAYER_OPERATION_EM_CHECK:
				addr = ((uint8_t *)&MainData.em_check - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.em_check);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.em_check,buf,num);
			
				break;
			
			// 特殊图标数据
			case DATALAYER_OPERATION_EM_SPECIAL:
				addr = ((uint8_t *)&MainData.em_special - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.em_special);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.em_special,buf,num);

				break;
			

			
			
			case DATALAYER_OPERATION_TIME:
				addr = ((uint8_t *)&MainData.mytmstruct - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.mytmstruct);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.mytmstruct,buf,num);
				break;
			
			
			case  DATALAYER_OPERATION_SECRET_SETTING: 	
				addr = ((uint8_t *)&MainData.password_setting - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.password_setting);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.password_setting,buf,num);
				break;
			
			// 错误数据
			case DATALAYER_OPERATION_EM_ERR_REPORT:

				addr = ((uint8_t *)&MainData.energy_em_err - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.energy_em_err);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.energy_em_err,buf,num);
			
				break;
			
			// 上盖首次开盖时间
			case  DATALAYER_OPERATION_cover1_open: 	
				addr = ((uint8_t *)&MainData.cover1_open - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.cover1_open);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.cover1_open,buf,num);
				break;
			
			// 下盖首次开盖时间
			case  DATALAYER_OPERATION_cover2_open: 	
				addr = ((uint8_t *)&MainData.cover2_open - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.cover2_open);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.cover2_open,buf,num);
				break;
			
			// 上下盖开盖次数
			case  DATALAYER_OPERATION_cover_open_numbers: 	
				addr = ((uint8_t *)&MainData.cover_open_numbers - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.cover_open_numbers);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.cover_open_numbers,buf,num);
				break;
			
			// 最大需量周期设置参数
			case  DATALAYER_OPERATION_DEMAND_REGISTER: 	
				addr = ((uint8_t *)&MainData.demad_register - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.demad_register);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.demad_register,buf,num);
				break;
			
			// 日期设置
			case  DATALAYER_OPERATION_calendar_setting: 	
				addr = ((uint8_t *)&MainData.calendar_setting - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.calendar_setting);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				//uart1_sendbuf(buf,200);
				memcpy(&MainData.calendar_setting,buf,num);
				break;
			
			// 时钟
			case  DATALAYER_OPERATION_CLOCK: 	
				addr = ((uint8_t *)&MainData.time_clock - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.time_clock);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.time_clock,buf,num);
				break;
			
			// flash 写入条数
			case  DATALAYER_OPERATION_flash_number_of_items: 	
				addr = ((uint8_t *)&MainData.flash_number_of_items - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.flash_number_of_items);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.flash_number_of_items,buf,num);
				break;
			

			// billing 结尾
			case  DATALAYER_OPERATION_end_of_billing: 	
				addr = ((uint8_t *)&MainData.end_of_billing - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.end_of_billing);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.end_of_billing,buf,num);
				break;
			
			case  DATALAYER_OPERATION_Billing_configure: 	
				addr = ((uint8_t *)&MainData.billing_configure - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.billing_configure);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.billing_configure,buf,num);
				break;
			
			// 上下盖事件条数
			case  DATALAYER_OPERATION_standard_evevt_index: 	
				addr = ((uint8_t *)&MainData.standard_event_index - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.standard_event_index);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.standard_event_index,buf,num);
				break;
			// 开关盖事件
			case  DATALAYER_OPERATION_cover_index: 	
				addr = ((uint8_t *)&MainData.fraud_detection_index - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.fraud_detection_index);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.fraud_detection_index,buf,num);
				break;
			
			case  DATALAYER_OPERATION_power_quality_index: 	
				addr = ((uint8_t *)&MainData.power_quality_index - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.power_quality_index);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.power_quality_index,buf,num);
				break;
			
			
			case  DATALAYER_OPERATION_billing_index: 	
				addr = ((uint8_t *)&MainData.billing_index - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.billing_index);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.billing_index,buf,num);
			  break;
			
			case  DATALAYER_OPERATION_scroll_display_configure: 	
				addr = ((uint8_t *)&MainData.scroll_display_configure - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.scroll_display_configure);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.scroll_display_configure,buf,num);
				break;
			
			case  DATALAYER_OPERATION_manual_display_configure: 	
				addr = ((uint8_t *)&MainData.manual_display_configure - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.manual_display_configure);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.manual_display_configure,buf,num);
				break;
			
			// 生产模式
			case  DATALAYER_OPERATION_productmode_configure: 	
				addr = ((uint8_t *)&MainData.production_mode - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.production_mode);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.production_mode,buf,num);
				break;
			
			// 初始化标记
			case  DATALAYER_OPERATION_power_up_para_init_flag: 	
				addr = ((uint8_t *)&MainData.power_up_para_init_flag - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.power_up_para_init_flag);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.power_up_para_init_flag,buf,num);
			break;
			
			// billing上一次生成的月份
			case  DATALAYER_OPERATION_billing_month: 	
				addr = ((uint8_t *)&MainData.billing_month - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.billing_month);
				DataLayer_storage_read(addr+EEPROM_START_ADDR,buf,num);
				memcpy(&MainData.billing_month,buf,num);
				break;
			
			// 继电器状态
			case DATALAYER_OPERATION_RELAY_STATE:
				addr = ((uint8_t *)&MainData.relay_state - (uint8_t *)&MainData.MainData_EE_start);
				num = sizeof(MainData.relay_state);
				DataLayer_storage_read(addr + EEPROM_START_ADDR, buf, num);
				memcpy(&MainData.relay_state, buf, num);
				break;
			
			// 余量存储
			case DATALAYER_OPERATION_BALANCE:
				addr = ((uint8_t *)&MainData.balance - (uint8_t *)&MainData.MainData_EE_start);
				num = sizeof(MainData.balance);
				DataLayer_storage_read(addr + EEPROM_START_ADDR, buf, num);
				memcpy(&MainData.balance, buf, num);			
				break;
			
			
					// D相电流错误比例
		case DATALAYER_OPERATION_CURRENT_D_ERR:
				addr = CURRENT_ID_ERR_ADDR;
				num  = CURRENT_ID_ERR_SIZE; 
				DataLayer_storage_read(addr + EEPROM_START_ADDR, buf, num);
				memcpy(&MainData.em_value.D_Phase_parameter.Id_err , buf,  num);

				break;
			
			// 电压校准系数
		case DATALAYER_OPERATION_VOLTAGE_COEF:
				addr = VOLTAGE_COEF_ADDR;
				num  = VOLTAGE_COEF_SIZE; 
				DataLayer_storage_read(addr + EEPROM_START_ADDR, buf, num);
				memcpy(&em_config.voltage_coefficient , buf,  num);
				break;
			
			// 电流校准系数
		case DATALAYER_OPERATION_CURRENT_COEF:
				addr = CURRENT_COEF_ADDR;
				num  = CURRENT_COEF_SIZE; 
				DataLayer_storage_read(addr + EEPROM_START_ADDR, buf, num);
				memcpy(&em_config.current_coefficient , buf,  num);
				break;
			
			// 功率校准系数
		case DATALAYER_OPERATION_POWER_COEF:
				addr = POWER_COEF_ADDR;
				num  = POWER_COEF_SIZE; 
				DataLayer_storage_read(addr + EEPROM_START_ADDR, buf, num);
				memcpy(&em_config.power_coefficient , buf,  num);
				break;
			        //计量数据存储位置读取
		case DATALAYER_OPERATION_EM_SAVEAREA_INDEX:
			addr = ((uint8_t *)&MainData.em_saveArea_index - (uint8_t *)&MainData.MainData_EE_start);
			num = sizeof(MainData.em_saveArea_index);
			DataLayer_storage_read(addr + EEPROM_START_ADDR, buf, num);
			memcpy(&MainData.em_saveArea_index, buf, num);	
            break;
			
			default:
				break;
		}

		break;
		
		
	case MAINDATA_WRITE:

		switch(operation)
		{
			case  DATALAYER_OPERATION_METER_INFO: 	
				addr = ((uint8_t *)&MainData.meter_info - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.meter_info);
				// memset(buf,0,num);
				// DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);	//先清零E2
				memcpy(buf,&MainData.meter_info,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;

			case DATALAYER_OPERATION_EM_CHECK:
				addr = ((uint8_t *)&MainData.em_check - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.em_check);
				// memset(buf,0,num);
				// DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);	//先清零E2
				memcpy(buf,&MainData.em_check,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
      case DATALAYER_OPERATION_EM_SPECIAL:
				addr = ((uint8_t *)&MainData.em_special - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.em_special);
				// memset(buf,0,num);
				// DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);	//先清零E2
				memcpy(buf,&MainData.em_special,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			

			
			case  DATALAYER_OPERATION_TIME: 
				addr = ((uint8_t *)&MainData.mytmstruct - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.mytmstruct);
				memcpy(buf,&MainData.mytmstruct,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;	

			
			case  DATALAYER_OPERATION_SECRET_SETTING: 
				addr = ((uint8_t *)&MainData.password_setting - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.password_setting);
				memcpy(buf,&MainData.password_setting,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			
			case DATALAYER_OPERATION_EM_ERR_REPORT:
				addr = ((uint8_t *)&MainData.energy_em_err - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.energy_em_err);
				// memset(buf,0,num);
				// DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);	//鍏堟竻闆禘2
				memcpy(buf,&MainData.energy_em_err,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			
			case  DATALAYER_OPERATION_DEMAND_REGISTER: 	
				addr = ((uint8_t *)&MainData.demad_register - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.demad_register);
				memcpy(buf,&MainData.demad_register,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			case  DATALAYER_OPERATION_CLOCK: 	
				addr = ((uint8_t *)&MainData.time_clock - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.time_clock);
				memcpy(buf,&MainData.time_clock,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			case  DATALAYER_OPERATION_calendar_setting: 	
				addr = ((uint8_t *)&MainData.calendar_setting - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.calendar_setting);
				memcpy(buf,&MainData.calendar_setting,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			case  DATALAYER_OPERATION_end_of_billing: 	
				addr = ((uint8_t *)&MainData.end_of_billing - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.end_of_billing);
				memcpy(buf,&MainData.end_of_billing,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			case  DATALAYER_OPERATION_Billing_configure: 	
				addr = ((uint8_t *)&MainData.billing_configure - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.billing_configure);
				memcpy(buf,&MainData.billing_configure,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			case  DATALAYER_OPERATION_standard_evevt_index: 	
				addr = ((uint8_t *)&MainData.standard_event_index - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.standard_event_index);
				memcpy(buf,&MainData.standard_event_index,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			case  DATALAYER_OPERATION_cover_index: 	
				addr = ((uint8_t *)&MainData.fraud_detection_index - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.fraud_detection_index);
				memcpy(buf,&MainData.fraud_detection_index,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			

			case  DATALAYER_OPERATION_power_quality_index: 	
				addr = ((uint8_t *)&MainData.power_quality_index - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.power_quality_index);
				memcpy(buf,&MainData.power_quality_index,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
		
			case  DATALAYER_OPERATION_billing_index: 	
				addr = ((uint8_t *)&MainData.billing_index - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.billing_index);
				memcpy(buf,&MainData.billing_index,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			
			case  DATALAYER_OPERATION_cover1_open: 	//开上盖时间
				addr = ((uint8_t *)&MainData.cover1_open - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.cover1_open);
				memcpy(buf,&MainData.cover1_open,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			case  DATALAYER_OPERATION_cover2_open: //开下盖时间
				addr = ((uint8_t *)&MainData.cover2_open - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.cover2_open);
				memcpy(buf,&MainData.cover2_open,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;	
			
			case  DATALAYER_OPERATION_cover_open_numbers: //开盖次数
				addr = ((uint8_t *)&MainData.cover_open_numbers - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.cover_open_numbers);
				memcpy(buf,&MainData.cover_open_numbers,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			case  DATALAYER_OPERATION_flash_number_of_items: 
				addr = ((uint8_t *)&MainData.flash_number_of_items - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.flash_number_of_items);
				memcpy(buf,&MainData.flash_number_of_items,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			
			
			case  DATALAYER_OPERATION_scroll_display_configure: 	
				addr = ((uint8_t *)&MainData.scroll_display_configure - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.scroll_display_configure);
				memcpy(buf,&MainData.scroll_display_configure,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
//			case  DATALAYER_OPERATION_scroll_display_configure1: 	
//				addr = ((uint8_t *)&MainData.scroll_display_configure.scroll_display_configure_data1 - (uint8_t *)&MainData.MainData_EE_start); 
//				num = sizeof(MainData.scroll_display_configure.scroll_display_configure_data1);
//				memcpy(buf,&MainData.scroll_display_configure.scroll_display_configure_data1,num);
//				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
//				break;
//			
//			case  DATALAYER_OPERATION_scroll_display_configure2: 	
//				addr = ((uint8_t *)&MainData.scroll_display_configure.scroll_display_configure_data2 - (uint8_t *)&MainData.MainData_EE_start); 
//				num = sizeof(MainData.scroll_display_configure.scroll_display_configure_data2);
//				memcpy(buf,&MainData.scroll_display_configure.scroll_display_configure_data2,num);
//				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
//				break;
//			
//			case  DATALAYER_OPERATION_scroll_display_configure3: 	
//				addr = ((uint8_t *)&MainData.scroll_display_configure.scroll_display_configure_data3 - (uint8_t *)&MainData.MainData_EE_start); 
//				num = sizeof(MainData.scroll_display_configure.scroll_display_configure_data3);
//				memcpy(buf,&MainData.scroll_display_configure.scroll_display_configure_data3,num);
//				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
//				break;
			
			case  DATALAYER_OPERATION_manual_display_configure: 	
				addr = ((uint8_t *)&MainData.manual_display_configure - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.manual_display_configure);
				memcpy(buf,&MainData.manual_display_configure,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
//			case  DATALAYER_OPERATION_manual_display_configure1: 	
//				addr = ((uint8_t *)&MainData.manual_display_configure.manual_display_configure_data1 - (uint8_t *)&MainData.MainData_EE_start); 
//				num = sizeof(MainData.manual_display_configure.manual_display_configure_data1);
//				memcpy(buf,&MainData.manual_display_configure.manual_display_configure_data1,num);
//				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
//				break;
//			
//			case  DATALAYER_OPERATION_manual_display_configure2: 	
//				addr = ((uint8_t *)&MainData.manual_display_configure.manual_display_configure_data2 - (uint8_t *)&MainData.MainData_EE_start); 
//				num = sizeof(MainData.manual_display_configure.manual_display_configure_data2);
//				memcpy(buf,&MainData.manual_display_configure.manual_display_configure_data2,num);
//				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
//				break;
//			
//			case  DATALAYER_OPERATION_manual_display_configure3: 	
//				addr = ((uint8_t *)&MainData.manual_display_configure.manual_display_configure_data3 - (uint8_t *)&MainData.MainData_EE_start); 
//				num = sizeof(MainData.manual_display_configure.manual_display_configure_data3);
//				memcpy(buf,&MainData.manual_display_configure.manual_display_configure_data3,num);
//				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
//				break;
		
			case  DATALAYER_OPERATION_productmode_configure: 	//生产模式
				addr = ((uint8_t *)&MainData.production_mode - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.production_mode);
				memcpy(buf,&MainData.production_mode,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			case  DATALAYER_OPERATION_power_up_para_init_flag: 	
				addr = ((uint8_t *)&MainData.power_up_para_init_flag - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.power_up_para_init_flag);
				memcpy(buf,&MainData.power_up_para_init_flag,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			case  DATALAYER_OPERATION_billing_month: 	//billing上一次生成的月份
				addr = ((uint8_t *)&MainData.billing_month - (uint8_t *)&MainData.MainData_EE_start); 
				num = sizeof(MainData.billing_month);
				memcpy(buf,&MainData.billing_month,num);
				DataLayer_storage_write(addr+EEPROM_START_ADDR,buf,num);
				break;
			
			// 继电器状态
			case DATALAYER_OPERATION_RELAY_STATE:
				addr = ((uint8_t *)&MainData.relay_state - (uint8_t *)&MainData.MainData_EE_start);
				num = sizeof(MainData.relay_state);
				memcpy(buf, &MainData.relay_state, num);
				DataLayer_storage_write(addr + EEPROM_START_ADDR, buf, num);
				break;	
			
			// 余量存储
			case DATALAYER_OPERATION_BALANCE:
				addr = ((uint8_t *)&MainData.balance - (uint8_t *)&MainData.MainData_EE_start);
				num = sizeof(MainData.balance);
				memcpy(buf, &MainData.balance, num);
				DataLayer_storage_write(addr + EEPROM_START_ADDR, buf, num);
				break;
			
			
						// D相电流错误比例
			case DATALAYER_OPERATION_CURRENT_D_ERR:
				addr = CURRENT_ID_ERR_ADDR;
				num  = CURRENT_ID_ERR_SIZE; 

				memcpy( buf , (uint8_t *)&MainData.em_value.D_Phase_parameter.Id_err,num);
				DataLayer_storage_write(addr + EEPROM_START_ADDR, buf, num);
				
			
				break;
			
			// 电压校准系数
			case DATALAYER_OPERATION_VOLTAGE_COEF:
				addr = VOLTAGE_COEF_ADDR;
				num  = VOLTAGE_COEF_SIZE; 
				memcpy( buf , (uint8_t *)&em_config.voltage_coefficient, num);
				DataLayer_storage_write(addr + EEPROM_START_ADDR, buf, num);
				break;
			
			// 电流校准系数
			case DATALAYER_OPERATION_CURRENT_COEF:
				addr = CURRENT_COEF_ADDR;
				num  = CURRENT_COEF_SIZE; 
				memcpy( buf , (uint8_t *)&em_config.current_coefficient, num);
				DataLayer_storage_write(addr + EEPROM_START_ADDR, buf, num);
				break;
			
			// 功率校准系数
			case DATALAYER_OPERATION_POWER_COEF:
				addr = POWER_COEF_ADDR;
				num  = POWER_COEF_SIZE; 
				memcpy( buf , (uint8_t *)&em_config.power_coefficient, num);
				DataLayer_storage_write(addr + EEPROM_START_ADDR, buf, num);
				break;
			
			//计量数据存储的index 写入
			case DATALAYER_OPERATION_EM_SAVEAREA_INDEX:
				addr = ((uint8_t *)&MainData.em_saveArea_index - (uint8_t *)&MainData.MainData_EE_start);
				num = sizeof(MainData.em_saveArea_index);
				memcpy(buf, &MainData.em_saveArea_index, num);
				DataLayer_storage_write(addr + EEPROM_START_ADDR, buf, num);
			break;	


			default:
				break;
		}
		break;
	default:
			ret = 1;
		break;
	}
	return ret;;
}
//======================
uint8_t DataLayer_check_CheckCode(uint8_t *buf,uint32_t num)
{
		if (EEPROM_KEYWORD != (buf[num - 1]))
		{
				return 1;
		}
		
		uint8_t ADD8_temp;
		
		ADD8_temp = 0;
		
		for(uint32_t i=0;i<num-2;i++)
		{
				ADD8_temp += buf[i];
		}
		
		if(ADD8_temp!=buf[num - 2])
		{
				return 1;
		}
		
		return 0;
}


uint8_t DataLayer_add_CheckCode(uint8_t *buf,uint32_t num)
{	
		uint8_t ADD8_temp;
	
		ADD8_temp = 0;
		
		for(uint32_t i=0;i<num-2;i++)
		{
				ADD8_temp += buf[i];
		}
		
		buf[num-2] = ADD8_temp;
		buf[num-1] = EEPROM_KEYWORD;
		
		return 0;
}


#include <stdint.h>
#include <stddef.h>

// 简化的CRC32实现（IEEE 802.3标准）
uint32_t do_CRC(const uint8_t *new_data, size_t lenda) {
    if (new_data == NULL || lenda == 0) {
        return 0;
    }
    
    uint32_t crc = 0xFFFFFFFF;  // 初始值
    
    for (size_t i = 0; i < lenda; i++) {
        crc ^= (uint32_t)new_data[i];  // XOR当前字节
        
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 0x00000001) {
                crc = (crc >> 1) ^ 0xEDB88320;  // 多项式反转表示
            } else {
                crc = crc >> 1;
            }
        }
    }
    
    return crc ^ 0xFFFFFFFF;  // 最终异或
}

//uint8_t	DataLayer_top_write(DataLayer_operation_t operation,uint8_t * in_buf,uint32_t len);








