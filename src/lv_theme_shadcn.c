#include "lv_theme_shadcn_private.h"

static lv_theme_shadcn_state_t * states;

static void display_event_cb(lv_event_t * e);

lv_theme_shadcn_state_t * lv_theme_shadcn_state_find(const lv_display_t * disp)
{
    for(lv_theme_shadcn_state_t * st = states; st; st = st->next) {
        if(st->disp == disp) return st;
    }
    return NULL;
}

lv_theme_shadcn_state_t * lv_theme_shadcn_state_from_obj(const lv_obj_t * obj)
{
    if(obj == NULL) return NULL;
    lv_display_t * disp = lv_obj_get_display(obj);
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_find(disp);
    if(st == NULL || lv_display_get_theme(disp) != st->theme) return NULL;
    return st;
}

static void resolve_fonts(lv_theme_shadcn_state_t * st, const lv_theme_shadcn_fonts_t * fonts)
{
    lv_theme_shadcn_fonts_t f = { 0 };
    if(fonts) f = *fonts;
    if(f.normal == NULL) f.normal = LV_FONT_DEFAULT;
    if(f.medium == NULL) f.medium = f.normal;
    if(f.small == NULL) f.small = f.normal;
    if(f.large == NULL) f.large = f.normal;
    if(f.mono == NULL) f.mono = f.normal;
    if(f.h3 == NULL) f.h3 = f.large;
    if(f.h2 == NULL) f.h2 = f.h3;
    if(f.h1 == NULL) f.h1 = f.h2;
    st->fonts = f;
}

static void rebuild(lv_theme_shadcn_state_t * st)
{
    lv_theme_shadcn_metrics_resolve(st);
    lv_theme_shadcn_styles_build(st);
    if(lv_display_get_theme(st->disp) == st->theme) lv_obj_report_style_change(NULL);
}

static void unlink_state(lv_theme_shadcn_state_t * st)
{
    lv_theme_shadcn_state_t ** link = &states;
    while(*link && *link != st) link = &(*link)->next;
    if(*link) *link = st->next;
}

static lv_obj_tree_walk_res_t detach_cb(lv_obj_t * obj, void * user_data)
{
    lv_theme_shadcn_state_t * st = user_data;
    if(lv_obj_get_display(obj) != st->disp) return LV_OBJ_TREE_WALK_SKIP_CHILDREN;
    lv_theme_shadcn_stop_pulse(obj);
    lv_style_t * styles = (lv_style_t *)S(st);
    size_t count = sizeof(lv_theme_shadcn_styles_t) / sizeof(lv_style_t);
    for(size_t i = 0; i < count; i++) {
        lv_obj_remove_style(obj, &styles[i], LV_PART_ANY | LV_STATE_ANY);
    }
    return LV_OBJ_TREE_WALK_NEXT;
}

static void destroy_state(lv_theme_shadcn_state_t * st)
{
    unlink_state(st);
    lv_obj_tree_walk(NULL, detach_cb, st);
    lv_display_remove_event_cb_with_user_data(st->disp, display_event_cb, st);
    lv_theme_shadcn_styles_reset(st);
    lv_theme_delete(st->theme);
    lv_free(st);
}

static void display_event_cb(lv_event_t * e)
{
    lv_theme_shadcn_state_t * st = lv_event_get_user_data(e);
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_RESOLUTION_CHANGED) {
        rebuild(st);
    }
    else if(code == LV_EVENT_DELETE) {
        destroy_state(st);
    }
}

static void apply_to_empty_screen(lv_theme_shadcn_state_t * st)
{
    lv_obj_t * screen = lv_display_get_screen_active(st->disp);
    if(screen && lv_obj_get_child_count(screen) == 0) lv_theme_apply(screen);
}

lv_theme_t * lv_theme_shadcn_init(lv_display_t * disp, const lv_theme_shadcn_palette_t * palette,
                                  const lv_theme_shadcn_fonts_t * fonts, lv_theme_shadcn_flags_t flags)
{
    if(disp == NULL) disp = lv_display_get_default();
    if(disp == NULL || palette == NULL) return NULL;

    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_find(disp);
    if(st == NULL) {
        st = lv_malloc_zeroed(sizeof(*st));
        LV_ASSERT_MALLOC(st);
        if(st == NULL) return NULL;
        st->disp = disp;
        st->radius = LV_THEME_SHADCN_RADIUS_DEFAULT;
        st->theme = lv_theme_create();
        lv_theme_set_apply_cb(st->theme, lv_theme_shadcn_apply_cb);
        lv_theme_set_user_data(st->theme, st);
        st->previous_theme = lv_display_get_theme(disp);
        st->next = states;
        states = st;
        lv_display_add_event_cb(disp, display_event_cb, LV_EVENT_RESOLUTION_CHANGED, st);
        lv_display_add_event_cb(disp, display_event_cb, LV_EVENT_DELETE, st);
    }

    st->palette = *palette;
    st->flags = flags;
    resolve_fonts(st, fonts);
    lv_theme_shadcn_metrics_resolve(st);
    lv_theme_shadcn_styles_build(st);
    lv_display_set_theme(disp, st->theme);
    apply_to_empty_screen(st);
    lv_obj_report_style_change(NULL);
    return st->theme;
}

void lv_theme_shadcn_deinit(lv_display_t * disp)
{
    if(disp == NULL) disp = lv_display_get_default();
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_find(disp);
    if(st == NULL) return;
    if(lv_display_get_theme(disp) == st->theme) lv_display_set_theme(disp, st->previous_theme);
    destroy_state(st);
}

bool lv_theme_shadcn_is_active(lv_display_t * disp)
{
    if(disp == NULL) disp = lv_display_get_default();
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_find(disp);
    return st != NULL && lv_display_get_theme(disp) == st->theme;
}

void lv_theme_shadcn_set_palette(lv_display_t * disp, const lv_theme_shadcn_palette_t * palette)
{
    if(disp == NULL) disp = lv_display_get_default();
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_find(disp);
    if(st == NULL || palette == NULL) return;
    st->palette = *palette;
    rebuild(st);
}

const lv_theme_shadcn_palette_t * lv_theme_shadcn_get_palette(lv_display_t * disp)
{
    if(disp == NULL) disp = lv_display_get_default();
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_find(disp);
    return st ? &st->palette : NULL;
}

void lv_theme_shadcn_set_radius(lv_display_t * disp, lv_theme_shadcn_radius_t radius)
{
    if(disp == NULL) disp = lv_display_get_default();
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_find(disp);
    if(st == NULL || (int)radius < 0 || radius >= LV_THEME_SHADCN_RADIUS_COUNT) return;
    if(st->radius == radius) return;
    st->radius = radius;
    rebuild(st);
}

lv_theme_shadcn_radius_t lv_theme_shadcn_get_radius(lv_display_t * disp)
{
    if(disp == NULL) disp = lv_display_get_default();
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_find(disp);
    return st ? st->radius : LV_THEME_SHADCN_RADIUS_DEFAULT;
}

bool lv_theme_shadcn_take_style(lv_obj_t * obj, const lv_style_t * style, lv_style_selector_t selector)
{
    /* lv_obj_get_style_enabled logs a warning when the object does not have the style, and LVGL has no other public
     * test for it. lv_obj_replace_style stays silent and tells whether it replaced anything, so the style is swapped
     * for an empty placeholder, which is then removed. */
    lv_style_t placeholder;
    lv_style_init(&placeholder);
    if(!lv_obj_replace_style(obj, style, &placeholder, selector)) return false;
    lv_obj_remove_style(obj, &placeholder, selector);
    return true;
}

static void remove_styles(lv_obj_t * obj, lv_style_t * styles, size_t count)
{
    for(size_t i = 0; i < count; i++) lv_obj_remove_style(obj, &styles[i], LV_PART_MAIN | LV_STATE_ANY);
}

void lv_theme_shadcn_add_close_styles(lv_theme_shadcn_state_t * st, lv_obj_t * obj)
{
    lv_obj_add_style(obj, &S(st)->close_button, 0);
    lv_obj_add_style(obj, &S(st)->close_button_active, LV_STATE_HOVERED);
    lv_obj_add_style(obj, &S(st)->close_button_active, LV_STATE_FOCUSED);
    lv_obj_add_style(obj, &S(st)->close_button_active, LV_STATE_PRESSED);
}

/* The close styles set the normal font. The size styles set the small font, and the variant styles the medium font.
 * Styles that come later win, so the close styles must come after both. A header button gets them from the theme
 * (apply_overlays). When the application changes the size or the variant, this function takes them off and adds
 * them back on top. It adds them back only if the object had them, so an application that removed them does not
 * get them again. */
static void raise_close_styles(lv_theme_shadcn_state_t * st, lv_obj_t * obj)
{
#if LV_USE_MSGBOX
    if(!lv_obj_check_type(obj, &lv_msgbox_header_button_class)) return;
    if(!lv_theme_shadcn_take_style(obj, &S(st)->close_button, 0)) return;
    lv_theme_shadcn_take_style(obj, &S(st)->close_button_active, LV_STATE_HOVERED);
    lv_theme_shadcn_take_style(obj, &S(st)->close_button_active, LV_STATE_FOCUSED);
    lv_theme_shadcn_take_style(obj, &S(st)->close_button_active, LV_STATE_PRESSED);
    lv_theme_shadcn_add_close_styles(st, obj);
#else
    LV_UNUSED(st);
    LV_UNUSED(obj);
#endif
}

void lv_theme_shadcn_add_size(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_theme_shadcn_size_t size)
{
    if(size != LV_THEME_SHADCN_SIZE_DEFAULT) lv_obj_add_style(obj, &S(st)->size[size - 1], 0);
    int32_t extra = (st->metrics.touch_target - lv_theme_shadcn_size_height(st, size)) / 2;
    lv_obj_set_ext_click_area(obj, extra > 0 ? extra : 0);
}

void lv_theme_shadcn_set_size(lv_obj_t * obj, lv_theme_shadcn_size_t size)
{
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_from_obj(obj);
    if(st == NULL || (int)size < 0 || size >= LV_THEME_SHADCN_SIZE_COUNT) return;
    remove_styles(obj, S(st)->size, LV_THEME_SHADCN_SIZE_COUNT - 1);
    lv_theme_shadcn_add_size(st, obj, size);
    raise_close_styles(st, obj);
}

void lv_theme_shadcn_set_surface(lv_obj_t * obj, lv_theme_shadcn_surface_t surface)
{
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_from_obj(obj);
    if(st == NULL || (int)surface < 0 || surface > LV_THEME_SHADCN_SURFACE_TRANSPARENT) return;
    remove_styles(obj, S(st)->surface, LV_THEME_SHADCN_SURFACE_COUNT);
    /* `transparent` is added last, so it overrides the border, radius and padding of `container` and `card`
     * without removing them: an object that had them gets them back with any other surface, and one that never
     * had them does not gain them. Removing the theme's own `transparent` from tab and tile panels is harmless,
     * since their remaining styles never set what it clears. */
    lv_obj_remove_style(obj, &S(st)->transparent, LV_PART_MAIN | LV_STATE_ANY);
    if(surface == LV_THEME_SHADCN_SURFACE_TRANSPARENT) lv_obj_add_style(obj, &S(st)->transparent, 0);
    else lv_obj_add_style(obj, &S(st)->surface[surface], 0);
}

void lv_theme_shadcn_set_error(lv_obj_t * obj, bool error)
{
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_from_obj(obj);
    if(st == NULL) return;
#if LV_USE_LABEL
    if(lv_obj_check_type(obj, &lv_label_class)) {
        lv_obj_remove_style(obj, &S(st)->error_text, 0);
        if(error) lv_obj_add_style(obj, &S(st)->error_text, 0);
        return;
    }
#endif
    lv_obj_remove_style(obj, &S(st)->error, LV_PART_MAIN | LV_STATE_ANY);
    if(!error) return;
    lv_obj_add_style(obj, &S(st)->error, 0);
    lv_obj_add_style(obj, &S(st)->error, LV_STATE_FOCUSED);
    lv_obj_add_style(obj, &S(st)->error, LV_STATE_FOCUS_KEY);
    lv_obj_add_style(obj, &S(st)->error, LV_STATE_CHECKED);
}

void lv_theme_shadcn_set_text_role(lv_obj_t * obj, lv_theme_shadcn_text_t role)
{
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_from_obj(obj);
    if(st == NULL || (int)role < 0 || role >= LV_THEME_SHADCN_TEXT_COUNT) return;
    remove_styles(obj, S(st)->text, LV_THEME_SHADCN_TEXT_COUNT - 1);
    if(role != LV_THEME_SHADCN_TEXT_DEFAULT) lv_obj_add_style(obj, &S(st)->text[role - 1], 0);
}

void lv_theme_shadcn_set_variant(lv_obj_t * obj, lv_theme_shadcn_variant_t variant)
{
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_from_obj(obj);
    if(st == NULL || (int)variant < 0 || variant >= LV_THEME_SHADCN_VARIANT_COUNT) return;
    remove_styles(obj, S(st)->variant, LV_THEME_SHADCN_VARIANT_COUNT);
    remove_styles(obj, S(st)->variant_pressed, LV_THEME_SHADCN_VARIANT_COUNT);
    remove_styles(obj, S(st)->variant_hovered, LV_THEME_SHADCN_VARIANT_COUNT);
    /* Variants carry the medium font and sizes the small one, and nothing else they set overlaps: keep the size
     * above the variant, so a small button keeps its small font whatever order they were set in. The size is taken
     * off before the variant is added and put back on top after it. */
    lv_style_t * active_size = NULL;
    for(int i = 0; i < LV_THEME_SHADCN_SIZE_COUNT - 1; i++) {
        if(!lv_theme_shadcn_take_style(obj, &S(st)->size[i], 0)) continue;
        active_size = &S(st)->size[i];
        break;
    }
    lv_theme_shadcn_add_variant(st, obj, variant);
    if(active_size) lv_obj_add_style(obj, active_size, 0);
    raise_close_styles(st, obj);
}
