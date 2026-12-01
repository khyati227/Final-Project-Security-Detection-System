
# Module Interfaces and Integration Contracts

## 1. Architecture Overview

| Module | Responsibility | Owner |
|--------|----------------|-------|
| config.h | Hardware and timing constants | Khyati |
| types.h | Shared structures and enumerations | Khyati |
| main.c | Application entry point | Khyati |
| system_state | Central system coordination | Khyati |
| sensors | Sensor snapshots | Boshra |
| keypad | Keypad and PIN entry | Boshra |
| security | Authentication and authorization | Boshra |
| inventory | Inventory management | Reema |
| item_tracking | Item status and alerts | Reema |
| display | LCD control | Noura |
| alarm | LED and buzzer control | Noura |

## 2. Sensors Module

Files: sensors.c, sensors.h

| Function | Purpose |
|----------|---------|
| void sensors_init(void) | Initialize sensor GPIO and Apply button |
| bool sensors_poll(SensorSnapshot *snapshot) | Return a new committed snapshot when available |

The module reads all six switches after a valid Apply event.

## 3. Keypad Module

Files: keypad.c, keypad.h

| Function | Purpose |
|----------|---------|
| void keypad_init(void) | Initialize keypad GPIO |
| char keypad_poll(void) | Return a new key event |
| void pin_entry_init(PinEntry *entry, PinType type) | Initialize PIN entry |
| bool pin_entry_add_digit(PinEntry *entry, char digit) | Add a valid digit |
| void pin_entry_backspace(PinEntry *entry) | Remove the last digit |
| void pin_entry_clear(PinEntry *entry) | Clear entered digits |
| bool pin_entry_is_complete(const PinEntry *entry) | Validate PIN length |
| void pin_entry_get_masked(const PinEntry *entry, char *masked, size_t buffer_size) | Generate masked PIN string |

The keypad module handles input and PIN buffers but does not verify credentials.

## 4. Security Module

Files: security.c, security.h

| Function | Purpose |
|----------|---------|
| void security_init(void) | Initialize security module |
| bool security_verify_access_pin(const char *pin) | Verify access PIN |
| bool security_verify_owner_pin(const char *pin) | Verify owner PIN |
| void security_update(uint64_t now_ms) | Reserved security maintenance |
| void security_authorize_item(Authorization *auth, ItemID item, uint64_t now_ms) | Create item authorization |
| bool security_is_authorized(const Authorization *auth, ItemID item, uint64_t now_ms) | Check authorization validity |
| void security_clear_authorization(Authorization *auth) | Clear authorization |
| const char *security_get_access_pin(void) | Retrieve access PIN |

The access PIN getter was added during central system integration.

Authorization expiration is coordinated by system_state, while successful authorization is consumed by item_tracking.

## 5. Inventory Module

Files: inventory.c, inventory.h

| Function | Purpose |
|----------|---------|
| void inventory_init(void) | Initialize inventory storage |
| void inventory_update(const SensorSnapshot *snapshot) | Store committed inventory |
| ItemID inventory_get_slot(int slot) | Retrieve item in a slot |
| int inventory_find_item(ItemID item) | Find the first matching slot |
| int inventory_count_item(ItemID item) | Count matching item identities |
| int inventory_get_expected_slot(ItemID item) | Retrieve expected slot |
| bool inventory_has_duplicates(void) | Detect duplicate item IDs |
| bool inventory_is_correct(void) | Validate complete inventory |
| const char *inventory_get_item_name(ItemID item) | Retrieve readable item name |

The inventory module stores inventory information without controlling alarms or authentication.

## 6. Item Tracking Module

Files: item_tracking.c, item_tracking.h

| Function | Purpose |
|----------|---------|
| void item_tracking_init(void) | Initialize individual item records |
| void item_tracking_update(Authorization *auth, uint64_t now_ms) | Evaluate item security conditions |
| const ItemRecord *item_tracking_get(ItemID item) | Retrieve read-only item record |
| bool item_tracking_has_alerts(void) | Check for latched alerts |
| bool item_tracking_has_unacknowledged_alerts(void) | Check for unacknowledged alerts |
| bool item_tracking_all_secure(void) | Check complete secure status |
| void item_tracking_acknowledge_alerts(void) | Acknowledge existing alerts |
| void item_tracking_reset_resolved_alerts(void) | Clear resolved alerts |
| bool item_tracking_replace_item(ItemID item) | Validate and resolve replacement |

The module tracks each item independently and distinguishes new violations from unchanged existing violations.

Owner authentication and replacement eligibility are enforced by system_state.

## 7. Display Module

Files: display.c, display.h

| Function | Purpose |
|----------|---------|
| void display_init(void) | Initialize I2C and LCD |
| void display_clear(void) | Clear LCD |
| void display_show_message(const DisplayMessage *message) | Display two-line message |
| void display_show_inventory(const SensorSnapshot *snapshot) | Display inventory |
| void display_show_pin_entry(PinType type, const char *masked_pin) | Display masked PIN |
| void display_show_item_status(const ItemRecord *item) | Display item status |
| void display_show_authorized(ItemID item) | Display authorization |
| void display_show_alert(const ItemRecord *item) | Display security alert |

Message selection, priority, and rotation are coordinated by system_state.

## 8. Alarm Module

Files: alarm.c, alarm.h

| Function | Purpose |
|----------|---------|
| void alarm_init(void) | Initialize LEDs and buzzer |
| void alarm_set_output(const AlarmOutput *output) | Apply combined output states |
| void alarm_set_red_led(bool enabled) | Control red LED |
| void alarm_set_green_led(bool enabled) | Control green LED |
| void alarm_set_buzzer(bool enabled) | Control buzzer |
| void alarm_all_off(void) | Disable all alarm outputs |

The alarm module applies hardware outputs without determining security violations.

## 9. System State Module

Files: system_state.c, system_state.h

| Function | Purpose |
|----------|---------|
| void system_init(void) | Initialize all modules |
| void system_update(void) | Execute recurring system operations |
| void system_handle_key(char key) | Process keypad events |
| void system_handle_snapshot(const SensorSnapshot *snapshot) | Process inventory changes and security incidents |
| void system_update_authorization(void) | Check authorization expiration |
| void system_update_alarm(void) | Determine alarm outputs |
| void system_update_display(void) | Determine LCD messages |
| SystemState system_get_state(void) | Retrieve current system state |

### Supported States

- STATE_IDLE
- STATE_ACCESS_PIN_ENTRY
- STATE_ITEM_SELECTION
- STATE_AUTHORIZED
- STATE_ALARM_ACTIVE
- STATE_ALARM_ACKNOWLEDGED
- STATE_ADMIN_PIN_ENTRY
- STATE_ADMIN_MENU
- STATE_REPLACEMENT_PENDING

### Execution Order

1. Check authorization expiration.
2. Poll and process sensor snapshots.
3. Poll and process keypad events.
4. Update alarm outputs.
5. Update LCD messages.

New security incidents are detected by comparing previous and current individual item records and sensor snapshots.

## 10. Main Application

File: main.c

The application calls system_init() once and repeatedly calls system_update() with a FreeRTOS delay.

## 11. Shared Data Types

Defined in types.h.

| Type | Purpose |
|------|---------|
| ItemID | Item identity |
| ItemStatus | Individual item security status |
| SensorSnapshot | Complete committed inventory |
| ItemRecord | Item location, status, and alert flags |
| Authorization | Active item authorization and expiration |
| SystemState | Current interaction state |
| PinType | Access or owner authentication |
| PinEntry | PIN entry buffer |
| AlarmOutput | LED and buzzer states |
| DisplayMessage | Two-line LCD message |

## 12. Shared Conventions

- Physical slots: 1 through 3.
- Software slot indices: 0 through 2.
- Missing item location: -1.
- No keypad event: '\0'.
- Invalid item record: NULL.
- Time values: milliseconds.
- PIN and LCD strings must be null-terminated.
- Hardware and timing constants are defined in config.h.
