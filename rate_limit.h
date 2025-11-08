#pragma once
#include <stdint.h>
#include <stdbool.h>

void rate_limit_init(uint32_t window_ms, uint32_t max_per_window);
bool rate_limit_allow(uint32_t src_ip);
