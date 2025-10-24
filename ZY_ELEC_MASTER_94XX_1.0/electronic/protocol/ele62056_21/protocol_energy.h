#ifndef __PROTOCOL_ENERGY_H
#define __PROTOCOL_ENERGY_H
#include "v_stdio.h"
#include "datalayer.h"
#include "ele62056_21.h"


#define double_energy_register_map \
    READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,255, for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,255, for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,255, for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,255, for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,255, for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,255, reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,255, reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,255, reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,255, reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,255, reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,255, for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,255, for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,255, for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,255, for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,255, for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,255, reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,255, reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,255, reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,255, reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,255, reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,255, reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,255, reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,255, reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,255, reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,255, reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,255, reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,255, reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,255, reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,255, reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,255, reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,255, reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,255, reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,255, reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,255, reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,255, reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,255, reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,255, reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,255, reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,255, reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,255, reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,255, active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,255, active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,255, active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,255, active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,255, active_energy_two_direct_combine_total_rate4)



#define double_history_energy_101_map \
    READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,101, his_pre1_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,101, his_pre1_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,101, his_pre1_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,101, his_pre1_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,101, his_pre1_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,101, his_pre1_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,101, his_pre1_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,101, his_pre1_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,101, his_pre1_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,101, his_pre1_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,101, his_pre1_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,101, his_pre1_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,101, his_pre1_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,101, his_pre1_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,101, his_pre1_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,101, his_pre1_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,101, his_pre1_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,101, his_pre1_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,101, his_pre1_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,101, his_pre1_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,101, his_pre1_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,101, his_pre1_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,101, his_pre1_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,101, his_pre1_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,101, his_pre1_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,101, his_pre1_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,101, his_pre1_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,101, his_pre1_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,101, his_pre1_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,101, his_pre1_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,101, his_pre1_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,101, his_pre1_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,101, his_pre1_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,101, his_pre1_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,101, his_pre1_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,101, his_pre1_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,101, his_pre1_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,101, his_pre1_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,101, his_pre1_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,101, his_pre1_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,101, his_pre1_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,101, his_pre1_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,101, his_pre1_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,101, his_pre1_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,101, his_pre1_active_energy_two_direct_combine_total_rate4)



#define double_history_energy_102_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,102, his_pre2_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,102, his_pre2_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,102, his_pre2_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,102, his_pre2_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,102, his_pre2_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,102, his_pre2_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,102, his_pre2_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,102, his_pre2_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,102, his_pre2_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,102, his_pre2_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,102, his_pre2_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,102, his_pre2_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,102, his_pre2_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,102, his_pre2_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,102, his_pre2_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,102, his_pre2_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,102, his_pre2_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,102, his_pre2_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,102, his_pre2_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,102, his_pre2_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,102, his_pre2_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,102, his_pre2_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,102, his_pre2_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,102, his_pre2_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,102, his_pre2_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,102, his_pre2_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,102, his_pre2_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,102, his_pre2_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,102, his_pre2_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,102, his_pre2_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,102, his_pre2_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,102, his_pre2_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,102, his_pre2_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,102, his_pre2_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,102, his_pre2_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,102, his_pre2_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,102, his_pre2_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,102, his_pre2_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,102, his_pre2_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,102, his_pre2_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,102, his_pre2_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,102, his_pre2_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,102, his_pre2_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,102, his_pre2_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,102, his_pre2_active_energy_two_direct_combine_total_rate4)
		
		



#define double_history_energy_103_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,103, his_pre3_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,103, his_pre3_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,103, his_pre3_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,103, his_pre3_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,103, his_pre3_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,103, his_pre3_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,103, his_pre3_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,103, his_pre3_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,103, his_pre3_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,103, his_pre3_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,103, his_pre3_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,103, his_pre3_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,103, his_pre3_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,103, his_pre3_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,103, his_pre3_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,103, his_pre3_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,103, his_pre3_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,103, his_pre3_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,103, his_pre3_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,103, his_pre3_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,103, his_pre3_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,103, his_pre3_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,103, his_pre3_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,103, his_pre3_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,103, his_pre3_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,103, his_pre3_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,103, his_pre3_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,103, his_pre3_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,103, his_pre3_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,103, his_pre3_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,103, his_pre3_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,103, his_pre3_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,103, his_pre3_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,103, his_pre3_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,103, his_pre3_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,103, his_pre3_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,103, his_pre3_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,103, his_pre3_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,103, his_pre3_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,103, his_pre3_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,103, his_pre3_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,103, his_pre3_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,103, his_pre3_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,103, his_pre3_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,103, his_pre3_active_energy_two_direct_combine_total_rate4)



#define double_history_energy_104_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,104, his_pre4_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,104, his_pre4_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,104, his_pre4_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,104, his_pre4_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,104, his_pre4_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,104, his_pre4_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,104, his_pre4_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,104, his_pre4_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,104, his_pre4_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,104, his_pre4_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,104, his_pre4_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,104, his_pre4_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,104, his_pre4_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,104, his_pre4_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,104, his_pre4_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,104, his_pre4_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,104, his_pre4_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,104, his_pre4_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,104, his_pre4_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,104, his_pre4_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,104, his_pre4_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,104, his_pre4_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,104, his_pre4_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,104, his_pre4_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,104, his_pre4_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,104, his_pre4_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,104, his_pre4_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,104, his_pre4_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,104, his_pre4_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,104, his_pre4_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,104, his_pre4_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,104, his_pre4_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,104, his_pre4_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,104, his_pre4_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,104, his_pre4_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,104, his_pre4_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,104, his_pre4_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,104, his_pre4_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,104, his_pre4_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,104, his_pre4_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,104, his_pre4_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,104, his_pre4_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,104, his_pre4_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,104, his_pre4_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,104, his_pre4_active_energy_two_direct_combine_total_rate4)



#define double_history_energy_105_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,105, his_pre5_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,105, his_pre5_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,105, his_pre5_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,105, his_pre5_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,105, his_pre5_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,105, his_pre5_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,105, his_pre5_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,105, his_pre5_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,105, his_pre5_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,105, his_pre5_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,105, his_pre5_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,105, his_pre5_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,105, his_pre5_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,105, his_pre5_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,105, his_pre5_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,105, his_pre5_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,105, his_pre5_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,105, his_pre5_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,105, his_pre5_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,105, his_pre5_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,105, his_pre5_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,105, his_pre5_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,105, his_pre5_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,105, his_pre5_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,105, his_pre5_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,105, his_pre5_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,105, his_pre5_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,105, his_pre5_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,105, his_pre5_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,105, his_pre5_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,105, his_pre5_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,105, his_pre5_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,105, his_pre5_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,105, his_pre5_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,105, his_pre5_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,105, his_pre5_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,105, his_pre4_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,105, his_pre4_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,105, his_pre4_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,105, his_pre4_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,105, his_pre5_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,105, his_pre5_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,105, his_pre5_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,105, his_pre5_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,105, his_pre5_active_energy_two_direct_combine_total_rate4)



#define double_history_energy_106_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,106, his_pre6_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,106, his_pre6_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,106, his_pre6_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,106, his_pre6_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,106, his_pre6_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,106, his_pre6_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,106, his_pre6_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,106, his_pre6_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,106, his_pre6_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,106, his_pre6_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,106, his_pre6_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,106, his_pre6_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,106, his_pre6_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,106, his_pre6_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,106, his_pre6_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,106, his_pre6_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,106, his_pre6_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,106, his_pre6_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,106, his_pre6_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,106, his_pre6_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,106, his_pre6_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,106, his_pre6_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,106, his_pre6_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,106, his_pre6_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,106, his_pre6_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,106, his_pre6_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,106, his_pre6_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,106, his_pre6_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,106, his_pre6_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,106, his_pre6_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,106, his_pre6_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,106, his_pre6_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,106, his_pre6_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,106, his_pre6_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,106, his_pre6_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,106, his_pre6_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,106, his_pre6_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,106, his_pre6_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,106, his_pre6_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,106, his_pre6_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,106, his_pre6_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,106, his_pre6_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,106, his_pre6_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,106, his_pre6_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,106, his_pre6_active_energy_two_direct_combine_total_rate4)



#define double_history_energy_107_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,107, his_pre7_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,107, his_pre7_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,107, his_pre7_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,107, his_pre7_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,107, his_pre7_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,107, his_pre7_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,107, his_pre7_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,107, his_pre7_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,107, his_pre7_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,107, his_pre7_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,107, his_pre7_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,107, his_pre7_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,107, his_pre7_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,107, his_pre7_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,107, his_pre7_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,107, his_pre7_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,107, his_pre7_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,107, his_pre7_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,107, his_pre7_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,107, his_pre7_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,107, his_pre7_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,107, his_pre7_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,107, his_pre7_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,107, his_pre7_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,107, his_pre7_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,107, his_pre7_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,107, his_pre7_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,107, his_pre7_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,107, his_pre7_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,107, his_pre7_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,107, his_pre7_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,107, his_pre7_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,107, his_pre7_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,107, his_pre7_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,107, his_pre7_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,107, his_pre7_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,107, his_pre7_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,107, his_pre7_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,107, his_pre7_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,107, his_pre7_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,107, his_pre7_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,107, his_pre7_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,107, his_pre7_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,107, his_pre7_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,107, his_pre7_active_energy_two_direct_combine_total_rate4)



#define double_history_energy_108_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,108, his_pre8_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,108, his_pre8_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,108, his_pre8_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,108, his_pre8_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,108, his_pre8_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,108, his_pre8_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,108, his_pre8_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,108, his_pre8_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,108, his_pre8_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,108, his_pre8_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,108, his_pre8_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,108, his_pre8_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,108, his_pre8_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,108, his_pre8_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,108, his_pre8_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,108, his_pre8_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,108, his_pre8_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,108, his_pre8_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,108, his_pre8_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,108, his_pre8_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,108, his_pre8_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,108, his_pre8_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,108, his_pre8_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,108, his_pre8_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,108, his_pre8_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,108, his_pre8_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,108, his_pre8_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,108, his_pre8_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,108, his_pre8_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,108, his_pre8_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,108, his_pre8_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,108, his_pre8_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,108, his_pre8_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,108, his_pre8_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,108, his_pre8_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,108, his_pre8_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,108, his_pre8_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,108, his_pre8_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,108, his_pre8_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,108, his_pre8_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,108, his_pre8_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,108, his_pre8_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,108, his_pre8_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,108, his_pre8_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,108, his_pre8_active_energy_two_direct_combine_total_rate4)




#define double_history_energy_109_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,109, his_pre9_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,109, his_pre9_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,109, his_pre9_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,109, his_pre9_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,109, his_pre9_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,109, his_pre9_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,109, his_pre9_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,109, his_pre9_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,109, his_pre9_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,109, his_pre9_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,109, his_pre9_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,109, his_pre9_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,109, his_pre9_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,109, his_pre9_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,109, his_pre9_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,109, his_pre9_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,109, his_pre9_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,109, his_pre9_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,109, his_pre9_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,109, his_pre9_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,109, his_pre9_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,109, his_pre9_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,109, his_pre9_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,109, his_pre9_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,109, his_pre9_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,109, his_pre9_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,109, his_pre9_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,109, his_pre9_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,109, his_pre9_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,109, his_pre9_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,109, his_pre9_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,109, his_pre9_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,109, his_pre9_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,109, his_pre9_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,109, his_pre9_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,109, his_pre9_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,109, his_pre9_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,109, his_pre9_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,109, his_pre9_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,109, his_pre9_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,109, his_pre9_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,109, his_pre9_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,109, his_pre9_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,109, his_pre9_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,109, his_pre9_active_energy_two_direct_combine_total_rate4)



#define double_history_energy_110_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,110, his_pre10_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,110, his_pre10_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,110, his_pre10_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,110, his_pre10_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,110, his_pre10_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,110, his_pre10_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,110, his_pre10_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,110, his_pre10_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,110, his_pre10_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,110, his_pre10_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,110, his_pre10_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,110, his_pre10_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,110, his_pre10_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,110, his_pre10_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,110, his_pre10_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,110, his_pre10_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,110, his_pre10_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,110, his_pre10_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,110, his_pre10_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,110, his_pre10_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,110, his_pre10_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,110, his_pre10_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,110, his_pre10_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,110, his_pre10_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,110, his_pre10_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,110, his_pre10_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,110, his_pre10_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,110, his_pre10_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,110, his_pre10_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,110, his_pre10_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,110, his_pre10_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,110, his_pre10_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,110, his_pre10_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,110, his_pre10_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,110, his_pre10_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,110, his_pre10_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,110, his_pre10_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,110, his_pre10_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,110, his_pre10_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,110, his_pre10_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,110, his_pre10_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,110, his_pre10_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,110, his_pre10_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,110, his_pre10_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,110, his_pre10_active_energy_two_direct_combine_total_rate4)



#define double_history_energy_111_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,111, his_pre11_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,111, his_pre11_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,111, his_pre11_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,111, his_pre11_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,111, his_pre11_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,111, his_pre11_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,111, his_pre11_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,111, his_pre11_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,111, his_pre11_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,111, his_pre11_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,111, his_pre11_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,111, his_pre11_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,111, his_pre11_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,111, his_pre11_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,111, his_pre11_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,111, his_pre11_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,111, his_pre11_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,111, his_pre11_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,111, his_pre11_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,111, his_pre11_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,111, his_pre11_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,111, his_pre11_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,111, his_pre11_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,111, his_pre11_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,111, his_pre11_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,111, his_pre11_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,111, his_pre11_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,111, his_pre11_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,111, his_pre11_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,111, his_pre11_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,111, his_pre11_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,111, his_pre11_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,111, his_pre11_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,111, his_pre11_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,111, his_pre11_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,111, his_pre11_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,111, his_pre11_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,111, his_pre11_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,111, his_pre11_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,111, his_pre11_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,111, his_pre11_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,111, his_pre11_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,111, his_pre11_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,111, his_pre11_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,111, his_pre11_active_energy_two_direct_combine_total_rate4)


#define double_history_energy_112_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,0,112, his_pre12_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,1,112, his_pre12_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,2,112, his_pre12_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,3,112, his_pre12_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,8,4,112, his_pre12_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,0,112, his_pre12_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,1,112, his_pre12_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,2,112, his_pre12_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,3,112, his_pre12_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,8,4,112, his_pre12_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,0,112, his_pre12_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,1,112, his_pre12_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,2,112, his_pre12_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,3,112, his_pre12_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,8,4,112, his_pre12_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,0,112, his_pre12_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,1,112, his_pre12_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,2,112, his_pre12_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,3,112, his_pre12_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,8,4,112, his_pre12_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,0,112, his_pre12_reactive_energy_QI), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,1,112, his_pre12_reactive_energy_QI_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,2,112, his_pre12_reactive_energy_QI_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,3,112, his_pre12_reactive_energy_QI_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,5,8,4,112, his_pre12_reactive_energy_QI_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,0,112, his_pre12_reactive_energy_QII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,1,112, his_pre12_reactive_energy_QII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,2,112, his_pre12_reactive_energy_QII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,3,112, his_pre12_reactive_energy_QII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,6,8,4,112, his_pre12_reactive_energy_QII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,0,112, his_pre12_reactive_energy_QIII), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,1,112, his_pre12_reactive_energy_QIII_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,2,112, his_pre12_reactive_energy_QIII_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,3,112, his_pre12_reactive_energy_QIII_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,7,8,4,112, his_pre12_reactive_energy_QIII_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,0,112, his_pre12_reactive_energy_QIV), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,1,112, his_pre12_reactive_energy_QIV_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,2,112, his_pre12_reactive_energy_QIV_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,3,112, his_pre12_reactive_energy_QIV_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,8,8,4,112, his_pre12_reactive_energy_QIV_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,0,112, his_pre12_active_energy_two_direct_combine_total), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,1,112, his_pre12_active_energy_two_direct_combine_total_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,2,112, his_pre12_active_energy_two_direct_combine_total_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,3,112, his_pre12_active_energy_two_direct_combine_total_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,15,8,4,112, his_pre12_active_energy_two_direct_combine_total_rate4)




#define double_energy_consumption_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,255, for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,255, for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,255, for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,255, for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,255, for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,255, reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,255, reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,255, reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,255, reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,255, reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,255, for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,255, for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,255, for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,255, for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,255, for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,255, reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,255, reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,255, reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,255, reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,255, reve_reactive_energy_rate4)



#define double_history_energy_consumption101_104_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,101, his_pre1_for_active_energy), \
	  READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,101, his_pre1_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,101, his_pre1_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,101, his_pre1_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,101, his_pre1_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,101, his_pre1_reve_active_energy), \
    READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,101, his_pre1_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,101, his_pre1_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,101, his_pre1_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,101, his_pre1_reve_active_energy_rate4), \
    READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,101, his_pre1_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,101, his_pre1_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,101, his_pre1_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,101, his_pre1_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,101, his_pre1_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,101, his_pre1_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,101, his_pre1_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,101, his_pre1_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,101, his_pre1_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,101, his_pre1_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,102, his_pre2_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,102, his_pre2_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,102, his_pre2_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,102, his_pre2_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,102, his_pre2_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,102, his_pre2_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,102, his_pre2_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,102, his_pre2_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,102, his_pre2_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,102, his_pre2_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,102, his_pre2_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,102, his_pre2_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,102, his_pre2_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,102, his_pre2_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,102, his_pre2_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,102, his_pre2_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,102, his_pre2_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,102, his_pre2_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,102, his_pre2_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,102, his_pre2_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,103, his_pre3_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,103, his_pre3_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,103, his_pre3_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,103, his_pre3_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,103, his_pre3_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,103, his_pre3_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,103, his_pre3_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,103, his_pre3_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,103, his_pre3_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,103, his_pre3_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,103, his_pre3_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,103, his_pre3_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,103, his_pre3_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,103, his_pre3_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,103, his_pre3_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,103, his_pre3_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,103, his_pre3_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,103, his_pre3_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,103, his_pre3_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,103, his_pre3_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,104, his_pre4_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,104, his_pre4_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,104, his_pre4_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,104, his_pre4_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,104, his_pre4_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,104, his_pre4_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,104, his_pre4_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,104, his_pre4_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,104, his_pre4_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,104, his_pre4_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,104, his_pre4_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,104, his_pre4_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,104, his_pre4_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,104, his_pre4_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,104, his_pre4_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,104, his_pre4_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,104, his_pre4_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,104, his_pre4_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,104, his_pre4_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,104, his_pre4_reve_reactive_energy_rate4)



#define double_history_energy_consumption105_108_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,105, his_pre5_for_active_energy), \
	  READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,105, his_pre5_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,105, his_pre5_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,105, his_pre5_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,105, his_pre5_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,105, his_pre5_reve_active_energy), \
    READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,105, his_pre5_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,105, his_pre5_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,105, his_pre5_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,105, his_pre5_reve_active_energy_rate4), \
    READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,105, his_pre5_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,105, his_pre5_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,105, his_pre5_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,105, his_pre5_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,105, his_pre5_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,105, his_pre5_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,105, his_pre5_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,105, his_pre5_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,105, his_pre5_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,105, his_pre5_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,106, his_pre6_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,106, his_pre6_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,106, his_pre6_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,106, his_pre6_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,106, his_pre6_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,106, his_pre6_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,106, his_pre6_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,106, his_pre6_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,106, his_pre6_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,106, his_pre6_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,106, his_pre6_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,106, his_pre6_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,106, his_pre6_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,106, his_pre6_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,106, his_pre6_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,106, his_pre6_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,106, his_pre6_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,106, his_pre6_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,106, his_pre6_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,106, his_pre6_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,107, his_pre7_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,107, his_pre7_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,107, his_pre7_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,107, his_pre7_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,107, his_pre7_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,107, his_pre7_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,107, his_pre7_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,107, his_pre7_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,107, his_pre7_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,107, his_pre7_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,107, his_pre7_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,107, his_pre7_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,107, his_pre7_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,107, his_pre7_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,107, his_pre7_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,107, his_pre7_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,107, his_pre7_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,107, his_pre7_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,107, his_pre7_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,107, his_pre7_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,108, his_pre8_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,108, his_pre8_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,108, his_pre8_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,108, his_pre8_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,108, his_pre8_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,108, his_pre8_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,108, his_pre8_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,108, his_pre8_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,108, his_pre8_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,108, his_pre8_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,108, his_pre8_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,108, his_pre8_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,108, his_pre8_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,108, his_pre8_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,108, his_pre8_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,108, his_pre8_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,108, his_pre8_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,108, his_pre8_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,108, his_pre8_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,108, his_pre8_reve_reactive_energy_rate4)




#define double_history_energy_consumption109_112_map \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,109, his_pre9_for_active_energy), \
	  READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,109, his_pre9_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,109, his_pre9_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,109, his_pre9_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,109, his_pre9_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,109, his_pre9_reve_active_energy), \
    READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,109, his_pre9_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,109, his_pre9_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,109, his_pre9_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,109, his_pre9_reve_active_energy_rate4), \
    READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,109, his_pre9_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,109, his_pre9_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,109, his_pre9_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,109, his_pre9_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,109, his_pre9_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,109, his_pre9_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,109, his_pre9_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,109, his_pre9_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,109, his_pre9_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,109, his_pre9_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,110, his_pre10_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,110, his_pre10_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,110, his_pre10_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,110, his_pre10_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,110, his_pre10_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,110, his_pre10_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,110, his_pre10_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,110, his_pre10_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,110, his_pre10_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,110, his_pre10_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,110, his_pre10_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,110, his_pre10_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,110, his_pre10_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,110, his_pre10_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,110, his_pre10_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,110, his_pre10_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,110, his_pre10_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,110, his_pre10_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,110, his_pre10_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,110, his_pre10_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,111, his_pre11_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,111, his_pre11_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,111, his_pre11_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,111, his_pre11_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,111, his_pre11_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,111, his_pre11_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,111, his_pre11_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,111, his_pre11_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,111, his_pre11_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,111, his_pre11_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,111, his_pre11_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,111, his_pre11_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,111, his_pre11_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,111, his_pre11_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,111, his_pre11_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,111, his_pre11_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,111, his_pre11_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,111, his_pre11_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,111, his_pre11_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,111, his_pre11_reve_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,0,112, his_pre12_for_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,1,112, his_pre12_for_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,2,112, his_pre12_for_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,3,112, his_pre12_for_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,1,9,4,112, his_pre12_for_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,0,112, his_pre12_reve_active_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,1,112, his_pre12_reve_active_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,2,112, his_pre12_reve_active_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,3,112, his_pre12_reve_active_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,2,9,4,112, his_pre12_reve_active_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,0,112, his_pre12_for_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,1,112, his_pre12_for_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,2,112, his_pre12_for_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,3,112, his_pre12_for_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,3,9,4,112, his_pre12_for_reactive_energy_rate4), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,0,112, his_pre12_reve_reactive_energy), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,1,112, his_pre12_reve_reactive_energy_rate1), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,2,112, his_pre12_reve_reactive_energy_rate2), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,3,112, his_pre12_reve_reactive_energy_rate3), \
		READ_FUNCTION_MAP_ITEM(3,1,0,4,9,4,112, his_pre12_reve_reactive_energy_rate4)




#define ENERGY_DATA_SIZE	sizeof(ENERGY_ALL_4RATE_DATA_T)

#define FOR_ACTIVE_ENERGY_ADDR		PROC_ADDR_ENERGY_START+(0 * ENERGY_DATA_SIZE)
#define REVE_ACTIVE_ENERGY_ADDR		PROC_ADDR_ENERGY_START+(1 * ENERGY_DATA_SIZE)
#define FOR_REACTIVE_ENERGY_ADDR	PROC_ADDR_ENERGY_START+(2 * ENERGY_DATA_SIZE)
#define REVE_REACTIVE_ENERGY_ADDR	PROC_ADDR_ENERGY_START+(3 * ENERGY_DATA_SIZE)

#define REACTIVE_ENERGY_QI_ADDR	PROC_ADDR_ENERGY_START  +(4 * ENERGY_DATA_SIZE)
#define REACTIVE_ENERGY_QII_ADDR	PROC_ADDR_ENERGY_START+(5 * ENERGY_DATA_SIZE)
#define REACTIVE_ENERGY_QIII_ADDR	PROC_ADDR_ENERGY_START+(6 * ENERGY_DATA_SIZE)
#define REACTIVE_ENERGY_QIV_ADDR	PROC_ADDR_ENERGY_START+(7 * ENERGY_DATA_SIZE)

#define HIS_PRE1_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(8 * ENERGY_DATA_SIZE)  
#define HIS_PRE1_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(9 * ENERGY_DATA_SIZE)  
#define HIS_PRE1_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(10 * ENERGY_DATA_SIZE)
#define HIS_PRE1_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(11 * ENERGY_DATA_SIZE)
#define HIS_PRE1_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(12 * ENERGY_DATA_SIZE)
#define HIS_PRE1_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(13 * ENERGY_DATA_SIZE)
#define HIS_PRE1_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(14 * ENERGY_DATA_SIZE)
#define HIS_PRE1_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(15 * ENERGY_DATA_SIZE)

#define HIS_PRE2_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(16 * ENERGY_DATA_SIZE)  
#define HIS_PRE2_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(17 * ENERGY_DATA_SIZE)  
#define HIS_PRE2_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(18 * ENERGY_DATA_SIZE)
#define HIS_PRE2_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(19 * ENERGY_DATA_SIZE)
#define HIS_PRE2_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(20 * ENERGY_DATA_SIZE)
#define HIS_PRE2_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(21 * ENERGY_DATA_SIZE)
#define HIS_PRE2_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(22 * ENERGY_DATA_SIZE)
#define HIS_PRE2_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(23 * ENERGY_DATA_SIZE)


#define HIS_PRE3_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(24 * ENERGY_DATA_SIZE)  
#define HIS_PRE3_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(25 * ENERGY_DATA_SIZE)  
#define HIS_PRE3_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(26 * ENERGY_DATA_SIZE)
#define HIS_PRE3_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(27 * ENERGY_DATA_SIZE)
#define HIS_PRE3_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(28 * ENERGY_DATA_SIZE)
#define HIS_PRE3_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(29 * ENERGY_DATA_SIZE)
#define HIS_PRE3_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(30 * ENERGY_DATA_SIZE)
#define HIS_PRE3_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(31 * ENERGY_DATA_SIZE)


#define HIS_PRE4_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(32 * ENERGY_DATA_SIZE)  
#define HIS_PRE4_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(33 * ENERGY_DATA_SIZE)  
#define HIS_PRE4_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(34 * ENERGY_DATA_SIZE)
#define HIS_PRE4_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(35 * ENERGY_DATA_SIZE)
#define HIS_PRE4_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(36 * ENERGY_DATA_SIZE)
#define HIS_PRE4_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(37 * ENERGY_DATA_SIZE)
#define HIS_PRE4_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(38 * ENERGY_DATA_SIZE)
#define HIS_PRE4_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(39 * ENERGY_DATA_SIZE)


#define HIS_PRE5_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(40 * ENERGY_DATA_SIZE)  
#define HIS_PRE5_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(41 * ENERGY_DATA_SIZE)  
#define HIS_PRE5_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(42 * ENERGY_DATA_SIZE)
#define HIS_PRE5_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(43 * ENERGY_DATA_SIZE)
#define HIS_PRE5_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(44 * ENERGY_DATA_SIZE)
#define HIS_PRE5_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(45 * ENERGY_DATA_SIZE)
#define HIS_PRE5_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(46 * ENERGY_DATA_SIZE)
#define HIS_PRE5_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(47 * ENERGY_DATA_SIZE)


#define HIS_PRE6_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(48 * ENERGY_DATA_SIZE)  
#define HIS_PRE6_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(49 * ENERGY_DATA_SIZE)  
#define HIS_PRE6_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(50 * ENERGY_DATA_SIZE)
#define HIS_PRE6_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(51 * ENERGY_DATA_SIZE)
#define HIS_PRE6_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(52 * ENERGY_DATA_SIZE)
#define HIS_PRE6_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(53 * ENERGY_DATA_SIZE)
#define HIS_PRE6_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(54 * ENERGY_DATA_SIZE)
#define HIS_PRE6_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(55 * ENERGY_DATA_SIZE)


#define HIS_PRE7_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(56 * ENERGY_DATA_SIZE)  
#define HIS_PRE7_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(57 * ENERGY_DATA_SIZE)  
#define HIS_PRE7_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(58 * ENERGY_DATA_SIZE)
#define HIS_PRE7_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(59 * ENERGY_DATA_SIZE)
#define HIS_PRE7_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(60 * ENERGY_DATA_SIZE)
#define HIS_PRE7_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(61 * ENERGY_DATA_SIZE)
#define HIS_PRE7_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(62 * ENERGY_DATA_SIZE)
#define HIS_PRE7_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(63 * ENERGY_DATA_SIZE)


#define HIS_PRE8_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(64 * ENERGY_DATA_SIZE)  
#define HIS_PRE8_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(65 * ENERGY_DATA_SIZE)  
#define HIS_PRE8_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(66 * ENERGY_DATA_SIZE)
#define HIS_PRE8_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(67 * ENERGY_DATA_SIZE)
#define HIS_PRE8_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(68 * ENERGY_DATA_SIZE)
#define HIS_PRE8_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(69 * ENERGY_DATA_SIZE)
#define HIS_PRE8_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(70 * ENERGY_DATA_SIZE)
#define HIS_PRE8_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(71 * ENERGY_DATA_SIZE)


#define HIS_PRE9_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(72 * ENERGY_DATA_SIZE)  
#define HIS_PRE9_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(73 * ENERGY_DATA_SIZE)  
#define HIS_PRE9_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(74 * ENERGY_DATA_SIZE)
#define HIS_PRE9_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(75 * ENERGY_DATA_SIZE)
#define HIS_PRE9_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(76 * ENERGY_DATA_SIZE)
#define HIS_PRE9_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(77 * ENERGY_DATA_SIZE)
#define HIS_PRE9_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(78 * ENERGY_DATA_SIZE)
#define HIS_PRE9_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(79 * ENERGY_DATA_SIZE)


#define HIS_PRE10_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(80 * ENERGY_DATA_SIZE)  
#define HIS_PRE10_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(81 * ENERGY_DATA_SIZE)  
#define HIS_PRE10_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(82 * ENERGY_DATA_SIZE)
#define HIS_PRE10_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(83 * ENERGY_DATA_SIZE)
#define HIS_PRE10_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(84 * ENERGY_DATA_SIZE)
#define HIS_PRE10_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(85 * ENERGY_DATA_SIZE)
#define HIS_PRE10_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(86 * ENERGY_DATA_SIZE)
#define HIS_PRE10_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(87 * ENERGY_DATA_SIZE)


#define HIS_PRE11_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(88 * ENERGY_DATA_SIZE)  
#define HIS_PRE11_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(89 * ENERGY_DATA_SIZE)  
#define HIS_PRE11_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(90 * ENERGY_DATA_SIZE)
#define HIS_PRE11_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(91 * ENERGY_DATA_SIZE)
#define HIS_PRE11_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(92 * ENERGY_DATA_SIZE)
#define HIS_PRE11_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(93 * ENERGY_DATA_SIZE)
#define HIS_PRE11_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(94 * ENERGY_DATA_SIZE)
#define HIS_PRE11_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(95 * ENERGY_DATA_SIZE)


#define HIS_PRE12_FOR_ACTIVE_ENERGY_ADDR			PROC_ADDR_ENERGY_START+(96 * ENERGY_DATA_SIZE)  
#define HIS_PRE12_REVE_ACTIVE_ENERGY_ADDR 		PROC_ADDR_ENERGY_START+(97 * ENERGY_DATA_SIZE)  
#define HIS_PRE12_FOR_REACTIVE_ENERGY_ADDR   PROC_ADDR_ENERGY_START+(98 * ENERGY_DATA_SIZE)
#define HIS_PRE12_REVE_REACTIVE_ENERGY_ADDR  PROC_ADDR_ENERGY_START+(99 * ENERGY_DATA_SIZE)
#define HIS_PRE12_REACTIVE_ENERGY_QI_ADDR	 	PROC_ADDR_ENERGY_START+(100 * ENERGY_DATA_SIZE)
#define HIS_PRE12_REACTIVE_ENERGY_QII_ADDR	  PROC_ADDR_ENERGY_START+(101 * ENERGY_DATA_SIZE)
#define HIS_PRE12_REACTIVE_ENERGY_QIII_ADDR  PROC_ADDR_ENERGY_START+(102 * ENERGY_DATA_SIZE)
#define HIS_PRE12_REACTIVE_ENERGY_QIV_ADDR	  PROC_ADDR_ENERGY_START+(103 * ENERGY_DATA_SIZE)

#define HIS_PRE_MONTH_TOTAL_FOR_ACTIVE_ENERGY_ADDR	PROC_ADDR_ENERGY_START +(104 * ENERGY_DATA_SIZE)//此时地址9100
#define HIS_PRE_MONTH_TOTAL_REVE_ACTIVE_ENERGY_ADDR	PROC_ADDR_ENERGY_START +(105 * ENERGY_DATA_SIZE)//此时地址9100
#define HIS_PRE_MONTH_TOTAL_FOR_REACTIVE_ENERGY_ADDR	PROC_ADDR_ENERGY_START +(106 * ENERGY_DATA_SIZE)//此时地址9100
#define HIS_PRE_MONTH_TOTAL_REVE_REACTIVE_ENERGY_ADDR	PROC_ADDR_ENERGY_START +(107 * ENERGY_DATA_SIZE)//此时地址9100
#define HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QI_ADDR	PROC_ADDR_ENERGY_START +(108 * ENERGY_DATA_SIZE)//此时地址9100
#define HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QII_ADDR	PROC_ADDR_ENERGY_START +(109 * ENERGY_DATA_SIZE)//此时地址9100
#define HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIII_ADDR	PROC_ADDR_ENERGY_START +(110 * ENERGY_DATA_SIZE)//此时地址9100
#define HIS_PRE_MONTH_TOTAL_REACTIVE_ENERGY_QIV_ADDR	PROC_ADDR_ENERGY_START +(111 * ENERGY_DATA_SIZE)//此时地址9100





/*........事件.........*/
#define STANDARD_ADDR	  PROC_ADDR_ENERGY_START+(105 * ENERGY_DATA_SIZE)
#define COVER_ADDR	  	STANDARD_ADDR+(50*STANDARD_STRUCT_SIZE)
#define POWER_ADDR	  	COVER_ADDR+(50*COVER_STRUCT_SIZE)


#define BILLING_ADDR	 15000
#define BILLING_ADDR_OFFSET1	 24  //偏移量
#define BILLING_ADDR_OFFSET2	 8
#define DATE_TIME_ADDR	  15000  //起始地址
#define POSITIVE_ACTIVE_MAX_DEMAND_ADDR	   DATE_TIME_ADDR + (BILLING_ADDR_OFFSET1 * 12)
#define POSITIVE_ACTIVE_MAX_DEMAND_TIME_ADDR	   POSITIVE_ACTIVE_MAX_DEMAND_ADDR + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_ACTIVE_MAX_DEMAND_T1	   POSITIVE_ACTIVE_MAX_DEMAND_TIME_ADDR + (BILLING_ADDR_OFFSET1 * 12)
#define POSITIVE_ACTIVE_MAX_DEMAND_TIME_T1	   POSITIVE_ACTIVE_MAX_DEMAND_T1 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_ACTIVE_MAX_DEMAND_T2	   POSITIVE_ACTIVE_MAX_DEMAND_TIME_T1 + (BILLING_ADDR_OFFSET1 * 12)
#define POSITIVE_ACTIVE_MAX_DEMAND_TIME_T2	   POSITIVE_ACTIVE_MAX_DEMAND_T2 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_ACTIVE_MAX_DEMAND_T3	   POSITIVE_ACTIVE_MAX_DEMAND_TIME_T2 + (BILLING_ADDR_OFFSET1 * 12)
#define POSITIVE_ACTIVE_MAX_DEMAND_TIME_T3	   POSITIVE_ACTIVE_MAX_DEMAND_T3 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_ACTIVE_MAX_DEMAND_T4	   POSITIVE_ACTIVE_MAX_DEMAND_TIME_T3 + (BILLING_ADDR_OFFSET1 * 12)
#define POSITIVE_ACTIVE_MAX_DEMAND_TIME_T4	   POSITIVE_ACTIVE_MAX_DEMAND_T4 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_ACTIVE_MAX_DEMAND_ADDR	   POSITIVE_ACTIVE_MAX_DEMAND_TIME_T4 + (BILLING_ADDR_OFFSET1 * 12)
#define OPOSITIVE_ACTIVE_MAX_DEMAND_TIME_ADDR	   OPOSITIVE_ACTIVE_MAX_DEMAND_ADDR + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_ACTIVE_MAX_DEMAND_T1	   OPOSITIVE_ACTIVE_MAX_DEMAND_TIME_ADDR + (BILLING_ADDR_OFFSET1 * 12)
#define OPOSITIVE_ACTIVE_MAX_DEMAND_TIME_T1	   OPOSITIVE_ACTIVE_MAX_DEMAND_T1 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_ACTIVE_MAX_DEMAND_T2	   OPOSITIVE_ACTIVE_MAX_DEMAND_TIME_T1 + (BILLING_ADDR_OFFSET1 * 12)
#define OPOSITIVE_ACTIVE_MAX_DEMAND_TIME_T2	   OPOSITIVE_ACTIVE_MAX_DEMAND_T2 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_ACTIVE_MAX_DEMAND_T3	   OPOSITIVE_ACTIVE_MAX_DEMAND_TIME_T2 + (BILLING_ADDR_OFFSET1 * 12)
#define OPOSITIVE_ACTIVE_MAX_DEMAND_TIME_T3	   OPOSITIVE_ACTIVE_MAX_DEMAND_T3 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_ACTIVE_MAX_DEMAND_T4	   OPOSITIVE_ACTIVE_MAX_DEMAND_TIME_T3 + (BILLING_ADDR_OFFSET1 * 12)
#define OPOSITIVE_ACTIVE_MAX_DEMAND_TIME_T4	   OPOSITIVE_ACTIVE_MAX_DEMAND_T4 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_REACTIVE_MAX_DEMAND_ADDR	   OPOSITIVE_ACTIVE_MAX_DEMAND_TIME_T4 + (BILLING_ADDR_OFFSET1 * 12)
#define POSITIVE_REACTIVE_MAX_DEMAND_TIME_ADDR	  POSITIVE_REACTIVE_MAX_DEMAND_ADDR + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_REACTIVE_MAX_DEMAND_T1	   POSITIVE_REACTIVE_MAX_DEMAND_TIME_ADDR + (BILLING_ADDR_OFFSET1 * 12)
#define POSITIVE_REACTIVE_MAX_DEMAND_TIME_T1	   POSITIVE_REACTIVE_MAX_DEMAND_T1 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_REACTIVE_MAX_DEMAND_T2	   POSITIVE_REACTIVE_MAX_DEMAND_TIME_T1 + (BILLING_ADDR_OFFSET1 * 12)
#define POSITIVE_REACTIVE_MAX_DEMAND_TIME_T2	   POSITIVE_REACTIVE_MAX_DEMAND_T2 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_REACTIVE_MAX_DEMAND_T3	   POSITIVE_REACTIVE_MAX_DEMAND_TIME_T2 + (BILLING_ADDR_OFFSET1 * 12)
#define POSITIVE_REACTIVE_MAX_DEMAND_TIME_T3	   POSITIVE_REACTIVE_MAX_DEMAND_T3 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_REACTIVE_MAX_DEMAND_T4	   POSITIVE_REACTIVE_MAX_DEMAND_TIME_T3 + (BILLING_ADDR_OFFSET1 * 12)
#define POSITIVE_REACTIVE_MAX_DEMAND_TIME_T4	   POSITIVE_REACTIVE_MAX_DEMAND_T4 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_REACTIVE_MAX_DEMAND_ADDR	   POSITIVE_REACTIVE_MAX_DEMAND_TIME_T4 + (BILLING_ADDR_OFFSET1 * 12)
#define OPOSITIVE_REACTIVE_MAX_DEMAND_TIME_ADDR	   OPOSITIVE_REACTIVE_MAX_DEMAND_ADDR + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_REACTIVE_MAX_DEMAND_T1	   OPOSITIVE_REACTIVE_MAX_DEMAND_TIME_ADDR	 + (BILLING_ADDR_OFFSET1 * 12)
#define OPOSITIVE_REACTIVE_MAX_DEMAND_TIME_T1	   OPOSITIVE_REACTIVE_MAX_DEMAND_T1 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_REACTIVE_MAX_DEMAND_T2	   OPOSITIVE_REACTIVE_MAX_DEMAND_TIME_T1 + (BILLING_ADDR_OFFSET1 * 12)
#define OPOSITIVE_REACTIVE_MAX_DEMAND_TIME_T2	   OPOSITIVE_REACTIVE_MAX_DEMAND_T2 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_REACTIVE_MAX_DEMAND_T3	   OPOSITIVE_REACTIVE_MAX_DEMAND_TIME_T2 + (BILLING_ADDR_OFFSET1 * 12)
#define OPOSITIVE_REACTIVE_MAX_DEMAND_TIME_T3	   OPOSITIVE_REACTIVE_MAX_DEMAND_T3 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_REACTIVE_MAX_DEMAND_T4	   OPOSITIVE_REACTIVE_MAX_DEMAND_TIME_T3 + (BILLING_ADDR_OFFSET1 * 12)
#define OPOSITIVE_REACTIVE_MAX_DEMAND_TIME_T4	   OPOSITIVE_REACTIVE_MAX_DEMAND_T4 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_ACTIVE_ENERGY	   OPOSITIVE_REACTIVE_MAX_DEMAND_TIME_T4 + (BILLING_ADDR_OFFSET1 * 12)
#define POSITIVE_ACTIVE_ENERGY_T1	   POSITIVE_ACTIVE_ENERGY + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_ACTIVE_ENERGY_T2	   POSITIVE_ACTIVE_ENERGY_T1 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_ACTIVE_ENERGY_T3	   POSITIVE_ACTIVE_ENERGY_T2 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_ACTIVE_ENERGY_T4	   POSITIVE_ACTIVE_ENERGY_T3 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_ACTIVE_ENERGY	   POSITIVE_ACTIVE_ENERGY_T4 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_ACTIVE_ENERGY_T1	   OPOSITIVE_ACTIVE_ENERGY + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_ACTIVE_ENERGY_T2	   OPOSITIVE_ACTIVE_ENERGY_T1 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_ACTIVE_ENERGY_T3	   OPOSITIVE_ACTIVE_ENERGY_T2 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_ACTIVE_ENERGY_T4	   OPOSITIVE_ACTIVE_ENERGY_T3 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_REACTIVE_ENERGY	   OPOSITIVE_ACTIVE_ENERGY_T4 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_REACTIVE_ENERGY_T1	   POSITIVE_REACTIVE_ENERGY + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_REACTIVE_ENERGY_T2	   POSITIVE_REACTIVE_ENERGY_T1 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_REACTIVE_ENERGY_T3   POSITIVE_REACTIVE_ENERGY_T2 + (BILLING_ADDR_OFFSET2 * 12)
#define POSITIVE_REACTIVE_ENERGY_T4	   POSITIVE_REACTIVE_ENERGY_T3 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_REACTIVE_ENERGY	   POSITIVE_REACTIVE_ENERGY_T4 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_REACTIVE_ENERGY_T1	     OPOSITIVE_REACTIVE_ENERGY + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_REACTIVE_ENERGY_T2	   OPOSITIVE_REACTIVE_ENERGY_T1 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_REACTIVE_ENERGY_T3	   OPOSITIVE_REACTIVE_ENERGY_T2 + (BILLING_ADDR_OFFSET2 * 12)
#define OPOSITIVE_REACTIVE_ENERGY_T4	   OPOSITIVE_REACTIVE_ENERGY_T3 + (BILLING_ADDR_OFFSET2 * 12)






typedef struct {
    float_t energy_total;
    float_t energy_rate1;
    float_t energy_rate2;
    float_t energy_rate3;
    float_t energy_rate4;

} ENERGY_ALL_4RATE_DATA_T;



typedef enum {
    ENERGY_ALL,
    ENERGY_RATE1,
    ENERGY_RATE2,
    ENERGY_RATE3,
    ENERGY_RATE4

} ENERGY_TYPE;


void for_active_energy(void);
void for_active_energy_rate1(void);
void for_active_energy_rate2(void);
void for_active_energy_rate3(void);
void for_active_energy_rate4(void);

void reve_active_energy(void);
void reve_active_energy_rate1(void);
void reve_active_energy_rate2(void);
void reve_active_energy_rate3(void);
void reve_active_energy_rate4(void);

void for_reactive_energy(void);
void for_reactive_energy_rate1(void);
void for_reactive_energy_rate2(void);
void for_reactive_energy_rate3(void);
void for_reactive_energy_rate4(void);

void reve_reactive_energy(void);
void reve_reactive_energy_rate1(void);
void reve_reactive_energy_rate2(void);
void reve_reactive_energy_rate3(void);
void reve_reactive_energy_rate4(void);


void reactive_energy_QI(void);
void reactive_energy_QI_rate1(void);
void reactive_energy_QI_rate2(void);
void reactive_energy_QI_rate3(void);
void reactive_energy_QI_rate4(void);

void reactive_energy_QII(void);
void reactive_energy_QII_rate1(void);
void reactive_energy_QII_rate2(void);
void reactive_energy_QII_rate3(void);
void reactive_energy_QII_rate4(void);

void reactive_energy_QIII(void);
void reactive_energy_QIII_rate1(void);
void reactive_energy_QIII_rate2(void);
void reactive_energy_QIII_rate3(void);
void reactive_energy_QIII_rate4(void);

void reactive_energy_QIV(void);
void reactive_energy_QIV_rate1(void);
void reactive_energy_QIV_rate2(void);
void reactive_energy_QIV_rate3(void);
void reactive_energy_QIV_rate4(void);

void active_energy_two_direct_combine_total(void);
void active_energy_two_direct_combine_total_rate1(void);
void active_energy_two_direct_combine_total_rate2(void);
void active_energy_two_direct_combine_total_rate3(void);
void active_energy_two_direct_combine_total_rate4(void);



void his_pre1_for_active_energy(void);
void his_pre1_for_active_energy_rate1(void);
void his_pre1_for_active_energy_rate2(void);
void his_pre1_for_active_energy_rate3(void);
void his_pre1_for_active_energy_rate4(void);
void his_pre1_reve_active_energy(void);
void his_pre1_reve_active_energy_rate1(void);
void his_pre1_reve_active_energy_rate2(void);
void his_pre1_reve_active_energy_rate3(void);
void his_pre1_reve_active_energy_rate4(void);
void his_pre1_for_reactive_energy(void);
void his_pre1_for_reactive_energy_rate1(void);
void his_pre1_for_reactive_energy_rate2(void);
void his_pre1_for_reactive_energy_rate3(void);
void his_pre1_for_reactive_energy_rate4(void);
void his_pre1_reve_reactive_energy(void);
void his_pre1_reve_reactive_energy_rate1(void);
void his_pre1_reve_reactive_energy_rate2(void);
void his_pre1_reve_reactive_energy_rate3(void);
void his_pre1_reve_reactive_energy_rate4(void);
void his_pre1_reactive_energy_QI(void);
void his_pre1_reactive_energy_QI_rate1(void);
void his_pre1_reactive_energy_QI_rate2(void);
void his_pre1_reactive_energy_QI_rate3(void);
void his_pre1_reactive_energy_QI_rate4(void);
void his_pre1_reactive_energy_QII(void);
void his_pre1_reactive_energy_QII_rate1(void);
void his_pre1_reactive_energy_QII_rate2(void);
void his_pre1_reactive_energy_QII_rate3(void);
void his_pre1_reactive_energy_QII_rate4(void);
void his_pre1_reactive_energy_QIII(void);
void his_pre1_reactive_energy_QIII_rate1(void);
void his_pre1_reactive_energy_QIII_rate2(void);
void his_pre1_reactive_energy_QIII_rate3(void);
void his_pre1_reactive_energy_QIII_rate4(void);
void his_pre1_reactive_energy_QIV(void);
void his_pre1_reactive_energy_QIV_rate1(void);
void his_pre1_reactive_energy_QIV_rate2(void);
void his_pre1_reactive_energy_QIV_rate3(void);
void his_pre1_reactive_energy_QIV_rate4(void);
void his_pre1_active_energy_two_direct_combine_total(void);
void his_pre1_active_energy_two_direct_combine_total_rate1(void);
void his_pre1_active_energy_two_direct_combine_total_rate2(void);
void his_pre1_active_energy_two_direct_combine_total_rate3(void);
void his_pre1_active_energy_two_direct_combine_total_rate4(void);

void his_pre2_for_active_energy(void);
void his_pre2_for_active_energy_rate1(void);
void his_pre2_for_active_energy_rate2(void);
void his_pre2_for_active_energy_rate3(void);
void his_pre2_for_active_energy_rate4(void);
void his_pre2_reve_active_energy(void);
void his_pre2_reve_active_energy_rate1(void);
void his_pre2_reve_active_energy_rate2(void);
void his_pre2_reve_active_energy_rate3(void);
void his_pre2_reve_active_energy_rate4(void);
void his_pre2_for_reactive_energy(void);
void his_pre2_for_reactive_energy_rate1(void);
void his_pre2_for_reactive_energy_rate2(void);
void his_pre2_for_reactive_energy_rate3(void);
void his_pre2_for_reactive_energy_rate4(void);
void his_pre2_reve_reactive_energy(void);
void his_pre2_reve_reactive_energy_rate1(void);
void his_pre2_reve_reactive_energy_rate2(void);
void his_pre2_reve_reactive_energy_rate3(void);
void his_pre2_reve_reactive_energy_rate4(void);
void his_pre2_reactive_energy_QI(void);
void his_pre2_reactive_energy_QI_rate1(void);
void his_pre2_reactive_energy_QI_rate2(void);
void his_pre2_reactive_energy_QI_rate3(void);
void his_pre2_reactive_energy_QI_rate4(void);
void his_pre2_reactive_energy_QII(void);
void his_pre2_reactive_energy_QII_rate1(void);
void his_pre2_reactive_energy_QII_rate2(void);
void his_pre2_reactive_energy_QII_rate3(void);
void his_pre2_reactive_energy_QII_rate4(void);
void his_pre2_reactive_energy_QIII(void);
void his_pre2_reactive_energy_QIII_rate1(void);
void his_pre2_reactive_energy_QIII_rate2(void);
void his_pre2_reactive_energy_QIII_rate3(void);
void his_pre2_reactive_energy_QIII_rate4(void);
void his_pre2_reactive_energy_QIV(void);
void his_pre2_reactive_energy_QIV_rate1(void);
void his_pre2_reactive_energy_QIV_rate2(void);
void his_pre2_reactive_energy_QIV_rate3(void);
void his_pre2_reactive_energy_QIV_rate4(void);
void his_pre2_active_energy_two_direct_combine_total(void);
void his_pre2_active_energy_two_direct_combine_total_rate1(void);
void his_pre2_active_energy_two_direct_combine_total_rate2(void);
void his_pre2_active_energy_two_direct_combine_total_rate3(void);
void his_pre2_active_energy_two_direct_combine_total_rate4(void);


void his_pre3_for_active_energy(void);
void his_pre3_for_active_energy_rate1(void);
void his_pre3_for_active_energy_rate2(void);
void his_pre3_for_active_energy_rate3(void);
void his_pre3_for_active_energy_rate4(void);
void his_pre3_reve_active_energy(void);
void his_pre3_reve_active_energy_rate1(void);
void his_pre3_reve_active_energy_rate2(void);
void his_pre3_reve_active_energy_rate3(void);
void his_pre3_reve_active_energy_rate4(void);
void his_pre3_for_reactive_energy(void);
void his_pre3_for_reactive_energy_rate1(void);
void his_pre3_for_reactive_energy_rate2(void);
void his_pre3_for_reactive_energy_rate3(void);
void his_pre3_for_reactive_energy_rate4(void);
void his_pre3_reve_reactive_energy(void);
void his_pre3_reve_reactive_energy_rate1(void);
void his_pre3_reve_reactive_energy_rate2(void);
void his_pre3_reve_reactive_energy_rate3(void);
void his_pre3_reve_reactive_energy_rate4(void);
void his_pre3_reactive_energy_QI(void);
void his_pre3_reactive_energy_QI_rate1(void);
void his_pre3_reactive_energy_QI_rate2(void);
void his_pre3_reactive_energy_QI_rate3(void);
void his_pre3_reactive_energy_QI_rate4(void);
void his_pre3_reactive_energy_QII(void);
void his_pre3_reactive_energy_QII_rate1(void);
void his_pre3_reactive_energy_QII_rate2(void);
void his_pre3_reactive_energy_QII_rate3(void);
void his_pre3_reactive_energy_QII_rate4(void);
void his_pre3_reactive_energy_QIII(void);
void his_pre3_reactive_energy_QIII_rate1(void);
void his_pre3_reactive_energy_QIII_rate2(void);
void his_pre3_reactive_energy_QIII_rate3(void);
void his_pre3_reactive_energy_QIII_rate4(void);
void his_pre3_reactive_energy_QIV(void);
void his_pre3_reactive_energy_QIV_rate1(void);
void his_pre3_reactive_energy_QIV_rate2(void);
void his_pre3_reactive_energy_QIV_rate3(void);
void his_pre3_reactive_energy_QIV_rate4(void);
void his_pre3_active_energy_two_direct_combine_total(void);
void his_pre3_active_energy_two_direct_combine_total_rate1(void);
void his_pre3_active_energy_two_direct_combine_total_rate2(void);
void his_pre3_active_energy_two_direct_combine_total_rate3(void);
void his_pre3_active_energy_two_direct_combine_total_rate4(void);


void his_pre4_for_active_energy(void);
void his_pre4_for_active_energy_rate1(void);
void his_pre4_for_active_energy_rate2(void);
void his_pre4_for_active_energy_rate3(void);
void his_pre4_for_active_energy_rate4(void);
void his_pre4_reve_active_energy(void);
void his_pre4_reve_active_energy_rate1(void);
void his_pre4_reve_active_energy_rate2(void);
void his_pre4_reve_active_energy_rate3(void);
void his_pre4_reve_active_energy_rate4(void);
void his_pre4_for_reactive_energy(void);
void his_pre4_for_reactive_energy_rate1(void);
void his_pre4_for_reactive_energy_rate2(void);
void his_pre4_for_reactive_energy_rate3(void);
void his_pre4_for_reactive_energy_rate4(void);
void his_pre4_reve_reactive_energy(void);
void his_pre4_reve_reactive_energy_rate1(void);
void his_pre4_reve_reactive_energy_rate2(void);
void his_pre4_reve_reactive_energy_rate3(void);
void his_pre4_reve_reactive_energy_rate4(void);
void his_pre4_reactive_energy_QI(void);
void his_pre4_reactive_energy_QI_rate1(void);
void his_pre4_reactive_energy_QI_rate2(void);
void his_pre4_reactive_energy_QI_rate3(void);
void his_pre4_reactive_energy_QI_rate4(void);
void his_pre4_reactive_energy_QII(void);
void his_pre4_reactive_energy_QII_rate1(void);
void his_pre4_reactive_energy_QII_rate2(void);
void his_pre4_reactive_energy_QII_rate3(void);
void his_pre4_reactive_energy_QII_rate4(void);
void his_pre4_reactive_energy_QIII(void);
void his_pre4_reactive_energy_QIII_rate1(void);
void his_pre4_reactive_energy_QIII_rate2(void);
void his_pre4_reactive_energy_QIII_rate3(void);
void his_pre4_reactive_energy_QIII_rate4(void);
void his_pre4_reactive_energy_QIV(void);
void his_pre4_reactive_energy_QIV_rate1(void);
void his_pre4_reactive_energy_QIV_rate2(void);
void his_pre4_reactive_energy_QIV_rate3(void);
void his_pre4_reactive_energy_QIV_rate4(void);
void his_pre4_active_energy_two_direct_combine_total(void);
void his_pre4_active_energy_two_direct_combine_total_rate1(void);
void his_pre4_active_energy_two_direct_combine_total_rate2(void);
void his_pre4_active_energy_two_direct_combine_total_rate3(void);
void his_pre4_active_energy_two_direct_combine_total_rate4(void);


void his_pre5_for_active_energy(void);
void his_pre5_for_active_energy_rate1(void);
void his_pre5_for_active_energy_rate2(void);
void his_pre5_for_active_energy_rate3(void);
void his_pre5_for_active_energy_rate4(void);
void his_pre5_reve_active_energy(void);
void his_pre5_reve_active_energy_rate1(void);
void his_pre5_reve_active_energy_rate2(void);
void his_pre5_reve_active_energy_rate3(void);
void his_pre5_reve_active_energy_rate4(void);
void his_pre5_for_reactive_energy(void);
void his_pre5_for_reactive_energy_rate1(void);
void his_pre5_for_reactive_energy_rate2(void);
void his_pre5_for_reactive_energy_rate3(void);
void his_pre5_for_reactive_energy_rate4(void);
void his_pre5_reve_reactive_energy(void);
void his_pre5_reve_reactive_energy_rate1(void);
void his_pre5_reve_reactive_energy_rate2(void);
void his_pre5_reve_reactive_energy_rate3(void);
void his_pre5_reve_reactive_energy_rate4(void);
void his_pre5_reactive_energy_QI(void);
void his_pre5_reactive_energy_QI_rate1(void);
void his_pre5_reactive_energy_QI_rate2(void);
void his_pre5_reactive_energy_QI_rate3(void);
void his_pre5_reactive_energy_QI_rate4(void);
void his_pre5_reactive_energy_QII(void);
void his_pre5_reactive_energy_QII_rate1(void);
void his_pre5_reactive_energy_QII_rate2(void);
void his_pre5_reactive_energy_QII_rate3(void);
void his_pre5_reactive_energy_QII_rate4(void);
void his_pre5_reactive_energy_QIII(void);
void his_pre5_reactive_energy_QIII_rate1(void);
void his_pre5_reactive_energy_QIII_rate2(void);
void his_pre5_reactive_energy_QIII_rate3(void);
void his_pre5_reactive_energy_QIII_rate4(void);
void his_pre5_reactive_energy_QIV(void);
void his_pre5_reactive_energy_QIV_rate1(void);
void his_pre5_reactive_energy_QIV_rate2(void);
void his_pre5_reactive_energy_QIV_rate3(void);
void his_pre5_reactive_energy_QIV_rate4(void);
void his_pre5_active_energy_two_direct_combine_total(void);
void his_pre5_active_energy_two_direct_combine_total_rate1(void);
void his_pre5_active_energy_two_direct_combine_total_rate2(void);
void his_pre5_active_energy_two_direct_combine_total_rate3(void);
void his_pre5_active_energy_two_direct_combine_total_rate4(void);



void his_pre6_for_active_energy(void);
void his_pre6_for_active_energy_rate1(void);
void his_pre6_for_active_energy_rate2(void);
void his_pre6_for_active_energy_rate3(void);
void his_pre6_for_active_energy_rate4(void);
void his_pre6_reve_active_energy(void);
void his_pre6_reve_active_energy_rate1(void);
void his_pre6_reve_active_energy_rate2(void);
void his_pre6_reve_active_energy_rate3(void);
void his_pre6_reve_active_energy_rate4(void);
void his_pre6_for_reactive_energy(void);
void his_pre6_for_reactive_energy_rate1(void);
void his_pre6_for_reactive_energy_rate2(void);
void his_pre6_for_reactive_energy_rate3(void);
void his_pre6_for_reactive_energy_rate4(void);
void his_pre6_reve_reactive_energy(void);
void his_pre6_reve_reactive_energy_rate1(void);
void his_pre6_reve_reactive_energy_rate2(void);
void his_pre6_reve_reactive_energy_rate3(void);
void his_pre6_reve_reactive_energy_rate4(void);
void his_pre6_reactive_energy_QI(void);
void his_pre6_reactive_energy_QI_rate1(void);
void his_pre6_reactive_energy_QI_rate2(void);
void his_pre6_reactive_energy_QI_rate3(void);
void his_pre6_reactive_energy_QI_rate4(void);
void his_pre6_reactive_energy_QII(void);
void his_pre6_reactive_energy_QII_rate1(void);
void his_pre6_reactive_energy_QII_rate2(void);
void his_pre6_reactive_energy_QII_rate3(void);
void his_pre6_reactive_energy_QII_rate4(void);
void his_pre6_reactive_energy_QIII(void);
void his_pre6_reactive_energy_QIII_rate1(void);
void his_pre6_reactive_energy_QIII_rate2(void);
void his_pre6_reactive_energy_QIII_rate3(void);
void his_pre6_reactive_energy_QIII_rate4(void);
void his_pre6_reactive_energy_QIV(void);
void his_pre6_reactive_energy_QIV_rate1(void);
void his_pre6_reactive_energy_QIV_rate2(void);
void his_pre6_reactive_energy_QIV_rate3(void);
void his_pre6_reactive_energy_QIV_rate4(void);
void his_pre6_active_energy_two_direct_combine_total(void);
void his_pre6_active_energy_two_direct_combine_total_rate1(void);
void his_pre6_active_energy_two_direct_combine_total_rate2(void);
void his_pre6_active_energy_two_direct_combine_total_rate3(void);
void his_pre6_active_energy_two_direct_combine_total_rate4(void);



void his_pre7_for_active_energy(void);
void his_pre7_for_active_energy_rate1(void);
void his_pre7_for_active_energy_rate2(void);
void his_pre7_for_active_energy_rate3(void);
void his_pre7_for_active_energy_rate4(void);
void his_pre7_reve_active_energy(void);
void his_pre7_reve_active_energy_rate1(void);
void his_pre7_reve_active_energy_rate2(void);
void his_pre7_reve_active_energy_rate3(void);
void his_pre7_reve_active_energy_rate4(void);
void his_pre7_for_reactive_energy(void);
void his_pre7_for_reactive_energy_rate1(void);
void his_pre7_for_reactive_energy_rate2(void);
void his_pre7_for_reactive_energy_rate3(void);
void his_pre7_for_reactive_energy_rate4(void);
void his_pre7_reve_reactive_energy(void);
void his_pre7_reve_reactive_energy_rate1(void);
void his_pre7_reve_reactive_energy_rate2(void);
void his_pre7_reve_reactive_energy_rate3(void);
void his_pre7_reve_reactive_energy_rate4(void);
void his_pre7_reactive_energy_QI(void);
void his_pre7_reactive_energy_QI_rate1(void);
void his_pre7_reactive_energy_QI_rate2(void);
void his_pre7_reactive_energy_QI_rate3(void);
void his_pre7_reactive_energy_QI_rate4(void);
void his_pre7_reactive_energy_QII(void);
void his_pre7_reactive_energy_QII_rate1(void);
void his_pre7_reactive_energy_QII_rate2(void);
void his_pre7_reactive_energy_QII_rate3(void);
void his_pre7_reactive_energy_QII_rate4(void);
void his_pre7_reactive_energy_QIII(void);
void his_pre7_reactive_energy_QIII_rate1(void);
void his_pre7_reactive_energy_QIII_rate2(void);
void his_pre7_reactive_energy_QIII_rate3(void);
void his_pre7_reactive_energy_QIII_rate4(void);
void his_pre7_reactive_energy_QIV(void);
void his_pre7_reactive_energy_QIV_rate1(void);
void his_pre7_reactive_energy_QIV_rate2(void);
void his_pre7_reactive_energy_QIV_rate3(void);
void his_pre7_reactive_energy_QIV_rate4(void);
void his_pre7_active_energy_two_direct_combine_total(void);
void his_pre7_active_energy_two_direct_combine_total_rate1(void);
void his_pre7_active_energy_two_direct_combine_total_rate2(void);
void his_pre7_active_energy_two_direct_combine_total_rate3(void);
void his_pre7_active_energy_two_direct_combine_total_rate4(void);


void his_pre8_for_active_energy(void);
void his_pre8_for_active_energy_rate1(void);
void his_pre8_for_active_energy_rate2(void);
void his_pre8_for_active_energy_rate3(void);
void his_pre8_for_active_energy_rate4(void);
void his_pre8_reve_active_energy(void);
void his_pre8_reve_active_energy_rate1(void);
void his_pre8_reve_active_energy_rate2(void);
void his_pre8_reve_active_energy_rate3(void);
void his_pre8_reve_active_energy_rate4(void);
void his_pre8_for_reactive_energy(void);
void his_pre8_for_reactive_energy_rate1(void);
void his_pre8_for_reactive_energy_rate2(void);
void his_pre8_for_reactive_energy_rate3(void);
void his_pre8_for_reactive_energy_rate4(void);
void his_pre8_reve_reactive_energy(void);
void his_pre8_reve_reactive_energy_rate1(void);
void his_pre8_reve_reactive_energy_rate2(void);
void his_pre8_reve_reactive_energy_rate3(void);
void his_pre8_reve_reactive_energy_rate4(void);
void his_pre8_reactive_energy_QI(void);
void his_pre8_reactive_energy_QI_rate1(void);
void his_pre8_reactive_energy_QI_rate2(void);
void his_pre8_reactive_energy_QI_rate3(void);
void his_pre8_reactive_energy_QI_rate4(void);
void his_pre8_reactive_energy_QII(void);
void his_pre8_reactive_energy_QII_rate1(void);
void his_pre8_reactive_energy_QII_rate2(void);
void his_pre8_reactive_energy_QII_rate3(void);
void his_pre8_reactive_energy_QII_rate4(void);
void his_pre8_reactive_energy_QIII(void);
void his_pre8_reactive_energy_QIII_rate1(void);
void his_pre8_reactive_energy_QIII_rate2(void);
void his_pre8_reactive_energy_QIII_rate3(void);
void his_pre8_reactive_energy_QIII_rate4(void);
void his_pre8_reactive_energy_QIV(void);
void his_pre8_reactive_energy_QIV_rate1(void);
void his_pre8_reactive_energy_QIV_rate2(void);
void his_pre8_reactive_energy_QIV_rate3(void);
void his_pre8_reactive_energy_QIV_rate4(void);
void his_pre8_active_energy_two_direct_combine_total(void);
void his_pre8_active_energy_two_direct_combine_total_rate1(void);
void his_pre8_active_energy_two_direct_combine_total_rate2(void);
void his_pre8_active_energy_two_direct_combine_total_rate3(void);
void his_pre8_active_energy_two_direct_combine_total_rate4(void);


void his_pre9_for_active_energy(void);
void his_pre9_for_active_energy_rate1(void);
void his_pre9_for_active_energy_rate2(void);
void his_pre9_for_active_energy_rate3(void);
void his_pre9_for_active_energy_rate4(void);
void his_pre9_reve_active_energy(void);
void his_pre9_reve_active_energy_rate1(void);
void his_pre9_reve_active_energy_rate2(void);
void his_pre9_reve_active_energy_rate3(void);
void his_pre9_reve_active_energy_rate4(void);
void his_pre9_for_reactive_energy(void);
void his_pre9_for_reactive_energy_rate1(void);
void his_pre9_for_reactive_energy_rate2(void);
void his_pre9_for_reactive_energy_rate3(void);
void his_pre9_for_reactive_energy_rate4(void);
void his_pre9_reve_reactive_energy(void);
void his_pre9_reve_reactive_energy_rate1(void);
void his_pre9_reve_reactive_energy_rate2(void);
void his_pre9_reve_reactive_energy_rate3(void);
void his_pre9_reve_reactive_energy_rate4(void);
void his_pre9_reactive_energy_QI(void);
void his_pre9_reactive_energy_QI_rate1(void);
void his_pre9_reactive_energy_QI_rate2(void);
void his_pre9_reactive_energy_QI_rate3(void);
void his_pre9_reactive_energy_QI_rate4(void);
void his_pre9_reactive_energy_QII(void);
void his_pre9_reactive_energy_QII_rate1(void);
void his_pre9_reactive_energy_QII_rate2(void);
void his_pre9_reactive_energy_QII_rate3(void);
void his_pre9_reactive_energy_QII_rate4(void);
void his_pre9_reactive_energy_QIII(void);
void his_pre9_reactive_energy_QIII_rate1(void);
void his_pre9_reactive_energy_QIII_rate2(void);
void his_pre9_reactive_energy_QIII_rate3(void);
void his_pre9_reactive_energy_QIII_rate4(void);
void his_pre9_reactive_energy_QIV(void);
void his_pre9_reactive_energy_QIV_rate1(void);
void his_pre9_reactive_energy_QIV_rate2(void);
void his_pre9_reactive_energy_QIV_rate3(void);
void his_pre9_reactive_energy_QIV_rate4(void);
void his_pre9_active_energy_two_direct_combine_total(void);
void his_pre9_active_energy_two_direct_combine_total_rate1(void);
void his_pre9_active_energy_two_direct_combine_total_rate2(void);
void his_pre9_active_energy_two_direct_combine_total_rate3(void);
void his_pre9_active_energy_two_direct_combine_total_rate4(void);


void his_pre10_for_active_energy(void);
void his_pre10_for_active_energy_rate1(void);
void his_pre10_for_active_energy_rate2(void);
void his_pre10_for_active_energy_rate3(void);
void his_pre10_for_active_energy_rate4(void);
void his_pre10_reve_active_energy(void);
void his_pre10_reve_active_energy_rate1(void);
void his_pre10_reve_active_energy_rate2(void);
void his_pre10_reve_active_energy_rate3(void);
void his_pre10_reve_active_energy_rate4(void);
void his_pre10_for_reactive_energy(void);
void his_pre10_for_reactive_energy_rate1(void);
void his_pre10_for_reactive_energy_rate2(void);
void his_pre10_for_reactive_energy_rate3(void);
void his_pre10_for_reactive_energy_rate4(void);
void his_pre10_reve_reactive_energy(void);
void his_pre10_reve_reactive_energy_rate1(void);
void his_pre10_reve_reactive_energy_rate2(void);
void his_pre10_reve_reactive_energy_rate3(void);
void his_pre10_reve_reactive_energy_rate4(void);
void his_pre10_reactive_energy_QI(void);
void his_pre10_reactive_energy_QI_rate1(void);
void his_pre10_reactive_energy_QI_rate2(void);
void his_pre10_reactive_energy_QI_rate3(void);
void his_pre10_reactive_energy_QI_rate4(void);
void his_pre10_reactive_energy_QII(void);
void his_pre10_reactive_energy_QII_rate1(void);
void his_pre10_reactive_energy_QII_rate2(void);
void his_pre10_reactive_energy_QII_rate3(void);
void his_pre10_reactive_energy_QII_rate4(void);
void his_pre10_reactive_energy_QIII(void);
void his_pre10_reactive_energy_QIII_rate1(void);
void his_pre10_reactive_energy_QIII_rate2(void);
void his_pre10_reactive_energy_QIII_rate3(void);
void his_pre10_reactive_energy_QIII_rate4(void);
void his_pre10_reactive_energy_QIV(void);
void his_pre10_reactive_energy_QIV_rate1(void);
void his_pre10_reactive_energy_QIV_rate2(void);
void his_pre10_reactive_energy_QIV_rate3(void);
void his_pre10_reactive_energy_QIV_rate4(void);
void his_pre10_active_energy_two_direct_combine_total(void);
void his_pre10_active_energy_two_direct_combine_total_rate1(void);
void his_pre10_active_energy_two_direct_combine_total_rate2(void);
void his_pre10_active_energy_two_direct_combine_total_rate3(void);
void his_pre10_active_energy_two_direct_combine_total_rate4(void);



void his_pre11_for_active_energy(void);
void his_pre11_for_active_energy_rate1(void);
void his_pre11_for_active_energy_rate2(void);
void his_pre11_for_active_energy_rate3(void);
void his_pre11_for_active_energy_rate4(void);
void his_pre11_reve_active_energy(void);
void his_pre11_reve_active_energy_rate1(void);
void his_pre11_reve_active_energy_rate2(void);
void his_pre11_reve_active_energy_rate3(void);
void his_pre11_reve_active_energy_rate4(void);
void his_pre11_for_reactive_energy(void);
void his_pre11_for_reactive_energy_rate1(void);
void his_pre11_for_reactive_energy_rate2(void);
void his_pre11_for_reactive_energy_rate3(void);
void his_pre11_for_reactive_energy_rate4(void);
void his_pre11_reve_reactive_energy(void);
void his_pre11_reve_reactive_energy_rate1(void);
void his_pre11_reve_reactive_energy_rate2(void);
void his_pre11_reve_reactive_energy_rate3(void);
void his_pre11_reve_reactive_energy_rate4(void);
void his_pre11_reactive_energy_QI(void);
void his_pre11_reactive_energy_QI_rate1(void);
void his_pre11_reactive_energy_QI_rate2(void);
void his_pre11_reactive_energy_QI_rate3(void);
void his_pre11_reactive_energy_QI_rate4(void);
void his_pre11_reactive_energy_QII(void);
void his_pre11_reactive_energy_QII_rate1(void);
void his_pre11_reactive_energy_QII_rate2(void);
void his_pre11_reactive_energy_QII_rate3(void);
void his_pre11_reactive_energy_QII_rate4(void);
void his_pre11_reactive_energy_QIII(void);
void his_pre11_reactive_energy_QIII_rate1(void);
void his_pre11_reactive_energy_QIII_rate2(void);
void his_pre11_reactive_energy_QIII_rate3(void);
void his_pre11_reactive_energy_QIII_rate4(void);
void his_pre11_reactive_energy_QIV(void);
void his_pre11_reactive_energy_QIV_rate1(void);
void his_pre11_reactive_energy_QIV_rate2(void);
void his_pre11_reactive_energy_QIV_rate3(void);
void his_pre11_reactive_energy_QIV_rate4(void);
void his_pre11_active_energy_two_direct_combine_total(void);
void his_pre11_active_energy_two_direct_combine_total_rate1(void);
void his_pre11_active_energy_two_direct_combine_total_rate2(void);
void his_pre11_active_energy_two_direct_combine_total_rate3(void);
void his_pre11_active_energy_two_direct_combine_total_rate4(void);

void his_pre12_for_active_energy(void);
void his_pre12_for_active_energy_rate1(void);
void his_pre12_for_active_energy_rate2(void);
void his_pre12_for_active_energy_rate3(void);
void his_pre12_for_active_energy_rate4(void);
void his_pre12_reve_active_energy(void);
void his_pre12_reve_active_energy_rate1(void);
void his_pre12_reve_active_energy_rate2(void);
void his_pre12_reve_active_energy_rate3(void);
void his_pre12_reve_active_energy_rate4(void);
void his_pre12_for_reactive_energy(void);
void his_pre12_for_reactive_energy_rate1(void);
void his_pre12_for_reactive_energy_rate2(void);
void his_pre12_for_reactive_energy_rate3(void);
void his_pre12_for_reactive_energy_rate4(void);
void his_pre12_reve_reactive_energy(void);
void his_pre12_reve_reactive_energy_rate1(void);
void his_pre12_reve_reactive_energy_rate2(void);
void his_pre12_reve_reactive_energy_rate3(void);
void his_pre12_reve_reactive_energy_rate4(void);
void his_pre12_reactive_energy_QI(void);
void his_pre12_reactive_energy_QI_rate1(void);
void his_pre12_reactive_energy_QI_rate2(void);
void his_pre12_reactive_energy_QI_rate3(void);
void his_pre12_reactive_energy_QI_rate4(void);
void his_pre12_reactive_energy_QII(void);
void his_pre12_reactive_energy_QII_rate1(void);
void his_pre12_reactive_energy_QII_rate2(void);
void his_pre12_reactive_energy_QII_rate3(void);
void his_pre12_reactive_energy_QII_rate4(void);
void his_pre12_reactive_energy_QIII(void);
void his_pre12_reactive_energy_QIII_rate1(void);
void his_pre12_reactive_energy_QIII_rate2(void);
void his_pre12_reactive_energy_QIII_rate3(void);
void his_pre12_reactive_energy_QIII_rate4(void);
void his_pre12_reactive_energy_QIV(void);
void his_pre12_reactive_energy_QIV_rate1(void);
void his_pre12_reactive_energy_QIV_rate2(void);
void his_pre12_reactive_energy_QIV_rate3(void);
void his_pre12_reactive_energy_QIV_rate4(void);
void his_pre12_active_energy_two_direct_combine_total(void);
void his_pre12_active_energy_two_direct_combine_total_rate1(void);
void his_pre12_active_energy_two_direct_combine_total_rate2(void);
void his_pre12_active_energy_two_direct_combine_total_rate3(void);
void his_pre12_active_energy_two_direct_combine_total_rate4(void);
void energy_data_update(uint8_t forword_phase,  float_t  active_energy, float_t reactive_energy,uint8_t type);
void his_energy_update(void);

#endif
