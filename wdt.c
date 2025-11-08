#include "wdt.h"
#include "esp_task_wdt.h"
#include "esp_log.h"

static const char *TAG = "wdt";

void wdt_init(void)
{
    esp_task_wdt_init(10, true);
    esp_task_wdt_add(NULL);
    ESP_LOGI(TAG, "task wdt init");
}

void wdt_kick(void)
{
    esp_task_wdt_reset();
}
