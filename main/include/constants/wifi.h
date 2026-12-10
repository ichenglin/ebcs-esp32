#ifndef WIFI_CONST_H
#define WIFI_CONST_H

typedef enum {
    INIT_NONE    = 0,
    INIT_INJECT  = (1 << 0),
    INIT_MONITOR = (1 << 1),
    INIT_SCAN    = (1 << 2),
    INIT_ALL     = (1 << 3)
} wifi_init_t;

#endif // WIFI_CONST_H
