#ifndef __MAGNETIC_DETECTION_H
#define __MAGNETIC_DETECTION_H
#include "v_stdio.h"

// ´Å¼ì²âio¿Ú¶¨Òå

#define MAG_DETECTION_GPIO		GPIOE
#define MAG_DETECTION_Pin  		GPIO_Pin_12

#define MAG_STATUS_GET			GPIOBToF_ReadInputDataBit(MAG_DETECTION_GPIO,MAG_DETECTION_Pin )



void mag_detection_init(void);
uint8_t mag_detection_process(void);

#endif	


