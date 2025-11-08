#include "mqtt_telemetry.h"
#include "esp_log.h"

// stub: wire to esp-mqtt in real build

static const char *TAG = "mqtt";

esp_err_t mqtt_telemetry_init(void)
{
    ESP_LOGI(TAG, "mqtt telemetry init (placeholder)");
    return ESP_OK;
}

void mqtt_telemetry_publish_status(void)
{
    ESP_LOGI(TAG, "mqtt publish status (uptime, clients, link, wdt)");
}
