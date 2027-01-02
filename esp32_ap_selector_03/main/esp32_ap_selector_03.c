#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

#include "wifi_secrets.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "esp_timer.h"
#include "nvs_flash.h"

#define WIFI_CONNECTED_BIT    BIT0
#define WIFI_DISCONNECTED_BIT BIT1
#define MAX_RETRY             5

static const char *TAG = "AP_SELECTOR_M3";

static EventGroupHandle_t s_wifi_event_group;
static int s_retry_num = 0;
static int64_t s_connect_start_us = 0;

static void log_connected_ap_info(int64_t connect_time_ms)
{
    wifi_ap_record_t ap_info;
    esp_err_t ret = esp_wifi_sta_get_ap_info(&ap_info);

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to get AP info: %s", esp_err_to_name(ret));
        return;
    }

    ESP_LOGI(TAG,
             "Connected! SSID: %.*s | BSSID: %02X:%02X:%02X:%02X:%02X:%02X | Channel: %d | RSSI: %d dBm | Connection time: %lld ms",
             32, (char *)ap_info.ssid,
             ap_info.bssid[0], ap_info.bssid[1], ap_info.bssid[2],
             ap_info.bssid[3], ap_info.bssid[4], ap_info.bssid[5],
             ap_info.primary,
             ap_info.rssi,
             (long long)connect_time_ms);
}

static void wifi_event_handler(void *arg, esp_event_base_t event_base,
                               int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_CONNECTED) {
        ESP_LOGI(TAG, "Connected to AP (waiting for IP...)");
    }
    else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        wifi_event_sta_disconnected_t *disconnected =
            (wifi_event_sta_disconnected_t *)event_data;

        ESP_LOGW(TAG, "Disconnected (reason code: %d)", disconnected->reason);

        if (s_retry_num < MAX_RETRY) {
            s_retry_num++;
            ESP_LOGI(TAG, "Retrying connection (%d/%d)...", s_retry_num, MAX_RETRY);
            esp_wifi_connect();
        } else {
            ESP_LOGE(TAG, "Max retries reached; connection failed");
            xEventGroupSetBits(s_wifi_event_group, WIFI_DISCONNECTED_BIT);
        }
    }
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
        int64_t connect_time_ms = (esp_timer_get_time() - s_connect_start_us) / 1000;
        ESP_LOGI(TAG, "Got IP: " IPSTR, IP2STR(&event->ip_info.ip));

        s_retry_num = 0;
        log_connected_ap_info(connect_time_ms);
        xEventGroupSetBits(s_wifi_event_group, WIFI_CONNECTED_BIT);
    }
}

static void initialize_nvs(void)
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    ESP_LOGI(TAG, "NVS initialized");
}

static void initialize_wifi(void)
{
    s_wifi_event_group = xEventGroupCreate();
    if (s_wifi_event_group == NULL) {
        ESP_LOGE(TAG, "Failed to create Wi-Fi event group");
        abort();
    }

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    ESP_ERROR_CHECK(esp_event_handler_register(
        WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(
        IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL));

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_LOGI(TAG, "Wi-Fi initialized in STA mode");
}

static void scan_matching_aps(void)
{
    ESP_LOGI(TAG, "Scanning for APs matching SSID: %s...", WIFI_SSID);

    ESP_ERROR_CHECK(esp_wifi_scan_start(NULL, true));

    uint16_t ap_count = 0;
    ESP_ERROR_CHECK(esp_wifi_scan_get_ap_num(&ap_count));

    if (ap_count == 0) {
        ESP_LOGW(TAG, "No APs found during scan");
        return;
    }

    wifi_ap_record_t *ap_records = calloc(ap_count, sizeof(wifi_ap_record_t));
    if (ap_records == NULL) {
        ESP_ERROR_CHECK(esp_wifi_clear_ap_list());
        ESP_LOGE(TAG, "Memory allocation failed for scan results");
        return;
    }

    esp_err_t ret = esp_wifi_scan_get_ap_records(&ap_count, ap_records);
    if (ret != ESP_OK) {
        free(ap_records);
        ESP_ERROR_CHECK(esp_wifi_clear_ap_list());
        ESP_ERROR_CHECK(ret);
        return;
    }

    int match_index = 0;
    for (int i = 0; i < ap_count; i++) {
        if (strcmp((char *)ap_records[i].ssid, WIFI_SSID) == 0) {
            ESP_LOGI(TAG,
                     "Scanned AP[%d]: BSSID=%02X:%02X:%02X:%02X:%02X:%02X | Ch=%d | RSSI=%d dBm",
                     match_index++,
                     ap_records[i].bssid[0], ap_records[i].bssid[1], ap_records[i].bssid[2],
                     ap_records[i].bssid[3], ap_records[i].bssid[4], ap_records[i].bssid[5],
                     ap_records[i].primary,
                     ap_records[i].rssi);
        }
    }

    free(ap_records);
}

static void connect_to_wifi(void)
{
    wifi_config_t wifi_config = {0};

    strncpy((char *)wifi_config.sta.ssid, WIFI_SSID,
            sizeof(wifi_config.sta.ssid) - 1);
    strncpy((char *)wifi_config.sta.password, WIFI_PASSWORD,
            sizeof(wifi_config.sta.password) - 1);

    // Milestone 3: scan all channels and pick the matching AP with strongest RSSI
    wifi_config.sta.scan_method = WIFI_ALL_CHANNEL_SCAN;
    wifi_config.sta.sort_method = WIFI_CONNECT_AP_BY_SIGNAL;

    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_LOGI(TAG, "Connecting to SSID: %s (WIFI_ALL_CHANNEL_SCAN + BY_SIGNAL)", WIFI_SSID);

    s_connect_start_us = esp_timer_get_time();
    ESP_ERROR_CHECK(esp_wifi_connect());
}

void app_main(void)
{
    ESP_LOGI(TAG, "ESP32 AP Selector - Milestone 3 (Strongest Signal)");
    initialize_nvs();
    initialize_wifi();
    scan_matching_aps(); // Optional: comment out (and remove function) to measure pure connect time
    connect_to_wifi();
    EventBits_t bits = xEventGroupWaitBits(
        s_wifi_event_group,
        WIFI_CONNECTED_BIT | WIFI_DISCONNECTED_BIT,
        pdFALSE,
        pdFALSE,
        portMAX_DELAY
    );
    if (bits & WIFI_CONNECTED_BIT) {
        ESP_LOGI(TAG, "Run complete: press EN/RST (or Ctrl+T Ctrl+R in monitor) for next run");
    } else if (bits & WIFI_DISCONNECTED_BIT) {
        ESP_LOGE(TAG, "Failed to connect to AP");
    }
}
