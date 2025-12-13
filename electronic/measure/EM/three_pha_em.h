#ifndef __THREE_PHA_EM_H
#define __THREE_PHA_EM_H
#include "main.h"
#include "v_stdio.h"
#include "debug.h"
#include "rtc.h"
#include "menu.h"
#define EM_CHECK	MainData.em_check
#define EM_VALUE	MainData.em_value
#define EM_DATA	  MainData.em_data

#define frequent_voltage 60


//#define EM_VALUE_DISPLAY	MainData.em_value_display
extern uint8_t forword_phase;	
extern uint8_t EM_VALUE_Ia_flag;
extern uint8_t EM_VALUE_Ia_oppsite_flag;

extern uint8_t setting_day_flag;



extern int Tariff;


extern uint8_t three_pha[4];
extern uint8_t CHECK_RevPhase;

extern uint8_t only_APhy_flag;//A相是否有电
extern uint8_t only_BPhy_flag;//B相是否有电
extern uint8_t only_CPhy_flag;//C相是否有电
extern uint8_t only_DPhy_flag;//D相是否有电
extern uint8_t ABCPhy_flag;//A,B,C三相是否都有电
extern uint8_t three_phase_angle_flag;//UI角度标志1，2，3，4
extern uint8_t current_reversal_end_flag;

#define rated_voltage  220  //220V
/*****************   60A     ************************/
#define start_current   0.01 
#define rated_current   1.5 
#define manganin_resistance   250   //锰铜阻值 250  微欧 
#define transformer_parameter  1    //互感器参数 1ma   



#define resistor_parameter  10    //电阻参数 10  
#define Pulse_constant   1200  
#define active_power_constant     1000     //功率下限值 
#define measurement_limit         38000000 //按照最大100A，取整,超量程会重置计量芯片
#define ib_res  2// b路电流采样电阻






/*****************   100A     ************************/
//#define start_current   0.02 
//#define rated_current   10     
//#define manganin_resistance   250   //锰铜阻值 170微欧 
//#define transformer_parameter  4  //互感器参数 4ma   
//#define Pulse_constant   8         //脉冲常数（100的倍数）


 ////#define manganin_resistance   170   //锰铜阻值 170微欧 
 
#define RacWrite 0x02


#define APhy  0x00
#define BPhy  0x04
#define CPhy  0x08
#define DPhy  0x10
#define ABCPhy 0x03
#define RacRead  0x01
#define RacWrite 0x02 
#define RacBroadcast 0


#define Actual_BAUDRate 4800     //实际波特率
#define BAUDRate_1Byte_OverTime  (float)(11*1000/Actual_BAUDRate*1.4)  //通信超时时间率
//=============================================================
//V9240 校验和寄存器  
//=============================================================
#define   CKSUM   0x0109       //校验和寄存器




#define phase_A 0x01
#define phase_B 0x02
#define phase_C 0x04
#define flgEtread    0x01
#define flgEtreadint 0x02
#define flgEtwrite   0x04
#define flgEtBwrite   0x08






#define   FREQINST  0x00CB     //瞬时频率值
#define   PAINST    0x00CC     //A路瞬时有功功率值
#define   QINST     0x00CD     //瞬时无功功率值
#define   IAINST    0x00CE     //A路瞬时电流有效值
#define   UINST     0x00CF     //瞬时电压有效值
#define   PAAVG     0x00D0     //A路平均有功功率值
#define   QAVG      0x00D1     //平均无功功率值 
#define   FRQAVG    0x00D2     //平均频率值 
#define   IAAVG     0x00D3     //A路平均电流有效值
#define   UAVG      0x00D4     //平均电压有效值
#define   PBINST    0x00D5     //B路瞬时有功功率值
#define   IBINST    0x00D6     //B路瞬时电流有效值
#define   PBAVG     0x00D7     //B路平均有功功率值
#define   IBAVG     0x00D8     //B路平均电流有效值
#define   UDCINST   0x00D9     //电压瞬时直流分量值
#define   IADCINST  0x00DA     //A路瞬时直流分量值
#define   IBDCINST  0x00DB     //B路瞬时直流分量值
#define   ZXDATREG  0x00DC     //电压过零点前一次采样值
#define   ZXDAT     0x00DD     //电压过零点当前点采样值
#define   PHDAT     0x00DE     //电压相位数据
#define   T8BAUD    0x00E0//0x00DF     //当前波特率通信时连续8bit下降沿时间数据

#define   AnaCtrl1_Val    0x10000000
//=============================================================
//V9240 校表参数寄存器  
//=============================================================
#define   PAC     0x00F6       //A通道有功功率比差校正
#define   PHC     0x00F7       //有功功率角差校正
#define   PADCC   0x00F8       //A通道有功功率小信号校正
#define   QAC     0x00F9       //A路无功功率比差校正
#define   QBC     0x00FA       //B路无功功率比差校正
#define   QADCC   0x00FB       //A路无功功率小信号校正
#define   QBDCC   0x00FC       //B路无功功率小信号校正
#define   IAC     0x00FD       //A路电流有效值比差校正
#define   IADCC   0x00FE       //A路电流有效值小信号校正
#define   UC      0x00FF       //电压有效值比差校正
#define   PBC     0x0100       //B路有功功率比差校正
#define   PBDCC   0x0101       //B路有功功率小信号校正
#define   IBC     0x0102       //B路电流有效值比差校正
#define   IBDCC   0x0103       //B路电流有效值小信号校正
#define   IAADCC  0x0104       //A路电流ADC直流偏置校正
#define   IBADCC  0x0105       //B路电流ADC直流偏置校正
#define   UADCC   0x0106       //电压ADC直流偏置校正
#define   BPFPARA 0x0107       //带通滤波器系数

#define   SysCtrl   0x0180   //系统控制寄存器
#define   SysSts  0x00CA       //系统状态寄存器


//#define K_BAUDRate  (float)(Actual_BAUDRate * 0.00390625)  //频率计算系数

//#define T8_BAUDRate (8 * 3276800 / Actual_BAUDRate) //实际波特率：T8计数值


/*
		宏 PHACtrlEnable(): 这个宏定义了一个控制操作，主要用于清除 PMU 的某些寄存器中的第 8/9/11 位（BIT8）。具体操作如下：
		PMU->IOAIE &= (~BIT8/9/11);: 清除 IOA 输入使能寄存器的第 8/9/11 位，表示禁用某个输入功能。
		PMU->IOAOEN &= (~BIT8/9/11);: 清除 IOA 输出使能寄存器的第 8/9/11 位，表示禁用某个输出功能。
		PMU->IOADAT &= (~BIT8/9/11);: 清除 IOA 数据寄存器的第 8/9/11 位，表示将该输出的状态设置为低。
*/

#define PHACtrlEnable()     {PMU->IOAIE&=(~BIT8);PMU->IOAOEN&=(~BIT8);PMU->IOADAT&=(~BIT8);}  //A相 P1.1 V9240控制 zyj 11.2 	 IOA8
#define PHACtrlDisable()    {PMU->IOAIE&=(~BIT8);PMU->IOAOEN&=(~BIT8);PMU->IOADAT|=(BIT8);}
#define PHBCtrlEnable()     {PMU->IOAIE&=(~BIT9);PMU->IOAOEN&=(~BIT9);PMU->IOADAT&=(~BIT9);}  //B相 P1.2 V9240控制 zyj 11.2    IOA9
#define PHBCtrlDisable()    {PMU->IOAIE&=(~BIT9);PMU->IOAOEN&=(~BIT9);PMU->IOADAT|=(BIT9);}
#define PHCCtrlEnable()     {PMU->IOAIE&=(~BIT11);PMU->IOAOEN&=(~BIT11);PMU->IOADAT&=(~BIT11);}  //C相 P1.3 V9240控制 zyj 11.2 IOA11
#define PHCCtrlDisable()    {PMU->IOAIE&=(~BIT11);PMU->IOAOEN&=(~BIT11);PMU->IOADAT|=(BIT11);}
#define PHDCtrlEnable()     {GPIOE->IE&=(~BIT13);GPIOE->OEN&=(~BIT13);GPIOE->DAT&=(~BIT13);}  //D相 P1.3 V9240控制 zyj 11.2 IOE13
#define PHDCtrlDisable()    {GPIOE->IE&=(~BIT13);GPIOE->OEN&=(~BIT13);GPIOE->DAT|=(BIT13);}

//31 27 23 19 15 11 7 3
// SysCtrl寄存器配置（系统控制寄存器0x0180）

#ifndef frequent_voltage
//50hz频率:
#define SysCtrl_ValueA   0x2C854000   // GU=0(×4), GIA=00(×32)
#define SysCtrl_ValueB   0x2C854000   // GU=0(×4), GIA=00(×32)
#define SysCtrl_ValueC   0x2C854000   // GU=0(×4), GIA=00(×32)
#define SysCtrl_ValueD   0x2C854000   // GU=0(×4), GIA=00(×32)
#else
 
		#if(frequent_voltage==60)
		
			#define SysCtrl_ValueA   0x2C854020   // GU=0(×4), GIA=00(×32)
			#define SysCtrl_ValueB   0x2C854020   // GU=0(×4), GIA=00(×32)
			#define SysCtrl_ValueC   0x2C854020   // GU=0(×4), GIA=00(×32)
			#define SysCtrl_ValueD   0x2C854020   // GU=0(×4), GIA=00(×32)
		
		#elif(frequent_voltage==50) 
		
			#define SysCtrl_ValueA   0x2C854000   // GU=0(×4), GIA=00(×32)
			#define SysCtrl_ValueB   0x2C854000   // GU=0(×4), GIA=00(×32)
			#define SysCtrl_ValueC   0x2C854000   // GU=0(×4), GIA=00(×32)
			#define SysCtrl_ValueD   0x2C854000   // GU=0(×4), GIA=00(×32)
		
		#else
		
			#define SysCtrl_ValueA   0x2C854000   // GU=0(×4), GIA=00(×32)
			#define SysCtrl_ValueB   0x2C854000   // GU=0(×4), GIA=00(×32)
			#define SysCtrl_ValueC   0x2C854000   // GU=0(×4), GIA=00(×32)
			#define SysCtrl_ValueD   0x2C854000   // GU=0(×4), GIA=00(×32)
		
		#endif
#endif
//50hz频率:
// #define SysCtrl_ValueA   0x2C854000   // GU=0(×4), GIA=00(×32)
// #define SysCtrl_ValueB   0x2C854000   // GU=0(×4), GIA=00(×32)
// #define SysCtrl_ValueC   0x2C854000   // GU=0(×4), GIA=00(×32)
// #define SysCtrl_ValueD   0x2C854000   // GU=0(×4), GIA=00(×32)

// 旧配置(不匹配,已废弃): 硬件×4增益，但代码用×32系数
//#define SysCtrl_ValueA   0x2C854000   // GU=1(×1), GIA=10(×4) ← 错误配置
//#define SysCtrl_ValueB   0x2C854000
//#define SysCtrl_ValueC   0x2C854000
//#define SysCtrl_ValueD   0x2C854000

#define BPFPARA_ValueDef   0x806764B6   //BPFPARA寄存器值默认值





// 定义圆周率PI
#define PI 3.1415926

//定义掉零线匹配参数
typedef struct {
    float voltage;//电压
    float current;//电流
    float power;//功率
	  int32_t active_power;//功率寄存器
} PowerData;

typedef enum
{
	three_phase_data_read = 0,
	three_phase_data_recv,
	three_phase_power_acqure,
	three_phase_Phase_detect,
	//three_phase_power_t8buad,
	three_phase_rate_set,   //费率设置
	three_phase_maxdemand, //最大需量检测
	three_phase_bypass,		//旁路检测
	three_phase_reversal,//反向电流检测
	max_demand_screen	//最大需量屏幕轮显数据获取
} three_phase_process_t;
extern three_phase_process_t three_phase_process;

typedef enum
{
	A = 0,
	B,
	C,
	D,
} Read_ABC_Phase_t;
extern Read_ABC_Phase_t Read_ABC_Phase;

typedef struct 
{
    uint32_t BPFPARA_Value[4];
    uint16_t ui_CRC;
}S_BPFPARA_Value;

extern S_BPFPARA_Value gs_BPFPARA_Value;    //带通滤波器系数寄存器

typedef struct
{
    uint32_t  RacPHC;             //有功功率角差 BIT[24:16]为IB通道;BIT[8:0]为IA通道
    uint32_t  RacUC;              //电压有效值比差寄存器
    uint32_t  RacIAC;             //A路电流有效值比差寄存器
    uint32_t  RacPAC;             //A路有功功率比差寄存器
    uint32_t  RacPADCC;           //A路有功功率二次补偿寄存器                
    uint32_t  RacQADCC;           //A路无功功率二次补偿寄存器  
    uint32_t  RacIADCC;           //A路电流有效值二次校正寄存器
}S_JBRE;





typedef struct
{
        float_t intput_v;      //到单片机电压                                
        float_t intput_Ia;   //到单片机a路电流                  
        uint32_t ratio_volt; //电压比例系数
        uint32_t ratio_IA;   //a路电流比例系数
        uint32_t ratio_IB;   //b路电流比例系数
        uint32_t ratio_PA;   //a路功率比例系数
        uint32_t ratio_PB;   //b路功率比例系数
        uint32_t Pulse_threshold;//能量桶门限值
        uint32_t start_threshold;//启动阈值
				float_t intput_Id;                // 到单片机零线电流
        uint32_t ratio_ID;                // 零线电流比例系数
        
        // AT指令可调校准系数
        float_t voltage_coefficient;      // 电压校准系数（默认1.0）
        float_t current_coefficient;      // 电流校准系数（默认1.0）
        float_t power_coefficient;        // 功率校准系数（默认1.0）
				//uint16_t setCoefficientTime;       // 设置倍比的次数
        
} em_config_t;

extern em_config_t em_config;



 
typedef struct
{
    int32_t volt_average_A;       //A相表显电压 
	  int32_t am_average_A;       //表显电流     
	  int32_t frequency_A;          //A相频率
	  int32_t real_active_power_A;     //A相有功功率
    int32_t active_power_A;     //A相有功功率 
    int32_t real_reactive_power_A;   //A相无功功率	
	  int32_t reactive_power_A;   //A相无功功率 
	  int32_t apparent_power_A;   //A相视在功率
	  int32_t zxdatreg_A;
	  int32_t zxdat_A;
	  int32_t phdat_A;
	  int32_t t8baud_A;
		int32_t am_diretct;
	  
} A_phase_power_t;


typedef struct
{
    int32_t volt_average_B;       //B相表显电压
	  int32_t am_average_B;       //表显电流 
	  int32_t frequency_B;          //A相频率 
	  int32_t real_active_power_B;
	  int32_t active_power_B;     //B相有功功率
	  int32_t real_reactive_power_B;   //B相无功功率
	  int32_t reactive_power_B;   //B相无功功率 
	  int32_t apparent_power_B;   //B相视在功率 
	  int32_t zxdatreg_B;
	  int32_t zxdat_B;
	  int32_t phdat_B;
	  int32_t t8baud_B;
		int32_t am_diretct;
} B_phase_power_t;

typedef struct
{
    int32_t volt_average_C;       //C相表显电压 	 	
	  int32_t am_average_C;       //表显电流     
	  int32_t frequency_C;          //A相频率 
	  int32_t real_active_power_C;
	  int32_t active_power_C;     //C相有功功率
	  int32_t real_reactive_power_C;   //C相无功功率 
    int32_t reactive_power_C;   //C相无功功率 
	  int32_t apparent_power_C;   //B相视在功率 
	  int32_t zxdatreg_C;
	  int32_t zxdat_C;
	  int32_t phdat_C;
	  int32_t t8baud_C;
		int32_t am_diretct;
} C_phase_power_t;

typedef struct
{
    int32_t volt_average_D;       //C相表显电压 	 	
	  int32_t am_average_D;       //表显电流     
	  int32_t frequency_D;          //A相频率 
	  int32_t fre_D;
	  int32_t real_active_power_D;
	  int32_t active_power_D;     //C相有功功率
	  int32_t real_reactive_power_D;   //C相无功功率 
    int32_t reactive_power_D;   //C相无功功率 
	  int32_t apparent_power_D;   //B相视在功率 
	  int32_t zxdatreg_D;
	  int32_t zxdat_D;
	  int32_t phdat_D;
	  int32_t t8baud_D;
} D_phase_power_t;


typedef struct
{
    A_phase_power_t A_phase_power;
	  B_phase_power_t B_phase_power;
    C_phase_power_t C_phase_power;
	  D_phase_power_t D_phase_power;
	

} em_register_t;

extern em_register_t em_register;

typedef union
{
    uint32_t lword;
    uint16_t word[2];
    uint8_t  byte[4]; 
}Word32;

#define     EBIT0       0x0001
#define     EBIT1       0x0002
#define     EBIT2       0x0004
#define     EBIT3       0x0008
#define     EBIT4       0x0010
#define     EBIT5       0x0020
#define     EBIT6       0x0040
#define     EBIT7       0x0080
#define     EBIT8       0x0100
#define     EBIT9       0x0200
#define     EBIT10      0x0400
#define     EBIT11      0x0800
#define     EBIT12      0x1000
#define     EBIT13      0x2000
#define     EBIT14      0x4000
#define     EBIT15      0x8000
#define     EBIT16      0x00010000
#define     EBIT17      0x00020000
#define     EBIT18      0x00040000
#define     EBIT19      0x00080000
#define     EBIT20      0x00100000
#define     EBIT21      0x00200000
#define     EBIT22      0x00400000
#define     EBIT23      0x00800000
#define     EBIT24      0x01000000
#define     EBIT25      0x02000000
#define     EBIT26      0x04000000
#define     EBIT27      0x08000000
#define     EBIT28      0x10000000
#define     EBIT29      0x20000000
#define     EBIT30      0x40000000
#define     EBIT31      0x80000000


typedef struct 
{
  uint8_t ucStatus;               
  uint8_t ucSendLen;
  uint8_t ucSendPoint;
  uint8_t ucRevLen;
  uint8_t ucRevPoint;
  uint8_t sen_Buf[20];
	uint8_t rev_Buf[72];
	int a_rev_wait;//A相采样超时次数
	int b_rev_wait;//B相采样超时次数
	int c_rev_wait;//C相采样超时次数
	int d_rev_wait;//零线采样超时次数
}S_RacCtrl;
extern S_RacCtrl gs_RacCtrl;


typedef struct
{
    uint8_t uc_Phystat;
    uint8_t uc_Physendtim;
    uint8_t uc_Sendstat;
    uint8_t uc_Uartstat;
}S_RacPhy;
extern S_RacPhy gs_RacPhy;




//typedef struct
//{
//    uint32_t  ul_U[3];         
//    uint32_t  ul_I[3];    
//    uint32_t  ul_P[4];
//    uint32_t  ul_Hz[3];
//}S_UI;

//extern S_UI gs_UI;

enum
{
     power_a = 0x01,
     power_b = 0x02,
     power_c = 0x04,
};

void em_init(void);
void em_checkdata_init(void);
void em_checkdata_write(void);
//void em_Set_checksum(void);

void Cummulative_collect(void);
void bypass_detection(void);
//void em_check_compute(void);
float_t em_error_compute(float_t value_n, float_t value);
float_t em_ratioerror_compute(float_t E, int32_t em_check);
void em_process(void);
void emerr_check(void);
int calendar_setting(uint8_t * data);
void Uart5_Transmit(void);
void Uart5_Receive(void);
void ReadRaccoonInt(uint16_t Addr,uint8_t num,uint8_t Phyadd);
uint8_t WriteRaccoon(uint32_t Data,uint16_t Addr,uint8_t Phyadd);
uint8_t UpdateRaccoonPara(void);


bool ABCPhase_data_read(void);

void three_pha_init(void);
void three_pha_check(void);
void A_pha_em_process(void);
void B_pha_em_process(void);
void C_pha_em_process(void);

void ReadbackABCPhy(uint8_t Phyadd);
void ABCPhase_power_acqure(uint8_t Phyadd);
//void BroadcastWriteRaccoon(uint32_t Data,uint16_t Addr);
void measure_para_init(void);
void three_pha_em_init(void);
void Check_ABC_Phase(void); 
void three_pha_max_demad(void);  
void three_pha_energy(uint8_t save_type);
void Init_Uart5(uint8_t ucBode);//计量芯片支持奇校验
uint8_t UpdateRaccoonPara(void);//更新所有相位芯片数据 
uint8_t UpdateRaccoonParaABC(uint8_t phyadd);//更新相位芯片数据 
void clear_measurement_data(void);//进入低功耗，清除当前临时计量数

#endif

