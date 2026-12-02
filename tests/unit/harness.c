#include "harness.h"

int harness_failures;

static lv_display_t * display;
static int warnings;
static uint8_t draw_buffer[480 * 40 * 4];

static void flush_cb(lv_display_t * disp, const lv_area_t * area, uint8_t * px_map)
{
    (void)area;
    (void)px_map;
    lv_display_flush_ready(disp);
}

lv_display_t * harness_create_display(void)
{
    lv_display_t * disp = lv_display_create(480, 320);
    lv_display_set_buffers(disp, draw_buffer, NULL, sizeof(draw_buffer), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(disp, flush_cb);
    return disp;
}

const lv_theme_shadcn_fonts_t * harness_fonts(void)
{
    static const lv_theme_shadcn_fonts_t fonts = {
        .small = &lv_font_montserrat_12,
        .normal = &lv_font_montserrat_14,
        .large = &lv_font_montserrat_20,
    };
    return &fonts;
}

static void log_cb(lv_log_level_t level, const char * buf)
{
    if(level >= LV_LOG_LEVEL_WARN) warnings++;
    fputs(buf, stdout);
}

void harness_begin(const lv_theme_shadcn_palette_t * palette)
{
    lv_init();
    warnings = 0;
    lv_log_register_print_cb(log_cb);
    display = harness_create_display();
    if(palette) lv_theme_shadcn_init(display, palette, harness_fonts(), LV_THEME_SHADCN_FLAG_NONE);
}

void harness_end(void)
{
    lv_deinit();
    display = NULL;
}

void harness_settle(void)
{
    for(int i = 0; i < 20; i++) {
        lv_tick_inc(20);
        lv_timer_handler();
    }
}

lv_display_t * harness_display(void)
{
    return display;
}

int harness_warning_count(void)
{
    return warnings;
}

int harness_result(void)
{
    printf(harness_failures ? "FAILED (%d)\n" : "OK\n", harness_failures);
    return harness_failures ? 1 : 0;
}
