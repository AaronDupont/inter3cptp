///*****************************************************************************************************
//****公司名称：■无锡中仪智能科技有限公司
//****文件名称：■em.c
//****摘    要：■计量模块
//******************************************************************************************************/
//#include "main.h"

//uint32_t const  RegValue[] =
//{
//    DSP_ANA0_Value,
//    DSP_ANA1_Value,
//    DSP_CTRL0_Value,
//    DSP_CTRL1_Value,
//    DSP_CTRL2_Value,
//    DSP_CTRL3_Value,
//    DSP_CTRL4_Value,
//    DSP_CTRL5_Value,
//    DSP_CFG_BPF_Value,
//};

//uint8_t const  RegAddr[] =
//{
//    DSP_ANA0,		//0 模拟控制寄存器0    0x00
//    DSP_ANA1,		//1 模拟控制寄存器1		0x01
//    DSP_CTRL0,	//2 数字控制寄存器0		0x02
//    DSP_CTRL1,	//3 数字控制寄存器1		0x03
//    DSP_CTRL2,	//4 数字控制寄存器2		0x04
//    DSP_CTRL3,	//5 数字控制寄存器3		0x05
//    DSP_CTRL4,	//6 数字控制寄存器4		0x06
//    DSP_CTRL5,	//7 数字控制寄存器5		0x07
//    DSP_CFG_BPF,	//8 带通滤波器系数寄存器	0x37

//    EGY_PWRTH,	//9 有功门限值寄存器		0x3a
//    EGY_PROCTH,	//10 起动/潜动判断门限值寄存器	0x39

//    DSP_CFG_PHC,  			//11 角差校正寄存器 0x33
//    DSP_CFG_CALI_RMSUA,	//12 全波电压有效值比差寄存器 0x2d
//    DSP_CFG_CALI_RMSIA,	//13 IA全波电流有效值比差寄存器 0x2f
//    DSP_CFG_CALI_RMSIB,	//14 IB全波电流有效值比差寄存器 0x31
//    DSP_CFG_CALI_PA,		//15 有功功率A比差校正寄存器 0x25
//    DSP_CFG_DC_PA,			//16 有功功率A二次补偿寄存器 0x26
//    DSP_CFG_DC_QA,			//17 无功功率A二次补偿寄存器	0x28
//    DSP_CFG_RMS_DCIA,   //18 电流A有效值小信号校正  0x30

//    DSP_CFG_CALI_PB,	//19 有功功率B比差校正寄存器	0x29
//    DSP_CFG_DC_PB,		//20 有功功率B二次补偿寄存器	0x2a
//    DSP_CFG_DC_QB,		//21 无功功率B二次补偿寄存器	0x2c
//    DSP_CFG_RMS_DCIB, //22 B路电流有效值小信号校正 0x32
//};

//uint8_t const  RMS_RegAddr[] =
//{
//    DATAP,        //A路有功功率
//    DATAQ,        //无功功率
//    RMSU,         //电压通道的有效值
//    RMSI1,        //电流通道1的有效值
//    RMSI2,        //电流通道2的有效值
//    FREQ,         //电压频率
//    DATAPB,       //B通道有功
//    DATAQB,       //B通道无功
//    DATASA,       //A通道视在
//    DATASB,       //B通道视在

//    DSP_DAT_CH1_AVG, // 基波可选通道1平均值
//    DSP_DAT_CH2_AVG // 基波可选通道2平均值

//};



//em_config_t em_config = {0};
//uint32_t write_em_time = 0;
//S_RacCtrl gs_RacCtrl;  // 定义全局变量

//EM_PROCESS_T single_phase_process = single_phase_data_read; //单相电表处理流程
//S_CHANNEL gs_Channel; // 通道结构体变量

//uint8_t measure_mode;

//S_RMS gs_RmsData_bm; // 计量芯片返回的数据(补码)
//RMS_YM gs_Rms_ym; 	// 转化成的计量数据(原码)
//S_JBPM gs_JbPm;  		// 校表参数寄存器
//EM_RMS_DATA_T EM_rms_data; // 实际使用的电表数据 (功率等)

//uint32_t rms_ul_U_Buf[10]; // 存储最近10次的电压平均值
//signed long rms_ul_U_diff; // 最新电压值和历史前9次的差值
//double rms_ul_U_dp; // 最新电压相差百分比
//unsigned long long rms_ul_USum; // 电压累加值
//uint32_t rms_ul_I1Avg, rms_ul_UAvg; // 之前A路电流/电压平均值
//uint16_t guc_readrms_msCnt; //读取电流计时计数器




///**********************************************************************
//**函数原型:	void em_ctrl_set(void)
//**函数作用:	计算单位电压电流功率的寄存机值
//**入口参数:	无
//**出口参数:	无
//**备    注:	intput_v intput_Ia intput_Ib为单片机引脚输入的电压
//			电压： 0.066×8×825272641/220 = 1980654;
//						电流 A：0.00125×32×825272641/5 = 4621526；
//						电流 B：0.01×4×825272641/5 = 6602181；
//						功率 A：0.066×8×0.000875×32×634300460/(220×5)=8525;
//						功率 B：0.066×8×0.01×4×634300460/(220×5)=12178;
//************************************************************************/


//void em_ctrl_set()
//{
//    /*电压采样使用的是 6×200kΩ+360Ω的分压电路*/
//    em_config.intput_v = ((float_t)rated_voltage * 360) / (1200360); //0.0689
//    /*A 路电流采样使用 250μΩ锰铜，B 路电流采样用的是 5(80A) 2mA 0.1 10Ω 50Hz   抗直流分量  1.5Imax（交流）的 CT 线圈*/
//    em_config.intput_Ia = ((float_t)manganin_resistance * (float_t)rated_current) / 1000000; //0.00125

//    em_config.intput_Ib = ((float_t)transformer_parameter * (ib_res + ib_res)) / 1000; // 0.0
//    em_config.ratio_volt = (float_t)(em_config.intput_v * 8 * 825272641) / rated_voltage;  //1980654
//    em_config.ratio_IA = (float_t)(em_config.intput_Ia * 32 * 825272641) / (float_t)rated_current;	// 6602181
//    em_config.ratio_IB = (float_t)(em_config.intput_Ib * 4 * 825272641) / (float_t)rated_current ;	// 5281744

//    em_config.ratio_PA = (float_t)(em_config.intput_v * em_config.intput_Ia * 8 * 32 * 634300460) / (float_t)(
//                             rated_voltage * rated_current);	// 12178.56
//    em_config.ratio_PB = (float_t)(em_config.intput_v * em_config.intput_Ib * 8 * 4 * 634300460) / (float_t)(
//                             rated_voltage * rated_current) ; // 9742.85
//    // 启动门限
//    gs_JbPm.ul_CTH = ( (1800000) / ((Pulse_constant) * (start_current / rated_current) * rated_voltage *
//                                    rated_current * 16))  * 204800;
//    // 能量桶门限值
//    gs_JbPm.ul_EGYTH = ((em_config.intput_v * em_config.intput_Ia * 32 * 8 * 634300460) / (float_t)(
//                            rated_voltage * rated_current) / (float_t)(Pulse_constant * 16384)) * 204800 * 1800000 ;


//    if (gs_JbPm.ui_JbCRC !=	do_CRC((uint8_t *)&gs_JbPm, sizeof(S_JBPM) - 4))
//    {
//        // 如果属于第一次初始化校表数据, 写入门限值
//        eeprom_global_data_2_e2(DATA_OP_JBPM); // 门限值数据写入e2
//    }


//}


//// 写checksum 寄存器, 设置启动checksum
//void Raccoon_UpdateChecksum(void)
//{
//    static uint32_t sum = 0, Rbuf, tmp;
//    uint8_t i;

//    // 0x0 ---  0x7
//    for (i = 0 ; i <= 7; i++)
//    {
//        WDT_Clear();
//        tmp = ReadRaccoon(i, 1);

//        while (!tmp)
//        {
//            tmp = ReadRaccoon(i, 1);
//        }

//        for (uint8_t j = 4; j > 0; j--)
//        {
//            Rbuf += (uint32_t)gs_RacCtrl.rev_Buf[j - 1] << 8 * (j - 1);
//        }

//        sum += Rbuf;
//        Rbuf = 0;
//    }

//    // 0x25 ---  0x3A
//    for (i = 37; i <= 58 ; i++)
//    {
//        WDT_Clear();
//        tmp = ReadRaccoon(i, 1);

//        while (!tmp)
//        {
//            tmp = ReadRaccoon(i, 1);
//        }

//        for (uint8_t j = 4; j > 0; j--)
//        {
//            Rbuf += (uint32_t)gs_RacCtrl.rev_Buf[j - 1] << 8 * (j - 1);
//        }

//        sum += Rbuf;
//        Rbuf = 0;
//    }

//    // 0x55 ---  0x60
//    for (i = 85; i <= 96 ; i++)
//    {
//        WDT_Clear();
//        tmp = ReadRaccoon(i, 1);

//        while (!tmp)
//        {
//            tmp = ReadRaccoon(i, 1);
//        }

//        for (uint8_t j = 4; j > 0; j--)
//        {
//            Rbuf += (uint32_t)gs_RacCtrl.rev_Buf[j - 1] << 8 * (j - 1);
//        }

//        sum += Rbuf;
//        Rbuf = 0;
//    }

//    // 最后一个0x80寄存器不用加了, 因为默认都是0
//    sum = 0xFFFFFFFF-sum;
//    tmp = WriteRaccoon(sum, DSP_CFG_CKSUM);

//    while (!tmp)
//    {
//        tmp = WriteRaccoon(sum, DSP_CFG_CKSUM);
//    }

//    sum = 0;
//    tmp = WriteRaccoon(0x0000FFFF, SYS_INTSTS);

//    while (!tmp)
//    {
//        tmp = WriteRaccoon(0x0000FFFF, SYS_INTSTS);
//    }

//    ReadRaccoon(SYS_INTSTS, 1); //读标志清标志位
//}



///*=========================================================================================\n
//* @function_name: Raccoon_UpdatePar
//* @function_file: Raccoon.c
//* @描述更新校表参数，相位通电情况
//*
//* @参数:
//* @返回:
//* @作者:
//* @备注:
//*-------------------------------------------------------------------------------------------
//* @修改人:
//* @修改内容:
//===========================================================================================*/
//void Raccoon_UpdatePar(void)
//{
//    uint8_t i, tmp;
//    uint32_t RacReg_buf;

//    for (i = 0; i < (sizeof(RegAddr) / sizeof(uint8_t)); i++)
//    {
//        WDT_Clear();

//        if (i < 9)   //控制寄存器
//        {
//            if (i == 4)
//            {
//                if (gs_Channel.ucSta == SETA)
//                {

//                    RacReg_buf = DSP_CTRL2_Value_ChA; // A路设置能量桶 1 2
//                }
//                else
//                {
//                    RacReg_buf = DSP_CTRL2_Value_ChB; // A路设置能量桶 1 2

//                }
//            }
//            else
//            {
//                RacReg_buf = RegValue[i];
//            }

//            tmp = WriteRaccoon(RacReg_buf, RegAddr[i]);

//            while (tmp != true)
//            {
//                WDT_Clear();
//                log_print(LL_ALL, "%d reg write fail", i);
//                tmp = WriteRaccoon(RacReg_buf, RegAddr[i]);
//            }
//        }
//        else
//        {
//            if(i == 9)
//            {


//                // A路和B路门限值不一样
//                if(gs_Channel.ucSta == SETA)
//                {

//                    gs_JbPm.ul_EGYTH = ((em_config.intput_v * em_config.intput_Ia * 32 * 8 * 634300460) / (float_t)(
//                                            rated_voltage * rated_current) / (float_t)(Pulse_constant * 16384)) * 204800 * 1800000 ;

//                }
//                else if(gs_Channel.ucSta == SETB)
//                {

//                    gs_JbPm.ul_EGYTH = ((em_config.intput_v * em_config.intput_Ib * 4 * 8 * 634300460) / (float_t)(
//                                            rated_voltage * rated_current) / (float_t)(Pulse_constant * 16384)) * 204800 * 1800000 ;

//                }

//            }

//            // 校表寄存器
//            RacReg_buf = (uint32_t) * ((&gs_JbPm.ul_EGYTH) + i - 9);

//            if (i == 15)   // A路功率比差校正
//            {
//                WDT_Clear();
//                tmp = WriteRaccoon(RacReg_buf, RegAddr[i]);
////								tmp = WriteRaccoon(RacReg_buf , FUND_CALI_PA); // 基波a有有功比差

//                while (tmp != true)
//                {
//                    WDT_Clear();
//                    log_print(LL_ALL, "pa act bc reg write fail");
//                    tmp = WriteRaccoon(RacReg_buf, RegAddr[i]);
////										tmp = WriteRaccoon(RacReg_buf , FUND_CALI_PA); // 基波a有有功比差

//                }

//                tmp = WriteRaccoon(RacReg_buf, DSP_CFG_CALI_QA);  //无功比差 = 有功比差
////								tmp = WriteRaccoon(RacReg_buf, FUND_CALI_QA);  //	基波无功比差 = 有功比差

//                while (tmp != true)
//                {
//                    WDT_Clear();
//                    log_print(LL_ALL, "pa react bc reg write fail");
//                    tmp = WriteRaccoon(RacReg_buf, DSP_CFG_CALI_QA);
////										tmp = WriteRaccoon(RacReg_buf, FUND_CALI_QA);  //	基波无功比差 = 有功比差
//                }

//            }
//            else if (i == 19)
//            {
//                // B路功率比差校正
//                tmp = WriteRaccoon(RacReg_buf, RegAddr[i]);
////								tmp = WriteRaccoon(RacReg_buf,FUND_CALI_PB);

//                while (tmp != true)
//                {
//                    WDT_Clear();
//                    log_print(LL_ALL, "pb act bc reg write fail");
//                    tmp = WriteRaccoon(RacReg_buf, RegAddr[i]);
////										tmp = WriteRaccoon(RacReg_buf,FUND_CALI_PB);

//                }

//                tmp = WriteRaccoon(RacReg_buf, DSP_CFG_CALI_QB);  //无功比差 = 有功比差
////								tmp = WriteRaccoon(RacReg_buf, FUND_CALI_QB);  //无功比差 = 有功比差

//                while (tmp != true)
//                {
//                    WDT_Clear();
//                    log_print(LL_ALL, "pb react bc reg write fail");
//                    tmp = WriteRaccoon(RacReg_buf, DSP_CFG_CALI_QB);
////										tmp = WriteRaccoon(RacReg_buf, FUND_CALI_QB);  //无功比差 = 有功比差
//                }
//            }
//            else     //门限和校表
//            {
//                tmp = WriteRaccoon(RacReg_buf, RegAddr[i]);

//                while (tmp != true)
//                {
//                    //                    WDT_Clear();
//                    log_print(LL_ALL, "%d reg write fail", i);
//                    tmp = WriteRaccoon(RacReg_buf, RegAddr[i]);
//                }
//            }
//        }
//    }

//    Raccoon_UpdateChecksum(); // checksum写入

//    tmp = WriteRaccoon( SYS_IOCFG0_Value, SYS_IOCFG0); //IO口配置

//    while (tmp != true)
//    {
//        WDT_Clear();
//        log_print(LL_ALL, "SYS_IOCFG0_Value write fail");
//        tmp = WriteRaccoon( SYS_IOCFG0_Value, SYS_IOCFG0); //IO口配置
//    }

//    WriteRaccoon(0x00000018, 0x75); //chksum错不关闭cf

//    uw_Delay_em_checksum_1ms = 1000;
//    METER_EM_NORMAL_FLAG = 1;
//}






///*=========================================================================================\n
//* @function_name: Eny_RefVar
//* @function_file: EnergyBottom.c
//* @描述: 从E2中读出校表参数，同时进行完整性校验，如果正确，则进行刷新，不正确则用初始化数据
//*
//* @参数:
//* @返回:
//* @作者:   lwb (2012-03-02)
//* @备注:
//*-------------------------------------------------------------------------------------------
//* @修改人:
//* @修改内容:
//===========================================================================================*/
//void Eny_RefVar(void)
//{
//    // 读取ee2中的校表数据
//    eeprom_e2_data_2_global(DATA_OP_JBPM); // 读取e2中的校表参数数据 刷新全局变量
//    Raccoon_UpdatePar(); // 刷新计量参数寄存器, 写入计量芯片寄存器
//}



///**********************************************************************
//**函数原型:	void Uart5_Transmit(void)
//**函数作用:	向计量芯片发送数据
//**备    注:
//************************************************************************/
//void Uart5_Transmit(void)
//{
//    if (gs_RacCtrl.ucStatus == Rac_Send)
//    {
//        if (gs_RacCtrl.ucSendPoint < gs_RacCtrl.ucSendLen)
//        {
//            UART5->DATA = gs_RacCtrl.sen_Buf[gs_RacCtrl.ucSendPoint++];//发送数据
//        }
//        else
//        {
//            gs_RacCtrl.ucStatus = Rac_Rev; //接收这完成，变更为接收状态
//        }
//    }
//}



//// 写寄存器数据
//uint8_t  WriteRaccoon(uint32_t Data, uint16_t Addr)
//{
//    uint8_t i;
//    volatile uint8_t ucSum;
//    gs_RacCtrl.sen_Buf[0] = 0x7d;
//    gs_RacCtrl.sen_Buf[1] = (uint8_t)((0 << 4) | ((SlaveAddr) << 2) | RacWrite);
//    gs_RacCtrl.sen_Buf[2] = (uint8_t)(Addr & 0x007f); //Register address  Bit[6:0]
//    gs_RacCtrl.sen_Buf[3] = (uint8_t)(Data & 0x000000ff);
//    gs_RacCtrl.sen_Buf[4] = (uint8_t)((Data & 0x0000ff00) >> 8);
//    gs_RacCtrl.sen_Buf[5] = (uint8_t)((Data & 0x00ff0000) >> 16);
//    gs_RacCtrl.sen_Buf[6] = (uint8_t)((Data & 0xff000000) >> 24);
//    //计算校验和
//    gs_RacCtrl.sen_Buf[7] =  0;

//    for (i = 1; i < 7; i++)
//    {
//        gs_RacCtrl.sen_Buf[7] += gs_RacCtrl.sen_Buf[i];
//    }

//    gs_RacCtrl.sen_Buf[7]  = ~gs_RacCtrl.sen_Buf[7];
//    gs_RacCtrl.sen_Buf[7]  = gs_RacCtrl.sen_Buf[7] + 0x33;
//    ucSum = gs_RacCtrl.sen_Buf[7];
//    gs_RacCtrl.ucStatus = Rac_Send;     //进入发送状态
//    gs_RacCtrl.ucSendLen = 8;
//    gs_RacCtrl.ucSendPoint = 0;
//    gs_RacCtrl.ucRevLen = 1; // 接受一个checksum 字节作为响应
//    gs_RacCtrl.ucRevPoint = 0;
//    Uart5_Transmit();     // 计量串口发送
//    //    uw_Delay_em_comm_wait_1ms =  ((BAUDRate_1Byte_OverTime * 9 + 10) / 10) + 1; //发送8个字节,接收1个字节 单位:10ms 进一制
//    uw_Delay_em_comm_wait_1ms = 100;

//    while (gs_RacCtrl.ucStatus != Rac_WaitPro)
//    {
//        if (uw_Delay_em_comm_wait_1ms == 0)
//        {
//            // 超时
//            log_print(LL_ALL, "wait write resp timeout");
//            return false;                   //如果超时
//        }
//    }

//    Delay_ms(6);

//    if (gs_RacCtrl.rev_Buf[0] == ucSum)
//    {
//        log_print(LL_ALL, "wait write ack suc");
//        return true;
//    }
//    else
//    {
//        return false;
//    }
//}




///*=========================================================================================\n
//* @function_name: RxReset_V9360
//* @function_file: Raccoon.c
//* @描述: 低电平有效 P2.3输出低电平 持续40ms
//*
//* @参数:
//* @返回:
//* @作者:   lwb (2013-07-10)
//* @备注:
//*-------------------------------------------------------------------------------------------
//* @修改人:
//* @修改内容:
//===========================================================================================*/
//void RxReset_V9360(void)		//	V9360rx复位
//{
//    GPIO_InitType GPIO_InitStruct;
//    UART_DeInit(UART5);
//    /* UART5 TX pin(IOB7), output mode */
//    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
//    GPIO_InitStruct.GPIO_Pin = M_RX_GPIO_PIN;
//    GPIOBToF_Init(M_TX_RX_GPIO_TYPE, &GPIO_InitStruct);
//    GPIO_WriteBit(M_GPIODATINITTYPE, M_RX_PINNUM, 0);  //Rx输出低电平
//    Delay_ms(200);
//    GPIO_WriteBit(M_GPIODATINITTYPE, M_RX_PINNUM, 1);  //Rx恢复高电平
//    Delay_ms(10);
//}


///*=========================================================================================\n
//* @function_name: Init_UartRaccoon
//* @function_file: Raccoon.c
//* @描述:
//*
//* @参数:
//* @返回:
//* @作者:   lwb (2013-01-22)
//* @备注:
//*-------------------------------------------------------------------------------------------
//* @修改人:
//* @修改内容:
//===========================================================================================*/
//void Init_Uart5(void)
//{
//    UART_DeInit(UART5);
//    UART_InitType UART_InitStruct;
//    GPIO_InitType GPIO_InitStruct;
//    /* UART5 RX pin(IOB1), input mode */
//    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_INPUT;
//    GPIO_InitStruct.GPIO_Pin = M_RX_GPIO_PIN;
//    GPIOBToF_Init(M_TX_RX_GPIO_TYPE, &GPIO_InitStruct);
//    /* UART5 TX pin(IOB7), output mode */
//    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
//    GPIO_InitStruct.GPIO_Pin = M_TX_GPIO_PIN;
//    GPIOBToF_Init(M_TX_RX_GPIO_TYPE, &GPIO_InitStruct);
//    UART_StructInit(&UART_InitStruct);
//    UART_InitStruct.Mode     = UART_MODE_RX | UART_MODE_TX;
//    UART_InitStruct.Parity   = UART_PARITY_ODD;           //奇校验
//    UART_InitStruct.FirstBit = UART_FIRSTBIT_LSB;
//    UART_InitStruct.Baudrate = 4800;                      //固定波特率4800
//    UART_Init(UART5, &UART_InitStruct);
//    UART_INTConfig(UART5, UART_INT_RX, ENABLE);
//    UART_INTConfig(UART5, UART_INT_TXDONE, ENABLE);
//    CORTEX_SetPriority_ClearPending_EnableIRQ(UART5_IRQn, 1); //Enable UART transmit doen/receive interrupt
//}





//void measure_para_Updata(void)
//{
//    Eny_RefVar();
//}

//void measure_para_init(void)
//{
//    measure_para_Updata();
//}


//uint8_t i, j, tmp;


//// 计量初始化
//void em_init(void)
//{
//    RxReset_V9360(); //复位
//    Init_Uart5();    //串口5初始化
//    Delay_ms(100); 	 //初始化计量 延时200ms
//    WDT_Clear();
//    em_ctrl_set();   //计量基础参数设置
//    measure_para_init();
//    WDT_Clear();
//    log_print(LL_ALL, "em init suc");
//}







///*=========================================================================================\n
//* @function_name: ReadRaccoon
//* @function_file: Raccoon.h
//* @描述: 向raccoon读取数据
//*
//* @参数:
//* @param:Addr  读取起始地址
//* @param:num  读取word个数，32bit
//*
//* @返回:
//*
//* @return: uint8_t
//==========================================================================================*/
//uint8_t ReadRaccoon(uint16_t Addr, uint8_t num)
//{
//    uint8_t i;
//    volatile uint8_t ucSum;
//    volatile uint8_t Raccoon_Cmd1, Raccoon_Cmd2;
//    gs_RacCtrl.sen_Buf[0] = 0x7d;
//    gs_RacCtrl.sen_Buf[1] = (uint8_t)(((num - 1) << 4) | ((SlaveAddr) << 2) |
//                                      RacRead); //num：需要读取多少字的内容
//    gs_RacCtrl.sen_Buf[2] = (uint8_t)(Addr & 0x007f); //Register address  Bit[6:0]
//    Raccoon_Cmd1 = gs_RacCtrl.sen_Buf[1];
//    Raccoon_Cmd2 = gs_RacCtrl.sen_Buf[2];
//    gs_RacCtrl.sen_Buf[3] = 0;                    //sum 清零

//    for (i = 1; i < 3; i++)
//    {
//        gs_RacCtrl.sen_Buf[3] += gs_RacCtrl.sen_Buf[i];
//    }

//    gs_RacCtrl.sen_Buf[3]  = ~gs_RacCtrl.sen_Buf[3];
//    gs_RacCtrl.sen_Buf[3]  = gs_RacCtrl.sen_Buf[3] + 0x33;
//    gs_RacCtrl.ucStatus = Rac_Send;  //进入发送状态
//    gs_RacCtrl.ucSendLen = 4;			 	 // 发送4个字节
//    gs_RacCtrl.ucSendPoint = 0;
//    gs_RacCtrl.ucRevLen = (num * 4) + 1;	// 接收计量芯片响应字节个数
//    gs_RacCtrl.ucRevPoint = 0;
//    Uart5_Transmit(); // 计量串口5发送命令
//    //    uw_Delay_em_comm_wait_1ms = (uint8_t)((BAUDRate_1Byte_OverTime * (4 * num + 5) + 10) / 10)
//    //                                + 1; //发送4个字节,接收4*N+1个字节 单位:10ms 进一制
//    uw_Delay_em_comm_wait_1ms = 500;

//    while (gs_RacCtrl.ucStatus != Rac_WaitPro)
//    {
//        if (uw_Delay_em_comm_wait_1ms == 0)
//        {
//            log_print(LL_ALL, "wait timeout");
//            // 超时了,做超时处理
//            return false;           //如果超时
//        }
//    }

//    ucSum = Raccoon_Cmd1 + Raccoon_Cmd2;

//    for (i = 0; i < (num * 4); i++)      //读取不超过255个字节
//    {
//        ucSum += gs_RacCtrl.rev_Buf[i];
//    }

//    ucSum = ~ucSum;
//    ucSum += 0x33;
//    Delay_ms(6);

//    if (gs_RacCtrl.rev_Buf[num * 4] == ucSum)
//    {
//        return true;
//    }
//    else
//    {
//        return false;
//    }
//}



//// 在中断中调用该函数获取计量芯片返回的数据
//void Raccoon_UartReceive(void)
//{
//    uint8_t temp;

//    if (gs_RacCtrl.ucStatus == Rac_Rev)
//    {
//        if (gs_RacCtrl.ucRevPoint < gs_RacCtrl.ucRevLen)
//        {
//            // 还没接收结束
//            temp = UART_ReceiveData(UART5);
//            gs_RacCtrl.rev_Buf[gs_RacCtrl.ucRevPoint++] = temp; // 存入接收缓冲区

//            if (gs_RacCtrl.ucRevPoint == gs_RacCtrl.ucRevLen)
//            {
//                // 接收完成, 接收状态置为等待处理
//                gs_RacCtrl.ucStatus = Rac_WaitPro;
//            }
//        }
//    }
//}



//// A路 和 B路功率因数处理
//void power_factor_handler(void)
//{
//    if (isZero(EM_rms_data.apparent_power_A))   //避免输出NAN
//    {
//        EM_rms_data.act_pf_A = 0;		//有功功率因素
//        EM_rms_data.react_pf_A = 0;	//无功率因素
//    }
//    else
//    {
//        EM_rms_data.act_pf_A = (EM_rms_data.active_power_A) / (EM_rms_data.apparent_power_A);//A路功率因数
//        EM_rms_data.react_pf_A = (EM_rms_data.reactive_power_A) / (EM_rms_data.apparent_power_A); //A路功率因数

//        if (gs_RmsData_bm.ul_P & 0x80000000)	 	// 当读取的a路功率位负, A路的功率因数为负
//        {
//            EM_rms_data.act_pf_A = -EM_rms_data.act_pf_A;
//            EM_rms_data.react_pf_A = -EM_rms_data.react_pf_A;
//        }

//        //处理功率因数
//        if (isZero(EM_rms_data.current_average_A))   //电流为0 , 功率因数为0
//        {
//            EM_rms_data.act_pf_A  = 0;
//            EM_rms_data.react_pf_A  = 0;
//        }
//        else
//        {
//            if (fabs(EM_rms_data.act_pf_A) < 0.05)   //在正负0.05内视为0
//            {
//                EM_rms_data.act_pf_A = 0;
//            }
//            else
//            {
//                if (fabs(EM_rms_data.act_pf_A) > 1.10)  //超限异常归0
//                {
//                    EM_rms_data.act_pf_A  = 0;
//                }
//                else if (fabs(EM_rms_data.act_pf_A) > 1.00)
//                {
//                    EM_rms_data.act_pf_A = EM_rms_data.act_pf_A > 0 ? 1.00 : -1.00;//波理波动问题
//                }
//                else
//                {
//                }
//            }

//            if (fabs(EM_rms_data.react_pf_A) < 0.05)   //在正负0.1内视为0
//            {
//                EM_rms_data.react_pf_A  = 0;
//            }
//            else
//            {
//                if (fabs(EM_rms_data.react_pf_A) > 1.10)  //超限异常归0
//                {
//                    EM_rms_data.react_pf_A  = 0;
//                }
//                else if (fabs(EM_rms_data.react_pf_A) > 1.00)
//                {
//                    EM_rms_data.react_pf_A = EM_rms_data.react_pf_A > 0 ? 1.00 : -1.00;//处理波动问题
//                }
//                else
//                {
//                }
//            }
//        }

//    }

//    if (isZero(EM_rms_data.apparent_power_B))   //避免输出NAN
//    {
//        EM_rms_data.act_pf_B = 0;		//有功功率因素
//        EM_rms_data.react_pf_B = 0;	//无功率因素
//    }
//    else
//    {
//        EM_rms_data.act_pf_B = (EM_rms_data.active_power_B) / (EM_rms_data.apparent_power_B);			//B路功率因数
//        EM_rms_data.react_pf_B = (EM_rms_data.reactive_power_B) / (EM_rms_data.apparent_power_B); //B路功率因数

//        if (gs_RmsData_bm.ul_PB & 0x80000000)	 	// 当读取的b路功率位负, b路的功率因数为负
//        {
//            EM_rms_data.act_pf_B = -EM_rms_data.act_pf_B;
//            EM_rms_data.react_pf_B = -EM_rms_data.react_pf_B;
//        }

//        //处理特殊情况 功率因数
//        if (EM_rms_data.current_average_B == 0)   //电流为0
//        {
//            EM_rms_data.act_pf_B  = 0;
//            EM_rms_data.react_pf_B  = 0;
//        }
//        else
//        {
//            if (fabs(EM_rms_data.act_pf_B) < 0.05)   //在正负0.05内视为0
//            {
//                EM_rms_data.act_pf_B = 0;
//            }
//            else
//            {
//                if (fabs(EM_rms_data.act_pf_B) > 1.10)   //超限异常归0
//                {
//                    EM_rms_data.act_pf_B  = 0;
//                }
//                else if (fabs(EM_rms_data.act_pf_B) > 1.00)
//                {
//                    EM_rms_data.act_pf_B = EM_rms_data.act_pf_B > 0 ? 1.00 : -1.00;//波理波动问题
//                }
//                else
//                {
//                }
//            }

//            if (fabs(EM_rms_data.react_pf_B) < 0.05)   //在正负0.1内视为0
//            {
//                EM_rms_data.react_pf_B  = 0;
//            }
//            else
//            {
//                if (fabs(EM_rms_data.react_pf_B) > 1.10)   //超限异常归0
//                {
//                    EM_rms_data.react_pf_B  = 0;
//                }
//                else if (fabs(EM_rms_data.react_pf_B) > 1.00)
//                {
//                    EM_rms_data.react_pf_B = EM_rms_data.react_pf_B > 0 ? 1.00 : -1.00;//处理波动问题
//                }
//                else
//                {
//                }
//            }
//        }
//    }

//    // A路 B路 取大的作为主体
////    EM_rms_data.act_pf 	 = fabs(EM_rms_data.act_pf_A) > fabs(EM_rms_data.act_pf_B) ? EM_rms_data.act_pf_A :
////                           EM_rms_data.act_pf_B;

////		EM_rms_data.react_pf = fabs(EM_rms_data.react_pf_A) > fabs(EM_rms_data.react_pf_B) ? EM_rms_data.react_pf_A :
////                           EM_rms_data.react_pf_B;

//    if(gs_Channel.ucSta == SETA )
//    {
//        EM_rms_data.act_pf 	  = EM_rms_data.act_pf_A;
//        EM_rms_data.react_pf  = EM_rms_data.react_pf_A;
//    }
//    else
//    {
//        EM_rms_data.act_pf 	= EM_rms_data.act_pf_B;
//        EM_rms_data.react_pf  = EM_rms_data.react_pf_B;
//    }


//}


//void get_em_log(void)
//{
//    log_print(LL_ALL, "bm:%08x , PA:%.2f", gs_RmsData_bm.ul_P,  EM_rms_data.active_power_A);
//    log_print(LL_ALL, "bm:%08x , QA:%.2f", gs_RmsData_bm.ul_Q, EM_rms_data.reactive_power_A);
//    log_print(LL_ALL, "bm:%08x , PB:%.2f", gs_RmsData_bm.ul_PB, EM_rms_data.active_power_B);
//    log_print(LL_ALL, "bm:%08x , QB:%.2f", gs_RmsData_bm.ul_QB, EM_rms_data.reactive_power_B);
//    log_print(LL_ALL, "bm:%08x , volt:%.2f", gs_RmsData_bm.ul_U, EM_rms_data.volt_average);
//    log_print(LL_ALL, "bm:%08x , IA:%.3f", gs_RmsData_bm.ul_I1, EM_rms_data.current_average_A);
//    log_print(LL_ALL, "bm:%08x , IB:%.3f", gs_RmsData_bm.ul_I2, EM_rms_data.current_average_B);
//    log_print(LL_ALL, "bm:%08x , HZ:%.2f", gs_RmsData_bm.ul_Hz, EM_rms_data.frequency);
//    log_print(LL_ALL, "SZA:%.2f", EM_rms_data.apparent_power_A);
//    log_print(LL_ALL, "SZB:%.2f", EM_rms_data.apparent_power_B);
//}


///**********************************************************************
//**函数原型:	void em_data_read(void)
//**函数作用:	计量芯片数据读取采集
//**入口参数:	无
//**出口参数:	无
//************************************************************************/
//void em_data_read(void)
//{
//    uint8_t i, ReadRmsErrFlg;
//    uint32_t * pRmsData;
//    static uint8_t ReadRmsErrCnt = 0;
//    ReadRmsErrFlg = 0;
//    pRmsData = (uint32_t *)&gs_RmsData_bm; //得到原始数据的指针

//    for (i = 0; i < (sizeof(RMS_RegAddr) / sizeof(uint8_t)); i++)
//    {
//        WDT_Clear();

//        // 循环读取所有读取的计量寄存器
//        if (ReadRaccoon(RMS_RegAddr[i], 1))
//        {
//            FCpyTMem((uint8_t *)pRmsData, (uint8_t *)gs_RacCtrl.rev_Buf, 4); // 复制接收到的数据到变量中,每次4个字节
//            pRmsData++; // 这++ , 偏移的是4个字节, 他是按照 uint32_t * 偏移的

//            //************************************ A路 B路 有功无功 ******************************************

//            // A通道
//            if (i == 0)   //A路有功  用于CF累加
//            {
//                gs_Rms_ym.ul_P =  bm_to_ym(gs_RmsData_bm.ul_P); // 补码转化成原码
//                EM_rms_data.active_power_A = (float_t)gs_Rms_ym.ul_P / (float_t) em_config.ratio_PA ;   // 获得A路有功实际值

//                if ((float) EM_rms_data.active_power_A <  (rated_current * rated_voltage * 2 /
//                        1000) )   //额定2‰   1.1W(0.1%) * 2
//                {
//                    gs_power_energycal.ul_act_power_ym_A = 0;
//                }
//                else
//                {
//                    gs_power_energycal.ul_act_power_ym_A  = gs_Rms_ym.ul_P;
//                }

//            }



//            if (i == 1)   //A路无功
//            {
//                gs_Rms_ym.ul_Q = bm_to_ym(gs_RmsData_bm.ul_Q); // 获取原码
//                EM_rms_data.reactive_power_A = (float_t) gs_Rms_ym.ul_Q / (float_t) em_config.ratio_PA;

//                if ((float)EM_rms_data.reactive_power_A < ( rated_current * rated_voltage * 2 /
//                        1000) )   //额定2‰   1.1W(0.1%) *2
//                {
//                    gs_power_energycal.ul_react_power_ym_A = 0;
//                }
//                else
//                {
//                    gs_power_energycal.ul_react_power_ym_A  = gs_Rms_ym.ul_Q;
//                }
//            }

//            if (i == 6)   //B路有功
//            {
//                // b路有功的补码转化成原码
//                gs_Rms_ym.ul_PB = bm_to_ym(gs_RmsData_bm.ul_PB);
//                EM_rms_data.active_power_B = (float_t) gs_Rms_ym.ul_PB / (float_t) em_config.ratio_PB;

//                if ((float)EM_rms_data.active_power_B < ( rated_current * rated_voltage * 2 /
//                        1000))   //额定2‰   1.1W (0.1%) *2
//                {
//                    gs_power_energycal.ul_act_power_ym_B = 0;
//                }
//                else
//                {
//                    gs_power_energycal.ul_act_power_ym_B = gs_Rms_ym.ul_PB;
//                }
//            }

//            if (i == 7)   //B路无功
//            {
//                gs_Rms_ym.ul_QB = bm_to_ym(gs_RmsData_bm.ul_QB);
//                EM_rms_data.reactive_power_B = (float_t) gs_Rms_ym.ul_QB / (float_t) em_config.ratio_PB;

//                if ((float)EM_rms_data.reactive_power_B < ( rated_current * rated_voltage * 2 /
//                        1000))   //额定2‰   1.1W(0.1%) *2
//                {
//                    gs_power_energycal.ul_react_power_ym_B = 0;
//                }
//                else
//                {
//                    gs_power_energycal.ul_react_power_ym_B = gs_Rms_ym.ul_QB;
//                }
//            }

//            if (i == 2)
//            {
//                //电压
//                gs_Rms_ym.ul_U = bm_to_ym(gs_RmsData_bm.ul_U); // 补码转原码
//                EM_rms_data.volt_average = (float_t)gs_Rms_ym.ul_U / (float_t) em_config.ratio_volt;  // 获取电压

//            }

//            if (i == 3)
//            {
//                // A路电流
//                gs_Rms_ym.ul_I1 = bm_to_ym(gs_RmsData_bm.ul_I1);
//                EM_rms_data.current_average_A = (float_t)gs_Rms_ym.ul_I1 / (float_t)em_config.ratio_IA;

//                // 周期内的最大电流更新
//                if(EM_rms_data.current_average_A > harmonic_ms_data.max_Ia)
//                {
//                    harmonic_ms_data.max_Ia = EM_rms_data.current_average_A ;
//                }

//            }

//            if (i == 4)   // B路电流
//            {
//                gs_Rms_ym.ul_I2 = bm_to_ym(gs_RmsData_bm.ul_I2);
//                EM_rms_data.current_average_B = (float_t) gs_Rms_ym.ul_I2 / (float_t) em_config.ratio_IB;
//            }

//            if (i == 5)   // 电压频率
//            {
//                gs_Rms_ym.ul_Hz = bm_to_ym(gs_RmsData_bm.ul_Hz);
//                gs_Rms_ym.ul_Hz = freq_const / gs_Rms_ym.ul_Hz;

//                if ((DSP_CTRL0_Value & 0x30000000) == 0)
//                {
//                    gs_Rms_ym.ul_Hz = gs_Rms_ym.ul_Hz * 16;
//                }
//                else if ((DSP_CTRL0_Value & 0x30000000) == 2)
//                {
//                    gs_Rms_ym.ul_Hz = gs_Rms_ym.ul_Hz * 64;
//                }

//                EM_rms_data.frequency = (float_t) gs_Rms_ym.ul_Hz;
//            }

//            // 视在功率A
//            if (i == 8)
//            {
//                gs_Rms_ym.ul_SA =  bm_to_ym(gs_RmsData_bm.ul_SA); // 补码转化成原码
//                EM_rms_data.apparent_power_A = (float_t)gs_Rms_ym.ul_SA / (float_t)em_config.ratio_PA; // 获得A路视在功率
//            }

//            // 视在功率B
//            if (i == 9)
//            {
//                gs_Rms_ym.ul_SB =  bm_to_ym(gs_RmsData_bm.ul_SB); // 补码转化成原码
//                EM_rms_data.apparent_power_B = (float_t)gs_Rms_ym.ul_SB / (float_t) em_config.ratio_PB; // 获得B路视在功率
//            }

//            // 基波通道1
//            if(i == 10)
//            {
//                gs_Rms_ym.ul_data_ch1 = bm_to_ym(gs_RmsData_bm.ul_data_ch1);
//            }

//            // 基波通道2
//            if(i == 11)
//            {
//                gs_Rms_ym.ul_data_ch2 = bm_to_ym(gs_RmsData_bm.ul_data_ch2);
//            }



//            //******************************************************************************
//        }
//        else
//        {
//            ReadRmsErrFlg = 1;   //读取有效值存在通信异常
//        }
//    }

//    if (ReadRmsErrFlg)
//    {
//        if (ReadRmsErrCnt < 3)
//        {
//            ReadRmsErrCnt++;
//        }
//        else                     //连续3次通信异常，复位计量芯片
//        {
//            FCpyTMem((uint8_t *)&gs_RmsData_bm, 0, sizeof(gs_RmsData_bm)); //获取的数值清零
//            em_init();	// 计量初始化流程
//            Raccoon_UpdatePar();  //计量参数刷新
//            ReadRmsErrCnt = 0;    //复位计量芯片，读取有效值异常计数值清0
//        }
//    }
//    else    // 通信正常
//    {
//        power_factor_handler();	// 功率因数获取


//        ReadRmsErrCnt = 0;    //，读取有效值异常计数值清0
//    }
//}



///**********************************************************************
//**函数原型:	void em_checksum(void)
//**函数作用:	计量芯片checksum验证
//**入口参数:	无
//**出口参数:	无
//************************************************************************/
//void em_checksum(void)
//{
//    uint8_t ucbuf[4];

//    if (ReadRaccoon(SYS_STS, 1))
//    {
//        FCpyTMem(ucbuf, gs_RacCtrl.rev_Buf, 4);  // 复制读取到的中断状态寄存器数据到临时变量

//        if ((ucbuf[0] & BIT0) == BIT0)          //校验和状态位 bit0
//        {
//            log_print(LL_ALL, "check sum err");
//            memset((uint8_t *)&gs_RmsData_bm, 0, sizeof(gs_RmsData_bm));  //有效值变量清0
//            em_init();
//        }
//        else
//        {
//            //					log_print(LL_ALL , "check sum suc");
//        }
//    }
//    else
//    {
//        // 这个情况是读取寄存器错误, 如果错误, 那么读取计量数据也会错误, 所以不需要重复处理
//        log_print(LL_ALL, "check sum read err");
//    }
//}


//// 判断 零线 > 火线 电流 , 零线电流方向正常 ,  最大电流>=300ma, 60s内,电流差超过10%
//void current_inscheck(void)
//{
//    static uint8_t campare_cnt = 0;

//    if (EM_rms_data.current_average_A > EM_rms_data.current_average_B  && EM_rms_data.act_pf_B > 0)
//    {
//        // 火线电流 > 零线电流, 且B路方向是正向
//        if (EM_rms_data.current_average_A >= 0.3)   // 最大电流 >= 300ma
//        {
//            if (EM_rms_data.current_average_A > EM_rms_data.current_average_B * 1.1)   // 两路电流差60s内超过10%
//            {
//                if(campare_cnt <= 60) campare_cnt++;

//            }
//            else
//            {
//                campare_cnt = 0;
//            }
//        }
//    }

//    if (campare_cnt >= 60 && TAMPER_INSCEK_FLAG == 0)
//    {

//        TAMPER_INSCEK_FLAG = 1; // 符合异常条件
//        gui_abuse_Event |= FLAG_ABUSE_INSCEK;
//        gui_write_ee_flash_Event |=  FLAG_WRITE_EE_INSCEK_EVENT;

//    }

//    if(TAMPER_INSCEK_FLAG == 1 && campare_cnt < 60 )
//    {
//        TAMPER_INSCEK_FLAG = 0;
//        MainData.event_data.tampering_status &=  ~(TEMPER_CODE_INSCEK); // 两路电流差取消篡改码
//    }



//}

//// 判断 零线 < 火线 电流 , 零线电流方向反向 ,  最大电流>=300ma, 60s内,电流差超过10%
//void current_gndcheck(void)
//{
//    static uint8_t campare_cnt = 0;

//    if (EM_rms_data.current_average_A < EM_rms_data.current_average_B  && EM_rms_data.act_pf_B < 0)  // 火线电流 < 零线电流, 且B路方向是反向
//    {
//        if (EM_rms_data.current_average_B >= 0.3)   // 最大电流 >= 300ma
//        {
//            if (EM_rms_data.current_average_A * 1.1 < EM_rms_data.current_average_B)   // 两路电流差60s内超过10%
//            {
//                if(campare_cnt <= 60) campare_cnt++;

//            }
//            else
//            {
//                campare_cnt = 0;
//            }
//        }

//    }

//    if (campare_cnt >= 60 && TAMPER_GNDCEK_FLAG == 0 )
//    {
//        TAMPER_GNDCEK_FLAG = 1; // 符合异常条件
//        gui_abuse_Event |= FLAG_ABUSE_GNDCEK;
//        gui_write_ee_flash_Event |= FLAG_WRITE_EE_GNDCEK_EVENT;

//    }

//    if(TAMPER_GNDCEK_FLAG == 1 && campare_cnt < 60)
//    {
//        TAMPER_GNDCEK_FLAG = 0;
//        MainData.event_data.tampering_status &=  ~(TEMPER_CODE_GNDCEK); // b路反向电流差取消
//    }

//}

//// 零线电流大于火线电流2A , 超过6小时
//void current_nbtl_2A_more6hour(void)
//{
//    static uint16_t campare_cnt = 0;

//    if(EM_rms_data.current_average_A < EM_rms_data.current_average_B)
//    {
//        if(EM_rms_data.current_average_B - EM_rms_data.current_average_A >= 2)
//        {
//            if(campare_cnt < 0x7fff) campare_cnt++;
//        }
//        else
//        {
//            campare_cnt = 0;
//        }
//    }

//    if (campare_cnt >= 21600 && TAMPER_NBTL_M6_FLAG == 0 )
//    {
//        TAMPER_NBTL_M6_FLAG = 1; // 符合异常条件
//        gui_abuse_Event |= FLAG_ABUSE_NBTL_M6;
//        gui_write_ee_flash_Event |= FLAG_WRITE_EE_NBTL_M6_EVENT;
//    }

//    if(TAMPER_NBTL_M6_FLAG == 1 && campare_cnt < 60)
//    {
//        TAMPER_NBTL_M6_FLAG = 0;
//        MainData.event_data.tampering_status &=  ~(TEMPER_CODE_NBTL_M6 ); // 篡改码更新B路电流超2A

//    }

//}


//// 反向功率检测
//void reve_power_judge(void)
//{
//    static uint8_t reve_cnt = 0;

//    if( EM_rms_data.act_pf_A > 0  )
//    {

//        TAMPER_REVERSE_CURRENT_FLAG = 0;
//        reve_cnt = 0;
//        MainData.event_data.tampering_status &=  ~(TEMPER_CODE_REVERSE_PHASE); // 篡改码更新反向电流

//    }
//    else if ( EM_rms_data.act_pf_A < 0 )
//    {

//        if(reve_cnt < 0x7F)	reve_cnt++;
//    }

//    if( TAMPER_REVERSE_CURRENT_FLAG == 0 && reve_cnt >= 5 )
//    {
//        gui_abuse_Event |= FLAG_ABUSE_REVERSE_POWER;
//        gui_write_ee_flash_Event |= FLAG_WRITE_EE_REVERSE_POWER_EVENT;

//        TAMPER_REVERSE_CURRENT_FLAG = 1;

//    }


//}


//// 检测到电流变化之后的计量通路切换
//void em_channel_A_or_B_switch(void)
//{
//    static uint32_t campare_cnt;

//    if( EM_rms_data.current_average_A < EM_rms_data.current_average_B  && EM_rms_data.act_pf_B < 0 )
//    {

//        if (EM_rms_data.current_average_B >= start_current )   // 最大电流 >= 启动电流
//        {
//            if (EM_rms_data.current_average_A * 100 * 1.1 < EM_rms_data.current_average_B * 100)   // 两路电流差超过10%
//            {


//                campare_cnt++;

//                // 校表实时监测
//                if(campare_cnt >= 3 && gs_Channel.ucSta == SETA) 	// 开始为A通道 )
//                {
//                    gs_Channel.ucSta = SETB;	// 切换为B通道
//                    Raccoon_UpdatePar();

//                }


//            }
//            else
//            {
//                campare_cnt = 0;
//            }
//        }

//    }
//    else if(EM_rms_data.current_average_A > EM_rms_data.current_average_B  && EM_rms_data.act_pf_A > 0)
//    {

//        if (EM_rms_data.current_average_A >= start_current)   // 最大电流 >= 启动电流
//        {
//            if (EM_rms_data.current_average_A * 100 > EM_rms_data.current_average_B * 1.1 * 100)   // 两路电流差超过10%
//            {

//                campare_cnt++;

//                // 校表实时监测
//                if(campare_cnt >= 3 && gs_Channel.ucSta == SETB) 	// 开始为A通道 )
//                {
//                    gs_Channel.ucSta = SETA;	// 开始为A通道
//                    Raccoon_UpdatePar();
//                }

//            }
//            else
//            {
//                campare_cnt = 0;
//            }
//        }

//    }

//}

