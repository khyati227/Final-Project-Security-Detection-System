
#ifndef DISPLAY_H
#define DISPLAY_H

#include "types.h"

void display_init(void);

void display_clear(void);

void display_show_message(const DisplayMessage *message);

void display_show_inventory(const SensorSnapshot *snapshot);

void display_show_pin_entry(PinType type,
                            const char *masked_pin);

void display_show_item_status(const ItemRecord *item);

void display_show_authorized(ItemID item);

void display_show_alert(const ItemRecord *item);

#endif
