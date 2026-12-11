// Knob driver. The knob is a bidirectional switch, not a quadrature encoder:
// each detent clockwise produces a low pulse on A, counter-clockwise a low pulse on B.
// Same debounce scheme as the Waveshare demo: sample every 3 ms, count a step on the
// rising edge if the line was low for at least DEBOUNCE_TICKS samples.
#include "hw.h"
#include "pwr.h"
#include "board.h"

#include "driver/gpio.h"
#include "esp_attr.h"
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
static esp_timer_handle_t s_timer;
static int s_quiet;   // consecutive samples with both lines high
#define QUIET_TICKS 400   // ~1.2 s: then the 3 ms poll stops until the next edge (#20)

static void sample_cb(void *arg)
{
    pwr_count(PWR_KNOB, 1);
    if (gpio_get_level(s_ch[0].gpio) && gpio_get_level(s_ch[1].gpio) && s_ch[0].prev && s_ch[1].prev) {
        if (++s_quiet >= QUIET_TICKS) {
            s_quiet = 0;
            esp_timer_stop(s_timer);
            // An edge may have landed between the check and the stop: keep polling then.
            if (!gpio_get_level(s_ch[0].gpio) || !gpio_get_level(s_ch[1].gpio)) esp_timer_start_periodic(s_timer, SAMPLE_US);
            return;
        }
    } else {
        s_quiet = 0;
    }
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

// Edge on either line: wake the task, which restarts the sampling timer if it had gone to sleep.
static void IRAM_ATTR knob_isr(void *arg)
{
    int8_t z = 0;
    BaseType_t hp = pdFALSE;
    xQueueSendFromISR(s_q, &z, &hp);
    if (hp) portYIELD_FROM_ISR();
}

static void knob_task(void *arg)
{
    int8_t d;
    for (;;) {
        if (xQueueReceive(s_q, &d, portMAX_DELAY) != pdTRUE) continue;
        if (!esp_timer_is_active(s_timer)) { s_quiet = 0; esp_timer_start_periodic(s_timer, SAMPLE_US); }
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
        .intr_type = GPIO_INTR_ANYEDGE,
    };
    ESP_ERROR_CHECK(gpio_config(&io));
    const esp_timer_create_args_t targs = { .callback = sample_cb, .name = "knob" };
    ESP_ERROR_CHECK(esp_timer_create(&targs, &s_timer));
    xTaskCreatePinnedToCore(knob_task, "knob", 4096, NULL, 5, NULL, 0);
    esp_err_t e = gpio_install_isr_service(0);
    if (e != ESP_OK && e != ESP_ERR_INVALID_STATE) return e;
    ESP_ERROR_CHECK(gpio_isr_handler_add(PIN_KNOB_A, knob_isr, NULL));
    ESP_ERROR_CHECK(gpio_isr_handler_add(PIN_KNOB_B, knob_isr, NULL));
    return esp_timer_start_periodic(s_timer, SAMPLE_US);   // goes quiet by itself when the knob rests
}
