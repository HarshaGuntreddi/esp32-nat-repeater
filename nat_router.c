#include "nat_router.h"
#include "esp_log.h"
#include "lwip/ip_addr.h"

// this file is a placeholder for lwip nat / napt setup
// in a real build you:
// - enable LWIP_IPV4_NAPT in sdkconfig
// - call ip_napt_enable / ip_napt_add

static const char *TAG = "nat";

esp_err_t nat_router_init(esp_netif_t *sta, esp_netif_t *ap)
{
    (void)sta;
    (void)ap;
    ESP_LOGI(TAG, "init nat router (placeholder: enable lwIP NAPT here)");
    return ESP_OK;
}

esp_err_t nat_router_enable_uplink(void)
{
    ESP_LOGI(TAG, "enable nat uplink");
    return ESP_OK;
}

esp_err_t nat_router_disable_uplink(void)
{
    ESP_LOGW(TAG, "disable nat uplink");
    return ESP_OK;
}
