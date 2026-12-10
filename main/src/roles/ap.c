#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"

#include "constants/action.h"
#include "constants/base.h"
#include "constants/dot11.h"
#include "constants/wifi.h"
#include "packets/action.h"
#include "packets/base.h"
#include "packets/dot11.h"
#include "packets/uplink.h"
#include "modules/mac.h"
#include "modules/parse.h"
#include "modules/wifi.h"

#define AP_CHANNEL ((uint8_t) CONFIG_BOARD_CHANNEL)

void app_sniff(void *buffer, wifi_promiscuous_pkt_type_t type);

static const char *TAG = "AP";

void app_main(void) {
    if (!wifi_init(INIT_MONITOR, AP_CHANNEL)) { ESP_LOGE(TAG, "Failed to initialize Wi-Fi");             return; }
    if (!wifi_promiscuous(app_sniff))         { ESP_LOGE(TAG, "Failed to start Wi-Fi promiscuous mode"); return; }
    ESP_LOGI(TAG, "Wi-Fi promiscuous mode started successfully!");
}

void app_sniff(void *buffer, wifi_promiscuous_pkt_type_t type) {
    // dot11 type
    if (type != WIFI_PKT_MGMT) return;
    // extract packet payload data and length
    const wifi_promiscuous_pkt_t *packet = buffer;
    const uint8_t                *frame  = packet->payload;
    size_t                        length = packet->rx_ctrl.sig_len;
    // extract headers
    const dot11_t     *dot11  = parse_header(&frame, &length, sizeof(dot11_t));
    const action_t    *action = parse_header(&frame, &length, sizeof(action_t));
    const bc_base_t   *base   = parse_header(&frame, &length, sizeof(bc_base_t));
    if (!dot11 || !action || !base) return;
    // check dot11
    if (dot11_get_type   ((dot11_t*) dot11) != DOT11_TYPE_MANAGEMENT) return;
    if (dot11_get_subtype((dot11_t*) dot11) != DOT11_SUBTYPE_ACTION)  return;
    if (mac_bc           (dot11->bssid)     == false)                 return;
    // check action
    if (action->category != ACTION_CATEGORY_PUBLIC) return;
    if (base->action     != ACTION_VALUE_UPLINK)    return;
    ESP_LOGI(TAG, "Received uplink frame!");
}
