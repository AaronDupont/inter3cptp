#include "main.h"

/**
 * @file    protocol_energy.c
 * @author  XiaYe.
 * @version V1.0.1
 * @date    2024-11-01
 * @brief   62056-21Э�� energy���.
 ******************************************************************************/



/*-------------------------------------------------------
��������void energy_data_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op ,ENERGY_TYPE energy_type_op)
��  ������eeprom��ȡ����, ת����Э��������Ӧ
����: e2_read_op: eeprom��Ҫ��ȡ������ѡ��
		energy_type_op: ���ݵķ�������
-------------------------------------------------------*/
static void energy_data_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op, ENERGY_TYPE energy_type_op)
{
    int i ;
    char energy_num_str[10] = {0};
    float_t output_data = 0.0f;
    ENERGY_ALL_4RATE_DATA_T energy_eeprom_data = {0};
    // ��ȡeeprom�е� ��Ӧ���͵�������
    DataLayer_operation_use_param(MAINDATA_READ, e2_read_op, &energy_eeprom_data);
		

		

    switch (energy_type_op) {
    case ENERGY_ALL:
        output_data = energy_eeprom_data.energy_total;
        break;

    case ENERGY_RATE1:
        output_data = energy_eeprom_data.energy_rate1;
        break;

    case ENERGY_RATE2:
        output_data = energy_eeprom_data.energy_rate2;
        break;

    case ENERGY_RATE3:
        output_data = energy_eeprom_data.energy_rate3;
        break;

    case ENERGY_RATE4:
        output_data = energy_eeprom_data.energy_rate4;
        break;
    }

    sprintf(energy_num_str, "%.2f", output_data);
    int float_num_len =  strlen(energy_num_str);
    uint8_t energy_protocol_data[] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7, 0xE8};

    for (i = 0; i < float_num_len ; i++) {	// ʵ�ʵ���������
        energy_protocol_data[i + 9 - float_num_len ] = energy_num_str[i];
    }

    outputVariableData(energy_protocol_data, 13);
}


/*-------------------------------------------------------
��������void energy_rt_data_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op ,ENERGY_TYPE energy_type_op)
��  ������eeprom��ȡ����, ת����Э��������Ӧ
����: e2_read_op: eeprom��Ҫ��ȡ������ѡ��
		energy_type_op: ���ݵķ�������
-------------------------------------------------------*/
static void energy_rt_data_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op, ENERGY_TYPE energy_type_op)
{
    int i ;
    char energy_num_str[10] = {0};
    float_t output_data = 0.0f;
    ENERGY_ALL_4RATE_DATA_T energy_eeprom_data = {0};

		
		if(e2_read_op==FOR_ACTIVE_ENERGY)
		{
				energy_eeprom_data.energy_total = EM_DATA.positive_active_total_power;
				energy_eeprom_data.energy_rate1 = EM_DATA.positive_active_rate1_power;
				energy_eeprom_data.energy_rate2 = EM_DATA.positive_active_rate2_power;
				energy_eeprom_data.energy_rate3 = EM_DATA.positive_active_rate3_power;
				energy_eeprom_data.energy_rate4 = EM_DATA.positive_active_rate4_power;
		}
		else if(e2_read_op==REVE_ACTIVE_ENERGY)
		{
			  energy_eeprom_data.energy_total = EM_DATA.opositive_active_total_power;
				energy_eeprom_data.energy_rate1 = EM_DATA.opositive_active_rate1_power;
				energy_eeprom_data.energy_rate2 = EM_DATA.opositive_active_rate2_power;
				energy_eeprom_data.energy_rate3 = EM_DATA.opositive_active_rate3_power;
				energy_eeprom_data.energy_rate4 = EM_DATA.opositive_active_rate4_power;
		}
		else if(e2_read_op==FOR_REACTIVE_ENERGY)
		{
			  energy_eeprom_data.energy_total = EM_DATA.positive_reactive_total_power;
				energy_eeprom_data.energy_rate1 = EM_DATA.positive_reactive_rate1_power;
				energy_eeprom_data.energy_rate2 = EM_DATA.positive_reactive_rate2_power;
				energy_eeprom_data.energy_rate3 = EM_DATA.positive_reactive_rate3_power;
				energy_eeprom_data.energy_rate4 = EM_DATA.positive_reactive_rate4_power;
		}
		else if(e2_read_op==REVE_REACTIVE_ENERGY)
		{
			  energy_eeprom_data.energy_total = EM_DATA.opositive_reactive_total_power;
				energy_eeprom_data.energy_rate1 = EM_DATA.opositive_reactive_rate1_power;
				energy_eeprom_data.energy_rate2 = EM_DATA.opositive_reactive_rate2_power;
				energy_eeprom_data.energy_rate3 = EM_DATA.opositive_reactive_rate3_power;
				energy_eeprom_data.energy_rate4 = EM_DATA.opositive_reactive_rate4_power;
		}
		else if(e2_read_op==REACTIVE_ENERGY_QI)
		{
			  energy_eeprom_data.energy_total = EM_DATA.reactive_energy_QI_total_power;
				energy_eeprom_data.energy_rate1 = EM_DATA.reactive_energy_QI_rate1_power;
				energy_eeprom_data.energy_rate2 = EM_DATA.reactive_energy_QI_rate2_power;
				energy_eeprom_data.energy_rate3 = EM_DATA.reactive_energy_QI_rate3_power;
				energy_eeprom_data.energy_rate4 = EM_DATA.reactive_energy_QI_rate4_power;
			  
		}
		else if(e2_read_op==REACTIVE_ENERGY_QII)
		{
			  energy_eeprom_data.energy_total = EM_DATA.reactive_energy_QII_total_power;
				energy_eeprom_data.energy_rate1 = EM_DATA.reactive_energy_QII_rate1_power;
				energy_eeprom_data.energy_rate2 = EM_DATA.reactive_energy_QII_rate2_power;
				energy_eeprom_data.energy_rate3 = EM_DATA.reactive_energy_QII_rate3_power;
				energy_eeprom_data.energy_rate4 = EM_DATA.reactive_energy_QII_rate4_power;
		}
		else if(e2_read_op==REACTIVE_ENERGY_QIII)
		{
			  energy_eeprom_data.energy_total = EM_DATA.reactive_energy_QIII_total_power;
				energy_eeprom_data.energy_rate1 = EM_DATA.reactive_energy_QIII_rate1_power;
				energy_eeprom_data.energy_rate2 = EM_DATA.reactive_energy_QIII_rate2_power;
				energy_eeprom_data.energy_rate3 = EM_DATA.reactive_energy_QIII_rate3_power;
				energy_eeprom_data.energy_rate4 = EM_DATA.reactive_energy_QIII_rate4_power;
		}
		else if(e2_read_op==REACTIVE_ENERGY_QIV)
		{
			  energy_eeprom_data.energy_total = EM_DATA.reactive_energy_QIV_total_power;
				energy_eeprom_data.energy_rate1 = EM_DATA.reactive_energy_QIV_rate1_power;
				energy_eeprom_data.energy_rate2 = EM_DATA.reactive_energy_QIV_rate2_power;
				energy_eeprom_data.energy_rate3 = EM_DATA.reactive_energy_QIV_rate3_power;
				energy_eeprom_data.energy_rate4 = EM_DATA.reactive_energy_QIV_rate4_power;
		}
		

    switch (energy_type_op) {
    case ENERGY_ALL:
        output_data = energy_eeprom_data.energy_total;
        break;

    case ENERGY_RATE1:
        output_data = energy_eeprom_data.energy_rate1;
        break;

    case ENERGY_RATE2:
        output_data = energy_eeprom_data.energy_rate2;
        break;

    case ENERGY_RATE3:
        output_data = energy_eeprom_data.energy_rate3;
        break;

    case ENERGY_RATE4:
        output_data = energy_eeprom_data.energy_rate4;
        break;
    }

    sprintf(energy_num_str, "%.2f", output_data);
    int float_num_len =  strlen(energy_num_str);
    uint8_t energy_protocol_data[] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7, 0xE8};

    for (i = 0; i < float_num_len ; i++) {	// ʵ�ʵ���������
        energy_protocol_data[i + 9 - float_num_len ] = energy_num_str[i];
    }

    outputVariableData(energy_protocol_data, 13);
}


/*-------------------------------------------------------
��������combine_total_active_energy_protocol_data_response(ENERGY_TYPE  energy_type_op)

��  ������eeprom��ȡ����, ת����Э��������Ӧ
����: e2_read_op1: eeprom��Ҫ��ȡ������ѡ��
			e2_read_op2:

			energy_type_op: ���ݵķ�������
-------------------------------------------------------*/
static void combine_total_active_energy_protocol_rt_data_response(ENERGY_TYPE  energy_type_op)
{
    char energy_num_str[10] = {0};
    ENERGY_ALL_4RATE_DATA_T energy_eeprom_data1 = {0};
    ENERGY_ALL_4RATE_DATA_T energy_eeprom_data2 = {0};
    float_t total_energy_data = 0.0f;


    switch (energy_type_op) {
    case ENERGY_ALL:
        total_energy_data = EM_DATA.positive_active_total_power + EM_DATA.opositive_active_total_power;
        break;

    case ENERGY_RATE1:
        total_energy_data = EM_DATA.positive_active_rate1_power + EM_DATA.opositive_active_rate1_power;
        break;

    case ENERGY_RATE2:
        total_energy_data = EM_DATA.positive_active_rate2_power + EM_DATA.opositive_active_rate2_power;
        break;

    case ENERGY_RATE3:
        total_energy_data = EM_DATA.positive_active_rate3_power + EM_DATA.opositive_active_rate3_power;
        break;

    case ENERGY_RATE4:
        total_energy_data = EM_DATA.positive_active_rate4_power + EM_DATA.opositive_active_rate4_power;
        break;
    }

    uint8_t energy_protocol_data[] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7, 0xE8};
    sprintf(energy_num_str, "%.2f", total_energy_data);
    int float_num_len =  strlen(energy_num_str);

    for (int i = 0; i < float_num_len ; i++) {	// ʵ�ʵ���������
        energy_protocol_data[i + 9 - float_num_len ] = energy_num_str[i];
    }

    outputVariableData(energy_protocol_data, 13);
}



/*-------------------------------------------------------
��������combine_total_active_energy_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op1  , EEPROM_PROTOCOL_DATA_T  e2_read_op2 , ENERGY_TYPE  energy_type_op)

��  ������eeprom��ȡ����, ת����Э��������Ӧ
����: e2_read_op1: eeprom��Ҫ��ȡ������ѡ��
			e2_read_op2:

			energy_type_op: ���ݵķ�������
-------------------------------------------------------*/
static void combine_total_active_energy_protocol_data_response(EEPROM_PROTOCOL_DATA_T  e2_read_op1,
        EEPROM_PROTOCOL_DATA_T  e2_read_op2, ENERGY_TYPE  energy_type_op)
{
    char energy_num_str[10] = {0};
    ENERGY_ALL_4RATE_DATA_T energy_eeprom_data1 = {0};
    ENERGY_ALL_4RATE_DATA_T energy_eeprom_data2 = {0};
    float_t total_energy_data = 0.0f;
    // ��ȡeeprom�е� ��Ӧ���͵�������
    DataLayer_operation_use_param(MAINDATA_READ, e2_read_op1, &energy_eeprom_data1);
    DataLayer_operation_use_param(MAINDATA_READ, e2_read_op2, &energy_eeprom_data2);

    switch (energy_type_op) {
    case ENERGY_ALL:
        total_energy_data = energy_eeprom_data1.energy_total + energy_eeprom_data2.energy_total;
        break;

    case ENERGY_RATE1:
        total_energy_data = energy_eeprom_data1.energy_rate1 + energy_eeprom_data2.energy_rate1;
        break;

    case ENERGY_RATE2:
        total_energy_data = energy_eeprom_data1.energy_rate2 + energy_eeprom_data2.energy_rate2;
        break;

    case ENERGY_RATE3:
        total_energy_data = energy_eeprom_data1.energy_rate3 + energy_eeprom_data2.energy_rate3;
        break;

    case ENERGY_RATE4:
        total_energy_data = energy_eeprom_data1.energy_rate4 + energy_eeprom_data2.energy_rate4;
        break;
    }

    uint8_t energy_protocol_data[] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0xAA, 0x4B, 0xD7, 0xE8};
    sprintf(energy_num_str, "%.2f", total_energy_data);
    int float_num_len =  strlen(energy_num_str);

    for (int i = 0; i < float_num_len ; i++) {	// ʵ�ʵ���������
        energy_protocol_data[i + 9 - float_num_len ] = energy_num_str[i];
    }

    outputVariableData(energy_protocol_data, 13);
}



/******************* �����й����� *********************/

//�ۼ� �����й� �ܹ�
void for_active_energy(void)
{
    energy_rt_data_protocol_data_response(FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void for_active_energy_rate1(void)
{
    energy_rt_data_protocol_data_response(FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void for_active_energy_rate2(void)
{
    energy_rt_data_protocol_data_response(FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void for_active_energy_rate3(void)
{
    energy_rt_data_protocol_data_response(FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void for_active_energy_rate4(void)
{
    energy_rt_data_protocol_data_response(FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* �����й� *********************/

//�ۼ� �����й� �ܹ�
void reve_active_energy(void)
{
    energy_rt_data_protocol_data_response(REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void reve_active_energy_rate1(void)
{
    energy_rt_data_protocol_data_response(REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void reve_active_energy_rate2(void)
{
    energy_rt_data_protocol_data_response(REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void reve_active_energy_rate3(void)
{
    energy_rt_data_protocol_data_response(REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void reve_active_energy_rate4(void)
{
    energy_rt_data_protocol_data_response(REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* �����޹� *********************/
//	�ۼ� �����޹� �ܹ�
void for_reactive_energy(void)
{
    energy_rt_data_protocol_data_response(FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹� �ܹ�
void for_reactive_energy_rate1(void)
{
    energy_rt_data_protocol_data_response(FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹� �ܹ�
void for_reactive_energy_rate2(void)
{
    energy_rt_data_protocol_data_response(FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹� �ܹ�
void for_reactive_energy_rate3(void)
{
    energy_rt_data_protocol_data_response(FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹� �ܹ�
void for_reactive_energy_rate4(void)
{
    energy_rt_data_protocol_data_response(FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* �����޹� *********************/
//	�ۼ� �����޹� �ܹ�
void reve_reactive_energy(void)
{
    energy_rt_data_protocol_data_response(REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹� �ܹ�
void reve_reactive_energy_rate1(void)
{
    energy_rt_data_protocol_data_response(REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹� �ܹ�
void reve_reactive_energy_rate2(void)
{
    energy_rt_data_protocol_data_response(REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹� �ܹ�
void reve_reactive_energy_rate3(void)
{
    energy_rt_data_protocol_data_response(REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹� �ܹ�
void reve_reactive_energy_rate4(void)
{
    energy_rt_data_protocol_data_response(REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void reactive_energy_QI(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void reactive_energy_QI_rate1(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��һ����
void reactive_energy_QI_rate2(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void reactive_energy_QI_rate3(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void reactive_energy_QI_rate4(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void reactive_energy_QII(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void reactive_energy_QII_rate1(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void reactive_energy_QII_rate2(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void reactive_energy_QII_rate3(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void reactive_energy_QII_rate4(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void reactive_energy_QIII(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void reactive_energy_QIII_rate1(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void reactive_energy_QIII_rate2(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void reactive_energy_QIII_rate3(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void reactive_energy_QIII_rate4(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}


/******************* �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void reactive_energy_QIV(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void reactive_energy_QIV_rate1(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void reactive_energy_QIV_rate2(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void reactive_energy_QIV_rate3(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void reactive_energy_QIV_rate4(void)
{
    energy_rt_data_protocol_data_response(REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}

/******************* ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_rt_data_response(  ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_rt_data_response(  ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_rt_data_response( ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_rt_data_response( ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_rt_data_response(ENERGY_RATE4);
}




/***************************** his pre1  *****************************/

/******************* pre1 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre1_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE1_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre1_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE1_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre1_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE1_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre1_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE1_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre1_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE1_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre1 �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre1_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre1_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre1_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre1_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre1_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre1 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre1_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE1_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre1_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE1_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre1_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE1_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre1_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE1_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre1_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE1_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre1 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre1_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre1_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre1_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre1_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre1_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre1 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre1_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre1_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��һ����
void his_pre1_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre1_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre1_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre1 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre1_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre1_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre1_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre1_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre1_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre1 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre1_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre1_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre1_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre1_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre1_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre1 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre1_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre1_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre1_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre1_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre1_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE1_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}



/******************* pre1  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre1_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE1_FOR_ACTIVE_ENERGY, HIS_PRE1_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre1_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE1_FOR_ACTIVE_ENERGY, HIS_PRE1_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre1_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE1_FOR_ACTIVE_ENERGY, HIS_PRE1_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre1_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE1_FOR_ACTIVE_ENERGY, HIS_PRE1_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre1_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE1_FOR_ACTIVE_ENERGY, HIS_PRE1_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}




/***************************** his pre2  *****************************/

/******************* pre2 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre2_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE2_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre2_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE2_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre2_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE2_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre2_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE2_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre2_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE2_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre2 �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre2_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre2_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre2_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre2_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre2_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre2 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre2_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE2_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre2_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE2_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre2_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE2_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre2_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE2_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre2_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE2_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre2 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre2_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre2_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre2_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre2_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre2_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre2 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre2_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre2_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��һ����
void his_pre2_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre2_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre2_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre2 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre2_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre2_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre2_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre2_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre2_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre2 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre2_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre2_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre2_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre2_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre2_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre2 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre2_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre2_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre2_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre2_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre2_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE2_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}



/******************* pre2  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre2_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE2_FOR_ACTIVE_ENERGY, HIS_PRE2_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre2_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE2_FOR_ACTIVE_ENERGY, HIS_PRE2_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre2_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE2_FOR_ACTIVE_ENERGY, HIS_PRE2_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre2_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE2_FOR_ACTIVE_ENERGY, HIS_PRE2_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre2_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE2_FOR_ACTIVE_ENERGY, HIS_PRE2_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}




/***************************** his pre3  *****************************/

/******************* pre3 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre3_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE3_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre3_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE3_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre3_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE3_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre3_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE3_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre3_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE3_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre3 �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre3_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre3_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre3_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre3_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre3_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre3 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre3_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE3_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre3_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE3_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre3_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE3_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre3_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE3_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre3_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE3_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre3 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre3_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre3_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre3_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre3_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre3_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre3 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre3_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre3_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��һ����
void his_pre3_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre3_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre3_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre3 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre3_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre3_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre3_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre3_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre3_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre3 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre3_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre3_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre3_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre3_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre3_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre3 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre3_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre3_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre3_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre3_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre3_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE3_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}



/******************* pre3  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre3_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE3_FOR_ACTIVE_ENERGY, HIS_PRE3_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre3_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE3_FOR_ACTIVE_ENERGY, HIS_PRE3_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre3_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE3_FOR_ACTIVE_ENERGY, HIS_PRE3_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre3_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE3_FOR_ACTIVE_ENERGY, HIS_PRE3_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre3_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE3_FOR_ACTIVE_ENERGY, HIS_PRE3_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}


/***************************** his pre4  *****************************/

/******************* pre4 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre4_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE4_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre4_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE4_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre4_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE4_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre4_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE4_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre4_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE4_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre4 �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre4_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre4_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre4_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre4_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre4_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre4 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre4_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE4_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre4_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE4_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre4_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE4_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre4_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE4_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre4_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE4_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre4 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre4_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre4_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre4_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre4_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre4_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre4 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre4_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre4_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��һ����
void his_pre4_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre4_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre4_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre4 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre4_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre4_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre4_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre4_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre4_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre4 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre4_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre4_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre4_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre4_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre4_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre4 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre4_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre4_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre4_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre4_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre4_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE4_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}



/******************* pre4  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre4_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE4_FOR_ACTIVE_ENERGY, HIS_PRE4_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre4_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE4_FOR_ACTIVE_ENERGY, HIS_PRE4_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre4_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE4_FOR_ACTIVE_ENERGY, HIS_PRE4_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre4_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE4_FOR_ACTIVE_ENERGY, HIS_PRE4_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre4_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE4_FOR_ACTIVE_ENERGY, HIS_PRE4_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}



/***************************** his pre5  *****************************/

/******************* pre5 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre5_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE5_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre5_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE5_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre5_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE5_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre5_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE5_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre5_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE5_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre5 �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre5_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre5_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre5_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre5_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre5_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre5 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre5_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE5_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre5_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE5_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre5_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE5_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre5_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE5_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre5_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE5_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre5 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre5_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre5_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre5_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre5_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre5_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre5 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre5_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre5_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate5 �޹��ܹ� ��һ����
void his_pre5_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre5_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre5_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre5 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre5_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre5_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre5_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre5_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre5_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre5 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre5_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre5_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre5_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre5_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre5_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre5 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre5_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre5_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre5_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre5_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre5_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE5_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}



/******************* pre5  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre5_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE5_FOR_ACTIVE_ENERGY, HIS_PRE5_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre5_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE5_FOR_ACTIVE_ENERGY, HIS_PRE5_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre5_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE5_FOR_ACTIVE_ENERGY, HIS_PRE5_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre5_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE5_FOR_ACTIVE_ENERGY, HIS_PRE5_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre5_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE5_FOR_ACTIVE_ENERGY, HIS_PRE5_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}



/***************************** his pre6  *****************************/

/******************* pre6 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre6_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE6_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre6_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE6_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre6_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE6_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre6_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE6_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre6_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE6_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre6 �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre6_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre6_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre6_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre6_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre6_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre6 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre6_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE6_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre6_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE6_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre6_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE6_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre6_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE6_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre6_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE6_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre6 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre6_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre6_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre6_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre6_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre6_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre6 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre6_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre6_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate5 �޹��ܹ� ��һ����
void his_pre6_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre6_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre6_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre6 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre6_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre6_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre6_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre6_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre6_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre6 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre6_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre6_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre6_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre6_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre6_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre6 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre6_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre6_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre6_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre6_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre6_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE6_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}



/******************* pre6  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre6_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE6_FOR_ACTIVE_ENERGY, HIS_PRE6_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre6_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE6_FOR_ACTIVE_ENERGY, HIS_PRE6_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre6_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE6_FOR_ACTIVE_ENERGY, HIS_PRE6_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre6_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE6_FOR_ACTIVE_ENERGY, HIS_PRE6_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre6_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE6_FOR_ACTIVE_ENERGY, HIS_PRE6_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}




/***************************** his pre7  *****************************/

/******************* pre7 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre7_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE7_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre7_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE7_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre7_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE7_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre7_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE7_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre7_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE7_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre7 �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre7_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre7_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre7_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre7_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre7_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre7 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre7_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE7_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre7_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE7_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre7_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE7_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre7_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE7_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre7_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE7_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre7 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre7_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre7_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre7_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre7_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre7_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre7 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre7_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre7_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate5 �޹��ܹ� ��һ����
void his_pre7_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre7_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre7_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre7 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre7_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre7_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre7_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre7_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre7_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre7 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre7_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre7_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre7_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre7_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre7_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre7 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre7_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre7_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre7_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre7_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre7_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE7_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}


/******************* pre7  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre7_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE7_FOR_ACTIVE_ENERGY, HIS_PRE7_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre7_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE7_FOR_ACTIVE_ENERGY, HIS_PRE7_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre7_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE7_FOR_ACTIVE_ENERGY, HIS_PRE7_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre7_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE7_FOR_ACTIVE_ENERGY, HIS_PRE7_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre7_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE7_FOR_ACTIVE_ENERGY, HIS_PRE7_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}




/***************************** his pre8  *****************************/

/******************* pre8 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre8_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE8_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre8_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE8_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre8_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE8_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre8_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE8_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre8_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE8_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre8 �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre8_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre8_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre8_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre8_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre8_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre8 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre8_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE8_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre8_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE8_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre8_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE8_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre8_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE8_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre8_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE8_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre8 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre8_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre8_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre8_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre8_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre8_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre8 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre8_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre8_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate5 �޹��ܹ� ��һ����
void his_pre8_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre8_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre8_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre8 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre8_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre8_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre8_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre8_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre8_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre8 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre8_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre8_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre8_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre8_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre8_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre8 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre8_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre8_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre8_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre8_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre8_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE8_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}


/******************* pre8  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre8_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE8_FOR_ACTIVE_ENERGY, HIS_PRE8_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre8_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE8_FOR_ACTIVE_ENERGY, HIS_PRE8_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre8_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE8_FOR_ACTIVE_ENERGY, HIS_PRE8_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre8_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE8_FOR_ACTIVE_ENERGY, HIS_PRE8_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre8_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE8_FOR_ACTIVE_ENERGY, HIS_PRE8_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}




/***************************** his pre9  *****************************/

/******************* pre9 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre9_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE9_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre9_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE9_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre9_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE9_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre9_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE9_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre9_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE9_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre9 �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre9_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre9_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre9_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre9_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre9_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre9 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre9_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE9_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre9_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE9_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre9_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE9_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre9_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE9_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre9_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE9_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre9 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre9_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre9_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre9_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre9_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre9_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre9 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre9_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre9_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate5 �޹��ܹ� ��һ����
void his_pre9_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre9_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre9_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre9 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre9_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre9_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre9_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre9_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre9_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre9 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre9_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre9_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre9_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre9_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre9_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre9 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre9_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre9_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre9_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre9_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre9_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE9_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}


/******************* pre9  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre9_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE9_FOR_ACTIVE_ENERGY, HIS_PRE9_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre9_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE9_FOR_ACTIVE_ENERGY, HIS_PRE9_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre9_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE9_FOR_ACTIVE_ENERGY, HIS_PRE9_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre9_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE9_FOR_ACTIVE_ENERGY, HIS_PRE9_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre9_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE9_FOR_ACTIVE_ENERGY, HIS_PRE9_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}




/***************************** his pre10  *****************************/

/******************* pre10 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre10_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE10_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre10_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE10_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre10_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE10_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre10_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE10_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre10_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE10_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre10 �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre10_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre10_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre10_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre10_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre10_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre10 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre10_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE10_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre10_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE10_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre10_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE10_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre10_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE10_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre10_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE10_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre10 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre10_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre10_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre10_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre10_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre10_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre10 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre10_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre10_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate5 �޹��ܹ� ��һ����
void his_pre10_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre10_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre10_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre10 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre10_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre10_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre10_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre10_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre10_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre10 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre10_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre10_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre10_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre10_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre10_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre10 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre10_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre10_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre10_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre10_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre10_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE10_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}


/******************* pre10  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre10_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE10_FOR_ACTIVE_ENERGY, HIS_PRE10_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre10_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE10_FOR_ACTIVE_ENERGY, HIS_PRE10_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre10_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE10_FOR_ACTIVE_ENERGY, HIS_PRE10_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre10_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE10_FOR_ACTIVE_ENERGY, HIS_PRE10_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre10_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE10_FOR_ACTIVE_ENERGY, HIS_PRE10_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}




/***************************** his pre11  *****************************/

/******************* pre11 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre11_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE11_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre11_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE11_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre11_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE11_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre11_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE11_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre11_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE11_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre11  �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre11_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre11_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre11_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre11_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre11_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre11 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre11_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE11_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre11_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE11_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre11_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE11_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre11_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE11_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre11_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE11_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre11 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre11_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre11_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre11_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre11_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre11_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre11 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre11_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre11_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate5 �޹��ܹ� ��һ����
void his_pre11_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre11_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre11_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre11 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre11_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre11_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre11_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre11_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre11_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre11 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre11_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre11_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre11_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre11_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre11_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre11 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre11_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre11_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre11_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre11_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre11_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE11_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}


/******************* pre11  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre11_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE11_FOR_ACTIVE_ENERGY, HIS_PRE11_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre11_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE11_FOR_ACTIVE_ENERGY, HIS_PRE11_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre11_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE11_FOR_ACTIVE_ENERGY, HIS_PRE11_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre11_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE11_FOR_ACTIVE_ENERGY, HIS_PRE11_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre11_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE11_FOR_ACTIVE_ENERGY, HIS_PRE11_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}






/***************************** his pre12  *****************************/

/******************* pre12 �����й����� *********************/
//�ۼ� �����й� �ܹ�
void his_pre12_for_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE12_FOR_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й� �ܹ�
void his_pre12_for_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE12_FOR_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й� �ܹ�
void his_pre12_for_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE12_FOR_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й� �ܹ�
void his_pre12_for_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE12_FOR_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й� �ܹ�
void his_pre12_for_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE12_FOR_ACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre12  �����й����� *********************/

//�ۼ� �����й����� �ܹ�
void his_pre12_reve_active_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REVE_ACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����й����� �ܹ�
void his_pre12_reve_active_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REVE_ACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����й����� �ܹ�
void his_pre12_reve_active_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REVE_ACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����й����� �ܹ�
void his_pre12_reve_active_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REVE_ACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����й����� �ܹ�
void his_pre12_reve_active_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REVE_ACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre12 �����޹����� *********************/
//�ۼ� �����޹����� �ܹ�
void his_pre12_for_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE12_FOR_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre12_for_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE12_FOR_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre12_for_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE12_FOR_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre12_for_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE12_FOR_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre12_for_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE12_FOR_REACTIVE_ENERGY, ENERGY_RATE4);
}



/******************* pre12 �����޹����� *********************/
//	�ۼ� �����޹����� �ܹ�
void his_pre12_reve_reactive_energy(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REVE_REACTIVE_ENERGY, ENERGY_ALL);
}

// rate1 �����޹����� �ܹ�
void his_pre12_reve_reactive_energy_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REVE_REACTIVE_ENERGY, ENERGY_RATE1);
}

// rate2 �����޹����� �ܹ�
void his_pre12_reve_reactive_energy_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REVE_REACTIVE_ENERGY, ENERGY_RATE2);
}

// rate3 �����޹����� �ܹ�
void his_pre12_reve_reactive_energy_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REVE_REACTIVE_ENERGY, ENERGY_RATE3);
}

// rate4 �����޹����� �ܹ�
void his_pre12_reve_reactive_energy_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REVE_REACTIVE_ENERGY, ENERGY_RATE4);
}


/******************* pre12 �޹��ܹ� ��һ���� *********************/
//	�ۼ� �޹��ܹ� ��һ����
void his_pre12_reactive_energy_QI(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QI, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��һ����
void his_pre12_reactive_energy_QI_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QI, ENERGY_RATE1);
}

// rate5 �޹��ܹ� ��һ����
void his_pre12_reactive_energy_QI_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QI, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��һ����
void his_pre12_reactive_energy_QI_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QI, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��һ����
void his_pre12_reactive_energy_QI_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QI, ENERGY_RATE4);
}


/******************* pre12 �޹��ܹ� �ڶ����� *********************/
//	�ۼ� �޹��ܹ� �ڶ�����
void his_pre12_reactive_energy_QII(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QII, ENERGY_ALL);
}

// rate1 �޹��ܹ� �ڶ�����
void his_pre12_reactive_energy_QII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� �ڶ�����
void his_pre12_reactive_energy_QII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� �ڶ�����
void his_pre12_reactive_energy_QII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� �ڶ�����
void his_pre12_reactive_energy_QII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QII, ENERGY_RATE4);
}


/******************* pre12 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre12_reactive_energy_QIII(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QIII, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre12_reactive_energy_QIII_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QIII, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre12_reactive_energy_QIII_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QIII, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre12_reactive_energy_QIII_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QIII, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre12_reactive_energy_QIII_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QIII, ENERGY_RATE4);
}



/******************* pre12 �޹��ܹ� �������� *********************/
//	�ۼ� �޹��ܹ� ��������
void his_pre12_reactive_energy_QIV(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QIV, ENERGY_ALL);
}

// rate1 �޹��ܹ� ��������
void his_pre12_reactive_energy_QIV_rate1(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QIV, ENERGY_RATE1);
}

// rate2 �޹��ܹ� ��������
void his_pre12_reactive_energy_QIV_rate2(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QIV, ENERGY_RATE2);
}

// rate3 �޹��ܹ� ��������
void his_pre12_reactive_energy_QIV_rate3(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QIV, ENERGY_RATE3);
}

// rate4 �޹��ܹ� ��������
void his_pre12_reactive_energy_QIV_rate4(void)
{
    energy_data_protocol_data_response(HIS_PRE12_REACTIVE_ENERGY_QIV, ENERGY_RATE4);
}


/******************* pre12  ���� + �����й� �ܹ�	 *********************/

//	�ۼ� ����+ �����й� �ܹ�
void his_pre12_active_energy_two_direct_combine_total(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE12_FOR_ACTIVE_ENERGY, HIS_PRE12_REVE_ACTIVE_ENERGY,
            ENERGY_ALL);
}

// rate1 ���� + ���� �й� �ܹ�
void his_pre12_active_energy_two_direct_combine_total_rate1(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE12_FOR_ACTIVE_ENERGY, HIS_PRE12_REVE_ACTIVE_ENERGY,
            ENERGY_RATE1);
}

// rate2 ���� + ���� �й� �ܹ�
void his_pre12_active_energy_two_direct_combine_total_rate2(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE12_FOR_ACTIVE_ENERGY, HIS_PRE12_REVE_ACTIVE_ENERGY,
            ENERGY_RATE2);
}

// rate3 ���� + ���� �й� �ܹ�
void his_pre12_active_energy_two_direct_combine_total_rate3(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE12_FOR_ACTIVE_ENERGY, HIS_PRE12_REVE_ACTIVE_ENERGY,
            ENERGY_RATE3);
}

// rate4 ���� + ���� �й� �ܹ�
void his_pre12_active_energy_two_direct_combine_total_rate4(void)
{
    combine_total_active_energy_protocol_data_response(HIS_PRE12_FOR_ACTIVE_ENERGY, HIS_PRE12_REVE_ACTIVE_ENERGY,
            ENERGY_RATE4);
}


/**********************************************************************
**����ԭ��:	void max_demand_data_update(void)
**��������:	����������ݸ�������Ĳ������и���
**��ڲ���:	forword_phase:	������
						active_power : �й�����
						reactive_power: �޹�����
**����   ��type   0���ȴ��洢��1�������洢
**���ڲ���:	��
************************************************************************/
static ENERGY_ALL_4RATE_DATA_T energy_positive_active = {0};  // �õ������ݽṹ��
static ENERGY_ALL_4RATE_DATA_T energy_positive_reactive = {0};  // �õ������ݽṹ��
static ENERGY_ALL_4RATE_DATA_T energy_opositive_active = {0};  // �õ������ݽṹ��
static ENERGY_ALL_4RATE_DATA_T energy_opositive_reactive = {0};  // �õ������ݽṹ��
static ENERGY_ALL_4RATE_DATA_T QI_reactive_energy = {0};  // �õ������ݽṹ��
static ENERGY_ALL_4RATE_DATA_T QII_reactive_energy = {0};  // �õ������ݽṹ��
static ENERGY_ALL_4RATE_DATA_T QIII_reactive_energy = {0};  // �õ������ݽṹ��
static ENERGY_ALL_4RATE_DATA_T QIV_reactive_energy = {0};  // �õ������ݽṹ��
float_t energy_update_value = 0.10;//��0.10KWH�����һ������ 

void energy_data_update(uint8_t forword_phase,  float_t  active_energy, float_t reactive_energy,uint8_t type)
{
	
						if(is_screen_full == 1){//��Ļ���������
								memset(&energy_positive_active,0,sizeof(energy_positive_active));
								memset(&energy_positive_reactive,0,sizeof(energy_positive_reactive));
								memset(&energy_opositive_active,0,sizeof(energy_opositive_active));
								memset(&energy_opositive_reactive,0,sizeof(energy_opositive_reactive));
							
								memset(&QI_reactive_energy,0,sizeof(QI_reactive_energy));
								memset(&QII_reactive_energy,0,sizeof(QII_reactive_energy));
							  memset(&QIII_reactive_energy,0,sizeof(QIII_reactive_energy));
							  memset(&QIV_reactive_energy,0,sizeof(QIV_reactive_energy));
							
								is_screen_full = 0;//�������¼�
						
						}
            if (forword_phase) {
                WDT_Clear();
								if((active_energy - energy_positive_active.energy_total) >= energy_update_value || type == 1){//�����й� 
							 
										/***************   �����й�    ****************/
									energy_positive_active.energy_total = active_energy;
									energy_positive_active.energy_rate2 = EM_DATA.positive_active_rate2_power;
									energy_positive_active.energy_rate3 = EM_DATA.positive_active_rate3_power;
									energy_positive_active.energy_rate4 = EM_DATA.positive_active_rate4_power;
									energy_positive_active.energy_rate1 = EM_DATA.positive_active_rate1_power;
								 
									// ���� �����й�
									DataLayer_operation_use_param(MAINDATA_WRITE, FOR_ACTIVE_ENERGY, &energy_positive_active);
									
								}
                WDT_Clear();
                if((reactive_energy - energy_positive_reactive.energy_total)>=energy_update_value  || type == 1){//�����޹�
									/***************   �޹�    ****************/
									energy_positive_reactive.energy_total = reactive_energy;
									energy_positive_reactive.energy_rate2 = EM_DATA.positive_reactive_rate2_power;
									energy_positive_reactive.energy_rate3 = EM_DATA.positive_reactive_rate3_power;
									energy_positive_reactive.energy_rate4 = EM_DATA.positive_reactive_rate4_power;
									energy_positive_reactive.energy_rate1 = EM_DATA.positive_reactive_rate1_power;
									DataLayer_operation_use_param(MAINDATA_WRITE, FOR_REACTIVE_ENERGY, &energy_positive_reactive);
									
									//��һ����
									if((EM_DATA.reactive_energy_QI_total_power-QI_reactive_energy.energy_total)>=energy_update_value  || type == 1)
									{
										  
									    QI_reactive_energy.energy_total = EM_DATA.reactive_energy_QI_total_power;
											QI_reactive_energy.energy_rate2 = EM_DATA.reactive_energy_QI_rate2_power;
											QI_reactive_energy.energy_rate3 = EM_DATA.reactive_energy_QI_rate3_power;
											QI_reactive_energy.energy_rate4 = EM_DATA.reactive_energy_QI_rate4_power;
											QI_reactive_energy.energy_rate1 = EM_DATA.reactive_energy_QI_rate1_power;
											DataLayer_operation_use_param(MAINDATA_WRITE, REACTIVE_ENERGY_QI, &QI_reactive_energy);
									}
									//�ڶ�
									if((EM_DATA.reactive_energy_QII_total_power-QII_reactive_energy.energy_total)>=energy_update_value  || type == 1)
									{
										  
									    QII_reactive_energy.energy_total = EM_DATA.reactive_energy_QII_total_power;
											QII_reactive_energy.energy_rate2 = EM_DATA.reactive_energy_QII_rate2_power;
											QII_reactive_energy.energy_rate3 = EM_DATA.reactive_energy_QII_rate3_power;
											QII_reactive_energy.energy_rate4 = EM_DATA.reactive_energy_QII_rate4_power;
											QII_reactive_energy.energy_rate1 = EM_DATA.reactive_energy_QII_rate1_power;
											DataLayer_operation_use_param(MAINDATA_WRITE, REACTIVE_ENERGY_QII, &QII_reactive_energy);
									}
									if((EM_DATA.reactive_energy_QIII_total_power- QIII_reactive_energy.energy_total)>=energy_update_value  || type == 1)
									{
										  
									    QIII_reactive_energy.energy_total = EM_DATA.reactive_energy_QIII_total_power;
											QIII_reactive_energy.energy_rate2 = EM_DATA.reactive_energy_QIII_rate2_power;
											QIII_reactive_energy.energy_rate3 = EM_DATA.reactive_energy_QIII_rate3_power;
											QIII_reactive_energy.energy_rate4 = EM_DATA.reactive_energy_QIII_rate4_power;
											QIII_reactive_energy.energy_rate1 = EM_DATA.reactive_energy_QIII_rate1_power;
											DataLayer_operation_use_param(MAINDATA_WRITE, REACTIVE_ENERGY_QIII, &QIII_reactive_energy);
									}
									if((EM_DATA.reactive_energy_QIV_total_power-QIV_reactive_energy.energy_total)>=energy_update_value  || type == 1)
									{
										  
									    QIV_reactive_energy.energy_total = EM_DATA.reactive_energy_QIV_total_power;
											QIV_reactive_energy.energy_rate2 = EM_DATA.reactive_energy_QIV_rate2_power;
											QIV_reactive_energy.energy_rate3 = EM_DATA.reactive_energy_QIV_rate3_power;
											QIV_reactive_energy.energy_rate4 = EM_DATA.reactive_energy_QIV_rate4_power;
											QIV_reactive_energy.energy_rate1 = EM_DATA.reactive_energy_QIV_rate1_power;
											DataLayer_operation_use_param(MAINDATA_WRITE, REACTIVE_ENERGY_QIV, &QIV_reactive_energy);
									}
									
									

								}

								
            } else {	
                 WDT_Clear();
								if((active_energy - energy_opositive_active.energy_total) >= energy_update_value  || type == 1){//�����й�
									 
//									  Delay_ms(5);
//							     log_print(0X05,"energy_active.energy_total: %.2f\r\n",energy_active.energy_total);
										    /***************   �����й�    ****************/
										energy_opositive_active.energy_total = active_energy;
										energy_opositive_active.energy_rate2 = EM_DATA.opositive_active_rate2_power;
									 
										energy_opositive_active.energy_rate3 = EM_DATA.opositive_active_rate3_power;
									 
										energy_opositive_active.energy_rate4 = EM_DATA.opositive_active_rate4_power;
					 
										energy_opositive_active.energy_rate1 = EM_DATA.opositive_active_rate1_power;
										
									// ���� �����й��������
									DataLayer_operation_use_param(MAINDATA_WRITE,REVE_ACTIVE_ENERGY, &energy_opositive_active);
							
								}
                

               if((reactive_energy - energy_opositive_reactive.energy_total) >= energy_update_value  || type == 1){//�����޹�
									/***************   �����޹�    ****************/
									energy_opositive_reactive.energy_total = reactive_energy;
                
                    energy_opositive_reactive.energy_rate2 = EM_DATA.opositive_reactive_rate2_power;
                    
                    energy_opositive_reactive.energy_rate3 = EM_DATA.opositive_reactive_rate3_power;
                   
                    energy_opositive_reactive.energy_rate4 = EM_DATA.opositive_reactive_rate4_power;
                    
                    energy_opositive_reactive.energy_rate1 = EM_DATA.opositive_reactive_rate1_power;
                   
									  DataLayer_operation_use_param(MAINDATA_WRITE, REVE_REACTIVE_ENERGY, &energy_opositive_reactive);
						
							}
							 WDT_Clear();
							//��һ����
									if((EM_DATA.reactive_energy_QI_total_power-QI_reactive_energy.energy_total)>=energy_update_value  || type == 1)
									{
										  
									    QI_reactive_energy.energy_total = EM_DATA.reactive_energy_QI_total_power;
											QI_reactive_energy.energy_rate2 = EM_DATA.reactive_energy_QI_rate2_power;
											QI_reactive_energy.energy_rate3 = EM_DATA.reactive_energy_QI_rate3_power;
											QI_reactive_energy.energy_rate4 = EM_DATA.reactive_energy_QI_rate4_power;
											QI_reactive_energy.energy_rate1 = EM_DATA.reactive_energy_QI_rate1_power;
											DataLayer_operation_use_param(MAINDATA_WRITE, REACTIVE_ENERGY_QI, &QI_reactive_energy);
									}
									//�ڶ�
									if((EM_DATA.reactive_energy_QII_total_power-QII_reactive_energy.energy_total)>=energy_update_value  || type == 1)
									{
										  
									    QII_reactive_energy.energy_total = EM_DATA.reactive_energy_QII_total_power;
											QII_reactive_energy.energy_rate2 = EM_DATA.reactive_energy_QII_rate2_power;
											QII_reactive_energy.energy_rate3 = EM_DATA.reactive_energy_QII_rate3_power;
											QII_reactive_energy.energy_rate4 = EM_DATA.reactive_energy_QII_rate4_power;
											QII_reactive_energy.energy_rate1 = EM_DATA.reactive_energy_QII_rate1_power;
											DataLayer_operation_use_param(MAINDATA_WRITE, REACTIVE_ENERGY_QII, &QII_reactive_energy);
									}
									if((EM_DATA.reactive_energy_QIII_total_power- QIII_reactive_energy.energy_total)>=energy_update_value  || type == 1)
									{
										  
									    QIII_reactive_energy.energy_total = EM_DATA.reactive_energy_QIII_total_power;
											QIII_reactive_energy.energy_rate2 = EM_DATA.reactive_energy_QIII_rate2_power;
											QIII_reactive_energy.energy_rate3 = EM_DATA.reactive_energy_QIII_rate3_power;
											QIII_reactive_energy.energy_rate4 = EM_DATA.reactive_energy_QIII_rate4_power;
											QIII_reactive_energy.energy_rate1 = EM_DATA.reactive_energy_QIII_rate1_power;
											DataLayer_operation_use_param(MAINDATA_WRITE, REACTIVE_ENERGY_QIII, &QIII_reactive_energy);
									}
									if((EM_DATA.reactive_energy_QIV_total_power-QIV_reactive_energy.energy_total)>=energy_update_value  || type == 1)
									{
										  
									    QIV_reactive_energy.energy_total = EM_DATA.reactive_energy_QIV_total_power;
											QIV_reactive_energy.energy_rate2 = EM_DATA.reactive_energy_QIV_rate2_power;
											QIV_reactive_energy.energy_rate3 = EM_DATA.reactive_energy_QIV_rate3_power;
											QIV_reactive_energy.energy_rate4 = EM_DATA.reactive_energy_QIV_rate4_power;
											QIV_reactive_energy.energy_rate1 = EM_DATA.reactive_energy_QIV_rate1_power;
											DataLayer_operation_use_param(MAINDATA_WRITE, REACTIVE_ENERGY_QIV, &QIV_reactive_energy);
									}
									
                

                
     }

}


void his_energy_update(void)
{
		 static uint32_t last_month = 0; // �ϸ���
		 ENERGY_ALL_4RATE_DATA_T energy_premonth_total = {0};  // 	���������ܵ��õ������ݽṹ��
		 ENERGY_ALL_4RATE_DATA_T energy_premonth_energy = {0};  // �����õ������ݽṹ��
		 ENERGY_ALL_4RATE_DATA_T energy = {0};  // ����
		 float_t pre_month_energy = 0.0;
		 
		if (last_month == 0) {	// �ϸ���ʱ������
        last_month =  rTime.Month;
    }
//		 Delay_ms(5);
//		 log_print(0X05,"last_month: %d\r\n",last_month);
//		 Delay_ms(5);
//		 log_print(0X05,"rTime.Month: %d\r\n",rTime.Month);
		if( last_month != rTime.Month )
		{	 // ����ÿ���µĵ�һ����Ҫ������ʷ��energy����
			
			last_month = rTime.Month;
			
			
			for(int i = HIS_PRE11_REACTIVE_ENERGY_QIV ; i >= HIS_PRE1_FOR_ACTIVE_ENERGY ; i--)
			{	
				// ��ȡָ��������
				DataLayer_operation_use_param(MAINDATA_READ, i, &energy);
				// ����ƫ�ƴ洢
				DataLayer_operation_use_param(MAINDATA_WRITE, i + 8, &energy);
				WDT_Clear();
				
			}
			
			// �洢���µ�����
			for(int i = HIS_PRE_MONTH_TOTAL_FOR_ACTIVE_ENERGY ; i <= HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIV; i++ )
			{
					WDT_Clear();

										
					switch (i)
					{
						// �����й�
						case HIS_PRE_MONTH_TOTAL_FOR_ACTIVE_ENERGY:
							// ��ȡ�������¶�Ӧ�ĵ�������
							memset( &energy_premonth_total , 0, sizeof(energy_premonth_total));
							memset( &energy_premonth_energy , 0, sizeof(energy_premonth_energy));
							DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE_MONTH_TOTAL_FOR_ACTIVE_ENERGY, &energy_premonth_total);

							energy_premonth_energy.energy_total = 	EM_DATA.positive_active_total_power - energy_premonth_total.energy_total;
							energy_premonth_energy.energy_rate1 = 	EM_DATA.positive_active_rate1_power - energy_premonth_total.energy_rate1;
							energy_premonth_energy.energy_rate2 = 	EM_DATA.positive_active_rate2_power - energy_premonth_total.energy_rate2;
							energy_premonth_energy.energy_rate3 = 	EM_DATA.positive_active_rate3_power - energy_premonth_total.energy_rate3;
							energy_premonth_energy.energy_rate4 = 	EM_DATA.positive_active_rate4_power - energy_premonth_total.energy_rate4;
							// �����ϸ������ĵ���
							DataLayer_operation_use_param(MAINDATA_WRITE, HIS_PRE1_FOR_ACTIVE_ENERGY , &energy_premonth_energy);
							
							// ������ʷ��ֹ�ϸ��µ������й��ܵ���
							energy_premonth_total.energy_total = EM_DATA.positive_active_total_power;
							energy_premonth_total.energy_rate1 = EM_DATA.positive_active_rate1_power;
							energy_premonth_total.energy_rate2 = EM_DATA.positive_active_rate2_power;
							energy_premonth_total.energy_rate3 = EM_DATA.positive_active_rate3_power;
							energy_premonth_total.energy_rate4 = EM_DATA.positive_active_rate4_power;
						
							DataLayer_operation_use_param(MAINDATA_WRITE,HIS_PRE_MONTH_TOTAL_FOR_ACTIVE_ENERGY, &energy_premonth_total);
						
							break;
						// �����й�
						case HIS_PRE_MONTH_TOTAL_REVE_ACTIVE_ENERGY:

							// ��ȡ�������¶�Ӧ�ĵ�������
							memset( &energy_premonth_total , 0, sizeof(energy_premonth_total));
							memset( &energy_premonth_energy , 0, sizeof(energy_premonth_energy));
							// ��ȡ�����й��ۼ�
							DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE_MONTH_TOTAL_REVE_ACTIVE_ENERGY, &energy_premonth_total);
								
							Delay_ms(5);
						
							
							energy_premonth_energy.energy_total = 	EM_DATA.opositive_active_total_power - energy_premonth_total.energy_total;
							energy_premonth_energy.energy_rate1 = 	EM_DATA.opositive_active_rate1_power - energy_premonth_total.energy_rate1;
							energy_premonth_energy.energy_rate2 = 	EM_DATA.opositive_active_rate2_power - energy_premonth_total.energy_rate2;
							energy_premonth_energy.energy_rate3 = 	EM_DATA.opositive_active_rate3_power - energy_premonth_total.energy_rate3;
							energy_premonth_energy.energy_rate4 = 	EM_DATA.opositive_active_rate4_power - energy_premonth_total.energy_rate4;
							
							// �����ϸ������ĵ���
							DataLayer_operation_use_param(MAINDATA_WRITE, HIS_PRE1_REVE_ACTIVE_ENERGY , &energy_premonth_energy);

							// ������ʷ��ֹ�ϸ��µķ����й��ܵ���
							energy_premonth_total.energy_total = EM_DATA.opositive_active_total_power;
							energy_premonth_total.energy_rate1 = EM_DATA.opositive_active_rate1_power;
							energy_premonth_total.energy_rate2 = EM_DATA.opositive_active_rate2_power;
							energy_premonth_total.energy_rate3 = EM_DATA.opositive_active_rate3_power;
							energy_premonth_total.energy_rate4 = EM_DATA.opositive_active_rate4_power;
							DataLayer_operation_use_param(MAINDATA_WRITE,HIS_PRE_MONTH_TOTAL_REVE_ACTIVE_ENERGY, &energy_premonth_total);
							break;
						
						// �����޹�
						case HIS_PRE_MONTH_TOTAL_FOR_REACTIVE_ENERGY:
							// ��ȡ�������¶�Ӧ�ĵ�������
							memset( &energy_premonth_total , 0, sizeof(energy_premonth_total));
							memset( &energy_premonth_energy , 0, sizeof(energy_premonth_energy));
						
							// ��ȡ�����޹��ۼ�
							DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE_MONTH_TOTAL_FOR_REACTIVE_ENERGY, &energy_premonth_total);
				
							energy_premonth_energy.energy_total = 	EM_DATA.positive_reactive_total_power - energy_premonth_total.energy_total;
							energy_premonth_energy.energy_rate1 = 	EM_DATA.positive_reactive_rate1_power - energy_premonth_total.energy_rate1;
							energy_premonth_energy.energy_rate2 = 	EM_DATA.positive_reactive_rate2_power - energy_premonth_total.energy_rate2;
							energy_premonth_energy.energy_rate3 = 	EM_DATA.positive_reactive_rate3_power - energy_premonth_total.energy_rate3;
							energy_premonth_energy.energy_rate4 = 	EM_DATA.positive_reactive_rate4_power - energy_premonth_total.energy_rate4;
							// �����ϸ������ĵ���
							DataLayer_operation_use_param(MAINDATA_WRITE, HIS_PRE1_FOR_REACTIVE_ENERGY , &energy_premonth_energy);
							// ������ʷ��ֹ�ϸ��µ������޹��ܵ���
							energy_premonth_total.energy_total = EM_DATA.positive_reactive_total_power;
							energy_premonth_total.energy_rate1 = EM_DATA.positive_reactive_rate1_power;
							energy_premonth_total.energy_rate2 = EM_DATA.positive_reactive_rate2_power;
							energy_premonth_total.energy_rate3 = EM_DATA.positive_reactive_rate3_power;
							energy_premonth_total.energy_rate4 = EM_DATA.positive_reactive_rate4_power;
							DataLayer_operation_use_param(MAINDATA_WRITE,HIS_PRE_MONTH_TOTAL_FOR_REACTIVE_ENERGY, &energy_premonth_total);
											
							break;
						// �����޹�
						case HIS_PRE_MONTH_TOTAL_REVE_REACTIVE_ENERGY:
	
							// ��ȡ�������¶�Ӧ�ĵ�������
							memset( &energy_premonth_total , 0, sizeof(energy_premonth_total));
							memset( &energy_premonth_energy , 0, sizeof(energy_premonth_energy));						
							// ��ȡ�����޹��ۼ�
							DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE_MONTH_TOTAL_REVE_REACTIVE_ENERGY, &energy_premonth_total);

							energy_premonth_energy.energy_total = 	EM_DATA.opositive_reactive_total_power - energy_premonth_total.energy_total;
							energy_premonth_energy.energy_rate1 = 	EM_DATA.opositive_reactive_rate1_power - energy_premonth_total.energy_rate1;
							energy_premonth_energy.energy_rate2 = 	EM_DATA.opositive_reactive_rate2_power - energy_premonth_total.energy_rate2;
							energy_premonth_energy.energy_rate3 = 	EM_DATA.opositive_reactive_rate3_power - energy_premonth_total.energy_rate3;
							energy_premonth_energy.energy_rate4 = 	EM_DATA.opositive_reactive_rate4_power - energy_premonth_total.energy_rate4;
							// �����ϸ������ĵ���
							DataLayer_operation_use_param(MAINDATA_WRITE, HIS_PRE1_REVE_REACTIVE_ENERGY , &energy_premonth_energy);
							// ������ʷ��ֹ�ϸ��µķ����й��ܵ���
							energy_premonth_total.energy_total = EM_DATA.opositive_reactive_total_power;
							energy_premonth_total.energy_rate1 = EM_DATA.opositive_reactive_rate1_power;
							energy_premonth_total.energy_rate2 = EM_DATA.opositive_reactive_rate2_power;
							energy_premonth_total.energy_rate3 = EM_DATA.opositive_reactive_rate3_power;
							energy_premonth_total.energy_rate4 = EM_DATA.opositive_reactive_rate4_power;
							DataLayer_operation_use_param(MAINDATA_WRITE,HIS_PRE_MONTH_TOTAL_REVE_REACTIVE_ENERGY, &energy_premonth_total);

							break;
							
						 case HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QI:
	
							// ��ȡ�������¶�Ӧ�ĵ�������
							memset( &energy_premonth_total , 0, sizeof(energy_premonth_total));
							memset( &energy_premonth_energy , 0, sizeof(energy_premonth_energy));						
							// QI�޹��ۼ�
							DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QI, &energy_premonth_total);

							energy_premonth_energy.energy_total = 	EM_DATA.reactive_energy_QI_total_power - energy_premonth_total.energy_total;
							energy_premonth_energy.energy_rate1 = 	EM_DATA.reactive_energy_QI_rate1_power - energy_premonth_total.energy_rate1;
							energy_premonth_energy.energy_rate2 = 	EM_DATA.reactive_energy_QI_rate2_power - energy_premonth_total.energy_rate2;
							energy_premonth_energy.energy_rate3 = 	EM_DATA.reactive_energy_QI_rate3_power - energy_premonth_total.energy_rate3;
							energy_premonth_energy.energy_rate4 = 	EM_DATA.reactive_energy_QI_rate4_power - energy_premonth_total.energy_rate4;
							// �����ϸ������ĵ���
							DataLayer_operation_use_param(MAINDATA_WRITE, HIS_PRE1_REACTIVE_ENERGY_QI , &energy_premonth_energy);
							// ������ʷ��ֹ�ϸ��µķ����й��ܵ���
							energy_premonth_total.energy_total = EM_DATA.reactive_energy_QI_total_power;
							energy_premonth_total.energy_rate1 = EM_DATA.reactive_energy_QI_rate1_power;
							energy_premonth_total.energy_rate2 = EM_DATA.reactive_energy_QI_rate2_power;
							energy_premonth_total.energy_rate3 = EM_DATA.reactive_energy_QI_rate3_power;
							energy_premonth_total.energy_rate4 = EM_DATA.reactive_energy_QI_rate4_power;
							DataLayer_operation_use_param(MAINDATA_WRITE,HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QI, &energy_premonth_total);

							break;
							
							case HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QII:
	
							// ��ȡ�������¶�Ӧ�ĵ�������
							memset( &energy_premonth_total , 0, sizeof(energy_premonth_total));
							memset( &energy_premonth_energy , 0, sizeof(energy_premonth_energy));						
							// QII�޹��ۼ�
							DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QII, &energy_premonth_total);

							energy_premonth_energy.energy_total = 	EM_DATA.reactive_energy_QII_total_power - energy_premonth_total.energy_total;
							energy_premonth_energy.energy_rate1 = 	EM_DATA.reactive_energy_QII_rate1_power - energy_premonth_total.energy_rate1;
							energy_premonth_energy.energy_rate2 = 	EM_DATA.reactive_energy_QII_rate2_power - energy_premonth_total.energy_rate2;
							energy_premonth_energy.energy_rate3 = 	EM_DATA.reactive_energy_QII_rate3_power - energy_premonth_total.energy_rate3;
							energy_premonth_energy.energy_rate4 = 	EM_DATA.reactive_energy_QII_rate4_power - energy_premonth_total.energy_rate4;
							// �����ϸ������ĵ���
							DataLayer_operation_use_param(MAINDATA_WRITE, HIS_PRE1_REACTIVE_ENERGY_QII , &energy_premonth_energy);
							// ������ʷ��ֹ�ϸ��µķ����й��ܵ���
							energy_premonth_total.energy_total = EM_DATA.reactive_energy_QII_total_power;
							energy_premonth_total.energy_rate1 = EM_DATA.reactive_energy_QII_rate1_power;
							energy_premonth_total.energy_rate2 = EM_DATA.reactive_energy_QII_rate2_power;
							energy_premonth_total.energy_rate3 = EM_DATA.reactive_energy_QII_rate3_power;
							energy_premonth_total.energy_rate4 = EM_DATA.reactive_energy_QII_rate4_power;
							DataLayer_operation_use_param(MAINDATA_WRITE,HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QII, &energy_premonth_total);

							break;
							
							case HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIII:
	
							// ��ȡ�������¶�Ӧ�ĵ�������
							memset( &energy_premonth_total , 0, sizeof(energy_premonth_total));
							memset( &energy_premonth_energy , 0, sizeof(energy_premonth_energy));						
							// QIII�޹��ۼ�
							DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIII, &energy_premonth_total);

							energy_premonth_energy.energy_total = 	EM_DATA.reactive_energy_QIII_total_power - energy_premonth_total.energy_total;
							energy_premonth_energy.energy_rate1 = 	EM_DATA.reactive_energy_QIII_rate1_power - energy_premonth_total.energy_rate1;
							energy_premonth_energy.energy_rate2 = 	EM_DATA.reactive_energy_QIII_rate2_power - energy_premonth_total.energy_rate2;
							energy_premonth_energy.energy_rate3 = 	EM_DATA.reactive_energy_QIII_rate3_power - energy_premonth_total.energy_rate3;
							energy_premonth_energy.energy_rate4 = 	EM_DATA.reactive_energy_QIII_rate4_power - energy_premonth_total.energy_rate4;
							// �����ϸ������ĵ���
							DataLayer_operation_use_param(MAINDATA_WRITE, HIS_PRE1_REACTIVE_ENERGY_QIII , &energy_premonth_energy);
							// ������ʷ��ֹ�ϸ��µķ����й��ܵ���
							energy_premonth_total.energy_total = EM_DATA.reactive_energy_QIII_total_power;
							energy_premonth_total.energy_rate1 = EM_DATA.reactive_energy_QIII_rate1_power;
							energy_premonth_total.energy_rate2 = EM_DATA.reactive_energy_QIII_rate2_power;
							energy_premonth_total.energy_rate3 = EM_DATA.reactive_energy_QIII_rate3_power;
							energy_premonth_total.energy_rate4 = EM_DATA.reactive_energy_QIII_rate4_power;
							DataLayer_operation_use_param(MAINDATA_WRITE,HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIII, &energy_premonth_total);

							break;
							
							case HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIV:
	
							// ��ȡ�������¶�Ӧ�ĵ�������
							memset( &energy_premonth_total , 0, sizeof(energy_premonth_total));
							memset( &energy_premonth_energy , 0, sizeof(energy_premonth_energy));						
							// QIV�޹��ۼ�
							DataLayer_operation_use_param(MAINDATA_READ, HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIV, &energy_premonth_total);

							energy_premonth_energy.energy_total = 	EM_DATA.reactive_energy_QIV_total_power - energy_premonth_total.energy_total;
							energy_premonth_energy.energy_rate1 = 	EM_DATA.reactive_energy_QIV_rate1_power - energy_premonth_total.energy_rate1;
							energy_premonth_energy.energy_rate2 = 	EM_DATA.reactive_energy_QIV_rate2_power - energy_premonth_total.energy_rate2;
							energy_premonth_energy.energy_rate3 = 	EM_DATA.reactive_energy_QIV_rate3_power - energy_premonth_total.energy_rate3;
							energy_premonth_energy.energy_rate4 = 	EM_DATA.reactive_energy_QIV_rate4_power - energy_premonth_total.energy_rate4;
							// �����ϸ������ĵ���
							DataLayer_operation_use_param(MAINDATA_WRITE, HIS_PRE1_REACTIVE_ENERGY_QIV , &energy_premonth_energy);
							// ������ʷ��ֹ�ϸ��µķ����й��ܵ���
							energy_premonth_total.energy_total = EM_DATA.reactive_energy_QIV_total_power;
							energy_premonth_total.energy_rate1 = EM_DATA.reactive_energy_QIV_rate1_power;
							energy_premonth_total.energy_rate2 = EM_DATA.reactive_energy_QIV_rate2_power;
							energy_premonth_total.energy_rate3 = EM_DATA.reactive_energy_QIV_rate3_power;
							energy_premonth_total.energy_rate4 = EM_DATA.reactive_energy_QIV_rate4_power;
							DataLayer_operation_use_param(MAINDATA_WRITE,HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIV, &energy_premonth_total);

							break;
							
							
						default:							
							break;
						
					}
			}
		
		}
}


// �����ʷenergy�ۼ�
void clear_energy_data(void)
{
    // ����
    ENERGY_ALL_4RATE_DATA_T clear_data = {0};

    for (int i = FOR_ACTIVE_ENERGY ; i <= HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIV ; i++) {
        DataLayer_operation_use_param(MAINDATA_WRITE,  i, &clear_data);
        WDT_Clear();
    }
}
















