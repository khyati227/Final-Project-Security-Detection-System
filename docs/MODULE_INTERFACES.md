
# Module Interfaces and Integration Contracts

## 1. Architecture Overview

The system is divided into independent modules.

| Module | Responsibility | Owner |
|--------|----------------|-------|
| config.h | Shared hardware and timing constants | Team Lead |
| types.h | Shared data structures and enums | Team Lead |
| main.c | Application entry point | Team Lead |
| system_state | Central system coordination | Team Lead |
| sensors | Sensor readings and Apply button | Bushra |
| keypad | Keypad scanning and PIN entry | Bushra |
| security | Authentication and authorization | Bushra |
| inventory | Committed inventory management | Reema |
| item_tracking | Item status and security alerts | Reema |
| display | LCD control and messages | Noura |
| alarm | LED and buzzer control | Noura |

## 2. General Development Rules

- Do not change existing function signatures independently.
- Use shared data types from types.h.
- Use hardware constants from config.h.
- Implement functions in their corresponding source files.
- Do not directly access another module's private variables.
- Use static variables for private module state.
- Do not create another app_main() function.
- Do not introduce infinite loops inside module functions.
- Avoid long blocking delays.
- Discuss interface changes with the team lead.
- Compile and test changes before pushing.

## 3. Sensors Module

Files:
- sensors.c
- sensors.h

Owner: Bushra

### sensors_init()

Initializes all six sensor GPIO inputs and the
Apply button.

### sensors_poll(snapshot)

Checks whether a new debounced Apply button event
has occurred.

Returns:
- true: A new sensor snapshot is available.
- false: No new snapshot is available.

Requirements:
- Read all six switches together.
- Decode each slot into an ItemID.
- Populate the supplied SensorSnapshot.
- Generate only one event per button press.
- Do not update the inventory directly.
- Do not control alarms or LCD messages.

## 4. Keypad Module

Files:
- keypad.c
- keypad.h

Owner: Bushra

### keypad_init()

Initializes keypad row outputs and column inputs.

### keypad_poll()

Scans the keypad and returns a newly pressed key.

Returns:
- A valid keypad character.
- '\0' when no new key is available.

A held key must not generate repeated events.

### pin_entry_init(entry, type)

Initializes an empty PIN entry structure and
sets the requested PIN type.

### pin_entry_add_digit(entry, digit)

Adds a numeric digit if the maximum PIN length
has not been reached.

Returns true if the digit was accepted.

### pin_entry_backspace(entry)

Removes the last entered digit, if one exists.

### pin_entry_clear(entry)

Clears all entered digits while retaining
the PIN type.

### pin_entry_is_complete(entry)

Returns true when the entered PIN has the
required number of digits.

### pin_entry_get_masked(entry, masked, buffer_size)

Produces a null-terminated string containing
one asterisk per entered digit.

The output must not exceed the supplied buffer size.

Example:

    Entered PIN: 123
    Masked PIN: ***

The keypad module must not directly control
the LCD or determine system state transitions.

## 5. Security Module

Files:
- security.c
- security.h

Owner: Bushra

### security_init()

Initializes authentication-related state.

### security_verify_access_pin(pin)

Returns true only when the supplied PIN is 1234.

### security_verify_owner_pin(pin)

Returns true only when the supplied PIN is 123456.

### security_update(now_ms)

Reserved for periodic security maintenance.

Automatic PIN rotation is disabled, so this
function may remain empty.

### security_authorize_item(auth, item, now_ms)

Activates authorization for one valid item.

Sets:
- active = true
- authorized_item = selected item
- expires_at_ms = now_ms + authorization timeout

### security_is_authorized(auth, item, now_ms)

Returns true only when:

- Authorization is active.
- The requested item matches the authorized item.
- The current time is before the expiration time.

This function must not consume the authorization.

### security_clear_authorization(auth)

Clears the active authorization.

Authorization must be cleared after successful
authorized removal, cancellation, or expiration.

## 6. Inventory Module

Files:
- inventory.c
- inventory.h

Owner: Reema

### inventory_init()

Initializes internal inventory storage.

The initial inventory must not be assumed secure
before a real sensor snapshot is received.

### inventory_update(snapshot)

Copies the committed sensor snapshot into
internal inventory storage.

### inventory_get_slot(slot)

Returns the ItemID stored in the requested slot.

Invalid slot indices return ITEM_EMPTY.

### inventory_find_item(item)

Returns the first slot index containing the item.

Returns -1 if the item is absent.

Duplicate detection must be performed separately.

### inventory_count_item(item)

Returns the number of slots containing the item.

### inventory_get_expected_slot(item)

Returns the expected slot index.

| Item | Expected Index |
|------|----------------|
| Handbag | 0 |
| Watch | 1 |
| Jewelry | 2 |

Invalid item IDs return -1.

### inventory_has_duplicates()

Returns true if any non-empty item ID appears
in more than one slot.

Multiple empty slots are not duplicates.

### inventory_is_correct()

Returns true only when all three items are
present in their expected slots.

### inventory_get_item_name(item)

Returns the corresponding readable item name.

The inventory module must not perform authentication,
activate alarms, or control hardware.

## 7. Item Tracking Module

Files:
- item_tracking.c
- item_tracking.h

Owner: Reema

### item_tracking_init()

Initializes one ItemRecord for each monitored item.

### item_tracking_update(auth, now_ms)

Evaluates all monitored items using the latest
committed inventory.

Responsibilities:

- Detect missing items.
- Detect authorized removals.
- Detect unauthorized removals.
- Detect misplaced items.
- Detect duplicate item IDs.
- Maintain per-item alert flags.
- Preserve acknowledged alerts.
- Detect new security violations.
- Consume valid authorization after removal.

Every item must be evaluated during each update.

An authorized item that remains outside the
system must not become unauthorized merely
because the original authorization expires.

### item_tracking_get(item)

Returns a read-only pointer to the requested
ItemRecord.

Returns NULL for an invalid item ID.

### item_tracking_has_alerts()

Returns true if any item has a latched alert.

### item_tracking_has_unacknowledged_alerts()

Returns true if any latched alert has not
been acknowledged.

### item_tracking_all_secure()

Returns true only when all monitored items
are in their expected slots and no alerts remain.

### item_tracking_acknowledge_alerts()

Marks all currently latched alerts as acknowledged.

Must not clear the underlying alerts.

### item_tracking_reset_resolved_alerts()

Clears alerts only for items that are currently
in their expected slots without duplication.

Unresolved alerts must remain active.

### item_tracking_replace_item(item)

Verifies that the selected replacement is in
its expected slot and is not duplicated.

Returns true if replacement is accepted.

Only the selected item's alert may be cleared.

The system_state module must authenticate the
owner before calling this function.

## 8. Display Module

Files:
- display.c
- display.h

Owner: Noura

### display_init()

Initializes the I2C interface and LCD.

### display_clear()

Clears the LCD.

### display_show_message(message)

Displays the two lines contained in DisplayMessage.

Each line must fit within 16 characters.

### display_show_inventory(snapshot)

Displays the committed inventory.

Example:

    Inventory:
    1:H 2:W 3:J

### display_show_pin_entry(type, masked_pin)

Displays the appropriate PIN prompt and
the masked PIN string.

Example:

    Enter PIN:
    ***

### display_show_item_status(item)

Displays the selected item's current status.

### display_show_authorized(item)

Displays the authorized removal message.

Example:

    Access Granted
    Remove Handbag

### display_show_alert(item)

Displays the selected item's security violation.

Example:

    SECURITY ALERT
    Handbag Missing

Display functions must not determine security
states or change inventory data.

Avoid repeatedly clearing and redrawing
unchanged messages to prevent flickering.

Message rotation is coordinated by system_state.

## 9. Alarm Module

Files:
- alarm.c
- alarm.h

Owner: Noura

### alarm_init()

Initializes LED GPIO outputs and buzzer PWM.

All outputs should initially be disabled.

### alarm_set_output(output)

Applies the requested red LED, green LED,
and buzzer states from AlarmOutput.

### alarm_set_red_led(enabled)

Turns the red LED on or off.

### alarm_set_green_led(enabled)

Turns the green LED on or off.

### alarm_set_buzzer(enabled)

Starts or stops the buzzer PWM output.

### alarm_all_off()

Disables both LEDs and the buzzer.

The alarm module must not determine when
a security violation has occurred.

It only applies the requested hardware outputs.

## 10. System State Module

Files:
- system_state.c
- system_state.h

Owner: Team Lead

### system_init()

Initializes all modules and prepares the
central system state.

### system_update()

Coordinates the recurring system loop.

Responsibilities:

- Check authorization expiration.
- Poll the keypad.
- Process new key events.
- Poll sensors.
- Process new sensor snapshots.
- Update alarm outputs.
- Update LCD messages.

### system_handle_key(key)

Processes keypad events according to the
current interaction state.

Handles authentication, item selection,
acknowledgment, cancellation, and admin menus.

### system_handle_snapshot(snapshot)

Updates inventory and evaluates all item
security conditions.

### system_update_authorization()

Checks authorization expiration using
monotonic system time.

### system_update_alarm()

Determines the correct alarm outputs from
the current item records and alert flags.

### system_update_display()

Determines the appropriate LCD message.

Coordinates message priority and timed
rotation when multiple alerts exist.

### system_get_state()

Returns the current system interaction state.

Security alerts must remain independent of
the current keypad or menu interaction state.

## 11. Main Application

File:
- main.c

Owner: Team Lead

Responsibilities:

- Call system_init() once.
- Call system_update() continuously.
- Delay between iterations using FreeRTOS.
- Use SYSTEM_LOOP_DELAY_MS from config.h.

No individual hardware or security logic
should be implemented directly in main.c.

## 12. Shared Data Conventions

- Physical slots: 1 through 3.
- Software slot indices: 0 through 2.
- Missing item location: -1.
- No keypad event: '\0'.
- Invalid item record pointer: NULL.
- Time values: milliseconds.
- Authorization timeout: 30000 milliseconds.
- System loop delay: 20 milliseconds.
- LCD message interval: 2000 milliseconds.

PIN strings must always be null-terminated.

SensorSnapshot represents committed inventory,
not intermediate switch positions.

## 13. Integration Rules

- Sensors provide snapshots to system_state.
- Keypad provides key events to system_state.
- System_state coordinates authentication.
- Inventory stores committed sensor information.
- Item_tracking evaluates security conditions.
- System_state determines display and alarm outputs.
- Display and alarm modules control hardware only.

Modules must not independently duplicate
central system decisions.
