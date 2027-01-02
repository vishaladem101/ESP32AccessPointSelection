# Milestone 4: Prefer a Chosen Access Point

## 1. Add an optional preferred BSSID, using `bssid_set` and `bssid`

On boot, `connect_to_wifi()` loads the optional preferred BSSID from NVS (`load_preferred_bssid_from_nvs()`).
- If a preferred BSSID is stored, it sets `wifi_config.sta.bssid_set = true` and `wifi_config.sta.bssid`.
- If no preferred BSSID is stored (or after `clear`), it connects to the strongest AP (`bssid_set = false`, `WIFI_ALL_CHANNEL_SCAN`, `WIFI_CONNECT_AP_BY_SIGNAL`).

### Logs (Preferred BSSID reachable — connects even when another AP has stronger RSSI)

```text
I (705) AP_SELECTOR_M4: Scanning for APs matching SSID: karthik_4G...
I (3205) AP_SELECTOR_M4: Scanned AP[0]: BSSID=02:A4:7C:19:3E:11 | Ch=6 | RSSI=-22 dBm
I (3205) AP_SELECTOR_M4: Scanned AP[1]: BSSID=12:8E:3B:70:C4:33 | Ch=1 | RSSI=-35 dBm
I (3205) AP_SELECTOR_M4: Scanned AP[2]: BSSID=0A:51:9D:44:82:22 | Ch=1 | RSSI=-70 dBm
I (3225) AP_SELECTOR_M4: Connecting to preferred BSSID: 12:8E:3B:70:C4:33
I (6775) AP_SELECTOR_M4: Got IP: 10.42.0.156
I (6775) AP_SELECTOR_M4: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -33 dBm
```

## 2. If it can’t be reached after a few tries, join the strongest access point with the same name

After `MAX_RETRY` (`5`) failed attempts on the preferred BSSID (`reason code: 201` / `WIFI_REASON_NO_AP_FOUND`), `wifi_event_handler()` calls `connect_to_strongest_ap()`, which clears `bssid_set = false` and uses `WIFI_ALL_CHANNEL_SCAN` + `WIFI_CONNECT_AP_BY_SIGNAL`.

### Logs (Preferred BSSID off — falls back to strongest AP)

```text
I (705) AP_SELECTOR_M4: Scanning for APs matching SSID: karthik_4G...
I (3215) AP_SELECTOR_M4: Scanned AP[0]: BSSID=02:A4:7C:19:3E:11 | Ch=6 | RSSI=-22 dBm
I (3215) AP_SELECTOR_M4: Scanned AP[1]: BSSID=0A:51:9D:44:82:22 | Ch=1 | RSSI=-69 dBm
I (3225) AP_SELECTOR_M4: Connecting to preferred BSSID: 12:8E:3B:70:C4:33
W (5645) AP_SELECTOR_M4: Disconnected (reason code: 201)
I (5645) AP_SELECTOR_M4: Retrying connection (1/5)...
W (8065) AP_SELECTOR_M4: Disconnected (reason code: 201)
I (8065) AP_SELECTOR_M4: Retrying connection (2/5)...
W (10485) AP_SELECTOR_M4: Disconnected (reason code: 201)
I (10485) AP_SELECTOR_M4: Retrying connection (3/5)...
W (12895) AP_SELECTOR_M4: Disconnected (reason code: 201)
I (12895) AP_SELECTOR_M4: Retrying connection (4/5)...
W (15315) AP_SELECTOR_M4: Disconnected (reason code: 201)
I (15315) AP_SELECTOR_M4: Retrying connection (5/5)...
W (17735) AP_SELECTOR_M4: Disconnected (reason code: 201)
W (17735) AP_SELECTOR_M4: Preferred BSSID unreachable after 5 tries. Falling back to strongest AP...
I (21305) AP_SELECTOR_M4: Got IP: 172.20.149.64
I (21305) AP_SELECTOR_M4: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -22 dBm
```

## 3. Decide when a board should go back to the preferred one, and write down why

- **Decision:** While connected in fallback mode (`s_in_fallback && s_is_connected`), `check_switch_back_to_preferred()` scans every **`30 s`** (`SWITCH_BACK_CHECK_MS = 30000`) and switches back to the preferred BSSID only after seeing it with **`RSSI >= -75 dBm`** (`SWITCH_BACK_MIN_RSSI`) for **`2` consecutive scans** (`SWITCH_BACK_STABLE_SCANS`) (~`60 s` total).
- **Why:** Checking periodically lets the board return automatically once a rebooted/offline preferred AP comes back online, while requiring a healthy RSSI across 2 consecutive scans prevents ping-ponging if the AP is still starting up or hovering at weak signal.

## 4. Store the preferred BSSID in flash (NVS), so changing it needs no rebuild

- **Implementation:** Stored in NVS namespace `wifi_cfg` under key `pref_bssid` using `save_preferred_bssid_to_nvs()`, `load_preferred_bssid_from_nvs()`, and `clear_preferred_bssid_in_nvs()`.
- **Serial commands (no rebuild needed):**
  - `set XX:XX:XX:XX:XX:XX` — saves the preferred BSSID to NVS and switches to it immediately.
  - `clear` — erases `pref_bssid` from NVS and reverts to strongest-AP selection.
  - `status` — displays the stored preferred BSSID, fallback state, and current AP info.

```text
I (278256) AP_SELECTOR_M4: Got IP: 192.168.29.153
I (278256) AP_SELECTOR_M4: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -66 dBm
status
I (288316) AP_SELECTOR_M4: Preferred BSSID: 12:8E:3B:70:C4:33 | Fallback: YES
I (288316) AP_SELECTOR_M4: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -81 dBm
```