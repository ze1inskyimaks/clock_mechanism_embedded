#include "lcd1602.h"

#include <esp_err.h>
#include <esp_log.h>
#include "driver/i2c.h"
#include "smbus.h"
#include "i2c-lcd1602.h"

#define TAG "lcd1602"

// LCD1602
#define LCD_NUM_ROWS               2
#define LCD_NUM_COLUMNS            16
#define LCD_NUM_VISIBLE_COLUMNS    16

// I2C
#define I2C_MASTER_NUM        I2C_NUM_0
#define I2C_MASTER_SDA_IO     21
#define I2C_MASTER_SCL_IO     22
#define I2C_MASTER_FREQ_HZ    100000
#define I2C_MASTER_TX_BUF_LEN 0
#define I2C_MASTER_RX_BUF_LEN 0

#define LCD_I2C_ADDRESS 0x27

static esp_err_t i2c_master_init(void);

esp_err_t lcd1602_init(i2c_lcd1602_info_t **lcd_info) {
    ESP_ERROR_CHECK(i2c_master_init());

    // SMBus
    smbus_info_t *smbus_info = smbus_malloc();
    ESP_ERROR_CHECK(smbus_init(smbus_info, I2C_MASTER_NUM, LCD_I2C_ADDRESS));
    ESP_ERROR_CHECK(smbus_set_timeout(smbus_info, 1000 / portTICK_PERIOD_MS));

    // LCD1602
    *lcd_info = malloc(sizeof(i2c_lcd1602_info_t));
    ESP_ERROR_CHECK(i2c_lcd1602_init(*lcd_info, smbus_info, true,
                                     LCD_NUM_ROWS, LCD_NUM_COLUMNS, LCD_NUM_VISIBLE_COLUMNS));
    ESP_ERROR_CHECK(i2c_lcd1602_reset(*lcd_info));

    ESP_LOGI(TAG, "LCD1602 initialized at address 0x%02X", LCD_I2C_ADDRESS);

    return ESP_OK;
}

static esp_err_t i2c_master_init(void) {
    i2c_config_t conf = {0};
    conf.mode = I2C_MODE_MASTER;
    conf.sda_io_num = I2C_MASTER_SDA_IO;
    conf.scl_io_num = I2C_MASTER_SCL_IO;
    conf.sda_pullup_en = GPIO_PULLUP_DISABLE;
    conf.scl_pullup_en = GPIO_PULLUP_DISABLE;
    conf.master.clk_speed = I2C_MASTER_FREQ_HZ;

    ESP_ERROR_CHECK(i2c_param_config(I2C_MASTER_NUM, &conf));
    ESP_ERROR_CHECK(i2c_driver_install(I2C_MASTER_NUM, conf.mode,
                                       I2C_MASTER_RX_BUF_LEN,
                                       I2C_MASTER_TX_BUF_LEN, 0));

    ESP_LOGI(TAG, "I2C initialized on SDA=%d SCL=%d", I2C_MASTER_SDA_IO, I2C_MASTER_SCL_IO);

    return ESP_OK;
}
