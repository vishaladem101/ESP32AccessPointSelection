# ESP32 Access Point Selection (`esp32_ap_selector_bssid`)

## Problem Statement

In a workplace or client location, multiple Wi-Fi Access Points (APs) often share the **same Wi-Fi name (SSID) and password**.

By default, an ESP32 uses `WIFI_FAST_SCAN`, which stops scanning as soon as it finds the **first** AP matching the SSID and connects to it—even if that AP has a weak signal or is not the intended one.

This project (`esp32_ap_selector_bssid`) solves that by locking the ESP32 Wi-Fi station to a **specific target AP using its BSSID** (hardware MAC address), verifying the connected BSSID after obtaining an IP address, and automatically retrying/recovering if that AP becomes unavailable.

### Example

Suppose a location has **2 or more Access Points** (`AP1`, `AP2`) broadcasting the same SSID and password, and the ESP32 should always connect to `AP1`:
- **Default behavior:** The ESP32 may connect to `AP2` if it is detected first or has a stronger signal.
- **This project's behavior:** The ESP32 scans available APs matching `TARGET_SSID`, displays their BSSID, RSSI, and channel, and connects **only** to `TARGET_BSSID_STR`—even if another AP with the same SSID has a stronger signal.

---

## Project Structure

```text
ESP32AccessPointSelection/
├── .gitignore
├── README.md
└── esp32_ap_selector_bssid/
    ├── CMakeLists.txt
    ├── test_cases.md
    └── main/
        ├── CMakeLists.txt
        ├── esp32_ap_selector_bssid.c
        └── wifi_secrets.h          # You create this locally (ignored by Git)
```

---

## How It Works

1. **NVS & Wi-Fi Initialization (`initialize_nvs`, `initialize_wifi`)**
   - Initializes Non-Volatile Storage (NVS), TCP/IP (`esp_netif`), the default event loop, and the Wi-Fi driver in `WIFI_MODE_STA`.
   - Registers `wifi_event_handler` for `WIFI_EVENT` (`ESP_EVENT_ANY_ID`) and `IP_EVENT` (`IP_EVENT_STA_GOT_IP`).
2. **AP Scanning (`scan_access_points`)**
   - Performs a blocking Wi-Fi scan and prints every AP whose SSID matches `TARGET_SSID` along with its `BSSID`, `RSSI` (dBm), and `Channel`.
3. **BSSID Validation & Connection (`parse_bssid`, `connect_to_target_ap`)**
   - Parses `TARGET_BSSID_STR` (must be in `XX:XX:XX:XX:XX:XX` format). If the format is invalid, it logs `Invalid BSSID format!` and halts.
   - Configures `wifi_config_t` with `TARGET_SSID`, `WIFI_PASSWORD`, `wifi_config.sta.bssid_set = true`, and `target_bssid`, then starts the connection.
4. **Target BSSID Verification (`IP_EVENT_STA_GOT_IP`)**
   - Once an IP address is assigned, it calls `esp_wifi_sta_get_ap_info()` and compares the connected AP's BSSID with `target_bssid`.
   - If they match, it logs `Target BSSID verified` and resets the retry counter. If they do not match, it disconnects and triggers a retry.
5. **Disconnect Diagnostics & Retry Policy**
   - Logs descriptive messages for common disconnect reasons (`WIFI_REASON_NO_AP_FOUND`, `WIFI_REASON_AUTH_FAIL`, `WIFI_REASON_HANDSHAKE_TIMEOUT`, `WIFI_REASON_AUTH_EXPIRE`, or the raw reason code).
   - Retries up to **`MAX_RETRY` (5)** times with a **1-second** interval (`RETRY_INTERVAL_MS = 1000`).
   - If all 5 retries fail, it waits **3 minutes** (`RETRY_DELAY_MS = 180000`), resets the retry counter, and starts a new connection cycle without falling back to any other AP.

---

## Setup

### 1. Install ESP-IDF (Ubuntu/Debian)

```bash
echo "deb [trusted=yes] https://dl.espressif.com/dl/eim/apt/ stable main" | sudo tee /etc/apt/sources.list.d/espressif.list
sudo apt update
sudo apt install eim
```

Install and activate ESP-IDF (for example `v6.1.1`):

```bash
source ~/.espressif/v6.1.1/esp-idf/install.sh
source ~/.espressif/v6.1.1/esp-idf/export.sh
```

> **Note:** Run `source ~/.espressif/v6.1.1/esp-idf/export.sh` in every new terminal before using `idf.py`.

### 2. Clone the Repository

```bash
git clone git@github.com:vishaladem101/ESP32AccessPointSelection.git
cd ESP32AccessPointSelection/esp32_ap_selector_bssid
```

### 3. Create `wifi_secrets.h`

The source file `esp32_ap_selector_bssid/main/esp32_ap_selector_bssid.c` includes `"wifi_secrets.h"`, which is ignored by `.gitignore` so your Wi-Fi credentials are never committed to Git.

**Where to create it:**
`esp32_ap_selector_bssid/main/wifi_secrets.h`

**What to write inside `esp32_ap_selector_bssid/main/wifi_secrets.h`:**

```c
#ifndef WIFI_SECRETS_H
#define WIFI_SECRETS_H

#define TARGET_SSID      "YOUR_WIFI_SSID"
#define WIFI_PASSWORD    "YOUR_WIFI_PASSWORD"
#define TARGET_BSSID_STR "XX:XX:XX:XX:XX:XX"

#endif // WIFI_SECRETS_H
```

- `TARGET_SSID`: Exact Wi-Fi network name (SSID).
- `WIFI_PASSWORD`: Wi-Fi password for that SSID.
- `TARGET_BSSID_STR`: Target Access Point MAC address in `XX:XX:XX:XX:XX:XX` format (17 characters, colon-separated hexadecimal).

> **Optional — Save CPU/Boot Time (Skip Diagnostic Scan):** `scan_access_points()` only scans and prints nearby APs matching `TARGET_SSID` for debugging; `connect_to_target_ap()` does not depend on it. Before building, you can comment out `scan_access_points();` inside `app_main()` (along with the `static void scan_access_points(void)` definition to avoid unused-function compiler warnings) in `esp32_ap_selector_bssid/main/esp32_ap_selector_bssid.c` to connect directly to `TARGET_BSSID_STR` with the same retry and BSSID-verification behavior.

### 4. Build, Flash, and Monitor

From inside `esp32_ap_selector_bssid/`:

```bash
idf.py set-target esp32
idf.py -p /dev/ttyUSB0 build flash monitor
```

*(Replace `/dev/ttyUSB0` with your ESP32's serial port if different.)*

---

## Test Cases

All 8 test scenarios (`TC-01` through `TC-08`)—including initial connection, missing AP retry/cooldown cycles, AP power-cycling recovery (5 s and 30 s), stronger competing AP rejection, wrong password handling, and BSSID change detection—are documented with serial logs in [`esp32_ap_selector_bssid/test_cases.md`](esp32_ap_selector_bssid/test_cases.md).

---

## Practice Milestones (`esp32_ap_selector_01` – `esp32_ap_selector_05`)

Alongside the completed `esp32_ap_selector_bssid` project, this repository includes step-by-step practice projects following [`access_point_project.pdf`](access_point_project.pdf), with logs and observations recorded in `Milestones/`:

| Project | Milestone | Summary | Notes & Logs |
| :--- | :--- | :--- | :--- |
| `esp32_ap_selector_01/` | 1. Connect one board | Joins a single AP and logs SSID, BSSID, channel, and RSSI via `esp_wifi_sta_get_ap_info()` | [`01_connect_one_board.md`](Milestones/01_connect_one_board.md) |
| `esp32_ap_selector_02/` | 2. Reproduce the problem | Runs 20 restarts using default `WIFI_FAST_SCAN` to show random/weak AP selection | [`02_reproduce_the_problem.md`](Milestones/02_reproduce_the_problem.md) |
| `esp32_ap_selector_03/` | 3. Pick the strongest signal | Uses `WIFI_ALL_CHANNEL_SCAN` + `WIFI_CONNECT_AP_BY_SIGNAL` and records connection times across 20 restarts | [`03_pick_strongest_signal.md`](Milestones/03_pick_strongest_signal.md) |
| `esp32_ap_selector_04/` | 4. Prefer a chosen AP | Stores optional preferred BSSID in NVS (`set <BSSID>`, `clear`, `status`), falls back to strongest AP after 5 retries, and switches back after 2 consecutive healthy scans (`RSSI >= -75 dBm`) checked every `30 s` | [`04_prefer_choosen_access_point.md`](Milestones/04_prefer_choosen_access_point.md) |
| `esp32_ap_selector_05/` | 5. Survive failures | Retries `5` times (`1 s` interval), falls back to strongest AP, waits `30 s` between cycles when no AP is reachable, and automatically switches back when the preferred AP returns | [`05_survive_failures.md`](Milestones/05_survive_failures.md) |

### Setup for Any Milestone Project (`01`–`05`)

1. Create `wifi_secrets.h` inside the milestone's `main/` folder (ignored by Git):
   ```c
   #ifndef WIFI_SECRETS_H
   #define WIFI_SECRETS_H

   #define WIFI_SSID     "YOUR_WIFI_SSID"
   #define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

   #endif // WIFI_SECRETS_H
   ```
2. Build, flash, and monitor from that project's folder (e.g., `esp32_ap_selector_04/`):
   ```bash
   idf.py set-target esp32
   idf.py -p /dev/ttyUSB0 build flash monitor
   ```
3. **Milestone 4 Serial Commands** (in `idf.py monitor`, no rebuild needed):
   - `set XX:XX:XX:XX:XX:XX` — saves preferred BSSID to NVS (`wifi_cfg` / `pref_bssid`) and switches immediately
   - `clear` — removes preferred BSSID from NVS and reverts to strongest-AP selection
   - `status` — displays the stored preferred BSSID, fallback state, and current AP info
