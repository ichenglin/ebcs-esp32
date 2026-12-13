#ifndef GPIO_MODULE_H
#define GPIO_MODULE_H

#include "constants/gpio.h"

typedef void (*gpio_callback_t)(gpio_num_t pin, gpio_level_t level);

void gpio_btn_init    (gpio_num_t      pin);
void gpio_btn_event   (gpio_num_t      pin);
void gpio_btn_listener(gpio_callback_t callback);
void gpio_led_init    (gpio_num_t      pin, gpio_mode_t mode);
void gpio_led_set     (gpio_num_t      pin, uint32_t    level);

#endif // GPIO_MODULE_H
