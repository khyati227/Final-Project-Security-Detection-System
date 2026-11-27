#ifndef KEYPAD_H
#define KEYPAD_H

#include <stddef.h>
#include "types.h"

void keypad_init(void);

char keypad_poll(void);

void pin_entry_init(PinEntry *entry, PinType type);

bool pin_entry_add_digit(PinEntry *entry, char digit);

void pin_entry_backspace(PinEntry *entry);

void pin_entry_clear(PinEntry *entry);

bool pin_entry_is_complete(const PinEntry *entry);

void pin_entry_get_masked(const PinEntry *entry,
                          char *masked,
                          size_t buffer_size);

#endif