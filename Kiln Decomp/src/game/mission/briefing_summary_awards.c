/*
 * Mission briefing/summary screen dispatch, menu state allocation helpers,
 * mission-group completion checks, stage award thresholds, and review callbacks.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/briefing_summary_awards.h"

/* Per-chapter kill thresholds required to earn each stage award bit. */
static const s32 kMissionStageAwardThresholds[MISSION_STAGE_THRESHOLD_COUNT] = {
    44, 20, 45, 200, 26
};

static MissionDialogueState *MissionText_AllocDialogueState(
    s32 primary_id,
    s32 secondary_id) {
    /*
     * Note: in MIPS asm, Boot_Update_0012 receives (0, 0x30, 0x3B, "menu data");
     * rom_cache_pin_memmap.c prepends the leading 0 internally under the 3-arg
     * game_api.h signature.
     */
    s32 handle_addr = Boot_Update_0012(
        (s32)sizeof(MissionDialogueState),
        MISSION_MENU_ALLOC_FLAGS,
        (s32)(uintptr_t)"menu data");
    MissionAllocHandle *alloc_handle = (MissionAllocHandle *)(uintptr_t)(u32)handle_addr;
    MissionDialogueState *state = alloc_handle->state_00;

    state->alloc_handle_00 = alloc_handle;
    state->primary_id_18 = primary_id;
    state->secondary_id_14 = secondary_id;
    return state;
}

static MissionDialogueScreen *MissionText_OpenStateScreen(
    void *menu_stack,
    void *parent_screen,
    void *screen_desc,
    s32 primary_id,
    s32 secondary_id) {
    MissionDialogueState *state = MissionText_AllocDialogueState(primary_id, secondary_id);
    s32 screen_addr = MissionScript_Update_0028(
        menu_stack,
        parent_screen,
        screen_desc,
        (s32)(uintptr_t)state);

    return (MissionDialogueScreen *)(uintptr_t)(u32)screen_addr;
}

s32 MissionText_Update_0033(void) {
    ActorSlot_Update_0049(gRenderState_0108);
    return 1;
}

s32 MissionText_Dispatch_0034(s32 primary_id, s32 secondary_id, s32 check_briefing) {
    void *slot_raw = gRenderState_0108;
    const SwarmEntitySlot *slot = slot_raw;
    void *entity_raw = SwarmEntitySlot_GetFirstEntity(slot);
    MissionPlayerEntity *entity = entity_raw;
    void *mode_raw = kCoreTable_0013;
    const MissionWordSlot *core_mode = mode_raw;
    void *ctrl_ctx = entity->ctrl_ctx_658;

    if (core_mode->value != 0) {
        ctrl_ctx = gActorState_0073;
    }

    if (check_briefing != 0) {
        if (ActorFx_Dispatch_0109(secondary_id) == 1) {
            MissionText_Update_0037(
                (s32)(uintptr_t)gActorState_0083,
                (s32)(uintptr_t)kMissionTable_0679,
                (s32)(uintptr_t)entity,
                (s32)(uintptr_t)entity->ctrl_ctx_658,
                primary_id,
                secondary_id);
            return 1;
        }

        switch (ActorFx_Dispatch_0109(primary_id)) {
            case 4:
            case 7:
            case 11:
            case 15:
            case 20:
                MissionText_Update_0037(
                    (s32)(uintptr_t)gActorState_0083,
                    (s32)(uintptr_t)kMissionTable_0681,
                    (s32)(uintptr_t)entity,
                    (s32)(uintptr_t)ctrl_ctx,
                    primary_id,
                    secondary_id);
                return 1;
            default:
                break;
        }
    }

    MissionText_Update_0038(
        (s32)(uintptr_t)gActorState_0083,
        (s32)(uintptr_t)&gMissionState_0606,
        (s32)(uintptr_t)entity,
        (s32)(uintptr_t)ctrl_ctx,
        primary_id,
        secondary_id);
    return 1;
}

s32 MissionText_Update_0035(void) {
    /*
     * Note: in MIPS asm, this menu helper receives (menu_stack, parent_screen)
     * in ($a0, $a1), forwards them with (&gMissionState_0605, gActorState_0077,
     * gActorState_0077) to MissionText_Update_0040, and flags the returned
     * screen's state as both passed and review mode; game_api.h declares a
     * 0-arg signature and a void return for MissionText_Update_0040.
     */
    MissionDialogueScreen *screen = MissionText_OpenStateScreen(
        NULL,
        NULL,
        &gMissionState_0605,
        gActorState_0077,
        gActorState_0077);

    if ((screen != NULL) && (screen->state_24 != NULL)) {
        screen->state_24->mission_passed_24 = 1U;
        screen->state_24->is_review_mode_28 = 1U;
    }

    return 1;
}

s32 MissionText_Get_0036(s32 group_index) {
    s32 all_complete = 1;
    s32 slot_idx;
    s32 row_base = group_index * MISSION_GROUP_MAX_SLOTS;

    for (slot_idx = 0; slot_idx < MISSION_GROUP_MAX_SLOTS; slot_idx++) {
        u8 mission_id = kMissionTable_0683[row_base + slot_idx];

        if (mission_id == 0U) {
            break;
        }
        if (gActorState_0090[mission_id] != MISSION_STATUS_COMPLETE) {
            all_complete = 0;
        }
    }

    return all_complete;
}

void MissionText_Update_0037(
    s32 menu_stack_addr,
    s32 desc_addr,
    s32 player_ctx_addr,
    s32 ctrl_ctx_addr,
    s32 primary_id,
    s32 secondary_id) {
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    MissionScreenDesc *desc = (MissionScreenDesc *)(uintptr_t)(u32)desc_addr;
    MissionDialogueState *state = MissionText_AllocDialogueState(primary_id, secondary_id);

    state->desc_2c = desc;
    MissionScript_Update_0025(
        menu_stack,
        &gMissionState_0608,
        player_ctx_addr,
        ctrl_ctx_addr,
        (s32)(uintptr_t)state);
}

void *MissionText_Update_0038(
    s32 menu_stack_addr,
    s32 screen_desc_addr,
    s32 player_ctx_addr,
    s32 ctrl_ctx_addr,
    s32 primary_id,
    s32 secondary_id) {
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    MissionScreenDesc *screen_desc = (MissionScreenDesc *)(uintptr_t)(u32)screen_desc_addr;
    MissionDialogueState *state = MissionText_AllocDialogueState(primary_id, secondary_id);
    s32 screen_addr = MissionScript_Update_0025(
        menu_stack,
        screen_desc,
        player_ctx_addr,
        ctrl_ctx_addr,
        (s32)(uintptr_t)state);
    MissionDialogueScreen *screen = (MissionDialogueScreen *)(uintptr_t)(u32)screen_addr;

    return screen;
}

void MissionText_Update_0039(
    s32 menu_stack_addr,
    s32 parent_screen_addr,
    s32 desc_addr,
    s32 primary_id,
    s32 secondary_id) {
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    MissionDialogueScreen *parent_screen =
        (MissionDialogueScreen *)(uintptr_t)(u32)parent_screen_addr;
    MissionScreenDesc *desc = (MissionScreenDesc *)(uintptr_t)(u32)desc_addr;
    MissionDialogueState *state = MissionText_AllocDialogueState(primary_id, secondary_id);

    state->desc_2c = desc;
    MissionScript_Update_0028(
        menu_stack,
        parent_screen,
        &gMissionState_0608,
        (s32)(uintptr_t)state);
}

void MissionText_Update_0040(
    s32 menu_stack_addr,
    s32 parent_screen_addr,
    s32 screen_desc_addr,
    s32 primary_id,
    s32 secondary_id) {
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    MissionDialogueScreen *parent_screen =
        (MissionDialogueScreen *)(uintptr_t)(u32)parent_screen_addr;
    MissionScreenDesc *screen_desc = (MissionScreenDesc *)(uintptr_t)(u32)screen_desc_addr;

    (void)MissionText_OpenStateScreen(
        menu_stack,
        parent_screen,
        screen_desc,
        primary_id,
        secondary_id);
}

void *MissionText_Update_0041(
    s32 menu_stack_addr,
    s32 parent_screen_addr,
    s32 screen_desc_addr,
    s32 primary_id,
    s32 secondary_id) {
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    MissionDialogueScreen *parent_screen =
        (MissionDialogueScreen *)(uintptr_t)(u32)parent_screen_addr;
    MissionScreenDesc *screen_desc = (MissionScreenDesc *)(uintptr_t)(u32)screen_desc_addr;
    MissionDialogueState *state = MissionText_AllocDialogueState(primary_id, secondary_id);
    s32 screen_addr = MissionScript_Update_0027(
        menu_stack,
        parent_screen,
        screen_desc,
        (s32)(uintptr_t)state);
    MissionDialogueScreen *screen = (MissionDialogueScreen *)(uintptr_t)(u32)screen_addr;

    return screen;
}

void MissionText_Get_0042(void *screen_raw, s32 enable_widget) {
    MissionDialogueScreen *screen = screen_raw;
    s32 widget_idx;

    for (widget_idx = 0; widget_idx < screen->widget_count_10; widget_idx++) {
        MissionDialogueWidget *widget = &screen->widgets_0c[widget_idx];

        if (widget->widget_id_14 == MISSION_TARGET_WIDGET_ID) {
            if (enable_widget != 0) {
                widget->flags_08 &= ~MISSION_WIDGET_FLAG_DISABLED;
            } else {
                widget->flags_08 |= MISSION_WIDGET_FLAG_DISABLED;
            }
        }
    }
}

void MissionText_Update_0043(s32 stage_index) {
    void *list_raw = gAnimState_0048;
    const MissionPlayerListHead *player_list = list_raw;
    MissionPlayerEntity *player = player_list->first_player_00;

    while (player != NULL) {
        if ((s32)player->stage_kills_584 >= kMissionStageAwardThresholds[stage_index]) {
            ActorSlot_Get_0057(player, stage_index);
        }
        player->stage_kills_584 = 0;
        player = player->next_d10;
    }
}

void MissionText_Update_0044(void) {
    /*
     * Note: in MIPS asm, this draw callback receives ($a0..$a3) and forwards
     * them untouched to SwarmAi_Update_0114 whenever the counter in
     * kBootTable_0028 changes; game_api.h declares 0-arg and 4-arg signatures.
     */
    void *counter_raw = kBootTable_0028;
    const MissionWordSlot *boot_counter = counter_raw;

    if (boot_counter->value != gMissionState_0781) {
        gMissionState_0781 = boot_counter->value;
        SwarmAi_Update_0114(NULL, NULL, NULL, NULL);
    }
}

void MissionText_Update_0045(void *screen_raw) {
    const MissionDialogueScreen *screen = screen_raw;

    Boot_Update_0016(0, screen->state_24->alloc_handle_00);
}

s32 MissionText_Update_0046(void *screen_raw, s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this menu item callback receives (item, screen,
     * menu_stack) in ($a0, $a1, $a2) and ignores $a0; game_api.h declares a
     * 2-arg signature carrying (screen, menu_stack).
     */
    const MissionDialogueScreen *screen = screen_raw;
    MissionMenuStack *menu_stack = (MissionMenuStack *)(uintptr_t)(u32)menu_stack_addr;
    void *flag_raw = kMissionTable_0677;
    MissionWordSlot *saved_flag = flag_raw;
    void *saved_raw = gMissionState_0784;
    MissionDialogueState *saved_state = saved_raw;

    saved_flag->value = 1;
    *saved_state = *screen->state_24;
    MissionScript_Update_0002(menu_stack, screen_raw, &gMissionState_0578);
    return 1;
}

s32 MissionText_Get_0047(void *item_raw, void *screen_raw) {
    MissionDialogueItem *item = item_raw;
    const MissionDialogueScreen *screen = screen_raw;

    if (screen->state_24->is_review_mode_28 != 0U) {
        item->flags_08 &= ~MISSION_WIDGET_FLAG_REVIEW_BITS;
    } else {
        item->flags_08 |= MISSION_WIDGET_FLAG_REVIEW_BITS;
    }

    return 0;
}

s32 MissionText_Get_0048(void *item_raw, void *screen_raw) {
    MissionDialogueItem *item = item_raw;
    const MissionDialogueScreen *screen = screen_raw;
    const MissionDialogueState *state = screen->state_24;

    if (state->is_review_mode_28 != 0U) {
        item->label_ptr_14 = kMissionTable_0143;
    } else if (state->mission_passed_24 != 0U) {
        item->label_ptr_14 = kMissionTable_0535;
    } else {
        item->label_ptr_14 = kMissionTable_0536;
    }

    return 0;
}
