#include "lv_theme_shadcn_private.h"

static const lv_style_prop_t transition_props[] = {
    LV_STYLE_BG_COLOR, LV_STYLE_BORDER_COLOR, LV_STYLE_OPA, LV_STYLE_PROP_INV
};

static const int32_t radius_centi_dp[LV_THEME_SHADCN_RADIUS_COUNT] = { 0, 480, 800, 1000, 1200, 1600 };

static int32_t dp(const lv_theme_shadcn_state_t * st, int32_t value)
{
    return lv_display_dpx(st->disp, value);
}

/* A medium font only restyles text once it differs from the body font: until then buttons and tabs keep inheriting
 * their font and card titles keep the large one, as before the slot existed. */
static const lv_font_t * medium_font(const lv_theme_shadcn_state_t * st)
{
    return st->fonts.medium != st->fonts.normal ? st->fonts.medium : NULL;
}

/* Space between the lines of wrapping body text. shadcn's descriptions use text-sm with leading-5, a 20 px line for
 * a 14 px font. A third of the line height of the font is 5 px for Montserrat 14, whose line is 16 px high: a 21 px
 * line, 1.5 times the font size. */
static int32_t body_line_space(const lv_font_t * font)
{
    return lv_font_get_line_height(font) / 3;
}

static int32_t radius_dp(const lv_theme_shadcn_state_t * st, int32_t scale_percent)
{
    int32_t centi = radius_centi_dp[st->radius] * scale_percent / 100;
    return (dp(st, centi) + 50) / 100;
}

void lv_theme_shadcn_metrics_resolve(lv_theme_shadcn_state_t * st)
{
    bool compact = (st->flags & LV_THEME_SHADCN_FLAG_COMPACT) != 0;
    lv_theme_shadcn_metrics_t * m = &st->metrics;
    m->space_xs = dp(st, compact ? 2 : 4);
    m->space_sm = dp(st, compact ? 4 : 8);
    m->space_md = dp(st, compact ? 8 : 12);
    m->space_lg = dp(st, compact ? 12 : 16);
    m->space_xl = dp(st, compact ? 16 : 24);
    m->radius_sm = radius_dp(st, 60);
    m->radius_md = radius_dp(st, 80);
    m->radius_lg = radius_dp(st, 100);
    m->radius_xl = radius_dp(st, 140);
    m->border_width = dp(st, 1);
    m->ring_width = dp(st, 2);
    m->ring_gap = dp(st, compact ? 1 : 2);
    m->control_height = dp(st, compact ? 32 : 40);
    m->control_height_sm = dp(st, compact ? 24 : 32);
    m->control_height_lg = dp(st, compact ? 40 : 48);
    m->touch_target = dp(st, compact ? 40 : 48);
    m->scrollbar_width = dp(st, compact ? 3 : 4);
}

static void build_base(lv_theme_shadcn_state_t * st)
{
    const lv_theme_shadcn_palette_t * p = &st->palette;
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    lv_theme_shadcn_styles_t * s = S(st);

    lv_style_set_bg_color(&s->screen, p->background);
    lv_style_set_bg_opa(&s->screen, LV_OPA_COVER);
    lv_style_set_text_color(&s->screen, p->foreground);
    lv_style_set_text_font(&s->screen, st->fonts.normal);

    lv_style_set_bg_color(&s->scrollbar, p->muted_fg);
    lv_style_set_bg_opa(&s->scrollbar, LV_OPA_40);
    lv_style_set_radius(&s->scrollbar, LV_RADIUS_CIRCLE);
    lv_style_set_width(&s->scrollbar, m->scrollbar_width);
    lv_style_set_pad_right(&s->scrollbar, m->space_xs);
    lv_style_set_pad_bottom(&s->scrollbar, m->space_xs);

    lv_style_set_bg_opa(&s->scrollbar_scrolled, LV_OPA_70);

    lv_style_transition_dsc_init(&st->transition_dsc, transition_props, lv_anim_path_linear,
                                 LV_THEME_SHADCN_TRANSITION_MS, 0, NULL);
    lv_style_set_transition(&s->transition, &st->transition_dsc);

    lv_style_set_outline_width(&s->focus_ring, m->ring_width);
    lv_style_set_outline_pad(&s->focus_ring, m->ring_gap);
    lv_style_set_outline_color(&s->focus_ring, p->ring);
    lv_style_set_outline_opa(&s->focus_ring, LV_OPA_COVER);

    lv_style_set_opa(&s->disabled, LV_THEME_SHADCN_DISABLED_OPA);
}

static void set_surface(lv_style_t * style, lv_color_t bg, lv_color_t fg)
{
    lv_style_set_bg_color(style, bg);
    lv_style_set_bg_opa(style, LV_OPA_COVER);
    lv_style_set_text_color(style, fg);
}

static void set_pad(lv_style_t * style, int32_t pad)
{
    lv_style_set_pad_all(style, pad);
    lv_style_set_pad_gap(style, pad);
}

static void build_surfaces(lv_theme_shadcn_state_t * st)
{
    const lv_theme_shadcn_palette_t * p = &st->palette;
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    lv_theme_shadcn_styles_t * s = S(st);

    set_surface(&s->surface[LV_THEME_SHADCN_SURFACE_BACKGROUND], p->background, p->foreground);
    set_surface(&s->surface[LV_THEME_SHADCN_SURFACE_CARD], p->card, p->card_fg);
    set_surface(&s->surface[LV_THEME_SHADCN_SURFACE_POPOVER], p->popover, p->popover_fg);
    set_surface(&s->surface[LV_THEME_SHADCN_SURFACE_MUTED], p->muted, p->muted_fg);

    lv_style_set_border_width(&s->container, m->border_width);
    lv_style_set_border_color(&s->container, p->border);
    lv_style_set_border_opa(&s->container, LV_OPA_COVER);
    lv_style_set_radius(&s->container, m->radius_md);
    lv_style_set_pad_all(&s->container, m->space_lg);
    lv_style_set_pad_gap(&s->container, m->space_md);

    lv_style_set_radius(&s->card, m->radius_xl);

    lv_style_set_bg_opa(&s->transparent, LV_OPA_TRANSP);
    lv_style_set_border_width(&s->transparent, 0);
    lv_style_set_radius(&s->transparent, 0);
    set_pad(&s->transparent, 0);

    set_pad(&s->pad_none, 0);
    set_pad(&s->pad_xs, m->space_xs);
    set_pad(&s->pad_sm, m->space_sm);
    set_pad(&s->pad_md, m->space_md);
    set_pad(&s->pad_lg, m->space_lg);

    lv_style_set_text_color(&s->text_muted, p->muted_fg);
    lv_style_set_text_font(&s->font_small, st->fonts.small);
    lv_style_set_text_font(&s->font_large, st->fonts.large);

    set_surface(&s->accent, p->accent, p->accent_fg);

    lv_style_set_border_color(&s->focused_input, p->ring);

    lv_style_set_border_color(&s->error, p->destructive);
    lv_style_set_outline_color(&s->error, p->destructive);
    lv_style_set_text_color(&s->error_text, p->destructive);
}

static void set_filled(lv_style_t * normal, lv_style_t * pressed, lv_color_t bg, lv_color_t fg)
{
    lv_style_set_bg_color(normal, bg);
    lv_style_set_bg_opa(normal, LV_OPA_COVER);
    lv_style_set_text_color(normal, fg);
    lv_style_set_border_width(normal, 0);
    lv_style_set_bg_color(pressed, lv_color_mix(fg, bg, LV_THEME_SHADCN_PRESS_MIX));
}

static void build_actions(lv_theme_shadcn_state_t * st)
{
    const lv_theme_shadcn_palette_t * p = &st->palette;
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    lv_theme_shadcn_styles_t * s = S(st);

    lv_style_set_min_height(&s->control, m->control_height);
    lv_style_set_height(&s->control, m->control_height);
    lv_style_set_radius(&s->control, m->radius_md);
    lv_style_set_pad_hor(&s->control, m->space_lg);
    lv_style_set_pad_ver(&s->control, m->space_sm);
    lv_style_set_pad_gap(&s->control, m->space_sm);
    lv_style_set_shadow_width(&s->control, 0);
#if LV_USE_FLEX
    lv_style_set_layout(&s->control, LV_LAYOUT_FLEX);
    lv_style_set_flex_flow(&s->control, LV_FLEX_FLOW_ROW);
    lv_style_set_flex_main_place(&s->control, LV_FLEX_ALIGN_CENTER);
    lv_style_set_flex_cross_place(&s->control, LV_FLEX_ALIGN_CENTER);
    lv_style_set_flex_track_place(&s->control, LV_FLEX_ALIGN_CENTER);
#endif

    set_filled(&s->variant[LV_THEME_SHADCN_VARIANT_DEFAULT], &s->variant_pressed[LV_THEME_SHADCN_VARIANT_DEFAULT], p->primary, p->primary_fg);
    set_filled(&s->variant[LV_THEME_SHADCN_VARIANT_SECONDARY], &s->variant_pressed[LV_THEME_SHADCN_VARIANT_SECONDARY], p->secondary, p->secondary_fg);
    /* Composite the Vega tints once per palette. All three fills are opaque. */
    lv_style_t * destructive = &s->variant[LV_THEME_SHADCN_VARIANT_DESTRUCTIVE];
    /* On a light tint the plain colour has a contrast of about 4 to 1. WCAG 2.1 asks for 4.5 to 1. */
    lv_color_t destructive_text = p->dark ? p->destructive : lv_color_mix(p->destructive, p->foreground, LV_OPA_80);
    set_surface(destructive, lv_color_mix(p->destructive, p->background, p->dark ? LV_OPA_20 : LV_OPA_10),
                destructive_text);
    lv_style_set_border_width(destructive, 0);
    lv_style_set_bg_color(&s->variant_pressed[LV_THEME_SHADCN_VARIANT_DESTRUCTIVE],
                          lv_color_mix(p->destructive, p->background, p->dark ? LV_OPA_40 : LV_OPA_30));

    lv_style_t * outline = &s->variant[LV_THEME_SHADCN_VARIANT_OUTLINE];
    lv_style_set_bg_opa(outline, LV_OPA_TRANSP);
    lv_style_set_border_width(outline, m->border_width);
    lv_style_set_border_color(outline, p->input);
    lv_style_set_border_opa(outline, LV_OPA_COVER);
    lv_style_set_text_color(outline, p->foreground);

    lv_style_t * ghost = &s->variant[LV_THEME_SHADCN_VARIANT_GHOST];
    lv_style_set_bg_opa(ghost, LV_OPA_TRANSP);
    lv_style_set_border_width(ghost, 0);
    lv_style_set_text_color(ghost, p->foreground);

    lv_color_t accent_pressed = lv_color_mix(p->foreground, p->accent, LV_THEME_SHADCN_PRESS_ACCENT_MIX);
    set_surface(&s->variant_pressed[LV_THEME_SHADCN_VARIANT_OUTLINE], accent_pressed, p->accent_fg);
    set_surface(&s->variant_pressed[LV_THEME_SHADCN_VARIANT_GHOST], accent_pressed, p->accent_fg);

    lv_style_set_bg_color(&s->variant_hovered[LV_THEME_SHADCN_VARIANT_DEFAULT],
                          lv_color_mix(p->primary, p->background, LV_THEME_SHADCN_HOVER_OPA));
    lv_style_set_bg_color(&s->variant_hovered[LV_THEME_SHADCN_VARIANT_SECONDARY],
                          lv_color_mix(p->secondary, p->background, LV_THEME_SHADCN_HOVER_SECONDARY_OPA));
    lv_style_set_bg_color(&s->variant_hovered[LV_THEME_SHADCN_VARIANT_DESTRUCTIVE],
                          lv_color_mix(p->destructive, p->background, p->dark ? LV_OPA_30 : LV_OPA_20));
    set_surface(&s->variant_hovered[LV_THEME_SHADCN_VARIANT_OUTLINE], p->accent, p->accent_fg);
    set_surface(&s->variant_hovered[LV_THEME_SHADCN_VARIANT_GHOST], p->accent, p->accent_fg);

    /* In the variant styles rather than `control`, which dropdown triggers and every tab button share: only
     * buttons and button matrix items get a variant. Labels inherit it, and smaller sizes still switch to the small
     * font. */
    const lv_font_t * medium = medium_font(st);
    if(medium) {
        for(int i = 0; i < LV_THEME_SHADCN_VARIANT_COUNT; i++) lv_style_set_text_font(&s->variant[i], medium);
    }
}

int32_t lv_theme_shadcn_size_height(const lv_theme_shadcn_state_t * st, lv_theme_shadcn_size_t size)
{
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    switch(size) {
        case LV_THEME_SHADCN_SIZE_SM:
        case LV_THEME_SHADCN_SIZE_ICON_SM:
            return m->control_height_sm;
        case LV_THEME_SHADCN_SIZE_LG:
        case LV_THEME_SHADCN_SIZE_ICON_LG:
            return m->control_height_lg;
        default:
            return m->control_height;
    }
}

static void set_size(lv_theme_shadcn_state_t * st, lv_theme_shadcn_size_t size, int32_t pad_hor, int32_t gap,
                     const lv_font_t * font)
{
    lv_style_t * style = &S(st)->size[size - 1];
    int32_t h = lv_theme_shadcn_size_height(st, size);
    lv_style_set_height(style, h);
    lv_style_set_min_height(style, h);
    lv_style_set_pad_hor(style, pad_hor);
    lv_style_set_pad_gap(style, gap);
    if(size >= LV_THEME_SHADCN_SIZE_ICON) {
        lv_style_set_width(style, h);
        lv_style_set_min_width(style, h);
    }
    if(font) lv_style_set_text_font(style, font);
}

static void build_sizes(lv_theme_shadcn_state_t * st)
{
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    int32_t gap_sm = (m->space_xs + m->space_sm) / 2;
    set_size(st, LV_THEME_SHADCN_SIZE_SM, m->space_md, gap_sm, st->fonts.small);
    set_size(st, LV_THEME_SHADCN_SIZE_LG, m->space_xl, m->space_sm, NULL);
    set_size(st, LV_THEME_SHADCN_SIZE_ICON, 0, m->space_sm, NULL);
    set_size(st, LV_THEME_SHADCN_SIZE_ICON_SM, 0, gap_sm, st->fonts.small);
    set_size(st, LV_THEME_SHADCN_SIZE_ICON_LG, 0, m->space_sm, NULL);
}

static void build_toggles(lv_theme_shadcn_state_t * st)
{
    const lv_theme_shadcn_palette_t * p = &st->palette;
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    lv_theme_shadcn_styles_t * s = S(st);

    lv_style_set_bg_color(&s->fill_primary, p->primary);
    lv_style_set_bg_opa(&s->fill_primary, LV_OPA_COVER);
    lv_style_set_radius(&s->fill_primary, LV_RADIUS_CIRCLE);

    lv_style_set_bg_color(&s->switch_track, p->input);
    lv_style_set_bg_opa(&s->switch_track, LV_OPA_COVER);
    lv_style_set_radius(&s->switch_track, LV_RADIUS_CIRCLE);
    lv_style_set_border_width(&s->switch_track, 0);

    lv_style_set_bg_color(&s->switch_knob, p->dark ? p->foreground : p->background);
    lv_style_set_bg_opa(&s->switch_knob, LV_OPA_COVER);
    lv_style_set_radius(&s->switch_knob, LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&s->switch_knob, -m->space_xs / 2);

    lv_style_set_bg_color(&s->switch_knob_checked, p->primary_fg);

    lv_style_set_bg_color(&s->switch_track_hovered, lv_color_mix(p->input, p->foreground, LV_THEME_SHADCN_HOVER_OPA));

    lv_color_t primary_hovered = lv_color_mix(p->primary, p->background, LV_THEME_SHADCN_HOVER_OPA);
    lv_style_set_bg_color(&s->fill_primary_hovered, primary_hovered);
    lv_style_set_border_color(&s->fill_primary_hovered, primary_hovered);

    lv_style_set_pad_all(&s->checkbox_main, 0);
    lv_style_set_pad_column(&s->checkbox_main, m->space_sm);

    lv_style_set_bg_color(&s->checkbox_marker, p->background);
    lv_style_set_bg_opa(&s->checkbox_marker, LV_OPA_COVER);
    lv_style_set_border_width(&s->checkbox_marker, m->border_width);
    lv_style_set_border_color(&s->checkbox_marker, p->input);
    lv_style_set_border_opa(&s->checkbox_marker, LV_OPA_COVER);
    lv_style_set_radius(&s->checkbox_marker, m->radius_sm);
    lv_style_set_pad_all(&s->checkbox_marker, m->space_xs / 2);
    lv_style_set_text_font(&s->checkbox_marker, st->fonts.small);

    lv_style_set_bg_color(&s->checkbox_marker_checked, p->primary);
    lv_style_set_border_color(&s->checkbox_marker_checked, p->primary);
    lv_style_set_text_color(&s->checkbox_marker_checked, p->primary_fg);
    lv_style_set_bg_image_src(&s->checkbox_marker_checked, LV_SYMBOL_OK);

    lv_style_set_bg_color(&s->checkbox_marker_hovered, p->accent);

    lv_style_set_bg_color(&s->led, lv_color_white());
    lv_style_set_bg_opa(&s->led, LV_OPA_COVER);
    lv_style_set_border_width(&s->led, 0);
    lv_style_set_shadow_width(&s->led, 0);
    lv_style_set_shadow_spread(&s->led, 0);
    lv_style_set_radius(&s->led, LV_RADIUS_CIRCLE);
}

static void set_track(lv_style_t * style, lv_color_t color)
{
    lv_style_set_bg_color(style, color);
    lv_style_set_bg_opa(style, LV_OPA_COVER);
    lv_style_set_radius(style, LV_RADIUS_CIRCLE);
    lv_style_set_border_width(style, 0);
}

static void set_knob(lv_style_t * style, const lv_theme_shadcn_state_t * st, lv_color_t color, int32_t padding)
{
    lv_style_set_bg_color(style, color);
    lv_style_set_bg_opa(style, LV_OPA_COVER);
    lv_style_set_border_width(style, st->metrics.ring_width);
    lv_style_set_border_color(style, st->palette.primary);
    lv_style_set_border_opa(style, LV_OPA_COVER);
    lv_style_set_radius(style, LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(style, padding);
}

static void build_ranges(lv_theme_shadcn_state_t * st)
{
    const lv_theme_shadcn_palette_t * p = &st->palette;
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    lv_theme_shadcn_styles_t * s = S(st);

    set_track(&s->track, p->secondary);
    set_track(&s->slider_track, p->muted);
    lv_style_set_height(&s->slider_track, dp(st, 6));
    lv_style_set_transition(&s->slider_track, &st->transition_dsc);
    set_knob(&s->knob, st, p->background, m->space_xs);
    set_knob(&s->slider_knob, st, lv_color_white(), dp(st, 5));

    lv_style_set_arc_color(&s->arc_track, p->secondary);
    lv_style_set_arc_width(&s->arc_track, m->space_sm);
    lv_style_set_arc_rounded(&s->arc_track, true);
    lv_style_set_bg_opa(&s->arc_track, LV_OPA_TRANSP);

    lv_style_set_arc_color(&s->arc_indicator, p->primary);
    lv_style_set_arc_width(&s->arc_indicator, m->space_sm);
    lv_style_set_arc_rounded(&s->arc_indicator, true);

    lv_style_set_line_color(&s->scale_main, p->border);
    lv_style_set_line_width(&s->scale_main, m->ring_width);
    lv_style_set_arc_color(&s->scale_main, p->border);
    lv_style_set_arc_width(&s->scale_main, m->ring_width);
    lv_style_set_text_color(&s->scale_main, p->muted_fg);

    lv_style_set_line_color(&s->scale_minor, p->border);
    lv_style_set_line_width(&s->scale_minor, m->border_width);
    lv_style_set_length(&s->scale_minor, m->space_xs);

    lv_style_set_line_color(&s->scale_ticks, p->muted_fg);
    lv_style_set_line_width(&s->scale_ticks, m->ring_width);
    lv_style_set_length(&s->scale_ticks, m->space_sm);
    lv_style_set_text_color(&s->scale_ticks, p->muted_fg);

    lv_style_set_line_color(&s->line, p->foreground);
    lv_style_set_line_width(&s->line, m->ring_width);
    lv_style_set_line_rounded(&s->line, true);
}

/* LVGL draws each selection across the full width. Use the surface colour for the inset
 * and draw the frame last so that the selection cannot cover its vertical edges. */
static void set_option(lv_style_t * style, const lv_theme_shadcn_state_t * st, lv_color_t surface)
{
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    set_surface(style, st->palette.accent, st->palette.accent_fg);
    lv_style_set_radius(style, m->radius_sm + m->space_xs);
    lv_style_set_border_width(style, m->space_xs);
    lv_style_set_border_color(style, surface);
    lv_style_set_border_opa(style, LV_OPA_COVER);
}

static void build_inputs(lv_theme_shadcn_state_t * st)
{
    const lv_theme_shadcn_palette_t * p = &st->palette;
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    lv_theme_shadcn_styles_t * s = S(st);

    lv_color_t field = p->dark ? lv_color_mix(p->input, p->background, LV_OPA_30) : p->background;
    set_surface(&s->input, field, p->foreground);
    lv_style_set_border_width(&s->input, m->border_width);
    lv_style_set_border_color(&s->input, p->input);
    lv_style_set_border_opa(&s->input, LV_OPA_COVER);
    lv_style_set_radius(&s->input, m->radius_md);
    lv_style_set_pad_hor(&s->input, m->space_md);
    /* LVGL sizes a single line to its content. Split the remaining pixels between the two edges. */
    int32_t padding = m->control_height - 2 * m->border_width - lv_font_get_line_height(st->fonts.normal);
    if(padding < 0) padding = 0;
    lv_style_set_pad_top(&s->input, padding / 2);
    lv_style_set_pad_bottom(&s->input, padding - padding / 2);
    lv_style_set_transition(&s->input, &st->transition_dsc);

    lv_style_set_text_color(&s->placeholder, p->muted_fg);

    lv_style_set_border_color(&s->cursor, p->foreground);
    lv_style_set_border_width(&s->cursor, m->ring_width);
    lv_style_set_border_side(&s->cursor, LV_BORDER_SIDE_LEFT);
    lv_style_set_pad_left(&s->cursor, -m->border_width);
    lv_style_set_anim_duration(&s->cursor, 400);

    int32_t line_space = m->control_height - lv_font_get_line_height(st->fonts.normal);
    if(line_space < 0) line_space = 0;
    set_option(&s->option, st, p->popover);
    set_option(&s->roller_option, st, field);

    set_surface(&s->popover_frame, p->popover, p->popover_fg);
    lv_style_set_border_width(&s->popover_frame, m->border_width);
    lv_style_set_border_color(&s->popover_frame, p->border);
    lv_style_set_border_opa(&s->popover_frame, LV_OPA_COVER);
    lv_style_set_radius(&s->popover_frame, m->radius_md);
    lv_style_set_border_post(&s->popover_frame, true);
    lv_style_set_pad_hor(&s->popover_frame, m->space_sm + m->space_xs);
    lv_style_set_pad_ver(&s->popover_frame, (line_space + 1) / 2 + m->space_xs);
    lv_style_set_text_line_space(&s->popover_frame, line_space);

    set_surface(&s->key, p->secondary, p->secondary_fg);
    lv_style_set_radius(&s->key, m->radius_md);
    lv_style_set_border_width(&s->key, 0);
    lv_style_set_shadow_width(&s->key, 0);

    lv_style_set_bg_color(&s->key_pressed, lv_color_mix(p->secondary_fg, p->secondary, LV_THEME_SHADCN_PRESS_MIX));

    set_surface(&s->key_control, p->input, p->foreground);

    lv_style_set_pad_ver(&s->roller, m->space_sm);
    lv_style_set_text_align(&s->roller, LV_TEXT_ALIGN_CENTER);
    lv_style_set_border_post(&s->roller, true);
    int32_t roller_space = m->control_height_sm - lv_font_get_line_height(st->fonts.normal);
    lv_style_set_text_line_space(&s->roller, roller_space > 0 ? roller_space : 0);
    lv_style_set_anim_duration(&s->roller, 200);
}

static void build_collections(lv_theme_shadcn_state_t * st)
{
    const lv_theme_shadcn_palette_t * p = &st->palette;
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    lv_theme_shadcn_styles_t * s = S(st);

    lv_style_set_bg_opa(&s->list_text, LV_OPA_TRANSP);
    lv_style_set_text_color(&s->list_text, p->muted_fg);
    lv_style_set_text_font(&s->list_text, st->fonts.small);
    lv_style_set_pad_hor(&s->list_text, m->space_md);
    lv_style_set_pad_ver(&s->list_text, m->space_sm);

    lv_style_set_bg_opa(&s->list_button, LV_OPA_TRANSP);
    lv_style_set_text_color(&s->list_button, p->foreground);
    lv_style_set_border_width(&s->list_button, m->border_width);
    lv_style_set_border_color(&s->list_button, p->border);
    lv_style_set_border_side(&s->list_button, LV_BORDER_SIDE_BOTTOM);
    lv_style_set_radius(&s->list_button, 0);
    lv_style_set_pad_all(&s->list_button, m->space_md);
    lv_style_set_pad_gap(&s->list_button, m->space_md);
    lv_style_set_min_height(&s->list_button, m->touch_target);

    lv_style_set_clip_corner(&s->clip_corner, true);

    lv_style_set_bg_opa(&s->table_cell, LV_OPA_TRANSP);
    lv_style_set_text_color(&s->table_cell, p->foreground);
    lv_style_set_border_width(&s->table_cell, m->border_width);
    lv_style_set_border_color(&s->table_cell, p->border);
    lv_style_set_border_opa(&s->table_cell, LV_OPA_COVER);
    lv_style_set_border_side(&s->table_cell, LV_BORDER_SIDE_BOTTOM);
    lv_style_set_pad_all(&s->table_cell, m->space_sm);

    set_surface(&s->tab_bar, p->muted, p->muted_fg);
    lv_style_set_radius(&s->tab_bar, m->radius_md);
    lv_style_set_pad_all(&s->tab_bar, m->space_xs);
    lv_style_set_pad_gap(&s->tab_bar, m->space_xs);
    lv_style_set_border_width(&s->tab_bar, 0);

    lv_style_set_bg_opa(&s->tab_button, LV_OPA_TRANSP);
    lv_style_set_text_color(&s->tab_button, p->muted_fg);
    lv_style_set_radius(&s->tab_button, m->radius_sm);
    lv_style_set_border_width(&s->tab_button, 0);
    lv_style_set_min_height(&s->tab_button, 0);
    lv_style_set_pad_ver(&s->tab_button, m->space_xs);

    set_surface(&s->tab_button_checked, p->background, p->foreground);
    if(medium_font(st)) lv_style_set_text_font(&s->tab_button_checked, medium_font(st));

    set_surface(&s->calendar_day, p->card, p->card_fg);
    lv_style_set_border_width(&s->calendar_day, m->border_width);
    lv_style_set_border_color(&s->calendar_day, p->card);
    lv_style_set_border_opa(&s->calendar_day, LV_OPA_COVER);
    lv_style_set_radius(&s->calendar_day, m->radius_sm);

    lv_style_set_line_color(&s->chart, p->border);
    lv_style_set_line_width(&s->chart, m->border_width);

    lv_style_set_line_width(&s->chart_series, dp(st, 3));
    lv_style_set_radius(&s->chart_series, dp(st, 3));
    lv_style_set_size(&s->chart_series, dp(st, 8), dp(st, 8));
    lv_style_set_pad_column(&s->chart_series, dp(st, 2));
}

static void build_overlays(lv_theme_shadcn_state_t * st)
{
    const lv_theme_shadcn_palette_t * p = &st->palette;
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    lv_theme_shadcn_styles_t * s = S(st);

    lv_style_set_bg_color(&s->backdrop, lv_color_black());
    lv_style_set_bg_opa(&s->backdrop, LV_OPA_50);

    lv_style_set_border_width(&s->msgbox, m->border_width);
    lv_style_set_border_color(&s->msgbox, p->border);
    lv_style_set_border_opa(&s->msgbox, LV_OPA_COVER);
    lv_style_set_radius(&s->msgbox, m->radius_xl);
    lv_style_set_pad_all(&s->msgbox, m->space_xl);
    lv_style_set_pad_gap(&s->msgbox, m->space_md);
    lv_style_set_shadow_width(&s->msgbox, 0);

    lv_style_set_text_line_space(&s->msgbox_content, body_line_space(st->fonts.normal));

    /* shadcn's dialog close control: a 16 px icon at 70 percent opacity, at full opacity when hovered, focused or
     * pressed. The body font is the nearest to 16 px: the header's large font makes the symbol heavy, and the small
     * font of the icon size makes it tiny. The font is a style of the button, which the symbol inherits. The size
     * and variant styles of the button set a font too, so the close styles must come after them (see
     * raise_close_styles). */
    lv_style_set_opa(&s->close_button, LV_OPA_70);
    lv_style_set_text_font(&s->close_button, st->fonts.normal);
    lv_style_set_opa(&s->close_button_active, LV_OPA_COVER);

    lv_style_set_bg_opa(&s->msgbox_footer, LV_OPA_TRANSP);
    lv_style_set_border_width(&s->msgbox_footer, 0);
    lv_style_set_pad_all(&s->msgbox_footer, 0);
    lv_style_set_pad_column(&s->msgbox_footer, m->space_sm);
}

static lv_style_t * text_style(lv_theme_shadcn_state_t * st, lv_theme_shadcn_text_t role)
{
    return &S(st)->text[role - 1];
}

static void build_text(lv_theme_shadcn_state_t * st)
{
    const lv_theme_shadcn_palette_t * p = &st->palette;
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    const lv_theme_shadcn_fonts_t * f = &st->fonts;

    lv_style_set_text_font(text_style(st, LV_THEME_SHADCN_TEXT_H1), f->h1);
    lv_style_set_text_font(text_style(st, LV_THEME_SHADCN_TEXT_H2), f->h2);
    lv_style_set_text_font(text_style(st, LV_THEME_SHADCN_TEXT_H3), f->h3);
    lv_style_set_text_font(text_style(st, LV_THEME_SHADCN_TEXT_H4), f->large);

    lv_style_t * paragraph = text_style(st, LV_THEME_SHADCN_TEXT_P);
    lv_style_set_text_font(paragraph, f->normal);
    lv_style_set_text_line_space(paragraph, lv_font_get_line_height(f->normal) / 2);

    lv_style_t * lead = text_style(st, LV_THEME_SHADCN_TEXT_LEAD);
    lv_style_set_text_font(lead, f->large);
    lv_style_set_text_color(lead, p->muted_fg);
    lv_style_set_text_line_space(lead, lv_font_get_line_height(f->large) / 4);

    lv_style_set_text_font(text_style(st, LV_THEME_SHADCN_TEXT_LARGE), f->large);
    lv_style_set_text_font(text_style(st, LV_THEME_SHADCN_TEXT_SMALL), f->small);

    lv_style_t * muted = text_style(st, LV_THEME_SHADCN_TEXT_MUTED);
    lv_style_set_text_font(muted, f->small);
    lv_style_set_text_color(muted, p->muted_fg);

    lv_style_t * code = text_style(st, LV_THEME_SHADCN_TEXT_CODE);
    lv_style_set_text_font(code, f->mono);
    lv_style_set_bg_color(code, p->muted);
    lv_style_set_bg_opa(code, LV_OPA_COVER);
    lv_style_set_radius(code, m->radius_sm);
    lv_style_set_pad_hor(code, m->space_xs);
    lv_style_set_pad_ver(code, m->space_xs / 2);
}

static lv_style_t * role_style(lv_theme_shadcn_state_t * st, lv_theme_shadcn_role_t role)
{
    return &S(st)->role[role - 1];
}

static void set_flex(lv_style_t * style, lv_flex_flow_t flow, lv_flex_align_t cross)
{
#if LV_USE_FLEX
    lv_style_set_layout(style, LV_LAYOUT_FLEX);
    lv_style_set_flex_flow(style, flow);
    lv_style_set_flex_main_place(style, LV_FLEX_ALIGN_START);
    lv_style_set_flex_cross_place(style, cross);
    lv_style_set_flex_track_place(style, LV_FLEX_ALIGN_START);
#else
    LV_UNUSED(style);
    LV_UNUSED(flow);
    LV_UNUSED(cross);
#endif
}

static void set_plain(lv_style_t * style)
{
    lv_style_set_border_width(style, 0);
    lv_style_set_shadow_width(style, 0);
    lv_style_set_outline_width(style, 0);
    set_pad(style, 0);
}

static void set_badge(lv_theme_shadcn_state_t * st, lv_theme_shadcn_role_t role, lv_color_t bg, lv_opa_t bg_opa,
                      lv_color_t fg, lv_color_t border, lv_opa_t border_opa)
{
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    lv_style_t * style = role_style(st, role);
    lv_style_set_bg_color(style, bg);
    lv_style_set_bg_opa(style, bg_opa);
    lv_style_set_text_color(style, fg);
    lv_style_set_text_font(style, st->fonts.small);
    lv_style_set_border_width(style, m->border_width);
    lv_style_set_border_color(style, border);
    lv_style_set_border_opa(style, border_opa);
    lv_style_set_radius(style, LV_RADIUS_CIRCLE);
    lv_style_set_shadow_width(style, 0);
    lv_style_set_pad_hor(style, m->space_sm);
    lv_style_set_pad_ver(style, m->space_xs / 2);
    lv_style_set_pad_gap(style, m->space_xs);
    lv_style_set_width(style, LV_SIZE_CONTENT);
    lv_style_set_height(style, LV_SIZE_CONTENT);
    lv_style_set_min_height(style, 0);
    set_flex(style, LV_FLEX_FLOW_ROW, LV_FLEX_ALIGN_CENTER);
}

static void set_alert(lv_theme_shadcn_state_t * st, lv_theme_shadcn_role_t role, lv_color_t fg)
{
    const lv_theme_shadcn_palette_t * p = &st->palette;
    const lv_theme_shadcn_metrics_t * m = &st->metrics;
    lv_style_t * style = role_style(st, role);
    set_surface(style, p->card, fg);
    lv_style_set_border_width(style, m->border_width);
    lv_style_set_border_color(style, p->border);
    lv_style_set_border_opa(style, LV_OPA_COVER);
    lv_style_set_radius(style, m->radius_lg);
    lv_style_set_shadow_width(style, 0);
    lv_style_set_pad_hor(style, m->space_lg);
    lv_style_set_pad_ver(style, m->space_md);
    lv_style_set_pad_row(style, m->space_xs / 2);
    lv_style_set_pad_column(style, m->space_md);
    lv_style_set_width(style, lv_pct(100));
    lv_style_set_height(style, LV_SIZE_CONTENT);
    set_flex(style, LV_FLEX_FLOW_COLUMN, LV_FLEX_ALIGN_START);
}

static void set_separator(lv_theme_shadcn_state_t * st, lv_theme_shadcn_role_t role, int32_t w, int32_t h)
{
    lv_style_t * style = role_style(st, role);
    lv_style_set_bg_color(style, st->palette.border);
    lv_style_set_bg_opa(style, LV_OPA_COVER);
    lv_style_set_radius(style, 0);
    set_plain(style);
    lv_style_set_width(style, w);
    lv_style_set_height(style, h);
    lv_style_set_min_width(style, 0);
    lv_style_set_min_height(style, 0);
}

static void set_card_part(lv_theme_shadcn_state_t * st, lv_theme_shadcn_role_t role, lv_flex_flow_t flow,
                          lv_flex_align_t cross, int32_t gap)
{
    lv_style_t * style = role_style(st, role);
    lv_style_set_bg_opa(style, LV_OPA_TRANSP);
    lv_style_set_radius(style, 0);
    set_plain(style);
    lv_style_set_pad_gap(style, gap);
    lv_style_set_width(style, lv_pct(100));
    lv_style_set_height(style, LV_SIZE_CONTENT);
    set_flex(style, flow, cross);
}

static void build_roles(lv_theme_shadcn_state_t * st)
{
    const lv_theme_shadcn_palette_t * p = &st->palette;
    const lv_theme_shadcn_metrics_t * m = &st->metrics;

    set_badge(st, LV_THEME_SHADCN_ROLE_BADGE, p->primary, LV_OPA_COVER, p->primary_fg, p->primary, LV_OPA_TRANSP);
    set_badge(st, LV_THEME_SHADCN_ROLE_BADGE_SECONDARY, p->secondary, LV_OPA_COVER, p->secondary_fg, p->secondary,
              LV_OPA_TRANSP);
    set_badge(st, LV_THEME_SHADCN_ROLE_BADGE_OUTLINE, p->background, LV_OPA_TRANSP, p->foreground, p->border,
              LV_OPA_COVER);
    set_badge(st, LV_THEME_SHADCN_ROLE_BADGE_DESTRUCTIVE, p->destructive, p->dark ? LV_OPA_60 : LV_OPA_COVER,
              p->destructive_fg, p->destructive, LV_OPA_TRANSP);

    set_alert(st, LV_THEME_SHADCN_ROLE_ALERT, p->card_fg);
    set_alert(st, LV_THEME_SHADCN_ROLE_ALERT_DESTRUCTIVE, p->destructive);

    set_separator(st, LV_THEME_SHADCN_ROLE_SEPARATOR, lv_pct(100), m->border_width);
    set_separator(st, LV_THEME_SHADCN_ROLE_SEPARATOR_VERTICAL, m->border_width, lv_pct(100));

    lv_style_t * skeleton = role_style(st, LV_THEME_SHADCN_ROLE_SKELETON);
    lv_style_set_bg_color(skeleton, p->muted);
    lv_style_set_bg_opa(skeleton, LV_OPA_COVER);
    lv_style_set_radius(skeleton, m->radius_md);
    set_plain(skeleton);

    set_card_part(st, LV_THEME_SHADCN_ROLE_CARD_HEADER, LV_FLEX_FLOW_COLUMN, LV_FLEX_ALIGN_START, m->space_xs);
    set_card_part(st, LV_THEME_SHADCN_ROLE_CARD_CONTENT, LV_FLEX_FLOW_COLUMN, LV_FLEX_ALIGN_START, m->space_md);
    set_card_part(st, LV_THEME_SHADCN_ROLE_CARD_FOOTER, LV_FLEX_FLOW_ROW, LV_FLEX_ALIGN_CENTER, m->space_sm);

    lv_style_t * title = role_style(st, LV_THEME_SHADCN_ROLE_CARD_TITLE);
    lv_style_set_text_font(title, medium_font(st) ? medium_font(st) : st->fonts.large);
    lv_style_set_text_line_space(title, 0);

    /* A radio's indicator is the checkbox marker made round, with no check mark. A border in the marker's own
     * background colour hides all of its fill but a central dot, and an outline pulled 1 dp inwards draws the
     * input ring. Unchecked, the fill is the background, so only the ring shows; checked, the checkbox's primary
     * fill shows as the dot, hover colour included. The marker's size follows the label's font, sized here from
     * the body font. */
    int32_t marker = lv_font_get_line_height(st->fonts.normal) + 2 * (m->space_xs / 2);
    lv_style_t * radio = role_style(st, LV_THEME_SHADCN_ROLE_RADIO);
    lv_style_set_radius(radio, LV_RADIUS_CIRCLE);
    lv_style_set_bg_image_src(radio, NULL);
    lv_style_set_border_color(radio, p->background);
    lv_style_set_border_width(radio, LV_MAX(marker * 28 / 100, m->border_width + 1));
    lv_style_set_outline_width(radio, m->border_width);
    lv_style_set_outline_color(radio, p->input);
    lv_style_set_outline_opa(radio, LV_OPA_COVER);
    lv_style_set_outline_pad(radio, -m->border_width);

    lv_style_t * description = role_style(st, LV_THEME_SHADCN_ROLE_CARD_DESCRIPTION);
    lv_style_set_text_font(description, st->fonts.small);
    lv_style_set_text_color(description, p->muted_fg);
    lv_style_set_text_line_space(description, body_line_space(st->fonts.small));
}

void lv_theme_shadcn_styles_reset(lv_theme_shadcn_state_t * st)
{
    lv_style_t * styles = (lv_style_t *)S(st);
    size_t count = sizeof(lv_theme_shadcn_styles_t) / sizeof(lv_style_t);
    for(size_t i = 0; i < count; i++) {
        if(st->styles_ready) lv_style_reset(&styles[i]);
        else lv_style_init(&styles[i]);
    }
    st->styles_ready = true;
}

void lv_theme_shadcn_styles_build(lv_theme_shadcn_state_t * st)
{
    lv_theme_shadcn_styles_reset(st);
    build_base(st);
    build_surfaces(st);
    build_actions(st);
    build_sizes(st);
    build_toggles(st);
    build_ranges(st);
    build_inputs(st);
    build_collections(st);
    build_overlays(st);
    build_text(st);
    build_roles(st);
}
