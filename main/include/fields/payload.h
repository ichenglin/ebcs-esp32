#ifndef PAYLOAD_FIELD_H
#define PAYLOAD_FIELD_H

#include <stdint.h>

#include "esp_wifi.h"

typedef struct {
    uint8_t           identifier[6];
    uint16_t          station_len;
    wifi_ap_record_t *station;
} bc_payload_t;

void payload_init          (bc_payload_t *payload);
void payload_bytes         (bc_payload_t *payload, uint8_t **bytes, size_t *size);
void payload_free          (uint8_t     **bytes);
void payload_set_identifier(bc_payload_t *payload, const uint8_t    *identifier);
void payload_set_stations  (bc_payload_t *payload, wifi_ap_record_t *records, uint16_t count);

#endif // PAYLOAD_FIELD_H