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

static int32_t dp(int32_t v)
{
    return lv_display_dpx(harness_display(), v);
}

static lv_obj_t * close_button(void)
{
    lv_obj_t * mb = lv_msgbox_create(NULL);
    lv_msgbox_add_title(mb, "Title");
    lv_obj_t * close = lv_msgbox_add_close_button(mb);
    lv_obj_update_layout(mb);
    return close;
}

static const lv_font_t * symbol_font(lv_obj_t * button)
{
    return lv_obj_get_style_text_font(lv_obj_get_child(button, 0), LV_PART_MAIN);
}

/* Counts the points left of the object, on its middle line, that lv_obj_hit_test accepts. The test looks at the
 * object only: lv_indev_search_obj reaches a child only for points inside its parent, so the part of the extended
 * area outside the header is not reachable. */
static int32_t touch_extra(lv_obj_t * obj)
{
    lv_area_t a;
    lv_obj_get_coords(obj, &a);
    int32_t y = (a.y1 + a.y2) / 2;
    int32_t extra = 0;
    for(int32_t e = 1; e < 40; e++) {
        lv_point_t p = { a.x1 - e, y };
        if(!lv_obj_hit_test(obj, &p)) break;
        extra = e;
    }
    return extra;
}

static void close_button_is_a_small_square(void)
{
    lv_obj_t * close = close_button();
    CHECK_INT(lv_obj_get_width(close), dp(32));
    CHECK_INT(lv_obj_get_height(close), dp(32));
    CHECK_INT(touch_extra(close), (dp(48) - dp(32)) / 2);
    CHECK(symbol_font(close) == harness_fonts()->normal);
    CHECK_INT(lv_obj_get_style_bg_opa(close, LV_PART_MAIN), LV_OPA_TRANSP);
}

static void close_button_is_muted_until_used(void)
{
    lv_obj_t * close = close_button();
    CHECK_INT(lv_obj_get_style_opa(close, LV_PART_MAIN), LV_OPA_70);
    static const lv_state_t states[] = { LV_STATE_HOVERED, LV_STATE_FOCUSED, LV_STATE_PRESSED };
    for(size_t i = 0; i < sizeof(states) / sizeof(states[0]); i++) {
        lv_obj_add_state(close, states[i]);
        harness_settle();
        CHECK_INT(lv_obj_get_style_opa(close, LV_PART_MAIN), LV_OPA_COVER);
        lv_obj_remove_state(close, states[i]);
        harness_settle();
        CHECK_INT(lv_obj_get_style_opa(close, LV_PART_MAIN), LV_OPA_70);
    }
    lv_obj_add_state(close, LV_STATE_DISABLED);
    harness_settle();
    CHECK_INT(lv_obj_get_style_opa(close, LV_PART_MAIN), LV_OPA_50);
}

static void close_button_takes_a_size(void)
{
    lv_obj_t * close = close_button();
    lv_theme_shadcn_set_size(close, LV_THEME_SHADCN_SIZE_LG);
    lv_obj_update_layout(close);
    CHECK_INT(lv_obj_get_height(close), dp(48));
    CHECK_INT(touch_extra(close), 0);
    CHECK_INT(lv_obj_get_style_opa(close, LV_PART_MAIN), LV_OPA_70);
    CHECK(symbol_font(close) == harness_fonts()->normal);

    lv_theme_shadcn_set_size(close, LV_THEME_SHADCN_SIZE_SM);
    CHECK(symbol_font(close) == harness_fonts()->normal);
    lv_theme_shadcn_set_size(close, LV_THEME_SHADCN_SIZE_ICON_SM);
    CHECK(symbol_font(close) == harness_fonts()->normal);
}

static void close_button_keeps_its_font_with_a_variant(void)
{
    lv_obj_t * close = close_button();
    lv_theme_shadcn_set_variant(close, LV_THEME_SHADCN_VARIANT_DESTRUCTIVE);
    CHECK(symbol_font(close) == harness_fonts()->normal);
    lv_theme_shadcn_set_size(close, LV_THEME_SHADCN_SIZE_ICON_SM);
    CHECK(symbol_font(close) == harness_fonts()->normal);
    CHECK_INT(lv_obj_get_style_opa(close, LV_PART_MAIN), LV_OPA_70);
}

static void close_button_font_beats_the_medium_variant_font(void)
{
    /* With a medium font, every variant sets it, and the size styles set the small one. The font of the close
     * button must win over both. */
    static const lv_theme_shadcn_fonts_t medium_fonts = {
        .small = &lv_font_montserrat_12,
        .normal = &lv_font_montserrat_14,
        .large = &lv_font_montserrat_20,
        .medium = &lv_font_montserrat_24,
    };
    lv_theme_shadcn_init(harness_display(), dark(), &medium_fonts, LV_THEME_SHADCN_FLAG_NONE);
    lv_obj_t * close = close_button();
    CHECK(symbol_font(close) == &lv_font_montserrat_14);
    lv_theme_shadcn_set_variant(close, LV_THEME_SHADCN_VARIANT_OUTLINE);
    CHECK(symbol_font(close) == &lv_font_montserrat_14);
    lv_theme_shadcn_set_size(close, LV_THEME_SHADCN_SIZE_SM);
    CHECK(symbol_font(close) == &lv_font_montserrat_14);
    lv_theme_shadcn_set_variant(close, LV_THEME_SHADCN_VARIANT_DESTRUCTIVE);
    CHECK(symbol_font(close) == &lv_font_montserrat_14);
    CHECK_INT(lv_obj_get_style_opa(close, LV_PART_MAIN), LV_OPA_70);
    lv_obj_add_state(close, LV_STATE_HOVERED);
    harness_settle();
    CHECK_INT(lv_obj_get_style_opa(close, LV_PART_MAIN), LV_OPA_COVER);
}

static void close_button_takes_the_font_of_the_application(void)
{
    lv_obj_t * close = close_button();
    lv_obj_set_style_text_font(close, &lv_font_montserrat_28, LV_PART_MAIN);
    CHECK(symbol_font(close) == &lv_font_montserrat_28);
    /* A local style beats every theme style, also after the theme styles are added again on top. */
    lv_theme_shadcn_set_size(close, LV_THEME_SHADCN_SIZE_SM);
    CHECK(symbol_font(close) == &lv_font_montserrat_28);
    lv_theme_shadcn_set_variant(close, LV_THEME_SHADCN_VARIANT_DESTRUCTIVE);
    CHECK(symbol_font(close) == &lv_font_montserrat_28);
    lv_theme_shadcn_set_size(close, LV_THEME_SHADCN_SIZE_ICON_SM);
    CHECK(symbol_font(close) == &lv_font_montserrat_28);
    CHECK_INT(lv_obj_get_style_opa(close, LV_PART_MAIN), LV_OPA_70);
}

static void custom_header_buttons_are_small_too(void)
{
    lv_obj_t * mb = lv_msgbox_create(NULL);
    lv_obj_t * custom = lv_msgbox_add_header_button(mb, LV_SYMBOL_SETTINGS);
    lv_obj_update_layout(mb);
    CHECK_INT(lv_obj_get_style_opa(custom, LV_PART_MAIN), LV_OPA_70);
    CHECK_INT(lv_obj_get_width(custom), dp(32));
    CHECK(symbol_font(custom) == harness_fonts()->normal);
}

static void label_in_a_header_button_takes_the_normal_font(void)
{
    lv_obj_t * mb = lv_msgbox_create(NULL);
    lv_obj_t * custom = lv_msgbox_add_header_button(mb, NULL);
    lv_obj_t * label = lv_label_create(custom);
    lv_label_set_text(label, "Help");
    lv_obj_update_layout(mb);
    CHECK_INT(lv_obj_get_style_opa(custom, LV_PART_MAIN), LV_OPA_70);
    CHECK_INT(lv_obj_get_width(custom), dp(32));
    /* The label inherits the font of the button, which is the normal font. It is not the small font of the size
     * style, and not the large font of the header, which the label inherited before the close styles. */
    CHECK(lv_obj_get_style_text_font(label, LV_PART_MAIN) == harness_fonts()->normal);
}

int main(void)
{
    RUN(msgbox_parts);
    RUN(msgbox_text_has_line_space);
    RUN(card_description_has_line_space);
    RUN(close_button_is_a_small_square);
    RUN(close_button_is_muted_until_used);
    RUN(close_button_takes_a_size);
    RUN(close_button_keeps_its_font_with_a_variant);
    RUN(close_button_font_beats_the_medium_variant_font);
    RUN(close_button_takes_the_font_of_the_application);
    RUN(custom_header_buttons_are_small_too);
    RUN(label_in_a_header_button_takes_the_normal_font);
    return harness_result();
}
