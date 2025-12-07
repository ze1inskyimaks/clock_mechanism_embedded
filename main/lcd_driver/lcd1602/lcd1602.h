//
// Created by autoh on 06.10.2025.
//

#ifndef CLOCK_MECHANISM_LCD1602_H
#define CLOCK_MECHANISM_LCD1602_H
#include <esp_err.h>
#include <i2c-lcd1602.h>

typedef struct lcd_menu_t lcd_menu_t;
typedef struct menu_item_t menu_item_t;

struct menu_item_t {
    char *title;
    esp_err_t (*action)(void);
    lcd_menu_t *included_menu;
};

struct lcd_menu_t {
    i2c_lcd1602_info_t *lcd;
    lcd_menu_t *before_menu;
    menu_item_t *items;
    int item_count;
    int selected_index;
};

esp_err_t lcd1602_init(i2c_lcd1602_info_t ** lcd_info);
esp_err_t lcd_menu_update(int move);
esp_err_t lcd_menu_render(lcd_menu_t *menu);
esp_err_t lcd_menu_handle_click();

esp_err_t lcd_create_menu(lcd_menu_t *menu, i2c_lcd1602_info_t *lcd, menu_item_t *items, int count);

lcd_menu_t* get_current_menu();
#endif //CLOCK_MECHANISM_LCD1602_H