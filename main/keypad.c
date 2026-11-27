
#include "keypad.h"

void keypad_init(void)
{
    // TODO: Initialize keypad GPIOs.
}

char keypad_poll(void)
{
    // TODO: Scan keypad and debounce key presses.
    return '\0';
}

void pin_entry_init(PinEntry *entry, PinType type)
{
    (void)entry;
    (void)type;

    // TODO: Initialize PIN entry.
}

bool pin_entry_add_digit(PinEntry *entry, char digit)
{
    (void)entry;
    (void)digit;

    // TODO: Append digit to PIN buffer.
    return false;
}

void pin_entry_backspace(PinEntry *entry)
{
    (void)entry;

    // TODO: Remove the last entered digit.
}

void pin_entry_clear(PinEntry *entry)
{
    (void)entry;

    // TODO: Clear PIN buffer.
}

bool pin_entry_is_complete(const PinEntry *entry)
{
    (void)entry;

    // TODO: Check required PIN length.
    return false;
}

void pin_entry_get_masked(const PinEntry *entry,
                          char *masked,
                          size_t buffer_size)
{
    (void)entry;

    if (masked != NULL && buffer_size > 0) {
        masked[0] = '\0';
    }

    // TODO: Generate masked PIN string.
}
