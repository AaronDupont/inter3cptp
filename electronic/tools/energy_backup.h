#ifndef _ENERGY_BACKUP_H_
#define _ENERGY_BACKUP_H_


#include "multi_timer.h"

extern mtimer_handle_t hourly_energy_backup_timer;

void hourly_energy_backup_init(void);
void hourly_energy_backup_callback(void);

#endif /* _ENERGY_BACKUP_H_ */

