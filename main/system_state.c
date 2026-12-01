
#include "system_state.h"

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#include "esp_timer.h"

#include "config.h"
#include "types.h"
#include "sensors.h"
#include "keypad.h"
#include "security.h"
#include "inventory.h"
#include "item_tracking.h"
#include "display.h"
#include "alarm.h"

/* =========================================================
 * SYSTEM VARIABLES
 * ========================================================= */

static SystemState current_state = STATE_IDLE;

static SensorSnapshot current_snapshot;
static Authorization authorization;
static PinEntry pin_entry;

static bool inventory_initialized = false;
static bool owner_authenticated = false;
static bool inventory_view_active = false;

static ItemID selected_item = ITEM_EMPTY;
static ItemID replacement_item = ITEM_EMPTY;

static bool replacement_snapshot_received = false;

static uint64_t last_rotation_ms = 0;
static int alert_display_index = 0;

static DisplayMessage temporary_message;
static uint64_t temporary_message_until = 0;

static DisplayMessage last_displayed_message;
static bool display_initialized = false;

#define TEMP_MESSAGE_DURATION_MS 2000

/* =========================================================
 * PRIVATE HELPER FUNCTIONS
 * ========================================================= */

static uint64_t get_time_ms(void)
{
    return (uint64_t)esp_timer_get_time() / 1000;
}

static bool valid_item(ItemID item)
{
    return item == ITEM_HANDBAG ||
           item == ITEM_WATCH ||
           item == ITEM_JEWELRY;
}

static ItemID key_to_item(char key)
{
    switch (key) {
        case '1':
            return ITEM_HANDBAG;

        case '2':
            return ITEM_WATCH;

        case '3':
            return ITEM_JEWELRY;

        default:
            return ITEM_EMPTY;
    }
}

static bool is_digit(char key)
{
    return key >= '0' && key <= '9';
}

static void invalidate_display_cache(void)
{
    display_initialized = false;
}

static void show_message(const char *line1, const char *line2)
{
    DisplayMessage message = {0};

    snprintf(message.line1,
             sizeof(message.line1),
             "%s",
             line1 != NULL ? line1 : "");

    snprintf(message.line2,
             sizeof(message.line2),
             "%s",
             line2 != NULL ? line2 : "");

    /*
     * Avoid continuously rewriting the LCD when the
     * displayed message has not changed.
     */
    if (!display_initialized ||
        strcmp(message.line1,
               last_displayed_message.line1) != 0 ||
        strcmp(message.line2,
               last_displayed_message.line2) != 0) {

        display_show_message(&message);

        last_displayed_message = message;
        display_initialized = true;
    }
}

static void clear_temporary_message(void)
{
    temporary_message_until = 0;
}

static void set_temporary_message(const char *line1,
                                  const char *line2)
{
    memset(&temporary_message, 0,
           sizeof(temporary_message));

    snprintf(temporary_message.line1,
             sizeof(temporary_message.line1),
             "%s",
             line1 != NULL ? line1 : "");

    snprintf(temporary_message.line2,
             sizeof(temporary_message.line2),
             "%s",
             line2 != NULL ? line2 : "");

    temporary_message_until =
        get_time_ms() + TEMP_MESSAGE_DURATION_MS;
}

static bool temporary_message_active(void)
{
    return get_time_ms() < temporary_message_until;
}

static bool authorization_active(void)
{
    return authorization.active &&
           get_time_ms() < authorization.expires_at_ms;
}

static bool is_menu_state(void)
{
    switch (current_state) {

        case STATE_ACCESS_PIN_ENTRY:
        case STATE_ITEM_SELECTION:
        case STATE_ADMIN_PIN_ENTRY:
        case STATE_ADMIN_MENU:
        case STATE_REPLACEMENT_PENDING:
            return true;

        default:
            return false;
    }
}

/* =========================================================
 * BASE STATE MANAGEMENT
 * ========================================================= */

static void update_base_state(void)
{
    /*
     * Security monitoring continues during menus.
     * However, an existing menu is not automatically
     * destroyed by an ordinary inventory update.
     */
    if (is_menu_state()) {
        return;
    }

    if (item_tracking_has_unacknowledged_alerts()) {

        current_state = STATE_ALARM_ACTIVE;

    } else if (item_tracking_has_alerts()) {

        current_state = STATE_ALARM_ACKNOWLEDGED;

    } else if (authorization_active()) {

        current_state = STATE_AUTHORIZED;

    } else {

        current_state = STATE_IDLE;
    }
}

static void return_to_base_state(void)
{
    owner_authenticated = false;

    selected_item = ITEM_EMPTY;
    replacement_item = ITEM_EMPTY;

    replacement_snapshot_received = false;
    inventory_view_active = false;

    pin_entry_clear(&pin_entry);

    current_state = STATE_IDLE;

    update_base_state();
}

static void cancel_current_operation(void)
{
    security_clear_authorization(&authorization);

    return_to_base_state();

    set_temporary_message(
        "Canceled",
        "Returning..."
    );
}

/* =========================================================
 * PIN ENTRY
 * ========================================================= */

static void begin_access_pin_entry(void)
{
    clear_temporary_message();

    security_clear_authorization(&authorization);

    owner_authenticated = false;
    inventory_view_active = false;
    selected_item = ITEM_EMPTY;

    pin_entry_init(&pin_entry, PIN_TYPE_ACCESS);

    current_state = STATE_ACCESS_PIN_ENTRY;
}

static void begin_owner_pin_entry(void)
{
    clear_temporary_message();

    security_clear_authorization(&authorization);

    owner_authenticated = false;
    inventory_view_active = false;

    pin_entry_init(&pin_entry, PIN_TYPE_OWNER);

    current_state = STATE_ADMIN_PIN_ENTRY;
}

static void handle_pin_key(char key)
{
    if (is_digit(key)) {

        if (!pin_entry_add_digit(&pin_entry, key)) {

            set_temporary_message(
                "PIN Limit",
                "Use * to Delete"
            );
        }

        return;
    }

    if (key == '*') {

        pin_entry_backspace(&pin_entry);

        return;
    }

    if (key == 'B') {

        cancel_current_operation();

        return;
    }

    if (key != '#') {
        return;
    }

    if (!pin_entry_is_complete(&pin_entry)) {

        set_temporary_message(
            "PIN Incomplete",
            "Enter All Digits"
        );

        return;
    }

    bool authenticated = false;

    if (current_state == STATE_ACCESS_PIN_ENTRY) {

        authenticated =
            security_verify_access_pin(pin_entry.digits);

        pin_entry_clear(&pin_entry);

        if (authenticated) {

            selected_item = ITEM_EMPTY;

            current_state = STATE_ITEM_SELECTION;

            set_temporary_message(
                "PIN Accepted",
                "Select Item"
            );

        } else {

            set_temporary_message(
                "Incorrect PIN",
                "Try Again"
            );
        }

    } else if (current_state == STATE_ADMIN_PIN_ENTRY) {

        authenticated =
            security_verify_owner_pin(pin_entry.digits);

        pin_entry_clear(&pin_entry);

        if (authenticated) {

            owner_authenticated = true;

            current_state = STATE_ADMIN_MENU;

            set_temporary_message(
                "Owner Access",
                "Access Granted"
            );

        } else {

            owner_authenticated = false;

            set_temporary_message(
                "Incorrect PIN",
                "Try Again"
            );
        }
    }
}

/* =========================================================
 * ITEM AUTHORIZATION
 * ========================================================= */

static bool item_eligible_for_authorization(ItemID item)
{
    if (!valid_item(item)) {
        return false;
    }

    const ItemRecord *record =
        item_tracking_get(item);

    if (record == NULL) {
        return false;
    }

    /*
     * Only a correctly positioned, secure item
     * without an unresolved alert can be authorized.
     */
    return record->status == ITEM_SECURE &&
           !record->alert_latched &&
           record->current_slot ==
           record->expected_slot;
}

static void handle_item_selection(char key)
{
    if (key == 'B') {

        cancel_current_operation();

        return;
    }

    if (key == '*') {

        selected_item = ITEM_EMPTY;

        return;
    }

    ItemID item = key_to_item(key);

    if (valid_item(item)) {

        selected_item = item;

        return;
    }

    if (key != '#') {
        return;
    }

    if (!valid_item(selected_item)) {

        set_temporary_message(
            "Select Item",
            "1:H 2:W 3:J"
        );

        return;
    }

    if (!item_eligible_for_authorization(selected_item)) {

        set_temporary_message(
            "Access Denied",
            "Item Not Secure"
        );

        selected_item = ITEM_EMPTY;

        return;
    }

    security_authorize_item(
        &authorization,
        selected_item,
        get_time_ms()
    );

    if (!authorization.active) {

        set_temporary_message(
            "Access Denied",
            "Try Again"
        );

        return;
    }

    current_state = STATE_AUTHORIZED;

    selected_item = ITEM_EMPTY;

    clear_temporary_message();
}

/* =========================================================
 * ADMINISTRATIVE FUNCTIONS
 * ========================================================= */

static void reset_resolved_alerts(void)
{
    if (!owner_authenticated) {
        return;
    }

    item_tracking_reset_resolved_alerts();

    if (item_tracking_has_alerts()) {

        set_temporary_message(
            "Reset Incomplete",
            "Alerts Remain"
        );

    } else {

        set_temporary_message(
            "Alerts Reset",
            "Check Inventory"
        );
    }
}

static void view_access_pin(void)
{
    if (!owner_authenticated) {
        return;
    }

    const char *access_pin =
        security_get_access_pin();

    /*
     * Display only after successful owner authentication.
     * Never print credentials to the serial monitor.
     */
    set_temporary_message(
        "Access PIN",
        access_pin
    );
}

static void begin_replacement(void)
{
    if (!owner_authenticated) {
        return;
    }

    replacement_item = ITEM_EMPTY;

    replacement_snapshot_received = false;

    current_state = STATE_REPLACEMENT_PENDING;

    clear_temporary_message();
}

static void handle_admin_menu(char key)
{
    if (!owner_authenticated) {

        return_to_base_state();

        return;
    }

    switch (key) {

        case '1':
            reset_resolved_alerts();
            break;

        case '2':
            begin_replacement();
            break;

        case '3':
            view_access_pin();
            break;

        case 'B':
            return_to_base_state();
            break;

        default:
            break;
    }
}

/* =========================================================
 * ITEM REPLACEMENT
 * ========================================================= */

static bool item_eligible_for_replacement(ItemID item)
{
    if (!valid_item(item)) {
        return false;
    }

    const ItemRecord *record =
        item_tracking_get(item);

    if (record == NULL) {
        return false;
    }

    /*
     * A replacement must correspond to a previously
     * missing, unauthorized item with a retained alert.
     */
    return record->alert_latched &&
           record->status == ITEM_UNAUTHORIZED_OUT &&
           inventory_count_item(item) == 0;
}

static void confirm_replacement(void)
{
    if (!owner_authenticated ||
        !valid_item(replacement_item)) {

        return;
    }

    if (!replacement_snapshot_received) {

        set_temporary_message(
            "Press APPLY",
            "Before Confirm"
        );

        return;
    }

    int expected_slot =
        inventory_get_expected_slot(replacement_item);

    if (expected_slot < 0 ||
        expected_slot >= NUM_SLOTS) {

        set_temporary_message(
            "Replace Failed",
            "Invalid Slot"
        );

        return;
    }

    /*
     * The replacement must appear exactly once
     * and must be placed in its designated slot.
     */
    if (inventory_get_slot(expected_slot) !=
            replacement_item ||
        inventory_count_item(replacement_item) != 1) {

        set_temporary_message(
            "Replace Failed",
            "Check Item Slot"
        );

        return;
    }

    bool replaced =
        item_tracking_replace_item(replacement_item);

    if (replaced) {

        replacement_item = ITEM_EMPTY;

        replacement_snapshot_received = false;

        current_state = STATE_ADMIN_MENU;

        set_temporary_message(
            "Item Replaced",
            "Confirmed"
        );

    } else {

        set_temporary_message(
            "Replace Failed",
            "Check Inventory"
        );
    }
}

static void handle_replacement_key(char key)
{
    if (!owner_authenticated) {

        return_to_base_state();

        return;
    }

    if (key == 'B') {

        replacement_item = ITEM_EMPTY;

        replacement_snapshot_received = false;

        current_state = STATE_ADMIN_MENU;

        set_temporary_message(
            "Canceled",
            "Admin Menu"
        );

        return;
    }

    if (key == '*') {

        replacement_item = ITEM_EMPTY;

        replacement_snapshot_received = false;

        return;
    }

    ItemID item = key_to_item(key);

    if (valid_item(item)) {

        if (!item_eligible_for_replacement(item)) {

            replacement_item = ITEM_EMPTY;

            replacement_snapshot_received = false;

            set_temporary_message(
                "Replace Denied",
                "Item Not Lost"
            );

            return;
        }

        replacement_item = item;

        replacement_snapshot_received = false;

        return;
    }

    if (key == '#') {

        if (!valid_item(replacement_item)) {

            set_temporary_message(
                "Replace Item",
                "1:H 2:W 3:J"
            );

            return;
        }

        confirm_replacement();
    }
}

/* =========================================================
 * ALARM ACKNOWLEDGMENT
 * ========================================================= */

static void acknowledge_alarms(void)
{
    if (!item_tracking_has_alerts()) {

        set_temporary_message(
            "No Active Alerts",
            ""
        );

        return;
    }

    item_tracking_acknowledge_alerts();

    update_base_state();

    set_temporary_message(
        "Alarm Silenced",
        "Alerts Retained"
    );
}

/* =========================================================
 * PUBLIC: SYSTEM INITIALIZATION
 * ========================================================= */

void system_init(void)
{
    sensors_init();
    keypad_init();
    security_init();

    inventory_init();
    item_tracking_init();

    display_init();
    alarm_init();

    memset(&current_snapshot, 0,
           sizeof(current_snapshot));

    memset(&last_displayed_message, 0,
           sizeof(last_displayed_message));

    security_clear_authorization(&authorization);

    pin_entry_init(&pin_entry, PIN_TYPE_ACCESS);

    inventory_initialized = false;
    owner_authenticated = false;
    inventory_view_active = false;

    selected_item = ITEM_EMPTY;
    replacement_item = ITEM_EMPTY;

    replacement_snapshot_received = false;

    temporary_message_until = 0;

    last_rotation_ms = get_time_ms();

    alert_display_index = 0;

    display_initialized = false;

    current_state = STATE_IDLE;

    /*
     * Never indicate that the system is secure before
     * receiving and validating its first snapshot.
     */
    alarm_all_off();

    show_message(
        "System Starting",
        "Press APPLY"
    );

    printf("System initialized.\n");
    printf("Waiting for initial inventory snapshot.\n");
}

/* =========================================================
 * PUBLIC: SENSOR SNAPSHOT HANDLING
 * ========================================================= */

void system_handle_snapshot(
    const SensorSnapshot *snapshot)
{
    if (snapshot == NULL) {
        return;
    }

    ItemRecord previous_records[NUM_ITEMS];
    SensorSnapshot previous_snapshot = current_snapshot;

    bool was_initialized = inventory_initialized;
    bool new_security_incident = false;

    /*
     * Preserve each item's state before processing
     * the new sensor snapshot.
     */
    for (int i = 0; i < NUM_ITEMS; i++) {

        const ItemRecord *record =
            item_tracking_get((ItemID)(i + 1));

        previous_records[i] = *record;
    }

    current_snapshot = *snapshot;

    inventory_update(snapshot);

    item_tracking_update(
        &authorization,
        get_time_ms()
    );

    /*
     * Detect new security incidents individually,
     * even when another alarm is already active.
     */
    for (int i = 0; i < NUM_ITEMS; i++) {

        ItemID item = (ItemID)(i + 1);

        const ItemRecord *record =
            item_tracking_get(item);

        const ItemRecord *previous =
            &previous_records[i];

        bool current_violation =
            record->status == ITEM_UNAUTHORIZED_OUT ||
            record->status == ITEM_MISPLACED ||
            record->status == ITEM_DUPLICATE;

        bool location_changed = false;

        for (int slot = 0; slot < NUM_SLOTS; slot++) {

            bool previously_present =
                previous_snapshot.slots[slot] == item;

            bool currently_present =
                snapshot->slots[slot] == item;

            if (previously_present != currently_present) {
                location_changed = true;
            }
        }

        if (current_violation &&
            record->alert_latched &&
            !record->alert_acknowledged) {

            if (!was_initialized ||
                !previous->alert_latched ||
                previous->alert_acknowledged ||
                previous->status != record->status ||
                previous->current_slot != record->current_slot ||
                location_changed) {

                new_security_incident = true;
            }
        }
    }

    if (!inventory_initialized) {

        inventory_initialized = true;

        printf("Initial inventory validated.\n");
    }

    if (current_state == STATE_REPLACEMENT_PENDING &&
        valid_item(replacement_item)) {

        replacement_snapshot_received = true;
    }

    /*
     * Interrupt menus whenever a new security
     * incident occurs, regardless of existing alarms.
     */
    if (new_security_incident) {
     

        clear_temporary_message();

        inventory_view_active = false;

        owner_authenticated = false;

        selected_item = ITEM_EMPTY;
        replacement_item = ITEM_EMPTY;

        replacement_snapshot_received = false;

        pin_entry_clear(&pin_entry);

        security_clear_authorization(&authorization);

        current_state = STATE_ALARM_ACTIVE;

        alert_display_index = 0;

        last_rotation_ms = get_time_ms();

        return;
    }

    update_base_state();
}

/* =========================================================
 * PUBLIC: KEYPAD EVENT HANDLING
 * ========================================================= */

void system_handle_key(char key)
{
    if (key == '\0') {
        return;
    }

    /*
     * No access or administrative operations before
     * the initial inventory snapshot.
     */
    if (!inventory_initialized) {

        set_temporary_message(
            "System Starting",
            "Press APPLY"
        );

        return;
    }

    /*
     * A new key dismisses temporary feedback.
     */
    clear_temporary_message();

    /*
     * Alarm acknowledgment remains available in
     * every interactive state.
     */
    if (key == 'C') {

        acknowledge_alarms();

        return;
    }

    switch (current_state) {

        case STATE_ACCESS_PIN_ENTRY:
        case STATE_ADMIN_PIN_ENTRY:

            handle_pin_key(key);

            break;

        case STATE_ITEM_SELECTION:

            handle_item_selection(key);

            break;

        case STATE_ADMIN_MENU:

            handle_admin_menu(key);

            break;

        case STATE_REPLACEMENT_PENDING:

            handle_replacement_key(key);

            break;

        case STATE_IDLE:
        case STATE_AUTHORIZED:
        case STATE_ALARM_ACTIVE:
        case STATE_ALARM_ACKNOWLEDGED:

            switch (key) {

                case 'A':

                    begin_access_pin_entry();

                    break;

                case 'B':

                    if (authorization.active) {

                        cancel_current_operation();

                    } else {

                        inventory_view_active =
                            !inventory_view_active;
                    }

                    break;

                case 'D':

                    begin_owner_pin_entry();

                    break;

                case '*':

                    if (authorization.active) {

                        cancel_current_operation();
                    }

                    break;

                default:

                    break;
            }

            break;

        default:

            return_to_base_state();

            break;
    }
}

/* =========================================================
 * PUBLIC: AUTHORIZATION EXPIRATION
 * ========================================================= */

void system_update_authorization(void)
{
    uint64_t now_ms = get_time_ms();

    security_update(now_ms);

    if (authorization.active &&
        now_ms >= authorization.expires_at_ms) {

        security_clear_authorization(&authorization);

        /*
         * Expiration only cancels an unused permission.
         * Previously authorized-out items are managed
         * independently by item tracking.
         */
        if (current_state == STATE_AUTHORIZED) {

            current_state = STATE_IDLE;

            update_base_state();

            set_temporary_message(
                "Access Expired",
                "Press A to Retry"
            );
        }
    }
}

/* =========================================================
 * PUBLIC: ALARM OUTPUT CONTROL
 * ========================================================= */

void system_update_alarm(void)
{
    AlarmOutput output = {0};

    if (!inventory_initialized) {

        alarm_set_output(&output);

        return;
    }

    bool has_alerts =
        item_tracking_has_alerts();

    bool has_unacknowledged =
        item_tracking_has_unacknowledged_alerts();

    output.red_led = has_alerts;

    output.buzzer = has_unacknowledged;

    output.green_led =
        !has_alerts &&
        item_tracking_all_secure();

    alarm_set_output(&output);
}

/* =========================================================
 * PRIVATE: LCD DISPLAY HELPERS
 * ========================================================= */

static void show_pin_prompt(void)
{
    char masked[OWNER_PIN_LENGTH + 1];

    pin_entry_get_masked(
        &pin_entry,
        masked,
        sizeof(masked)
    );

    char line2[LCD_COLS + 1] = {0};

    int required_length =
        pin_entry.type == PIN_TYPE_OWNER ?
        OWNER_PIN_LENGTH :
        ACCESS_PIN_LENGTH;

    for (int i = 0; i < required_length; i++) {

        line2[i] =
            i < (int)strlen(masked) ?
            '*' : '_';
    }

    line2[required_length] = '\0';

    show_message(
        pin_entry.type == PIN_TYPE_OWNER ?
        "Owner PIN:" :
        "Enter PIN:",
        line2
    );
}

static void show_item_selection(void)
{
    if (!valid_item(selected_item)) {

        show_message(
            "Select Item",
            "1:H 2:W 3:J"
        );

        return;
    }

    show_message(
        inventory_get_item_name(selected_item),
        "#:OK *:Change"
    );
}

static void show_replacement_prompt(void)
{
    if (!valid_item(replacement_item)) {

        show_message(
            "Replace Item",
            "1:H 2:W 3:J"
        );

        return;
    }

    if (!replacement_snapshot_received) {

        show_message(
            inventory_get_item_name(replacement_item),
            "APPLY Then #"
        );

    } else {

        show_message(
            inventory_get_item_name(replacement_item),
            "#:Confirm"
        );
    }
}

static void show_authorization_status(void)
{
    uint64_t now_ms = get_time_ms();

    if (!authorization.active ||
        now_ms >= authorization.expires_at_ms) {

        return;
    }

    uint64_t remaining_ms =
        authorization.expires_at_ms - now_ms;

    unsigned int remaining_seconds =
        (unsigned int)((remaining_ms + 999) / 1000);

    char line2[LCD_COLS + 1];

    snprintf(
        line2,
        sizeof(line2),
        "%s %us",
        inventory_get_item_name(
            authorization.authorized_item),
        remaining_seconds
    );

    show_message(
        "Access Granted",
        line2
    );
}

static void show_rotating_alert(void)
{
    const ItemRecord *alerts[NUM_ITEMS];

    int alert_count = 0;

    bool prioritize_unacknowledged =
        item_tracking_has_unacknowledged_alerts();

    for (int id = ITEM_HANDBAG;
         id <= ITEM_JEWELRY;
         id++) {

        const ItemRecord *record =
            item_tracking_get((ItemID)id);

        if (record == NULL ||
            !record->alert_latched) {

            continue;
        }

        if (prioritize_unacknowledged &&
            record->alert_acknowledged) {

            continue;
        }

        alerts[alert_count++] = record;
    }

    if (alert_count == 0) {
        return;
    }

    uint64_t now_ms = get_time_ms();

    if (now_ms - last_rotation_ms >=
        LCD_MESSAGE_INTERVAL_MS) {

        alert_display_index++;

        last_rotation_ms = now_ms;
    }

    alert_display_index %= alert_count;

    const ItemRecord *record =
        alerts[alert_display_index];

    char line2[LCD_COLS + 1];

    const char *name =
        inventory_get_item_name(record->id);

    switch (record->status) {

        case ITEM_UNAUTHORIZED_OUT:

            snprintf(
                line2,
                sizeof(line2),
                "%s Missing",
                name
            );

            show_message(
                record->alert_acknowledged ?
                "Alarm Silenced" :
                "SECURITY ALERT",
                line2
            );

            break;

        case ITEM_MISPLACED:

            snprintf(
                line2,
                sizeof(line2),
                "%.8s: Slot %c",
                name,
                (record->current_slot >= 0 &&
                record->current_slot < NUM_SLOTS)
                    ? (char)('1' + record->current_slot)
                    : '?'
            );

            show_message(
                "Item Misplaced",
                line2
            );

            break;

        case ITEM_DUPLICATE:

            show_message(
                "Duplicate Item",
                name
            );

            break;

        case ITEM_SECURE:

            show_message(
                "Item Returned",
                "D:Owner Reset"
            );

            break;

        default:

            show_message(
                "Security Alert",
                name
            );

            break;
    }
}

static char item_to_letter(ItemID item)
{
    switch (item) {

        case ITEM_HANDBAG:
            return 'H';

        case ITEM_WATCH:
            return 'W';

        case ITEM_JEWELRY:
            return 'J';

        case ITEM_EMPTY:
            return '-';

        default:
            return '?';
    }
}

static void show_inventory_summary(void)
{
    char line2[LCD_COLS + 1];

    snprintf(
        line2,
        sizeof(line2),
        "1:%c 2:%c 3:%c",
        item_to_letter(current_snapshot.slots[0]),
        item_to_letter(current_snapshot.slots[1]),
        item_to_letter(current_snapshot.slots[2])
    );

    show_message(
        "Inventory:",
        line2
    );
}

static void show_authorized_out_items(void)
{
    const ItemRecord *out_items[NUM_ITEMS];

    int out_count = 0;

    for (int id = ITEM_HANDBAG;
         id <= ITEM_JEWELRY;
         id++) {

        const ItemRecord *record =
            item_tracking_get((ItemID)id);

        if (record != NULL &&
            record->status == ITEM_AUTHORIZED_OUT) {

            out_items[out_count++] = record;
        }
    }

    if (out_count == 0) {

        show_message(
            "Check Inventory",
            "B:View D:Admin"
        );

        return;
    }

    uint64_t now_ms = get_time_ms();

    if (now_ms - last_rotation_ms >=
        LCD_MESSAGE_INTERVAL_MS) {

        alert_display_index++;

        last_rotation_ms = now_ms;
    }

    alert_display_index %= out_count;

    show_message(
        "Authorized Out",
        inventory_get_item_name(
            out_items[alert_display_index]->id)
    );
}

/* =========================================================
 * PUBLIC: LCD DISPLAY MANAGEMENT
 * ========================================================= */

void system_update_display(void)
{
    if (!inventory_initialized) {

        show_message(
            "System Starting",
            "Press APPLY"
        );

        return;
    }

    if (temporary_message_active()) {

        show_message(
            temporary_message.line1,
            temporary_message.line2
        );

        return;
    }

    /*
     * Interactive menus retain their prompts while
     * alarm LEDs and the buzzer continue independently.
     */
    switch (current_state) {

        case STATE_ACCESS_PIN_ENTRY:
        case STATE_ADMIN_PIN_ENTRY:

            show_pin_prompt();

            return;

        case STATE_ITEM_SELECTION:

            show_item_selection();

            return;

        case STATE_ADMIN_MENU:

            show_message(
                "1:Reset 2:Repl",
                "3:PIN B:Exit"
            );

            return;

        case STATE_REPLACEMENT_PENDING:

            show_replacement_prompt();

            return;

        default:

            break;
    }

    if (item_tracking_has_unacknowledged_alerts()) {

        show_rotating_alert();

        return;
    }

    if (inventory_view_active) {

        show_inventory_summary();

        return;
    }

    if (item_tracking_has_alerts()) {

        show_rotating_alert();

        return;
    }

    if (authorization_active()) {

        show_authorization_status();

        return;
    }

    if (item_tracking_all_secure()) {

        show_message(
            "System Secure",
            "A:Access B:Inv"
        );

    } else {

        show_authorized_out_items();
    }
}

/* =========================================================
 * PUBLIC: MAIN SYSTEM UPDATE LOOP
 * ========================================================= */

void system_update(void)
{
    SensorSnapshot snapshot;

    /*
     * Expire unused authorizations before processing
     * newly committed sensor changes.
     */
    system_update_authorization();

    /*
     * Process inventory events before keypad events.
     * This prevents a new PIN action from retroactively
     * authorizing a removal that has already occurred.
     */
    if (sensors_poll(&snapshot)) {

        system_handle_snapshot(&snapshot);
    }

    char key = keypad_poll();

    if (key != '\0') {

        system_handle_key(key);
    }

    update_base_state();

    system_update_alarm();

    system_update_display();
}

/* =========================================================
 * PUBLIC: CURRENT SYSTEM STATE
 * ========================================================= */

SystemState system_get_state(void)
{
    return current_state;
}
