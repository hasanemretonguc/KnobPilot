// Knob driver. The knob is a bidirectional switch, not a quadrature encoder:
// each detent clockwise produces a low pulse on A, counter-clockwise a low pulse on B.
// Same debounce scheme as the Waveshare demo: sample every 3 ms, count a step on the
// rising edge if the line was low for at least DEBOUNCE_TICKS samples.
#include "hw.h"
#include "board.h"

#include "driver/gpio.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

#define SAMPLE_US       3000
#define DEBOUNCE_TICKS  2

typedef struct {
    int gpio;
    int dir;
    uint8_t prev;
    uint8_t low_cnt;
} chan_t;

static chan_t s_ch[2] = {
    { .gpio = PIN_KNOB_A, .dir = +1, .prev = 1 },
    { .gpio = PIN_KNOB_B, .dir = -1, .prev = 1 },
};
static QueueHandle_t s_q;
static knob_cb_t s_cb;

static void sample_cb(void *arg)
{
    for (int i = 0; i < 2; i++) {
        chan_t *c = &s_ch[i];
        uint8_t lvl = gpio_get_level(c->gpio);
        if (lvl == 0) {
            c->low_cnt = (c->prev == 0) ? (c->low_cnt + 1) : 0;
        } else if (c->prev == 0) {
            if (c->low_cnt + 1 >= DEBOUNCE_TICKS) {
                int8_t d = (int8_t)c->dir;
                xQueueSend(s_q, &d, 0);
            }
            c->low_cnt = 0;
        }
        c->prev = lvl;
    }
}

static void knob_task(void *arg)
{
    int8_t d;
    for (;;) {
        if (xQueueReceive(s_q, &d, portMAX_DELAY) != pdTRUE) continue;
        int steps = d;
        // Coalesce fast spins into one callback.
        while (xQueueReceive(s_q, &d, pdMS_TO_TICKS(8)) == pdTRUE) steps += d;
        if (steps && s_cb) s_cb(steps);
    }
}

esp_err_t knob_init(knob_cb_t cb)
{
    s_cb = cb;
    s_q = xQueueCreate(64, sizeof(int8_t));
    gpio_config_t io = {
        .pin_bit_mask = (1ULL << PIN_KNOB_A) | (1ULL << PIN_KNOB_B),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&io));
    xTaskCreatePinnedToCore(knob_task, "knob", 4096, NULL, 5, NULL, 0);

    const esp_timer_create_args_t targs = { .callback = sample_cb, .name = "knob" };
    esp_timer_handle_t t;
    ESP_ERROR_CHECK(esp_timer_create(&targs, &t));
    return esp_timer_start_periodic(t, SAMPLE_US);
}
