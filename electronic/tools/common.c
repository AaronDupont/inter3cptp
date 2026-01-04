/************************
模块间数据读写调用API
************************/
#include "main.h"




/***********计量模块***********/
Em_data_process_result_T Common_EM_Data;

// 从计量模块读取数据
uint8_t Common_EM_Read(void)
{
	if (em_read_data(&Common_EM_Data))
	{
		return (true);
	}
	return (false);

}

// 往计量模块写入数据
uint8_t Common_EM_Write(em_write_data_type_T TYPE)
{
	if (em_write_data(TYPE, &Common_EM_Data))
	{
		return (true);
	}
	return (false);
}


/***********显示与交互模块***********/
LCD_Special_process_result_T Common_LCD_Data;
void Common_LCD_Special(void)
{
	// 象限图标
	Common_LCD_Data.UpSpecial_Register_T.upspecial &= 0xF0;
	switch (EM_Read_Module.quadrant)
	{
		case E_Q_II:
		{
			Common_LCD_Data.UpSpecial_Register_T.upspecial |= 0x02;
		}
		break;
		
		case E_Q_III:
		{
			Common_LCD_Data.UpSpecial_Register_T.upspecial |= 0x04;
		}
		break;
		
		case E_Q_IV:
		{
			Common_LCD_Data.UpSpecial_Register_T.upspecial |= 0x08;
		
		}
		break;
		
		default:
		{
			Common_LCD_Data.UpSpecial_Register_T.upspecial |= 0x01;		
		}
		break;
	}

	// 电压图标
	DownSpecial_Flag.Special_L1 = !EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Miss_U_A;
	DownSpecial_Flag.Special_L2 = !EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Miss_U_B;
	DownSpecial_Flag.Special_L3 = !EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Miss_U_C;
	
	// 电流缺相 箭头图标都不亮
	if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Miss_I_A)
	{
		Common_LCD_Data.DownSpecial_Register_T.downspecial &= 0xFFFFF87;
	}
	else
	{
		// 反向电流
		if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Reverse_I_A)
		{
			DownSpecial_Flag.Special_reverse_flag = 1;
			DownSpecial_Flag.Special_I1_reverse = 1;
			DownSpecial_Flag.Special_I1_forward = 0;
		}
		else
		{
			DownSpecial_Flag.Special_reverse_flag = 0;
			DownSpecial_Flag.Special_I1_reverse = 0;
			DownSpecial_Flag.Special_I1_forward = 1;
		}
		DownSpecial_Flag.Special_I1 = 1;
		DownSpecial_Flag.Special_I1_transverse = 1;
	}
	if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Miss_I_B)
	{
		Common_LCD_Data.DownSpecial_Register_T.downspecial &= 0xFFFF87F;
	}
	else
	{		
		// 反向电流
		if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Reverse_I_B)
		{
			DownSpecial_Flag.Special_reverse_flag = 1;
			DownSpecial_Flag.Special_I2_reverse = 1;
			DownSpecial_Flag.Special_I2_forward = 0;
		}
		else
		{
			DownSpecial_Flag.Special_reverse_flag = 0;
			DownSpecial_Flag.Special_I2_reverse = 0;
			DownSpecial_Flag.Special_I2_forward = 1;
		}
		DownSpecial_Flag.Special_I2 = 1;
		DownSpecial_Flag.Special_I2_transverse = 1;
	}
	if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Miss_I_C)
	{
		Common_LCD_Data.DownSpecial_Register_T.downspecial &= 0xFFF87FF;
	}
	else
	{
		// 反向电流
		if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Reverse_I_C)
		{
			DownSpecial_Flag.Special_reverse_flag = 1;
			DownSpecial_Flag.Special_I3_reverse = 1;
			DownSpecial_Flag.Special_I3_forward = 0;
		}
		else
		{
			DownSpecial_Flag.Special_reverse_flag = 0;
			DownSpecial_Flag.Special_I3_reverse = 0;
			DownSpecial_Flag.Special_I3_forward = 1;
		}
		DownSpecial_Flag.Special_I3_transverse = 1;
		DownSpecial_Flag.Special_I3 = 1;
	}
	
	// 场内图标
	if (MainData.em_special.changnei)
	{
		DownSpecial_Flag.Special_changnei = 1;
	}
	else
	{
		DownSpecial_Flag.Special_changnei = 0;
	}
	
	// 旁路图标
	if (EM_Read_Module.ReadAlarm.ReadRegister_T.Readflag.Currentbypass)
	{
		DownSpecial_Flag.Special_bypass = 1;
	}
	else
	{
		DownSpecial_Flag.Special_bypass = 0;
	}
	
	// 继电器图标
	DownSpecial_Flag.Special_relay_down = 1;
	if (MainData.em_special.relay_state)
	{
		DownSpecial_Flag.Special_relay_up = 1;
	}
	else
	{
		DownSpecial_Flag.Special_relay_up = 0;
	}
	
	// 页面显示特定图标
	switch (LCD_Show_special)
	{
		case LCD_SHOW_CLOCK:
		{
			UpSpecial_Flag.Special_clock = 1;
		}
		break;
		
		case LCD_SHOW_COS:
		{
			UpSpecial_Flag.Special_cos = 1;
		}
		break;
		
		default:
		{
			Common_LCD_Data.UpSpecial_Register_T.upspecial &= 0x6F;
		}
		break;	
	}
	
	//  开关盖图标显示
	// 上盖
	if (KEY_UPCOVER_OPEN_FLAG == 1)
	{
		DownSpecial_Flag.Special_cover_1 = 1;
	}
	else
	{
		DownSpecial_Flag.Special_cover_1 = 0;
	}
	// 下盖
	if (KEY_TERMINALCOVER_OPEN_FLAG == 1)
	{
		DownSpecial_Flag.Special_cover_2 = 1;
	}
	else
	{
		DownSpecial_Flag.Special_cover_2 = 0;
	}
	
	
}







