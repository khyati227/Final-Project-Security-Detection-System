
#include "sensors.h"
#include <stddef.h>
#include "esp_err.h"
#include "esp_timer.h"

// Each pair is ordered MSB, LSB, matching the shared slot encoding.
static const gpio_num_t sensor_pins[NUM_SLOTS][2] = {
    {SLOT1_BIT1, SLOT1_BIT0},
    {SLOT2_BIT1, SLOT2_BIT0},
    {SLOT3_BIT1, SLOT3_BIT0}
};

static int apply_raw_level = 1;
static int apply_stable_level = 1;
static uint64_t apply_changed_at_ms;

void sensors_init(void)
{
    // The slide switches drive their inputs directly to GND or 3.3 V.
    for (int slot = 0; slot < NUM_SLOTS; slot++) {
        for (int bit = 0; bit < 2; bit++) {
            gpio_num_t pin = sensor_pins[slot][bit];
            ESP_ERROR_CHECK(gpio_reset_pin(pin));
            ESP_ERROR_CHECK(gpio_set_direction(pin, GPIO_MODE_INPUT));
            ESP_ERROR_CHECK(gpio_set_pull_mode(pin, GPIO_FLOATING));
        }
    }

    // Apply is active-low: released HIGH, pressed LOW.
    ESP_ERROR_CHECK(gpio_reset_pin(APPLY_BUTTON_PIN));
    ESP_ERROR_CHECK(gpio_set_direction(APPLY_BUTTON_PIN, GPIO_MODE_INPUT));
    ESP_ERROR_CHECK(gpio_set_pull_mode(APPLY_BUTTON_PIN, GPIO_PULLUP_ONLY));

    apply_raw_level = gpio_get_level(APPLY_BUTTON_PIN);
    apply_stable_level = 1;
    apply_changed_at_ms = (uint64_t)esp_timer_get_time() / 1000;
}

bool sensors_poll(SensorSnapshot *snapshot)
{
    if (snapshot == NULL) {
        return false;
    }

    const int level = gpio_get_level(APPLY_BUTTON_PIN);
    const uint64_t now_ms = (uint64_t)esp_timer_get_time() / 1000;

    // Restart the debounce interval on every observed change, including release.
    if (level != apply_raw_level) {
        apply_raw_level = level;
        apply_changed_at_ms = now_ms;
    }

    if (level == apply_stable_level ||
        now_ms - apply_changed_at_ms < APPLY_DEBOUNCE_MS) {
        return false;
    }

    apply_stable_level = level;
    if (level != 0) {
        return false;
    }

    // Capture every slot in this poll; switch changes alone never emit events.
    for (int slot = 0; slot < NUM_SLOTS; slot++) {
        const int bit1 = gpio_get_level(sensor_pins[slot][0]);
        const int bit0 = gpio_get_level(sensor_pins[slot][1]);
        snapshot->slots[slot] = (ItemID)((bit1 << 1) | bit0);
    }

    return true;
}
