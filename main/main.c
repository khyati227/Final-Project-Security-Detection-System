
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "config.h"
#include "system_state.h"

void app_main(void)
{
    printf("Intelligent Asset Security System\n");
    printf("Initializing system...\n");

    system_init();

    printf("System initialized.\n");

    while (1)
    {
        system_update();

        vTaskDelay(pdMS_TO_TICKS(SYSTEM_LOOP_DELAY_MS));
    }
}
