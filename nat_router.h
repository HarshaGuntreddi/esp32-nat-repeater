#pragma once

#include "esp_err.h"
#include "esp_netif.h"

esp_err_t nat_router_init(esp_netif_t *sta, esp_netif_t *ap);
esp_err_t nat_router_enable_uplink(void);
esp_err_t nat_router_disable_uplink(void);
