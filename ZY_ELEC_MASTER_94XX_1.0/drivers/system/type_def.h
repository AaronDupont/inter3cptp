/**
  ******************************************************************************
  * @file    type_def.h 
  * @author  Application Team
  * @version V1.5.0
  * @date    2022-09-20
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

#define BIT0			0x00000001
#define BIT1			0x00000002
#define BIT2			0x00000004
#define BIT3			0x00000008
#define BIT4			0x00000010
#define BIT5			0x00000020
#define BIT6			0x00000040
#define BIT7			0x00000080
#define BIT8			0x00000100
#define BIT9			0x00000200
#define BIT10			0x00000400
#define BIT11			0x00000800
#define BIT12			0x00001000
#define BIT13			0x00002000
#define BIT14			0x00004000
#define BIT15			0x00008000
#define BIT16			0x00010000
#define BIT17			0x00020000
#define BIT18			0x00040000
#define BIT19			0x00080000
#define BIT20			0x00100000
#define BIT21			0x00200000
#define BIT22			0x00400000
#define BIT23			0x00800000
#define BIT24			0x01000000
#define BIT25			0x02000000
#define BIT26			0x04000000
#define BIT27			0x08000000
#define BIT28			0x10000000
#define BIT29			0x20000000
#define BIT30			0x40000000
#define BIT31			0x80000000

#if  defined ( __GNUC__ )
  #ifndef __weak
    #define __weak   __attribute__((weak))
  #endif /* __weak */
  #ifndef __packed
    #define __packed __attribute__((__packed__))
  #endif /* __packed */
#endif /* __GNUC__ */


/* Macro to get variable aligned on 4-bytes, for __ICCARM__ the directive "#pragma data_alignment=4" must be used instead */
#if defined   (__GNUC__)        /* GNU Compiler */
  #ifndef __ALIGN_END
    #define __ALIGN_END    __attribute__ ((aligned (4)))
  #endif /* __ALIGN_END */
  #ifndef __ALIGN_BEGIN
    #define __ALIGN_BEGIN
  #endif /* __ALIGN_BEGIN */
#else
  #ifndef __ALIGN_END
    #define __ALIGN_END
  #endif /* __ALIGN_END */
  #ifndef __ALIGN_BEGIN
    #if defined   (__CC_ARM)      /* ARM Compiler */
      #define __ALIGN_BEGIN    __align(4)
    #elif defined (__ICCARM__)    /* IAR Compiler */
      #define __ALIGN_BEGIN
    #endif /* __CC_ARM */
  #endif /* __ALIGN_BEGIN */
#endif /* __GNUC__ */

/**
  * @brief  __NOINLINE definition
  */
#if defined ( __CC_ARM   ) || defined   (  __GNUC__  )
/* ARM & GNUCompiler
   ----------------
*/
#define __NOINLINE __attribute__ ( (noinline) )

#elif defined ( __ICCARM__ )
/* ICCARM Compiler
   ---------------
*/
#define __NOINLINE _Pragma("optimize = no_inline")

#endif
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
