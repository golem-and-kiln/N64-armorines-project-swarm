/*
 * Controller Pak menu callbacks for slot selection, page-count text formatting,
 * status polling, confirmation dispatch, and corrupt-pak dialog setup.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mempak_slot_select_ui.h"

void MissionScript_Step_0271(void) {
    void *active_raw = kMissionTable_0660;
    MissionPakWordSlot *pak_active = active_raw;

    pak_active->value = 0;
}

s32 MissionScript_Get_0272(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *label_slot_raw = kMissionTable_0657;
    const MissionPakPtrSlot *label_slot = label_slot_raw;

    menu_item->label_ptr_14 = label_slot->ptr;
    return 0;
}

void MissionScript_Update_0273(void) {
    void *active_raw = kMissionTable_0660;
    MissionPakWordSlot *pak_active = active_raw;

    /*
     * Note: in MIPS asm, this callback clears the active flag and forwards
     * incoming ($a0, $a1, $a2) untouched to MissionScript_Update_0019;
     * game_api.h declares 0-arg Update_0273 and 1-arg Update_0019.
     */
    pak_active->value = 0;
    MissionScript_Update_0019(0);
}

s32 MissionScript_Update_0274(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot = slot_raw;
    const void *labels_raw = kMissionTable_0035;
    const MissionPakLabelTable *labels = labels_raw;
    void *text_buf_raw = &gMissionState_0757;
    MissionPakTextBuffer *text_buf = text_buf_raw;

    sprintf(text_buf->text, "%s%1d", labels->slot_label_10, pak_slot->value + 1);
    menu_item->label_ptr_14 = &gMissionState_0596;
    return 0;
}

s32 MissionScript_Update_0275(void *menu_ctx_raw) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature carrying
     * menu_ctx.
     */
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    void *slot_raw = kMissionTable_0658;
    MissionPakWordSlot *pak_slot = slot_raw;

    if (CoreCmd_Update_0056(menu_ctx->ctrl_20) != 0) {
        MissionText_Update_0141(pak_slot, pak_slot->value);
    } else if ((CoreCmd_Update_0057(menu_ctx->ctrl_20) != 0) ||
               (CoreCmd_Update_0055(menu_ctx->ctrl_20) != 0)) {
        MissionText_Update_0140(pak_slot, pak_slot->value);
    }
    return 0;
}

s32 MissionScript_Get_0276(void) {
    void *active_raw = kMissionTable_0660;
    MissionPakWordSlot *pak_active = active_raw;
    MissionPakActionFn action_fn = (MissionPakActionFn)(uintptr_t)gMissionState_0773;

    /*
     * Note: in MIPS asm, incoming ($a0, $a1, $a2) pass through to the handler
     * stored in gMissionState_0773 (e.g. MissionScript_Update_0252).
     */
    pak_active->value = 0;
    return action_fn();
}

s32 MissionScript_Update_0277(void) {
    void *label_slot_raw = kMissionTable_0657;
    MissionPakPtrSlot *label_slot = label_slot_raw;
    void *active_raw = kMissionTable_0660;
    MissionPakWordSlot *pak_active = active_raw;
    void *mode_raw = kMissionTable_0655;
    MissionPakWordSlot *pak_mode = mode_raw;

    /*
     * Note: in MIPS asm, incoming $a0 passes through to MissionText_Get_0042
     * alongside flag 1, and the function has no meaningful return value.
     */
    MissionText_Get_0042(NULL, 1);
    label_slot->ptr = kMissionTable_0035;
    pak_active->value = 1;
    pak_mode->value = 1;
    gMissionState_0773 = (u32)(uintptr_t)MissionScript_Update_0252;
    return 0;
}

s32 MissionScript_Update_0278(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot = slot_raw;
    const void *labels_raw = kMissionTable_0035;
    const MissionPakLabelTable *labels = labels_raw;
    void *text_buf_raw = &gMissionState_0760;
    MissionPakTextBuffer *text_buf = text_buf_raw;
    s32 page_count = 0;

    menu_item->label_ptr_14 = &gMissionState_0597;
    MissionText_Get_0132(pak_slot->value, &page_count);
    sprintf(text_buf->text, "%s : %3d", labels->pages_count_label_20, page_count);
    return 0;
}

s32 MissionScript_Update_0279(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot = slot_raw;
    const void *labels_raw = kMissionTable_0035;
    const MissionPakLabelTable *labels = labels_raw;
    void *text_buf_raw = &gMissionState_0761;
    MissionPakTextBuffer *text_buf = text_buf_raw;
    s32 page_count = 0;

    menu_item->label_ptr_14 = &gMissionState_0598;
    MissionText_Get_0132(pak_slot->value, &page_count);
    sprintf(text_buf->text,
            "%s : %3d",
            labels->pages_diff_label_28,
            MISSION_PAK_TOTAL_PAGES - page_count);
    return 0;
}

s32 MissionScript_Update_0280(void *menu_item_raw) {
    MissionMenuItem *menu_item = menu_item_raw;
    const void *labels_raw = kMissionTable_0035;
    const MissionPakLabelTable *labels = labels_raw;
    void *text_buf_raw = &gMissionState_0762;
    MissionPakTextBuffer *text_buf = text_buf_raw;
    u32 required_pages = MissionText_Stub_0147(MISSION_PAK_NOTE_BYTES);

    menu_item->label_ptr_14 = &gMissionState_0599;
    sprintf(text_buf->text, "%s : %3d", labels->pages_needed_label_24, (s32)required_pages);
    return 0;
}

void *MissionScript_Update_0281(void *submenu_raw, s32 menu_stack_addr) {
    MissionSubmenu *submenu = submenu_raw;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot = slot_raw;
    void *active_raw = kMissionTable_0660;
    MissionPakWordSlot *pak_active = active_raw;
    u32 status_offset = (u32)(MissionScript_Update_0247(pak_slot->value) - (s32)MISSION_PAK_STATUS_READY);
    s32 pop_result;

    if ((pak_active->value == 0) || (status_offset < 2U)) {
        return NULL;
    }

    /*
     * Note: in MIPS asm, MissionScript_Update_0019 receives (submenu->items_0c,
     * submenu, menu_stack_addr) in ($a0, $a1, $a2) and forwards menu_stack_addr
     * to MissionScript_Update_0001; game_api.h declares a 1-arg signature.
     */
    (void)submenu->items_0c;
    pak_active->value = 0;
    pop_result = MissionScript_Update_0019(menu_stack_addr);
    return (MissionMenuResult *)(uintptr_t)(u32)pop_result;
}

s32 MissionScript_Update_0282(void *menu_item_raw, void *menu_ctx_raw, s32 menu_stack_addr) {
    const MissionMenuItem *menu_item = menu_item_raw;
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    const void *status_raw = gMissionState_0769;
    const MissionPakStatusTable *status_table = status_raw;
    const void *dismissed_raw = kMissionTable_0656;
    const MissionPakFlagTable *dismissed_table = dismissed_raw;
    void *slot_raw = kMissionTable_0658;
    MissionPakWordSlot *active_slot = slot_raw;
    s32 pak_slot = menu_item->item_id_00 - MISSION_PAK_ITEM_ID_BASE;
    u32 pak_status = status_table->status[pak_slot];

    if (pak_status == MISSION_PAK_STATUS_CORRUPT) {
        if (dismissed_table->flags[pak_slot] == 0) {
            s32 submenu_addr = MissionScript_Update_0002(
                menu_ctx->menu_stack_44,
                menu_ctx_raw,
                &gMissionState_0592);

            active_slot->value = pak_slot;
            if (submenu_addr == 0) {
                return 0;
            }
            {
                MissionSubmenu *submenu = (MissionSubmenu *)(uintptr_t)(u32)submenu_addr;
                MissionMenuItem *items = submenu->items_0c;
                MissionSubmenuCallbacks *callbacks = *submenu->callbacks_24;

                items[2].label_ptr_14 = kMissionTable_0121;
                items[3].label_ptr_14 = kMissionTable_0122;
                items[4].label_ptr_14 = kMissionTable_0123;
                items[5].label_ptr_14 = kMissionTable_0124;
                items[6].label_ptr_14 = kMissionTable_0125;
                callbacks->on_confirm_00 = MissionText_Update_0013;
                callbacks->on_poll_08 = MissionText_Update_0011;
                return 1;
            }
        }
        return 0;
    }

    if ((pak_status >= MISSION_PAK_STATUS_READY) && (pak_status < MISSION_PAK_STATUS_OTHER_DEV)) {
        MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
        MissionMenuDesc *target_desc = (MissionMenuDesc *)(uintptr_t)gMissionState_0775;

        active_slot->value = pak_slot;
        return MissionScript_Update_0002(menu_stack, menu_ctx_raw, target_desc) != 0;
    }

    return 0;
}
