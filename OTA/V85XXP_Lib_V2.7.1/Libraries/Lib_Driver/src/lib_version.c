/**
*******************************************************************************
  * @file    lib_version.c
  * @author  Application Team
  * @version V2.7.1
  * @date    2023-07-21
  * @brief   Version library.
*******************************************************************************/
#include "lib_version.h"

#define Target_DriveVersion  DRIVER_VERSION(2, 7)

/**
  * @brief  Gets Target driver's current version.
  * @param  None
  * @retval Version value
  *           Bit[15:8] : Major version
  *           Bit[7:0]  : Minor version 
  */
uint16_t Target_GetDriveVersion(void)
{
  return (Target_DriveVersion);
}

/*********************************** END OF FILE ******************************/
