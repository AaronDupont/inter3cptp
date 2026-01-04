#ifndef  __THREE_PHA_EM_H
#define  __THREE_PHA_EM_H

#include "v_stdio.h"

#define THREE_PHASE_MEASURE_PROCESS				Three_phase_data.Three_phase_measure_process								// 计量芯片运行状态机 
#define THREE_PHASE_MEASURE_REG_INIT			Three_phase_data.Three_phase_reg_init.Three_phase_measure_Reg_Init			// 常规寄存器参数配置结构体
#define THREE_PHASE_MEASURE_JBREG_INIT			Three_phase_data.Three_phase_reg_init.Three_phase_measure_jbReg_Init		// 校表寄存器参数配置结构体
#define THREE_PHASE_MEASURE_DATA				Three_phase_data.Three_phase_measure_data									// 计量数据
#define JB_REG_PARAM_DATA						Three_phase_data.JB_Reg_Param_Data											// 校表数据
#define THREE_PHASE_ACCUMULATE_ENERGY			Three_phase_data.Three_phase_energy											// 电能结算相关数据

#define THREE_PHASE_ALARM_WRITE_FLAG			Three_phase_data.Alarm.alarm_write.WriteRegister_T.WriteFlag				// 计量报警记录状态位相关数据
#define THREE_PHASE_ALARM_READ_FLAG				Three_phase_data.Alarm.alarm_read.ReadRegister_T.Readflag					// 计量报警产生状态位相关数据
			
			
// 计量异常起始结束宏定义函数
#define Alarm_Start(write, read)		{write = 1;\
										 read = 1;}

#define Alarm_End(write, read)			{write = 1;\
										 read = 0;}

										 
										 
// 计量芯片中断管脚宏定义							 
#define measure_irq_pin					GPIO_Pin_10
	
										 

										 
										 
										 
#define PNULL   ((void*)0)
#ifndef NULL
#define NULL 0
#endif




// 电表配置
// 没起作用
// 电压
#define RATE_VOLTAGE           		(220)  //rate voltage units: 0.01V/Bit
// 基本电流		
#define RATE_CURRENT           		(1.5)  //rate current units: 0.001A/Bit
// 最大电流		
#define MAX_CURRENT            		(6)  //max  current units: 0.001A/Bit
// 脉冲常数		
#define PULSE_CONST            		(10000)   //pulse const  units: imp/kWh
// 脉冲溢出值
#define PULSE_CF					(100)	
/*
	计量累加电能阈值
	10000的脉冲常数
	计量芯片2个脉冲计数器出一个脉冲
	100 * 2 是10wh的电能
*/ 								 
#define measure_cf_gate					(PULSE_CF * 2)
// 脉冲溢出记数电能 10wh也就是0.1kwh
#define PULSE_UNIT					(10)
#define CREIDT_UNIT					(0.01)
// 功率下限值
#define MEASURE_PWR_BOTTOM_LIMIT    200
// 电流下限值
#define MEASURE_I_BOTTOM_LIMIT      17

// 电路检测相关宏定义
#define C_Voltage					(220 * 100)
#define C_Current					(1.5 * 1000)
#define C_Currentbypass				(C_Current*0.1)


/* 模拟控制寄存器-------------------------------------------*/
#define   RegANCtrl0     (0x8000)
#define   RegANCtrl1     (0x8001)
#define   RegANCtrl2     (0x8002)
#define   RegANCtrl3     (0x8003)
/* 计量配置寄存器-------------------------------------------*/
#define   RegMTPARA0     (0xC000)
#define   RegMTPARA1     (0xC001)
#define   RegMTPARA2     (0xC002)
#define   RegMTPARA3     (0xC003)
/* 防潜-----------------------------------------------------*/
#define   ZZCPSEL        (0xEC15)
#define   RegCTHH        (0xE8AA)
#define   RegCTHL        (0xE8AB)
/* 门限-----------------------------------------------------*/
#define   ZZEGYTHH       (0xEC1E)
#define   ZZEGYTHL       (0xEC1F)

#define	  CF0CNTREG		 (0xD008)
#define   CF1CNTREG		 (0xD009)



#define   RegZZDCUM		(0xEC1D)

/* 合相功率方式---------------------------------------------*/
#define   ZZPA0          (0xEC23)
#define   ZZPA1          (0xEC24)
#define   ZZQA0          (0xEC47)
#define   ZZQA1          (0xEC48)
#define   ZZAPPA         (0xEC05)
#define   ZZPCF0A         (0xEC34)
/* 波有功/无功功率校正寄存器--------------------------------*/  
#define   RegWAPTA0      (0xE95A)
#define   RegWAPTB0      (0xE95E)
#define   RegWAPTC0      (0xE962)
#define   RegWWAPTA      (0xE98E)
#define   RegWWAPTB      (0xE98F)
#define   RegWWAPTC      (0xE990)

#define   RegWAQTA       (0xE965)
#define   RegWAQTB       (0xE966)
#define   RegWAQTC       (0xE967)
#define   RegWWAQTA      (0xE991)
#define   RegWWAQTB      (0xE992)
#define   RegWWAQTC      (0xE993)

#define   RegWAEC0       (0XE954)
#define   RegWAEC1       (0XE955)
#define   RegWAEC2       (0XE956)
#define   RegWAEC3       (0XE957)
#define   RegWAEC4       (0XE958)


/* 电压/电流有效值校正寄存器--------------------------------*/  
#define   RegWARTIA      (0xE968)
#define   RegWARTIB      (0xE969)
#define   RegWARTIC      (0xE96A)
#define   RegWARTIN      (0xE96B)
                 
#define   RegWARTUA      (0xE96C)
#define   RegWARTUB      (0xE96D)
#define   RegWARTUC      (0xE96E)
/* 计量数据-------------------------------------------------*/  
#define   RegIRQ0        (0xA000)
#define   RegIRQ1        (0xA001)
#define   RegIRQFLAG     (0xA002)
          
#define   APhy           (0x01)
#define   BPhy           (0x02)
#define   CPhy           (0x03)
#define   ABCPhy         (0x00)
          
#define   RMSWUA         (0xE944)
#define   RMSWUB         (0xE945)
#define   RMSWUC         (0xE946)
          
#define   RMSWIA         (0xE90E)
#define   RMSWIB         (0xE90F)
#define   RMSWIC         (0xE910)
#define   RMSWIN         (0xE911)
          
#define   DATAWPA        (0xE8E8)
#define   DATAWPB        (0xE8E9)
#define   DATAWPC        (0xE8EA)
#define   DATAWPABC      (0xE8EE)
#define   DATAPAPP1      (0xE84E) //instantaneous
#define   DATAPAPP2      (0xE88C) //instantaneous 
          
#define   DATAWQA        (0xE8F0)
#define   DATAWQB        (0xE8F1)
#define   DATAWQC        (0xE8F2)
#define   DATAWQABC      (0xE8F3)
          
#define   DATAFREQA      (0xC008)
#define   DATAFREQB      (0xC009)
#define   DATAFREQC      (0xC00A)

#define   DATAMAPPA      (0xE8EB)
#define   DATAMAPPB      (0xE8EC)
#define   DATAMAPPC      (0xE8ED)
#define   DATAMASSUM     (0xE8F5)

#define   DATAPFA        (0xE8E4)
#define   DATAPFB        (0xE8E5)
#define   DATAPFC        (0xE8E6)
#define   DATAPFALL      (0xE8E7)

#define   DATAPHSB       (0xC00B)  
#define   DATAPHSC       (0xC00C)

#define   DATAPHSIA      (0xC00D)  
#define   DATAPHSIB      (0xC00E)
#define   DATAPHSIC      (0xC00F)

#define   DATAFREQ       (0xC008)


/* 校验和---------------------------------------------------*/
#define   RegCKSUM       (0xC003)


/**********枚举************/

#define _Neutral_Line_Enable
typedef enum
{
    E_PHS_A   = 0,
#ifdef _Single_Phase_Meter
#ifdef _Neutral_Line_Enable
    E_PHS_N   = 1,
    E_PHS_MAX = 2,
#else
    E_PHS_MAX = 1,
#endif //endif _Neutral_Line_Enable
#else
    E_PHS_B   = 1,
    E_PHS_C   = 2,
#ifdef _Neutral_Line_Enable
    E_PHS_N   = 3,
	E_PHS_ALL = 4,
    E_PHS_MAX = 5,
#else
    E_PHS_MAX = 3,
#endif //endif _Neutral_Line_Enable
#endif //endif _Single_Phase_Meter
}E_PHASE_T;


// 计量芯片运行状态机
typedef enum
{
	measure_init = 0,			// 初始化中
	measure_reading,			// 读取中
	measure_completed,			// 读取完成
	measure_err,				// 异常情况
}Three_phase_measure_process_T;

// 计量芯片启动初始化流程
typedef enum
{
    measure_Ram_Init = 0,       // 清除RAM
    measure_Reg_Init,           // 设置寄存器参数
    measure_Check,              // 查询V9203是否正常工作
}Three_phase_measure_init_T;

// 象限定义枚举
typedef enum
{
    E_Q_I   = 0,
    E_Q_II  = 1,
    E_Q_III = 2,
    E_Q_IV  = 3,
    
    E_Q_Max = 4,
}Three_phase_Quadrant_T;


// 费率枚举
typedef enum
{
	E_Tariff_1 = 1,
	E_Tariff_2 = 2,
	E_Tariff_3 = 3,
	E_Tariff_4 = 4,
	E_Tariff_5 = 5,
	E_Tariff_6 = 5,
	E_Tariff_7 = 5,
	E_Tariff_8 = 5,
	E_Tariff_MAX	
}Three_phase_Tariff_T;


// 结合计量电路检测(Three_phase_abnormal_check)中的检测函数使用
// 用于判断是否有对应的报警产生和结束
// 报警位掩码宏（与枚举/位段bit位对应）
#define ALARM_MASK(alarm_type)  (1UL << (alarm_type))
// 电路报警枚举
typedef enum
{
	ALARM_MISS_U_A = 0,     	// bit0: A相缺电压
    ALARM_MISS_U_B,         	// bit1: B相缺电压
    ALARM_MISS_U_C,         	// bit2: C相缺电压
    ALARM_MISS_I_A,         	// bit3: A相缺电流
    ALARM_MISS_I_B,         	// bit4: B相缺电流
    ALARM_MISS_I_C,         	// bit5: C相缺电流
    ALARM_HIGH_V,           	// bit6: 高电压
    ALARM_LOW_V,            	// bit7: 低电压
    ALARM_VOLT_UNBALANCE,   	// bit8: 电压不平衡
    ALARM_REVERSE_I_A,      	// bit9: A相反向电流
    ALARM_REVERSE_I_B,      	// bit10: B相反向电流
    ALARM_REVERSE_I_C,      	// bit11: C相反向电流
    ALARM_CURRENT_UNBALANCE,	// bit12: 电流不平衡
    ALARM_CURRENT_BYPASS,   	// bit13: 电流旁路
    ALARM_OUTAGE,           	// bit14: 断电检测
    ALARM_LOW_PF,           	// bit15: 低功率因数
    ALARM_OVERLOAD,         	// bit16: 过载
    ALARM_NEUTRAL_ERR,      	// bit17: 零线异常
	ALARM_OVERCURRENT,			// bit18: 过流
	ALARM_HIGHTEMP,				// bit19: 高温
	ALARM_LOWTEMP,				// bit20: 低温
	ALARM_ERRPHASE,				// bit21: 错误相位连接
    ALARM_MAX_COUNT         	// 枚举边界（勿删除）
}Three_phase_alarm_type_T;

// 报警状态枚举
typedef enum
{
	ALARM_STATUS_START = 0,		// 报警开始
	ALARM_STATUS_END,			// 报警结束
	ALARM_STATUS_NO,			// 无报警产生
	ALARM_STATUS_ERR,			// 数据异常
}Three_phase_alarm_status_T;


// API调用写操作类型枚举
typedef enum
{
//	em_jb_data = 0,
	em_flag_data = 0,
}em_write_data_type_T;


/**********结构体************/

// 校表数据
typedef struct
{
    uint32_t slWARTIA;       /* 全波A相电流比差 */
    uint32_t slWARTIB;       /* 全波B相电流比差 */
    uint32_t slWARTIC;       /* 全波C相电流比差 */
    uint32_t slWARTIN;       /* 全波N相电流比差 */
	
    uint32_t slWARTUA;       /* 全波A相电压比差 */
    uint32_t slWARTUB;       /* 全波B相电压比差 */
    uint32_t slWARTUC;       /* 全波C相电压比差 */
	
    uint32_t slWAPTAK0;      /* 全波A相功率比差 */ 
    uint32_t slWAPTBK0;      /* 全波B相功率比差 */ 
    uint32_t slWAPTCK0;      /* 全波C相功率比差 */ 
	
    uint32_t slWWAPTA;       /* 全波A相功率比差二次 */ 
    uint32_t slWWAPTB;       /* 全波B相功率比差二次 */ 
    uint32_t slWWAPTC;       /* 全波C相功率比差二次 */ 	
    uint32_t ulWAEC0;       /* 角差 */
	
    uint16_t usChksum;		/* 校验和 */
}JB_Reg_Param_Data_T;
 
// 常规寄存器初始化的参数
typedef struct
{
    uint16_t addr;              // 寄存器地址
    uint32_t data;              // 寄存器配置参数
}Three_phase_measure_reg_init_T;

// 校表寄存器初始化的参数
typedef struct
{
	uint16_t addr;				// 寄存器地址
	uint8_t* jb_para_add;		// 校表参数地址
}Three_phase_measure_jbreg_init_T;

// 寄存器配置参数结构体
typedef struct
{
	const Three_phase_measure_reg_init_T Three_phase_measure_Reg_Init[21]; 		// 计量芯片常规寄存器初始化的参数
	const Three_phase_measure_jbreg_init_T Three_phase_measure_jbReg_Init[24];	// 计量芯片校表寄存器初始化的参数
}Three_phase_reg_init_T;


// 计量芯片读出的有效值
typedef struct 
{
    uint32_t    U_X[E_PHS_MAX - 1];         // 电压
    uint32_t    I_X[E_PHS_MAX - 1];         // 电流
    int32_t     P_X[E_PHS_MAX];             // 有功功率
    int32_t     Q_X[E_PHS_MAX];             // 无功功率
    int32_t     S_X[E_PHS_MAX];             // 视在功率
    int32_t     PF_X[E_PHS_MAX];            // 有功功率因数
	int32_t		PF_REACT_X[E_PHS_MAX];		// 无功功率因数
    uint32_t    freq[E_PHS_MAX];       	 	// 频率
    uint16_t    VIagl_X[E_PHS_MAX - 1];     // 电压电流的相位差
    uint16_t    Vagl_X[E_PHS_MAX - 2];      // 相电压之间的相位差
    uint8_t     Quadrant;    // 功率象限
}Three_Phase_measure_data_T;

// 计量芯片读取寄存器相关参数
typedef struct
{
    uint16_t addr;               			// 寄存器地址
    uint8_t* em_data_add;        			// 数据读取后存放的地址
    uint8_t len;                 			// 读取的数据长度
    float cali;                  			// 转换比例系数
}Three_phase_measure_read_reg_T;

// 电能方向
typedef struct
{
	uint32_t Imp; // 正向
	uint32_t Exp; // 反向
}energy_direction_T;


// 各费率 各相 正反向 有功功率电能累计值
typedef struct
{
	energy_direction_T Energy_ALL_Tariff[E_Tariff_MAX];	// 合相分费率的正、反向电能
	energy_direction_T Energy_ALL;						// 总正反相电能
	uint32_t Energy_total;								// 有功总功(正向+反向)
	uint32_t Energy_total_tariff[E_Tariff_MAX];			// 分费率有功总功(正向+反向)
	uint16_t Checksum;
}Three_phase_active_energy_T;

// 四象限无功功率结构体
typedef struct
{
	energy_direction_T Energy[E_Q_Max];
}Three_phase_Energy_Quad_T;

// 各象限无功功率电能累计值
typedef struct
{
	Three_phase_Energy_Quad_T TariffEnergy[E_Tariff_MAX]; 	// 分费率、象限无功功率
	energy_direction_T Energy_ALL[E_Q_Max];					// 分象限总无功功率
	energy_direction_T Energy_total[E_Tariff_MAX];			// 分费率、总正反相无功总功
	energy_direction_T Energy_total_all;					// 正反相无功总功
	uint16_t Checksum;
}Three_phase_reactive_energy_T;

// 各费率正反向 视在功率电能累计值
typedef struct
{
	energy_direction_T Energy[E_Tariff_MAX];
	uint16_t Checksum;
}Three_phase_apparent_energy_T;


// 各相功率电能结算结构体
typedef struct
{
	Three_phase_active_energy_T Energy_Active; 		// 有功功率
	Three_phase_reactive_energy_T Energy_Reactive; 	// 无功功率
	Three_phase_apparent_energy_T Energy_Apparent;	// 视在功率
}Three_phase_accumulate_energy_T;

// 脉冲相关参数
typedef struct
{
	// 有功
	uint32_t act_pulse;	// 寄存器中读出的当前有功脉冲计数值
	uint32_t act_last_pulse; // 上次寄存器中读出的有功脉冲计数值
	uint32_t act_pulse_accumulate; // 要结算的有功脉冲数
	uint32_t act_pulse_unaccumulate; // 未结算的有功脉冲数
	uint32_t act_pulse_uint; // 需要结算有功电能的次数
	
	// 无功
	uint32_t react_pulse; // 寄存器中读出的当前无功脉冲计数值
	uint32_t react_last_pulse;	// 上次寄存器中读出的无功脉冲计数值
	uint32_t react_pulse_accumulate; // 要结算的无功脉冲数
	uint32_t react_pulse_unaccumulate; // 未结算的无功脉冲数
	uint32_t react_pulse_uint; // 需要结算无功电能的次数
}Three_phase_pulse_T;


// 计量报警产生状态位
typedef struct
{
	// 读状态寄存器联合体
	union
	{
		uint32_t Readalarm;
		struct 
		{
			uint32_t Miss_U_A : 1;			// A相缺电压
			uint32_t Miss_U_B : 1;			// B相缺电压
			uint32_t Miss_U_C : 1;			// C相缺电压	
			uint32_t Miss_I_A : 1;			// A相缺电流
			uint32_t Miss_I_B : 1;			// A相缺电流
			uint32_t Miss_I_C : 1;			// A相缺电流	
			uint32_t High_V : 1;			// 高电压
			uint32_t Low_V : 1;				// 低电压
			uint32_t VoltunBalance : 1; 	// 电压不平衡
			uint32_t Reverse_I_A : 1;		// A相反向电流
			uint32_t Reverse_I_B : 1;		// B相反向电流
			uint32_t Reverse_I_C : 1;		// C相反向电流
			uint32_t CurrentunBalance : 1;	// 电流不平衡
			uint32_t Currentbypass : 1;		// 电流旁路
			uint32_t Outage : 1;			// 断电检测
			uint32_t LowPF : 1;				// 低功率因数检测
			uint32_t Overload : 1;			// 过载		
			uint32_t NeutralErr : 1;		// 零线异常
			uint32_t Overcurrent : 1;		// 过流
			uint32_t hightemp : 1;			// 高温
			uint32_t lowtemp : 1;			// 低温
			uint32_t errphase : 1;			// 相位错误连接			
		}Readflag;
	}ReadRegister_T;
}Three_phase_alarm_Read_T;

// 计量报警记录状态位
typedef struct
{
	// 写状态寄存器联合体
	union
	{
		uint32_t Writealarm;
		struct
		{
			uint32_t Miss_U_A : 1;			// A相缺电压
			uint32_t Miss_U_B : 1;			// B相缺电压
			uint32_t Miss_U_C : 1;			// C相缺电压
			uint32_t Miss_I_A : 1;			// A相缺电流
			uint32_t Miss_I_B : 1;			// B相缺电流
			uint32_t Miss_I_C : 1;			// C相缺电流			
			uint32_t High_V : 1;			// 高电压
			uint32_t Low_V : 1;				// 低电压
			uint32_t VoltunBalance : 1; 	// 电压不平衡
			uint32_t Reverse_I_A : 1;		// A相反向电流
			uint32_t Reverse_I_B : 1;		// B相反向电流
			uint32_t Reverse_I_C : 1;		// C相反向电流
			uint32_t CurrentunBalance : 1;	// 电流不平衡
			uint32_t Currentbypass : 1;		// 电流旁路
			uint32_t Outage : 1;			// 断电检测
			uint32_t LowPF : 1;				// 低功率因数检测
			uint32_t Overload : 1;			// 过载
			uint32_t NeutralErr : 1;		// 零线异常 
			uint32_t Overcurrent : 1;		// 过流
			uint32_t hightemp : 1;			// 高温
			uint32_t lowtemp : 1;			// 低温
			uint32_t errphase : 1;			// 相位错误连接
		}WriteFlag;
	}WriteRegister_T;
}Three_phase_alarm_Write_T;

typedef struct
{	
	Three_phase_alarm_Read_T alarm_read;	// 计量报警产生状态位相关数据	
	Three_phase_alarm_Write_T alarm_write;	// 计量报警记录状态位相关数据
}Three_phase_alarm_T;



// API调用返回结构体
typedef struct
{
	// 读操作
	uint32_t Volt[E_PHS_MAX - 1];						// 电压(瞬时值)
	uint32_t Current[E_PHS_MAX - 1];					// 电流(瞬时值)
	int32_t EnergyP[E_PHS_MAX];							// 有功功率(瞬时值)
	int32_t EnergyQ[E_PHS_MAX];							// 无功功率(瞬时值)
	int32_t EnergyS[E_PHS_MAX];							// 视在功率(瞬时值)
	int32_t PF[E_PHS_MAX];								// 有功功率因数(瞬时值)
	int32_t PF_REACTIVE[E_PHS_MAX];						// 无功功率因数(瞬时值)
	uint32_t Freq[E_PHS_MAX];							// 频率(瞬时值)
	Three_phase_active_energy_T Energy_Active; 			// 有功功率电能
	Three_phase_reactive_energy_T Energy_Reactive; 		// 无功功率电能
	Three_phase_apparent_energy_T Energy_Apparent;		// 视在功率电能
	Three_phase_alarm_Read_T ReadAlarm;					// 计量报警产生状态位
	uint8_t quadrant;									// 无功象限
}API_Read_Process_T;

typedef struct
{
	// 写操作	
	JB_Reg_Param_Data_T	JB_Param_Data;					// 校表参数
	Three_phase_alarm_Write_T WriteAlarm;				// 计量报警记录状态位

}API_Write_Process_T;

typedef struct
{
	// 读操作
	API_Read_Process_T Read;
	// 写操作
	API_Write_Process_T Write;
	
}Em_data_process_result_T;




// 计量相关数据管理
typedef struct
{
	Three_phase_measure_process_T Three_phase_measure_process;					// 计量芯片运行状态机
	JB_Reg_Param_Data_T JB_Reg_Param_Data;										// 校表参数
	Three_phase_reg_init_T Three_phase_reg_init;								// 计量芯片的寄存器初始化
	const Three_phase_measure_read_reg_T Three_phase_measure_read_reg[27];		// 计量芯片读取寄存器相关参数
	Three_Phase_measure_data_T  Three_phase_measure_data; 						// 从计量芯片读出的数据(电压、电流、功率等)
	Three_phase_accumulate_energy_T Three_phase_energy;							// 电能结算相关数据
	Three_phase_alarm_T Alarm;													// 计量报警标志
}Three_phase_data_T;





/**********外部声明************/
extern Three_phase_data_T Three_phase_data;
extern Three_phase_pulse_T Three_phase_pulse;
extern uint8_t current_rate;	// 当前费率

void Three_phase_em_init(void);
Three_phase_measure_process_T Three_phase_em_data_read(void);
void Three_phase_em_read_timer_handler(void);
uint8_t Three_phase_measure_para_set(void);
void Three_phase_energy_accumulate(void);
void Three_phase_reve_power_judge(void);
void Three_phase_bypass_detection(void);
void Three_phase_abnormal_check(void);
void Three_phase_pulse_process(void);
void Three_phase_energy_reset(void);
Three_phase_alarm_status_T Three_phase_check_alarm(Three_phase_alarm_T* alarm, Three_phase_alarm_type_T type);

// 其他模块获取数据API
uint8_t em_read_data(Em_data_process_result_T* data_result);
uint8_t em_write_data(em_write_data_type_T TYPE, Em_data_process_result_T* data_result);

void dlms_rate_str_change(void);



#endif

