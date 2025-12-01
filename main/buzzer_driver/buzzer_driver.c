//
// Created by autoh on 22.10.2025.
//

#include <esp_log.h>
#include <stdio.h>
#include <smbus.h>

#include "hal/adc_types.h"

#include "buzzer_driver.h"
#include <soc/gpio_num.h>

#include "driver/ledc.h"
#include "esp_err.h"

#define delay(x) vTaskDelay(x / portTICK_PERIOD_MS);

esp_err_t buzzer_init(gpio_num_t pin) {
    ledc_timer_config_t timer = {
        .duty_resolution = LEDC_TIMER_10_BIT,
        .freq_hz = 2000,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER_0
    };
    ledc_timer_config(&timer);

    ledc_channel_config_t channel = {
        .channel = LEDC_CHANNEL_0,
        .duty = 512,
        .gpio_num = pin,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_sel = LEDC_TIMER_0
    };
    ledc_channel_config(&channel);
    return ESP_OK;
}

esp_err_t buzzer_beep(int freq, int duration_ms) {
    ledc_set_freq(LEDC_LOW_SPEED_MODE, LEDC_TIMER_0, freq);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 512);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    delay(duration_ms);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    return ESP_OK;
}

// Використання
// buzzer_beep(1000, 100); // звук "кліку"
// buzzer_beep(2000, 50);  // звук "пролистування"
