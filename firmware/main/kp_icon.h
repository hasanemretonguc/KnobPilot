// KnobOS-style two-layer icons (CONFIG_KP_PORT_ICONS). tools/icons/icons.py draws each icon as a base glyph
// (text colour) and an accent glyph (accent colour) in one bitmap font per size; stacking the two gives the
// two-colour icon. The fonts are const arrays in flash (fonts/kp_icons_<px>.c): no heap, no glyph cache.
#pragma once
#include <string.h>
#include "lvgl.h"
#include "kp_icon_ids.h"

static inline const lv_font_t *kp_icon_font(int px)
{
    static const int sz[] = KP_ICON_SIZES;
    static const lv_font_t *const f[] = {&kp_icons_14, &kp_icons_18, &kp_icons_22, &kp_icons_26,
                                         &kp_icons_30, &kp_icons_34, &kp_icons_38, &kp_icons_42};
    int k = 0;
    for (int i = 1; i < (int)(sizeof(sz) / sizeof(sz[0])); i++)
        if (sz[i] <= px) k = i;
    return f[k];
}

// The glyph as UTF-8 (private use area U+E000.., 3 bytes); layer 0 = base, 1 = accent. The strings live in a
// small static table (512 B) because LVGL draws after kp_icon_draw returns and keeps the pointer.
static inline const char *kp_icon_str(kp_icon_t id, int layer)
{
    static char tab[64][2][4];
    char *o = tab[(unsigned)id & 63][layer & 1];
    if (!o[0]) {
        unsigned cp = 0xE000u + 2u * ((unsigned)id & 63) + (unsigned)(layer & 1);
        o[0] = (char)(0xE0 | (cp >> 12));
        o[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
        o[2] = (char)(0x80 | (cp & 0x3F));
    }
    return o;
}

// Draws the icon centred on (cx, cy) on a layer, about `px` px high (picks the nearest size not above it).
static inline void kp_icon_draw(lv_layer_t *L, kp_icon_t id, int cx, int cy, int px, lv_color_t base, lv_color_t accent)
{
    const lv_font_t *f = kp_icon_font(px);
    int s = lv_font_get_line_height(f);
    lv_area_t a = {cx - s / 2, cy - s / 2, cx - s / 2 + s - 1, cy - s / 2 + s - 1};
    for (int l = 0; l < 2; l++) {
        lv_draw_label_dsc_t d;
        lv_draw_label_dsc_init(&d);
        d.font = f;
        d.color = l ? accent : base;
        d.text = kp_icon_str(id, l);
        d.align = LV_TEXT_ALIGN_CENTER;
        d.flag = LV_TEXT_FLAG_NONE;
        lv_draw_label(L, &d, &a);
    }
}

// The same as two stacked labels in a transparent container (for pages). Returns the container.
static inline lv_obj_t *kp_icon_create(lv_obj_t *parent, kp_icon_t id, int px, lv_color_t base, lv_color_t accent)
{
    const lv_font_t *f = kp_icon_font(px);
    int s = lv_font_get_line_height(f);
    lv_obj_t *c = lv_obj_create(parent);
    lv_obj_remove_style_all(c);
    lv_obj_set_size(c, s, s);
    lv_obj_remove_flag(c, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    for (int l = 0; l < 2; l++) {
        lv_obj_t *lb = lv_label_create(c);
        lv_label_set_text(lb, kp_icon_str(id, l));
        lv_obj_set_style_text_font(lb, f, 0);
        lv_obj_set_style_text_color(lb, l ? accent : base, 0);
        lv_obj_center(lb);
    }
    return c;
}

// Menu bubble icon for a page by name (pages.inc names); -1 when the page has none.
static inline int kp_icon_for_page(const char *name)
{
    if (!strcmp(name, "jog")) return KP_ICON_JOG;
    if (!strcmp(name, "ha")) return KP_ICON_LIGHT;
    if (!strcmp(name, "printer")) return KP_ICON_PRINTER;
    if (!strcmp(name, "demo")) return KP_ICON_DEMO;
    return -1;
}
