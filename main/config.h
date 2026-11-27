
#ifndef CONFIG_H
#define CONFIG_H

#include "driver/gpio.h"

// ================= INVENTORY =================

#define NUM_SLOTS 3
#define NUM_ITEMS 3

// Slot 1 - Handbag
#define SLOT1_BIT1 GPIO_NUM_12
#define SLOT1_BIT0 GPIO_NUM_15

// Slot 2 - Watch
#define SLOT2_BIT1 GPIO_NUM_18
#define SLOT2_BIT0 GPIO_NUM_19

// Slot 3 - Jewelry
#define SLOT3_BIT1 GPIO_NUM_32
#define SLOT3_BIT0 GPIO_NUM_33

// Simulation-only Apply button
#define APPLY_BUTTON_PIN GPIO_NUM_5

// ================= KEYPAD =================

#define KEYPAD_ROWS 4
#define KEYPAD_COLS 4

#define KEYPAD_R1 GPIO_NUM_13
#define KEYPAD_R2 GPIO_NUM_14
#define KEYPAD_R3 GPIO_NUM_25
#define KEYPAD_R4 GPIO_NUM_26

#define KEYPAD_C1 GPIO_NUM_34
#define KEYPAD_C2 GPIO_NUM_35
#define KEYPAD_C3 GPIO_NUM_36
#define KEYPAD_C4 GPIO_NUM_39

// ================= LCD =================

#define LCD_SDA_PIN GPIO_NUM_21
#define LCD_SCL_PIN GPIO_NUM_22
#define LCD_I2C_ADDRESS 0x27
#define LCD_I2C_FREQ_HZ 100000

#define LCD_ROWS 2
#define LCD_COLS 16

// ================= ALARM =================

#define RED_LED_PIN GPIO_NUM_23
#define GREEN_LED_PIN GPIO_NUM_27
#define BUZZER_PIN GPIO_NUM_4

#define BUZZER_FREQ_HZ 2000

// ================= SECURITY =================

#define ACCESS_PIN_LENGTH 4
#define OWNER_PIN_LENGTH 6

#define AUTHORIZATION_TIMEOUT_MS 30000


// ================= TIMING =================

#define KEYPAD_DEBOUNCE_MS 50
#define APPLY_DEBOUNCE_MS 50
#define SYSTEM_LOOP_DELAY_MS 20
#define LCD_MESSAGE_INTERVAL_MS 2000

#endif
