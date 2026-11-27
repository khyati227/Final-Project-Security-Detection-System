
#include "system_state.h"
#include "sensors.h"
#include "keypad.h"
#include "security.h"
#include "inventory.h"
#include "item_tracking.h"
#include "display.h"
#include "alarm.h"

static SystemState current_state = STATE_IDLE;

void system_init(void)
{
    sensors_init();
    keypad_init();
    security_init();
    inventory_init();
    item_tracking_init();
    display_init();
    alarm_init();

    current_state = STATE_IDLE;
}

void system_update(void)
{
    // TODO: Coordinate the main system loop.
}

void system_handle_key(char key)
{
    (void)key;

    // TODO: Process keypad input.
}

void system_handle_snapshot(const SensorSnapshot *snapshot)
{
    (void)snapshot;

    // TODO: Process committed inventory changes.
}

void system_update_authorization(void)
{
    // TODO: Check authorization expiration.
}

void system_update_alarm(void)
{
    // TODO: Determine alarm outputs.
}

void system_update_display(void)
{
    // TODO: Manage LCD messages.
}

SystemState system_get_state(void)
{
    return current_state;
}
