#include "freertos/FreeRTOS.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "nvs_flash.h"

#include "constants/wifi.h"
#include "modules/wifi.h"

#define WIFI_CHECK(method) if ((method) != ESP_OK) return false;
#define WIFI_COND(option, modes, method) if ( \
    ((modes)              == INIT_ALL) ||     \
    (((option) & (modes)) != INIT_NONE)       \
) WIFI_CHECK(method);

static void wifi_scan_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data);
static wifi_scan_cb_t scan_callback = NULL;

bool wifi_init(wifi_init_t option, uint8_t channel) {
    wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();
    WIFI_COND(option, INIT_ALL,                   nvs_flash_init());
    WIFI_COND(option, INIT_ALL,                   esp_netif_init());
    WIFI_COND(option, INIT_ALL,                   esp_event_loop_create_default());
    WIFI_COND(option, INIT_ALL,                   esp_wifi_init(&config));
    WIFI_COND(option, INIT_ALL,                   esp_wifi_set_mode(WIFI_MODE_STA));
    WIFI_COND(option, INIT_SCAN,                  esp_event_handler_register(WIFI_EVENT, WIFI_EVENT_SCAN_DONE, wifi_scan_handler, NULL));
    WIFI_COND(option, INIT_ALL,                   esp_wifi_start());
    WIFI_COND(option, INIT_ALL,                   esp_wifi_set_ps(WIFI_PS_NONE));
    WIFI_COND(option, INIT_INJECT | INIT_MONITOR, esp_wifi_set_channel(channel, WIFI_SECOND_CHAN_NONE));
    return true;
}

bool wifi_scan(wifi_scan_cb_t callback) {
    wifi_scan_config_t config = {
        .ssid        = NULL, // scan all SSIDs
        .bssid       = NULL, // scan all BSSIDs
        .channel     = 0,    // scan all channels
        .show_hidden = true,
        .scan_type   = WIFI_SCAN_TYPE_ACTIVE
    };
    scan_callback = callback;
    WIFI_CHECK(esp_wifi_scan_start(&config, false));
    return true;
}

static void wifi_scan_handler(void *arg, esp_event_base_t base, int32_t id, void *data) {
    // filter wifi scan complete events
    if (base != WIFI_EVENT)           return;
    if (id   != WIFI_EVENT_SCAN_DONE) return;
    // retrieve scan count
    uint16_t count = 0;
    if (esp_wifi_scan_get_ap_num(&count) != ESP_OK) return;
    // retrieve scan results
    wifi_ap_record_t *records = calloc(count, sizeof(wifi_ap_record_t));
    if (records                                       == NULL)                    return;
    if (esp_wifi_scan_get_ap_records(&count, records) != ESP_OK) { free(records); return; }
    // invoke the scan callback with the results
    if (scan_callback) scan_callback(records, count);
    // free the allocated memory
    free(records);
}

bool wifi_promiscuous(wifi_promiscuous_cb_t callback) {
    WIFI_CHECK(esp_wifi_set_promiscuous_rx_cb(callback));
    WIFI_CHECK(esp_wifi_set_promiscuous(true));
    return true;
}

bool wifi_mac(uint8_t *mac) {
    WIFI_CHECK(esp_wifi_get_mac(WIFI_IF_STA, mac));
    return true;
}