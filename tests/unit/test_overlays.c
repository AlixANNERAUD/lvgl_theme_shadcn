#include "harness.h"

static const lv_theme_shadcn_palette_t * dark(void)
{
    return lv_theme_shadcn_palette_zinc_dark();
}

static void msgbox_parts(void)
{
    lv_obj_t * mb = lv_msgbox_create(NULL);
    lv_msgbox_add_title(mb, "Title");
    lv_msgbox_add_text(mb, "Body");
    lv_obj_t * ok = lv_msgbox_add_footer_button(mb, "OK");
    lv_obj_t * close = lv_msgbox_add_close_button(mb);
    lv_obj_t * backdrop = lv_obj_get_parent(mb);
    CHECK_COLOR(lv_obj_get_style_bg_color(backdrop, LV_PART_MAIN), lv_color_black());
    CHECK_INT(lv_obj_get_style_bg_opa(backdrop, LV_PART_MAIN), LV_OPA_50);
    CHECK_COLOR(lv_obj_get_style_bg_color(mb, LV_PART_MAIN), dark()->popover);
    CHECK_INT(lv_obj_get_style_radius(mb, LV_PART_MAIN), lv_display_dpx(harness_display(), 10));
    CHECK_INT(lv_obj_get_style_shadow_width(mb, LV_PART_MAIN), 0);
    CHECK_COLOR(lv_obj_get_style_bg_color(ok, LV_PART_MAIN), dark()->primary);
    CHECK_INT(lv_obj_get_style_bg_opa(close, LV_PART_MAIN), LV_OPA_TRANSP);
    CHECK(lv_obj_get_style_text_font(lv_msgbox_get_header(mb), LV_PART_MAIN) == &lv_font_montserrat_20);
    CHECK_COLOR(lv_obj_get_style_text_color(lv_msgbox_get_content(mb), LV_PART_MAIN), dark()->muted_fg);
}

static void msgbox_text_has_line_space(void)
{
    lv_obj_t * mb = lv_msgbox_create(NULL);
    lv_obj_t * text = lv_msgbox_add_text(mb, "A message that is long enough to wrap onto several lines of text.");
    lv_obj_t * content = lv_msgbox_get_content(mb);
    int32_t expected = lv_font_get_line_height(harness_fonts()->normal) / 3;
    CHECK_INT(expected, 5);
    CHECK_INT(lv_obj_get_style_text_line_space(content, LV_PART_MAIN), expected);
    CHECK_INT(lv_obj_get_style_text_line_space(text, LV_PART_MAIN), expected);
    lv_obj_t * outside = lv_label_create(lv_screen_active());
    CHECK_INT(lv_obj_get_style_text_line_space(outside, LV_PART_MAIN), 0);

    static const lv_theme_shadcn_fonts_t large = {
        .small = &lv_font_montserrat_14, .normal = &lv_font_montserrat_20, .large = &lv_font_montserrat_24
    };
    lv_theme_shadcn_init(harness_display(), lv_theme_shadcn_palette_zinc_dark(), &large, LV_THEME_SHADCN_FLAG_NONE);
    CHECK_INT(lv_obj_get_style_text_line_space(text, LV_PART_MAIN), lv_font_get_line_height(&lv_font_montserrat_20) / 3);
}

static void card_description_has_line_space(void)
{
    lv_obj_t * description = lv_label_create(lv_screen_active());
    lv_theme_shadcn_set_role(description, LV_THEME_SHADCN_ROLE_CARD_DESCRIPTION);
    CHECK_INT(lv_obj_get_style_text_line_space(description, LV_PART_MAIN),
              lv_font_get_line_height(harness_fonts()->small) / 3);
}

int main(void)
{
    RUN(msgbox_parts);
    RUN(msgbox_text_has_line_space);
    RUN(card_description_has_line_space);
    return harness_result();
}
