#include "dns_mdns_stub.h"
#include "esp_log.h"

static const char *TAG = "dnsmdns";

esp_err_t dns_proxy_init(void)
{
    ESP_LOGI(TAG, "dns proxy init (placeholder: forward queries to uplink dns)");
    return ESP_OK;
}

esp_err_t mdns_reflector_init(void)
{
    ESP_LOGI(TAG, "mdns reflector init (placeholder: reflect .local between ap/sta)");
    return ESP_OK;
}
