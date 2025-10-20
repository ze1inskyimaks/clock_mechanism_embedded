#include <esp_log.h>
#include <stdio.h>
#include <smbus.h>
#include <i2c-lcd1602.h>
#include <lcd1602.h>
#include "hal/adc_types.h"
#include "controller-driver.h"

#define delay(x) vTaskDelay(x / portTICK_PERIOD_MS);
#define TAG "clock_mechanism"

#define VRX_Controller ADC_CHANNEL_0
#define VRY_Controller ADC_CHANNEL_3
#define SW GPIO_NUM_14

void action_wifi() { printf("WiFi selected\n"); }
void action_bluetooth() { printf("Bluetooth selected\n"); }
void action_settings() { printf("Settings selected\n"); }

void app_main(void) {
    i2c_lcd1602_info_t * lcd_info = nullptr;
    controller_config_t config = {
        .adc_channel_vrx_t = VRX_Controller,
        .adc_channel_vry_t = VRY_Controller,
        .pin_sw_t = SW
    };

    lcd1602_init(&lcd_info);
    controller_init(&config);

    i2c_lcd1602_home(lcd_info);
    i2c_lcd1602_write_string(lcd_info, "abcdefghijklmnopqrstuvwxyz0123456789.,-+ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    delay(1000);

    int x_coordination = 0, y_coordination = 0, sw_val = 0;

    menu_item_t items[] = {
        {"WiFi", action_wifi},
        {"Bluetooth", action_bluetooth},
        {"Settings", action_settings},
    };
    lcd_menu_t menu;
    lcd_menu_init(&menu, lcd_info, items, 3);

    ESP_LOGI(TAG, "display");
    while (1) {
        /*i2c_lcd1602_reset(lcd_info);
        i2c_lcd1602_clear(lcd_info);
        i2c_lcd1602_home(lcd_info);
        i2c_lcd1602_write_string(lcd_info, "hello");
        i2c_lcd1602_set_blink(lcd_info, false);
        i2c_lcd1602_set_backlight(lcd_info, true);
        i2c_lcd1602_set_cursor(lcd_info, true);
        delay(2500);
        i2c_lcd1602_clear(lcd_info);
        i2c_lcd1602_home(lcd_info);
        i2c_lcd1602_write_string(lcd_info, "bye");
        delay(2500);
        i2c_lcd1602_set_auto_scroll(lcd_info, true);
        i2c_lcd1602_clear(lcd_info);
        i2c_lcd1602_home(lcd_info);
        i2c_lcd1602_write_string(lcd_info, "abcdefghijklmnopqrstuvwxyz0123456789.,-+ABCDEFGHIJKLMNOPQRSTUVWXYZ");
        i2c_lcd1602_set_auto_scroll(lcd_info, false);
        delay(10000);
        controller_get_x_and_y(&x_coordination,&y_coordination, &sw_val);

        char buf[64];
        snprintf(buf, sizeof(buf), "x: %d y: %d sw: %d", x_coordination, y_coordination, sw_val);

        i2c_lcd1602_clear(lcd_info);
        i2c_lcd1602_home(lcd_info);
        i2c_lcd1602_write_string(lcd_info, buf);

        delay(500);*/

        controller_get_x_and_y(&x_coordination, &y_coordination, &sw_val);

        if (y_coordination < 1500) lcd_menu_update(&menu, -1); // вгору
        else if (y_coordination > 3000) lcd_menu_update(&menu, +1); // вниз

        if (sw_val == 1) lcd_menu_handle_click(&menu); // вибір

        delay(200);
    }
}
