wireless qa cheatsheet

- topology:
  uplink ap  <->  esp32 (sta+ap nat)  <->  client

- verify nat + hairpin:
  - connect client to esp32 ap
  - run http on uplink lan host
  - from client curl lan host, capture with wireshark:
    - src nat to esp32 uplink ip
    - response back, client reachable
  - test hairpin:
    - expose service via esp32 external ip
    - hit from same ap client → ensure u-turn nat works

- dhcp:
  - verify lease from esp32 range (e.g. 10.10.10.0/24)

- dns proxy:
  - set esp32 ap as dns for client
  - ensure queries forwarded to uplink and responses cached

- rate limit:
  - hammer api/mqtt from single client
  - expect drops/logs near configured max_per_window

- ota:
  - simulate ota endpoint, toggle build id
  - check esp32 can download and reboot (in real impl)

- telemetry:
  - subscribe to mqtt topic
  - watch uptime, mem, sta/ap rssi, client count, wdt resets
