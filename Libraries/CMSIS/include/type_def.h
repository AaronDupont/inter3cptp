/**
  ******************************************************************************
  * @file    type_def.h 
  * @author  Application Team
  * @version V4.4.0
  * @date    2018-09-27
  * @brief   Typedef file
  ******************************************************************************
  * @attention
  *
  ******************************************************************************
  */

#ifndef __TYPE_DEF_H
#define __TYPE_DEF_H

#define ENABLE  1
#define DISABLE 0
#define IS_FUNCTIONAL_STATE(__STATE__) (((__STATE__) == DISABLE) || ((__STATE__) == ENABLE))

#define BIT_BAND(addr, bitnum)        *((volatile unsigned long *)((((uint32_t)addr) & 0xF0000000) + \
                                        0x2000000 + ((((uint32_t)addr) & 0xFFFFF) << 5) + (bitnum << 2)))

#define BIT0      0x00000001
#define BIT1      0x00000002
#define BIT2      0x00000004
#define BIT3      0x00000008
#define BIT4      0x00000010
#define BIT5      0x00000020
#define BIT6      0x00000040
#define BIT7      0x00000080
#define BIT8      0x00000100
#define BIT9      0x00000200
#define BIT10     0x00000400
#define BIT11     0x00000800
#define BIT12     0x00001000
#define BIT13     0x00002000
#define BIT14     0x00004000
#define BIT15     0x00008000
#define BIT16     0x00010000
#define BIT17     0x00020000
#define BIT18     0x00040000
#define BIT19     0x00080000
#define BIT20     0x00100000
#define BIT21     0x00200000
#define BIT22     0x00400000
#define BIT23     0x00800000
#define BIT24     0x01000000
#define BIT25     0x02000000
#define BIT26     0x04000000
#define BIT27     0x08000000
#define BIT28     0x10000000
#define BIT29     0x20000000
#define BIT30     0x40000000
#define BIT31     0x80000000

/*---------- EWARM ----------*/
#ifdef __ICCARM__
  #define __RAM_FUNC       __ramfunc
  #define __IN_RAMSECTION 
  
  #ifndef __ALIGN_END
    #define __ALIGN_END
  #endif /* __ALIGN_END */
  
  #ifndef __ALIGN_BEGIN
    #define __ALIGN_BEGIN
  #endif /* __ALIGN_BEGIN */
  
  #define __NOINLINE _Pragma("optimize = no_inline")
    
#endif

/*---------- MDK-ARM ----------*/
#ifdef __CC_ARM
  #define __RAM_FUNC       __attribute__((used))
  #define __IN_RAMSECTION 
  
  #ifndef __ALIGN_END
    #define __ALIGN_END
  #endif /* __ALIGN_END */
  
  #ifndef __ALIGN_BEGIN
    #define __ALIGN_BEGIN    __align(4)
  #endif /* __ALIGN_BEGIN */

  #define __NOINLINE __attribute__ ( (noinline) )
    

#endif

/*---------- GCC ----------*/
//#ifdef __GNUC__
//  #define __RAM_FUNC 
//  #define __IN_RAMSECTION __attribute__((section(".ram_exec")))
//  
//  #ifndef __weak
//    #define __weak   __attribute__((weak))
//  #endif /* __weak */
//  #ifndef __packed
//    #define __packed __attribute__((__packed__))
//  #endif /* __packed */
//  
//  #ifndef __ALIGN_END
//    #define __ALIGN_END    __attribute__ ((aligned (4)))
//  #endif /* __ALIGN_END */
//  #ifndef __ALIGN_BEGIN
//    #define __ALIGN_BEGIN
//  #endif /* __ALIGN_BEGIN */
//  
//  #define __NOINLINE __attribute__ ( (noinline) )
//    
//#endif


typedef union _INT8UBIT_  
{
	char  			c_value;

	unsigned char  	uc;

	struct	_U8_BITS_
	{
		unsigned char  bit0    :   1; 
		unsigned char  bit1    :   1;
		unsigned char  bit2    :   1;
		unsigned char  bit3    :   1;        
		unsigned char  bit4    :   1;
		unsigned char  bit5    :   1;
		unsigned char  bit6    :   1;
		unsigned char  bit7    :   1;       
	}bits;

}INT8UBIT;

typedef union _INT16UBIT_  
{
	short  			sw_value;

	unsigned short  uw;

	struct	_U16_BYTES_
	{
		unsigned char uc[2];
	}bytes;

	struct	_U16_BITS_
	{
		unsigned short  bit0    :   1; 
		unsigned short  bit1    :   1;
		unsigned short  bit2    :   1;
		unsigned short  bit3    :   1;        
		unsigned short  bit4    :   1;
		unsigned short  bit5    :   1;
		unsigned short  bit6    :   1;
		unsigned short  bit7    :   1;

		unsigned short  bit8    :   1; 
		unsigned short  bit9    :   1;
		unsigned short  bit10    :   1;
		unsigned short  bit11    :   1;        
		unsigned short  bit12    :   1;
		unsigned short  bit13    :   1;
		unsigned short  bit14    :   1;
		unsigned short  bit15    :   1;        
	}bits;

}INT16UBIT;

typedef union _INT32UBIT_  
{
	long			sl_value;

	unsigned long  	ul;

	struct _days_
	{
		unsigned long	ul_hours	:	2;
		unsigned long	ul_Days		:	30;
	}days;

	struct _U32_BYTES_
	{
		unsigned char uc[4];
	}bytes;

	struct _U32_WORDS_
	{
		unsigned short uw[2];
	}words;

	struct _U32_BITS_
	{
		unsigned long  bit0    :   1; 
		unsigned long  bit1    :   1;
		unsigned long  bit2    :   1;
		unsigned long  bit3    :   1;        
		unsigned long  bit4    :   1;
		unsigned long  bit5    :   1;
		unsigned long  bit6    :   1;
		unsigned long  bit7    :   1;

		unsigned long  bit8    :   1; 
		unsigned long  bit9    :   1;
		unsigned long  bit10    :   1;
		unsigned long  bit11    :   1;        
		unsigned long  bit12    :   1;
		unsigned long  bit13    :   1;
		unsigned long  bit14    :   1;
		unsigned long  bit15    :   1;

		unsigned long  bit16    :   1; 
		unsigned long  bit17    :   1;
		unsigned long  bit18    :   1;
		unsigned long  bit19    :   1;        
		unsigned long  bit20    :   1;
		unsigned long  bit21    :   1;
		unsigned long  bit22    :   1;
		unsigned long  bit23    :   1;

		unsigned long  bit24    :   1; 
		unsigned long  bit25    :   1;
		unsigned long  bit26    :   1;
		unsigned long  bit27    :   1;        
		unsigned long  bit28    :   1;
		unsigned long  bit29    :   1;
		unsigned long  bit30    :   1;
		unsigned long  bit31    :   1;         
	}bits;

}INT32UBIT;

typedef union _INT64UBIT_  
{
	long long  			ll_value;

	unsigned long long  ulul;

	struct _half_bytes_
	{
		unsigned long long  bit0to3		:	4;
		unsigned long long  bit4to7		:	4;
	}half_bytes;

	struct _U64_BYTES_
	{
		unsigned char uc[8];
	}bytes;

	struct _U64_WORDS_
	{
		unsigned short uw[4];
	}words;

	struct _U64_DWORDS_
	{
		unsigned long ul[2];
	}dwords;

	struct _U64_BITS_
	{
		unsigned long long   bit0    :   1; 
		unsigned long long   bit1    :   1;
		unsigned long long   bit2    :   1;
		unsigned long long   bit3    :   1;        
		unsigned long long   bit4    :   1;
		unsigned long long   bit5    :   1;
		unsigned long long   bit6    :   1;
		unsigned long long   bit7    :   1;

		unsigned long long   bit8    :   1; 
		unsigned long long   bit9    :   1;
		unsigned long long   bit10    :   1;
		unsigned long long   bit11    :   1;        
		unsigned long long   bit12    :   1;
		unsigned long long   bit13    :   1;
		unsigned long long   bit14    :   1;
		unsigned long long   bit15    :   1;

		unsigned long long   bit16    :   1; 
		unsigned long long   bit17    :   1;
		unsigned long long   bit18    :   1;
		unsigned long long   bit19    :   1;        
		unsigned long long   bit20    :   1;
		unsigned long long   bit21    :   1;
		unsigned long long   bit22    :   1;
		unsigned long long   bit23    :   1;

		unsigned long long   bit24    :   1; 
		unsigned long long   bit25    :   1;
		unsigned long long   bit26    :   1;
		unsigned long long   bit27    :   1;        
		unsigned long long   bit28    :   1;
		unsigned long long   bit29    :   1;
		unsigned long long   bit30    :   1;
		unsigned long long   bit31    :   1;

		unsigned long long   bit32    :   1; 
		unsigned long long   bit33    :   1;
		unsigned long long   bit34    :   1;
		unsigned long long   bit35    :   1;        
		unsigned long long   bit36    :   1;
		unsigned long long   bit37    :   1;
		unsigned long long   bit38    :   1;
		unsigned long long   bit39    :   1;

		unsigned long long   bit40    :   1; 
		unsigned long long   bit41    :   1;
		unsigned long long   bit42    :   1;
		unsigned long long   bit43    :   1;        
		unsigned long long   bit44    :   1;
		unsigned long long   bit45    :   1;
		unsigned long long   bit46    :   1;
		unsigned long long   bit47    :   1;

		unsigned long long   bit48    :   1; 
		unsigned long long   bit49    :   1;
		unsigned long long   bit50    :   1;
		unsigned long long   bit51    :   1;        
		unsigned long long   bit52    :   1;
		unsigned long long   bit53    :   1;
		unsigned long long   bit54    :   1;
		unsigned long long   bit55    :   1;

		unsigned long long   bit56    :   1; 
		unsigned long long   bit57    :   1;
		unsigned long long   bit58    :   1;
		unsigned long long   bit59    :   1;        
		unsigned long long   bit60    :   1;
		unsigned long long   bit61    :   1;
		unsigned long long   bit62    :   1;
		unsigned long long   bit63    :   1;         
	}bits;

}INT64UBIT;


//兼容其他版本程序的数据类型宏定义
typedef unsigned char 		        uchar;
typedef unsigned short		        ushort;
typedef unsigned int		        uint;
typedef unsigned long		        ulong;

typedef unsigned char		        uint8;
typedef signed char					int8;
typedef unsigned int		        uint16;
typedef signed int					int16;
typedef unsigned long		        uint32;
typedef signed long					int32;




typedef unsigned long				u32;
typedef unsigned short				u16;
typedef unsigned char				u8;

typedef unsigned char int8u;
typedef unsigned short int16u;
typedef unsigned long int32u;




typedef enum {
    /** 0x00-0x0F */
    b_0000_0000=0,
    b_0000_0001,
    b_0000_0010,
    b_0000_0011,
    b_0000_0100,
    b_0000_0101,
    b_0000_0110,
    b_0000_0111,
    b_0000_1000,
    b_0000_1001,
    b_0000_1010,
    b_0000_1011,
    b_0000_1100,
    b_0000_1101,
    b_0000_1110,
    b_0000_1111,

    /** 0x10-0x1F */
    b_0001_0000,
    b_0001_0001,
    b_0001_0010,
    b_0001_0011,
    b_0001_0100,
    b_0001_0101,
    b_0001_0110,
    b_0001_0111,
    b_0001_1000,
    b_0001_1001,
    b_0001_1010,
    b_0001_1011,
    b_0001_1100,
    b_0001_1101,
    b_0001_1110,
    b_0001_1111,

    /** 0x20-0x2F */
    b_0010_0000,
    b_0010_0001,
    b_0010_0010,
    b_0010_0011,
    b_0010_0100,
    b_0010_0101,
    b_0010_0110,
    b_0010_0111,
    b_0010_1000,
    b_0010_1001,
    b_0010_1010,
    b_0010_1011,
    b_0010_1100,
    b_0010_1101,
    b_0010_1110,
    b_0010_1111,

    /** 0x30-0x3F */
    b_0011_0000,
    b_0011_0001,
    b_0011_0010,
    b_0011_0011,
    b_0011_0100,
    b_0011_0101,
    b_0011_0110,
    b_0011_0111,
    b_0011_1000,
    b_0011_1001,
    b_0011_1010,
    b_0011_1011,
    b_0011_1100,
    b_0011_1101,
    b_0011_1110,
    b_0011_1111,

    /** 0x40-0x4F */
    b_0100_0000,
    b_0100_0001,
    b_0100_0010,
    b_0100_0011,
    b_0100_0100,
    b_0100_0101,
    b_0100_0110,
    b_0100_0111,
    b_0100_1000,
    b_0100_1001,
    b_0100_1010,
    b_0100_1011,
    b_0100_1100,
    b_0100_1101,
    b_0100_1110,
    b_0100_1111,

    /** 0x50-0x5F */
    b_0101_0000,
    b_0101_0001,
    b_0101_0010,
    b_0101_0011,
    b_0101_0100,
    b_0101_0101,
    b_0101_0110,
    b_0101_0111,
    b_0101_1000,
    b_0101_1001,
    b_0101_1010,
    b_0101_1011,
    b_0101_1100,
    b_0101_1101,
    b_0101_1110,
    b_0101_1111,

    /** 0x60-0x6F */
    b_0110_0000,
    b_0110_0001,
    b_0110_0010,
    b_0110_0011,
    b_0110_0100,
    b_0110_0101,
    b_0110_0110,
    b_0110_0111,
    b_0110_1000,
    b_0110_1001,
    b_0110_1010,
    b_0110_1011,
    b_0110_1100,
    b_0110_1101,
    b_0110_1110,
    b_0110_1111,

    /** 0x70-0x7F */
    b_0111_0000,
    b_0111_0001,
    b_0111_0010,
    b_0111_0011,
    b_0111_0100,
    b_0111_0101,
    b_0111_0110,
    b_0111_0111,
    b_0111_1000,
    b_0111_1001,
    b_0111_1010,
    b_0111_1011,
    b_0111_1100,
    b_0111_1101,
    b_0111_1110,
    b_0111_1111,

    /** 0x80-0x8F */
    b_1000_0000,
    b_1000_0001,
    b_1000_0010,
    b_1000_0011,
    b_1000_0100,
    b_1000_0101,
    b_1000_0110,
    b_1000_0111,
    b_1000_1000,
    b_1000_1001,
    b_1000_1010,
    b_1000_1011,
    b_1000_1100,
    b_1000_1101,
    b_1000_1110,
    b_1000_1111,

    /** 0x90-0x9F */
    b_1001_0000,
    b_1001_0001,
    b_1001_0010,
    b_1001_0011,
    b_1001_0100,
    b_1001_0101,
    b_1001_0110,
    b_1001_0111,
    b_1001_1000,
    b_1001_1001,
    b_1001_1010,
    b_1001_1011,
    b_1001_1100,
    b_1001_1101,
    b_1001_1110,
    b_1001_1111,

    /** 0xA0-0xAF */
    b_1010_0000,
    b_1010_0001,
    b_1010_0010,
    b_1010_0011,
    b_1010_0100,
    b_1010_0101,
    b_1010_0110,
    b_1010_0111,
    b_1010_1000,
    b_1010_1001,
    b_1010_1010,
    b_1010_1011,
    b_1010_1100,
    b_1010_1101,
    b_1010_1110,
    b_1010_1111,

    /** 0xB0-0xBF */
    b_1011_0000,
    b_1011_0001,
    b_1011_0010,
    b_1011_0011,
    b_1011_0100,
    b_1011_0101,
    b_1011_0110,
    b_1011_0111,
    b_1011_1000,
    b_1011_1001,
    b_1011_1010,
    b_1011_1011,
    b_1011_1100,
    b_1011_1101,
    b_1011_1110,
    b_1011_1111,

    /** 0xC0-0xCF */
    b_1100_0000,
    b_1100_0001,
    b_1100_0010,
    b_1100_0011,
    b_1100_0100,
    b_1100_0101,
    b_1100_0110,
    b_1100_0111,
    b_1100_1000,
    b_1100_1001,
    b_1100_1010,
    b_1100_1011,
    b_1100_1100,
    b_1100_1101,
    b_1100_1110,
    b_1100_1111,

    /** 0xD0-0xDF */
    b_1101_0000,
    b_1101_0001,
    b_1101_0010,
    b_1101_0011,
    b_1101_0100,
    b_1101_0101,
    b_1101_0110,
    b_1101_0111,
    b_1101_1000,
    b_1101_1001,
    b_1101_1010,
    b_1101_1011,
    b_1101_1100,
    b_1101_1101,
    b_1101_1110,
    b_1101_1111,

    /** 0xE0-0xEF */
    b_1110_0000,
    b_1110_0001,
    b_1110_0010,
    b_1110_0011,
    b_1110_0100,
    b_1110_0101,
    b_1110_0110,
    b_1110_0111,
    b_1110_1000,
    b_1110_1001,
    b_1110_1010,
    b_1110_1011,
    b_1110_1100,
    b_1110_1101,
    b_1110_1110,
    b_1110_1111,

    /** 0xF0-0xFF */
    b_1111_0000,
    b_1111_0001,
    b_1111_0010,
    b_1111_0011,
    b_1111_0100,
    b_1111_0101,
    b_1111_0110,
    b_1111_0111,
    b_1111_1000,
    b_1111_1001,
    b_1111_1010,
    b_1111_1011,
    b_1111_1100,
    b_1111_1101,
    b_1111_1110,
    b_1111_1111,
} EBin;



typedef struct {
    int8u *q;
    int len;
    }S_Queue8;

typedef struct {
    int16u *q;
    int len;
    }S_Queue16;
typedef struct {
    int32u *q;
    int len;
    }S_Queue32;
//--------------时间格式-------------------------
typedef struct {
    int8u sec;
	int8u min;
	int8u hour;
	int8u date;
	int8u month;
	int8u year;
    int8u week;
    }Stime;

typedef struct {
	uchar min;
	uchar hour;
	uchar date;
	uchar month;
	uchar year;
    }Syymmddhhmm;

typedef struct {
	uchar hour;
	uchar date;
	uchar month;
	uchar year;
    }Syymmddhh;

typedef struct {
	uchar week;
	uchar date;
	uchar month;
	uchar year;
    }Syymmddww;

typedef struct {
	uchar date;
	uchar month;
	uchar year;
    }Syymmdd;

typedef struct {
    uchar sec;
	uchar min;
	uchar hour;
    }Shhmmss;

typedef struct {
	uchar min;
	uchar hour;
    }Shhmm;

typedef struct {
	uchar date;
	uchar month;
    }Smmdd;

typedef struct {
	uchar min;
	uchar hour;
	uchar date;
	uchar month;
    }Smmddhhmm;


//年月日时分秒
typedef union {
	uchar ch[6];
    Stime t;
	}Utime;


//年月日时分
typedef union{
	uchar ch[5];
	Syymmddhhmm t;
	}Uyymmddhhmm;


//年月日时
typedef union{
    uchar ch[4];
    Syymmddhh t;
	}Uyymmddhh;


//年月日周
typedef union{
    uchar ch[4];
    Syymmddww t;
	}Uyymmddww;


//时分秒
typedef union{
    uchar ch[3];
    Shhmmss t;
	}Uhhmmss;

//时分
typedef union{
	uchar ch[2];
    Shhmm t;
	}Uhhmm;

//月日
typedef union{
	uchar ch[2];
    Smmdd t;
	}Ummdd;

//月日时分
typedef union{
	uchar ch[4];
    Smmddhhmm t;
	}Ummddhhmm;

//----------------
typedef union
	{
	u16 x2;
	u8  c[2];
	}UIdata;

typedef union
	{
	u8 c[4];
	u32 x4;
	}ULdata;



//typedef  struct
//{

//	unsigned char    Seconds;
//	unsigned char    Minutes;
//	unsigned char    Hours;	
//	unsigned char    Day;
//	unsigned char    Month;
//	unsigned char    Year ;
//	unsigned char    week;
//}time_t;
#endif /* __TYPE_DEF_H */





/*********************************** END OF FILE ******************************/
