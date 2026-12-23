#include "../lv_theme_shadcn_private.h"

#if LV_USE_TEXTAREA || LV_USE_SPINBOX || LV_USE_DROPDOWN || LV_USE_ROLLER
static void add_input_frame(lv_theme_shadcn_state_t * st, lv_obj_t * obj)
{
    lv_obj_add_style(obj, &S(st)->input, 0);
    lv_obj_add_style(obj, &S(st)->focused_input, LV_STATE_FOCUSED);
    lv_obj_add_style(obj, &S(st)->focus_ring, LV_STATE_FOCUS_KEY);
    lv_obj_add_style(obj, &S(st)->disabled, LV_STATE_DISABLED);
}
#endif

#if LV_USE_TEXTAREA || LV_USE_SPINBOX || LV_USE_ROLLER
static void add_input(lv_theme_shadcn_state_t * st, lv_obj_t * obj)
{
    add_input_frame(st, obj);
    lv_obj_add_style(obj, &S(st)->scrollbar, LV_PART_SCROLLBAR);
    lv_obj_add_style(obj, &S(st)->scrollbar_scrolled, LV_PART_SCROLLBAR | LV_STATE_SCROLLED);
}
#endif

#if LV_USE_TEXTAREA || LV_USE_SPINBOX
static void add_text_input(lv_theme_shadcn_state_t * st, lv_obj_t * obj)
{
    add_input(st, obj);
    lv_theme_shadcn_set_touch_target(st, obj);
    lv_obj_add_style(obj, &S(st)->placeholder, LV_PART_TEXTAREA_PLACEHOLDER);
    lv_obj_add_style(obj, &S(st)->cursor, LV_PART_CURSOR | LV_STATE_FOCUSED);
    lv_obj_add_style(obj, &S(st)->accent, LV_PART_SELECTED);
}
#endif

#if LV_USE_DROPDOWN
static void dropdown_draw_cb(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_current_target_obj(e);
    lv_draw_label_dsc_t * label = lv_draw_task_get_label_dsc(lv_event_get_draw_task(e));
    if(!label) return;
    lv_theme_shadcn_state_t * st = lv_theme_shadcn_state_from_obj(obj);
    if(!st) return;
    if(label->base.part == LV_PART_INDICATOR) label->color = st->palette.muted_fg;
    if(label->base.part != LV_PART_MAIN) return;

    /* LVGL reserves the symbol width but sets EXPAND on the option. Fit whole characters in that
     * width and place any second line outside the trigger. Leave the option string intact. */
    label->flag = (label->flag & ~LV_TEXT_FLAG_EXPAND) | LV_TEXT_FLAG_BREAK_ALL;
    label->line_space = lv_obj_get_height(obj);
}
#endif

bool lv_theme_shadcn_apply_inputs(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_obj_t * parent)
{
    LV_UNUSED(st);
    LV_UNUSED(obj);
    LV_UNUSED(parent);
#if LV_USE_TEXTAREA
    if(lv_obj_check_type(obj, &lv_textarea_class)) {
        add_text_input(st, obj);
        return true;
    }
#endif
#if LV_USE_SPINBOX
    if(lv_obj_check_type(obj, &lv_spinbox_class)) {
        add_text_input(st, obj);
        return true;
    }
#endif
#if LV_USE_DROPDOWN
    if(lv_obj_check_type(obj, &lv_dropdown_class)) {
        lv_obj_add_style(obj, &S(st)->control, 0);
        /* A long option makes the trigger scrollable. Keep its scrollbar invisible. */
        lv_obj_remove_event_cb(obj, dropdown_draw_cb);
        lv_obj_add_event_cb(obj, dropdown_draw_cb, LV_EVENT_DRAW_TASK_ADDED, NULL);
        lv_obj_set_send_draw_task_events(obj, true);
        add_input_frame(st, obj);
        lv_obj_add_style(obj, &S(st)->focused_input, LV_STATE_CHECKED);
        lv_theme_shadcn_set_touch_target(st, obj);
        return true;
    }
    if(lv_obj_check_type(obj, &lv_dropdownlist_class)) {
        lv_obj_add_style(obj, &S(st)->popover_frame, 0);
        lv_obj_add_style(obj, &S(st)->option, LV_PART_SELECTED);
        lv_obj_add_style(obj, &S(st)->scrollbar, LV_PART_SCROLLBAR);
        lv_obj_add_style(obj, &S(st)->scrollbar_scrolled, LV_PART_SCROLLBAR | LV_STATE_SCROLLED);
        return true;
    }
#endif
#if LV_USE_ROLLER
    if(lv_obj_check_type(obj, &lv_roller_class)) {
        add_input(st, obj);
        lv_obj_add_style(obj, &S(st)->roller, 0);
        lv_obj_add_style(obj, &S(st)->roller_option, LV_PART_SELECTED);
        return true;
    }
#endif
#if LV_USE_KEYBOARD
    if(lv_obj_check_type(obj, &lv_keyboard_class)) {
        lv_obj_add_style(obj, &S(st)->surface[LV_THEME_SHADCN_SURFACE_POPOVER], 0);
        lv_obj_add_style(obj, &S(st)->pad_xs, 0);
        lv_obj_add_style(obj, &S(st)->key, LV_PART_ITEMS);
        lv_obj_add_style(obj, &S(st)->key_pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_add_style(obj, &S(st)->key_control, LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_add_style(obj, &S(st)->focus_ring, LV_PART_ITEMS | LV_STATE_FOCUS_KEY);
        lv_obj_add_style(obj, &S(st)->disabled, LV_PART_ITEMS | LV_STATE_DISABLED);
        return true;
    }
#endif
    return false;
}
