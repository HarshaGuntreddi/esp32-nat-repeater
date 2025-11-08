#include "esp_log.h"
#include "esp_system.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"

#include "wifi_config.h"
#include "nat_router.h"
#include "mac_acl.h"
#include "rate_limit.h"
#include "ota_update.h"
#include "mqtt_telemetry.h"
#include "wdt.h"
#include "dns_mdns_stub.h"

static const char *TAG = "main";

static esp_netif_t *s_sta = NULL;
static esp_netif_t *s_ap = NULL;

static void wifi_event_handler(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    (void)arg;
    ESP_LOGI(TAG, "wifi event base=%s id=%ld", base, (long)id);
    // you would handle connect/disconnect here and toggle nat / telemetry
}

void app_main(void)
{
    ESP_LOGI(TAG, "esp32 nat repeater boot");

    wdt_init();
    mac_acl_init();
    rate_limit_init(1000, 200);
    ota_init();
    mqtt_telemetry_init();

    ESP_ERROR_CHECK(esp_event_loop_create_default());

    ESP_ERROR_CHECK(esp_event_handler_instance_register(
        WIFI_EVENT,
        ESP_EVENT_ANY_ID,
        &wifi_event_handler,
        NULL,
        NULL));

    ESP_ERROR_CHECK(wifi_init_apsta(&s_sta, &s_ap));
    ESP_ERROR_CHECK(nat_router_init(s_sta, s_ap));
    ESP_ERROR_CHECK(dns_proxy_init());
    ESP_ERROR_CHECK(mdns_reflector_init());

    ESP_LOGI(TAG, "router up, entering main loop");

    while (1) {
        wdt_kick();
        mqtt_telemetry_publish_status();
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
