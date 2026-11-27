
#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <stdbool.h>
#include "config.h"

// ================= ITEM IDENTIFICATION =================

typedef enum {
    ITEM_EMPTY   = 0,
    ITEM_HANDBAG = 1,
    ITEM_WATCH   = 2,
    ITEM_JEWELRY = 3
} ItemID;

// ================= ITEM STATUS =================

typedef enum {
    ITEM_SECURE,
    ITEM_AUTHORIZED_OUT,
    ITEM_UNAUTHORIZED_OUT,
    ITEM_MISPLACED,
    ITEM_DUPLICATE
} ItemStatus;

// ================= SENSOR SNAPSHOT =================

typedef struct {
    ItemID slots[NUM_SLOTS];
} SensorSnapshot;

// ================= ITEM TRACKING =================

typedef struct {
    ItemID id;
    int expected_slot;
    int current_slot;

    ItemStatus status;

    bool alert_latched;
    bool alert_acknowledged;
} ItemRecord;

// ================= AUTHORIZATION =================

typedef struct {
    bool active;
    ItemID authorized_item;
    uint64_t expires_at_ms;
} Authorization;

// ================= SYSTEM STATES =================

typedef enum {
    STATE_IDLE,
    STATE_ACCESS_PIN_ENTRY,
    STATE_ITEM_SELECTION,
    STATE_AUTHORIZED,
    STATE_ALARM_ACTIVE,
    STATE_ALARM_ACKNOWLEDGED,
    STATE_ADMIN_PIN_ENTRY,
    STATE_ADMIN_MENU,
    STATE_REPLACEMENT_PENDING
} SystemState;

// ================= PIN ENTRY =================

typedef enum {
    PIN_TYPE_ACCESS,
    PIN_TYPE_OWNER
} PinType;

typedef struct {
    char digits[OWNER_PIN_LENGTH + 1];
    uint8_t length;
    PinType type;
} PinEntry;

// ================= ALARM OUTPUT =================

typedef struct {
    bool red_led;
    bool green_led;
    bool buzzer;
} AlarmOutput;

// ================= DISPLAY MESSAGE =================

typedef struct {
    char line1[LCD_COLS + 1];
    char line2[LCD_COLS + 1];
} DisplayMessage;

#endif
