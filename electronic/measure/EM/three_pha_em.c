#include "main.h"

uint16_t Three_phase_em_read_msCnt; // 三相读取计量计时计数器
Three_phase_measure_init_T Three_phase_measure_init = measure_Ram_Init;	// 计量芯片初始化状态机

// 计量相关数据管理
Three_phase_data_T Three_phase_data =
{
    // 计量芯片运行状态机
    .Three_phase_measure_process = measure_init,

    // 计量芯片寄存器配置相关参数
    .Three_phase_reg_init =
    {
        // 配置常规寄存器参数
        .Three_phase_measure_Reg_Init =
        {
            // 寄存器地址		配置参数
            {RegANCtrl0,     0x00071111},		// 模拟控制寄存器 0
            {RegANCtrl1,     0x00000000},		// 模拟控制寄存器 1
            {RegANCtrl2,     0x7F005400},		// 模拟控制寄存器 2  	开关ABC三相电压、电流、零线电流adc采样，0x54是默认建议值
            {RegANCtrl3,     0x00000406},		// 模拟控制寄存器 3  	ADC时钟频率=819.2Khz  电能计量时钟=6.5536Mhz 0x406为建议值
            {RegMTPARA0,     0x000000FF},		// 计量控制寄存器 0  	使能ABC三相电压、电流、零线电流通道ADC数字信号输入
            {RegMTPARA1,     0x00000000},		// 计量控制寄存器 1  	ABC三相电压、电流、零线电流通道数字增益控制
            {RegMTPARA2,     0x027FA033},		// 计量控制寄存器 2  	比差分段禁止，角差分段使能 DMASPI输出使能 使能普通能量累加  CF0 CF1输出使能
            {ZZCPSEL,        0x00000000},		// 起动/潜动模式选择寄存器   启动潜动模式：根据基波瞬时电流有效值判断
            {ZZPA0,          0x00000015},		// 全波/基波合相有功功率 0 组合寄存器  全波/基波合相有功功率0=a、b、c有功功率代数和   CF0
            {ZZPA1,          0x0000002A},		// 全波/基波合相有功功率 0 组合寄存器  全波/基波合相有功功率1=a、b、c有功功率绝对值和
            {ZZQA0,          0x00000015},		// 全波/基波合相无功功率 0 组合寄存器  全波/基波合相无功功率0=a、b、c无功功率代数和   CF1
            {ZZQA1,          0x0000002A},		// 全波/基波合相无功功率 1 组合寄存器  全波/基波合相无功功率1=a、b、c无功功率绝对值和
            {ZZAPPA,         0x00000007},		// 全波/基波合相视在功率组合寄存器     全波/基波合相视在功率=a、b、b三相瞬时视在和
            {ZZPCF0A,        0x00002211},		// CF 脉冲来源选择寄存器               CF1~4脉冲来源配置  CF0=有功功率0  CF1=无功功率0  CF2=有功功率1  CF3=有功功率2
            {ZZEGYTHH,       0x00000000},		// 能量累加门限值寄存器高位
            {ZZEGYTHL,       0x0337B994},		// 能量累加门限值寄存器低位            能量门限
            {RegCTHH,        0x00005699},		// 起动/潜动判断门限值上限寄存器
            {RegCTHL,        0x00003DDB},		// 起动/潜动判断门限值下限寄存器
            {RegZZDCUM,		 0x00000000},		// 电流检测门限值寄存器
            {RegIRQ0,        0x00008000},		// IRQ0 中断使能寄存器
            {RegIRQ1,        0x00008000},		// IRQ1 中断使能寄存器
        },

        //配置校表寄存器参数
        .Three_phase_measure_jbReg_Init =
        {
            // 寄存器地址			 校表参数地址
            // 电压
            {RegWARTUA, (uint8_t*)&JB_REG_PARAM_DATA.slWARTUA },
            {RegWARTUB, (uint8_t*)&JB_REG_PARAM_DATA.slWARTUB },
            {RegWARTUC, (uint8_t*)&JB_REG_PARAM_DATA.slWARTUC },
            // 电流
            {RegWARTIA, (uint8_t*)&JB_REG_PARAM_DATA.slWARTIA },
            {RegWARTIB, (uint8_t*)&JB_REG_PARAM_DATA.slWARTIB },
            {RegWARTIC, (uint8_t*)&JB_REG_PARAM_DATA.slWARTIC },
            {RegWARTIN, (uint8_t*)&JB_REG_PARAM_DATA.slWARTIN },
            // 有功比差校正
            {RegWAPTA0, (uint8_t*)&JB_REG_PARAM_DATA.slWAPTAK0},
            {RegWAPTB0, (uint8_t*)&JB_REG_PARAM_DATA.slWAPTBK0},
            {RegWAPTC0, (uint8_t*)&JB_REG_PARAM_DATA.slWAPTCK0},
            // 无功比差校正
            {RegWAQTA,  (uint8_t*)&JB_REG_PARAM_DATA.slWAPTAK0},
            {RegWAQTB,  (uint8_t*)&JB_REG_PARAM_DATA.slWAPTBK0},
            {RegWAQTC,  (uint8_t*)&JB_REG_PARAM_DATA.slWAPTCK0},
            // 有功二次比差校正
            {RegWWAPTA, (uint8_t*)&JB_REG_PARAM_DATA.slWWAPTA },
            {RegWWAPTB, (uint8_t*)&JB_REG_PARAM_DATA.slWWAPTB },
            {RegWWAPTC, (uint8_t*)&JB_REG_PARAM_DATA.slWWAPTC },
            // 无功二次比差校正
            {RegWWAQTA, (uint8_t*)&JB_REG_PARAM_DATA.slWWAPTA },
            {RegWWAQTB, (uint8_t*)&JB_REG_PARAM_DATA.slWWAPTB },
            {RegWWAQTC, (uint8_t*)&JB_REG_PARAM_DATA.slWWAPTC },
            // 角差校正
            {RegWAEC0,  (uint8_t*)&JB_REG_PARAM_DATA.ulWAEC0  },
            {RegWAEC1,  (uint8_t*)&JB_REG_PARAM_DATA.ulWAEC0  },
            {RegWAEC2,  (uint8_t*)&JB_REG_PARAM_DATA.ulWAEC0  },
            {RegWAEC3,  (uint8_t*)&JB_REG_PARAM_DATA.ulWAEC0  },
            {RegWAEC4,  (uint8_t*)&JB_REG_PARAM_DATA.ulWAEC0  },
        },
    },

    // 计量芯片读取寄存器相关参数
    .Three_phase_measure_read_reg =
    {
        // 电压、功率都保留两位小数
        // 电流保留三位小数
        // 寄存器地址	存放读取数据的地址		读取长度		转换比例系数
        // 电压
        {RMSWUA,    (uint8_t*)&THREE_PHASE_MEASURE_DATA.U_X[E_PHS_A], 4, 14995},
        {RMSWUB,    (uint8_t*)&THREE_PHASE_MEASURE_DATA.U_X[E_PHS_B], 4, 14995},
        {RMSWUC,    (uint8_t*)&THREE_PHASE_MEASURE_DATA.U_X[E_PHS_C], 4, 14995},

        // 电流
        // 零线电流转换系数与ABC相电流转换系数相差10倍
        {RMSWIA,    (uint8_t*)&THREE_PHASE_MEASURE_DATA.I_X[E_PHS_A], 4, 133333},
        {RMSWIB,    (uint8_t*)&THREE_PHASE_MEASURE_DATA.I_X[E_PHS_B], 4, 133333},
        {RMSWIC,    (uint8_t*)&THREE_PHASE_MEASURE_DATA.I_X[E_PHS_C], 4, 133333},
        {RMSWIN,    (uint8_t*)&THREE_PHASE_MEASURE_DATA.I_X[E_PHS_N], 4, 13333},

        // 有功功率
        {DATAWPA,   (uint8_t*)&THREE_PHASE_MEASURE_DATA.P_X[E_PHS_A], 4, 239.92},
        {DATAWPB,   (uint8_t*)&THREE_PHASE_MEASURE_DATA.P_X[E_PHS_B], 4, 239.92},
        {DATAWPC,   (uint8_t*)&THREE_PHASE_MEASURE_DATA.P_X[E_PHS_C], 4, 239.92},
        {DATAWPABC, (uint8_t*)&THREE_PHASE_MEASURE_DATA.P_X[E_PHS_ALL], 4, 239.92},

        // 无功功率
        {DATAWQA,   (uint8_t*)&THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_A], 4, -239.92},
        {DATAWQB,   (uint8_t*)&THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_B], 4, -239.92},
        {DATAWQC,   (uint8_t*)&THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_C], 4, -239.92},
        {DATAWQABC, (uint8_t*)&THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_ALL], 4, -239.92},

        // 视在功率
        {DATAMAPPA, (uint8_t*)&THREE_PHASE_MEASURE_DATA.S_X[E_PHS_A], 4, 239.92},
        {DATAMAPPB, (uint8_t*)&THREE_PHASE_MEASURE_DATA.S_X[E_PHS_B], 4, 239.92},
        {DATAMAPPC, (uint8_t*)&THREE_PHASE_MEASURE_DATA.S_X[E_PHS_C], 4, 239.92},
        {DATAMASSUM, (uint8_t*)&THREE_PHASE_MEASURE_DATA.S_X[E_PHS_ALL], 4, 239.92},

        // 频率
        {DATAFREQA, (uint8_t*)&THREE_PHASE_MEASURE_DATA.freq[E_PHS_A], 2, 1},
        {DATAFREQB, (uint8_t*)&THREE_PHASE_MEASURE_DATA.freq[E_PHS_B], 2, 1},
        {DATAFREQC, (uint8_t*)&THREE_PHASE_MEASURE_DATA.freq[E_PHS_C], 2, 1},

        // 相位电压
        {DATAPHSB,  (uint8_t*)&THREE_PHASE_MEASURE_DATA.Vagl_X[E_PHS_B], 2, 1},
        {DATAPHSC,  (uint8_t*)&THREE_PHASE_MEASURE_DATA.Vagl_X[E_PHS_C], 2, 1},

        // 相位电流
        {DATAPHSIA, (uint8_t*)&THREE_PHASE_MEASURE_DATA.VIagl_X[E_PHS_A], 2, 1},
        {DATAPHSIB, (uint8_t*)&THREE_PHASE_MEASURE_DATA.VIagl_X[E_PHS_B], 2, 1},
        {DATAPHSIC, (uint8_t*)&THREE_PHASE_MEASURE_DATA.VIagl_X[E_PHS_C], 2, 1},
    },

    // 初始化计量报警相关标志
    .Alarm =
    {
        // 计量报警产生状态位
        .alarm_read =
        {
            .ReadRegister_T.Readalarm = 0x0000,
        },
        // 计量报警记录状态位
        .alarm_write =
        {
            .WriteRegister_T.Writealarm = 0x0000,
        },
    },
};



/**********************************************************************
**函数原型:	void Three_phase_em_read_timer_handler(void)
**函数作用:	定时设置读取计量芯片数据标记的处理函数
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_em_read_timer_handler(void)
{
    // 计量初始化成功且正常上电
    if (METER_EM_NORMAL_FLAG == 1 && METER_SLEEP_STATUS == 0 && METER_TEMP_WAKE_UP_FLAG == 0)
    {
        // 如果在读计量芯片寄存器数据不增加计数器的值
        // 现在的读方式是 每次读两个寄存器 不是一次读完所有的寄存器
        // 总共读27个计量寄存器 每两次读间隔为30ms,读完27计量寄存器总用时810ms
        if (gui_system_Event & FLAG_ET_READRMS)
        {
            return;
        }

        Three_phase_em_read_msCnt++;

        // 30ms读取计量数据(每进一次读两个计量寄存器)
        if (Three_phase_em_read_msCnt >= 3)
        {
            Three_phase_em_read_msCnt = 0;
            gui_system_Event |= FLAG_ET_READRMS;
        }
    }
}

/**********************************************************************
**函数原型:	void Three_measure_para_init(void)
**函数作用:	校表参数验证
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_measure_para_init(void)
{
    // 读校表数据
    eeprom_stroage_process(Operation_Read, Config_Checkmeter, (uint8_t*)&EM_Write_Module.JB_Param_Data, sizeof(JB_REG_PARAM_DATA));
    memcpy(&JB_REG_PARAM_DATA, &EM_Write_Module.JB_Param_Data, sizeof(JB_REG_PARAM_DATA));

    // 验证校验和是否正确
    // 不正确清除校表参数
    if (JB_REG_PARAM_DATA.usChksum != Alog_CalcChksum((uint8_t * )&JB_REG_PARAM_DATA, offsetof(JB_Reg_Param_Data_T, usChksum)))
    {
        memset((uint8_t*)&JB_REG_PARAM_DATA, 0, sizeof(JB_Reg_Param_Data_T));
        JB_REG_PARAM_DATA.usChksum = Alog_CalcChksum((uint8_t*)&JB_REG_PARAM_DATA, offsetof(JB_Reg_Param_Data_T, usChksum));
        // 写参数到EEPROM
        eeprom_stroage_process(Operation_Write, Config_Checkmeter, (uint8_t*)&JB_REG_PARAM_DATA, sizeof(JB_REG_PARAM_DATA));
        log_print(LL_ALL, "JB Param Init");
    }
}

/**********************************************************************
**函数原型:	uint8_t Three_phase_measure_Irq_get(void)
**函数作用:	计量芯片中断获取
**入口参数:	无
**出口参数:	返回计量芯片中断状态
**备    注: 返回1代表异常
************************************************************************/
uint8_t Three_phase_measure_Irq_get(void)
{
    return GPIOA_ReadInputDataBit(GPIOA, GPIO_Pin_9);
}


/**********************************************************************
**函数原型:	uint8_t Three_phase_measure_para_set(void)
**函数作用:	校表流程 校正计量芯片校表寄存器
**入口参数:	无
**出口参数:	true:写入成功		false:写入失败
**备    注:
************************************************************************/
uint8_t Three_phase_measure_para_set(void)
{
    uint32_t tempdata;
    uint32_t checksum;
    uint8_t success_cnt = 0;
    // 获取校表数据
    memcpy(&JB_REG_PARAM_DATA, &EM_Write_Module.JB_Param_Data, sizeof(JB_REG_PARAM_DATA));
//	log_print(LL_ALL, "U A:%X", Common_EM_Data.JB_Param_Data.slWARTUA);
//	log_print(LL_ALL, "U B:%X", Common_EM_Data.JB_Param_Data.slWARTUB);
//	log_print(LL_ALL, "U C:%X", Common_EM_Data.JB_Param_Data.slWARTUC);


//	eeprom_stroage_process(Operation_Read, Config_Checkmeter, (uint8_t*)&JB_REG_PARAM_DATA, sizeof(JB_REG_PARAM_DATA));
    // 计算要配置的校表寄存器个数
    uint8_t jb_reg_cnt = sizeof(THREE_PHASE_MEASURE_JBREG_INIT) / sizeof(Three_phase_measure_jbreg_init_T);

    // 配置校表寄存器
    for (uint8_t reg_init = 0; reg_init < jb_reg_cnt; reg_init ++)
    {
        memcpy((uint8_t*)&tempdata, THREE_PHASE_MEASURE_JBREG_INIT[reg_init].jb_para_add, 4);
        success_cnt += MySoftSPI_WriteReg(tempdata, THREE_PHASE_MEASURE_JBREG_INIT[reg_init].addr, 4);
        checksum += tempdata;
    }

    // 校表寄存器都写入正确
    if (success_cnt == jb_reg_cnt)
    {
        // 清除总功
        memset((uint8_t*)&THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active, 0x00, sizeof(THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active));
        memset((uint8_t*)&THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive, 0x00, sizeof(THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive));
        // 计算校验和并把校表数据保存到EEPROM
        JB_REG_PARAM_DATA.usChksum = Alog_CalcChksum((uint8_t*)&JB_REG_PARAM_DATA, offsetof(JB_Reg_Param_Data_T, usChksum));
        eeprom_stroage_process(Operation_Write, Config_Checkmeter, (uint8_t*)&JB_REG_PARAM_DATA, sizeof(JB_REG_PARAM_DATA));
        return (true);
    }

    else
    {
        return (false);
    }

}

/**********************************************************************
**函数原型:	uint8_t Three_phase_measure_set(uint8_t ctrl)
**函数作用:	计量芯片初始化寄存器
**入口参数:	Three_phase_measure_init_T ctrl : 要初始化流程
**出口参数:	true:配置成功		false:配置失败
**备    注:
************************************************************************/
uint8_t Three_phase_measure_set(Three_phase_measure_init_T ctrl)
{
    bool result = false;// 读写寄存器返回结果
    uint32_t tempdata = 0; // 临时储存缓存
    uint32_t success_cnt = 0; // 写寄存器的成功次数
    uint32_t checksum; // 校验和
    uint8_t reg_init; // 配置寄存器的计数器

    // 写RAM寄存器（主要是清除RAM）
    if (ctrl == measure_Ram_Init)
    {
        // 写寄存器,如果失败再写一次
        result = (MySoftSPI_WriteReg(0x100000FF, RegMTPARA0, 4));

        if (result == false)
        {
            MySoftSPI_WriteReg(0x100000FF, RegMTPARA0, 4);
        }

        // 写完读一次寄存器是否写入成功
        if (MySoftSPI_ReadReg((uint8_t * )&tempdata, RegMTPARA0, 4))
        {
            // 读出的数据和写入的数据不一致返回错误
            if (tempdata != 0x100000FF)
                return (false);
        }
        // 写两次写不成功返回错误
        else
        {
            return (false);
        }

        // 清空计量芯片的RAM
        // 寄存器地址范围是0xC800~0xC837 和 0xC880~0xC8B7
        // 每一段是56个寄存器
        for (uint8_t i = 0; i < 56; i ++)
        {
            success_cnt += MySoftSPI_WriteReg(0, (0xC800 + i), 4);
            success_cnt += MySoftSPI_WriteReg(0, (0xC880 + i), 4);
        }

        // 清除成功返回ture,否则返回false
        if (success_cnt == 112)
            return(true);
        else
            return (false);
    }
    // 设置寄存器参数
    else if (ctrl == measure_Reg_Init)
    {
        checksum = 0;// 初始化校验和

        // 清空电能计量模块部分的RAM
        if (!MySoftSPI_WriteReg(0xAA000000, RegMTPARA0, 4))
        {
            return (false);
        }

        Delay_ms(20);
        // 计算要配置的寄存器个数
        // 配置常规寄存器的个数
        uint8_t reg_cnt = sizeof(THREE_PHASE_MEASURE_REG_INIT) / sizeof(Three_phase_measure_reg_init_T);
        // 配置校表寄存器的数据
        uint8_t jb_reg_cnt = sizeof(THREE_PHASE_MEASURE_JBREG_INIT) / sizeof(Three_phase_measure_jbreg_init_T);

        // 配置常规寄存器
        for (reg_init = 0; reg_init < reg_cnt; reg_init ++)
        {
            success_cnt += MySoftSPI_WriteReg(THREE_PHASE_MEASURE_REG_INIT[reg_init].data, THREE_PHASE_MEASURE_REG_INIT[reg_init].addr, 4);
            checksum += THREE_PHASE_MEASURE_REG_INIT[reg_init].data;
            uint32_t dataread;
        }

        // 配置校表寄存器
        for (reg_init = 0; reg_init < jb_reg_cnt; reg_init ++)
        {
            memcpy((uint8_t*)&tempdata, THREE_PHASE_MEASURE_JBREG_INIT[reg_init].jb_para_add, 4);
            success_cnt += MySoftSPI_WriteReg(tempdata, THREE_PHASE_MEASURE_JBREG_INIT[reg_init].addr, 4);
            checksum += tempdata;
        }

        // 配置能量脉冲计数器(初始化需要清零)
        success_cnt += MySoftSPI_WriteReg(0x0000, CF0CNTREG, 4);
        success_cnt += MySoftSPI_WriteReg(0x0000, CF1CNTREG, 4);


        // 每一个寄存器配置都写入成功
        if (success_cnt == reg_cnt + jb_reg_cnt + 2)
        {
            // 计算校验和并写入寄存器
            checksum = 0xFFFFFFFF - checksum;

            if (MySoftSPI_WriteReg(checksum, RegCKSUM, 4))
                return true;
            else
                return false;
        }
        else
        {
            return (false);
        }
    }
    // 检测芯片是否正常工作
    else if (ctrl == measure_Check)
    {
        // 设置寄存器完成后1秒,将计量芯片的中断寄存器清零
        if (MySoftSPI_WriteReg(0x00000000, 0xA002, 4))
        {
            // 计量芯片无中断输出,正常运行
            if (!Three_phase_measure_Irq_get())
            {
                return true;
            }
        }

        return false;
    }
    else
    {
        return false;
    }
}


/**********************************************************************
**函数原型:	uint8_t Three_pha_measure_init(void)
**函数作用:	计量芯片初始化流程
**入口参数:	无
**出口参数:	true:成功		false:失败
**备    注:
************************************************************************/
uint8_t Three_pha_measure_init(void)
{
    // 异常情况打印日志并重新开始流程
    switch(Three_phase_measure_init)
    {
        // 清除RAM
        case measure_Ram_Init:
        {
            // 清除RAM成功跳转下一步
            if (Three_phase_measure_set(measure_Ram_Init))
            {
                Delay_ms(200);
                Three_phase_measure_init = measure_Reg_Init;
                log_print(LL_ALL, "measure ram init success");
            }
            else
            {
                Three_phase_measure_init = measure_Ram_Init;
                log_print(LL_ALL, "measure ram init fail");
            }
        }
        break;

        // 配置计量芯片寄存器参数
        case measure_Reg_Init:
        {
            // 寄存器配置成功跳转下一步
            if (Three_phase_measure_set(measure_Reg_Init))
            {
                Delay_ms(1000);
                Three_phase_measure_init = measure_Check;
                log_print(LL_ALL, "measure reg init success");

            }
            else
            {
                Three_phase_measure_init = measure_Ram_Init;
                log_print(LL_ALL, "measure reg init fail");
            }
        }
        break;

        // 检测芯片是否正常工作
        case measure_Check:
        {
            // 正常工作
            if (Three_phase_measure_set(measure_Check))
            {
                // 为异常情况初始化计量芯片做准备
                Three_phase_measure_init = measure_Ram_Init;
                log_print(LL_ALL, "measure check init success");

                return true;
            }
            else
            {
                Three_phase_measure_init = measure_Ram_Init;
                log_print(LL_ALL, "Check error");
            }
        }
        break;
    }


    return false;
}

/**********************************************************************
**函数原型:	void Three_phase_em_init(void)
**函数作用:	三相电表计量初始化
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_em_init(void)
{
    // 220v才初始化计量芯片
    if (METER_RUNNING_STATUS == 0)
    {
        // SPI串口初始化
        MySoftSPI_Init();
        Delay_ms(5);

        // 校表参数验证
        Three_measure_para_init();

        // 计量芯片启动流程
        while (1)
        {
            WDT_Clear();

            if (Three_pha_measure_init() == true)
            {
                break;
            }
        }

        // 计量正常运行的标志位
        METER_EM_NORMAL_FLAG = 1;
        log_print(LL_ALL, "em init success");
    }
}


/**********************************************************************
**函数原型:	uint8_t Three_phase_measure_data_read(uint16_t add, uint8_t* pdata)
**函数作用:	获取计量芯片寄存器数据
**入口参数:	uint16_t add:寄存器地址
			uint8_t* pdata:读取数据存放的地址
**出口参数:	true:成功		false:失败
**备    注:
************************************************************************/
uint8_t Three_phase_measure_data_read(uint16_t add, uint8_t* pdata)
{
    uint8_t result, err;

    // 读三次寄存器,有一次成功退出循环,否则清空数据
    for (err = 0; err < 3; err ++)
    {
        result = MySoftSPI_ReadReg(pdata, add, 4);

        if (result == true)
        {
            break;
        }
    }

    if (err == 3)
    {
        memset(pdata, 0x00, 4);
    }

    return (result);
}

/**********************************************************************
**函数原型:	Three_phase_measure_process_T Three_phase_em_data_read(void)
**函数作用:	三相计量芯片数据获取
**入口参数:	无
**出口参数:	计量芯片运行状态
**备    注:
************************************************************************/
Three_phase_measure_process_T Three_phase_em_data_read(void)
{
    uint8_t forcnt;
    static uint8_t Regcnt = 0; // 寄存器读取索引
    int32_t tempdata;

    // 第一步读取数据
    // 检测到计量芯片有中断,异常状态
    if (Three_phase_measure_Irq_get())
    {
        gui_op_Event |= FLAG_OP_EM_INIT;
        log_print(LL_ALL, "measure Irq get Error");
        THREE_PHASE_MEASURE_PROCESS = measure_err;
        return measure_err;
    }

    // 每次读取2个寄存器数据
    for (forcnt = 0; forcnt < 2; forcnt ++)
    {
        // 读计量芯片寄存器数据
        if (Three_phase_measure_data_read(Three_phase_data.Three_phase_measure_read_reg[Regcnt].addr, (uint8_t * )&tempdata))
        {
            // 根据读的寄存器类型做处理
            switch (Three_phase_data.Three_phase_measure_read_reg[Regcnt].addr)
            {
                // 频率
                case DATAFREQA:
                case DATAFREQB:
                case DATAFREQC:
                {
                    tempdata = 327680000 / tempdata;
                }
                break;

                // 相位电压、电流处理
                case DATAPHSB:
                case DATAPHSC:
                case DATAPHSIA:
                case DATAPHSIB:
                case DATAPHSIC:
                {
                    tempdata = 3600 * (tempdata + 1) / 2048;    // (放大十倍保留小数)
                }
                break;
				
				// 三相电压
				case RMSWUA:
				case RMSWUB:
				case RMSWUC:
				{
                    tempdata /= Three_phase_data.Three_phase_measure_read_reg[Regcnt].cali;
					tempdata *= MainData.em_special.CT_multiple.PT;
				}
				break;
	
				// 三相电流
				case RMSWIA:
				case RMSWIB:
				case RMSWIC:
				case RMSWIN:
				{
                    tempdata /= Three_phase_data.Three_phase_measure_read_reg[Regcnt].cali;
					tempdata *= MainData.em_special.CT_multiple.CT;
				}
				break;
				
				// 三相电流
				// 有功
				case DATAWPA:
				case DATAWPB:
				case DATAWPC:
				case DATAWPABC:
				// 无功
				case DATAWQA:
				case DATAWQB:
				case DATAWQC:
				case DATAWQABC:
				// 视在
				case DATAMAPPA:
				case DATAMAPPB:
				case DATAMAPPC:
				case DATAMASSUM:
				{
                    tempdata /= Three_phase_data.Three_phase_measure_read_reg[Regcnt].cali;
					tempdata = tempdata * MainData.em_special.CT_multiple.CT * MainData.em_special.CT_multiple.PT;
				}
				break;
                // 默认处理 转换比例系数
                default:
                {
                    tempdata /= Three_phase_data.Three_phase_measure_read_reg[Regcnt].cali;
                }
                break;
            }

            // 将处理后的数据复制到 电表计量数据中
            memcpy(Three_phase_data.Three_phase_measure_read_reg[Regcnt].em_data_add, (uint8_t*)&tempdata, Three_phase_data.Three_phase_measure_read_reg[Regcnt].len);
        }
        // 读三次读不到,重新初始化计量芯片
        else
        {
            Regcnt = 0;
            gui_op_Event |= FLAG_OP_EM_INIT;
            THREE_PHASE_MEASURE_PROCESS = measure_err;
            return measure_err;
        }

        Regcnt ++;

        // 寄存器都读完了
        if (Regcnt >= sizeof(Three_phase_data.Three_phase_measure_read_reg) / sizeof(Three_phase_measure_read_reg_T))
        {
            break;
        }
    }

    // 第二步
    // 检查数据合法性
    if (Regcnt >= sizeof(Three_phase_data.Three_phase_measure_read_reg) / sizeof(Three_phase_measure_read_reg_T))
    {
        // 重置索引
        Regcnt = 0;

        // 对每一相进行数据检验 不合法清零
        // 电流小于17ma 不显示
        // 功率小于2w 不显示
        for (forcnt = 0; forcnt < E_PHS_ALL - 1; forcnt ++)
        {
            // 有功功率
            if (abs(THREE_PHASE_MEASURE_DATA.P_X[forcnt]) < MEASURE_PWR_BOTTOM_LIMIT)
            {
                THREE_PHASE_MEASURE_DATA.P_X[forcnt] = 0;
            }

            // 无功功率
            if (abs(THREE_PHASE_MEASURE_DATA.Q_X[forcnt]) < MEASURE_PWR_BOTTOM_LIMIT)
            {
                THREE_PHASE_MEASURE_DATA.Q_X[forcnt] = 0;
            }

            // 视在功率
            if (abs(THREE_PHASE_MEASURE_DATA.S_X[forcnt]) < MEASURE_PWR_BOTTOM_LIMIT)
            {
                THREE_PHASE_MEASURE_DATA.S_X[forcnt] = 0;
            }

            // 电流
            if (THREE_PHASE_MEASURE_DATA.I_X[forcnt] < MEASURE_I_BOTTOM_LIMIT)
            {
                THREE_PHASE_MEASURE_DATA.I_X[forcnt] = 0;

            }

            // 计算各相功率因数
            // 视在功率为0时, 功率因数为1
            if (abs(THREE_PHASE_MEASURE_DATA.S_X[forcnt]) == 0)
            {
                // 放大1000倍保留小数
                THREE_PHASE_MEASURE_DATA.PF_X[forcnt] = 1000;
                THREE_PHASE_MEASURE_DATA.PF_REACT_X[forcnt] = 1000;
            }
            else
            {
                // 放大1000倍保留小数
                THREE_PHASE_MEASURE_DATA.PF_X[forcnt] = (int16_t)((float)THREE_PHASE_MEASURE_DATA.P_X[forcnt] / THREE_PHASE_MEASURE_DATA.S_X[forcnt] * 1000);
                THREE_PHASE_MEASURE_DATA.PF_REACT_X[forcnt] = (int16_t)((float)THREE_PHASE_MEASURE_DATA.Q_X[forcnt] / THREE_PHASE_MEASURE_DATA.S_X[forcnt] * 1000);
            }
        }

        // 对合元进行数据检验 不合法清零
        // 有功功率
        if ((THREE_PHASE_MEASURE_DATA.P_X[E_PHS_A] == 0) &&
                (THREE_PHASE_MEASURE_DATA.P_X[E_PHS_B] == 0) &&
                (THREE_PHASE_MEASURE_DATA.P_X[E_PHS_C] == 0))
        {
            THREE_PHASE_MEASURE_DATA.P_X[E_PHS_ALL] = 0;
        }

        // 无功功率
        if ((THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_A] == 0) &&
                (THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_B] == 0) &&
                (THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_C] == 0))
        {
            THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_ALL] = 0;
        }

        // 象限确定
        if (THREE_PHASE_MEASURE_DATA.P_X[E_PHS_ALL] < 0)
        {
            // 有功功率为负时,根据无功功率确定象限II还是III
            THREE_PHASE_MEASURE_DATA.Quadrant = THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_ALL] < 0 ? E_Q_III : E_Q_II;
        }
        else
        {
            // 有功功率为正时,根据无功功率确定象限I还是IV
            THREE_PHASE_MEASURE_DATA.Quadrant = THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_ALL] < 0 ? E_Q_IV : E_Q_I;
        }

        // 视在功率
        if ((THREE_PHASE_MEASURE_DATA.P_X[E_PHS_ALL] == 0 ) &&
                (THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_ALL] == 0))
        {
            THREE_PHASE_MEASURE_DATA.S_X[E_PHS_ALL] = 0;
        }

        // 功率因数
        if (THREE_PHASE_MEASURE_DATA.S_X[E_PHS_ALL] == 0)
        {
            // 放大1000倍保留小数
            THREE_PHASE_MEASURE_DATA.PF_X[E_PHS_ALL] = 1000;
            THREE_PHASE_MEASURE_DATA.PF_REACT_X[E_PHS_ALL] = 1000;
        }
        else
        {
            THREE_PHASE_MEASURE_DATA.PF_X[E_PHS_ALL] = (int16_t)((float)THREE_PHASE_MEASURE_DATA.P_X[E_PHS_ALL] / THREE_PHASE_MEASURE_DATA.S_X[E_PHS_ALL] * 1000);
            THREE_PHASE_MEASURE_DATA.PF_REACT_X[E_PHS_ALL] = (int16_t)((float)THREE_PHASE_MEASURE_DATA.Q_X[E_PHS_ALL] / THREE_PHASE_MEASURE_DATA.S_X[E_PHS_ALL] * 1000);
        }

        // 频率
        THREE_PHASE_MEASURE_DATA.freq[E_PHS_ALL] = (uint32_t)Compare_Max(THREE_PHASE_MEASURE_DATA.freq[E_PHS_A], THREE_PHASE_MEASURE_DATA.freq[E_PHS_B], THREE_PHASE_MEASURE_DATA.freq[E_PHS_C]);

        THREE_PHASE_MEASURE_PROCESS = measure_completed;
        return measure_completed;
    }

    THREE_PHASE_MEASURE_PROCESS = measure_reading;
    return measure_reading;
}



/************************************************** 脉冲处理与电能结算 **************************************************/
Three_phase_pulse_T Three_phase_pulse;
/**********************************************************************
**函数原型:	void Three_phase_pulse_process(void)
**函数作用:	脉冲处理
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_pulse_process(void)
{
    // 2个脉冲数, 出1个脉冲灯
    // 4个脉冲灯计10wh的电能也就是0.01kwh
    // 有功
    if (Three_phase_pulse.act_pulse - Three_phase_pulse.act_last_pulse >= measure_cf_gate)
    {
        // 要结算的脉冲数
        Three_phase_pulse.act_pulse_accumulate =  Three_phase_pulse.act_pulse - Three_phase_pulse.act_last_pulse;
        // 累加之前未结算的脉冲数
        Three_phase_pulse.act_pulse_accumulate += Three_phase_pulse.act_pulse_unaccumulate;
        Three_phase_pulse.act_pulse_unaccumulate = 0;
        // 记录读出的脉冲数
        Three_phase_pulse.act_last_pulse = Three_phase_pulse.act_pulse;
        // 要增加的电能
        Three_phase_pulse.act_pulse_uint = Three_phase_pulse.act_pulse_accumulate / measure_cf_gate;

        // 有要结算的电能
        if (Three_phase_pulse.act_pulse_uint)
        {
            Three_phase_pulse.act_pulse_uint --;
            // 未结算的脉冲数
            Three_phase_pulse.act_pulse_unaccumulate = Three_phase_pulse.act_pulse_accumulate % measure_cf_gate;

            // 正向
            if (((float)THREE_PHASE_MEASURE_DATA.PF_X[E_PHS_ALL] / 1000) > 0.05)
            {
                // 有功正向分费率的电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active.Energy_ALL_Tariff[current_rate].Imp += PULSE_UNIT;
                // 有功正向总电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active.Energy_ALL.Imp += PULSE_UNIT;
            }
            // 反向
            else
            {
                // 有功反向分费率的电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active.Energy_ALL_Tariff[current_rate].Exp += PULSE_UNIT;
                // 有功反向总电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active.Energy_ALL.Exp += PULSE_UNIT;
            }

            // 有功总功电能结算
            THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active.Energy_total += PULSE_UNIT;
            THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active.Energy_total_tariff[current_rate] += PULSE_UNIT;

            // 余量数据更新
			// 场内不扣费
			if (MainData.em_special.changnei == 0)
			{
				Meter_STS_Info.credit.current_credit -= CREIDT_UNIT;
			}
        }
    }

    // 无功
    if (Three_phase_pulse.react_pulse - Three_phase_pulse.react_last_pulse >= measure_cf_gate)
    {
        // 要结算的脉冲数
        Three_phase_pulse.react_pulse_accumulate =  Three_phase_pulse.react_pulse - Three_phase_pulse.react_last_pulse;
        // 累加之前未结算的脉冲数
        Three_phase_pulse.react_pulse_accumulate += Three_phase_pulse.react_pulse_unaccumulate;
        Three_phase_pulse.react_pulse_unaccumulate = 0;
        // 记录读出的脉冲数
        Three_phase_pulse.react_last_pulse = Three_phase_pulse.react_pulse;
        // 要增加的电能
        Three_phase_pulse.react_pulse_uint = Three_phase_pulse.react_pulse_accumulate / measure_cf_gate;

        // 有要结算的电能
        if (Three_phase_pulse.react_pulse_uint)
        {
            Three_phase_pulse.react_pulse_uint --;
            // 没结算的脉冲数
            Three_phase_pulse.react_pulse_unaccumulate = Three_phase_pulse.react_pulse_accumulate % measure_cf_gate;

            // 正向
            if (((float)THREE_PHASE_MEASURE_DATA.PF_REACT_X[E_PHS_ALL] / 1000) > 0.05)
            {
                // 无功分费率分象限电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive.TariffEnergy[current_rate].Energy[THREE_PHASE_MEASURE_DATA.Quadrant].Imp += PULSE_UNIT;
                // 无功分象限电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive.Energy_ALL[THREE_PHASE_MEASURE_DATA.Quadrant].Imp += PULSE_UNIT;
                // 分费率 正向无功电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive.Energy_total[current_rate].Imp += PULSE_UNIT;
                // 正向无功电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive.Energy_total_all.Imp += PULSE_UNIT;
            }
            // 反向
            else
            {
                // 无功分费率分象限电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive.TariffEnergy[current_rate].Energy[THREE_PHASE_MEASURE_DATA.Quadrant].Exp += PULSE_UNIT;
                // 无功分象限电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive.Energy_ALL[THREE_PHASE_MEASURE_DATA.Quadrant].Exp += PULSE_UNIT;
                // 分费率 反向无功电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive.Energy_total[current_rate].Exp += PULSE_UNIT;
                // 反向无功电能结算
                THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive.Energy_total_all.Exp += PULSE_UNIT;
            }
        }
    }
}

/**********************************************************************
**函数原型:	void Three_phase_energy_accumulate(void)
**函数作用:	电能结算
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_energy_accumulate(void)
{
    // 计量芯片初始化完再去读脉冲计数器
    if (METER_EM_NORMAL_FLAG == 1)
    {
        // 读取有功脉冲数
        if (MySoftSPI_ReadReg((uint8_t * )&Three_phase_pulse.act_pulse, 0xD008, 4) == false)
        {
            log_print(LL_ALL, "cf0 read fail");
        }

        // 读取无功脉冲数
        if (MySoftSPI_ReadReg((uint8_t * )&Three_phase_pulse.react_pulse, 0xD009, 4) == false)
        {
            log_print(LL_ALL, "cf1 read fail");
        }

//		log_print(LL_ALL, "cf0:%d", Three_phase_pulse.act_pulse);
//		log_print(LL_ALL, "cf1:%d", Three_phase_pulse.react_pulse);

        // 脉冲电能结算
        Three_phase_pulse_process();
    }
}
/**********************************************************************
**函数原型:	void Three_phase_energy_clear(void)
**函数作用:	电能数据清空
**入口参数:	无
**出口参数:	无
**备    注: 主要用于校表流程的表清空
************************************************************************/
void Three_phase_energy_reset(void)
{
    memset((uint8_t*)&Three_phase_data.Three_phase_energy, 0, sizeof(Three_phase_data.Three_phase_energy));
    Common_EM_Read();
	// 有功
    eeprom_stroage_process(Operation_Write, User_Act_Energy, (uint8_t*)&EM_Read_Module.Energy_Active, sizeof(EM_Read_Module.Energy_Active));
    // 无功
    eeprom_stroage_process(Operation_Write, User_React_Energy, (uint8_t*)&EM_Read_Module.Energy_Reactive, sizeof(EM_Read_Module.Energy_Reactive));
}


/**********电路检测相关函数************/
uint8_t miss_volt_a_flag = 0;
uint8_t miss_volt_a_cnt = 0;

uint8_t miss_volt_b_flag = 0;
uint8_t miss_volt_b_cnt = 0;

uint8_t miss_volt_c_flag = 0;
uint8_t miss_volt_c_cnt = 0;

/**********************************************************************
**函数原型:	void Three_phase_miss_volt(void)
**函数作用:	缺相电路检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_miss_volt(void)
{
    uint32_t V_ulVoltagelimit;  // 电压阈值，电流阈值
    V_ulVoltagelimit = C_Voltage * 5 / 100;		// 220v的5%

    // 判断每一相是否缺相
    // A相  符合缺相条件
    if (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_A] < V_ulVoltagelimit)// &&
    {
        // 累计判断 大于等于3次则判断为缺相
        miss_volt_a_cnt ++;

        if (miss_volt_a_cnt >= 3)
        {
            // 重置累计次数
            miss_volt_a_cnt = 0;
            // 缺相成立标志位
            miss_volt_a_flag = 1;
            // 置标志位,并告诉其他模块状态有变化
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Miss_U_A, THREE_PHASE_ALARM_READ_FLAG.Miss_U_A);
        }
    }
    else
    {
        // 不符合条件就重置计数器
        miss_volt_a_cnt = 0;

        // 缺相成立过,并且现在不符合缺相条件代表缺相结束
        if (miss_volt_a_flag == 1)
        {
            miss_volt_a_flag = 0;
            // 清除标志位 并告诉其他模块状态有变化
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Miss_U_A, THREE_PHASE_ALARM_READ_FLAG.Miss_U_A);
        }
    }

    // B相  符合缺相条件
    if (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_B] < V_ulVoltagelimit)// &&
    {
        // 累计判断 大于等于3次则判断为缺相
        miss_volt_b_cnt ++;

        if (miss_volt_b_cnt >= 3)
        {
            // 重置累计次数
            miss_volt_b_cnt = 0;
            // 缺相成立标志位
            miss_volt_b_flag = 1;
            // 置标志位,并告诉其他模块状态有变化
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Miss_U_B, THREE_PHASE_ALARM_READ_FLAG.Miss_U_B);
        }
    }
    else
    {
        // 不符合条件就重置计数器
        miss_volt_b_cnt = 0;

        // 缺相成立过,并且现在不符合缺相条件代表缺相结束
        if (miss_volt_b_flag == 1)
        {
            miss_volt_b_flag = 0;
            // 清除标志位 并告诉其他模块状态有变化
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Miss_U_B, THREE_PHASE_ALARM_READ_FLAG.Miss_U_B);
        }
    }

    // C相  符合缺相条件
    if (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_C] < V_ulVoltagelimit)// &&
    {
        // 累计判断 大于等于3次则判断为缺相
        miss_volt_c_cnt ++;

        if (miss_volt_c_cnt >= 3)
        {
            // 重置累计次数
            miss_volt_c_cnt = 0;
            // 缺相成立标志位
            miss_volt_c_flag = 1;
            // 置标志位,并告诉其他模块状态有变化
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Miss_U_C, THREE_PHASE_ALARM_READ_FLAG.Miss_U_C);
        }
    }
    else
    {
        // 不符合条件就重置计数器
        miss_volt_c_cnt = 0;

        // 缺相成立过,并且现在不符合缺相条件代表缺相结束
        if (miss_volt_c_flag == 1)
        {
            miss_volt_c_flag = 0;
            // 清除标志位 并告诉其他模块状态有变化
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Miss_U_C, THREE_PHASE_ALARM_READ_FLAG.Miss_U_C);
        }
    }
}

uint8_t VoltHighCnt = 0;
uint8_t VoltHighFlag = 0;
uint8_t VoltLowCnt = 0;
uint8_t VoltLowFlag = 0;
/**********************************************************************
**函数原型:	void Three_phase_volt_Check(void)
**函数作用:	高低压电路检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_volt_Check(void)
{
    uint32_t V_HighVoltagelimit, V_LowVoltagelimit;
//	V_HighVoltagelimit = C_Voltage * 120 / 100;
//	V_LowVoltagelimit = C_Voltage * 78 / 100;
    V_HighVoltagelimit = Meter_STS_Info.Tamper_Config.Tamper_Config_OverVolt * 100;
    V_LowVoltagelimit = Meter_STS_Info.Tamper_Config.Tamper_Config_LowVolt * 100;

    // 高电压检测
    if ((THREE_PHASE_MEASURE_DATA.U_X[E_PHS_A] >= V_HighVoltagelimit) ||
            (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_B] >= V_HighVoltagelimit) ||
            (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_C] >= V_HighVoltagelimit))
    {
        // 累计判断 大于等于3次则判断为高电压
        VoltHighCnt ++;

        if (VoltHighCnt >= 3)
        {
            VoltHighCnt = 0;
            VoltHighFlag = 1;
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.High_V, THREE_PHASE_ALARM_READ_FLAG.High_V);
        }
        else
        {
            // 不符合条件就重置计数器
            VoltHighCnt = 0;

            // 高电压成立过,并且现在不符合条件代表结束
            if (VoltHighFlag == 1)
            {
                VoltHighFlag = 0;
                // 清除标志位 并告诉其他模块状态有变化
                Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.High_V, THREE_PHASE_ALARM_READ_FLAG.High_V);
            }
        }
    }

    // 低电压检测
    if ((THREE_PHASE_MEASURE_DATA.U_X[E_PHS_A] <= V_LowVoltagelimit) ||
            (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_B] <= V_LowVoltagelimit) ||
            (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_C] <= V_LowVoltagelimit))
    {
        // 累计判断 大于等于3次则判断为低电压
        VoltLowCnt ++;

        if (VoltLowCnt >= 3)
        {
            VoltLowCnt = 0;
            VoltLowFlag = 1;
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.High_V, THREE_PHASE_ALARM_READ_FLAG.High_V);
        }
        else
        {
            // 不符合条件就重置计数器
            VoltLowCnt = 0;

            // 低电压成立过,并且现在不符合条件代表结束
            if (VoltLowFlag == 1)
            {
                VoltLowFlag = 0;
                // 清除标志位 并告诉其他模块状态有变化
                Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Low_V, THREE_PHASE_ALARM_READ_FLAG.Low_V);
            }
        }
    }
}

//
/**********************************************************************
**函数原型:	uint32_t UnbalanceCalculate(uint8_t type)
**函数作用:	不平衡计算极差值
**入口参数:	type:检测计算的类型	0:电流		1:电压
**出口参数:	不平衡极差值
**备    注:
************************************************************************/
uint32_t UnbalanceCalculate(uint8_t type)
{
    int32_t V_ucData[3], V_ucBuffer[3], V_Rate = 1;
    uint8_t i, j;

    // 电压
    if (type == 1)
    {
        V_ucData[0] = THREE_PHASE_MEASURE_DATA.U_X[E_PHS_A];
        V_ucData[1] = THREE_PHASE_MEASURE_DATA.U_X[E_PHS_B];
        V_ucData[2] = THREE_PHASE_MEASURE_DATA.U_X[E_PHS_C];

    }
    // 电流
    else if (type == 0)
    {
        V_ucData[0] = THREE_PHASE_MEASURE_DATA.I_X[E_PHS_A];
        V_ucData[1] = THREE_PHASE_MEASURE_DATA.I_X[E_PHS_B];
        V_ucData[2] = THREE_PHASE_MEASURE_DATA.I_X[E_PHS_C];
    }
    else
    {
        return 0;
    }

    // 排序 从小到大排序
    for(i = 0; i < 2; i ++)
    {
        for(j = i; j < 2; j ++)
        {
            if(V_ucData[1 + j] < V_ucData[i])
            {
                V_ucBuffer[0] = V_ucData[i];
                V_ucData[i] = V_ucData[1 + j];
                V_ucData[1 + j] = V_ucBuffer[0];
            }
        }
    }

    // V_ucData[0]是最小值，V_ucData[2]是最大值
    V_Rate = (V_ucData[2] - V_ucData[0]) * 10000 / V_ucData[2];

    return V_Rate;
}

uint8_t Voltunbalancecnt = 0;
uint8_t VoltunbalanceFlag = 0;
uint8_t Currentunbalancecnt = 0;
uint8_t CurrentunbalanceFlag = 0;
/**********************************************************************
**函数原型:	void Three_phase_unbalance_Check(void)
**函数作用:	不平衡检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_unbalance_Check(void)
{
    uint32_t Voltlimit = 3000;
    uint32_t Currentlimit = 9000;

    // 电压不平衡检测
    if (UnbalanceCalculate(1) > Voltlimit)
    {
        // 累计判断 大于等于3次则判断为电压不平衡
        Voltunbalancecnt ++;

        if (Voltunbalancecnt >= 3)
        {
            Voltunbalancecnt = 0;
            VoltunbalanceFlag = 1;
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.VoltunBalance, THREE_PHASE_ALARM_READ_FLAG.VoltunBalance);
        }
    }
    else
    {
        Voltunbalancecnt = 0;

        if (VoltunbalanceFlag == 1)
        {
            VoltunbalanceFlag = 0;
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.VoltunBalance, THREE_PHASE_ALARM_READ_FLAG.VoltunBalance);
        }
    }

    // 电流不平衡检测
    if (UnbalanceCalculate(0) > Currentlimit)
    {
        // 累计判断 大于等于3次则判断为电流不平衡
        Currentunbalancecnt ++;

        if (Currentunbalancecnt >= 3)
        {
            Currentunbalancecnt = 0;
            CurrentunbalanceFlag = 1;
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.CurrentunBalance, THREE_PHASE_ALARM_READ_FLAG.CurrentunBalance);
        }
    }
    else
    {
        Currentunbalancecnt = 0;

        if (CurrentunbalanceFlag == 1)
        {
            CurrentunbalanceFlag = 0;
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.CurrentunBalance, THREE_PHASE_ALARM_READ_FLAG.CurrentunBalance);
        }
    }
}


uint8_t ReveCnt[3] = {0, 0, 0};		// 电路反向计数
uint8_t ReveFlag[3] = {0, 0, 0};	// 电路反向标志
/**********************************************************************
**函数原型:	void Three_phase_Reverse_Check(void)
**函数作用:	反向电流检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_Reverse_Check(void)
{
    uint32_t Currentlimit = C_Current * 5 / 1000;	// 判断阈值
    uint32_t ulCurrent[3] = {0, 0, 0};	// 三相电流值

    // 循环遍历每一相
    for (uint8_t phsX = E_PHS_A; phsX < E_PHS_N; phsX ++)
    {
        // 判断功率是否为负,电流是否超过阈值
        ulCurrent[phsX] = THREE_PHASE_MEASURE_DATA.I_X[phsX];

        if ((THREE_PHASE_MEASURE_DATA.P_X[phsX] < 0) &&
                (ulCurrent[phsX] > Currentlimit))
        {
            // 累计判断 大于等于3次则判断为电流反向
            ReveCnt[phsX] ++;

            if (ReveCnt[phsX] >= 3)
            {
                switch (phsX)
                {
                    case E_PHS_A:
                    {
                        ReveFlag[E_PHS_A] = 1;
                        Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Reverse_I_A, THREE_PHASE_ALARM_READ_FLAG.Reverse_I_A);
                    }
                    break;

                    case E_PHS_B:
                    {
                        ReveFlag[E_PHS_B] = 1;
                        Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Reverse_I_B, THREE_PHASE_ALARM_READ_FLAG.Reverse_I_B);
                    }
                    break;

                    case E_PHS_C:
                    {
                        ReveFlag[E_PHS_C] = 1;
                        Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Reverse_I_C, THREE_PHASE_ALARM_READ_FLAG.Reverse_I_C);
                    }
                    break;

                }
            }
        }
        else
        {
            // 不符合条件就重置计数器
            ReveCnt[phsX] = 0;

            switch (phsX)
            {
                case E_PHS_A:
                {
                    if (ReveFlag[E_PHS_A] == 1)
                    {
                        ReveFlag[E_PHS_A] = 0;
                        Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Reverse_I_A, THREE_PHASE_ALARM_READ_FLAG.Reverse_I_A);
                    }
                }
                break;

                case E_PHS_B:
                {
                    if (ReveFlag[E_PHS_B] == 1)
                    {
                        ReveFlag[E_PHS_B] = 0;
                        Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Reverse_I_B, THREE_PHASE_ALARM_READ_FLAG.Reverse_I_B);
                    }
                }
                break;

                case E_PHS_C:
                {
                    if (ReveFlag[E_PHS_C] == 1)
                    {
                        ReveFlag[E_PHS_C] = 0;
                        Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Reverse_I_C, THREE_PHASE_ALARM_READ_FLAG.Reverse_I_C);
                    }
                }
                break;
            }
        }
    }
}

/**********************************************************************
**函数原型:	void Three_phase_bypass_detection(void)
**函数作用:	旁路检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
uint8_t bypassA_cnt = 0;
uint8_t bypassB_cnt = 0;
uint8_t bypassC_cnt = 0;
uint8_t bypass_Cnt = 0;
uint8_t bypass_Flag = 0;
void Three_phase_bypass_detection(void)
{
    // 额定电压的5%
    uint32_t Voltagelimit = C_Voltage * 5 / 100;
    // 额定电流的0.4%
    uint32_t Currentlimit = C_Current * 4 / 1000;

    float Inlimit = (float)THREE_PHASE_MEASURE_DATA.I_X[E_PHS_N] / 1000;

    // 缺相又缺电流并且零线电流大于1A就判断为旁路
    if (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_A] < Voltagelimit &&
            THREE_PHASE_MEASURE_DATA.I_X[E_PHS_A] < Currentlimit &&
            Inlimit >= 1.0)
    {
        bypassA_cnt ++;
    }
    else if (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_B] < Voltagelimit &&
             THREE_PHASE_MEASURE_DATA.I_X[E_PHS_B] < Currentlimit &&
             Inlimit >= 1.0)
    {
        bypassB_cnt ++;
    }
    else if (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_C] < Voltagelimit &&
             THREE_PHASE_MEASURE_DATA.I_X[E_PHS_C] < Currentlimit &&
             Inlimit >= 1.0)
    {
        bypassC_cnt ++;
    }
    else
    {
        bypassA_cnt = 0;
        bypassB_cnt = 0;
        bypassC_cnt = 0;

        // 代表旁路结束
        if (bypass_Flag == 1)
        {
            bypass_Flag = 0;
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Currentbypass, THREE_PHASE_ALARM_READ_FLAG.Currentbypass);
        }
    }


    // 累计判断 大于等于3次则判断为旁路
    if ((bypassA_cnt >= 3) ||
            (bypassB_cnt >= 3) ||
            (bypassC_cnt >= 3))
    {
        bypass_Flag = 1;
        Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Currentbypass, THREE_PHASE_ALARM_READ_FLAG.Currentbypass);
    }
}


uint8_t outage_Cnt = 0;
uint8_t outage_Flag = 0;
/**********************************************************************
**函数原型:	void Three_phase_outage_Check(void)
**函数作用:	断电检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_outage_Check(void)
{
    uint32_t Voltlimit, Currentlimit;
    Voltlimit = C_Voltage * 60 / 100;
    Currentlimit = C_Current * 5 / 1000;

    if ((THREE_PHASE_MEASURE_DATA.U_X[E_PHS_A] < Voltlimit) &&
            (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_B] < Voltlimit) &&
            (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_C] < Voltlimit) &&
            (THREE_PHASE_MEASURE_DATA.I_X[E_PHS_A] < Currentlimit))
    {
        outage_Cnt ++;

        if (outage_Cnt >= 3)
        {
            outage_Cnt = 0;
            outage_Flag = 1;
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Outage, THREE_PHASE_ALARM_READ_FLAG.Outage);
        }
    }
    else
    {
        outage_Cnt = 0;

        if (outage_Flag == 1)
        {
            outage_Flag = 0;
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Outage, THREE_PHASE_ALARM_READ_FLAG.Outage);
        }
    }
}

uint8_t LowPF_Cnt = 0;
uint8_t LowPF_Flag = 0;
/**********************************************************************
**函数原型:	void Three_phase_LowPF_Check(void)
**函数作用:	低功率因数检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_LowPF_Check(void)
{
    uint32_t PFlimit;
    PFlimit = 300;

    if (THREE_PHASE_MEASURE_DATA.PF_X[E_PHS_ALL] < PFlimit)
    {
        LowPF_Cnt ++;

        if (LowPF_Cnt >= 3)
        {
            LowPF_Flag = 1;
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.LowPF, THREE_PHASE_ALARM_READ_FLAG.LowPF);
        }
    }
    else
    {
        LowPF_Cnt = 0;

        if (LowPF_Flag == 1)
        {
            LowPF_Flag = 0;
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.LowPF, THREE_PHASE_ALARM_READ_FLAG.LowPF);
        }
    }
}

uint8_t Overload_Cnt = 0;
uint8_t Overload_Flag = 0;
/**********************************************************************
**函数原型:	void Three_phase_Overload_Check(void)
**函数作用: 过载检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_Overload_Check(void)
{
    // 220v 60a
//	uint32_t Overloadlimit = (220 * 60 * 100);

    uint32_t Overloadlimit = Meter_STS_Info.Tamper_Config.Tamper_Config_OverPower * 100;

    if ((THREE_PHASE_MEASURE_DATA.P_X[E_PHS_A] > Overloadlimit) ||
            (THREE_PHASE_MEASURE_DATA.P_X[E_PHS_B] > Overloadlimit) ||
            (THREE_PHASE_MEASURE_DATA.P_X[E_PHS_C] > Overloadlimit))
    {
        Overload_Cnt ++;

        if (Overload_Cnt >= 3)
        {
            Overload_Cnt = 0;
            Overload_Flag = 1;
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Overload, THREE_PHASE_ALARM_READ_FLAG.Overload);
        }
    }
    else
    {
        Overload_Cnt = 0;

        if (Overload_Flag == 1)
        {
            Overload_Flag = 0;
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Overload, THREE_PHASE_ALARM_READ_FLAG.Overload);
        }
    }
}


uint8_t Neutral_Cnt = 0;
uint8_t Neutral_Flag = 0;
/**********************************************************************
**函数原型:	void Three_phase_Neutral_Check(void)
**函数作用:	掉零线检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_Neutral_Check(void)
{
    uint32_t Voltlimit = 300 * 100;

    if ((THREE_PHASE_MEASURE_DATA.U_X[E_PHS_A] > Voltlimit) &&
            (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_B] > Voltlimit) &&
            (THREE_PHASE_MEASURE_DATA.U_X[E_PHS_C] > Voltlimit))
    {
        Neutral_Cnt ++;

        if (Neutral_Cnt >= 3)
        {
            Neutral_Cnt = 0;
            Neutral_Flag = 1;
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.NeutralErr, THREE_PHASE_ALARM_READ_FLAG.NeutralErr);
        }
    }
    else
    {
        Neutral_Cnt = 0;

        if (Neutral_Flag == 1)
        {
            Neutral_Flag = 0;
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.NeutralErr, THREE_PHASE_ALARM_READ_FLAG.NeutralErr);
        }
    }
}

uint8_t miss_current_a_flag = 0;
uint8_t miss_current_a_cnt = 0;

uint8_t miss_current_b_flag = 0;
uint8_t miss_current_b_cnt = 0;

uint8_t miss_current_c_flag = 0;
uint8_t miss_current_c_cnt = 0;
/**********************************************************************
**函数原型:	void Three_phase_current_check(void)
**函数作用:	缺电流检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
void Three_phase_current_check(void)
{
    // 低于额定电流的0.4%
    uint32_t Currentlimit = C_Current * 4 / 1000;

    // 判断每一相是否缺相
    // A相  符合缺缺电流条件
    if (THREE_PHASE_MEASURE_DATA.I_X[E_PHS_A] < Currentlimit)
    {
        // 累计判断 大于等于3次则判断为缺电流
        miss_current_a_cnt ++;

        if (miss_current_a_cnt >= 3)
        {
            // 重置累计次数
            miss_current_a_cnt = 0;
            // 缺相成立标志位
            miss_current_a_flag = 1;
            // 置标志位,并告诉其他模块状态有变化
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Miss_I_A, THREE_PHASE_ALARM_READ_FLAG.Miss_I_A);
        }
    }
    else
    {
        // 不符合条件就重置计数器
        miss_current_a_cnt = 0;

        // 缺相成立过,并且现在不符合缺相条件代表缺电流结束
        if (miss_current_a_flag == 1)
        {
            miss_current_a_flag = 0;
            // 清除标志位 并告诉其他模块状态有变化
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Miss_I_A, THREE_PHASE_ALARM_READ_FLAG.Miss_I_A);
        }
    }

    // B相  符合缺缺电流条件
    if (THREE_PHASE_MEASURE_DATA.I_X[E_PHS_B] < Currentlimit)
    {
        // 累计判断 大于等于3次则判断为缺电流
        miss_current_b_cnt ++;

        if (miss_current_b_cnt >= 3)
        {
            // 重置累计次数
            miss_current_b_cnt = 0;
            // 缺相成立标志位
            miss_current_b_flag = 1;
            // 置标志位,并告诉其他模块状态有变化
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Miss_I_B, THREE_PHASE_ALARM_READ_FLAG.Miss_I_B);
        }
    }
    else
    {
        // 不符合条件就重置计数器
        miss_current_b_cnt = 0;

        // 缺相成立过,并且现在不符合缺相条件代表缺电流结束
        if (miss_current_b_flag == 1)
        {
            miss_current_b_flag = 0;
            // 清除标志位 并告诉其他模块状态有变化
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Miss_I_B, THREE_PHASE_ALARM_READ_FLAG.Miss_I_B);
        }
    }

    // C相  符合缺缺电流条件
    if (THREE_PHASE_MEASURE_DATA.I_X[E_PHS_C] < Currentlimit)
    {
        // 累计判断 大于等于3次则判断为缺电流
        miss_current_c_cnt ++;

        if (miss_current_c_cnt >= 3)
        {
            // 重置累计次数
            miss_current_c_cnt = 0;
            // 缺相成立标志位
            miss_current_c_flag = 1;
            // 置标志位,并告诉其他模块状态有变化
            Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Miss_I_C, THREE_PHASE_ALARM_READ_FLAG.Miss_I_C);
        }
    }
    else
    {
        // 不符合条件就重置计数器
        miss_current_c_cnt = 0;

        // 缺相成立过,并且现在不符合缺相条件代表缺电流结束
        if (miss_current_c_flag == 1)
        {
            miss_current_c_flag = 0;
            // 清除标志位 并告诉其他模块状态有变化
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Miss_I_C, THREE_PHASE_ALARM_READ_FLAG.Miss_I_C);
        }
    }
}
/**********************************************************************
**函数原型:	void Three_phase_overcurrent_check(void)
**函数作用:	过电流检测
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
uint8_t overcurrent_cnt = 0;
uint8_t overcurrent_flag = 0;
void Three_phase_overcurrent_check(void)
{
	// 过流阈值
	uint32_t currentlimit = Meter_STS_Info.Tamper_Config.Tamper_Config_OverCurrent * 1000;
	// 三相的电流是否有过流
	if ((THREE_PHASE_MEASURE_DATA.I_X[E_PHS_A] >= currentlimit) ||
		(THREE_PHASE_MEASURE_DATA.I_X[E_PHS_B] >= currentlimit) ||
		(THREE_PHASE_MEASURE_DATA.I_X[E_PHS_C] >= currentlimit))
	{
		// 累计判断 大于等于3次则判断为过流
		overcurrent_cnt ++;
		
		if (overcurrent_cnt >= 3)
		{
			// 重置累计次数
			overcurrent_cnt = 0;
			// 过流成立标志位
			overcurrent_flag = 1;
			// 置标志位,并告诉其他模块状态有变化
			Alarm_Start(THREE_PHASE_ALARM_WRITE_FLAG.Overcurrent, THREE_PHASE_ALARM_READ_FLAG.Overcurrent)
		}
	}
	else
	{
        // 不符合条件就重置计数器
        overcurrent_cnt = 0;

        // 过流成立过,并且现在不符合过流条件代表过流结束
        if (overcurrent_flag == 1)
        {
            miss_current_a_flag = 0;
            // 清除标志位 并告诉其他模块状态有变化
            Alarm_End(THREE_PHASE_ALARM_WRITE_FLAG.Overcurrent, THREE_PHASE_ALARM_READ_FLAG.Overcurrent);
        }		
	}
}
/**********************************************************************
**函数原型:	
**函数作用:	检测对应的报警位是否有产生或者结束
**入口参数:	无
**出口参数:	无
**备    注: 
************************************************************************/
Three_phase_alarm_status_T Three_phase_check_alarm(Three_phase_alarm_T* alarm, Three_phase_alarm_type_T type)
{	
	// 输入合法性
	if (alarm == NULL || type >= ALARM_MAX_COUNT)
	{
		return ALARM_STATUS_ERR;
	}
	
	// 获取对应的报警位bit
	const uint32_t alarmMask = ALARM_MASK(type);
	
	// 对应的报警是否有变化
	if (alarm->alarm_write.WriteRegister_T.Writealarm & alarmMask)
	{
		alarm->alarm_write.WriteRegister_T.Writealarm &= ~alarmMask;
		Common_EM_Write(em_flag_data);
		// 对应的报警是产生还是结束
		if (alarm->alarm_read.ReadRegister_T.Readalarm & alarmMask)
			return ALARM_STATUS_START;
		else 
			return ALARM_STATUS_END;
	}
}
/**********************************************************************
**函数原型:	
**函数作用:	计量电路检测后对对应事件判断是否置位
**入口参数:	无
**出口参数:	无
**备    注: 主要是Dlms loadprofile的日志存储
************************************************************************/
void Three_phase_alarm_set_flag(void)
{
	// 是否有报警位变化
	if (EM_Write_Module.WriteAlarm.WriteRegister_T.Writealarm != 0)
	{
		// 过载
		if (Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_OVERLOAD) == ALARM_STATUS_START)
		{
			gui_write_ee_flash_Event |= FLAG_WRITE_EE_OVERPOWER_EVENT;
		}
		// 过流
		if (Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_OVERCURRENT) == ALARM_STATUS_START)
		{
			gui_write_ee_flash_Event |= FLAG_WRITE_EE_OVERCURRENT_EVENT;
		}
		// 过压
		if (Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_HIGH_V) == ALARM_STATUS_START)
		{
			gui_write_ee_flash_Event |= FLAG_WRITE_EE_OVERVOLT_EVENT;
		}
		// 欠压
		if (Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_LOW_V) == ALARM_STATUS_START)
		{
			gui_write_ee_flash_Event |= FLAG_WRITE_EE_LOWVOLT_EVENT;
		}
		// 反向电流
		if ((Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_REVERSE_I_A) == ALARM_STATUS_START) ||
			(Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_REVERSE_I_B) == ALARM_STATUS_START)  ||
			(Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_REVERSE_I_C) == ALARM_STATUS_START))
		{
			gui_write_ee_flash_Event |= FLAG_WRITE_EE_REVERSE_EVENT;
		}
		// 缺相
		if ((Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_MISS_U_A) == ALARM_STATUS_START) ||
			(Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_MISS_U_B) == ALARM_STATUS_START) ||
			(Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_MISS_U_C) == ALARM_STATUS_START))
		{
			gui_write_ee_flash_Event |= FLAG_WRITE_EE_MISSPHASE_EVENT;
		}
		// 错误相位连接
		if (Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_ERRPHASE) == ALARM_STATUS_START)
		{
			gui_write_ee_flash_Event |= FLAG_WRITE_EE_ERRPHASE_EVENT;
		}
		// 高温
		if (Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_HIGHTEMP) == ALARM_STATUS_START)
		{
			gui_write_ee_flash_Event |= FLAG_WRITE_EE_HIGHTEMP_EVENT;
		}
		// 低温
		if (Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_LOWTEMP) == ALARM_STATUS_START)
		{
			gui_write_ee_flash_Event |= FLAG_WRITE_EE_LOWTEMP_EVENT;
		}
		// 掉零线
		if (Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_NEUTRAL_ERR) == ALARM_STATUS_START)
		{
			gui_write_ee_flash_Event |= FLAG_WRITE_EE_NEUTRALERR_EVENT;
		}
		// 旁路
		if (Three_phase_check_alarm(&Three_phase_data.Alarm, ALARM_CURRENT_BYPASS) == ALARM_STATUS_START)
		{
			gui_write_ee_flash_Event |= FLAG_WRITE_EE_BYPASS_EVENT;
		}
	}
}


/**********************************************************************
**函数原型:	void Three_phase_abnormal_check(void)
**函数作用:	计量电路检测
**入口参数:	无
**出口参数:	无
**备    注: 放在主函数中循环
************************************************************************/
void Three_phase_abnormal_check(void)
{
    if ((THREE_PHASE_MEASURE_PROCESS == measure_completed) ||
            (THREE_PHASE_MEASURE_PROCESS == measure_reading))
    {
        Three_phase_miss_volt();        // 缺相
        Three_phase_current_check();	// 缺电流
        Three_phase_volt_Check();       // 高低压检测
        Three_phase_unbalance_Check();  // 不平衡检测
        Three_phase_Reverse_Check();    // 反向检测
        Three_phase_bypass_detection(); // 旁路检测
        Three_phase_outage_Check();     // 断电检测
        Three_phase_LowPF_Check();      // 低功率因数检测
        Three_phase_Overload_Check();   // 过载检测
        Three_phase_Neutral_Check();    // 零线检测
		Three_phase_overcurrent_check();// 过流检测
		Three_phase_alarm_set_flag();	// 电路告警检测日志标志置位
    }
}




/**********模块数据交互相关函数************/
/**********************************************************************
**函数原型:	uint8_t em_read_data(Em_data_process_result_T* data_result)
**函数作用:	其他模块获取数据的API
**入口参数:	Em_data_process_result_T* data_result:获取数据存放的指针
**出口参数:	true:成功		false:失败
**备    注:
************************************************************************/
uint8_t em_read_data(Em_data_process_result_T* data_result)
{
    // 初始化数据
    memset(data_result, 0x00, sizeof(API_Read_Process_T));

    // 计量处于运行错误或初始化中
    // 传参地址不存在
    // 返回错误
    if (THREE_PHASE_MEASURE_PROCESS == measure_err ||
            THREE_PHASE_MEASURE_PROCESS == measure_init ||
            data_result == NULL)
    {
        return (false);
    }

    // 把数据复制到缓存中
    memcpy(data_result->Read.Volt, &THREE_PHASE_MEASURE_DATA.U_X, sizeof(THREE_PHASE_MEASURE_DATA.U_X));												// 电压
    memcpy(data_result->Read.Current, &THREE_PHASE_MEASURE_DATA.I_X, sizeof(THREE_PHASE_MEASURE_DATA.I_X));												// 电流
    memcpy(data_result->Read.EnergyP, &THREE_PHASE_MEASURE_DATA.P_X, sizeof(THREE_PHASE_MEASURE_DATA.P_X));												// 有功
    memcpy(data_result->Read.EnergyQ, &THREE_PHASE_MEASURE_DATA.Q_X, sizeof(THREE_PHASE_MEASURE_DATA.Q_X));												// 无功
    memcpy(data_result->Read.EnergyS, &THREE_PHASE_MEASURE_DATA.S_X, sizeof(THREE_PHASE_MEASURE_DATA.S_X));												// 视在
    memcpy(&data_result->Read.PF, &THREE_PHASE_MEASURE_DATA.PF_X, sizeof(THREE_PHASE_MEASURE_DATA.PF_X));												// 有功功率因数
    memcpy(&data_result->Read.PF_REACTIVE, &THREE_PHASE_MEASURE_DATA.PF_REACT_X, sizeof(THREE_PHASE_MEASURE_DATA.PF_REACT_X));							// 无功功率因数
    memcpy(&data_result->Read.quadrant, &THREE_PHASE_MEASURE_DATA.Quadrant, sizeof(THREE_PHASE_MEASURE_DATA.Quadrant));									// 无功象限
    memcpy(&data_result->Read.Freq, &THREE_PHASE_MEASURE_DATA.freq, sizeof(THREE_PHASE_MEASURE_DATA.freq));												// 频率
    memcpy(&data_result->Read.Energy_Active, &THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active, sizeof(THREE_PHASE_ACCUMULATE_ENERGY.Energy_Active));		// 有功电能
    memcpy(&data_result->Read.Energy_Reactive, &THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive, sizeof(THREE_PHASE_ACCUMULATE_ENERGY.Energy_Reactive));	// 无功电能
    memcpy(&data_result->Read.Energy_Apparent, &THREE_PHASE_ACCUMULATE_ENERGY.Energy_Apparent, sizeof(THREE_PHASE_ACCUMULATE_ENERGY.Energy_Apparent));	// 视在电能
    memcpy(&data_result->Read.ReadAlarm, &Three_phase_data.Alarm.alarm_read, sizeof(Three_phase_data.Alarm.alarm_read));								// 计量报警产生状态位
    return (true);
}

/**********************************************************************
**函数原型:	uint8_t em_write_data(em_write_data_type_T TYPE, Em_data_process_result_T* data_result)
**函数作用:	其他模块写数据的API
**入口参数:	em_write_data_type_T TYPE:要写入的操作
			Em_data_process_result_T* data_result:写入数据的指针
**出口参数:	true:成功		false:失败
**备    注:
************************************************************************/
uint8_t em_write_data(em_write_data_type_T TYPE, Em_data_process_result_T* data_result)
{
    // 传参地址不存在
    // 返回错误
    if (data_result == NULL)
    {
        return (false);
    }

    // 判断是否支持修改
    switch (TYPE)
    {
//		case em_jb_data:
//		{
////			memcpy(&JB_REG_PARAM_DATA, &data_result->JB_Param_Data, sizeof(JB_REG_PARAM_DATA));
//		}
//		return (true);
//
        case em_flag_data:
        {
            memcpy(&Three_phase_data.Alarm.alarm_write, &data_result->Write.WriteAlarm, sizeof(Three_phase_data.Alarm.alarm_write));
        }

        return (true);

        default:
            break;
    }

    return (false);
}



/******************************************* 费率更新处理 *********************************************/
// 依据dlms 费率时间段的时间进行费率切换
uint8_t current_rate;	// 当前费率
void dlms_rate_str_change(void)
{
	// 判断 rate中的时间段, 判断是否要切换费率
    struct tm * tmp_time;
    struct tm * tmp_next_time;
    int traffic_index;

	// 费率时间段排序
    int arrLen = sizeof(ACTIVE_DAY_PROFILE_ACTIONS1) / sizeof(ACTIVE_DAY_PROFILE_ACTIONS1[0]);
	// 有效的费率数量
    uint8_t traffic_num = MainData.tariff_info.traffic_nums; 
	// 当前的实时时间段
    uint8_t current_hour = clock1.time.value.tm_hour; 

    for( traffic_index = 0 ; traffic_index < traffic_num; traffic_index++)
    {
		// 获取当前遍历的比较时间段
        tmp_time = &ACTIVE_DAY_PROFILE_ACTIONS1[traffic_index].startTime.value; // 遍历时间费率段

		// 获取下一个比较时间段
        if(traffic_index + 1 == traffic_num )
        {
            tmp_next_time = &ACTIVE_DAY_PROFILE_ACTIONS1[0].startTime.value;
        }
        else
        {
            tmp_next_time = &ACTIVE_DAY_PROFILE_ACTIONS1[traffic_index + 1].startTime.value;
        }

        if( traffic_index + 1 != traffic_num )
        {
            // 正常间隔时间段比较
            if( current_hour >= tmp_time->tm_hour &&  current_hour < tmp_next_time->tm_hour )
            {
                //  当前时间处于两个比较时间段中间
                current_rate = traffic_index + 1;
                break;        // 找到对应费率, 直接退出循环
            }
            else
            {
                // 当前时间不在比较时间段中间
                continue; // 进行下一次比较
            }
        }
        else
        {
            // 处于最后一个时间段比较, 不用比较直接就是他
            current_rate = traffic_index + 1;
        }
    }
	sprintf((char*)&dlms_data_data.current_rate[0], "RATE%d", current_rate);
}

