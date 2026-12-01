
#include "display.h"
#include "config.h"

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#include "driver/i2c.h"
#include "esp_err.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define I2C_PORT I2C_NUM_0

// ================= LCD CACHE =================

static char previous_line1[LCD_COLS + 1];
static char previous_line2[LCD_COLS + 1];

static bool cache_valid = false;
static bool lcd_initialized = false;

// ================= LCD HARDWARE HELPERS =================

static void lcd_write_bytes(const uint8_t *data, size_t length)
{
    ESP_ERROR_CHECK(i2c_master_write_to_device(
        I2C_PORT,
        LCD_I2C_ADDRESS,
        data,
        length,
        pdMS_TO_TICKS(100) + 1
    ));
}

static void lcd_nibble(uint8_t data)
{
    uint8_t sequence[3] = {
        data | 0x08,
        data | 0x0C,
        data | 0x08
    };

    lcd_write_bytes(sequence, sizeof(sequence));
}

static void lcd_encode(uint8_t value,
                       uint8_t mode,
                       uint8_t *buffer)
{
    uint8_t high = (value & 0xF0) | mode;
    uint8_t low = ((value << 4) & 0xF0) | mode;

    buffer[0] = high | 0x08;
    buffer[1] = high | 0x0C;
    buffer[2] = high | 0x08;

    buffer[3] = low | 0x08;
    buffer[4] = low | 0x0C;
    buffer[5] = low | 0x08;
}

static void lcd_send(uint8_t value, uint8_t mode)
{
    uint8_t buffer[6];

    lcd_encode(value, mode, buffer);
    lcd_write_bytes(buffer, sizeof(buffer));
}

static void lcd_command(uint8_t command)
{
    lcd_send(command, 0);

    // Clear and return-home commands require extra time.
    if (command == 0x01 || command == 0x02)
    {
        esp_rom_delay_us(2000);
    }
}

static void lcd_set_cursor(int row, int column)
{
    if (row < 0 || row >= LCD_ROWS ||
        column < 0 || column >= LCD_COLS)
    {
        return;
    }

    uint8_t address = (row == 0) ? 0x80 : 0xC0;

    lcd_command(address + column);
}

static void lcd_write_line(int row, const char *text)
{
    uint8_t buffer[LCD_COLS * 6];

    lcd_set_cursor(row, 0);

    for (int i = 0; i < LCD_COLS; i++)
    {
        lcd_encode((uint8_t)text[i],
                   1,
                   &buffer[i * 6]);
    }

    // Send the complete row in one I2C transaction.
    lcd_write_bytes(buffer, sizeof(buffer));
}

// ================= STRING HELPERS =================

static void pad_line(const char *source, char *destination)
{
    memset(destination, ' ', LCD_COLS);

    if (source != NULL)
    {
        for (int i = 0;
             i < LCD_COLS && source[i] != '\0';
             i++)
        {
            destination[i] = source[i];
        }
    }

    destination[LCD_COLS] = '\0';
}

static const char *get_item_name(ItemID item)
{
    switch (item)
    {
        case ITEM_EMPTY:
            return "Empty";

        case ITEM_HANDBAG:
            return "Handbag";

        case ITEM_WATCH:
            return "Watch";

        case ITEM_JEWELRY:
            return "Jewelry";

        default:
            return "Unknown";
    }
}

static char get_item_symbol(ItemID item)
{
    switch (item)
    {
        case ITEM_EMPTY:
            return 'E';

        case ITEM_HANDBAG:
            return 'H';

        case ITEM_WATCH:
            return 'W';

        case ITEM_JEWELRY:
            return 'J';

        default:
            return '?';
    }
}

static void format_location(char *buffer,
                            size_t size,
                            const ItemRecord *item)
{
    if (item->current_slot >= 0 &&
        item->current_slot < NUM_SLOTS)
    {
        snprintf(buffer, size,
                 "%s: Slot %d",
                 get_item_name(item->id),
                 item->current_slot + 1);
    }
    else
    {
        snprintf(buffer, size,
                 "%s: No Slot",
                 get_item_name(item->id));
    }
}

// ================= DISPLAY INITIALIZATION =================

void display_init(void)
{
    if (lcd_initialized)
    {
        return;
    }

    i2c_config_t config = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = LCD_SDA_PIN,
        .scl_io_num = LCD_SCL_PIN,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = LCD_I2C_FREQ_HZ
    };

    ESP_ERROR_CHECK(i2c_param_config(
        I2C_PORT, &config
    ));

    ESP_ERROR_CHECK(i2c_driver_install(
        I2C_PORT,
        I2C_MODE_MASTER,
        0,
        0,
        0
    ));

    // LCD startup sequence from hardware_test.c.
    vTaskDelay(pdMS_TO_TICKS(50) + 1);

    lcd_nibble(0x30);
    vTaskDelay(pdMS_TO_TICKS(10) + 1);

    lcd_nibble(0x30);
    vTaskDelay(pdMS_TO_TICKS(10) + 1);

    lcd_nibble(0x30);
    esp_rom_delay_us(150);

    lcd_nibble(0x20);

    lcd_command(0x28); // 4-bit mode, two rows
    lcd_command(0x0C); // Display ON, cursor OFF
    lcd_command(0x06); // Increment cursor
    lcd_command(0x01); // Clear display

    lcd_initialized = true;
    cache_valid = false;
}

// ================= CLEAR DISPLAY =================

void display_clear(void)
{
    if (!lcd_initialized)
    {
        return;
    }

    lcd_command(0x01);

    memset(previous_line1, 0,
           sizeof(previous_line1));

    memset(previous_line2, 0,
           sizeof(previous_line2));

    cache_valid = false;
}

// ================= GENERIC MESSAGE =================

void display_show_message(const DisplayMessage *message)
{
    if (message == NULL || !lcd_initialized)
    {
        return;
    }

    char line1[LCD_COLS + 1];
    char line2[LCD_COLS + 1];

    pad_line(message->line1, line1);
    pad_line(message->line2, line2);

    // Update only rows whose contents have changed.
    if (!cache_valid ||
        strcmp(line1, previous_line1) != 0)
    {
        lcd_write_line(0, line1);

        memcpy(previous_line1,
               line1,
               sizeof(line1));
    }

    if (!cache_valid ||
        strcmp(line2, previous_line2) != 0)
    {
        lcd_write_line(1, line2);

        memcpy(previous_line2,
               line2,
               sizeof(line2));
    }

    cache_valid = true;
}

// ================= INVENTORY DISPLAY =================

void display_show_inventory(const SensorSnapshot *snapshot)
{
    if (snapshot == NULL)
    {
        return;
    }

    DisplayMessage message = {0};

    snprintf(message.line1,
             sizeof(message.line1),
             "Inventory:");

    snprintf(message.line2,
             sizeof(message.line2),
             "1:%c 2:%c 3:%c",
             get_item_symbol(snapshot->slots[0]),
             get_item_symbol(snapshot->slots[1]),
             get_item_symbol(snapshot->slots[2]));

    display_show_message(&message);
}

// ================= MASKED PIN DISPLAY =================

void display_show_pin_entry(PinType type,
                            const char *masked_pin)
{
    DisplayMessage message = {0};

    snprintf(message.line1,
             sizeof(message.line1),
             "%s",
             type == PIN_TYPE_OWNER ?
             "Owner PIN:" : "Enter PIN:");

    int limit = (type == PIN_TYPE_OWNER) ?
                OWNER_PIN_LENGTH :
                ACCESS_PIN_LENGTH;

    // Display only masked characters, never PIN digits.
    if (masked_pin != NULL)
    {
        for (int i = 0;
             i < limit && masked_pin[i] != '\0';
             i++)
        {
            message.line2[i] = '*';
        }
    }

    display_show_message(&message);
}

// ================= ITEM STATUS =================

void display_show_item_status(const ItemRecord *item)
{
    if (item == NULL)
    {
        return;
    }

    DisplayMessage message = {0};

    switch (item->status)
    {
        case ITEM_SECURE:

            snprintf(message.line1,
                     sizeof(message.line1),
                     "Item Secure");

            format_location(message.line2,
                            sizeof(message.line2),
                            item);
            break;

        case ITEM_AUTHORIZED_OUT:

            snprintf(message.line1,
                     sizeof(message.line1),
                     "Authorized Out");

            snprintf(message.line2,
                     sizeof(message.line2),
                     "%s",
                     get_item_name(item->id));
            break;

        case ITEM_UNAUTHORIZED_OUT:
        case ITEM_MISPLACED:
        case ITEM_DUPLICATE:

            display_show_alert(item);
            return;

        default:

            snprintf(message.line1,
                     sizeof(message.line1),
                     "Unknown Status");
            break;
    }

    // A restored item may still have a latched alert.
    if (item->status == ITEM_SECURE &&
        item->alert_latched)
    {
        display_show_alert(item);
        return;
    }

    display_show_message(&message);
}

// ================= AUTHORIZED REMOVAL =================

void display_show_authorized(ItemID item)
{
    DisplayMessage message = {0};

    if (item != ITEM_HANDBAG &&
        item != ITEM_WATCH &&
        item != ITEM_JEWELRY)
    {
        return;
    }

    snprintf(message.line1,
             sizeof(message.line1),
             "Access Granted");

    snprintf(message.line2,
             sizeof(message.line2),
             "Remove %s",
             get_item_name(item));

    display_show_message(&message);
}

// ================= SECURITY ALERTS =================

void display_show_alert(const ItemRecord *item)
{
    if (item == NULL)
    {
        return;
    }

    DisplayMessage message = {0};

    const char *name = get_item_name(item->id);

    switch (item->status)
    {
        case ITEM_UNAUTHORIZED_OUT:

            snprintf(message.line1,
                     sizeof(message.line1),
                     "%s",
                     item->alert_acknowledged ?
                     "Alarm Silenced" :
                     "SECURITY ALERT");

            snprintf(message.line2,
                     sizeof(message.line2),
                     "%s Missing", name);
            break;

        case ITEM_MISPLACED:

            snprintf(message.line1,
                     sizeof(message.line1),
                     "%s",
                     item->alert_acknowledged ?
                     "Alarm Silenced" :
                     "Item Misplaced");

            format_location(message.line2,
                            sizeof(message.line2),
                            item);
            break;

        case ITEM_DUPLICATE:

            if (item->alert_acknowledged)
            {
                snprintf(message.line1,
                         sizeof(message.line1),
                         "Alarm Silenced");

                snprintf(message.line2,
                         sizeof(message.line2),
                         "%s Dup.", name);
            }
            else
            {
                snprintf(message.line1,
                         sizeof(message.line1),
                         "Duplicate Item");

                snprintf(message.line2,
                         sizeof(message.line2),
                         "%s", name);
            }
            break;

        case ITEM_SECURE:

            if (item->alert_latched)
            {
                snprintf(message.line1,
                         sizeof(message.line1),
                         "%s Restored", name);

                snprintf(message.line2,
                         sizeof(message.line2),
                         "Reset Required");
            }
            else
            {
                display_show_item_status(item);
                return;
            }
            break;

        case ITEM_AUTHORIZED_OUT:

            snprintf(message.line1,
                     sizeof(message.line1),
                     "%s",
                     item->alert_latched ?
                     (item->alert_acknowledged ?
                      "Alarm Silenced" :
                      "Alert Latched") :
                     "Authorized Out");

            snprintf(message.line2,
                     sizeof(message.line2),
                     "%s", name);
            break;

        default:

            snprintf(message.line1,
                     sizeof(message.line1),
                     "Unknown Alert");
            break;
    }

    display_show_message(&message);
}
