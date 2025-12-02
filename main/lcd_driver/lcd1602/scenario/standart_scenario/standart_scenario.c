//
// Created by autoh on 20.10.2025.
//

#include "standart_scenario.h"

#include <lcd1602.h>

#define ARRAY_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))

static esp_err_t action_wifi() { printf("WiFi selected\n"); return ESP_OK; }
static esp_err_t action_bluetooth() { printf("Bluetooth selected\n");  return ESP_OK; }
static esp_err_t action_settings() { printf("Settings selected\n");  return ESP_OK; }

static i2c_lcd1602_info_t *lcd_info = NULL;

esp_err_t scenario_init(i2c_lcd1602_info_t *lcd) {
    lcd_info = lcd;
    static lcd_menu_t menu;
    static lcd_menu_t included_menu;
    static lcd_menu_t menu_in_included_menu;
    static menu_item_t items[] = {
        {"Bluetooth", action_bluetooth, NULL},
        {"WiFi", action_wifi, &included_menu},
        {"Settings", action_settings, NULL},
    };
    static menu_item_t items_in_included_menu[] = {
        {"SA", action_wifi, &menu_in_included_menu},
        {"sa", action_bluetooth, NULL},
    };
    static menu_item_t items_in_included_menu_in_included[] = {
        {"A", action_wifi, NULL},
        {"a", action_bluetooth, NULL},
    };
    lcd_create_menu(&menu, lcd, items, ARRAY_LEN(items));
    lcd_create_menu(&included_menu, lcd, items_in_included_menu, ARRAY_LEN(items_in_included_menu));
    lcd_create_menu(&menu_in_included_menu, lcd, items_in_included_menu_in_included, ARRAY_LEN(items_in_included_menu_in_included));
    lcd_menu_render(&menu);
    return ESP_OK;
}
