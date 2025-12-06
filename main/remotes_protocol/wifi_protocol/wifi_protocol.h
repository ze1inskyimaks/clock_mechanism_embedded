//
// Created by autoh on 03.12.2025.
//

#ifndef CLOCK_MECHANISM_WIFI_PROTOCOL_H
#define CLOCK_MECHANISM_WIFI_PROTOCOL_H
#include <esp_err.h>
#include <stdbool.h>

typedef struct {
    char *wifi_ssid;
    char *wifi_password;
} wifi_protocol_config_t;

esp_err_t wifi_config_init(wifi_protocol_config_t *config);

esp_err_t wifi_init();
void wifi_scan();

#endif //CLOCK_MECHANISM_WIFI_PROTOCOL_H