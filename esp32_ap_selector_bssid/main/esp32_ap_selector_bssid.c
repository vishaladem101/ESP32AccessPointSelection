#include <stdio.h>
#include "stdlib.h"
#include <string.h>

#include "nvs_flash.h"
#include "esp_err.h"

#include "esp_netif.h"
#include "esp_event.h"
#include "esp_wifi.h"
#include "esp_wifi_default.h"

#define TARGET_SSID "karthik_4G"

static void initialize_nvs(void){
    esp_err_t ret = nvs_flash_init();
    if(ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND){
        ESP_ERROR_CHECK(nvs_flash_erase());

        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    printf("NVS initialized successfully!\n");    
}

static void initialize_wifi(void){

    // Initialize Network Interface and TCP/IP
    ESP_ERROR_CHECK(esp_netif_init());

    // Create the default event loop
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    // Create Wi-Fi Station Interface
    esp_netif_create_default_wifi_sta();

    // Get default Wi-Fi driver configuration
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();

    // Initialize Wi-Fi driver 
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    // Set ESP32 as Wi-Fi Station 
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));

    // Start Wi-Fi driver 
    ESP_ERROR_CHECK(esp_wifi_start());

    printf("Wi-Fi initialized successfully!\n");
    
}

static void scan_access_points(void){
    printf("\nStarting Wi-Fi scan...\n");

    // Start scanning all available access points
    ESP_ERROR_CHECK(esp_wifi_scan_start(NULL, true));

    // Get the number of AP discovered
    uint16_t ap_count = 0;
    ESP_ERROR_CHECK(esp_wifi_scan_get_ap_num(&ap_count));

    printf("Access Points Found: %u\n", ap_count);

    if(ap_count == 0){
        printf("No access points found\n");
        return;
    }
    
    wifi_ap_record_t *ap_records = calloc(ap_count, sizeof(wifi_ap_record_t));
    if(ap_records == NULL){
        ESP_ERROR_CHECK(esp_wifi_clear_ap_list());
        printf("Memory allocation failed\n");
        return;
    }

    // Retrieve the scan results
    esp_err_t ret = esp_wifi_scan_get_ap_records(&ap_count, ap_records);
    if(ret != ESP_OK){
        free(ap_records);
        ESP_ERROR_CHECK(esp_wifi_clear_ap_list());
        ESP_ERROR_CHECK(ret);
        return;
    }

    int matching_ap_count = 0;

    printf("\nAccess Points matching target SSID:\n");
    // Display each discovered access point
    for(int i=0; i < ap_count; i++){
        if(strcmp((char*)ap_records[i].ssid, TARGET_SSID) == 0){
            matching_ap_count++;
            printf("\n-----------------------------\n");
            printf("SSID: %.*s\n", 32, (char *)ap_records[i].ssid);
            printf("BSSID: %02X:%02X:%02X:%02X:%02X:%02X\n",
                   ap_records[i].bssid[0],
                   ap_records[i].bssid[1],
                   ap_records[i].bssid[2],
                   ap_records[i].bssid[3],
                   ap_records[i].bssid[4],
                   ap_records[i].bssid[5]);
            printf("RSSI: %d dBm\n", ap_records[i].rssi);
            printf("Channel: %d\n", ap_records[i].primary);
        }
    }
    printf("\nMatching APs found: %d\n", matching_ap_count);
    free(ap_records);
    printf("\nWi-Fi scan completed\n");    
}

void app_main(void)
{
    printf("ESP32 Access Point Selection Project Started!\n");

    initialize_nvs();

    initialize_wifi();

    scan_access_points();
    

}
