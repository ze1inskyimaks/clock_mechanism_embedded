//
// Created by autoh on 06.10.2025.
//

#ifndef CLOCK_MECHANISM_LCD1602_H
#define CLOCK_MECHANISM_LCD1602_H
#include <esp_err.h>
#include <i2c-lcd1602.h>

esp_err_t lcd1602_init(i2c_lcd1602_info_t ** lcd_info);

typedef struct {
    const char *title;
    void (*action)(void);  // Функція, яка викликається при натисканні
} menu_item_t;

typedef struct {
    i2c_lcd1602_info_t *lcd;
    menu_item_t *items;
    int item_count;
    int selected_index;
} lcd_menu_t;

esp_err_t lcd_menu_init(lcd_menu_t *menu, i2c_lcd1602_info_t *lcd, menu_item_t *items, int count);
esp_err_t lcd_menu_update(lcd_menu_t *menu, int move);
esp_err_t lcd_menu_render(lcd_menu_t *menu);
esp_err_t lcd_menu_handle_click(lcd_menu_t *menu);

#endif //CLOCK_MECHANISM_LCD1602_H