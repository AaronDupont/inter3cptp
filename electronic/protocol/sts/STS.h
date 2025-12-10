#ifndef __STS_H__
#define __STS_H__
#include "type_def.h"
#include "stdint.h"

#ifdef  _STS_C
	#define EXTRN
#else
	#define EXTRN extern
#endif


#define MAXNUM_TID 50				//最多保存TID 个数
#define MFRCODE_LEN 1				//表示制造厂商代码长度,可以为1字节或者2字节(bcd2位或4位)
#define MFRCODE (uint16)1000		//定义制造厂商代码
#define MAX_CREDIT  99999999		//信用寄存器最大值，0.01度
#define TOKEN_KEY_DLY 10			//密钥更改超时计数，单位1min,超时取消密钥更改
#define CHANNEL_KEY_INPUT   0X0A    //按键输入令牌方式
#define CHANNEL_645_INPUT   0X0B    // 645通信输入令牌方式

 #define TOKEN_BUF_LEN 20
	
	
#define DEBUGE 1
	



//Decoder First Authenticat return code
enum{
	AUT_SUCCESS  = 0,	//Successful
	AUT_ERR_CRC  = 1,	//CyclicRedundancyCodeError
	AUT_ERR_MFR  = 2,	//ManufacturerCodeError
};

//令牌类型0--信用传输令牌数据格式
 typedef struct{  
	uint16_t Crc16;               //crc
	uint16_t Amount;              //数量，1为高字节，0为低字节
	uint8_t TID[3];               //令牌识别码
	uint8_t RND:4;                //随机数，取最低4位
	uint8_t SubClass:4;           //子类型
	uint8_t Class:2;              //类型
	uint8_t :6;
	}S_TransferCredit;

 typedef union{
        struct{
            uint8_t b1:1;         //第一位，bit0
            uint8_t b2:1;
            uint8_t b3:1;
            uint8_t b4:1;
            uint8_t b5:1;
            uint8_t b6:1;
            uint8_t b7:1;
            uint8_t b8:1;
								 
            uint8_t b9:1;
            uint8_t b10:1;
            uint8_t b11:1;
            uint8_t b12:1;
            uint8_t b13:1;
            uint8_t b14:1;
            uint8_t b15:1;
            uint8_t b16:1;
        }_bit;
      uint16_t  _byte;
    }Control_Low16;

//令牌类型1--启动电表测试令牌数据格式，制造商代码8位
 typedef struct{
       uint16_t Crc16;                    //crc
       uint8_t MfrCode;                   //制造厂商编码
       Control_Low16 Control_low16;     //bit0-bit15
       uint16_t Control_M16;              //bit17-31
       uint8_t Control_H4:4;              //控制位高4位,bit32-bit35
       uint8_t SubClass:4;                //子类型
       uint8_t Class:2;                   //类型
       uint8_t :6;
	}S_InitiateTest_1;


//令牌类型1--启动电表测试令牌数据格式，制造商代码16位
 typedef struct{
       uint16_t Crc16;                //crc
       uint16_t MfrCode;              //制造厂商编码
       Control_Low16 Control_low16; //bit0-bit15
       uint8_t Control_M8;            //中8位
       uint8_t Control_H4:4;          //控制位高4位
       uint8_t SubClass:4;            //子类型
       uint8_t Class:2;               //类型
       uint8_t :6;
	}S_InitiateTest_2;

//令牌类型2-设置最大功率限额
 typedef struct{
        uint16_t Crc16;               //crc
        uint8_t MPL[2];               //最大功率限额寄存器
        uint8_t TID[3];               //令牌识别码
        uint8_t RND:4;                //随机数
        uint8_t SubClass:4;           //子类型 除3、4以外的2类令牌
        uint8_t Class:2;              //类型
        uint8_t :6;
	}S_Set_MPL;

//令牌类型2--清信用额
 typedef struct{
        uint16_t Crc16;               //crc
        uint8_t REG[2];               //信用寄存器
        uint8_t TID[3];               //令牌识别码
        uint8_t RND:4;                //随机数
        uint8_t SubClass:4;           //子类型 除3、4以外的2类令牌
        uint8_t Class:2;              //类型
        uint8_t :6;
	}S_CLR_Credit;

//令牌类型2--设置费率值
 typedef struct{
        uint16_t Crc16;		            //crc
        uint16_t Rate;                //费率寄存器
        uint8_t TID[3];               //令牌识别码
        uint8_t RND:4;                //随机数
        uint8_t SubClass:4;           //子类型 除3、4以外的2类令牌
        uint8_t Class:2;              //类型
        uint8_t :6;
	}S_SET_TI;

//令牌类型2--设解码器密钥第一段令牌数据格式
 typedef struct{
        uint16_t Crc16;               //crc
        uint8_t NKHO[4];              //新密钥高序
        uint8_t KT:2;                 //密钥类型
        uint8_t RES:1;                //保留
        uint8_t RO:1;                 //滚动密钥更改
        uint8_t KRN:4;                //密钥版本号
        uint8_t KENHO:4;              //密钥期满序号高序
        uint8_t SubClass:4;           //子类型 3
        uint8_t Class:2;              //类型
        uint8_t :6;
    }S_Set_1st_DecoderKey;

//令牌类型2--设解码器密钥第二段令牌数据格式
 typedef struct{
       uint16_t Crc16;                //crc
        uint8_t NKLO[4];              //新密钥低序
        uint8_t TI_num;               //费率索引号
        uint8_t KENLO:4;              //密钥期满序号低序
        uint8_t SubClass:4;           //子类型 4
        uint8_t Class:2;              //类型
        uint8_t :6;
    }S_Set_2nd_DecoderKey;

//令牌类型2--清窃电状态,Pad为0
 typedef struct{
       uint16_t Crc16;                //crc
        uint8_t Pad[2];               //寄存器
        uint8_t TID[3];               //令牌识别码
        uint8_t RND:4;                //随机数
        uint8_t SubClass:4;           //子类型 除3、4以外的2类令牌
        uint8_t Class:2;              //类型
        uint8_t :6;
	}S_CLR_TamperCondition;

//令牌类型2--设置相最大不平衡限额
 typedef struct{
       uint16_t Crc16;              //crc
        uint8_t MPPUL[2];           //相最大不平衡限额寄存器
        uint8_t TID[3];             //令牌识别码
        uint8_t RND:4;              //密钥期满序号低序
        uint8_t SubClass:4;         //子类型 4
        uint8_t Class:2;            //类型
        uint8_t :6;
	}S_Set_MPPUL;

//令牌类型2--STS保留
 typedef struct{
       uint16_t Crc16;              //crc
        uint8_t ResData[2];         //保留
        uint8_t TID[3];             //令牌识别码
        uint8_t RND:4;              //密钥期满序号低序
        uint8_t SubClass:4;         //子类型 4
        uint8_t Class:2;            //类型
        uint8_t :6;
	}S_STS_RESERVE;

typedef union{
    struct{
            uint8_t Accept:1;				//令牌接收
            uint8_t CRC_ERR:1;            //crc错误
            uint8_t Mfr_Error:1;          //制造商代码错误
            uint8_t Old_ERR:1;            //TID陈旧错误
            uint8_t Used_Error:1;         //TID已使用过
            uint8_t KeyExpired_Error :1;  //密钥期满错误
            uint8_t DDTK_Error :1;        //DDTK不能用于接受和传递信用令牌
            uint8_t _1stKCT:1;            //临时接受，正在读密钥更改令牌对应的设解码器密钥第一段令牌

            uint8_t _2ndKCT:1;            //临时接受，正在读密钥更改令牌对应的设解码器密钥第二段令牌
            uint8_t Overflow_Error:1;     //溢出错误，不接受令牌
            uint8_t KeyType_Error:1;      //令牌类型错误，密钥不能更改为该类型
            uint8_t Format_Error:1;       //格式错误
            uint8_t Range_Error:1;        //范围错误
            uint8_t Function_Error:1;     //功能错误，不接受令牌
			uint8_t Need_1st:1;				//待输入解码器第一段密钥
			uint8_t Need_2nd:1;				//待输入解码器第二段密钥
			uint8_t Reject:1;
			uint8_t :7;						//保留
    	}bit;
    uint8_t byte[3];
}S_Process_Result;



//DRN_1,MfrCode:2位BCD
 typedef struct{
        uint8_t MfrCode;            //制造厂商代码,2位BCD,64
        uint8_t DSN[4];             //解码器序列号,8位BCD
        uint8_t DRN_CHK;            //DRN检查位
	}S_DRN_1;

//DRN_1,MfrCode:4位BCD
 typedef struct{
        uint8_t MfrCode[2];         //制造厂商代码 ,4位BCD
        uint8_t DSN[4];             //解码器序列号,8位BCD
        uint8_t DRN_CHK;            //DRN检查位
	}S_DRN_2;

//S_PAN_1
//电表初始账号，6位发行识别码.制造厂商代码2位BCD
 typedef struct{
        uint8_t IIN[3];              //发行识别码 ,6位BCD :600727
        S_DRN_1 DRN;               //解码器基准编码(表号)
        uint8_t PAN_CHK;             //PAN检查位
	}S_PAN_1;

//S_PAN_2，
//电表初始账号，4位发行识别码,制造厂商代码4位BCD
 typedef struct{
        uint8_t IIN;              //发行识别码 ,4位BCD :0000
        S_DRN_2 DRN;            //解码器基准编码(表号)
        uint8_t PAN_CHK;          //PAN检查位
	}S_PAN_2;

//令牌类型种类
 enum{
	 Credittransfer=0,              //信用传递
	 No_Meter_Spec_manage,          //不指定电表管理
	 Meter_Spec_manage,             //指定电表的管理
	 Reserve,
	};

typedef struct{
        uint8_t d_key[8];                 //解码器密钥
        uint8_t buf1[9];                  //设解码器1缓存
        uint8_t buf2[9];                  //设解码器2缓存
        uint8_t DK[8];                    //当前密钥

        uint8_t timeout;                  //超时标志，显示用
        uint8_t DK_incomplete;            //解码器密钥更改状态 ,0表示完整
        uint8_t DK_1_accept;              //设解码器1已经接受，为1表示已经接受
        uint8_t DK_2_accept;              //设解码器2已经接受
        uint8_t KT;                       //当前解码器密钥类型
        uint8_t KRN;                      //解码器密钥版本
        uint8_t KEN;                      //密钥期满编号
        uint8_t TI_NUM;                  //当前费率号
        uint8_t RO;							//密钥滚动标志
		uint8_t RES;
		uint8_t DK_Order;				//解码器令牌输入顺序，01-解码器2先输入，其他-解码器1先输入
        uint32_t DK_change_delay;         //密钥更改超时计数器。30秒至10分钟
}S_DecoderTransferKey;




//令牌识别码
typedef struct{
        uint32_t  buf[MAXNUM_TID];         //历史50个TID数据
        uint8_t  Pos_num;                 //指向即将覆盖TID的地址
        uint8_t  Valid_num;               //指向有效TID个数,最大50
        uint32_t  Min;                     //最小TID
}S_TID_ROLL;


EXTRN S_DecoderTransferKey  key;         //解码器密钥
EXTRN S_TID_ROLL  tid;                   //历史TID数据
//EXTRN S_APDU_type APDU;

EXTRN uint8_t  Class;                      //令牌类型
EXTRN uint8_t  SubClass;                   //令牌子类型
EXTRN uint32_t tidbuf;                    //当前输入令牌TID

EXTRN S_Process_Result T_state;         //令牌状态，用于显示
EXTRN uint32_t  Credit;                    //信用值,单位0.01度,hex
EXTRN uint8_t  Credit_bcd[4];                    //信用值,单位0.01度,hex

EXTRN S_PAN_1 PAN_1;                    //电表初始账号1，6位发行识别码.600727  制造厂商代码2位BCD
EXTRN S_PAN_2  PAN_2;                    //电表初始账号2，4位发行识别码.0000  制造厂商代码4位BCD

EXTRN void STS_Proc( uint8_t *TOKEN_BCD);
EXTRN void STS_Status_Disp(void);
void sts_token_handle(uint8_t * token);
void sts_token_clear(void);

EXTRN uint8_t  Relay_dly;		//继电器动作延时时间，单位0.1S
//EXTRN S_Relay_CMD  Relay_CMD;	//继电器命令状态字

//DEBUGE
EXTRN uint8_t  TOKEN_BCD_test[10];		//调试用
#undef EXTRN

#endif
