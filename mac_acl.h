#pragma once

#include "esp_err.h"
#include "esp_wifi_types.h"

void mac_acl_init(void);
bool mac_acl_is_allowed(const uint8_t mac[6]);
