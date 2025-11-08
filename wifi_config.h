#pragma once

#include "esp_err.h"
#include "esp_netif.h"

esp_err_t wifi_init_apsta(esp_netif_t **out_sta, esp_netif_t **out_ap);
