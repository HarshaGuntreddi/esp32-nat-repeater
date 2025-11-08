#include "wifi_config.h"
#include "esp_wifi.h"
#include "esp_log.h"
#include "nvs_flash.h"

static const char *TAG = "wifi";

esp_err_t wifi_init_apsta(esp_netif_t **out_sta, esp_netif_t **out_ap)
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    esp_netif_t *sta = esp_netif_create_default_wifi_sta();
    esp_netif_t *ap  = esp_netif_create_default_wifi_ap();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    wifi_config_t sta_cfg = { 0 };
    wifi_config_t ap_cfg = { 0 };

    // keep simple here, values from sdkconfig in real build
    snprintf((char *)sta_cfg.sta.ssid, sizeof(sta_cfg.sta.ssid), "%s", "uplink-ssid");
    snprintf((char *)sta_cfg.sta.password, sizeof(sta_cfg.sta.password), "%s", "uplink-pass");

    snprintf((char *)ap_cfg.ap.ssid, sizeof(ap_cfg.ap.ssid), "%s", "esp32-nat");
    ap_cfg.ap.ssid_len = 0;
    snprintf((char *)ap_cfg.ap.password, sizeof(ap_cfg.ap.password), "%s", "esp32-pass");
    ap_cfg.ap.max_connection = 10;
    ap_cfg.ap.authmode = WIFI_AUTH_WPA2_PSK;
    if (strlen("esp32-pass") == 0) {
        ap_cfg.ap.authmode = WIFI_AUTH_OPEN;
    }

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_APSTA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &sta_cfg));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &ap_cfg));
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_LOGI(TAG, "wifi ap+sta started");

    if (out_sta) *out_sta = sta;
    if (out_ap) *out_ap = ap;

    return ESP_OK;
}
