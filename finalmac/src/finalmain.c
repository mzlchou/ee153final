// final version of ee153
#include "driver/i2c_master.h"


#include "minimal_wifi.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "mqtt_client.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


#include "esp_sleep.h"

//constants
#define WIFI_SSID      "Tufts_Wireless"
#define WIFI_PASS      ""
#define BROKER_URI     "mqtt://bell-iot.eecs.tufts.edu"

#define MQTT_TOPIC     "teamP/node0/update"

//pins for temp
#define I2C_MASTER_PORT     I2C_NUM_0
#define I2C_MASTER_SCL_IO   2
#define I2C_MASTER_SDA_IO   3
#define I2C_MASTER_FREQ_HZ  100000

#define PCT2075_ADDR        0x48
#define PCT2075_TEMP_REG    0x00

// Sleep time (1 hour)
#define SLEEP_TIME_SEC      3600

void app_main(void)
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    //WIFI
    wifi_connect(WIFI_SSID, WIFI_PASS);

    //MQTT
    esp_mqtt_client_config_t mqtt_cfg = {
        .broker.address.uri = BROKER_URI,
    };

    esp_mqtt_client_handle_t client = esp_mqtt_client_init(&mqtt_cfg);
    esp_mqtt_client_start(client);

    //i2c SETUP
    i2c_master_bus_config_t bus_cfg = {
        .i2c_port = I2C_MASTER_PORT,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .flags.enable_internal_pullup = true,
    };

    i2c_master_bus_handle_t bus_handle;
    i2c_new_master_bus(&bus_cfg, &bus_handle);

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address  = PCT2075_ADDR,
        .scl_speed_hz    = I2C_MASTER_FREQ_HZ,
    };

    i2c_master_dev_handle_t dev_handle;
    i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle);

    //TEMP
    uint8_t reg = PCT2075_TEMP_REG;
    uint8_t data[2];

    i2c_master_transmit(dev_handle, &reg, 1, 1000);
    i2c_master_receive(dev_handle, data, 2, 1000);

    int16_t raw = ((int16_t)data[0] << 8 | data[1]) >> 5;
    float temp_c = raw * 0.125f;

    //MQTT PAYLOAD
    char payload[128];
    snprintf(payload, sizeof(payload),
        "{\"measurements\":[[0,%.2f]],\"board_time\":0,\"heartbeat\":{\"status\":0}}",
        temp_c
    );

    //PUBLISH
    esp_mqtt_client_publish(
        client,
        MQTT_TOPIC,
        payload,
        0,
        0,
        0
    );

    //WAIT FOR TX
    vTaskDelay(pdMS_TO_TICKS(2000));

    //EEP SLEEP
    esp_sleep_enable_timer_wakeup(SLEEP_TIME_SEC * 1000000ULL);
    esp_deep_sleep_start();
}
