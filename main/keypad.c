
#include "keypad.h"
#include <string.h>
#include "esp_err.h"
#include "esp_timer.h"

static const gpio_num_t rows[KEYPAD_ROWS] = {
    KEYPAD_R1, KEYPAD_R2, KEYPAD_R3, KEYPAD_R4
};

static const gpio_num_t cols[KEYPAD_COLS] = {
    KEYPAD_C1, KEYPAD_C2, KEYPAD_C3, KEYPAD_C4
};

static const char keys[KEYPAD_ROWS][KEYPAD_COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

static char raw_key;
static char stable_key;
static uint64_t key_changed_at_ms;

static char scan_keypad(void)
{
    for (int row = 0; row < KEYPAD_ROWS; row++) {
        ESP_ERROR_CHECK(gpio_set_level(rows[row], 0));

        for (int col = 0; col < KEYPAD_COLS; col++) {
            if (gpio_get_level(cols[col]) == 0) {
                // Release the row before returning, including on a key match.
                ESP_ERROR_CHECK(gpio_set_level(rows[row], 1));
                return keys[row][col];
            }
        }

        ESP_ERROR_CHECK(gpio_set_level(rows[row], 1));
    }

    return '\0';
}

void keypad_init(void)
{
    for (int row = 0; row < KEYPAD_ROWS; row++) {
        ESP_ERROR_CHECK(gpio_reset_pin(rows[row]));
        ESP_ERROR_CHECK(gpio_set_level(rows[row], 1));
        ESP_ERROR_CHECK(gpio_set_direction(rows[row], GPIO_MODE_OUTPUT_OD));
    }

    // GPIO 34-39 use the circuit's external pull-ups, not internal pull-ups.
    for (int col = 0; col < KEYPAD_COLS; col++) {
        ESP_ERROR_CHECK(gpio_reset_pin(cols[col]));
        ESP_ERROR_CHECK(gpio_set_direction(cols[col], GPIO_MODE_INPUT));
        ESP_ERROR_CHECK(gpio_set_pull_mode(cols[col], GPIO_FLOATING));
    }

    raw_key = '\0';
    stable_key = '\0';
    key_changed_at_ms = (uint64_t)esp_timer_get_time() / 1000;
}

char keypad_poll(void)
{
    const char key = scan_keypad();
    const uint64_t now_ms = (uint64_t)esp_timer_get_time() / 1000;

    if (key != raw_key) {
        raw_key = key;
        key_changed_at_ms = now_ms;
    }

    if (key == stable_key ||
        now_ms - key_changed_at_ms < KEYPAD_DEBOUNCE_MS) {
        return '\0';
    }

    // Debounce releases too, so a brief contact bounce cannot repeat a key.
    stable_key = key;
    return stable_key;
}

static size_t pin_required_length(PinType type)
{
    switch (type) {
        case PIN_TYPE_ACCESS:
            return ACCESS_PIN_LENGTH;
        case PIN_TYPE_OWNER:
            return OWNER_PIN_LENGTH;
        default:
            return 0;
    }
}

void pin_entry_init(PinEntry *entry, PinType type)
{
    if (entry == NULL) {
        return;
    }

    entry->type = type;
    pin_entry_clear(entry);
}

bool pin_entry_add_digit(PinEntry *entry, char digit)
{
    if (entry == NULL || digit < '0' || digit > '9' ||
        entry->length >= pin_required_length(entry->type) ||
        entry->length >= sizeof(entry->digits) - 1) {
        return false;
    }

    entry->digits[entry->length++] = digit;
    entry->digits[entry->length] = '\0';
    return true;
}

void pin_entry_backspace(PinEntry *entry)
{
    if (entry != NULL && entry->length > 0 &&
        entry->length < sizeof(entry->digits)) {
        entry->digits[--entry->length] = '\0';
    }
}

void pin_entry_clear(PinEntry *entry)
{
    if (entry != NULL) {
        memset(entry->digits, 0, sizeof(entry->digits));
        entry->length = 0;
    }
}

bool pin_entry_is_complete(const PinEntry *entry)
{
    if (entry == NULL) {
        return false;
    }

    const size_t required = pin_required_length(entry->type);
    return required > 0 && entry->length == required &&
           entry->digits[entry->length] == '\0';
}

void pin_entry_get_masked(const PinEntry *entry,
                          char *masked,
                          size_t buffer_size)
{
    if (masked == NULL || buffer_size == 0) {
        return;
    }

    size_t length = entry != NULL ? entry->length : 0;
    if (length > OWNER_PIN_LENGTH) {
        length = OWNER_PIN_LENGTH;
    }
    if (length >= buffer_size) {
        length = buffer_size - 1;
    }

    memset(masked, '*', length);
    masked[length] = '\0';
}
