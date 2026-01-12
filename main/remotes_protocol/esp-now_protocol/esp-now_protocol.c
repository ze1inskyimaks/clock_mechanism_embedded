#include "esp-now_protocol.h"

#include <esp_log.h>

#include "esp_now.h"
#include "esp_wifi.h"

static const char *TAG = "esp_now";

void recv_cb(const esp_now_recv_info_t *info, const uint8_t *data, int len);
void send_cb(const esp_now_send_info_t *info);

esp_err_t esp_now_initialization() {
    wifi_mode_t mode;
    esp_err_t err = esp_wifi_get_mode(&mode);

    if (err == ESP_ERR_WIFI_NOT_INIT) {
        ESP_LOGE(TAG, "WiFi is NOT initialized!");
        return ESP_FAIL;
    }

    ESP_ERROR_CHECK(esp_now_init());
    esp_now_register_recv_cb(recv_cb);

    return ESP_OK;
}

void add_peer_if_needed(const uint8_t *mac)
{
    ESP_LOGI(TAG, "Peering already going");
    esp_now_peer_info_t peer;
    memset(&peer, 0, sizeof(peer));

    memcpy(peer.peer_addr, mac, 6);
    peer.channel = 0;
    peer.encrypt = false;

    if (esp_now_is_peer_exist(mac)) {
        ESP_LOGI(TAG, "Peer already exists");
        return;
    }

    if (esp_now_add_peer(&peer) == ESP_OK) {
        ESP_LOGI(TAG, "Added new peer: %02X:%02X:%02X:%02X:%02X:%02X",
                 mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    } else {
        ESP_LOGE(TAG, "Failed to add peer");
    }
}

void recv_cb(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
    const uint8_t *mac = info->src_addr;

    ESP_LOGI(TAG, "Recv from %02X:%02X:%02X:%02X:%02X:%02X, len=%d",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5], len);

    add_peer_if_needed(mac);

    if (len != sizeof(dht_data_t)) {
        ESP_LOGW(TAG, "Invalid packet size: %d, when needed size %d", len, sizeof(dht_data_t));
        return;
    }

    char buf[64];
    memcpy(buf, data, len);
    buf[len] = 0;
    ESP_LOGI(TAG, "Data: %s", buf);

    dht_data_t dht_data;
    memcpy(&dht_data, data, sizeof(dht_data));

    ESP_LOGI(TAG,
        "FROM %02X:%02X:%02X:%02X:%02X:%02X → T=%d°C  H=%d%%",
        info->src_addr[0], info->src_addr[1], info->src_addr[2],
        info->src_addr[3], info->src_addr[4], info->src_addr[5],
        dht_data.temperature, dht_data.humidity
    );
}

void send_cb(const esp_now_send_info_t *info)
{
    const uint8_t *mac = info->des_addr;

    ESP_LOGI(TAG,
             "SEND → %02X:%02X:%02X:%02X:%02X:%02X | status=%d",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5],
             info->tx_status);
}