/*
 * Controller Pak note scanning, pak-change detection, dialog text population,
 * submenu callback lifecycle dispatch, note deletion prompts, and menu entry setup.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mempak_note_scan_dialogs.h"

s32 MissionScript_Update_0255(s32 pak_slot) {
    void *strings_raw = kMissionTable_0034;
    MissionPakStringTable *strings = strings_raw;
    MissionPakNoteInfo note;
    char company_code[MISSION_PAK_COMPANY_CODE_BUF];
    char game_code[MISSION_PAK_GAME_CODE_BUF];
    char expected_name[MISSION_PAK_FORMAT_NAME_BUF];
    s32 note_idx;

    for (note_idx = 0; note_idx < MISSION_PAK_MAX_NOTES; note_idx++) {
        s32 query_status = MissionText_Update_0122(
            pak_slot,
            note_idx,
            &note.is_valid_00,
            note.game_name_04,
            note.ext_name_15,
            &note.file_size_1c,
            company_code,
            game_code);

        if ((note.is_valid_00 != 0) && (query_status == 0)) {
            if (MissionText_Get_0146(note.game_name_04, MISSION_PAK_GAME_NAME_LEN) != 0) {
                AnimPose_Get_0114(note.game_name_04, strings->other_game_label_c8);
            }
        } else {
            AnimPose_Get_0114(note.game_name_04, kMissionTable_0612);
            AnimPose_Get_0114(note.ext_name_15, kMissionTable_0612);
            note.file_size_1c = 0;
        }

        if (query_status != 0) {
            return 0;
        }

        if ((AnimPose_Get_0097((u32)(uintptr_t)company_code,
                               (s32)(uintptr_t)strings->company_code_7c,
                               MISSION_PAK_COMPANY_CODE_LEN) == 0) &&
            (AnimPose_Get_0097((u32)(uintptr_t)game_code,
                               (s32)(uintptr_t)strings->game_code_80,
                               MISSION_PAK_GAME_CODE_LEN) == 0)) {
            sprintf(expected_name, "%-16.16s", strings->game_title_78);
            if (AnimPose_Get_0097((u32)(uintptr_t)note.game_name_04,
                                  (s32)(uintptr_t)expected_name,
                                  MISSION_PAK_GAME_NAME_LEN) == 0) {
                return 1;
            }
        }
    }

    return 0;
}

void *MissionScript_Update_0256(void *menu_ctx_raw, void *target_menu_raw) {
    MissionMenuContext *menu_ctx = menu_ctx_raw;
    s32 pak_slot;

    for (pak_slot = 0; pak_slot < (s32)MISSION_PAK_SLOT_COUNT; pak_slot++) {
        s32 submenu_addr;
        void *setup_cb;
        void *confirm_cb;

        if (CoreCmd_Get_0068(pak_slot) == 0) {
            continue;
        }
        if (CoreCmd_Update_0066(pak_slot) == 0) {
            continue;
        }

        MissionText_Update_0127(pak_slot);
        if ((u32)MissionScript_Update_0247(pak_slot) == MISSION_PAK_STATUS_OTHER_DEV) {
            continue;
        }

        submenu_addr = MissionScript_Update_0002(
            menu_ctx->menu_stack_44,
            menu_ctx_raw,
            &gActorState_0004);
        if (submenu_addr == 0) {
            return NULL;
        }

        setup_cb = MissionScript_Get_0257;
        if (target_menu_raw == &gMissionState_0604) {
            confirm_cb = MissionText_Update_0007;
        } else {
            confirm_cb = MissionText_Update_0008;
        }
        MissionScript_Get_0057(submenu_addr, setup_cb, confirm_cb);
        return (MissionMenuResult *)(uintptr_t)1U;
    }

    if (MissionScript_Update_0002(menu_ctx->menu_stack_44, menu_ctx_raw, target_menu_raw) != 0) {
        return (MissionMenuResult *)(uintptr_t)1U;
    }
    return NULL;
}

void MissionScript_Get_0257(void *items_raw) {
    MissionMenuItem *items = items_raw;

    items[2].label_ptr_14 = kMissionTable_0040;
    items[3].label_ptr_14 = kMissionTable_0069;
    items[4].label_ptr_14 = kMissionTable_0070;
    items[5].label_ptr_14 = kActorTable_0003;
    items[6].label_ptr_14 = kActorTable_0003;
    items[7].label_ptr_14 = kActorTable_0003;
    items[8].label_ptr_14 = kMissionTable_0043;
}

void MissionScript_Get_0258(void *items_raw) {
    MissionMenuItem *items = items_raw;

    items[2].label_ptr_14 = kMissionTable_0041;
    items[3].label_ptr_14 = kMissionTable_0044;
    items[4].label_ptr_14 = kMissionTable_0045;
    items[5].label_ptr_14 = kMissionTable_0046;
    items[6].label_ptr_14 = kMissionTable_0047;
    items[7].label_ptr_14 = kMissionTable_0048;
    items[8].label_ptr_14 = kMissionTable_0043;
}

void MissionScript_Get_0259(void *items_raw) {
    MissionMenuItem *items = items_raw;

    items[2].label_ptr_14 = kMissionTable_0042;
    items[3].label_ptr_14 = kMissionTable_0076;
    items[4].label_ptr_14 = kMissionTable_0077;
    items[5].label_ptr_14 = kMissionTable_0078;
    items[6].label_ptr_14 = kMissionTable_0079;
    items[7].label_ptr_14 = kMissionTable_0080;
    items[8].label_ptr_14 = kMissionTable_0043;
}

void MissionScript_Get_0260(void *items_raw) {
    MissionMenuItem *items = items_raw;

    items[2].label_ptr_14 = kMissionTable_0041;
    items[3].label_ptr_14 = kMissionTable_0094;
    items[4].label_ptr_14 = kMissionTable_0095;
    items[5].label_ptr_14 = kMissionTable_0096;
    items[6].label_ptr_14 = kMissionTable_0097;
    items[7].label_ptr_14 = kMissionTable_0098;
    items[8].label_ptr_14 = kMissionTable_0043;
}

void MissionScript_Update_0261(void *submenu_raw) {
    MissionSubmenu *submenu = submenu_raw;
    s32 handle_addr;
    MissionSubmenuCallbackHandle *handle;

    /*
     * Note: in MIPS asm, Boot_Update_0012 receives (0, 0x10, 0x3B, "menu").
     * game_api.h declares a 3-arg signature omitting the unused first zero argument.
     */
    handle_addr = Boot_Update_0012(
        MISSION_SUBMENU_CB_BYTES,
        MISSION_MENU_ALLOC_FLAGS,
        (s32)(uintptr_t)"menu");
    handle = (MissionSubmenuCallbackHandle *)(uintptr_t)(u32)handle_addr;
    if (handle != NULL) {
        MissionSubmenuCallbacks *callbacks = handle->callbacks;

        if (callbacks != NULL) {
            submenu->callbacks_24 = handle;
            callbacks->on_confirm_00 = NULL;
            callbacks->on_cancel_04 = NULL;
            callbacks->on_poll_08 = NULL;
            callbacks->active_0c = 1;
        }
    }
}

void MissionScript_Update_0262(void *submenu_raw) {
    MissionSubmenu *submenu = submenu_raw;

    Boot_Update_0016(0, submenu->callbacks_24);
}

s32 MissionScript_Get_0263(void *submenu_raw) {
    /*
     * Note: in MIPS asm, this callback receives (menu_item, submenu, menu_stack)
     * in ($a0, $a1, $a2), reads the confirm handler from submenu ($a1), and
     * forwards ($a0, $a1, $a2) untouched; game_api.h declares a 1-arg signature.
     */
    MissionSubmenu *submenu = submenu_raw;
    MissionSubmenuConfirmFn on_confirm = submenu->callbacks_24->callbacks->on_confirm_00;

    if (on_confirm == NULL) {
        return 0;
    }
    return on_confirm();
}

s32 MissionScript_Get_0264(void *submenu_raw) {
    /*
     * Note: in MIPS asm, incoming ($a0, $a1) pass through untouched to the poll
     * handler stored in submenu->callbacks_24->callbacks->on_poll_08.
     */
    MissionSubmenu *submenu = submenu_raw;
    MissionSubmenuPollFn on_poll = submenu->callbacks_24->callbacks->on_poll_08;

    if (on_poll == NULL) {
        return 0;
    }
    return on_poll();
}

void MissionScript_Update_0265(void *submenu_raw) {
    /*
     * Note: in MIPS asm, this callback receives (menu_item, submenu, menu_stack)
     * in ($a0, $a1, $a2), reads the cancel handler from submenu ($a1), and
     * forwards ($a0, $a1, $a2) untouched to either on_cancel_04 or
     * MissionScript_Update_0019; game_api.h declares 1-arg signatures for both.
     */
    MissionSubmenu *submenu = submenu_raw;
    MissionSubmenuCancelFn on_cancel = submenu->callbacks_24->callbacks->on_cancel_04;

    if (on_cancel == NULL) {
        MissionScript_Update_0019(0);
        return;
    }
    on_cancel();
}

void *MissionScript_Update_0266(void *submenu_raw, s32 menu_stack_addr) {
    MissionSubmenu *submenu = submenu_raw;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot = slot_raw;
    u32 pak_status = (u32)MissionScript_Update_0247(pak_slot->value);
    MissionSubmenuCallbacks *callbacks = submenu->callbacks_24->callbacks;
    s32 pop_result;

    if ((callbacks->active_0c == 0) || (pak_status >= MISSION_PAK_STATUS_CORRUPT)) {
        return NULL;
    }

    /*
     * Note: in MIPS asm, MissionScript_Update_0019 receives (submenu->items_0c,
     * submenu, menu_stack_addr) in ($a0, $a1, $a2) and forwards menu_stack_addr
     * to MissionScript_Update_0001; game_api.h declares a 1-arg signature.
     */
    (void)submenu->items_0c;
    callbacks->active_0c = 0;
    pop_result = MissionScript_Update_0019(menu_stack_addr);
    return (MissionMenuResult *)(uintptr_t)(u32)pop_result;
}

s32 MissionScript_Update_0267(s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this callback receives (menu_item, menu_ctx, menu_stack)
     * in ($a0, $a1, $a2) and passes (menu_stack, menu_ctx, &gActorState_0004) to
     * MissionScript_Update_0026; game_api.h declares a 1-arg signature carrying
     * menu_stack_addr.
     */
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot = slot_raw;
    const void *note_raw = kMissionTable_0659;
    const MissionPakWordSlot *note_idx = note_raw;
    s32 submenu_addr = MissionScript_Update_0026(menu_stack, NULL, &gActorState_0004);
    void *setup_cb;
    void *confirm_cb = MissionScript_Update_0019;

    if (MissionText_Update_0123(pak_slot->value, note_idx->value) == 0) {
        setup_cb = MissionText_Get_0010;
    } else {
        setup_cb = MissionText_Get_0009;
    }
    MissionScript_Get_0057(submenu_addr, setup_cb, confirm_cb);
    return 1;
}

s32 MissionScript_Update_0268(void *menu_ctx_raw, s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this callback receives (menu_item, menu_ctx, menu_stack)
     * in ($a0, $a1, $a2) and ignores $a0; game_api.h declares a 2-arg signature.
     */
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    const void *slot_raw = kMissionTable_0658;
    const MissionPakWordSlot *pak_slot = slot_raw;
    const void *note_raw = kMissionTable_0659;
    const MissionPakWordSlot *note_idx = note_raw;
    s32 submenu_addr;

    if (MissionText_Update_0123(pak_slot->value, note_idx->value) == 0) {
        submenu_addr = MissionScript_Update_0026(menu_stack, menu_ctx_raw, &gActorState_0004);
        if (submenu_addr == 0) {
            return 0;
        }
        return MissionScript_Update_0248(submenu_addr);
    }

    submenu_addr = MissionScript_Update_0026(menu_stack, menu_ctx_raw, &gActorState_0004);
    {
        void *setup_cb = MissionText_Get_0009;
        void *confirm_cb = MissionScript_Update_0019;

        MissionScript_Get_0057(submenu_addr, setup_cb, confirm_cb);
    }
    return 1;
}

s32 MissionScript_Update_0269(void) {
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
    pak_mode->value = 2; /* mode 2: dispatches to MissionScript_Update_0249 */
    gMissionState_0773 = (u32)(uintptr_t)MissionScript_Update_0249;
    return 0;
}

s32 MissionScript_Update_0270(void) {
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
    pak_mode->value = 0; /* mode 0: dispatches to MissionScript_Update_0250 */
    gMissionState_0773 = (u32)(uintptr_t)MissionScript_Update_0250;
    return 0;
}
