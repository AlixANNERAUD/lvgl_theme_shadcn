#include "harness.h"

static const lv_theme_shadcn_palette_t * dark(void)
{
    return lv_theme_shadcn_palette_zinc_dark();
}

static void slider_parts(void)
{
    lv_obj_t * s = lv_slider_create(lv_screen_active());
    CHECK_COLOR(lv_obj_get_style_bg_color(s, LV_PART_MAIN), dark()->muted);
    CHECK_COLOR(lv_obj_get_style_bg_color(s, LV_PART_INDICATOR), dark()->primary);
    CHECK_COLOR(lv_obj_get_style_bg_color(s, LV_PART_KNOB), lv_color_white());
    CHECK_COLOR(lv_obj_get_style_border_color(s, LV_PART_KNOB), dark()->primary);
    CHECK_INT(lv_obj_get_style_border_width(s, LV_PART_KNOB), lv_display_dpx(harness_display(), 2));
}

static void slider_touch_target(void)
{
    const int densities[] = { 130, 165, 217 };
    for(unsigned i = 0; i < sizeof(densities) / sizeof(densities[0]); i++) {
        lv_display_set_dpi(harness_display(), densities[i]);
        lv_theme_shadcn_init(harness_display(), dark(), harness_fonts(), LV_THEME_SHADCN_FLAG_NONE);
        lv_obj_t * slider = lv_slider_create(lv_screen_active());
        lv_obj_update_layout(slider);
        CHECK_INT(lv_obj_get_event_count(slider), 0);
        CHECK_INT(lv_obj_get_height(slider), lv_display_dpx(harness_display(), 6));
        lv_area_t area;
        lv_obj_get_click_area(slider, &area);
        CHECK(lv_area_get_height(&area) >= lv_display_dpx(harness_display(), 48));
        lv_obj_set_size(slider, 2, 100);
        lv_obj_update_layout(slider);
        CHECK_INT(lv_obj_get_event_count(slider), 0);
        lv_obj_get_click_area(slider, &area);
        CHECK(lv_area_get_width(&area) >= lv_display_dpx(harness_display(), 48));
    }
}

static void bar_parts(void)
{
    lv_obj_t * b = lv_bar_create(lv_screen_active());
    CHECK_COLOR(lv_obj_get_style_bg_color(b, LV_PART_MAIN), dark()->secondary);
    CHECK_COLOR(lv_obj_get_style_bg_color(b, LV_PART_INDICATOR), dark()->primary);
}

static void bar_disabled_dims(void)
{
    lv_obj_t * b = lv_bar_create(lv_screen_active());
    lv_obj_add_state(b, LV_STATE_DISABLED);
    harness_settle();
    CHECK_INT(lv_obj_get_style_opa(b, LV_PART_MAIN), LV_OPA_50);
}

static void arc_parts(void)
{
    lv_obj_t * a = lv_arc_create(lv_screen_active());
    CHECK_COLOR(lv_obj_get_style_arc_color(a, LV_PART_MAIN), dark()->secondary);
    CHECK_COLOR(lv_obj_get_style_arc_color(a, LV_PART_INDICATOR), dark()->primary);
    CHECK(lv_obj_get_style_arc_rounded(a, LV_PART_INDICATOR));
    CHECK_INT(lv_obj_get_style_arc_width(a, LV_PART_MAIN), lv_display_dpx(harness_display(), 8));
    CHECK_INT(lv_obj_get_style_arc_width(a, LV_PART_INDICATOR), lv_display_dpx(harness_display(), 8));
}

static void spinner_parts(void)
{
    lv_obj_t * sp = lv_spinner_create(lv_screen_active());
    CHECK_COLOR(lv_obj_get_style_arc_color(sp, LV_PART_MAIN), dark()->secondary);
    CHECK_COLOR(lv_obj_get_style_arc_color(sp, LV_PART_INDICATOR), dark()->primary);
    CHECK_INT(lv_obj_get_style_arc_width(sp, LV_PART_INDICATOR), lv_display_dpx(harness_display(), 8));
}

static void scale_parts(void)
{
    lv_obj_t * sc = lv_scale_create(lv_screen_active());
    CHECK_COLOR(lv_obj_get_style_line_color(sc, LV_PART_MAIN), dark()->border);
    CHECK_COLOR(lv_obj_get_style_line_color(sc, LV_PART_INDICATOR), dark()->muted_fg);
    CHECK_COLOR(lv_obj_get_style_text_color(sc, LV_PART_INDICATOR), dark()->muted_fg);
    CHECK_COLOR(lv_obj_get_style_line_color(sc, LV_PART_ITEMS), dark()->border);
    CHECK(lv_obj_get_style_line_width(sc, LV_PART_MAIN) > 0);
    CHECK(lv_obj_get_style_line_width(sc, LV_PART_ITEMS) > 0);
    CHECK_INT(lv_obj_get_style_length(sc, LV_PART_ITEMS), lv_display_dpx(harness_display(), 4));
    CHECK(lv_obj_get_style_length(sc, LV_PART_ITEMS) > 0);
    CHECK(lv_obj_get_style_length(sc, LV_PART_INDICATOR) > lv_obj_get_style_length(sc, LV_PART_ITEMS));
}

static void line_style(void)
{
    lv_obj_t * l = lv_line_create(lv_screen_active());
    CHECK_INT(lv_obj_get_style_line_width(l, LV_PART_MAIN), lv_display_dpx(harness_display(), 2));
    CHECK_COLOR(lv_obj_get_style_line_color(l, LV_PART_MAIN), dark()->foreground);
    CHECK(lv_obj_get_style_line_rounded(l, LV_PART_MAIN));
    lv_theme_shadcn_set_palette(harness_display(), lv_theme_shadcn_palette_zinc_light());
    CHECK_COLOR(lv_obj_get_style_line_color(l, LV_PART_MAIN), lv_theme_shadcn_palette_zinc_light()->foreground);
    lv_theme_shadcn_set_palette(harness_display(), dark());
}

static void scale_needle_visible(void)
{
    lv_obj_t * sc = lv_scale_create(lv_screen_active());
    lv_obj_t * needle = lv_line_create(sc);
    lv_scale_set_line_needle_value(sc, needle, 40, 50);
    CHECK(lv_obj_get_style_line_width(needle, LV_PART_MAIN) > 0);
}

static void slider_disabled_dims(void)
{
    lv_obj_t * s = lv_slider_create(lv_screen_active());
    lv_obj_add_state(s, LV_STATE_DISABLED);
    harness_settle();
    CHECK_INT(lv_obj_get_style_opa(s, LV_PART_MAIN), LV_OPA_50);
}

int main(void)
{
    RUN(slider_parts);
    RUN(slider_touch_target);
    RUN(bar_parts);
    RUN(bar_disabled_dims);
    RUN(arc_parts);
    RUN(spinner_parts);
    RUN(scale_parts);
    RUN(line_style);
    RUN(scale_needle_visible);
    RUN(slider_disabled_dims);
    return harness_result();
}
