#include "ota_update.h"
#include "esp_https_ota.h"
#include "esp_log.h"

static const char *TAG = "ota";

esp_err_t ota_init(void)
{
    ESP_LOGI(TAG, "ota init (placeholder)");
    return ESP_OK;
}

void ota_poll(void)
{
    // in real build:
    // - check mqtt flag or timer
    // - call esp_https_ota with server url
    // - rely on bootloader for rollback
}
