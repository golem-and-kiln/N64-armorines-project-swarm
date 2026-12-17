/*
 * Menu navigation history push/pop, 9-slice panel rendering and transition
 * interpolation, font glyph metrics/kerning, item text draws, and 3D preview setup.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/menu_history_nine_slice.h"

static MissionMenuInstance *MissionScript_CreateMenuInstance(
    MissionMenuStack *menu_stack,
    MissionMenuDesc *menu_desc,
    MissionMenuDesc *prev_desc,
    s32 player_addr,
    void *ctrl_ptr,
    s32 user_data) {
    s32 item_count = menu_desc->item_count_04;
    s32 alloc_bytes = (item_count * MISSION_MENU_ITEM_INST_SIZE) + MISSION_MENU_BASE_SIZE;
    s32 handle_addr;
    MissionMenuAllocHandle *alloc_handle;
    MissionMenuInstance *menu;

    if (item_count > 0) {
        const MissionMenuItemDef *item_defs = menu_desc->item_defs_00;
        s32 idx;

        for (idx = 0; idx < item_count; idx++) {
            if (item_defs[idx].item_type_00 == MISSION_MENU_ITEM_TYPE_EXTENDED) {
                alloc_bytes += MISSION_MENU_ITEM_EXT_BYTES;
            }
        }
    }

    /*
     * Note: in MIPS asm, Boot_Update_0012 receives (0, alloc_bytes, 0x3B, "menu");
     * rom_cache_pin_memmap.c prepends the leading 0 internally under the 3-arg
     * game_api.h signature.
     */
    handle_addr = Boot_Update_0012(
        alloc_bytes,
        MISSION_MENU_ALLOC_FLAGS,
        (s32)(uintptr_t)"menu");
    alloc_handle = (MissionMenuAllocHandle *)(uintptr_t)(u32)handle_addr;
    if (alloc_handle == NULL) {
        return NULL;
    }

    menu = alloc_handle->menu_00;
    if (menu == NULL) {
        return NULL;
    }

    SwarmAi_Update_0117(
        menu,
        alloc_handle,
        menu_desc,
        (s32)(uintptr_t)prev_desc,
        player_addr,
        ctrl_ptr,
        user_data,
        (s32)(uintptr_t)menu_stack);
    CoreList_Get_0001(menu_stack, (s32)(uintptr_t)menu);
    return menu;
}

static s32 MissionScript_GetFontGlyphSize(s32 font_type) {
    switch (font_type) {
        case MISSION_FONT_TYPE_LARGE:
            return MISSION_FONT_GLYPH_LARGE;
        case MISSION_FONT_TYPE_MEDIUM:
        case MISSION_FONT_TYPE_VALUE:
            return MISSION_FONT_GLYPH_MEDIUM;
        case MISSION_FONT_TYPE_SMALL:
        default:
            return MISSION_FONT_GLYPH_SMALL;
    }
}

static void MissionScript_DrawItemLabel(
    void *menu_item_raw,
    void *layout_raw,
    s32 menu_box_addr,
    void *menu_raw) {
    const MissionMenuItemInstance *menu_item = menu_item_raw;
    void *menu_box_ptr = (MissionByteSlot *)(uintptr_t)(u32)menu_box_addr;
    void *text_ptr = NULL;

    if (menu_item != NULL) {
        const MissionMenuItemLabelSlot *label_slot = menu_item->data_ptr_14;

        if (label_slot != NULL) {
            text_ptr = label_slot->text_ptr_00;
        }
    }

    SwarmAi_Update_0113(
        menu_item_raw,
        layout_raw,
        menu_box_ptr,
        menu_raw,
        (s32)(uintptr_t)text_ptr,
        0);
}

s32 MissionScript_Update_0001(void *menu_stack_raw, void *prev_menu_raw) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuInstance *prev_menu = prev_menu_raw;
    MissionMenuHistoryEntry *history_end = &menu_stack->history_entries[MISSION_MENU_HISTORY_DEPTH];
    MissionMenuHistoryEntry *history_top = menu_stack->history_top_98;
    MissionMenuHistoryEntry *next_top;
    MissionMenuDesc *menu_desc;
    MissionMenuDesc *parent_desc;
    MissionMenuInstance *restored_menu;
    s32 saved_selected_index;
    s32 player_addr = 0;
    void *ctrl_ptr = NULL;
    s32 user_data = 0;

    if (history_top >= history_end) {
        return 0;
    }

    menu_desc = history_top->menu_desc;
    saved_selected_index = history_top->selected_index;
    next_top = history_top + 1;
    menu_stack->history_top_98 = next_top;
    parent_desc = (next_top < history_end) ? next_top->menu_desc : NULL;

    if (prev_menu != NULL) {
        player_addr = prev_menu->player_addr_1c;
        ctrl_ptr = prev_menu->ctrl_20;
        user_data = prev_menu->user_data_24;
    }

    restored_menu = MissionScript_CreateMenuInstance(
        menu_stack,
        menu_desc,
        parent_desc,
        player_addr,
        ctrl_ptr,
        user_data);
    if (restored_menu != NULL) {
        restored_menu->selected_index_00 = (s16)saved_selected_index;
    }
    return (s32)(uintptr_t)restored_menu;
}

s32 MissionScript_Update_0002(void *menu_stack_raw, void *current_menu_raw, void *submenu_desc_raw) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuInstance *current_menu = current_menu_raw;
    MissionMenuDesc *submenu_desc = submenu_desc_raw;
    MissionMenuHistoryEntry *history_top = menu_stack->history_top_98;
    MissionMenuInstance *submenu;

    if (&menu_stack->history_entries[0] >= history_top) {
        return 0;
    }

    history_top -= 1;
    menu_stack->history_top_98 = history_top;
    history_top->menu_desc = current_menu->desc_14;
    history_top->selected_index = (s32)current_menu->selected_index_00;

    submenu = MissionScript_CreateMenuInstance(
        menu_stack,
        submenu_desc,
        current_menu->desc_14,
        current_menu->player_addr_1c,
        current_menu->ctrl_20,
        current_menu->user_data_24);
    return (s32)(uintptr_t)submenu;
}

void MissionScript_Update_0003(
    s16 pos_x,
    s16 pos_y,
    s32 width,
    s32 height,
    f32 scale_x,
    f32 scale_y) {
    const void *screen_w_raw = kAnimTable_0016;
    const MissionWordSlot *screen_width = screen_w_raw;
    const void *screen_h_raw = kAnimTable_0017;
    const MissionWordSlot *screen_height = screen_h_raw;
    f32 screen_scale_x = (f32)(screen_width->value / MISSION_SCREEN_BASE_WIDTH);
    f32 screen_scale_y = (f32)(screen_height->value / MISSION_SCREEN_BASE_HEIGHT);
    f32 base_scale_x = screen_scale_x * scale_x;
    f32 base_scale_y = screen_scale_y * scale_y;
    f32 pos_x_f = (f32)pos_x;
    f32 pos_y_f = (f32)pos_y;
    f32 inner_x_f = pos_x_f + MISSION_PANEL_CORNER_SIZE_F;
    f32 inner_y_f = pos_y_f + MISSION_PANEL_CORNER_SIZE_F;
    f32 inner_w_f = (f32)width - MISSION_PANEL_CORNER_SIZE_F;
    f32 inner_h_f = (f32)height - MISSION_PANEL_CORNER_SIZE_F;
    f32 horiz_scale_x = (base_scale_x * MISSION_PANEL_CORNER_INV_F) * inner_w_f;
    f32 vert_scale_y = (base_scale_y * MISSION_PANEL_CORNER_INV_F) * inner_h_f;
    s32 right_x = (s32)pos_x + width;
    s32 bottom_y = (s32)pos_y + height;
    s16 top_bottom_x = (s16)(s32)(screen_scale_x * inner_x_f);
    s16 left_right_y = (s16)(s32)(screen_scale_y * inner_y_f);

    /* Horizontal border edges (top and bottom). */
    Ai_Update_0034(
        MISSION_PANEL_SPRITE_TOP,
        0,
        top_bottom_x,
        (s16)(s32)(screen_scale_y * pos_y_f),
        horiz_scale_x,
        base_scale_y,
        1);
    Ai_Update_0034(
        MISSION_PANEL_SPRITE_BOTTOM,
        0,
        top_bottom_x,
        (s16)(s32)(screen_scale_y * (f32)bottom_y),
        horiz_scale_x,
        base_scale_y,
        1);

    /* Vertical border edges (left and right). */
    Ai_Update_0034(
        MISSION_PANEL_SPRITE_LEFT,
        0,
        (s16)(s32)(screen_scale_x * pos_x_f),
        left_right_y,
        base_scale_x,
        vert_scale_y,
        1);
    Ai_Update_0034(
        MISSION_PANEL_SPRITE_RIGHT,
        0,
        (s16)(s32)(screen_scale_x * (f32)right_x),
        left_right_y,
        base_scale_x,
        vert_scale_y,
        1);

    /* Four panel corners. */
    Ai_Update_0034(
        MISSION_PANEL_SPRITE_TOP_LEFT,
        0,
        pos_x,
        pos_y,
        base_scale_x,
        base_scale_y,
        1);
    Ai_Update_0034(
        MISSION_PANEL_SPRITE_TOP_RIGHT,
        0,
        (s16)right_x,
        pos_y,
        base_scale_x,
        base_scale_y,
        1);
    Ai_Update_0034(
        MISSION_PANEL_SPRITE_BOT_LEFT,
        0,
        pos_x,
        (s16)bottom_y,
        base_scale_x,
        base_scale_y,
        1);
    Ai_Update_0034(
        MISSION_PANEL_SPRITE_BOT_RIGHT,
        0,
        (s16)right_x,
        (s16)bottom_y,
        base_scale_x,
        base_scale_y,
        1);

    /* Scaled interior panel fill. */
    Ai_Update_0034(
        MISSION_PANEL_SPRITE_CENTER,
        0,
        (s16)(s32)inner_x_f,
        (s16)(s32)inner_y_f,
        horiz_scale_x,
        vert_scale_y,
        1);
}

void MissionScript_Update_0004(
    void *menu_item_raw,
    void *layout_raw,
    s32 menu_box_addr,
    void *menu_raw) {
    const MissionPanelLayout *layout = layout_raw;
    MissionMenuInstance *menu = menu_raw;
    MissionMenuViewport *viewport;
    MissionPanelRect draw_rect;
    void *render_cache_raw;
    MissionWordSlot *render_cache;
    f64 transition_time;
    f32 viewport_scale_x;
    f32 viewport_scale_y;

    (void)menu_item_raw;
    (void)menu_box_addr;

    if ((u32)((u32)menu->state_28 - MISSION_PANEL_STATE_CLOSING_MIN) < MISSION_PANEL_STATE_CLOSING_SPAN) {
        return;
    }

    render_cache_raw = kAiTable_0019;
    render_cache = render_cache_raw;
    render_cache->value = MISSION_PANEL_RENDER_MODE;
    Ai_Update_0006(MISSION_PANEL_FULL_ALPHA);

    viewport = menu->viewport_40;
    if ((viewport->panel_rect_370.width == 0) && (viewport->panel_rect_370.height == 0)) {
        viewport->panel_rect_370.x = menu->target_rect_1d8.x;
        viewport->panel_rect_370.y = menu->target_rect_1d8.y;
        viewport->panel_rect_370.width = menu->target_rect_1d8.width;
        /* Binary copies target_rect_1d8.x into panel_rect_370.height on initial seed. */
        viewport->panel_rect_370.height = menu->target_rect_1d8.x;
    }

    transition_time = (f64)menu->transition_timer_2c;
    if (transition_time < MISSION_PANEL_TRANSITION_DUR) {
        f64 phase = ((transition_time * MISSION_PANEL_TRANSITION_INV_DUR) * 2.0)
                    - MISSION_PANEL_TRANSITION_BIAS;
        f32 blend = (sinf((f32)phase) + MISSION_PANEL_BLEND_OFFSET_F) * MISSION_PANEL_BLEND_HALF_F;
        s32 start_x = viewport->panel_rect_370.x;
        s32 start_y = viewport->panel_rect_370.y;
        s32 start_w = viewport->panel_rect_370.width;
        s32 start_h = viewport->panel_rect_370.height;

        draw_rect.x = (s32)((f32)start_x + ((f32)(menu->target_rect_1d8.x - start_x) * blend));
        draw_rect.y = (s32)((f32)start_y + ((f32)(menu->target_rect_1d8.y - start_y) * blend));
        draw_rect.height = (s32)((f32)start_h + ((f32)(menu->target_rect_1d8.height - start_h) * blend));
        draw_rect.width = (s32)((f32)start_w + ((f32)(menu->target_rect_1d8.width - start_w) * blend));
    } else {
        draw_rect = menu->target_rect_1d8;
        viewport->panel_rect_370 = menu->target_rect_1d8;
    }

    viewport_scale_x = viewport->scale_x_74;
    viewport_scale_y = viewport->scale_y_78;
    MissionScript_Update_0003(
        (s16)(s32)((f32)draw_rect.x * viewport_scale_x),
        (s16)(s32)((f32)draw_rect.y * viewport_scale_y),
        draw_rect.width,
        draw_rect.height,
        layout->scale_x_0c * viewport_scale_x,
        layout->scale_y_10 * viewport_scale_y);
}

s32 MissionScript_Get_0005(s32 font_type) {
    return MissionScript_GetFontGlyphSize(font_type);
}

s32 MissionScript_Get_0006(s32 font_type) {
    return MissionScript_GetFontGlyphSize(font_type);
}

s32 MissionScript_Get_0007(void *font_desc_raw) {
    const MissionFontDesc *font_desc = font_desc_raw;

    return MissionScript_GetFontGlyphSize(font_desc->font_type_00);
}

s32 MissionScript_Get_0008(void *font_desc_raw) {
    const MissionFontDesc *font_desc = font_desc_raw;

    return MissionScript_GetFontGlyphSize(font_desc->font_type_00);
}

s32 MissionScript_Update_0009(void *menu_item_raw) {
    const MissionMenuItemInstance *menu_item = menu_item_raw;
    const u8 *cursor;
    s32 line_length = 0;

    if (menu_item->item_type_04 == MISSION_MENU_ITEM_TYPE_VALUE) {
        void *text_raw = SwarmAi_Step_0109(menu_item_raw);

        cursor = text_raw;
    } else {
        const MissionMenuItemLabelSlot *label_slot = menu_item->data_ptr_14;

        cursor = label_slot->text_ptr_00;
    }

    while ((cursor != NULL) && (*cursor != 0U)) {
        u8 ch = *cursor;

        cursor++;
        if (ch == '\n') {
            break;
        }
        line_length++;
    }

    return line_length;
}

void MissionScript_Update_0010(
    void *menu_item_raw,
    void *layout_raw,
    s32 menu_box_addr,
    void *menu_raw) {
    MissionScript_DrawItemLabel(menu_item_raw, layout_raw, menu_box_addr, menu_raw);
}

void MissionScript_Update_0011(
    void *menu_item_raw,
    void *layout_raw,
    s32 menu_box_addr,
    void *menu_raw) {
    MissionScript_DrawItemLabel(menu_item_raw, layout_raw, menu_box_addr, menu_raw);
}

void MissionScript_Update_0012(
    void *menu_item_raw,
    void *layout_raw,
    s32 menu_box_addr,
    void *menu_raw) {
    const MissionMenuCharItem *char_item = menu_item_raw;
    void *menu_box_ptr = (MissionByteSlot *)(uintptr_t)(u32)menu_box_addr;
    u8 glyph_text[2];

    glyph_text[0] = char_item->glyph_char_17;
    glyph_text[1] = 0U;
    SwarmAi_Update_0113(
        menu_item_raw,
        layout_raw,
        menu_box_ptr,
        menu_raw,
        (s32)(uintptr_t)glyph_text,
        0);
}

void MissionScript_Update_0013(
    void *menu_item_raw,
    s32 layout_addr,
    s32 menu_box_addr,
    s32 menu_addr) {
    void *text_raw = SwarmAi_Step_0109(menu_item_raw);
    void *layout_ptr = (MissionByteSlot *)(uintptr_t)(u32)layout_addr;
    void *menu_box_ptr = (MissionByteSlot *)(uintptr_t)(u32)menu_box_addr;
    void *menu_ptr = (MissionByteSlot *)(uintptr_t)(u32)menu_addr;

    SwarmAi_Update_0113(
        menu_item_raw,
        layout_ptr,
        menu_box_ptr,
        menu_ptr,
        (s32)(uintptr_t)text_raw,
        1);
}

s32 MissionScript_Update_0014(s32 menu_item_addr, s32 filter_id, s32 filter_type) {
    MissionMenuItemInstance *menu_item =
        (MissionMenuItemInstance *)(uintptr_t)(u32)menu_item_addr;
    MissionMenuPreviewData *preview = menu_item->ext_data_20;
    s32 desc_addr = RenderSet_Update_0061(gSceneRegistry, filter_id, filter_type);
    const MissionPreviewModelState *src_desc =
        (const MissionPreviewModelState *)(uintptr_t)(u32)desc_addr;

    if (src_desc == NULL) {
        preview->active_360 = 0;
        return 0;
    }

    preview->model_id_00 = filter_id;
    preview->active_360 = 1;
    preview->model_state_04 = *src_desc;

    preview->model_state_04.slot_00 = 0;
    preview->model_state_04.slot_04 = 0;
    preview->model_state_04.slot_14 = 0;
    preview->model_state_04.slot_1c = 0;
    preview->model_state_04.slot_24 = 0;
    preview->model_state_04.range_08 = MISSION_PREVIEW_DEFAULT_RANGE_F;
    preview->saved_scale_364 = preview->model_state_04.base_scale_30;

    return (s32)(uintptr_t)&preview->model_state_04;
}

s32 MissionScript_Get_0015(void *menu_item_raw) {
    MissionMenuItemInstance *menu_item = menu_item_raw;
    MissionMenuPreviewData *preview = menu_item->ext_data_20;

    if (preview == NULL) {
        return 0;
    }
    return (s32)(uintptr_t)&preview->render_actor_b0;
}

f32 MissionScript_Calc_0016(s32 current_char, u8 next_char, s32 scale_bits, s32 special_width_bits) {
    MissionFloatBits scale_conv;
    MissionFloatBits special_conv;
    f32 advance_scale = MISSION_GLYPH_ADVANCE_DEFAULT_F;
    u8 ch = (u8)current_char;

    scale_conv.int_bits = scale_bits;
    special_conv.int_bits = special_width_bits;

    switch (ch) {
        case '$':
        case '&':
        case '~':
            return special_conv.float_val;
        case 'I':
        case 'i':
            advance_scale = MISSION_GLYPH_ADVANCE_I_F;
            break;
        case 'L':
        case 'l':
            if ((next_char == 't') || (next_char == 'T')) {
                advance_scale = MISSION_GLYPH_ADVANCE_LT_F;
            }
            break;
        case 'A':
        case 'a':
            if ((next_char == 't') || (next_char == 'T')) {
                advance_scale = MISSION_GLYPH_ADVANCE_AT_F;
            }
            break;
        case 'M':
        case 'm':
            advance_scale = MISSION_GLYPH_ADVANCE_M_F;
            break;
        case '!':
        case '.':
            advance_scale = MISSION_GLYPH_ADVANCE_PUNCT_F;
            break;
        default:
            break;
    }

    return advance_scale * scale_conv.float_val;
}
