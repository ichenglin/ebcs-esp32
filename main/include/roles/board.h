#ifndef BOARD_ROLE_H
#define BOARD_ROLE_H

#define BOARD_PIN_BUTTON ((gpio_num_t) CONFIG_BOARD_PIN_BUTTON)
#define BOARD_PIN_LED    ((gpio_num_t) CONFIG_BOARD_PIN_LED)

#if CONFIG_BOARD_POLARITY_LED_LOW
    #define BOARD_LED_ON  0
    #define BOARD_LED_OFF 1
#else
    #define BOARD_LED_ON  1
    #define BOARD_LED_OFF 0
#endif

#endif // BOARD_ROLE_H
