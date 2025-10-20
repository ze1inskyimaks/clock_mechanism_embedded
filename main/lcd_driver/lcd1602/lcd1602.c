#include "lcd1602.h"

#include <esp_err.h>
#include <esp_log.h>
#include "driver/i2c.h"

#include "smbus.h"
#include "i2c-lcd1602.h"
#include "controller-driver.h"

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

esp_err_t lcd_menu_init(lcd_menu_t *menu, i2c_lcd1602_info_t *lcd, menu_item_t *items, int count) {
    if (!menu || !lcd || !items) return ESP_ERR_INVALID_ARG;
    menu->lcd = lcd;
    menu->items = items;
    menu->item_count = count;
    menu->selected_index = 0;
    return lcd_menu_render(menu);
}

esp_err_t lcd_menu_render(lcd_menu_t *menu) {
    i2c_lcd1602_clear(menu->lcd);
    i2c_lcd1602_home(menu->lcd);

    int start = menu->selected_index;
    int next = (start + 1) % menu->item_count;

    // Поточний пункт зі стрілкою
    char line1[17];
    snprintf(line1, sizeof(line1), ">%s", menu->items[start].title);
    i2c_lcd1602_write_string(menu->lcd, line1);

    // Другий пункт нижче
    i2c_lcd1602_move_cursor(menu->lcd, 0, 1);
    i2c_lcd1602_write_string(menu->lcd, menu->items[next].title);
    return ESP_OK;
}

esp_err_t lcd_menu_update(lcd_menu_t *menu, int move) {
    menu->selected_index += move;
    if (menu->selected_index < 0)
        menu->selected_index = menu->item_count - 1;
    else if (menu->selected_index >= menu->item_count)
        menu->selected_index = 0;
    return lcd_menu_render(menu);
}

esp_err_t lcd_menu_handle_click(lcd_menu_t *menu) {
    if (menu->items[menu->selected_index].action)
        menu->items[menu->selected_index].action();
    return ESP_OK;
}
