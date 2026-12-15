#include <string.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "led.h"
#include "cc1101.h"
#include "rf_protocol.h"

static const char *TAG = "rx";

static void loop(void)
{
    static uint32_t blink_left = 0;

    uint8_t frame[CC1101_FRAME_LEN];
    if (cc1101_receive(frame, NULL, 20) == ESP_OK) {
        ESP_LOGI(TAG, "got frame type=%d arg=%d", frame[PROTO_TYPE], frame[PROTO_ARG]);
        blink_left = 20;
    }

    if (blink_left > 0) {
        blue_led_on();
        blink_left--;
    } else {
        blue_led_off();
    }
}

void app_main(void)
{
    led_init();
    ESP_ERROR_CHECK(cc1101_init());

    ESP_LOGW(TAG, "listening");

    while (1) {
        loop();
        vTaskDelay(1);
    }
}