#include "../lv_theme_shadcn_private.h"

bool lv_theme_shadcn_apply_overlays(lv_theme_shadcn_state_t * st, lv_obj_t * obj, lv_obj_t * parent)
{
    LV_UNUSED(st);
    LV_UNUSED(obj);
    LV_UNUSED(parent);
#if LV_USE_MSGBOX
    if(lv_obj_check_type(obj, &lv_msgbox_backdrop_class)) {
        lv_obj_add_style(obj, &S(st)->backdrop, 0);
        return true;
    }
    if(lv_obj_check_type(obj, &lv_msgbox_class)) {
        lv_obj_add_style(obj, &S(st)->surface[LV_THEME_SHADCN_SURFACE_POPOVER], 0);
        lv_obj_add_style(obj, &S(st)->msgbox, 0);
        return true;
    }
    if(lv_obj_check_type(obj, &lv_msgbox_header_class)) {
        lv_obj_add_style(obj, &S(st)->transparent, 0);
        lv_obj_add_style(obj, &S(st)->font_large, 0);
        return true;
    }
    if(lv_obj_check_type(obj, &lv_msgbox_content_class)) {
        lv_obj_add_style(obj, &S(st)->transparent, 0);
        lv_obj_add_style(obj, &S(st)->text_muted, 0);
        lv_obj_add_style(obj, &S(st)->msgbox_content, 0);
        lv_obj_add_style(obj, &S(st)->scrollbar, LV_PART_SCROLLBAR);
        return true;
    }
    if(lv_obj_check_type(obj, &lv_msgbox_footer_class)) {
        lv_obj_add_style(obj, &S(st)->msgbox_footer, 0);
        return true;
    }
    if(lv_obj_check_type(obj, &lv_msgbox_footer_button_class)) {
        lv_theme_shadcn_add_button(st, obj, LV_THEME_SHADCN_VARIANT_DEFAULT);
        return true;
    }
    if(lv_obj_check_type(obj, &lv_msgbox_header_button_class)) {
        /* shadcn's dialog close control is a small icon button. The smallest icon size keeps it square, and
         * add_size gives it the extended click area that brings the touch target back to the normal size. The
         * opacity styles come after the variant, and the disabled style (50 %) is more specific than the 70 %. */
        lv_theme_shadcn_add_button(st, obj, LV_THEME_SHADCN_VARIANT_GHOST);
        lv_theme_shadcn_add_size(st, obj, LV_THEME_SHADCN_SIZE_ICON_SM);
        lv_obj_add_style(obj, &S(st)->close_button, 0);
        lv_obj_add_style(obj, &S(st)->close_button_active, LV_STATE_HOVERED);
        lv_obj_add_style(obj, &S(st)->close_button_active, LV_STATE_FOCUSED);
        lv_obj_add_style(obj, &S(st)->close_button_active, LV_STATE_PRESSED);
        return true;
    }
#endif
    return false;
}
