#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_mac.h"
#include "led.h"
#include "button.h"
#include "cc1101.h"
#include "rf_protocol.h"

void loop(void){
    bool button = false;
    button = button_pressed();
    if (button){
        blue_led_on();
    }else{blue_led_off();}
    
}

void app_main(void){
    cc1101_init();
    button_init();
    led_init();

    while(1){
        loop();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    
}

