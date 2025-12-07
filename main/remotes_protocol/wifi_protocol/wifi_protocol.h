//
// Created by autoh on 03.12.2025.
//

#ifndef CLOCK_MECHANISM_WIFI_PROTOCOL_H
#define CLOCK_MECHANISM_WIFI_PROTOCOL_H
#include <esp_err.h>
#include <esp_wifi_types_generic.h>
#include <stdbool.h>

typedef struct {
    char *wifi_ssid;
    char *wifi_password;
} wifi_protocol_config_t;

esp_err_t wifi_config_init(wifi_protocol_config_t *config);

esp_err_t wifi_init();
esp_err_t wifi_scan(uint16_t *number, wifi_ap_record_t *ap_info);

#endif //CLOCK_MECHANISM_WIFI_PROTOCOL_H