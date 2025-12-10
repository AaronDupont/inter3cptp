/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■em.c
****摘    要：■计量模块
******************************************************************************************************/
#include "em.h"
em_Pulse_t em_Pulse = {0};
em_config_t em_config = {0};
em_Pulse_history_t em_Pulse_history = {0};

uint32_t write_em_time = 0;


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
    em_config.intput_v = ((float_t)rated_voltage * 360) / (1100360); 	//0.0719764440728489

    /*A 路电流采样使用 170μΩ锰铜，B 路电流采样用的是 5(60)A 2.5mA 的 CT 线圈*/
    em_config.intput_Ia = ((float_t)manganin_resistance * (float_t)rated_current) / 1000000;

    em_config.intput_Ib = ((float_t)transformer_parameter * (2 + 2)) / 1000;           // 0.008

    em_config.ratio_volt = (em_config.intput_v * 8 * 825272641) / rated_voltage;

    em_config.ratio_IA = (em_config.intput_Ia * 32 * 825272641) / (float_t)rated_current;

    em_config.ratio_IB = (em_config.intput_Ib * 4 * 825272641) / (float_t)rated_current ;

    em_config.ratio_PA = (em_config.intput_v * em_config.intput_Ia * 32 * 8 * 634300460) / (float_t)(rated_voltage * rated_current);

    em_config.ratio_PB = (em_config.intput_v * em_config.intput_Ib * 8 * 4 * 634300460) / (float_t)(rated_voltage * rated_current);

    em_config.start_threshold = ((1800000) / ((Pulse_constant) * (start_current / rated_current) * rated_voltage * rated_current * 16)) * 2048;

    em_config.Pulse_threshold = ((em_config.intput_v * em_config.intput_Ia * 32 * 8 * 634300460) / (float_t)(rated_voltage * rated_current) / (float_t)(Pulse_constant * 16384)) * 2048 * 1800000 ; //67983992  //74732126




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
**函数原型:	void em_checkdata_write(void)
**函数作用:	校表参数写入
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void em_checkdata_write()
{
    if (EM_WriteReg(EM_CFG_CKSUM, 0))   // 校验和清零
    {
        log_print(LL_ALL, "Failed to read a register of the EM_CFG_CKSUM \r\n");
    }

    if (EM_WriteReg(EM_CFG_CALI_RMSU, EM_CHECK.volt_value))   // 电压比差校正值
    {
        log_print(LL_ALL, "EM_CFG_CALI_RMSU write error\r\n");
    }

    if (EM_WriteReg(EM_CFG_CALI_RMSIA, EM_CHECK.IA_value))   // 电流a比差校正值
    {
        log_print(LL_ALL, "EM_CFG_CALI_RMSIA write error\r\n");
    }

    if (EM_WriteReg(EM_CFG_CALI_RMSIB, EM_CHECK.IB_value))   // 电流b比差校正值
    {
        log_print(LL_ALL, "EM_CFG_CALI_RMSIB write error\r\n");
    }

    //	EM_CHECK.IA_value_small = 0x1AFDC40;//0x1AFDC40
    if (EM_WriteReg(EM_CFG_RMS_DCIA, EM_CHECK.IA_value_small))   // 电流a小流比差校正值
    {
        log_print(LL_ALL, "EM_CFG_RMS_DCIA write error\r\n");
    }

    //	EM_CHECK.IB_value_small= 0x2177D10;//2177D10
    if (EM_WriteReg(EM_CFG_RMS_DCIB, EM_CHECK.IB_value_small))   // 电流b小流比差校正值
    {
        log_print(LL_ALL, "EM_CFG_RMS_DCIB write error\r\n");
    }

    if (EM_WriteReg(EM_CFG_PHC, EM_CHECK.angular_deviation))   // 角差校正值
    {
        log_print(LL_ALL, "EM_CFG_RMS_DCIA write error\r\n");
    }

    if (EM_WriteReg(EM_CFG_CALI_PA, EM_CHECK.PA_activepower))   // A路比差校正（有功）
    {
        log_print(LL_ALL, "EM_CFG_CALI_PA write error\r\n");
    }

    if (EM_WriteReg(EM_CFG_CALI_PB, EM_CHECK.PB_activepower))   // B路比差校正（有功）
    {
        log_print(LL_ALL, "EM_CFG_CALI_PB write error\r\n");
    }

    if (EM_WriteReg(EM_CFG_DC_PA, EM_CHECK.PA_activepower_small))   // A路二次比差校正（有功）
    {
        log_print(LL_ALL, "EM_CFG_DC_PA write error\r\n");
    }

    if (EM_WriteReg(EM_CFG_DC_PB, EM_CHECK.PB_activepower_small))   // B路二次比差校正（有功）
    {
        log_print(LL_ALL, "EM_CFG_DC_PB write error\r\n");
    }
}

/**********************************************************************
**函数原型:	void em_checkdata_write(void)
**函数作用:	校表参数读取
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
//void em_checkdata_read()
//{
//	if (EM_ReadReg(EM_CFG_CALI_RMSU, EM_CHECK.volt_value)) // 电压比差校正值
//	{
//		log_print(LL_ALL, "EM_CFG_CALI_RMSU write error\r\n");
//	}
//	if (EM_ReadReg(EM_CFG_CALI_RMSIA, &EM_CHECK.IA_value)) // 电流a比差校正值
//	{
//		log_print(LL_ALL, "EM_CFG_CALI_RMSIA write error\r\n");
//	}
//	if (EM_ReadReg(EM_CFG_CALI_RMSIB, EM_CHECK.IB_value)) // 电流b比差校正值
//	{
//		log_print(LL_ALL, "EM_CFG_CALI_RMSIB write error\r\n");
//	}
//	if (EM_ReadReg(EM_CFG_RMS_DCIA, EM_CHECK.IA_value_small)) // 电流a小流比差校正值
//	{
//		log_print(LL_ALL, "EM_CFG_RMS_DCIA write error\r\n");
//	}
//	if (EM_ReadReg(EM_CFG_RMS_DCIB, EM_CHECK.IB_value_small)) // 电流b小流比差校正值
//	{
//		log_print(LL_ALL, "EM_CFG_RMS_DCIB write error\r\n");
//	}
//	if (EM_ReadReg(EM_CFG_RMS_DCIA, EM_CHECK.angular_deviation)) // 角差校正值
//	{
//		log_print(LL_ALL, "EM_CFG_RMS_DCIA write error\r\n");
//	}
//	if (EM_ReadReg(EM_CFG_CALI_PA, EM_CHECK.PA_activepower)) // A路比差校正（有功）
//	{
//		log_print(LL_ALL, "EM_CFG_CALI_PA write error\r\n");
//	}
//	if (EM_ReadReg(EM_CFG_CALI_PB, EM_CHECK.PB_activepower)) // B路比差校正（有功）
//	{
//		log_print(LL_ALL, "EM_CFG_CALI_PB write error\r\n");
//	}
//	if (EM_ReadReg(EM_CFG_DC_PA, EM_CHECK.PA_activepower_small)) // A路二次比差校正（有功）
//	{
//		log_print(LL_ALL, "EM_CFG_DC_PA write error\r\n");
//	}
//	if (EM_ReadReg(EM_CFG_DC_PB, EM_CHECK.PB_activepower_small)) // B路二次比差校正（有功）
//	{
//		log_print(LL_ALL, "EM_CFG_DC_PB write error\r\n");
//	}
//}
/**********************************************************************
**函数原型:	void em_Set_checksum(void)
**函数作用:	校验和计算与写入
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void em_Set_checksum()
{
    uint8_t i;
    uint32_t temp, checksum;
    /* Set checksum */
    checksum = 0;

    for (i = 0; i < 8; i++)
    {
        if (EM_ReadReg(i, &temp))
        {
            log_print(LL_ALL, "Failed to read %x\r\n", i);
        }

        checksum += temp;
    }

    for (i = 0x25; i < 0x3b; i++)
    {
        if (EM_ReadReg(i, &temp))
        {
            log_print(LL_ALL, "Failed to read %x\r\n", i);
        }

        checksum += temp;
    }

    for (i = 0x55; i < 0x61; i++)
    {
        if (EM_ReadReg(i, &temp))
        {
            log_print(LL_ALL, "Failed to read %x\r\n", i);
        }

        checksum += temp;
    }

    checksum = 0xffffffff - checksum;
    Delay_ms(10);

    if (EM_WriteReg(EM_CFG_CKSUM, checksum))
    {
        log_print(LL_ALL, "Failed to read a register of the EM_CFG_CKSUM \r\n");
    }
}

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
    S = (2147483648 * ((1 / (1 + E)) - 1)) + (em_check * (1 / (1 + E)));
    return S;
}


/**********************************************************************
**函数原型:	void em_init(void)
**函数作用:	电能模块初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void em_init(void)
{
    //	uint32_t start_threshold = 0x852AE8;							// 起动门限
    //	uint32_t Pulse_threshold = 0xD9C5105;							// a路能量桶累加阈值
    em_ctrl_set();

    /*Configures divider for EMCLK, set EMCLK to fixed 6.5536MHz.*/
    if (EM_EMCLKConfig() != 0)
    {
        log_print(LL_ALL, "Failed to set the energy metering clock prescaler\r\n");
    }

    /*Power up energy metering module*/
    EM_PWRCmd(ENABLE);
    Delay_ms(60);
    EM_Reset();
    Delay_ms(60);
    /* Select EM clock source EMCLK */
    EM_CLKSel(EM_PCLKDIV);
    /*Configures EM read write clock to PCLK/16*/
    EM_RWCLKConfig(EM_RWCLKDIV_16); // 6553600/16 = 200kbps

    /*Init energy metering stauts*/
    if (EM_StatusInit())
    {
        if (EM_StatusInit())
        {
            log_print(LL_ALL, "Failed to initialize the energy metering stauts\r\n");
        }
    }

    Delay_ms(200);

    if (EM_WriteReg(EM_ANA_CTRL0, 0x00000C00))
    {
        log_print(LL_ALL, "EM_ANA_CTRL0 write error\r\n");
    }

    if (EM_WriteReg(EM_ANA_CTRL1, 0x000))
    {
        log_print(LL_ALL, "EM_ANA_CTRL0 write error\r\n");
    }

    if (EM_WriteReg(EM_CTRL0, 0x80000007))
    {
        log_print(LL_ALL, "EM_CTRL0 write error\r\n");
    }

    if (EM_WriteReg(EM_EGY_PWRTH, (em_config.Pulse_threshold)))   // 能量桶累加阈值写入
    {
        log_print(LL_ALL, "Failed to write Pulse_threshold \r\n");
    }

    if (EM_WriteReg(EM_EGY_CRPTH, em_config.start_threshold))   // 能量桶防潜阈值写入
    {
        log_print(LL_ALL, "Failed to write start_threshold \r\n");
    }

    /* Enable the energy accumulator 1/2 Select the energy accumulator 1  of CF1  2  of CF2 */
    if (EM_WriteReg(EM_CTRL1, 0xB2C3))
    {
        log_print(LL_ALL, "EM_CTRL1 write error\r\n");
    }

    /* Set the energy accumulator 1/2 accumulating mode:the positive active power accumulation */
    if (EM_WriteReg(EM_CTRL2, 0x3733))   //0x3733       //此处配置为EM_EGY_CTRL0
    {
        log_print(LL_ALL, "EM_CTRL2 write error\r\n");
    }

    if (EM_WriteReg(EM_CTRL3, 0x10112120))
    {
        log_print(LL_ALL, "EM_CTRL2 write error\r\n");
    }

    /* P3: CF2 output */
    if (EM_WriteReg(EM_SYS_IOCFG0, 0x46850000))
    {
        log_print(LL_ALL, "Failed to read EM_SYS_IOCFG0  \r\n");
    }

    if (EM_WriteReg(EM_SYS_INTEN, 0x30000000))
    {
        log_print(LL_ALL, "Failed to read EM_SYS_INTEN  \r\n");
    }

    if (EM_WriteReg(EM_SYS_MISC, 0x38))
    {
        log_print(LL_ALL, "Failed to read EM_SYS_INTEN  \r\n");
    }

    if (EM_WriteReg(EM_CFG_BPF, 0x806764B6))
    {
        log_print(LL_ALL, "Failed to read EM_SYS_INTEN  \r\n");
    }

    //	em_checkdata_init();  // 校表参数清零
    em_checkdata_write(); // 校表参数写入
    em_Set_checksum();	  // 校验值计算写入
    Delay_ms(200);
}

//获取绝对值
float get_abs(float x)
{
    if (x < 0)
    {
        return -x;
    }
    else
    {
        return x;
    }
}





/**********************************************************************
**函数原型:	void em_process(void)
**函数作用:	电能模块采集函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
//void em_process1(void)
//{
//    em_register_t em_register = {0};

//    if (uw_Delay_volt_1ms == 0)
//    {
//        uw_Delay_volt_1ms = 500;

//        if (EM_ReadReg(EM_DAT_RMS1U, (uint32_t *)&em_register.volt_average))   // 电压平均有效值
//        {
//            log_print(LL_ALL, "Failed to read EM_DAT_RMS0UA \r\n");
//        }

//        if (EM_ReadReg(EM_DAT_RMS1IA, (uint32_t *)&em_register.am_average_A))   // 电流A平均有效值
//        {
//            log_print(LL_ALL, "Failed to read EM_DAT_RMS0IA \r\n");
//        }

//        if (EM_ReadReg(EM_DAT_RMS1IB, (uint32_t *)&em_register.am_average_B))   // 电流B平均有效值
//        {
//            log_print(LL_ALL, "Failed to read EM_DAT_RMS0IB \r\n");
//        }

//        if (EM_ReadReg(EM_DAT_PA1, (uint32_t *)&em_register.signed_active_power_a))   // A通道平均有功功率
//        {
//            log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
//        }

//        if (EM_ReadReg(EM_DAT_QA1, (uint32_t *)&em_register.reactive_power_A))   // A通道平均无功功率
//        {
//            log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
//        }

//        if (EM_ReadReg(EM_DAT_SA1, (uint32_t *)&em_register.apparent_power_A))   // A通道平均视在功率
//        {
//            log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
//        }

//        if (EM_ReadReg(EM_DAT_PB1, (uint32_t *)&em_register.signed_active_power_b))   // B通道平均有功功率
//        {
//            log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
//        }

//        if (EM_ReadReg(EM_DAT_QB1, (uint32_t *)&em_register.reactive_power_B))   // B通道平均无功功率
//        {
//            log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
//        }

//        if (EM_ReadReg(EM_DAT_SB1, (uint32_t *)&em_register.apparent_power_B))   // B通道平均视在功率
//        {
//            log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
//        }

//        if (EM_ReadReg(EM_DAT_FRQ, (uint32_t *)&em_register.frequency))   // 电压频率
//        {
//            log_print(LL_ALL, "Failed to read EM_DAT_FRQ \r\n");
//        }

//        //log_print(0X05,"em_register.active_power_B111:  %d",em_register.active_power_B);

//        /*******************************补码转换源码**************************************************/
//        em_register.volt_average = bm_to_ym(em_register.volt_average);
//        em_register.am_average_A = bm_to_ym(em_register.am_average_A);
//        em_register.am_average_B = bm_to_ym(em_register.am_average_B);
//        em_register.active_power_A = bm_to_ym(em_register.signed_active_power_a);
//        em_register.reactive_power_A = bm_to_ym(em_register.reactive_power_A);
//        em_register.apparent_power_A = bm_to_ym(em_register.apparent_power_A);
//        em_register.active_power_B = bm_to_ym(em_register.signed_active_power_b);
//        em_register.reactive_power_B = bm_to_ym(em_register.reactive_power_B);
//        em_register.apparent_power_B = bm_to_ym(em_register.apparent_power_B);
//        //log_print(0X05,"em_register.active_power_B222:  %d",em_register.active_power_B);


//        /*******************************展示数值计算**************************************************/
//        EM_VALUE.Vlot = (float_t)em_register.volt_average / (float_t)em_config.ratio_volt;
//        EM_VALUE.Ia = (float_t)em_register.am_average_A / (float_t)em_config.ratio_IA;
//        EM_VALUE.Ib = (float_t)em_register.am_average_B / (float_t)em_config.ratio_IB;
//        EM_VALUE.Pa = (float_t)em_register.active_power_A / (float_t)em_config.ratio_PA;
//        EM_VALUE.Pb = ((float_t)em_register.active_power_B / (float_t)em_config.ratio_PB) * 0.8;
//        EM_VALUE.Qa = (float_t)em_register.reactive_power_A / (float_t)em_config.ratio_PA;
//        EM_VALUE.Qb = ((float_t)em_register.reactive_power_B / (float_t)em_config.ratio_PB) * 0.8;


//        //临时补偿处理，小电流处理
//        if (EM_VALUE.Ia < 1)   //低于1A时处理
//        {
//            EM_VALUE.Ia = (float_t)EM_VALUE.Pa / EM_VALUE.Vlot;
//        }

//        if (EM_VALUE.Ib < 1)   //低于1A时处理
//        {
//            EM_VALUE.Ib = (float_t)EM_VALUE.Pb / EM_VALUE.Vlot;
//        }

//        //视在功率
//        EM_VALUE.Pa_apparent = (float_t)em_register.apparent_power_A / (float_t)em_config.ratio_PA;
//        EM_VALUE.Pb_apparent = (float_t)em_register.apparent_power_B / (float_t)em_config.ratio_PB;


//        //频率
//        EM_VALUE.frequency = (102400 / (float_t)em_register.frequency);

//        em_register.Pa_powerfactor = (EM_VALUE.Pa) / (EM_VALUE.Pa_apparent); //A路功率因数
//        em_register.Pb_powerfactor = (EM_VALUE.Pb) / (EM_VALUE.Pb_apparent); //B路功率因数


//        // 上面补码转换源码 转出来是绝对值 这里区分正反向电流
//        if (em_register.signed_active_power_a & 0x80000000)   // A路反向电流时, 功率因数应该为负数
//        {
//            em_register.Pa_powerfactor = -em_register.Pa_powerfactor;
//        }

//        if ((em_register.signed_active_power_b & 0x80000000))   // B路反向电流时, 得出的功率为负 , 功率因数应该为正数
//        {
//            em_register.Pb_powerfactor = -em_register.Pb_powerfactor;
//        }



//        //  功率因数最大不超过 1
//        if (get_abs(em_register.Pa_powerfactor) > 1)
//        {
//            if (em_register.Pa_powerfactor > 0)
//            {
//                em_register.Pa_powerfactor = 1.00;
//            }
//            else
//            {
//                em_register.Pa_powerfactor = -1.00;
//            }
//        }

//        if (get_abs(em_register.Pb_powerfactor) > 1)
//        {
//            if (em_register.Pb_powerfactor > 0)
//            {
//                em_register.Pb_powerfactor = 1.00;
//            }
//            else
//            {
//                em_register.Pb_powerfactor = -1.00;
//            }
//        }



//        if (get_abs(em_register.Pa_powerfactor) > get_abs(em_register.Pb_powerfactor))
//        {
//            //正向有功
//            EM_VALUE.powerfactor = em_register.Pa_powerfactor;
//        }
//        else if (get_abs(em_register.Pa_powerfactor) < get_abs(em_register.Pb_powerfactor))
//        {
//            //反向有功
//            EM_VALUE.powerfactor = em_register.Pb_powerfactor;
//        }
//        else
//        {
//            EM_VALUE.powerfactor = em_register.Pa_powerfactor;
//        }

//        if (EM_VALUE.Ia < 0.06 && EM_VALUE.Ib < 0.06)
//        {
//            EM_VALUE.powerfactor = 1.00;
//        }

//        /************************************计量部分*********************************************/
//        Cummulative_collect();

//        /************************************系统异常监控*********************************************/
//        if (EM_ReadReg(EM_SYS_STS, &em_register.temp_EM_SYS_STS))   //  检测计量模块工作是否正常
//        {
//            log_print(LL_ALL, "Failed to write  of the EM_SYS_STS\r\n");
//        }
//        else
//        {
//            if (em_register.temp_EM_SYS_STS & (BIT0 | BIT1 | BIT6))
//            {
//                log_print(LL_ALL, "EM_SYS_err = %x\r\n", em_register.temp_EM_SYS_STS);
//            }
//        }
//    }

//    /************************************系统异常监控*********************************************/
////  em_Billing_Positive_MD();//最大需量采集
//    single_phase_max_demad_handle(); // 最大需量存储
//    emerr_check();//电路异常状态检测



//    //定时1h保存一次电能	1s*60s*60s
//    if (bit_50msOn)
//    {
//        bit_50msOn = 0;
//        write_em_time++;
//    }
//
//    if (write_em_time >= 20 * 60 * 60)
//    {
//        write_em_time = 0;
//        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_DATA); //写入电能epprom   将计量数据进行存储
//		DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_sts_curr_credit); // 把余量进行储存
//		}

//}

uint8_t forword_phase; // 正反向判断标志
void single_phase_max_demad_handle(void) //最大需量处理函数
{
    // 正向电流, 功率因数为正
    if ((EM_VALUE.powerfactor > 0.1))
    {
        // 正向
        forword_phase = 1;

        if ((((EM_VALUE.Pa > 10) &&	(EM_VALUE.Pa < 99999999))) || (((EM_VALUE.Pb > 10) &&	(EM_VALUE.Pb < 99999999))))
        {
            float_t active_max_demand = EM_VALUE.Pa > EM_VALUE.Pb ? EM_VALUE.Pa : EM_VALUE.Pb;
            float_t reactive_max_demand = EM_VALUE.Qa > EM_VALUE.Qb ? EM_VALUE.Qa : EM_VALUE.Qb;;
            max_demand_data_update(forword_phase, active_max_demand, reactive_max_demand);
        }
    }
    else
    {
        // 反向
        forword_phase = 0;

        if ((((EM_VALUE.Pa > 10) &&	(EM_VALUE.Pa < 99999999))) || (((EM_VALUE.Pb > 10) &&	(EM_VALUE.Pb < 99999999))))
        {
            float_t active_max_demand = EM_VALUE.Pa > EM_VALUE.Pb ? EM_VALUE.Pa : EM_VALUE.Pb;
            float_t reactive_max_demand = EM_VALUE.Qa > EM_VALUE.Qb ? EM_VALUE.Qa : EM_VALUE.Qb;
            max_demand_data_update(forword_phase, active_max_demand, reactive_max_demand);
        }
    }
}







uint8_t Balance_Date_flag = 0;
/**********************************************************************
**函数原型:	void em_Billing_Positive_MD(void)
**函数作用:	电能模块最大需量采集函数
**入口参数:	无
**出口参数:	无
**备    注:包含了一年的12个月内结算日的最大需量
************************************************************************/
void em_Billing_Positive_MD(void)
{
    if (uw_Delay_md_1ms == 0)
    {
        uw_Delay_md_1ms = 300000;

        if (((EM_VALUE.Pa > EM_ALL_ENERGY.Cum_MD.MD) && (EM_VALUE.Pa > 10) &&	(EM_VALUE.Pa < 99999999))
                || ((EM_VALUE.Pb > EM_ALL_ENERGY.Cum_MD.MD) && (EM_VALUE.Pb > 10)  &&	(EM_VALUE.Pb < 99999999)))
        {
            EM_ALL_ENERGY.Cum_MD.MD = EM_VALUE.Pa;
            memcpy(&EM_ALL_ENERGY.Cum_MD.MD_time, &rTime, sizeof(rTime));
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_ALL_ENERGY); //写入epprom
        }

        if ((((EM_VALUE.Pa > EM_ALL_ENERGY.Billing_MD[ByteBCD2HEX(rTime.Month) - 1].MD) && (EM_VALUE.Pa > 10))
                &&	(EM_VALUE.Pa < 99999999)) || ((EM_VALUE.Pb > EM_ALL_ENERGY.Billing_MD[ByteBCD2HEX(rTime.Month) - 1].MD)
                        && (EM_VALUE.Pb > 10)  &&	(EM_VALUE.Pb < 99999999)))
        {
            EM_ALL_ENERGY.Billing_MD[ByteBCD2HEX(rTime.Month) - 1].MD = EM_VALUE.Pa;
            memcpy(&EM_ALL_ENERGY.Billing_MD[ByteBCD2HEX(rTime.Month) - 1].MD_time, &rTime, sizeof(rTime));
            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_ALL_ENERGY); //写入epprom
        }

        for (uint8_t i = 0; i < 1; i++)
        {
            static uint8_t month = 0;
            month = (ByteBCD2HEX(rTime.Month) +12 - i) ;

            if (month > 12)
            {
                month -= 12;
            }

            if (EM_ALL_ENERGY.Billing_MD[month - 1].MD > EM_ALL_ENERGY.B1_MD.MD)
            {
                EM_ALL_ENERGY.B1_MD.MD  = EM_ALL_ENERGY.Billing_MD[month - 1].MD ;
                memcpy(&EM_ALL_ENERGY.B1_MD.MD_time, &EM_ALL_ENERGY.Billing_MD[month - 1].MD_time, sizeof(rTime));
                DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_ALL_ENERGY); //写入epprom
            }
        }

        for (uint8_t i = 0; i < 2; i++)
        {
            static uint8_t month = 0;
            month = (ByteBCD2HEX(rTime.Month) +12 - i) ;

            if (month > 12)
            {
                month -= 12;
            }

            if (EM_ALL_ENERGY.Billing_MD[month - 1].MD > EM_ALL_ENERGY.B2_MD.MD)
            {
                EM_ALL_ENERGY.B2_MD.MD  = EM_ALL_ENERGY.Billing_MD[month - 1].MD ;
                memcpy(&EM_ALL_ENERGY.B2_MD.MD_time, &EM_ALL_ENERGY.Billing_MD[month - 1].MD_time, sizeof(rTime));
                DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_ALL_ENERGY); //写入epprom
            }
        }

        //Time2_flag = 0;
    }

    if ((rTime.Seconds == EM_ALL_ENERGY.Balance_Date.Seconds) && (rTime.Minutes == EM_ALL_ENERGY.Balance_Date.Minutes)
            && (rTime.Hours == EM_ALL_ENERGY.Balance_Date.Hours) && (rTime.Date == EM_ALL_ENERGY.Balance_Date.Date))
    {
        Balance_Date_flag = 1;
    }

    if ((Balance_Date_flag == 1) && (rTime.Seconds == EM_ALL_ENERGY.Balance_Date.Seconds + 1))
    {
        Balance_Date_flag = 0;

        for (uint8_t i = 0; i < 12; i++)
        {
            static uint8_t month = 0;
            month = (ByteBCD2HEX(rTime.Month) +12 - i) ;

            if (month > 12)
            {
                month -= 12;
            }

            if (i != month - 1)
            {
                memcpy(&EM_ALL_ENERGY.Billing_MD[i].MD_time, &EM_ALL_ENERGY.Billing_MD[i + 1].MD_time, sizeof(rTime));
            }
            else
            {
                memset(&EM_ALL_ENERGY.Billing_MD[i].MD_time, 0, sizeof(EM_ALL_ENERGY.Billing_MD[i].MD_time));
            }
        }

        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_ALL_ENERGY); //写入epprom
    }
}




int calendar_setting(uint8_t * data, int length)
{
    if (data == NULL || length <= 0)
        return 0;

    int result = 0;

    for (int i = 0; i < length; i ++)
    {
        data[i] -= 0x30;
        result = (result << 8) | data[i];
    }

    return result;

}

//int calendar_setting(uint8_t * data)
//{
//    int num_hex_values = sizeof(data) / sizeof(data[0]);
//    char chars[num_hex_values + 1]; // 为字符串留一个额外的位置来存放字符串终止符 '\0'

//    // 转换为字符
//    for (int i = 0; i < num_hex_values; i++)
//    {
//        chars[i] = data[i];
//    }

//    chars[num_hex_values] = '\0'; // 添加字符串终止符
//    // 将字符转换为16进制数
//    unsigned int hex_result;
//    sscanf(chars, "%X", &hex_result);
//    // 将16进制数转换为十进制数
//    int decimal_result = hex_result;
//    return	decimal_result;
//}

// 将两个用hex表示的ASCII码合并之后转换成十进制
int hex_to_merged_decimal(uint8_t* data)
{
    // 转换为ASCII字符（取低8位）
    char ascii1 = data[0] & 0xFF;
    char ascii2 = data[1] & 0xFF;

    // 构建合并后的十六进制字符串
    char merged[3] = {ascii1, ascii2, '\0'};

    // 将合并后的字符串按十六进制解析为整数
    int result = 0;

    for (int i = 0; merged[i] != '\0'; i++)
    {
        char c = merged[i];
        int val;

        if (isdigit(c))
        {
            val = c - '0';
        }
        else if (c >= 'A' && c <= 'F')
        {
            val = c - 'A' + 10;
        }
        else if (c >= 'a' && c <= 'f')
        {
            val = c - 'a' + 10;
        }
        else
        {
            return -1; // 非法字符，返回错误
        }

        // 累加当前位的值到结果
        result = result * 16 + val;
    }

    return result;
}







// 屏幕显示对应的费率图标
void Real_time_rate(int Tariff)
{
    if (Tariff == 1)
    {
        EM_SPECIAL.rate_1 = 1;
        EM_SPECIAL.rate_2 = 0;
        EM_SPECIAL.rate_3 = 0;
        EM_SPECIAL.rate_4 = 0;
    }
    else if (Tariff == 2)
    {
        EM_SPECIAL.rate_1 = 0;
        EM_SPECIAL.rate_2 = 1;
        EM_SPECIAL.rate_3 = 0;
        EM_SPECIAL.rate_4 = 0;
    }
    else if (Tariff == 3)
    {
        EM_SPECIAL.rate_1 = 0;
        EM_SPECIAL.rate_2 = 0;
        EM_SPECIAL.rate_3 = 1;
        EM_SPECIAL.rate_4 = 0;
    }
    else if (Tariff == 4)
    {
        EM_SPECIAL.rate_1 = 0;
        EM_SPECIAL.rate_2 = 0;
        EM_SPECIAL.rate_3 = 0;
        EM_SPECIAL.rate_4 = 1;
    }
}

uint8_t Tariff_Num = 1;//写入了几个费率

// 判断当前时间是否在费率时间段内
bool isTimeInSegment(uint8_t hour, uint8_t minute,
                     uint8_t start_hour, uint8_t start_minute,
                     uint8_t end_hour, uint8_t end_minute)
{
    // 将时间转换为分钟数进行比较
    uint16_t current_time = hour * 60 + minute;
    uint16_t start_time = start_hour * 60 + start_minute;
    uint16_t end_time = end_hour * 60 + end_minute;

    // 处理跨午夜的时间段
    if (start_time > end_time)
    {
        return (current_time >= start_time) || (current_time < end_time);
    }

    return (current_time >= start_time) && (current_time < end_time);
}


// 查找当前时间对应的费率
float getCurrentRate(uint8_t real_hour, uint8_t real_minute)
{
    // 默认费率1
    if (Tariff_Num < 2 || Tariff_Num > 4)
        return real_rate1;

    // 内存分配失败，返回默认费率
    TimeSegment* segments = (TimeSegment*)malloc(Tariff_Num * sizeof(TimeSegment));

    if (segments == NULL)
        return real_rate1;

    switch (Tariff_Num)
    {
        case 2:
            segments[0] = (TimeSegment)
            {
                calendar_setting_hour11, calendar_setting_minute11,
                                         calendar_setting_hour22, calendar_setting_minute22, real_rate1
            };

            segments[1] = (TimeSegment)
            {
                calendar_setting_hour22, calendar_setting_minute22,
                                         calendar_setting_hour11, calendar_setting_minute11, real_rate2
            };

            break;

        case 3:
            segments[0] = (TimeSegment)
            {
                calendar_setting_hour11, calendar_setting_minute11,
                                         calendar_setting_hour22, calendar_setting_minute22, real_rate1
            };

            segments[1] = (TimeSegment)
            {
                calendar_setting_hour22, calendar_setting_minute22,
                                         calendar_setting_hour33, calendar_setting_minute33, real_rate2
            };

            segments[2] = (TimeSegment)
            {
                calendar_setting_hour33, calendar_setting_minute33,
                                         calendar_setting_hour11, calendar_setting_minute11, real_rate3
            };

            break;

        case 4:
            segments[0] = (TimeSegment)
            {
                calendar_setting_hour11, calendar_setting_minute11,
                                         calendar_setting_hour22, calendar_setting_minute22, real_rate1
            };

            segments[1] = (TimeSegment)
            {
                calendar_setting_hour22, calendar_setting_minute22,
                                         calendar_setting_hour33, calendar_setting_minute33, real_rate2
            };

            segments[2] = (TimeSegment)
            {
                calendar_setting_hour33, calendar_setting_minute33,
                                         calendar_setting_hour44, calendar_setting_minute44, real_rate3
            };

            segments[3] = (TimeSegment)
            {
                calendar_setting_hour44, calendar_setting_minute44,
                                         calendar_setting_hour11, calendar_setting_minute11, real_rate4
            };

            break;
    }

    // 查找当前时间所在的时间段
    float result = real_rate1;  // 默认返回第一个费率

    for (int i = 0; i < Tariff_Num; i++)
    {
        if (isTimeInSegment(real_hour, real_minute,
                            segments[i].start_hour, segments[i].start_minute,
                            segments[i].end_hour, segments[i].end_minute))
        {
            result = segments[i].rate;
            break;
        }
    }

    free(segments);  // 释放内存
    return result;
}



// 费率设置
void Tariff_Setting()
{
    // 查找当前时间对应的费率
    Tariff = getCurrentRate(real_hour, real_minute);
    // 屏幕显示对应的费率图标
    Real_time_rate(Tariff);
}


int real_hour;
int real_minute;
int real_rate1;
int real_rate2;
int real_rate3;
int real_rate4;
int calendar_setting_hour11;
int calendar_setting_minute11;
int calendar_setting_hour22;
int calendar_setting_minute22;
int calendar_setting_hour33;
int calendar_setting_minute33;
int calendar_setting_hour44;
int calendar_setting_minute44;

uint8_t setting_day_flag = 1;
uint8_t MainData_calendar_setting_day[70];
int Tariff;

uint8_t active_tarriff[1];



// 抄表软件写入费率切换
void Tariff_Check(void)
{
    // 抄表软件是否写过费率
    if (setting_day_flag)
    {
        uint8_t nonZeroCount = countNonZeroElements(MainData.calendar_setting.calendar_setting_day, 200, 0x00);//数组中非零元素个数
        unsigned char mask = 0x7F; // 掩码，用于去除最高位的1

        // 遍历数组，去除每个元素的最高位1
        for (int i = 0; i < nonZeroCount; i++)
        {
            MainData_calendar_setting_day[i] = MainData.calendar_setting.calendar_setting_day[i] & mask;
        }

        // 抄表软件写了几个费率
        // 写一个费率的时间段是12个字节，加上头帧2个字节，一共是14个字节，后面多一个费率加12个字节
        if (nonZeroCount == 14)
        {
            // 费率1
            uint8_t rate11[] = {MainData_calendar_setting_day[12], MainData_calendar_setting_day[13]};
            real_rate1 = hex_to_merged_decimal(rate11);

            // 时间
            uint8_t calendar_setting_hour1[] = {MainData_calendar_setting_day[2], MainData_calendar_setting_day[3]};  //calendar_setting1设置的时间
            uint8_t calendar_setting_minute1[] = {MainData_calendar_setting_day[4], MainData_calendar_setting_day[5]};
            calendar_setting_hour11 = hex_to_merged_decimal(calendar_setting_hour1);
            calendar_setting_minute11 = hex_to_merged_decimal(calendar_setting_minute1);

            Tariff_Num = 1;

        }
        else if (nonZeroCount == 26)
        {
            // 费率1
            uint8_t rate11[] = {MainData_calendar_setting_day[12], MainData_calendar_setting_day[13]};
            real_rate1 = hex_to_merged_decimal(rate11);
            // 时间
            uint8_t calendar_setting_hour1[] = {MainData_calendar_setting_day[2], MainData_calendar_setting_day[3]};  //calendar_setting1设置的时间
            uint8_t calendar_setting_minute1[] = {MainData_calendar_setting_day[4], MainData_calendar_setting_day[5]};
            calendar_setting_hour11 = hex_to_merged_decimal(calendar_setting_hour1);
            calendar_setting_minute11 = hex_to_merged_decimal(calendar_setting_minute1);


            //费率2
            uint8_t rate22[] = {MainData_calendar_setting_day[24], MainData_calendar_setting_day[25]};
            real_rate2 = hex_to_merged_decimal(rate22);
            // 时间
            uint8_t calendar_setting_hour2[] = {MainData_calendar_setting_day[14], MainData_calendar_setting_day[15]};  //calendar_setting2设置的时间
            uint8_t calendar_setting_minute2[] = {MainData_calendar_setting_day[16], MainData_calendar_setting_day[17]};
            calendar_setting_hour22 = hex_to_merged_decimal(calendar_setting_hour2);
            calendar_setting_minute22 = hex_to_merged_decimal(calendar_setting_minute2);

            Tariff_Num = 2;
        }
        else if (nonZeroCount == 38)
        {
            // 费率1
            uint8_t rate11[] = {MainData_calendar_setting_day[12], MainData_calendar_setting_day[13]};
            real_rate1 = hex_to_merged_decimal(rate11);
            // 时间
            uint8_t calendar_setting_hour1[] = {MainData_calendar_setting_day[2], MainData_calendar_setting_day[3]};  //calendar_setting1设置的时间
            uint8_t calendar_setting_minute1[] = {MainData_calendar_setting_day[4], MainData_calendar_setting_day[5]};
            calendar_setting_hour11 = hex_to_merged_decimal(calendar_setting_hour1);
            calendar_setting_minute11 = hex_to_merged_decimal(calendar_setting_minute1);


            //费率2
            uint8_t rate22[] = {MainData_calendar_setting_day[24], MainData_calendar_setting_day[25]};
            real_rate2 = hex_to_merged_decimal(rate22);
            // 时间
            uint8_t calendar_setting_hour2[] = {MainData_calendar_setting_day[14], MainData_calendar_setting_day[15]};  //calendar_setting2设置的时间
            uint8_t calendar_setting_minute2[] = {MainData_calendar_setting_day[16], MainData_calendar_setting_day[17]};
            calendar_setting_hour22 = hex_to_merged_decimal(calendar_setting_hour2);
            calendar_setting_minute22 = hex_to_merged_decimal(calendar_setting_minute2);


            //费率3
            uint8_t rate33[] = {MainData_calendar_setting_day[36], MainData_calendar_setting_day[37]};
            real_rate3 = hex_to_merged_decimal(rate33);
            // 时间
            uint8_t calendar_setting_hour3[] = {MainData_calendar_setting_day[26], MainData_calendar_setting_day[27]};  //calendar_setting3设置的时间
            uint8_t calendar_setting_minute3[] = {MainData_calendar_setting_day[28], MainData_calendar_setting_day[29]};
            calendar_setting_hour33 = hex_to_merged_decimal(calendar_setting_hour3);
            calendar_setting_minute33 = hex_to_merged_decimal(calendar_setting_minute3);

            Tariff_Num = 3;
        }
        else if (nonZeroCount == 50)
        {
            // 费率1
            uint8_t rate11[] = {MainData_calendar_setting_day[12], MainData_calendar_setting_day[13]};
            real_rate1 = hex_to_merged_decimal(rate11);
            // 时间
            uint8_t calendar_setting_hour1[] = {MainData_calendar_setting_day[2], MainData_calendar_setting_day[3]};  //calendar_setting1设置的时间
            uint8_t calendar_setting_minute1[] = {MainData_calendar_setting_day[4], MainData_calendar_setting_day[5]};
            calendar_setting_hour11 = hex_to_merged_decimal(calendar_setting_hour1);
            calendar_setting_minute11 = hex_to_merged_decimal(calendar_setting_minute1);


            //费率2
            uint8_t rate22[] = {MainData_calendar_setting_day[24], MainData_calendar_setting_day[25]};
            real_rate2 = hex_to_merged_decimal(rate22);
            // 时间
            uint8_t calendar_setting_hour2[] = {MainData_calendar_setting_day[14], MainData_calendar_setting_day[15]};  //calendar_setting2设置的时间
            uint8_t calendar_setting_minute2[] = {MainData_calendar_setting_day[16], MainData_calendar_setting_day[17]};
            calendar_setting_hour22 = hex_to_merged_decimal(calendar_setting_hour2);
            calendar_setting_minute22 = hex_to_merged_decimal(calendar_setting_minute2);


            //费率3
            uint8_t rate33[] = {MainData_calendar_setting_day[36], MainData_calendar_setting_day[37]};
            real_rate3 = hex_to_merged_decimal(rate33);
            // 时间
            uint8_t calendar_setting_hour3[] = {MainData_calendar_setting_day[26], MainData_calendar_setting_day[27]};  //calendar_setting3设置的时间
            uint8_t calendar_setting_minute3[] = {MainData_calendar_setting_day[28], MainData_calendar_setting_day[29]};
            calendar_setting_hour33 = hex_to_merged_decimal(calendar_setting_hour3);
            calendar_setting_minute33 = hex_to_merged_decimal(calendar_setting_minute3);


            //费率4
            uint8_t rate44[] = {MainData_calendar_setting_day[48], MainData_calendar_setting_day[49]};
            real_rate4 = hex_to_merged_decimal(rate44);
            // 时间
            uint8_t calendar_setting_hour4[] = {MainData_calendar_setting_day[38], MainData_calendar_setting_day[39]};  //calendar_setting4设置的时间
            uint8_t calendar_setting_minute4[] = {MainData_calendar_setting_day[40], MainData_calendar_setting_day[41]};
            calendar_setting_hour44 = hex_to_merged_decimal(calendar_setting_hour4);
            calendar_setting_minute44 = hex_to_merged_decimal(calendar_setting_minute4);

            Tariff_Num = 4;
        }

        // 费率设置
        Tariff_Setting();

        setting_day_flag = 0;
    }

}


/**********************************************************************
**函数原型:	void Cummulative_collect(void)
**函数作用:	电能脉冲采集
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
//static uint8_t
//start_threshold

//Pulse_threshold

/* 只有能量桶1和2 有潜动启动寄存器*/
static uint8_t threshold_Flag = 0; // 潜动和启动的标志位
void Cummulative_collect(void)
{
    uint8_t hour[] = {tm_hour[0], tm_hour[1]};
    uint8_t minute[] = {tm_minute[0], tm_minute[1]};
    // 设备现在的实时时间
    real_hour = hex_to_merged_decimal(hour);
    real_minute = hex_to_merged_decimal(minute);

    // 抄表软件写入费率切换
    //Tariff_Check();

    // 费率设置
    //Tariff_Setting();

    /****************************能量桶1【A路 + B路（正反向 有功总功绝对值的和）】*******************************/
    if (EM_ReadReg(EGY_CFCNT1, &em_Pulse.count1))
    {
        log_print(LL_ALL, "Failed to write  of the EGY_CFCNT1\r\n");
    }
    else
    {
        if (em_Pulse.count1 > Pulse_constant)
        {
            if ((em_Pulse.count1 - em_Pulse_history.count1)  > Pulse_constant)
            {
                em_Pulse_history.count1 = em_Pulse.count1;
                threshold_Flag = 1;
            }
        }
        else
        {
            em_Pulse_history.count1 = 0;
        }
    }

    // 能量桶1 能计量代表满足启动的条件
    // 能量桶1 不计量代表满足潜动的条件
    if (threshold_Flag == 1)
    {
        threshold_Flag = 0;

        /****************************能量桶5  A路正向有功*******************************/
        if (EM_ReadReg(EGY_CFCNT5, &em_Pulse.count5))
        {
            log_print(LL_ALL, "Failed to write  of the EGY_CFCNT1\r\n");
        }
        else
        {
            if (em_Pulse.count5 > Pulse_constant)
            {
                if ((em_Pulse.count5 - em_Pulse_history.count5)  > Pulse_constant)
                {
                    em_Pulse_history.count5 = em_Pulse.count5;
                    EM_DATA.total_power_active_for_a += 0.01;
                    // 余量减少
                    MainData.current_credit -= 0.01;

                    switch (Tariff)
                    {
                        case 1:
                            EM_DATA.total_power_for_active_a_t1 += 0.01;
                            break;

                        case 2:
                            EM_DATA.total_power_for_active_a_t2 += 0.01;
                            break;

                        case 3:
                            EM_DATA.total_power_for_active_a_t3 += 0.01;
                            break;

                        case 4:
                            EM_DATA.total_power_for_active_a_t4 += 0.01;
                            break;

                        default:
                            break;
                    }

                }
            }
            else
            {
                em_Pulse_history.count5 = 0;
            }
        }

        /***************************能量桶6 A路反向有功*******************************/
        if (EM_ReadReg(EGY_CFCNT6, &em_Pulse.count6))
        {
            log_print(LL_ALL, "Failed to write  of the EGY_CFCNT1\r\n");
        }
        else
        {
            if (em_Pulse.count6 > Pulse_constant)
            {
                if ((em_Pulse.count6 - em_Pulse_history.count6) > Pulse_constant)
                {
                    em_Pulse_history.count6 = em_Pulse.count6;
                    EM_DATA.total_power_active_reve_a += 0.01;

                    switch (Tariff)
                    {
                        case 1:
                            EM_DATA.total_power_reve_active_a_t1 += 0.01;
                            break;

                        case 2:
                            EM_DATA.total_power_reve_active_a_t2 += 0.01;
                            break;

                        case 3:
                            EM_DATA.total_power_reve_active_a_t3 += 0.01;
                            break;

                        case 4:
                            EM_DATA.total_power_reve_active_a_t4 += 0.01;
                            break;

                        default:
                            break;
                    }
                }
            }
            else
            {
                em_Pulse_history.count6 = 0;
            }
        }

        /****************************能量桶8  B路正向有功*******************************/
        if (EM_ReadReg(EGY_CFCNT8, &em_Pulse.count8))
        {
            log_print(LL_ALL, "Failed to write  of the EGY_CFCNT1\r\n");
        }
        else
        {
            if (em_Pulse.count8 > Pulse_constant)
            {
                if ((em_Pulse.count8 - em_Pulse_history.count8) > Pulse_constant)
                {
                    em_Pulse_history.count8 = em_Pulse.count8;
                    EM_DATA.total_power_active_for_b += 0.01;
					// 余量减少
                    MainData.current_credit -= 0.01;
					

                    switch (Tariff)
                    {
                        case 1:
                            EM_DATA.total_power_for_active_b_t1 += 0.01;
                            break;

                        case 2:
                            EM_DATA.total_power_for_active_b_t2 += 0.01;
                            break;

                        case 3:
                            EM_DATA.total_power_for_active_b_t3 += 0.01;
                            break;

                        case 4:
                            EM_DATA.total_power_for_active_b_t4 += 0.01;
                            break;

                        default:
                            break;
                    }
                }
            }
            else
            {
                em_Pulse_history.count8 = 0;
            }
        }

        /****************************能量桶7  B路反向有功********************************/
        if (EM_ReadReg(EGY_CFCNT7, &em_Pulse.count7))
        {
            log_print(LL_ALL, "Failed to write  of the EGY_CFCNT1\r\n");
        }
        else
        {
            if (em_Pulse.count7 > Pulse_constant)
            {
                if ((em_Pulse.count7 - em_Pulse_history.count7) > Pulse_constant)
                {

                    em_Pulse_history.count7 = em_Pulse.count7;
                    EM_DATA.total_power_active_reve_b += 0.01;

                    switch (Tariff)
                    {
                        case 1:
                            EM_DATA.total_power_reve_active_b_t1 += 0.01;
                            break;

                        case 2:
                            EM_DATA.total_power_reve_active_b_t2 += 0.01;
                            break;

                        case 3:
                            EM_DATA.total_power_reve_active_b_t3 += 0.01;
                            break;

                        case 4:
                            EM_DATA.total_power_reve_active_b_t4 += 0.01;
                            break;

                        default:
                            break;
                    }
                }
            }
            else
            {
                em_Pulse_history.count7 = 0;
            }
        }
    }



//	// 以下是为跑表做的处理
//	// 实际不会出现这种情况,[正常使用两路都有电压]
//	// 跑表的时候跑A路,B路没有电压,所以跑表的时候只有一路计量
//	if ( ((EM_VALUE.Pa > 2) && (EM_VALUE.Pb < 2)) || ((EM_VALUE.Pa < 2) && (EM_VALUE.Pb > 2)) )
//	{
//        // 正向总功 = A路正向 + B路正向
//        EM_DATA.total_power_active_for = EM_DATA.total_power_active_for_a + EM_DATA.total_power_active_for_b;
//
//        // 反向总功 = A路反向 + B路反向
//        EM_DATA.total_power_active_reve = EM_DATA.total_power_active_reve_a + EM_DATA.total_power_active_reve_b;

//        // 分费率的正向有功总功获取
//        EM_DATA.total_power_for_active_t1 = EM_DATA.total_power_for_active_a_t1 + EM_DATA.total_power_for_active_b_t1;
//        EM_DATA.total_power_for_active_t2 = EM_DATA.total_power_for_active_a_t2 + EM_DATA.total_power_for_active_b_t2;
//        EM_DATA.total_power_for_active_t3 = EM_DATA.total_power_for_active_a_t3 + EM_DATA.total_power_for_active_b_t3;
//        EM_DATA.total_power_for_active_t4 = EM_DATA.total_power_for_active_a_t4 + EM_DATA.total_power_for_active_b_t4;

//        // 分费率的反向有功总功获取
//        EM_DATA.total_power_reve_active_t1 = EM_DATA.total_power_reve_active_a_t1 + EM_DATA.total_power_reve_active_b_t1;
//        EM_DATA.total_power_reve_active_t2 = EM_DATA.total_power_reve_active_a_t2 + EM_DATA.total_power_reve_active_b_t2;
//        EM_DATA.total_power_reve_active_t3 = EM_DATA.total_power_reve_active_a_t3 + EM_DATA.total_power_reve_active_b_t3;
//        EM_DATA.total_power_reve_active_t4 = EM_DATA.total_power_reve_active_a_t4 + EM_DATA.total_power_reve_active_b_t4;
//	}
//	// 正常使用的情况下
//	// 因为两路都在作用,取最大值作为总功
//    else
//    {
    // 对比A路和b路正向总功 的最大值作为 正向的总功
    EM_DATA.total_power_active_for  = EM_DATA.total_power_active_for_a  > EM_DATA.total_power_active_for_b ?
                                      EM_DATA.total_power_active_for_a : EM_DATA.total_power_active_for_b ;//  正向有功
    // 对比A路和b路反向总功 的最大值作为 反向的总功
    EM_DATA.total_power_active_reve = EM_DATA.total_power_active_reve_a  > EM_DATA.total_power_active_reve_b ?
                                      EM_DATA.total_power_active_reve_a : EM_DATA.total_power_active_reve_b ;  //  反向有功

    // 分费率的正向有功总功获取
    EM_DATA.total_power_for_active_t1 = EM_DATA.total_power_for_active_a_t1 > EM_DATA.total_power_for_active_b_t1 ?
                                        EM_DATA.total_power_for_active_a_t1 : EM_DATA.total_power_for_active_b_t1;
    EM_DATA.total_power_for_active_t2 = EM_DATA.total_power_for_active_a_t2 > EM_DATA.total_power_for_active_b_t2 ?
                                        EM_DATA.total_power_for_active_a_t2 : EM_DATA.total_power_for_active_b_t2;
    EM_DATA.total_power_for_active_t3 = EM_DATA.total_power_for_active_a_t3 > EM_DATA.total_power_for_active_b_t3 ?
                                        EM_DATA.total_power_for_active_a_t3 : EM_DATA.total_power_for_active_b_t3;
    EM_DATA.total_power_for_active_t4 = EM_DATA.total_power_for_active_a_t4 > EM_DATA.total_power_for_active_b_t4 ?
                                        EM_DATA.total_power_for_active_a_t4 : EM_DATA.total_power_for_active_b_t4;
    // 分费率的反向有功总功获取
    EM_DATA.total_power_reve_active_t1 = EM_DATA.total_power_reve_active_a_t1 > EM_DATA.total_power_reve_active_b_t1 ?
                                         EM_DATA.total_power_reve_active_a_t1 : EM_DATA.total_power_reve_active_b_t1;
    EM_DATA.total_power_reve_active_t2 = EM_DATA.total_power_reve_active_a_t2 > EM_DATA.total_power_reve_active_b_t2 ?
                                         EM_DATA.total_power_reve_active_a_t2 : EM_DATA.total_power_reve_active_b_t2;
    EM_DATA.total_power_reve_active_t3 = EM_DATA.total_power_reve_active_a_t3 > EM_DATA.total_power_reve_active_b_t3 ?
                                         EM_DATA.total_power_reve_active_a_t3 : EM_DATA.total_power_reve_active_b_t3;
    EM_DATA.total_power_reve_active_t4 = EM_DATA.total_power_reve_active_a_t4 > EM_DATA.total_power_reve_active_b_t4 ?
                                         EM_DATA.total_power_reve_active_a_t4 : EM_DATA.total_power_reve_active_b_t4;
//    }


    // 正向 + 反向 有功总功获取
    EM_DATA.total_power_active = EM_DATA.total_power_active_for + EM_DATA.total_power_active_reve;

    // 分费率正反向总功
    EM_DATA.total_power_active_for_reve_t1 = EM_DATA.total_power_for_active_t1 + EM_DATA.total_power_reve_active_t1;
    EM_DATA.total_power_active_for_reve_t2 = EM_DATA.total_power_for_active_t2 + EM_DATA.total_power_reve_active_t2;
    EM_DATA.total_power_active_for_reve_t3 = EM_DATA.total_power_for_active_t3 + EM_DATA.total_power_reve_active_t3;
    EM_DATA.total_power_active_for_reve_t4 = EM_DATA.total_power_for_active_t4 + EM_DATA.total_power_reve_active_t4;


}

uint32_t bypass_conut = 0;

uint8_t bypass_flag = 0;
uint8_t bypass_opposite_flag = 1;

uint8_t EM_VALUE_Ia_flag = 0;
uint8_t EM_VALUE_Ia_oppsite_flag = 1;
/**********************************************************************
**函数原型:	void bypass_detection(void)
**函数作用:	旁路检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void bypass_detection(void)
{
    if (EM_VALUE.Ia > EM_VALUE.Ib + 1 || EM_VALUE.Ib > EM_VALUE.Ia + 1)
    {
        // 当a路和b路的电流相差为1A时, 会进入到旁路的条件
        if (bit_10msOn == 1)
        {
            if (bypass_conut < 0x7fffffff)   // 避免超出
            {
                bypass_conut++;
            }

            bit_10msOn = 0;
        }
    }

    if (float_equals(EM_VALUE.Ia, EM_VALUE.Ib, 1e-6))  // 如果a路 b路电流判断相等,那么就是不是旁路
    {
        bypass_conut = 0;
    }

    if (bypass_conut >= 3000)
    {
        WDT_Clear();

        //....................power quality........................................
        if (METER_BYPASS_DETECTION_FLAG == 0)   // 旁路开始
        {
            gui_alert_report_Event |= FLAG_ALERT_BYPASS;
            EM_SPECIAL.bypass = 1;	//LCD旁路图标标志位
            transfer_time_2_str();	// 实时时间bcd码转化成字符串

            if (MainData.power_quality_date.power_quality_index < 1298)
            {
                uint8_t power_quality_data1[] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0x34,
                                                 tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0x37, 0x38, 0x30, 0x30, 0x35, 0x41
                                                };

                for (int i = 0; i < 26; i++, MainData.power_quality_date.power_quality_index++)
                {
                    // 将十六进制字符转换为对应的 ASCII 码  30 45
                    MainData.power_quality_date.power_quality_data[MainData.power_quality_date.power_quality_index] =
                        power_quality_data1[i];
                }
            }
            else
            {
                //防止索引正常累加，数据出现错误
                uint16_t nonZeroCount1 = countNonZeroElements1(MainData.power_quality_date.power_quality_data, 1300, 0x00);

                if (nonZeroCount1 > 1275)
                {
                    // 数据存储满了，从1274开始
                    MainData.power_quality_date.power_quality_index = 1274;
                }
                else
                {
                    MainData.power_quality_date.power_quality_index = nonZeroCount1 - 26;
                }

                // 删除第一条数据
                for (uint32_t i = 0; i < nonZeroCount1 - 26; i++)
                {
                    MainData.power_quality_date.power_quality_data[i] = MainData.power_quality_date.power_quality_data[i + 26];
                }

                uint8_t power_quality_data1[] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0x34,
                                                 tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0x37, 0x38, 0x30, 0x30, 0x35, 0x41
                                                };

                for (int i = 0; i < 26; i++, MainData.power_quality_date.power_quality_index++)
                {
                    // 将十六进制字符转换为对应的 ASCII 码  30 45
                    MainData.power_quality_date.power_quality_data[MainData.power_quality_date.power_quality_index] =
                        power_quality_data1[i];
                }
            }

            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality);
            METER_BYPASS_DETECTION_FLAG = 1;
        }
    }
    else
    {
        WDT_Clear();

        if (METER_BYPASS_DETECTION_FLAG == 1)  // 旁路结束
        {
            gui_alert_report_Event &= ~FLAG_ALERT_BYPASS;
            EM_SPECIAL.bypass = 0;//LCD旁路图标标志位
            transfer_time_2_str();	// 实时时间bcd码转化成字符串

            //....................power quality........................................
            if (MainData.power_quality_date.power_quality_index < 1298)
            {
                uint8_t power_quality_data2[] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0x34,
                                                 tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0x37, 0x38, 0x30, 0x30, 0x45, 0x42
                                                };

                for (int i = 0; i < 26; i++, MainData.power_quality_date.power_quality_index++)
                {
                    // 将十六进制字符转换为对应的 ASCII 码  30 45
                    MainData.power_quality_date.power_quality_data[MainData.power_quality_date.power_quality_index] =
                        power_quality_data2[i];
                }
            }
            else
            {
                // 删除第一条数据
                for (uint32_t i = 0; i < 1274; i++)
                {
                    MainData.power_quality_date.power_quality_data[i] = MainData.power_quality_date.power_quality_data[i + 26];
                }

                // 数据存储满了，从1273开始
                MainData.power_quality_date.power_quality_index = 1274;
                uint8_t power_quality_data2[] = {tm_year[0], tm_year[1], tm_year[2], tm_year[3], tm_month[0], tm_month[1], tm_day[0], tm_day[1], 0x30, 0x34,
                                                 tm_hour[0], tm_hour[1], tm_minute[0], tm_minute[1], tm_sec[0], tm_sec[1], 0x30, 0x30, 0x30, 0x30, 0x37, 0x38, 0x30, 0x30, 0x45, 0x42
                                                };

                for (int i = 0; i < 26; i++, MainData.power_quality_date.power_quality_index++)
                {
                    // 将十六进制字符转换为对应的 ASCII 码  30 45
                    MainData.power_quality_date.power_quality_data[MainData.power_quality_date.power_quality_index] =
                        power_quality_data2[i];
                }
            }

            DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_quality);
            METER_BYPASS_DETECTION_FLAG = 0;
        }
    }




}

/**********************************************************************
**函数原型:	void emerr_check(void)
**函数作用:	计量err检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void emerr_check(void)
{

    bypass_detection();//旁路检测
    current_reversal_detection();//反向电流检测


    //过流
    if ((EM_VALUE.Ia > 80) || (EM_VALUE.Ib > 80))
    {
        overcurrent_err = 1;
    }
    else
    {
        overcurrent_err = 0;
    }


    //过压
    if ((EM_VALUE.Vlot > 250))
    {
        overvoltage_err = 1;
    }
    else
    {
        overvoltage_err = 0;
    }

    //超功率
    if ((EM_VALUE.Pa > 15000) || (EM_VALUE.Pb > 15000))
    {
        overpower_err = 1;
    }
    else
    {
        overpower_err = 0;
    }
}



/**********************************************************************
**函数原型:	void credit_consume_month_init(void)
**函数作用:	�?月credit 消耗量�? 初�?�化�? 历史记录保存
**入口参数:	�?
**出口参数:	�?
**�?    �?:
************************************************************************/
void credit_consume_month_update(void)
{
//    if (MainData.mytmstruct.tm_mon != MainData.credit_consume_month)
//    {
//        MainData.credit_consume_month = MainData.mytmstruct.tm_mon; // 替换记载月份
//        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_sts_credit_consume_month);
//        // 前三个月credit消耗
//        EEPROM_STS_EVENT_DATA.recently_consum_credit.consum_credit_last3_mon =
//		EEPROM_STS_EVENT_DATA.recently_consum_credit.consum_credit_last2_mon;
//        EEPROM_STS_EVENT_DATA.recently_consum_credit.consum_credit_last2_mon =
//		EEPROM_STS_EVENT_DATA.recently_consum_credit.consum_credit_last_mon;
//        EEPROM_STS_EVENT_DATA.recently_consum_credit.consum_credit_last_mon =  MainData.this_mon_consume_credit;
//        // 保存最近几个月的消耗到flash
//        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_recently_consum_credit);
//        MainData.this_mon_consume_credit = 0.0f;	 // �?月消耗电能清�?
//        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_sts_this_month_consume_credit);
//        EEPROM_STS_EVENT_DATA.maximum_power_this_mon = 0.0f; // �?月最大功率清�?
//        DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_meter_maximum_power_this_mon);
//    }
}


/**********************************************************************
**函数原型:	void em_process(void)
**函数作用:	电能模块采集函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
em_register_t em_register = {0};
phase_process_t phase_process = phase_data_read;
void em_process(void)
{
    switch (phase_process)
    {
		//寄存器读取
        case phase_data_read:
        {
            if (uw_Delay_volt_1ms != 0)
            {
                return;
            }

            memset(&em_register, 0, sizeof(em_register));

            if (EM_ReadReg(EM_DAT_RMS1U, (uint32_t *)&em_register.volt_average))   // 电压平均有效值
            {
                log_print(LL_ALL, "Failed to read EM_DAT_RMS0UA \r\n");
            }

            if (EM_ReadReg(EM_DAT_RMS1IA, (uint32_t *)&em_register.am_average_A))   // 电流A平均有效值
            {
                log_print(LL_ALL, "Failed to read EM_DAT_RMS0IA \r\n");
            }

            if (EM_ReadReg(EM_DAT_RMS1IB, (uint32_t *)&em_register.am_average_B))   // 电流B平均有效值
            {
                log_print(LL_ALL, "Failed to read EM_DAT_RMS0IB \r\n");
            }

            if (EM_ReadReg(EM_DAT_PA1, (uint32_t *)&em_register.signed_active_power_a))   // A通道平均有功功率
            {
                log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
            }

            if (EM_ReadReg(EM_DAT_QA1, (uint32_t *)&em_register.reactive_power_A))   // A通道平均无功功率
            {
                log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
            }

            if (EM_ReadReg(EM_DAT_SA1, (uint32_t *)&em_register.apparent_power_A))   // A通道平均视在功率
            {
                log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
            }

            if (EM_ReadReg(EM_DAT_PB1, (uint32_t *)&em_register.signed_active_power_b))   // B通道平均有功功率
            {
                log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
            }

            if (EM_ReadReg(EM_DAT_QB1, (uint32_t *)&em_register.reactive_power_B))   // B通道平均无功功率
            {
                log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
            }

            if (EM_ReadReg(EM_DAT_SB1, (uint32_t *)&em_register.apparent_power_B))   // B通道平均视在功率
            {
                log_print(LL_ALL, "Failed to read EM_DAT_PA \r\n");
            }

            if (EM_ReadReg(EM_DAT_FRQ, (uint32_t *)&em_register.frequency))   // 电压频率
            {
                log_print(LL_ALL, "Failed to read EM_DAT_FRQ \r\n");
            }

            /************************************系统异常监控*********************************************/
            if (EM_ReadReg(EM_SYS_STS, &em_register.temp_EM_SYS_STS))   //  检测计量模块工作是否正常
            {
                log_print(LL_ALL, "Failed to write  of the EM_SYS_STS\r\n");
            }
            else
            {
                if (em_register.temp_EM_SYS_STS & (BIT0 | BIT1 | BIT6))
                {
                    log_print(LL_ALL, "EM_SYS_err = %x\r\n", em_register.temp_EM_SYS_STS);
                }
            }

            uw_Delay_volt_1ms = 500;
            phase_process++;

        }
        break;

		//数据计算
        case phase_data_handle:
        {
		//log_print(0X05,"em_register.active_power_B111:  %d",em_register.active_power_B);

            /*******************************补码转换源码**************************************************/
            em_register.volt_average = bm_to_ym(em_register.volt_average);
            em_register.am_average_A = bm_to_ym(em_register.am_average_A);
            em_register.am_average_B = bm_to_ym(em_register.am_average_B);
            em_register.active_power_A = bm_to_ym(em_register.signed_active_power_a);
            em_register.reactive_power_A = bm_to_ym(em_register.reactive_power_A);
            em_register.apparent_power_A = bm_to_ym(em_register.apparent_power_A);
            em_register.active_power_B = bm_to_ym(em_register.signed_active_power_b);
            em_register.reactive_power_B = bm_to_ym(em_register.reactive_power_B);
            em_register.apparent_power_B = bm_to_ym(em_register.apparent_power_B);
			//log_print(0X05,"em_register.active_power_B222:  %d",em_register.active_power_B);


            /*******************************展示数值计算**************************************************/
            EM_VALUE.Vlot = (float_t)em_register.volt_average / (float_t)em_config.ratio_volt;
            EM_VALUE.Ia = (float_t)em_register.am_average_A / (float_t)em_config.ratio_IA;
            EM_VALUE.Ib = (float_t)em_register.am_average_B / (float_t)em_config.ratio_IB;
            EM_VALUE.Pa = (float_t)em_register.active_power_A / (float_t)em_config.ratio_PA;
            EM_VALUE.Pb = ((float_t)em_register.active_power_B / (float_t)em_config.ratio_PB) * 0.8;
            EM_VALUE.Qa = (float_t)em_register.reactive_power_A / (float_t)em_config.ratio_PA;
            EM_VALUE.Qb = ((float_t)em_register.reactive_power_B / (float_t)em_config.ratio_PB) * 0.8;


			//临时补偿处理，小电流处理
            if (EM_VALUE.Ia < 1)   //低于1A时处理
            {
                EM_VALUE.Ia = (float_t)EM_VALUE.Pa / EM_VALUE.Vlot;
            }

            if (EM_VALUE.Ib < 1)   //低于1A时处理
            {
                EM_VALUE.Ib = (float_t)EM_VALUE.Pb / EM_VALUE.Vlot;
            }

			//视在功率
            EM_VALUE.Pa_apparent = (float_t)em_register.apparent_power_A / (float_t)em_config.ratio_PA;
            EM_VALUE.Pb_apparent = (float_t)em_register.apparent_power_B / (float_t)em_config.ratio_PB;


			//频率
            EM_VALUE.frequency = (102400 / (float_t)em_register.frequency);

            em_register.Pa_powerfactor = (EM_VALUE.Pa) / (EM_VALUE.Pa_apparent); //A路功率因数
            em_register.Pb_powerfactor = (EM_VALUE.Pb) / (EM_VALUE.Pb_apparent); //B路功率因数


			// 上面补码转换源码 转出来是绝对值 这里区分正反向电流
            if (em_register.signed_active_power_a & 0x80000000)   // A路反向电流时, 功率因数应该为负数
            {
                em_register.Pa_powerfactor = -em_register.Pa_powerfactor;
            }

            if ((em_register.signed_active_power_b & 0x80000000))   // B路反向电流时, 得出的功率为负 , 功率因数应该为正数
            {
                em_register.Pb_powerfactor = -em_register.Pb_powerfactor;
            }



			//  功率因数最大不超过 1
            if (get_abs(em_register.Pa_powerfactor) > 1)
            {
                if (em_register.Pa_powerfactor > 0)
                {
                    em_register.Pa_powerfactor = 1.00;
                }
                else
                {
                    em_register.Pa_powerfactor = -1.00;
                }
            }

            if (get_abs(em_register.Pb_powerfactor) > 1)
            {
                if (em_register.Pb_powerfactor > 0)
                {
                    em_register.Pb_powerfactor = 1.00;
                }
                else
                {
                    em_register.Pb_powerfactor = -1.00;
                }
            }



            if (get_abs(em_register.Pa_powerfactor) > get_abs(em_register.Pb_powerfactor))
            {
				//正向有功
                EM_VALUE.powerfactor = em_register.Pa_powerfactor;
            }
            else if (get_abs(em_register.Pa_powerfactor) < get_abs(em_register.Pb_powerfactor))
            {
				//反向有功
                EM_VALUE.powerfactor = em_register.Pb_powerfactor;
            }
            else
            {
                EM_VALUE.powerfactor = em_register.Pa_powerfactor;
            }

            if (EM_VALUE.Ia < 0.06 && EM_VALUE.Ib < 0.06)
            {
                EM_VALUE.powerfactor = 1.00;
            }

            phase_process++;
        }
        break;

        case phase_tariff_check:
        {
			// 抄表软件写入费率切换
            Tariff_Check();
            phase_process++;
        }
        break;

        case phase_tariff_setting:
        {
			// 费率设置
            Tariff_Setting();
            phase_process++;
        }
        break;

        case phase_data_cumm://计量结算
        {

            Cummulative_collect();
            phase_process++;
        }
        break;

        case phase_max_demand://最大需量
        {
            single_phase_max_demad_handle(); // 最大需量存储
            phase_process++;
        }
        break;

        case phase_alarm://异常检测
        {
            emerr_check();//电路异常状态检测
            phase_process++;
        }
        break;

        case phase_save://数据存储
        {
			//定时1h保存一次电能	1s*60s*60s
            if (bit_50msOn)
            {
                bit_50msOn = 0;
                write_em_time++;
            }

            if (write_em_time >= 20 * 60 * 60)
            {
                write_em_time = 0;
                DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_DATA); //写入电能epprom   将计量数据进行存储
                DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_sts_curr_credit); // 把余量进行储存
            }

            phase_process = phase_data_read;
        }
        break;

    }

}
