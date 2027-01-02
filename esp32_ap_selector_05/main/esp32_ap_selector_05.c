#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

#include "wifi_secrets.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs.h"
#include "nvs_flash.h"

#define WIFI_CONNECTED_BIT       BIT0
#define WIFI_DISCONNECTED_BIT    BIT1
#define MAX_RETRY                5

#define NVS_NAMESPACE            "wifi_cfg"
#define NVS_KEY_PREF_BSSID       "pref_bssid"

#define SWITCH_BACK_CHECK_MS     30000
#define SWITCH_BACK_MIN_RSSI     (-75)
#define SWITCH_BACK_STABLE_SCANS 2

#define RETRY_INTERVAL_MS        1000
#define RETRY_CYCLE_DELAY_MS     30000

static const char *TAG = "AP_SELECTOR_M5";

static EventGroupHandle_t s_wifi_event_group;
static int s_retry_num = 0;
static int s_wait_remaining_ms = 0;
static bool s_wait_restart_cycle = false;

static bool s_has_preferred_bssid = false;
static uint8_t s_preferred_bssid[6] = {0};
static bool s_in_fallback = false;
static bool s_is_connected = false;
static bool s_switching_ap = false;
static int s_stable_pref_scans = 0;

static int hex_value(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

static bool parse_bssid(const char *bssid_str, uint8_t bssid_out[6])
{
    if (bssid_str == NULL || strlen(bssid_str) != 17) return false;

    for (int i = 0; i < 6; i++) {
        int high = hex_value(bssid_str[i * 3]);
        int low  = hex_value(bssid_str[i * 3 + 1]);
        if (high < 0 || low < 0) return false;

        bssid_out[i] = (uint8_t)((high << 4) | low);
        if (i < 5 && bssid_str[i * 3 + 2] != ':') return false;
    }
    return true;
}

static esp_err_t save_preferred_bssid_to_nvs(const uint8_t bssid[6])
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &handle);
    if (err != ESP_OK) return err;

    err = nvs_set_blob(handle, NVS_KEY_PREF_BSSID, bssid, 6);
    if (err == ESP_OK) {
        err = nvs_commit(handle);
    }
    nvs_close(handle);
    return err;
}

static bool load_preferred_bssid_from_nvs(uint8_t bssid_out[6])
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(NVS_NAMESPACE, NVS_READONLY, &handle);
    if (err != ESP_OK) return false;

    size_t len = 6;
    err = nvs_get_blob(handle, NVS_KEY_PREF_BSSID, bssid_out, &len);
    nvs_close(handle);
    return (err == ESP_OK && len == 6);
}

static esp_err_t clear_preferred_bssid_in_nvs(void)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &handle);
    if (err != ESP_OK) return err;

    err = nvs_erase_key(handle, NVS_KEY_PREF_BSSID);
    if (err == ESP_OK || err == ESP_ERR_NVS_NOT_FOUND) {
        err = nvs_commit(handle);
    }
    nvs_close(handle);
    return err;
}

static void connect_to_strongest_ap(void);

static void log_connected_ap_info(void)
{
    wifi_ap_record_t ap_info;
    esp_err_t ret = esp_wifi_sta_get_ap_info(&ap_info);

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to get AP info: %s", esp_err_to_name(ret));
        return;
    }

    ESP_LOGI(TAG,
             "Connected! SSID: %.*s | BSSID: %02X:%02X:%02X:%02X:%02X:%02X | Channel: %d | RSSI: %d dBm",
             32, (char *)ap_info.ssid,
             ap_info.bssid[0], ap_info.bssid[1], ap_info.bssid[2],
             ap_info.bssid[3], ap_info.bssid[4], ap_info.bssid[5],
             ap_info.primary,
             ap_info.rssi);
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

        s_is_connected = false;
        xEventGroupClearBits(s_wifi_event_group, WIFI_CONNECTED_BIT);

        if (s_switching_ap) {
            s_switching_ap = false;
            return;
        }

        ESP_LOGW(TAG, "Disconnected (reason code: %d)", disconnected->reason);
        xEventGroupSetBits(s_wifi_event_group, WIFI_DISCONNECTED_BIT);
    }
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
        ESP_LOGI(TAG, "Got IP: " IPSTR, IP2STR(&event->ip_info.ip));

        s_is_connected = true;
        s_retry_num = 0;
        s_wait_remaining_ms = 0;
        s_wait_restart_cycle = false;
        log_connected_ap_info();
        xEventGroupClearBits(s_wifi_event_group, WIFI_DISCONNECTED_BIT);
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

static void connect_to_strongest_ap(void)
{
    wifi_config_t wifi_config = {0};

    strncpy((char *)wifi_config.sta.ssid, WIFI_SSID,
            sizeof(wifi_config.sta.ssid) - 1);
    strncpy((char *)wifi_config.sta.password, WIFI_PASSWORD,
            sizeof(wifi_config.sta.password) - 1);

    wifi_config.sta.bssid_set = false;
    wifi_config.sta.scan_method = WIFI_ALL_CHANNEL_SCAN;
    wifi_config.sta.sort_method = WIFI_CONNECT_AP_BY_SIGNAL;

    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_LOGI(TAG, "Connecting to strongest AP (bssid_set = false)");
    ESP_ERROR_CHECK(esp_wifi_connect());
}

static void connect_to_wifi(void)
{
    s_has_preferred_bssid = load_preferred_bssid_from_nvs(s_preferred_bssid);
    s_in_fallback = false;
    s_retry_num = 0;
    s_stable_pref_scans = 0;

    if (!s_has_preferred_bssid) {
        ESP_LOGI(TAG, "No preferred BSSID in NVS; using strongest AP");
        connect_to_strongest_ap();
        return;
    }

    wifi_config_t wifi_config = {0};
    strncpy((char *)wifi_config.sta.ssid, WIFI_SSID,
            sizeof(wifi_config.sta.ssid) - 1);
    strncpy((char *)wifi_config.sta.password, WIFI_PASSWORD,
            sizeof(wifi_config.sta.password) - 1);

    wifi_config.sta.bssid_set = true;
    memcpy(wifi_config.sta.bssid, s_preferred_bssid, 6);

    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_LOGI(TAG, "Connecting to preferred BSSID from NVS: %02X:%02X:%02X:%02X:%02X:%02X",
             s_preferred_bssid[0], s_preferred_bssid[1], s_preferred_bssid[2],
             s_preferred_bssid[3], s_preferred_bssid[4], s_preferred_bssid[5]);
    ESP_ERROR_CHECK(esp_wifi_connect());
}

static void switch_wifi_connection(void)
{
    s_wait_remaining_ms = 0;
    s_wait_restart_cycle = false;
    xEventGroupClearBits(s_wifi_event_group, WIFI_DISCONNECTED_BIT);

    s_switching_ap = true;
    esp_wifi_disconnect();
    vTaskDelay(pdMS_TO_TICKS(150));
    s_switching_ap = false;
    connect_to_wifi();
}

static void check_switch_back_to_preferred(void)
{
    if (!s_in_fallback || !s_has_preferred_bssid || !s_is_connected) {
        return;
    }

    ESP_LOGI(TAG, "Fallback check: scanning for preferred BSSID...");
    if (esp_wifi_scan_start(NULL, true) != ESP_OK) {
        return;
    }

    uint16_t ap_count = 0;
    if (esp_wifi_scan_get_ap_num(&ap_count) != ESP_OK || ap_count == 0) {
        esp_wifi_clear_ap_list();
        s_stable_pref_scans = 0;
        return;
    }

    wifi_ap_record_t *ap_records = calloc(ap_count, sizeof(wifi_ap_record_t));
    if (ap_records == NULL) {
        esp_wifi_clear_ap_list();
        return;
    }

    bool pref_healthy = false;
    if (esp_wifi_scan_get_ap_records(&ap_count, ap_records) == ESP_OK) {
        for (int i = 0; i < ap_count; i++) {
            if (strcmp((char *)ap_records[i].ssid, WIFI_SSID) == 0 &&
                memcmp(ap_records[i].bssid, s_preferred_bssid, 6) == 0) {
                ESP_LOGI(TAG, "Preferred AP found (RSSI: %d dBm)", ap_records[i].rssi);
                if (ap_records[i].rssi >= SWITCH_BACK_MIN_RSSI) {
                    pref_healthy = true;
                }
                break;
            }
        }
    }
    free(ap_records);

    if (pref_healthy) {
        s_stable_pref_scans++;
        ESP_LOGI(TAG, "Preferred AP healthy (%d/%d)", s_stable_pref_scans, SWITCH_BACK_STABLE_SCANS);
        if (s_stable_pref_scans >= SWITCH_BACK_STABLE_SCANS) {
            ESP_LOGI(TAG, "Preferred AP is stable! Switching back...");
            switch_wifi_connection();
        }
    } else {
        s_stable_pref_scans = 0;
    }
}

static void handle_serial_command(const char *cmd)
{
    if (strncmp(cmd, "set ", 4) == 0) {
        uint8_t new_bssid[6];
        if (!parse_bssid(cmd + 4, new_bssid)) {
            ESP_LOGE(TAG, "Invalid format. Use: set XX:XX:XX:XX:XX:XX");
            return;
        }
        if (save_preferred_bssid_to_nvs(new_bssid) == ESP_OK) {
            ESP_LOGI(TAG, "Saved preferred BSSID to NVS: %s", cmd + 4);
            switch_wifi_connection();
        }
    } else if (strcmp(cmd, "clear") == 0) {
        if (clear_preferred_bssid_in_nvs() == ESP_OK) {
            ESP_LOGI(TAG, "Cleared preferred BSSID from NVS");
            switch_wifi_connection();
        }
    } else if (strcmp(cmd, "status") == 0) {
        if (s_has_preferred_bssid) {
            ESP_LOGI(TAG, "Preferred BSSID: %02X:%02X:%02X:%02X:%02X:%02X | Fallback: %s",
                     s_preferred_bssid[0], s_preferred_bssid[1], s_preferred_bssid[2],
                     s_preferred_bssid[3], s_preferred_bssid[4], s_preferred_bssid[5],
                     s_in_fallback ? "YES" : "NO");
        } else {
            ESP_LOGI(TAG, "Preferred BSSID: NONE");
        }
        if (s_is_connected) {
            log_connected_ap_info();
        }
    } else {
        ESP_LOGW(TAG, "Commands: set XX:XX:XX:XX:XX:XX | clear | status");
    }
}

static void poll_serial_commands(void)
{
    static char line[64];
    static int pos = 0;

    int c;
    while ((c = getchar()) != EOF) {
        if (c == '\r' || c == '\n') {
            if (pos > 0) {
                printf("\r\n");
                fflush(stdout);
                line[pos] = '\0';
                handle_serial_command(line);
                pos = 0;
            }
        } else if (c == '\b' || c == 0x7f) {
            if (pos > 0) {
                pos--;
                printf("\b \b");
                fflush(stdout);
            }
        } else if (c >= 32 && c < 127 && pos < (int)sizeof(line) - 1) {
            line[pos++] = (char)c;
            putchar(c);
            fflush(stdout);
        }
    }
}

static void handle_disconnect(void)
{
    if (s_retry_num < MAX_RETRY) {
        s_retry_num++;
        s_wait_remaining_ms = RETRY_INTERVAL_MS;
        s_wait_restart_cycle = false;
        ESP_LOGW(TAG, "Retry %d/%d in %d ms...", s_retry_num, MAX_RETRY, s_wait_remaining_ms);
    } else if (s_has_preferred_bssid && !s_in_fallback) {
        ESP_LOGW(TAG, "Preferred BSSID unreachable after %d tries. Falling back to strongest AP...", MAX_RETRY);
        s_in_fallback = true;
        s_retry_num = 0;
        s_stable_pref_scans = 0;
        s_wait_remaining_ms = 0;
        connect_to_strongest_ap();
    } else {
        s_wait_remaining_ms = RETRY_CYCLE_DELAY_MS;
        s_wait_restart_cycle = true;
        ESP_LOGE(TAG, "All retries failed. Waiting %d ms before restarting cycle...", s_wait_remaining_ms);
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "ESP32 AP Selector - Milestone 5 (Survive Failures)");
    initialize_nvs();
    initialize_wifi();
    scan_matching_aps(); // Optional: comment out to skip startup scan
    connect_to_wifi();

    ESP_LOGI(TAG, "Commands ready: set XX:XX:XX:XX:XX:XX | clear | status");

    int fallback_elapsed_ms = 0;
    while (1) {
        poll_serial_commands();

        if (xEventGroupGetBits(s_wifi_event_group) & WIFI_DISCONNECTED_BIT) {
            xEventGroupClearBits(s_wifi_event_group, WIFI_DISCONNECTED_BIT);
            handle_disconnect();
        }

        if (s_wait_remaining_ms > 0) {
            s_wait_remaining_ms -= 50;
            if (s_wait_remaining_ms <= 0) {
                s_wait_remaining_ms = 0;
                if (s_wait_restart_cycle) {
                    s_wait_restart_cycle = false;
                    ESP_LOGI(TAG, "Restarting connection cycle...");
                    connect_to_wifi();
                } else {
                    esp_wifi_connect();
                }
            }
        }

        if (s_in_fallback && s_is_connected) {
            fallback_elapsed_ms += 50;
            if (fallback_elapsed_ms >= SWITCH_BACK_CHECK_MS) {
                fallback_elapsed_ms = 0;
                check_switch_back_to_preferred();
            }
        } else {
            fallback_elapsed_ms = 0;
        }

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
