
#include "item_tracking.h"
#include "inventory.h"
#include "security.h"
#include <stddef.h>

// Private item records
static ItemRecord item_records[NUM_ITEMS];

// Track whether initial inventory has been received
static bool first_update = false;

// Previous inventory state
static int previous_count[NUM_ITEMS];
static bool previous_violation[NUM_ITEMS];
static ItemStatus previous_violation_status[NUM_ITEMS];
static int previous_violation_location[NUM_ITEMS];

// Convert item ID to array index
static int item_to_index(ItemID item)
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

// Get a signature representing the slots containing an item
static int get_item_location_signature(ItemID item)
{
    int signature = 0;

    for (int i = 0; i < NUM_SLOTS; i++)
    {
        if (inventory_get_slot(i) == item)
        {
            signature |= (1 << i);
        }
    }

    return signature;
}

// Initialize item tracking
void item_tracking_init(void)
{
    first_update = false;

    for (int i = 0; i < NUM_ITEMS; i++)
    {
        ItemID item = (ItemID)(i + 1);

        item_records[i].id = item;
        item_records[i].expected_slot =
            inventory_get_expected_slot(item);

        item_records[i].current_slot = -1;
        item_records[i].status = ITEM_SECURE;

        item_records[i].alert_latched = false;
        item_records[i].alert_acknowledged = false;

        previous_count[i] = 0;
        previous_violation[i] = false;
        previous_violation_status[i] = ITEM_SECURE;
        previous_violation_location[i] = -1;
    }
}

// Evaluate a committed inventory snapshot
void item_tracking_update(Authorization *auth, uint64_t now_ms)
{
    // First committed snapshot
    if (!first_update)
    {
        for (int i = 0; i < NUM_ITEMS; i++)
        {
            ItemRecord *record = &item_records[i];

            ItemID item = record->id;
            int count = inventory_count_item(item);
            int slot = inventory_find_item(item);

            previous_count[i] = count;

            if (count > 1)
            {
                record->status = ITEM_DUPLICATE;
                record->current_slot = slot;
            }
            else if (count == 1)
            {
                record->current_slot = slot;

                if (slot == record->expected_slot)
                {
                    record->status = ITEM_SECURE;
                }
                else
                {
                    record->status = ITEM_MISPLACED;
                }
            }
            else
            {
                record->status = ITEM_UNAUTHORIZED_OUT;
                record->current_slot = -1;
            }

            bool violation =
                record->status == ITEM_UNAUTHORIZED_OUT ||
                record->status == ITEM_MISPLACED ||
                record->status == ITEM_DUPLICATE;

            if (violation)
            {
                record->alert_latched = true;
                record->alert_acknowledged = false;

                previous_violation[i] = true;
                previous_violation_status[i] = record->status;

                previous_violation_location[i] =
                    record->status == ITEM_DUPLICATE ?
                    get_item_location_signature(item) : slot;
            }
        }

        first_update = true;
        return;
    }

    // Evaluate all monitored items
    for (int i = 0; i < NUM_ITEMS; i++)
    {
        ItemRecord *record = &item_records[i];

        ItemID item = record->id;

        int count = inventory_count_item(item);
        int slot = inventory_find_item(item);

        bool newly_absent =
            previous_count[i] > 0 && count == 0;

        // Determine physical item status
        if (count > 1)
        {
            record->status = ITEM_DUPLICATE;
            record->current_slot = slot;
        }
        else if (count == 1)
        {
            record->current_slot = slot;

            if (slot == record->expected_slot)
            {
                record->status = ITEM_SECURE;
            }
            else
            {
                record->status = ITEM_MISPLACED;
            }
        }
        else
        {
            record->current_slot = -1;

            if (newly_absent)
            {
                // Check authorization at removal time
                if (auth != NULL &&
                    security_is_authorized(auth, item, now_ms))
                {
                    record->status = ITEM_AUTHORIZED_OUT;

                    // Consume authorization after removal
                    security_clear_authorization(auth);
                }
                else
                {
                    record->status = ITEM_UNAUTHORIZED_OUT;
                }
            }
            else if (record->status != ITEM_AUTHORIZED_OUT &&
                     record->status != ITEM_UNAUTHORIZED_OUT)
            {
                record->status = ITEM_UNAUTHORIZED_OUT;
            }
        }

        // Identify security violations
        bool violation =
            record->status == ITEM_UNAUTHORIZED_OUT ||
            record->status == ITEM_MISPLACED ||
            record->status == ITEM_DUPLICATE;

        int violation_location =
            record->status == ITEM_DUPLICATE ?
            get_item_location_signature(item) :
            record->current_slot;

        if (violation)
        {
            bool new_incident =
                !previous_violation[i] ||
                previous_violation_status[i] != record->status ||
                previous_violation_location[i] != violation_location;

            if (new_incident)
            {
                record->alert_latched = true;
                record->alert_acknowledged = false;
            }
        }

        // Save previous violation state
        previous_violation[i] = violation;

        if (violation)
        {
            previous_violation_status[i] = record->status;
            previous_violation_location[i] = violation_location;
        }

        previous_count[i] = count;
    }
}

// Return read-only item record
const ItemRecord *item_tracking_get(ItemID item)
{
    int index = item_to_index(item);

    if (index < 0)
    {
        return NULL;
    }

    return &item_records[index];
}

// Check whether any alert is active
bool item_tracking_has_alerts(void)
{
    for (int i = 0; i < NUM_ITEMS; i++)
    {
        if (item_records[i].alert_latched)
        {
            return true;
        }
    }

    return false;
}

// Check for unacknowledged alerts
bool item_tracking_has_unacknowledged_alerts(void)
{
    for (int i = 0; i < NUM_ITEMS; i++)
    {
        if (item_records[i].alert_latched &&
            !item_records[i].alert_acknowledged)
        {
            return true;
        }
    }

    return false;
}

// Check whether all items are secure
bool item_tracking_all_secure(void)
{
    return first_update &&
           inventory_is_correct() &&
           !item_tracking_has_alerts();
}

// Acknowledge alerts without clearing them
void item_tracking_acknowledge_alerts(void)
{
    for (int i = 0; i < NUM_ITEMS; i++)
    {
        if (item_records[i].alert_latched)
        {
            item_records[i].alert_acknowledged = true;
        }
    }
}

// Reset only alerts belonging to resolved items
void item_tracking_reset_resolved_alerts(void)
{
    if (!first_update)
    {
        return;
    }

    for (int i = 0; i < NUM_ITEMS; i++)
    {
        ItemRecord *record = &item_records[i];

        ItemID item = record->id;

        if (inventory_count_item(item) == 1 &&
            inventory_find_item(item) == record->expected_slot)
        {
            record->status = ITEM_SECURE;
            record->current_slot = record->expected_slot;

            record->alert_latched = false;
            record->alert_acknowledged = false;

            previous_violation[i] = false;
            previous_violation_status[i] = ITEM_SECURE;
            previous_violation_location[i] = -1;
        }
    }
}

// Validate and clear a selected replacement
bool item_tracking_replace_item(ItemID item)
{
    int index = item_to_index(item);

    if (index < 0 || !first_update)
    {
        return false;
    }

    int count = inventory_count_item(item);
    int slot = inventory_find_item(item);

    // Item must appear exactly once in its expected slot
    if (count != 1 ||
        slot != item_records[index].expected_slot)
    {
        return false;
    }

    ItemRecord *record = &item_records[index];

    record->status = ITEM_SECURE;
    record->current_slot = slot;

    record->alert_latched = false;
    record->alert_acknowledged = false;

    previous_count[index] = 1;
    previous_violation[index] = false;
    previous_violation_status[index] = ITEM_SECURE;
    previous_violation_location[index] = -1;

    return true;
}
