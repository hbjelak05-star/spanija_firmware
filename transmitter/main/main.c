#include <string.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_mac.h"
#include "led.h"
#include "button.h"
#include "cc1101.h"
#include "rf_protocol.h"

static uint8_t tx_id[ID_LEN];
static bool relay_on_state = false;

static void send_command(bool on)
{
    uint8_t frame[PROTO_LEN] = {0};
    frame[PROTO_TYPE] = MSG_COMMAND;
    memcpy(&frame[PROTO_TX_ID], tx_id, ID_LEN);
    frame[PROTO_ARG] = on ? 1 : 0;
    cc1101_send(frame, sizeof(frame));
}

static void loop(void)
{
    static bool last_pressed = false;
    bool pressed = button_pressed();

    if (pressed) {
        blue_led_on();
    } else {
        blue_led_off();
    }

    if (pressed && !last_pressed) {
        relay_on_state = !relay_on_state;
        send_command(relay_on_state);
        ESP_LOGI("tx", "sent command: %s", relay_on_state ? "ON" : "OFF");
    }
    last_pressed = pressed;
}

void app_main(void)
{
    led_init();
    button_init();
    ESP_ERROR_CHECK(cc1101_init());
    esp_read_mac(tx_id, ESP_MAC_WIFI_STA);

    while (1) {
        loop();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}