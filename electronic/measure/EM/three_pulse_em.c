#include "main.h"




	
	
	
	
	
	
	
//	uint8_t cnt; // 循环计数器
//	uint8_t ledstatus; // 最终LED状态组合值		高位无功功率, 低位有功功率
//	static uint16_t pulsewidthcnt[] = {0, 0};	// 脉冲宽度计数器(控制LED亮灭持续时间)
//	static uint16_t pulsewidthtime[] = {PULSE_WIDTH_CNT, PULSE_WIDTH_CNT};	// 脉冲周期时间
//	static uint32_t poweracc[] = {0, 0};	// 能量桶累计值
//	static uint8_t led_temp_status[] = {PULSE_LED_OFF, PULSE_LED_OFF};	// 两路LED的当前状态
//	
//	// 循环处理两路LED(有功、无功)
//	for (cnt = 0; cnt < 2; cnt ++)
//	{
//		// 能量桶累加
////		poweracc[cnt] += PowerforPulse[cnt];
//	
//		// 到达门限值
//		if (poweracc[cnt] >= PULSE_PWR_THRESHOLD)
//		{
//			// 处于脉冲周期
//			if (pulsewidthcnt[cnt] > 0)
//			{
//				pulsewidthtime[cnt] -= pulsewidthcnt[cnt];
//				pulsewidthtime[cnt] /= 2;
//				led_temp_status[cnt] = PULSE_LED_TOGGLE;
//			}
//			// 脉冲周期起始
//			else
//			{
//				led_temp_status[cnt] = PULSE_LED_ON;
//			}
//			// 重置门限值
//			poweracc[cnt] -= PULSE_PWR_THRESHOLD;
//			// 重置脉冲宽度,也就是灯亮灭时间
//			pulsewidthcnt[cnt] = pulsewidthtime[cnt];
//		}
//		// 没到门限值
//		else
//		{
//			// 脉冲宽度结束
//			if (pulsewidthcnt[cnt] == 0)
//			{
//				// 脉冲周期没结束
//				if (pulsewidthtime[cnt] <= PULSE_WIDTH_CNT / 2)
//				{
//					led_temp_status[cnt] = PULSE_LED_TOGGLE;
//				}
//				else
//				{
//					led_temp_status[cnt] = PULSE_LED_OFF;
//				}
//			}
//			else
//			{
//				pulsewidthcnt[cnt] -= 1;
//			}
//		}
//	}
//	// 高位无功、低位有功,组合LED状态并返回
//	ledstatus = led_temp_status[0] | (led_temp_status[1] << 4);
//	return (ledstatus);
//}


// LED状态控制
void Three_phase_led_process(uint8_t status)
{
//	// 有功LED状态
//	uint8_t ActLedStatus = status & 0x0F;
//	// 无功LED状态
//	uint8_t ReactLedStatus = (status >> 4) & 0x0F;
//	// 当前LED状态
//	static uint8_t ActLedCurrent = PULSE_LED_OFF;
//	static uint8_t ReactLedCurrent = PULSE_LED_OFF;
//	
//	// 根据当前LED状态控制对应的LED开关
//	// 有功
//	switch (ActLedStatus)
//	{
//		case PULSE_LED_ON:
//		{
//			ActLedCurrent = PULSE_LED_ON;
//		}
//		break;
//		
//		case PULSE_LED_OFF:
//		{
//			ActLedCurrent = PULSE_LED_OFF;
//		}
//		break;
//		
//		case PULSE_LED_TOGGLE:
//		{
//			ActLedCurrent = !ActLedCurrent;
//		}
//		break;
//	}
////	LED_ACT(ActLedCurrent);	
//	
//	
//	
//	// 无功
//	switch (ReactLedStatus)
//	{
//		case PULSE_LED_ON:
//		{
//			ActLedCurrent = PULSE_LED_ON;
//		}
//		break;
//		
//		case PULSE_LED_OFF:
//		{
//			ActLedCurrent = PULSE_LED_OFF;
//		}
//		break;
//		
//		case PULSE_LED_TOGGLE:
//		{
//			ActLedCurrent = !ActLedCurrent;
//		}
//		break;	
//	}
////	LED_REACT(ActLedCurrent);
//	
}




