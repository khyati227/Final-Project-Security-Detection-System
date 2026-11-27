
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/i2c.h"
#include "driver/ledc.h"

// ================= PIN CONFIGURATION =================

#define APPLY_BUTTON GPIO_NUM_5
#define RED_LED GPIO_NUM_23
#define GREEN_LED GPIO_NUM_27
#define BUZZER_PIN 4

#define LCD_ADDR 0x27
#define I2C_PORT I2C_NUM_0

static const gpio_num_t sensor_pins[3][2] = {
    {GPIO_NUM_12, GPIO_NUM_15},
    {GPIO_NUM_18, GPIO_NUM_19},
    {GPIO_NUM_32, GPIO_NUM_33}
};

static const gpio_num_t rows[4] = {
    GPIO_NUM_13, GPIO_NUM_14,
    GPIO_NUM_25, GPIO_NUM_26
};

static const gpio_num_t cols[4] = {
    GPIO_NUM_34, GPIO_NUM_35,
    GPIO_NUM_36, GPIO_NUM_39
};

static const char keys[4][4] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

static const char *item_names[] = {
    "Empty", "Handbag", "Watch", "Jewelry"
};

static const char *short_names[] = {
    "E", "H", "W", "J"
};

static int confirmed_inventory[3] = {0, 0, 0};

// ================= LCD FUNCTIONS =================

void lcd_write(uint8_t data)
{
    ESP_ERROR_CHECK(i2c_master_write_to_device(
        I2C_PORT, LCD_ADDR, &data, 1,
        pdMS_TO_TICKS(100)
    ));
}

void lcd_nibble(uint8_t data)
{
    lcd_write(data | 0x08);
    lcd_write(data | 0x0C);
    lcd_write(data | 0x08);
}

void lcd_send(uint8_t value, uint8_t mode)
{
    lcd_nibble((value & 0xF0) | mode);
    lcd_nibble(((value << 4) & 0xF0) | mode);
}

void lcd_command(uint8_t command)
{
    lcd_send(command, 0);
    vTaskDelay(pdMS_TO_TICKS(10));
}

void lcd_print(const char *text)
{
    while (*text)
    {
        lcd_send(*text++, 1);
    }
}

void lcd_init(void)
{
    i2c_config_t config = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = 21,
        .scl_io_num = 22,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = 100000
    };

    ESP_ERROR_CHECK(i2c_param_config(I2C_PORT, &config));

    ESP_ERROR_CHECK(i2c_driver_install(
        I2C_PORT, I2C_MODE_MASTER, 0, 0, 0
    ));

    vTaskDelay(pdMS_TO_TICKS(50));

    lcd_nibble(0x30);
    vTaskDelay(pdMS_TO_TICKS(10));

    lcd_nibble(0x30);
    vTaskDelay(pdMS_TO_TICKS(10));

    lcd_nibble(0x30);
    lcd_nibble(0x20);

    lcd_command(0x28);
    lcd_command(0x0C);
    lcd_command(0x06);
    lcd_command(0x01);
}

void display_inventory(void)
{
    char line[17];

    snprintf(line, sizeof(line),
             "1:%s 2:%s 3:%s",
             short_names[confirmed_inventory[0]],
             short_names[confirmed_inventory[1]],
             short_names[confirmed_inventory[2]]);

    lcd_command(0x01);
    lcd_command(0x80);
    lcd_print("Inventory:");

    lcd_command(0xC0);
    lcd_print(line);
}

// ================= SENSOR FUNCTIONS =================

void sensors_init(void)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            gpio_reset_pin(sensor_pins[i][j]);
            gpio_set_direction(sensor_pins[i][j],
                               GPIO_MODE_INPUT);
        }
    }

    gpio_reset_pin(APPLY_BUTTON);
    gpio_set_direction(APPLY_BUTTON, GPIO_MODE_INPUT);
    gpio_set_pull_mode(APPLY_BUTTON, GPIO_PULLUP_ONLY);
}

void commit_inventory(void)
{
    // Capture all readings before displaying them.
    for (int i = 0; i < 3; i++)
    {
        int bit1 = gpio_get_level(sensor_pins[i][0]);
        int bit0 = gpio_get_level(sensor_pins[i][1]);

        confirmed_inventory[i] = (bit1 << 1) | bit0;
    }

    printf("\n--- Confirmed Inventory ---\n");

    for (int i = 0; i < 3; i++)
    {
        printf("Slot %d: %s\n",
               i + 1,
               item_names[confirmed_inventory[i]]);
    }

    display_inventory();
}

// ================= KEYPAD FUNCTIONS =================

void keypad_init(void)
{
    for (int i = 0; i < 4; i++)
    {
        gpio_reset_pin(rows[i]);
        gpio_set_direction(rows[i], GPIO_MODE_OUTPUT_OD);
        gpio_set_level(rows[i], 1);

        gpio_reset_pin(cols[i]);
        gpio_set_direction(cols[i], GPIO_MODE_INPUT);
    }
}

char scan_keypad(void)
{
    for (int r = 0; r < 4; r++)
    {
        gpio_set_level(rows[r], 0);

        for (int c = 0; c < 4; c++)
        {
            if (gpio_get_level(cols[c]) == 0)
            {
                gpio_set_level(rows[r], 1);
                return keys[r][c];
            }
        }

        gpio_set_level(rows[r], 1);
    }

    return '\0';
}

// ================= ALARM FUNCTIONS =================

void alarm_init(void)
{
    gpio_reset_pin(RED_LED);
    gpio_reset_pin(GREEN_LED);

    gpio_set_direction(RED_LED, GPIO_MODE_OUTPUT);
    gpio_set_direction(GREEN_LED, GPIO_MODE_OUTPUT);

    ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER_0,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .freq_hz = 2000,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ESP_ERROR_CHECK(ledc_timer_config(&timer));

    ledc_channel_config_t channel = {
        .gpio_num = BUZZER_PIN,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0
    };

    ESP_ERROR_CHECK(ledc_channel_config(&channel));
}

void alarm_on(void)
{
    gpio_set_level(RED_LED, 1);
    gpio_set_level(GREEN_LED, 0);

    ledc_set_duty(LEDC_LOW_SPEED_MODE,
                  LEDC_CHANNEL_0, 512);

    ledc_update_duty(LEDC_LOW_SPEED_MODE,
                     LEDC_CHANNEL_0);

    printf("TEST: Alarm ON\n");
}

void alarm_off(void)
{
    gpio_set_level(RED_LED, 0);
    gpio_set_level(GREEN_LED, 1);

    ledc_set_duty(LEDC_LOW_SPEED_MODE,
                  LEDC_CHANNEL_0, 0);

    ledc_update_duty(LEDC_LOW_SPEED_MODE,
                     LEDC_CHANNEL_0);

    printf("TEST: Alarm OFF\n");
}

// ================= MAIN PROGRAM =================

void app_main(void)
{
    sensors_init();
    keypad_init();
    lcd_init();
    alarm_init();

    alarm_off();

    lcd_command(0x80);
    lcd_print("Hardware Test");

    lcd_command(0xC0);
    lcd_print("Press APPLY");

    printf("\nCombined Hardware Test Started\n");
    printf("APPLY: Commit sensor readings\n");
    printf("A: Turn alarm ON\n");
    printf("B: Turn alarm OFF\n");

    char previous_key = '\0';
    int previous_button = 1;

    while (1)
    {
        // Check simulation Apply button.
        int button = gpio_get_level(APPLY_BUTTON);

        if (button == 0 && previous_button == 1)
        {
            vTaskDelay(pdMS_TO_TICKS(50));

            if (gpio_get_level(APPLY_BUTTON) == 0)
            {
                commit_inventory();
            }
        }

        previous_button = gpio_get_level(APPLY_BUTTON);

        // Check keypad.
        char key = scan_keypad();

        if (key != '\0' && key != previous_key)
        {
            printf("Key pressed: %c\n", key);

            if (key == 'A')
            {
                alarm_on();
            }
            else if (key == 'B')
            {
                alarm_off();
            }
        }

        previous_key = key;

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
