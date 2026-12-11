#include <stdint.h>

#include "driver/gpio.h"
#include "esp_wifi.h"

typedef enum {
    PAYLOAD_IDENTIFIER = 0,
    PAYLOAD_STATIONS   = 1
} device_payload_t;

#define DEVICE_CHANNEL     ((uint8_t)    CONFIG_BOARD_CHANNEL)
#define DEVICE_GPIO_BUTTON ((gpio_num_t) CONFIG_DEVICE_GPIO_BUTTON)
#define DEVICE_URI                       CONFIG_DEVICE_URI

#ifdef CONFIG_DEVICE_PAYLOAD_STATIONS
    #define DEVICE_PAYLOAD PAYLOAD_STATIONS
#else
    #define DEVICE_PAYLOAD PAYLOAD_IDENTIFIER
#endif

void app_init    (void);
void app_event   (gpio_num_t        pin,     gpio_level_t level);
void app_scan    (wifi_ap_record_t *records, uint16_t     count);
void app_transmit(wifi_ap_record_t *records, uint16_t     count);
