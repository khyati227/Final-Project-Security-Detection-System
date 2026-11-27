
#ifndef ITEM_TRACKING_H
#define ITEM_TRACKING_H

#include "types.h"

void item_tracking_init(void);

void item_tracking_update(Authorization *auth,
                          uint64_t now_ms);

const ItemRecord *item_tracking_get(ItemID item);

bool item_tracking_has_alerts(void);

bool item_tracking_has_unacknowledged_alerts(void);

bool item_tracking_all_secure(void);

void item_tracking_acknowledge_alerts(void);

void item_tracking_reset_resolved_alerts(void);

bool item_tracking_replace_item(ItemID item);

#endif
