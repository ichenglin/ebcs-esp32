#ifndef DEVICE_ROLE_H
#define DEVICE_ROLE_H

#include <stdint.h>

#include "driver/gpio.h"
#include "esp_wifi.h"

typedef enum {
    PAYLOAD_IDENTIFIER = 0,
    PAYLOAD_STATIONS   = 1
} device_payload_t;

#define DEVICE_CHANNEL ((uint8_t)  CONFIG_BOARD_CHANNEL)
#define DEVICE_SCAN    ((uint32_t) CONFIG_DEVICE_SCAN)
#define DEVICE_URI                 CONFIG_DEVICE_URI

#if CONFIG_DEVICE_PAYLOAD_STATIONS
    #define DEVICE_PAYLOAD PAYLOAD_STATIONS
#else
    #define DEVICE_PAYLOAD PAYLOAD_IDENTIFIER
#endif

#if CONFIG_DEVICE_CHANNELS_2_MAJOR
    #define DEVICE_SCAN_2 ( \
        WIFI_CHANNEL_1 |    \
        WIFI_CHANNEL_6 |    \
        WIFI_CHANNEL_11     \
    )
#elif CONFIG_DEVICE_CHANNELS_2_OFF
    #define DEVICE_SCAN_2 BIT(0)
#else
    #define DEVICE_SCAN_2 0x0
#endif

#if CONFIG_DEVICE_CHANNELS_5_DFS
    #define DEVICE_SCAN_5 (                   \
        WIFI_CHANNEL_36  | WIFI_CHANNEL_52  | \
        WIFI_CHANNEL_100 | WIFI_CHANNEL_149   \
    )
#elif CONFIG_DEVICE_CHANNELS_5_NDFS
    #define DEVICE_SCAN_5 (                   \
        WIFI_CHANNEL_36  | WIFI_CHANNEL_40  | \
        WIFI_CHANNEL_44  | WIFI_CHANNEL_48  | \
        WIFI_CHANNEL_149 | WIFI_CHANNEL_153 | \
        WIFI_CHANNEL_157 | WIFI_CHANNEL_161   \
    )
#elif CONFIG_DEVICE_CHANNELS_5_LIMITED
    #define DEVICE_SCAN_5 (                   \
        WIFI_CHANNEL_36  | WIFI_CHANNEL_149   \
    )
#elif CONFIG_DEVICE_CHANNELS_5_OFF
    #define DEVICE_SCAN_5 BIT(0)
#else
    #define DEVICE_SCAN_5 0x0
#endif

void app_init    (void);
void app_event   (gpio_num_t        pin,     gpio_level_t level);
void app_scan    (wifi_ap_record_t *records, uint16_t     count);
void app_transmit(wifi_ap_record_t *records, uint16_t     count);

#endif // DEVICE_ROLE_H
