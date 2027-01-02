#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "esp_wifi_types_generic.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

#include "esp_err.h"
#include "esp_log.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"

#include "wifi_secrets.h"

#define WIFI_CONNECTED_BIT    BIT0
#define WIFI_DISCONNECTED_BIT BIT1

#define MAX_RETRY           5
#define RETRY_DELAY_MS      180000
#define RETRY_INTERVAL_MS   1000

static EventGroupHandle_t s_wifi_event_group;

static int s_retry_num = 0;

static const char *TAG = "AP_SELECTOR";

static uint8_t target_bssid[6];

static int hex_value(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;

    return -1;
}

static bool parse_bssid(const char *bssid_str, uint8_t bssid_out[6])
{
    if (bssid_str == NULL || strlen(bssid_str) != 17)
        return false;

    for (int i = 0; i < 6; i++)
    {
        int high = hex_value(bssid_str[i * 3]);
        int low  = hex_value(bssid_str[i * 3 + 1]);

        if (high < 0 || low < 0)
            return false;

        bssid_out[i] = (high << 4) | low;

        if (i < 5 && bssid_str[i * 3 + 2] != ':')
            return false;
    }

    return true;
}

static void wifi_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data){

    // Event 1: Wifi connected to an AP
    if(event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_CONNECTED){
        ESP_LOGI(TAG, "Connected with Wi-Fi AP");
    }

    // Event 2: Wi-Fi disconnected
    else if(event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED){

        wifi_event_sta_disconnected_t *disconnected = (wifi_event_sta_disconnected_t *) event_data;

        xEventGroupClearBits(s_wifi_event_group, WIFI_CONNECTED_BIT);


        ESP_LOGW(TAG, "Wi-Fi disconnected!");

        switch(disconnected->reason){
            case WIFI_REASON_NO_AP_FOUND:
                ESP_LOGE(TAG,
                        "Target AP not found. Check SSID, BSSID, AP power and signal.");
                break;
            case WIFI_REASON_AUTH_FAIL:
                ESP_LOGE(TAG,
                         "Authentication failed. Check Wi-Fi password and security settings.");
                break;
            case WIFI_REASON_HANDSHAKE_TIMEOUT:
                ESP_LOGE(TAG,
                         "Wi-Fi handshake timed out. Password may be incorrect.");
                break;

            case WIFI_REASON_AUTH_EXPIRE:
                ESP_LOGE(TAG,
                         "Authentication timed out. Check AP availability and signal.");
                break;
            default:
                ESP_LOGW(TAG,
                         "Connection failed for another reason. Reason code: %d",
                         disconnected->reason);
                break;
        }
        // Notify app_main() that a retry may be needed.
        xEventGroupSetBits(s_wifi_event_group, WIFI_DISCONNECTED_BIT);
    }

    // Event 3: ESP32 received an IP address
    else if(event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP){
        wifi_ap_record_t ap_info;


        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;

        ESP_LOGI(TAG, "IP Address: " IPSTR, IP2STR(&event->ip_info.ip));

        if(esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK){
            ESP_LOGI(TAG,
                     "Connected BSSID: %02X:%02X:%02X:%02X:%02X:%02X",
                     ap_info.bssid[0],
                     ap_info.bssid[1],
                     ap_info.bssid[2],
                     ap_info.bssid[3],
                     ap_info.bssid[4],
                     ap_info.bssid[5]);

            if (memcmp(ap_info.bssid, target_bssid, 6) == 0)
            {
                ESP_LOGI(TAG, "Target BSSID verified");

                s_retry_num = 0;

                xEventGroupSetBits(
                    s_wifi_event_group,
                    WIFI_CONNECTED_BIT
                );
            }
            else
            {
                ESP_LOGE(TAG, "Connected to unexpected BSSID!");

                // Disconnect and let WIFI_EVENT_STA_DISCONNECTED
                // notify app_main() that a retry is needed.
                esp_wifi_disconnect();
            }
        }
        else{
            ESP_LOGE(TAG, "Unable to retrieve connected AP information");

            esp_wifi_disconnect();
        }
    }

}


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

    // Create Event Group
    s_wifi_event_group = xEventGroupCreate();

    if(s_wifi_event_group == NULL){
        ESP_LOGE(TAG, "Failed to create Wi-Fi event group");
        abort();
    }

    // Initialize Network Interface and TCP/IP
    ESP_ERROR_CHECK(esp_netif_init());

    // Create the default event loop
    // Creates a dedicated background FreeRTOS task (sys_evt) and an event queue to dispatch system events
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    // Create Wi-Fi Station Interface
    esp_netif_create_default_wifi_sta();

    // Get default Wi-Fi driver configuration
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();

    // Initialize Wi-Fi driver
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    ESP_ERROR_CHECK(esp_event_handler_register(
        WIFI_EVENT,
        ESP_EVENT_ANY_ID,
        &wifi_event_handler,
        NULL
    ));

    ESP_ERROR_CHECK(esp_event_handler_register(
        IP_EVENT,
        IP_EVENT_STA_GOT_IP,
        &wifi_event_handler,
        NULL
    ));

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

static void connect_to_target_ap(void){
    wifi_config_t wifi_config = {0};

    strncpy((char*) wifi_config.sta.ssid, TARGET_SSID, sizeof(wifi_config.sta.ssid) - 1);

    strncpy((char*) wifi_config.sta.password, WIFI_PASSWORD, sizeof(wifi_config.sta.password) - 1);

    // Enable bssid locking
    wifi_config.sta.bssid_set = true;

    // Copy the selected AP's BSSID
    memcpy(wifi_config.sta.bssid, target_bssid, 6);

    ESP_ERROR_CHECK(esp_wifi_set_config(
        WIFI_IF_STA,
        &wifi_config
    ));

    printf("\nConnecting to selected BSSID...\n");

    // esp_wifi_connect() tells the Wi-Fi driver to begin connecting using the configuration we just applied.
    // That means it does not sit there waiting until the connection succeeds or fails.
    // It submits the connection request and returns control to the application.
    ESP_ERROR_CHECK(esp_wifi_connect());
}



void app_main(void)
{
    printf("ESP32 Access Point Selection Project Started!\n");

    initialize_nvs();

    initialize_wifi();

    scan_access_points();

    if (!parse_bssid(TARGET_BSSID_STR, target_bssid))
    {
        ESP_LOGE(TAG, "Invalid BSSID format!");

        while (1)
        {
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
    // Start the first connection attempt
    connect_to_target_ap();

    while (1)
    {
        EventBits_t bits = xEventGroupWaitBits(
            s_wifi_event_group,
            WIFI_CONNECTED_BIT | WIFI_DISCONNECTED_BIT,
            pdTRUE,          // Clear received bits
            pdFALSE,         // Wait for either bit
            portMAX_DELAY
        );

        // Successfully connected to the target AP
        if (bits & WIFI_CONNECTED_BIT)
        {
            ESP_LOGI(TAG, "Successfully connected to target AP!");
            s_retry_num = 0;
        }

        // Disconnection detected
        if (bits & WIFI_DISCONNECTED_BIT)
        {
            if (s_retry_num < MAX_RETRY)
            {
                s_retry_num++;

                ESP_LOGW(TAG, "Retry attempt %d/%d",
                         s_retry_num, MAX_RETRY);

                ESP_LOGI(TAG, "Waiting for 1 second before retrying...");

                vTaskDelay(pdMS_TO_TICKS(RETRY_INTERVAL_MS));

                esp_err_t ret = esp_wifi_connect();

                // If ret != ESP_OK, it means the request was not accepted. It does not mean the ESP32 has not successfully connected.
                if (ret != ESP_OK)
                {
                    ESP_LOGE(TAG, "Connection request failed: %s",
                             esp_err_to_name(ret));
                }
            }
            else
            {
                ESP_LOGE(TAG, "All 5 retries exhausted!");

                ESP_LOGW(TAG, "Waiting 3 minutes before starting a new cycle...");

                vTaskDelay(pdMS_TO_TICKS(RETRY_DELAY_MS));

                s_retry_num = 0;

                ESP_LOGI(TAG, "Starting a new connection cycle...");

                esp_err_t ret = esp_wifi_connect();

                if (ret != ESP_OK)
                {
                    ESP_LOGE(TAG, "Connection request failed: %s",
                             esp_err_to_name(ret));
                }
            }
        }
    }
}
