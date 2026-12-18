/*
 * Cheat code entry buffer editing, cheat code table matching, and cheat menu
 * item toggle/label callbacks (invincibility, weapons, ammo, fast run, pen-and-ink).
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/cheat_code_table_toggles.h"

static void MissionScript_ToggleCheatBit(u32 cheat_mask) {
    void *active_raw = gWorldState_0093;
    MissionCheatBitmask *active_cheats = active_raw;

    active_cheats->bits ^= cheat_mask;
}

static void MissionScript_UpdateCheatMenuItem(
    void *menu_item_raw,
    u32 cheat_mask,
    void *on_label,
    void *off_label) {
    MissionCheatMenuItem *menu_item = menu_item_raw;
    const void *active_raw = gWorldState_0093;
    const MissionCheatBitmask *active_cheats = active_raw;

    if (((u32)gMissionState_0695 & cheat_mask) != 0U) {
        menu_item->flags_08 |= MISSION_MENU_ITEM_ENABLED_FLAG;
    } else {
        menu_item->flags_08 &= ~MISSION_MENU_ITEM_ENABLED_FLAG;
    }

    if ((active_cheats->bits & cheat_mask) != 0U) {
        menu_item->label_ptr_14 = on_label;
    } else {
        menu_item->label_ptr_14 = off_label;
    }
}

s32 MissionScript_Get_0161(void) {
    void *input_raw = kMissionTable_0633;
    MissionCheatInputState *input = input_raw;

    gMissionState_0743 = MISSION_CHEAT_MATCH_NONE;
    input->cursor_blink_time = 0.0f;
    if (input->length == 0) {
        return 0;
    }

    if (input->cursor_pos != 0) {
        s32 idx;

        for (idx = input->cursor_pos - 1; idx < MISSION_CHEAT_BUFFER_LAST; idx++) {
            kMissionTable_0635[idx] = kMissionTable_0635[idx + 1];
        }
        input->cursor_pos -= 1;
        input->length -= 1;
    }
    return 0;
}

s32 MissionScript_Update_0162(void) {
    /*
     * Note: in MIPS asm, this helper passes its $a0 string pointer directly to
     * AnimPose_Get_0116($a0, kMissionTable_0635) and tests equality with zero;
     * game_api.h currently declares a (void) signature.
     */
    return AnimPose_Get_0116(NULL, kMissionTable_0635) == 0;
}

s32 MissionScript_Update_0163(void) {
    const void *cheat_block_raw = &gPlayerState_0001;
    const MissionCheatTableBlock *cheat_block = cheat_block_raw;
    u32 idx;

    gMissionState_0743 = MISSION_CHEAT_MATCH_NONE;
    for (idx = 0U; idx < MISSION_CHEAT_COUNT; idx++) {
        const MissionCheatEntry *entry = &cheat_block->entries[idx];

        if (AnimPose_Get_0116(entry->code_str, kMissionTable_0635) == 0) {
            u32 unlocked_bits = (u32)gMissionState_0695 | entry->unlock_mask;

            gMissionState_0695 = (s32)unlocked_bits;
            gMissionState_0693 = gMissionState_0695;
            gMissionState_0743 = (s32)idx;
            if (entry->sound_id != 0) {
                Hud_Update_0114((s16)entry->sound_id);
            }
        }
    }
    return 0;
}

s32 MissionScript_Get_0164(void *menu_item_raw) {
    MissionCheatMenuItem *menu_item = menu_item_raw;
    u32 matched_index = (u32)gMissionState_0743;

    if (matched_index < MISSION_CHEAT_COUNT) {
        const void *cheat_block_raw = &gPlayerState_0001;
        const MissionCheatTableBlock *cheat_block = cheat_block_raw;

        menu_item->label_ptr_14 = cheat_block->entries[matched_index].label_ptr;
    } else {
        menu_item->label_ptr_14 = kActorTable_0003;
    }
    return 0;
}

s32 MissionScript_Get_0165(
    void *menu_item_raw,
    s32 cheat_mask,
    s32 on_label_addr,
    s32 off_label_addr) {
    MissionTextLabelSlot *on_label = (MissionTextLabelSlot *)(uintptr_t)(u32)on_label_addr;
    MissionTextLabelSlot *off_label = (MissionTextLabelSlot *)(uintptr_t)(u32)off_label_addr;

    MissionScript_UpdateCheatMenuItem(menu_item_raw, (u32)cheat_mask, on_label, off_label);
    return 0;
}

s32 MissionScript_Get_0166(s32 cheat_mask) {
    /*
     * Note: in MIPS asm, this callback receives (menu_item, cheat_mask) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying cheat_mask.
     */
    MissionScript_ToggleCheatBit((u32)cheat_mask);
    return 0;
}

s32 MissionScript_Update_0167(s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, menu_ctx,
     * menu_stack) in ($a0, $a1, $a2), ignores $a0, and forwards (menu_stack,
     * menu_ctx, &gMissionState_0583) to MissionScript_Update_0002; game_api.h
     * currently declares a 1-arg signature carrying menu_stack_addr.
     */
    MissionCheatMenuStack *menu_stack = (MissionCheatMenuStack *)(uintptr_t)(u32)menu_stack_addr;

    MissionScript_Update_0002(menu_stack, NULL, &gMissionState_0583);
    return 1;
}

s32 MissionScript_Get_0168(void) {
    MissionScript_ToggleCheatBit(MISSION_CHEAT_INVINCIBILITY);
    return 0;
}

s32 MissionScript_Get_0169(void *menu_item_raw) {
    MissionScript_UpdateCheatMenuItem(
        menu_item_raw,
        MISSION_CHEAT_INVINCIBILITY,
        kMissionTable_0145,
        kMissionTable_0146);
    return 0;
}

s32 MissionScript_Get_0170(void) {
    MissionScript_ToggleCheatBit(MISSION_CHEAT_ALL_WEAPONS);
    return 0;
}

s32 MissionScript_Get_0171(void *menu_item_raw) {
    MissionScript_UpdateCheatMenuItem(
        menu_item_raw,
        MISSION_CHEAT_ALL_WEAPONS,
        kMissionTable_0147,
        kMissionTable_0148);
    return 0;
}

s32 MissionScript_Get_0172(void) {
    MissionScript_ToggleCheatBit(MISSION_CHEAT_UNLIMITED_AMMO);
    return 0;
}

s32 MissionScript_Get_0173(void *menu_item_raw) {
    MissionScript_UpdateCheatMenuItem(
        menu_item_raw,
        MISSION_CHEAT_UNLIMITED_AMMO,
        kMissionTable_0149,
        kMissionTable_0150);
    return 0;
}

s32 MissionScript_Get_0174(void) {
    MissionScript_ToggleCheatBit(MISSION_CHEAT_FAST_RUN);
    return 0;
}

s32 MissionScript_Get_0175(void *menu_item_raw) {
    MissionScript_UpdateCheatMenuItem(
        menu_item_raw,
        MISSION_CHEAT_FAST_RUN,
        kMissionTable_0151,
        kMissionTable_0152);
    return 0;
}

s32 MissionScript_Get_0176(void) {
    MissionScript_ToggleCheatBit(MISSION_CHEAT_PEN_AND_INK);
    return 0;
}
