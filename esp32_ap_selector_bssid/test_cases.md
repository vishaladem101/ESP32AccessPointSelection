# Test Cases — `esp32_ap_selector_bssid`

| Test Case | Scenario | Status |
| :--- | :--- | :--- |
| **TC-01** | Verify connection to the configured target AP. | Tested |
| **TC-02** | Verify behaviour when the target AP is unavailable during initial connection. | Tested |
| **TC-03** | Verify reconnection when the connected AP got disabled and enabled after 5 seconds. | Tested |
| **TC-04** | Verify reconnection when the connected AP got disabled and enabled after 30 seconds. | Tested |
| **TC-05** | Verify connection behaviour when both APs are available. | Tested |
| **TC-06** | Verify connection to the target AP despite its weaker signal strength. | Tested |
| **TC-07** | Verify connection failure and retry behaviour with an incorrect Wi-Fi password. | Tested |
| **TC-08** | Verify that ESP32 does not connect when the target AP's BSSID changes. | Tested |

---

## TC-01 — Verify connection to the configured target AP

**Status:** Tested

**Output:**

```text
I (4495) AP_SELECTOR: IP Address: 172.20.149.64
I (4495) AP_SELECTOR: Connected BSSID: 42:C3:14:4B:EE:DA
I (4495) AP_SELECTOR: Target BSSID verified
I (4505) AP_SELECTOR: Successfully connected to target AP!
```

---

## TC-02 — Verify behaviour when the target AP is unavailable during initial connection

**Status:** Tested

**Output:**

```text
Connecting to selected BSSID...
W (5625) AP_SELECTOR: Wi-Fi disconnected!
E (5625) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (5625) AP_SELECTOR: Retry attempt 1/5
I (5625) AP_SELECTOR: Waiting for 1 second before retrying...
W (9045) AP_SELECTOR: Wi-Fi disconnected!
E (9045) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (9045) AP_SELECTOR: Retry attempt 2/5
I (9045) AP_SELECTOR: Waiting for 1 second before retrying...
W (12465) AP_SELECTOR: Wi-Fi disconnected!
E (12465) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (12465) AP_SELECTOR: Retry attempt 3/5
I (12475) AP_SELECTOR: Waiting for 1 second before retrying...
W (15885) AP_SELECTOR: Wi-Fi disconnected!
E (15885) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (15885) AP_SELECTOR: Retry attempt 4/5
I (15895) AP_SELECTOR: Waiting for 1 second before retrying...
W (19305) AP_SELECTOR: Wi-Fi disconnected!
E (19305) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (19305) AP_SELECTOR: Retry attempt 5/5
I (19315) AP_SELECTOR: Waiting for 1 second before retrying...
W (22725) AP_SELECTOR: Wi-Fi disconnected!
E (22725) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
E (22725) AP_SELECTOR: All 5 retries exhausted!
W (22735) AP_SELECTOR: Waiting 3 minutes before starting a new cycle...
```

---

## TC-03 — Verify reconnection when the connected AP got disabled and enabled after 5 seconds

**Status:** Tested

**Output:**

```text
I (4435) AP_SELECTOR: IP Address: 172.20.149.64
I (4435) AP_SELECTOR: Connected BSSID: 42:C3:14:4B:EE:DA
I (4435) AP_SELECTOR: Target BSSID verified
I (4445) AP_SELECTOR: Successfully connected to target AP!
W (41125) AP_SELECTOR: Wi-Fi disconnected!
W (41125) AP_SELECTOR: Connection failed for another reason. Reason code: 1
W (41135) AP_SELECTOR: Retry attempt 1/5
I (41135) AP_SELECTOR: Waiting for 1 second before retrying...
W (44545) AP_SELECTOR: Wi-Fi disconnected!
E (44545) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (44545) AP_SELECTOR: Retry attempt 2/5
I (44555) AP_SELECTOR: Waiting for 1 second before retrying...
W (47965) AP_SELECTOR: Wi-Fi disconnected!
E (47965) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (47965) AP_SELECTOR: Retry attempt 3/5
I (47965) AP_SELECTOR: Waiting for 1 second before retrying...
W (51385) AP_SELECTOR: Wi-Fi disconnected!
E (51385) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (51385) AP_SELECTOR: Retry attempt 4/5
I (51385) AP_SELECTOR: Waiting for 1 second before retrying...
I (53495) AP_SELECTOR: IP Address: 172.20.149.64
I (53495) AP_SELECTOR: Connected BSSID: 42:C3:14:4B:EE:DA
I (53495) AP_SELECTOR: Target BSSID verified
I (53505) AP_SELECTOR: Successfully connected to target AP!
```

---

## TC-04 — Verify reconnection when the connected AP got disabled and enabled after 30 seconds

**Status:** Tested

**Output:**

```text
I (4435) AP_SELECTOR: IP Address: 172.20.149.64
I (4435) AP_SELECTOR: Connected BSSID: 42:C3:14:4B:EE:DA
I (4435) AP_SELECTOR: Target BSSID verified
I (4445) AP_SELECTOR: Successfully connected to target AP!
W (8765) AP_SELECTOR: Wi-Fi disconnected!
W (8765) AP_SELECTOR: Connection failed for another reason. Reason code: 1
W (8765) AP_SELECTOR: Retry attempt 1/5
I (8775) AP_SELECTOR: Waiting for 1 second before retrying...
W (12185) AP_SELECTOR: Wi-Fi disconnected!
E (12185) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (12185) AP_SELECTOR: Retry attempt 2/5
I (12195) AP_SELECTOR: Waiting for 1 second before retrying...
W (15605) AP_SELECTOR: Wi-Fi disconnected!
E (15605) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (15605) AP_SELECTOR: Retry attempt 3/5
I (15605) AP_SELECTOR: Waiting for 1 second before retrying...
W (19025) AP_SELECTOR: Wi-Fi disconnected!
E (19025) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (19025) AP_SELECTOR: Retry attempt 4/5
I (19025) AP_SELECTOR: Waiting for 1 second before retrying...
W (22445) AP_SELECTOR: Wi-Fi disconnected!
E (22445) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (22445) AP_SELECTOR: Retry attempt 5/5
I (22445) AP_SELECTOR: Waiting for 1 second before retrying...
W (25865) AP_SELECTOR: Wi-Fi disconnected!
E (25865) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
E (25865) AP_SELECTOR: All 5 retries exhausted!
W (25875) AP_SELECTOR: Waiting 3 minutes before starting a new cycle...
I (205875) AP_SELECTOR: Starting a new connection cycle...
I (206985) AP_SELECTOR: IP Address: 172.20.149.64
I (206985) AP_SELECTOR: Connected BSSID: 42:C3:14:4B:EE:DA
I (206985) AP_SELECTOR: Target BSSID verified
I (206995) AP_SELECTOR: Successfully connected to target AP!
```

---

## TC-05 — Verify connection behaviour when both APs are available

**Status:** Tested

**Output:**

```text
Wi-Fi initialized successfully!
Starting Wi-Fi scan...
Access Points Found: 19

Access Points matching target SSID:
-----------------------------
SSID: karthik_4G
BSSID: 00:67:62:A3:C0:31
RSSI: -42 dBm
Channel: 1

-----------------------------
SSID: karthik_4G
BSSID: 42:C3:14:4B:EE:DA
RSSI: -45 dBm
Channel: 11

Matching APs found: 2
Wi-Fi scan completed
Connecting to selected BSSID...
I (3375) AP_SELECTOR: Connected with Wi-Fi AP
I (4395) AP_SELECTOR: IP Address: 172.20.149.64
I (4395) AP_SELECTOR: Connected BSSID: 42:C3:14:4B:EE:DA
I (4395) AP_SELECTOR: Target BSSID verified
I (4405) AP_SELECTOR: Successfully connected to target AP!
```

---

## TC-06 — Verify connection to the target AP despite its weaker signal strength

**Status:** Tested

**Output:**

```text
Wi-Fi initialized successfully!
Starting Wi-Fi scan...
Access Points Found: 17
Access Points matching target SSID:
-----------------------------
SSID: karthik_4G
BSSID: 00:67:62:A3:C0:31
RSSI: -31 dBm
Channel: 1
-----------------------------
SSID: karthik_4G
BSSID: 42:C3:14:4B:EE:DA
RSSI: -71 dBm
Channel: 11
Matching APs found: 2
Wi-Fi scan completed
Connecting to selected BSSID...
W (3265) AP_SELECTOR: Wi-Fi disconnected!
E (3265) AP_SELECTOR: Authentication timed out. Check AP availability and signal.
W (3265) AP_SELECTOR: Retry attempt 1/5
I (3265) AP_SELECTOR: Waiting for 1 second before retrying...
I (6665) AP_SELECTOR: Connected with Wi-Fi AP
I (7685) AP_SELECTOR: IP Address: 172.20.149.64
I (7685) AP_SELECTOR: Connected BSSID: 42:C3:14:4B:EE:DA
I (7685) AP_SELECTOR: Target BSSID verified
I (7695) AP_SELECTOR: Successfully connected to target AP!
```

---

## TC-07 — Verify connection failure and retry behaviour with an incorrect Wi-Fi password

**Status:** Tested

**Output:**

```text
Wi-Fi initialized successfully!
Starting Wi-Fi scan...
Access Points Found: 18
Access Points matching target SSID:
-----------------------------
SSID: karthik_4G
BSSID: 00:67:62:A3:C0:31
RSSI: -25 dBm
Channel: 1
-----------------------------
SSID: karthik_4G
BSSID: 42:C3:14:4B:EE:DA
RSSI: -61 dBm
Channel: 11
Matching APs found: 2
Wi-Fi scan completed
Connecting to selected BSSID...
W (3655) AP_SELECTOR: Wi-Fi disconnected!
E (3655) AP_SELECTOR: Authentication timed out. Check AP availability and signal.
W (3655) AP_SELECTOR: Retry attempt 1/5
I (3655) AP_SELECTOR: Waiting for 1 second before retrying...
W (10005) AP_SELECTOR: Wi-Fi disconnected!
W (10005) AP_SELECTOR: Connection failed for another reason. Reason code: 15
W (10015) AP_SELECTOR: Retry attempt 2/5
I (10015) AP_SELECTOR: Waiting for 1 second before retrying...
W (16355) AP_SELECTOR: Wi-Fi disconnected!
W (16355) AP_SELECTOR: Connection failed for another reason. Reason code: 15
W (16355) AP_SELECTOR: Retry attempt 3/5
I (16355) AP_SELECTOR: Waiting for 1 second before retrying...
W (22775) AP_SELECTOR: Wi-Fi disconnected!
W (22775) AP_SELECTOR: Connection failed for another reason. Reason code: 15
W (22775) AP_SELECTOR: Retry attempt 4/5
I (22775) AP_SELECTOR: Waiting for 1 second before retrying...
W (29125) AP_SELECTOR: Wi-Fi disconnected!
W (29125) AP_SELECTOR: Connection failed for another reason. Reason code: 15
W (29125) AP_SELECTOR: Retry attempt 5/5
I (29125) AP_SELECTOR: Waiting for 1 second before retrying...
W (35475) AP_SELECTOR: Wi-Fi disconnected!
W (35475) AP_SELECTOR: Connection failed for another reason. Reason code: 15
E (35475) AP_SELECTOR: All 5 retries exhausted!
W (35475) AP_SELECTOR: Waiting 3 minutes before starting a new cycle...
```

---

## TC-08 — Verify that ESP32 does not connect when the target AP's BSSID changes

**Status:** Tested

**Output:**

```text
Wi-Fi initialized successfully!
Starting Wi-Fi scan...
Access Points Found: 18
Access Points matching target SSID:
-----------------------------
SSID: karthik_4G
BSSID: 00:67:62:A3:C0:31
RSSI: -31 dBm
Channel: 1
-----------------------------
SSID: karthik_4G
BSSID: 42:C3:14:4B:EE:DA
RSSI: -70 dBm
Channel: 11
Matching APs found: 2
Wi-Fi scan completed
Connecting to selected BSSID...
W (5665) AP_SELECTOR: Wi-Fi disconnected!
E (5665) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (5675) AP_SELECTOR: Retry attempt 1/5
I (5675) AP_SELECTOR: Waiting for 1 second before retrying...
W (9085) AP_SELECTOR: Wi-Fi disconnected!
E (9085) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (9085) AP_SELECTOR: Retry attempt 2/5
I (9095) AP_SELECTOR: Waiting for 1 second before retrying...
W (12505) AP_SELECTOR: Wi-Fi disconnected!
E (12505) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (12505) AP_SELECTOR: Retry attempt 3/5
I (12515) AP_SELECTOR: Waiting for 1 second before retrying...
W (15925) AP_SELECTOR: Wi-Fi disconnected!
E (15925) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (15925) AP_SELECTOR: Retry attempt 4/5
I (15935) AP_SELECTOR: Waiting for 1 second before retrying...
W (19345) AP_SELECTOR: Wi-Fi disconnected!
E (19345) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
W (19345) AP_SELECTOR: Retry attempt 5/5
I (19355) AP_SELECTOR: Waiting for 1 second before retrying...
W (22765) AP_SELECTOR: Wi-Fi disconnected!
E (22765) AP_SELECTOR: Target AP not found. Check SSID, BSSID, AP power and signal.
E (22765) AP_SELECTOR: All 5 retries exhausted!
W (22775) AP_SELECTOR: Waiting 3 minutes before starting a new cycle...
```
