/*
 * Controller Pak menu initialization, action dispatch, corrupt-pak repair
 * polling/confirmation, and localized status-message label population.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mempak_menu_repair.h"

s32 MissionText_Update_0001(void) {
    MissionText_Update_0120();
    return 0;
}

s32 MissionText_Get_0002(void *menu_item_raw, void *menu_ctx_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const MissionMenuContext *menu_ctx = menu_ctx_raw;
    const void *status_raw = gMissionState_0769;
    const MissionPakStatusTable *status_table = status_raw;
    s32 has_usable_pak = 0;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < (s32)MISSION_PAK_SLOT_COUNT; slot_idx++) {
        if (status_table->status[slot_idx] == MISSION_PAK_STATUS_USABLE) {
            has_usable_pak = 1;
            break;
        }
    }

    if ((has_usable_pak != 0) || (menu_ctx->menu_desc_14 == &gMissionState_0604)) {
        menu_item->label_ptr_14 = kMissionTable_0036;
    } else {
        menu_item->label_ptr_14 = kMissionTable_0120;
    }
    return 0;
}

s32 MissionText_Get_0003(void) {
    MissionPakActionFn action_fn = (MissionPakActionFn)(uintptr_t)gMissionState_0776;

    /*
     * Note: in MIPS asm, incoming ($a0, $a1, $a2) pass through to the handler
     * stored in gMissionState_0776 (MissionText_Update_0012,
     * MissionText_Update_0017, or MissionScript_Update_0019).
     */
    return action_fn();
}

void MissionText_Update_0004(void *cursor_slot_raw) {
    MissionMenuCursorSlot *cursor_slot = cursor_slot_raw;
    void *status_raw = gMissionState_0769;
    MissionPakStatusTable *status_table = status_raw;
    s32 has_usable_pak = 0;
    s32 slot_idx;

    MissionText_Update_0120();
    for (slot_idx = 0; slot_idx < (s32)MISSION_PAK_SLOT_COUNT; slot_idx++) {
        status_table->status[slot_idx] = (u32)MissionScript_Update_0247(slot_idx);
    }

    gMissionState_0775 = (u32)(uintptr_t)&gMissionState_0600;
    gMissionState_0774 = (u32)(uintptr_t)MissionText_Get_0014;
    gMissionState_0777 = 0;
    gMissionState_0776 = (u32)(uintptr_t)MissionText_Update_0012;

    for (slot_idx = 0; slot_idx < (s32)MISSION_PAK_SLOT_COUNT; slot_idx++) {
        if (status_table->status[slot_idx] == MISSION_PAK_STATUS_USABLE) {
            has_usable_pak = 1;
            break;
        }
    }

    if (has_usable_pak == 0) {
        cursor_slot->item_id_00 = MISSION_PAK_FALLBACK_ITEM_ID;
    }
}

s32 MissionText_Update_0005(void) {
    void *status_raw = gMissionState_0769;
    MissionPakStatusTable *status_table = status_raw;
    s32 slot_idx;

    MissionText_Update_0120();
    for (slot_idx = 0; slot_idx < (s32)MISSION_PAK_SLOT_COUNT; slot_idx++) {
        status_table->status[slot_idx] = (u32)MissionScript_Update_0247(slot_idx);
    }

    gMissionState_0775 = (u32)(uintptr_t)&gMissionState_0602;
    gMissionState_0774 = (u32)(uintptr_t)MissionText_Get_0015;
    gMissionState_0777 = 0;
    gMissionState_0776 = (u32)(uintptr_t)MissionText_Update_0017;

    /* Note: in MIPS asm this setup routine has no meaningful return value. */
    return 0;
}

s32 MissionText_Update_0006(void) {
    void *status_raw = gMissionState_0769;
    MissionPakStatusTable *status_table = status_raw;
    s32 slot_idx;

    MissionText_Update_0120();
    for (slot_idx = 0; slot_idx < (s32)MISSION_PAK_SLOT_COUNT; slot_idx++) {
        status_table->status[slot_idx] = (u32)MissionScript_Update_0247(slot_idx);
    }

    gMissionState_0775 = (u32)(uintptr_t)&gMissionState_0601;
    gMissionState_0774 = (u32)(uintptr_t)MissionText_Get_0016;
    gMissionState_0777 = 0;
    gMissionState_0776 = (u32)(uintptr_t)MissionScript_Update_0019;

    /* Note: in MIPS asm this setup routine has no meaningful return value. */
    return 0;
}

s32 MissionText_Update_0007(s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2), ignores $a0, and forwards (menu_stack,
     * menu_ctx, &gMissionState_0604) to MissionScript_Update_0026; game_api.h
     * declares a 1-arg signature carrying menu_stack_addr.
     */
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;

    return MissionScript_Update_0026(menu_stack, NULL, &gMissionState_0604) != 0;
}

s32 MissionText_Update_0008(s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2), ignores $a0, and forwards (menu_stack,
     * menu_ctx, &gMissionState_0603) to MissionScript_Update_0026; game_api.h
     * declares a 1-arg signature carrying menu_stack_addr.
     */
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;

    return MissionScript_Update_0026(menu_stack, NULL, &gMissionState_0603) != 0;
}

void MissionText_Get_0009(void *items_raw) {
    MissionMenuItem *items = items_raw;

    items[2].label_ptr_14 = kMissionTable_0041;
    items[3].label_ptr_14 = kMissionTable_0099;
    items[4].label_ptr_14 = kMissionTable_0100;
    items[5].label_ptr_14 = kMissionTable_0101;
    items[6].label_ptr_14 = kMissionTable_0102;
    items[7].label_ptr_14 = kMissionTable_0103;
    items[8].label_ptr_14 = kMissionTable_0043;
}

void MissionText_Get_0010(void *items_raw) {
    MissionMenuItem *items = items_raw;

    items[2].label_ptr_14 = kMissionTable_0042;
    items[3].label_ptr_14 = kMissionTable_0089;
    items[4].label_ptr_14 = kMissionTable_0090;
    items[5].label_ptr_14 = kMissionTable_0091;
    items[6].label_ptr_14 = kMissionTable_0092;
    items[7].label_ptr_14 = kMissionTable_0093;
    items[8].label_ptr_14 = kMissionTable_0043;
}

s32 MissionText_Update_0011(void *submenu_raw, s32 menu_stack_addr) {
    MissionSubmenu *submenu = submenu_raw;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot = slot_raw;
    MissionSubmenuCallbacks *callbacks;
    u32 pak_status;

    pak_status = (u32)MissionScript_Update_0247(pak_slot->value);
    callbacks = *submenu->callbacks_24;
    if ((callbacks->active_flag_0c != 0) && (pak_status != MISSION_PAK_STATUS_CORRUPT)) {
        /*
         * Note: in MIPS asm, MissionScript_Update_0019 receives
         * (submenu->items_0c, submenu, menu_stack_addr) in ($a0, $a1, $a2) and
         * consumes menu_stack_addr; game_api.h declares a 1-arg signature.
         */
        (void)submenu->items_0c;
        callbacks->active_flag_0c = 0;
        return MissionScript_Update_0019(menu_stack_addr);
    }
    return 0;
}

s32 MissionText_Update_0012(void) {
    Menu_Get_0005(gWorldState_0081, 1);
    return 1;
}

s32 MissionText_Update_0013(s32 menu_item_addr, void *submenu_raw, s32 menu_stack_addr) {
    MissionSubmenu *submenu = submenu_raw;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot = slot_raw;
    void *active_raw = kMissionTable_0660;
    MissionPakWordSlot *pak_active = active_raw;
    void *dismissed_raw = kMissionTable_0656;
    MissionPakFlagTable *dismissed_table = dismissed_raw;
    MissionMenuStack *menu_stack;
    MissionSubmenuCallbacks *callbacks;
    MissionPakDialogSetupFn result_setup_fn;
    s32 repair_result;
    s32 dialog_handle;

    if ((u32)MissionScript_Update_0247(pak_slot->value) != MISSION_PAK_STATUS_CORRUPT) {
        /*
         * Note: in MIPS asm, MissionScript_Update_0019 receives
         * (menu_item_addr, submenu_raw, menu_stack_addr) in ($a0, $a1, $a2)
         * and consumes menu_stack_addr; game_api.h declares a 1-arg signature.
         */
        (void)menu_item_addr;
        pak_active->value = 0;
        return MissionScript_Update_0019(menu_stack_addr);
    }

    MissionText_Update_0127(pak_slot->value);
    repair_result = MissionText_Update_0133(pak_slot->value);
    menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    dialog_handle = MissionScript_Update_0026(menu_stack, submenu_raw, &gActorState_0004);
    callbacks = *submenu->callbacks_24;
    callbacks->active_flag_0c = 0;

    if (repair_result == 0) {
        result_setup_fn = MissionText_Get_0018;
    } else {
        result_setup_fn = MissionText_Get_0019;
        dismissed_table->flags[pak_slot->value] = 1;
    }

    MissionScript_Get_0057(dialog_handle, result_setup_fn, MissionScript_Update_0019);
    return 1;
}

void MissionText_Get_0014(u32 pak_status, void *items_raw) {
    MissionMenuItem *items = items_raw;

    switch (pak_status) {
        case MISSION_PAK_STATUS_NO_PAK:
        case MISSION_PAK_STATUS_OTHER_DEV:
            items[0].label_ptr_14 = kMissionTable_0049;
            items[1].label_ptr_14 = kMissionTable_0050;
            items[2].label_ptr_14 = kMissionTable_0051;
            items[3].label_ptr_14 = kMissionTable_0052;
            items[4].label_ptr_14 = kMissionTable_0053;
            break;
        case MISSION_PAK_STATUS_FULL:
            items[0].label_ptr_14 = kMissionTable_0126;
            items[1].label_ptr_14 = kMissionTable_0127;
            items[2].label_ptr_14 = kMissionTable_0128;
            items[3].label_ptr_14 = kMissionTable_0129;
            break;
        case MISSION_PAK_STATUS_USABLE:
            items[0].label_ptr_14 = kMissionTable_0129;
            break;
        default:
            break;
    }
}

void MissionText_Get_0015(u32 pak_status, void *items_raw) {
    MissionMenuItem *items = items_raw;

    switch (pak_status) {
        case MISSION_PAK_STATUS_NO_PAK:
        case MISSION_PAK_STATUS_OTHER_DEV:
            items[0].label_ptr_14 = kMissionTable_0059;
            items[1].label_ptr_14 = kMissionTable_0060;
            items[2].label_ptr_14 = kMissionTable_0061;
            items[3].label_ptr_14 = kMissionTable_0062;
            items[4].label_ptr_14 = kMissionTable_0063;
            break;
        case MISSION_PAK_STATUS_FULL:
            items[0].label_ptr_14 = kMissionTable_0126;
            items[1].label_ptr_14 = kMissionTable_0127;
            items[2].label_ptr_14 = kMissionTable_0128;
            items[3].label_ptr_14 = kMissionTable_0129;
            break;
        case MISSION_PAK_STATUS_USABLE:
            items[0].label_ptr_14 = kMissionTable_0136;
            break;
        default:
            break;
    }
}

void *MissionText_Get_0016(u32 pak_status, void *items_raw) {
    MissionMenuItem *items = items_raw;

    switch (pak_status) {
        case MISSION_PAK_STATUS_NO_PAK:
        case MISSION_PAK_STATUS_OTHER_DEV:
            items[0].label_ptr_14 = kMissionTable_0054;
            items[1].label_ptr_14 = kMissionTable_0055;
            items[2].label_ptr_14 = kMissionTable_0056;
            items[3].label_ptr_14 = kMissionTable_0057;
            items[4].label_ptr_14 = kMissionTable_0058;
            break;
        case MISSION_PAK_STATUS_FULL:
        case MISSION_PAK_STATUS_USABLE:
            items[0].label_ptr_14 = kMissionTable_0137;
            break;
        default:
            break;
    }

    /* Note: in MIPS asm this label-setup callback has no meaningful return value. */
    return NULL;
}
