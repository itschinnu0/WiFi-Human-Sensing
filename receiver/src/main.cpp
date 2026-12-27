
#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "esp_err.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "esp_mac.h"

#include "nvs_flash.h"

#include <math.h>

#include "wifi_credentials.h"

// --------------------------------------------------
// 1. PROJECT CONFIGURATION
// --------------------------------------------------

static const char *TAG = "WIFI_SENSING";

static constexpr int MAX_WIFI_RETRIES = 10;

static int retry_count = 0;

// --------------------------------------------------
// 2. WIFI EVENT HANDLER
// --------------------------------------------------

static void wifi_event_handler(
    void *arg,
    esp_event_base_t event_base,
    int32_t event_id,
    void *event_data)
{
    // ESP32 Wi-Fi driver has started
    if (event_base == WIFI_EVENT &&
        event_id == WIFI_EVENT_STA_START)
    {
        ESP_LOGI(TAG, "Wi-Fi started. Connecting to router...");

        esp_wifi_connect();
    }

    // Wi-Fi connection lost or failed
    else if (event_base == WIFI_EVENT &&
             event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        wifi_event_sta_disconnected_t *event =
            (wifi_event_sta_disconnected_t *)event_data;

        ESP_LOGW(TAG, "Disconnected. Reason: %d", event->reason);

        if (retry_count < MAX_WIFI_RETRIES)
        {
            retry_count++;

            ESP_LOGI(
                TAG,
                "Reconnecting... Attempt %d/%d",
                retry_count,
                MAX_WIFI_RETRIES);

            esp_wifi_connect();
        }
        else
        {
            ESP_LOGE(TAG, "Maximum Wi-Fi retries reached.");
        }
    }

    // Router assigned an IP address
    else if (event_base == IP_EVENT &&
             event_id == IP_EVENT_STA_GOT_IP)
    {
        ip_event_got_ip_t *event =
            (ip_event_got_ip_t *)event_data;

        retry_count = 0;

        ESP_LOGI(TAG, "Wi-Fi connected successfully!");

        ESP_LOGI(
            TAG,
            "IP Address: " IPSTR,
            IP2STR(&event->ip_info.ip));

        ESP_LOGI(
            TAG,
            "Gateway: " IPSTR,
            IP2STR(&event->ip_info.gw));

        wifi_ap_record_t ap_info;

        if (esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK)
        {
            ESP_LOGI(TAG, "Connected Channel: %d", ap_info.primary);
            ESP_LOGI(TAG, "Signal Strength: %d dBm", ap_info.rssi);
        }
    }
}

// --------------------------------------------------
// 3. NVS INITIALIZATION
// --------------------------------------------------

static void initialize_nvs()
{
    esp_err_t result = nvs_flash_init();

    if (result == ESP_ERR_NVS_NO_FREE_PAGES ||
        result == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_LOGW(TAG, "NVS requires reinitialization.");

        ESP_ERROR_CHECK(nvs_flash_erase());

        result = nvs_flash_init();
    }

    ESP_ERROR_CHECK(result);

    ESP_LOGI(TAG, "NVS initialized.");
}

static void csi_callback(void *ctx, wifi_csi_info_t *data)
{
    if (data == nullptr || data->buf == nullptr)
        return;

    printf(
        "CSI | RSSI: %d dBm | Length: %u | "
        "First word invalid: %s | MAC: " MACSTR "\n",
        data->rx_ctrl.rssi,
        data->len,
        data->first_word_invalid ? "YES" : "NO",
        MAC2STR(data->mac));

    // Print the first 32 raw bytes for inspection.
    int count = data->len < 32 ? data->len : 32;

    printf("RAW:");

    for (int i = 0; i < count; i++)
    {
        printf(" %d", data->buf[i]);
    }

    printf("\n-----------------------------\n");
}

static void initialize_csi()
{
    wifi_csi_config_t csi_config = {};

    csi_config.lltf_en = true;
    csi_config.htltf_en = true;
    csi_config.stbc_htltf2_en = true;
    csi_config.ltf_merge_en = true;
    csi_config.channel_filter_en = false;
    csi_config.manu_scale = false;
    csi_config.shift = 0;

    ESP_ERROR_CHECK(esp_wifi_set_csi_config(&csi_config));

    ESP_ERROR_CHECK(esp_wifi_set_csi_rx_cb(csi_callback, nullptr));

    ESP_ERROR_CHECK(esp_wifi_set_csi(true));

    ESP_LOGI(TAG, "CSI collection enabled.");
}

// --------------------------------------------------
// 4. WIFI INITIALIZATION
// --------------------------------------------------

static void initialize_wifi()
{
    // Initialize TCP/IP networking stack
    ESP_ERROR_CHECK(esp_netif_init());

    // Create default event loop
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    // Create Wi-Fi station network interface
    esp_netif_create_default_wifi_sta();

    // Initialize Wi-Fi driver
    wifi_init_config_t wifi_init_config =
        WIFI_INIT_CONFIG_DEFAULT();

    ESP_ERROR_CHECK(esp_wifi_init(&wifi_init_config));

    // Register Wi-Fi event handler
    ESP_ERROR_CHECK(
        esp_event_handler_register(
            WIFI_EVENT,
            ESP_EVENT_ANY_ID,
            &wifi_event_handler,
            nullptr));

    // Register IP event handler
    ESP_ERROR_CHECK(
        esp_event_handler_register(
            IP_EVENT,
            IP_EVENT_STA_GOT_IP,
            &wifi_event_handler,
            nullptr));

    // Configure Wi-Fi station credentials
    wifi_config_t wifi_config = {};

    memcpy(
        wifi_config.sta.ssid,
        WIFI_SSID,
        sizeof(WIFI_SSID));

    memcpy(
        wifi_config.sta.password,
        WIFI_PASSWORD,
        sizeof(WIFI_PASSWORD));

    // Require WPA2 or stronger authentication
    wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;

    // Set Wi-Fi mode to Station
    ESP_ERROR_CHECK(
        esp_wifi_set_mode(WIFI_MODE_STA));

    // Apply station configuration
    ESP_ERROR_CHECK(
        esp_wifi_set_config(
            WIFI_IF_STA,
            &wifi_config));

    // Start Wi-Fi driver
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_LOGI(TAG, "Wi-Fi initialization completed.");
}

// --------------------------------------------------
// 5. APPLICATION ENTRY POINT
// --------------------------------------------------

extern "C" void app_main(void)
{
    ESP_LOGI(TAG, "================================");
    ESP_LOGI(TAG, "  Wi-Fi Human Sensing Project");
    ESP_LOGI(TAG, "  ESP32 Receiver Initialization");
    ESP_LOGI(TAG, "================================");

    initialize_nvs();
    initialize_wifi();
    initialize_csi();

    // Keep application task alive.
    // Wi-Fi events are handled by the ESP-IDF event loop.

    while (true)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
