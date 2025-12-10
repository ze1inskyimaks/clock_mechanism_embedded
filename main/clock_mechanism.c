#include <esp_log.h>
#include <esp_wifi_types_generic.h>
#include <stdio.h>
#include <smbus.h>
#include <i2c-lcd1602.h>
#include <lcd1602.h>
#include <standart_scenario.h>

#include "hal/adc_types.h"
#include "controller-driver.h"
#include "buzzer_driver.h"
#include <wifi_protocol.h>
#include <esp-now_protocol.h>

#define delay(x) vTaskDelay((x) / portTICK_PERIOD_MS)
#define ARRAY_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))
#define TAG "clock_mechanism"

#define DEFAULT_SCAN_LIST_SIZE 10

#define VRX_Controller ADC_CHANNEL_0
#define VRY_Controller ADC_CHANNEL_3
#define SW GPIO_NUM_14
#define BUZZER_PIN GPIO_NUM_18

void app_main(void) {
    ESP_LOGI(TAG, "Init GPIO");
    i2c_lcd1602_info_t * lcd_info = nullptr;
    controller_config_t config = {
        .adc_channel_vrx_t = VRX_Controller,
        .adc_channel_vry_t = VRY_Controller,
        .pin_sw_t = SW
    };

    ESP_LOGI(TAG, "Init LCD");
    ESP_ERROR_CHECK(lcd1602_init(&lcd_info));
    ESP_LOGI(TAG, "Init 1");
    ESP_ERROR_CHECK(controller_init(&config));
    ESP_LOGI(TAG, "Init 2");
    ESP_ERROR_CHECK(buzzer_init(BUZZER_PIN));

    ESP_LOGI(TAG, "Print Start Text");
    i2c_lcd1602_home(lcd_info);
    i2c_lcd1602_write_string(lcd_info, "Initialization!!!!!!!!!!!!");
    delay(500);

    int x_coordination = 0, y_coordination = 0, sw_val = 0;

    wifi_init();
    esp_now_initialization();
    scenario_init(lcd_info);
    while (1) {

        controller_get_x_and_y(&x_coordination, &y_coordination, &sw_val);

        if (y_coordination < 1500) lcd_menu_update(-1); // вгору
        else if (y_coordination > 3000) lcd_menu_update(+1); // вниз

        if (sw_val == 1) lcd_menu_handle_click(); // вибір

        delay(150);
        /*wifi_scan(&number, ap_info);
        for (int i = 0; i < number; i++) {
            ESP_LOGI(TAG, "SSID \t\t%s", ap_info[i].ssid);
            ESP_LOGI(TAG, "RSSI \t\t%d", ap_info[i].rssi);
            ESP_LOGI(TAG, "Channel \t\t%d", ap_info[i].primary);
        }
        delay(15000);*/
    }
}
