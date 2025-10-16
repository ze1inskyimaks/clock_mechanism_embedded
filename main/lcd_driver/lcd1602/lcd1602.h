//
// Created by autoh on 06.10.2025.
//

#ifndef CLOCK_MECHANISM_LCD1602_H
#define CLOCK_MECHANISM_LCD1602_H
#include <esp_err.h>
#include <i2c-lcd1602.h>

esp_err_t lcd1602_init(i2c_lcd1602_info_t ** lcd_info);

#endif //CLOCK_MECHANISM_LCD1602_H