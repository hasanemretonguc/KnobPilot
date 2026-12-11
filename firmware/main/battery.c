#include "hw.h"
#include "board.h"

#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_adc/adc_oneshot.h"

static adc_oneshot_unit_handle_t s_adc;
static adc_cali_handle_t s_cali;

esp_err_t battery_init(void)
{
    const adc_oneshot_unit_init_cfg_t ucfg = { .unit_id = ADC_UNIT_1 };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&ucfg, &s_adc));
    const adc_oneshot_chan_cfg_t ccfg = { .atten = ADC_ATTEN_DB_12, .bitwidth = ADC_BITWIDTH_DEFAULT };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(s_adc, ADC_CHANNEL_0, &ccfg));
    const adc_cali_curve_fitting_config_t cal = {
        .unit_id = ADC_UNIT_1, .chan = ADC_CHANNEL_0, .atten = ADC_ATTEN_DB_12, .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    if (adc_cali_create_scheme_curve_fitting(&cal, &s_cali) != ESP_OK) s_cali = NULL;
    return ESP_OK;
}

int battery_mv(void)
{
    int raw = 0, mv = 0, sum = 0;
    if (!s_adc) return 0;
    for (int i = 0; i < 8; i++) {
        adc_oneshot_read(s_adc, ADC_CHANNEL_0, &raw);
        if (s_cali) adc_cali_raw_to_voltage(s_cali, raw, &mv);
        else mv = raw * 3300 / 4095;
        sum += mv;
    }
    return (sum / 8) * 2;   // 10k/10k divider
}

// ---------- state (#18) ----------
// BATT_ADC (R62/R63 in the schematic) halves the board's "5V" rail. On the cable that rail sits near
// 4.7 V (USB minus the input diode, measured); on the battery it should be the cell itself (3.3-4.2 V;
// not measured yet: a boosting battery board would keep it near 5 V and break the estimate). So the same pin
// tells "external power" (any USB source, a dumb charger too) from "running on the battery".
#define EXT_ON_MV   4450
#define EXT_OFF_MV  4350

// Resting single-cell LiPo, slightly lowered for the ~150 mA the knob draws.
static const struct { int mv, pct; } CURVE[] = {
    { 4150, 100 }, { 4050, 90 }, { 3970, 80 }, { 3900, 70 }, { 3840, 60 }, { 3790, 50 },
    { 3750, 40 }, { 3720, 30 }, { 3690, 20 }, { 3650, 10 }, { 3550, 5 }, { 3400, 0 },
};

int battery_pct_from_mv(int mv)
{
    const int n = sizeof(CURVE) / sizeof(CURVE[0]);
    if (mv >= CURVE[0].mv) return 100;
    for (int i = 1; i < n; i++) {
        if (mv >= CURVE[i].mv) {
            int dm = CURVE[i - 1].mv - CURVE[i].mv, dp = CURVE[i - 1].pct - CURVE[i].pct;
            return CURVE[i].pct + (mv - CURVE[i].mv) * dp / dm;
        }
    }
    return 0;
}

static battery_state_t s_state = { .mv = 0, .avg_mv = 0, .pct = -1, .ext = true };
static int s_settle;   // samples to skip after leaving the cable (the rail sags, then recovers)

void battery_poll(battery_state_t *out)
{
    int mv = battery_mv();
    s_state.mv = mv;
    bool was_ext = s_state.ext;
    if (s_state.ext ? mv < EXT_OFF_MV : mv >= EXT_ON_MV) s_state.ext = !s_state.ext;
    if (s_state.ext) {
        s_state.avg_mv = 0;
    } else {
        if (was_ext || !s_state.avg_mv) {
            s_state.avg_mv = mv;
            s_settle = was_ext ? 2 : 0;
        } else {
            s_state.avg_mv += (mv - s_state.avg_mv) / 5;   // EMA: one busy redraw must not move the percent
        }
        int p = battery_pct_from_mv(s_state.avg_mv);
        if (s_settle > 0) {
            s_settle--;
            s_state.pct = p;
        } else if (s_state.pct < 0 || p < s_state.pct || p > s_state.pct + 5) {
            s_state.pct = p;   // only falls on the battery (load ripple), unless it clearly jumped up
        }
    }
    if (out) *out = s_state;
}

battery_state_t battery_state(void) { return s_state; }
