
#include "alarm.h"
#include "config.h"

#include <stdbool.h>
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_err.h"

// ================= BUZZER CONFIGURATION =================

#define BUZZER_SPEED_MODE LEDC_LOW_SPEED_MODE
#define BUZZER_TIMER LEDC_TIMER_0
#define BUZZER_CHANNEL LEDC_CHANNEL_0
#define BUZZER_DUTY_ON 512
#define BUZZER_DUTY_OFF 0

// ================= OUTPUT STATE CACHE =================

static bool alarm_initialized = false;

static bool red_led_state = false;
static bool green_led_state = false;
static bool buzzer_state = false;

// ================= ALARM INITIALIZATION =================

void alarm_init(void)
{
    if (alarm_initialized)
    {
        return;
    }

    // Initialize red and green LED GPIO pins.
    ESP_ERROR_CHECK(gpio_reset_pin(RED_LED_PIN));
    ESP_ERROR_CHECK(gpio_reset_pin(GREEN_LED_PIN));

    ESP_ERROR_CHECK(gpio_set_direction(
        RED_LED_PIN, GPIO_MODE_OUTPUT));

    ESP_ERROR_CHECK(gpio_set_direction(
        GREEN_LED_PIN, GPIO_MODE_OUTPUT));

    // Both LEDs must initially be OFF.
    ESP_ERROR_CHECK(gpio_set_level(RED_LED_PIN, 0));
    ESP_ERROR_CHECK(gpio_set_level(GREEN_LED_PIN, 0));

    // Configure the 2 kHz PWM timer.
    ledc_timer_config_t timer = {
        .speed_mode = BUZZER_SPEED_MODE,
        .timer_num = BUZZER_TIMER,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .freq_hz = BUZZER_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ESP_ERROR_CHECK(ledc_timer_config(&timer));

    // Configure the buzzer PWM channel.
    ledc_channel_config_t channel = {
        .gpio_num = BUZZER_PIN,
        .speed_mode = BUZZER_SPEED_MODE,
        .channel = BUZZER_CHANNEL,
        .timer_sel = BUZZER_TIMER,
        .duty = BUZZER_DUTY_OFF,
        .hpoint = 0
    };

    ESP_ERROR_CHECK(ledc_channel_config(&channel));

    // All outputs start disabled.
    red_led_state = false;
    green_led_state = false;
    buzzer_state = false;

    alarm_initialized = true;
}

// ================= RED LED CONTROL =================

void alarm_set_red_led(bool enabled)
{
    if (!alarm_initialized ||
        red_led_state == enabled)
    {
        return;
    }

    ESP_ERROR_CHECK(gpio_set_level(
        RED_LED_PIN, enabled ? 1 : 0));

    red_led_state = enabled;
}

// ================= GREEN LED CONTROL =================

void alarm_set_green_led(bool enabled)
{
    if (!alarm_initialized ||
        green_led_state == enabled)
    {
        return;
    }

    ESP_ERROR_CHECK(gpio_set_level(
        GREEN_LED_PIN, enabled ? 1 : 0));

    green_led_state = enabled;
}

// ================= BUZZER CONTROL =================

void alarm_set_buzzer(bool enabled)
{
    if (!alarm_initialized ||
        buzzer_state == enabled)
    {
        return;
    }

    uint32_t duty = enabled ?
                    BUZZER_DUTY_ON :
                    BUZZER_DUTY_OFF;

    ESP_ERROR_CHECK(ledc_set_duty(
        BUZZER_SPEED_MODE,
        BUZZER_CHANNEL,
        duty));

    ESP_ERROR_CHECK(ledc_update_duty(
        BUZZER_SPEED_MODE,
        BUZZER_CHANNEL));

    buzzer_state = enabled;
}

// ================= COMBINED ALARM OUTPUT =================

void alarm_set_output(const AlarmOutput *output)
{
    if (output == NULL || !alarm_initialized)
    {
        return;
    }

    alarm_set_red_led(output->red_led);
    alarm_set_green_led(output->green_led);
    alarm_set_buzzer(output->buzzer);
}

// ================= DISABLE ALL OUTPUTS =================

void alarm_all_off(void)
{
    alarm_set_red_led(false);
    alarm_set_green_led(false);
    alarm_set_buzzer(false);
}
