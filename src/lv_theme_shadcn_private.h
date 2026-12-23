#ifndef LV_THEME_SHADCN_PRIVATE_H
#define LV_THEME_SHADCN_PRIVATE_H

#include "lv_theme_shadcn.h"

#define LV_THEME_SHADCN_VARIANT_COUNT 5
/* Surfaces with a style of their own: every surface but ::LV_THEME_SHADCN_SURFACE_TRANSPARENT. */
#define LV_THEME_SHADCN_SURFACE_COUNT 4
#define LV_THEME_SHADCN_RADIUS_COUNT 6
#define LV_THEME_SHADCN_SIZE_COUNT 6
#define LV_THEME_SHADCN_TEXT_COUNT 11
#define LV_THEME_SHADCN_ROLE_COUNT 16
#define LV_THEME_SHADCN_PULSE_MS 1000
#define LV_THEME_SHADCN_PRESS_MIX 26
/* Foreground mixed into the accent for pressed outline and ghost controls. shadcn's palettes give accent the colour
 * of muted (and often secondary), so a pressed accent alone vanishes on muted surfaces; 15 % keeps it at least 32
 * luminance levels away from background, card and muted for every base, after RGB565 quantization. */
#define LV_THEME_SHADCN_PRESS_ACCENT_MIX 38
#define LV_THEME_SHADCN_HOVER_OPA LV_OPA_90
#define LV_THEME_SHADCN_HOVER_SECONDARY_OPA LV_OPA_80
#define LV_THEME_SHADCN_DISABLED_OPA LV_OPA_50
#define LV_THEME_SHADCN_TRANSITION_MS 150

typedef struct {
    lv_color_t primary;
    lv_color_t primary_fg;
    lv_color_t secondary;
    lv_color_t secondary_fg;
    lv_color_t chart[5];
} lv_theme_shadcn_accent_colors_t;

extern const lv_theme_shadcn_palette_t lv_theme_shadcn_base_palettes[LV_THEME_SHADCN_BASE_COUNT][2];
extern const lv_theme_shadcn_accent_colors_t lv_theme_shadcn_accent_palettes[LV_THEME_SHADCN_ACCENT_COUNT - 1][2];
extern const char * const lv_theme_shadcn_base_names[LV_THEME_SHADCN_BASE_COUNT];
extern const char * const lv_theme_shadcn_accent_names[LV_THEME_SHADCN_ACCENT_COUNT];

typedef struct {
    int32_t space_xs;
    int32_t space_sm;
    int32_t space_md;
    int32_t space_lg;
    int32_t space_xl;
    int32_t radius_sm;
    int32_t radius_md;
    int32_t radius_lg;
    int32_t radius_xl;
    int32_t border_width;
    int32_t ring_width;
    int32_t ring_gap;
    int32_t control_height;
    int32_t control_height_sm;
    int32_t control_height_lg;
    int32_t touch_target;
    int32_t scrollbar_width;
} lv_theme_shadcn_metrics_t;

typedef struct {
    lv_style_t screen;
    lv_style_t scrollbar;
    lv_style_t scrollbar_scrolled;
    lv_style_t transition;
    lv_style_t focus_ring;
    lv_style_t disabled;
    lv_style_t surface[LV_THEME_SHADCN_SURFACE_COUNT];
    lv_style_t container;
    lv_style_t card;
    lv_style_t transparent;
    lv_style_t pad_none;
    lv_style_t pad_xs;
    lv_style_t pad_sm;
    lv_style_t pad_md;
    lv_style_t pad_lg;
    lv_style_t text_muted;
    lv_style_t font_small;
    lv_style_t font_large;
    lv_style_t accent;
    lv_style_t focused_input;
    lv_style_t error;
    lv_style_t error_text;
    lv_style_t control;
    lv_style_t fill_primary;
    lv_style_t switch_track;
    lv_style_t switch_knob;
    lv_style_t switch_knob_checked;
    lv_style_t switch_track_hovered;
    lv_style_t fill_primary_hovered;
    lv_style_t checkbox_main;
    lv_style_t checkbox_marker;
    lv_style_t checkbox_marker_checked;
    lv_style_t checkbox_marker_hovered;
    lv_style_t led;
    lv_style_t track;
    lv_style_t knob;
    lv_style_t slider_track;
    lv_style_t slider_knob;
    lv_style_t arc_track;
    lv_style_t arc_indicator;
    lv_style_t scale_main;
    lv_style_t scale_minor;
    lv_style_t scale_ticks;
    lv_style_t line;
    lv_style_t input;
    lv_style_t placeholder;
    lv_style_t cursor;
    lv_style_t popover_frame;
    lv_style_t option;
    lv_style_t key;
    lv_style_t key_pressed;
    lv_style_t key_control;
    lv_style_t roller;
    lv_style_t roller_option;
    lv_style_t list_text;
    lv_style_t list_button;
    lv_style_t clip_corner;
    lv_style_t table_cell;
    lv_style_t tab_bar;
    lv_style_t tab_button;
    lv_style_t tab_button_checked;
    lv_style_t calendar_day;
    lv_style_t chart;
    lv_style_t chart_series;
    lv_style_t backdrop;
    lv_style_t msgbox;
    lv_style_t msgbox_content;
    lv_style_t msgbox_footer;
    lv_style_t close_button;
    lv_style_t close_button_active;
    lv_style_t variant[LV_THEME_SHADCN_VARIANT_COUNT];
    lv_style_t variant_pressed[LV_THEME_SHADCN_VARIANT_COUNT];
    lv_style_t variant_hovered[LV_THEME_SHADCN_VARIANT_COUNT];
    lv_style_t size[LV_THEME_SHADCN_SIZE_COUNT - 1];
    lv_style_t text[LV_THEME_SHADCN_TEXT_COUNT - 1];
    lv_style_t role[LV_THEME_SHADCN_ROLE_COUNT - 1];
} lv_theme_shadcn_styles_t;

typedef struct lv_theme_shadcn_state_t {
    struct lv_theme_shadcn_state_t * next;
    lv_display_t * disp;
    lv_theme_t * theme;
    lv_theme_t * previous_theme;
    lv_theme_shadcn_palette_t palette;
    lv_theme_shadcn_fonts_t fonts;
    lv_theme_shadcn_flags_t flags;
    lv_theme_shadcn_radius_t radius;
    lv_theme_shadcn_metrics_t metrics;
    lv_style_transition_dsc_t transition_dsc;
    bool styles_ready;
    lv_theme_shadcn_styles_t styles;
} lv_theme_shadcn_state_t;

#define S(st) (&(st)->styles)

lv_theme_shadcn_state_t * lv_theme_shadcn_state_find(const lv_display_t * disp);
lv_theme_shadcn_state_t * lv_theme_shadcn_state_from_obj(const lv_obj_t * obj);
void lv_theme_shadcn_metrics_resolve(lv_theme_shadcn_state_t * st);
void lv_theme_shadcn_styles_build(lv_theme_shadcn_state_t * st);
void lv_theme_shadcn_styles_reset(lv_theme_shadcn_state_t * st);
void lv_theme_shadcn_apply_cb(lv_theme_t * th, lv_obj_t * obj);
void lv_theme_shadcn_add_interaction(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_style_selector_t part);
void lv_theme_shadcn_add_hover_filter(lv_obj_t * obj);
void lv_theme_shadcn_add_variant(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_theme_shadcn_variant_t variant);
bool lv_theme_shadcn_apply_actions(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_obj_t * parent);
void lv_theme_shadcn_add_button(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_theme_shadcn_variant_t variant);
bool lv_theme_shadcn_apply_toggles(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_obj_t * parent);
bool lv_theme_shadcn_apply_surfaces(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_obj_t * parent);
bool lv_theme_shadcn_apply_ranges(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_obj_t * parent);
bool lv_theme_shadcn_apply_collections(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_obj_t * parent);
bool lv_theme_shadcn_apply_overlays(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_obj_t * parent);
bool lv_theme_shadcn_apply_inputs(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_obj_t * parent);
void lv_theme_shadcn_add_close_styles(lv_theme_shadcn_state_t * st, lv_obj_t * obj);
void lv_theme_shadcn_add_size(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_theme_shadcn_size_t size);
void lv_theme_shadcn_set_touch_target(lv_theme_shadcn_state_t * st, lv_obj_t * obj);
int32_t lv_theme_shadcn_size_height(const lv_theme_shadcn_state_t * st, lv_theme_shadcn_size_t size);
void lv_theme_shadcn_set_toggle_touch_target(lv_obj_t * obj);
void lv_theme_shadcn_stop_pulse(lv_obj_t * obj);
bool lv_theme_shadcn_take_style(lv_obj_t * obj, const lv_style_t * style, lv_style_selector_t selector);

#endif
