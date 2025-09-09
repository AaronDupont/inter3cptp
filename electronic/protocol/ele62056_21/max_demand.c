#include "main.h"

/**
 * @file    max_demand.c
 * @author  XiaYe.
 * @version V1.0.0
 * @date    2024-10-29
 * @brief   62056-21协议 最大需量部分的代码 .
 ******************************************************************************/

MAXIMUM_POWER_ALL_AND_4RATE_T	for_active_max_demand_data;

/*-------------------------------------------------------
函数名：void maximum_demand_value_get(MAXIMUM_POWER_ALL_AND_4RATE_T * eeprom_data, uint8_t * protocol_data )
描  述：功率最大需量数据组包
输  入：max_demand_power_stru_data:	eeprom读取的数据
				protocol_data: 拼接的协议数据
				demand_type: 需量类型
-------------------------------------------------------*/
void maximum_demand_value_get(MAXIMUM_POWER_ALL_AND_4RATE_T * eeprom_data, uint8_t * protocol_data,
                              MAX_DEMAND_TYPE  demand_type)
{
    int i ;	// 循环遍历变量
    uint8_t power_str[10];	// 电能小数字符串
    float handler_data; // 要处理的功率数据

    switch (demand_type) {
    case MAX_DEMAND_TYPE_ALL:
        handler_data = eeprom_data->total_power.MD;
        break;

    case MAX_DEMAND_TYPE_RATE1:
        handler_data = eeprom_data->total_power_r1.MD;
        break;

    case MAX_DEMAND_TYPE_RATE2:
        handler_data = eeprom_data->total_power_r2.MD;
        break;

    case MAX_DEMAND_TYPE_RATE3:
        handler_data = eeprom_data->total_power_r3.MD;
        break;

    case MAX_DEMAND_TYPE_RATE4:
        handler_data = eeprom_data->total_power_r4.MD;
        break;
    }

    sprintf((char *)power_str, "%.3f", handler_data / 1000);	// 数值是 w , 变成 kw
    int float_num_len = strlen((char *)power_str);	// 小数点字符串的长度

    for (i = 0; i < float_num_len ; i++) {	// 实际的需量数据
        protocol_data[i + 9 - float_num_len ] = power_str[i];
    }
}

/*-------------------------------------------------------
函数名：void maximum_demand_time_get(MAXIMUM_POWER_ALL_AND_4RATE_T * eeprom_data, uint8_t * protocol_data )
描  述：功率最大需量时间组包
输  入：max_demand_power_stru_data:	eeprom读取的数据
				protocol_data: 拼接的协议数据
				demand_type: 需量类型
-------------------------------------------------------*/
void maximum_demand_time_get(MAXIMUM_POWER_ALL_AND_4RATE_T * eeprom_data, uint8_t * protocol_data,
                             MAX_DEMAND_TYPE  demand_type)
{
    max_demand_md_t max_demand_data; //

    switch (demand_type) {
    case MAX_DEMAND_TYPE_ALL:
        max_demand_data = eeprom_data->total_power;
        break;

    case MAX_DEMAND_TYPE_RATE1:
        max_demand_data = eeprom_data->total_power_r1;
        break;

    case MAX_DEMAND_TYPE_RATE2:
        max_demand_data = eeprom_data->total_power_r2;
        break;

    case MAX_DEMAND_TYPE_RATE3:
        max_demand_data = eeprom_data->total_power_r3;
        break;

    case MAX_DEMAND_TYPE_RATE4:
        max_demand_data = eeprom_data->total_power_r4;
        break;
    }

    int i,j ;	// 循环遍历变量
    uint8_t yymmdd_str[7] = {0};
    sprintf((char *)yymmdd_str, "%02d%02d%02d"
            , ByteBCD2HEX(max_demand_data.year)
            , ByteBCD2HEX(max_demand_data.month)
            , ByteBCD2HEX(max_demand_data.day));
		  
    uint8_t hhmmss_str[7] = {0};
    sprintf((char *)hhmmss_str, "%02d%02d%02d"
            , ByteBCD2HEX(max_demand_data.hour)
            , ByteBCD2HEX(max_demand_data.minute)
            , ByteBCD2HEX(max_demand_data.second));

    for (i = 2,j=0; i < 8 ; i++,j++) {
        protocol_data[i] = yymmdd_str[j];
			
    }
		

    for (i = 10,j=0; i < 16 ; i++,j++) {
        protocol_data[i] = hhmmss_str[j];
    }
//		uint8_t A[3] = {0x11,0x33};
//					  uart0_SendBuf(A,2);
//						uart0_SendBuf(protocol_data,24);
//		        //uart0_SendBuf(hhmmss_str,6);
		        
//						uint8_t B[3] = {0x11,0x22};
//					  uart0_SendBuf(B,2);
}



/*-------------------------------------------------------
函数名：max_demand_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op ,MAX_DEMAND_TYPE demand_type_op  )
描  述： x向x功功功率 demand_type_op  最大需量读取
输  入：e2_read_op : eeprom 中读取数据的类型
			  demand_type_op : all 或者 某费率

-------------------------------------------------------*/
void max_demand_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op, MAX_DEMAND_TYPE demand_type_op)
{
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    // 读取 反向无功功率 all 以及 4 rate 的最大需量
    DataLayer_operation_use_param(MAINDATA_READ, e2_read_op, &maximum_demand_power_data);
    uint8_t Max_data[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};	// 数据
    uint8_t Max_data_date[24] = {	0xB2, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                    0x30, 0xB4, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                    0x30, 0x30, 0x30, 0xB1, 0xB2, 0x30, 0x30, 0x30
                                };	// 时间

    switch (Dec_Obs_End[0]) {
    case 02:
        // 需量数据包拼接
        maximum_demand_value_get(&maximum_demand_power_data, Max_data, demand_type_op);
        outputVariableData(Max_data, 12); // 数据
        break;

    case 05:   //B2 30 30 30 30 30 30 30 30 B4 30 30 30 30 30 30 30 30 30 B1 B2 30 30 30 
        maximum_demand_time_get(&maximum_demand_power_data, Max_data_date, 	demand_type_op);

        outputVariableData(Max_data_date, 24);	// 日期
        break;
    }
}


/*-------------------------------------------------------
函数名：void max_demand_for_act_power(void)
描  述：正向有功功率最大需量读取
-------------------------------------------------------*/
void max_demand_for_act_power(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_ACTIVE_POWER, MAX_DEMAND_TYPE_ALL);
}


/*-------------------------------------------------------
函数名：void max_demand_for_act_power_rate1(void)
描  述：正向有功功率 rate1 最大需量读取
-------------------------------------------------------*/
void max_demand_for_act_power_rate1(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void max_demand_for_act_power_rate2(void)
描  述：正向有功功率 rate2 最大需量读取
-------------------------------------------------------*/
void max_demand_for_act_power_rate2(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void max_demand_for_act_power_rate3(void)
描  述：正向有功功率 rate3 最大需量读取
-------------------------------------------------------*/
void max_demand_for_act_power_rate3(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void max_demand_for_act_power_rate4(void)
描  述：正向有功功率 rate4 最大需量读取
-------------------------------------------------------*/
void max_demand_for_act_power_rate4(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*-------------------------------------------------------
函数名：void max_demand_reverse_act_power(void)
描  述：反向有功功率 all 最大需量读取
-------------------------------------------------------*/
void max_demand_reve_act_power(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_ACTIVE_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void max_demand_reve_act_power_rate1(void)
描  述：反向有功功率 rate1 最大需量读取
-------------------------------------------------------*/
void max_demand_reve_act_power_rate1(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void max_demand_reve_act_power_rate2(void)
描  述：反向有功功率 rate2 最大需量读取
-------------------------------------------------------*/
void max_demand_reve_act_power_rate2(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void max_demand_reve_act_power_rate3(void)
描  述：反向有功功率 rate3 最大需量读取
-------------------------------------------------------*/
void max_demand_reve_act_power_rate3(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void max_demand_reve_act_power_rate4(void)
描  述：反向有功功率 rate4 最大需量读取
-------------------------------------------------------*/
void max_demand_reve_act_power_rate4(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*-------------------------------------------------------
函数名：void max_demand_for_react_power(void)
描  述：正向无功功率 all 最大需量读取
-------------------------------------------------------*/
void max_demand_for_react_power(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_REACTIVE_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void max_demand_for_react_power_rate1(void)
描  述：正向无功功率 rate1 最大需量读取
-------------------------------------------------------*/
void max_demand_for_react_power_rate1(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void max_demand_for_react_power_rate2(void)
描  述：正向无功功率 rate2 最大需量读取
-------------------------------------------------------*/
void max_demand_for_react_power_rate2(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void max_demand_for_react_power_rate3(void)
描  述：正向无功功率 rate3 最大需量读取
-------------------------------------------------------*/
void max_demand_for_react_power_rate3(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void max_demand_for_react_power_rate4(void)
描  述：正向无功功率 rate4 最大需量读取
-------------------------------------------------------*/
void max_demand_for_react_power_rate4(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*-------------------------------------------------------
函数名：void max_demand_reve_react_power(void)
描  述：反向无功功率 all 最大需量读取
-------------------------------------------------------*/
void max_demand_reve_react_power(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_REACTIVE_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void max_demand_reve_react_power_rate1(void)
描  述：反向无功功率 rate1 最大需量读取
-------------------------------------------------------*/
void max_demand_reve_react_power_rate1(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void max_demand_reve_react_power_rate2(void)
描  述：反向无功功率 rate2 最大需量读取
-------------------------------------------------------*/
void max_demand_reve_react_power_rate2(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void max_demand_reve_react_power_rate3(void)
描  述：反向无功功率 rate3 最大需量读取
-------------------------------------------------------*/
void max_demand_reve_react_power_rate3(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void max_demand_reve_react_power_rate4(void)
描  述：反向无功功率 rate4 最大需量读取
-------------------------------------------------------*/
void max_demand_reve_react_power_rate4(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE4);
}

/*-------------------------------------------------------
函数名：pre_nth_max_demand_protocol_handle(EEPROM_PROTOCOL_DATA_T  e2_read_op ,MAX_DEMAND_TYPE demand_type_op  )
描  述：前 第 x 个月 x向x功功功率 demand_type_op  最大需量读取
输  入：e2_read_op : eeprom 中读取数据的类型
			  demand_type_op : all 或者 某费率
-------------------------------------------------------*/
void pre_nth_max_demand_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op, MAX_DEMAND_TYPE demand_type_op)
{
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// 读取结构体
    // 读取 反向无功功率 all 以及 4 rate 的最大需量
    DataLayer_operation_use_param(MAINDATA_READ, e2_read_op, &maximum_demand_power_data);
    uint8_t Max_data[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};	// 数据
    uint8_t Max_data_date[24] = {	0xB2, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                    0x30, 0xB4, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                    0x30, 0x30, 0x30, 0xB1, 0xB2, 0x30, 0x30, 0x30
                                };	// 时间

    switch (Dec_Obs_End[0]) {
    case 02:
        maximum_demand_value_get(&maximum_demand_power_data, Max_data, demand_type_op);
        outputVariableData(Max_data, 12);
        break;

    case 03:
        maximum_demand_value_get(&maximum_demand_power_data, Max_data, demand_type_op);
        outputVariableData(Max_data, 12);
        break;

    case 05:
        maximum_demand_time_get(&maximum_demand_power_data, Max_data_date, demand_type_op);
        outputVariableData(Max_data_date, 24);
        break;
    }
}

/*******************************   pre 1 ********************************/

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_for_act_power(void)
描  述：前1个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_for_act_power(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_for_act_power_rate1(void)
描  述：前1个月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_for_act_power_rate1(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_for_act_power_rate2(void)
描  述：前1个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_for_act_power_rate2(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_for_act_power_rate3(void)
描  述：前1个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_for_act_power_rate3(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_for_act_power_rate4(void)
描  述：前1个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_for_act_power_rate4(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_1st_max_demand_reve_act_power(void)
描  述：前1个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_reve_act_power(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_reve_act_power_rate1(void)
描  述：前1个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_reve_act_power_rate1(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_reve_act_power_rate2(void)
描  述：前1个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_reve_act_power_rate2(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_reve_act_power_rate3(void)
描  述：前1个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_reve_act_power_rate3(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_reve_act_power_rate4(void)
描  述：前1个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_reve_act_power_rate4(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_1st_max_demand_for_react_power(void)
描  述：前1个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_for_react_power(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_for_react_power_rate1(void)
描  述：前1个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_for_react_power_rate1(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_for_react_power_rate2(void)
描  述：前1个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_for_react_power_rate2(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_for_react_power_rate3(void)
描  述：前1个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_for_react_power_rate3(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_for_react_power_rate4(void)
描  述：前1个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_for_react_power_rate4(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_1st_max_demand_reve_react_power(void)
描  述：前1个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_reve_react_power(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_reve_react_power_rate1(void)
描  述：前1个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_reve_react_power_rate1(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_reve_react_power_rate2(void)
描  述：前1个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_reve_react_power_rate2(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_reve_react_power_rate3(void)
描  述：前1个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_reve_react_power_rate3(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_1st_max_demand_reve_react_power_rate4(void)
描  述：前1个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_1st_max_demand_reve_react_power_rate4(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 2 ********************************/
/*-------------------------------------------------------
函数名：void pre_2st_max_demand_for_act_power(void)
描  述：前 第 2个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_for_act_power(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_for_act_power_rate1(void)
描  述：前 第2个月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_for_act_power_rate1(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_for_act_power_rate2(void)
描  述：前2个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_for_act_power_rate2(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_for_act_power_rate3(void)
描  述：前2个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_for_act_power_rate3(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_for_act_power_rate4(void)
描  述：前2个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_for_act_power_rate4(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_2st_max_demand_reve_act_power(void)
描  述：前2个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_reve_act_power(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_reve_act_power_rate1(void)
描  述：前2个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_reve_act_power_rate1(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_reve_act_power_rate2(void)
描  述：前2个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_reve_act_power_rate2(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_reve_act_power_rate3(void)
描  述：前2个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_reve_act_power_rate3(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_reve_act_power_rate4(void)
描  述：前2个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_reve_act_power_rate4(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_2st_max_demand_for_react_power(void)
描  述：前2个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_for_react_power(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_for_react_power_rate1(void)
描  述：前2个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_for_react_power_rate1(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_for_react_power_rate2(void)
描  述：前2个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_for_react_power_rate2(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_for_react_power_rate3(void)
描  述：前2个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_for_react_power_rate3(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_for_react_power_rate4(void)
描  述：前2个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_for_react_power_rate4(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_2st_max_demand_reve_react_power(void)
描  述：前2个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_reve_react_power(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_reve_react_power_rate1(void)
描  述：前2个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_reve_react_power_rate1(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_reve_react_power_rate2(void)
描  述：前2个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_reve_react_power_rate2(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_reve_react_power_rate3(void)
描  述：前2个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_reve_react_power_rate3(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_2st_max_demand_reve_react_power_rate4(void)
描  述：前2个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_2st_max_demand_reve_react_power_rate4(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}

/*******************************   pre 3 ********************************/
/*-------------------------------------------------------
函数名：void pre_3st_max_demand_for_act_power(void)
描  述：前 第 3个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_for_act_power(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_for_act_power_rate1(void)
描  述：前 第3月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_for_act_power_rate1(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_for_act_power_rate2(void)
描  述：前3个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_for_act_power_rate2(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_for_act_power_rate3(void)
描  述：前3个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_for_act_power_rate3(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_for_act_power_rate4(void)
描  述：前3个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_for_act_power_rate4(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_3st_max_demand_reve_act_power(void)
描  述：前3个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_reve_act_power(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_reve_act_power_rate1(void)
描  述：前3个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_reve_act_power_rate1(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_reve_act_power_rate2(void)
描  述：前3个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_reve_act_power_rate2(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_reve_act_power_rate3(void)
描  述：前3个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_reve_act_power_rate3(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_reve_act_power_rate4(void)
描  述：前3个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_reve_act_power_rate4(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_3st_max_demand_for_react_power(void)
描  述：前3个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_for_react_power(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_for_react_power_rate1(void)
描  述：前3个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_for_react_power_rate1(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_for_react_power_rate2(void)
描  述：前3个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_for_react_power_rate2(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_for_react_power_rate3(void)
描  述：前3个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_for_react_power_rate3(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_for_react_power_rate4(void)
描  述：前3个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_for_react_power_rate4(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_3st_max_demand_reve_react_power(void)
描  述：前3个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_reve_react_power(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_reve_react_power_rate1(void)
描  述：前3个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_reve_react_power_rate1(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_reve_react_power_rate2(void)
描  述：前3个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_reve_react_power_rate2(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_reve_react_power_rate3(void)
描  述：前3个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_reve_react_power_rate3(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_3st_max_demand_reve_react_power_rate4(void)
描  述：前3个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_3st_max_demand_reve_react_power_rate4(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}

/*******************************   pre 4 ********************************/

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_for_act_power(void)
描  述：前 第4个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_for_act_power(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_for_act_power_rate1(void)
描  述：前 第4个月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_for_act_power_rate1(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_for_act_power_rate2(void)
描  述：前4个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_for_act_power_rate2(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_for_act_power_rate3(void)
描  述：前4个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_for_act_power_rate3(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_for_act_power_rate4(void)
描  述：前4个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_for_act_power_rate4(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_4st_max_demand_reve_act_power(void)
描  述：前第4个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_reve_act_power(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_reve_act_power_rate1(void)
描  述：前4个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_reve_act_power_rate1(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_reve_act_power_rate2(void)
描  述：前4个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_reve_act_power_rate2(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_reve_act_power_rate3(void)
描  述：前4个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_reve_act_power_rate3(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_reve_act_power_rate4(void)
描  述：前4个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_reve_act_power_rate4(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_4st_max_demand_for_react_power(void)
描  述：前4个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_for_react_power(void)    			//previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_for_react_power_rate1(void)
描  述：前4个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_for_react_power_rate1(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_for_react_power_rate2(void)
描  述：前4个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_for_react_power_rate2(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_for_react_power_rate3(void)
描  述：前4个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_for_react_power_rate3(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_for_react_power_rate4(void)
描  述：前4个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_for_react_power_rate4(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_4st_max_demand_reve_react_power(void)
描  述：前4个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_reve_react_power(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_reve_react_power_rate1(void)
描  述：前4个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_reve_react_power_rate1(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_reve_react_power_rate2(void)
描  述：前4个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_reve_react_power_rate2(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_reve_react_power_rate3(void)
描  述：前4个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_reve_react_power_rate3(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_4st_max_demand_reve_react_power_rate4(void)
描  述：前4个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_4st_max_demand_reve_react_power_rate4(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*******************************   pre 5  ********************************/

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_for_act_power(void)
描  述：前 第5个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_for_act_power(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_for_act_power_rate1(void)
描  述：前 第5个月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_for_act_power_rate1(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_for_act_power_rate2(void)
描  述：前5个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_for_act_power_rate2(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_for_act_power_rate3(void)
描  述：前5个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_for_act_power_rate3(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_for_act_power_rate4(void)
描  述：前5个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_for_act_power_rate4(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_5st_max_demand_reve_act_power(void)
描  述：前第5个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_reve_act_power(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_reve_act_power_rate1(void)
描  述：前5个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_reve_act_power_rate1(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_reve_act_power_rate2(void)
描  述：前5个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_reve_act_power_rate2(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_reve_act_power_rate3(void)
描  述：前5个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_reve_act_power_rate3(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_reve_act_power_rate4(void)
描  述：前5个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_reve_act_power_rate4(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_5st_max_demand_for_react_power(void)
描  述：前5个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_for_react_power(void)    			//previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_for_react_power_rate1(void)
描  述：前5个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_for_react_power_rate1(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_for_react_power_rate2(void)
描  述：前5个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_for_react_power_rate2(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_for_react_power_rate3(void)
描  述：前5个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_for_react_power_rate3(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_for_react_power_rate4(void)
描  述：前5个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_for_react_power_rate4(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_5st_max_demand_reve_react_power(void)
描  述：前5个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_reve_react_power(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_reve_react_power_rate1(void)
描  述：前5个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_reve_react_power_rate1(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_reve_react_power_rate2(void)
描  述：前5个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_reve_react_power_rate2(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_reve_react_power_rate3(void)
描  述：前5个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_reve_react_power_rate3(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_5st_max_demand_reve_react_power_rate4(void)
描  述：前5个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_5st_max_demand_reve_react_power_rate4(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 6  ********************************/

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_for_act_power(void)
描  述：前 第6个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_for_act_power(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_for_act_power_rate1(void)
描  述：前 第6个月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_for_act_power_rate1(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_for_act_power_rate2(void)
描  述：前6个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_for_act_power_rate2(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_for_act_power_rate3(void)
描  述：前6个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_for_act_power_rate3(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_for_act_power_rate4(void)
描  述：前6个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_for_act_power_rate4(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_6st_max_demand_reve_act_power(void)
描  述：前第6个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_reve_act_power(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_reve_act_power_rate1(void)
描  述：前6个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_reve_act_power_rate1(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_reve_act_power_rate2(void)
描  述：前6个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_reve_act_power_rate2(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_reve_act_power_rate3(void)
描  述：前6个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_reve_act_power_rate3(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_reve_act_power_rate4(void)
描  述：前6个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_reve_act_power_rate4(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_6st_max_demand_for_react_power(void)
描  述：前6个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_for_react_power(void)    			//previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_for_react_power_rate1(void)
描  述：前6个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_for_react_power_rate1(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_for_react_power_rate2(void)
描  述：前6个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_for_react_power_rate2(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_for_react_power_rate3(void)
描  述：前6个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_for_react_power_rate3(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_for_react_power_rate4(void)
描  述：前6个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_for_react_power_rate4(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_6st_max_demand_reve_react_power(void)
描  述：前6个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_reve_react_power(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_reve_react_power_rate1(void)
描  述：前6个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_reve_react_power_rate1(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_reve_react_power_rate2(void)
描  述：前6个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_reve_react_power_rate2(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_reve_react_power_rate3(void)
描  述：前6个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_reve_react_power_rate3(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_6st_max_demand_reve_react_power_rate4(void)
描  述：前6个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_6st_max_demand_reve_react_power_rate4(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 7  ********************************/

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_for_act_power(void)
描  述：前 第7个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_for_act_power(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_for_act_power_rate1(void)
描  述：前 第7个月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_for_act_power_rate1(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_for_act_power_rate2(void)
描  述：前7个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_for_act_power_rate2(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_for_act_power_rate3(void)
描  述：前7个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_for_act_power_rate3(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_for_act_power_rate4(void)
描  述：前7个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_for_act_power_rate4(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_7st_max_demand_reve_act_power(void)
描  述：前第7个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_reve_act_power(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_reve_act_power_rate1(void)
描  述：前7个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_reve_act_power_rate1(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_reve_act_power_rate2(void)
描  述：前7个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_reve_act_power_rate2(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_reve_act_power_rate3(void)
描  述：前7个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_reve_act_power_rate3(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_reve_act_power_rate4(void)
描  述：前7个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_reve_act_power_rate4(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_7st_max_demand_for_react_power(void)
描  述：前7个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_for_react_power(void)    			//previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_for_react_power_rate1(void)
描  述：前7个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_for_react_power_rate1(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_for_react_power_rate2(void)
描  述：前7个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_for_react_power_rate2(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_for_react_power_rate3(void)
描  述：前7个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_for_react_power_rate3(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_for_react_power_rate4(void)
描  述：前7个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_for_react_power_rate4(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_7st_max_demand_reve_react_power(void)
描  述：前7个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_reve_react_power(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_reve_react_power_rate1(void)
描  述：前7个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_reve_react_power_rate1(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_reve_react_power_rate2(void)
描  述：前7个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_reve_react_power_rate2(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_reve_react_power_rate3(void)
描  述：前7个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_reve_react_power_rate3(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_7st_max_demand_reve_react_power_rate4(void)
描  述：前7个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_7st_max_demand_reve_react_power_rate4(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 8  ********************************/

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_for_act_power(void)
描  述：前 第8个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_for_act_power(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_for_act_power_rate1(void)
描  述：前 第8个月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_for_act_power_rate1(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_for_act_power_rate2(void)
描  述：前8个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_for_act_power_rate2(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_for_act_power_rate3(void)
描  述：前8个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_for_act_power_rate3(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_for_act_power_rate4(void)
描  述：前8个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_for_act_power_rate4(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_8st_max_demand_reve_act_power(void)
描  述：前第8个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_reve_act_power(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_reve_act_power_rate1(void)
描  述：前8个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_reve_act_power_rate1(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_reve_act_power_rate2(void)
描  述：前8个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_reve_act_power_rate2(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_reve_act_power_rate3(void)
描  述：前8个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_reve_act_power_rate3(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_reve_act_power_rate4(void)
描  述：前8个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_reve_act_power_rate4(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_8st_max_demand_for_react_power(void)
描  述：前8个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_for_react_power(void)    			//previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_for_react_power_rate1(void)
描  述：前8个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_for_react_power_rate1(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_for_react_power_rate2(void)
描  述：前8个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_for_react_power_rate2(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_for_react_power_rate3(void)
描  述：前8个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_for_react_power_rate3(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_for_react_power_rate4(void)
描  述：前8个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_for_react_power_rate4(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_8st_max_demand_reve_react_power(void)
描  述：前8个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_reve_react_power(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_reve_react_power_rate1(void)
描  述：前8个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_reve_react_power_rate1(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_reve_react_power_rate2(void)
描  述：前8个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_reve_react_power_rate2(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_reve_react_power_rate3(void)
描  述：前8个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_reve_react_power_rate3(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_8st_max_demand_reve_react_power_rate4(void)
描  述：前8个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_8st_max_demand_reve_react_power_rate4(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*******************************   pre 9  ********************************/

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_for_act_power(void)
描  述：前9个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_for_act_power(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_for_act_power_rate1(void)
描  述：前9个月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_for_act_power_rate1(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_for_act_power_rate2(void)
描  述：前9个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_for_act_power_rate2(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_for_act_power_rate3(void)
描  述：前9个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_for_act_power_rate3(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_for_act_power_rate4(void)
描  述：前9个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_for_act_power_rate4(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_9st_max_demand_reve_act_power(void)
描  述：前第9个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_reve_act_power(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_reve_act_power_rate1(void)
描  述：前9个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_reve_act_power_rate1(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_reve_act_power_rate2(void)
描  述：前9个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_reve_act_power_rate2(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_reve_act_power_rate3(void)
描  述：前9个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_reve_act_power_rate3(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_reve_act_power_rate4(void)
描  述：前9个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_reve_act_power_rate4(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_9st_max_demand_for_react_power(void)
描  述：前9个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_for_react_power(void)    			//previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_for_react_power_rate1(void)
描  述：前9个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_for_react_power_rate1(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_for_react_power_rate2(void)
描  述：前9个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_for_react_power_rate2(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_for_react_power_rate3(void)
描  述：前9个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_for_react_power_rate3(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_for_react_power_rate4(void)
描  述：前9个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_for_react_power_rate4(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_9st_max_demand_reve_react_power(void)
描  述：前9个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_reve_react_power(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_reve_react_power_rate1(void)
描  述：前9个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_reve_react_power_rate1(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_reve_react_power_rate2(void)
描  述：前9个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_reve_react_power_rate2(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_reve_react_power_rate3(void)
描  述：前9个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_reve_react_power_rate3(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_9st_max_demand_reve_react_power_rate4(void)
描  述：前9个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_9st_max_demand_reve_react_power_rate4(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*******************************   pre 10  ********************************/

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_for_act_power(void)
描  述：前10个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_for_act_power(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_for_act_power_rate1(void)
描  述：前10个月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_for_act_power_rate1(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_for_act_power_rate2(void)
描  述：前10个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_for_act_power_rate2(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_for_act_power_rate3(void)
描  述：前10个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_for_act_power_rate3(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_for_act_power_rate4(void)
描  述：前10个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_for_act_power_rate4(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_10st_max_demand_reve_act_power(void)
描  述：前第10个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_reve_act_power(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_reve_act_power_rate1(void)
描  述：前10个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_reve_act_power_rate1(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_reve_act_power_rate2(void)
描  述：前10个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_reve_act_power_rate2(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_reve_act_power_rate3(void)
描  述：前10个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_reve_act_power_rate3(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_reve_act_power_rate4(void)
描  述：前10个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_reve_act_power_rate4(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_10st_max_demand_for_react_power(void)
描  述：前10个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_for_react_power(void)    			//previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_for_react_power_rate1(void)
描  述：前10个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_for_react_power_rate1(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_for_react_power_rate2(void)
描  述：前10个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_for_react_power_rate2(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_for_react_power_rate3(void)
描  述：前10个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_for_react_power_rate3(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_for_react_power_rate4(void)
描  述：前10个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_for_react_power_rate4(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_10st_max_demand_reve_react_power(void)
描  述：前10个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_reve_react_power(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_reve_react_power_rate1(void)
描  述：前10个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_reve_react_power_rate1(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_reve_react_power_rate2(void)
描  述：前10个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_reve_react_power_rate2(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_reve_react_power_rate3(void)
描  述：前10个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_reve_react_power_rate3(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_10st_max_demand_reve_react_power_rate4(void)
描  述：前10个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_10st_max_demand_reve_react_power_rate4(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 11  ********************************/

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_for_act_power(void)
描  述：前11个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_for_act_power(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_for_act_power_rate1(void)
描  述：前11个月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_for_act_power_rate1(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_for_act_power_rate2(void)
描  述：前11个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_for_act_power_rate2(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_for_act_power_rate3(void)
描  述：前11个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_for_act_power_rate3(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_for_act_power_rate4(void)
描  述：前11个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_for_act_power_rate4(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
函数名：void pre_11st_max_demand_reve_act_power(void)
描  述：前第11个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_reve_act_power(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_reve_act_power_rate1(void)
描  述：前11个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_reve_act_power_rate1(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_reve_act_power_rate2(void)
描  述：前11个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_reve_act_power_rate2(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_reve_act_power_rate3(void)
描  述：前11个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_reve_act_power_rate3(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_reve_act_power_rate4(void)
描  述：前11个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_reve_act_power_rate4(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_11st_max_demand_for_react_power(void)
描  述：前11个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_for_react_power(void)    			//previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_for_react_power_rate1(void)
描  述：前11个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_for_react_power_rate1(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_for_react_power_rate2(void)
描  述：前11个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_for_react_power_rate2(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_for_react_power_rate3(void)
描  述：前11个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_for_react_power_rate3(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_for_react_power_rate4(void)
描  述：前11个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_for_react_power_rate4(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_11st_max_demand_reve_react_power(void)
描  述：前11个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_reve_react_power(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_reve_react_power_rate1(void)
描  述：前11个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_reve_react_power_rate1(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_reve_react_power_rate2(void)
描  述：前11个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_reve_react_power_rate2(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_reve_react_power_rate3(void)
描  述：前11个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_reve_react_power_rate3(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_11st_max_demand_reve_react_power_rate4(void)
描  述：前11个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_11st_max_demand_reve_react_power_rate4(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 12  ********************************/

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_for_act_power(void)
描  述：前12个月 正向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_for_act_power(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_for_act_power_rate1(void)
描  述：前12个月 正向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_for_act_power_rate1(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_for_act_power_rate2(void)
描  述：前12个月 正向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_for_act_power_rate2(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_for_act_power_rate3(void)
描  述：前12个月 正向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_for_act_power_rate3(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_for_act_power_rate4(void)
描  述：前12个月 正向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_for_act_power_rate4(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}





/*-------------------------------------------------------
函数名：void pre_12st_max_demand_reve_act_power(void)
描  述：前第12个月 反向有功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_reve_act_power(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_reve_act_power_rate1(void)
描  述：前12个月 反向有功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_reve_act_power_rate1(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_reve_act_power_rate2(void)
描  述：前12个月 反向有功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_reve_act_power_rate2(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_reve_act_power_rate3(void)
描  述：前12个月 反向有功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_reve_act_power_rate3(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_reve_act_power_rate4(void)
描  述：前12个月 反向有功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_reve_act_power_rate4(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_12st_max_demand_for_react_power(void)
描  述：前12个月 正向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_for_react_power(void)    			//previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_for_react_power_rate1(void)
描  述：前12个月 正向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_for_react_power_rate1(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_for_react_power_rate2(void)
描  述：前12个月 正向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_for_react_power_rate2(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_for_react_power_rate3(void)
描  述：前12个月 正向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_for_react_power_rate3(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_for_react_power_rate4(void)
描  述：前12个月 正向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_for_react_power_rate4(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
函数名：void pre_12st_max_demand_reve_react_power(void)
描  述：前12个月 反向无功功功率 all 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_reve_react_power(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_reve_react_power_rate1(void)
描  述：前12个月 反向无功功功率 rate1 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_reve_react_power_rate1(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_reve_react_power_rate2(void)
描  述：前12个月 反向无功功功率 rate2 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_reve_react_power_rate2(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_reve_react_power_rate3(void)
描  述：前12个月 反向无功功功率 rate3 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_reve_react_power_rate3(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
函数名：void pre_12st_max_demand_reve_react_power_rate4(void)
描  述：前12个月 反向无功功功率 rate4 最大需量读取
-------------------------------------------------------*/
void pre_12st_max_demand_reve_react_power_rate4(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}






/**********************************************************************
**函数原型:	void max_demand_data_update(void)
**函数作用:	最大需量数据根据输入的参数进行更新
**入口参数:	forword_phase:	正向反向
						active_power : 有功功率
						reactive_power: 无功功率
**出口参数:	无
************************************************************************/
void max_demand_data_update(uint8_t forword_phase,  float_t  active_power, float_t reactive_power)
{
    static uint32_t last_month = 0; // 上个月
    uint8_t	period = 							0;
    uint8_t num_of_periods = 0;
    MAXIMUM_POWER_ALL_AND_4RATE_T  max_demand_active = {0};	// 有功需量数据结构体
    MAXIMUM_POWER_ALL_AND_4RATE_T  max_demand_reactive = {0};	// 无功需量数据结构体

    if (last_month == 0) 
	{	// 上个月时间设置
        last_month =  rTime.Month;
    }

    // 周期
    period = (MainData.demad_register.period_data[0] - 0x30) * 10 + (MainData.demad_register.period_data[1] - 0x30);

    if (period > 0) {
        if (uw_Delay_max_demand_update_1ms == 0) 								
		{ // 到了最大需量更新时间
            // 周期查询次数
            num_of_periods = (MainData.demad_register.number_of_period_data[0] - 0x30) * 10 +
                             (MainData.demad_register.number_of_period_data[1] - 0x30);
            uw_Delay_max_demand_update_1ms = 1000 * 60 * period / num_of_periods;	// 重置更新时间

            if (forword_phase) {	// 正向
                // 读取正向有功最大需量
                DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &max_demand_active);
                // 读取正向无功最大需量
                DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &max_demand_reactive);

                /***************   有功    ****************/
                // 发现更大的功率需量, 正向有功需量保存
                if (active_power > max_demand_active.total_power.MD) 
				{
                    max_demand_active.total_power.MD = active_power;
                    max_demand_active.total_power.year = rTime.Year;
                    max_demand_active.total_power.month = rTime.Month;
                    max_demand_active.total_power.day = rTime.Date;
                    max_demand_active.total_power.hour = rTime.Hours;
                    max_demand_active.total_power.minute = rTime.Minutes;
                    max_demand_active.total_power.second = rTime.Seconds;
                }

                max_demand_md_t *rate_act_md_ptr ;	// 对应费率所属需量指针

                // 不同费率判断
                switch (Tariff) {
                case 2:
                    rate_act_md_ptr = &max_demand_active.total_power_r2;
                    break;

                case 3:
                    rate_act_md_ptr = &max_demand_active.total_power_r3;
                    break;

                case 4:
                    rate_act_md_ptr = &max_demand_active.total_power_r4;
                    break;

                default:
                    rate_act_md_ptr = &max_demand_active.total_power_r1;
                    break;
                }

                // 发现更大的功率需量, 正向有功需量保存
                if (active_power > rate_act_md_ptr->MD) {
                    rate_act_md_ptr->MD = active_power;
                    rate_act_md_ptr->year = rTime.Year;
                    rate_act_md_ptr->month = rTime.Month;
                    rate_act_md_ptr->day = rTime.Date;
                    rate_act_md_ptr->hour = rTime.Hours;
                    rate_act_md_ptr->minute = rTime.Minutes;
                    rate_act_md_ptr->second = rTime.Seconds;
                }

                // 保存 正向有功最大需量
                DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_FORWORD_ACTIVE_POWER, &max_demand_active);

                /***************   无功    ****************/
                // 正向无功需量保存
                if (reactive_power > max_demand_reactive.total_power.MD) {
                    max_demand_reactive.total_power.MD  	= reactive_power;
                    max_demand_reactive.total_power.year  = rTime.Year;
                    max_demand_reactive.total_power.month = rTime.Month;
                    max_demand_reactive.total_power.day   = rTime.Date;
                    max_demand_reactive.total_power.hour  = rTime.Hours;
                    max_demand_reactive.total_power.minute = rTime.Minutes;
                    max_demand_reactive.total_power.second = rTime.Seconds;
                }

                max_demand_md_t *rate_react_md_ptr ;	// 对应费率所属需量指针

                // 不同费率判断
                switch (Tariff) {
                case 2:
                    rate_react_md_ptr = &max_demand_reactive.total_power_r2;
                    break;

                case 3:
                    rate_react_md_ptr = &max_demand_reactive.total_power_r3;
                    break;

                case 4:
                    rate_react_md_ptr = &max_demand_reactive.total_power_r4;
                    break;

                default:
                    rate_react_md_ptr = &max_demand_reactive.total_power_r1;
                    break;
                }

                // 发现更大的功率需量, 正向无功需量保存
                if (reactive_power > rate_react_md_ptr->MD) {
                    rate_react_md_ptr->MD = reactive_power;
                    rate_react_md_ptr->year = rTime.Year;
                    rate_react_md_ptr->month = rTime.Month;
                    rate_react_md_ptr->day = rTime.Date;
                    rate_react_md_ptr->hour = rTime.Hours;
                    rate_react_md_ptr->minute = rTime.Minutes;
                    rate_react_md_ptr->second = rTime.Seconds;
                }

                DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_FORWORD_REACTIVE_POWER, &max_demand_reactive);
            } else {	// 反向
                // 读取反向有功最大需量
                DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &max_demand_active);
                // 读取反向无功最大需量
                DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &max_demand_reactive);

                /***************   有功    ****************/
                // 发现更大的功率需量, 反向有功需量保存
                if (active_power > max_demand_active.total_power.MD) {
                    max_demand_active.total_power.MD = active_power;
                    max_demand_active.total_power.year = rTime.Year;
                    max_demand_active.total_power.month = rTime.Month;
                    max_demand_active.total_power.day = rTime.Date;
                    max_demand_active.total_power.hour = rTime.Hours;
                    max_demand_active.total_power.minute = rTime.Minutes;
                    max_demand_active.total_power.second = rTime.Seconds;
                }

                max_demand_md_t *rate_act_md_ptr ;	// 对应费率所属需量指针

                // 不同费率判断
                switch (Tariff) {
                case 2:
                    rate_act_md_ptr = &max_demand_active.total_power_r2;
                    break;

                case 3:
                    rate_act_md_ptr = &max_demand_active.total_power_r3;
                    break;

                case 4:
                    rate_act_md_ptr = &max_demand_active.total_power_r4;
                    break;

                default:
                    rate_act_md_ptr = &max_demand_active.total_power_r1;
                    break;
                }

                // 发现更大的功率需量, 正向有功需量保存
                if (active_power > rate_act_md_ptr->MD) {
                    rate_act_md_ptr->MD = active_power;
                    rate_act_md_ptr->year = rTime.Year;
                    rate_act_md_ptr->month = rTime.Month;
                    rate_act_md_ptr->day = rTime.Date;
                    rate_act_md_ptr->hour = rTime.Hours;
                    rate_act_md_ptr->minute = rTime.Minutes;
                    rate_act_md_ptr->second = rTime.Seconds;
                }

                // 保存 反向有功最大需量
                DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_REVERSE_ACTIVE_POWER, &max_demand_active);

                /***************   无功    ****************/
                // 反向无功需量保存
                if (reactive_power > max_demand_reactive.total_power.MD) {
                    max_demand_reactive.total_power.MD  	= reactive_power;
                    max_demand_reactive.total_power.year  = rTime.Year;
                    max_demand_reactive.total_power.month = rTime.Month;
                    max_demand_reactive.total_power.day   = rTime.Date;
                    max_demand_reactive.total_power.hour  = rTime.Hours;
                    max_demand_reactive.total_power.minute = rTime.Minutes;
                    max_demand_reactive.total_power.second = rTime.Seconds;
                }

                max_demand_md_t *rate_react_md_ptr ;	// 对应费率所属需量指针

                // 不同费率判断
                switch (Tariff) {
                case 2:
                    rate_react_md_ptr = &max_demand_reactive.total_power_r2;
                    break;

                case 3:
                    rate_react_md_ptr = &max_demand_reactive.total_power_r3;
                    break;

                case 4:
                    rate_react_md_ptr = &max_demand_reactive.total_power_r4;
                    break;

                default:
                    rate_react_md_ptr = &max_demand_reactive.total_power_r1;
                    break;
                }

                // 发现此费率下更大的功率需量, 反向无功需量保存
                if (reactive_power > rate_react_md_ptr->MD) {
                    rate_react_md_ptr->MD = reactive_power;
                    rate_react_md_ptr->year = rTime.Year;
                    rate_react_md_ptr->month = rTime.Month;
                    rate_react_md_ptr->day = rTime.Date;
                    rate_react_md_ptr->hour = rTime.Hours;
                    rate_react_md_ptr->minute = rTime.Minutes;
                    rate_react_md_ptr->second = rTime.Seconds;
                }

                DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_REVERSE_REACTIVE_POWER, &max_demand_reactive);
            }
        }
    }

    // 月度清除需量
    if (last_month != rTime.Month) {
        last_month = rTime.Month;
        uint8_t monthHex =  ByteBCD2HEX(rTime.Month);
				MAXIMUM_POWER_ALL_AND_4RATE_T  max_demand_data = {0};	// 需量数据结构体
				
				for(int i = HIS_PRE11_MAX_REVE_REACT_POWER ; i >= MAXIMUM_FORWORD_ACTIVE_POWER ; i--)
				{	
					// 读取指定的数据
					DataLayer_operation_use_param(MAINDATA_READ, i, &max_demand_data);
					// 数据偏移存储
					DataLayer_operation_use_param(MAINDATA_WRITE, i + 4, &max_demand_data);
					WDT_Clear();
					
				}
			
        
        // 清空本月最大需量 , 重新刷新
        memset(&max_demand_active, 0, MAX_DEMAND_STRUCT_SIZE);
        DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_FORWORD_ACTIVE_POWER, &max_demand_active);
        DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_REVERSE_ACTIVE_POWER, &max_demand_active);
				
				memset(&max_demand_reactive, 0, MAX_DEMAND_STRUCT_SIZE);
        DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_FORWORD_REACTIVE_POWER, &max_demand_reactive);
        DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_REVERSE_REACTIVE_POWER, &max_demand_reactive);
    }
}


// 清除需量
void md_reset(void)
{
	  
					// 清除需量
					MAXIMUM_POWER_ALL_AND_4RATE_T clear_data = {0};

					for (int i = MAXIMUM_FORWORD_ACTIVE_POWER ; i < FOR_ACTIVE_ENERGY ; i++) {
							DataLayer_operation_use_param(MAINDATA_WRITE,  i, &clear_data);
							WDT_Clear();
					}
	
		
}


max_demand_screen_scroll_data_t max_demand_screen_scroll_data={0};
void max_demand_screen_data_obtain(void)
{
	    if(max_demand_screen_data_obtain_1ms==0)
			{
				  /*************** 读取eeprom 的需量数据 *****************/
					
					energy_total_4rate_data_t  opositive_active_energy_data = {0};	// 读取结构体  
					
					MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_160__power_data = {0};	// 读取结构体 1.6.0
					MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_360__power_data = {0};	// 读取结构体 3.6.0
					
          DataLayer_operation_use_param(MAINDATA_READ, REVE_ACTIVE_ENERGY, &opositive_active_energy_data);
					
					WDT_Clear();
	        DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &maximum_demand_160__power_data);
					WDT_Clear();
					DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &maximum_demand_360__power_data);
					WDT_Clear();
					
					if(maximum_demand_160__power_data.total_power.MD<99999999&&maximum_demand_360__power_data.total_power.MD<99999999)
					{
								
								max_demand_screen_scroll_data.maximum_demand_160__power_data = maximum_demand_160__power_data.total_power.MD;
						    max_demand_screen_scroll_data.maximum_demand_160__power_year = maximum_demand_160__power_data.total_power.year;
						    max_demand_screen_scroll_data.maximum_demand_160__power_month = maximum_demand_160__power_data.total_power.month;
						    //log_print(0X05,"month,%d",max_demand_screen_scroll_data.maximum_demand_160__power_month);
				        max_demand_screen_scroll_data.maximum_demand_160__power_day = maximum_demand_160__power_data.total_power.day;
						    max_demand_screen_scroll_data.maximum_demand_160__power_hour = maximum_demand_160__power_data.total_power.hour;
						    max_demand_screen_scroll_data.maximum_demand_160__power_minute = maximum_demand_160__power_data.total_power.minute;
				        max_demand_screen_scroll_data.maximum_demand_160__power_second = maximum_demand_160__power_data.total_power.second;
						    max_demand_screen_scroll_data.maximum_demand_360__power_data = maximum_demand_360__power_data.total_power.MD;
						    max_demand_screen_scroll_data.maximum_demand_360__power_year = maximum_demand_360__power_data.total_power.year;
						    max_demand_screen_scroll_data.maximum_demand_360__power_month = maximum_demand_360__power_data.total_power.month;
				        max_demand_screen_scroll_data.maximum_demand_360__power_day = maximum_demand_360__power_data.total_power.day;
						    max_demand_screen_scroll_data.maximum_demand_360__power_hour = maximum_demand_360__power_data.total_power.hour;
						    max_demand_screen_scroll_data.maximum_demand_360__power_minute = maximum_demand_360__power_data.total_power.minute;
				        max_demand_screen_scroll_data.maximum_demand_360__power_second = maximum_demand_360__power_data.total_power.second;
						   
					}
					
				
				  max_demand_screen_data_obtain_1ms=300000;
			}
}


