/*
 * Menu stack teardown/creation, item initialization and typed scalar value
 * accessors, font lookup, 3D menu preview lighting, and character steppers.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/menu_item_setup_preview.h"

/* Default N64 Lights1 data copied onto menu preview actors in Update_0041 and Update_0042. */
static const MissionLightSlot kMenuPreviewDefaultLight = {
    {
        0x38383800U,
        0x38383800U,
        0xFFFFFF00U,
        0xFFFFFF00U,
        0x00007F00U,
        0x00000000U
    }
};

static s32 MissionScript_IsCharacterSelectable(s32 character_id) {
    s32 unlock_flags = gMissionState_0695;

    if ((u32)character_id >= MISSION_CHARACTER_COUNT) {
        return 0;
    }
    if (((unlock_flags & MISSION_UNLOCK_FLAG_SLOT_3) == 0) &&
        (character_id == MISSION_CHAR_SLOT_3)) {
        return 0;
    }
    if (((unlock_flags & MISSION_UNLOCK_FLAG_SLOT_6) == 0) &&
        (character_id == MISSION_CHAR_SLOT_6)) {
        return 0;
    }
    if (((unlock_flags & MISSION_UNLOCK_FLAG_SLOT_7) == 0) &&
        (character_id == MISSION_CHAR_SLOT_7)) {
        return 0;
    }
    if (((unlock_flags & MISSION_UNLOCK_FLAG_SLOT_8) == 0) &&
        (character_id == MISSION_CHAR_SLOT_8)) {
        return 0;
    }
    if (((unlock_flags & MISSION_UNLOCK_FLAG_SLOT_9) == 0) &&
        (character_id == MISSION_CHAR_SLOT_9)) {
        return 0;
    }
    if (gWorldState_0096 == MISSION_WORLD_MODE_UNLOCKED) {
        return 1;
    }
    return character_id < MISSION_CHARACTER_BASE_LIMIT;
}

void MissionScript_Update_0033(void *menu_stack_raw) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuInstance *menu = (MissionMenuInstance *)(uintptr_t)menu_stack->list.head;

    while (menu != NULL) {
        MissionMenuCallbackFn on_close = menu->desc_14->on_close_0c;
        MissionMenuController *ctrl;

        if (on_close != NULL) {
            on_close(menu, menu_stack);
        }

        ctrl = menu->ctrl_20;
        ctrl->latched_buttons_held = 0U;
        ctrl->latched_buttons_pressed = 0U;
        ctrl->latched_buttons_double_tap = 0U;

        ListHead_Remove(&menu_stack->list, menu);
        Boot_Update_0016(0, menu->alloc_handle_08);

        menu = (MissionMenuInstance *)(uintptr_t)menu_stack->list.head;
    }
}

f32 MissionScript_Update_0034(void *menu_item_raw, s32 scale_bits) {
    const MissionMenuItemInstance *menu_item = menu_item_raw;
    void *text_ptr;

    if (menu_item->item_type_04 == MISSION_MENU_ITEM_TYPE_VALUE) {
        text_ptr = SwarmAi_Step_0109(menu_item_raw);
    } else {
        const MissionMenuItemLabelSlot *label_slot = menu_item->data_ptr_14;

        text_ptr = label_slot->text_ptr_00;
    }

    return MissionScript_Update_0017(text_ptr, scale_bits, scale_bits);
}

s32 MissionScript_Get_0035(void *item_def_raw) {
    const MissionMenuItemDef *item_def = item_def_raw;

    if (item_def->item_type_00 == MISSION_MENU_ITEM_TYPE_EXTENDED) {
        return MISSION_MENU_ITEM_EXT_BYTES;
    }
    return 0;
}

void MissionScript_Get_0036(void *item_def_raw, void *ext_data_raw) {
    const MissionMenuItemDef *item_def = item_def_raw;
    MissionMenuItemExtData *ext_data = ext_data_raw;

    if (item_def->item_type_00 == MISSION_MENU_ITEM_TYPE_EXTENDED) {
        ext_data->initialized_360 = 1;
    }
}

void *MissionScript_Get_0037(
    void *item_raw,
    void *item_def_raw,
    void *ext_cursor_raw,
    s32 item_index,
    s32 user_data) {
    MissionMenuItemInstance *item = item_raw;
    const MissionMenuItemDef *item_def = item_def_raw;
    MissionMenuItemExtData **ext_cursor = ext_cursor_raw;
    s32 ext_bytes;

    item->index_00 = item_index;
    item->item_type_04 = item_def->item_type_00;
    item->flags_08 = item_def->flags_04 | MISSION_MENU_ITEM_INIT_FLAGS;
    item->pos_x_0c = item_def->pos_x_08;
    item->pos_y_0e = item_def->pos_y_0a;
    item->color_r_10 = item_def->color_r_0c;
    item->color_g_11 = item_def->color_g_0d;
    item->color_b_12 = item_def->color_b_0e;
    item->color_a_13 = item_def->color_a_0f;
    item->def_18 = item_def;
    item->opacity_1c = MISSION_MENU_ITEM_OPACITY_INIT;
    item->user_data_24 = user_data;
    item->data_ptr_14 = item_def->data_ptr_10;

    ext_bytes = MissionScript_Get_0035(item_def_raw);
    if (ext_bytes != 0) {
        MissionMenuItemExtData *ext_data = *ext_cursor;

        item->ext_data_20 = ext_data;
        MissionScript_Get_0036(item_def_raw, ext_data);
        *ext_cursor = ext_data + 1;
        return *ext_cursor;
    }

    return NULL;
}

s32 MissionScript_Get_0038(s32 menu_item_addr) {
    const MissionMenuItemInstance *menu_item =
        (const MissionMenuItemInstance *)(uintptr_t)(u32)menu_item_addr;
    const void *font_table_raw = kAiTable_0021;
    const MissionFontDesc *font_table = font_table_raw;
    u32 font_index = menu_item->flags_08 & MISSION_FONT_INDEX_MASK;

    return (s32)(uintptr_t)&font_table[font_index];
}

f32 MissionScript_Calc_0039(void *menu_item_raw) {
    MissionMenuItemInstance *menu_item = menu_item_raw;
    MissionMenuItemValueDesc *value_desc = menu_item->data_ptr_14;
    const MissionTypedValue *source = value_desc->get_value_ptr_18(menu_item);

    switch (value_desc->value_type_04) {
        case MISSION_VALUE_TYPE_F32:
            return source->f32_val;
        case MISSION_VALUE_TYPE_S32_1:
        case MISSION_VALUE_TYPE_S32_2:
        case MISSION_VALUE_TYPE_S32_5:
            return (f32)source->s32_val;
        case MISSION_VALUE_TYPE_S8:
            return (f32)source->s8_val;
        case MISSION_VALUE_TYPE_S16:
            return (f32)source->s16_val;
        case MISSION_VALUE_TYPE_U8:
            return (f32)source->u8_val;
        case MISSION_VALUE_TYPE_U16:
            return (f32)source->u16_val;
        case MISSION_VALUE_TYPE_U32:
            return (f32)source->u32_val;
        default:
            return 0.0f;
    }
}

void MissionScript_Calc_0040(void *menu_item_raw, f32 new_value) {
    MissionMenuItemInstance *menu_item = menu_item_raw;
    MissionMenuItemValueDesc *value_desc = menu_item->data_ptr_14;
    MissionTypedValue *target = value_desc->get_value_ptr_18(menu_item);

    switch (value_desc->value_type_04) {
        case MISSION_VALUE_TYPE_F32:
            target->f32_val = new_value;
            break;
        case MISSION_VALUE_TYPE_S32_1:
        case MISSION_VALUE_TYPE_S32_2:
        case MISSION_VALUE_TYPE_S32_5:
            target->s32_val = (s32)new_value;
            break;
        case MISSION_VALUE_TYPE_S8:
            target->s8_val = (s8)(s32)new_value;
            break;
        case MISSION_VALUE_TYPE_S16:
            target->s16_val = (s16)(s32)new_value;
            break;
        case MISSION_VALUE_TYPE_U8:
            target->u8_val = (u8)(u32)new_value;
            break;
        case MISSION_VALUE_TYPE_U16:
            target->u16_val = (u16)(u32)new_value;
            break;
        case MISSION_VALUE_TYPE_U32:
            target->u32_val = (u32)new_value;
            break;
        default:
            break;
    }
}

void MissionScript_Update_0041(
    void *actor_raw,
    void *pose_raw,
    void *event_desc_raw) {
    MissionLightSlot default_light = kMenuPreviewDefaultLight;

    RenderMesh_Update_0053(actor_raw, pose_raw, event_desc_raw, &default_light);
}

void MissionScript_Update_0042(
    void *actor_raw,
    void *pose_raw,
    void *event_desc_raw) {
    MissionRenderActor *actor = actor_raw;
    void *tint_raw = kBootTable_0018;
    MissionTintConfig *tint_cfg = tint_raw;
    const void *frame_idx_raw = kBootTable_0027;
    const MissionWordSlot *frame_idx = frame_idx_raw;

    tint_cfg->mode_00 = MISSION_TINT_MODE_HIGHLIGHT;
    actor->frame_lights[frame_idx->value] = kMenuPreviewDefaultLight;
    tint_cfg->color_r_04 = MISSION_PREVIEW_TINT_CHANNEL_F;
    tint_cfg->color_g_08 = MISSION_PREVIEW_TINT_CHANNEL_F;
    tint_cfg->color_b_0c = 0.0f;
    tint_cfg->scale_14 = 0.0f;
    tint_cfg->alpha_10 = (f32)(gAiState_0065 / 2);

    RenderMesh_Update_0052(actor_raw, pose_raw, event_desc_raw);
    tint_cfg->mode_00 = MISSION_TINT_MODE_OFF;
}

void MissionScript_Get_0043(void *menu_raw, void *menu_stack_raw) {
    MissionMenuInstance *menu = menu_raw;
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuCallbackFn on_close = menu->desc_14->on_close_0c;
    MissionMenuController *ctrl;

    if (on_close != NULL) {
        on_close(menu, menu_stack);
    }

    ctrl = menu->ctrl_20;
    ctrl->latched_buttons_held = 0U;
    ctrl->latched_buttons_pressed = 0U;
    ctrl->latched_buttons_double_tap = 0U;
}

void MissionScript_Get_0044(void *menu_raw, s32 menu_stack_addr) {
    MissionMenuInstance *menu = menu_raw;
    MissionMenuItemInstance *items = menu->items_0c;
    s32 item_count = menu->item_count_10;
    s32 idx;

    for (idx = 0; idx < item_count; idx++) {
        const MissionMenuItemDef *item_def = items[idx].def_18;

        if (((item_def->flags_04 & MISSION_MENU_ITEM_FLAG_1000) != 0U) &&
            (item_def->on_action_1c != NULL)) {
            if (item_def->on_action_1c(&items[idx], menu, menu_stack_addr, -1) != 0) {
                menu->state_28 = MISSION_MENU_STATE_CLOSING;
            }
            return;
        }
    }
}

s32 MissionScript_Update_0045(
    s32 menu_stack_addr,
    void *menu_desc_raw,
    s32 prev_desc_addr,
    s32 player_addr,
    s32 ctrl_addr,
    s32 user_data) {
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    MissionMenuDesc *menu_desc = menu_desc_raw;
    MissionMenuController *ctrl = (MissionMenuController *)(uintptr_t)(u32)ctrl_addr;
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
        return 0;
    }

    menu = alloc_handle->menu_00;
    if (menu == NULL) {
        return 0;
    }

    SwarmAi_Update_0117(
        menu,
        alloc_handle,
        menu_desc,
        prev_desc_addr,
        player_addr,
        ctrl,
        user_data,
        menu_stack_addr);
    CoreList_Get_0001(menu_stack, (s32)(uintptr_t)menu);
    return (s32)(uintptr_t)menu;
}

void MissionScript_Update_0046(void *menu_stack_raw, void *menu_raw) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuInstance *menu = menu_raw;
    MissionMenuCallbackFn on_close = menu->desc_14->on_close_0c;
    MissionMenuController *ctrl;

    if (on_close != NULL) {
        on_close(menu, menu_stack);
    }

    ctrl = menu->ctrl_20;
    ctrl->latched_buttons_held = 0U;
    ctrl->latched_buttons_pressed = 0U;
    ctrl->latched_buttons_double_tap = 0U;

    ListHead_Remove(&menu_stack->list, menu);
    Boot_Update_0016(0, menu->alloc_handle_08);
}

void MissionScript_Update_0047(void *character_id_raw) {
    s32 *character_id = character_id_raw;

    *character_id += 1;
    while (MissionScript_IsCharacterSelectable(*character_id) == 0) {
        if (*character_id >= MISSION_CHARACTER_MAX_INDEX) {
            break;
        }
        *character_id += 1;
    }

    if (MissionScript_IsCharacterSelectable(*character_id) == 0) {
        MissionScript_Update_0048(character_id);
    }
}

void MissionScript_Update_0048(void *character_id_raw) {
    s32 *character_id = character_id_raw;

    *character_id -= 1;
    while (MissionScript_IsCharacterSelectable(*character_id) == 0) {
        if (*character_id <= 0) {
            break;
        }
        *character_id -= 1;
    }

    if (MissionScript_IsCharacterSelectable(*character_id) == 0) {
        MissionScript_Update_0047(character_id);
    }
}
