#ifndef WIFI_MODULE_H
#define WIFI_MODULE_H

#include "esp_wifi.h"

#include "constants/wifi.h"

typedef void (*wifi_scan_cb_t)(wifi_ap_record_t *records, uint16_t count);

bool wifi_init       (wifi_init_t           option, uint8_t        channel);
bool wifi_scan       (wifi_scan_config_t    config, wifi_scan_cb_t callback);
bool wifi_promiscuous(wifi_promiscuous_cb_t callback);
bool wifi_mac        (uint8_t              *mac);

#endif // WIFI_MODULE_H
