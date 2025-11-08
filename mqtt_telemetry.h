#pragma once
#include "esp_err.h"

esp_err_t mqtt_telemetry_init(void);
void mqtt_telemetry_publish_status(void);
