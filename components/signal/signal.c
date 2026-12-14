#include "signal.h"

void signal_init(void){
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << SIGNAL_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&io_conf);
}

bool signal_status(void){
    return gpio_get_level(SIGNAL_PIN) == 0;
}