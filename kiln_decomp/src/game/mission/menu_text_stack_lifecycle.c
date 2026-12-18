/*
 * Menu text measurement helpers, option value steppers, and menu stack
 * lifecycle management (init, root/sibling/submenu open, update, render, count).
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/menu_text_stack_lifecycle.h"

static s32 MissionScript_CreateMenuInstance(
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
        (s32)(uintptr_t)prev_desc,
        player_addr,
        ctrl_ptr,
        user_data,
        (s32)(uintptr_t)menu_stack);
    CoreList_Get_0001(menu_stack, (s32)(uintptr_t)menu);
    return (s32)(uintptr_t)menu;
}

f32 MissionScript_Update_0017(void *text_raw, s32 scale_bits, s32 space_width_bits) {
    const u8 *cursor = text_raw;
    f32 total_width = 0.0f;

    if (cursor != NULL) {
        while (*cursor != 0U) {
            u8 current_char = *cursor;

            cursor++;
            if (current_char == '\n') {
                break;
            }
            total_width += MissionScript_Calc_0016(
                (s32)current_char,
                *cursor,
                scale_bits,
                space_width_bits);
        }
    }

    return total_width;
}

s32 MissionScript_Get_0018(void *text_raw) {
    const u8 *cursor = text_raw;
    s32 length = 0;

    if (cursor != NULL) {
        while (*cursor != 0U) {
            cursor++;
            length++;
        }
    }

    return length;
}

s32 MissionScript_Update_0019(s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this menu item callback receives (menu_item, prev_menu, menu_stack)
     * in ($a0, $a1, $a2) and forwards ($a2, $a1) to MissionScript_Update_0001; game_api.h
     * declares a 1-arg signature taking menu_stack_addr directly, so prev_menu is
     * recovered from the active list head when menu_stack is non-NULL.
     */
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    MissionMenuInstance *prev_menu = NULL;

    if (menu_stack != NULL) {
        prev_menu = (MissionMenuInstance *)(uintptr_t)menu_stack->list.head;
    }

    return (MissionScript_Update_0001(menu_stack, prev_menu) != 0) ? 1 : 0;
}

s32 MissionScript_Stub_0020(void) {
    return 0;
}

void *MissionScript_Get_0021(void *menu_raw) {
    const MissionMenuInstance *menu = menu_raw;

    return menu->desc_14->desc_ext_1c;
}

s32 MissionScript_Update_0022(
    void *menu_raw,
    s32 value,
    s32 step,
    s32 min_val,
    s32 max_val,
    s32 wrap) {
    MissionMenuInstance *menu = menu_raw;

    if (CoreCmd_Update_0056(menu->ctrl_20) != 0) {
        value -= step;
    }
    if ((CoreCmd_Update_0057(menu->ctrl_20) != 0) ||
        (CoreCmd_Update_0055(menu->ctrl_20) != 0)) {
        value += step;
    }

    if (value < min_val) {
        return (wrap != 0) ? max_val : min_val;
    }
    if (value > max_val) {
        return (wrap != 0) ? min_val : max_val;
    }

    return value;
}

s32 MissionScript_Update_0023(
    void *menu_raw,
    s32 value,
    s32 step,
    s32 min_val,
    s32 max_val,
    s32 wrap) {
    MissionMenuInstance *menu = menu_raw;

    if (CoreCmd_Update_0056(menu->ctrl_20) != 0) {
        value -= step;
        if (value < min_val) {
            value = (wrap != 0) ? max_val : min_val;
        }
    }
    if (CoreCmd_Update_0057(menu->ctrl_20) != 0) {
        value += step;
        if (value > max_val) {
            value = (wrap != 0) ? min_val : max_val;
        }
    }

    return value;
}

void MissionScript_Update_0024(void *menu_stack_raw) {
    MissionMenuStack *menu_stack = menu_stack_raw;

    menu_stack->history_top_98 = &menu_stack->history_entries[MISSION_MENU_HISTORY_DEPTH];
    ListHead_Init(&menu_stack->list, MISSION_MENU_NEXT_OFFSET, MISSION_MENU_PREV_OFFSET);
    menu_stack->stack_state_14 = 0;
}

s32 MissionScript_Update_0025(
    void *menu_stack_raw,
    void *menu_desc_raw,
    s32 player_addr,
    s32 ctrl_addr,
    s32 user_data) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuDesc *menu_desc = menu_desc_raw;
    MissionMenuController *ctrl = (MissionMenuController *)(uintptr_t)(u32)ctrl_addr;

    menu_stack->history_top_98 = &menu_stack->history_entries[MISSION_MENU_HISTORY_DEPTH];
    return MissionScript_CreateMenuInstance(
        menu_stack,
        menu_desc,
        NULL,
        player_addr,
        ctrl,
        user_data);
}

s32 MissionScript_Update_0026(
    void *menu_stack_raw,
    void *parent_menu_raw,
    void *menu_desc_raw) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuInstance *parent_menu = parent_menu_raw;
    MissionMenuDesc *menu_desc = menu_desc_raw;
    MissionMenuDesc *prev_desc = NULL;

    if (menu_stack->history_top_98 < &menu_stack->history_entries[MISSION_MENU_HISTORY_DEPTH]) {
        prev_desc = menu_stack->history_top_98->menu_desc;
    }

    return MissionScript_CreateMenuInstance(
        menu_stack,
        menu_desc,
        prev_desc,
        parent_menu->player_addr_1c,
        parent_menu->ctrl_20,
        parent_menu->user_data_24);
}

s32 MissionScript_Update_0027(
    void *menu_stack_raw,
    void *parent_menu_raw,
    void *menu_desc_raw,
    s32 user_data) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuInstance *parent_menu = parent_menu_raw;
    MissionMenuDesc *menu_desc = menu_desc_raw;
    MissionMenuDesc *prev_desc = NULL;

    if (menu_stack->history_top_98 < &menu_stack->history_entries[MISSION_MENU_HISTORY_DEPTH]) {
        prev_desc = menu_stack->history_top_98->menu_desc;
    }

    return MissionScript_CreateMenuInstance(
        menu_stack,
        menu_desc,
        prev_desc,
        parent_menu->player_addr_1c,
        parent_menu->ctrl_20,
        user_data);
}

s32 MissionScript_Update_0028(
    void *menu_stack_raw,
    void *parent_menu_raw,
    void *menu_desc_raw,
    s32 user_data) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuInstance *parent_menu = parent_menu_raw;
    MissionMenuDesc *menu_desc = menu_desc_raw;

    if (&menu_stack->history_entries[0] < menu_stack->history_top_98) {
        menu_stack->history_top_98--;
        menu_stack->history_top_98->menu_desc = parent_menu->desc_14;
        menu_stack->history_top_98->selected_index = parent_menu->selected_index_00;

        return MissionScript_CreateMenuInstance(
            menu_stack,
            menu_desc,
            parent_menu->desc_14,
            parent_menu->player_addr_1c,
            parent_menu->ctrl_20,
            user_data);
    }

    return 0;
}

void MissionScript_Update_0029(void *menu_stack_raw) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    void *ai_idle_raw = gAiState_0053;
    MissionWordSlot *ai_idle_flag = ai_idle_raw;
    void *world_active_raw = gWorldState_0098;
    const MissionWordSlot *world_menu_active = world_active_raw;
    void *world_trans_raw = gWorldState_0097;
    const MissionWorldTransitionState *world_transition = world_trans_raw;
    void *global_stack_raw = gActorState_0083;
    const MissionMenuStack *global_menu_stack = global_stack_raw;
    MissionMenuInstance *menu = (MissionMenuInstance *)(uintptr_t)menu_stack->list.head;

    if ((ai_idle_flag->value == 0) &&
        (world_menu_active->value == 0) &&
        (gAiState_0052 == world_transition->state_id_00) &&
        (world_transition->transition_state_09 != MISSION_WORLD_TRANSITION_PENDING) &&
        (menu == NULL)) {
        ai_idle_flag->value = 1;
    }

    while (menu != NULL) {
        MissionMenuInstance *prev_menu = menu->prev_1d4;

        if ((menu->state_28 != MISSION_MENU_STATE_ACTIVE) ||
            (menu_stack == global_menu_stack) ||
            (global_menu_stack->list.count == 0U)) {
            if (SwarmAi_Update_0119(menu, (s32)(uintptr_t)menu_stack) != 0) {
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
        }
        menu = prev_menu;
    }
}

void MissionScript_Get_0030(void *menu_stack_raw) {
    MissionMenuStack *menu_stack = menu_stack_raw;
    MissionMenuInstance *menu = (MissionMenuInstance *)(uintptr_t)menu_stack->list.tail;

    while (menu != NULL) {
        menu->desc_14->on_render_10(menu, menu_stack);
        menu = menu->next_1d0;
    }
}

s32 MissionScript_Get_0031(void *menu_stack_raw) {
    const MissionMenuStack *menu_stack = menu_stack_raw;
    const MissionMenuInstance *menu = (const MissionMenuInstance *)(uintptr_t)menu_stack->list.head;
    s32 active_count = 0;

    while (menu != NULL) {
        if (menu->state_28 != MISSION_MENU_STATE_4) {
            active_count++;
        }
        menu = menu->prev_1d4;
    }

    return active_count;
}

s32 MissionScript_Stub_0032(s32 menu_stack_addr) {
    return menu_stack_addr - MISSION_VIEWPORT_MENU_OFFSET;
}
