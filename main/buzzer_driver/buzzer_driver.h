//
// Created by autoh on 22.10.2025.
//

#ifndef CLOCK_MECHANISM_BUZZER_DRIVER_H
#define CLOCK_MECHANISM_BUZZER_DRIVER_H

#include <esp_err.h>
#include <soc/gpio_num.h>

esp_err_t buzzer_init(gpio_num_t pin);

esp_err_t buzzer_beep(int freq, int duration_ms);

#endif //CLOCK_MECHANISM_BUZZER_DRIVER_H