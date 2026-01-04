#include "checkmater.h"
#include "em.h"
#include "stddef.h"
#include "stdlib.h"

//dlt645_data_t checkmater_dtl645 = {0};
dlt645_data_t checkmater_dlt645 = {0};
dlt645_rx_t dlt645_rx = {0};
check_mater_t check_mater = {0};
uint8_t checkmater_response[100] = {0};

CHECK_MIDDLE_DATA_T check_mid_data; // 校表中间数据


// 校表流程参数初始化
void three_phase_checkmeter_init(void)
{
//	// 清除计量数据
//	memset((uint8_t*)&EM_Read_Module.Energy_Active, 0x00, sizeof(EM_Read_Module.Energy_Active));
//	memset((uint8_t*)&EM_Read_Module.Energy_Reactive, 0x00, sizeof(EM_Read_Module.Energy_Reactive));
//	eeprom_stroage_process(Operation_Write, User_Act_Energy, (uint8_t*)&EM_Read_Module.Energy_Active, sizeof(EM_Read_Module.Energy_Active));
//	eeprom_stroage_process(Operation_Write, User_React_Energy, (uint8_t*)&EM_Read_Module.Energy_Reactive, sizeof(EM_Read_Module.Energy_Reactive));
	
	// 清除校表数据
	memset((uint8_t*)&EM_Write_Module.JB_Param_Data, 0x00, sizeof(EM_Write_Module.JB_Param_Data));
	// 计算校验和
	EM_Write_Module.JB_Param_Data.usChksum = Alog_CalcChksum((uint8_t*)&EM_Write_Module.JB_Param_Data, offsetof(JB_Reg_Param_Data_T, usChksum));
	// 写参数到EEPROM
	eeprom_stroage_process(Operation_Write, Config_Checkmeter, (uint8_t*)&EM_Write_Module.JB_Param_Data, sizeof(EM_Write_Module.JB_Param_Data));
}
 



/*****************************************************************************************************
函数名称：        static uint32_t ultrasonic_bcd_to_dec(uint8_t *buf, uint8_t num, uint8_t dir)
函数功能：        bcd码转十进制数
输入参数：        uint8_t *buf        数据首地址
--------        uint8_t num                数据量(最大值为4)
--------        uint8_t dir                数据是否反向
返回参数：        数据转换结果
******************************************************************************************************/
static uint32_t ul_bx_bcd_to_dec(uint8_t *buf, uint8_t num, uint8_t dir)
{
    uint8_t temp = 0;
    uint32_t ttmp = 0;
    uint8_t i;

    //提取有效数据
    for (i = 0; i < num; i++)
    {
        if (dir)
        {
            temp = *(buf + i) ;
        }
        else
        {
            temp = *(buf + (num - 1) - i);
        }

        temp -= 0x33;
        temp = (((temp >> 4) & 0x0F) * 10) + (temp & 0x0F);

        switch (i)
        {
            case 0:
                ttmp += ((uint32_t)temp);
                break;

            case 1:
                ttmp += ((uint32_t)temp * 100);
                break;

            case 2:
                ttmp += ((uint32_t)temp * 10000);
                break;

            case 3:
                ttmp += ((uint32_t)temp * 1000000);
                break;

            default:
                break;
        }
    }

    return ttmp;
}


// 处理单个数字的函数
void processNumber(uint8_t num, uint8_t *array, int pos1, int pos2)
{
    // 将每个数字减去3
    uint8_t highNibble = (num >> 4) - 3; // 高四位
    uint8_t lowNibble = (num & 0x0F) - 3; // 低四位
    // 将结果放入指定位置
    array[pos1] = highNibble + '0'; // 转换为字符
    array[pos2] = lowNibble + '0';  // 转换为字符
}


// 主处理函数
void process_meter_num(uint8_t *inputArray, int inputSize, uint8_t *outputArray, int outputSize)
{
    // 初始化输出数组为0
    memset(outputArray, 0, outputSize);

    // 处理每个数
    if (inputSize >= 1)
    {
        processNumber(inputArray[0], outputArray, 8, 9);
    }

    if (inputSize >= 2)
    {
        processNumber(inputArray[1], outputArray, 6, 7);
    }

    if (inputSize >= 3)
    {
        processNumber(inputArray[2], outputArray, 4, 5);
    }

    if (inputSize >= 4)
    {
        processNumber(inputArray[3], outputArray, 2, 3);
    }

    if (inputSize >= 5)
    {
        processNumber(inputArray[4], outputArray, 0, 1);
    }
}


uint8_t add8(uint8_t *buf, uint8_t start, uint8_t end)
{
    uint32_t sum = 0;

    for (int i = start - 1; i < end + 1; i++)
    {
        sum = sum + buf[i];
    }

    sum = sum % 0x100 ;
    return (uint8_t)sum;
}

// 串口中断中调用
void  checkmater_process(uint8_t data)
{
    if (EM_SPECIAL.changnei == 0)
    {
        if (0x7E == data)
        {
            data = 0xFE;
        }
        else if (0x96 == data)
        {
            data = 0x16;
        }
        else if (0xBB == data)
        {
            data = 0x3B;
        }
        else if (0x84 == data)
        {
            data = 0x04;
        }
        else if (0x82 == data)
        {
            data = 0x02;
        }
        else if (0xE8 == data)
        {
            data = 0x68;
        }
        else if (0xC3 == data)
        {
            data = 0x43;
        }
    }

    switch (dlt645_rx.len)
    {
        case 0:
        {
            if (data == 0xFE)
            {
                uw_Delay_checkmater_1ms = 1000; // 校表指令处理时长
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 1:
        {
            if (data == 0xFE)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 2:
        {
            if (data == 0xFE)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 3:
        {
            if (data == 0xFE)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 4:
        {
            if (data == 0x68)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 11:
        {
            if (data == 0x68)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        case 13:
        {
            if (data > 0x00  &&  data < 0x23)
            {
                dlt645_rx.buf[dlt645_rx.len] = data;
                dlt645_rx.len++;
            }
            else
            {
                dlt645_rx_clear();
            }
        }
        break;

        default:
        {
            dlt645_rx.buf[dlt645_rx.len] = data;

            if (dlt645_rx.len > 13   && (add8(dlt645_rx.buf, 5, dlt645_rx.len - 2) == dlt645_rx.buf[dlt645_rx.len - 1])
                    && (dlt645_rx.buf[dlt645_rx.len]  ==
                        0x16))   // 收到结尾符 0x16 , 并且倒数第二个校验码和之前的校验码算下来一致
            {
                buffer_to_dtl645(); // 转化成结构体
                dlt645_rx_clear();
                return;
            }
            else
            {
                dlt645_rx.len++;
            }

            if (dlt645_rx.len > uart_recvbuf_max - 1)
            {
                dlt645_rx_clear();
            }
        }
        break;
    }
}

uint8_t control_code;

// 校表协议分析处理
void dtl645checkmeter_analysis()
{
    static uint8_t maternum_1[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}; //广播地址
    static uint8_t maternum_2[6] = {0x01, 0x89, 0x67, 0x45, 0x23, 0x01}; //广播地址
    static uint8_t maternum_3[6] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x11}; //广播地址

    if (uw_Delay_checkmater_1ms == 0)
    {
        dlt645_rx_clear();
        gui_op_Event &= ~FLAG_OP_CHECK_METER; // 清除校表事件标记
    }

    if ((compareArrays(maternum_1, checkmater_dlt645.mater_num, 6))
            || (compareArrays(maternum_2, checkmater_dlt645.mater_num, 6))
            || (compareArrays(maternum_3, checkmater_dlt645.mater_num, 6)))   //表号为广播地址
    {
        control_code = checkmater_dlt645.control_code;	// 控制码

        switch (checkmater_dlt645.control_code)   // 判断控制码
        {
            case 0x02:
            {
                if (checkmater_dlt645.data_len == 0x04)
                {
                    //进入场内
                    if (checkmater_dlt645.data[0] == 0x44 && checkmater_dlt645.data[1] == 0x44 && checkmater_dlt645.data[2] == 0x44
                            && checkmater_dlt645.data[3] == 0x3B)
                    {
						relay_on();
						lcd_disp_mode_recover_disp(Menu_Index);
                        EM_SPECIAL.changnei = 1;
						// 保存电表场内外状态
						eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special));
                        adk_checkmater_response(0); // 回复响应
                        uw_Delay_uart_1ms = 200;// 等待200ms, 重新初始化串口
                        gui_delay_handle_Event |= FLAG_DELAY_UART_REINIT;	// 重新初始化串口标记
                    }
                    //退出厂内模式
                    else if (checkmater_dlt645.data[0] == 0x33 && checkmater_dlt645.data[1] == 0xDD && checkmater_dlt645.data[2] == 0x33
                             && checkmater_dlt645.data[3] == 0x31)
                    {
                        if (EM_SPECIAL.changnei)
                        {
                            EM_SPECIAL.changnei = 0;
							// 保存电表场内外状态
							eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special));
                            adk_checkmater_response(0);// 回复响应
                            uw_Delay_uart_1ms = 200;// 等待200ms, 重新初始化串口
                            gui_delay_handle_Event |= FLAG_DELAY_UART_REINIT;	// 重新初始化串口标记
                        }
                    }
                    //电表初始化, 校表参数初始化更新
                    else if ((checkmater_dlt645.data[0] == 0x55 && checkmater_dlt645.data[1] == 0x55 && checkmater_dlt645.data[2] == 0x55
                              && checkmater_dlt645.data[3] == 0x3B))
                    {
                        if (EM_SPECIAL.changnei)
                        {
							three_phase_checkmeter_init();	 // 校表的参数重新初始化
							adk_checkmater_response(0);
                        }
                    }
					//校表初始化
					else if (checkmater_dlt645.data[0] == 0x33 && 
							checkmater_dlt645.data[1] == 0x32 && 
							checkmater_dlt645.data[2] == 0x88 && 
							checkmater_dlt645.data[3] == 0x53)
					{
						METER_EM_NORMAL_FLAG = 0;
						if (Three_phase_measure_para_set())// 初始参数写入计量芯片
						{
							if (EM_SPECIAL.changnei)  // 回复
							{
								adk_checkmater_response(0);
							}
						}
						METER_EM_NORMAL_FLAG = 1;
					}
                }
				
				
				else if (checkmater_dlt645.data_len == 0x1C)
				{
					METER_EM_NORMAL_FLAG = 0;

					//A通道 ADK自动校表1.0	100%：
					if (checkmater_dlt645.data[0] == 0x33 &&
						checkmater_dlt645.data[1] == 0x33 &&
						checkmater_dlt645.data[2] == 0x85 &&
						checkmater_dlt645.data[3] == 0x82)
					{
						volt_correct(); 		//电压比差校正
						current_correct();  	//电流比差校正
						power_correct();  		//功率比差校正
						// 电压, 电流, 功率比差值写入eeprom
						Three_phase_measure_para_set(); // 校表参数写入寄存器
						adk_checkmater_response(0); // 回复
					}
					//A通道ADK自动校表0.5L	100%：
					else if (checkmater_dlt645.data[0] == 0x34 &&
							 checkmater_dlt645.data[1] == 0x33 &&
							 checkmater_dlt645.data[2] == 0x85 &&
							 checkmater_dlt645.data[3] == 0x82)
					{ 
						angle_correct(); //功率角差校正
						Three_phase_measure_para_set(); // 校表参数写入寄存器
						adk_checkmater_response(0);
					}

					METER_EM_NORMAL_FLAG = 1;
					
				}
				else if (checkmater_dlt645.data_len == 0x20)
				{
					METER_EM_NORMAL_FLAG = 0;
					//A通道ADK自动校表1.0	5%：
					if (checkmater_dlt645.data[0] == 0x35 &&
						checkmater_dlt645.data[1] == 0x33 &&
						checkmater_dlt645.data[2] == 0x85 &&
						checkmater_dlt645.data[3] == 0x82)
					{
						small_power_correct(); //小功率功率校正
						Three_phase_measure_para_set(); // 校表参数写入寄存器
						adk_checkmater_response(0);
					}				
				
					METER_EM_NORMAL_FLAG = 1;
				}

				else if (checkmater_dlt645.data_len == 0x08)
				{
					METER_EM_NORMAL_FLAG = 0;
					// 零线电流校正
					if (checkmater_dlt645.data[0] == 0x36 &&
						checkmater_dlt645.data[1] == 0x33 &&
						checkmater_dlt645.data[2] == 0x85 &&
						checkmater_dlt645.data[3] == 0x82)
					{
						N_phase_current_corrent();
						Three_phase_measure_para_set(); // 校表参数写入寄存器
						adk_checkmater_response(0);
					}
					METER_EM_NORMAL_FLAG = 1;
				}
				
			}	
			break;
				
			case 0x15:
			{
                //写表号
                if (checkmater_dlt645.data_len == 0x10)
                {
                    if (EM_SPECIAL.changnei)
                    {
                        memset(&MainData.meter_info.meter_num, 0, 16); // 重置表号

                        for (uint8_t i = 0; i < 12; i++)
                        {
                            MainData.meter_info.meter_num[i] = checkmater_dlt645.data[4 + i] - 0x33;
                        }
						// 写入表号到e2
						eeprom_stroage_process(Operation_Write, Config_MeterInfo, (uint8_t*)&MainData.meter_info, sizeof(MainData.meter_info));						
                        adk_checkmater_response(0);
                    }
                }
			}
			break;
			
			case 0x13:
			{
				// 读取表号
				if ((checkmater_dlt645.data[0] == 0x99 && checkmater_dlt645.data[1] == 0x99 && checkmater_dlt645.data[2] == 0x99
						  && checkmater_dlt645.data[3] == 0x3B) && (EM_SPECIAL.changnei == 1))
				{
					if (EM_SPECIAL.changnei)
					{
						// 读取e2中的表号
						eeprom_stroage_process(Operation_Read, Config_MeterInfo, (uint8_t*)&MainData.meter_info, sizeof(MainData.meter_info));
						adk_readmaternum();
					}
				}
			}
			break;
				
            case 0x19:   //最大需量清零
            {
                // 屏幕显示
                if (EM_SPECIAL.changnei)
                {
                    //最大需量清零
                    static uint8_t databuf[8] = {0x35, 0x33, 0x33, 0x33, 0x34, 0x89, 0x67, 0x45};

                    if ((compareArrays(databuf, checkmater_dlt645.data, 8)) && (EM_SPECIAL.changnei == 1))
                    {
						monthly_maxdemand_reset();
                        adk_checkmater_response(0);
                    }
                }
            }
            break;

            case 0x1A:   //表清零
            {
                if (EM_SPECIAL.changnei)
                {
                    static uint8_t databuf[8] = {0x35, 0x33, 0x33, 0x33, 0x34, 0x89, 0x67, 0x45};

                    if ((compareArrays(databuf, checkmater_dlt645.data, 8)) && (EM_SPECIAL.changnei == 1))
                    {
						// 清除做功数据结构体变量
						Three_phase_energy_reset();
                        adk_checkmater_response(0);
                    }
                }
            }
            break;

            case 0x1B:   //事件清零
            {
                if (EM_SPECIAL.changnei)
                {
                    static uint8_t databuf[8] = {0x35, 0x33, 0x33, 0x33, 0x34, 0x89, 0x67, 0x45};

                    if ((compareArrays(databuf, checkmater_dlt645.data, 8)) && (EM_SPECIAL.changnei == 1))
                    {

						// 事件清空
						flash_event_reset();
                        // loadprofile清空
						flash_loadprofile_lpdata_reset();
						// 历史loadprofile清空
						flash_loadprofile_hisdata_numindex_reset();
                        adk_checkmater_response(0);
                    }
                }
            }
            break;

            case 0x14:
            {
                RTC_TimeTypeDef Time_Struct;
                RTC_GetTime(&Time_Struct, RTC_INACCURATE);

                if (EM_SPECIAL.changnei)
                {
                    if (checkmater_dlt645.data_len == 0x10)   //日期
                    {
                        Time_Struct.Year    = checkmater_dlt645.data[15] - 0x33;
                        Time_Struct.Month   = checkmater_dlt645.data[14] - 0x33;
                        Time_Struct.Date    = checkmater_dlt645.data[13] - 0x33;
                        Time_Struct.WeekDay = checkmater_dlt645.data[12] - 0x33;
                        RTC_SetTime(&Time_Struct, RTC_INACCURATE);
                        adk_checkmater_response(0);

                    }
                    else if (checkmater_dlt645.data_len == 0x0F)     //时间
                    {
                        Time_Struct.Hours   = checkmater_dlt645.data[14] - 0x33;
                        Time_Struct.Minutes = checkmater_dlt645.data[13] - 0x33;
                        Time_Struct.Seconds = checkmater_dlt645.data[12] - 0x33;
                        RTC_SetTime(&Time_Struct, RTC_INACCURATE);

                        adk_checkmater_response(0);
                    }
                }
            }
            break;
        }
    }

    memset(&checkmater_dlt645, 0, sizeof(checkmater_dlt645));
}






/***************************电压比差校正**********************************/
//A相电压校正
void A_phase_voltage_correct(void)
{
	check_mid_data.Va_err = em_error_compute(check_mid_data.Vn, (float)THREE_PHASE_MEASURE_DATA.U_X[E_PHS_A] / 100);
	EM_Write_Module.JB_Param_Data.slWARTUA = trans_float_2_bm(em_ratioerror_compute(check_mid_data.Va_err, (float)JB_REG_PARAM_DATA.slWARTUA));
}

//B相电压校正
void B_phase_voltage_correct(void)
{
	check_mid_data.Vb_err = em_error_compute(check_mid_data.Vn, (float)THREE_PHASE_MEASURE_DATA.U_X[E_PHS_B] / 100);
	EM_Write_Module.JB_Param_Data.slWARTUB = trans_float_2_bm(em_ratioerror_compute(check_mid_data.Vb_err, (float)JB_REG_PARAM_DATA.slWARTUB));
}

//C相电压校正
void C_phase_voltage_correct(void)
{
	check_mid_data.Vc_err = em_error_compute(check_mid_data.Vn, (float)THREE_PHASE_MEASURE_DATA.U_X[E_PHS_C] / 100);
	EM_Write_Module.JB_Param_Data.slWARTUC = trans_float_2_bm(em_ratioerror_compute(check_mid_data.Vc_err, (float)JB_REG_PARAM_DATA.slWARTUC));	
}


void volt_correct(void)  //ADK自动校表1.0	100%
{
	uint8_t bcd_buf[3] = {0};
		
	// 三相电压校正
	for (uint8_t i = E_PHS_A; i < E_PHS_ALL - 1; i ++)
	{
		memcpy(bcd_buf, &checkmater_dlt645.data[22 + i * 2], 2);
		check_mid_data.Vn = (uint32_t)ul_bx_bcd_to_dec(bcd_buf, 2, 1) / 10;	// 额定电压
		memset(bcd_buf, 0x00, 2);
		switch (i)
		{
			// A相电压校正
			case E_PHS_A:
			{
				A_phase_voltage_correct();	
			}	
			break;
			// B相电压校正
			case E_PHS_B:
			{
				B_phase_voltage_correct();	
			}
			break;
			// C相电压校正
			case E_PHS_C:
			{
				C_phase_voltage_correct();	
			}
			break;
			
			default:
				break;
		}
	}
}



/***************************电流比差校正**********************************/
// A相电流校正
void A_phase_current_corrent(void)
{
	check_mid_data.Ia_err = em_error_compute(check_mid_data.In, (float)THREE_PHASE_MEASURE_DATA.I_X[E_PHS_A] / 1000);
	EM_Write_Module.JB_Param_Data.slWARTIA = trans_float_2_bm(em_ratioerror_compute(check_mid_data.Ia_err, (float)JB_REG_PARAM_DATA.slWARTIA));
}

// B相电流校正
void B_phase_current_corrent(void)
{
	check_mid_data.Ib_err = em_error_compute(check_mid_data.In, (float)THREE_PHASE_MEASURE_DATA.I_X[E_PHS_B] / 1000);
	EM_Write_Module.JB_Param_Data.slWARTIB = trans_float_2_bm(em_ratioerror_compute(check_mid_data.Ib_err, (float)JB_REG_PARAM_DATA.slWARTIB));
}

// C相电流校正
void C_phase_current_corrent(void)
{
	check_mid_data.Ic_err = em_error_compute(check_mid_data.In, (float)THREE_PHASE_MEASURE_DATA.I_X[E_PHS_C] / 1000);
	EM_Write_Module.JB_Param_Data.slWARTIC = trans_float_2_bm(em_ratioerror_compute(check_mid_data.Ic_err, (float)JB_REG_PARAM_DATA.slWARTIC));
}

// N相电流校正
void N_phase_current_corrent(void)
{
	uint8_t bcd_buf[3] = {0};
	memcpy(bcd_buf, &checkmater_dlt645.data[4], 2);
	check_mid_data.In = (float_t)ul_bx_bcd_to_dec(bcd_buf, 2, 1) / 1000;
	memset(bcd_buf, 0, 2);
	check_mid_data.In_err = em_error_compute(check_mid_data.In, (float)THREE_PHASE_MEASURE_DATA.I_X[E_PHS_N] / 1000);
	EM_Write_Module.JB_Param_Data.slWARTIN = trans_float_2_bm(em_ratioerror_compute(check_mid_data.In_err, (float)JB_REG_PARAM_DATA.slWARTIN));
}


// ADK自动校表1.0	100%
// 电流校正
void current_correct(void)  
{
	uint8_t bcd_buf[3] = {0};
	
	// 三相电流校正
	for (int i = E_PHS_A; i < E_PHS_N; i ++)
	{
		memcpy(bcd_buf, &checkmater_dlt645.data[16 + i * 2], 2);
		check_mid_data.In = (float_t)ul_bx_bcd_to_dec(bcd_buf, 2, 1); // 额定电流
		
        if (check_mid_data.In == 5000)  	// 5A参数
        {
            check_mid_data.In = check_mid_data.In / 1000;
        }
        else if (check_mid_data.In == 1000)  	// 10A参数
        {
            check_mid_data.In = check_mid_data.In / 100;
        }		 
		else
		{
            check_mid_data.In = check_mid_data.In / 100;
		}
		log_print(LL_ALL, "EM_VALUE.Vi=%.2f", check_mid_data.In);
		memset(bcd_buf, 0, 2);
		switch (i)
		{
			// A相电流校正
			case E_PHS_A:
			{
				A_phase_current_corrent();
			}
			break;
			// B相电流校正
			case E_PHS_B:
			{
				B_phase_current_corrent();
			}
			break;
			// C相电流校正
			case E_PHS_C:
			{
				C_phase_current_corrent();
			}
			break;
			
			default:
				break;
		}
	}
}


/***************************功率比差校正**********************************/
// A相功率校正
void A_phase_power_correct(void)
{
	check_mid_data.Pa_err = em_error_compute(check_mid_data.Pn, (float)THREE_PHASE_MEASURE_DATA.P_X[E_PHS_A] / 100);
	EM_Write_Module.JB_Param_Data.slWAPTAK0 = trans_float_2_bm(em_ratioerror_compute(check_mid_data.Pa_err, JB_REG_PARAM_DATA.slWAPTAK0));	
}

// B相功率校正
void B_phase_power_correct(void)
{
	check_mid_data.Pb_err = em_error_compute(check_mid_data.Pn, (float)THREE_PHASE_MEASURE_DATA.P_X[E_PHS_B] / 100);
	EM_Write_Module.JB_Param_Data.slWAPTBK0 = trans_float_2_bm(em_ratioerror_compute(check_mid_data.Pb_err, JB_REG_PARAM_DATA.slWAPTBK0));	
}

// C相功率校正
void C_phase_power_correct(void)
{
	check_mid_data.Pc_err = em_error_compute(check_mid_data.Pn, (float)THREE_PHASE_MEASURE_DATA.P_X[E_PHS_C] / 100);
	EM_Write_Module.JB_Param_Data.slWAPTCK0 = trans_float_2_bm(em_ratioerror_compute(check_mid_data.Pc_err, JB_REG_PARAM_DATA.slWAPTCK0));	
}

// ADK自动校表1.0	100%
// 功率校正
void power_correct(void)  
{
	uint8_t bcd_buf[4] = {0};
	
	// 三相有功、无功功率校正
	for (int i = E_PHS_A; i < E_PHS_ALL - 1; i ++)
	{
		memcpy(bcd_buf, &checkmater_dlt645.data[4 + i * 4], 4);
		check_mid_data.Pn = (float_t)ul_bx_bcd_to_dec(bcd_buf, 4, 1) / 1000;
		memset(bcd_buf, 0x00, 4);
		log_print(LL_ALL, "bigPn=%.2f", check_mid_data.Pn);
		switch (i)
		{
			case E_PHS_A:
			{
				// A相有功、无功功率校正
				A_phase_power_correct();
			}
			break;
			
			case E_PHS_B:
			{
				// B相有功、无功功率校正
				B_phase_power_correct();
			}
			break;
			
			case E_PHS_C:
			{	
				// C相有功、无功功率校正
				C_phase_power_correct();
			}
			break;
			
			default:
				break;
		}
	}
}


/***************************角差校正**********************************/
// A路角差校正
void A_phase_power_angle_correct(void)
{
	int32_t tmpdata;
	char compensation;
	check_mid_data.phc_erra = em_error_compute(check_mid_data.Pn, (float)THREE_PHASE_MEASURE_DATA.P_X[E_PHS_A] / 100);
	tmpdata = (int32_t)(3011 / 2 * check_mid_data.phc_erra);
	compensation = abs(tmpdata);
	if (tmpdata > 0)
	{
		compensation |= 0x80;
	}
	EM_Write_Module.JB_Param_Data.ulWAEC0 |= (compensation << (8 * E_PHS_A));
}

// B路角差校正
void B_phase_power_angle_correct(void)
{	
	int32_t tmpdata;
	char compensation;
	check_mid_data.phc_errb = em_error_compute(check_mid_data.Pn, (float)THREE_PHASE_MEASURE_DATA.P_X[E_PHS_B] / 100);
	tmpdata = (int32_t)(3011 / 2 * check_mid_data.phc_errb);
	compensation = abs(tmpdata);
	if (tmpdata > 0)
	{
		compensation |= 0x80;
	}
	EM_Write_Module.JB_Param_Data.ulWAEC0 |= (compensation << (8 * E_PHS_B));
}

// C路角差校正
void C_phase_power_angle_correct(void)
{
	int32_t tmpdata;
	char compensation;
	check_mid_data.phc_errc = em_error_compute(check_mid_data.Pn, (float)THREE_PHASE_MEASURE_DATA.P_X[E_PHS_C] / 100);
	tmpdata = (int32_t)(3011 / 2 * check_mid_data.phc_errc);
	compensation = abs(tmpdata);
	if (tmpdata > 0)
	{
		compensation |= 0x80;
	}
	EM_Write_Module.JB_Param_Data.ulWAEC0 |= (compensation << (8 * E_PHS_C));	
}

// ADK自动校表0.5L	100%：
// 功率角差校正
void angle_correct(void)
{
	uint8_t bcd_buf[4] = {0};
	
	for (int8_t i = E_PHS_A; i < E_PHS_ALL - 1; i ++)
	{
		memcpy(bcd_buf, &checkmater_dlt645.data[4 + i * 4], 4);
		check_mid_data.Pn = (float_t)ul_bx_bcd_to_dec(bcd_buf, 4, 1); // 额定功率
		memset(bcd_buf, 0x00, 4);
        if (check_mid_data.Pn == 550000)
        {
            check_mid_data.Pn = check_mid_data.Pn  / 1000;
        }
		else if (check_mid_data.Pn == 165)
		{
			check_mid_data.Pn = check_mid_data.Pn;
		}
        else
        {
            check_mid_data.Pn  = check_mid_data.Pn  / 10000;
        }		
		log_print(LL_ALL, "middlePn:  %.2f", check_mid_data.Pn);
		// 三相角差校正
		switch (i)
		{
			// A相角差校正
			case E_PHS_A:
			{
				A_phase_power_angle_correct();
			}
			break;
			
			// B相角差校正
			case E_PHS_B:
			{
				B_phase_power_angle_correct();
			}
			break;
			
			// C相角差校正
			case E_PHS_C:
			{
				C_phase_power_angle_correct();
			}
			break;
		}
	}
}

/***************************小电流校正**********************************/
// A路小电流校正
void A_phase_power_small_correct(void)
{
	check_mid_data.Pa_small_err = em_error_compute(check_mid_data.Pn, (float)THREE_PHASE_MEASURE_DATA.P_X[E_PHS_A] / 100);
	EM_Write_Module.JB_Param_Data.slWWAPTA = trans_float_2_bm((0.05 * ((check_mid_data.Pa_small_err - (0.15 / (100 * 0.05))) * 9504000) / (3 * 100)));
}

// B路小电流校正
void B_phase_power_small_correct(void)
{
	check_mid_data.Pb_small_err = em_error_compute(check_mid_data.Pn, (float)THREE_PHASE_MEASURE_DATA.P_X[E_PHS_B] / 100);
	EM_Write_Module.JB_Param_Data.slWWAPTB = trans_float_2_bm((0.05 * ((check_mid_data.Pb_small_err - (0.15 / (100 * 0.05))) * 9504000) / (3 * 100)));
}

// C路小电流校正
void C_phase_power_small_correct(void)
{
	check_mid_data.Pc_small_err = em_error_compute(check_mid_data.Pn, (float)THREE_PHASE_MEASURE_DATA.P_X[E_PHS_C] / 100);
	EM_Write_Module.JB_Param_Data.slWWAPTC = trans_float_2_bm((0.05 * ((check_mid_data.Pc_small_err - (0.15 / (100 * 0.05))) * 9504000) / (3 * 100)));	
}


// A通道ADK自动校表1.0	5%：
// 小功率角差校正
void small_power_correct(void) 
{
	uint8_t bcd_buf[4] = {0};
	
	for (int8_t i = E_PHS_A; i < E_PHS_ALL - 1; i ++)
	{
		memcpy(bcd_buf, &checkmater_dlt645.data[4 + i * 4], 4);
		check_mid_data.Pn = (float_t)ul_bx_bcd_to_dec(bcd_buf, 4, 1) / 1000; // 额定功率
		memset(bcd_buf, 0x00, 4);
		log_print(LL_ALL, "smallPn:  %.2f", check_mid_data.Pn);
		switch (i)
		{
			case E_PHS_A:
			{
				A_phase_power_small_correct();
			}
			break;
			
			case E_PHS_B:
			{
				B_phase_power_small_correct();
			}
			break;
			
			case E_PHS_C:
			{
				C_phase_power_small_correct();
			}
			break;
		}
	}
}


// 回复表号
void adk_readmaternum(void)
{
    uint8_t checkmater_response[28] = {0};

    for (uint8_t i = 0; i < 4; i++)
    {
        checkmater_response[i] = 0xFE;
    }

    checkmater_response[4] = 0x68;

    for (uint8_t i = 5; i < 11; i++)
    {
        checkmater_response[i] = 0x00;
    }

    checkmater_response[11] = 0x68;
    checkmater_response[12] = 0x82;
    checkmater_response[13] = 0x0C;
    memcpy(&checkmater_response[14], &MainData.meter_info.meter_num, 12);

    for (uint8_t i = 14; i < 26; i++)
    {
        checkmater_response[i] += 0x33;
    }

    checkmater_response[26] = add8(checkmater_response, 5, 25) ;
    checkmater_response[27] = 0x16;
    uart_infrared_sendBuf(checkmater_response, 28);
    uart_485_sendbuf(checkmater_response, 28);
}




void adk_checkmater_response(uint8_t result)
{
    uint8_t checkmater_response[17] = {0};

    //	4个帧起始字节
    for (uint8_t i = 0; i < 4; i++)
    {
        checkmater_response[i] = 0x7E;
    }

    checkmater_response[4] = 0x68;	// head1

    // 6个表号回复
    for (uint8_t i = 5; i < 11; i++)
    {
        checkmater_response[i] = 0x11;
    }

    checkmater_response[11] = 0x68;	// 帧头2
    checkmater_response[12] = 0xD1;	// 控制码
    checkmater_response[13] = 0x01;	// 长度
    checkmater_response[14] = result;	// 响应数据
    checkmater_response[15] = add8(checkmater_response, 5, 14) ;	// 校验码
    checkmater_response[16] = 0x16;		// 帧尾
    uart_infrared_sendBuf(checkmater_response, 17);
    uart_485_sendbuf(checkmater_response, 17);
}

void meter_rx_clear(void)
{
    memset(&check_mater, 0, sizeof(check_mater));
}

void dlt645_rx_clear(void)
{
    memset(&dlt645_rx, 0, sizeof(dlt645_rx));
}

void buffer_to_dtl645(void)
{
    checkmater_dlt645.header1 = dlt645_rx.buf[4]; // 0x68 帧头
    memcpy(&checkmater_dlt645.mater_num, &dlt645_rx.buf[5], 6);	// 地址

    checkmater_dlt645.header2 = dlt645_rx.buf[11];	// 第二个帧头

    checkmater_dlt645.control_code = dlt645_rx.buf[12];	// 控制码

    checkmater_dlt645.data_len = dlt645_rx.buf[13];	// 数据长度

    memcpy(checkmater_dlt645.data, &dlt645_rx.buf[14],
           checkmater_dlt645.data_len);	// 获取对应长度的数据,存入 data中
    checkmater_dlt645.add8_num = dlt645_rx.buf[14 + checkmater_dlt645.data_len];	// 校验码
    checkmater_dlt645.end = dlt645_rx.buf[15 + checkmater_dlt645.data_len];	// 帧尾
    gui_op_Event |= FLAG_OP_CHECK_METER; // 校表处理事件标记置位
}







