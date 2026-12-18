/*
 * Mission map cursor interpolation, stage launch transition, objective label
 * binding callbacks, widget text reset, and second-player co-op drop-in polling.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/mission_map_cursor_launch.h"

/* Screen-space map cursor targets indexed by mission_index_1c (0..20). */
static const MissionMapCoord kMissionMapTargetCoords[MISSION_MAP_COORD_COUNT] = {
    {   0U,   0U },
    { 250U,  30U },
    { 251U,  30U },
    { 251U,  31U },
    { 252U,  31U },
    {  88U,  98U },
    {  88U,  99U },
    {  89U,  98U },
    {  25U,  70U },
    {  24U,  70U },
    {  24U,  71U },
    {  25U,  71U },
    { 189U,  68U },
    { 188U,  69U },
    { 188U,  68U },
    { 189U,  69U },
    { 318U, 144U },
    { 318U, 144U },
    { 318U, 144U },
    { 318U, 144U },
    { 318U, 144U }
};

static s32 MissionText_StepCursorCoord(
    s16 *coord_out,
    s32 *last_frame_out,
    u16 target_coord) {
    void *counter_raw = kBootTable_0028;
    const MissionMapWordSlot *frame_counter = counter_raw;
    s16 current_coord;
    u32 delta;

    if (*last_frame_out == frame_counter->value) {
        *coord_out = (s16)target_coord;
        return 0;
    }

    current_coord = *coord_out;
    *last_frame_out = frame_counter->value;
    if ((s32)current_coord != (s32)target_coord) {
        delta = (u32)((s32)target_coord - (s32)current_coord);
        if (((f32)delta * MISSION_MAP_CURSOR_SCALE) >= MISSION_MAP_CURSOR_MIN_STEP) {
            *coord_out = (s16)((u16)current_coord + (u16)(delta >> 3));
        } else if ((f32)delta >= 0.0f) {
            *coord_out = (s16)(s32)((f32)current_coord + MISSION_MAP_CURSOR_MIN_STEP);
        } else {
            *coord_out = (s16)(s32)((f32)current_coord - MISSION_MAP_CURSOR_MIN_STEP);
        }
    }

    return 1;
}

static u8 MissionText_GetSlotMissionId(const MissionMapScreen *screen) {
    const MissionMapState *state = screen->state_24;
    s32 table_index = (state->mission_index_1c * MISSION_GROUP_SLOT_STRIDE) +
                      state->slot_index_04;

    return kMissionTable_0683[table_index];
}

void MissionText_Update_0065(void *item_raw, void *screen_raw) {
    /*
     * Note: in MIPS asm, this draw callback receives (item, draw_arg1,
     * draw_arg2, screen) in ($a0..$a3), reads screen->state_24 from $a3, and
     * forwards ($a0..$a3) untouched to SwarmAi_Update_0114; game_api.h declares
     * a 2-arg signature carrying (item, screen).
     */
    MissionMapWidget *item = item_raw;
    const MissionMapScreen *screen = screen_raw;
    const MissionMapState *state = screen->state_24;
    u16 target_y = kMissionMapTargetCoords[state->mission_index_1c].y;

    if (MissionText_StepCursorCoord(&item->pos_y_0e, &gMissionState_0782, target_y) != 0) {
        SwarmAi_Update_0114(item_raw, NULL, NULL, screen_raw);
    }
}

void MissionText_Update_0066(void *item_raw, void *screen_raw) {
    /*
     * Note: in MIPS asm, this draw callback receives (item, draw_arg1,
     * draw_arg2, screen) in ($a0..$a3), reads screen->state_24 from $a3, and
     * forwards ($a0..$a3) untouched to SwarmAi_Update_0114; game_api.h declares
     * a 2-arg signature carrying (item, screen).
     */
    MissionMapWidget *item = item_raw;
    const MissionMapScreen *screen = screen_raw;
    const MissionMapState *state = screen->state_24;
    u16 target_x = kMissionMapTargetCoords[state->mission_index_1c].x;

    if (MissionText_StepCursorCoord(&item->pos_x_0c, &gMissionState_0783, target_x) != 0) {
        SwarmAi_Update_0114(item_raw, NULL, NULL, screen_raw);
    }
}

s32 MissionText_Update_0067(void *screen_raw, s32 menu_stack_addr) {
    /*
     * Note: in MIPS asm, this menu callback receives (menu_item, screen,
     * menu_stack) in ($a0, $a1, $a2) and ignores $a0; game_api.h declares a
     * 2-arg signature carrying (screen, menu_stack).
     */
    const MissionMapScreen *screen = screen_raw;
    const MissionMapState *state = screen->state_24;
    s32 need_reload = 0;

    MissionText_Get_0113();

    if (state->secondary_id_14 != gActorState_0077) {
        if (SwarmContext_GetActiveMode() == 0U) {
            need_reload = 1;
        } else {
            void *config_raw = gEngineConfig;
            const MissionEngineConfigView *engine_cfg = config_raw;

            if (engine_cfg->active_level_id_bc != state->secondary_id_14) {
                need_reload = 1;
            }
        }
    }

    if (need_reload != 0) {
        void *list_raw = gAnimState_0048;
        const MissionMapPlayerListHead *player_list = list_raw;
        MissionMapPlayer *player = player_list->first_player_00;

        while (player != NULL) {
            player->stage_kills_584 = 0;
            player = player->next_d10;
        }

        gActorState_0082 &= ~MISSION_STAGE_FLAG_BIT_0;
        LevelLoad_Update_0034(gSceneRegistry);
        LevelLoad_Update_0033(gSceneRegistry);
        gMissionState_0692 = state->secondary_id_14;
        Anim_Update_0028(gSceneRegistry);
    }

    if ((state->mission_index_1c == MISSION_INDEX_LOAD_A) ||
        (state->mission_index_1c == MISSION_INDEX_LOAD_B)) {
        gActorState_0082 |= MISSION_STAGE_FLAG_BIT_0;
        LevelLoad_Update_0060(gRenderState_0108);
    }

    if (state->mission_index_1c == MISSION_INDEX_ENTITY_MODE) {
        void *slot_raw = gRenderState_0108;
        const SwarmEntitySlot *entity_slot = slot_raw;
        void *entity_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
        MissionMapPlayer *first_player = entity_raw;

        if (first_player != NULL) {
            first_player->mission_mode_59a = MISSION_ENTITY_MODE_VALUE;
        }
    }

    {
        void *next_screen_raw = MissionText_Update_0038(
            menu_stack_addr,
            (s32)(uintptr_t)&gMissionState_0607,
            (s32)(uintptr_t)screen->player_ctx_1c,
            (s32)(uintptr_t)screen->ctrl_ctx_20,
            state->primary_id_18,
            state->secondary_id_14);
        MissionMapScreen *next_screen = next_screen_raw;

        next_screen->state_24->slot_index_04 = 0;
    }
    return 1;
}

void MissionText_Update_0068(void *screen_raw) {
    MissionMapScreen *screen = screen_raw;
    MissionMapState *state = screen->state_24;
    void *ai_flag_raw = gAiState_0053;
    MissionMapWordSlot *ai_flag = ai_flag_raw;
    s32 slot_idx;

    state->mission_index_1c = ActorFx_Dispatch_0109(state->secondary_id_14);
    ai_flag->value = 1;

    /*
     * Clear the 4-byte flag array rooted at kAiTable_0014 (in MIPS asm, this
     * reverse loop starts at &kAiTable_0014[3], aliased by kMissionTable_0611).
     */
    for (slot_idx = MISSION_MAP_FLAG_SLOT_COUNT - 1; slot_idx >= 0; slot_idx--) {
        kAiTable_0014[slot_idx] = 0U;
    }
}

void MissionText_Update_0069(void *screen_raw) {
    const MissionMapScreen *screen = screen_raw;

    Boot_Update_0016(0, screen->state_24->alloc_handle_00);
}

s32 MissionText_Update_0070(void *item_raw, void *screen_raw) {
    MissionMapWidget *item = item_raw;
    const MissionMapScreen *screen = screen_raw;
    s32 label_addr = MissionText_Get_0104(MissionText_GetSlotMissionId(screen));

    item->label_ptr_14 = (MissionTextLabel *)(uintptr_t)(u32)label_addr;
    return 0;
}

s32 MissionText_Update_0071(void *item_raw, void *screen_raw) {
    MissionMapWidget *item = item_raw;
    const MissionMapScreen *screen = screen_raw;
    s32 label_addr = MissionText_Get_0105(MissionText_GetSlotMissionId(screen));

    item->label_ptr_14 = (MissionTextLabel *)(uintptr_t)(u32)label_addr;
    return 0;
}

s32 MissionText_Update_0072(void *item_raw, void *screen_raw) {
    MissionMapWidget *item = item_raw;
    const MissionMapScreen *screen = screen_raw;
    s32 label_addr = MissionText_Get_0106(MissionText_GetSlotMissionId(screen));

    item->label_ptr_14 = (MissionTextLabel *)(uintptr_t)(u32)label_addr;
    return 0;
}

s32 MissionText_Update_0073(void *item_raw, void *screen_raw) {
    MissionMapWidget *item = item_raw;
    const MissionMapScreen *screen = screen_raw;
    s32 label_addr = MissionText_Get_0107(MissionText_GetSlotMissionId(screen));

    item->label_ptr_14 = (MissionTextLabel *)(uintptr_t)(u32)label_addr;
    return 0;
}

s32 MissionText_Update_0074(void *item_raw, void *screen_raw) {
    MissionMapWidget *item = item_raw;
    const MissionMapScreen *screen = screen_raw;
    s32 label_addr = MissionText_Get_0108(MissionText_GetSlotMissionId(screen));

    item->label_ptr_14 = (MissionTextLabel *)(uintptr_t)(u32)label_addr;
    return 0;
}

s32 MissionText_Update_0075(void *item_raw, void *screen_raw) {
    MissionMapWidget *item = item_raw;
    const MissionMapScreen *screen = screen_raw;
    s32 label_addr = MissionText_Get_0109(MissionText_GetSlotMissionId(screen));

    item->label_ptr_14 = (MissionTextLabel *)(uintptr_t)(u32)label_addr;
    return 0;
}

s32 MissionText_Update_0076(void *item_raw, void *screen_raw) {
    MissionMapWidget *item = item_raw;
    const MissionMapScreen *screen = screen_raw;
    s32 label_addr = MissionText_Get_0110(MissionText_GetSlotMissionId(screen));

    item->label_ptr_14 = (MissionTextLabel *)(uintptr_t)(u32)label_addr;
    return 0;
}

s32 MissionText_Get_0077(s32 item_addr, s32 screen_addr) {
    MissionMapWidget *item = (MissionMapWidget *)(uintptr_t)(u32)item_addr;
    const MissionMapScreen *screen = (MissionMapScreen *)(uintptr_t)(u32)screen_addr;
    void *label_ptr;

    switch ((u32)screen->state_24->slot_index_04) {
        case 0U:
            label_ptr = kMissionTable_0539;
            break;
        case 1U:
            label_ptr = kMissionTable_0540;
            break;
        case 2U:
            label_ptr = kMissionTable_0541;
            break;
        case 3U:
            label_ptr = kMissionTable_0542;
            break;
        case 4U:
            label_ptr = kMissionTable_0543;
            break;
        default:
            label_ptr = kActorTable_0003;
            break;
    }

    item->label_ptr_14 = label_ptr;
    return 0;
}

void MissionText_Get_0078(void *widgets_raw) {
    MissionMapWidget *widgets = widgets_raw;
    s32 widget_idx;

    widgets[2].label_ptr_14 = kMissionTable_0153;
    widgets[3].label_ptr_14 = kMissionTable_0138;
    for (widget_idx = 4; widget_idx <= 8; widget_idx++) {
        widgets[widget_idx].label_ptr_14 = kActorTable_0003;
    }
}

s32 MissionText_Update_0079(void) {
    void *slot_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = slot_raw;
    void *first_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
    MissionMapPlayer *first_player = first_raw;
    MissionMapPlayer *second_player = first_player->next_d10;
    void *controllers_raw = &gActorState_0074;
    const MissionControllerPort *controllers = controllers_raw;
    s32 port_idx;

    for (port_idx = 0; port_idx < MISSION_CONTROLLER_PORT_COUNT; port_idx++) {
        if (((controllers[port_idx].buttons_b0 & MISSION_JOIN_INPUT_MASK) != 0U) &&
            (ActorSlot_Get_0048(gRenderState_0108, (s8)port_idx) == 0)) {
            LevelLoad_Update_0062(
                second_player,
                port_idx,
                (s32)(uintptr_t)second_player->profile_570);
            second_player->active_flag_7f4 = 1;
            LevelLoad_Update_0058(second_player, 1);
            second_player->profile_570->variant_32 = 1;
            second_player->spawn_state_568 = MISSION_COOP_SPAWN_STATE;

            if (ActorSlot_Get_0046(gRenderState_0108) != 0) {
                void *head_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
                const MissionMapPlayer *player_one = head_raw;
                s32 p1_port = player_one->port_index_56c;
                s32 p2_port = player_one->next_d10->port_index_56c;
                void *coop_flag_raw = kCoreTable_0013;
                MissionMapWordSlot *coop_flag = coop_flag_raw;
                void *p1_slot_raw = kCoreTable_0014;
                MissionMapWordSlot *p1_slot = p1_slot_raw;
                void *p2_slot_raw = kCoreTable_0015;
                MissionMapWordSlot *p2_slot = p2_slot_raw;

                coop_flag->value = 1;
                p1_slot->value = p1_port;
                p2_slot->value = p2_port;
                ActorSlot_Update_0021(gRenderState_0108);
                ActorSlot_Get_0041(gRenderState_0108);
            }

            return 1;
        }
    }

    return 0;
}

void MissionText_Update_0080(void *screen_raw) {
    const MissionMapScreen *screen = screen_raw;

    Boot_Update_0016(0, screen->state_24->alloc_handle_00);
}
