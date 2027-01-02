# Milestone 2: Reproduce the Problem

Power both access points and place them at different distances from the boards — **Done**

Restart each board 20 times and record which BSSID it joins:

```text
1.  I (5283) AP_SELECTOR_M2: Got IP: 172.20.149.64
    I (5283) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -41 dBm


2.  I (4713) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (4713) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -73 dBm

3.  I (1843) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (1843) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -70 dBm

4.  I (1853) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (1853) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -68 dBm

5.  I (1853) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (1853) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -75 dBm

6.  I (1843) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (1843) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -69 dBm

7.  I (1833) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (1833) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -72 dBm

8.  I (3473) AP_SELECTOR_M2: Got IP: 172.20.149.64
    I (3473) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -24 dBm

9.  I (1823) AP_SELECTOR_M2: Got IP: 172.20.149.64
    I (1823) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -23 dBm

10. I (1843) AP_SELECTOR_M2: Got IP: 172.20.149.64
    I (1843) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -23 dBm

11. I (1823) AP_SELECTOR_M2: Got IP: 172.20.149.64
    I (1823) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 02:A4:7C:19:3E:11 | Channel: 6 | RSSI: -23 dBm

12. I (2953) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (2953) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -73 dBm

13. I (2863) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (2863) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -73 dBm

14. I (2123) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (2123) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -72 dBm

15. I (1823) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (1823) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -72 dBm

16. I (1843) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (1843) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -71 dBm

17. I (2363) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (2363) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -70 dBm

18. I (1833) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (1833) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -70 dBm

19. I (1823) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (1823) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -72 dBm

20. I (1823) AP_SELECTOR_M2: Got IP: 192.168.29.153
    I (1823) AP_SELECTOR_M2: Connected! SSID: karthik_4G | BSSID: 0A:51:9D:44:82:22 | Channel: 1 | RSSI: -72 dBm
```

## Observation

Write down what you see, including runs where nothing goes wrong:

- The ESP is connecting randomly and assigning the IP according to whichever AP it joins first.
