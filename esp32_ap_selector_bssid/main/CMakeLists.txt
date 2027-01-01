idf_component_register(SRCS "esp32_ap_selector_bssid.c"
                    INCLUDE_DIRS "."
                    REQUIRES nvs_flash esp_wifi esp_event esp_netif
                    )
