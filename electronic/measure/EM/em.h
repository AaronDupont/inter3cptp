#ifndef __EM_H
#define __EM_H

#include "v_stdio.h"
#include "debug.h"
#include "rtc.h"
#include "menu.h"
#define EM_CHECK	MainData.em_check
#define EM_VALUE	MainData.em_value
//#define EM_DATA	  MainData.em_data


//#define EM_VALUE_DISPLAY	MainData.em_value_display
extern uint8_t forword_phase;	
extern uint8_t EM_VALUE_Ia_flag;
extern uint8_t EM_VALUE_Ia_oppsite_flag;





#define M_TX_RX_GPIO_TYPE	GPIOB	
#define M_GPIODATINITTYPE GPIO_B

#define M_TX_PINNUM	  7
#define M_TX_GPIO_PIN		GPIO_Pin_7

#define M_RX_PINNUM		1
#define M_RX_GPIO_PIN		GPIO_Pin_1





#define rated_voltage  220  //230V
/*****************   60A     ************************/
#define start_current   0.01 
#define rated_current   5 
#define manganin_resistance   250   //锰铜阻值 250  微欧 
#define transformer_parameter  2  //互感器参数 2ma   
#define Pulse_constant   1200  
#define active_power_constant     1000     //功率下限值 
#define measurement_limit         38000000 //按照最大100A，取整,超量程会重置计量芯片

#define ib_res  2  // b路电流采样电阻

//=============================================================
//V9360 校验和寄存器  
//=============================================================




#define flgEtread    0x01
#define flgEtreadint 0x02
#define flgEtwrite   0x04
#define flgEtBwrite  0x08





// 定义圆周率PI
#define PI 3.1415926






typedef struct {
    float voltage;//电压
    float current;//电流
    float power;//功率
	  int32_t active_power;//功率寄存器
} PowerData;

typedef enum
{
	single_phase_data_read = 0,
	single_phase_data_recv,

} EM_PROCESS_T;
extern EM_PROCESS_T single_phase_process;


 
typedef struct
{
		float_t active_power_A;  //A相有功功率
		float_t reactive_power_A;//A相无功功率
		float_t active_power_B;  //B相有功功率
		float_t reactive_power_B;//B相无功功率
	
		float_t volt_average;    //平均电压 
		float_t current_average_A; //表显电流 A    
		float_t current_average_B; //表显电流 B   
	
	  float_t frequency;       // 频率
	  float_t apparent_power_A;   //A路视在功率
	  float_t apparent_power_B;   //B路视在功率

 		float_t act_pf;     //有功功率因数
		float_t act_pf_A;     //A 有功功率因数
		float_t act_pf_B;     //B 有功功率因数
	
    float_t react_pf;   //无功功率因数
		float_t react_pf_A;     //A 无功功率因数
		float_t react_pf_B;     //B 无功功率因数	
	
	
		float_t fundamental_current_a; // 基波电流a
	
	  
}  EM_RMS_DATA_T;

extern EM_RMS_DATA_T EM_rms_data;



typedef union
{
    uint32_t lword;
    uint16_t word[2];
    uint8_t  byte[4]; 
}Word32;




typedef enum{
	 FUNDAMENTAL_MEASURE =0,
	 TOTAL_HARMONIC_MEASURE,
	 ABSOULTE_TOTAL_HARMONIC_MEASURE,

}  MEASURE_MODE ;




#define SETA 0x00
#define SETB 0x55
typedef struct
{
    uint8_t ucSta;                //当前通道
    uint8_t ucACnt;               //A通道计数
    uint8_t ucBCnt;               //B通道计数
    uint8_t ucGate;               //计数门限
}S_CHANNEL;
extern	S_CHANNEL gs_Channel;



typedef struct
{
    uint32_t  ul_P;
    uint32_t  ul_Q;
    uint32_t  ul_U;         
    uint32_t  ul_I1;    
    uint32_t  ul_I2;
    uint32_t  ul_Hz;
    uint32_t  ul_PB;
    uint32_t  ul_QB;
    uint32_t  ul_SA;
    uint32_t  ul_SB;
	
		uint32_t  ul_data_ch1; // 基波通道1 补码数据, 默认给的有功a
		uint32_t  ul_data_ch2; // 基波通道2 补码数据,	配置给电流a
		
} RMS_YM;
extern RMS_YM gs_Rms_ym;






typedef struct
{
   
    uint32_t ul_EGYTH;      //有功门限值寄存器
    uint32_t ul_CTH;        //起动/潜动判断门限值寄存器 0.2%
	
    uint32_t ul_PHC;        //角差校正寄存器
    uint32_t ul_CALI_RMSUA; //全波电压有效值比差寄存器
	
    uint32_t ul_CALI_RMSIA; //IA全波电流有效值比差寄存器
    uint32_t ul_CALI_RMSIB; //IB全波电流有效值比差寄存器
	
    uint32_t ul_CALI_PA;    //全波有功功率A比差寄存器
    uint32_t ul_DC_PA;      //全波有功功率A二次补偿寄存器
    uint32_t ul_DC_QA;      //全波无功功率A二次补偿寄存器
    uint32_t ul_DC_RMSIA;   //电流A有效值小信号校正
  
		uint32_t ul_CALI_PB;    //全波有功功率B比差寄存器
    uint32_t ul_DC_PB;      //全波有功功率B二次补偿寄存器
    uint32_t ul_DC_QB;      //全波无功功率B二次补偿寄存器
    uint32_t ul_DC_RMSIB;   //电流B有效值小信号校正 ZZP0313

    uint32_t ui_JbCRC;    // 校表参数的CRC结果
}S_JBPM;






typedef struct
{
	float_t intput_v;    //到单片机电压                                
	float_t intput_Ia;   //到单片机a路电流  
	float_t intput_Ib;   //到单片机b路电流  	
	uint32_t ratio_volt; //电压比例系数
	uint32_t ratio_IA;   //a路电流比例系数
	uint32_t ratio_IB;   //b路电流比例系数
	uint32_t ratio_PA;   //a路功率比例系数
	uint32_t ratio_PB;   //b路功率比例系数

	uint32_t start_threshold;//启动阈值
} em_config_t;







/******************* 变量声明 *******************/

extern uint16_t  guc_readrms_msCnt;

extern uint32_t rms_ul_U_Buf[10],rms_ul_I1_Buf[10];
extern uint32_t rms_ul_I1_Data[200];

extern signed long rms_ul_U_diff,rms_ul_I1C;
extern unsigned long long rms_ul_USum,rms_ul_I1Sum;
extern uint32_t rms_ul_I1Avg,rms_ul_UAvg;
extern double rms_ul_I1p,rms_ul_U_dp;
extern double rms_ul_UpxI1p;
extern uint32_t  tmp_fra, tmp_pack;

//extern S_JBPM gs_JbPm; 
extern em_config_t em_config;
extern uint8_t measure_mode;

/******************* 函数声明 *******************/
void Raccoon_UartReceive(void);
void em_data_read(void);
void power_factor_handler(void);
void em_read_rms_timer_handler(void);
void em_checksum(void);

void em_checkdata_write(void);
void Cummulative_collect(void);


void em_process(void);
void emerr_check(void);
void Uart5_Transmit(void);


uint8_t WriteRaccoon(uint32_t Data,uint16_t Addr);
uint8_t ReadRaccoon(uint16_t Addr, uint8_t num);


void reve_power_judge(void) ;






void measure_para_init(void);
void em_init(void);
void Check_ABC_Phase(void); 
void three_pha_max_demad(void);  
void three_pha_energy(uint8_t save_type);
void Init_Uart5(void);//计量芯片支持奇校验 
void RxReset_V9360(void);
void Raccoon_UpdatePar(void);//更新计量芯片数据 
void current_inscheck(void);
void current_gndcheck(void);
void current_nbtl_2A_more6hour(void);

void clear_measurement_data(void);//进入低功耗，清除当前临时计量数
void get_em_log(void);
void em_channel_A_or_B_switch(void);

#endif

