/****摘    要：■计量脉冲模块
******************************************************************************************************/
#include "three_pha_em_pulse.h"
#include "three_pha_em_pulse.h"

#include "main.h"

extern void three_pha_puse_process(void);
em_Pulse_t em_Pulse = {0};
power_t power;

uint8_t is_screen_full = 0;//屏幕是否满屏

//S_JBPM gs_JbPm;


////正向有功
//void positive_active_A_CF()
//{
//
//	    em_Pulse.a_positive_active_count +=1;    //正向脉冲数
//			if(em_Pulse.a_positive_active_count >= GateCF)
//			{
//					em_Pulse.a_positive_active_count -= GateCF;
//					EM_DATA.positive_active_a_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//			}
//}

//void positive_active_B_CF()
//{
//
//	    em_Pulse.b_positive_active_count +=1;    //正向脉冲数
//			if(em_Pulse.b_positive_active_count >= GateCF)
//			{
//					em_Pulse.b_positive_active_count -= GateCF;
//					EM_DATA.positive_active_b_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//			}
//}

//void positive_active_C_CF()
//{
//
//	    em_Pulse.c_positive_active_count +=1;    //正向脉冲数
//			if(em_Pulse.c_positive_active_count >= GateCF)
//			{
//					em_Pulse.c_positive_active_count -= GateCF;
//					EM_DATA.positive_active_c_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//			}
//}


//清除计量
void clear_all_CF()
{
   
    
		clear_eeprm_emData();

    is_screen_full = 1;//满屏事件
}


void positive_active_total_CF()
{

    em_Pulse.total_positive_active_count += 1;   //正向脉冲数

    if(em_Pulse.total_positive_active_count >= GateCF) //w=1/脉冲常数
    {
        //表示1个脉冲得到的电能，按照此项目400的常数，1个脉冲得到0.0025KWH电能，那么4个脉冲得0.01KWH
        em_Pulse.total_positive_active_count -= GateCF;

        if(EM_DATA.positive_active_total_power * 10 > full_screen) //满屏清0
        {
            clear_all_CF();
        }

        EM_DATA.positive_active_total_power += UnitCF;

        if (EM_DATA.positive_active_total_power - MainData.pre_saveem_data.positive_active_total_power >= 0.1)
        {
						save_emData();
        }

        // 不同费率判断
        switch (Tariff)
        {
            case 2:
                EM_DATA.positive_active_rate2_power += UnitCF;
                break;

            case 3:
                EM_DATA.positive_active_rate3_power += UnitCF;
                break;

            case 4:
                EM_DATA.positive_active_rate4_power += UnitCF;
                break;

            default:
                EM_DATA.positive_active_rate1_power += UnitCF;
                break;
        }
    }


}


////反向有功
//void opositive_active_A_CF()
//{
//
//	    em_Pulse.a_opositive_active_count +=1;    //正向脉冲数
//			if(em_Pulse.a_opositive_active_count >= GateCF)
//			{
//					em_Pulse.a_opositive_active_count -= GateCF;
//					EM_DATA.opositive_active_a_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//			}
//}

//void opositive_active_B_CF()
//{
//
//	    em_Pulse.b_opositive_active_count +=1;    //正向脉冲数
//			if(em_Pulse.b_opositive_active_count >= GateCF)
//			{
//					em_Pulse.b_opositive_active_count -= GateCF;
//					EM_DATA.opositive_active_b_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//			}
//}

//void opositive_active_C_CF()
//{
//
//	    em_Pulse.c_opositive_active_count +=1;    //正向脉冲数
//			if(em_Pulse.c_opositive_active_count >= GateCF)
//			{
//					em_Pulse.c_opositive_active_count -= GateCF;
//					EM_DATA.opositive_active_c_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//			}
//}

//反向
void opositive_active_total_CF()
{

    em_Pulse.total_opositive_active_count += 1;   //正向脉冲数

    if(em_Pulse.total_opositive_active_count >= GateCF)
    {
        em_Pulse.total_opositive_active_count -= GateCF;

        EM_DATA.opositive_active_total_power += UnitCF;

        if (EM_DATA.positive_active_total_power - MainData.pre_saveem_data.positive_active_total_power >= 0.1)
        {
            save_emData();
        }

        // 不同费率判断
        switch (Tariff)
        {
            case 2:
                EM_DATA.opositive_active_rate2_power += UnitCF;
                break;

            case 3:
                EM_DATA.opositive_active_rate3_power += UnitCF;
                break;

            case 4:
                EM_DATA.opositive_active_rate4_power += UnitCF;
                break;

            default:
                EM_DATA.opositive_active_rate1_power += UnitCF;
                break;
        }
    }


}

////正向无功
//void positive_reactive_A_CF()
//{
//
//	    em_Pulse.a_positive_reactive_count +=1;    //无功脉冲数
//			if(em_Pulse.a_positive_reactive_count >= GateCF)
//			{
//					em_Pulse.a_positive_reactive_count -= GateCF;
//					EM_DATA.positive_reactive_a_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//
//			}
//}

//void positive_reactive_B_CF()
//{
//
//	    em_Pulse.b_positive_reactive_count +=1;    //无功脉冲数
//			if(em_Pulse.b_positive_reactive_count >= GateCF)
//			{
//					em_Pulse.b_positive_reactive_count -= GateCF;
//					EM_DATA.positive_reactive_b_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//			}
//}

//void positive_reactive_C_CF()
//{
//
//	    em_Pulse.c_positive_reactive_count +=1;    //正向脉冲数
//			if(em_Pulse.c_positive_reactive_count >= GateCF)
//			{
//					em_Pulse.c_positive_reactive_count -= GateCF;
//					EM_DATA.positive_reactive_c_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//			}
//}


void positive_reactive_total_CF()
{

    em_Pulse.total_positive_reactive_count += 1;   //正向脉冲数

    if(em_Pulse.total_positive_reactive_count >= GateCF)
    {
        em_Pulse.total_positive_reactive_count -= GateCF;

        EM_DATA.positive_reactive_total_power += UnitCF;

        if (EM_DATA.positive_active_total_power - MainData.pre_saveem_data.positive_active_total_power >= 0.1)
        {
            save_emData();
        }
        //gui_SystemEvent |= flgEtGlb_EnergyCalc;
        // 不同费率判断
        switch (Tariff)
        {
            case 2:
                EM_DATA.positive_reactive_rate2_power += UnitCF;
                break;

            case 3:
                EM_DATA.positive_reactive_rate3_power += UnitCF;
                break;

            case 4:
                EM_DATA.positive_reactive_rate4_power += UnitCF;
                break;

            default:
                EM_DATA.positive_reactive_rate1_power += UnitCF;
                break;
        }


        if(three_phase_angle_flag == 1) //如果在第一象限
        {
            EM_DATA.reactive_energy_QI_total_power += UnitCF;

            switch (Tariff)
            {
                case 2:
                    EM_DATA.reactive_energy_QI_rate2_power += UnitCF;
                    break;

                case 3:
                    EM_DATA.reactive_energy_QI_rate3_power += UnitCF;
                    break;

                case 4:
                    EM_DATA.reactive_energy_QI_rate4_power += UnitCF;
                    break;

                default:
                    EM_DATA.reactive_energy_QI_rate1_power += UnitCF;
                    break;
            }
        }
        else if(three_phase_angle_flag == 2) //如果在第二象限
        {
            EM_DATA.reactive_energy_QII_total_power += UnitCF;

            switch (Tariff)
            {
                case 2:
                    EM_DATA.reactive_energy_QII_rate2_power += UnitCF;
                    break;

                case 3:
                    EM_DATA.reactive_energy_QII_rate3_power += UnitCF;
                    break;

                case 4:
                    EM_DATA.reactive_energy_QII_rate4_power += UnitCF;
                    break;

                default:
                    EM_DATA.reactive_energy_QII_rate1_power += UnitCF;
                    break;
            }
        }
        else if(three_phase_angle_flag == 3) //如果在第二象限
        {
            EM_DATA.reactive_energy_QIII_total_power += UnitCF;

            switch (Tariff)
            {
                case 2:
                    EM_DATA.reactive_energy_QIII_rate2_power += UnitCF;
                    break;

                case 3:
                    EM_DATA.reactive_energy_QIII_rate3_power += UnitCF;
                    break;

                case 4:
                    EM_DATA.reactive_energy_QIII_rate4_power += UnitCF;
                    break;

                default:
                    EM_DATA.reactive_energy_QIII_rate1_power += UnitCF;
                    break;
            }
        }
        else if(three_phase_angle_flag == 4) //如果在第一象限
        {
            EM_DATA.reactive_energy_QIV_total_power += UnitCF;

            switch (Tariff)
            {
                case 2:
                    EM_DATA.reactive_energy_QIV_rate2_power += UnitCF;
                    break;

                case 3:
                    EM_DATA.reactive_energy_QIV_rate3_power += UnitCF;
                    break;

                case 4:
                    EM_DATA.reactive_energy_QIV_rate4_power += UnitCF;
                    break;

                default:
                    EM_DATA.reactive_energy_QIV_rate1_power += UnitCF;
                    break;
            }
        }

    }
}


////反向无功
//void opositive_reactive_A_CF()
//{
//
//	    em_Pulse.a_opositive_reactive_count +=1;    //无功脉冲数
//			if(em_Pulse.a_opositive_reactive_count >= GateCF)
//			{
//					em_Pulse.a_opositive_reactive_count -= GateCF;
//					EM_DATA.opositive_reactive_a_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//			}
//}

//void opositive_reactive_B_CF()
//{
//
//	    em_Pulse.b_opositive_reactive_count +=1;    //无功脉冲数
//			if(em_Pulse.b_opositive_reactive_count >= GateCF)
//			{
//					em_Pulse.b_opositive_reactive_count -= GateCF;
//					EM_DATA.opositive_reactive_b_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//			}
//}

//void opositive_reactive_C_CF()
//{
//
//	    em_Pulse.c_opositive_reactive_count +=1;    //正向脉冲数
//			if(em_Pulse.c_opositive_reactive_count >= GateCF)
//			{
//					em_Pulse.c_opositive_reactive_count -= GateCF;
//					EM_DATA.opositive_reactive_c_total_power += UnitCF;
//					//gui_SystemEvent |= flgEtGlb_EnergyCalc;
//			}
//}


void opositive_reactive_total_CF()
{

    em_Pulse.total_opositive_reactive_count += 1;   //正向脉冲数

    if(em_Pulse.total_opositive_reactive_count >= GateCF)
    {
        em_Pulse.total_opositive_reactive_count -= GateCF;
        EM_DATA.opositive_reactive_total_power += UnitCF;

        //
        if (EM_DATA.positive_active_total_power - MainData.pre_saveem_data.positive_active_total_power >= 0.1)
        {
            save_emData();
        }
        //gui_SystemEvent |= flgEtGlb_EnergyCalc;
        // 不同费率判断
        switch (Tariff)
        {
            case 2:
                EM_DATA.opositive_reactive_rate2_power += UnitCF;
                break;

            case 3:
                EM_DATA.opositive_reactive_rate3_power += UnitCF;
                break;

            case 4:
                EM_DATA.opositive_reactive_rate4_power += UnitCF;
                break;

            default:
                EM_DATA.opositive_reactive_rate1_power += UnitCF;
                break;
        }

        if(three_phase_angle_flag == 1) //如果在第一象限
        {
            EM_DATA.reactive_energy_QI_total_power += UnitCF;

            switch (Tariff)
            {
                case 2:
                    EM_DATA.reactive_energy_QI_rate2_power += UnitCF;
                    break;

                case 3:
                    EM_DATA.reactive_energy_QI_rate3_power += UnitCF;
                    break;

                case 4:
                    EM_DATA.reactive_energy_QI_rate4_power += UnitCF;
                    break;

                default:
                    EM_DATA.reactive_energy_QI_rate1_power += UnitCF;
                    break;
            }
        }
        else if(three_phase_angle_flag == 2) //如果在第二象限
        {
            EM_DATA.reactive_energy_QII_total_power += UnitCF;

            switch (Tariff)
            {
                case 2:
                    EM_DATA.reactive_energy_QII_rate2_power += UnitCF;
                    break;

                case 3:
                    EM_DATA.reactive_energy_QII_rate3_power += UnitCF;
                    break;

                case 4:
                    EM_DATA.reactive_energy_QII_rate4_power += UnitCF;
                    break;

                default:
                    EM_DATA.reactive_energy_QII_rate1_power += UnitCF;
                    break;
            }
        }
        else if(three_phase_angle_flag == 3)
        {
            EM_DATA.reactive_energy_QIII_total_power += UnitCF;

            switch (Tariff)
            {
                case 2:
                    EM_DATA.reactive_energy_QIII_rate2_power += UnitCF;
                    break;

                case 3:
                    EM_DATA.reactive_energy_QIII_rate3_power += UnitCF;
                    break;

                case 4:
                    EM_DATA.reactive_energy_QIII_rate4_power += UnitCF;
                    break;

                default:
                    EM_DATA.reactive_energy_QIII_rate1_power += UnitCF;
                    break;
            }
        }
        else if(three_phase_angle_flag == 4) //如果在第一象限
        {
            EM_DATA.reactive_energy_QIV_total_power += UnitCF;

            switch (Tariff)
            {
                case 2:
                    EM_DATA.reactive_energy_QIV_rate2_power += UnitCF;
                    break;

                case 3:
                    EM_DATA.reactive_energy_QIV_rate3_power += UnitCF;
                    break;

                case 4:
                    EM_DATA.reactive_energy_QIV_rate4_power += UnitCF;
                    break;

                default:
                    EM_DATA.reactive_energy_QIV_rate1_power += UnitCF;
                    break;
            }
        }
    }


}

///*****************正向有功*****************/
//void A_phase_positive_active_power_accumulate(void)  //A相功率累加
//{
//
//      power.power_all_acc.a_positive_active_power_all_acc += (em_register.A_phase_power.active_power_A >> 8);
//      power.power_rem_acc.a_positive_active_power_rem_acc += (em_register.A_phase_power.active_power_A & 0x000000ff);
//      if(power.power_rem_acc.a_positive_active_power_rem_acc > 255)//4930 200
//      {
//        power.power_all_acc.a_positive_active_power_all_acc++;
//        power.power_rem_acc.a_positive_active_power_rem_acc -= 255;
//      }
//
//      if(power.power_all_acc.a_positive_active_power_all_acc >= em_config.Pulse_threshold)
//      {
//        power.power_all_acc.a_positive_active_power_all_acc -= (em_config.Pulse_threshold);
//				positive_active_A_CF();
//
//      }
//
//
//}

//void B_phase_positive_active_power_accumulate(void)  //B相功率累加
//{
//	    power.power_all_acc.b_positive_active_power_all_acc += (em_register.B_phase_power.active_power_B >> 8);
//      power.power_rem_acc.b_positive_active_power_rem_acc += (em_register.B_phase_power.active_power_B & 0x000000ff);
//      if(power.power_rem_acc.b_positive_active_power_rem_acc > 255)//4930 200
//      {
//        power.power_all_acc.b_positive_active_power_all_acc++;
//        power.power_rem_acc.b_positive_active_power_rem_acc -= 255;
//      }
//
//      if(power.power_all_acc.b_positive_active_power_all_acc >= em_config.Pulse_threshold)
//      {
//        power.power_all_acc.b_positive_active_power_all_acc -= (em_config.Pulse_threshold);
//        positive_active_B_CF();

//      }
//}

//void C_phase_positive_active_power_accumulate(void)  //C相功率累加
//{
//	    power.power_all_acc.c_positive_active_power_all_acc += (em_register.C_phase_power.active_power_C >> 8);
//      power.power_rem_acc.c_positive_active_power_rem_acc += (em_register.C_phase_power.active_power_C & 0x000000ff);
//      if(power.power_rem_acc.c_positive_active_power_rem_acc > 255)//4930 200
//      {
//					power.power_all_acc.c_positive_active_power_all_acc++;
//					power.power_rem_acc.c_positive_active_power_rem_acc -= 255;
//			}
//
//      if(power.power_all_acc.c_positive_active_power_all_acc >= em_config.Pulse_threshold)
//      {
//					power.power_all_acc.c_positive_active_power_all_acc -= (em_config.Pulse_threshold);
//					positive_active_C_CF();

//      }
//}


///*****************反向有功*****************/
//void A_phase_opposive_active_power_accumulate(void)  //A相功率累加
//{
//
//      power.power_all_acc.a_opositive_active_power_all_acc += (em_register.A_phase_power.active_power_A >> 8);
//      power.power_rem_acc.a_opositive_active_power_rem_acc += (em_register.A_phase_power.active_power_A & 0x000000ff);
//      if(power.power_rem_acc.a_opositive_active_power_rem_acc > 255)//4930 200
//      {
//        power.power_all_acc.a_opositive_active_power_all_acc++;
//        power.power_rem_acc.a_opositive_active_power_rem_acc -= 255;
//      }
//
//      if(power.power_all_acc.a_opositive_active_power_all_acc >= em_config.Pulse_threshold)
//      {
//        power.power_all_acc.a_opositive_active_power_all_acc -= (em_config.Pulse_threshold);
//				opositive_active_A_CF();
//
//      }
//
//
//}

//void B_phase_opposive_active_power_accumulate(void)  //B相功率累加
//{
//	    power.power_all_acc.b_opositive_active_power_all_acc += (em_register.B_phase_power.active_power_B >> 8);
//      power.power_rem_acc.b_opositive_active_power_rem_acc += (em_register.B_phase_power.active_power_B & 0x000000ff);
//      if(power.power_rem_acc.b_opositive_active_power_rem_acc > 255)//4930 200
//      {
//        power.power_all_acc.b_opositive_active_power_all_acc++;
//        power.power_rem_acc.b_opositive_active_power_rem_acc -= 255;
//      }
//
//      if(power.power_all_acc.b_opositive_active_power_all_acc >= em_config.Pulse_threshold)
//      {
//        power.power_all_acc.b_opositive_active_power_all_acc -= (em_config.Pulse_threshold);
//        opositive_active_B_CF();

//      }
//}

//void C_phase_opposive_active_power_accumulate(void)  //C相功率累加
//{
//	    power.power_all_acc.c_opositive_active_power_all_acc += (em_register.C_phase_power.active_power_C >> 8);
//      power.power_rem_acc.c_opositive_active_power_rem_acc += (em_register.C_phase_power.active_power_C & 0x000000ff);
//      if(power.power_rem_acc.c_opositive_active_power_rem_acc > 255)//4930 200
//      {
//					power.power_all_acc.c_opositive_active_power_all_acc++;
//					power.power_rem_acc.c_opositive_active_power_rem_acc -= 255;
//			}
//
//      if(power.power_all_acc.c_opositive_active_power_all_acc >= em_config.Pulse_threshold)
//      {
//					power.power_all_acc.c_opositive_active_power_all_acc -= (em_config.Pulse_threshold);
//					opositive_active_C_CF();

//      }
//}




////正向无功
//void A_phase_positive_reactive_power_accumulate(void)  //A相无功功率累加
//{
//
//      power.power_all_acc.a_positive_reactive_power_all_acc += (em_register.A_phase_power.reactive_power_A >> 8);
//      power.power_rem_acc.a_positive_reactive_power_rem_acc += (em_register.A_phase_power.reactive_power_A & 0x000000ff);
//      if(power.power_rem_acc.a_positive_reactive_power_rem_acc > 255)//4930 200
//      {
//        power.power_all_acc.a_positive_reactive_power_all_acc++;
//        power.power_rem_acc.a_positive_reactive_power_rem_acc -= 255;
//      }
//
//      if(power.power_all_acc.a_positive_reactive_power_all_acc >= em_config.Pulse_threshold)
//      {
//        power.power_all_acc.a_positive_reactive_power_all_acc -= (em_config.Pulse_threshold);
//				positive_reactive_A_CF();
//
//      }

//}


//void B_phase_positive_reactive_power_accumulate(void)  //B相无功功率累加
//{
//	    power.power_all_acc.b_positive_reactive_power_all_acc += (em_register.B_phase_power.reactive_power_B >> 8);
//      power.power_rem_acc.b_positive_reactive_power_rem_acc += (em_register.B_phase_power.reactive_power_B & 0x000000ff);
//      if(power.power_rem_acc.b_positive_reactive_power_rem_acc > 255)//4930 200
//      {
//        power.power_all_acc.b_positive_reactive_power_all_acc++;
//        power.power_rem_acc.b_positive_reactive_power_rem_acc -= 255;
//      }
//
//      if(power.power_all_acc.b_positive_reactive_power_all_acc >= em_config.Pulse_threshold)
//      {
//        power.power_all_acc.b_positive_reactive_power_all_acc -= (em_config.Pulse_threshold);
//        positive_reactive_B_CF();

//      }
//}

//void C_phase_positive_reactive_power_accumulate(void)  //C相无功功率累加
//{
//	    power.power_all_acc.c_positive_reactive_power_all_acc += (em_register.C_phase_power.reactive_power_C >> 8);
//      power.power_rem_acc.c_positive_reactive_power_rem_acc += (em_register.C_phase_power.reactive_power_C & 0x000000ff);
//      if(power.power_rem_acc.c_positive_reactive_power_rem_acc > 255)//4930 200
//      {
//					power.power_all_acc.c_positive_reactive_power_all_acc++;
//					power.power_rem_acc.c_positive_reactive_power_rem_acc -= 255;
//			}
//
//      if(power.power_all_acc.c_positive_reactive_power_all_acc >= em_config.Pulse_threshold)
//      {
//					power.power_all_acc.c_positive_reactive_power_all_acc -= (em_config.Pulse_threshold);
//					positive_reactive_C_CF();

//      }
//}

////反向无功
//void A_phase_opositive_reactive_power_accumulate(void)  //A相无功功率累加
//{
//
//      power.power_all_acc.a_opositive_reactive_power_all_acc += (em_register.A_phase_power.reactive_power_A >> 8);
//      power.power_rem_acc.a_opositive_reactive_power_rem_acc += (em_register.A_phase_power.reactive_power_A & 0x000000ff);
//      if(power.power_rem_acc.a_opositive_reactive_power_rem_acc > 255)//4930 200
//      {
//        power.power_all_acc.a_opositive_reactive_power_all_acc++;
//        power.power_rem_acc.a_opositive_reactive_power_rem_acc -= 255;
//      }
//
//      if(power.power_all_acc.a_opositive_reactive_power_all_acc >= em_config.Pulse_threshold)
//      {
//        power.power_all_acc.a_opositive_reactive_power_all_acc -= (em_config.Pulse_threshold);
//				opositive_reactive_A_CF();
//
//      }

//}


//void B_phase_opositive_reactive_power_accumulate(void)  //B相无功功率累加
//{
//	    power.power_all_acc.b_opositive_reactive_power_all_acc += (em_register.B_phase_power.reactive_power_B >> 8);
//      power.power_rem_acc.b_opositive_reactive_power_rem_acc += (em_register.B_phase_power.reactive_power_B & 0x000000ff);
//      if(power.power_rem_acc.b_opositive_reactive_power_rem_acc > 255)//4930 200
//      {
//        power.power_all_acc.b_opositive_reactive_power_all_acc++;
//        power.power_rem_acc.b_opositive_reactive_power_rem_acc -= 255;
//      }
//
//      if(power.power_all_acc.b_opositive_reactive_power_all_acc >= em_config.Pulse_threshold)
//      {
//        power.power_all_acc.b_opositive_reactive_power_all_acc -= (em_config.Pulse_threshold);
//        opositive_reactive_B_CF();

//      }
//}

//void C_phase_opositive_reactive_power_accumulate(void)  //C相无功功率累加
//{
//	    power.power_all_acc.c_opositive_reactive_power_all_acc += (em_register.C_phase_power.reactive_power_C >> 8);
//      power.power_rem_acc.c_opositive_reactive_power_rem_acc += (em_register.C_phase_power.reactive_power_C & 0x000000ff);
//      if(power.power_rem_acc.c_opositive_reactive_power_rem_acc > 255)//4930 200
//      {
//					power.power_all_acc.c_opositive_reactive_power_all_acc++;
//					power.power_rem_acc.c_opositive_reactive_power_rem_acc -= 255;
//			}
//
//      if(power.power_all_acc.c_opositive_reactive_power_all_acc >= em_config.Pulse_threshold)
//      {
//					power.power_all_acc.c_opositive_reactive_power_all_acc -= (em_config.Pulse_threshold);
//					opositive_reactive_C_CF();

//      }
//}

static uint8_t act, react; //有功无功判断是否为刚开机状态

void three_pha_puse_process(void)
{

//    if(act == 0  && react == 0){
//			GPIOB->DAT |= BIT0;    //有功 高电平灭
//			GPIOB->DAT |= BIT6;    //无功 低电平亮
//		}
    if(gs_ipmtim.uc_160msCnt > 0)
    {
        gs_ipmtim.uc_160msCnt --;

        if(gs_ipmtim.uc_160msCnt  == 0)
        {
            gs_ipmtim.uc_160msCnt  = 0;
        }
    }

    if(gs_ipmtim.uc_160msCntRE > 0)
    {
        gs_ipmtim.uc_160msCntRE--;

        if(gs_ipmtim.uc_160msCntRE == 0)
        {
            gs_ipmtim.uc_160msCntRE = 0;
        }
    }

    if(gs_ipmtim.uc_80msCnt > 0)
    {
        gs_ipmtim.uc_80msCnt--;

        if(gs_ipmtim.uc_80msCnt == 0)
        {
            //GPIOB->DAT |= BIT0;    //有功 高电平灭
            *IOB_DAT_BIT0 = 1;
            //log_print2(0X05,"80msCnt:off");
        }
    }
    else
    {
        *IOB_DAT_BIT0 = 1;   //有功 高电平灭
    }

    if(gs_ipmtim.uc_80msCntRE > 0)
    {
        gs_ipmtim.uc_80msCntRE--;

        if(gs_ipmtim.uc_80msCntRE == 0)
        {
            //GPIOB->DAT |= BIT6;    //无功 高电平灭
            *IOB_DAT_BIT6 = 1;
        }
    }
    else
    {
        *IOB_DAT_BIT6 = 1;    //无功 低电平亮

    }

    //gs_JbPm.RacEGYTH = ((int32_t)em_config.Pulse_threshold>>8);
    //em_config.Pulse_threshold = 149615218;  //386530  373001


    //正向有功
    if((EM_VALUE.A_Phase_parameter.a_active_powerfactor > 0.05) || (EM_VALUE.B_Phase_parameter.b_active_powerfactor > 0.05) || (EM_VALUE.C_Phase_parameter.c_active_powerfactor > 0.05))
    {
        /*各相有功能量*/
//							for(int i=0;i<3;i++)  //三相
//							{
//									 switch(i) {
//												case 0:
//															A_phase_positive_active_power_accumulate();  //A相功率累加
//														break;
//												case 1:
//															B_phase_positive_active_power_accumulate();  //B相功率累加
//														break;
//												case 2:
//														 C_phase_positive_active_power_accumulate();  //C相功率累加
//														break;
//
//												default:
//														break;
//										}
//							}


        /* 总有功能量*/
        power.power_all_acc.abc_positive_active_power_all_acc  += (em_register.A_phase_power.active_power_A >> 8) + (em_register.B_phase_power.active_power_B >> 8)
            + (em_register.C_phase_power.active_power_C >> 8);
        power.power_rem_acc.abc_positive_active_power_rem_acc += (em_register.A_phase_power.active_power_A & 0x000000ff) + (em_register.B_phase_power.active_power_B & 0x000000ff)
            + (em_register.C_phase_power.active_power_C & 0x000000ff);

        //200us
        ///***********************************************
        if(power.power_rem_acc.abc_positive_active_power_rem_acc  > 765)
        {
            power.power_all_acc.abc_positive_active_power_all_acc += 3;
            power.power_rem_acc.abc_positive_active_power_rem_acc -= 765;
        }
        else if(power.power_rem_acc.abc_positive_active_power_rem_acc  > 510)
        {
            power.power_all_acc.abc_positive_active_power_all_acc += 2;
            power.power_rem_acc.abc_positive_active_power_rem_acc -= 510;
        }
        else if(power.power_rem_acc.abc_positive_active_power_rem_acc  > 255)//14810  200
        {
            power.power_all_acc.abc_positive_active_power_all_acc++;
            power.power_rem_acc.abc_positive_active_power_rem_acc -= 255;
        }

        if(power.power_all_acc.abc_positive_active_power_all_acc >= em_config.Pulse_threshold)
        {
            if(act == 0)
            {
                gs_ipmtim.uc_160msCnt = 400;//8;80MS
                gs_ipmtim.uc_80msCnt = 200; //4;40MS
                act = 1;
            }
            else
            {
                //log_print2(0X05,"p10:%d,%d",gs_ipmtim.uc_160msCnt,gs_ipmtim.uc_80msCnt);
                if(gs_ipmtim.uc_160msCnt < 400 && gs_ipmtim.uc_160msCnt > 0)//160毫秒未到 160毫秒监控大电流情况
                {
                    gs_ipmtim.uc_80msCnt = 200 - (gs_ipmtim.uc_160msCnt / 2);
                }
                else if(gs_ipmtim.uc_160msCnt == 0 ) //大于等于160毫秒
                {
                    gs_ipmtim.uc_80msCnt = 200; //4;
                }

                gs_ipmtim.uc_160msCnt = 400;//8;
            }

            //GPIOB->DAT &= ~BIT0;    //有功 低电平亮
            *IOB_DAT_BIT0 = 0;

            power.power_all_acc.abc_positive_active_power_all_acc -= (em_config.Pulse_threshold);
            positive_active_total_CF();

            //log_print2(0X05,"pluse1:%d",power.power_all_acc.abc_positive_active_power_all_acc);
        }

    }
    //反向有功
    else if((EM_VALUE.A_Phase_parameter.a_active_powerfactor < -0.05) || (EM_VALUE.B_Phase_parameter.b_active_powerfactor < -0.05) || (EM_VALUE.C_Phase_parameter.c_active_powerfactor < -0.05))
    {
        /*各相有功能量*/
//							for(int i=0;i<3;i++)  //三相
//							{
//									 switch(i) {
//												case 0:
//															A_phase_opposive_active_power_accumulate();  //A相功率累加
//														break;
//												case 1:
//															B_phase_opposive_active_power_accumulate();  //B相功率累加
//														break;
//												case 2:
//														 C_phase_opposive_active_power_accumulate();  //C相功率累加
//														break;
//
//												default:
//														break;
//										}
//							}


        /* 总有功能量*/
        power.power_all_acc.abc_opositive_active_power_all_acc  += (em_register.A_phase_power.active_power_A >> 8) + (em_register.B_phase_power.active_power_B >> 8)
            + (em_register.C_phase_power.active_power_C >> 8);
        power.power_rem_acc.abc_opositive_active_power_rem_acc += (em_register.A_phase_power.active_power_A & 0x000000ff) + (em_register.B_phase_power.active_power_B & 0x000000ff)
            + (em_register.C_phase_power.active_power_C & 0x000000ff);

        //200us
        ///***********************************************
        if(power.power_rem_acc.abc_opositive_active_power_rem_acc  > 765)
        {
            power.power_all_acc.abc_opositive_active_power_all_acc += 3;
            power.power_rem_acc.abc_opositive_active_power_rem_acc -= 765;
        }
        else if(power.power_rem_acc.abc_opositive_active_power_rem_acc  > 510)
        {
            power.power_all_acc.abc_opositive_active_power_all_acc += 2;
            power.power_rem_acc.abc_opositive_active_power_rem_acc -= 510;
        }
        else if(power.power_rem_acc.abc_opositive_active_power_rem_acc  > 255)//14810  200
        {
            power.power_all_acc.abc_opositive_active_power_all_acc++;
            power.power_rem_acc.abc_opositive_active_power_rem_acc -= 255;
        }

        if(power.power_all_acc.abc_opositive_active_power_all_acc >= em_config.Pulse_threshold)
        {
            if(act == 0)
            {
                gs_ipmtim.uc_160msCnt = 400;//16;
                gs_ipmtim.uc_80msCnt = 200; //4; 80MS
                act = 1;
            }
            else
            {
                if(gs_ipmtim.uc_160msCnt < 400 && gs_ipmtim.uc_160msCnt > 0)//160毫秒未到 160毫秒监控大电流情况
                {
                    gs_ipmtim.uc_80msCnt = 200 - (gs_ipmtim.uc_160msCnt / 2);
                }
                else if(gs_ipmtim.uc_160msCnt == 0 ) //大于等于160毫秒
                {
                    gs_ipmtim.uc_80msCnt = 200; //8;
                }

                gs_ipmtim.uc_160msCnt = 400;//16;

            }

            //GPIOB->DAT &= ~BIT0;    //有功 低电平亮
            *IOB_DAT_BIT0 = 0;
            power.power_all_acc.abc_opositive_active_power_all_acc -= (em_config.Pulse_threshold);
            opositive_active_total_CF();

            //log_print2(0X05,"pluse2:%d",power.power_all_acc.abc_opositive_active_power_all_acc);
        }

    }



    //正向无功
    if((EM_VALUE.A_Phase_parameter.a_reactive_powerfactor > 0.05) || (EM_VALUE.B_Phase_parameter.b_reactive_powerfactor > 0.05) || (EM_VALUE.C_Phase_parameter.c_reactive_powerfactor > 0.05))
    {

        /*各相无功能量*/
//							for(int i=0;i<3;i++)  //三相
//							{
//									 switch(i) {
//												case 0:
//															A_phase_positive_reactive_power_accumulate();  //A相功率累加
//														break;
//												case 1:
//															B_phase_positive_reactive_power_accumulate();  //B相功率累加
//														break;
//												case 2:
//														 C_phase_positive_reactive_power_accumulate();  //C相功率累加
//														break;
//
//												default:
//														break;
//										}
//								}



        /* 总无功能量*/
        power.power_all_acc.abc_positive_reactive_power_all_acc  += (em_register.A_phase_power.reactive_power_A >> 8) + (em_register.B_phase_power.reactive_power_B >> 8)
            + (em_register.C_phase_power.reactive_power_C >> 8);
        power.power_rem_acc.abc_positive_reactive_power_rem_acc += (em_register.A_phase_power.reactive_power_A & 0x000000ff) + (em_register.B_phase_power.reactive_power_B & 0x000000ff)
            + (em_register.C_phase_power.reactive_power_C & 0x000000ff);


        //200us
        ///***********************************************
        if(power.power_rem_acc.abc_positive_reactive_power_rem_acc  > 765)
        {
            power.power_all_acc.abc_positive_reactive_power_all_acc += 3;
            power.power_rem_acc.abc_positive_reactive_power_rem_acc -= 765;
        }
        else if(power.power_rem_acc.abc_positive_reactive_power_rem_acc  > 510)
        {
            power.power_all_acc.abc_positive_reactive_power_all_acc += 2;
            power.power_rem_acc.abc_positive_reactive_power_rem_acc -= 510;
        }
        else if(power.power_rem_acc.abc_positive_reactive_power_rem_acc  > 255)//14810  200
        {
            power.power_all_acc.abc_positive_reactive_power_all_acc++;
            power.power_rem_acc.abc_positive_reactive_power_rem_acc -= 255;
        }

        //***********************************************ZZP0212*/
        if(power.power_all_acc.abc_positive_reactive_power_all_acc >= em_config.Pulse_threshold)
        {
            if(react == 0)
            {
                gs_ipmtim.uc_160msCntRE = 400; //16;
                gs_ipmtim.uc_80msCntRE = 200; //4;80MS
                react = 1;
            }
            else
            {
                if(gs_ipmtim.uc_160msCntRE < 400 && gs_ipmtim.uc_160msCntRE > 0)    //160毫秒未到 160毫秒监控大电流情况
                {
                    gs_ipmtim.uc_80msCntRE = 200 - (gs_ipmtim.uc_160msCntRE / 2);
                }
                else if(gs_ipmtim.uc_160msCntRE == 0 )                                  //大于等于160毫秒
                {
                    gs_ipmtim.uc_80msCntRE = 200; //8;
                }

                gs_ipmtim.uc_160msCntRE = 400; //16;
//
//
            }

            //GPIOB->DAT &= ~BIT6;    //无功 低电平亮
            *IOB_DAT_BIT6 = 0;

            power.power_all_acc.abc_positive_reactive_power_all_acc -= (em_config.Pulse_threshold);
            positive_reactive_total_CF();


            //log_print2(0X05,"pluse3:%d",power.power_all_acc.abc_positive_reactive_power_all_acc);
        }
    }

    //反向无功
    else if((EM_VALUE.A_Phase_parameter.a_reactive_powerfactor < -0.05) || (EM_VALUE.B_Phase_parameter.b_reactive_powerfactor < -0.05) || (EM_VALUE.C_Phase_parameter.c_reactive_powerfactor < -0.05))
    {

        /*各相无功能量*/
//							for(int i=0;i<3;i++)  //三相
//							{
//									 switch(i) {
//												case 0:
//															A_phase_opositive_reactive_power_accumulate();  //A相功率累加
//														break;
//												case 1:
//															B_phase_opositive_reactive_power_accumulate();  //B相功率累加
//														break;
//												case 2:
//														 C_phase_opositive_reactive_power_accumulate();  //C相功率累加
//														break;
//
//												default:
//														break;
//										}
//								}



        /* 总无功能量*/
        power.power_all_acc.abc_opositive_reactive_power_all_acc  += (em_register.A_phase_power.reactive_power_A >> 8) + (em_register.B_phase_power.reactive_power_B >> 8)
            + (em_register.C_phase_power.reactive_power_C >> 8);
        power.power_rem_acc.abc_opositive_reactive_power_rem_acc += (em_register.A_phase_power.reactive_power_A & 0x000000ff) + (em_register.B_phase_power.reactive_power_B & 0x000000ff)
            + (em_register.C_phase_power.reactive_power_C & 0x000000ff);
        //log_print2(0X05,"abc_power_all_acc: %d",power.power_all_acc.abc_power_all_acc);
        //log_print2(0X05,"power.power_rem_acc.abc_power_rem_acc: %d",power.power_rem_acc.abc_power_rem_acc);


        //200us
        ///***********************************************
        if(power.power_rem_acc.abc_opositive_reactive_power_rem_acc  > 765)
        {
            power.power_all_acc.abc_opositive_reactive_power_all_acc += 3;
            power.power_rem_acc.abc_opositive_reactive_power_rem_acc -= 765;
        }
        else if(power.power_rem_acc.abc_opositive_reactive_power_rem_acc  > 510)
        {
            power.power_all_acc.abc_opositive_reactive_power_all_acc += 2;
            power.power_rem_acc.abc_opositive_reactive_power_rem_acc -= 510;
        }
        else if(power.power_rem_acc.abc_opositive_reactive_power_rem_acc  > 255)//14810  200
        {
            power.power_all_acc.abc_opositive_reactive_power_all_acc++;
            power.power_rem_acc.abc_opositive_reactive_power_rem_acc -= 255;
        }

        //***********************************************ZZP0212*/

        if(power.power_all_acc.abc_opositive_reactive_power_all_acc >= em_config.Pulse_threshold)
        {
            if(react == 0)
            {
                gs_ipmtim.uc_160msCntRE = 400; //16;
                gs_ipmtim.uc_80msCntRE = 200; //4; 80MS
                react = 1;
            }
            else
            {
                if(gs_ipmtim.uc_160msCntRE < 400 && gs_ipmtim.uc_160msCntRE > 0)    //160毫秒未到 160毫秒监控大电流情况
                {
                    gs_ipmtim.uc_80msCntRE = 200 - (gs_ipmtim.uc_160msCntRE / 2);
                }
                else if(gs_ipmtim.uc_160msCntRE == 0 )                                  //大于等于160毫秒
                {
                    gs_ipmtim.uc_80msCntRE = 200; //8;
                }

                gs_ipmtim.uc_160msCntRE = 400; //16;

            }

            //GPIOB->DAT &= ~BIT6;    //无功 低电平亮
            *IOB_DAT_BIT6 = 0;
            power.power_all_acc.abc_opositive_reactive_power_all_acc -= (em_config.Pulse_threshold);
            opositive_reactive_total_CF();

            //log_print2(0X05,"pluse4:%d",power.power_all_acc.abc_opositive_reactive_power_all_acc);
        }
    }


}
