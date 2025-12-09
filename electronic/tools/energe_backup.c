#include "energy_backup.h"
#include "datalayer.h"
#include "main.h"



mtimer_handle_t hourly_energy_backup_timer;


void hourly_energy_backup_init(void)
{
    g_mtimer_info.creat(&hourly_energy_backup_timer,
                       hourly_energy_backup_callback,
                       3600000, // 1 hour
                       3600000  // 1 hour
                      );
}

/**********************************************************************
**函数原型:	
*****************************************************************/

void hourly_energy_backup_callback(void)
{

    WDT_Clear();
    three_pha_energy(1);
    save_emData(); // 存eeprom中的电能
		DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_EM_SAVEAREA_INDEX); //存入电能存储块索引

    WDT_Clear();

    log_print2(LL_ALL , "hourly energy backup saved at %2d:%2d:%2d", rTime.Hours, rTime.Minutes, rTime.Seconds);
} 
