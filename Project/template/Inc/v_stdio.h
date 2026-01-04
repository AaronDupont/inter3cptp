/**
  * @file    v_stdio.h
  * @author  Application Team
  * @version V2.5.0
  * @date    2022-10-18
  * @brief   standard printf.
******************************************************************************/

#ifndef __V_STDIO_H
#define __V_STDIO_H

#include <stdint.h>
#include "lib_clk.h"

#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>



typedef struct{
	uint8_t year;
	uint8_t month;
	uint8_t day;
	uint8_t hour;
	uint8_t minute;
	uint8_t second;
		
} Time_bcd_t;


void Stdio_Init(void);

#endif

/*********************************** END OF FILE ******************************/
