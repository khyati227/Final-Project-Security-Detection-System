
#include "inventory.h"

void inventory_init(void)
{
    // TODO: Initialize expected inventory layout.
}

void inventory_update(const SensorSnapshot *snapshot)
{
    (void)snapshot;

    // TODO: Store committed sensor snapshot.
}

ItemID inventory_get_slot(int slot)
{
    (void)slot;

    return ITEM_EMPTY;
}

int inventory_find_item(ItemID item)
{
    (void)item;

    return -1;
}

int inventory_count_item(ItemID item)
{
    (void)item;

    return 0;
}

int inventory_get_expected_slot(ItemID item)
{
    (void)item;

    return -1;
}

bool inventory_has_duplicates(void)
{
    // TODO: Detect duplicate item IDs.
    return false;
}

bool inventory_is_correct(void)
{
    // TODO: Verify expected inventory layout.
    return false;
}

const char *inventory_get_item_name(ItemID item)
{
    switch (item) {
        case ITEM_HANDBAG:
            return "Handbag";

        case ITEM_WATCH:
            return "Watch";

        case ITEM_JEWELRY:
            return "Jewelry";

        case ITEM_EMPTY:
            return "Empty";

        default:
            return "Unknown";
    }
}
