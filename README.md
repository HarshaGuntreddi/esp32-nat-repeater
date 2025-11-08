esp32-nat-router-secure-repeater

what this is

single-folder firmware sketch

esp-idf 5.x
turn esp32 into:
- sta uplink + ap downlink
- nat router with hairpin (u-turn)
- dhcp server on ap side
- dns proxy
- basic mdns reflector
- mac acl
- simple rate limiting
- ota updates w/ rollback
- mqtt telemetry for remote health / stats
- watchdog for hang recovery

not production
no secrets checked in
but reads like a serious lab / github project
