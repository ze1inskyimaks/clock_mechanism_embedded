    //
    // Created by autoh on 20.10.2025.
    //

    #include "standart_scenario.h"

#include <esp_log.h>
    #include <lcd1602.h>
    #include <string.h>
    #include <wifi_protocol.h>

    #define WIFI_MENU_EXTRA 2
    #define MAX_SSID_LEN 32
    #define DEFAULT_SCAN_LIST_SIZE 10
    #define DEFAULT_SCAN_LIST_SIZE 10
    static char wifi_title_buffers[DEFAULT_SCAN_LIST_SIZE][MAX_SSID_LEN];
    static bool menu_wifi_initialized = false;

    #define ARRAY_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))
    static const char *TAG = "scenario";


    static uint16_t numberOfAP = DEFAULT_SCAN_LIST_SIZE;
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
        lcd_menu_t *parent_menu = get_current_menu();

        uint16_t actualAPs = 0;
        for (int i = 0; i < numberOfAP && i < DEFAULT_SCAN_LIST_SIZE; i++) {
            if (strlen((char*)ap_information[i].ssid) == 0) continue;

            strncpy(wifi_title_buffers[i], (char*)ap_information[i].ssid, MAX_SSID_LEN - 1);
            wifi_title_buffers[i][MAX_SSID_LEN - 1] = '\0';

            items_wifi[i].title = wifi_title_buffers[i];
            items_wifi[i].action = NULL;
            items_wifi[i].included_menu = NULL;

            actualAPs++;
        }

        if (!menu_wifi_initialized) {
            lcd_create_menu(&menu_wifi, lcd_info, items_wifi, actualAPs);
            menu_wifi.before_menu = parent_menu;
            menu_wifi_initialized = true;
        } else {
            for (int i = 0; i < actualAPs; i++) {
                menu_wifi.items[i].title = items_wifi[i].title;
                menu_wifi.items[i].action = NULL;
                menu_wifi.items[i].included_menu = NULL;
            }

            menu_wifi.item_count = actualAPs + WIFI_MENU_EXTRA;

            if (menu_wifi.selected_index >= menu_wifi.item_count) {
                menu_wifi.selected_index = 0;
            }
            menu_wifi.before_menu = parent_menu;
        }

        lcd_menu_render(&menu_wifi);
        return ESP_OK;
    }
