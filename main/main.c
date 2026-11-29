#include <stdio.h>
#include "../components/dht22/include/dht22.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void)
{
    dht22_init(4);

    while (1)
    {
        if (dht22_read() == 0)
        {
            printf("Temperature: %.1f C\n", dht22_get_temperature());
            printf("Humidity: %.1f %%\n", dht22_get_humidity());
        }
        else{
            printf("Error\n");
        }

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}