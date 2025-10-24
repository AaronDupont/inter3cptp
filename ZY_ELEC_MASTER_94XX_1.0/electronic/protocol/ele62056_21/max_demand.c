#include "main.h"

/**
 * @file    max_demand.c
 * @author  XiaYe.
 * @version V1.0.1
 * @date    2024-10-29
 * @brief   62056-21Э�� ����������ֵĴ��� .
 ******************************************************************************/

MAXIMUM_POWER_ALL_AND_4RATE_T	for_active_max_demand_data;

/*-------------------------------------------------------
��������void maximum_demand_value_get(MAXIMUM_POWER_ALL_AND_4RATE_T * eeprom_data, uint8_t * protocol_data )
��  ����������������������
��  �룺max_demand_power_stru_data:	eeprom��ȡ������
				protocol_data: ƴ�ӵ�Э������
				demand_type: ��������
-------------------------------------------------------*/
void maximum_demand_value_get(MAXIMUM_POWER_ALL_AND_4RATE_T * eeprom_data, uint8_t * protocol_data,
                              MAX_DEMAND_TYPE  demand_type)
{
    int i ;	// ѭ����������
    uint8_t power_str[10];	// ����С���ַ���
    float handler_data; // Ҫ�����Ĺ�������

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

    sprintf((char *)power_str, "%.3f", handler_data / 1000);	// ��ֵ�� w , ��� kw
    int float_num_len = strlen((char *)power_str);	// С�����ַ����ĳ���

    for (i = 0; i < float_num_len ; i++) {	// ʵ�ʵ���������
        protocol_data[i + 9 - float_num_len ] = power_str[i];
    }
}

/*-------------------------------------------------------
��������void maximum_demand_time_get(MAXIMUM_POWER_ALL_AND_4RATE_T * eeprom_data, uint8_t * protocol_data )
��  ���������������ʱ�����
��  �룺max_demand_power_stru_data:	eeprom��ȡ������
				protocol_data: ƴ�ӵ�Э������
				demand_type: ��������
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

    int i,j ;	// ѭ����������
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
��������max_demand_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op ,MAX_DEMAND_TYPE demand_type_op  )
��  ���� x��x�������� demand_type_op  ���������ȡ
��  �룺e2_read_op : eeprom �ж�ȡ���ݵ�����
			  demand_type_op : all ���� ĳ����

-------------------------------------------------------*/
void max_demand_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op, MAX_DEMAND_TYPE demand_type_op)
{
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// ��ȡ�ṹ��
    // ��ȡ �����޹����� all �Լ� 4 rate ���������
    DataLayer_operation_use_param(MAINDATA_READ, e2_read_op, &maximum_demand_power_data);
    uint8_t Max_data[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};	// ����
    uint8_t Max_data_date[24] = {	0xB2, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                    0x30, 0xB4, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                    0x30, 0x30, 0x30, 0xB1, 0xB2, 0x30, 0x30, 0x30
                                };	// ʱ��

    switch (Dec_Obs_End[0]) {
    case 02:
        // �������ݰ�ƴ��
        maximum_demand_value_get(&maximum_demand_power_data, Max_data, demand_type_op);
        outputVariableData(Max_data, 12); // ����
        break;

    case 05:   //B2 30 30 30 30 30 30 30 30 B4 30 30 30 30 30 30 30 30 30 B1 B2 30 30 30 
        maximum_demand_time_get(&maximum_demand_power_data, Max_data_date, 	demand_type_op);

        outputVariableData(Max_data_date, 24);	// ����
        break;
    }
}


/*-------------------------------------------------------
��������void max_demand_for_act_power(void)
��  ���������й��������������ȡ
-------------------------------------------------------*/
void max_demand_for_act_power(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_ACTIVE_POWER, MAX_DEMAND_TYPE_ALL);
}


/*-------------------------------------------------------
��������void max_demand_for_act_power_rate1(void)
��  ���������й����� rate1 ���������ȡ
-------------------------------------------------------*/
void max_demand_for_act_power_rate1(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void max_demand_for_act_power_rate2(void)
��  ���������й����� rate2 ���������ȡ
-------------------------------------------------------*/
void max_demand_for_act_power_rate2(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void max_demand_for_act_power_rate3(void)
��  ���������й����� rate3 ���������ȡ
-------------------------------------------------------*/
void max_demand_for_act_power_rate3(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void max_demand_for_act_power_rate4(void)
��  ���������й����� rate4 ���������ȡ
-------------------------------------------------------*/
void max_demand_for_act_power_rate4(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*-------------------------------------------------------
��������void max_demand_reverse_act_power(void)
��  ���������й����� all ���������ȡ
-------------------------------------------------------*/
void max_demand_reve_act_power(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_ACTIVE_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void max_demand_reve_act_power_rate1(void)
��  ���������й����� rate1 ���������ȡ
-------------------------------------------------------*/
void max_demand_reve_act_power_rate1(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void max_demand_reve_act_power_rate2(void)
��  ���������й����� rate2 ���������ȡ
-------------------------------------------------------*/
void max_demand_reve_act_power_rate2(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void max_demand_reve_act_power_rate3(void)
��  ���������й����� rate3 ���������ȡ
-------------------------------------------------------*/
void max_demand_reve_act_power_rate3(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void max_demand_reve_act_power_rate4(void)
��  ���������й����� rate4 ���������ȡ
-------------------------------------------------------*/
void max_demand_reve_act_power_rate4(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_ACTIVE_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*-------------------------------------------------------
��������void max_demand_for_react_power(void)
��  ���������޹����� all ���������ȡ
-------------------------------------------------------*/
void max_demand_for_react_power(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_REACTIVE_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void max_demand_for_react_power_rate1(void)
��  ���������޹����� rate1 ���������ȡ
-------------------------------------------------------*/
void max_demand_for_react_power_rate1(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void max_demand_for_react_power_rate2(void)
��  ���������޹����� rate2 ���������ȡ
-------------------------------------------------------*/
void max_demand_for_react_power_rate2(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void max_demand_for_react_power_rate3(void)
��  ���������޹����� rate3 ���������ȡ
-------------------------------------------------------*/
void max_demand_for_react_power_rate3(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void max_demand_for_react_power_rate4(void)
��  ���������޹����� rate4 ���������ȡ
-------------------------------------------------------*/
void max_demand_for_react_power_rate4(void)
{
    max_demand_protocol_data_response(MAXIMUM_FORWORD_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*-------------------------------------------------------
��������void max_demand_reve_react_power(void)
��  ���������޹����� all ���������ȡ
-------------------------------------------------------*/
void max_demand_reve_react_power(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_REACTIVE_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void max_demand_reve_react_power_rate1(void)
��  ���������޹����� rate1 ���������ȡ
-------------------------------------------------------*/
void max_demand_reve_react_power_rate1(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void max_demand_reve_react_power_rate2(void)
��  ���������޹����� rate2 ���������ȡ
-------------------------------------------------------*/
void max_demand_reve_react_power_rate2(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void max_demand_reve_react_power_rate3(void)
��  ���������޹����� rate3 ���������ȡ
-------------------------------------------------------*/
void max_demand_reve_react_power_rate3(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void max_demand_reve_react_power_rate4(void)
��  ���������޹����� rate4 ���������ȡ
-------------------------------------------------------*/
void max_demand_reve_react_power_rate4(void)
{
    max_demand_protocol_data_response(MAXIMUM_REVERSE_REACTIVE_POWER, MAX_DEMAND_TYPE_RATE4);
}

/*-------------------------------------------------------
��������pre_nth_max_demand_protocol_handle(EEPROM_PROTOCOL_DATA_T  e2_read_op ,MAX_DEMAND_TYPE demand_type_op  )
��  ����ǰ �� x ���� x��x�������� demand_type_op  ���������ȡ
��  �룺e2_read_op : eeprom �ж�ȡ���ݵ�����
			  demand_type_op : all ���� ĳ����
-------------------------------------------------------*/
void pre_nth_max_demand_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op, MAX_DEMAND_TYPE demand_type_op)
{
    MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_power_data = {0};	// ��ȡ�ṹ��
    // ��ȡ �����޹����� all �Լ� 4 rate ���������
    DataLayer_operation_use_param(MAINDATA_READ, e2_read_op, &maximum_demand_power_data);
    uint8_t Max_data[12] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7};	// ����
    uint8_t Max_data_date[24] = {	0xB2, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                    0x30, 0xB4, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                                    0x30, 0x30, 0x30, 0xB1, 0xB2, 0x30, 0x30, 0x30
                                };	// ʱ��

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
��������void pre_1st_max_demand_for_act_power(void)
��  ����ǰ1���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_for_act_power(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_for_act_power_rate1(void)
��  ����ǰ1���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_for_act_power_rate1(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_for_act_power_rate2(void)
��  ����ǰ1���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_for_act_power_rate2(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_for_act_power_rate3(void)
��  ����ǰ1���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_for_act_power_rate3(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_for_act_power_rate4(void)
��  ����ǰ1���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_for_act_power_rate4(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_1st_max_demand_reve_act_power(void)
��  ����ǰ1���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_reve_act_power(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_reve_act_power_rate1(void)
��  ����ǰ1���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_reve_act_power_rate1(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_reve_act_power_rate2(void)
��  ����ǰ1���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_reve_act_power_rate2(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_reve_act_power_rate3(void)
��  ����ǰ1���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_reve_act_power_rate3(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_reve_act_power_rate4(void)
��  ����ǰ1���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_reve_act_power_rate4(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_1st_max_demand_for_react_power(void)
��  ����ǰ1���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_for_react_power(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_for_react_power_rate1(void)
��  ����ǰ1���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_for_react_power_rate1(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_for_react_power_rate2(void)
��  ����ǰ1���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_for_react_power_rate2(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_for_react_power_rate3(void)
��  ����ǰ1���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_for_react_power_rate3(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_for_react_power_rate4(void)
��  ����ǰ1���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_for_react_power_rate4(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_1st_max_demand_reve_react_power(void)
��  ����ǰ1���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_reve_react_power(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_reve_react_power_rate1(void)
��  ����ǰ1���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_reve_react_power_rate1(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_reve_react_power_rate2(void)
��  ����ǰ1���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_reve_react_power_rate2(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_reve_react_power_rate3(void)
��  ����ǰ1���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_reve_react_power_rate3(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_1st_max_demand_reve_react_power_rate4(void)
��  ����ǰ1���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_1st_max_demand_reve_react_power_rate4(void)    //previous 1st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE1_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 2 ********************************/
/*-------------------------------------------------------
��������void pre_2st_max_demand_for_act_power(void)
��  ����ǰ �� 2���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_for_act_power(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_for_act_power_rate1(void)
��  ����ǰ ��2���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_for_act_power_rate1(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_for_act_power_rate2(void)
��  ����ǰ2���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_for_act_power_rate2(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_for_act_power_rate3(void)
��  ����ǰ2���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_for_act_power_rate3(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_for_act_power_rate4(void)
��  ����ǰ2���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_for_act_power_rate4(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_2st_max_demand_reve_act_power(void)
��  ����ǰ2���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_reve_act_power(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_reve_act_power_rate1(void)
��  ����ǰ2���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_reve_act_power_rate1(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_reve_act_power_rate2(void)
��  ����ǰ2���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_reve_act_power_rate2(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_reve_act_power_rate3(void)
��  ����ǰ2���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_reve_act_power_rate3(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_reve_act_power_rate4(void)
��  ����ǰ2���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_reve_act_power_rate4(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_2st_max_demand_for_react_power(void)
��  ����ǰ2���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_for_react_power(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_for_react_power_rate1(void)
��  ����ǰ2���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_for_react_power_rate1(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_for_react_power_rate2(void)
��  ����ǰ2���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_for_react_power_rate2(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_for_react_power_rate3(void)
��  ����ǰ2���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_for_react_power_rate3(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_for_react_power_rate4(void)
��  ����ǰ2���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_for_react_power_rate4(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_2st_max_demand_reve_react_power(void)
��  ����ǰ2���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_reve_react_power(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_reve_react_power_rate1(void)
��  ����ǰ2���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_reve_react_power_rate1(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_reve_react_power_rate2(void)
��  ����ǰ2���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_reve_react_power_rate2(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_reve_react_power_rate3(void)
��  ����ǰ2���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_reve_react_power_rate3(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_2st_max_demand_reve_react_power_rate4(void)
��  ����ǰ2���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_2st_max_demand_reve_react_power_rate4(void)    //previous 2st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE2_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}

/*******************************   pre 3 ********************************/
/*-------------------------------------------------------
��������void pre_3st_max_demand_for_act_power(void)
��  ����ǰ �� 3���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_for_act_power(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_for_act_power_rate1(void)
��  ����ǰ ��3�� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_for_act_power_rate1(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_for_act_power_rate2(void)
��  ����ǰ3���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_for_act_power_rate2(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_for_act_power_rate3(void)
��  ����ǰ3���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_for_act_power_rate3(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_for_act_power_rate4(void)
��  ����ǰ3���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_for_act_power_rate4(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_3st_max_demand_reve_act_power(void)
��  ����ǰ3���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_reve_act_power(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_reve_act_power_rate1(void)
��  ����ǰ3���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_reve_act_power_rate1(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_reve_act_power_rate2(void)
��  ����ǰ3���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_reve_act_power_rate2(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_reve_act_power_rate3(void)
��  ����ǰ3���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_reve_act_power_rate3(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_reve_act_power_rate4(void)
��  ����ǰ3���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_reve_act_power_rate4(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_3st_max_demand_for_react_power(void)
��  ����ǰ3���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_for_react_power(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_for_react_power_rate1(void)
��  ����ǰ3���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_for_react_power_rate1(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_for_react_power_rate2(void)
��  ����ǰ3���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_for_react_power_rate2(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_for_react_power_rate3(void)
��  ����ǰ3���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_for_react_power_rate3(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_for_react_power_rate4(void)
��  ����ǰ3���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_for_react_power_rate4(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_3st_max_demand_reve_react_power(void)
��  ����ǰ3���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_reve_react_power(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_reve_react_power_rate1(void)
��  ����ǰ3���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_reve_react_power_rate1(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_reve_react_power_rate2(void)
��  ����ǰ3���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_reve_react_power_rate2(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_reve_react_power_rate3(void)
��  ����ǰ3���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_reve_react_power_rate3(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_3st_max_demand_reve_react_power_rate4(void)
��  ����ǰ3���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_3st_max_demand_reve_react_power_rate4(void)    //previous 3st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE3_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}

/*******************************   pre 4 ********************************/

/*-------------------------------------------------------
��������void pre_4st_max_demand_for_act_power(void)
��  ����ǰ ��4���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_for_act_power(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_for_act_power_rate1(void)
��  ����ǰ ��4���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_for_act_power_rate1(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_for_act_power_rate2(void)
��  ����ǰ4���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_for_act_power_rate2(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_for_act_power_rate3(void)
��  ����ǰ4���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_for_act_power_rate3(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_for_act_power_rate4(void)
��  ����ǰ4���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_for_act_power_rate4(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_4st_max_demand_reve_act_power(void)
��  ����ǰ��4���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_reve_act_power(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_reve_act_power_rate1(void)
��  ����ǰ4���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_reve_act_power_rate1(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_reve_act_power_rate2(void)
��  ����ǰ4���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_reve_act_power_rate2(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_reve_act_power_rate3(void)
��  ����ǰ4���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_reve_act_power_rate3(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_reve_act_power_rate4(void)
��  ����ǰ4���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_reve_act_power_rate4(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_4st_max_demand_for_react_power(void)
��  ����ǰ4���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_for_react_power(void)    			//previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_for_react_power_rate1(void)
��  ����ǰ4���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_for_react_power_rate1(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_for_react_power_rate2(void)
��  ����ǰ4���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_for_react_power_rate2(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_for_react_power_rate3(void)
��  ����ǰ4���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_for_react_power_rate3(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_for_react_power_rate4(void)
��  ����ǰ4���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_for_react_power_rate4(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_4st_max_demand_reve_react_power(void)
��  ����ǰ4���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_reve_react_power(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_reve_react_power_rate1(void)
��  ����ǰ4���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_reve_react_power_rate1(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_reve_react_power_rate2(void)
��  ����ǰ4���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_reve_react_power_rate2(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_reve_react_power_rate3(void)
��  ����ǰ4���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_reve_react_power_rate3(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_4st_max_demand_reve_react_power_rate4(void)
��  ����ǰ4���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_4st_max_demand_reve_react_power_rate4(void)    //previous 4st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE4_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*******************************   pre 5  ********************************/

/*-------------------------------------------------------
��������void pre_5st_max_demand_for_act_power(void)
��  ����ǰ ��5���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_for_act_power(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_for_act_power_rate1(void)
��  ����ǰ ��5���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_for_act_power_rate1(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_for_act_power_rate2(void)
��  ����ǰ5���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_for_act_power_rate2(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_for_act_power_rate3(void)
��  ����ǰ5���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_for_act_power_rate3(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_for_act_power_rate4(void)
��  ����ǰ5���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_for_act_power_rate4(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_5st_max_demand_reve_act_power(void)
��  ����ǰ��5���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_reve_act_power(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_reve_act_power_rate1(void)
��  ����ǰ5���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_reve_act_power_rate1(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_reve_act_power_rate2(void)
��  ����ǰ5���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_reve_act_power_rate2(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_reve_act_power_rate3(void)
��  ����ǰ5���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_reve_act_power_rate3(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_reve_act_power_rate4(void)
��  ����ǰ5���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_reve_act_power_rate4(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_5st_max_demand_for_react_power(void)
��  ����ǰ5���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_for_react_power(void)    			//previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_for_react_power_rate1(void)
��  ����ǰ5���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_for_react_power_rate1(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_for_react_power_rate2(void)
��  ����ǰ5���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_for_react_power_rate2(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_for_react_power_rate3(void)
��  ����ǰ5���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_for_react_power_rate3(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_for_react_power_rate4(void)
��  ����ǰ5���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_for_react_power_rate4(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_5st_max_demand_reve_react_power(void)
��  ����ǰ5���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_reve_react_power(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_reve_react_power_rate1(void)
��  ����ǰ5���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_reve_react_power_rate1(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_reve_react_power_rate2(void)
��  ����ǰ5���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_reve_react_power_rate2(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_reve_react_power_rate3(void)
��  ����ǰ5���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_reve_react_power_rate3(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_5st_max_demand_reve_react_power_rate4(void)
��  ����ǰ5���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_5st_max_demand_reve_react_power_rate4(void)    //previous 5st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE5_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 6  ********************************/

/*-------------------------------------------------------
��������void pre_6st_max_demand_for_act_power(void)
��  ����ǰ ��6���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_for_act_power(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_for_act_power_rate1(void)
��  ����ǰ ��6���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_for_act_power_rate1(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_for_act_power_rate2(void)
��  ����ǰ6���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_for_act_power_rate2(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_for_act_power_rate3(void)
��  ����ǰ6���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_for_act_power_rate3(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_for_act_power_rate4(void)
��  ����ǰ6���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_for_act_power_rate4(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_6st_max_demand_reve_act_power(void)
��  ����ǰ��6���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_reve_act_power(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_reve_act_power_rate1(void)
��  ����ǰ6���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_reve_act_power_rate1(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_reve_act_power_rate2(void)
��  ����ǰ6���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_reve_act_power_rate2(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_reve_act_power_rate3(void)
��  ����ǰ6���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_reve_act_power_rate3(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_reve_act_power_rate4(void)
��  ����ǰ6���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_reve_act_power_rate4(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_6st_max_demand_for_react_power(void)
��  ����ǰ6���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_for_react_power(void)    			//previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_for_react_power_rate1(void)
��  ����ǰ6���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_for_react_power_rate1(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_for_react_power_rate2(void)
��  ����ǰ6���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_for_react_power_rate2(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_for_react_power_rate3(void)
��  ����ǰ6���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_for_react_power_rate3(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_for_react_power_rate4(void)
��  ����ǰ6���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_for_react_power_rate4(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_6st_max_demand_reve_react_power(void)
��  ����ǰ6���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_reve_react_power(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_reve_react_power_rate1(void)
��  ����ǰ6���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_reve_react_power_rate1(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_reve_react_power_rate2(void)
��  ����ǰ6���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_reve_react_power_rate2(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_reve_react_power_rate3(void)
��  ����ǰ6���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_reve_react_power_rate3(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_6st_max_demand_reve_react_power_rate4(void)
��  ����ǰ6���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_6st_max_demand_reve_react_power_rate4(void)    //previous 6st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE6_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 7  ********************************/

/*-------------------------------------------------------
��������void pre_7st_max_demand_for_act_power(void)
��  ����ǰ ��7���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_for_act_power(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_for_act_power_rate1(void)
��  ����ǰ ��7���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_for_act_power_rate1(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_for_act_power_rate2(void)
��  ����ǰ7���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_for_act_power_rate2(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_for_act_power_rate3(void)
��  ����ǰ7���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_for_act_power_rate3(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_for_act_power_rate4(void)
��  ����ǰ7���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_for_act_power_rate4(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_7st_max_demand_reve_act_power(void)
��  ����ǰ��7���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_reve_act_power(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_reve_act_power_rate1(void)
��  ����ǰ7���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_reve_act_power_rate1(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_reve_act_power_rate2(void)
��  ����ǰ7���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_reve_act_power_rate2(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_reve_act_power_rate3(void)
��  ����ǰ7���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_reve_act_power_rate3(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_reve_act_power_rate4(void)
��  ����ǰ7���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_reve_act_power_rate4(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_7st_max_demand_for_react_power(void)
��  ����ǰ7���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_for_react_power(void)    			//previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_for_react_power_rate1(void)
��  ����ǰ7���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_for_react_power_rate1(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_for_react_power_rate2(void)
��  ����ǰ7���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_for_react_power_rate2(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_for_react_power_rate3(void)
��  ����ǰ7���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_for_react_power_rate3(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_for_react_power_rate4(void)
��  ����ǰ7���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_for_react_power_rate4(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_7st_max_demand_reve_react_power(void)
��  ����ǰ7���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_reve_react_power(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_reve_react_power_rate1(void)
��  ����ǰ7���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_reve_react_power_rate1(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_reve_react_power_rate2(void)
��  ����ǰ7���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_reve_react_power_rate2(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_reve_react_power_rate3(void)
��  ����ǰ7���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_reve_react_power_rate3(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_7st_max_demand_reve_react_power_rate4(void)
��  ����ǰ7���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_7st_max_demand_reve_react_power_rate4(void)    //previous 7st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE7_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 8  ********************************/

/*-------------------------------------------------------
��������void pre_8st_max_demand_for_act_power(void)
��  ����ǰ ��8���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_for_act_power(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_for_act_power_rate1(void)
��  ����ǰ ��8���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_for_act_power_rate1(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_for_act_power_rate2(void)
��  ����ǰ8���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_for_act_power_rate2(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_for_act_power_rate3(void)
��  ����ǰ8���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_for_act_power_rate3(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_for_act_power_rate4(void)
��  ����ǰ8���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_for_act_power_rate4(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_8st_max_demand_reve_act_power(void)
��  ����ǰ��8���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_reve_act_power(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_reve_act_power_rate1(void)
��  ����ǰ8���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_reve_act_power_rate1(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_reve_act_power_rate2(void)
��  ����ǰ8���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_reve_act_power_rate2(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_reve_act_power_rate3(void)
��  ����ǰ8���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_reve_act_power_rate3(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_reve_act_power_rate4(void)
��  ����ǰ8���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_reve_act_power_rate4(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_8st_max_demand_for_react_power(void)
��  ����ǰ8���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_for_react_power(void)    			//previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_for_react_power_rate1(void)
��  ����ǰ8���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_for_react_power_rate1(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_for_react_power_rate2(void)
��  ����ǰ8���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_for_react_power_rate2(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_for_react_power_rate3(void)
��  ����ǰ8���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_for_react_power_rate3(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_for_react_power_rate4(void)
��  ����ǰ8���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_for_react_power_rate4(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_8st_max_demand_reve_react_power(void)
��  ����ǰ8���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_reve_react_power(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_reve_react_power_rate1(void)
��  ����ǰ8���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_reve_react_power_rate1(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_reve_react_power_rate2(void)
��  ����ǰ8���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_reve_react_power_rate2(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_reve_react_power_rate3(void)
��  ����ǰ8���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_reve_react_power_rate3(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_8st_max_demand_reve_react_power_rate4(void)
��  ����ǰ8���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_8st_max_demand_reve_react_power_rate4(void)    //previous 8st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE8_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*******************************   pre 9  ********************************/

/*-------------------------------------------------------
��������void pre_9st_max_demand_for_act_power(void)
��  ����ǰ9���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_for_act_power(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_for_act_power_rate1(void)
��  ����ǰ9���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_for_act_power_rate1(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_for_act_power_rate2(void)
��  ����ǰ9���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_for_act_power_rate2(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_for_act_power_rate3(void)
��  ����ǰ9���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_for_act_power_rate3(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_for_act_power_rate4(void)
��  ����ǰ9���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_for_act_power_rate4(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_9st_max_demand_reve_act_power(void)
��  ����ǰ��9���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_reve_act_power(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_reve_act_power_rate1(void)
��  ����ǰ9���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_reve_act_power_rate1(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_reve_act_power_rate2(void)
��  ����ǰ9���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_reve_act_power_rate2(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_reve_act_power_rate3(void)
��  ����ǰ9���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_reve_act_power_rate3(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_reve_act_power_rate4(void)
��  ����ǰ9���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_reve_act_power_rate4(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_9st_max_demand_for_react_power(void)
��  ����ǰ9���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_for_react_power(void)    			//previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_for_react_power_rate1(void)
��  ����ǰ9���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_for_react_power_rate1(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_for_react_power_rate2(void)
��  ����ǰ9���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_for_react_power_rate2(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_for_react_power_rate3(void)
��  ����ǰ9���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_for_react_power_rate3(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_for_react_power_rate4(void)
��  ����ǰ9���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_for_react_power_rate4(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_9st_max_demand_reve_react_power(void)
��  ����ǰ9���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_reve_react_power(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_reve_react_power_rate1(void)
��  ����ǰ9���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_reve_react_power_rate1(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_reve_react_power_rate2(void)
��  ����ǰ9���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_reve_react_power_rate2(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_reve_react_power_rate3(void)
��  ����ǰ9���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_reve_react_power_rate3(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_9st_max_demand_reve_react_power_rate4(void)
��  ����ǰ9���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_9st_max_demand_reve_react_power_rate4(void)    //previous 9st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE9_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}


/*******************************   pre 10  ********************************/

/*-------------------------------------------------------
��������void pre_10st_max_demand_for_act_power(void)
��  ����ǰ10���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_for_act_power(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_for_act_power_rate1(void)
��  ����ǰ10���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_for_act_power_rate1(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_for_act_power_rate2(void)
��  ����ǰ10���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_for_act_power_rate2(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_for_act_power_rate3(void)
��  ����ǰ10���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_for_act_power_rate3(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_for_act_power_rate4(void)
��  ����ǰ10���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_for_act_power_rate4(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_10st_max_demand_reve_act_power(void)
��  ����ǰ��10���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_reve_act_power(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_reve_act_power_rate1(void)
��  ����ǰ10���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_reve_act_power_rate1(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_reve_act_power_rate2(void)
��  ����ǰ10���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_reve_act_power_rate2(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_reve_act_power_rate3(void)
��  ����ǰ10���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_reve_act_power_rate3(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_reve_act_power_rate4(void)
��  ����ǰ10���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_reve_act_power_rate4(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_10st_max_demand_for_react_power(void)
��  ����ǰ10���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_for_react_power(void)    			//previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_for_react_power_rate1(void)
��  ����ǰ10���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_for_react_power_rate1(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_for_react_power_rate2(void)
��  ����ǰ10���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_for_react_power_rate2(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_for_react_power_rate3(void)
��  ����ǰ10���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_for_react_power_rate3(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_for_react_power_rate4(void)
��  ����ǰ10���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_for_react_power_rate4(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_10st_max_demand_reve_react_power(void)
��  ����ǰ10���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_reve_react_power(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_reve_react_power_rate1(void)
��  ����ǰ10���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_reve_react_power_rate1(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_reve_react_power_rate2(void)
��  ����ǰ10���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_reve_react_power_rate2(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_reve_react_power_rate3(void)
��  ����ǰ10���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_reve_react_power_rate3(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_10st_max_demand_reve_react_power_rate4(void)
��  ����ǰ10���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_10st_max_demand_reve_react_power_rate4(void)    //previous 10st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE10_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 11  ********************************/

/*-------------------------------------------------------
��������void pre_11st_max_demand_for_act_power(void)
��  ����ǰ11���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_for_act_power(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_for_act_power_rate1(void)
��  ����ǰ11���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_for_act_power_rate1(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_for_act_power_rate2(void)
��  ����ǰ11���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_for_act_power_rate2(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_for_act_power_rate3(void)
��  ����ǰ11���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_for_act_power_rate3(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_for_act_power_rate4(void)
��  ����ǰ11���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_for_act_power_rate4(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*-------------------------------------------------------
��������void pre_11st_max_demand_reve_act_power(void)
��  ����ǰ��11���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_reve_act_power(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_reve_act_power_rate1(void)
��  ����ǰ11���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_reve_act_power_rate1(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_reve_act_power_rate2(void)
��  ����ǰ11���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_reve_act_power_rate2(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_reve_act_power_rate3(void)
��  ����ǰ11���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_reve_act_power_rate3(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_reve_act_power_rate4(void)
��  ����ǰ11���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_reve_act_power_rate4(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_11st_max_demand_for_react_power(void)
��  ����ǰ11���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_for_react_power(void)    			//previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_for_react_power_rate1(void)
��  ����ǰ11���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_for_react_power_rate1(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_for_react_power_rate2(void)
��  ����ǰ11���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_for_react_power_rate2(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_for_react_power_rate3(void)
��  ����ǰ11���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_for_react_power_rate3(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_for_react_power_rate4(void)
��  ����ǰ11���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_for_react_power_rate4(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_11st_max_demand_reve_react_power(void)
��  ����ǰ11���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_reve_react_power(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_reve_react_power_rate1(void)
��  ����ǰ11���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_reve_react_power_rate1(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_reve_react_power_rate2(void)
��  ����ǰ11���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_reve_react_power_rate2(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_reve_react_power_rate3(void)
��  ����ǰ11���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_reve_react_power_rate3(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_11st_max_demand_reve_react_power_rate4(void)
��  ����ǰ11���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_11st_max_demand_reve_react_power_rate4(void)    //previous 11st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE11_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}



/*******************************   pre 12  ********************************/

/*-------------------------------------------------------
��������void pre_12st_max_demand_for_act_power(void)
��  ����ǰ12���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_for_act_power(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_for_act_power_rate1(void)
��  ����ǰ12���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_for_act_power_rate1(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_for_act_power_rate2(void)
��  ����ǰ12���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_for_act_power_rate2(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_for_act_power_rate3(void)
��  ����ǰ12���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_for_act_power_rate3(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_for_act_power_rate4(void)
��  ����ǰ12���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_for_act_power_rate4(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}





/*-------------------------------------------------------
��������void pre_12st_max_demand_reve_act_power(void)
��  ����ǰ��12���� �����й������� all ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_reve_act_power(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_reve_act_power_rate1(void)
��  ����ǰ12���� �����й������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_reve_act_power_rate1(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_reve_act_power_rate2(void)
��  ����ǰ12���� �����й������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_reve_act_power_rate2(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_reve_act_power_rate3(void)
��  ����ǰ12���� �����й������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_reve_act_power_rate3(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_reve_act_power_rate4(void)
��  ����ǰ12���� �����й������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_reve_act_power_rate4(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_ACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_12st_max_demand_for_react_power(void)
��  ����ǰ12���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_for_react_power(void)    			//previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_for_react_power_rate1(void)
��  ����ǰ12���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_for_react_power_rate1(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_for_react_power_rate2(void)
��  ����ǰ12���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_for_react_power_rate2(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_for_react_power_rate3(void)
��  ����ǰ12���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_for_react_power_rate3(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_for_react_power_rate4(void)
��  ����ǰ12���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_for_react_power_rate4(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_FOR_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}




/*-------------------------------------------------------
��������void pre_12st_max_demand_reve_react_power(void)
��  ����ǰ12���� �����޹������� all ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_reve_react_power(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_ALL);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_reve_react_power_rate1(void)
��  ����ǰ12���� �����޹������� rate1 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_reve_react_power_rate1(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE1);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_reve_react_power_rate2(void)
��  ����ǰ12���� �����޹������� rate2 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_reve_react_power_rate2(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE2);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_reve_react_power_rate3(void)
��  ����ǰ12���� �����޹������� rate3 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_reve_react_power_rate3(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE3);
}

/*-------------------------------------------------------
��������void pre_12st_max_demand_reve_react_power_rate4(void)
��  ����ǰ12���� �����޹������� rate4 ���������ȡ
-------------------------------------------------------*/
void pre_12st_max_demand_reve_react_power_rate4(void)    //previous 12st max demand
{
    pre_nth_max_demand_protocol_data_response(HIS_PRE12_MAX_REVE_REACT_POWER, MAX_DEMAND_TYPE_RATE4);
}






/**********************************************************************
**����ԭ��:	void max_demand_data_update(void)
**��������:	����������ݸ�������Ĳ������и���
**��ڲ���:	forword_phase:	������
						active_power : �й�����
						reactive_power: �޹�����
**���ڲ���:	��
************************************************************************/
void max_demand_data_update(uint8_t forword_phase,  float_t  active_power, float_t reactive_power)
{
    static uint32_t last_month = 0; // �ϸ���
    uint8_t	period = 							0;
    uint8_t num_of_periods = 0;
    MAXIMUM_POWER_ALL_AND_4RATE_T  max_demand_active = {0};	// �й��������ݽṹ��
    MAXIMUM_POWER_ALL_AND_4RATE_T  max_demand_reactive = {0};	// �޹��������ݽṹ��

    if (last_month == 0) 
	{	// �ϸ���ʱ������
        last_month =  rTime.Month;
    }

    // ����
    period = (MainData.demad_register.period_data[0] - 0x30) * 10 + (MainData.demad_register.period_data[1] - 0x30);

    if (period > 0) {
        if (uw_Delay_max_demand_update_1ms == 0) 								
		{ // ���������������ʱ��
            // ���ڲ�ѯ����
            num_of_periods = (MainData.demad_register.number_of_period_data[0] - 0x30) * 10 +
                             (MainData.demad_register.number_of_period_data[1] - 0x30);
            uw_Delay_max_demand_update_1ms = 1000 * 60 * period / num_of_periods;	// ���ø���ʱ��

            if (forword_phase) {	// ����
                // ��ȡ�����й��������
                DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_ACTIVE_POWER, &max_demand_active);
                // ��ȡ�����޹��������
                DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_FORWORD_REACTIVE_POWER, &max_demand_reactive);

                /***************   �й�    ****************/
                // ���ָ���Ĺ�������, �����й���������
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

                max_demand_md_t *rate_act_md_ptr ;	// ��Ӧ������������ָ��

                // ��ͬ�����ж�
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

                // ���ָ���Ĺ�������, �����й���������
                if (active_power > rate_act_md_ptr->MD) {
                    rate_act_md_ptr->MD = active_power;
                    rate_act_md_ptr->year = rTime.Year;
                    rate_act_md_ptr->month = rTime.Month;
                    rate_act_md_ptr->day = rTime.Date;
                    rate_act_md_ptr->hour = rTime.Hours;
                    rate_act_md_ptr->minute = rTime.Minutes;
                    rate_act_md_ptr->second = rTime.Seconds;
                }

                // ���� �����й��������
                DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_FORWORD_ACTIVE_POWER, &max_demand_active);

                /***************   �޹�    ****************/
                // �����޹���������
                if (reactive_power > max_demand_reactive.total_power.MD) {
                    max_demand_reactive.total_power.MD  	= reactive_power;
                    max_demand_reactive.total_power.year  = rTime.Year;
                    max_demand_reactive.total_power.month = rTime.Month;
                    max_demand_reactive.total_power.day   = rTime.Date;
                    max_demand_reactive.total_power.hour  = rTime.Hours;
                    max_demand_reactive.total_power.minute = rTime.Minutes;
                    max_demand_reactive.total_power.second = rTime.Seconds;
                }

                max_demand_md_t *rate_react_md_ptr ;	// ��Ӧ������������ָ��

                // ��ͬ�����ж�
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

                // ���ָ���Ĺ�������, �����޹���������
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
            } else {	// ����
                // ��ȡ�����й��������
                DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_ACTIVE_POWER, &max_demand_active);
                // ��ȡ�����޹��������
                DataLayer_operation_use_param(MAINDATA_READ, MAXIMUM_REVERSE_REACTIVE_POWER, &max_demand_reactive);

                /***************   �й�    ****************/
                // ���ָ���Ĺ�������, �����й���������
                if (active_power > max_demand_active.total_power.MD) {
                    max_demand_active.total_power.MD = active_power;
                    max_demand_active.total_power.year = rTime.Year;
                    max_demand_active.total_power.month = rTime.Month;
                    max_demand_active.total_power.day = rTime.Date;
                    max_demand_active.total_power.hour = rTime.Hours;
                    max_demand_active.total_power.minute = rTime.Minutes;
                    max_demand_active.total_power.second = rTime.Seconds;
                }

                max_demand_md_t *rate_act_md_ptr ;	// ��Ӧ������������ָ��

                // ��ͬ�����ж�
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

                // ���ָ���Ĺ�������, �����й���������
                if (active_power > rate_act_md_ptr->MD) {
                    rate_act_md_ptr->MD = active_power;
                    rate_act_md_ptr->year = rTime.Year;
                    rate_act_md_ptr->month = rTime.Month;
                    rate_act_md_ptr->day = rTime.Date;
                    rate_act_md_ptr->hour = rTime.Hours;
                    rate_act_md_ptr->minute = rTime.Minutes;
                    rate_act_md_ptr->second = rTime.Seconds;
                }

                // ���� �����й��������
                DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_REVERSE_ACTIVE_POWER, &max_demand_active);

                /***************   �޹�    ****************/
                // �����޹���������
                if (reactive_power > max_demand_reactive.total_power.MD) {
                    max_demand_reactive.total_power.MD  	= reactive_power;
                    max_demand_reactive.total_power.year  = rTime.Year;
                    max_demand_reactive.total_power.month = rTime.Month;
                    max_demand_reactive.total_power.day   = rTime.Date;
                    max_demand_reactive.total_power.hour  = rTime.Hours;
                    max_demand_reactive.total_power.minute = rTime.Minutes;
                    max_demand_reactive.total_power.second = rTime.Seconds;
                }

                max_demand_md_t *rate_react_md_ptr ;	// ��Ӧ������������ָ��

                // ��ͬ�����ж�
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

                // ���ִ˷����¸���Ĺ�������, �����޹���������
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

    // �¶��������
    if (last_month != rTime.Month) {
        last_month = rTime.Month;
        uint8_t monthHex =  ByteBCD2HEX(rTime.Month);
				MAXIMUM_POWER_ALL_AND_4RATE_T  max_demand_data = {0};	// �������ݽṹ��
				
				for(int i = HIS_PRE11_MAX_REVE_REACT_POWER ; i >= MAXIMUM_FORWORD_ACTIVE_POWER ; i--)
				{	
					// ��ȡָ��������
					DataLayer_operation_use_param(MAINDATA_READ, i, &max_demand_data);
					// ����ƫ�ƴ洢
					DataLayer_operation_use_param(MAINDATA_WRITE, i + 4, &max_demand_data);
					WDT_Clear();
					
				}
			
        
        // ��ձ���������� , ����ˢ��
        memset(&max_demand_active, 0, MAX_DEMAND_STRUCT_SIZE);
        DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_FORWORD_ACTIVE_POWER, &max_demand_active);
        DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_REVERSE_ACTIVE_POWER, &max_demand_active);
				
				memset(&max_demand_reactive, 0, MAX_DEMAND_STRUCT_SIZE);
        DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_FORWORD_REACTIVE_POWER, &max_demand_reactive);
        DataLayer_operation_use_param(MAINDATA_WRITE, MAXIMUM_REVERSE_REACTIVE_POWER, &max_demand_reactive);
    }
}


// �������
void md_reset(void)
{
	  
					// �������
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
				  /*************** ��ȡeeprom ���������� *****************/
					
					energy_total_4rate_data_t  opositive_active_energy_data = {0};	// ��ȡ�ṹ��  
					
					MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_160__power_data = {0};	// ��ȡ�ṹ�� 1.6.0
					MAXIMUM_POWER_ALL_AND_4RATE_T  maximum_demand_360__power_data = {0};	// ��ȡ�ṹ�� 3.6.0
					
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


