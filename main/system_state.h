
#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include "types.h"

void system_init(void);

void system_update(void);

void system_handle_key(char key);

void system_handle_snapshot(const SensorSnapshot *snapshot);

void system_update_authorization(void);

void system_update_alarm(void);

void system_update_display(void);

SystemState system_get_state(void);

#endif
