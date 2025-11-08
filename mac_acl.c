#include "mac_acl.h"
#include <string.h>

static uint8_t allow_all = 1;

// placeholder: maintain in-ram allow/deny list
// for now: allow all, hook for real lab

void mac_acl_init(void)
{
    allow_all = 1;
}

bool mac_acl_is_allowed(const uint8_t mac[6])
{
    (void)mac;
    return allow_all != 0;
}
