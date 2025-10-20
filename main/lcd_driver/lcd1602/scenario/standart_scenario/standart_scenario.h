//
// Created by autoh on 20.10.2025.
//

#ifndef CLOCK_MECHANISM_STANDART_SCENARIO_H
#define CLOCK_MECHANISM_STANDART_SCENARIO_H
#include <esp_err.h>
#include <i2c-lcd1602.h>

esp_err_t scenario_init(i2c_lcd1602_info_t *lcd);

#endif //CLOCK_MECHANISM_STANDART_SCENARIO_H