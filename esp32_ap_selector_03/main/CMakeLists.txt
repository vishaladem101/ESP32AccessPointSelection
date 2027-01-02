idf_component_register(SRCS "esp32_ap_selector_03.c"
                    INCLUDE_DIRS "."
                    REQUIRES nvs_flash esp_wifi esp_event esp_netif esp_timer
                    )
