#include "harness.h"

static const lv_theme_shadcn_palette_t * dark(void)
{
    return lv_theme_shadcn_palette_zinc_dark();
}

static void textarea_input_box(void)
{
    lv_obj_t * ta = lv_textarea_create(lv_screen_active());
    CHECK_COLOR(lv_obj_get_style_bg_color(ta, LV_PART_MAIN), lv_color_mix(dark()->input, dark()->background, LV_OPA_30));
    CHECK_COLOR(lv_obj_get_style_border_color(ta, LV_PART_MAIN), dark()->input);
    CHECK_COLOR(lv_obj_get_style_text_color(ta, LV_PART_TEXTAREA_PLACEHOLDER), dark()->muted_fg);
    CHECK_COLOR(lv_obj_get_style_bg_color(ta, LV_PART_SELECTED), dark()->accent);
    lv_obj_add_state(ta, LV_STATE_FOCUSED);
    harness_settle();
    CHECK_COLOR(lv_obj_get_style_border_color(ta, LV_PART_MAIN), dark()->ring);
    CHECK_COLOR(lv_obj_get_style_border_color(ta, LV_PART_CURSOR), dark()->foreground);
}

static void textarea_error(void)
{
    lv_obj_t * ta = lv_textarea_create(lv_screen_active());
    lv_theme_shadcn_set_error(ta, true);
    lv_obj_add_state(ta, LV_STATE_FOCUSED);
    harness_settle();
    CHECK_COLOR(lv_obj_get_style_border_color(ta, LV_PART_MAIN), dark()->destructive);
    CHECK_COLOR(lv_obj_get_style_text_color(ta, LV_PART_MAIN), dark()->foreground);
    lv_obj_add_state(ta, LV_STATE_FOCUS_KEY);
    CHECK_COLOR(lv_obj_get_style_outline_color(ta, LV_PART_MAIN), dark()->destructive);
    lv_theme_shadcn_set_error(ta, false);
    CHECK_COLOR(lv_obj_get_style_outline_color(ta, LV_PART_MAIN), dark()->ring);
    harness_settle();
    CHECK_COLOR(lv_obj_get_style_border_color(ta, LV_PART_MAIN), dark()->ring);
}

static void error_message(void)
{
    lv_obj_t * label = lv_label_create(lv_screen_active());
    lv_theme_shadcn_set_error(label, true);
    CHECK_COLOR(lv_obj_get_style_text_color(label, LV_PART_MAIN), dark()->destructive);
    lv_theme_shadcn_set_error(label, false);
    CHECK_COLOR(lv_obj_get_style_text_color(label, LV_PART_MAIN), dark()->foreground);
}

static void field_heights(void)
{
    const int densities[] = { 130, 165, 217 };
    for(unsigned i = 0; i < sizeof(densities) / sizeof(densities[0]); i++) {
        lv_display_set_dpi(harness_display(), densities[i]);
        lv_theme_shadcn_init(harness_display(), dark(), harness_fonts(), LV_THEME_SHADCN_FLAG_NONE);
        lv_obj_t * button = lv_button_create(lv_screen_active());
        lv_obj_t * field = lv_textarea_create(lv_screen_active());
        lv_textarea_set_one_line(field, true);
        lv_obj_t * spinbox = lv_spinbox_create(lv_screen_active());
        lv_obj_t * notes = lv_textarea_create(lv_screen_active());
        lv_obj_set_height(notes, 93);
        lv_obj_update_layout(button);
        CHECK_INT(lv_obj_get_height(button), lv_display_dpx(harness_display(), 40));
        CHECK_INT(lv_obj_get_height(field), lv_obj_get_height(button));
        CHECK_INT(lv_obj_get_height(spinbox), lv_obj_get_height(button));
        CHECK_INT(lv_obj_get_height(notes), 93);
        lv_area_t area;
        lv_obj_get_click_area(field, &area);
        CHECK(lv_area_get_height(&area) >= lv_display_dpx(harness_display(), 48));
    }
}

static void dropdown_error_open(void)
{
    lv_obj_t * dd = lv_dropdown_create(lv_screen_active());
    lv_theme_shadcn_set_error(dd, true);
    lv_obj_add_state(dd, LV_STATE_CHECKED);
    harness_settle();
    CHECK_COLOR(lv_obj_get_style_border_color(dd, LV_PART_MAIN), dark()->destructive);
    lv_theme_shadcn_set_error(dd, false);
    harness_settle();
    CHECK_COLOR(lv_obj_get_style_border_color(dd, LV_PART_MAIN), dark()->ring);
}

static void spinbox_matches_textarea(void)
{
    lv_obj_t * sb = lv_spinbox_create(lv_screen_active());
    CHECK_COLOR(lv_obj_get_style_border_color(sb, LV_PART_MAIN), dark()->input);
}

static void dropdown_and_list(void)
{
    lv_obj_t * dd = lv_dropdown_create(lv_screen_active());
    CHECK_COLOR(lv_obj_get_style_border_color(dd, LV_PART_MAIN), dark()->input);
    CHECK_INT(lv_obj_get_style_min_height(dd, LV_PART_MAIN), lv_display_dpx(harness_display(), 40));
    lv_dropdown_open(dd);
    lv_obj_t * list = lv_dropdown_get_list(dd);
    CHECK_COLOR(lv_obj_get_style_bg_color(list, LV_PART_MAIN), dark()->popover);
    CHECK_COLOR(lv_obj_get_style_bg_color(list, LV_PART_SELECTED), dark()->accent);
    CHECK_COLOR(lv_obj_get_style_text_color(list, LV_PART_SELECTED), dark()->accent_fg);
}

static void dropdown_list_spaces_options(void)
{
    lv_obj_t * dd = lv_dropdown_create(lv_screen_active());
    lv_dropdown_set_options_static(dd, "One\nTwo\nThree");
    lv_dropdown_open(dd);
    lv_obj_t * list = lv_dropdown_get_list(dd);
    int32_t horizontal = lv_display_dpx(harness_display(), 12);
    int32_t vertical = lv_display_dpx(harness_display(), 16);
    CHECK_INT(lv_obj_get_style_pad_left(list, LV_PART_MAIN), horizontal);
    CHECK_INT(lv_obj_get_style_pad_right(list, LV_PART_MAIN), horizontal);
    CHECK_INT(lv_obj_get_style_pad_top(list, LV_PART_MAIN), vertical);
    CHECK_INT(lv_obj_get_style_pad_bottom(list, LV_PART_MAIN), vertical);
    CHECK_INT(lv_obj_get_style_text_line_space(list, LV_PART_MAIN) + lv_font_get_line_height(harness_fonts()->normal), 40);
    CHECK_INT(lv_obj_get_style_radius(list, LV_PART_SELECTED), lv_display_dpx(harness_display(), 10));
    CHECK_INT(lv_obj_get_style_border_width(list, LV_PART_SELECTED), lv_display_dpx(harness_display(), 4));
    lv_dropdown_close(dd);

    lv_theme_shadcn_init(harness_display(), dark(), harness_fonts(), LV_THEME_SHADCN_FLAG_COMPACT);
    lv_dropdown_open(dd);
    CHECK_INT(lv_obj_get_style_text_line_space(list, LV_PART_MAIN) + lv_font_get_line_height(harness_fonts()->normal), 32);
    CHECK_INT(lv_obj_get_style_pad_left(list, LV_PART_MAIN), lv_display_dpx(harness_display(), 6));
}

static void dropdown_trigger_has_no_scrollbar(void)
{
    lv_obj_t * dd = lv_dropdown_create(lv_screen_active());
    lv_dropdown_set_options_static(dd, "An option far wider than its dropdown");
    lv_obj_set_width(dd, 80);
    lv_obj_update_layout(dd);
    CHECK_INT(lv_obj_get_style_bg_opa(dd, LV_PART_SCROLLBAR), LV_OPA_TRANSP);
    lv_obj_t * ta = lv_textarea_create(lv_screen_active());
    CHECK_INT(lv_obj_get_style_bg_opa(ta, LV_PART_SCROLLBAR), LV_OPA_40);
}

static void dropdown_padding_matches_textarea(void)
{
    lv_obj_t * ta = lv_textarea_create(lv_screen_active());
    lv_obj_t * dd = lv_dropdown_create(lv_screen_active());
    int32_t pad = lv_display_dpx(harness_display(), 12);
    CHECK_INT(lv_obj_get_style_pad_left(ta, LV_PART_MAIN), pad);
    CHECK_INT(lv_obj_get_style_pad_right(ta, LV_PART_MAIN), pad);
    CHECK_INT(lv_obj_get_style_pad_left(dd, LV_PART_MAIN), pad);
    CHECK_INT(lv_obj_get_style_pad_right(dd, LV_PART_MAIN), pad);
}

static void roller_selected_row(void)
{
    lv_obj_t * r = lv_roller_create(lv_screen_active());
    CHECK_COLOR(lv_obj_get_style_bg_color(r, LV_PART_SELECTED), dark()->accent);
    CHECK_COLOR(lv_obj_get_style_text_color(r, LV_PART_SELECTED), dark()->accent_fg);
    CHECK_INT(lv_obj_get_style_text_align(r, LV_PART_MAIN), LV_TEXT_ALIGN_CENTER);
    CHECK(lv_obj_get_style_anim_duration(r, LV_PART_MAIN) > 0);
    int32_t line_height = lv_font_get_line_height(harness_fonts()->normal);
    CHECK_INT(lv_obj_get_style_text_line_space(r, LV_PART_MAIN) + line_height, 32);
    CHECK_INT(lv_obj_get_style_border_width(r, LV_PART_SELECTED), 4);
    CHECK_INT(lv_obj_get_style_radius(r, LV_PART_SELECTED), 10);
    lv_theme_shadcn_init(harness_display(), dark(), harness_fonts(), LV_THEME_SHADCN_FLAG_COMPACT);
    CHECK_INT(lv_obj_get_style_text_line_space(r, LV_PART_MAIN) + line_height, 24);
}

static void keyboard_keys(void)
{
    lv_obj_t * kb = lv_keyboard_create(lv_screen_active());
    CHECK_COLOR(lv_obj_get_style_bg_color(kb, LV_PART_MAIN), dark()->popover);
    CHECK_COLOR(lv_obj_get_style_bg_color(kb, LV_PART_ITEMS), dark()->secondary);
    CHECK_COLOR(lv_obj_get_style_text_color(kb, LV_PART_ITEMS), dark()->secondary_fg);
    lv_obj_add_state(kb, LV_STATE_CHECKED);
    CHECK_COLOR(lv_obj_get_style_bg_color(kb, LV_PART_ITEMS), dark()->input);
}

int main(void)
{
    RUN(textarea_input_box);
    RUN(textarea_error);
    RUN(error_message);
    RUN(field_heights);
    RUN(dropdown_error_open);
    RUN(spinbox_matches_textarea);
    RUN(dropdown_and_list);
    RUN(dropdown_list_spaces_options);
    RUN(dropdown_trigger_has_no_scrollbar);
    RUN(dropdown_padding_matches_textarea);
    RUN(roller_selected_row);
    RUN(keyboard_keys);
    return harness_result();
}
