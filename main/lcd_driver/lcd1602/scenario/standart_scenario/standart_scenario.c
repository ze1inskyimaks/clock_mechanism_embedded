    //
    // Created by autoh on 20.10.2025.
    //

    #include "standart_scenario.h"

#include <esp_log.h>
    #include <lcd1602.h>
    #include <string.h>
    #include <wifi_protocol.h>

    #define DEFAULT_SCAN_LIST_SIZE 10
    #define ARRAY_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))
    static const char *TAG = "scenario";


    static uint16_t numberOfAP = DEFAULT_SCAN_LIST_SIZE;
    static uint16_t last_numberOfAP = 0;
    static wifi_ap_record_t ap_information[DEFAULT_SCAN_LIST_SIZE];

    esp_err_t action_wifi();
    //static esp_err_t action_settings() { printf("Settings selected\n");  return ESP_OK; }

    void free_wifi_menu_items(void);

    static i2c_lcd1602_info_t *lcd_info = NULL;

    static lcd_menu_t menu;
    static lcd_menu_t included_menu;
    static lcd_menu_t menu_in_included_menu;
    static lcd_menu_t menu_wifi;

static menu_item_t items[] = {
    {"Bluetooth", NULL, &menu_in_included_menu},
    {"Settings", NULL, &included_menu},
    {"WiFi", action_wifi, NULL},
};
static menu_item_t items_settings[] = {
    {"SA", NULL, &menu_in_included_menu},
    {"sa", NULL, NULL},
    {"WiFi", action_wifi, NULL},
};
static menu_item_t items_in_included_menu_in_included[] = {
    {"A", NULL, NULL},
    {"a", NULL, NULL},
};
    static menu_item_t items_wifi[DEFAULT_SCAN_LIST_SIZE];

    esp_err_t scenario_init(i2c_lcd1602_info_t *lcd) {
        lcd_info = lcd;
        lcd_create_menu(&menu, lcd, items, ARRAY_LEN(items));
        lcd_create_menu(&included_menu, lcd, items_settings, ARRAY_LEN(items_settings));
        lcd_create_menu(&menu_in_included_menu, lcd, items_in_included_menu_in_included, ARRAY_LEN(items_in_included_menu_in_included));
        lcd_menu_render(&menu);
        return ESP_OK;
    }

    esp_err_t action_wifi() {
        ESP_ERROR_CHECK(wifi_scan(&numberOfAP, ap_information));

        free_wifi_menu_items();
        memset(items_wifi, 0, sizeof(items_wifi));
        for(int i = 0; i < numberOfAP && i < DEFAULT_SCAN_LIST_SIZE; i++) {
            size_t len = strlen((char*)ap_information[i].ssid) + 1;
            items_wifi[i].title = malloc(len);
            if (items_wifi[i].title) {
                snprintf(items_wifi[i].title, len, "%s", ap_information[i].ssid);
            } else {
                ESP_LOGE(TAG, "Error with memory malloc");
            numberOfAP = i;
            break;
        }
        }

        last_numberOfAP = numberOfAP;
        lcd_create_menu(&menu_wifi, lcd_info, items_wifi, (int)numberOfAP);

        menu_wifi.before_menu = get_current_menu();

        lcd_menu_render(&menu_wifi);
        return ESP_OK;
    }

    void free_wifi_menu_items(void) {
        for (int i = 0; i < last_numberOfAP; i++) {
            if (items_wifi[i].title) {
                free(items_wifi[i].title);
                items_wifi[i].title = NULL;
            }
        }
        last_numberOfAP = 0;
    }
