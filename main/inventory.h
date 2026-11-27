
#ifndef INVENTORY_H
#define INVENTORY_H

#include "types.h"

void inventory_init(void);

void inventory_update(const SensorSnapshot *snapshot);

ItemID inventory_get_slot(int slot);

int inventory_find_item(ItemID item);

int inventory_count_item(ItemID item);

int inventory_get_expected_slot(ItemID item);

bool inventory_has_duplicates(void);

bool inventory_is_correct(void);

const char *inventory_get_item_name(ItemID item);

#endif
