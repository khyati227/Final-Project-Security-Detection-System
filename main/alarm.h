
#ifndef ALARM_H
#define ALARM_H

#include "types.h"

void alarm_init(void);

void alarm_set_output(const AlarmOutput *output);

void alarm_set_red_led(bool enabled);

void alarm_set_green_led(bool enabled);

void alarm_set_buzzer(bool enabled);

void alarm_all_off(void);

#endif
