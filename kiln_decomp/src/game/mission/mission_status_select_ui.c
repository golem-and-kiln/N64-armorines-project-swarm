/*
 * Mission status/select screen callbacks for header text, objective row labels,
 * completion status icons, screen init/teardown, and mission selector stepping.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mission_status_select_ui.h"

/* Localized mission titles indexed by 1-based mission index (0 = error fallback). */
static const MissionLocalizedString kMissionTitleLabels[MISSION_TITLE_LABEL_COUNT] = {
    { "error" },
    { "Siberia Mission 1" },
    { "Siberia Mission 2" },
    { "Siberia Mission 3" },
    { "Siberia Mission 4" },
    { "Jungle Mission 1" },
    { "Jungle Mission 2" },
    { "Jungle Mission 3" },
    { "Volcano Mission 1" },
    { "Volcano Mission 2" },
    { "Volcano Mission 3" },
    { "Volcano Mission 4" },
    { "Egypt Mission 1" },
    { "Egypt Mission 2" },
    { "Egypt Mission 3" },
    { "Egypt Mission 4" },
    { "Hive Mission 1" },
    { "Hive Mission 2" },
    { "Hive Mission 3" },
    { "Hive Mission 4" },
    { "Hive Mission 5" }
};

static s32 MissionText_UpdateObjectiveLabel(
    void *item_raw,
    void *screen_raw,
    s32 slot_index) {
    MissionDialogueItem *item = item_raw;
    const MissionDialogueScreen *screen = screen_raw;
    s32 row_base = screen->state_24->mission_index_1c * MISSION_OBJECTIVE_SLOTS_PER_MISSION;
    u8 objective_id = kMissionTable_0683[row_base + slot_index];
    s32 label_addr = MissionText_Get_0111(objective_id);

    item->label_ptr_14 = (const MissionLocalizedString *)(uintptr_t)(u32)label_addr;
    item->slot_index_1c = slot_index;

    if (objective_id != 0U) {
        u32 flags = item->flags_08 | MISSION_WIDGET_FLAG_VISIBLE;

        item->flags_08 = flags;
        if (gActorState_0090[objective_id] == MISSION_STATUS_COMPLETE) {
            item->flags_08 = (flags & ~MISSION_WIDGET_STYLE_MASK) |
                             MISSION_WIDGET_STYLE_COMPLETE;
        } else {
            item->flags_08 = (flags & ~MISSION_WIDGET_STYLE_MASK) |
                             MISSION_WIDGET_STYLE_INCOMPLETE;
        }
    } else {
        item->flags_08 &= ~MISSION_WIDGET_FLAG_VISIBLE;
    }

    return 0;
}

static void MissionText_UpdateObjectiveIcon(
    void *item_raw,
    void *screen_raw,
    s32 slot_index) {
    /*
     * Note: in MIPS asm, these draw callbacks receive (item, draw_arg1,
     * draw_arg2, screen) in ($a0..$a3) and forward ($a0..$a3) untouched to
     * SwarmAi_Update_0114; game_api.h declares 2-arg signatures carrying
     * (item, screen).
     */
    MissionStatusIconItem *item = item_raw;
    const MissionDialogueScreen *screen = screen_raw;
    s32 row_base = screen->state_24->mission_index_1c * MISSION_OBJECTIVE_SLOTS_PER_MISSION;
    u8 objective_id = kMissionTable_0683[row_base + slot_index];
    u8 status = MISSION_OBJECTIVE_STATUS_HIDDEN;

    if (objective_id != 0U) {
        status = gActorState_0090[objective_id];
    }

    if (status != MISSION_OBJECTIVE_STATUS_HIDDEN) {
        item->flags_08 |= MISSION_WIDGET_FLAG_VISIBLE;
        if (status == MISSION_STATUS_COMPLETE) {
            item->icon_id_14 = MISSION_ICON_COMPLETE;
        } else {
            item->icon_id_14 = MISSION_ICON_INCOMPLETE;
        }
        SwarmAi_Update_0114(item_raw, NULL, NULL, screen_raw);
    } else {
        item->flags_08 &= ~MISSION_WIDGET_FLAG_VISIBLE;
    }
}

s32 MissionText_Get_0049(void *item_raw, void *screen_raw) {
    MissionDialogueItem *item = item_raw;
    const MissionDialogueScreen *screen = screen_raw;
    void *label_raw;

    if (screen->state_24->mission_passed_24 != 0U) {
        label_raw = kMissionTable_0537;
    } else {
        label_raw = kMissionTable_0538;
    }

    item->label_ptr_14 = label_raw;
    return 0;
}

s32 MissionText_Update_0050(void *item_raw, void *screen_raw) {
    return MissionText_UpdateObjectiveLabel(item_raw, screen_raw, 0);
}

s32 MissionText_Update_0051(void *item_raw, void *screen_raw) {
    return MissionText_UpdateObjectiveLabel(item_raw, screen_raw, 1);
}

s32 MissionText_Update_0052(void *item_raw, void *screen_raw) {
    return MissionText_UpdateObjectiveLabel(item_raw, screen_raw, 2);
}

s32 MissionText_Update_0053(void *item_raw, void *screen_raw) {
    return MissionText_UpdateObjectiveLabel(item_raw, screen_raw, 3);
}

s32 MissionText_Update_0054(void *item_raw, void *screen_raw) {
    return MissionText_UpdateObjectiveLabel(item_raw, screen_raw, 4);
}

void MissionText_Update_0055(void *item_raw, void *screen_raw) {
    MissionText_UpdateObjectiveIcon(item_raw, screen_raw, 0);
}

void MissionText_Update_0056(void *item_raw, void *screen_raw) {
    MissionText_UpdateObjectiveIcon(item_raw, screen_raw, 1);
}

void MissionText_Update_0057(void *item_raw, void *screen_raw) {
    MissionText_UpdateObjectiveIcon(item_raw, screen_raw, 2);
}

void MissionText_Update_0058(void *item_raw, void *screen_raw) {
    MissionText_UpdateObjectiveIcon(item_raw, screen_raw, 3);
}

void MissionText_Update_0059(void *item_raw, void *screen_raw) {
    MissionText_UpdateObjectiveIcon(item_raw, screen_raw, 4);
}

void MissionText_Update_0060(void *screen_raw) {
    MissionDialogueScreen *screen = screen_raw;
    MissionDialogueState *state = screen->state_24;
    void *world_raw = gWorldState_0088;
    MissionWorldCameraState *world_state = world_raw;
    s32 slot_idx;

    Camera_Update_0040((s32)(uintptr_t)gWorldState_0088);
    state->mission_index_1c = ActorFx_Dispatch_0109(state->primary_id_18);
    world_state->status_screen_active_1464 = 1;

    /*
     * Clear the 4-byte slot array rooted at kAiTable_0014 (in MIPS asm, this
     * reverse loop begins at &kAiTable_0014[3], aliased by kMissionTable_0611).
     */
    for (slot_idx = MISSION_STATUS_FLAG_SLOT_COUNT - 1; slot_idx >= 0; slot_idx--) {
        kAiTable_0014[slot_idx] = 0U;
    }
}

void MissionText_Update_0061(void *screen_raw) {
    MissionDialogueScreen *screen = screen_raw;
    MissionDialogueState *state = screen->state_24;

    state->mission_index_1c = ActorFx_Dispatch_0109(state->secondary_id_14);
}

void MissionText_Update_0062(void *screen_raw) {
    const MissionDialogueScreen *screen = screen_raw;

    Boot_Update_0016(0, screen->state_24->alloc_handle_00);
}

s32 MissionText_Update_0063(void *screen_raw) {
    /*
     * Note: in MIPS asm, this input callback receives (item, screen) in
     * ($a0, $a1) and ignores $a0; game_api.h declares a 1-arg signature
     * carrying screen.
     */
    MissionDialogueScreen *screen = screen_raw;
    MissionDialogueState *state = screen->state_24;

    if (CoreCmd_Update_0056(gActorState_0073) != 0) {
        state->mission_index_1c -= 1;
        if (state->mission_index_1c <= 0) {
            state->mission_index_1c = MISSION_INDEX_MIN;
        }
    } else if (CoreCmd_Update_0057(gActorState_0073) != 0) {
        void *render_raw = gRenderState_0108;
        const SwarmEntitySlot *entity_slot = render_raw;
        const MissionRenderSessionState *render_state = render_raw;
        void *player_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
        const MissionPlayerProgress *player = player_raw;

        if ((state->mission_index_1c < (s32)player->max_mission_587) ||
            ((render_state->unlock_flags_12c4 & MISSION_UNLOCK_ALL_FLAG) != 0U)) {
            state->mission_index_1c += 1;
            if (state->mission_index_1c > MISSION_INDEX_MAX) {
                state->mission_index_1c = MISSION_INDEX_MAX;
            }
        }
    }

    state->secondary_id_14 = ActorFx_Get_0108(state->mission_index_1c);
    return 0;
}

s32 MissionText_Get_0064(void *item_raw, void *screen_raw) {
    MissionDialogueItem *item = item_raw;
    const MissionDialogueScreen *screen = screen_raw;
    s32 mission_index = screen->state_24->mission_index_1c;

    item->label_ptr_14 = &kMissionTitleLabels[mission_index];
    return 0;
}
