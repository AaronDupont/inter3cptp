/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■em.c
****摘    要：■计量模块
******************************************************************************************************/
#include "three_pha_em.h"
//em_Pulse_t em_Pulse={0};
em_config_t em_config = {0};
//em_Pulse_history_t em_Pulse_history={0};
uint32_t write_em_time = 0;
S_RacCtrl gs_RacCtrl;  // 定义全局变量
S_RacPhy gs_RacPhy;     // 定义全局变量
three_phase_process_t three_phase_process = three_phase_data_read; //三相电表处理流程

uint8_t only_APhy_flag = 0; //A相
uint8_t only_BPhy_flag = 0; //B相
uint8_t only_CPhy_flag = 0; //C相
uint8_t only_DPhy_flag = 1; //D相
uint8_t ABCPhy_flag = 0; //合元
uint8_t APhy_power_flag = 1; //A相有电，0无电压和电流状态
uint8_t BPhy_power_flag = 1; //B相有电，0无电压和电流状态
uint8_t CPhy_power_flag = 1; //C相有电，0无电压和电流状态
uint8_t DPhy_power_flag = 1; //零线有电，0无电压和电流状态
uint8_t guc_ReadingABC_Flg; //正在读有效值数据期间标志
uint8_t three_phase_angle_flag;//UI角标志位

uint8_t flgEtPara_InitA = 0; //A相
uint8_t flgEtPara_InitB = 0; //B相
uint8_t flgEtPara_InitC = 0; //C相
extern volatile uint16_t gui_alert_report_Event;

int calendar_setting(uint8_t * data)
{

    int num_hex_values = sizeof(data) / sizeof(data[0]);
    char chars[num_hex_values + 1]; // 为字符串留一个额外的位置来存放字符串终止符 '\0'

    // 转换为字符
    for (int i = 0; i < num_hex_values; i++)
    {
        chars[i] = data[i];
    }

    chars[num_hex_values] = '\0'; // 添加字符串终止符


    // 将字符转换为16进制数
    unsigned int hex_result;
    sscanf(chars, "%X", &hex_result);



    // 将16进制数转换为十进制数
    int decimal_result = hex_result;

    return	decimal_result;
}


void current_reversal_start(void)
{
    //....................旁路时间数据存储(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_power_quality_index); //读出索引值

    if(MainData.power_quality_index.power_quality_index_sum > 51)
    {
        // 如果多了， 总条数 + 1 ， 满了不执行
        MainData.power_quality_index.power_quality_index_sum = 0;
        MainData.power_quality_index.power_quality_index = 0;
    }

    if(MainData.power_quality_index.power_quality_index == 50)
    {
        // 如果条数是50 ， index恢复0 ， sum = 51
        MainData.power_quality_index.power_quality_index = 0;
        MainData.power_quality_index.power_quality_index_sum = 51;
    }

    // 加之前， index + 1
    MainData.power_quality_index.power_quality_index++;

    if(MainData.power_quality_index.power_quality_index_sum < 51)
    {
        // 如果没满， 总条数 + 1 ， 满了不执行
        MainData.power_quality_index.power_quality_index_sum++;
    }



    // 容器
    power_quality_log_data_t  power_quality_log_posite;

    // 计算协议时间
    transfer_time_2_str();

    // 旁路数据
    uint8_t bypass_evevt_start_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB1,
                                           tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0x35, 0x42
                                          };


    memcpy(power_quality_log_posite.power_quality_log_data, &bypass_evevt_start_date[0], 26); //写



    power_quality_store_data_write_to_eeprom(MainData.power_quality_index.power_quality_index, (uint8_t*)&power_quality_log_posite, 26);//存储数据

    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality_index); //存储长度
}


void current_reversal_over(void)
{
    //....................旁路时间数据存储(fraud detection log)........................................
    DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_power_quality_index); //读出索引值

    if(MainData.power_quality_index.power_quality_index_sum > 51)
    {
        // 如果多了， 总条数 + 1 ， 满了不执行
        MainData.power_quality_index.power_quality_index_sum = 0;
        MainData.power_quality_index.power_quality_index = 0;
    }

    if(MainData.power_quality_index.power_quality_index == 50)
    {
        // 如果条数是50 ， index恢复0 ， sum = 51
        MainData.power_quality_index.power_quality_index = 0;
        MainData.power_quality_index.power_quality_index_sum = 51;
    }

    // 加之前， index + 1
    MainData.power_quality_index.power_quality_index++;

    if(MainData.power_quality_index.power_quality_index_sum < 51)
    {
        // 如果没满， 总条数 + 1 ， 满了不执行
        MainData.power_quality_index.power_quality_index_sum++;
    }



    // 容器
    power_quality_log_data_t  power_quality_log_posite;

    // 计算协议时间
    transfer_time_2_str();

    // 旁路数据
    uint8_t bypass_evevt_start_date[26] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0xB1,
                                           tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0xB7, 0xB8, 0x30, 0x30, 0xC6, 0x44
                                          };


    memcpy(power_quality_log_posite.power_quality_log_data, &bypass_evevt_start_date[0], 26); //写



    power_quality_store_data_write_to_eeprom(MainData.power_quality_index.power_quality_index, (uint8_t*)&power_quality_log_posite, 26);//存储数据

    DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality_index); //存储长度

}



uint8_t current_reversal_start_flag = 1;
uint8_t current_reversal_end_flag = 0;
uint8_t direct_resersal = 0;
uint8_t direct_forward = 0;
void current_reversal_detection(void)
{
    //if(((EM_VALUE.A_Phase_parameter.a_active_powerfactor<-0.1)||(EM_VALUE.B_Phase_parameter.b_active_powerfactor<-0.1)||(EM_VALUE.C_Phase_parameter.c_active_powerfactor<-0.1))&&(current_reversal_start_flag==1))
    if((em_register.A_phase_power.am_diretct == 0 || em_register.B_phase_power.am_diretct == 0 || em_register.C_phase_power.am_diretct == 0) && (current_reversal_start_flag == 1))
    {
        direct_resersal++;

        if(direct_resersal >= 5) //累计判断 大于等于5次则判断为反向
        {
            direct_resersal = 0;
            current_reversal_start();
            current_reversal_start_flag = 0;
            current_reversal_end_flag = 1;
            gui_alert_report_Event |= FLAG_ALERT_REVERSE;
        }


    }

    //if(((EM_VALUE.A_Phase_parameter.a_active_powerfactor>0.1)||(EM_VALUE.B_Phase_parameter.b_active_powerfactor>0.1)||(EM_VALUE.C_Phase_parameter.c_active_powerfactor>0.1))&&(current_reversal_end_flag==1))
    if((em_register.A_phase_power.am_diretct == 1 || em_register.B_phase_power.am_diretct == 1 || em_register.C_phase_power.am_diretct == 1) && (current_reversal_end_flag == 1))
    {
        direct_forward++;

        if(direct_forward >= 5) //累计判断 大于等于5次则判断为正向
        {
            direct_forward = 0;
            current_reversal_over();
            current_reversal_start_flag = 1;
            current_reversal_end_flag = 0;
            gui_alert_report_Event &= ~FLAG_ALERT_REVERSE;
        }

    }
}





uint8_t setting_day_flag = 1;
int Tariff;



uint8_t forword_phase;
void three_pha_max_demad(void) //最大需量
{
    if((EM_VALUE.A_Phase_parameter.a_active_powerfactor > 0.1) || (EM_VALUE.B_Phase_parameter.b_active_powerfactor > 0.1) || (EM_VALUE.C_Phase_parameter.c_active_powerfactor > 0.1)
            || (EM_VALUE.A_Phase_parameter.a_reactive_powerfactor > 0.1) || (EM_VALUE.B_Phase_parameter.b_reactive_powerfactor > 0.1) || (EM_VALUE.C_Phase_parameter.c_reactive_powerfactor > 0.1))
    {
        forword_phase = 1;

        if((((EM_VALUE.A_Phase_parameter.Pa > 10) && 	(EM_VALUE.A_Phase_parameter.Pa < 99999999)) || ((EM_VALUE.A_Phase_parameter.Qa > 10) && (EM_VALUE.A_Phase_parameter.Qa < 99999999)))
                || (((EM_VALUE.B_Phase_parameter.Pb > 10)  && 	(EM_VALUE.B_Phase_parameter.Pb < 99999999)) || ((EM_VALUE.B_Phase_parameter.Qb > 10) && (EM_VALUE.B_Phase_parameter.Qb < 99999999)))
                || (((EM_VALUE.C_Phase_parameter.Pc > 10)  && 	(EM_VALUE.C_Phase_parameter.Pc < 99999999)) || ((EM_VALUE.C_Phase_parameter.Qc > 10) && (EM_VALUE.C_Phase_parameter.Qc < 99999999))))
        {
            //log_print2(0X05,"AAAAAAAAAAAAAAA");
            EM_VALUE.active_max_demand = (EM_VALUE.A_Phase_parameter.Pa > EM_VALUE.B_Phase_parameter.Pb) ? ((EM_VALUE.A_Phase_parameter.Pa > EM_VALUE.C_Phase_parameter.Pc) ? EM_VALUE.A_Phase_parameter.Pa : EM_VALUE.C_Phase_parameter.Pc) : ((EM_VALUE.B_Phase_parameter.Pb > EM_VALUE.C_Phase_parameter.Pc) ? EM_VALUE.B_Phase_parameter.Pb : EM_VALUE.C_Phase_parameter.Pc);
            EM_VALUE.reactive_max_demand = (EM_VALUE.A_Phase_parameter.Qa > EM_VALUE.B_Phase_parameter.Qb) ? ((EM_VALUE.A_Phase_parameter.Qa > EM_VALUE.C_Phase_parameter.Qc) ? EM_VALUE.A_Phase_parameter.Qa : EM_VALUE.C_Phase_parameter.Qc) : ((EM_VALUE.B_Phase_parameter.Qb > EM_VALUE.C_Phase_parameter.Qc) ? EM_VALUE.B_Phase_parameter.Qb : EM_VALUE.C_Phase_parameter.Qc);

            max_demand_data_update(forword_phase, EM_VALUE.active_max_demand, EM_VALUE.reactive_max_demand);
////									log_print2(0X05,"A1: %.3f,%.3f,%.3f",EM_VALUE.A_Phase_parameter.Pa,EM_VALUE.B_Phase_parameter.Pb,EM_VALUE.C_Phase_parameter.Pc);
////						      log_print2(0X05,"Q1: %.3f,%.3f,%.3f",EM_VALUE.A_Phase_parameter.Qa,EM_VALUE.B_Phase_parameter.Qb,EM_VALUE.C_Phase_parameter.Qc);
////

        }

    }
    else
    {
        forword_phase = 0;

        if((((EM_VALUE.A_Phase_parameter.Pa > 10) && 	(EM_VALUE.A_Phase_parameter.Pa < 99999999)) || ((EM_VALUE.A_Phase_parameter.Qa > 10) && (EM_VALUE.A_Phase_parameter.Qa < 99999999)))
                || (((EM_VALUE.B_Phase_parameter.Pb > 10)  && 	(EM_VALUE.B_Phase_parameter.Pb < 99999999)) || ((EM_VALUE.B_Phase_parameter.Qb > 10) && (EM_VALUE.B_Phase_parameter.Qb < 99999999)))
                || (((EM_VALUE.C_Phase_parameter.Pc > 10)  && 	(EM_VALUE.C_Phase_parameter.Pc < 99999999)) || ((EM_VALUE.C_Phase_parameter.Qc > 10) && (EM_VALUE.C_Phase_parameter.Qc < 99999999))))
        {

            EM_VALUE.active_max_demand = (EM_VALUE.A_Phase_parameter.Pa > EM_VALUE.B_Phase_parameter.Pb) ? ((EM_VALUE.A_Phase_parameter.Pa > EM_VALUE.C_Phase_parameter.Pc) ? EM_VALUE.A_Phase_parameter.Pa : EM_VALUE.C_Phase_parameter.Pc) : ((EM_VALUE.B_Phase_parameter.Pb > EM_VALUE.C_Phase_parameter.Pc) ? EM_VALUE.B_Phase_parameter.Pb : EM_VALUE.C_Phase_parameter.Pc);
            EM_VALUE.reactive_max_demand = (EM_VALUE.A_Phase_parameter.Qa > EM_VALUE.B_Phase_parameter.Qb) ? ((EM_VALUE.A_Phase_parameter.Qa > EM_VALUE.C_Phase_parameter.Qc) ? EM_VALUE.A_Phase_parameter.Qa : EM_VALUE.C_Phase_parameter.Qc) : ((EM_VALUE.B_Phase_parameter.Qb > EM_VALUE.C_Phase_parameter.Qc) ? EM_VALUE.B_Phase_parameter.Qb : EM_VALUE.C_Phase_parameter.Qc);

            max_demand_data_update(forword_phase, EM_VALUE.active_max_demand, EM_VALUE.reactive_max_demand);
            //log_print2(0X05,"-A1: %.3f,%.3f",EM_VALUE.A_Phase_parameter.Pa,EM_VALUE.A_Phase_parameter.Qa);


        }

    }


}

//save_type:0  等待存储，1：立即存储
uint8_t forword_phase = 1;
void three_pha_energy(uint8_t save_type)
{
    if((EM_VALUE.A_Phase_parameter.a_active_powerfactor > 0.1) || (EM_VALUE.B_Phase_parameter.b_active_powerfactor > 0.1) || (EM_VALUE.C_Phase_parameter.c_active_powerfactor > 0.1)
            || (EM_VALUE.A_Phase_parameter.a_reactive_powerfactor > 0.1) || (EM_VALUE.B_Phase_parameter.b_reactive_powerfactor > 0.1) || (EM_VALUE.C_Phase_parameter.c_reactive_powerfactor > 0.1))
    {
        forword_phase = 1;
        energy_data_update(forword_phase, EM_DATA.positive_active_total_power, EM_DATA.positive_reactive_total_power, save_type);
    }
    else
    {
        forword_phase = 0;
        energy_data_update(forword_phase, EM_DATA.opositive_active_total_power, EM_DATA.opositive_reactive_total_power, save_type);

    }


    his_energy_update();	// 历史energy保存

}


/**********************************************************************
**函数原型:	int32_t bm_to_ym(int32_t bm)
**函数作用:	补码转原码（绝对值）
**入口参数:	int32_t bm  补码
**出口参数:	int32_t ym  原码
**备    注:	无
************************************************************************/
int32_t bm_to_ym(int32_t bm) // 补码转原码
{
    int32_t ym, res;
    res = (bm & 0x80000000);

    if (res) // 负数
    {
        ym = ~bm; // 符号位不变去绝对值计算
        ym += 1;

    }
    else // 正数
    {
        ym = bm;
    }

    return ym;
}
/**********************************************************************
**函数原型:	void em_checkdata_init(void)
**函数作用:	电表校标参数初始化
**入口参数:	无
**出口参数:	无
**备    注:	无
************************************************************************/
void em_checkdata_init()
{
    /************************校表寄存器清零********************************/
    memset(&EM_CHECK, 0, sizeof(EM_CHECK));
    /************************有效值误差值清零********************************/
    memset(&EM_VALUE, 0, sizeof(EM_CHECK));
}
/**********************************************************************
**函数原型:	void em_ctrl_set(void)
**函数作用:	计算单位电压电流功率的寄存机值
**入口参数:	无
**出口参数:	无
**备    注:	intput_v intput_Ia intput_Ib为单片机引脚输入的电压
			电压： 0.066×8×825272641/220 = 1980654;
						电流 A：0.00125×32×825272641/5 = 4621526；
						电流 B：0.01×4×825272641/5 = 6602181；
						功率 A：0.066×8×0.000875×32×634300460/(220×5)=8525;
						功率 B：0.066×8×0.01×4×634300460/(220×5)=12178;
************************************************************************/

/*
#define rated_voltage  220  //220V

#define start_current   0.01
#define rated_current   5
#define manganin_resistance   170   //锰铜阻值 250  微欧
#define transformer_parameter  2  //互感器参数 2ma
#define Pulse_constant   32
*/
void em_ctrl_set()
{
    /*电压采样使用的是 5×220kΩ+360Ω的分压电路*/
    em_config.intput_v = ((float_t)rated_voltage * 360) / (1100360); 	//0.0719764440728489//电压采样

    /*A 路电流采样使用 170μΩ锰铜，B 路电流采样用的是 5(60)A 2.5mA 的 CT 线圈*/
    //em_config.intput_Ia = ((float_t)manganin_resistance * (float_t)rated_current) / 1000000;
    em_config.intput_Ia = ((float_t)transformer_parameter * (resistor_parameter*2)) / 1000;
    // em_config.intput_Ib = ((float_t)transformer_parameter * (2 + 2)) / 1000;           // 0.008

    em_config.ratio_volt = (em_config.intput_v * 1 * 919495302)/ rated_voltage;
    em_config.ratio_IA = (em_config.intput_Ia * 4 * 919495302) / (float_t)rated_current;

    // em_config.ratio_IB = (em_config.intput_Ib * 4 * 825272641) / (float_t)rated_current ;

    em_config.ratio_PA = (em_config.intput_v * em_config.intput_Ia * 4 * 1 * 709441000)/ (float_t)(rated_voltage * rated_current);

    // em_config.ratio_PB = (em_config.intput_v * em_config.intput_Ib * 8 * 4 * 634300460) / (float_t)(rated_voltage * rated_current);

    em_config.start_threshold = ((1800000) / ((Pulse_constant) * (start_current / rated_current) * rated_voltage * rated_current * 4)) * 2048;

    em_config.Pulse_threshold = ((em_config.intput_v * em_config.intput_Ia * 4 * 1 * 634300460) / (float_t)(rated_voltage * rated_current) / (float_t)(Pulse_constant * 16384)) * 2048 * 1800000 ; //67983992  //74732126 




    //em_config.Pulse_threshold = 70649323;
    //	log_print(0X05,"em_config.intput_v: %.3f",em_config.intput_v);
    //	log_print(0X05,"em_config.intput_Ia: %.3f",em_config.intput_Ia);
    //	log_print(0X05,"em_config.intput_Ib: %.3f",em_config.intput_Ib);
    //	log_print(0X05,"em_config.ratio_volt:  %d",em_config.ratio_volt);
    //	log_print(0X05,"em_config.ratio_IA:  %d",em_config.ratio_IA);
    //	log_print(0X05,"em_config.ratio_IB:  %d",em_config.ratio_IB);
    //	log_print(0X05,"em_config.ratio_PA:  %d",em_config.ratio_PA);
    //	log_print(0X05,"em_config.ratio_PB:  %d",em_config.ratio_PB);
    //	log_print(0X05,"em_config.start_threshold:  %d",em_config.start_threshold);
    //	log_print(0X05,"em_config.Pulse_threshold:  %d",em_config.Pulse_threshold);
}





/**********************************************************************
**函数原型:	void em_Set_checksum(void)
**函数作用:	校验和计算与写入
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
//void em_Set_checksum()
//{
//	uint8_t i;
//	uint32_t temp, checksum;
//	/* Set checksum */
//	checksum = 0;
//	for (i = 0; i < 8; i++)
//	{
//		if (EM_ReadReg(i, &temp))
//		{
//			log_print(LL_ALL, "Failed to read %x\r\n", i);
//		}
//		checksum += temp;
//	}
//	for (i = 0x25; i < 0x3b; i++)
//	{
//		if (EM_ReadReg(i, &temp))
//		{
//			log_print(LL_ALL, "Failed to read %x\r\n", i);
//		}
//		checksum += temp;
//	}
//	for (i = 0x55; i < 0x61; i++)
//	{
//		if (EM_ReadReg(i, &temp))

//		{
//			log_print(LL_ALL, "Failed to read %x\r\n", i);
//		}
//		checksum += temp;
//	}
//	checksum = 0xffffffff - checksum;
//	Delay_ms(10);
//	if (EM_WriteReg(EM_CFG_CKSUM, checksum))
//	{
//		log_print(LL_ALL, "Failed to read a register of the EM_CFG_CKSUM \r\n");
//	}
//}
/**********************************************************************
**函数原型:	float_t em_error_compute(float_t value_n,float_t value)
**函数作用:	计算误差值
**入口参数:	float_t value_n  额定值
			float_t value    有效值
**出口参数:	float_t E        误差值
**备    注:
************************************************************************/
float_t em_error_compute(float_t value_n, float_t value)
{
    float_t E = 0;
    E = (value - value_n) / value_n;
    return E;
}
/**********************************************************************
**函数原型:	float_t em_ratioerror_compute(float_t E, int32_t em_check)
**函数作用:	计算校正寄存器值
**入口参数:	float_t E           误差值
			float_t em_check    历史校正寄存器补码
**出口参数:	float_t S           校正寄存器补码
**备    注:
************************************************************************/
float_t em_ratioerror_compute(float_t E, int32_t em_check) // 计算比差值
{
    float_t S = 0;
    S = (2147483648 * ((1 / (1 + E)) - 1)) + (em_check * (1 / (1 + E)));//2147483648：2的31次方
    return S;
}


enum
{
    Rac_Idle = 0,
    Rac_Send,
    Rac_Rev,
    Rac_WaitPro,
    Rac_Done

};



/**********************************************************************
**函数原型:	void Uart5_Transmit(void)
**函数作用:	向计量芯片发送数据
**备    注:
************************************************************************/
void Uart5_Transmit(void)
{
    uint8_t i;

    //guc_DyUart4Over = Const_DyUart4Over;//端口超时保护
    if(gs_RacCtrl.ucStatus == Rac_Send)
    {
        if(gs_RacCtrl.ucSendPoint < gs_RacCtrl.ucSendLen)
        {
            UART5->DATA = gs_RacCtrl.sen_Buf[gs_RacCtrl.ucSendPoint++];//发送数据
        }
        else
        {
            gs_RacCtrl.ucStatus = Rac_Rev; //接收这完成，变更为接收状态
        }
    }
}



/**********************************************************************
**函数原型:	void Uart5_Receive(void)
**函数作用:	计量芯片接收中断
**备    注:
************************************************************************/
void Uart5_Receive(void)
{
    if (gs_RacCtrl.ucStatus == Rac_Rev)
    {
        if (gs_RacCtrl.ucRevPoint < gs_RacCtrl.ucRevLen)
        {
            //接收中
            if (gs_RacCtrl.ucRevPoint == 0)
            {
                memset(gs_RacCtrl.rev_Buf, 0, sizeof(gs_RacCtrl.rev_Buf));

                if(UART5->DATA == 0x7D)
                {
                    gs_RacCtrl.rev_Buf[gs_RacCtrl.ucRevPoint++] = UART5->DATA;
                }
            }
            else
            {
                gs_RacCtrl.rev_Buf[gs_RacCtrl.ucRevPoint++] = UART5->DATA;

                if(gs_RacCtrl.ucRevPoint == gs_RacCtrl.ucRevLen) //接收完成
                {
                    gs_RacCtrl.ucStatus = Rac_WaitPro;
                }
            }

        }
    }
}
/*=========================================================================================\n
* @function_name: WriteRaccoon
* @function_file: Raccoon.h
* @描述: 向raccoon发送数据
*
*
* @参数:
* @param:Data  写入数据
*               字节1：帧头0xFE    字节2：高4位地址高4bit，低4位控制
*               字节3：地址低8bit  字节4~7：数据   字节8：校验
* @param:addr  写入地址
* 控制
* @返回:
* @return: uint8_t
* @作者:   lwb (2013-07-04)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:  hjj
* @修改内容: 添加Raccoon物理地址，三相表一共使用3个Raccoon
* @param:Phyadd Raccoon地址

===========================================================================================*/

void ReadRaccoonInt(uint16_t Addr, uint8_t num, uint8_t Phyadd)
{
    uint8_t i;

    //组包发送数据到计量模块
    gs_RacCtrl.sen_Buf[0] = 0x7d;
    gs_RacCtrl.sen_Buf[1] = (uint8_t)((Addr & 0x0f00) >> 4) + RacRead; //V9240没有片选地址，默认0；zyj 11.4
    gs_RacCtrl.sen_Buf[2] = (uint8_t)(Addr & 0x00ff);

    gs_RacCtrl.sen_Buf[3] = num;                   //num：需要读取多少字的内容
    gs_RacCtrl.sen_Buf[4] = 0;
    gs_RacCtrl.sen_Buf[5] = 0;
    gs_RacCtrl.sen_Buf[6] = 0;
    gs_RacCtrl.sen_Buf[7] = 0;                    //sum 清零

    for(i = 0; i < 7; i++)
    {
        gs_RacCtrl.sen_Buf[7] += gs_RacCtrl.sen_Buf[i];
    }

    gs_RacCtrl.sen_Buf[7]  = ~gs_RacCtrl.sen_Buf[7];
    gs_RacCtrl.sen_Buf[7]  = gs_RacCtrl.sen_Buf[7] + 0x33;

    switch(Phyadd)          //GPIO控制V9240通信 开启 zyj 11.4
    {
        case APhy:
            PHACtrlEnable();  //开启A相通道
            break;

        case BPhy:
            PHBCtrlEnable();  //开启B相通道
            break;

        case CPhy:
            PHCCtrlEnable();  //开启C相通道
            break;

        case DPhy:
            PHDCtrlEnable();  //开启D相通道
            break;
    }

    gs_RacCtrl.ucStatus = Rac_Send;     //进入发送状态
    gs_RacCtrl.ucSendLen = 8;
    gs_RacCtrl.ucSendPoint = 0;
    gs_RacCtrl.ucRevLen = (num * 4) +4;
    gs_RacCtrl.ucRevPoint = 0;

    gs_RacPhy.uc_Phystat = Phyadd;
    gs_RacPhy.uc_Sendstat = true;
    gs_RacPhy.uc_Uartstat |= flgEtreadint;
    Uart5_Transmit();   //将组的包通过串口5发送数据

    //log_print2(0X05,"2:%d\r\n",uw_Delay_Pha_1ms);
    //Delay_ms(100);
    uw_Delay_Pha_1ms = 300;//超时300MS

//    switch(Phyadd)          //GPIO控制V9240通信 关闭 zyj 11.4
//    {
//      case APhy:
//          PHACtrlDisable();  //关闭A相通道
//          break;
//      case BPhy:
//
//          PHBCtrlDisable();   //关闭B相通道
//          break;
//      case CPhy:
//
//          PHCCtrlDisable();  //关闭C相通道
//          break;
//			case DPhy:
//
//          PHDCtrlDisable();  //关闭D相通道
//          break;
//    }
}


///*=========================================================================================\n
//* @function_name: void RaccoonPHACtrlDisable(uint8_t Phyadd)
//* @function_file: Raccoon.c
//* @描述: 关闭对应相位的采集通道
//* @作者:
//===========================================================================================*/
//void RaccoonPHACtrlDisable(uint8_t Phyadd){
//	switch(Phyadd)          //GPIO控制V9240通信 关闭 zyj 11.4
//    {
//      case APhy:
//          PHACtrlDisable();  //关闭A相通道
//          break;
//      case BPhy:
//
//          PHBCtrlDisable();   //关闭B相通道
//          break;
//      case CPhy:
//
//          PHCCtrlDisable();  //关闭C相通道
//          break;
//			case DPhy:
//
//          PHDCtrlDisable();  //关闭D相通道
//          break;
//    }

//}

uint8_t  WriteRaccoon(uint32_t Data, uint16_t Addr, uint8_t Phyadd)
{
    uint8_t i;
    volatile uint8_t ucSum;
    //...........................串口组包................................
    gs_RacCtrl.sen_Buf[0] = 0x7D;
    gs_RacCtrl.sen_Buf[1] = (uint8_t)((Addr & 0x0f00) >> 4) + RacWrite; //V9240没有片选地址，默认0；zyj 11.4
    gs_RacCtrl.sen_Buf[2] = (uint8_t)(Addr & 0x00ff);

    gs_RacCtrl.sen_Buf[3] = (uint8_t)(Data & 0x000000ff);
    gs_RacCtrl.sen_Buf[4] = (uint8_t)((Data & 0x0000ff00) >> 8);
    gs_RacCtrl.sen_Buf[5] = (uint8_t)((Data & 0x00ff0000) >> 16);
    gs_RacCtrl.sen_Buf[6] = (uint8_t)((Data & 0xff000000) >> 24);
    //计算校验和
    gs_RacCtrl.sen_Buf[7] =  gs_RacCtrl.sen_Buf[0];

    for(i = 1; i < 7; i++)
    {
        gs_RacCtrl.sen_Buf[7] += gs_RacCtrl.sen_Buf[i];
    }

    gs_RacCtrl.sen_Buf[7]  = ~gs_RacCtrl.sen_Buf[7];
    gs_RacCtrl.sen_Buf[7]  = gs_RacCtrl.sen_Buf[7] + 0x33;


    switch(Phyadd)          //GPIO控制V9240通信 开启 zyj 11.4
    {
        case APhy:
            PHACtrlEnable(); //打开A相通道  不使能将接收不到计量芯片发的数据
            break;

        case BPhy:
            PHBCtrlEnable();   //打开B相通道
            break;

        case CPhy:
            PHCCtrlEnable();  //打开C相通道
            break;

        case DPhy:
            PHDCtrlEnable();  //打开C相通道
            break;
    }

    gs_RacCtrl.ucStatus = Rac_Send;     //进入发送状态
    gs_RacCtrl.ucSendLen = 8;
    gs_RacCtrl.ucSendPoint = 0;
    gs_RacCtrl.ucRevLen = 4;
    gs_RacCtrl.ucRevPoint = 0;
    gs_RacPhy.uc_Uartstat |= flgEtwrite;

    Uart5_Transmit(); //通过串口5发送组包数据
    Delay_ms(35);  //延时的目的是确保gs_RacCtrl.rev_Buf接收完计量芯片发送的数据，不延时会导致gs_RacCtrl.rev_Buf为空，即没有接收到数据

    gs_RacPhy.uc_Uartstat &= ~flgEtwrite;
    ucSum = 0;

    for(i = 0; i < 3; i++)
    {
        ucSum += gs_RacCtrl.rev_Buf[i];
    }

    ucSum = ~ucSum;
    ucSum += 0x33;
    //Delay_ms(5);

    switch(Phyadd)          //GPIO控制V9240通信 关闭 zyj 11.4
    {
        case APhy:
            PHACtrlDisable();  //关闭A通道
            break;

        case BPhy:
            PHBCtrlDisable();  //关闭B通道
            break;

        case CPhy:
            PHCCtrlDisable();  //关闭C通道
            break;

        case DPhy:
            PHDCtrlDisable();  //关闭C通道
            break;

    }

    if(gs_RacCtrl.rev_Buf[3] == ucSum) //校验返回数据
    {
        //log_print2(0X05,"Write:true,%02x,%02x\r\n",Phyadd,Addr);
        return true;
    }
    else
    {
        // uart1_sendbuf(gs_RacCtrl.rev_Buf,4);
        //log_print2(0X05,"write:false,%02x,%02x\r\n",Phyadd,Addr);
        return false;
    }

}




uint16_t const  RegAddr[] =
{

    SysCtrl,     //系统配置寄存器
    BPFPARA,     //带通滤波器系数寄存器

    UC,        //全波电压有效值比差寄存器
    IAC,       //全波电流有效值比差寄存器
    PAC,        //全波有功功率比差寄存器
    PADCC,      //全波有功功率二次补偿值寄存器
    QADCC,      //全波无功功率二次补偿值寄存器

};

/*=========================================================================================\n
* @function_name: RecoverBPFPARA_Value
* @描述: 上电恢复带通滤波器系数值
*
* @参数:
*
* @返回:
* @return: void
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
void RecoverBPFPARA_Value(void)
{
    gs_BPFPARA_Value.BPFPARA_Value[0] = BPFPARA_ValueDef; //A相参数
    gs_BPFPARA_Value.BPFPARA_Value[1] = BPFPARA_ValueDef; //B相参数
    gs_BPFPARA_Value.BPFPARA_Value[2] = BPFPARA_ValueDef; //C相参数
    gs_BPFPARA_Value.BPFPARA_Value[3] = BPFPARA_ValueDef; //D相参数
}

/*=========================================================================================\n
* @function_name: UpdateRaccoonPara
* @function_file: Raccoon.c
* @描述: 该函数的主要功能是更新电表参数，使用UpdateRaccoonPara 函数将新的参数写入到相应的寄存器中
* @作者:
===========================================================================================*/

S_BPFPARA_Value gs_BPFPARA_Value;
uint8_t three_pha[4] = {0x00, 0x04, 0x08, 0x10};        //00：A相  04：B相  08：C相
const uint32_t SysCtrl_Value[] = {SysCtrl_ValueA, SysCtrl_ValueB, SysCtrl_ValueC, SysCtrl_ValueD};
/* 
更新计量参数芯片校表参数
*/
uint8_t UpdateRaccoonPara(void)
{
    uint8_t i, j, tmp;
    uint32_t ucSum = 0;
    uint32_t err_count = 0;//失败统计
    int32_t *ul_pRacReg;

    for(j = 0; j < 4; j++) //外层 for 循环遍历 j，表示处理三个不同的相（如 A 相、B 相、C 相）
    {
        ucSum = 0;
        WDT_Clear();

        for(i = 0; i < 7; i++) //内层 for 循环遍历寄存器地址 RegAddr
        {
            WDT_Clear();
            //log_print2(0X05,"i:%d",i);
            /*
              i=0 系统控制寄存器      i=1 带通滤波器
              i=2 电压有效值比差校正  i=3 电流有效值比差寄存器
            		    i=4 有功功率比差寄存器  i=5 有功功率二次补偿寄存器
              i=6 无功功率二次补偿寄存器
              switch (1) 有功功率角差 (2) 电流有效值小信号二次补偿
                                                     					       */

            if(i < 2)  //SysCtrl, BPFPARA
            {
                if( i == 0) //SysCtrl
                {
                    tmp = WriteRaccoon(SysCtrl_Value[j], RegAddr[i], three_pha[j]); //系统控制寄存器

                    if(tmp == false) //如果写入失败（tmp == false），则重试一次
                    {
                        tmp = WriteRaccoon(SysCtrl_Value[j], RegAddr[i], three_pha[j]);
                    }

                    ucSum += SysCtrl_Value[j];
                    WDT_Clear();
                }
                else     //BPFPARA
                {
                    tmp = WriteRaccoon(gs_BPFPARA_Value.BPFPARA_Value[j], RegAddr[i], three_pha[j]); //带通滤波器

                    if(tmp == false)
                    {

                        tmp = WriteRaccoon(gs_BPFPARA_Value.BPFPARA_Value[j], RegAddr[i], three_pha[j]);

                    }

                    ucSum += gs_BPFPARA_Value.BPFPARA_Value[j];
                    WDT_Clear();
                }
            }
            else
            {
                if(i == 2)
                {
                    switch(three_pha[j])   //RacUC,RacIAC,RacPAC,RacPADCC,RacQADCC
                    {

                        case APhy:
                            ul_pRacReg = (int32_t*)&EM_CHECK.A_phase_error_correct.Va_value;
                            break;

                        case BPhy:
                            ul_pRacReg = (int32_t*)&EM_CHECK.B_phase_error_correct.Vb_value;
                            break;

                        case CPhy:
                            ul_pRacReg = (int32_t*)&EM_CHECK.C_phase_error_correct.Vc_value;
                            break;

                        case DPhy:
                            ul_pRacReg = (int32_t*)&EM_CHECK.D_phase_error_correct.Vd_value;
                            break;
                    }

                }

                if(i == 4) //RacPAC
                {
//											  if(EM_CHECK.A_phase_error_correct.Pa_activepower == 0){//初始化
//													EM_CHECK.A_phase_error_correct.Pa_activepower = (int32_t)em_ratioerror_compute(0.006, 0);
//													//log_print2(0X05,"ul_pRacReg: %d,%d,%f",ul_pRacReg[i-2],three_pha[j],(int32_t)em_ratioerror_compute(0.006, 0));
//												}

                    tmp = WriteRaccoon(ul_pRacReg[i - 2], RegAddr[i], three_pha[j]);

                    if(tmp == false)
                    {
                        tmp = WriteRaccoon(ul_pRacReg[i - 2], RegAddr[i], three_pha[j]);
                    }

                    ucSum += ul_pRacReg[i - 2];

                    tmp = WriteRaccoon(ul_pRacReg[i - 2], QAC, three_pha[j]); //A路无功比差 = 有功比差

                    if(tmp == false)
                    {
                        tmp = WriteRaccoon(ul_pRacReg[i - 2], QAC, three_pha[j]); //A路无功比差 = 有功比差
                    }

                    ucSum += ul_pRacReg[i - 2];

                }
                else
                {
                    if(j == 3) //零线
                    {
                        EM_CHECK.D_phase_error_correct.Id_value = (int32_t)em_ratioerror_compute(EM_VALUE.D_Phase_parameter.Id_err, 0);//零线电流
                    }

                    tmp = WriteRaccoon(ul_pRacReg[i - 2], RegAddr[i], three_pha[j]);

                    if(tmp == false)
                    {
                        tmp = WriteRaccoon(ul_pRacReg[i - 2], RegAddr[i], three_pha[j]);
                    }

                    ucSum += ul_pRacReg[i - 2];
                }
            }

            if(tmp == false)
            {
                err_count++;
                //log_print2(0X05,"init:false,%02x,%02x\r\n",RegAddr[i],three_pha[j]);
            }

        }

        switch(three_pha[j])   //有功功率角差
        {
            case APhy:
                //log_print2(0X05,"111111111111111111111111111111");
                ul_pRacReg = (int32_t*)&EM_CHECK.A_phase_error_correct.a_angular_deviation;
                break;

            case BPhy:

						ul_pRacReg = (int32_t*)&EM_CHECK.B_phase_error_correct.b_angular_deviation;
                break;

            case CPhy:
                ul_pRacReg = (int32_t*)&EM_CHECK.C_phase_error_correct.c_angular_deviation;
                break;

            case DPhy:
                //log_print2(0X05,"EM_CHECKD:  %d",EM_CHECK.D_phase_error_correct.Id_value);
                ul_pRacReg = (int32_t*)&EM_CHECK.D_phase_error_correct.d_angular_deviation;
                break;

        }

        tmp = WriteRaccoon(*ul_pRacReg, PHC, three_pha[j]);

        if(tmp == false)
        {
            tmp = WriteRaccoon(*ul_pRacReg, PHC, three_pha[j]);
        }

        ucSum += *ul_pRacReg;

        if(tmp == false)
        {
            err_count++;
            //log_print2(0X05,"init:false,%02x,%02x\r\n",PHC,three_pha[j]);
        }

        switch(three_pha[j])   //电流有效值小信号二次补偿
        {
            case APhy:
                ul_pRacReg = (int32_t*)&EM_CHECK.A_phase_error_correct.Ia_value_small;
                break;

            case BPhy:
                ul_pRacReg = (int32_t*)&EM_CHECK.B_phase_error_correct.Ib_value_small;
                break;

            case CPhy:
                ul_pRacReg = (int32_t*)&EM_CHECK.C_phase_error_correct.Ic_value_small;
                break;

            case DPhy:
                ul_pRacReg = (int32_t*)&EM_CHECK.D_phase_error_correct.Id_value_small;
                break;

        }

        tmp = WriteRaccoon(*ul_pRacReg, IADCC, three_pha[j]);

        if(tmp == false)
        {
            tmp = WriteRaccoon(*ul_pRacReg, IADCC, three_pha[j]);
        }

        ucSum += *ul_pRacReg;

        if(tmp == false)
        {
            err_count++;
            //log_print2(0X05,"init:false,%02x,%02x\r\n",IADCC,three_pha[j]);
        }

        WriteRaccoon( AnaCtrl1_Val, 0x0183, three_pha[j]); //CSEL<1：0>设置为11
        ucSum += AnaCtrl1_Val;

        ucSum = 0xFFFFFFFF-ucSum;//校验和写入

        if(tmp == true)
        {
            if(j == 0) //A相
            {
                product_process(3, 10030, 1); //变更检测状态为成功
            }
            else if(j == 1)  //B相
            {
                product_process(3, 10031, 1); //变更检测状态为成功
            }
            else if(j == 2)  //C相
            {
                product_process(3, 10032, 1); //变更检测状态为成功
            }
            else if(j == 3)  //D相
            {
                product_process(3, 10033, 1); //变更检测状态为成功
            }

            //log_print2(0X05,"%d,init:done,%02x\r\n",three_pha[j],ucSum);
        }
        else
        {
            if(j == 0)
            {
                product_process(3, 10030, 0); //变更检测状态为失败
            }
            else if(j == 1)
            {
                product_process(3, 10031, 0); //变更检测状态为失败
            }
            else if(j == 2)
            {
                product_process(3, 10032, 0); //变更检测状态为失败
            }
            else if(j == 3)
            {
                product_process(3, 10033, 0); //变更检测状态为失败
            }
        }

        WriteRaccoon( ucSum, CKSUM, three_pha[j]);
        WDT_Clear();
    }

    //变更芯片初始化状态
    if(err_count == 0)
    {
        product_process(3, 1003, 1); //变更检测状态为成功
    }
    else
    {
        product_process(3, 1003, 0); //变更检测状态为成失败
    }

    return true;
}

/*=========================================================================================\n
* @function_name: UpdateRaccoonParaABC
* @描述更新校表参数，相位通电情况
*
* @参数: phyadd  相位 pow 有电标志
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
uint8_t UpdateRaccoonParaABC(uint8_t phyadd)
{
    uint8_t i, j, tmp;
    uint32_t ucSum = 0;
    int32_t *ul_pRacReg;

    if(phyadd == APhy)
    {
        j = 0;
    }
    else if(phyadd == BPhy)
    {
        j = 1;
    }
    else if(phyadd == CPhy)
    {
        j = 2;
    }
    else if(phyadd == DPhy)
    {
        j = 3;
    }

    for(i = 0; i < 7; i++) //内层 for 循环遍历寄存器地址 RegAddr
    {
        //log_print2(0X05,"i:%d",i);
        /*
          i=0 系统控制寄存器      i=1 带通滤波器
          i=2 电压有效值比差校正  i=3 电流有效值比差寄存器
        		    i=4 有功功率比差寄存器  i=5 有功功率二次补偿寄存器
          i=6 无功功率二次补偿寄存器
          switch (1) 有功功率角差 (2) 电流有效值小信号二次补偿
                                                 					       */

        if(i < 2)  //SysCtrl, BPFPARA
        {
            if( i == 0) //SysCtrl
            {
                tmp = WriteRaccoon(SysCtrl_Value[j], RegAddr[i], phyadd); //系统控制寄存器

                if(tmp == false) //如果写入失败（tmp == false），则重试一次
                {
                    tmp = WriteRaccoon(SysCtrl_Value[j], RegAddr[i], phyadd); //系统控制寄存器
                }

                //校验和
                ucSum += SysCtrl_Value[j];//ul_pRacReg[i];

            }
            else     //BPFPARA
            {
                tmp = WriteRaccoon(gs_BPFPARA_Value.BPFPARA_Value[j], RegAddr[i], phyadd); //带通滤波器

                if(tmp == false) //如果写入失败（tmp == false），则重试一次
                {
                    tmp = WriteRaccoon(gs_BPFPARA_Value.BPFPARA_Value[j], RegAddr[i], phyadd); //带通滤波器

                }

                ucSum += gs_BPFPARA_Value.BPFPARA_Value[j];//ul_pRacReg[i];

            }
        }
        else
        {
            if(i == 2)
            {
                switch(phyadd)   //RacUC,RacIAC,RacPAC,RacPADCC,RacQADCC
                {

                    case APhy:
                        ul_pRacReg = (int32_t*)&EM_CHECK.A_phase_error_correct.Va_value;
                        break;

                    case BPhy:
                        ul_pRacReg = (int32_t*)&EM_CHECK.B_phase_error_correct.Vb_value;
                        break;

                    case CPhy:
                        ul_pRacReg = (int32_t*)&EM_CHECK.C_phase_error_correct.Vc_value;
                        break;

                    case DPhy:
                        ul_pRacReg = (int32_t*)&EM_CHECK.D_phase_error_correct.Vd_value;
                        break;
                }

            }

            if(i == 4) //RacPAC
            {
                tmp = WriteRaccoon(ul_pRacReg[i - 2], RegAddr[i], phyadd);

                if(tmp == false) //如果写入失败（tmp == false），则重试一次
                {
                    tmp = WriteRaccoon(ul_pRacReg[i - 2], RegAddr[i], phyadd);
                }

                ucSum += ul_pRacReg[i - 2];

                tmp = WriteRaccoon(ul_pRacReg[i - 2], QAC, phyadd); //A路无功比差 = 有功比差

                if(tmp == false) //如果写入失败（tmp == false），则重试一次
                {
                    tmp = WriteRaccoon(ul_pRacReg[i - 2], QAC, phyadd); //A路无功比差 = 有功比差
                }

                ucSum += ul_pRacReg[i - 2];
            }
            else
            {
                if(j == 3) //零线
                {
                    EM_CHECK.D_phase_error_correct.Id_value = (int32_t)em_ratioerror_compute(EM_VALUE.D_Phase_parameter.Id_err, 0);//零线电流
                }

                tmp = WriteRaccoon(ul_pRacReg[i - 2], RegAddr[i], phyadd);

                if(tmp == false) //如果写入失败（tmp == false），则重试一次
                {
                    tmp = WriteRaccoon(ul_pRacReg[i - 2], RegAddr[i], phyadd);
                }

                ucSum += ul_pRacReg[i - 2];
            }
        }

    }

    switch(phyadd)   //有功功率角差
    {
        case APhy:
            //log_print2(0X05,"111111111111111111111111111111");
            ul_pRacReg = (int32_t*)&EM_CHECK.A_phase_error_correct.a_angular_deviation;
            break;

        case BPhy:
            ul_pRacReg = (int32_t*)&EM_CHECK.B_phase_error_correct.b_angular_deviation;
            break;

        case CPhy:
            ul_pRacReg = (int32_t*)&EM_CHECK.C_phase_error_correct.c_angular_deviation;
            break;

        case DPhy:
            ul_pRacReg = (int32_t*)&EM_CHECK.D_phase_error_correct.d_angular_deviation;
            break;

    }

    tmp = WriteRaccoon(*ul_pRacReg, PHC, phyadd);

    if(tmp == false) //如果写入失败（tmp == false），则重试一次
    {
        tmp = WriteRaccoon(*ul_pRacReg, PHC, phyadd);
    }

    ucSum += *ul_pRacReg;

    switch(phyadd)   //电流有效值小信号二次补偿
    {
        case APhy:
            ul_pRacReg = (int32_t*)&EM_CHECK.A_phase_error_correct.Ia_value_small;
            break;

        case BPhy:
            ul_pRacReg = (int32_t*)&EM_CHECK.B_phase_error_correct.Ib_value_small;
            break;

        case CPhy:
            ul_pRacReg = (int32_t*)&EM_CHECK.C_phase_error_correct.Ic_value_small;
            break;

        case DPhy:
            ul_pRacReg = (int32_t*)&EM_CHECK.D_phase_error_correct.Id_value_small;
            break;

    }

    tmp = WriteRaccoon(*ul_pRacReg, IADCC, phyadd);

    if(tmp == false) //如果写入失败（tmp == false），则重试一次
    {
        tmp = WriteRaccoon(*ul_pRacReg, IADCC, phyadd);
    }

    ucSum += *ul_pRacReg;

    ucSum += AnaCtrl1_Val;
    WriteRaccoon( AnaCtrl1_Val, 0x0183, phyadd); //CSEL<1：0>设置为11

    ucSum = 0xFFFFFFFF-ucSum;
    WriteRaccoon(ucSum, CKSUM, phyadd); //写入校验值

    //log_print2(0X05,"%d,reinit:done,%02x\r\n",three_pha[j],ucSum);
    return true;
}


/*=========================================================================================\n
* @function_name: RxReset_V9281
* @function_file: Raccoon.c
* @描述: 低电平有效 P2.3输出低电平 持续40ms
*
* @参数:
* @返回:
* @作者:   lwb (2013-07-10)
* @备注:
*-------------------------------------------------------------------------------------------
* @修改人:
* @修改内容:
===========================================================================================*/
void RxReset_V9240(void)		//	V9240rx复位
{
    PHACtrlEnable();
    PHBCtrlEnable();
    PHCCtrlEnable();
    PHDCtrlEnable();

    GPIOB->OEN &= ~ BIT7; //使能tx脚输出功能
    GPIOB->IE &= ~ BIT7; //禁止tx脚输入功能

    GPIOB->DAT &= ~ BIT7; //TX输出低电平

    Delay_ms(200);

    GPIOB->DAT |= BIT7;//tx恢复高电平

    PHACtrlDisable();
    PHBCtrlDisable();
    PHCCtrlDisable();
    PHDCtrlDisable();

    Delay_ms(50);
}


typedef struct
{
    uint32_t   THValue;
    uint32_t   Type;              //T1M和SMOD的取值
} GS_BaudRate;



const GS_BaudRate  BaudRateTable[5] =
{
    {6553600,   600},  //600
    {6553600,   1200},  //1200
    {6553600,   2400},  //2400
    {6553600,   4800},  //4800
    {6553600,   9600},  //9600

};

void Init_Uart5(uint8_t ucBode)//计量芯片支持奇校验
{
    if(ucBode >= 5)
    {
        ucBode = 2;                         //默认2400
    }

    //配置 GPIOB 的引脚。BIT1 被设置为输入模式，禁止输出功能，这通常是 RX（接收）引脚的设置
    GPIOB->OEN |= BIT1;	//oen bit1置1禁止iob1输出功能 rx
    GPIOB->IE |= BIT1;	//ie  bit1置1使能iob1输入功能 rx

    //配置 TX（发送）引脚。BIT7 被设置为输出模式，禁止输入功能
    GPIOB->OEN &= ~BIT7; //使能tx脚输出功能
    GPIOB->IE &= ~ BIT7; //禁止tx脚输入功能

    UART5->CTRL2 |= 0X02;//带奇偶校验，1：奇偶校验，1+8+1+1 模式，奇偶校验位由 PMODE 寄存器控制
    UART5->CTRL2 |= 0x04;//V9240  奇校验
    UART5->BAUDDIV = (BaudRateTable[ucBode].THValue) / (BaudRateTable[ucBode].Type);

    UART5->INTSTS |= BIT1 + BIT5; //清除接收发送中断标志
    UART5->CTRL |= 0x03;	//uart接收发送使能

    UART5->CTRL |= 0X108;	//BIT8发送完成中断 BIT3接收中断 使能

    CORTEX_SetPriority_ClearPending_EnableIRQ(UART5_IRQn, 0);	//设置uart5中断优先级为0


}

//void Clashin(void)
//{
//	 //ExInt2IE&=~BIT3;   //关中断接收；
//		UART4->CTRL &=~ BIT3;	//关闭读计量uart接收中断
//    gs_RacPhy.uc_Physendtim = 0; //读ABC三相超时关闭；
////    guc_ABCreadbegian = 0; //ABC三相周期读定时器关闭;
////    gui_ReadABCPhy = 0;
//    gs_RacPhy.uc_Sendstat = false;
//    //guc_CommDelayTime=8;
//    //while(guc_CommDelayTime);
//    //ExInt2IE |= BIT3;
//    UART4->CTRL |= BIT3;
//    gs_RacPhy.uc_Uartstat = 0;
//
//}

void measure_para_Updata(void)
{
    //Clashin();
    RecoverBPFPARA_Value();
    UpdateRaccoonPara();  //更新电表参数，使用UpdateRaccoonPara 函数将新的参数写入到相应的寄存器中
    //BroadcastWriteRaccoon(AnaCtrl1_Val, 0x0183); //CSEL<1：0>设置为01
}

void measure_para_init(void)
{
	/* 能量桶门限值计算公式：(P * T * N) / 2	参考V9240计算参数表格 */
	/* 参数：rated_voltage=220V, rated_current=10A, transformer_parameter=1mA, 
	   resistor_parameter=5.1Ω, Pulse_constant=1200
	
	   根据 em_ctrl_set() 中的公式计算，使用当前参数配置的值 */
	//em_config.Pulse_threshold = 87043573; // 能量桶门限值设置最终位置
	em_config.Pulse_threshold = 43521786;
	// 使用 em_ctrl_set() 中已经计算好的值，不再硬编码覆盖
	// 如果需要手动设置，请根据实际参数重新计算
	
	log_print2(LL_ALL, "Pulse_threshold = %d", em_config.Pulse_threshold);
	if (em_config.voltage_coefficient == 0&&em_config.current_coefficient == 0)
    {
        em_config.voltage_coefficient = 1.0;
		em_config.current_coefficient = 1.0;
        em_config.power_coefficient = 1.0;
    }
	
    measure_para_Updata();

}

/**********************************************************************

**函数原型:	void em_init(void)
**函数作用:	电能模块初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
uint8_t i, j, tmp;
void three_pha_em_init(void)
{
    Init_Uart5(3);    //串口5初始化
    RxReset_V9240();  //复位
    em_ctrl_set();   //计量基础参数设置

    measure_para_init();

    //CheckRegSum();//校验和

}

//获取绝对值
//float get_abs(float x) {
//    if (x < 0) {
//        return -x;
//    } else {
//        return x;
//    }
//}

//流量点匹配 //以1100W对应的1872357为基准   1872357 *（现有功率/1100)
PowerData dataList[] =
{
    {154, 5, 770, 1310650},//154V   5A   770W
    {220, 5, 1100, 1872357},//220V  5A    1100W
    {220, 5, 550, 936178},// 220V    5A     550W
    {220, 60, 13200, 22468280},//220V 60A   13200W
    {220, 60, 6600, 11234140},//220V   60A  6600W
    {220, 0.25, 55, 93618},   //220V   0.25A  55W
    {220, 0.25, 27.5, 46809}, //220V   0.25A  27.5W
    {220, 0.5, 110, 187236},  //220V   0.5A　110W
    {253, 5, 1265, 2153210}   //220V   5A    1265W
};

/**********************************************************************
**函数原型:	findClosestData(PowerData dataList[], int size, float inputVoltage, float inputCurrent, float inputPower)
**函数作用:	查找匹配-掉零线处理
**作    者: 王杰(Jay)
************************************************************************/
int findClosestData(PowerData dataList[], int size, float inputVoltage, float inputCurrent, float inputPower)
{
    int closestIndex = -1;
    double minDistance = INFINITY;

    for (int i = 0; i < size; i++)
    {
        double voltageDiff = fabs(dataList[i].voltage - inputVoltage);
        double currentDiff = fabs(dataList[i].current - inputCurrent);
        double powerDiff = fabs(dataList[i].power - inputPower);
        double combinedDiff = voltageDiff + currentDiff + powerDiff;

        if (combinedDiff < minDistance)
        {
            minDistance = combinedDiff;
            closestIndex = i;
        }
    }

    return closestIndex;
}

/**********************************************************************
**函数原型:	PowerData calculateZeroAdjustment(float inputVoltage, float inputCurrent, float inputPower)
**函数作用:	掉零线处理
**作    者: 王杰(Jay)
************************************************************************/
PowerData calculateZeroAdjustment(float_t inputVoltage, float_t inputCurrent, float_t inputPower, uint8_t phase)
{
    PowerData nullData = {0.0, 0.0, 0.0, 0.0};

    if(EM_VALUE.A_Phase_parameter.Va > 0 && EM_VALUE.B_Phase_parameter.Vb > 0 && EM_VALUE.C_Phase_parameter.Vc > 0) //三相均有电压
    {
        //判断零线是否还在，根据A，B，C三相电压相位差判断>=3V认为掉零线
        if(abs((int32_t)EM_VALUE.A_Phase_parameter.Va - (int32_t)EM_VALUE.B_Phase_parameter.Vb) >= 3)
        {
            only_DPhy_flag = 0;
        }
        else if(abs((int32_t)EM_VALUE.A_Phase_parameter.Va - (int32_t)EM_VALUE.C_Phase_parameter.Vc) >= 3)
        {
            only_DPhy_flag = 0;
        }
        else if(abs((int32_t)EM_VALUE.B_Phase_parameter.Vb - (int32_t)EM_VALUE.C_Phase_parameter.Vc) >= 3)
        {
            only_DPhy_flag = 0;
        }
        else
        {
            only_DPhy_flag = 1;
        }
    }
    else   //不符合条件不处理
    {
        return nullData;
    }



    if((int32_t)(inputCurrent * 1000) < 200) //电流低于0.200A不做匹配
    {
        //log_print2(0X05,"%d: low_curr\r\n",phase);
        return nullData;
    }

    //log_print2(0X05,"phaseA:%d, phaseB:%d,phaseC:%d,phaseD:%d",EM_VALUE.A_Phase_parameter.phaseA,EM_VALUE.B_Phase_parameter.phaseB,EM_VALUE.C_Phase_parameter.phaseC,EM_VALUE.D_Phase_parameter.phaseD,phase);
    if (only_DPhy_flag == 0)    // 掉零线，判断相是否有电，或判断相电流是否大于0
    {
        if ((phase == 0 && only_APhy_flag == 1 &&  only_BPhy_flag == 0 &&  only_CPhy_flag == 0) ||
                (phase == 1 && only_APhy_flag == 0 &&  only_BPhy_flag == 1 &&  only_CPhy_flag == 0) ||
                (phase == 2 && only_APhy_flag == 0 &&  only_BPhy_flag == 0 &&  only_CPhy_flag == 1) ||
                (phase == 0 && EM_VALUE.A_Phase_parameter.Ia > 0 &&  EM_VALUE.B_Phase_parameter.Ib == 0 &&  EM_VALUE.C_Phase_parameter.Ic == 0) ||
                (phase == 1 && EM_VALUE.A_Phase_parameter.Ia == 0 &&  EM_VALUE.B_Phase_parameter.Ib > 0 &&  EM_VALUE.C_Phase_parameter.Ic == 0) ||
                (phase == 2 && EM_VALUE.A_Phase_parameter.Ia == 0 &&  EM_VALUE.B_Phase_parameter.Ib == 0 &&  EM_VALUE.C_Phase_parameter.Ic > 0))  // 只有一相
        {
            int dataSize = sizeof(dataList) / sizeof(dataList[0]);

            float_t power_true = 0;

            if(phase == 0)
            {
                power_true = inputVoltage * inputCurrent * EM_VALUE.A_Phase_parameter.a_active_powerfactor;
            }
            else if(phase == 1)
            {
                power_true = inputVoltage * inputCurrent * EM_VALUE.B_Phase_parameter.b_active_powerfactor;
            }
            else if(phase == 2)
            {
                power_true = inputVoltage * inputCurrent * EM_VALUE.C_Phase_parameter.c_active_powerfactor;
            }

            int closestIndex = findClosestData(dataList, dataSize, inputVoltage, inputCurrent, inputPower);

            //log_print2(0X05,"P:%d,%.2f,%.2f,%.2f,%.2f",closestIndex,inputVoltage, inputCurrent, inputPower,power_true);

            if (closestIndex != -1)
            {
                float err_V = (inputVoltage - dataList[closestIndex].voltage) / dataList[closestIndex].voltage * 100;
                float err_I = (inputCurrent - dataList[closestIndex].current) / dataList[closestIndex].current * 100;
                float err_P = (inputPower - dataList[closestIndex].power) / dataList[closestIndex].power * 100;

                if(fabs(err_V) < 1) //正负1的误差
                {
                    dataList[closestIndex].voltage = inputVoltage;
                }

                if(fabs(err_I) < 1) //正负1的误差
                {
                    dataList[closestIndex].current = inputCurrent;
                }

                if(fabs(err_P) < 1) //正负1的误差
                {
                    dataList[closestIndex].power = inputPower;
                }

                //log_print2(0X05,"P: %.3f,I: %.3f, V: %.3f,In:%d,%d\r\n",dataList[closestIndex].power,dataList[closestIndex].current,inputVoltage,closestIndex,phase);
                return dataList[closestIndex];
            }
            else
            {
                return nullData;
            }

        }

    }

    return nullData;
}

/**********************************************************************
**函数原型:	calculatePhaseAngle(float_t apparentPower, float_t powerFactor)
**函数作用:	计算三相电表电流与电压
**入口参数:	apparentPower：视在功率   powerFactor：功率因素   reactivePowerFactory: 无功功率因素
**出口参数:	角度
**作    者: 王杰(Jay)
************************************************************************/
float_t calculatePhaseAngle(uint8_t Phyadd, float_t apparentPower, float_t powerFactor, float_t reactivePowerFactory)
{

    // 计算夹角（弧度制）
    float_t phaseAngleRad = acos(powerFactor);

    if(only_DPhy_flag == 0) //零线掉落，处理正负
    {
        int32_t factor_int = (int32_t)(powerFactor * 100);

        if(factor_int >= 96 && factor_int <= 102)	 //处理1.00的时候波动
        {
            phaseAngleRad = phaseAngleRad;
        }
        else if(factor_int >= -102 && factor_int <= -96)  //处理1.00在反向时候的波动
        {
            phaseAngleRad = -phaseAngleRad;
        }
        else
        {
            // 根据无功功率的正负判断角度的正负
            if (reactivePowerFactory >= 0)
            {
                // 无功功率非负，角度为正（电流滞后电压）
                phaseAngleRad = phaseAngleRad;
            }
            else
            {
                // 无功功率为负，角度为负（电流超前电压）
                phaseAngleRad = -phaseAngleRad;
            }

        }

    }
    else
    {
        // 根据无功功率的正负判断角度的正负
        if (reactivePowerFactory >= 0)
        {
            // 无功功率非负，角度为正（电流滞后电压）
            phaseAngleRad = phaseAngleRad;
        }
        else
        {
            // 无功功率为负，角度为负（电流超前电压）
            phaseAngleRad = -phaseAngleRad;
        }

    }

    // 将夹角从弧度制转换为角度制
    float_t phaseAngleDegree = phaseAngleRad * (180 / PI);

    //log_print2(0X05,"U-I-C: %d, %.2f, %.2f, %.2f\r\n",Phyadd,powerFactor,reactivePowerFactory,phaseAngleDegree);

    return round(phaseAngleDegree);
}


/**********************************************************************
**函数原型:	int determineRangeValue(int angle)
**函数作用:	根据U-I角度获取对应的坐标范围，0~90  90~180  -90 ~ 0 -180 ~-90
**入口参数:	angle U-I角度
**出口参数:	1:(0~90)  2:(90~ 180)  3:(-90 ~ 0)  4:(-180 ~-90)  0:(非法角度)
**作    者: 王杰(Jay)
************************************************************************/
void determineRangeValue(float_t angle)
{

    int32_t angle_t = angle * 100;

    if (angle_t >= 0 && angle_t < 9000)  								//第一象限  >=0 & <90
    {
        three_phase_angle_flag = 1;
    }
    else if (angle_t >= 9000 && angle_t <= 18000)  		//第二象限  >=90 & < 180
    {
        three_phase_angle_flag = 2;
    }
    else if (angle_t >= -9000 && angle_t < 0)  			//第四象限  >=0 & <90
    {
        three_phase_angle_flag = 4;
    }
    else if (angle_t >= -18000 && angle_t < -9000)     //第三象限  >=-180 && <-90
    {
        three_phase_angle_flag = 3;
    }
    else
    {
        three_phase_angle_flag = 0;
    }

    //log_print2(0X05,"U-I: %.2f, %.2f, %d\r\n",EM_VALUE.A_Phase_parameter.a_frequency,angle,three_phase_angle_flag);
}

/**********************************************************************
**函数原型:	void currentDirection(int32_t active_power,int32_t reactive_power)
**函数作用:	根据测试结果，根据有功，无功功率判断正反向，1。先取绝对值 判断 大小，再报大的值判断符号位
**入口参数:	有功功率，无功功率值
**作    者: 王杰(Jay)
************************************************************************/
void currentDirection(float am_average, float active_factor, float reactive_factor, uint8_t Phyadd)
{
    //log_print2(0X05,"Dir_old: %.2f,%.2f,%.2f,%d\r\n",am_average,active_factor,reactive_factor,Phyadd);
    int32_t am_current = (int32_t)(am_average * 1000);//取整，最小20MA
    int32_t factor = (int32_t)(active_factor * 100);//取整，最小0.00,最大1.00
    int32_t refactor = (int32_t)(reactive_factor * 100);//取整，最小0.00,最大1.00

//	if(abs(factor) < abs(refactor)){
//		factor = refactor;
//	}
    //log_print2(0X05,"Dir: %d,%d,%d,%d\r\n",am_current,factor,refactor,Phyadd);

    if(Phyadd == APhy)
    {
        if(factor > 0 && am_current >= 20) //有功率因素，有电流
        {
            em_register.A_phase_power.am_diretct = 1;

        }
        else if(factor < 0 && am_current >= 20)  //反向，有电流
        {
            em_register.A_phase_power.am_diretct = 0;

        }
        else if(am_current >= 20 && factor == 0 && abs(refactor) > 0)  //无功1.0状态
        {
            if(refactor > 0)
            {
                em_register.A_phase_power.am_diretct = 1;
            }
            else if(refactor < 0)
            {
                em_register.A_phase_power.am_diretct = 0;
            }
        }
        else if(am_current < 20 || factor == 0) //不平衡状态
        {
            em_register.A_phase_power.am_diretct = 2;//不平衡状态
        }

    }
    else if(Phyadd == BPhy)
    {
        if(factor > 0 && am_current >= 20)
        {
            em_register.B_phase_power.am_diretct = 1;

        }
        else if(factor < 0 && am_current >= 20)  //反向，有电流{
        {
            em_register.B_phase_power.am_diretct = 0;

        }
        else if(am_current >= 20 && factor == 0 && abs(refactor) > 0)  //无功1.0状态
        {
            if(refactor > 0)
            {
                em_register.B_phase_power.am_diretct = 1;
            }
            else if(refactor < 0)
            {
                em_register.B_phase_power.am_diretct = 0;
            }
        }
        else if(am_current < 20 || factor == 0)  //不平衡状态
        {
            em_register.B_phase_power.am_diretct = 2;//不平衡状态
        }
    }
    else if(Phyadd == CPhy)
    {
        if(factor > 0 && am_current >= 20)
        {
            em_register.C_phase_power.am_diretct = 1;

        }
        else if(factor < 0 && am_current >= 20)  //反向，有电流{
        {
            em_register.C_phase_power.am_diretct = 0;

        }
        else if(am_current >= 20 && factor == 0 && abs(refactor) > 0)  //无功1.0状态
        {
            if(refactor > 0)
            {
                em_register.C_phase_power.am_diretct = 1;
            }
            else if(refactor < 0)
            {
                em_register.C_phase_power.am_diretct = 0;
            }
        }
        else if(am_current < 20 || factor == 0)  //不平衡状态
        {
            em_register.C_phase_power.am_diretct = 2;//不平衡状态
        }
    }

    //log_print2(0X05,"Dir: %.2f,%.2f,%d,%d,%d,%d\r\n",am_average,em_register.A_phase_power.am_diretct,em_register.B_phase_power.am_diretct,em_register.C_phase_power.am_diretct,Phyadd);
}

float testF = 0.0;

/**********************************************************************
**函数原型:	void em_process(void)
**函数作用:	电能模块采集函数
**入口参数:	无
**出口参数:	无
**作    者: 王杰(Jay)
************************************************************************/
em_register_t em_register = {0};
void ABCPhase_power_acqure(uint8_t Phyadd)
{
    switch(Phyadd)
    {

        case APhy:
        {
            /*******************************展示数值计算（A相有功、无功、频率、电流、电压对应的hex）******************************************/
            uint8_t active_power[4] = {gs_RacCtrl.rev_Buf[6], gs_RacCtrl.rev_Buf[5], gs_RacCtrl.rev_Buf[4], gs_RacCtrl.rev_Buf[3]}; //有功
            uint8_t reactive_power[4] = {gs_RacCtrl.rev_Buf[10], gs_RacCtrl.rev_Buf[9], gs_RacCtrl.rev_Buf[8], gs_RacCtrl.rev_Buf[7]}; //无功
            uint8_t frequency[4] = {gs_RacCtrl.rev_Buf[14], gs_RacCtrl.rev_Buf[13], gs_RacCtrl.rev_Buf[12], gs_RacCtrl.rev_Buf[11]}; //频率
            uint8_t current[4] = {gs_RacCtrl.rev_Buf[18], gs_RacCtrl.rev_Buf[17], gs_RacCtrl.rev_Buf[16], gs_RacCtrl.rev_Buf[15]}; //电流
            uint8_t volage[4] = {gs_RacCtrl.rev_Buf[22], gs_RacCtrl.rev_Buf[21], gs_RacCtrl.rev_Buf[20], gs_RacCtrl.rev_Buf[19]}; //电压
            uint8_t zxdatreg[4] = {gs_RacCtrl.rev_Buf[54], gs_RacCtrl.rev_Buf[53], gs_RacCtrl.rev_Buf[52], gs_RacCtrl.rev_Buf[51]}; //
            uint8_t zxdat[4] = {gs_RacCtrl.rev_Buf[58], gs_RacCtrl.rev_Buf[57], gs_RacCtrl.rev_Buf[56], gs_RacCtrl.rev_Buf[55]}; //
            uint8_t phdat[4] = {gs_RacCtrl.rev_Buf[62], gs_RacCtrl.rev_Buf[61], gs_RacCtrl.rev_Buf[60], gs_RacCtrl.rev_Buf[59]};
            uint8_t t8baud[4] = {gs_RacCtrl.rev_Buf[70], gs_RacCtrl.rev_Buf[69], gs_RacCtrl.rev_Buf[68], gs_RacCtrl.rev_Buf[67]};


            em_register.A_phase_power.real_active_power_A = (active_power[0] << 24) | (active_power[1] << 16) | (active_power[2] << 8) | active_power[3];
            em_register.A_phase_power.real_reactive_power_A = (reactive_power[0] << 24) | (reactive_power[1] << 16) | (reactive_power[2] << 8) | reactive_power[3];

            int32_t frequency_A = (frequency[0] << 24) | (frequency[1] << 16) | (frequency[2] << 8) | frequency[3];
            int32_t am_average_A = (current[0] << 24) | (current[1] << 16) | (current[2] << 8) | current[3];
            int32_t volt_average_A = (volage[0] << 24) | (volage[1] << 16) | (volage[2] << 8) | volage[3];
            int32_t zxdatreg_A = (zxdatreg[0] << 24) | (zxdatreg[1] << 16) | (zxdatreg[2] << 8) | zxdatreg[3];
            int32_t zxdat_A = (zxdat[0] << 24) | (zxdat[1] << 16) | (zxdat[2] << 8) | zxdat[3];
            int32_t phdat_A = (phdat[0] << 24) | (phdat[1] << 16) | (phdat[2] << 8) | phdat[3];
            int32_t t8baud_A = (t8baud[0] << 24) | (t8baud[1] << 16) | (t8baud[2] << 8) | t8baud[3];

            //log_print2(0X05,"power_A:%d,%d\r\n",em_register.A_phase_power.real_active_power_A,em_register.A_phase_power.real_reactive_power_A);
            //处理数据跳变情况，根据最小电流20MA启动为4200,这里取值3000，确保数据稳定
//													if(abs(em_register.A_phase_power.real_active_power_A) < active_power_constant)
//													{
//														 em_register.A_phase_power.real_active_power_A=0;
//													}
//													if(abs(em_register.A_phase_power.real_reactive_power_A) < active_power_constant)
//													{
//														 em_register.A_phase_power.real_reactive_power_A=0;
//													}

            /*******************************补码转源码**************************************************/
            int32_t active_power_A = bm_to_ym(em_register.A_phase_power.real_active_power_A);
            em_register.A_phase_power.reactive_power_A = bm_to_ym(em_register.A_phase_power.real_reactive_power_A);
            em_register.A_phase_power.frequency_A = bm_to_ym(frequency_A);
            am_average_A = bm_to_ym(am_average_A);
            volt_average_A = bm_to_ym(volt_average_A);
            em_register.A_phase_power.zxdatreg_A = bm_to_ym(zxdatreg_A);
            em_register.A_phase_power.zxdat_A = bm_to_ym(zxdat_A);
            em_register.A_phase_power.phdat_A = bm_to_ym(phdat_A);
            em_register.A_phase_power.t8baud_A = bm_to_ym(t8baud_A) * 2;


            float_t zero_Pa = (float_t)active_power_A / (float_t)em_config.ratio_PA;  //A相功率
//			log_print2(LL_ALL, "pa=%.2f",zero_Pa);
            float_t zero_Ia = (float_t)am_average_A / (float_t)em_config.ratio_IA; //A相电流
            float_t zero_Va = (float_t)volt_average_A / (float_t)em_config.ratio_volt; //A相电压

            //log_print2(0X05,"power_A:%.2f,%.2f\r\n",zero_Ia,zero_Pa);

//            //潜动处理
//            if(fabs(zero_Pa) <= 0.10) //功率在正负1W内，则不做功
//            {
//                //zero_Ia = 0;//电流归0
//                zero_Pa = 0;//功率归0
//            }

            if(fabs(zero_Ia) <= 0.0055) //小于5.5MA则清0不计
            {
                zero_Ia = 0;
                zero_Pa = 0;
            }

            PowerData zero_data = calculateZeroAdjustment(zero_Va, zero_Ia, zero_Pa, 0); //掉零线检测

            if(zero_data.current != 0 && zero_data.power != 0 && zero_data.voltage != 0) //掉零线不平衡状态
            {
                EM_VALUE.A_Phase_parameter.Pa = zero_Pa*em_config.current_coefficient*em_config.voltage_coefficient;//A相功率
                EM_VALUE.A_Phase_parameter.Ia = zero_Ia * em_config.current_coefficient; //A相电流
                EM_VALUE.A_Phase_parameter.Va = zero_Va * em_config.voltage_coefficient; //A相电压
                em_register.A_phase_power.active_power_A = zero_data.active_power * em_config.current_coefficient*em_config.voltage_coefficient;
                em_register.A_phase_power.am_average_A = zero_data.current * em_config.current_coefficient;;
                em_register.A_phase_power.volt_average_A = zero_data.voltage * em_config.voltage_coefficient;
            }
            else
            {
                EM_VALUE.A_Phase_parameter.Pa = zero_Pa*em_config.current_coefficient*em_config.voltage_coefficient;//A相功率
                EM_VALUE.A_Phase_parameter.Ia = zero_Ia * em_config.current_coefficient; //A相电流
                EM_VALUE.A_Phase_parameter.Va = zero_Va * em_config.voltage_coefficient; //A相电压
                em_register.A_phase_power.active_power_A = active_power_A *em_config.current_coefficient*em_config.voltage_coefficient;
                em_register.A_phase_power.am_average_A = am_average_A * em_config.current_coefficient;
                em_register.A_phase_power.volt_average_A = volt_average_A * em_config.voltage_coefficient;
            }


            EM_VALUE.A_Phase_parameter.real_Pa = (float_t)em_register.A_phase_power.real_active_power_A / (float_t)em_config.ratio_PA*em_config.current_coefficient*em_config.voltage_coefficient; //实际A相功率 //A相电压 
            EM_VALUE.A_Phase_parameter.Qa = (float_t)em_register.A_phase_power.reactive_power_A / (float_t)em_config.ratio_PA*em_config.voltage_coefficient*em_config.current_coefficient;  //无功功率
            EM_VALUE.A_Phase_parameter.real_Qa = (float_t)em_register.A_phase_power.real_reactive_power_A / (float_t)em_config.ratio_PA*em_config.current_coefficient*em_config.voltage_coefficient;  //A相功率

            float frequency_curr = 0.00390625 * 4800 * ((float_t)em_register.A_phase_power.t8baud_A / (float_t)em_register.A_phase_power.frequency_A); //A相频率 //调增了BPFPARA_ValueDef值之后频率变为原有的5倍，这里除以5
						testF = frequency_curr;
            if(frequency_curr != 0)
            {
                EM_VALUE.A_Phase_parameter.a_frequency = (float)round(frequency_curr);
            }

            //log_print2(0X05,"frequencyA:%.2f,%.2f,%.2f\r\n",EM_VALUE.A_Phase_parameter.a_frequency,EM_VALUE.A_Phase_parameter.real_Pa,EM_VALUE.A_Phase_parameter.real_Qa);
            EM_VALUE.A_Phase_parameter.Pa_apparent = (float_t)sqrt(EM_VALUE.A_Phase_parameter.Pa * EM_VALUE.A_Phase_parameter.Pa + EM_VALUE.A_Phase_parameter.Qa * EM_VALUE.A_Phase_parameter.Qa);//视在功率

            if(EM_VALUE.A_Phase_parameter.Pa_apparent == 0) //避免输出NAN
            {
                EM_VALUE.A_Phase_parameter.a_active_powerfactor = 0; //功率因素
                EM_VALUE.A_Phase_parameter.a_reactive_powerfactor = 0; //功率因素
            }
            else
            {

                float a_active_powerfactor = (EM_VALUE.A_Phase_parameter.real_Pa) / (EM_VALUE.A_Phase_parameter.Pa_apparent); //A路功率因数
                float a_reactive_powerfactor = (EM_VALUE.A_Phase_parameter.real_Qa) / (EM_VALUE.A_Phase_parameter.Pa_apparent);//A路功率因数

                //log_print2(0X05,"OFactorA:%.2f,%.2f\r\n",a_active_powerfactor,a_reactive_powerfactor);
                //处理功率因素
                if(EM_VALUE.A_Phase_parameter.Ia == 0) //置0
                {
                    EM_VALUE.A_Phase_parameter.a_active_powerfactor  = 0;
                    EM_VALUE.A_Phase_parameter.a_reactive_powerfactor  = 0;
                }
                else
                {
                    if(fabs(a_active_powerfactor) < 0.05) //在正负0.05内视为0
                    {
                        EM_VALUE.A_Phase_parameter.a_active_powerfactor = 0;
                    }
                    else
                    {
                        if(a_active_powerfactor > 1.10) //超限异常归0
                        {
                            EM_VALUE.A_Phase_parameter.a_active_powerfactor  = 0;
                        }
                        else if(a_active_powerfactor > 1.00)
                        {
                            EM_VALUE.A_Phase_parameter.a_active_powerfactor = a_active_powerfactor > 0 ? 1.00 : -1.00; //波理波动问题
                        }
                        else
                        {
                            EM_VALUE.A_Phase_parameter.a_active_powerfactor = a_active_powerfactor;
                        }

                    }

                    if(fabs(a_reactive_powerfactor) < 0.05) //在正负0.1内视为0
                    {
                        EM_VALUE.A_Phase_parameter.a_reactive_powerfactor  = 0;
                    }
                    else
                    {
                        if(a_reactive_powerfactor > 1.10) //超限异常归0
                        {
                            EM_VALUE.A_Phase_parameter.a_reactive_powerfactor  = 0;
                        }
                        else if(a_reactive_powerfactor > 1.00)
                        {
                            a_reactive_powerfactor = a_reactive_powerfactor > 0 ? 1.00 : -1.00; //处理波动问题
                        }
                        else
                        {
                            EM_VALUE.A_Phase_parameter.a_reactive_powerfactor  = a_reactive_powerfactor;
                        }
                    }
                }

            }


            //判断电流方向
            currentDirection(EM_VALUE.A_Phase_parameter.Ia, EM_VALUE.A_Phase_parameter.a_active_powerfactor, EM_VALUE.A_Phase_parameter.a_reactive_powerfactor, APhy);

            //log_print2(0X05,"factorA:%0.2f,%0.2f\r\n",EM_VALUE.A_Phase_parameter.a_active_powerfactor,EM_VALUE.A_Phase_parameter.a_reactive_powerfactor);
            if(only_APhy_flag == 1 || ABCPhy_flag == 1) //刷新UI角标志
            {
                if((int32_t)(EM_VALUE.A_Phase_parameter.Ia * 100)  >= 20 )
                {
                    //计算U-I的夹角
                    EM_VALUE.A_Phase_parameter.a_angle = calculatePhaseAngle(Phyadd, EM_VALUE.A_Phase_parameter.Pa_apparent, EM_VALUE.A_Phase_parameter.a_active_powerfactor, EM_VALUE.A_Phase_parameter.a_reactive_powerfactor);
                    determineRangeValue(EM_VALUE.A_Phase_parameter.a_angle);//刷新UI角
                }

            }

            memset(gs_RacCtrl.rev_Buf, 0, sizeof(gs_RacCtrl.rev_Buf));
        }
        break;

        case BPhy:
        {
            /*******************************展示数值计算（B相有功、无功、频率、电流、电压对应的hex）******************************************/
            uint8_t active_power[4] = {gs_RacCtrl.rev_Buf[6], gs_RacCtrl.rev_Buf[5], gs_RacCtrl.rev_Buf[4], gs_RacCtrl.rev_Buf[3]}; //有功
            uint8_t reactive_power[4] = {gs_RacCtrl.rev_Buf[10], gs_RacCtrl.rev_Buf[9], gs_RacCtrl.rev_Buf[8], gs_RacCtrl.rev_Buf[7]}; //无功
            uint8_t frequency[4] = {gs_RacCtrl.rev_Buf[14], gs_RacCtrl.rev_Buf[13], gs_RacCtrl.rev_Buf[12], gs_RacCtrl.rev_Buf[11]}; //频率
            uint8_t current[4] = {gs_RacCtrl.rev_Buf[18], gs_RacCtrl.rev_Buf[17], gs_RacCtrl.rev_Buf[16], gs_RacCtrl.rev_Buf[15]}; //电流
            uint8_t volage[4] = {gs_RacCtrl.rev_Buf[22], gs_RacCtrl.rev_Buf[21], gs_RacCtrl.rev_Buf[20], gs_RacCtrl.rev_Buf[19]}; //电压
            uint8_t zxdatreg[4] = {gs_RacCtrl.rev_Buf[54], gs_RacCtrl.rev_Buf[53], gs_RacCtrl.rev_Buf[52], gs_RacCtrl.rev_Buf[51]}; //
            uint8_t zxdat[4] = {gs_RacCtrl.rev_Buf[58], gs_RacCtrl.rev_Buf[57], gs_RacCtrl.rev_Buf[56], gs_RacCtrl.rev_Buf[55]}; //
            uint8_t phdat[4] = {gs_RacCtrl.rev_Buf[62], gs_RacCtrl.rev_Buf[61], gs_RacCtrl.rev_Buf[60], gs_RacCtrl.rev_Buf[59]};
            uint8_t t8baud[4] = {gs_RacCtrl.rev_Buf[70], gs_RacCtrl.rev_Buf[69], gs_RacCtrl.rev_Buf[68], gs_RacCtrl.rev_Buf[67]};


            em_register.B_phase_power.real_active_power_B = (active_power[0] << 24) | (active_power[1] << 16) | (active_power[2] << 8) | active_power[3];
						//log_print2(LL_ALL ,"real_active_power_B=%.5f",em_register.B_phase_power.real_active_power_B);
            em_register.B_phase_power.real_reactive_power_B = (reactive_power[0] << 24) | (reactive_power[1] << 16) | (reactive_power[2] << 8) | reactive_power[3];
            int32_t frequency_B = (frequency[0] << 24) | (frequency[1] << 16) | (frequency[2] << 8) | frequency[3];
            int32_t am_average_B = (current[0] << 24) | (current[1] << 16) | (current[2] << 8) | current[3];
            int32_t volt_average_B = (volage[0] << 24) | (volage[1] << 16) | (volage[2] << 8) | volage[3];
            int32_t zxdatreg_B = (zxdatreg[0] << 24) | (zxdatreg[1] << 16) | (zxdatreg[2] << 8) | zxdatreg[3];
            int32_t zxdat_B = (zxdat[0] << 24) | (zxdat[1] << 16) | (zxdat[2] << 8) | zxdat[3];
            int32_t phdat_B = (phdat[0] << 24) | (phdat[1] << 16) | (phdat[2] << 8) | phdat[3];
            int32_t t8baud_B = (t8baud[0] << 24) | (t8baud[1] << 16) | (t8baud[2] << 8) | t8baud[3];


            //log_print2(0X05,"power_B:%d,%d\r\n",em_register.B_phase_power.real_active_power_B,em_register.B_phase_power.real_reactive_power_B);
            //处理数据跳变情况，根据最小电流20MA启动为4200,这里取值3000，确保数据稳定
//													if(abs(em_register.B_phase_power.real_active_power_B) < active_power_constant)
//													{
//														 em_register.B_phase_power.real_active_power_B=0;
//													}
//													if(abs(em_register.B_phase_power.real_reactive_power_B) < active_power_constant)
//													{
//														 em_register.B_phase_power.real_reactive_power_B=0;
//													}

            /*******************************补码转源码**************************************************/
            int32_t active_power_B = bm_to_ym(em_register.B_phase_power.real_active_power_B);
            em_register.B_phase_power.reactive_power_B = bm_to_ym(em_register.B_phase_power.real_reactive_power_B);
            em_register.B_phase_power.frequency_B = bm_to_ym(frequency_B);
            am_average_B = bm_to_ym(am_average_B);
            volt_average_B = bm_to_ym(volt_average_B);
            em_register.B_phase_power.zxdatreg_B = bm_to_ym(zxdatreg_B);
            em_register.B_phase_power.zxdat_B = bm_to_ym(zxdat_B);
            em_register.B_phase_power.phdat_B = bm_to_ym(phdat_B);
            em_register.B_phase_power.t8baud_B = bm_to_ym(t8baud_B) * 2;

						//log_print2(LL_ALL,"active_power_B=%.5f",active_power_B);
            float_t zero_Pb = (float_t)active_power_B / (float_t)em_config.ratio_PA;  //B相功率
						//log_print2(LL_ALL , "zero_Pb=%.5f",zero_Pb );
            float_t zero_Ib = (float_t)am_average_B / (float_t)em_config.ratio_IA; //B相电流
            float_t zero_Vb = (float_t)volt_average_B / (float_t)em_config.ratio_volt; //B相电压

            //log_print2(0X05,"power_B:%.2f,%.2f\r\n",zero_Ib,zero_Pb);

            //潜动处理

//            if(fabs(zero_Pb) <= 0.10) //功率在正负1W内，则不做功
//            {
//                //zero_Ib = 0;//电流归0
//                zero_Pb = 0;//功率归0
//            }

            if(fabs(zero_Ib) <= 0.0055) //小于5.5MA则清0不计
            {
                zero_Ib = 0;
                zero_Pb = 0;
            }

            PowerData zero_data = calculateZeroAdjustment(zero_Vb, zero_Ib, zero_Pb, 1); //掉零线检测

            if(zero_data.current != 0 && zero_data.power != 0 && zero_data.voltage != 0)
            {
                
                EM_VALUE.B_Phase_parameter.Ib = (float_t)zero_data.current * em_config.current_coefficient; //B相电流
                EM_VALUE.B_Phase_parameter.Vb = (float_t)zero_data.voltage * em_config.voltage_coefficient; //B相电压
                EM_VALUE.B_Phase_parameter.Pb = (float_t)zero_data.power * em_config.current_coefficient*em_config.voltage_coefficient;  //B相功率
                em_register.B_phase_power.active_power_B = zero_data.active_power*em_config.current_coefficient*em_config.voltage_coefficient;;
                em_register.B_phase_power.am_average_B = zero_data.current*em_config.current_coefficient;
                em_register.B_phase_power.volt_average_B = zero_data.voltage*em_config.voltage_coefficient;;
            }
            else
            {
                EM_VALUE.B_Phase_parameter.Ib = zero_Ib * em_config.current_coefficient; //B相电流
                EM_VALUE.B_Phase_parameter.Vb = zero_Vb * em_config.voltage_coefficient; //B相电压
                EM_VALUE.B_Phase_parameter.Pb = zero_Pb * em_config.current_coefficient*em_config.voltage_coefficient;  //B相功率
								//log_print2(LL_ALL,"/n EM_VALUE.B_Phase_parameter.Pb=%.5f",EM_VALUE.B_Phase_parameter.Pb);
                em_register.B_phase_power.active_power_B = active_power_B*em_config.current_coefficient*em_config.voltage_coefficient;;
                em_register.B_phase_power.am_average_B = am_average_B*em_config.current_coefficient;
                em_register.B_phase_power.volt_average_B = volt_average_B*em_config.voltage_coefficient;;
            }


            EM_VALUE.B_Phase_parameter.real_Pb = (float_t)em_register.B_phase_power.real_active_power_B / (float_t)em_config.ratio_PA*em_config.current_coefficient*em_config.voltage_coefficient; //实际B相功率 //B相电压
            EM_VALUE.B_Phase_parameter.Qb = (float_t)em_register.B_phase_power.reactive_power_B / (float_t)em_config.ratio_PA*em_config.current_coefficient*em_config.voltage_coefficient;  //B相电压
            EM_VALUE.B_Phase_parameter.real_Qb = (float_t)em_register.B_phase_power.real_reactive_power_B / (float_t)em_config.ratio_PA*em_config.current_coefficient*em_config.voltage_coefficient;  //B相功率

            float frequency_curr = 0.00390625 * 4800 * ((float_t)em_register.B_phase_power.t8baud_B / (float_t)em_register.B_phase_power.frequency_B); //B相频率

            if(frequency_curr != 0)
            {
                EM_VALUE.B_Phase_parameter.b_frequency = (float)round(frequency_curr);
            }

            //log_print2(0X05,"frequencyB:%.2f,%.2f,%.2f\r\n",EM_VALUE.B_Phase_parameter.b_frequency,EM_VALUE.B_Phase_parameter.real_Pb,EM_VALUE.B_Phase_parameter.real_Qb);
            EM_VALUE.B_Phase_parameter.Pb_apparent = (float_t)sqrt(EM_VALUE.B_Phase_parameter.Pb * EM_VALUE.B_Phase_parameter.Pb + EM_VALUE.B_Phase_parameter.Qb * EM_VALUE.B_Phase_parameter.Qb);

            if(EM_VALUE.B_Phase_parameter.Pb_apparent == 0) //避免输出NAN
            {
                EM_VALUE.B_Phase_parameter.b_active_powerfactor = 0;
                EM_VALUE.B_Phase_parameter.b_reactive_powerfactor = 0;
            }
            else
            {
                float b_active_powerfactor = (EM_VALUE.B_Phase_parameter.real_Pb) / (EM_VALUE.B_Phase_parameter.Pb_apparent); //B路功率因数
                float b_reactive_powerfactor = (EM_VALUE.B_Phase_parameter.real_Qb) / (EM_VALUE.B_Phase_parameter.Pb_apparent);//B路功率因数

                //log_print2(0X05,"FactorB:%.2f,%.2f\r\n",b_active_powerfactor,b_reactive_powerfactor);
                if(EM_VALUE.B_Phase_parameter.Ib == 0) //置0
                {
                    EM_VALUE.B_Phase_parameter.b_active_powerfactor  = 0;
                    EM_VALUE.B_Phase_parameter.b_reactive_powerfactor  = 0;
                }
                else
                {
                    if(fabs(b_active_powerfactor) < 0.05) //在正负0.1内视为0
                    {
                        EM_VALUE.B_Phase_parameter.b_active_powerfactor = 0;
                    }
                    else
                    {
                        if(b_active_powerfactor > 1.10) //超限异常归0
                        {
                            EM_VALUE.B_Phase_parameter.b_active_powerfactor  = 0;
                        }
                        else if(b_active_powerfactor > 1.00)
                        {
                            EM_VALUE.B_Phase_parameter.b_active_powerfactor = b_active_powerfactor > 0 ? 1.00 : -1.00; //波理波动问题
                        }
                        else
                        {
                            EM_VALUE.B_Phase_parameter.b_active_powerfactor = b_active_powerfactor;
                        }

                    }

                    if(fabs(b_reactive_powerfactor) < 0.05) //在正负0.1内视为0
                    {
                        EM_VALUE.B_Phase_parameter.b_reactive_powerfactor  = 0;
                    }
                    else
                    {
                        if(b_reactive_powerfactor > 1.10) //超限异常归0
                        {
                            EM_VALUE.B_Phase_parameter.b_reactive_powerfactor  = 0;
                        }
                        else if(b_reactive_powerfactor > 1.00)
                        {
                            b_reactive_powerfactor = b_reactive_powerfactor > 0 ? 1.00 : -1.00; //处理波动问题
                        }
                        else
                        {
                            EM_VALUE.B_Phase_parameter.b_reactive_powerfactor  = b_reactive_powerfactor;
                        }
                    }
                }

            }

            //判断电流方向
            currentDirection(EM_VALUE.B_Phase_parameter.Ib, EM_VALUE.B_Phase_parameter.b_active_powerfactor, EM_VALUE.B_Phase_parameter.b_reactive_powerfactor, BPhy);

            //log_print2(0X05,"factorB:%0.2f,%0.2f\r\n",EM_VALUE.B_Phase_parameter.b_active_powerfactor,EM_VALUE.B_Phase_parameter.b_reactive_powerfactor);
            //计算U-I的夹角
            if(only_BPhy_flag == 1 || ABCPhy_flag == 1) //刷新UI角标志
            {
                if((int32_t)(EM_VALUE.B_Phase_parameter.Ib * 100)  >= 20)
                {
                    EM_VALUE.B_Phase_parameter.b_angle = calculatePhaseAngle(Phyadd, EM_VALUE.B_Phase_parameter.Pb_apparent, EM_VALUE.B_Phase_parameter.b_active_powerfactor, EM_VALUE.B_Phase_parameter.b_reactive_powerfactor);
                    determineRangeValue(EM_VALUE.B_Phase_parameter.b_angle);//刷新UI角
                }
            }

            memset(gs_RacCtrl.rev_Buf, 0, sizeof(gs_RacCtrl.rev_Buf));
        }
        break;

        case CPhy:
        {
            /*******************************展示数值计算（C相有功、无功、频率、电流、电压对应的hex）******************************************/
            uint8_t active_power[4] = {gs_RacCtrl.rev_Buf[6], gs_RacCtrl.rev_Buf[5], gs_RacCtrl.rev_Buf[4], gs_RacCtrl.rev_Buf[3]}; //有功
            uint8_t reactive_power[4] = {gs_RacCtrl.rev_Buf[10], gs_RacCtrl.rev_Buf[9], gs_RacCtrl.rev_Buf[8], gs_RacCtrl.rev_Buf[7]}; //无功
            uint8_t frequency[4] = {gs_RacCtrl.rev_Buf[14], gs_RacCtrl.rev_Buf[13], gs_RacCtrl.rev_Buf[12], gs_RacCtrl.rev_Buf[11]}; //频率
            uint8_t current[4] = {gs_RacCtrl.rev_Buf[18], gs_RacCtrl.rev_Buf[17], gs_RacCtrl.rev_Buf[16], gs_RacCtrl.rev_Buf[15]}; //电流
            uint8_t volage[4] = {gs_RacCtrl.rev_Buf[22], gs_RacCtrl.rev_Buf[21], gs_RacCtrl.rev_Buf[20], gs_RacCtrl.rev_Buf[19]}; //电压
            uint8_t zxdatreg[4] = {gs_RacCtrl.rev_Buf[54], gs_RacCtrl.rev_Buf[53], gs_RacCtrl.rev_Buf[52], gs_RacCtrl.rev_Buf[51]}; //
            uint8_t zxdat[4] = {gs_RacCtrl.rev_Buf[58], gs_RacCtrl.rev_Buf[57], gs_RacCtrl.rev_Buf[56], gs_RacCtrl.rev_Buf[55]}; //
            uint8_t phdat[4] = {gs_RacCtrl.rev_Buf[62], gs_RacCtrl.rev_Buf[61], gs_RacCtrl.rev_Buf[60], gs_RacCtrl.rev_Buf[59]};
            uint8_t t8baud[4] = {gs_RacCtrl.rev_Buf[70], gs_RacCtrl.rev_Buf[69], gs_RacCtrl.rev_Buf[68], gs_RacCtrl.rev_Buf[67]};

            em_register.C_phase_power.real_active_power_C = (active_power[0] << 24) | (active_power[1] << 16) | (active_power[2] << 8) | active_power[3];
            em_register.C_phase_power.real_reactive_power_C = (reactive_power[0] << 24) | (reactive_power[1] << 16) | (reactive_power[2] << 8) | reactive_power[3];
            int32_t frequency_C = (frequency[0] << 24) | (frequency[1] << 16) | (frequency[2] << 8) | frequency[3];
            int32_t am_average_C = (current[0] << 24) | (current[1] << 16) | (current[2] << 8) | current[3];
            int32_t volt_average_C = (volage[0] << 24) | (volage[1] << 16) | (volage[2] << 8) | volage[3];
            int32_t zxdatreg_C = (zxdatreg[0] << 24) | (zxdatreg[1] << 16) | (zxdatreg[2] << 8) | zxdatreg[3];
            int32_t zxdat_C = (zxdat[0] << 24) | (zxdat[1] << 16) | (zxdat[2] << 8) | zxdat[3];
            int32_t phdat_C = (phdat[0] << 24) | (phdat[1] << 16) | (phdat[2] << 8) | phdat[3];
            int32_t t8baud_C = (t8baud[0] << 24) | (t8baud[1] << 16) | (t8baud[2] << 8) | t8baud[3];


            //处理数据跳变情况，根据最小电流20MA启动为4200,这里取值3000，确保数据稳定
            //log_print2(0X05,"power_C:%d,%d\r\n",em_register.C_phase_power.real_active_power_C,em_register.C_phase_power.real_reactive_power_C);
//													if(abs(em_register.C_phase_power.real_active_power_C) < active_power_constant)
//													{
//														 em_register.C_phase_power.real_active_power_C=0;
//													}
//													if(abs(em_register.C_phase_power.real_reactive_power_C) < active_power_constant)
//													{
//														 em_register.C_phase_power.real_reactive_power_C=0;
//													}

            //log_print2(0X05,"power_C_after:%d,%d\r\n",em_register.C_phase_power.real_active_power_C,em_register.C_phase_power.real_reactive_power_C);
            /*******************************补码转源码**************************************************/
            int32_t active_power_C = bm_to_ym(em_register.C_phase_power.real_active_power_C);
            em_register.C_phase_power.reactive_power_C = bm_to_ym(em_register.C_phase_power.real_reactive_power_C);
            em_register.C_phase_power.frequency_C = bm_to_ym(frequency_C);
            am_average_C = bm_to_ym(am_average_C);
            volt_average_C = bm_to_ym(volt_average_C);
            em_register.C_phase_power.zxdatreg_C = bm_to_ym(zxdatreg_C);
            em_register.C_phase_power.zxdat_C = bm_to_ym(zxdat_C);
            em_register.C_phase_power.phdat_C = bm_to_ym(phdat_C);
            em_register.C_phase_power.t8baud_C = bm_to_ym(t8baud_C) * 2;


            float_t zero_Pc = (float_t)active_power_C / (float_t)em_config.ratio_PA;  //C相功率
            float_t zero_Ic = (float_t)am_average_C / (float_t)em_config.ratio_IA; //C相电流
            float_t zero_Vc = (float_t)volt_average_C / (float_t)em_config.ratio_volt; //C相电压

            //log_print2(0X05,"power_C:%.2f,%.2f\r\n",zero_Ic,zero_Pc);

            //潜动处理
//            if(fabs(zero_Pc) < 0.10) //功率在正负1W内，则不做功
//            {
//                //zero_Ic = 0;//电流归0
//                zero_Pc = 0;//功率归0
//            }

            if(fabs(zero_Ic) <= 0.0055) //小于5.5MA则清0不计
            {
                zero_Ic = 0;
                zero_Pc = 0;
            }


            PowerData zero_data = calculateZeroAdjustment(zero_Vc, zero_Ic, zero_Pc, 2); //掉零线检测

            if(zero_data.current != 0 && zero_data.power != 0 && zero_data.voltage != 0)
            {
                EM_VALUE.C_Phase_parameter.Ic = (float_t)zero_data.current * em_config.current_coefficient; //C相电流
                EM_VALUE.C_Phase_parameter.Vc = (float_t)zero_data.voltage * em_config.voltage_coefficient; //C相电压
                EM_VALUE.C_Phase_parameter.Pc = (float_t)zero_data.power * em_config.current_coefficient*em_config.voltage_coefficient;  //C相功率

                em_register.C_phase_power.active_power_C = zero_data.active_power*em_config.current_coefficient*em_config.voltage_coefficient;;
                em_register.C_phase_power.am_average_C = zero_data.current*em_config.current_coefficient;
                em_register.C_phase_power.volt_average_C = zero_data.voltage*em_config.voltage_coefficient;;
            }
            else
            {
                EM_VALUE.C_Phase_parameter.Ic = zero_Ic * em_config.current_coefficient; //C相电流
                EM_VALUE.C_Phase_parameter.Vc = zero_Vc * em_config.voltage_coefficient; //C相电压
                EM_VALUE.C_Phase_parameter.Pc = zero_Pc * em_config.current_coefficient*em_config.voltage_coefficient;  //C相功率
                em_register.C_phase_power.active_power_C = active_power_C*em_config.current_coefficient*em_config.voltage_coefficient;;
                em_register.C_phase_power.am_average_C = am_average_C*em_config.current_coefficient;
                em_register.C_phase_power.volt_average_C = volt_average_C*em_config.voltage_coefficient;;
            }


            EM_VALUE.C_Phase_parameter.real_Pc = (float_t)em_register.C_phase_power.real_active_power_C / (float_t)em_config.ratio_PA*em_config.current_coefficient*em_config.voltage_coefficient; //实际C相功率 //B相电压
            EM_VALUE.C_Phase_parameter.Qc = (float_t)em_register.C_phase_power.reactive_power_C / (float_t)em_config.ratio_PA*em_config.voltage_coefficient*em_config.current_coefficient;  //C相电压
            EM_VALUE.C_Phase_parameter.real_Qc = (float_t)em_register.C_phase_power.real_reactive_power_C / (float_t)em_config.ratio_PA*em_config.current_coefficient*em_config.voltage_coefficient;  //C相功率
            //EM_VALUE.A_Phase_parameter.a_frequency = 0.00390625*4800*((float_t)em_register.C_phase_power.t8baud_C / (float_t)em_register.C_phase_power.frequency_C); //C相频率
            float frequency_curr = 0.00390625 * 4800 * ((float_t)em_register.C_phase_power.t8baud_C / (float_t)em_register.C_phase_power.frequency_C); //C相频率

            if(frequency_curr != 0)
            {
                EM_VALUE.C_Phase_parameter.c_frequency = (float)round(frequency_curr);
            }


            //log_print2(0X05,"frequencyC:%.2f,%.2f,%.2f\r\n",EM_VALUE.C_Phase_parameter.c_frequency,EM_VALUE.C_Phase_parameter.real_Pc,EM_VALUE.C_Phase_parameter.real_Qc);
            EM_VALUE.C_Phase_parameter.Pc_apparent = (float_t)sqrt(EM_VALUE.C_Phase_parameter.Pc * EM_VALUE.C_Phase_parameter.Pc + EM_VALUE.C_Phase_parameter.Qc * EM_VALUE.C_Phase_parameter.Qc);

            //log_print2(0X05,"EM_VALUE_C:%f, %f, %f, %f\r\n",(float_t)em_config.ratio_PA, EM_VALUE.C_Phase_parameter.real_Pc,EM_VALUE.C_Phase_parameter.Qc,EM_VALUE.C_Phase_parameter.Pc_apparent);

            if(EM_VALUE.C_Phase_parameter.Pc_apparent == 0) //避免输出NAN
            {
                EM_VALUE.C_Phase_parameter.c_active_powerfactor = 0;
                EM_VALUE.C_Phase_parameter.c_reactive_powerfactor = 0;
            }
            else
            {
                float c_active_powerfactor = (EM_VALUE.C_Phase_parameter.real_Pc) / (EM_VALUE.C_Phase_parameter.Pc_apparent); //A路功率因数
                float c_reactive_powerfactor = (EM_VALUE.C_Phase_parameter.real_Qc) / (EM_VALUE.C_Phase_parameter.Pc_apparent);//A路功率因数

                //log_print2(0X05,"FactorC:%.2f,%.2f\r\n",c_active_powerfactor,c_reactive_powerfactor);
                if(EM_VALUE.C_Phase_parameter.Ic == 0) //置0
                {
                    EM_VALUE.C_Phase_parameter.c_active_powerfactor  = 0;
                    EM_VALUE.C_Phase_parameter.c_reactive_powerfactor  = 0;
                }
                else
                {
                    //处理功率因素
                    if(fabs(c_active_powerfactor) < 0.05) //在正负0.1内视为0
                    {
                        EM_VALUE.C_Phase_parameter.c_active_powerfactor = 0;
                    }
                    else
                    {
                        if(c_active_powerfactor > 1.10) //超限异常归0
                        {
                            EM_VALUE.C_Phase_parameter.c_active_powerfactor  = 0;
                        }
                        else if(c_active_powerfactor > 1.00)
                        {
                            EM_VALUE.C_Phase_parameter.c_active_powerfactor = c_active_powerfactor > 0 ? 1.00 : -1.00; //波理波动问题
                        }
                        else
                        {
                            EM_VALUE.C_Phase_parameter.c_active_powerfactor = c_active_powerfactor;
                        }

                    }

                    if(fabs(c_reactive_powerfactor) < 0.05) //在正负0.1内视为0
                    {
                        EM_VALUE.C_Phase_parameter.c_reactive_powerfactor  = 0;
                    }
                    else
                    {
                        if(c_reactive_powerfactor > 1.10) //超限异常归0
                        {
                            EM_VALUE.C_Phase_parameter.c_reactive_powerfactor  = 0;
                        }
                        else if(c_reactive_powerfactor > 1.00)
                        {
                            c_reactive_powerfactor = c_reactive_powerfactor > 0 ? 1.00 : -1.00; //处理波动问题
                        }
                        else
                        {
                            EM_VALUE.C_Phase_parameter.c_reactive_powerfactor  = c_reactive_powerfactor;
                        }
                    }
                }

            }

            //判断电流方向
            currentDirection(EM_VALUE.C_Phase_parameter.Ic, EM_VALUE.C_Phase_parameter.c_active_powerfactor, EM_VALUE.C_Phase_parameter.c_reactive_powerfactor, CPhy);

            //log_print2(0X05,"factorC:%0.2f,%0.2f\r\n",EM_VALUE.C_Phase_parameter.c_active_powerfactor,EM_VALUE.C_Phase_parameter.c_reactive_powerfactor);

            //计算U-I的夹角
            if(only_CPhy_flag == 1 || ABCPhy_flag == 1) //刷新UI角标志
            {
                if((int32_t)(EM_VALUE.C_Phase_parameter.Ic * 100)  >= 20)
                {
                    EM_VALUE.C_Phase_parameter.c_angle = calculatePhaseAngle(Phyadd, EM_VALUE.C_Phase_parameter.Pc_apparent, EM_VALUE.C_Phase_parameter.c_active_powerfactor, EM_VALUE.C_Phase_parameter.c_reactive_powerfactor);
                    determineRangeValue(EM_VALUE.C_Phase_parameter.c_angle);//刷新UI角
                }
            }

            memset(gs_RacCtrl.rev_Buf, 0, sizeof(gs_RacCtrl.rev_Buf));
            //log_print2(0X05,"EM_VALUE.C_Phase_parameter.c_angle: %.2f,\r\n",EM_VALUE.C_Phase_parameter.c_angle);
        }
        break;

        case DPhy:
        {
            /*******************************展示数值计算（D相有功、无功、频率、电流、电压对应的hex）******************************************/
            uint8_t frequency[4] = {gs_RacCtrl.rev_Buf[14], gs_RacCtrl.rev_Buf[13], gs_RacCtrl.rev_Buf[12], gs_RacCtrl.rev_Buf[11]}; //频率
            uint8_t current[4] = {gs_RacCtrl.rev_Buf[18], gs_RacCtrl.rev_Buf[17], gs_RacCtrl.rev_Buf[16], gs_RacCtrl.rev_Buf[15]}; //电流
            uint8_t volage[4] = {gs_RacCtrl.rev_Buf[22], gs_RacCtrl.rev_Buf[21], gs_RacCtrl.rev_Buf[20], gs_RacCtrl.rev_Buf[19]}; //电压
            uint8_t t8baud[4] = {gs_RacCtrl.rev_Buf[70], gs_RacCtrl.rev_Buf[69], gs_RacCtrl.rev_Buf[68], gs_RacCtrl.rev_Buf[67]};

            int32_t frequency_D = (frequency[0] << 24) | (frequency[1] << 16) | (frequency[2] << 8) | frequency[3];
            int32_t am_average_D = (current[0] << 24) | (current[1] << 16) | (current[2] << 8) | current[3];
            int32_t volt_average_D = (volage[0] << 24) | (volage[1] << 16) | (volage[2] << 8) | volage[3];
            int32_t t8baud_D = (t8baud[0] << 24) | (t8baud[1] << 16) | (t8baud[2] << 8) | t8baud[3];


            //log_print2(0X05,"power_D:%d,%d\r\n",em_register.D_phase_power.real_active_power_D,em_register.D_phase_power.real_reactive_power_D);

            /*******************************补码转源码**************************************************/
            em_register.D_phase_power.frequency_D = bm_to_ym(frequency_D);
            am_average_D = bm_to_ym(am_average_D);
            volt_average_D = bm_to_ym(volt_average_D);
            em_register.D_phase_power.t8baud_D = bm_to_ym(t8baud_D) * 2;


            //float_t zero_Id = (float_t)am_average_D / (float_t)em_config.ratio_IA; //D相电流
						float_t zero_Id = (float_t)am_average_D / (float_t)em_config.ratio_ID;    //D相电流
            float_t zero_Vd = (float_t)volt_average_D / (float_t)em_config.ratio_volt; //D相电压

            EM_VALUE.D_Phase_parameter.Id = zero_Id; //D相电流
            EM_VALUE.D_Phase_parameter.Vd = zero_Vd; //D相电压
            em_register.D_phase_power.am_average_D = am_average_D;
            em_register.D_phase_power.volt_average_D = volt_average_D;

            //log_print2(0X05,"phase_D:%.2f,%.2f\r\n",zero_Id,zero_Vd);
            memset(gs_RacCtrl.rev_Buf, 0, sizeof(gs_RacCtrl.rev_Buf));

            //log_print2(0X05,"Factor: %.2f, %.2f, %.2f, %.2f\r\n",EM_VALUE.A_Phase_parameter.a_active_powerfactor,EM_VALUE.B_Phase_parameter.b_active_powerfactor,EM_VALUE.C_Phase_parameter.c_active_powerfactor,EM_VALUE.D_Phase_parameter.d_active_powerfactor);
            //log_print2(0X05,"Re-Factor: %.2f, %.2f, %.2f, %.2f\r\n",EM_VALUE.A_Phase_parameter.a_reactive_powerfactor,EM_VALUE.B_Phase_parameter.b_reactive_powerfactor,EM_VALUE.C_Phase_parameter.c_reactive_powerfactor,EM_VALUE.D_Phase_parameter.d_reactive_powerfactor);

            //log_print2(0X05,"FREQ: %.2f, %.2f, %.2f",EM_VALUE.A_Phase_parameter.a_frequency,EM_VALUE.B_Phase_parameter.b_frequency,EM_VALUE.C_Phase_parameter.c_frequency);
            //log_print2(0X05,"U-I: %.2f, %.2f, %.2f, %.2f\r\n",EM_VALUE.A_Phase_parameter.a_frequency,EM_VALUE.A_Phase_parameter.a_angle,EM_VALUE.B_Phase_parameter.b_angle,EM_VALUE.C_Phase_parameter.c_angle);
        }
        break;
    }

    memset(gs_RacCtrl.rev_Buf, 0, sizeof(gs_RacCtrl.rev_Buf));//清空采集数据
}

//进入低功耗，清除计量临时数据
void clear_measurement_data(void)
{
    memset(&em_register.A_phase_power, 0, sizeof(A_phase_power_t));
    memset(&em_register.B_phase_power, 0, sizeof(B_phase_power_t));
    memset(&em_register.C_phase_power, 0, sizeof(C_phase_power_t));
    memset(&em_register.D_phase_power, 0, sizeof(D_phase_power_t));

    //清除A，B，C三相数据 ，D零线数据
    memset(&EM_VALUE.A_Phase_parameter, 0, sizeof(A_Phase_parameter_t));
    memset(&EM_VALUE.B_Phase_parameter, 0, sizeof(B_Phase_parameter_t));
    memset(&EM_VALUE.C_Phase_parameter, 0, sizeof(C_Phase_parameter_t));
    memset(&EM_VALUE.D_Phase_parameter, 0, sizeof(D_Phase_parameter_t));

    three_phase_angle_flag = 0;
    only_APhy_flag = 0;
    only_BPhy_flag = 0;
    only_CPhy_flag = 0;
    em_register.A_phase_power.am_diretct = 2;
    em_register.B_phase_power.am_diretct = 2;
    em_register.C_phase_power.am_diretct = 2;
}

uint8_t Balance_Date_flag = 0;

//void BroadcastWriteRaccoon(uint32_t Data,uint16_t Addr)
//{
//    uint8_t i;
//    volatile uint8_t ucSum;
//
//    gs_RacCtrl.sen_Buf[0] = 0x7d;
//    gs_RacCtrl.sen_Buf[1] = (uint8_t)((Addr&0x0f00)>>4)+RacBroadcast;
//    gs_RacCtrl.sen_Buf[2] = (uint8_t)(Addr&0x00ff);
//
//    gs_RacCtrl.sen_Buf[3] = (uint8_t)(Data&0x000000ff);
//    gs_RacCtrl.sen_Buf[4] = (uint8_t)((Data&0x0000ff00)>>8);
//    gs_RacCtrl.sen_Buf[5] = (uint8_t)((Data&0x00ff0000)>>16);
//    gs_RacCtrl.sen_Buf[6] = (uint8_t)((Data&0xff000000)>>24);
//    //计算校验和
//    gs_RacCtrl.sen_Buf[7] =  gs_RacCtrl.sen_Buf[0];
//    for(i=1;i<7;i++)
//    {
//        gs_RacCtrl.sen_Buf[7] += gs_RacCtrl.sen_Buf[i];
//    }
//
//    gs_RacCtrl.sen_Buf[7]  = ~gs_RacCtrl.sen_Buf[7];
//    gs_RacCtrl.sen_Buf[7]  = gs_RacCtrl.sen_Buf[7]+0x33;

//    PHACtrlEnable();                //3路发送均开启 zyj 11.4
//    PHBCtrlEnable();
//    PHCCtrlEnable();

//    gs_RacCtrl.ucStatus=Rac_Send;       //进入发送状态
//    gs_RacCtrl.ucSendLen=8;
//    gs_RacCtrl.ucSendPoint=0;
//    gs_RacCtrl.ucRevLen=0;
//    gs_RacCtrl.ucRevPoint=0;
//    gs_RacPhy.uc_Uartstat |= flgEtBwrite;
//    //V9260Start_Send();                  //开启发送
//    Uart5_Transmit();   //将组的包通过串口5发送数据
//
//		WDT_Clear();
//    Delay_ms(30);
//
//    gs_RacPhy.uc_Uartstat &= ~flgEtBwrite;
//    //Clashout();
//
//    PHACtrlDisable();
//    PHBCtrlDisable();
//    PHCCtrlDisable();
//}




//float Cal_RealPHDat(uint32_t ul_ZXDatReg, uint32_t ul_ZXDat, uint32_t ul_PHDat, uint32_t T8Baud)
//{
//  static float tmp;
//
//  tmp = (float)ul_PHDat - ((float)ul_ZXDat*512 / (float)((int32_t)ul_ZXDat - (int32_t)ul_ZXDatReg));
//
////  tmp = tmp * 20 / ((float)T8Baud / 5376 * 128);
//  tmp = tmp / ((float)T8Baud * Actual_BAUDRate/ 26214400);
//
//  return tmp;
//}

//float Cal_RealSample(uint32_t ul_hz)
//{
//  float tmp;
//
//  tmp = 327680000 / (float)ul_hz;
//
//  return tmp;
//}



uint8_t ReadRaccoon(uint16_t Addr, uint8_t num, uint8_t Phyadd)
{
    uint8_t i;
    volatile uint8_t ucSum;

    gs_RacCtrl.sen_Buf[0] = 0x7d;

    gs_RacCtrl.sen_Buf[1] = (uint8_t)((Addr & 0x0f00) >> 4) + RacRead; //V9240没有片选地址，默认0；zyj 11.4
    gs_RacCtrl.sen_Buf[2] = (uint8_t)(Addr & 0x00ff);

    gs_RacCtrl.sen_Buf[3] = num;                   //num：需要读取多少字的内容
    gs_RacCtrl.sen_Buf[4] = 0;
    gs_RacCtrl.sen_Buf[5] = 0;
    gs_RacCtrl.sen_Buf[6] = 0;
    gs_RacCtrl.sen_Buf[7] = 0;                    //sum 清零

    for(i = 0; i < 7; i++)
    {
        gs_RacCtrl.sen_Buf[7] += gs_RacCtrl.sen_Buf[i];
    }

    gs_RacCtrl.sen_Buf[7]  = ~gs_RacCtrl.sen_Buf[7];
    gs_RacCtrl.sen_Buf[7]  = gs_RacCtrl.sen_Buf[7] + 0x33;

    switch(Phyadd)          //GPIO控制V9240通信 开启 zyj 11.4
    {
        case APhy:
            PHACtrlEnable();
            break;

        case BPhy:
            PHBCtrlEnable();
            break;

        case CPhy:
            PHCCtrlEnable();
            break;

        case DPhy:
            PHDCtrlEnable();
            break;
    }

    gs_RacCtrl.ucStatus = Rac_Send;     //进入发送状态

    gs_RacCtrl.ucSendLen = 8;
    gs_RacCtrl.ucSendPoint = 0;
    gs_RacCtrl.ucRevLen = (num * 4) +4;
    gs_RacCtrl.ucRevPoint = 0;
    gs_RacPhy.uc_Uartstat |= flgEtread;
    gs_RacPhy.uc_Phystat = Phyadd;//变更状态

    Uart5_Transmit();

    WDT_Clear();
    Delay_ms(30);//延时30MS

    ucSum = 0;

    for(i = 0; i < (num * 4) +3; i++)      //读取不超过255个字节
    {
        ucSum += gs_RacCtrl.rev_Buf[i];
    }

    ucSum = ~ucSum;
    ucSum += 0x33;
    //Clashout();

    switch(Phyadd)          //GPIO控制V9240通信 关闭 zyj 11.4
    {
        case APhy:
            PHACtrlDisable();
            break;

        case BPhy:
            PHBCtrlDisable();
            break;

        case CPhy:
            PHCCtrlDisable();
            break;

        case DPhy:
            PHDCtrlDisable();
            break;
    }

    if(gs_RacCtrl.rev_Buf[num * 4 + 3] == ucSum)
    {
        return true;
    }
    else
    {
        return false;
    }
}




/**********************************************************************
**函数原型:	void ABCPhase_status_reset(void)
**函数作用:	各相检测正常时重置状态
**入口参数:	无
**出口参数:	无
************************************************************************/
void ABCPhase_status_reset(void)
{
    if(gs_RacPhy.uc_Phystat == APhy) //A相
    {
        gs_RacCtrl.a_rev_wait = 0;
        APhy_power_flag = 1;//A相上电
        only_APhy_flag = 1;
        product_process(2, 10060, 1); //变更检测状态为成功
    }
    else if(gs_RacPhy.uc_Phystat == BPhy)  //B相
    {
        gs_RacCtrl.b_rev_wait = 0;
        BPhy_power_flag = 1;//B相上电
        only_BPhy_flag = 1;
        product_process(2, 10061, 1); //变更检测状态为成功
    }
    else if(gs_RacPhy.uc_Phystat == CPhy)  //C相
    {
        gs_RacCtrl.c_rev_wait = 0;
        CPhy_power_flag = 1;//C相上电
        only_CPhy_flag = 1;
        product_process(2, 10062, 1); //变更检测状态为成功
    }
    else if(gs_RacPhy.uc_Phystat == DPhy)  //零线
    {
        gs_RacCtrl.d_rev_wait = 0;
//		DPhy_power_flag = 1;//D相上电
//		if(EM_VALUE.D_Phase_parameter.Id > 0.028){
//			only_DPhy_flag = 1;
//		}else{
//			only_DPhy_flag = 0;
//		}
        product_process(2, 10063, 1); //变更检测状态为成功
    }

    if(only_APhy_flag == 1 && only_BPhy_flag == 1 && only_CPhy_flag == 1)
    {
        ABCPhy_flag = 1;
    }
    else
    {
        ABCPhy_flag = 0;
    }
}

/**********************************************************************
**函数原型:	void ABCPhase_status_check(void)
**函数作用:	当某一相采样超时，则变更状态，同时做相关处理，确保其他相位正常工作
**入口参数:	无
**出口参数:	无
************************************************************************/
void ABCPhase_status_check(void)
{
    if(gs_RacPhy.uc_Phystat == APhy) //A相
    {
        gs_RacCtrl.a_rev_wait++;

        if(gs_RacCtrl.a_rev_wait >= 3) //A相采样超时，掉电
        {
            only_APhy_flag = 0;//变更相位状态
            APhy_power_flag = 0;//A相位断电

            product_process(2, 10060, 0); //变更检测状态为失败
            memset(&em_register.A_phase_power, 0, sizeof(A_phase_power_t));//变更采样数据
            memset(&EM_VALUE.A_Phase_parameter, 0, sizeof(A_Phase_parameter_t));//变更计量数据
        }

        //log_print2(0X05,"a_rev_wait:[%d]\r\n",gs_RacCtrl.a_rev_wait);
    }
    else if(gs_RacPhy.uc_Phystat == BPhy)  //B相
    {
        gs_RacCtrl.b_rev_wait++;

        if(gs_RacCtrl.b_rev_wait >= 3) //B相采样超时，掉电
        {
            only_BPhy_flag = 0;//变更相位状态
            BPhy_power_flag = 0;//B相位断电

            product_process(2, 10061, 0); //变更检测状态为失败
            memset(&em_register.B_phase_power, 0, sizeof(B_phase_power_t));//变更采样数据
            memset(&EM_VALUE.B_Phase_parameter, 0, sizeof(B_Phase_parameter_t));//变更计量数据
        }

        //log_print2(0X05,"b_rev_wait:[%d]\r\n",gs_RacCtrl.b_rev_wait);
    }
    else if(gs_RacPhy.uc_Phystat == CPhy)  //C相
    {
        gs_RacCtrl.c_rev_wait++;

        if(gs_RacCtrl.c_rev_wait >= 3) //C相采样超时，掉电
        {
            only_CPhy_flag = 0;//变更相位状态
            CPhy_power_flag = 0;//C相位断电

            product_process(2, 10062, 0); //变更检测状态为失败
            memset(&em_register.C_phase_power, 0, sizeof(C_phase_power_t));//变更采样数据
            memset(&EM_VALUE.C_Phase_parameter, 0, sizeof(C_Phase_parameter_t));//变更计量数据
        }

        //log_print2(0X05,"c_rev_wait:[%d]\r\n",gs_RacCtrl.c_rev_wait);
    }
    else if(gs_RacPhy.uc_Phystat == DPhy)  //零线
    {
        gs_RacCtrl.d_rev_wait++;

        if(gs_RacCtrl.d_rev_wait >= 3) //零线采样超时，掉电
        {
            //only_DPhy_flag = 0;//变更相位状态
            DPhy_power_flag = 0;//零线断电

            product_process(2, 10063, 0); //变更检测状态为失败
            memset(&em_register.D_phase_power, 0, sizeof(D_phase_power_t));//变更采样数据
            memset(&EM_VALUE.D_Phase_parameter, 0, sizeof(D_Phase_parameter_t));//变更计量数据
        }

        //log_print2(0X05,"d_rev_wait:[%d]\r\n",gs_RacCtrl.d_rev_wait);
    }

    if(only_APhy_flag == 1 && only_BPhy_flag == 1 && only_CPhy_flag == 1)
    {
        ABCPhy_flag = 1;
    }
    else
    {
        ABCPhy_flag = 0;
    }

//		//当三相均不正常时，判断为启动初始化异常，计量重新init
    if(APhy_power_flag == 0 && BPhy_power_flag == 0 && CPhy_power_flag == 0)
    {
        three_pha_em_init();  //计量初始化
        //log_print2(0X05,"ABC-offline,reset\r\n");
    }
}

/**********************************************************************
**函数原型:	void ABCPhase_T8BAUD_read(void)
**函数作用:	T8寄存器采样
**入口参数:	无
**出口参数:	无
************************************************************************/
//bool ABCPhase_T8BAUD_read(void) {
//	 PHACtrlDisable();
//   PHBCtrlDisable();
//   PHCCtrlDisable();
//	 PHDCtrlDisable();
//
//  if(ReadRaccoon(T8BAUD, 5, APhy))
//	{
//		ABCPhase_status_reset();
//	}else{
//		ABCPhase_status_check();
//		//log_print2(0X05,"a-timout\r\n");
//	}
//
//	if(ReadRaccoon(T8BAUD, 5, BPhy))
//	{
//		ABCPhase_status_reset();
//	}else{
//		ABCPhase_status_check();
//		//log_print2(0X05,"b-timout\r\n");
//	}
//
//	if(ReadRaccoon(T8BAUD, 5, CPhy))
//	{
//		ABCPhase_status_reset();
//	}else{
//		ABCPhase_status_check();
//		//log_print2(0X05,"c-timout\r\n");
//	}
//
//	if(ReadRaccoon(T8BAUD, 5, DPhy))
//	{
//		ABCPhase_status_reset();
//	}else{
//		ABCPhase_status_check();
//		//log_print2(0X05,"d-timout\r\n");
//	}
//
//	return true;
//}



Read_ABC_Phase_t Read_ABC_Phase = A;
/**********************************************************************
**函数原型:	void ABCPhase_data_read(void)
**函数作用:	电能采集
**入口参数:	无
**出口参数:	无
************************************************************************/
bool ABCPhase_data_read(void)
{
    bool flag = false;
    Word32 TempValue;
    PHACtrlDisable();//关闭A相通道
    PHBCtrlDisable();//关闭B相通道
    PHCCtrlDisable();//关闭C相通道
    PHDCtrlDisable();//关闭D相通道

    switch (Read_ABC_Phase)
    {
        case A:
            if(ReadRaccoon(SysSts, 1, APhy))
            {
                memcpy((uint8_t*)TempValue.byte, gs_RacCtrl.rev_Buf + 3, 4);

                if( TempValue.lword & EBIT2)  //CHKERR位
                {
                    //log_print2(0X05,"a-poweron\r\n");
                    UpdateRaccoonParaABC(APhy);
                }

                ABCPhase_status_reset();
                ReadRaccoonInt(PAAVG, 17, APhy); // 读取电量
                flag = true;
            }
            else
            {
                flag = false;
                ABCPhase_status_check();//状态检查变更
                //log_print2(0X05,"a-poweroff\r\n");
            }

            Read_ABC_Phase = B; // 转换到B相
            break;

        case B:
            if(ReadRaccoon(SysSts, 1, BPhy))
            {
                memcpy((uint8_t*)TempValue.byte, gs_RacCtrl.rev_Buf + 3, 4);

                if( TempValue.lword & EBIT2)  //CHKERR位
                {
                    //log_print2(0X05,"b-poweron\r\n");
                    UpdateRaccoonParaABC(BPhy);
                }

                ABCPhase_status_reset();
                ReadRaccoonInt(PAAVG, 17, BPhy);
                flag = true;
            }
            else
            {
                flag = false;
                ABCPhase_status_check();
                //log_print2(0X05,"b-poweroff\r\n");
            }

            Read_ABC_Phase = C; // 转换到C相
            break;

        case C:
            if(ReadRaccoon(SysSts, 1, CPhy))
            {
                memcpy((uint8_t*)TempValue.byte, gs_RacCtrl.rev_Buf + 3, 4);

                if( TempValue.lword & EBIT2)  //CHKERR位
                {
                    //log_print2(0X05,"c-poweron\r\n");
                    UpdateRaccoonParaABC(CPhy);
                }

                ABCPhase_status_reset();
                ReadRaccoonInt(PAAVG, 17, CPhy);
                flag = true;
            }
            else
            {
                flag = false;
                ABCPhase_status_check();
                //log_print2(0X05,"c-poweroff\r\n");
            }

            Read_ABC_Phase = D; // 转换到D相
            break;

        case D:
            if(ReadRaccoon(SysSts, 1, DPhy))
            {
                memcpy((uint8_t*)TempValue.byte, gs_RacCtrl.rev_Buf + 3, 4);

                if( TempValue.lword & EBIT2)  //CHKERR位
                {
                    //log_print2(0X05,"d-poweron\r\n");
                    UpdateRaccoonParaABC(DPhy);
                }

                ABCPhase_status_reset();
                ReadRaccoonInt(PAAVG, 17, DPhy);
                flag = true;
            }
            else
            {
                flag = false;
                ABCPhase_status_check();
                //log_print2(0X05,"d-poweroff\r\n");
            }

            Read_ABC_Phase = A; // 转换到A相
            break;


    }

    return flag;
}
extern void three_pha_puse_process(void);
uint8_t reinit_sum;

/**********************************************************************
**函数原型:	void three_pha_check(void)
**函数作用:	电能采集流程
**入口参数:	无
**出口参数:	无
************************************************************************/
void three_pha_check()
{
    switch (three_phase_process)
    {
//						case three_phase_power_t8buad:
//						{
//							ABCPhase_T8BAUD_read();
//							three_phase_process = three_phase_data_read;
//						}
//						break;

        case three_phase_data_read:
        {
            // 数据获取
            if(ABCPhase_data_read()) //三相电压电流功率寄存器数据读取
            {
                three_phase_process = three_phase_data_recv;
            }

        }
        break;

        case three_phase_data_recv:
        {
            // 数据校验
            if(gs_RacCtrl.ucStatus != Rac_WaitPro &&  uw_Delay_Pha_1ms > 0) //接收未完成,等待
            {
                break;
            }

            uint8_t ucSum = 0;

            for(i = 0; i < (17 * 4) +3; i++)      //读取不超过255个字节
            {
                ucSum += gs_RacCtrl.rev_Buf[i];
            }

            ucSum = ~ucSum;
            ucSum += 0x33;

            if(gs_RacCtrl.rev_Buf[17 * 4 + 3] == ucSum)
            {
                three_phase_process = three_phase_power_acqure;//解析数据
                //ABCPhase_status_reset();//重置计数状态
                product_process(2, 1006, 1);															//变更检测状态为成功
            }
            else
            {
                //ABCPhase_status_check();//超时处理
                three_phase_process = three_phase_data_read;//继续读下一相
                product_process(2, 1006, 0);															//变更检测状态为失败
            }
        }
        break;

        case three_phase_power_acqure:
        {
            // 得到实际数据

            ABCPhase_power_acqure(gs_RacPhy.uc_Phystat);            //三相电压电流读取

            if(gs_RacPhy.uc_Phystat == DPhy) //D相检测
            {
                three_phase_process = three_phase_Phase_detect;
            }
            else
            {
                three_phase_process = three_phase_data_read;
            }
        }
        break;

        case three_phase_Phase_detect:
        {
            LCD_special();//UI角度刷新
            screen_display_icon();//屏幕图标刷新


            three_pha_energy(0);  //用电量

            three_phase_process = three_phase_rate_set;
        }
        break;

        case three_phase_rate_set:
        {
            three_pha_rate_set();  //费率设置
            three_phase_process = three_phase_maxdemand;
        }
        break;

        case three_phase_maxdemand:
        {
            three_pha_max_demad();  //最大需量
            three_phase_process = three_phase_bypass;
        }
        break;

        case three_phase_bypass:
        {
            bypass_detection(); //旁路检测
            three_phase_process = three_phase_reversal;
        }
        break;

        case three_phase_reversal:
        {
            current_reversal_detection(); //反向电流检测
            three_phase_process = max_demand_screen;
        }
        break;

        case max_demand_screen:
        {
            max_demand_screen_data_obtain();//最大需量屏幕轮显数据获取
            three_phase_process = three_phase_data_read;
        }
        break;


    }


}
