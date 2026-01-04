#include "main.h"
/********************************************
* *：变量定义
*********************************************/

uint32_t loadpf_code_op_rt; // 根据loadprofile对象判断得到的事件数据类型

//TODO:
/*Data is serialized for the memory because all the boards doesn't have
EEPROM or Flash where data can be saved.*/
//static unsigned char SERIALIZE_BUFFER[30000] = { 0 };


static __IO uint8_t flash_data_write_flag = 0; // flash数据写入标记, 当为0时, 可以进行处理

static gxSerializerSettings serializerSettings;

//Is trace used. Trace is send for UART 1. This can be used for testing purposes.
static GX_TRACE_LEVEL trace = GX_TRACE_LEVEL_VERBOSE;

//Set master key (KEK) to 1111111111111111.
static unsigned char KEK[16] = { 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31 };

//Space for client password.
static unsigned char PASSWORD[20];
//Space for client challenge.
static unsigned char C2S_CHALLENGE[64];
//Space for server challenge.
static unsigned char S2C_CHALLENGE[64];
//Allocate space for read list.
static gxValueEventArg events[10];

static uint32_t executeTime = 0;

uint8_t Rx_data = 0;
static uint8_t received = 0;


//gxLocalPortSetup g_local_port;
dlmsServerSettings settings;

static gxByteBuffer reply;
//Buffer where received data is saved.
static unsigned char dataBuff[64];
gxByteBuffer data2;



////Wrapper模式 IEC62056-47
//unsigned char wrapper_frameBuff[WRAPPER_BUFFER_SIZE];
//unsigned char wrapper_pduBuff[PDU_BUFFER_SIZE];
//gxByteBuffer wrapper_reply;
//unsigned char wrapper_replyFrame[WRAPPER_BUFFER_SIZE];


//Define server system title.
uint8_t SERVER_SYSTEM_TITLE[17] = { 0 };

/************************ 关联类型 ***************************/
gxAssociationLogicalName association;

/************************ 时钟类型 ***************************/
gxClock clock1;

/******************************  data类型数据  ********************************/
Dlms_data_object_data_t dlms_data_data; // data object 中的数据

//static gxData kek;
//gxData gx_Meteroff_event_num;  			// 关阀事件数量
//gxData gx_Tamper_incident_event_num;  	// 篡改事件数量
//gxData gx_alarm; 						// 告警寄存器清单
//gxData gx_abuse; 						// 篡改寄存器清单
//gxData gx_lp_status; 					// loadprofile status


gxData gx_ldn; 					// 设备名
gxData gx_mfn; 					// 厂商名
gxData gx_dev_type; 			// 设备类型
gxData gx_relay_state;			// 继电器状态
gxData gx_Meter_Id;  			// 表号
gxData gx_bat; 					// 电池电压
gxData eventcode;				// 事件编码
gxData gx_prepaymode;			// 预付费类型
gxData gx_credit;				// 当前信用余额
gxData currentlyActiveTariff;	// 当前费率
gxData gx_CT;					// 当前CT倍比
gxData gx_PT;					// 当前PT倍比


gxData gx_overpower;			// 过载
gxData gx_overcurrent;			// 过流
gxData gx_lowvolt;				// 欠压
gxData gx_overvolt;				// 过压
gxData gx_hightemp;				// 高温
gxData gx_lowtemp;				// 低温
gxData gx_reverse_mode;			// 反向检测开关



// data类型的初始化数组
const Init_data_object_t data_object_arr[] =
{
    { {0, 0, 42, 0, 0, 255 }, &gx_ldn, dlms_data_data.logic_device_name_str, 17, 17, OCTER_STRING},       				 	// 逻辑设备名
    { {0, 0, 96, 1, 0, 255 }, &gx_Meter_Id, MainData.meter_info.meter_num, 12, 12, OCTER_STRING}, 	       				 	// 表号
    { {0, 0, 96, 1, 1, 255 }, &gx_dev_type, dlms_data_data.device_type, 13, 13, OCTER_STRING}, 	     					 	// 设备类型
    { {0, 0, 96, 1, 2, 255 }, &gx_mfn, dlms_data_data.mfn_arr, 10, 10, OCTER_STRING}, 	     							 	// 设备厂商号
    { {0, 0, 96, 3, 10, 255 }, &gx_relay_state, (uint8_t *) &MainData.em_special.relay_state, 0, 0, UINT8_DT}, 			 	// 继电器状态
    { {0, 0, 96, 6, 3, 255 }, &gx_bat, (uint8_t *) &bat_volt,  0, 0, FLOAT_DT},   										 	// 电池电压
    { {0, 0, 96, 14, 0, 255 }, &currentlyActiveTariff, dlms_data_data.current_rate,  5, 5, OCTER_STRING},      			 	// 表费率
    { {1, 0, 19, 0, 0, 255}, &gx_prepaymode, (uint8_t*)&MainData.prepay_info.prepay_mode, 0, 0, UINT8_DT},					// 预付费状态
    { {1, 0, 19, 1, 0, 255}, &gx_credit, (uint8_t*)&Meter_STS_Info.credit.current_credit, 0, 0, FLOAT_DT},					// 当前信用余额
    { {1, 0, 90, 7, 1, 255}, &gx_PT, (uint8_t*)&MainData.em_special.CT_multiple.PT, 0, 0, FLOAT_DT},						// 当前PT倍比
    { {1, 0, 90, 7, 2, 255}, &gx_CT, (uint8_t*)&MainData.em_special.CT_multiple.CT, 0, 0, FLOAT_DT},						// 当前CT倍比

    { {1, 0, 21, 0, 0, 255}, &gx_overpower, (uint8_t*)&Meter_STS_Info.Tamper_Config.Tamper_Config_OverPower, 0, 0, FLOAT_DT},		// 过载功率
    { {1, 0, 22, 0, 0, 255}, &gx_overcurrent, (uint8_t*)&Meter_STS_Info.Tamper_Config.Tamper_Config_OverCurrent, 0, 0, FLOAT_DT},	// 过流
    { {1, 0, 23, 0, 0, 255}, &gx_lowvolt, (uint8_t*)&Meter_STS_Info.Tamper_Config.Tamper_Config_LowVolt, 0, 0, FLOAT_DT},			// 欠压
    { {1, 0, 24, 0, 0, 255}, &gx_overvolt, (uint8_t*)&Meter_STS_Info.Tamper_Config.Tamper_Config_OverVolt, 0, 0, FLOAT_DT},			// 过压
    { {1, 0, 25, 0, 0, 255}, &gx_hightemp, (uint8_t*)&Meter_STS_Info.Tamper_Config.Tamper_Config_Hightemp, 0, 0, FLOAT_DT},			// 高温
    { {1, 0, 26, 0, 0, 255}, &gx_lowtemp, (uint8_t*)&Meter_STS_Info.Tamper_Config.Tamper_Config_Lowtemp, 0, 0, FLOAT_DT},			// 低温
    { {1, 0, 27, 0, 0, 255}, &gx_reverse_mode, (uint8_t*)&Meter_STS_Info.Tamper_Config.Tamper_Config_reverse_mode, 0, 0, UINT8_DT},	// 反向检测开关

//    { {0, 0, 97, 98, 0, 255 }, &gx_alarm, alarm_status.bytes.uc,  32, 32, BIT_STRING},   														// 告警bitstring
//    { {0, 0, 99, 98, 0, 255 }, &gx_abuse, abuse_status.bytes.uc,  32, 32,  BIT_STRING},   														// 篡改bitstring
//    { {0, 0, 96, 10, 1, 255 }, &gx_lp_status, (uint8_t *) &loadprofile_status,  0, 0, UINT32_DT},   	 										// loadprofile状态
//    { {0, 0, 96, 15, 0, 255 }, &gx_Meteroff_event_num, (uint8_t *) &his_event_num_data.meter_off_event_nums,  0, 0, UINT32_DT},     			// 关阀事件数量
//    { {0, 0, 96, 15, 1, 255 }, &gx_Tamper_incident_event_num, (uint8_t *) &his_event_num_data.tamper_incident_event_nums,  0, 0, UINT32_DT},    // 篡改事件数量


};


/************************ register类型 ***************************/
static gxRegister gx_volt_L1;				// A相电压
static gxRegister gx_volt_L2;				// B相电压
static gxRegister gx_volt_L3;				// C相电压

static gxRegister gx_current_L1;			// A相电流
static gxRegister gx_current_L2;			// B相电流
static gxRegister gx_current_L3;			// C相电流

static gxRegister gx_frequency; 			// 频率
static gxRegister gx_powerfactor;			// 功率因数
static gxRegister gx_powerfactor_L1;		// A相功率因数
static gxRegister gx_powerfactor_L2;		// B相功率因数
static gxRegister gx_powerfactor_L3;		// C相功率因数

static gxRegister gx_act_power;				// 有功瞬时功率
static gxRegister gx_act_power_L1;			// A相有功瞬时功率
static gxRegister gx_act_power_L2;			// B相有功瞬时功率
static gxRegister gx_act_power_L3;			// C相有功瞬时功率

static gxRegister gx_react_power;			// 无功瞬时功率


/***************** 有功*****************/
static gxRegister gx_act_energy;			// 有功总功
static gxRegister gx_act_energy_r1;			// 有功r1总功
static gxRegister gx_act_energy_r2;			// 有功r2总功
static gxRegister gx_act_energy_r3;			// 有功r3总功
static gxRegister gx_act_energy_r4;			// 有功r4总功
static gxRegister gx_act_energy_r5;			// 有功r5总功
static gxRegister gx_act_energy_r6;			// 有功r6总功
static gxRegister gx_act_energy_r7;			// 有功r7总功
static gxRegister gx_act_energy_r8;			// 有功r8总功

static gxRegister gx_for_act_energy;		// 正向有功总功
static gxRegister gx_for_act_energy_r1;		// 正向r1有功电能
static gxRegister gx_for_act_energy_r2;		// 正向r2有功电能
static gxRegister gx_for_act_energy_r3;		// 正向r3有功电能
static gxRegister gx_for_act_energy_r4;		// 正向r4有功电能
static gxRegister gx_for_act_energy_r5;		// 正向r5有功电能
static gxRegister gx_for_act_energy_r6;		// 正向r6有功电能
static gxRegister gx_for_act_energy_r7;		// 正向r7有功电能
static gxRegister gx_for_act_energy_r8;		// 正向r8有功电能

static gxRegister gx_reve_act_energy;		// 反向有功总功
static gxRegister gx_reve_act_energy_r1;	// 反向r1有功电能
static gxRegister gx_reve_act_energy_r2;	// 反向r2有功电能
static gxRegister gx_reve_act_energy_r3;	// 反向r3有功电能
static gxRegister gx_reve_act_energy_r4;	// 反向r4有功电能
static gxRegister gx_reve_act_energy_r5;	// 反向r5有功电能
static gxRegister gx_reve_act_energy_r6;	// 反向r6有功电能
static gxRegister gx_reve_act_energy_r7;	// 反向r7有功电能
static gxRegister gx_reve_act_energy_r8;	// 反向r8有功电能


/***************** 无功*****************/
static gxRegister gx_for_react_energy;		// 正向无功总功
static gxRegister gx_for_react_energy_r1;	// 正向r1无功电能
static gxRegister gx_for_react_energy_r2;	// 正向r2无功电能
static gxRegister gx_for_react_energy_r3;	// 正向r3无功电能
static gxRegister gx_for_react_energy_r4;	// 正向r4无功电能
static gxRegister gx_for_react_energy_r5;	// 正向r5无功电能
static gxRegister gx_for_react_energy_r6;	// 正向r6无功电能
static gxRegister gx_for_react_energy_r7;	// 正向r7无功电能
static gxRegister gx_for_react_energy_r8;	// 正向r8无功电能

static gxRegister gx_reve_react_energy;		// 反向无功总功
static gxRegister gx_reve_react_energy_r1;	// 反向r1无功电能
static gxRegister gx_reve_react_energy_r2;	// 反向r2无功电能
static gxRegister gx_reve_react_energy_r3;	// 反向r3无功电能
static gxRegister gx_reve_react_energy_r4;	// 反向r4无功电能
static gxRegister gx_reve_react_energy_r5;	// 反向r5无功电能
static gxRegister gx_reve_react_energy_r6;	// 反向r6无功电能
static gxRegister gx_reve_react_energy_r7;	// 反向r7无功电能
static gxRegister gx_reve_react_energy_r8;	// 反向r8无功电能

// 第一象限
static gxRegister gx_energy_QI;
static gxRegister gx_energy_QI_r1;
static gxRegister gx_energy_QI_r2;
static gxRegister gx_energy_QI_r3;
static gxRegister gx_energy_QI_r4;
static gxRegister gx_energy_QI_r5;
static gxRegister gx_energy_QI_r6;
static gxRegister gx_energy_QI_r7;
static gxRegister gx_energy_QI_r8;

// 第二象限
static gxRegister gx_energy_QII;
static gxRegister gx_energy_QII_r1;
static gxRegister gx_energy_QII_r2;
static gxRegister gx_energy_QII_r3;
static gxRegister gx_energy_QII_r4;
static gxRegister gx_energy_QII_r5;
static gxRegister gx_energy_QII_r6;
static gxRegister gx_energy_QII_r7;
static gxRegister gx_energy_QII_r8;

// 第三象限
static gxRegister gx_energy_QIII;
static gxRegister gx_energy_QIII_r1;
static gxRegister gx_energy_QIII_r2;
static gxRegister gx_energy_QIII_r3;
static gxRegister gx_energy_QIII_r4;
static gxRegister gx_energy_QIII_r5;
static gxRegister gx_energy_QIII_r6;
static gxRegister gx_energy_QIII_r7;
static gxRegister gx_energy_QIII_r8;

// 第四象限
static gxRegister gx_energy_QIV;
static gxRegister gx_energy_QIV_r1;
static gxRegister gx_energy_QIV_r2;
static gxRegister gx_energy_QIV_r3;
static gxRegister gx_energy_QIV_r4;
static gxRegister gx_energy_QIV_r5;
static gxRegister gx_energy_QIV_r6;
static gxRegister gx_energy_QIV_r7;
static gxRegister gx_energy_QIV_r8;

// register类型的初始化数组
const Init_register_object_t register_object_arr[] =
{
    // 电压
    {{1, 0, 32, 7, 0, 255}, &gx_volt_L1, (uint8_t*)&EM_Read_Module.Volt[E_PHS_A], UINT32_DT, DLMS_UNIT_VOLTAGE, -2},	// A相
    {{1, 0, 52, 7, 0, 255}, &gx_volt_L2, (uint8_t*)&EM_Read_Module.Volt[E_PHS_B], UINT32_DT, DLMS_UNIT_VOLTAGE, -2},	// B相
    {{1, 0, 72, 7, 0, 255}, &gx_volt_L3, (uint8_t*)&EM_Read_Module.Volt[E_PHS_C], UINT32_DT, DLMS_UNIT_VOLTAGE, -2},	// C相

    // 电流
    {{1, 0, 31, 7, 0, 255}, &gx_current_L1, (uint8_t*)&EM_Read_Module.Current[E_PHS_A], UINT32_DT, DLMS_UNIT_CURRENT, -3},	// A相
    {{1, 0, 51, 7, 0, 255}, &gx_current_L2, (uint8_t*)&EM_Read_Module.Current[E_PHS_A], UINT32_DT, DLMS_UNIT_CURRENT, -3},	// B相
    {{1, 0, 71, 7, 0, 255}, &gx_current_L3, (uint8_t*)&EM_Read_Module.Current[E_PHS_A], UINT32_DT, DLMS_UNIT_CURRENT, -3},	// C相

    // 频率
    {{1, 0, 14, 7, 0, 255}, &gx_frequency, (uint8_t*)&EM_Read_Module.Freq[E_PHS_ALL], UINT32_DT, DLMS_UNIT_FREQUENCY, -2},

    // 功率因数
    {{1, 0, 13, 7, 0, 255}, &gx_powerfactor, (uint8_t*)&EM_Read_Module.PF[E_PHS_ALL], INT32_DT, DLMS_UNIT_NONE, -3},	// 合相
    {{1, 0, 33, 7, 0, 255}, &gx_powerfactor_L1, (uint8_t*)&EM_Read_Module.PF[E_PHS_A], INT32_DT, DLMS_UNIT_NONE, -3},	// A相
    {{1, 0, 53, 7, 0, 255}, &gx_powerfactor_L2, (uint8_t*)&EM_Read_Module.PF[E_PHS_B], INT32_DT, DLMS_UNIT_NONE, -3},	// B相
    {{1, 0, 73, 7, 0, 255}, &gx_powerfactor_L3, (uint8_t*)&EM_Read_Module.PF[E_PHS_C], INT32_DT, DLMS_UNIT_NONE, -3},	// C相

    // 有功功率
    {{1, 0, 15, 7, 0, 255}, &gx_act_power, (uint8_t*)&EM_Read_Module.EnergyP[E_PHS_ALL], INT32_DT, DLMS_UNIT_ACTIVE_POWER, -2},		// 合相
    {{1, 0, 35, 7, 0, 255}, &gx_act_power_L1, (uint8_t*)&EM_Read_Module.EnergyP[E_PHS_A], INT32_DT, DLMS_UNIT_ACTIVE_POWER, -2},	// A相
    {{1, 0, 55, 7, 0, 255}, &gx_act_power_L2, (uint8_t*)&EM_Read_Module.EnergyP[E_PHS_B], INT32_DT, DLMS_UNIT_ACTIVE_POWER, -2},    // B相
    {{1, 0, 75, 7, 0, 255}, &gx_act_power_L3, (uint8_t*)&EM_Read_Module.EnergyP[E_PHS_C], INT32_DT, DLMS_UNIT_ACTIVE_POWER, -2},    // C相

    // 无功功率
    {{1, 0, 3, 7, 0, 255}, &gx_react_power, (uint8_t*)&EM_Read_Module.EnergyQ[E_PHS_ALL], INT32_DT, DLMS_UNIT_REACTIVE_POWER, -2},		// 合相

    // 有功
    {{1, 0, 15, 8, 0, 255}, &gx_act_energy, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_total, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},								// 正向有功总功
    {{1, 0, 15, 8, 1, 255}, &gx_act_energy_r1, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_1], UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},		// 正向r1有功电能
    {{1, 0, 15, 8, 2, 255}, &gx_act_energy_r2, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_2], UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},		// 正向r2有功电能
    {{1, 0, 15, 8, 3, 255}, &gx_act_energy_r3, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_3], UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},		// 正向r3有功电能
    {{1, 0, 15, 8, 4, 255}, &gx_act_energy_r4, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_4], UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},		// 正向r4有功电能
    {{1, 0, 15, 8, 5, 255}, &gx_act_energy_r5, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_5], UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},		// 正向r1有功电能
    {{1, 0, 15, 8, 6, 255}, &gx_act_energy_r6, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_6], UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},		// 正向r2有功电能
    {{1, 0, 15, 8, 7, 255}, &gx_act_energy_r7, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_7], UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},		// 正向r3有功电能
    {{1, 0, 15, 8, 8, 255}, &gx_act_energy_r8, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_total_tariff[E_Tariff_8], UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},		// 正向r4有功电能

    {{1, 0, 1, 8, 0, 255}, &gx_for_act_energy, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL.Imp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},							// 正向有功总功
    {{1, 0, 1, 8, 1, 255}, &gx_for_act_energy_r1, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_1].Imp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 正向r1有功电能
    {{1, 0, 1, 8, 2, 255}, &gx_for_act_energy_r2, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_2].Imp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 正向r2有功电能
    {{1, 0, 1, 8, 3, 255}, &gx_for_act_energy_r3, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_3].Imp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 正向r3有功电能
    {{1, 0, 1, 8, 4, 255}, &gx_for_act_energy_r4, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_4].Imp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 正向r4有功电能
    {{1, 0, 1, 8, 5, 255}, &gx_for_act_energy_r5, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_5].Imp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 正向r5有功电能
    {{1, 0, 1, 8, 6, 255}, &gx_for_act_energy_r6, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_6].Imp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 正向r6有功电能
    {{1, 0, 1, 8, 7, 255}, &gx_for_act_energy_r7, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_7].Imp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 正向r7有功电能
    {{1, 0, 1, 8, 8, 255}, &gx_for_act_energy_r8, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_8].Imp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 正向r8有功电能

    {{1, 0, 2, 8, 0, 255}, &gx_reve_act_energy, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL.Exp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},						// 反向有功总功},
    {{1, 0, 2, 8, 1, 255}, &gx_reve_act_energy_r1, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_1].Exp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 反向r1有功电能},
    {{1, 0, 2, 8, 2, 255}, &gx_reve_act_energy_r2, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_2].Exp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 反向r2有功电能},
    {{1, 0, 2, 8, 3, 255}, &gx_reve_act_energy_r3, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_3].Exp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 反向r3有功电能},
    {{1, 0, 2, 8, 4, 255}, &gx_reve_act_energy_r4, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_4].Exp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 反向r4有功电能},
    {{1, 0, 2, 8, 5, 255}, &gx_reve_act_energy_r5, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_5].Exp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 反向r5有功电能},
    {{1, 0, 2, 8, 6, 255}, &gx_reve_act_energy_r6, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_6].Exp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 反向r6有功电能},
    {{1, 0, 2, 8, 7, 255}, &gx_reve_act_energy_r7, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_7].Exp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 反向r7有功电能},
    {{1, 0, 2, 8, 8, 255}, &gx_reve_act_energy_r8, (uint8_t*)&EM_Read_Module.Energy_Active.Energy_ALL_Tariff[E_Tariff_8].Exp, UINT32_DT, DLMS_UNIT_ACTIVE_ENERGY, -3},	// 反向r8有功电能},

    // 无功
    {{1, 0, 3, 8, 0, 255}, &gx_for_react_energy, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total_all.Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},				// 正向无功总功
    {{1, 0, 3, 8, 1, 255}, &gx_for_react_energy_r1, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_1].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 正向r1无功电能
    {{1, 0, 3, 8, 2, 255}, &gx_for_react_energy_r2, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_2].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 正向r2无功电能
    {{1, 0, 3, 8, 3, 255}, &gx_for_react_energy_r3, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_3].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 正向r3无功电能
    {{1, 0, 3, 8, 4, 255}, &gx_for_react_energy_r4, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_4].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 正向r4无功电能
    {{1, 0, 3, 8, 5, 255}, &gx_for_react_energy_r5, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_5].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 正向r5无功电能
    {{1, 0, 3, 8, 6, 255}, &gx_for_react_energy_r6, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_6].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 正向r6无功电能
    {{1, 0, 3, 8, 7, 255}, &gx_for_react_energy_r7, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_7].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 正向r7无功电能
    {{1, 0, 3, 8, 8, 255}, &gx_for_react_energy_r8, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_8].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 正向r8无功电能

    {{1, 0, 4, 8, 0, 255}, &gx_reve_react_energy, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total_all.Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},			// 反向无功总功},
    {{1, 0, 4, 8, 1, 255}, &gx_reve_react_energy_r1, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_1].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3}, // 反向r1无功电能},
    {{1, 0, 4, 8, 2, 255}, &gx_reve_react_energy_r2, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_2].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3}, // 反向r2无功电能},
    {{1, 0, 4, 8, 3, 255}, &gx_reve_react_energy_r3, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_3].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3}, // 反向r3无功电能},
    {{1, 0, 4, 8, 4, 255}, &gx_reve_react_energy_r4, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_4].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3}, // 反向r4无功电能},
    {{1, 0, 4, 8, 5, 255}, &gx_reve_react_energy_r5, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_5].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3}, // 反向r5无功电能},
    {{1, 0, 4, 8, 6, 255}, &gx_reve_react_energy_r6, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_6].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3}, // 反向r6无功电能},
    {{1, 0, 4, 8, 7, 255}, &gx_reve_react_energy_r7, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_7].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3}, // 反向r7无功电能},
    {{1, 0, 4, 8, 8, 255}, &gx_reve_react_energy_r8, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_total[E_Tariff_8].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3}, // 反向r8无功电能},

    {{1, 0, 5, 8, 0, 255}, &gx_energy_QI, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_I].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},								// 第一象限正向无功总功
    {{1, 0, 5, 8, 1, 255}, &gx_energy_QI_r1, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_I].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第一象限r1正向无功总功
    {{1, 0, 5, 8, 2, 255}, &gx_energy_QI_r2, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_I].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第一象限r2正向无功总功
    {{1, 0, 5, 8, 3, 255}, &gx_energy_QI_r3, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_I].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第一象限r3正向无功总功
    {{1, 0, 5, 8, 4, 255}, &gx_energy_QI_r4, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_4].Energy[E_Q_I].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第一象限r4正向无功总功
    {{1, 0, 5, 8, 5, 255}, &gx_energy_QI_r5, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_5].Energy[E_Q_I].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第一象限r5正向无功总功
    {{1, 0, 5, 8, 6, 255}, &gx_energy_QI_r6, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_6].Energy[E_Q_I].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第一象限r6正向无功总功
    {{1, 0, 5, 8, 7, 255}, &gx_energy_QI_r7, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_7].Energy[E_Q_I].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第一象限r7正向无功总功
    {{1, 0, 5, 8, 8, 255}, &gx_energy_QI_r8, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_8].Energy[E_Q_I].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第一象限r8正向无功总功

    {{1, 0, 6, 8, 0, 255}, &gx_energy_QII, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_II].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},								// 第二象限正向无功总功
    {{1, 0, 6, 8, 1, 255}, &gx_energy_QII_r1, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_II].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第二象限r1正向无功总功
    {{1, 0, 6, 8, 2, 255}, &gx_energy_QII_r2, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_II].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第二象限r2正向无功总功
    {{1, 0, 6, 8, 3, 255}, &gx_energy_QII_r3, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_II].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第二象限r3正向无功总功
    {{1, 0, 6, 8, 4, 255}, &gx_energy_QII_r4, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_4].Energy[E_Q_II].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第二象限r4正向无功总功
    {{1, 0, 6, 8, 5, 255}, &gx_energy_QII_r5, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_5].Energy[E_Q_II].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第二象限r5正向无功总功
    {{1, 0, 6, 8, 6, 255}, &gx_energy_QII_r6, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_6].Energy[E_Q_II].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第二象限r6正向无功总功
    {{1, 0, 6, 8, 7, 255}, &gx_energy_QII_r7, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_7].Energy[E_Q_II].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第二象限r7正向无功总功
    {{1, 0, 6, 8, 8, 255}, &gx_energy_QII_r8, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_8].Energy[E_Q_II].Imp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第二象限r8正向无功总功

    {{1, 0, 7, 8, 0, 255}, &gx_energy_QIII, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_III].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},							// 第三象限正向无功总功
    {{1, 0, 7, 8, 1, 255}, &gx_energy_QIII_r1, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_III].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 第三象限r1正向无功总功
    {{1, 0, 7, 8, 2, 255}, &gx_energy_QIII_r2, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_III].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 第三象限r2正向无功总功
    {{1, 0, 7, 8, 3, 255}, &gx_energy_QIII_r3, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_III].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 第三象限r3正向无功总功
    {{1, 0, 7, 8, 4, 255}, &gx_energy_QIII_r4, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_4].Energy[E_Q_III].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 第三象限r4正向无功总功
    {{1, 0, 7, 8, 5, 255}, &gx_energy_QIII_r5, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_5].Energy[E_Q_III].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 第三象限r5正向无功总功
    {{1, 0, 7, 8, 6, 255}, &gx_energy_QIII_r6, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_6].Energy[E_Q_III].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 第三象限r6正向无功总功
    {{1, 0, 7, 8, 7, 255}, &gx_energy_QIII_r7, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_7].Energy[E_Q_III].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 第三象限r7正向无功总功
    {{1, 0, 7, 8, 8, 255}, &gx_energy_QIII_r8, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_8].Energy[E_Q_III].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},	// 第三象限r8正向无功总功

    {{1, 0, 8, 8, 0, 255}, &gx_energy_QIV, (uint8_t*)&EM_Read_Module.Energy_Reactive.Energy_ALL[E_Q_IV].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},								// 第四象限正向无功总功
    {{1, 0, 8, 8, 1, 255}, &gx_energy_QIV_r1, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_1].Energy[E_Q_IV].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第四象限r1正向无功总功
    {{1, 0, 8, 8, 2, 255}, &gx_energy_QIV_r2, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_2].Energy[E_Q_IV].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第四象限r2正向无功总功
    {{1, 0, 8, 8, 3, 255}, &gx_energy_QIV_r3, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_3].Energy[E_Q_IV].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第四象限r3正向无功总功
    {{1, 0, 8, 8, 4, 255}, &gx_energy_QIV_r4, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_4].Energy[E_Q_IV].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第四象限r4正向无功总功
    {{1, 0, 8, 8, 5, 255}, &gx_energy_QIV_r5, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_5].Energy[E_Q_IV].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第四象限r5正向无功总功
    {{1, 0, 8, 8, 6, 255}, &gx_energy_QIV_r6, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_6].Energy[E_Q_IV].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第四象限r6正向无功总功
    {{1, 0, 8, 8, 7, 255}, &gx_energy_QIV_r7, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_7].Energy[E_Q_IV].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第四象限r7正向无功总功
    {{1, 0, 8, 8, 8, 255}, &gx_energy_QIV_r8, (uint8_t*)&EM_Read_Module.Energy_Reactive.TariffEnergy[E_Tariff_8].Energy[E_Q_IV].Exp, UINT32_DT, DLMS_UNIT_REACTIVE_ENERGY, -3},		// 第四象限r8正向无功总功

};


// loadprofile 类型 日志数据
/******************************* 事件 日志  ****************************************/
gxProfileGeneric loadpf_upcover_open_event;		// 上盖开盖事件的loadprofile
gxProfileGeneric loadpf_upcover_close_event;	// 上盖关盖事件的loadprofile
gxProfileGeneric loadpf_termcover_open_event;	// 终端盖开盖事件的loadprofile
gxProfileGeneric loadpf_termcover_close_event;  // 终端盖关盖事件的loadprofile
gxProfileGeneric loadpf_commcover_open_event;	// 通讯模块盖开盖事件的loadprofile
gxProfileGeneric loadpf_commcover_close_event;	// 通讯模块盖关盖事件的loadprofile
gxProfileGeneric loadpf_power_up_event;			// 上电事件的loadprofile
gxProfileGeneric loadpf_power_down_event;		// 掉电事件的loadprofile
gxProfileGeneric loadpf_bat_low_event;			// 电池欠压的loadprofile
gxProfileGeneric loadpf_magnetic_event;			// 磁检测的loadprofile
gxProfileGeneric loadpf_bypass_event;			// 旁路的loadprofile
gxProfileGeneric loadpf_ic_event;				// 刷卡的loadprofile

gxProfileGeneric loadpf_overpower_event;		// 过载的loadprofile
gxProfileGeneric loadpf_overcurrent_event;		// 过流的loadprofile
gxProfileGeneric loadpf_overvolt_event;			// 过压的loadprofile
gxProfileGeneric loadpf_lowvolt_event;			// 欠压的loadprofile
gxProfileGeneric loadpf_reverse_event;			// 反向的loadprofile
gxProfileGeneric loadpf_missphase_event;		// 缺相的loadprofile
gxProfileGeneric loadpf_errphase_event;			// 错误相位连接的loadprofile
gxProfileGeneric loadpf_hightemp_event;			// 高温的loadprofile
gxProfileGeneric loadpf_lowtemp_event;			// 低温的loadprofile
gxProfileGeneric loadpf_neutralerr_event;		// 掉零线的loadprofile






// 日志类型的初始化数组
Init_loadprofile_event_object_t lp_event_object_arr[] =
{
    // 上盖开盖日志
    {{0, 0, 99, 98, 1, 255}, &loadpf_upcover_open_event, &event_num_index.meter_up_open_cover.event_num},
    // 上盖关盖日志
    {{0, 0, 99, 98, 2, 255}, &loadpf_upcover_close_event, &event_num_index.meter_up_close_cover.event_num},
    // 终端盖开盖日志
    {{0, 0, 99, 98, 3, 255}, &loadpf_termcover_open_event, &event_num_index.meter_terminal_open_cover.event_num},
    // 终端盖关盖日志
    {{0, 0, 99, 98, 4, 255}, &loadpf_termcover_close_event, &event_num_index.meter_terminal_close_cover.event_num},
    // 通讯盖开盖日志
    {{0, 0, 99, 98, 5, 255}, &loadpf_commcover_open_event, &event_num_index.meter_communicate_open_cover.event_num},
    // 通讯盖关盖日志
    {{0, 0, 99, 98, 6, 255}, &loadpf_commcover_close_event, &event_num_index.meter_communicate_close_cover.event_num},
    // 上电日志
    {{0, 0, 99, 98, 7, 255}, &loadpf_power_up_event, &event_num_index.meter_power_up.event_num},
    // 掉电日志
    {{0, 0, 99, 98, 8, 255}, &loadpf_power_down_event, &event_num_index.meter_power_down.event_num},
    // 电池欠压日志
    {{0, 0, 99, 98, 9, 255}, &loadpf_bat_low_event, &event_num_index.meter_bat_low.event_num},
    // 磁检测日志
    {{0, 0, 99, 98, 10, 255}, &loadpf_magnetic_event, &event_num_index.meter_magnetic.event_num},
    // 旁路日志
    {{0, 0, 99, 98, 11, 255}, &loadpf_bypass_event, &event_num_index.meter_bypass.event_num},
    // IC刷卡日志
    {{0, 0, 99, 98, 12, 255}, &loadpf_ic_event, &event_num_index.meter_ic.event_num},

    // 过载日志
    {{0, 0, 99, 98, 13, 255}, &loadpf_overpower_event, &event_num_index.meter_over_power.event_num},
    // 过流日志
    {{0, 0, 99, 98, 14, 255}, &loadpf_overcurrent_event, &event_num_index.meter_over_current.event_num},
    // 过压日志
    {{0, 0, 99, 98, 15, 255}, &loadpf_overvolt_event, &event_num_index.meter_over_volt.event_num},
    // 欠压日志
    {{0, 0, 99, 98, 16, 255}, &loadpf_lowvolt_event, &event_num_index.meter_low_volt.event_num},
    // 反向日志
    {{0, 0, 99, 98, 17, 255}, &loadpf_reverse_event, &event_num_index.meter_reverse.event_num},
    // 缺相日志
    {{0, 0, 99, 98, 18, 255}, &loadpf_missphase_event, &event_num_index.meter_missphase.event_num},
    // 错误相位连接日志
    {{0, 0, 99, 98, 19, 255}, &loadpf_errphase_event, &event_num_index.meter_errphase.event_num},
    // 高温日志
    {{0, 0, 99, 98, 20, 255}, &loadpf_hightemp_event, &event_num_index.meter_hightemp.event_num},
    // 低温日志
    {{0, 0, 99, 98, 21, 255}, &loadpf_lowtemp_event, &event_num_index.meter_lowtemp.event_num},
    // 掉零线日志
    {{0, 0, 99, 98, 22, 255}, &loadpf_neutralerr_event, &event_num_index.meter_neutralerr.event_num},
};


// 最大需量
gxDemandRegister demandRegister_foract_all;				// 本月总正向有功功率需量
gxDemandRegister demandRegister_foract_r1;  			// 本月r1正向有功功率需量
gxDemandRegister demandRegister_foract_r2;  			// 本月r2正向有功功率需量
gxDemandRegister demandRegister_foract_r3;  			// 本月r3正向有功功率需量
gxDemandRegister demandRegister_foract_r4;  			// 本月r4正向有功功率需量
gxDemandRegister demandRegister_foract_r5;  			// 本月r5正向有功功率需量
gxDemandRegister demandRegister_foract_r6;  			// 本月r6正向有功功率需量
gxDemandRegister demandRegister_foract_r7;  			// 本月r7正向有功功率需量
gxDemandRegister demandRegister_foract_r8;  			// 本月r8正向有功功率需量

gxDemandRegister demandRegister_reveact_all; 			// 本月总反向有功功率需量
gxDemandRegister demandRegister_reveact_r1;  			// 本月r1反向有功功率需量
gxDemandRegister demandRegister_reveact_r2;  			// 本月r2反向有功功率需量
gxDemandRegister demandRegister_reveact_r3;  			// 本月r3反向有功功率需量
gxDemandRegister demandRegister_reveact_r4;  			// 本月r4反向有功功率需量
gxDemandRegister demandRegister_reveact_r5;  			// 本月r5反向有功功率需量
gxDemandRegister demandRegister_reveact_r6;  			// 本月r6反向有功功率需量
gxDemandRegister demandRegister_reveact_r7;  			// 本月r7反向有功功率需量
gxDemandRegister demandRegister_reveact_r8;  			// 本月r8反向有功功率需量

gxDemandRegister demandRegister_forreact_all;			// 本月总正向无功功率需量
gxDemandRegister demandRegister_forreact_r1;  			// 本月r1正向无功功率需量
gxDemandRegister demandRegister_forreact_r2;  			// 本月r2正向无功功率需量
gxDemandRegister demandRegister_forreact_r3;  			// 本月r3正向无功功率需量
gxDemandRegister demandRegister_forreact_r4;  			// 本月r4正向无功功率需量
gxDemandRegister demandRegister_forreact_r5;  			// 本月r5正向无功功率需量
gxDemandRegister demandRegister_forreact_r6;  			// 本月r6正向无功功率需量
gxDemandRegister demandRegister_forreact_r7;  			// 本月r7正向无功功率需量
gxDemandRegister demandRegister_forreact_r8;  			// 本月r8正向无功功率需量

gxDemandRegister demandRegister_revereact_all; 			// 本月总反向无功功率需量
gxDemandRegister demandRegister_revereact_r1;  			// 本月r1反向无功功率需量
gxDemandRegister demandRegister_revereact_r2;  			// 本月r2反向无功功率需量
gxDemandRegister demandRegister_revereact_r3;  			// 本月r3反向无功功率需量
gxDemandRegister demandRegister_revereact_r4;  			// 本月r4反向无功功率需量
gxDemandRegister demandRegister_revereact_r5;  			// 本月r5反向无功功率需量
gxDemandRegister demandRegister_revereact_r6;  			// 本月r6反向无功功率需量
gxDemandRegister demandRegister_revereact_r7;  			// 本月r7反向无功功率需量
gxDemandRegister demandRegister_revereact_r8;  			// 本月r8反向无功功率需量

Demand_register_object_t demand_reg_obj[] =
{
    // 本月总正向有功功率需量
    { {1, 0, 1, 6, 0, 255}, &demandRegister_foract_all, &demand_record.active_for.power_data.power, &demand_record.active_for.power_data},
    // 本月r1正向有功功率需量
    { {1, 0, 1, 6, 1, 255}, &demandRegister_foract_r1, &demand_record.active_for.power_data_r1.power, &demand_record.active_for.power_data_r1},
    // 本月r2正向有功功率需量
    { {1, 0, 1, 6, 2, 255}, &demandRegister_foract_r2, &demand_record.active_for.power_data_r2.power, &demand_record.active_for.power_data_r2},
    // 本月r3正向有功功率需量
    { {1, 0, 1, 6, 3, 255}, &demandRegister_foract_r3, &demand_record.active_for.power_data_r3.power, &demand_record.active_for.power_data_r3},
    // 本月r4正向有功功率需量
    { {1, 0, 1, 6, 4, 255}, &demandRegister_foract_r4, &demand_record.active_for.power_data_r4.power, &demand_record.active_for.power_data_r4},
    // 本月r5正向有功功率需量
    { {1, 0, 1, 6, 5, 255}, &demandRegister_foract_r5, &demand_record.active_for.power_data_r5.power, &demand_record.active_for.power_data_r5},
    // 本月r6正向有功功率需量
    { {1, 0, 1, 6, 6, 255}, &demandRegister_foract_r6, &demand_record.active_for.power_data_r6.power, &demand_record.active_for.power_data_r6},
    // 本月r7正向有功功率需量
    { {1, 0, 1, 6, 7, 255}, &demandRegister_foract_r7, &demand_record.active_for.power_data_r7.power, &demand_record.active_for.power_data_r7},
    // 本月r8正向有功功率需量
    { {1, 0, 1, 6, 8, 255}, &demandRegister_foract_r8, &demand_record.active_for.power_data_r8.power, &demand_record.active_for.power_data_r8},

    // 本月总反向有功功率需量
    { {1, 0, 2, 6, 0, 255}, &demandRegister_reveact_all, &demand_record.active_reve.power_data.power, &demand_record.active_reve.power_data},
    // 本月r1反向有功功率需量
    { {1, 0, 2, 6, 1, 255}, &demandRegister_reveact_r1, &demand_record.active_reve.power_data_r1.power, &demand_record.active_reve.power_data_r1},
    // 本月r2反向有功功率需量
    { {1, 0, 2, 6, 2, 255}, &demandRegister_reveact_r2, &demand_record.active_reve.power_data_r2.power, &demand_record.active_reve.power_data_r2},
    // 本月r3反向有功功率需量
    { {1, 0, 2, 6, 3, 255}, &demandRegister_reveact_r3, &demand_record.active_reve.power_data_r3.power, &demand_record.active_reve.power_data_r3},
    // 本月r4反向有功功率需量
    { {1, 0, 2, 6, 4, 255}, &demandRegister_reveact_r4, &demand_record.active_reve.power_data_r4.power, &demand_record.active_reve.power_data_r4},
    // 本月r5反向有功功率需量
    { {1, 0, 2, 6, 5, 255}, &demandRegister_reveact_r5, &demand_record.active_reve.power_data_r5.power, &demand_record.active_reve.power_data_r5},
    // 本月r6反向有功功率需量
    { {1, 0, 2, 6, 6, 255}, &demandRegister_reveact_r6, &demand_record.active_reve.power_data_r6.power, &demand_record.active_reve.power_data_r6},
    // 本月r7反向有功功率需量
    { {1, 0, 2, 6, 7, 255}, &demandRegister_reveact_r7, &demand_record.active_reve.power_data_r7.power, &demand_record.active_reve.power_data_r7},
    // 本月r8反向有功功率需量
    { {1, 0, 2, 6, 8, 255}, &demandRegister_reveact_r8, &demand_record.active_reve.power_data_r8.power, &demand_record.active_reve.power_data_r8},

    // 本月总正向无功功率需量
    { {1, 0, 3, 6, 0, 255}, &demandRegister_forreact_all, &demand_record.reactive_for.power_data.power, &demand_record.reactive_for.power_data},
    // 本月r1正向无功功率需量
    { {1, 0, 3, 6, 1, 255}, &demandRegister_forreact_r1, &demand_record.reactive_for.power_data_r1.power, &demand_record.reactive_for.power_data_r1},
    // 本月r2正向无功功率需量
    { {1, 0, 3, 6, 2, 255}, &demandRegister_forreact_r2, &demand_record.reactive_for.power_data_r2.power, &demand_record.reactive_for.power_data_r2},
    // 本月r3正向无功功率需量
    { {1, 0, 3, 6, 3, 255}, &demandRegister_forreact_r3, &demand_record.reactive_for.power_data_r3.power, &demand_record.reactive_for.power_data_r3},
    // 本月r4正向无功功率需量
    { {1, 0, 3, 6, 4, 255}, &demandRegister_forreact_r4, &demand_record.reactive_for.power_data_r4.power, &demand_record.reactive_for.power_data_r4},
    // 本月r5正向无功功率需量
    { {1, 0, 3, 6, 5, 255}, &demandRegister_forreact_r5, &demand_record.reactive_for.power_data_r5.power, &demand_record.reactive_for.power_data_r5},
    // 本月r6正向无功功率需量
    { {1, 0, 3, 6, 6, 255}, &demandRegister_forreact_r6, &demand_record.reactive_for.power_data_r6.power, &demand_record.reactive_for.power_data_r6},
    // 本月r7正向无功功率需量
    { {1, 0, 3, 6, 7, 255}, &demandRegister_forreact_r7, &demand_record.reactive_for.power_data_r7.power, &demand_record.reactive_for.power_data_r7},
    // 本月r8正向无功功率需量
    { {1, 0, 3, 6, 8, 255}, &demandRegister_forreact_r8, &demand_record.reactive_for.power_data_r8.power, &demand_record.reactive_for.power_data_r8},

    // 本月总反向无功功率需量
    { {1, 0, 4, 6, 0, 255}, &demandRegister_revereact_all, &demand_record.reactive_reve.power_data.power, &demand_record.reactive_reve.power_data},
    // 本月r1反向无功功率需量
    { {1, 0, 4, 6, 1, 255}, &demandRegister_revereact_r1, &demand_record.reactive_reve.power_data_r1.power, &demand_record.reactive_reve.power_data_r1},
    // 本月r2反向无功功率需量
    { {1, 0, 4, 6, 2, 255}, &demandRegister_revereact_r2, &demand_record.reactive_reve.power_data_r2.power, &demand_record.reactive_reve.power_data_r2},
    // 本月r3反向无功功率需量
    { {1, 0, 4, 6, 3, 255}, &demandRegister_revereact_r3, &demand_record.reactive_reve.power_data_r3.power, &demand_record.reactive_reve.power_data_r3},
    // 本月r4反向无功功率需量
    { {1, 0, 4, 6, 4, 255}, &demandRegister_revereact_r4, &demand_record.reactive_reve.power_data_r4.power, &demand_record.reactive_reve.power_data_r4},
    // 本月r5反向无功功率需量
    { {1, 0, 4, 6, 5, 255}, &demandRegister_revereact_r5, &demand_record.reactive_reve.power_data_r5.power, &demand_record.reactive_reve.power_data_r5},
    // 本月r6反向无功功率需量
    { {1, 0, 4, 6, 6, 255}, &demandRegister_revereact_r6, &demand_record.reactive_reve.power_data_r6.power, &demand_record.reactive_reve.power_data_r6},
    // 本月r7反向无功功率需量
    { {1, 0, 4, 6, 7, 255}, &demandRegister_revereact_r7, &demand_record.reactive_reve.power_data_r7.power, &demand_record.reactive_reve.power_data_r7},
    // 本月r8反向无功功率需量
    { {1, 0, 4, 6, 8, 255}, &demandRegister_revereact_r8, &demand_record.reactive_reve.power_data_r8.power, &demand_record.reactive_reve.power_data_r8},

};


// loadprofile 类型 历史数据
gxProfileGeneric loadpf_data; 	 // loadprofile 的数据
gxProfileGeneric loadpf_hisdata; // 历史数据profile

gxActivityCalendar activityCalendar; // 费率
gxScriptTable powerlimitScriptTable;// 脚本

static gxIecHdlcSetup hdlc;
// DLMS Token的充值
gxTokenGateway gxtoken;
// 清除电表所有数据的脚本
static gxScriptTable scriptTableGlobalMeterReset;
// 清除电表计量数据的脚本
static gxScriptTable scriptTableGlobalEMReset;
// 清除电表最大需量的脚本
static gxScriptTable scriptTableGlobalMaxdemandReset;
// 清除电表Biiling的脚本
static gxScriptTable scriptTableGlobalBillingReset;
// 清除电表事件的脚本
static gxScriptTable scriptTableGlobalEventReset;
// 清除电表loadprofile的脚本
static gxScriptTable scriptTableGlobalLoadprofileReset;
// 清除电表STS tid的脚本
static gxScriptTable scriptTableGlobalTIDReset;

//Don't use clock as a name. Some compilers are using clock as reserved word.
// 以后要增加的项目
//gxPushSetup errRegister_pushSetup; // 错误寄存器的setup
//gxPushSetup	hisdata_pushSetup; // 历史数据的setup
//gxPushSetup	lp_pushSetup; // loadprofile数据的setup


static gxObject *ALL_OBJECTS[] =
{
    BASE(association),
    BASE(clock1),
    // data object
    BASE(gx_ldn), BASE(gx_mfn), BASE(gx_dev_type), BASE(gx_relay_state), BASE(gx_Meter_Id),
    BASE(gx_bat), BASE(eventcode), BASE(currentlyActiveTariff),
    BASE(gx_prepaymode), BASE(gx_credit),
    BASE(gx_overpower), BASE(gx_overcurrent), BASE(gx_lowvolt), BASE(gx_overvolt),
    BASE(gx_hightemp), BASE(gx_lowtemp), BASE(gx_reverse_mode),
	BASE(gx_CT), BASE(gx_PT),
	
    // register object
    // 瞬时值
    BASE(gx_volt_L1), BASE(gx_volt_L2), BASE(gx_volt_L3),
    BASE(gx_current_L1), BASE(gx_current_L2), BASE(gx_current_L3),

    BASE(gx_frequency),
    BASE(gx_powerfactor), BASE(gx_powerfactor_L1), BASE(gx_powerfactor_L2), BASE(gx_powerfactor_L3),
    BASE(gx_act_power), BASE(gx_act_power_L1), BASE(gx_act_power_L2), BASE(gx_act_power_L3),
    BASE(gx_react_power),

    // 总功相关
    // 有功
    BASE(gx_act_energy),
    BASE(gx_act_energy_r1), BASE(gx_act_energy_r2), BASE(gx_act_energy_r3), BASE(gx_act_energy_r4),
    BASE(gx_act_energy_r5), BASE(gx_act_energy_r6), BASE(gx_act_energy_r7), BASE(gx_act_energy_r8),

    BASE(gx_for_act_energy),
    BASE(gx_for_act_energy_r1), BASE(gx_for_act_energy_r2), BASE(gx_for_act_energy_r3), BASE(gx_for_act_energy_r4),
    BASE(gx_for_act_energy_r5), BASE(gx_for_act_energy_r6), BASE(gx_for_act_energy_r7), BASE(gx_for_act_energy_r8),

    BASE(gx_reve_act_energy),
    BASE(gx_reve_act_energy_r1), BASE(gx_reve_act_energy_r2), BASE(gx_reve_act_energy_r3), BASE(gx_reve_act_energy_r4),
    BASE(gx_reve_act_energy_r5), BASE(gx_reve_act_energy_r6), BASE(gx_reve_act_energy_r7), BASE(gx_reve_act_energy_r8),
    // 无功
    BASE(gx_for_react_energy),
    BASE(gx_for_react_energy_r1), BASE(gx_for_react_energy_r2), BASE(gx_for_react_energy_r3), BASE(gx_for_react_energy_r4),
    BASE(gx_for_react_energy_r5), BASE(gx_for_react_energy_r6), BASE(gx_for_react_energy_r7), BASE(gx_for_react_energy_r8),

    BASE(gx_reve_react_energy),
    BASE(gx_reve_react_energy_r1), BASE(gx_reve_react_energy_r2), BASE(gx_reve_react_energy_r3), BASE(gx_reve_react_energy_r4),
    BASE(gx_reve_react_energy_r5), BASE(gx_reve_react_energy_r6), BASE(gx_reve_react_energy_r7), BASE(gx_reve_react_energy_r8),

    BASE(gx_energy_QI),
    BASE(gx_energy_QI_r1), BASE(gx_energy_QI_r2), BASE(gx_energy_QI_r3), BASE(gx_energy_QI_r4),
    BASE(gx_energy_QI_r5), BASE(gx_energy_QI_r6), BASE(gx_energy_QI_r7), BASE(gx_energy_QI_r8),

    BASE(gx_energy_QII),
    BASE(gx_energy_QII_r1), BASE(gx_energy_QII_r2), BASE(gx_energy_QII_r3), BASE(gx_energy_QII_r4),
    BASE(gx_energy_QII_r5), BASE(gx_energy_QII_r6), BASE(gx_energy_QII_r7), BASE(gx_energy_QII_r8),

    BASE(gx_energy_QIII),
    BASE(gx_energy_QIII_r1), BASE(gx_energy_QIII_r2), BASE(gx_energy_QIII_r3), BASE(gx_energy_QIII_r4),
    BASE(gx_energy_QIII_r5), BASE(gx_energy_QIII_r6), BASE(gx_energy_QIII_r7), BASE(gx_energy_QIII_r8),

    BASE(gx_energy_QIV),
    BASE(gx_energy_QIV_r1), BASE(gx_energy_QIV_r2), BASE(gx_energy_QIV_r3), BASE(gx_energy_QIV_r4),
    BASE(gx_energy_QIV_r5), BASE(gx_energy_QIV_r6), BASE(gx_energy_QIV_r7), BASE(gx_energy_QIV_r8),

    // 日志
    BASE(loadpf_upcover_open_event), BASE(loadpf_upcover_close_event),
    BASE(loadpf_termcover_open_event), BASE(loadpf_termcover_close_event),
    BASE(loadpf_commcover_open_event), BASE(loadpf_commcover_close_event),
    BASE(loadpf_power_up_event), BASE(loadpf_power_down_event),
    BASE(loadpf_bat_low_event), BASE(loadpf_magnetic_event),
    BASE(loadpf_bypass_event), BASE(loadpf_ic_event),
    BASE(loadpf_overpower_event), BASE(loadpf_overcurrent_event),
    BASE(loadpf_overvolt_event), BASE(loadpf_lowvolt_event),
    BASE(loadpf_reverse_event), BASE(loadpf_missphase_event),
    BASE(loadpf_errphase_event), BASE(loadpf_hightemp_event),
    BASE(loadpf_lowtemp_event), BASE(loadpf_neutralerr_event),

    // 需量
    BASE(demandRegister_foract_all),
    BASE(demandRegister_foract_r1),
    BASE(demandRegister_foract_r2),
    BASE(demandRegister_foract_r3),
    BASE(demandRegister_foract_r4),
    BASE(demandRegister_foract_r5),
    BASE(demandRegister_foract_r6),
    BASE(demandRegister_foract_r7),
    BASE(demandRegister_foract_r8),

    BASE(demandRegister_reveact_all),
    BASE(demandRegister_reveact_r1),
    BASE(demandRegister_reveact_r2),
    BASE(demandRegister_reveact_r3),
    BASE(demandRegister_reveact_r4),
    BASE(demandRegister_reveact_r5),
    BASE(demandRegister_reveact_r6),
    BASE(demandRegister_reveact_r7),
    BASE(demandRegister_reveact_r8),

    BASE(demandRegister_forreact_all),
    BASE(demandRegister_forreact_r1),
    BASE(demandRegister_forreact_r2),
    BASE(demandRegister_forreact_r3),
    BASE(demandRegister_forreact_r4),
    BASE(demandRegister_forreact_r5),
    BASE(demandRegister_forreact_r6),
    BASE(demandRegister_forreact_r7),
    BASE(demandRegister_forreact_r8),

    BASE(demandRegister_revereact_all),
    BASE(demandRegister_revereact_r1),
    BASE(demandRegister_revereact_r2),
    BASE(demandRegister_revereact_r3),
    BASE(demandRegister_revereact_r4),
    BASE(demandRegister_revereact_r5),
    BASE(demandRegister_revereact_r6),
    BASE(demandRegister_revereact_r7),
    BASE(demandRegister_revereact_r8),
    // loadprofile
    BASE(loadpf_data),
    BASE(loadpf_hisdata),

    // 费率
    BASE(activityCalendar),
    BASE(powerlimitScriptTable),

    // Token
    BASE(gxtoken),

    // HDLC
    BASE(hdlc),

    // 清除电表数据的脚本
    BASE(scriptTableGlobalMeterReset),
	BASE(scriptTableGlobalEMReset),
	BASE(scriptTableGlobalMaxdemandReset),
	BASE(scriptTableGlobalBillingReset),
	BASE(scriptTableGlobalEventReset),
	BASE(scriptTableGlobalLoadprofileReset),
	BASE(scriptTableGlobalTIDReset),



};
//time params
static uint32_t started = 0;

/* Private functions ---------------------------------------------------------*/


/* Private functions ---------------------------------------------------------*/

long time_current(void)
{
    uint32_t tmp = time_elapsed() - started;
    tmp /= 1000;
    tmp += time_toUnixTime2(&clock1.time);
    return tmp;
}

uint32_t time_elapsed(void)
{
    uint32_t time;
    time = 1;
    return time; // test_sz   返回时间 重要！！
}

void time_now(
    gxtime* value, unsigned char meterTime)
{
    uint32_t offset = time_current();
    time_initUnix(value, offset);

    // If date time is wanted in meter time, not in utc time.
    if (meterTime)
    {
        clock_utcToMeterTime(&clock1, value);
    }
}

#include "gxget.h"

// 将loadprofile 对象的ln转化成str, 并且返回对应的loadprofile 事件类型
uint32_t getProfileGenericFileName(gxProfileGeneric* pg, char* fileName)
{
    uint32_t rt_event_code = 0;
    hlp_getLogicalNameToString(pg->base.logicalName, fileName);

    // 事件日志
    if (memcmp(fileName, METER_UP_COVER_OPEN_EVENT_LNSTR, strlen(METER_UP_COVER_OPEN_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_UP_COVER_OPEN;
    }
    else if (memcmp(fileName, METER_UP_COVER_CLOSE_EVENT_LNSTR, strlen(METER_UP_COVER_CLOSE_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_UP_COVER_CLOSE;
    }
    else if (memcmp(fileName, METER_TERMINAL_OPEN_EVENT_LNSTR, strlen(METER_TERMINAL_OPEN_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_TERMINAL_COVER_OPEN;
    }
    else if (memcmp(fileName, METER_TERMINAL_CLOSE_EVENT_LNSTR, strlen(METER_TERMINAL_CLOSE_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_TERMINAL_COVER_CLOSE;
    }
    else if (memcmp(fileName, METER_COMMUNICATE_OPEN_EVENT_LNSTR, strlen(METER_COMMUNICATE_OPEN_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_COMMUNICATE_COVER_OPEN;
    }
    else if (memcmp(fileName, METER_COMMUNICATE_CLOSE_EVENT_LNSTR, strlen(METER_COMMUNICATE_CLOSE_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_COMMUNICATE_COVER_CLOSE;
    }
    else if (memcmp(fileName, METER_BAT_LOW_EVENT_LNSTR, strlen(METER_BAT_LOW_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_BAT_LOW;
    }
    else if (memcmp(fileName, METER_MAGNETIC_EVENT_LNSTR, strlen(METER_MAGNETIC_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_MAGNETIC;
    }
    else if (memcmp(fileName, METER_POWER_UP_EVENT_LNSTR, strlen(METER_POWER_UP_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_POWER_UP;
    }
    else if (memcmp(fileName, METER_POWER_DOWN_EVENT_LNSTR, strlen(METER_POWER_DOWN_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_POWER_DOWN;
    }
    else if (memcmp(fileName, METER_BYPASS_EVENT_LNSTR, strlen(METER_BYPASS_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_BYPASS;
    }
    else if (memcmp(fileName, METER_IC_EVENT_LNSTR, strlen(METER_IC_EVENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_IC;
    }
    else if (memcmp(fileName, METER_OVERPOWER_LNSTR, strlen(METER_OVERPOWER_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_OVERPOWER;
    }
    else if (memcmp(fileName, METER_OVERCURRENT_LNSTR, strlen(METER_OVERCURRENT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_OVERCURRENT;
    }
    else if (memcmp(fileName, METER_OVERVOLT_LNSTR, strlen(METER_OVERVOLT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_OVERVOLT;
    }
    else if (memcmp(fileName, METER_LOWVOLT_LNSTR, strlen(METER_LOWVOLT_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_LOWVOLT;
    }
    else if (memcmp(fileName, METER_REVERSE_LNSTR, strlen(METER_REVERSE_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_REVERSE;
    }
    else if (memcmp(fileName, METER_MISSPHASE_LNSTR, strlen(METER_MISSPHASE_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_MISSPHASE;
    }
    else if (memcmp(fileName, METER_ERRPHASE_LNSTR, strlen(METER_ERRPHASE_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_ERRPHASE;
    }
    else if (memcmp(fileName, METER_HIGHTEMP_LNSTR, strlen(METER_HIGHTEMP_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_HIGHTEMP;
    }
    else if (memcmp(fileName, METER_LOWTEMP_LNSTR, strlen(METER_LOWTEMP_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_LOWTEMP;
    }
    else if (memcmp(fileName, METER_NEUTRALERR_LNSTR, strlen(METER_NEUTRALERR_LNSTR)) == 0)
    {
        rt_event_code = GURUX_EVENT_CODES_NEUTRALERR;
    }

    return rt_event_code;
}


//Returns profile generic buffer column sizes.
// 获取对应 loadprofile对象 的字段数据类型, 字段长度, 和单条数据长度
int getProfileGenericBufferColumnSizes(
    gxProfileGeneric* pg,
    DLMS_DATA_TYPE* dataTypes,
    uint8_t *columnSizes,
    uint16_t *rowSize)
{
    int ret = 0;
    uint8_t pos;
    gxTarget* it;
    unsigned char pduBuff[PDU_MAX_PROFILE_GENERIC_COLUMN_SIZE];
    gxByteBuffer pdu;
    bb_attach(&pdu, pduBuff, 0, sizeof(pduBuff));
    gxValueEventArg e;
    ve_init(&e);
    *rowSize = 0;

    //Loop capture columns and get values.
    for (pos = 0; pos != pg->captureObjects.size; ++pos)
    {
        if ((ret = arr_getByIndex(&pg->captureObjects, (uint16_t)pos, (void * *)&it, sizeof(gxTarget))) != 0)
        {
            break;
        }

        bb_clear(&pdu);
        ve_clear(&e);

        //Date time is saved in EPOCH to save space.
        if (it->target->objectType == DLMS_OBJECT_TYPE_CLOCK && it->attributeIndex == 2)
        {
            e.value.ulVal = time_current(); // 当前的epoche time
            e.value.vt = DLMS_DATA_TYPE_UINT32;
            pdu.size = 5;
        }
        else
        {
            e.target = it->target;
            e.index = it->attributeIndex;
            e.value.byteArr = &pdu;
            e.value.vt = DLMS_DATA_TYPE_OCTET_STRING;

            if ((ret = cosem_getValue(&settings.base, &e)) != 0)
            {
                break;
            }

            //Get data type.
            e.value.vt = pdu.data[0];
        }

        if (dataTypes != NULL)
        {
            dataTypes[pos] = e.value.vt;
        }

        if (columnSizes != NULL)
        {
            columnSizes[pos] = (uint8_t)pdu.size - 1;
        }

        *rowSize += pdu.size - 1;
    }

    return ret;
}


// 捕获 event profile数据, 并写入事件数据到flash
int captureProfileEventGeneric(gxProfileGeneric* pg)
{
    unsigned char pos;
    char field_lnstr[30];
    uint8_t event_code;
    gxTarget* it;
    int ret = 0;
    char fileName[30];
    Event_data_t tmp_event_data = {0}; // 写入flash的日志数据容器
    // 获取ln字符串, 得到返回的事件码
    loadpf_code_op_rt  = getProfileGenericFileName(pg, fileName);
    unsigned char pduBuff[PDU_MAX_PROFILE_GENERIC_COLUMN_SIZE];
    gxByteBuffer pdu;
    bb_attach(&pdu, pduBuff, 0, sizeof(pduBuff));
    gxValueEventArg e;
    ve_init(&e);
    uint16_t dataSize = 0;
    uint8_t columnSizes[8];
    DLMS_DATA_TYPE dataTypes[8];

    //Update how many entries is used until buffer is full.
    if (pg->entriesInUse != pg->profileEntries)
    {
        //Total amount of the entries.
        ++pg->entriesInUse;
    }

    //Update values to the EEPROM.
    getProfileGenericBufferColumnSizes(pg, dataTypes, columnSizes, &dataSize);

    //Loop capture columns and get values.
    for (pos = 0; pos != pg->captureObjects.size; ++pos)
    {

        if ((ret = arr_getByIndex(&pg->captureObjects, pos, (void * *)&it, sizeof(gxTarget))) != 0)
        {
            break;
        }

        bb_clear(&pdu);

        //Date time is saved in EPOCH to save space. || it->target == BASE(unixTime)
        if ((it->target->objectType == DLMS_OBJECT_TYPE_CLOCK) && it->attributeIndex == 2)
        {
            gxtime tmp_gt = clock1.time;
            time_addMinutes(&tmp_gt, clock1.timeZone);
            e.value.ulVal = time_toUnixTime2(&tmp_gt);
            e.value.vt = DLMS_DATA_TYPE_UINT32;
            tmp_event_data.event_ts = e.value.ulVal;
        }
        else
        {
            e.target = it->target;
            e.index = it->attributeIndex;
            e.value.byteArr = &pdu;
            e.value.vt = DLMS_DATA_TYPE_OCTET_STRING;

            if ((ret = cosem_getValue(&settings.base, &e)) != 0)
            {
                break;
            }


            memset(field_lnstr, 0, 30);    // 清除之前
            hlp_getLogicalNameToString(e.target->logicalName, field_lnstr); // 将字段的ln转化成字符串

            if (memcmp(field_lnstr, LP_VOLT_A_LNSTR, strlen(LP_VOLT_A_LNSTR)) == 0)
            {
                memcpy(&tmp_event_data.volt_L1, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }
            else if (memcmp(field_lnstr, LP_VOLT_B_LNSTR, strlen(LP_VOLT_B_LNSTR)) == 0)
            {
                memcpy(&tmp_event_data.volt_L2, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }
            else if (memcmp(field_lnstr, LP_VOLT_C_LNSTR, strlen(LP_VOLT_C_LNSTR)) == 0)
            {
                memcpy(&tmp_event_data.volt_L3, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }
            else if (memcmp(field_lnstr, LP_CURRENT_A_LNSTR, strlen(LP_CURRENT_A_LNSTR)) == 0)
            {
                memcpy(&tmp_event_data.current_L1, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }
            else if (memcmp(field_lnstr, LP_CURRENT_B_LNSTR, strlen(LP_CURRENT_B_LNSTR)) == 0)
            {
                memcpy(&tmp_event_data.current_L2, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }
            else if (memcmp(field_lnstr, LP_CURRENT_C_LNSTR, strlen(LP_CURRENT_C_LNSTR)) == 0)
            {
                memcpy(&tmp_event_data.current_L3, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }
            else if (memcmp(field_lnstr, EVENT_CODE_LNSTR, strlen(EVENT_CODE_LNSTR)) == 0)
            {
                memcpy(&tmp_event_data.event_code, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

        }
    }

    switch (loadpf_code_op_rt)
    {
        // 写完之后, 需要将e2中的事件的数量和位置索引更新 , 事件数据写入flash
        // 上盖开盖事件
        case GURUX_EVENT_CODES_UP_COVER_OPEN:
            tmp_event_data.event_ts = event_log_get_cache(GURUX_EVENT_CODES_UP_COVER_OPEN, &tmp_event_data);
            flash_up_cover_open_event_save(&tmp_event_data);
            break;

        // 上盖关盖事件
        case GURUX_EVENT_CODES_UP_COVER_CLOSE:
            tmp_event_data.event_ts = event_log_get_cache(GURUX_EVENT_CODES_UP_COVER_CLOSE, &tmp_event_data);
            flash_up_cover_close_event_save(&tmp_event_data);
            break;

        // 终端盖开盖事件
        case GURUX_EVENT_CODES_TERMINAL_COVER_OPEN:
            tmp_event_data.event_ts = event_log_get_cache(GURUX_EVENT_CODES_TERMINAL_COVER_OPEN, &tmp_event_data);
            flash_terminal_cover_open_event_save(&tmp_event_data);
            break;

        // 终端盖关盖事件
        case GURUX_EVENT_CODES_TERMINAL_COVER_CLOSE:
            tmp_event_data.event_ts = event_log_get_cache(GURUX_EVENT_CODES_TERMINAL_COVER_CLOSE, &tmp_event_data);
            flash_terminal_cover_close_event_save(&tmp_event_data);
            break;

        // 通讯盖开盖事件
        case GURUX_EVENT_CODES_COMMUNICATE_COVER_OPEN:
            tmp_event_data.event_ts = event_log_get_cache(GURUX_EVENT_CODES_COMMUNICATE_COVER_OPEN, &tmp_event_data);
            flash_communicate_cover_open_event_save(&tmp_event_data);
            break;

        // 通讯盖关盖事件
        case GURUX_EVENT_CODES_COMMUNICATE_COVER_CLOSE:
            tmp_event_data.event_ts = event_log_get_cache(GURUX_EVENT_CODES_COMMUNICATE_COVER_CLOSE, &tmp_event_data);
            flash_communicate_cover_close_event_save(&tmp_event_data);
            break;

        // 电池欠压事件
        case GURUX_EVENT_CODES_BAT_LOW:
            flash_bat_low_event_save(&tmp_event_data);
            break;

        // 上电事件
        case GURUX_EVENT_CODES_POWER_UP:
            flash_power_up_event_save(&tmp_event_data);
            break;

        // 掉电事件
        case GURUX_EVENT_CODES_POWER_DOWN:
            // 使用掉电当时保存的时间
            tmp_event_data.event_ts = last_power_down_ts;
            flash_power_down_event_save(&tmp_event_data);
            break;

        // 磁检测事件
        case GURUX_EVENT_CODES_MAGNETIC:
            flash_magnetic_event_save(&tmp_event_data);
            break;

        // 旁路事件
        case GURUX_EVENT_CODES_BYPASS:
            flash_bypass_event_save(&tmp_event_data);
            break;

        // IC刷卡事件
        case GURUX_EVENT_CODES_IC:
            flash_ic_event_save(&tmp_event_data);
            break;

        // 过载事件
        case GURUX_EVENT_CODES_OVERPOWER:
            flash_overpower_event_save(&tmp_event_data);
            break;

        // 过流事件
        case GURUX_EVENT_CODES_OVERCURRENT:
            flash_overcurrent_event_save(&tmp_event_data);
            break;

        // 过压事件
        case GURUX_EVENT_CODES_OVERVOLT:
            flash_overvolt_event_save(&tmp_event_data);
            break;

        // 欠压事件
        case GURUX_EVENT_CODES_LOWVOLT:
            flash_lowvolt_event_save(&tmp_event_data);
            break;

        // 反向电流事件
        case GURUX_EVENT_CODES_REVERSE:
            flash_reverse_event_save(&tmp_event_data);
            break;

        // 缺相事件
        case GURUX_EVENT_CODES_MISSPHASE:
            flash_missphase_event_save(&tmp_event_data);
            break;

        // 错误相位连接事件
        case GURUX_EVENT_CODES_ERRPHASE:
            flash_errphase_event_save(&tmp_event_data);
            break;

        // 高温事件
        case GURUX_EVENT_CODES_HIGHTEMP:
            flash_hightemp_event_save(&tmp_event_data);
            break;

        // 低温事件
        case GURUX_EVENT_CODES_LOWTEMP:
            flash_lowtemp_event_save(&tmp_event_data);
            break;

        // 掉零线事件
        case GURUX_EVENT_CODES_NEUTRALERR:
            flash_neutralerr_event_save(&tmp_event_data);
            break;

        default:
            break;
    }

    if (ret != 0)
    {
        //Total amount of the entries.
        --pg->entriesInUse;
    }

    Delay_ms(10);
    flash_data_write_flag = 0;
    return ret;
}


// 写入日志数据调用的函数
void loadprofile_updateEventState(uint32_t value, gxProfileGeneric * pg)
{
    if (flash_data_write_flag == 0)
    {
        flash_data_write_flag = 1;
        GX_UINT32(eventcode.value) = value;
        captureProfileEventGeneric(pg);
    }
}



// 根据ln得到的实际事件类型, 获取flash的读取地址和数据偏移量
void get_flash_addr_and_dataIndex(uint32_t * flash_read_addr, uint8_t * diff_event_index)
{
    // 根据当前的ln获得的事件类型,得到flash日志数据地址和索引
    switch (loadpf_code_op_rt)
    {
        case GURUX_EVENT_CODES_UP_COVER_OPEN:
            *flash_read_addr = FLASH_UP_COVER_OPEN_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_up_open_cover.event_index;
            break;

        case GURUX_EVENT_CODES_UP_COVER_CLOSE:
            *flash_read_addr = FLASH_UP_COVER_CLOSE_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_up_close_cover.event_index;
            break;

        case GURUX_EVENT_CODES_TERMINAL_COVER_OPEN:
            *flash_read_addr = FLASH_TERMINAL_COVER_OPEN_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_terminal_open_cover.event_index;
            break;

        case GURUX_EVENT_CODES_TERMINAL_COVER_CLOSE:
            *flash_read_addr = FLASH_TERMINAL_COVER_CLOSE_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_terminal_close_cover.event_index;
            break;

        case GURUX_EVENT_CODES_COMMUNICATE_COVER_OPEN:
            *flash_read_addr = FLASH_COMMUNICATE_COVER_OPEN_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_communicate_open_cover.event_index;
            break;

        case GURUX_EVENT_CODES_COMMUNICATE_COVER_CLOSE:
            *flash_read_addr = FLASH_COMMUNICATE_COVER_CLOSE_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_communicate_close_cover.event_index;
            break;

        case GURUX_EVENT_CODES_POWER_UP:
            *flash_read_addr = FLASH_POWER_UP_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_power_up.event_index;
            break;

        case GURUX_EVENT_CODES_POWER_DOWN:
            *flash_read_addr = FLASH_POWER_DOWN_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_power_down.event_index;
            break;

        case GURUX_EVENT_CODES_BAT_LOW:
            *flash_read_addr = FLASH_BAT_LOW_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_bat_low.event_index;
            break;

        case GURUX_EVENT_CODES_MAGNETIC:
            *flash_read_addr = FLASH_MAGNETIC_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_magnetic.event_index;
            break;

        case GURUX_EVENT_CODES_BYPASS:
            *flash_read_addr = FLASH_BYPASS_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_bypass.event_index;
            break;

        case GURUX_EVENT_CODES_IC:
            *flash_read_addr = FLASH_IC_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_ic.event_index;
            break;

        case GURUX_EVENT_CODES_OVERPOWER:
            *flash_read_addr = FLASH_OVERPOWER_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_over_power.event_index;
            break;

        case GURUX_EVENT_CODES_OVERCURRENT:
            *flash_read_addr = FLASH_OVERCURRENT_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_over_current.event_index;
            break;

        case GURUX_EVENT_CODES_OVERVOLT:
            *flash_read_addr = FLASH_OVERVOLT_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_over_volt.event_index;
            break;

        case GURUX_EVENT_CODES_LOWVOLT:
            *flash_read_addr = FLASH_LOWVOLT_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_low_volt.event_index;
            break;

        case GURUX_EVENT_CODES_REVERSE:
            *flash_read_addr = FLASH_REVERSE_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_reverse.event_index;
            break;

        case GURUX_EVENT_CODES_MISSPHASE:
            *flash_read_addr = FLASH_MISSPHASE_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_missphase.event_index;
            break;

        case GURUX_EVENT_CODES_ERRPHASE:
            *flash_read_addr = FLASH_ERRPHASE_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_errphase.event_index;
            break;

        case GURUX_EVENT_CODES_HIGHTEMP:
            *flash_read_addr = FLASH_HIGHTEMP_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_hightemp.event_index;
            break;

        case GURUX_EVENT_CODES_LOWTEMP:
            *flash_read_addr = FLASH_LOWTEMP_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_lowtemp.event_index;
            break;

        case GURUX_EVENT_CODES_NEUTRALERR:
            *flash_read_addr = FLASH_NEUTRALERR_EVENT_ADDR;
            *diff_event_index = event_num_index.meter_neutralerr.event_index;
            break;

        default:
            break;

    }
}


/**
  Find restricting object.
*/
int getRestrictingObject(dlmsSettings* settings,
                         gxValueEventArg* e,
                         gxObject **obj,
                         short *index)
{
    int ret;
    unsigned char ln[6];
    uint16_t ot;
    signed char aIndex;
    uint16_t dIndex;

    if ((ret = cosem_checkStructure(e->parameters.byteArr, 4)) == 0 &&
            (ret = cosem_checkStructure(e->parameters.byteArr, 4)) == 0 &&
            (ret = cosem_getUInt16(e->parameters.byteArr, &ot)) == 0 &&
            (ret = cosem_getOctetString2(e->parameters.byteArr, ln, 6, NULL)) == 0 &&
            (ret = cosem_getInt8(e->parameters.byteArr, &aIndex)) == 0 &&
            (ret = cosem_getUInt16(e->parameters.byteArr, &dIndex)) == 0)
    {
        uint16_t pos;
        gxTarget* it;

        for (pos = 0; pos != ((gxProfileGeneric *)e->target)->captureObjects.size; ++pos)
        {
            if ((ret = arr_getByIndex(&((gxProfileGeneric *)e->target)->captureObjects, pos, (void * *)&it,
                                      sizeof(gxTarget))) != 0)
            {
                break;
            }

            if (it->target->objectType == ot && memcmp(it->target->logicalName, ln, 6) == 0)
            {
                *obj = it->target;
                break;
            }
        }
    }

    return ret;
}



/**
  Find start index and row count using start and end date time.

  settings: DLMS settings.
             Start time.
  type: Profile Generic type.
  e: Parameters
*/
int getProfileGenericDataByRangeFromRingBuffer_event(
    dlmsSettings* settings,
    const char *fileName,
    gxValueEventArg* e)
{
    int ret = 0;
    gxtime start;
    gxtime end;
    uint32_t pos; // flash数据起始查找地址
    uint32_t last = 0;
    gxObject* obj = NULL;
    short index;

    if ((ret = getRestrictingObject(settings, e, &obj, &index)) != 0)
    {
        return ret;
    }

    //Get all data if there are no sort object.
    uint32_t s = 0;
    uint32_t l = 0xFFFFFFFF;

    //Check sort object
    if (e->parameters.byteArr->position < e->parameters.byteArr->size)
    {
        if (e->parameters.byteArr->data[e->parameters.byteArr->position] == DLMS_DATA_TYPE_OCTET_STRING)
        {
            if ((ret = cosem_getDateTimeFromOctetString(e->parameters.byteArr, &start)) != 0 ||
                    (ret = cosem_getDateTimeFromOctetString(e->parameters.byteArr, &end)) != 0)
            {
                return ret;
            }

            s = time_toUnixTime2(&start);
            l = time_toUnixTime2(&end);
        }
        else if (e->parameters.byteArr->data[e->parameters.byteArr->position] == DLMS_DATA_TYPE_UINT32)
        {
            if ((ret = cosem_getUInt32(e->parameters.byteArr, &s)) != 0 ||
                    (ret = cosem_getUInt32(e->parameters.byteArr, &l)) != 0)
            {
                return ret;
            }
        }
    }

    gxProfileGeneric* pg = (gxProfileGeneric*)e->target;

    if (pg->entriesInUse != 0)
    {
        Event_data_t tmp_event; // 临时读取事件对象容器
        uint32_t flash_read_addr ; //根据loadprofile类型, 动态获取flash读取地址
        uint8_t diff_event_index; // 不同日志,不同的全局变量索引
        uint8_t data_read_index;	// 实际读取数据的索引
        get_flash_addr_and_dataIndex(&flash_read_addr, &diff_event_index);

        for (pos = 0; pos != pg->entriesInUse; ++pos)   //从起始位置遍历到最大位置
        {
            if (pg->entriesInUse != EVENT_NUM_MAX)  // 如果没有覆盖, 从首地址开始读
            {
                data_read_index = pos;
            }
            else     // 如果开始覆盖了, 那么从当前索引位置开始读
            {
                data_read_index  = (diff_event_index + pos) % EVENT_NUM_MAX;
            }

            //数据读取
            flash_Read((uint8_t *)&tmp_event,  flash_read_addr + data_read_index * EVENT_DATA_SIZE,  EVENT_DATA_SIZE);

            //If value is inside of start and end time. 如果数据在起始和结束时间之间
            if (tmp_event.event_ts >= s && tmp_event.event_ts <= l)
            {
                if (last == 0)
                {
                    //Save end position if we have only one row.
                    e->transactionEndIndex = e->transactionStartIndex = 1 + pos;
                }
                else
                {
                    e->transactionEndIndex = pos + 1;
                }

                // 更新上一条数据时间戳
                last = tmp_event.event_ts;
            }
            else     // 数据时间不在范围内
            {
                if (last != 0)   // 已经找到过, 可以结束遍历了
                {
                    break;
                }
            }
        }
    }

    return ret;
}





// 通用的读取 日志 loadprofile 概要信息函数
int readProfileGeneric_event(
    dlmsSettings* settings,
    gxProfileGeneric* pg,
    gxValueEventArg* e)
{
    unsigned char first = e->transactionEndIndex == 0;
	char field_lnstr[30];
    int ret = 0;
    gxArray captureObjects;
    gxTarget CAPTURE_OBJECT[10] = { 0 };
    ARR_ATTACH(captureObjects, CAPTURE_OBJECT, 0);
    char fileName[30];
    loadpf_code_op_rt  = getProfileGenericFileName(pg, fileName); // 读取ln的str, 返回
    e->byteArray = 1;
    e->handled = 1;
    // If reading first time.

    if (first)
    {
        // 读全部
        if (e->selector == 0)
        {
            e->transactionStartIndex = 1;
            e->transactionEndIndex = pg->entriesInUse;
        }
        else if (e->selector == 1)
        {
            // 读 起始和结束index
            //Read by entry. Find start and end index from the ring buffer.
            if ((ret = getProfileGenericDataByRangeFromRingBuffer_event(settings, fileName, e)) != 0 ||
                    (ret = cosem_getColumns(&pg->captureObjects, e->selector, &e->parameters, &captureObjects)) != 0)
            {
                e->transactionStartIndex = e->transactionEndIndex = 0;
            }
        }
        else if (e->selector == 2)
        {
            if ((ret = cosem_checkStructure(e->parameters.byteArr, 4)) != 0 ||
                    (ret = cosem_getUInt32(e->parameters.byteArr, &e->transactionStartIndex)) != 0 ||
                    (ret = cosem_getUInt32(e->parameters.byteArr, &e->transactionEndIndex)) != 0 ||
                    (ret = cosem_getColumns(&pg->captureObjects, e->selector, &e->parameters, &captureObjects)) != 0)
            {
                e->transactionStartIndex = e->transactionEndIndex = 0;
            }
            else
            {
                //If start index is too high.
                if (e->transactionStartIndex > pg->entriesInUse)
                {
                    e->transactionStartIndex = e->transactionEndIndex = 0;
                }

                //If end index is too high.
                if (e->transactionEndIndex > pg->entriesInUse)
                {
                    e->transactionEndIndex = pg->entriesInUse;
                }

                //Get index in ring buffer.
            }
        }
    }

    bb_clear(e->value.byteArr);

    if (ret == 0 && first)
    {
        if (e->transactionEndIndex == 0)
        {
            ret = cosem_setArray(e->value.byteArr, 0);
        }
        else
        {
            ret = cosem_setArray(e->value.byteArr, (uint16_t)(e->transactionEndIndex - e->transactionStartIndex + 1));
        }
    }

    if (ret == 0 && e->transactionEndIndex != 0)
    {
        //Loop items.
        uint32_t pos;
        gxtime tm;
        uint16_t pduSize;
        uint16_t dataSize = 0;
        uint8_t columnSizes[10];
        DLMS_DATA_TYPE dataTypes[10];
        uint32_t flash_read_addr; // flash数据读取地址
        uint8_t diff_event_index = 0; // 不同日志， 不同的索引
        uint8_t event_data_read_index; // 日志数据读取索引
        Event_data_t tmp_event; // 装日志数据的容器
        getProfileGenericBufferColumnSizes(pg, dataTypes, columnSizes, &dataSize);

        //Append data.
        if (ret == 0 && dataSize != 0)
        {
            get_flash_addr_and_dataIndex(&flash_read_addr, &diff_event_index);

            for (pos = e->transactionStartIndex - 1; pos != e->transactionEndIndex; ++pos)
            {
                pduSize = e->value.byteArr->size; // 每次加之前都临时存一下目前的数据大小

                if ((ret = cosem_setStructure(e->value.byteArr, pg->captureObjects.size)) != 0)
                {
                    break;
                }

                uint8_t colIndex;
                gxTarget* it;

                // 日志数据索引地址确认
                if (pg->entriesInUse < EVENT_NUM_MAX && pg->entriesInUse > 0)
                {
                    event_data_read_index = pos  % EVENT_NUM_MAX;
                }
                else if (pg->entriesInUse == EVENT_NUM_MAX)
                {
                    event_data_read_index = (pos + diff_event_index) % EVENT_NUM_MAX;
                }

                // 数据读取
                read_1_event_from_flashaddr(flash_read_addr + (event_data_read_index)* EVENT_DATA_SIZE, &tmp_event);

                //Loop capture columns and get values.
                for (colIndex = 0; colIndex != pg->captureObjects.size; ++colIndex)
                {
                    // 一条数据的所有列数据
                    if ((ret = arr_getByIndex(&pg->captureObjects, colIndex, (void * *)&it, sizeof(gxTarget))) == 0)
                    {
                        //Date time is saved in EPOCH to save space.
                        if ((it->target->objectType == DLMS_OBJECT_TYPE_CLOCK) && it->attributeIndex == 2)
                        {
                            uint32_t time = tmp_event.event_ts;
                            time_initUnix(&tm, time);
                            //Convert to meter time if UNIX time is not used.
                            clock_utcToMeterTime(&clock1, &tm);

                            if ((ret = cosem_setDateTimeAsOctetString(e->value.byteArr, &tm)) != 0)
                            {
                                //Error is handled later.
                            }
                        }
                        else
                        {
                            //Append data type.
                            e->value.byteArr->data[e->value.byteArr->size] = dataTypes[colIndex];
                            ++e->value.byteArr->size;
							
							memset(field_lnstr, 0, 30);
							hlp_getLogicalNameToString(it->target->logicalName, field_lnstr);
							
							if (memcmp(field_lnstr, LP_VOLT_A_LNSTR, strlen(LP_VOLT_A_LNSTR)) == 0)
							{
								memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_event.volt_L1, columnSizes[colIndex]);
							}
							else if (memcmp(field_lnstr, LP_VOLT_B_LNSTR, strlen(LP_VOLT_B_LNSTR)) == 0)
							{
								memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_event.volt_L2, columnSizes[colIndex]);
							}
							else if (memcmp(field_lnstr, LP_VOLT_C_LNSTR, strlen(LP_VOLT_C_LNSTR)) == 0)
							{
								memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_event.volt_L3, columnSizes[colIndex]);
							}
							else if (memcmp(field_lnstr, LP_CURRENT_A_LNSTR, strlen(LP_CURRENT_A_LNSTR)) == 0)
							{
								memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_event.current_L1, columnSizes[colIndex]);
							}
							else if (memcmp(field_lnstr, LP_CURRENT_B_LNSTR, strlen(LP_CURRENT_B_LNSTR)) == 0)
							{
								memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_event.current_L2, columnSizes[colIndex]);
							}
							else if (memcmp(field_lnstr, LP_CURRENT_C_LNSTR, strlen(LP_CURRENT_C_LNSTR)) == 0)
							{
								memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_event.current_L3, columnSizes[colIndex]);
							}
							else if (memcmp(field_lnstr, EVENT_CODE_LNSTR, strlen(EVENT_CODE_LNSTR)) == 0)
							{
								memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_event.event_code, columnSizes[colIndex]);
							}
                            e->value.byteArr->size += columnSizes[colIndex];
                        }
                    }

                    if (ret != 0)
                    {
                        break;
                    }

                    //If DPU is full.
                    if (e->value.byteArr->size >= settings->maxPduSize)
                    {
                        ret = DLMS_ERROR_CODE_OUTOFMEMORY;
                        break;
                    }
                }

                if (ret != 0)
                {
                    //Don't set error if PDU is full.
                    if (ret == DLMS_ERROR_CODE_OUTOFMEMORY)
                    {
                        --e->transactionStartIndex;
                        e->value.byteArr->size = pduSize;
                        ret = 0;
                    }

                    break;
                }

                ++e->transactionStartIndex;
            }
        }
    }

    return ret;
}

/*******************************************************  负荷曲线 loadprofile   ********************************************************************/
// 捕获 lpprofile数据, 并写入事件数据到flash
int capture_loadprofile_ProfileGeneric(gxProfileGeneric * pg)
{
    unsigned char pos;
    uint8_t event_code;
    gxTarget* it;
    int ret = 0;
    char fileName[30];
    char field_lnstr[30];
    // 获取ln字符串, 得到返回的事件码

    unsigned char pduBuff[PDU_MAX_PROFILE_GENERIC_COLUMN_SIZE];
    gxByteBuffer pdu;
    bb_attach(&pdu, pduBuff, 0, sizeof(pduBuff));
    gxValueEventArg e;
    ve_init(&e);
    uint16_t dataSize = 0;
    uint8_t columnSizes[13];
    DLMS_DATA_TYPE dataTypes[13];
    memset(&loadprofile_data, 0, RECORD_SIZE);   // 写入前, 清除全局变量中的数据

    //Update how many entries is used until buffer is full.
    if (pg->entriesInUse != pg->profileEntries)
    {
        //Total amount of the entries.
        ++pg->entriesInUse;
    }

    //Update values to the EEPROM.
    getProfileGenericBufferColumnSizes(pg, dataTypes, columnSizes, &dataSize);

    //Loop capture columns and get values.
    for (pos = 0; pos != pg->captureObjects.size; ++pos)
    {
        //				log_print(LL_ALL, "field %d" , pos);
        if ((ret = arr_getByIndex(&pg->captureObjects, pos, (void * *)&it, sizeof(gxTarget))) != 0)
        {
            break;
        }

        bb_clear(&pdu); // 每次循环, 清掉上次的数据

        //Date time is saved in EPOCH to save space. || it->target == BASE(unixTime)
        if ((it->target->objectType == DLMS_OBJECT_TYPE_CLOCK) && it->attributeIndex == 2)
        {
            gxtime tmp_gt = clock1.time;
            time_addMinutes(&tmp_gt, clock1.timeZone);
            e.value.ulVal = time_toUnixTime2(&tmp_gt);
            e.value.vt = DLMS_DATA_TYPE_UINT32;
            loadprofile_data.load_profile_time = e.value.ulVal;
        }
        else
        {
            e.target = it->target;
            e.index = it->attributeIndex;
            e.value.byteArr = &pdu;
            e.value.vt = DLMS_DATA_TYPE_OCTET_STRING;

            if ((ret = cosem_getValue(&settings.base, &e)) != 0)
            {
                break;
            }

            memset(field_lnstr, 0, 30);    // 清除之前
            hlp_getLogicalNameToString(e.target->logicalName, field_lnstr); // 将字段的ln转化成字符串

            if (memcmp(field_lnstr, LP_VOLT_A_LNSTR, strlen(LP_VOLT_A_LNSTR)) == 0)
            {
                memcpy(&loadprofile_data.volt_a, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, LP_VOLT_B_LNSTR, strlen(LP_VOLT_B_LNSTR)) == 0)
            {
                memcpy(&loadprofile_data.volt_b, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, LP_VOLT_C_LNSTR, strlen(LP_VOLT_C_LNSTR)) == 0)
            {
                memcpy(&loadprofile_data.volt_c, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, LP_CURRENT_A_LNSTR, strlen(LP_CURRENT_A_LNSTR)) == 0)
            {
                memcpy(&loadprofile_data.current_a, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, LP_CURRENT_B_LNSTR, strlen(LP_CURRENT_B_LNSTR)) == 0)
            {
                memcpy(&loadprofile_data.current_b, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, LP_CURRENT_C_LNSTR, strlen(LP_CURRENT_C_LNSTR)) == 0)
            {
                memcpy(&loadprofile_data.current_c, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, LP_ACT_ALL_ENERGY, strlen(LP_ACT_ALL_ENERGY)) == 0)
            {
                memcpy(&loadprofile_data.act_energy_all, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, LP_REACT_QI_ENERGY, strlen(LP_REACT_QI_ENERGY)) == 0)
            {
                memcpy(&loadprofile_data.react_energy_QI_all, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, LP_REACT_QII_ENERGY, strlen(LP_REACT_QII_ENERGY)) == 0)
            {
                memcpy(&loadprofile_data.react_energy_QII_all, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, LP_REACT_QIII_ENERGY, strlen(LP_REACT_QIII_ENERGY)) == 0)
            {
                memcpy(&loadprofile_data.react_energy_QIII_all, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, LP_REACT_QIV_ENERGY, strlen(LP_REACT_QIV_ENERGY)) == 0)
            {
                memcpy(&loadprofile_data.react_energy_QIV_all, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, LP_PF_LNSTR, strlen(LP_PF_LNSTR)) == 0)
            {
                memcpy(&loadprofile_data.power_factor, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }
        }
    }

    loadprofile_data_write();

    if (ret != 0)
    {
        //Total amount of the entries.
        --pg->entriesInUse;
    }

    Delay_ms(10);
    flash_data_write_flag = 0;
    return ret;
}


// 生成 负荷曲线数据
void loadprofile_generate(void)
{
    if (flash_data_write_flag == 0)
    {
        flash_data_write_flag = 1;
        capture_loadprofile_ProfileGeneric(&loadpf_data);
    }
}


/**
  Find start index and row count using start and end date time.

  settings: DLMS settings.
             Start time.
  type: Profile Generic type.
  e: Parameters
*/
int getProfileGenericDataByRangeFromRingBuffer_lp(
    dlmsSettings * settings,
    const char *fileName,
    gxValueEventArg * e)
{
    int ret = 0;
    gxtime start;
    gxtime end;
    uint32_t pos; // flash数据起始查找地址
    uint32_t last = 0;
    gxObject* obj = NULL;
    short index;

    if ((ret = getRestrictingObject(settings, e, &obj, &index)) != 0)
    {
        return ret;
    }

    //Get all data if there are no sort object.
    uint32_t s = 0;
    uint32_t l = 0xFFFFFFFF;

    //Check sort object
    if (e->parameters.byteArr->position < e->parameters.byteArr->size)
    {
        if (e->parameters.byteArr->data[e->parameters.byteArr->position] == DLMS_DATA_TYPE_OCTET_STRING)
        {
            if ((ret = cosem_getDateTimeFromOctetString(e->parameters.byteArr, &start)) != 0 ||
                    (ret = cosem_getDateTimeFromOctetString(e->parameters.byteArr, &end)) != 0)
            {
                return ret;
            }

            time_addMinutes(&start, clock1.timeZone);
            s = time_toUnixTime2(&start);
            time_addMinutes(&end, clock1.timeZone);
            l = time_toUnixTime2(&end);
        }
        else if (e->parameters.byteArr->data[e->parameters.byteArr->position] == DLMS_DATA_TYPE_UINT32)
        {
            if ((ret = cosem_getUInt32(e->parameters.byteArr, &s)) != 0 ||
                    (ret = cosem_getUInt32(e->parameters.byteArr, &l)) != 0)
            {
                return ret;
            }
        }
    }

    gxProfileGeneric* pg = (gxProfileGeneric*)e->target;

    if (pg->entriesInUse != 0)
    {
        // 根据起始和结束时间,获取对应的数据的遍历索引
        get_start_end_index_Lpdata(e, s, l);
    }

    return ret;
}



// 读取loadprofile 概要信息函数
int readProfileGeneric_lp(
    dlmsSettings * settings,
    gxProfileGeneric * pg,
    gxValueEventArg * e)
{
    unsigned char first = e->transactionEndIndex == 0;
    int ret = 0;
    char fileName[30];
    char field_lnstr[30]; // 字段obis 字符串
    e->byteArray = 1;
    e->handled = 1;
    // If reading first time.

    if (first)
    {
        // 读全部
        if (e->selector == 0)
        {
            e->transactionStartIndex = 1;
            e->transactionEndIndex = pg->entriesInUse;
        }
        // 指定时间读取
        else if (e->selector == 1)
        {
            // 读 起始和结束index
            //Read by entry. Find start and end index from the ring buffer.
            if ((ret = getProfileGenericDataByRangeFromRingBuffer_lp(settings, fileName, e)) != 0 )
            {
                e->transactionStartIndex = e->transactionEndIndex = 0;
            }
        }
        // 指定条数读取
        else if (e->selector == 2)
        {
            if ((ret = cosem_checkStructure(e->parameters.byteArr, 4)) != 0 ||
                    (ret = cosem_getUInt32(e->parameters.byteArr, &e->transactionStartIndex)) != 0 ||
                    (ret = cosem_getUInt32(e->parameters.byteArr, &e->transactionEndIndex)) != 0)
            {
                e->transactionStartIndex = e->transactionEndIndex = 0;
            }
            else
            {
                //If start index is too high.
                if (e->transactionStartIndex > pg->entriesInUse)
                {
                    e->transactionStartIndex = e->transactionEndIndex = 0;
                }

                //If end index is too high.
                if (e->transactionEndIndex > pg->entriesInUse)
                {
                    e->transactionEndIndex = pg->entriesInUse;
                }

                //Get index in ring buffer.
            }
        }
    }

    else
    {
        e->transactionStartIndex ++;
    }


    bb_clear(e->value.byteArr);

    if (ret == 0 && first)
    {
        if (e->transactionEndIndex == 0)
        {
            ret = cosem_setArray(e->value.byteArr, 0);
        }
        else
        {
            ret = cosem_setArray(e->value.byteArr, (uint16_t)(e->transactionEndIndex - e->transactionStartIndex + 1));
        }
    }

    if (ret == 0 && e->transactionEndIndex != 0)
    {
        //Loop items.
        uint32_t pos;
        gxtime tm;
        uint16_t pduSize;
        uint16_t dataSize = 0;
        uint8_t columnSizes[13];
        DLMS_DATA_TYPE dataTypes[13];
        Load_profile_data_t tmp_his_data; // 装日志数据的容器

        getProfileGenericBufferColumnSizes(pg, dataTypes, columnSizes, &dataSize);

        //Append data.
        if (ret == 0 && dataSize != 0)
        {
            for (pos = e->transactionStartIndex - 1; pos != e->transactionEndIndex; ++pos)
            {
                // 每次加之前都临时存一下目前的数据大小
                pduSize = e->value.byteArr->size;

                // 开辟数组空间
                if ((ret = cosem_setStructure(e->value.byteArr, pg->captureObjects.size)) != 0)
                {
                    break;
                }

                // 要遍历的loadprofile读取项
                uint8_t colIndex;
                gxTarget* it;
                // 根据数据的index, 获取对应的元数据块信息
                BlockIndex target_bi =  find_block_by_index(pos + 1);
                // 数据读取
                read_1_flash_records_from_addr(target_bi.block_addr + (target_bi.find_data_off)* RECORD_SIZE, &tmp_his_data);

                //Loop capture columns and get values.
                for (colIndex = 0; colIndex != pg->captureObjects.size; ++colIndex)// loadprofile项赋值
                {
                    // 一 条数据的所有列数据
                    if ((ret = arr_getByIndex(&pg->captureObjects, colIndex, (void * *)&it, sizeof(gxTarget))) == 0)
                    {
                        //Date time is saved in EPOCH to save space.
                        if ((it->target->objectType == DLMS_OBJECT_TYPE_CLOCK) && it->attributeIndex == 2)
                        {
                            uint32_t time = tmp_his_data.load_profile_time;
                            time_initUnix(&tm, time);
                            //Convert to meter time if UNIX time is not used.
                            //                            clock_utcToMeterTime(&clock1, &tm);

                            if ((ret = cosem_setDateTimeAsOctetString(e->value.byteArr, &tm)) != 0)
                            {
                                //Error is handled later.
                            }
                        }
                        else
                        {
                            //Append data type.
                            e->value.byteArr->data[e->value.byteArr->size] = dataTypes[colIndex];
                            ++e->value.byteArr->size;
                            // 数据复制到容器
                            memset(field_lnstr, 0, 30);    // 清除之前的字段字符串
                            hlp_getLogicalNameToString(it->target->logicalName, field_lnstr); // 将字段的ln转化成字符串

                            // 根据指定的字段赋值
                            if (memcmp(field_lnstr, LP_VOLT_A_LNSTR, strlen(LP_VOLT_A_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.volt_a, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, LP_VOLT_B_LNSTR, strlen(LP_VOLT_B_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.volt_b, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, LP_VOLT_C_LNSTR, strlen(LP_VOLT_C_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.volt_c, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, LP_CURRENT_A_LNSTR, strlen(LP_CURRENT_A_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.current_a, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, LP_CURRENT_B_LNSTR, strlen(LP_CURRENT_B_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.current_b, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, LP_CURRENT_C_LNSTR, strlen(LP_CURRENT_C_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.current_c, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, LP_ACT_ALL_ENERGY, strlen(LP_ACT_ALL_ENERGY)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.act_energy_all, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, LP_REACT_QI_ENERGY, strlen(LP_REACT_QI_ENERGY)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.react_energy_QI_all, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, LP_REACT_QII_ENERGY, strlen(LP_REACT_QII_ENERGY)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.react_energy_QII_all, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, LP_REACT_QIII_ENERGY, strlen(LP_REACT_QIII_ENERGY)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.react_energy_QIII_all, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, LP_REACT_QIV_ENERGY, strlen(LP_REACT_QIV_ENERGY)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.react_energy_QIV_all, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, LP_PF_LNSTR, strlen(LP_PF_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.power_factor, columnSizes[colIndex]);
                            }

                            e->value.byteArr->size += columnSizes[colIndex];
                        }
                    }

                    if (ret != 0)
                    {
                        break;
                    }

                    //If DPU is full.
                    if (e->value.byteArr->size > settings->maxPduSize)
                    {
                        ret = DLMS_ERROR_CODE_OUTOFMEMORY;
                        break;
                    }
                }

                if (ret != 0)
                {
                    //Don't set error if PDU is full.
                    if (ret == DLMS_ERROR_CODE_OUTOFMEMORY)
                    {
                        --e->transactionStartIndex;
                        e->value.byteArr->size = pduSize;
                        ret = 0;
                    }

                    break;
                }

                ++e->transactionStartIndex;
            }
        }
    }

    return ret;
}



/*******************************************************  历史数据 loadprofile   ********************************************************************/
// 捕获  历史数据, 并写入事件数据到flash
int capture_hisdata_ProfileGeneric(gxProfileGeneric * pg)
{
    unsigned char pos;
    uint8_t event_code;
    gxTarget* it;
    int ret = 0;
    char fileName[30];
    char field_lnstr[30];
    unsigned char pduBuff[PDU_MAX_PROFILE_GENERIC_COLUMN_SIZE];
    gxByteBuffer pdu;
    bb_attach(&pdu, pduBuff, 0, sizeof(pduBuff));
    gxValueEventArg e;
    ve_init(&e);
    uint16_t dataSize = 0;
    uint8_t columnSizes[50];
    DLMS_DATA_TYPE dataTypes[50];
    memset(&monthly_flash_hisdata, 0, FLASH_HIS_DATA_SIZE);   // 写入前, 清除容器数据

    //Update how many entries is used until buffer is full.
    if (pg->entriesInUse != pg->profileEntries)
    {
        //Total amount of the entries.
        ++pg->entriesInUse;
    }

    //Update values to the EEPROM.
    getProfileGenericBufferColumnSizes(pg, dataTypes, columnSizes, &dataSize);

    //Loop capture columns and get values.
    for (pos = 0; pos != pg->captureObjects.size; ++pos)
    {
        if ((ret = arr_getByIndex(&pg->captureObjects, pos, (void * *)&it, sizeof(gxTarget))) != 0)
        {
            break;
        }

        bb_clear(&pdu); // 每次循环, 清掉上次的数据

        //Date time is saved in EPOCH to save space. || it->target == BASE(unixTime)
        if ((it->target->objectType == DLMS_OBJECT_TYPE_CLOCK) && it->attributeIndex == 2)
        {
            gxtime tmp_gt = clock1.time;
            time_addMinutes(&tmp_gt, clock1.timeZone);
            e.value.ulVal = time_toUnixTime2(&tmp_gt);
            e.value.vt = DLMS_DATA_TYPE_UINT32;
            monthly_flash_hisdata.his_data_time = e.value.ulVal;
        }
        else
        {
            e.target = it->target;
            e.index = it->attributeIndex;
            e.value.byteArr = &pdu;
            e.value.vt = DLMS_DATA_TYPE_OCTET_STRING;

            if ((ret = cosem_getValue(&settings.base, &e)) != 0)
            {
                break;
            }

            memset(field_lnstr, 0, 30);    // 清除之前
            hlp_getLogicalNameToString(e.target->logicalName, field_lnstr); // 将字段的ln转化成字符串


            if (memcmp(field_lnstr, HIS_METERID_LNSTR, strlen(HIS_METERID_LNSTR)) == 0)
            {
                memcpy(monthly_flash_hisdata.meter_num, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_BAT_LNSTR, strlen(HIS_BAT_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.bat_capacity, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FAEGY_R1_LNSTR, strlen(HIS_FAEGY_R1_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_act_energy_r1, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FAEGY_R2_LNSTR, strlen(HIS_FAEGY_R2_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_act_energy_r2, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FAEGY_R3_LNSTR, strlen(HIS_FAEGY_R3_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_act_energy_r3, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FAEGY_R4_LNSTR, strlen(HIS_FAEGY_R4_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_act_energy_r4, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FAEGY_R5_LNSTR, strlen(HIS_FAEGY_R5_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_act_energy_r5, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FAEGY_R6_LNSTR, strlen(HIS_FAEGY_R6_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_act_energy_r6, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FAEGY_R7_LNSTR, strlen(HIS_FAEGY_R7_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_act_energy_r7, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FAEGY_R8_LNSTR, strlen(HIS_FAEGY_R8_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_act_energy_r8, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FAEGY_ALL_LNSTR, strlen(HIS_FAEGY_ALL_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_act_energy, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RAEGY_R1_LNSTR, strlen(HIS_RAEGY_R1_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_act_energy_r1, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RAEGY_R2_LNSTR, strlen(HIS_RAEGY_R2_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_act_energy_r2, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RAEGY_R3_LNSTR, strlen(HIS_RAEGY_R3_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_act_energy_r3, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RAEGY_R4_LNSTR, strlen(HIS_RAEGY_R4_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_act_energy_r4, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RAEGY_R5_LNSTR, strlen(HIS_RAEGY_R5_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_act_energy_r5, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RAEGY_R6_LNSTR, strlen(HIS_RAEGY_R6_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_act_energy_r6, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RAEGY_R7_LNSTR, strlen(HIS_RAEGY_R7_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_act_energy_r7, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RAEGY_R8_LNSTR, strlen(HIS_RAEGY_R8_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_act_energy_r8, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RAEGY_ALL_LNSTR, strlen(HIS_RAEGY_ALL_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_act_energy, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_ACTEGY_ALL_LENSTR, strlen(HIS_ACTEGY_ALL_LENSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.act_energy_all, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FREGY_R1_LNSTR, strlen(HIS_FREGY_R1_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_react_energy_r1, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FREGY_R2_LNSTR, strlen(HIS_FREGY_R2_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_react_energy_r2, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FREGY_R3_LNSTR, strlen(HIS_FREGY_R3_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_react_energy_r3, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FREGY_R4_LNSTR, strlen(HIS_FREGY_R4_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_react_energy_r4, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FREGY_R5_LNSTR, strlen(HIS_FREGY_R5_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_react_energy_r5, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FREGY_R6_LNSTR, strlen(HIS_FREGY_R6_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_react_energy_r6, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FREGY_R7_LNSTR, strlen(HIS_FREGY_R7_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_react_energy_r7, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FREGY_R8_LNSTR, strlen(HIS_FREGY_R8_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_react_energy_r8, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_FREGY_ALL_LNSTR, strlen(HIS_FREGY_ALL_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_react_energy_all, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RREGY_R1_LNSTR, strlen(HIS_RREGY_R1_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_react_energy_r1, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RREGY_R2_LNSTR, strlen(HIS_RREGY_R2_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_react_energy_r2, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RREGY_R3_LNSTR, strlen(HIS_RREGY_R3_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_react_energy_r3, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RREGY_R4_LNSTR, strlen(HIS_RREGY_R4_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_react_energy_r4, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RREGY_R5_LNSTR, strlen(HIS_RREGY_R5_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_react_energy_r5, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RREGY_R6_LNSTR, strlen(HIS_RREGY_R6_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_react_energy_r6, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RREGY_R7_LNSTR, strlen(HIS_RREGY_R7_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_react_energy_r7, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RREGY_R8_LNSTR, strlen(HIS_RREGY_R8_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_react_energy_r8, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_RREGY_ALL_LNSTR, strlen(HIS_RREGY_ALL_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_react_energy_all, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_QIEGY_LNSTR, strlen(HIS_QIEGY_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_react_energy_QI, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_QIIEGY_LNSTR, strlen(HIS_QIIEGY_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.for_react_energy_QII, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_QIIIEGY_LNSTR, strlen(HIS_QIIIEGY_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_react_energy_QIII, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

            if (memcmp(field_lnstr, HIS_QIVEGY_LNSTR, strlen(HIS_QIVEGY_LNSTR)) == 0)
            {
                memcpy(&monthly_flash_hisdata.reve_react_energy_QIV, &e.value.byteArr->data[1], e.value.byteArr->size - 1);
            }

        }
    }

    flash_his_data_save();

    if (ret != 0)
    {
        //Total amount of the entries.
        --pg->entriesInUse;
    }

    Delay_ms(10);
    flash_data_write_flag = 0;
    return ret;
}



// 生成 历史数据
void loadprofile_hisdata_generate(void)
{
    if (flash_data_write_flag == 0)
    {
        flash_data_write_flag = 1;
        capture_hisdata_ProfileGeneric(&loadpf_hisdata);
    }
}


int getProfileGenericDataByRangeFromRingBuffer_hisdata(
    dlmsSettings * settings,
    const char *fileName,
    gxValueEventArg * e)
{
    int ret = 0;
    gxtime start;
    gxtime end;
    uint32_t pos; // flash数据起始查找地址
    uint32_t last = 0;
    gxObject* obj = NULL;
    short index;

    if ((ret = getRestrictingObject(settings, e, &obj, &index)) != 0)
    {
        return ret;
    }

    //Get all data if there are no sort object.
    uint32_t s = 0;
    uint32_t l = 0xFFFFFFFF;

    //Check sort object
    if (e->parameters.byteArr->position < e->parameters.byteArr->size)
    {
        if (e->parameters.byteArr->data[e->parameters.byteArr->position] == DLMS_DATA_TYPE_OCTET_STRING)
        {
            if ((ret = cosem_getDateTimeFromOctetString(e->parameters.byteArr, &start)) != 0 ||
                    (ret = cosem_getDateTimeFromOctetString(e->parameters.byteArr, &end)) != 0)
            {
                return ret;
            }

            time_addMinutes(&start, clock1.timeZone);
            s = time_toUnixTime2(&start);
            time_addMinutes(&end, clock1.timeZone);
            l = time_toUnixTime2(&end);
        }
        else if (e->parameters.byteArr->data[e->parameters.byteArr->position] == DLMS_DATA_TYPE_UINT32)
        {
            if ((ret = cosem_getUInt32(e->parameters.byteArr, &s)) != 0 ||
                    (ret = cosem_getUInt32(e->parameters.byteArr, &l)) != 0)
            {
                return ret;
            }
        }
    }

    gxProfileGeneric* pg = (gxProfileGeneric*)e->target;

    if (pg->entriesInUse != 0)
    {
        Monthly_FLASH_DATA_T tmp_hisdata; // 临时读取事件对象容器
        uint32_t flash_read_addr  = FLASH_HIS_EMDATA_START_ADDR; //根据loadprofile类型, 动态获取flash读取地址
        uint8_t hisdata_index =	em_his_data_num_index.his_data_flash_index ; // 不同日志,不同的全局变量索引
        uint8_t data_read_index;	// 实际读取数据的索引

        for (pos = 0; pos != pg->entriesInUse; ++pos)   //从起始位置遍历到最大位置
        {
            if (pg->entriesInUse != 12)  // 如果没有覆盖, 从收地址开始读
            {
                data_read_index = pos;
            }
            else     // 如果开始覆盖了, 那么从当前索引位置开始读
            {
                data_read_index  = (hisdata_index + pos) % 12;
            }

            //数据读取
            flash_Read((uint8_t *)&tmp_hisdata,  flash_read_addr + data_read_index * FLASH_HIS_DATA_SIZE,  FLASH_HIS_DATA_SIZE);

            //If value is inside of start and end time. 如果数据在起始和结束时间之间
            if (tmp_hisdata.his_data_time >= s && tmp_hisdata.his_data_time <= l)
            {
                if (last == 0)
                {
                    //Save end position if we have only one row.
                    e->transactionEndIndex = e->transactionStartIndex = 1 + pos;
                }
                else
                {
                    e->transactionEndIndex = pos + 1;
                }

                // 更新上一条数据时间戳
                last = tmp_hisdata.his_data_time;
            }
            else     // 数据时间不在范围内
            {
                if (last != 0)   // 已经找到过, 可以结束遍历了
                {
                    break;
                }
            }
        }
    }

    return ret;
}




// 读取 历史数据loadprofile 概要信息函数
int readProfileGeneric_hisdata(
    dlmsSettings * settings,
    gxProfileGeneric * pg,
    gxValueEventArg * e)
{
    unsigned char first = e->transactionEndIndex == 0;
    int ret = 0;
    char fileName[30];
    char field_lnstr[30]; // 字段obis 字符串
    e->byteArray = 1;
    e->handled = 1;

    // If reading first time.
    if (first)
    {
        // 读全部
        if (e->selector == 0)
        {
            e->transactionStartIndex = 1;
            e->transactionEndIndex = pg->entriesInUse;
        }
        // 指定时间读
        else if (e->selector == 1)
        {
            // 读 起始和结束index
            //Read by entry. Find start and end index from the ring buffer.
            if ((ret = getProfileGenericDataByRangeFromRingBuffer_hisdata(settings, fileName, e)) != 0)
            {
                e->transactionStartIndex = e->transactionEndIndex = 0;
            }
        }
        // 指定条数读
        else if (e->selector == 2)
        {
            if ((ret = cosem_checkStructure(e->parameters.byteArr, 4)) != 0 ||
                    (ret = cosem_getUInt32(e->parameters.byteArr, &e->transactionStartIndex)) != 0 ||
                    (ret = cosem_getUInt32(e->parameters.byteArr, &e->transactionEndIndex)) != 0)
            {
                e->transactionStartIndex = e->transactionEndIndex = 0;
            }
            else
            {
                //If start index is too high.
                if (e->transactionStartIndex > pg->entriesInUse)
                {
                    e->transactionStartIndex = e->transactionEndIndex = 0;
                }

                //If end index is too high.
                if (e->transactionEndIndex > pg->entriesInUse)
                {
                    e->transactionEndIndex = pg->entriesInUse;
                }

                //Get index in ring buffer.
            }
        }
    }
    else
    {
//		e->transactionStartIndex --;
    }

    bb_clear(e->value.byteArr);

    if (ret == 0 && first)
    {
        if (e->transactionEndIndex == 0)
        {
            ret = cosem_setArray(e->value.byteArr, 0);
        }
        else
        {
            ret = cosem_setArray(e->value.byteArr, (uint16_t)(e->transactionEndIndex - e->transactionStartIndex + 1));
        }
    }

    if (ret == 0 && e->transactionEndIndex != 0)
    {
        //Loop items.
        uint32_t pos;
        gxtime tm;
        uint16_t pduSize;
        uint16_t dataSize = 0;
        uint8_t columnSizes[50];
        DLMS_DATA_TYPE dataTypes[50];
        getProfileGenericBufferColumnSizes(pg, dataTypes, columnSizes, &dataSize);

        //Append data.
        if (ret == 0 && dataSize != 0)
        {
            for (pos = e->transactionStartIndex - 1; pos != e->transactionEndIndex; ++pos)
            {
                pduSize = e->value.byteArr->size; // 每次加之前都临时存一下目前的数据大小

                if ((ret = cosem_setStructure(e->value.byteArr, pg->captureObjects.size)) != 0)
                {
                    break;
                }


                uint8_t colIndex;
                gxTarget* it;
                // 根据数据的index, 获取对应的元数据块信息
                // 数据读取
                Monthly_FLASH_DATA_T tmp_his_data = {0}; // 装日志数据的容器
                get_hisdata_by_offset(pos, &tmp_his_data);

                //Loop capture columns and get values.
                for (colIndex = 0; colIndex != pg->captureObjects.size; ++colIndex)
                {
                    // 一条数据的所有列数据
                    if ((ret = arr_getByIndex(&pg->captureObjects, colIndex, (void * *)&it, sizeof(gxTarget))) == 0)
                    {
                        //Date time is saved in EPOCH to save space.
                        if ((it->target->objectType == DLMS_OBJECT_TYPE_CLOCK) && it->attributeIndex == 2)
                        {
                            uint32_t time = tmp_his_data.his_data_time;
                            time_initUnix(&tm, time);

                            if ((ret = cosem_setDateTimeAsOctetString(e->value.byteArr, &tm)) != 0)
                            {
                                //Error is handled later.
                            }
                        }
                        else
                        {
                            //Append data type.
                            e->value.byteArr->data[e->value.byteArr->size] = dataTypes[colIndex];
                            ++e->value.byteArr->size;
                            // 数据复制到容器
                            memset(field_lnstr, 0, 30);    // 清除之前的字段字符串
                            hlp_getLogicalNameToString(it->target->logicalName, field_lnstr); // 将字段的ln转化成字符串

                            if (memcmp(field_lnstr, HIS_METERID_LNSTR, strlen(HIS_METERID_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], tmp_his_data.meter_num, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_BAT_LNSTR, strlen(HIS_BAT_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.bat_capacity, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FAEGY_R1_LNSTR, strlen(HIS_FAEGY_R1_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_act_energy_r1, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FAEGY_R2_LNSTR, strlen(HIS_FAEGY_R2_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_act_energy_r2, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FAEGY_R3_LNSTR, strlen(HIS_FAEGY_R3_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_act_energy_r3, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FAEGY_R4_LNSTR, strlen(HIS_FAEGY_R4_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_act_energy_r4, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FAEGY_R5_LNSTR, strlen(HIS_FAEGY_R5_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_act_energy_r5, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FAEGY_R6_LNSTR, strlen(HIS_FAEGY_R6_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_act_energy_r6, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FAEGY_R7_LNSTR, strlen(HIS_FAEGY_R7_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_act_energy_r7, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FAEGY_R8_LNSTR, strlen(HIS_FAEGY_R8_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_act_energy_r8, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FAEGY_ALL_LNSTR, strlen(HIS_FAEGY_ALL_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_act_energy, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RAEGY_R1_LNSTR, strlen(HIS_RAEGY_R1_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_act_energy_r1, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RAEGY_R2_LNSTR, strlen(HIS_RAEGY_R2_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_act_energy_r2, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RAEGY_R3_LNSTR, strlen(HIS_RAEGY_R3_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_act_energy_r3, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RAEGY_R4_LNSTR, strlen(HIS_RAEGY_R4_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_act_energy_r4, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RAEGY_R5_LNSTR, strlen(HIS_RAEGY_R5_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_act_energy_r5, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RAEGY_R6_LNSTR, strlen(HIS_RAEGY_R6_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_act_energy_r6, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RAEGY_R7_LNSTR, strlen(HIS_RAEGY_R7_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_act_energy_r7, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RAEGY_R8_LNSTR, strlen(HIS_RAEGY_R8_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_act_energy_r8, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RAEGY_ALL_LNSTR, strlen(HIS_RAEGY_ALL_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_act_energy, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_ACTEGY_ALL_LENSTR, strlen(HIS_ACTEGY_ALL_LENSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.act_energy_all, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FREGY_R1_LNSTR, strlen(HIS_FREGY_R1_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_react_energy_r1, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FREGY_R2_LNSTR, strlen(HIS_FREGY_R2_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_react_energy_r2, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FREGY_R3_LNSTR, strlen(HIS_FREGY_R3_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_react_energy_r3, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FREGY_R4_LNSTR, strlen(HIS_FREGY_R4_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_react_energy_r4, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FREGY_R5_LNSTR, strlen(HIS_FREGY_R5_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_react_energy_r5, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FREGY_R6_LNSTR, strlen(HIS_FREGY_R6_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_react_energy_r6, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FREGY_R7_LNSTR, strlen(HIS_FREGY_R7_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_react_energy_r7, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FREGY_R8_LNSTR, strlen(HIS_FREGY_R8_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_react_energy_r8, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_FREGY_ALL_LNSTR, strlen(HIS_FREGY_ALL_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_react_energy_all, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RREGY_R1_LNSTR, strlen(HIS_RREGY_R1_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_react_energy_r1, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RREGY_R2_LNSTR, strlen(HIS_RREGY_R2_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_react_energy_r2, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RREGY_R3_LNSTR, strlen(HIS_RREGY_R3_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_react_energy_r3, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RREGY_R4_LNSTR, strlen(HIS_RREGY_R4_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_react_energy_r4, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RREGY_R5_LNSTR, strlen(HIS_RREGY_R5_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_react_energy_r5, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RREGY_R6_LNSTR, strlen(HIS_RREGY_R6_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_react_energy_r6, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RREGY_R7_LNSTR, strlen(HIS_RREGY_R7_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_react_energy_r7, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RREGY_R8_LNSTR, strlen(HIS_RREGY_R8_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_react_energy_r8, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_RREGY_ALL_LNSTR, strlen(HIS_RREGY_ALL_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_react_energy_all, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_QIEGY_LNSTR, strlen(HIS_QIEGY_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_react_energy_QI, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_QIIEGY_LNSTR, strlen(HIS_QIIEGY_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.for_react_energy_QII, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_QIIIEGY_LNSTR, strlen(HIS_QIIIEGY_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_react_energy_QIII, columnSizes[colIndex]);
                            }

                            if (memcmp(field_lnstr, HIS_QIVEGY_LNSTR, strlen(HIS_QIVEGY_LNSTR)) == 0)
                            {
                                memcpy(&e->value.byteArr->data[e->value.byteArr->size], &tmp_his_data.reve_react_energy_QIV, columnSizes[colIndex]);
                            }


                            e->value.byteArr->size += columnSizes[colIndex];
                        }
                    }

                    if (ret != 0)
                    {
                        break;
                    }

                    //If DPU is full.
                    if (e->value.byteArr->size > settings->maxPduSize)
                    {
                        ret = DLMS_ERROR_CODE_OUTOFMEMORY;
                        break;
                    }
                }

                if (ret != 0)
                {
                    //Don't set error if PDU is full.
                    if (ret == DLMS_ERROR_CODE_OUTOFMEMORY)
                    {
                        --e->transactionStartIndex;
                        e->value.byteArr->size = pduSize;
                        ret = 0;
                    }

                    break;
                }

                ++e->transactionStartIndex;
            }
        }
    }

    return ret;
}






// 通用的处理loadprofile动作的函数
void handleProfileGenericActions(
    gxValueEventArg * it)
{
    if (it->index == 1)
    {
        // reset
        char fileName[30];
        //        getProfileGenericFileName((gxProfileGeneric*)it->target, fileName);
        // Profile generic clear is called. Clear data.
        ((gxProfileGeneric*)it->target)->entriesInUse = 0; // 清除事件数量

        // 负荷曲线数据数据重置
        if (it->target == BASE(loadpf_data))
        {
            flash_loadprofile_lpdata_reset();
        }
        // 历史数据数量重置
        else if (it->target == BASE(loadpf_hisdata))
        {
            flash_loadprofile_hisdata_numindex_reset();
        }
        // 上盖开盖日志重置
        else if (it->target == BASE(loadpf_upcover_open_event))
        {
            memset(&event_num_index.meter_up_open_cover, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 上盖关盖日志重置
        else if (it->target == BASE(loadpf_upcover_close_event))
        {
            memset(&event_num_index.meter_up_close_cover, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 终端盖开盖日志重置
        else if (it->target == BASE(loadpf_termcover_open_event))
        {
            memset(&event_num_index.meter_terminal_open_cover, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 终端盖关盖日志重置
        else if (it->target == BASE(loadpf_termcover_close_event))
        {
            memset(&event_num_index.meter_terminal_close_cover, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 通讯盖开盖日志重置
        else if (it->target == BASE(loadpf_commcover_open_event))
        {
            memset(&event_num_index.meter_communicate_open_cover, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 通讯端盖关盖日志重置
        else if (it->target == BASE(loadpf_commcover_close_event))
        {
            memset(&event_num_index.meter_communicate_close_cover, 0, EVENT_INDEX_SIZE);
            \
            flash_event_num_index_stroage();
        }
        // 上电事件日志重置
        else if (it->target == BASE(loadpf_power_up_event))
        {
            memset(&event_num_index.meter_power_up, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 掉电事件日志重置
        else if (it->target == BASE(loadpf_power_down_event))
        {
            memset(&event_num_index.meter_power_down, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 电池欠压事件日志重置
        else if (it->target == BASE(loadpf_bat_low_event))
        {
            memset(&event_num_index.meter_bat_low, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 磁检测事件日志重置
        else if (it->target == BASE(loadpf_magnetic_event))
        {
            memset(&event_num_index.meter_magnetic, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 旁路事件日志重置
        else if (it->target == BASE(loadpf_bypass_event))
        {
            memset(&event_num_index.meter_bypass, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // IC刷卡日志重置
        else if (it->target == BASE(loadpf_ic_event))
        {
            memset(&event_num_index.meter_ic, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 过载日志重置
        else if (it->target == BASE(loadpf_overpower_event))
        {
            memset(&event_num_index.meter_over_power, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 过流日志重置
        else if (it->target == BASE(loadpf_overcurrent_event))
        {
            memset(&event_num_index.meter_over_current, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 过压日志重置
        else if (it->target == BASE(loadpf_overvolt_event))
        {
            memset(&event_num_index.meter_over_volt, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 欠压日志重置
        else if (it->target == BASE(loadpf_lowvolt_event))
        {
            memset(&event_num_index.meter_low_volt, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 反向日志重置
        else if (it->target == BASE(loadpf_reverse_event))
        {
            memset(&event_num_index.meter_reverse, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 缺相日志重置
        else if (it->target == BASE(loadpf_missphase_event))
        {
            memset(&event_num_index.meter_missphase, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 错误相位连接日志重置
        else if (it->target == BASE(loadpf_errphase_event))
        {
            memset(&event_num_index.meter_errphase, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 高温日志重置
        else if (it->target == BASE(loadpf_hightemp_event))
        {
            memset(&event_num_index.meter_hightemp, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 低温日志重置
        else if (it->target == BASE(loadpf_lowtemp_event))
        {
            memset(&event_num_index.meter_lowtemp, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }
        // 掉零线日志重置
        else if (it->target == BASE(loadpf_neutralerr_event))
        {
            memset(&event_num_index.meter_neutralerr, 0, EVENT_INDEX_SIZE);
            flash_event_num_index_stroage();
        }

    }
    else if (it->index == 2)
    {
        // 捕获数据
        //Increase power value before each load profile read to increase the value.
        //This is needed for demo purpose only.
        if (it->target == BASE(loadpf_data))
        {
            capture_loadprofile_ProfileGeneric(((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_hisdata))
        {
            capture_hisdata_ProfileGeneric(((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_upcover_open_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_UP_COVER_OPEN, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_upcover_close_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_UP_COVER_CLOSE, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_termcover_open_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_TERMINAL_COVER_OPEN, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_termcover_close_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_TERMINAL_COVER_CLOSE, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_commcover_open_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_COMMUNICATE_COVER_OPEN, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_commcover_close_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_COMMUNICATE_COVER_CLOSE, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_power_up_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_POWER_UP, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_power_down_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_POWER_DOWN, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_bat_low_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_BAT_LOW, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_magnetic_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_MAGNETIC, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_bypass_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_BYPASS, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_ic_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_IC, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_overpower_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_OVERPOWER, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_overcurrent_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_OVERCURRENT, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_overvolt_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_OVERVOLT, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_lowvolt_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_LOWVOLT, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_reverse_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_REVERSE, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_missphase_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_MISSPHASE, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_errphase_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_ERRPHASE, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_hightemp_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_HIGHTEMP, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_lowtemp_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_LOWTEMP, ((gxProfileGeneric*)it->target));
        }
        else if (it->target == BASE(loadpf_neutralerr_event))
        {
            loadprofile_updateEventState(GURUX_EVENT_CODES_NEUTRALERR, ((gxProfileGeneric*)it->target));
        }
    }
}

uint32_t SERIALIZER_SIZE()
{
    //TODO: handle serialization. Serialization depends from the board that is not implemented.
    //    return sizeof(SERIALIZE_BUFFER);
    return 0;
}

//Read byte
extern int SERIALIZER_LOAD(uint32_t index, uint32_t count, void* value)
{
    //TODO: handle serialization. Serialization depends from the board that is not implemented.
    //    uint16_t pos;
    //    if (value == NULL) {
    //        return DLMS_ERROR_CODE_SERIALIZATION_LOAD_FAILURE;
    //    }
    //    unsigned char *p = (unsigned char*)value;
    //    for (pos = 0; pos != count; ++pos) {
    //        *p = SERIALIZE_BUFFER[index + pos];
    //        ++p;
    //    }
    return 0;
}

//Write byte
extern int SERIALIZER_SAVE(uint32_t index, uint32_t count, const void* value)
{
    //TODO: handle serialization. Serialization depends from the board that is not implemented.
    //    uint16_t pos;
    //    if (value == NULL) {
    //        return DLMS_ERROR_CODE_SERIALIZATION_SAVE_FAILURE;
    //    }
    //    if (!((index + count) < sizeof(SERIALIZE_BUFFER))) {
    //        return DLMS_ERROR_CODE_OUTOFMEMORY;
    //    }
    //    unsigned char *p = (unsigned char*)value;
    //    for (pos = 0; pos != count; ++pos) {
    //        SERIALIZE_BUFFER[index + pos] = *p;
    //        ++p;
    //    }
    return 0;
}


///////////////////////////////////////////////////////////////////////
// Write trace to the serial port.
//
// This can be used for debugging.
///////////////////////////////////////////////////////////////////////
void GXTRACE(const char* str, const char* data)
{
}

///////////////////////////////////////////////////////////////////////
// Write trace to the serial port.
//
// This can be used for debugging.
///////////////////////////////////////////////////////////////////////
void GXTRACE_INT(const char* str, int32_t value)
{
}

/////////////////////////////////////////////////////////////////////////////
// Save data to the EEPROM.
//
// Only updated value is saved. This is done because write to EEPROM is slow
// and there is a limit how many times value can be written to the EEPROM.
/////////////////////////////////////////////////////////////////////////////
int saveSettings(gxObject * savedObject, uint16_t savedAttributes)
{
    int ret = 0;
    serializerSettings.savedObject = savedObject;
    serializerSettings.savedAttributes = savedAttributes;

    if ((ret = ser_saveObjects(&serializerSettings, ALL_OBJECTS, sizeof(ALL_OBJECTS) / sizeof(ALL_OBJECTS[0]))) != 0)
    {
        GXTRACE_INT(GET_STR_FROM_EEPROM("saveObjects failed: "), ret);
    }
    else
    {
        GXTRACE_INT(GET_STR_FROM_EEPROM("saveObjects succeeded. Index: "), serializerSettings.updateStart);
        GXTRACE_INT(GET_STR_FROM_EEPROM("Count: "), serializerSettings.updateEnd - serializerSettings.updateStart);
    }

    return ret;
}


/////////////////////////////////////////////////////////////////////////////
// Load data from the EEPROM.
// Returns serialization version or zero if data is not saved.
/////////////////////////////////////////////////////////////////////////////
int loadSettings()
{
    int ret = 0;
    serializerSettings.position = 0;

    //MIKKO ret = ser_loadObjects(&settings.base, &serializerSettings, ALL_OBJECTS, sizeof(ALL_OBJECTS) / sizeof(ALL_OBJECTS[0]));
    if (ret != 0)
    {
        GXTRACE_INT(GET_STR_FROM_EEPROM("Failed to load settings from EEPROM."), serializerSettings.position);
    }

    return ret;
}

///////////////////////////////////////////////////////////////////////
//This method adds example Logical Name Association object.
///////////////////////////////////////////////////////////////////////
int addAssociation()
{
    //	const unsigned char ln[6] = { 0, 0, 40, 0, 1, 255 };
    //	cosem_init2(BASE(association), DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME, ln);
    //	//Only Logical Device Name is add to this Association View.
    //	//Use this if you  need to save heap.
    //	oa_attach(&association.objectList, ALL_OBJECTS, sizeof(ALL_OBJECTS) / sizeof(ALL_OBJECTS[0]));
    //	bb_addString(&association.secret, "Gurux");
    //	association.authenticationMechanismName.mechanismId = DLMS_AUTHENTICATION_NONE;
    //	return 0;
    int ret;
    const unsigned char ln[6] = {0, 0, 40, 0, 4, 255};

    if ((ret = INIT_OBJECT(association, DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME, ln)) == 0)
    {
        // All objects are shown also without authentication.
        OA_ATTACH(association.objectList, ALL_OBJECTS);
        // Uncomment this if you want to show only part of the objects without authentication.
        //    OA_ATTACH(associationNone.objectList, NONE_OBJECTS);
        association.authenticationMechanismName.mechanismId = DLMS_AUTHENTICATION_HIGH_GMAC;
        association.clientSAP = 0x10; //test_sz   0x10;
        // Max PDU is half of PDU size. This is for demonstration purposes only.
        association.xDLMSContextInfo.maxSendPduSize = association.xDLMSContextInfo.maxReceivePduSize = PDU_BUFFER_SIZE / 2;
        association.xDLMSContextInfo.conformance = DLMS_CONFORMANCE_GET;
        bb_addString(&association.secret, "Gurux");
    }

    return ret;
}



///////////////////////////////////////////////////////////////////////
//This method adds example clock object.
///////////////////////////////////////////////////////////////////////
int addClockObject()
{
    int ret = 0;
    //Add default clock. Clock's Logical Name is 0.0.1.0.0.255.
    const unsigned char ln[6] = { 0, 0, 1, 0, 0, 255 };

    if ((ret = INIT_OBJECT(clock1, DLMS_OBJECT_TYPE_CLOCK, ln)) == 0)
    {
        //Set default values.
        time_init(&clock1.begin, -1, 3, -1, 2, 0, 0, 0, 0); // 起始时间
        clock1.begin.extraInfo = DLMS_DATE_TIME_EXTRA_INFO_LAST_DAY;	// 开始时间额外信息
        time_init(&clock1.end, -1, 10, -1, 3, 0, 0, 0, 0);	// 结束时间
        clock1.end.extraInfo = DLMS_DATE_TIME_EXTRA_INFO_LAST_DAY;	// 结束时间额外信息
        time_init(&clock1.presetTime, 2025, 4, 25, 14, 0, 0, 0, 0); // 预设时间
        clock1.presetTime.extraInfo = DLMS_DATE_TIME_EXTRA_INFO_DST_BEGIN;	// 预设时间额外信息
        //Meter is using UTC time zone.
        clock1.timeZone = MainData.em_special.meter_save_rtime.time_zone; // 时区
        clock1.clockBase = DLMS_CLOCK_BASE_CRYSTAL;
    }

    //Set default clock.
    settings.defaultClock = &clock1;
    return ret;
}


/***************************  添加data object类型的公共函数   *****************************/

int addDataObject(void)
{
    int ret = 0;
    uint8_t ln[6] = {0};
    Init_data_object_t temp_init_obj;

    for (int i = 0 ; i < sizeof(data_object_arr) / sizeof(Init_data_object_t) ;
            i++)  // 将data obj数组中的全部数据进行对象地址赋值初始化
    {
        temp_init_obj = data_object_arr[i];
        memset(ln, 0, 6);
        memcpy(ln, temp_init_obj.ln, 6);    // 复制数组中的逻辑设备名
        ret |= INIT_OBJECT((*temp_init_obj.gxData_ptr), DLMS_OBJECT_TYPE_DATA, ln);

        switch (temp_init_obj.data_type)
        {
            case OCTER_STRING:
                (temp_init_obj.gxData_ptr->value).size = temp_init_obj.data_size; // 数据大小
                temp_init_obj.gxData_ptr->value.capacity = temp_init_obj.data_arr_capacity; // 容器大小
                temp_init_obj.gxData_ptr->value.vt = (DLMS_DATA_TYPE)(DLMS_DATA_TYPE_BYREF | DLMS_DATA_TYPE_STRING);
                temp_init_obj.gxData_ptr->value.pVal = temp_init_obj.data_ptr; // 数据地址赋值
                break;

            case UINT8_DT:	// 无类型的uint8
                GX_BOOL_BYREF(temp_init_obj.gxData_ptr->value, *((int8_t *)temp_init_obj.data_ptr));
                break;

            case UINT32_DT:	// 无类型的uint32
                GX_UINT32_BYREF(temp_init_obj.gxData_ptr->value, *((uint32_t *)temp_init_obj.data_ptr));
                break;

            case INT16_DT:
                GX_INT16_BYREF(temp_init_obj.gxData_ptr->value, *((int16_t *)temp_init_obj.data_ptr));
                break;

            case INT32_DT:
                GX_INT32_BYREF(temp_init_obj.gxData_ptr->value, *((int32_t *)temp_init_obj.data_ptr));
                break;

            case UINT16_DT:
                GX_UINT16_BYREF(temp_init_obj.gxData_ptr->value, *((uint16_t *)temp_init_obj.data_ptr));
                break;

            case BIT_STRING: // bit string类型, 主要是事件标记
                (temp_init_obj.gxData_ptr->value).size = temp_init_obj.data_size; // 数据大小
                temp_init_obj.gxData_ptr->value.capacity = temp_init_obj.data_arr_capacity; // 容器大小
                temp_init_obj.gxData_ptr->value.vt = (DLMS_DATA_TYPE)(DLMS_DATA_TYPE_BYREF | DLMS_DATA_TYPE_BIT_STRING);
                temp_init_obj.gxData_ptr->value.pVal = temp_init_obj.data_ptr; // 数据地址赋值
                break;

            case FLOAT_DT:	// 无类型的uint32
                GX_FLOAT_BYREF(temp_init_obj.gxData_ptr->value, *((float_t *)temp_init_obj.data_ptr));
                break;

            default:
                break;
        }
    }

    return ret;
}


/***************************  添加register object类型的公共函数   *****************************/

int addRegisterObject(void)
{
    int ret = 0;
    uint8_t ln[6] = {0};
    Init_register_object_t temp_init_obj;

    for (int i = 0 ; i < sizeof(register_object_arr) / sizeof(Init_register_object_t) ;
            i++)   // 将register obj数组中的全部数据进行对象地址赋值初始化
    {
        temp_init_obj = register_object_arr[i];
        memset(ln, 0, 6);
        memcpy(ln, temp_init_obj.ln, 6);    // 复制数组中的逻辑设备名
        ret |= INIT_OBJECT((*temp_init_obj.gxData_ptr), DLMS_OBJECT_TYPE_REGISTER, ln);

        switch (temp_init_obj.data_type)
        {
            case FLOAT_DT: // float
                GX_FLOAT_BYREF(temp_init_obj.gxData_ptr->value, *((float *)temp_init_obj.data_ptr));
                temp_init_obj.gxData_ptr->unit = temp_init_obj.data_unit; //数据单位
                temp_init_obj.gxData_ptr->scaler = 0; // 小数偏移位
                break;

            case UINT32_DT:
                GX_UINT32_BYREF(temp_init_obj.gxData_ptr->value, *((uint32_t *)temp_init_obj.data_ptr));
                temp_init_obj.gxData_ptr->unit = temp_init_obj.data_unit; //数据单位
                temp_init_obj.gxData_ptr->scaler = register_object_arr[i].scaler; // 小数偏移位
                break;

            case INT16_DT:
                GX_INT16_BYREF(temp_init_obj.gxData_ptr->value, *((int16_t *)temp_init_obj.data_ptr));
                temp_init_obj.gxData_ptr->unit = temp_init_obj.data_unit; //数据单位
                temp_init_obj.gxData_ptr->scaler = register_object_arr[i].scaler; // 小数偏移位
                break;

            case INT32_DT:
                GX_INT32_BYREF(temp_init_obj.gxData_ptr->value, *((int32_t *)temp_init_obj.data_ptr));
                temp_init_obj.gxData_ptr->unit = temp_init_obj.data_unit; //数据单位
                temp_init_obj.gxData_ptr->scaler = register_object_arr[i].scaler; // 小数偏移位
                break;

            default:
                break;
        }
    }

    return ret;
}





///////////////////////////////////////////////////////////////////////
//Add IEC HDLC Setup object.
///////////////////////////////////////////////////////////////////////
int addIecHdlcSetup()
{
    int ret = 0;
    unsigned char ln[6] = { 0, 0, 22, 0, 0, 255 };

    if ((ret = INIT_OBJECT(hdlc, DLMS_OBJECT_TYPE_IEC_HDLC_SETUP, ln)) == 0)
    {
        hdlc.communicationSpeed = DLMS_BAUD_RATE_9600;
        hdlc.windowSizeReceive = hdlc.windowSizeTransmit = 1;
        hdlc.maximumInfoLengthTransmit = hdlc.maximumInfoLengthReceive = 128;
        hdlc.interCharachterTimeout = 10;
        hdlc.inactivityTimeout = 20;
        hdlc.deviceAddress = 0x10;
    }

    settings.hdlc = &hdlc;
    return ret;
}



//Add event code object.
int addEventCode()
{
    int ret;
    const unsigned char ln[6] = { 0, 0, 96, 11, 0, 255 };

    if ((ret = INIT_OBJECT(eventcode, DLMS_OBJECT_TYPE_DATA, ln)) == 0)
    {
        GX_UINT32(eventcode.value) = 0;
    }

    return ret;
}




/*  loadprofile 事件数据 添加函数 */
// 添加event loadprofile的共用函数
int addLoadprofileEventGeneric(void)
{
    int ret = 0;
    static gxTarget CAPTURE_OBBJECTS[8];
    uint8_t  ln[6] = {0};

    for (int i = 0; i < sizeof(lp_event_object_arr) / sizeof(Init_loadprofile_event_object_t) ; i++)
    {
        Init_loadprofile_event_object_t tmp_lp = lp_event_object_arr[i];
        memset(ln, 0, 6);
        memcpy(ln, tmp_lp.ln, 6);    // ln从数组中获取
        ret |= INIT_OBJECT((*tmp_lp.gx_pfG), DLMS_OBJECT_TYPE_PROFILE_GENERIC, ln);
        //We are using a ring buffer.
        tmp_lp.gx_pfG->sortMethod = DLMS_SORT_METHOD_FIFO;
        ///////////////////////////////////////////////////////////////////
        //Add 2 capture objects.
        ARR_ATTACH(tmp_lp.gx_pfG->captureObjects, CAPTURE_OBBJECTS, 8);
        //Add clock obect.
        CAPTURE_OBBJECTS[0].target = BASE(clock1);
        CAPTURE_OBBJECTS[0].attributeIndex = 2;
        CAPTURE_OBBJECTS[0].dataIndex = 1;
        //Add event_code.
        CAPTURE_OBBJECTS[1].target = BASE(eventcode);
        CAPTURE_OBBJECTS[1].attributeIndex = 2;
        CAPTURE_OBBJECTS[1].dataIndex = 2;

        CAPTURE_OBBJECTS[2].target = BASE(gx_current_L1);
        CAPTURE_OBBJECTS[2].attributeIndex = 2;
        CAPTURE_OBBJECTS[2].dataIndex = 3;

        CAPTURE_OBBJECTS[3].target = BASE(gx_current_L2);
        CAPTURE_OBBJECTS[3].attributeIndex = 2;
        CAPTURE_OBBJECTS[3].dataIndex = 4;

        CAPTURE_OBBJECTS[4].target = BASE(gx_current_L3);
        CAPTURE_OBBJECTS[4].attributeIndex = 2;
        CAPTURE_OBBJECTS[4].dataIndex = 5;

        CAPTURE_OBBJECTS[5].target = BASE(gx_volt_L1);
        CAPTURE_OBBJECTS[5].attributeIndex = 2;
        CAPTURE_OBBJECTS[5].dataIndex = 6;

        CAPTURE_OBBJECTS[6].target = BASE(gx_volt_L2);
        CAPTURE_OBBJECTS[6].attributeIndex = 2;
        CAPTURE_OBBJECTS[6].dataIndex = 7;

        CAPTURE_OBBJECTS[7].target = BASE(gx_volt_L3);
        CAPTURE_OBBJECTS[7].attributeIndex = 2;
        CAPTURE_OBBJECTS[7].dataIndex = 8;

        //Set clock to sort object.
        tmp_lp.gx_pfG->sortObject = BASE(clock1);
        tmp_lp.gx_pfG->sortObjectAttributeIndex = 2;
        //Count how many rows fit to the buffer.
        tmp_lp.gx_pfG->profileEntries = EVENT_NUM_MAX; // 事件数量最大50条, 例程是从文件读
        tmp_lp.gx_pfG->entriesInUse = *tmp_lp.event_num_ptr; // 事件数量从全局变量中获取
    }

    return ret;
}



/*  loadprofile 负荷曲线 添加函数 */
///////////////////////////////////////////////////////////////////////
//Add profile generic (loadprofile) object.
///////////////////////////////////////////////////////////////////////
int addLoadProfileProfileGeneric()
{
    int ret;
    static gxTarget CAPTURE_OBBJECTS[20];
    const unsigned char ln[6] = { 1, 0, 99, 1, 0, 255 };

    if ((ret = INIT_OBJECT(loadpf_data, DLMS_OBJECT_TYPE_PROFILE_GENERIC, ln)) == 0)
    {
        //We are using a ring buffer.
        loadpf_data.sortMethod = DLMS_SORT_METHOD_FIFO;
        ///////////////////////////////////////////////////////////////////
        //Add 2 capture objects.
        ARR_ATTACH(loadpf_data.captureObjects, CAPTURE_OBBJECTS, 13);
        //Add clock obect.
        CAPTURE_OBBJECTS[0].target = BASE(clock1);
        CAPTURE_OBBJECTS[0].attributeIndex = 2;
        CAPTURE_OBBJECTS[0].dataIndex = 1;

        //Add volt.电压
        // A相
        CAPTURE_OBBJECTS[1].target = BASE(gx_volt_L1);
        CAPTURE_OBBJECTS[1].attributeIndex = 2;
        CAPTURE_OBBJECTS[1].dataIndex = 2;
        // B相
        CAPTURE_OBBJECTS[2].target = BASE(gx_volt_L2);
        CAPTURE_OBBJECTS[2].attributeIndex = 2;
        CAPTURE_OBBJECTS[2].dataIndex = 3;
        // C相
        CAPTURE_OBBJECTS[3].target = BASE(gx_volt_L3);
        CAPTURE_OBBJECTS[3].attributeIndex = 2;
        CAPTURE_OBBJECTS[3].dataIndex = 4;

        //Add current.电流
        // A相
        CAPTURE_OBBJECTS[4].target = BASE(gx_current_L1);
        CAPTURE_OBBJECTS[4].attributeIndex = 2;
        CAPTURE_OBBJECTS[4].dataIndex = 5;
        // B相
        CAPTURE_OBBJECTS[5].target = BASE(gx_current_L2);
        CAPTURE_OBBJECTS[5].attributeIndex = 2;
        CAPTURE_OBBJECTS[5].dataIndex = 6;
        // C相
        CAPTURE_OBBJECTS[6].target = BASE(gx_current_L3);
        CAPTURE_OBBJECTS[6].attributeIndex = 2;
        CAPTURE_OBBJECTS[6].dataIndex = 7;

        // 电能
        CAPTURE_OBBJECTS[7].target = BASE(gx_act_energy);
        CAPTURE_OBBJECTS[7].attributeIndex = 2;
        CAPTURE_OBBJECTS[7].dataIndex = 8;

        CAPTURE_OBBJECTS[8].target = BASE(gx_energy_QI);
        CAPTURE_OBBJECTS[8].attributeIndex = 2;
        CAPTURE_OBBJECTS[8].dataIndex = 9;

        CAPTURE_OBBJECTS[9].target = BASE(gx_energy_QII);
        CAPTURE_OBBJECTS[9].attributeIndex = 2;
        CAPTURE_OBBJECTS[9].dataIndex = 10;

        CAPTURE_OBBJECTS[10].target = BASE(gx_energy_QIII);
        CAPTURE_OBBJECTS[10].attributeIndex = 2;
        CAPTURE_OBBJECTS[10].dataIndex = 11;

        CAPTURE_OBBJECTS[11].target = BASE(gx_energy_QIV);
        CAPTURE_OBBJECTS[11].attributeIndex = 2;
        CAPTURE_OBBJECTS[11].dataIndex = 12;

        CAPTURE_OBBJECTS[12].target = BASE(gx_powerfactor);
        CAPTURE_OBBJECTS[12].attributeIndex = 2;
        CAPTURE_OBBJECTS[12].dataIndex = 13;


        //Set clock to sort object.
        loadpf_data.sortObject = BASE(clock1);
        loadpf_data.sortObjectAttributeIndex = 2;
        //Count how many rows fit to the buffer.
        loadpf_data.profileEntries = BLOCK_MAX_RECORD_SIZE *  MAX_BLOCK_NUM; // 最大条数
        loadpf_data.capturePeriod = MainData.meter_period.loadprofile_interval_minute; // 周期
        loadpf_data.entriesInUse = block_metadata.flash_data_num; // 总条数
    }

    return 0;
}



/*  loadprofile 历史 添加函数 */
///////////////////////////////////////////////////////////////////////
//Add profile generic (historical data) object.
///////////////////////////////////////////////////////////////////////
int addHisdataProfileGeneric()
{
    int ret;
    static gxTarget CAPTURE_OBBJECTS[44];
    const unsigned char ln[6] = { 1, 0, 96, 129, 0, 255 };

    if ((ret = INIT_OBJECT(loadpf_hisdata, DLMS_OBJECT_TYPE_PROFILE_GENERIC, ln)) == 0)
    {
        //We are using a ring buffer.
        loadpf_hisdata.sortMethod = DLMS_SORT_METHOD_FIFO;
        ///////////////////////////////////////////////////////////////////
        //Add 2 capture objects.
        ARR_ATTACH(loadpf_hisdata.captureObjects, CAPTURE_OBBJECTS, 44);
        //Add clock obect.
        // 时间
        CAPTURE_OBBJECTS[0].target = BASE(clock1);
        CAPTURE_OBBJECTS[0].attributeIndex = 2;
        CAPTURE_OBBJECTS[0].dataIndex = 1;

        //Add Meter id.
        // 表号
        CAPTURE_OBBJECTS[1].target = BASE(gx_Meter_Id);
        CAPTURE_OBBJECTS[1].attributeIndex = 2;
        CAPTURE_OBBJECTS[1].dataIndex = 2;

        // 电池电压
        CAPTURE_OBBJECTS[2].target = BASE(gx_bat);
        CAPTURE_OBBJECTS[2].attributeIndex = 2;
        CAPTURE_OBBJECTS[2].dataIndex = 3;

        // 正向有功r1
        CAPTURE_OBBJECTS[3].target = BASE(gx_for_act_energy_r1);
        CAPTURE_OBBJECTS[3].attributeIndex = 2;
        CAPTURE_OBBJECTS[3].dataIndex = 4;

        // 正向有功r2
        CAPTURE_OBBJECTS[4].target = BASE(gx_for_act_energy_r2);
        CAPTURE_OBBJECTS[4].attributeIndex = 2;
        CAPTURE_OBBJECTS[4].dataIndex = 5;

        // 正向有功r3
        CAPTURE_OBBJECTS[5].target = BASE(gx_for_act_energy_r3);
        CAPTURE_OBBJECTS[5].attributeIndex = 2;
        CAPTURE_OBBJECTS[5].dataIndex = 6;

        // 正向有功r4
        CAPTURE_OBBJECTS[6].target = BASE(gx_for_act_energy_r4);
        CAPTURE_OBBJECTS[6].attributeIndex = 2;
        CAPTURE_OBBJECTS[6].dataIndex = 7;

        // 正向有功r5
        CAPTURE_OBBJECTS[7].target = BASE(gx_for_act_energy_r5);
        CAPTURE_OBBJECTS[7].attributeIndex = 2;
        CAPTURE_OBBJECTS[7].dataIndex = 8;

        // 正向有功r6
        CAPTURE_OBBJECTS[8].target = BASE(gx_for_act_energy_r6);
        CAPTURE_OBBJECTS[8].attributeIndex = 2;
        CAPTURE_OBBJECTS[8].dataIndex = 9;

        // 正向有功r7
        CAPTURE_OBBJECTS[9].target = BASE(gx_for_act_energy_r7);
        CAPTURE_OBBJECTS[9].attributeIndex = 2;
        CAPTURE_OBBJECTS[9].dataIndex = 10;

        // 正向有功r8
        CAPTURE_OBBJECTS[10].target = BASE(gx_for_act_energy_r8);
        CAPTURE_OBBJECTS[10].attributeIndex = 2;
        CAPTURE_OBBJECTS[10].dataIndex = 11;

        // 正向有功总功
        CAPTURE_OBBJECTS[11].target = BASE(gx_for_act_energy);
        CAPTURE_OBBJECTS[11].attributeIndex = 2;
        CAPTURE_OBBJECTS[11].dataIndex = 12;

        // 反向有功r1
        CAPTURE_OBBJECTS[12].target = BASE(gx_reve_act_energy_r1);
        CAPTURE_OBBJECTS[12].attributeIndex = 2;
        CAPTURE_OBBJECTS[12].dataIndex = 13;

        // 反向有功r2
        CAPTURE_OBBJECTS[13].target = BASE(gx_reve_act_energy_r2);
        CAPTURE_OBBJECTS[13].attributeIndex = 2;
        CAPTURE_OBBJECTS[13].dataIndex = 14;

        // 反向有功r3
        CAPTURE_OBBJECTS[14].target = BASE(gx_reve_act_energy_r3);
        CAPTURE_OBBJECTS[14].attributeIndex = 2;
        CAPTURE_OBBJECTS[14].dataIndex = 15;

        // 反向有功r4
        CAPTURE_OBBJECTS[15].target = BASE(gx_reve_act_energy_r4);
        CAPTURE_OBBJECTS[15].attributeIndex = 2;
        CAPTURE_OBBJECTS[15].dataIndex = 16;

        // 反向有功r5
        CAPTURE_OBBJECTS[16].target = BASE(gx_reve_act_energy_r5);
        CAPTURE_OBBJECTS[16].attributeIndex = 2;
        CAPTURE_OBBJECTS[16].dataIndex = 17;

        // 反向有功r6
        CAPTURE_OBBJECTS[17].target = BASE(gx_reve_act_energy_r6);
        CAPTURE_OBBJECTS[17].attributeIndex = 2;
        CAPTURE_OBBJECTS[17].dataIndex = 18;

        // 反向有功r7
        CAPTURE_OBBJECTS[18].target = BASE(gx_reve_act_energy_r7);
        CAPTURE_OBBJECTS[18].attributeIndex = 2;
        CAPTURE_OBBJECTS[18].dataIndex = 19;

        // 反向有功r8
        CAPTURE_OBBJECTS[19].target = BASE(gx_reve_act_energy_r8);
        CAPTURE_OBBJECTS[19].attributeIndex = 2;
        CAPTURE_OBBJECTS[19].dataIndex = 20;

        // 反向有功总功
        CAPTURE_OBBJECTS[20].target = BASE(gx_reve_act_energy);
        CAPTURE_OBBJECTS[20].attributeIndex = 2;
        CAPTURE_OBBJECTS[20].dataIndex = 21;

        // 有功总功(正向+反向)
        CAPTURE_OBBJECTS[21].target = BASE(gx_act_energy);
        CAPTURE_OBBJECTS[21].attributeIndex = 2;
        CAPTURE_OBBJECTS[21].dataIndex = 22;

        // 正向无功r1
        CAPTURE_OBBJECTS[22].target = BASE(gx_for_react_energy_r1);
        CAPTURE_OBBJECTS[22].attributeIndex = 2;
        CAPTURE_OBBJECTS[22].dataIndex = 23;

        // 正向无功r2
        CAPTURE_OBBJECTS[23].target = BASE(gx_for_react_energy_r2);
        CAPTURE_OBBJECTS[23].attributeIndex = 2;
        CAPTURE_OBBJECTS[23].dataIndex = 24;

        // 正向无功r3
        CAPTURE_OBBJECTS[24].target = BASE(gx_for_react_energy_r3);
        CAPTURE_OBBJECTS[24].attributeIndex = 2;
        CAPTURE_OBBJECTS[24].dataIndex = 25;

        // 正向无功r4
        CAPTURE_OBBJECTS[25].target = BASE(gx_for_react_energy_r4);
        CAPTURE_OBBJECTS[25].attributeIndex = 2;
        CAPTURE_OBBJECTS[25].dataIndex = 26;

        // 正向无功r5
        CAPTURE_OBBJECTS[26].target = BASE(gx_for_react_energy_r5);
        CAPTURE_OBBJECTS[26].attributeIndex = 2;
        CAPTURE_OBBJECTS[26].dataIndex = 27;

        // 正向无功r6
        CAPTURE_OBBJECTS[27].target = BASE(gx_for_react_energy_r6);
        CAPTURE_OBBJECTS[27].attributeIndex = 2;
        CAPTURE_OBBJECTS[27].dataIndex = 28;

        // 正向无功r7
        CAPTURE_OBBJECTS[28].target = BASE(gx_for_react_energy_r7);
        CAPTURE_OBBJECTS[28].attributeIndex = 2;
        CAPTURE_OBBJECTS[28].dataIndex = 29;

        // 正向无功r8
        CAPTURE_OBBJECTS[29].target = BASE(gx_for_react_energy_r8);
        CAPTURE_OBBJECTS[29].attributeIndex = 2;
        CAPTURE_OBBJECTS[29].dataIndex = 30;

        // 正向无功总功
        CAPTURE_OBBJECTS[30].target = BASE(gx_for_react_energy);
        CAPTURE_OBBJECTS[30].attributeIndex = 2;
        CAPTURE_OBBJECTS[30].dataIndex = 31;

        // 反向无功r1
        CAPTURE_OBBJECTS[31].target = BASE(gx_reve_react_energy_r1);
        CAPTURE_OBBJECTS[31].attributeIndex = 2;
        CAPTURE_OBBJECTS[31].dataIndex = 32;

        // 反向无功r2
        CAPTURE_OBBJECTS[32].target = BASE(gx_reve_react_energy_r2);
        CAPTURE_OBBJECTS[32].attributeIndex = 2;
        CAPTURE_OBBJECTS[32].dataIndex = 33;

        // 反向无功r3
        CAPTURE_OBBJECTS[33].target = BASE(gx_reve_react_energy_r3);
        CAPTURE_OBBJECTS[33].attributeIndex = 2;
        CAPTURE_OBBJECTS[33].dataIndex = 34;

        // 反向无功r4
        CAPTURE_OBBJECTS[34].target = BASE(gx_reve_react_energy_r4);
        CAPTURE_OBBJECTS[34].attributeIndex = 2;
        CAPTURE_OBBJECTS[34].dataIndex = 35;

        // 反向无功r5
        CAPTURE_OBBJECTS[35].target = BASE(gx_reve_react_energy_r5);
        CAPTURE_OBBJECTS[35].attributeIndex = 2;
        CAPTURE_OBBJECTS[35].dataIndex = 36;

        // 反向无功r6
        CAPTURE_OBBJECTS[36].target = BASE(gx_reve_react_energy_r6);
        CAPTURE_OBBJECTS[36].attributeIndex = 2;
        CAPTURE_OBBJECTS[36].dataIndex = 37;

        // 反向无功r7
        CAPTURE_OBBJECTS[37].target = BASE(gx_reve_react_energy_r7);
        CAPTURE_OBBJECTS[37].attributeIndex = 2;
        CAPTURE_OBBJECTS[37].dataIndex = 38;

        // 反向无功r8
        CAPTURE_OBBJECTS[38].target = BASE(gx_reve_react_energy_r8);
        CAPTURE_OBBJECTS[38].attributeIndex = 2;
        CAPTURE_OBBJECTS[38].dataIndex = 39;

        // 反向无功总功
        CAPTURE_OBBJECTS[39].target = BASE(gx_reve_react_energy);
        CAPTURE_OBBJECTS[39].attributeIndex = 2;
        CAPTURE_OBBJECTS[39].dataIndex = 40;

        // 第一象限总功
        CAPTURE_OBBJECTS[40].target = BASE(gx_energy_QI);
        CAPTURE_OBBJECTS[40].attributeIndex = 2;
        CAPTURE_OBBJECTS[40].dataIndex = 41;

        // 第二象限总功
        CAPTURE_OBBJECTS[41].target = BASE(gx_energy_QII);
        CAPTURE_OBBJECTS[41].attributeIndex = 2;
        CAPTURE_OBBJECTS[41].dataIndex = 42;

        // 第三象限总功
        CAPTURE_OBBJECTS[42].target = BASE(gx_energy_QIII);
        CAPTURE_OBBJECTS[42].attributeIndex = 2;
        CAPTURE_OBBJECTS[42].dataIndex = 43;

        // 第四象限总功
        CAPTURE_OBBJECTS[43].target = BASE(gx_energy_QIV);
        CAPTURE_OBBJECTS[43].attributeIndex = 2;
        CAPTURE_OBBJECTS[43].dataIndex = 44;


        //Set clock to sort object.
        loadpf_hisdata.sortObject = BASE(clock1);
        loadpf_hisdata.sortObjectAttributeIndex = 2;
        //Count how many rows fit to the buffer.
        loadpf_hisdata.profileEntries = 12; // 最大条数
        loadpf_hisdata.capturePeriod = 43200; // 周期
        loadpf_hisdata.entriesInUse = em_his_data_num_index.his_data_num; // 总条数
    }

    return 0;
}




// 需量object添加
///////////////////////////////////////////////////////////////////////
//Add Demand Register object.
///////////////////////////////////////////////////////////////////////
int addDemandRegister()
{
    const unsigned char ln[6];
    Demand_register_object_t tmp_demand_reg_obj;

    for (int i = 0 ; i < sizeof(demand_reg_obj) / sizeof(Demand_register_object_t) ; i++)
    {
        tmp_demand_reg_obj = demand_reg_obj[i];
        memset((uint8_t *)ln, 0, 6);
        memcpy((uint8_t *)ln, tmp_demand_reg_obj.ln, 6);
        INIT_OBJECT((*tmp_demand_reg_obj.gxDemandReg_ptr), DLMS_OBJECT_TYPE_DEMAND_REGISTER, ln);
        GX_INT32_BYREF(tmp_demand_reg_obj.gxDemandReg_ptr->currentAverageValue,
                       (*tmp_demand_reg_obj.current_valve));      // 当前的值
        GX_INT32_BYREF(tmp_demand_reg_obj.gxDemandReg_ptr->lastAverageValue,
                       tmp_demand_reg_obj.cap_reg_ptr->power);    // 上次的最大需量

        var_setUInt8(&(tmp_demand_reg_obj.gxDemandReg_ptr->status), 1);
        memcpy(&tmp_demand_reg_obj.gxDemandReg_ptr->startTimeCurrent, &tmp_demand_reg_obj.cap_reg_ptr->startTimeCurrent,
               sizeof(gxtime));
        memcpy(&tmp_demand_reg_obj.gxDemandReg_ptr->captureTime,  &tmp_demand_reg_obj.cap_reg_ptr->captureTime, sizeof(gxtime));
        tmp_demand_reg_obj.gxDemandReg_ptr->period = MainData.meter_period.maxdemand_interval_minute;
        tmp_demand_reg_obj.gxDemandReg_ptr->numberOfPeriods = 1;
    }

    return 0;
}


/********************************  push setup**************************************/

///////////////////////////////////////////////////////////////////////
//Add push setup object. (hisdata)
///////////////////////////////////////////////////////////////////////
int addPushSetup_errRegister(void)
{
//    int ret;
//    //Push objects are added here.
//    static gxTarget PUSH_OBJECTS[6];
//    const unsigned char ln[6] = { 0, 0, 25, 9, 1, 255 };

//    if ((ret = INIT_OBJECT(errRegister_pushSetup, DLMS_OBJECT_TYPE_PUSH_SETUP, ln)) == 0)
//    {
//        errRegister_pushSetup.service = DLMS_SERVICE_TYPE_HDLC;
    //        ARR_ATTACH(errRegister_pushSetup.communicationWindow, COMMUNICATION_WINDOW, 2);
    //This push is sent every minute, but max 10 seconds over.
    //        time_init(&COMMUNICATION_WINDOW[0].first, -1, -1, -1, -1, -1, 0, 0, 0);
    //        time_init(&COMMUNICATION_WINDOW[0].second, -1, -1, -1, -1, -1, 10, 0, 0);
    //        //This push is sent every half minute, but max 40 seconds over.
    //        time_init(&COMMUNICATION_WINDOW[1].first, -1, -1, -1, -1, -1, 30, 0, 0);
    //        time_init(&COMMUNICATION_WINDOW[1].second, -1, -1, -1, -1, -1, 40, 0, 0);
//        ARR_ATTACH(errRegister_pushSetup.pushObjectList, PUSH_OBJECTS, 2);
//        // Add logical device name.
//        PUSH_OBJECTS[0].target = BASE(gx_alarm);
//        PUSH_OBJECTS[0].attributeIndex = 2;
//        PUSH_OBJECTS[0].dataIndex = 0;
//        // Add push object logical name. This is needed to tell structure of data to the Push listener.
//        // Also capture object list can be used here.
//        PUSH_OBJECTS[1].target = BASE(gx_abuse);
//        PUSH_OBJECTS[1].attributeIndex = 2;
//        PUSH_OBJECTS[1].dataIndex = 0;
//    }

//    return ret;
}


///////////////////////////////////////////////////////////////////////
//Add push setup object. (hisdata)
///////////////////////////////////////////////////////////////////////
int addPushSetup_lp(void)
{
    int ret;
//    //Push objects are added here.
//    static gxTarget PUSH_OBJECTS[6];
//    const unsigned char ln[6] = { 0, 0, 25, 9, 2, 255 };

//    if ((ret = INIT_OBJECT(lp_pushSetup, DLMS_OBJECT_TYPE_PUSH_SETUP, ln)) == 0)
//    {
//        lp_pushSetup.service = DLMS_SERVICE_TYPE_HDLC;
//        ARR_ATTACH(lp_pushSetup.pushObjectList, PUSH_OBJECTS, 13);
//        // Add logical device name.
//        PUSH_OBJECTS[0].target = BASE(clock1);
//        PUSH_OBJECTS[0].attributeIndex = 2;
//        PUSH_OBJECTS[0].dataIndex = 0;
//        // Add push object logical name. This is needed to tell structure of data to the Push listener.
//        // Also capture object list can be used here.
//        PUSH_OBJECTS[1].target = BASE(gx_lp_status);
//        PUSH_OBJECTS[1].attributeIndex = 2;
//        PUSH_OBJECTS[1].dataIndex = 0;
//        PUSH_OBJECTS[2].target = BASE(gx_volt);
//        PUSH_OBJECTS[2].attributeIndex = 2;
//        PUSH_OBJECTS[2].dataIndex = 0;
//        PUSH_OBJECTS[3].target = BASE(gx_current);
//        PUSH_OBJECTS[3].attributeIndex = 2;
//        PUSH_OBJECTS[3].dataIndex = 0;
//        PUSH_OBJECTS[4].target = BASE(gx_powerfactor);
//        PUSH_OBJECTS[4].attributeIndex = 2;
//        PUSH_OBJECTS[4].dataIndex = 0;
//        PUSH_OBJECTS[5].target = BASE(gx_for_act_power);
//        PUSH_OBJECTS[5].attributeIndex = 2;
//        PUSH_OBJECTS[5].dataIndex = 0;
//        PUSH_OBJECTS[6].target = BASE(gx_reve_act_power);
//        PUSH_OBJECTS[6].attributeIndex = 2;
//        PUSH_OBJECTS[6].dataIndex = 0;
//        PUSH_OBJECTS[7].target = BASE(gx_for_act_energy);
//        PUSH_OBJECTS[7].attributeIndex = 2;
//        PUSH_OBJECTS[7].dataIndex = 0;
//        PUSH_OBJECTS[8].target = BASE(gx_reve_act_energy);
//        PUSH_OBJECTS[8].attributeIndex = 2;
//        PUSH_OBJECTS[8].dataIndex = 0;
//        PUSH_OBJECTS[9].target = BASE(gx_for_react_energy);
//        PUSH_OBJECTS[9].attributeIndex = 2;
//        PUSH_OBJECTS[9].dataIndex = 0;
//        PUSH_OBJECTS[10].target = BASE(gx_reve_react_energy);
//        PUSH_OBJECTS[10].attributeIndex = 2;
//        PUSH_OBJECTS[10].dataIndex = 0;
//        PUSH_OBJECTS[11].target = BASE(gx_reve_react_comspasation);
//        PUSH_OBJECTS[11].attributeIndex = 2;
//        PUSH_OBJECTS[11].dataIndex = 0;
//        PUSH_OBJECTS[12].target = BASE(gx_alarm);
//        PUSH_OBJECTS[12].attributeIndex = 2;
//        PUSH_OBJECTS[12].dataIndex = 0;
//    }

    return ret;
}


///////////////////////////////////////////////////////////////////////
//Add push setup object. (On Connectivity)
///////////////////////////////////////////////////////////////////////
int addPushSetup_hisdata(void)
{
    int ret;
//    static gxTarget PUSH_OBJECTS[20];
//    const unsigned char ln[6] = { 0, 0, 25, 9, 3, 255 };

//    if ((ret = INIT_OBJECT(hisdata_pushSetup, DLMS_OBJECT_TYPE_PUSH_SETUP, ln)) == 0)
//    {
//        hisdata_pushSetup.service = DLMS_SERVICE_TYPE_HDLC;
//        ARR_ATTACH(hisdata_pushSetup.pushObjectList, PUSH_OBJECTS, 20);
//        // Add logical device name.
//        PUSH_OBJECTS[0].target = BASE(clock1);
//        PUSH_OBJECTS[0].attributeIndex = 2;
//        PUSH_OBJECTS[0].dataIndex = 0;
//        // Add push object logical name. This is needed to tell structure of data to the Push listener.
//        // Also capture object list can be used here.
//        PUSH_OBJECTS[1].target = BASE(gx_Meter_Id);
//        PUSH_OBJECTS[1].attributeIndex = 2;
//        PUSH_OBJECTS[1].dataIndex = 1;
//        PUSH_OBJECTS[2].target = BASE(gx_for_act_energy_r1);
//        PUSH_OBJECTS[2].attributeIndex = 2;
//        PUSH_OBJECTS[2].dataIndex = 2;
//        PUSH_OBJECTS[3].target = BASE(gx_for_act_energy_r2);
//        PUSH_OBJECTS[3].attributeIndex = 2;
//        PUSH_OBJECTS[3].dataIndex = 3;
//        PUSH_OBJECTS[4].target = BASE(gx_for_act_energy_r3);
//        PUSH_OBJECTS[4].attributeIndex = 2;
//        PUSH_OBJECTS[4].dataIndex = 4;
//        PUSH_OBJECTS[5].target = BASE(gx_for_act_energy_r4);
//        PUSH_OBJECTS[5].attributeIndex = 2;
//        PUSH_OBJECTS[5].dataIndex = 5;
//        PUSH_OBJECTS[6].target = BASE(gx_for_act_energy_r5);
//        PUSH_OBJECTS[6].attributeIndex = 2;
//        PUSH_OBJECTS[6].dataIndex = 6;
//        PUSH_OBJECTS[7].target = BASE(gx_for_act_energy);
//        PUSH_OBJECTS[7].attributeIndex = 2;
//        PUSH_OBJECTS[7].dataIndex = 7;
//        PUSH_OBJECTS[8].target = BASE(gx_reve_act_energy_r1);
//        PUSH_OBJECTS[8].attributeIndex = 2;
//        PUSH_OBJECTS[8].dataIndex = 8;
//        PUSH_OBJECTS[9].target = BASE(gx_reve_act_energy_r2);
//        PUSH_OBJECTS[9].attributeIndex = 2;
//        PUSH_OBJECTS[9].dataIndex = 9;
//        PUSH_OBJECTS[10].target = BASE(gx_reve_act_energy_r3);
//        PUSH_OBJECTS[10].attributeIndex = 2;
//        PUSH_OBJECTS[10].dataIndex = 10;
//        PUSH_OBJECTS[11].target = BASE(gx_reve_act_energy_r4);
//        PUSH_OBJECTS[11].attributeIndex = 2;
//        PUSH_OBJECTS[11].dataIndex = 11;
//        PUSH_OBJECTS[12].target = BASE(gx_reve_act_energy_r5);
//        PUSH_OBJECTS[12].attributeIndex = 2;
//        PUSH_OBJECTS[12].dataIndex = 12;
//        PUSH_OBJECTS[13].target = BASE(gx_reve_act_energy);
//        PUSH_OBJECTS[13].attributeIndex = 2;
//        PUSH_OBJECTS[13].dataIndex = 13;
//        PUSH_OBJECTS[14].target = BASE(gx_for_react_energy);
//        PUSH_OBJECTS[14].attributeIndex = 2;
//        PUSH_OBJECTS[14].dataIndex = 14;
//        PUSH_OBJECTS[15].target = BASE(gx_reve_react_energy);
//        PUSH_OBJECTS[15].attributeIndex = 2;
//        PUSH_OBJECTS[15].dataIndex = 15;
//        PUSH_OBJECTS[16].target = BASE(gx_reve_react_comspasation);
//        PUSH_OBJECTS[16].attributeIndex = 2;
//        PUSH_OBJECTS[16].dataIndex = 16;
    //        PUSH_OBJECTS[17].target = BASE(demandRegister_apperant_all);
    //        PUSH_OBJECTS[17].attributeIndex = 3;
    //        PUSH_OBJECTS[17].dataIndex = 17;
    //
    //        PUSH_OBJECTS[18].target = BASE(demandRegister_apperant_all);
    //        PUSH_OBJECTS[18].attributeIndex = 6;
    //        PUSH_OBJECTS[18].dataIndex = 18;
    //
    //        PUSH_OBJECTS[19].target = BASE(demandRegister_apperant_r1);
    //        PUSH_OBJECTS[19].attributeIndex = 3;
    //        PUSH_OBJECTS[19].dataIndex = 19;
    //
    //        PUSH_OBJECTS[20].target = BASE(demandRegister_apperant_r1);
    //        PUSH_OBJECTS[20].attributeIndex = 6;
    //        PUSH_OBJECTS[20].dataIndex = 20;
    //
    //        PUSH_OBJECTS[21].target = BASE(demandRegister_apperant_r2);
    //        PUSH_OBJECTS[21].attributeIndex = 3;
    //        PUSH_OBJECTS[21].dataIndex = 21;
    //
    //        PUSH_OBJECTS[22].target = BASE(demandRegister_apperant_r2);
    //        PUSH_OBJECTS[22].attributeIndex = 6;
    //        PUSH_OBJECTS[22].dataIndex = 22;
    //
    //        PUSH_OBJECTS[23].target = BASE(demandRegister_apperant_r3);
    //        PUSH_OBJECTS[23].attributeIndex = 3;
    //        PUSH_OBJECTS[23].dataIndex = 23;
    //
    //        PUSH_OBJECTS[24].target = BASE(demandRegister_apperant_r3);
    //        PUSH_OBJECTS[24].attributeIndex = 6;
    //        PUSH_OBJECTS[24].dataIndex = 24;
    //
    //        PUSH_OBJECTS[25].target = BASE(demandRegister_apperant_r4);
    //        PUSH_OBJECTS[25].attributeIndex = 3;
    //        PUSH_OBJECTS[25].dataIndex = 25;
    //
    //        PUSH_OBJECTS[26].target = BASE(demandRegister_apperant_r4);
    //        PUSH_OBJECTS[26].attributeIndex = 6;
    //        PUSH_OBJECTS[26].dataIndex = 26;
    //
    //        PUSH_OBJECTS[27].target = BASE(demandRegister_apperant_r5);
    //        PUSH_OBJECTS[27].attributeIndex = 3;
    //        PUSH_OBJECTS[27].dataIndex = 27;
    //
    //				PUSH_OBJECTS[28].target = BASE(demandRegister_apperant_r5);
    //        PUSH_OBJECTS[28].attributeIndex = 6;
    //        PUSH_OBJECTS[28].dataIndex = 28;
    //				PUSH_OBJECTS[29].target = BASE(gx_Meteroff_event_num);
    //        PUSH_OBJECTS[29].attributeIndex = 2;
    //        PUSH_OBJECTS[29].dataIndex = 0;
    //
    //				PUSH_OBJECTS[30].target = BASE(gx_Tamper_incident_event_num);
    //        PUSH_OBJECTS[30].attributeIndex = 2;
    //        PUSH_OBJECTS[30].dataIndex = 0;
    //
    //        PUSH_OBJECTS[31].target = BASE(gx_bat);
    //        PUSH_OBJECTS[31].attributeIndex = 2;
    //        PUSH_OBJECTS[31].dataIndex = 0;
//        PUSH_OBJECTS[17].target = BASE(gx_Meteroff_event_num);
//        PUSH_OBJECTS[17].attributeIndex = 2;
//        PUSH_OBJECTS[17].dataIndex = 0;
//        PUSH_OBJECTS[18].target = BASE(gx_Tamper_incident_event_num);
//        PUSH_OBJECTS[18].attributeIndex = 2;
//        PUSH_OBJECTS[18].dataIndex = 0;
//        PUSH_OBJECTS[19].target = BASE(gx_bat);
//        PUSH_OBJECTS[19].attributeIndex = 2;
//        PUSH_OBJECTS[19].dataIndex = 0;
//    }

    return ret;
}


int svr_findObject(
    dlmsSettings * settings,
    DLMS_OBJECT_TYPE objectType,
    int sn,
    unsigned char *ln,
    gxValueEventArg * e)
{
    if (objectType == DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME)
    {
        e->target = &association.base;
    }

    return 0;
}



// 定义激活的日历名称
unsigned char ACTIVE_CALENDAR_NAME[20] = { 0 };
// 定义未激活的名称
unsigned char PASSIVE_CALENDAR_NAME[20] = { 0 };
// 季度日历
gxSeasonProfile ACTIVE_SEASON_PROFILE[5];
//gxSeasonProfile PASSIVE_SEASON_PROFILE[5];
// 周日历
gxWeekProfile ACTIVE_WEEK_PROFILE[10];
//gxWeekProfile PASSIVE_WEEK_PROFILE[10];
// 天日历
gxDayProfile ACTIVE_DAY_PROFILE[7];
//gxDayProfile PASSIVE_DAY_PROFILE[7];

// Own day profile action for each day profile.
gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS1[8];
//gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS2[8];
//gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS3[8];
//gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS4[8];
//gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS5[8];
//gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS6[8];
//gxDayProfileAction ACTIVE_DAY_PROFILE_ACTIONS7[8];

//gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS1[5];
//gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS2[5];
//gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS3[5];
//gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS4[5];
//gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS5[5];
//gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS6[5];
//gxDayProfileAction PASSIVE_DAY_PROFILE_ACTIONS7[5];

///////////////////////////////////////////////////////////////////////
//Add Activity Calendar object.
///////////////////////////////////////////////////////////////////////
int addActivityCalendar()
{
    int ret;
    gxWeekProfile* wp;
    const unsigned char ln[6] = { 0, 0, 13, 0, 0, 255 };

    if ((ret = INIT_OBJECT(activityCalendar, DLMS_OBJECT_TYPE_ACTIVITY_CALENDAR, ln)) == 0)
    {
        const char *activeSeasonName = "DST";
        const char *passiveSeasonName = "Normal";
        const char *WeekProfileName01 = "01";
        const char *WeekProfileName02 = "02";
        strcpy((char*)ACTIVE_CALENDAR_NAME, "DST");
        strcpy((char*)PASSIVE_CALENDAR_NAME, "Passive");
        // 激活的日历名称
        BB_ATTACH(activityCalendar.calendarNameActive, ACTIVE_CALENDAR_NAME,
                  (unsigned short)strlen((char*)ACTIVE_CALENDAR_NAME));
        // 两个season日历
        ARR_ATTACH(activityCalendar.seasonProfileActive, ACTIVE_SEASON_PROFILE, 2);
        // 天日历添加动作
        ARR_ATTACH(ACTIVE_DAY_PROFILE[0].daySchedules, ACTIVE_DAY_PROFILE_ACTIONS1, 8);

        // Add active season profile when DST began.
        SET_OCTET_STRING(ACTIVE_SEASON_PROFILE[0].name, activeSeasonName, (unsigned short)strlen(activeSeasonName));
        SET_OCTET_STRING(ACTIVE_SEASON_PROFILE[0].weekName, WeekProfileName01, (unsigned short)strlen(WeekProfileName01));
        time_init(&ACTIVE_SEASON_PROFILE[0].start, -1, 4, 1, 0, 0, 0, -1, 0x8000);
        //Add active season profile when normal times began.
        SET_OCTET_STRING(ACTIVE_SEASON_PROFILE[1].name, passiveSeasonName, (unsigned short)strlen(passiveSeasonName));
        SET_OCTET_STRING(ACTIVE_SEASON_PROFILE[1].weekName, WeekProfileName02, (unsigned short)strlen(WeekProfileName02));
        time_init(&ACTIVE_SEASON_PROFILE[1].start, -1, 11, 1, 0, 0, 0, -1, 0x8000);
        //  week      /////////////////////////////////////////////////////////////////////////
        //Add week profile.
        ARR_ATTACH(activityCalendar.weekProfileTableActive, ACTIVE_WEEK_PROFILE, 5);
        SET_OCTET_STRING(ACTIVE_WEEK_PROFILE[0].name, WeekProfileName01, (unsigned short)strlen(WeekProfileName01));
        wp = &ACTIVE_WEEK_PROFILE[0];
        wp->monday = wp->tuesday = wp->wednesday = wp->thursday = wp->friday = wp->saturday = wp->sunday = 1;
        //Add week profile.
        SET_OCTET_STRING(ACTIVE_WEEK_PROFILE[1].name, WeekProfileName02, (unsigned short)strlen(WeekProfileName02));
        wp = &ACTIVE_WEEK_PROFILE[1];
        wp->monday = wp->tuesday = wp->wednesday = wp->thursday = wp->friday = wp->saturday = wp->sunday = 2;
        //  day      /////////////////////////////////////////////////////////////////////////
        /////////////////////////////////////////////////////////////////////////
        //Add active day profiles. There are max three day profiles where one is in use.
        ARR_ATTACH(activityCalendar.dayProfileTableActive, ACTIVE_DAY_PROFILE, 1);


		// powerlimit的切换脚本
        ACTIVE_DAY_PROFILE[0].dayId = 1;
        ACTIVE_DAY_PROFILE_ACTIONS1[0].scriptSelector = 1;
        ACTIVE_DAY_PROFILE_ACTIONS1[0].script = BASE(powerlimitScriptTable);

        ACTIVE_DAY_PROFILE_ACTIONS1[1].scriptSelector = 2;
        ACTIVE_DAY_PROFILE_ACTIONS1[1].script = BASE(powerlimitScriptTable);

        ACTIVE_DAY_PROFILE_ACTIONS1[2].scriptSelector = 3;
        ACTIVE_DAY_PROFILE_ACTIONS1[2].script = BASE(powerlimitScriptTable);

        ACTIVE_DAY_PROFILE_ACTIONS1[3].scriptSelector = 4;
        ACTIVE_DAY_PROFILE_ACTIONS1[3].script = BASE(powerlimitScriptTable);
		
        ACTIVE_DAY_PROFILE_ACTIONS1[4].scriptSelector = 5;
        ACTIVE_DAY_PROFILE_ACTIONS1[4].script = BASE(powerlimitScriptTable);
		
        ACTIVE_DAY_PROFILE_ACTIONS1[5].scriptSelector = 6;
        ACTIVE_DAY_PROFILE_ACTIONS1[5].script = BASE(powerlimitScriptTable);
		
        ACTIVE_DAY_PROFILE_ACTIONS1[6].scriptSelector = 7;
        ACTIVE_DAY_PROFILE_ACTIONS1[6].script = BASE(powerlimitScriptTable);
		
        ACTIVE_DAY_PROFILE_ACTIONS1[7].scriptSelector = 8;
        ACTIVE_DAY_PROFILE_ACTIONS1[7].script = BASE(powerlimitScriptTable);
		
	
		// 每日的时段费率
        // action1起始时间
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[0].startTime, -1, -1, -1, MainData.tariff_info.time_line1, 0, 0, 0, 0x8000);
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[1].startTime, -1, -1, -1, MainData.tariff_info.time_line2, 0, 0, 0, 0x8000);
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[2].startTime, -1, -1, -1, MainData.tariff_info.time_line3, 0, 0, 0, 0x8000);
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[3].startTime, -1, -1, -1, MainData.tariff_info.time_line4, 0, 0, 0, 0x8000);
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[4].startTime, -1, -1, -1, MainData.tariff_info.time_line5, 0, 0, 0, 0x8000);
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[5].startTime, -1, -1, -1, MainData.tariff_info.time_line6, 0, 0, 0, 0x8000);		
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[6].startTime, -1, -1, -1, MainData.tariff_info.time_line7, 0, 0, 0, 0x8000);
        time_init(&ACTIVE_DAY_PROFILE_ACTIONS1[7].startTime, -1, -1, -1, MainData.tariff_info.time_line8, 0, 0, 0, 0x8000);

        /////////////////////////////////////////////////////////////////////////
        /////////////////////////////////////////////////////////////////////////
        /////////////////////////////////////////////////////////////////////////
        //Add passive calendar.
//        BB_ATTACH(activityCalendar.calendarNamePassive, PASSIVE_CALENDAR_NAME,
//                  (unsigned short)strlen((char*)PASSIVE_CALENDAR_NAME));
//        ARR_ATTACH(activityCalendar.seasonProfilePassive, PASSIVE_SEASON_PROFILE, 2);
//        ARR_ATTACH(activityCalendar.weekProfileTablePassive, PASSIVE_WEEK_PROFILE, 5);
//        ARR_ATTACH(activityCalendar.dayProfileTablePassive, PASSIVE_DAY_PROFILE, 7);
//        ARR_ATTACH(PASSIVE_DAY_PROFILE[0].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS1, 5);
//        ARR_ATTACH(PASSIVE_DAY_PROFILE[1].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS2, 5);
//        ARR_ATTACH(PASSIVE_DAY_PROFILE[2].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS3, 5);
//        ARR_ATTACH(PASSIVE_DAY_PROFILE[3].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS4, 5);
//        ARR_ATTACH(PASSIVE_DAY_PROFILE[4].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS5, 5);
//        ARR_ATTACH(PASSIVE_DAY_PROFILE[5].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS6, 5);
//        ARR_ATTACH(PASSIVE_DAY_PROFILE[6].daySchedules, PASSIVE_DAY_PROFILE_ACTIONS7, 5);
//        time_init(&PASSIVE_DAY_PROFILE_ACTIONS1[0].startTime, -1, -1, -1, 0, 0, 0, 0, 0x8000);
//        //Activate passive calendar is not called.
//        time_init(&activityCalendar.time, -1, -1, -1, -1, -1, -1, -1, 0x8000);
        //The season profile is sorted according to start date (in increasing order).
        ret = cosem_orderSeasonProfile(&activityCalendar.seasonProfileActive);
    }
    return ret;
}

gxScriptAction POWER_LEVEL_ACTIONS1[1] = { 0 };
gxScriptAction POWER_LEVEL_ACTIONS2[1] = { 0 };
gxScriptAction POWER_LEVEL_ACTIONS3[1] = { 0 };
gxScriptAction POWER_LEVEL_ACTIONS4[1] = { 0 };
gxScriptAction POWER_LEVEL_ACTIONS5[1] = { 0 };
gxScriptAction POWER_LEVEL_ACTIONS6[1] = { 0 };
gxScriptAction POWER_LEVEL_ACTIONS7[1] = { 0 };
gxScriptAction POWER_LEVEL_ACTIONS8[1] = { 0 };
int addpowerlimitScriptTable()
{
    int ret;
    static gxScript SCRIPTS[8] = { 0 };

    const unsigned char ln[6] = { 0, 0, 10, 0, 100, 255 };
    if ((ret = INIT_OBJECT(powerlimitScriptTable, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
    {
        SCRIPTS[0].id = 1;
        SCRIPTS[1].id = 2;
        SCRIPTS[2].id = 3;
        SCRIPTS[3].id = 4;
        SCRIPTS[4].id = 5;
        SCRIPTS[5].id = 6;
        SCRIPTS[6].id = 7;
        SCRIPTS[7].id = 8;
        ARR_ATTACH(powerlimitScriptTable.scripts, SCRIPTS, 8);

        ARR_ATTACH(SCRIPTS[0].actions, POWER_LEVEL_ACTIONS1, 1);
        POWER_LEVEL_ACTIONS1[0].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        POWER_LEVEL_ACTIONS1[0].target = BASE(gx_overpower);
        POWER_LEVEL_ACTIONS1[0].index = 2;
        GX_FLOAT_BYREF(POWER_LEVEL_ACTIONS1[0].parameter, MainData.em_special.powerlimit.power_limit1);

        ARR_ATTACH(SCRIPTS[1].actions, POWER_LEVEL_ACTIONS2, 1);
        POWER_LEVEL_ACTIONS2[0].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        POWER_LEVEL_ACTIONS2[0].target = BASE(gx_overpower);
        POWER_LEVEL_ACTIONS2[0].index = 2;
        GX_FLOAT_BYREF(POWER_LEVEL_ACTIONS2[0].parameter, MainData.em_special.powerlimit.power_limit2);

        ARR_ATTACH(SCRIPTS[2].actions, POWER_LEVEL_ACTIONS3, 1);
        POWER_LEVEL_ACTIONS3[0].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        POWER_LEVEL_ACTIONS3[0].target = BASE(gx_overpower);
        POWER_LEVEL_ACTIONS3[0].index = 2;
        GX_FLOAT_BYREF(POWER_LEVEL_ACTIONS3[0].parameter, MainData.em_special.powerlimit.power_limit3);

        ARR_ATTACH(SCRIPTS[3].actions, POWER_LEVEL_ACTIONS4, 1);
        POWER_LEVEL_ACTIONS4[0].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        POWER_LEVEL_ACTIONS4[0].target = BASE(gx_overpower);
        POWER_LEVEL_ACTIONS4[0].index = 2;
        GX_FLOAT_BYREF(POWER_LEVEL_ACTIONS4[0].parameter, MainData.em_special.powerlimit.power_limit4);
		
        ARR_ATTACH(SCRIPTS[4].actions, POWER_LEVEL_ACTIONS5, 1);
        POWER_LEVEL_ACTIONS5[0].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        POWER_LEVEL_ACTIONS5[0].target = BASE(gx_overpower);
        POWER_LEVEL_ACTIONS5[0].index = 2;
        GX_FLOAT_BYREF(POWER_LEVEL_ACTIONS5[0].parameter, MainData.em_special.powerlimit.power_limit5);

        ARR_ATTACH(SCRIPTS[5].actions, POWER_LEVEL_ACTIONS6, 1);
        POWER_LEVEL_ACTIONS6[0].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        POWER_LEVEL_ACTIONS6[0].target = BASE(gx_overpower);
        POWER_LEVEL_ACTIONS6[0].index = 2;
        GX_FLOAT_BYREF(POWER_LEVEL_ACTIONS6[0].parameter, MainData.em_special.powerlimit.power_limit6);

        ARR_ATTACH(SCRIPTS[6].actions, POWER_LEVEL_ACTIONS7, 1);
        POWER_LEVEL_ACTIONS7[0].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        POWER_LEVEL_ACTIONS7[0].target = BASE(gx_overpower);
        POWER_LEVEL_ACTIONS7[0].index = 2;
        GX_FLOAT_BYREF(POWER_LEVEL_ACTIONS7[0].parameter, MainData.em_special.powerlimit.power_limit7);

        ARR_ATTACH(SCRIPTS[7].actions, POWER_LEVEL_ACTIONS8, 1);
        POWER_LEVEL_ACTIONS8[0].type = DLMS_SCRIPT_ACTION_TYPE_WRITE;
        POWER_LEVEL_ACTIONS8[0].target = BASE(gx_overpower);
        POWER_LEVEL_ACTIONS8[0].index = 2;
        GX_FLOAT_BYREF(POWER_LEVEL_ACTIONS8[0].parameter, MainData.em_special.powerlimit.power_limit8);
    }
    return ret;
}

int addtoken()
{
    int ret = 0;
    unsigned char ln[6] = {1, 0, 96, 14, 1, 255 };

    if ((ret = INIT_OBJECT(gxtoken, DLMS_OBJECT_TYPE_TOKEN_GATEWAY, ln)) == 0)
    {
        gxtoken.token.data = DLMS_Token;
        gxtoken.token.capacity = 35;
        gxtoken.token.size = 35;
    }

    return ret;
}

///////////////////////////////////////////////////////////////////////
//Add script table object for meter reset. This will erase the EEPROM.
///////////////////////////////////////////////////////////////////////
int addscriptTableGlobalMeterReset()
{
    int ret;
    static gxScript SCRIPTS[1] = { 0 };
    const unsigned char ln[6] = { 0, 0, 10, 0, 0, 255 };

    if ((ret = INIT_OBJECT(scriptTableGlobalMeterReset, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
    {
        SCRIPTS[0].id = 1;
        ARR_ATTACH(scriptTableGlobalMeterReset.scripts, SCRIPTS, 1);
    }

    return ret;
}

int addscriptTableEmdataReset()
{
    int ret;
    static gxScript SCRIPTS[1] = { 0 };
    const unsigned char ln[6] = { 0, 0, 10, 0, 1, 255 };

    if ((ret = INIT_OBJECT(scriptTableGlobalEMReset, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
    {
        SCRIPTS[0].id = 1;
        ARR_ATTACH(scriptTableGlobalEMReset.scripts, SCRIPTS, 1);
    }

    return ret;
}

int addscriptTablemdReset()
{
    int ret;
    static gxScript SCRIPTS[1] = { 0 };
    const unsigned char ln[6] = { 0, 0, 10, 0, 2, 255 };

    if ((ret = INIT_OBJECT(scriptTableGlobalMaxdemandReset, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
    {
        SCRIPTS[0].id = 1;
        ARR_ATTACH(scriptTableGlobalMaxdemandReset.scripts, SCRIPTS, 1);
    }

    return ret;
}

int addscriptTablebillingReset()
{
    int ret;
    static gxScript SCRIPTS[1] = { 0 };
    const unsigned char ln[6] = { 0, 0, 10, 0, 3, 255 };

    if ((ret = INIT_OBJECT(scriptTableGlobalBillingReset, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
    {
        SCRIPTS[0].id = 1;
        ARR_ATTACH(scriptTableGlobalBillingReset.scripts, SCRIPTS, 1);
    }

    return ret;
}

int addscriptTableEventReset()
{
    int ret;
    static gxScript SCRIPTS[1] = { 0 };
    const unsigned char ln[6] = { 0, 0, 10, 0, 4, 255 };

    if ((ret = INIT_OBJECT(scriptTableGlobalEventReset, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
    {
        SCRIPTS[0].id = 1;
        ARR_ATTACH(scriptTableGlobalEventReset.scripts, SCRIPTS, 1);
    }

    return ret;
}

int addscriptTableLpReset()
{
    int ret;
    static gxScript SCRIPTS[1] = { 0 };
    const unsigned char ln[6] = { 0, 0, 10, 0, 5, 255 };

    if ((ret = INIT_OBJECT(scriptTableGlobalLoadprofileReset, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
    {
        SCRIPTS[0].id = 1;
        ARR_ATTACH(scriptTableGlobalLoadprofileReset.scripts, SCRIPTS, 1);
    }

    return ret;
}

int addscriptTabletidReset()
{
    int ret;
    static gxScript SCRIPTS[1] = { 0 };
    const unsigned char ln[6] = { 0, 0, 10, 0, 6, 255 };

    if ((ret = INIT_OBJECT(scriptTableGlobalTIDReset, DLMS_OBJECT_TYPE_SCRIPT_TABLE, ln)) == 0)
    {
        SCRIPTS[0].id = 1;
        ARR_ATTACH(scriptTableGlobalTIDReset.scripts, SCRIPTS, 1);
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
void svr_preRead(
    dlmsSettings * settings,
    gxValueEventCollection * args)
{
    gxValueEventArg *e;
    int ret, pos;
    DLMS_OBJECT_TYPE type;

    for (pos = 0; pos != args->size; ++pos)
    {
        if ((ret = vec_getByIndex(args, pos, &e)) != 0)
        {
            return;
        }

        //Let framework handle Logical Name read.
        if (e->index == 1)
        {
            continue;
        }

        //Get target type.
        type = (DLMS_OBJECT_TYPE)e->target->objectType;

        //Let Framework will handle Association objects and profile generic automatically.
        if (type == DLMS_OBJECT_TYPE_ASSOCIATION_LOGICAL_NAME ||
                type == DLMS_OBJECT_TYPE_ASSOCIATION_SHORT_NAME)
        {
            continue;
        }

        // 读取 日志 loadprofile 的 概要信息数据
        if (e->target == BASE(loadpf_upcover_open_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_upcover_open_event, e);
        }

        if (e->target == BASE(loadpf_upcover_close_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_upcover_close_event, e);
        }

        if (e->target == BASE(loadpf_termcover_open_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_termcover_open_event, e);
        }

        if (e->target == BASE(loadpf_termcover_close_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_termcover_close_event, e);
        }

        if (e->target == BASE(loadpf_commcover_open_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_commcover_open_event, e);
        }

        if (e->target == BASE(loadpf_commcover_close_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_commcover_close_event, e);
        }

        if (e->target == BASE(loadpf_power_up_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_power_up_event, e);
        }

        if (e->target == BASE(loadpf_power_down_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_power_down_event, e);
        }

        if (e->target == BASE(loadpf_bat_low_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_bat_low_event, e);
        }

        if (e->target == BASE(loadpf_magnetic_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_magnetic_event, e);
        }

        if (e->target == BASE(loadpf_bypass_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_bypass_event, e);
        }

        if (e->target == BASE(loadpf_ic_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_ic_event, e);
        }

        if (e->target == BASE(loadpf_overpower_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_overpower_event, e);
        }

        if (e->target == BASE(loadpf_overcurrent_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_overcurrent_event, e);
        }

        if (e->target == BASE(loadpf_overvolt_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_overvolt_event, e);
        }

        if (e->target == BASE(loadpf_lowvolt_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_lowvolt_event, e);
        }

        if (e->target == BASE(loadpf_reverse_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_reverse_event, e);
        }

        if (e->target == BASE(loadpf_missphase_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_missphase_event, e);
        }

        if (e->target == BASE(loadpf_errphase_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_errphase_event, e);
        }

        if (e->target == BASE(loadpf_hightemp_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_hightemp_event, e);
        }

        if (e->target == BASE(loadpf_lowtemp_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_lowtemp_event, e);
        }

        if (e->target == BASE(loadpf_neutralerr_event) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_event(settings, &loadpf_neutralerr_event, e);
        }














        /***************************************************************************/
        // 读取loadprofile
        if (e->target == BASE(loadpf_data) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_lp(settings, &loadpf_data, e);
        }

        // 读取历史数据的loadprofile
        if (e->target == BASE(loadpf_hisdata) && e->index == 2)
        {
            e->error = (DLMS_ERROR_CODE)readProfileGeneric_hisdata(settings, &loadpf_hisdata, e);
        }




    }
}

/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
void svr_preWrite(
    dlmsSettings * settings,
    gxValueEventCollection * args)
{
    #if defined(_WIN32) || defined(_WIN64) || defined(__linux__)//If Windows or Linux
    char str[25];
    gxValueEventArg *e;
    int ret, pos;

    for (pos = 0; pos != args->size; ++pos)
    {
        if ((ret = vec_getByIndex(args, pos, &e)) != 0)
        {
            return;
        }

        hlp_getLogicalNameToString(e->target->logicalName, str);
        printf("Writing %s\r\n", str);
    }

    #endif //defined(_WIN32) || defined(_WIN64) || defined(__linux__)//If Windows or Linux
    char str[25];
    gxValueEventArg *e;
    int ret, pos;

    for (pos = 0; pos != args->size; ++pos)
    {
        if ((ret = vec_getByIndex(args, pos, &e)) != 0)
        {
            return;
        }

        hlp_getLogicalNameToString(e->target->logicalName, str);
        //		started = time_elapsed();

        if (e->target == &gx_credit.base && e->index == 2)
        {
            e->handled = 1;
        }




    }
}

/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
void svr_preAction(
    dlmsSettings * settings,
    gxValueEventCollection * args)
{
    #if defined(_WIN32) || defined(_WIN64) || defined(__linux__)//If Windows or Linux
    char str[25];
    #endif
    gxValueEventArg *e;
    int ret, pos;

    for (pos = 0; pos != args->size; ++pos)
    {
        if ((ret = vec_getByIndex(args, pos, &e)) != 0)
        {
            return;
        }

        if (e->target->objectType == DLMS_OBJECT_TYPE_PROFILE_GENERIC)
        {
            handleProfileGenericActions(e);
            e->handled = 1;
        }
		// 清除表内所有数据
        else if (e->target == BASE(scriptTableGlobalMeterReset) && e->index == 1)
        {
            Meter_all_init_para(DLMS_Clean_ALL);
            e->handled = 1;
        }
		// 清除电表计量数据
        else if (e->target == BASE(scriptTableGlobalEMReset) && e->index == 1)
        {
            Meter_all_init_para(DLMS_Clean_EM);
            e->handled = 1;
        }
		// 清除电表最大需量
        else if (e->target == BASE(scriptTableGlobalMaxdemandReset) && e->index == 1)
        {
            Meter_all_init_para(DLMS_Clean_Maxdemand);
            e->handled = 1;
        }
		// 清除电表Billing
        else if (e->target == BASE(scriptTableGlobalBillingReset) && e->index == 1)
        {
            Meter_all_init_para(DLMS_Clean_Billing);
            e->handled = 1;
        }
		// 清除电表事件
        else if (e->target == BASE(scriptTableGlobalEventReset) && e->index == 1)
        {
            Meter_all_init_para(DLMS_Clean_Event);
            e->handled = 1;
        }	
		// 清除电表loadprofile
        else if (e->target == BASE(scriptTableGlobalLoadprofileReset) && e->index == 1)
        {
            Meter_all_init_para(DLMS_Clean_Loadprofile);
            e->handled = 1;
        }
		// 清除电表STS TID
        else if (e->target == BASE(scriptTableGlobalTIDReset) && e->index == 1)
        {
            Meter_all_init_para(DLMS_Clean_TID);
            e->handled = 1;
        }
		


        #if defined(_WIN32) || defined(_WIN64) || defined(__linux__)//If Windows or Linux
        hlp_getLogicalNameToString(e->target->logicalName, str);
        printf("Action %s:%d\n", str, e->index);
        #endif
    }
}

/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
void svr_postRead(
    dlmsSettings * settings,
    gxValueEventCollection * args)
{
    gxValueEventArg *e;
    int ret, pos;

    for (pos = 0; pos != args->size; ++pos)
    {

        if ((ret = vec_getByIndex(args, pos, &e)) != 0)
        {
            return;
        }

//        if (e->target->objectType == DLMS_OBJECT_TYPE_DEMAND_REGISTER && e->index )
//        {
//            memcpy(&demandRegister_foract_all.captureTime ,  , sizeof(gxtime));
//
//            e->handled = 1;
//        }


    }


}

/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
void svr_postWrite(
    dlmsSettings * settings,
    gxValueEventCollection * args)
{
    gxValueEventArg *e;
    int ret, pos;

    for (pos = 0; pos != args->size; ++pos)
    {
        if ((ret = vec_getByIndex(args, pos, &e)) != 0)
        {
            return;
        }

        if (e->target == &clock1.base && e->index == 2)   // 如果是时钟
        {
            rTime.Year = hex_to_bcd(clock1.time.value.tm_year - 100);
            rTime.Month = hex_to_bcd(clock1.time.value.tm_mon + 1);
            rTime.Date = hex_to_bcd(clock1.time.value.tm_mday);
            rTime.Hours = hex_to_bcd(clock1.time.value.tm_hour);
            rTime.Minutes = hex_to_bcd(clock1.time.value.tm_min);
            rTime.Seconds = hex_to_bcd(clock1.time.value.tm_sec);
            RTC_SetTime(&rTime, RTC_INACCURATE);
            METER_DLMS_SET_TIME_FLAG = 1;
        }

        else if (e->target == &clock1.base && e->index == 3)   // 如果是时区
        {
            // 保存时区
            MainData.em_special.meter_save_rtime.time_zone = clock1.timeZone;
            METER_DLMS_SET_TIMEZONE_FLAG = 1;
        }

        // 预付费模式
        else if (e->target == &gx_prepaymode.base && e->index == 2)
        {
            eeprom_stroage_process(Operation_Write, User_Prepay_Config, (uint8_t*)&MainData.prepay_info, sizeof(MainData.prepay_info));
        }

		// 功率限制等级保存
		else if (e->target == BASE(powerlimitScriptTable) && e->index == 2)
		{
			eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special));
		}


        // Tamper检测阈值修改
        else if ((e->target == &gx_overpower.base) ||
                (e->target == &gx_overcurrent.base) ||
                (e->target == &gx_lowvolt.base) ||
                (e->target == &gx_overvolt.base) ||
                (e->target == &gx_hightemp.base) ||
                (e->target == &gx_lowtemp.base) ||
                (e->target == &gx_reverse_mode.base) ||
                (e->target == &gx_prepaymode.base))
        {
			memcpy(&Meter_STS_Info.Tamper_Config.Tamper_Config_OverPower, gx_overpower.value.pfltVal, 4);
            eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
        }


        // loadprofile检测时间修改
        else if (e->target == &loadpf_data.base && e->index == 4)
        {
            MainData.meter_period.loadprofile_interval_minute = loadpf_data.capturePeriod;
            eeprom_stroage_process(Operation_Write, Config_Period, (uint8_t*)&MainData.meter_period, sizeof(MainData.meter_period));
        }

        // maxdemand检测时间修改
        else if (e->target->objectType == DLMS_OBJECT_TYPE_DEMAND_REGISTER && e->index == 8)
        {
            // 将之前获取到的需量检测时间存储下来
            eeprom_stroage_process(Operation_Write, Config_Period, (uint8_t*)&MainData.meter_period, sizeof(MainData.meter_period));
            Demand_register_object_t tmp_demand_reg_obj;

            // 遍历更新到每一个需量项中
            for (int i = 0 ; i < sizeof(demand_reg_obj) / sizeof(Demand_register_object_t) ; i++)
            {
                tmp_demand_reg_obj = demand_reg_obj[i];
                tmp_demand_reg_obj.gxDemandReg_ptr->period = MainData.meter_period.maxdemand_interval_minute;
            }
        }


        // 费率时段修改
        else if (e->target == &activityCalendar.base && e->index == 5)
        {
            // 费率时间段排序
            int arrLen = sizeof(ACTIVE_DAY_PROFILE_ACTIONS1) / sizeof(ACTIVE_DAY_PROFILE_ACTIONS1[0]);

            // 有效的时时间段个数
            uint8_t valid_arr_cnt =  countNonZeroHour(ACTIVE_DAY_PROFILE_ACTIONS1, arrLen);

            qsort(
                ACTIVE_DAY_PROFILE_ACTIONS1,  // 待排序数组首地址
                arrLen,                       // 数组元素个数
                sizeof(gxDayProfileAction),// 单个元素的字节大小
                compareByHour                 // 比较函数指针
            );

            if (valid_arr_cnt != 8)
            {
                for(int i = 8 - valid_arr_cnt, j = 0; i < arrLen ; i++, j++)
                {
                    ACTIVE_DAY_PROFILE_ACTIONS1[j].startTime.value.tm_hour = ACTIVE_DAY_PROFILE_ACTIONS1[i].startTime.value.tm_hour;
                    ACTIVE_DAY_PROFILE_ACTIONS1[i].startTime.value.tm_hour = 0;
                }
            }

            MainData.tariff_info.time_line1 = ACTIVE_DAY_PROFILE_ACTIONS1[0].startTime.value.tm_hour;
            MainData.tariff_info.time_line2 = ACTIVE_DAY_PROFILE_ACTIONS1[1].startTime.value.tm_hour;
            MainData.tariff_info.time_line3 = ACTIVE_DAY_PROFILE_ACTIONS1[2].startTime.value.tm_hour;
            MainData.tariff_info.time_line4 = ACTIVE_DAY_PROFILE_ACTIONS1[3].startTime.value.tm_hour;
            MainData.tariff_info.time_line5 = ACTIVE_DAY_PROFILE_ACTIONS1[4].startTime.value.tm_hour;
            MainData.tariff_info.time_line6 = ACTIVE_DAY_PROFILE_ACTIONS1[5].startTime.value.tm_hour;
            MainData.tariff_info.time_line7 = ACTIVE_DAY_PROFILE_ACTIONS1[6].startTime.value.tm_hour;
            MainData.tariff_info.time_line8 = ACTIVE_DAY_PROFILE_ACTIONS1[7].startTime.value.tm_hour;
            eeprom_stroage_process(Operation_Write, Config_Tariff, (uint8_t*)&MainData.tariff_info, sizeof(MainData.tariff_info));
        }

		// CT PT 倍比值修改
		if ((e->target == BASE(gx_PT)) ||
			(e->target == BASE(gx_CT)))
		{
			eeprom_stroage_process(Operation_Write, Running_Status, (uint8_t*)&MainData.em_special, sizeof(MainData.em_special));	
		}

    }
}

/////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////
void svr_postAction(
    dlmsSettings * settings,
    gxValueEventCollection * args)
{
    gxValueEventArg *e;
    int ret, pos;

    for (pos = 0; pos != args->size; ++pos)
    {
        if ((ret = vec_getByIndex(args, pos, &e)) != 0)
        {
            return;
        }

        // Token的处理
        if(e->target->objectType == DLMS_OBJECT_TYPE_TOKEN_GATEWAY)
        {
            memset(sts_token, 0, 21);
            array_to_hexstr(&DLMS_Token[15], 10, (char*)&sts_token);
            sts_token[20] = '\0';
            scan_token.enter = 1;
        }
		
		// 功率限制等级脚本
		if (e->target == BASE(powerlimitScriptTable))
		{
			memcpy(&Meter_STS_Info.Tamper_Config.Tamper_Config_OverPower, gx_overpower.value.pfltVal, 4);
			eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
		}
		

    }
}

unsigned char svr_isTarget(
    dlmsSettings * settings,
    uint32_t serverAddress,
    uint32_t clientAddress)
{
    //Check server address using serial number.
    if ((serverAddress & 0x3FFF) == SERIAL_NUMBER % 10000 + 1000)
    {
        return 1;
    }

    //Check server address with two bytes.
    if ((serverAddress & 0xFFFF0000) == 0 && (serverAddress & 0x3FFF))
    {
        return 1;
    }

    //Check server address with one byte.
    if ((serverAddress & 0xFFFFFF00) == 0 && (serverAddress & 0x7F))
    {
        return 1;
    }

    return 0;
}

DLMS_SOURCE_DIAGNOSTIC svr_validateAuthentication(
    dlmsServerSettings * settings,
    DLMS_AUTHENTICATION authentication,
    gxByteBuffer * password)
{
    if (authentication == DLMS_AUTHENTICATION_NONE)
    {
        //Uncomment this if authentication is always required.
        //return DLMS_SOURCE_DIAGNOSTIC_AUTHENTICATION_MECHANISM_NAME_REQUIRED;
        return DLMS_SOURCE_DIAGNOSTIC_NONE;
    }

    //Uncomment this if only authentication None is supported.
    //return DLMS_SOURCE_DIAGNOSTIC_NO_REASON_GIVEN;
    return DLMS_SOURCE_DIAGNOSTIC_NONE;
}

/**
* Get attribute access level.
*/
DLMS_ACCESS_MODE svr_getAttributeAccess(
    dlmsSettings * settings,
    gxObject * obj,
    unsigned char index)
{
    //    if (index == 1) {
    //        return DLMS_ACCESS_MODE_READ;
    //    }

    // Only read is allowed
    if (settings->authentication == DLMS_AUTHENTICATION_NONE)
    {
        return DLMS_ACCESS_MODE_READ;
    }

    // Only clock write is allowed.
    if (settings->authentication == DLMS_AUTHENTICATION_LOW)
    {
        if (obj->objectType == DLMS_OBJECT_TYPE_CLOCK)
        {
            return DLMS_ACCESS_MODE_READ_WRITE;
        }

        return DLMS_ACCESS_MODE_READ;
    }

    // All writes are allowed.
    return DLMS_ACCESS_MODE_READ_WRITE;
}

/**
* Get method access level.
*/
DLMS_METHOD_ACCESS_MODE svr_getMethodAccess(
    dlmsSettings * settings,
    gxObject * obj,
    unsigned char index)
{
    // Methods are not allowed.
    if (settings->authentication == DLMS_AUTHENTICATION_NONE)
    {
        return DLMS_METHOD_ACCESS_MODE_NONE;
    }

    // Only clock methods are allowed.
    if (settings->authentication == DLMS_AUTHENTICATION_LOW)
    {
        if (obj->objectType == DLMS_OBJECT_TYPE_CLOCK)
        {
            return DLMS_METHOD_ACCESS_MODE_ACCESS;
        }

        return DLMS_METHOD_ACCESS_MODE_NONE;
    }

    return DLMS_METHOD_ACCESS_MODE_ACCESS;
}

/////////////////////////////////////////////////////////////////////////////
//Client has made connection to the server.
/////////////////////////////////////////////////////////////////////////////
int svr_connected(
    dlmsServerSettings * settings)
{
    return 0;
}

/**
* Client has try to made invalid connection. Password is incorrect.
*
* @param connectionInfo
*            Connection information.
*/
int svr_invalidConnection(dlmsServerSettings * settings)
{
    return 0;
}

/********************************************
* *：Client has close the connection.
*********************************************/
int svr_disconnected(
    dlmsServerSettings * settings)
{
    g_dlms_info.process = DLMS_PROCESS_NULL;
    return 0;
}

void svr_preGet(
    dlmsSettings * settings,
    gxValueEventCollection * args)
{
    gxValueEventArg *e;
    int ret, pos;

    for (pos = 0; pos != args->size; ++pos)
    {
        if ((ret = vec_getByIndex(args, pos, &e)) != 0)
        {
            return;
        }
    }
}

void svr_postGet(
    dlmsSettings * settings,
    gxValueEventCollection * args)
{
}

/********************************************
* *：createObjects
*********************************************/
int createObjects()
{
    int ret = 0;
    OA_ATTACH(settings.base.objects, ALL_OBJECTS); // 将所有的object 关联到settings中的对象数组

    if ((ret = addAssociation()) != 0	||						// 关联对象
            (ret = addClockObject()) != 0 || 					// 时钟对象
            (ret = addDataObject()) != 0  ||  					// 添加data object
            (ret = addEventCode()) != 0 	||  				// 添加event code
            (ret = addRegisterObject()) != 0  || 				// 添加register object
            (ret = addLoadprofileEventGeneric()) != 0 || 		// 添加日志数据的loadprofile
            (ret = addDemandRegister()) != 0 ||					// 添加maxdemand
            (ret = addLoadProfileProfileGeneric() != 0) ||		// 添加所有的事件loadprofile object
            (ret = addHisdataProfileGeneric() != 0) ||   		// 历史数据loadprofile
            (ret = addIecHdlcSetup()) != 0 ||					// HDLC的设置
            (ret = addActivityCalendar()) != 0 ||				// 费率
            (ret = addpowerlimitScriptTable()) != 0 ||			// powerlimit脚本
            (ret = addtoken()) != 0	|| 							// STS Token充值
            (ret = addscriptTableGlobalMeterReset()) != 0 ||	// 清空电表所有数据
            (ret = addscriptTableEmdataReset()) != 0 ||			// 清空最大需量数据
            (ret = addscriptTablemdReset()) != 0 ||				// 清空计量数据
            (ret = addscriptTablebillingReset()) != 0 ||		// 清空billing数据
            (ret = addscriptTableEventReset()) != 0 ||			// 清空事件数据
            (ret = addscriptTableLpReset()) != 0 ||				// 清空loadprofile数据
            (ret = addscriptTabletidReset()) != 0 				// 清空STS TID数据
//        	(ret = addPushSetup_errRegister()) != 0 ||
//        	(ret = addPushSetup_hisdata()) != 0 ||
//        	(ret = addPushSetup_lp()) != 0  ||

       )
    {
        executeTime = 0;
    }

    if ((ret = loadSettings()) != 0)
    {
        GXTRACE_INT(GET_STR_FROM_EEPROM("Failed to load settings from EEPROM."), ret);
        executeTime = 0;
    }

    GXTRACE(GET_STR_FROM_EEPROM("Meter started."), NULL);
    return ret ;
}

/********************************************
* *：相关结构体/常量初始化
*********************************************/
MY_DLMS_T g_dlms_info =
{
    .process = DLMS_PROCESS_NULL,
};


void data_object_value_add(void)
{
    memcpy(dlms_data_data.logic_device_name_str, DEVICE_NAME, strlen(DEVICE_NAME));
    memcpy(dlms_data_data.mfn_arr, MFN_STR, strlen(MFN_STR));
    memcpy(dlms_data_data.device_type, METER_TYPE, strlen(METER_TYPE));
    memcpy(dlms_data_data.current_rate, INIT_RATE, strlen(INIT_RATE));
}


/********************************************
* *：dlms初始化
*********************************************/
//Buffer where frames are saved.
static unsigned char frameBuff[HDLC_HEADER_SIZE + HDLC_BUFFER_SIZE];
//Buffer where PDUs are saved. Add 3 bytes for LLC bytes.
static unsigned char pduBuff[3 + PDU_BUFFER_SIZE];
static unsigned char replyFrame[HDLC_HEADER_SIZE + PDU_BUFFER_SIZE];
uint8_t my_dlms_init()
{
    uint8_t ret = 0;
    memcpy(SERVER_SYSTEM_TITLE, FLAG_ID, strlen(FLAG_ID)); // server的 系统标题
    //ADD serial number.
    //    memcpy(SERVER_SYSTEM_TITLE + strlen(FLAG_ID), &SERIAL_NUMBER, 4);	// sever的序列号
    snprintf((char *)SERVER_SYSTEM_TITLE + strlen(FLAG_ID), 7, "%ld", SERIAL_NUMBER);

    if (MainData.communicate_info.dlms_support_protocol == DLMS_HDLC)
    {
        bb_attach(&data2, dlms_rx.buf, 0, sizeof(dlms_rx.buf)); // data2的存储容器赋地址
        bb_attach(&reply, replyFrame, 0, sizeof(replyFrame));
        //Start server using logical name referencing and HDLC framing.
        svr_init(&settings, 1, DLMS_INTERFACE_TYPE_HDLC,
                 HDLC_BUFFER_SIZE,
                 PDU_BUFFER_SIZE,
                 frameBuff,
                 sizeof(frameBuff),
                 pduBuff,
                 sizeof(pduBuff));
    }
    else if (MainData.communicate_info.dlms_support_protocol == DLMS_62056_47)
    {
        bb_attach(&data2, dlms_rx.buf, 0, sizeof(dlms_rx.buf)); // data2的存储容器赋地址
        bb_attach(&reply, replyFrame, 0, sizeof(replyFrame));
        //Start server using logical name referencing and HDLC framing.
        svr_init(&settings, 1, DLMS_INTERFACE_TYPE_WRAPPER,
                 HDLC_BUFFER_SIZE,
                 PDU_BUFFER_SIZE,
                 frameBuff,
                 sizeof(frameBuff),
                 pduBuff,
                 sizeof(pduBuff));
    }
    else
    {

        bb_attach(&data2, dlms_rx.buf, 0, sizeof(dlms_rx.buf)); // data2的存储容器赋地址
        bb_attach(&reply, replyFrame, 0, sizeof(replyFrame));// 512+17

        svr_init(&settings, 1, DLMS_INTERFACE_TYPE_HDLC,
                 HDLC_BUFFER_SIZE,                         // 256
                 PDU_BUFFER_SIZE,                                 // 512
                 frameBuff,                                                         // 接收数据数组
                 sizeof(frameBuff),      // 接收数据长度  256 + 17
                 pduBuff,           // 回复的数据
                 sizeof(pduBuff));  // 回复数据长度 512 +17
    }


    //Allocate space for read list.
    vec_attach(&settings.transaction.targets, events, 0, sizeof(events) / sizeof(events[0]));
    //Allocate space for client password.
    BB_ATTACH(settings.base.password, PASSWORD, 0);
    //Allocate space for client challenge.
    BB_ATTACH(settings.base.ctoSChallenge, C2S_CHALLENGE, 0);
    //Allocate space for server challenge.
    BB_ATTACH(settings.base.stoCChallenge, S2C_CHALLENGE, 0);
    memcpy(settings.base.kek, KEK, sizeof(KEK));

    //Add COSEM objects.
    if ((ret = createObjects()) != 0)
    {
        return ret;
    }

    data_object_value_add(); // data object 类型数据初始化
    svr_initialize(&settings);
    settings.pushClientAddress = 64;
	METER_DLMS_SERVER_INIT_SUC_FLAG = 1;
    return  ret;
}

/********************************************
* *：dlms_link_process(void)
*********************************************/
void dlms_link_process(MY_DLMS_T * dt)
{
    int ret = 0;
    uint32_t start = time_current();

    // Execute invokes when needed.
    if (executeTime <= start)
    {
        svr_run(&settings, start, &executeTime);
    }

    ret = svr_handleRequest(&settings, &data2, &reply);

    if (ret != 0)
    {
        bb_clear(&reply);
    }

    bb_clear(&data2);
    DLMS_RECV_STA = 0;

    if (reply.size != 0)
    {
        switch (uart_choose)
        {
            case uart_infred:
                uart_infrared_sendBuf(reply.data, reply.size);
                break;

            case uart_hplc:
                uart_mz_sendBuf(reply.data, reply.size);
                break;

            default:
                break;
        }
    }
}

/********************************************
* *：dlms_link_process(void)
*********************************************/
void dlms_process(void)
{
    int ret = 0;
    uint32_t start = time_current();

    // Execute invokes when needed.
    if (executeTime <= start)
    {
        svr_run(&settings, start, &executeTime);
    }

    ret = svr_handleRequest(&settings, &data2, &reply);

    if (ret != 0)
    {
        bb_clear(&reply);
    }

    bb_clear(&data2);
    DLMS_RECV_STA = 0;

    if (reply.size != 0)
    {
        dlms_uart_send_data(reply.data, reply.size);
    }
}

/********************************************
* *：dlms执行函数
*********************************************/
void my_dlms_perform()
{
    if (DLMS_RECV_STA & 0x8000)
    {
        // 处理协议
        if(METER_DLMS_SERVER_INIT_SUC_FLAG == 1 )
        {
            if( MainData.communicate_info.dlms_support_protocol == DLMS_HDLC )
            {
                dlms_process();
            }
            else if( MainData.communicate_info.dlms_support_protocol == DLMS_62056_47 )
            {
                dlms_process();
            }
            else
            {
                dlms_process();
            }
        }
    }	
}


int sendPush(
    dlmsSettings * settings,
    gxPushSetup * push)
{
    int ret = 0, pos;
    message messages;

    if (push->pushObjectList.size == 0)
    {
        log_print(LL_ALL, "sendPush Failed. No objects selected.");
        return DLMS_ERROR_CODE_INVALID_PARAMETER;
    }

    unsigned char pduBuff[PDU_BUFFER_SIZE];
    gxByteBuffer pdu;
    bb_attach(&pdu, pduBuff, 0, sizeof(pduBuff));
    settings->serializedPdu = &pdu;
    unsigned char data[PDU_BUFFER_SIZE];
    gxByteBuffer bb;
    bb_attach(&bb, data, 0, sizeof(data));
    gxByteBuffer* tmp[] = { &bb };
    mes_attach(&messages, tmp, 1);

    if ((ret = notify_generatePushSetupMessages(settings, 0, push, &messages)) == 0)
    {
        for (pos = 0; pos != messages.size; ++pos)
        {
            uart_infrared_sendBuf((uint8_t  *)messages.data[pos]->data, bb_available(messages.data[pos]));
            bb_clear(&reply);
        }
    }

    mes_clear(&messages);
    return ret;
}


void send_errRegister(void)
{
//    sendPush(&settings.base, &errRegister_pushSetup);
}



void send_hisdata(void)
{
//    sendPush(&settings.base, &hisdata_pushSetup);
}


void send_lpdata(void)
{
//    sendPush(&settings.base, &lp_pushSetup);
}



/*****************************************************************************************************
函数名称：	void dlms_wrapper_recv_byte(uint8_t data)
函数功能：	DLMS wrapper接收数据
输入参数：	无
返回参数：	无
******************************************************************************************************/
void dlms_wrapper_recv_byte(uint8_t data)
{
    static uint8_t  hdr[8];
    static uint8_t  hdr_cnt   = 0;
    static uint16_t apdu_len  = 0;
    static uint16_t recv_cnt  = 0;
    static uint8_t  state     = 0;   // 0: 搜索Header  1: 接收APDU

    /* ================= Header 搜索状态 ================= */
    if (state == 0)
    {
        /* 滑动窗口 */
        if (hdr_cnt < 8)
        {
            hdr[hdr_cnt++] = data;
        }
        else
        {
            memmove(&hdr[0], &hdr[1], 8 - 1);
            hdr[8 - 1] = data;
        }

        if (hdr_cnt < 8)
            return;

        uint16_t version = ((uint16_t)hdr[0] << 8) | hdr[1];
        uint16_t length  = ((uint16_t)hdr[6] << 8) | hdr[7];

        if (version == 0x0001 &&
            length > 0 &&
            length <= WRAPPER_MAX_APDU_LEN)
        {
            /* Header 锁定 */
            bb_clear(&data2);
            for (uint8_t i = 0; i < 8; i++)
            {
                bb_setUInt8(&data2, hdr[i]);
            }

            apdu_len = length;
            recv_cnt = 0;
            hdr_cnt  = 0;
            state    = 1;
        }
    }
    /* ================= APDU 接收状态 ================= */
    else
    {
        bb_setUInt8(&data2, data);
        recv_cnt++;

        if (recv_cnt >= apdu_len)
        {
            DLMS_RECV_STA |= 0x8000;

            /* 回到 Header 搜索状态 */
            recv_cnt = 0;
            apdu_len = 0;
            hdr_cnt  = 0;
            state    = 0;
        }
    }
}


