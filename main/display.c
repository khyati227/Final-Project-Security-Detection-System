
#include "display.h"

void display_init(void)
{
    // TODO: Initialize I2C and LCD.
}

void display_clear(void)
{
    // TODO: Clear LCD.
}

void display_show_message(const DisplayMessage *message)
{
    (void)message;

    // TODO: Display a two-line message.
}

void display_show_inventory(const SensorSnapshot *snapshot)
{
    (void)snapshot;

    // TODO: Display confirmed inventory.
}

void display_show_pin_entry(PinType type,
                            const char *masked_pin)
{
    (void)type;
    (void)masked_pin;

    // TODO: Display PIN prompt and masked digits.
}

void display_show_item_status(const ItemRecord *item)
{
    (void)item;

    // TODO: Display individual item status.
}

void display_show_authorized(ItemID item)
{
    (void)item;

    // TODO: Display authorized removal message.
}

void display_show_alert(const ItemRecord *item)
{
    (void)item;

    // TODO: Display security alert.
}
