
#include "inventory.h"

// Private inventory storage
static SensorSnapshot current_inventory;
static bool inventory_initialized = false;

// Initialize inventory storage
void inventory_init(void)
{
    for (int i = 0; i < NUM_SLOTS; i++)
    {
        current_inventory.slots[i] = ITEM_EMPTY;
    }

    inventory_initialized = false;
}

// Save the latest committed inventory snapshot
void inventory_update(const SensorSnapshot *snapshot)
{
    if (snapshot == NULL)
    {
        return;
    }

    for (int i = 0; i < NUM_SLOTS; i++)
    {
        current_inventory.slots[i] = snapshot->slots[i];
    }

    inventory_initialized = true;
}

// Get the item in a specific zero-based slot
ItemID inventory_get_slot(int slot)
{
    if (!inventory_initialized || slot < 0 || slot >= NUM_SLOTS)
    {
        return ITEM_EMPTY;
    }

    return current_inventory.slots[slot];
}

// Find the first slot containing an item
int inventory_find_item(ItemID item)
{
    if (!inventory_initialized || item == ITEM_EMPTY)
    {
        return -1;
    }

    for (int i = 0; i < NUM_SLOTS; i++)
    {
        if (current_inventory.slots[i] == item)
        {
            return i;
        }
    }

    return -1;
}

// Count occurrences of a monitored item
int inventory_count_item(ItemID item)
{
    if (!inventory_initialized || item == ITEM_EMPTY)
    {
        return 0;
    }

    int count = 0;

    for (int i = 0; i < NUM_SLOTS; i++)
    {
        if (current_inventory.slots[i] == item)
        {
            count++;
        }
    }

    return count;
}

// Get the designated zero-based slot for an item
int inventory_get_expected_slot(ItemID item)
{
    switch (item)
    {
        case ITEM_HANDBAG:
            return 0;

        case ITEM_WATCH:
            return 1;

        case ITEM_JEWELRY:
            return 2;

        default:
            return -1;
    }
}

// Detect duplicate non-empty item IDs
bool inventory_has_duplicates(void)
{
    if (!inventory_initialized)
    {
        return false;
    }

    for (int i = 0; i < NUM_SLOTS; i++)
    {
        if (current_inventory.slots[i] == ITEM_EMPTY)
        {
            continue;
        }

        for (int j = i + 1; j < NUM_SLOTS; j++)
        {
            if (current_inventory.slots[i] == current_inventory.slots[j])
            {
                return true;
            }
        }
    }

    return false;
}

// Check whether all items are in their expected slots
bool inventory_is_correct(void)
{
    if (!inventory_initialized)
    {
        return false;
    }

    return (
        current_inventory.slots[0] == ITEM_HANDBAG &&
        current_inventory.slots[1] == ITEM_WATCH &&
        current_inventory.slots[2] == ITEM_JEWELRY
    );
}

// Return a readable item name
const char *inventory_get_item_name(ItemID item)
{
    switch (item)
    {
        case ITEM_EMPTY:
            return "Empty";

        case ITEM_HANDBAG:
            return "Handbag";

        case ITEM_WATCH:
            return "Watch";

        case ITEM_JEWELRY:
            return "Jewelry";

        default:
            return "Unknown";
    }
}
