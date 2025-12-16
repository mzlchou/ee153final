// #include "driver/i2c.h"
// #include "esp_log.h"

// #define I2C_MASTER_SCL_IO           2
// #define I2C_MASTER_SDA_IO           3
// #define I2C_MASTER_NUM              I2C_NUM_0
// #define I2C_MASTER_FREQ_HZ          100000
// #define I2C_MASTER_TX_BUF_DISABLE   0
// #define I2C_MASTER_RX_BUF_DISABLE   0

// static const char *TAG = "i2c_scanner";

// void app_main(void)
// {
//     i2c_config_t conf = {
//         .mode = I2C_MODE_MASTER,
//         .sda_io_num = I2C_MASTER_SDA_IO,
//         .sda_pullup_en = GPIO_PULLUP_ENABLE,
//         .scl_io_num = I2C_MASTER_SCL_IO,
//         .scl_pullup_en = GPIO_PULLUP_ENABLE,
//         .master.clk_speed = I2C_MASTER_FREQ_HZ
//     };
//     i2c_param_config(I2C_MASTER_NUM, &conf);
//     i2c_driver_install(I2C_MASTER_NUM, conf.mode,
//                        I2C_MASTER_RX_BUF_DISABLE,
//                        I2C_MASTER_TX_BUF_DISABLE, 0);

//     ESP_LOGI(TAG, "Scanning I2C bus...");

//     for (uint8_t addr = 1; addr < 127; addr++) {
//         i2c_cmd_handle_t cmd = i2c_cmd_link_create();
//         i2c_master_start(cmd);
//         i2c_master_write_byte(cmd, (addr << 1) | I2C_MASTER_WRITE, true);
//         i2c_master_stop(cmd);

//         esp_err_t ret = i2c_master_cmd_begin(I2C_MASTER_NUM, cmd, 100 / portTICK_PERIOD_MS);
//         i2c_cmd_link_delete(cmd);

//         if (ret == ESP_OK) {
//             ESP_LOGI(TAG, "Found device at 0x%02X", addr);
//         }
//     }

//     ESP_LOGI(TAG, "Scan complete");
// }
