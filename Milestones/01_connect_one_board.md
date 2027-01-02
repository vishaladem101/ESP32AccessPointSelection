# Milestone 1: Connect One Board

1. Create the ESP-IDF project and join one access point, based on the station example — **Done**
2. Once connected, log BSSID, channel and RSSI using `esp_wifi_sta_get_ap_info` — **Done**

## Connected to Wi-Fi (correct SSID and password)

```text
I (1932) AP_SELECTOR: Got IP: 172.20.149.64
I (1932) AP_SELECTOR: Connected AP Info: 
I (1932) AP_SELECTOR:  SSID:   karthik_4G
I (1932) AP_SELECTOR:  BSSID:  42:C3:14:4B:EE:DA
I (1942) AP_SELECTOR:  Channel: 6
I (1942) AP_SELECTOR:  RSSI:    -32 dBm
I (1952) AP_SELECTOR: Milestone 1 complete: connected to AP
I (1952) main_task: Returned from app_main()

```

## Not connected (wrong SSID and password)

```text
I (692) AP_SELECTOR: Connecting to SSID: karthik_4G
W (3762) AP_SELECTOR: Disconnected (reason code: 15)
I (3762) AP_SELECTOR: Retrying connection (1/5)...
W (4902) AP_SELECTOR: Disconnected (reason code: 4)
I (4902) AP_SELECTOR: Retrying connection (2/5)...
W (8202) AP_SELECTOR: Disconnected (reason code: 2)
I (8202) AP_SELECTOR: Retrying connection (3/5)...
W (11822) AP_SELECTOR: Disconnected (reason code: 15)
I (11822) AP_SELECTOR: Retrying connection (4/5)...
W (17062) AP_SELECTOR: Disconnected (reason code: 15)
I (17062) AP_SELECTOR: Retrying connection (5/5)...
W (18112) AP_SELECTOR: Disconnected (reason code: 2)
E (18112) AP_SELECTOR: Max retries reached; connection failed
E (18112) AP_SELECTOR: Failed to connect to AP
I (18112) main_task: Returned from app_main()
```
