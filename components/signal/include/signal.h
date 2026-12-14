#pragma once
#include <stdbool.h>
#include "driver/gpio.h"
#include "esp_err.h"

#define SIGNAL_PIN GPIO_NUM_13

void signal_init(void);
bool signal_status(void);