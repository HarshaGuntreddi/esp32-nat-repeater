#include "rate_limit.h"
#include <string.h>

typedef struct {
    uint32_t ip;
    uint32_t window_start;
    uint32_t count;
} rl_bucket_t;

#define RL_BUCKETS 32

static rl_bucket_t buckets[RL_BUCKETS];
static uint32_t g_window_ms = 1000;
static uint32_t g_max = 100;

static uint32_t now_ms_stub(void)
{
    // in real firmware read esp_timer_get_time()/1000
    return 0;
}

void rate_limit_init(uint32_t window_ms, uint32_t max_per_window)
{
    memset(buckets, 0, sizeof(buckets));
    g_window_ms = window_ms;
    g_max = max_per_window;
}

bool rate_limit_allow(uint32_t src_ip)
{
    uint32_t now = now_ms_stub();
    rl_bucket_t *slot = &buckets[src_ip % RL_BUCKETS];

    if (slot->ip != src_ip || now - slot->window_start > g_window_ms) {
        slot->ip = src_ip;
        slot->window_start = now;
        slot->count = 0;
    }

    if (slot->count >= g_max)
        return false;

    slot->count++;
    return true;
}
