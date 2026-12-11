#include <string.h>

#include "esp_wifi.h"

#include "fields/payload.h"
#include "modules/byte.h"

void payload_init(bc_payload_t *payload) {
    memset(payload->identifier, 0, sizeof(payload->identifier));
    payload->station     = NULL;
    payload->station_len = 0;
}

void payload_bytes(bc_payload_t *payload, uint8_t **bytes, size_t *size) {
    // calculate packet size
    size_t length_bssid   = sizeof(((wifi_ap_record_t*) 0)->bssid);
    size_t length_rssi    = sizeof(((wifi_ap_record_t*) 0)->rssi);
    size_t length_station = length_bssid + length_rssi;
    size_t length         = sizeof(payload->identifier)  +
                            sizeof(payload->station_len) +
                            (length_station * payload->station_len);
    // allocate buffer
    uint8_t *buffer   = (uint8_t*) malloc(length);
    uint8_t *position = buffer;
    if (buffer == NULL) return;
    // copy fields
    byte_add(&position, (const uint8_t*) &payload->identifier,  sizeof(payload->identifier),  false);
    byte_add(&position, (const uint8_t*) &payload->station_len, sizeof(payload->station_len), true);
    // copy stations
    for (uint16_t station_index = 0; station_index < payload->station_len; station_index++) {
        byte_add(&position, (const uint8_t*) &payload->station[station_index].bssid, length_bssid, false);
        byte_add(&position, (const uint8_t*) &payload->station[station_index].rssi,  length_rssi,  false);
    }
    // return buffer
    *bytes = buffer;
    *size  = length;
}

void payload_free(uint8_t **bytes) {
    if (*bytes) free(*bytes);
    *bytes = NULL;
}

void payload_set_identifier(bc_payload_t *payload, const uint8_t *identifier) {
    memcpy(payload->identifier, identifier, sizeof(payload->identifier));
}

void payload_set_stations(bc_payload_t *payload, wifi_ap_record_t *records, uint16_t count) {
    payload->station     = records;
    payload->station_len = count;
}
