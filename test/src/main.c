#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_sleep.h"
#include "esp_system.h"
#include "nvs_flash.h"
#include "driver/gpio.h"
//turn peripheral clocks off
#include "driver/periph_ctrl.h"

#include "minimal_wifi.h"

#define LED_PIN   2          //GPIO toggle pin
#define WIFI_SSID "Tufts_Wireless"
#define WIFI_PASS ""

static const char *TAG = "POWER_TEST";

// static const char *TAG = "PERIPH_DISABLE";

// void disable_unused_peripherals(void)
// {
//     ESP_LOGI(TAG, "Disabling peripherals...");

//     //turn off Wi-Fi if not using
//     esp_wifi_stop();
//     esp_wifi_deinit();

//     //Disable common peripherals
//     periph_module_disable(PERIPH_UART1_MODULE);
//     periph_module_disable(PERIPH_LEDC_MODULE);
//     periph_module_disable(PERIPH_SPI2_MODULE);
//     periph_module_disable(PERIPH_I2C0_MODULE);
//     periph_module_disable(PERIPH_I2S0_MODULE);
//     periph_module_disable(PERIPH_RMT_MODULE);
//     periph_module_disable(PERIPH_TWAI_MODULE);
//     periph_module_disable(PERIPH_SARADC_MODULE);
//     periph_module_disable(PERIPH_RNG_MODULE);
//     periph_module_disable(PERIPH_TIMG0_MODULE);
//     periph_module_disable(PERIPH_TIMG1_MODULE);

//     //stop RTC slow clock calibration
//     rtc_clk_32k_disable();

//     ESP_LOGI(TAG, "All unnecessary peripherals disabled.");
// }

//toggle pin at 50 hz
void toggle_pin_50hz(void)
{
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    while (1) {
        gpio_set_level(LED_PIN, 1);
        vTaskDelay(pdMS_TO_TICKS(10));  //10 ms on
        gpio_set_level(LED_PIN, 0);
        vTaskDelay(pdMS_TO_TICKS(10));  //10 ms off
    }
}

//wifi on but not connected
void wifi_on_unconnected(void)
{

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));

    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_LOGI(TAG, "Wi-Fi initialized and powered on (unconnected).");
}

//wifi connect
void wifi_connected(void)
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      ESP_ERROR_CHECK(nvs_flash_erase());
      ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // Normally we'd need to initialize the event loop and the network stack,
    // but both of these will be done when we connect to WiFi.
    wifi_connect(WIFI_SSID, WIFI_PASS);
    while (1) vTaskDelay(pdMS_TO_TICKS(1000));
}

//light sleep
void light_sleep_mode(void)
{
    //disable_unused_peripherals();
    ESP_LOGI(TAG, "Entering light sleep for 60 seconds...");
    esp_sleep_enable_timer_wakeup(60 * 1000000);
    esp_light_sleep_start();
    ESP_LOGI(TAG, "Woke up from light sleep");
    while (1) vTaskDelay(pdMS_TO_TICKS(1000));
}

//deep sleep
void deep_sleep_mode(void)
{
    //disable_unused_peripherals();
    ESP_LOGI(TAG, "Entering deep sleep for 60 seconds...");
    esp_sleep_enable_timer_wakeup(60 * 1000000);
    esp_deep_sleep_start();
}

void print_mac_address(void)
{
    uint8_t mac[6];
    esp_wifi_get_mac(WIFI_IF_STA, mac);
    printf("WiFi STA MAC: %02X:%02X:%02X:%02X:%02X:%02X\n",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

void app_main(void)
{
    //ESP_ERROR_CHECK(nvs_flash_init());
    print_mac_address();


    //toggle_pin_50hz();
    //wifi_on_unconnected();
    //wifi_connected();
    //light_sleep_mode();
    // deep_sleep_mode();
}
