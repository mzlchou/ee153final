// #include "freertos/FreeRTOS.h"
// #include "freertos/task.h"
// #include "driver/gpio.h"

// #define LED_GPIO1 GPIO_NUM_1
// #define LED_GPIO2 GPIO_NUM_2

// void app_main(void)
// {
//     gpio_set_direction(LED_GPIO1, GPIO_MODE_OUTPUT);
//     gpio_set_direction(LED_GPIO2, GPIO_MODE_OUTPUT);

//     while (1) {
//         gpio_set_level(LED_GPIO1, 1);
//         gpio_set_level(LED_GPIO2, 1);
//         vTaskDelay(pdMS_TO_TICKS(250));
//         gpio_set_level(LED_GPIO1, 0);
//         gpio_set_level(LED_GPIO2, 0);
//         vTaskDelay(pdMS_TO_TICKS(250));
//     }
// }
