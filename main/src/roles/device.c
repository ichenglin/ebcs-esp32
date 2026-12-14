#include <time.h>

#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "constants/action.h"
#include "constants/base.h"
#include "constants/mac.h"
#include "constants/uplink.h"
#include "constants/wifi.h"
#include "fields/payload.h"
#include "modules/gpio.h"
#include "modules/macro.h"
#include "modules/wifi.h"
#include "packets/uplink.h"
#include "roles/board.h"
#include "roles/device.h"

static const char              *TAG    = "DEVICE";
static const wifi_scan_config_t config = {
    .ssid           = NULL, // scan all SSIDs
    .bssid          = NULL, // scan all BSSIDs
    .channel        = 0,    // use channel bitmap
    .show_hidden    = true,
    .scan_type      = WIFI_SCAN_TYPE_ACTIVE,
    .channel_bitmap = {
        .ghz_2_channels = DEVICE_SCAN_2,
        .ghz_5_channels = DEVICE_SCAN_5
    },
    .scan_time.active.max = DEVICE_SCAN
};

void app_main(void) {
    app_init();
    gpio_led_init (BOARD_PIN_LED, GPIO_MODE_OUTPUT);
    gpio_btn_init (BOARD_PIN_BUTTON);
    gpio_btn_event(BOARD_PIN_BUTTON);
    gpio_btn_listener(app_event);
}

void app_init(void) {
    if (!wifi_init((INIT_INJECT | INIT_SCAN), DEVICE_CHANNEL)) LOG_RETURN(TAG, "Failed to Initialize Wi-Fi");
}

void app_event(gpio_num_t pin, gpio_level_t level) {
    if (pin   != BOARD_PIN_BUTTON) return;
    if (level != GPIO_EVENT_LOW)     return;
    // enable LED
    gpio_led_set(BOARD_PIN_LED, BOARD_LED_ON);
    // device modes
    switch (DEVICE_PAYLOAD) {
        case PAYLOAD_IDENTIFIER:
            app_transmit(NULL, 0);
            break;
        case PAYLOAD_STATIONS:
            if (!wifi_scan(config, app_scan)) LOG_RETURN(TAG, "Failed to Start Wi-Fi Scan");
            ESP_LOGI(TAG, "Starting Wi-Fi Scan...");
            break;
    }
}

void app_scan(wifi_ap_record_t *records, uint16_t count) {
    ESP_LOGI(TAG, "Wi-Fi Scan Completed: %d APs found", count);
    app_transmit(records, count);
}

void app_transmit(wifi_ap_record_t *records, uint16_t count) {
    // new uplink packet
    uint32_t     now = (uint32_t) time(NULL);
    uint8_t      mac[6];
    bc_payload_t payload;
    bc_uplink_t  uplink;
    uint8_t     *payload_buffer;
    size_t       payload_size;
    uint8_t     *uplink_buffer;
    size_t       uplink_size;
    wifi_mac    (mac);
    payload_init(&payload);
    uplink_init (&uplink);
    // payload fields
    payload_set_identifier(&payload, mac);
    payload_set_stations  (&payload, records, count);
    payload_bytes         (&payload, &payload_buffer, &payload_size);
    // dot11
    dot11_set_source     (&uplink.dot11, mac);
    dot11_set_destination(&uplink.dot11, MAC_BROADCAST);
    dot11_set_bssid      (&uplink.dot11, MAC_EBCS(0x01, 0x02, 0x03));
    // action and base
    action_set_category(&uplink.action, ACTION_CATEGORY_PUBLIC);
    base_set_action    (&uplink.base,   ACTION_VALUE_UPLINK);
    // uplink fields
    static const uint8_t uri[]       = DEVICE_URI;
    static const uint8_t signature[] = "";
    uplink_set_tx_time  (&uplink, now);
    uplink_set_payload  (&uplink, payload_buffer, payload_size);
    uplink_set_uri      (&uplink, uri,            (sizeof(uri)       - 1));
    uplink_set_signature(&uplink, signature,      (sizeof(signature) - 1), SIGNATURE_TYPE_HLSA);
    // transmit uplink packet
    uplink_bytes     (&uplink, &uplink_buffer, &uplink_size);
    esp_wifi_80211_tx(WIFI_IF_STA, uplink_buffer, uplink_size, true);
    uplink_free      (&uplink_buffer);
    payload_free     (&payload_buffer);
    ESP_LOGI(TAG, "Transmitted Uplink Packet");
    // disable LED
    vTaskDelay(pdMS_TO_TICKS(50));
    gpio_led_set(BOARD_PIN_LED, BOARD_LED_OFF);
}
