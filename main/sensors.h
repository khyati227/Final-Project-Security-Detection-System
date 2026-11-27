#ifndef SENSORS_H
#define SENSORS_H

#include "types.h"

void sensors_init(void);

bool sensors_poll(SensorSnapshot *snapshot);

#endif