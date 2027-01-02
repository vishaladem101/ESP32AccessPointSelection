# Milestone 5: Survive Failures

## 1. Reconnect after a disconnect, waiting longer between repeated attempts
- On disconnect, the ESP32 retries up to `5` times (`MAX_RETRY = 5`) with a `1 s` delay (`RETRY_INTERVAL_MS = 1000`) between attempts.
- If the preferred BSSID is unreachable after `5` tries, it falls back to the strongest AP (`bssid_set = false`, `WIFI_ALL_CHANNEL_SCAN`, `WIFI_CONNECT_AP_BY_SIGNAL`).
- If all retries fail (no AP available), it waits **`30 s`** (`RETRY_CYCLE_DELAY_MS = 30000`) and restarts the connection cycle until an AP comes online.

## 2. Test Cases

### Test 1: Power off the preferred access point, then power it on again
- Preferred BSSID `42:C3:14:4B:EE:DA` was turned off at boot; after `5` retries (`reason code: 201`), it fell back to `40:1C:83:DB:5F:A6`.
- After turning `42:C3:14:4B:EE:DA` back on, it passed `2` consecutive `30 s` checks (`RSSI: -34 dBm`) and switched back automatically.

```text
I (707) AP_SELECTOR_M5: Scanning for APs matching SSID: karthik_4G...
I (3207) AP_SELECTOR_M5: Scanned AP[0]: BSSID=40:1C:83:DB:5F:A6 | Ch=1 | RSSI=-21 dBm
I (3207) AP_SELECTOR_M5: Scanned AP[1]: BSSID=00:67:62:A3:C0:31 | Ch=1 | RSSI=-71 dBm
I (3237) AP_SELECTOR_M5: Connecting to preferred BSSID from NVS: 42:C3:14:4B:EE:DA
W (5657) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (5697) AP_SELECTOR_M5: Retry 1/5 in 1000 ms...
W (9057) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (9097) AP_SELECTOR_M5: Retry 2/5 in 1000 ms...
W (12457) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (12497) AP_SELECTOR_M5: Retry 3/5 in 1000 ms...
W (15857) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (15897) AP_SELECTOR_M5: Retry 4/5 in 1000 ms...
W (19257) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (19297) AP_SELECTOR_M5: Retry 5/5 in 1000 ms...
W (22657) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (22697) AP_SELECTOR_M5: Preferred BSSID unreachable after 5 tries. Falling back to strongest AP...
I (25877) AP_SELECTOR_M5: Connected to AP (waiting for IP...)
I (26877) AP_SELECTOR_M5: Got IP: 10.42.0.156
I (26877) AP_SELECTOR_M5: Connected! SSID: karthik_4G | BSSID: 40:1C:83:DB:5F:A6 | Channel: 1 | RSSI: -33 dBm
I (56837) AP_SELECTOR_M5: Fallback check: scanning for preferred BSSID...
I (59037) AP_SELECTOR_M5: Preferred AP found (RSSI: -34 dBm)
I (59037) AP_SELECTOR_M5: Preferred AP healthy (1/2)
I (89037) AP_SELECTOR_M5: Fallback check: scanning for preferred BSSID...
I (91237) AP_SELECTOR_M5: Preferred AP found (RSSI: -34 dBm)
I (91237) AP_SELECTOR_M5: Preferred AP healthy (2/2)
I (91237) AP_SELECTOR_M5: Preferred AP is stable! Switching back...
I (91427) AP_SELECTOR_M5: Connecting to preferred BSSID from NVS: 42:C3:14:4B:EE:DA
I (93097) AP_SELECTOR_M5: Connected to AP (waiting for IP...)
I (94117) AP_SELECTOR_M5: Got IP: 172.20.149.64
I (94117) AP_SELECTOR_M5: Connected! SSID: karthik_4G | BSSID: 42:C3:14:4B:EE:DA | Channel: 11 | RSSI: -32 dBm
```

### Test 2: Power the boards before the access points
- ESP32 booted while `42:C3:14:4B:EE:DA` was off (and fallback could not complete). After exhausting retries, it waited `30 s` (`30000 ms`) and restarted the cycle, connecting to `42:C3:14:4B:EE:DA` once powered on.

```text
I (3207) AP_SELECTOR_M5: Connecting to preferred BSSID from NVS: 42:C3:14:4B:EE:DA
W (5637) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (5677) AP_SELECTOR_M5: Retry 1/5 in 1000 ms...
W (9037) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (9077) AP_SELECTOR_M5: Retry 2/5 in 1000 ms...
W (12437) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (12477) AP_SELECTOR_M5: Retry 3/5 in 1000 ms...
W (15837) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (15877) AP_SELECTOR_M5: Retry 4/5 in 1000 ms...
W (19237) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (19277) AP_SELECTOR_M5: Retry 5/5 in 1000 ms...
W (22637) AP_SELECTOR_M5: Disconnected (reason code: 201)
W (22677) AP_SELECTOR_M5: Preferred BSSID unreachable after 5 tries. Falling back to strongest AP...
I (22697) AP_SELECTOR_M5: Connecting to strongest AP (bssid_set = false)
W (28177) AP_SELECTOR_M5: Disconnected (reason code: 15)
W (28197) AP_SELECTOR_M5: Retry 1/5 in 1000 ms...
W (34627) AP_SELECTOR_M5: Disconnected (reason code: 15)
W (34647) AP_SELECTOR_M5: Retry 2/5 in 1000 ms...
W (41077) AP_SELECTOR_M5: Disconnected (reason code: 15)
W (41097) AP_SELECTOR_M5: Retry 3/5 in 1000 ms...
W (47567) AP_SELECTOR_M5: Disconnected (reason code: 15)
W (47597) AP_SELECTOR_M5: Retry 4/5 in 1000 ms...
W (54017) AP_SELECTOR_M5: Disconnected (reason code: 15)
W (54047) AP_SELECTOR_M5: Retry 5/5 in 1000 ms...
W (60477) AP_SELECTOR_M5: Disconnected (reason code: 15)
E (60497) AP_SELECTOR_M5: All retries failed. Waiting 30000 ms before restarting cycle...
I (90447) AP_SELECTOR_M5: Restarting connection cycle...
I (90467) AP_SELECTOR_M5: Connecting to preferred BSSID from NVS: 42:C3:14:4B:EE:DA
I (91237) AP_SELECTOR_M5: Connected to AP (waiting for IP...)
I (92267) AP_SELECTOR_M5: Got IP: 172.20.149.64
I (92267) AP_SELECTOR_M5: Connected! SSID: karthik_4G | BSSID: 42:C3:14:4B:EE:DA | Channel: 6 | RSSI: -35 dBm
```

## 3. Documentation
- Setup and milestone summary documented in [`README.md`](../README.md) — **Done**
