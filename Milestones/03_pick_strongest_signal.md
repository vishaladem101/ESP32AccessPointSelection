# Milestone 3: Pick the Strongest Signal

Set `scan_method` to `WIFI_ALL_CHANNEL_SCAN` and `sort_method` to `WIFI_CONNECT_AP_BY_SIGNAL`.

Repeat the 20 restarts and compare the results and connection time:

```text
1.  I (6703) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6703) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -38 dBm | Connection time: 5984 ms


2.  I (4343) AP_SELECTOR_M3: Got IP: 172.20.149.64
    I (4343) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -41 dBm | Connection time: 3624 ms


3.  I (6723) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6723) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -42 dBm | Connection time: 5982 ms

4.  I (4283) AP_SELECTOR_M3: Got IP: 172.20.149.64
    I (4283) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -35 dBm | Connection time: 3565 ms

5.  I (4253) AP_SELECTOR_M3: Got IP: 172.20.149.64
    I (4253) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -37 dBm | Connection time: 3535 ms

6.  I (6663) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6663) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -35 dBm | Connection time: 5944 ms

7.  I (6653) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6653) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -39 dBm | Connection time: 5935 ms

8.  I (4283) AP_SELECTOR_M3: Got IP: 172.20.149.64
    I (4283) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -38 dBm | Connection time: 3565 ms

9.  I (6683) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6683) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -40 dBm | Connection time: 5963 ms

10. I (6663) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6663) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -41 dBm | Connection time: 5946 ms

11. I (6673) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6673) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -40 dBm | Connection time: 5952 ms

12. I (4433) AP_SELECTOR_M3: Got IP: 172.20.149.64
    I (4433) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -36 dBm | Connection time: 3716 ms

13. I (6653) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6653) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -36 dBm | Connection time: 5935 ms

14. I (6663) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6663) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -38 dBm | Connection time: 5945 ms

15. I (4373) AP_SELECTOR_M3: Got IP: 172.20.149.64
    I (4373) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -35 dBm | Connection time: 3657 ms

16. I (6783) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6783) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -37 dBm | Connection time: 6067 ms

17. I (4393) AP_SELECTOR_M3: Got IP: 172.20.149.64
    I (4393) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -37 dBm | Connection time: 3676 ms

18. I (6883) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6883) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -36 dBm | Connection time: 6165 ms

19. I (6653) AP_SELECTOR_M3: Got IP: 10.42.0.156
    I (6653) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 12:8E:3B:70:C4:33 | Channel: 1 | RSSI: -33 dBm | Connection time: 5935 ms

20. I (4393) AP_SELECTOR_M3: Got IP: 172.20.149.64
    I (4393) AP_SELECTOR_M3: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -36 dBm | Connection time: 3675 ms
```
