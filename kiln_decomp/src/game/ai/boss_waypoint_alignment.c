/*
 * Swarm AI state machine callbacks for heading alignment, waypoint selection,
 * floor-sector snapping, and mission state event transitions.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/boss_waypoint_alignment.h"

f32 SwarmAi_Calc_0017(void) {
    /*
     * Split floating-point preload prologue preceding SwarmAi_Update_0018 in the
     * original binary (loads gAiFloat_0061 and 0.0f before falling through).
     */
    return 0.0f;
}

void SwarmAi_Update_0018(void *actor_raw, void *ai_state_raw) {
    const SwarmAiState *ai_state = ai_state_raw;
    f32 heading_delta = gAiFloat_0061;
    f32 abs_delta = (heading_delta < 0.0f) ? -heading_delta : heading_delta;

    if (abs_delta < SWARM_AI_ANGLE_THRESHOLD_F) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_01);
    }

    if ((ai_state->phase_ready_cf != 0) &&
        ((ai_state->state_flags_00 & SWARM_AI_STATE_FLAG_20) == 0U)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_0C);
    }
}

void SwarmAi_Update_0019(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * ignores $a0; game_api.h declares a 1-arg signature carrying ai_state.
     */
    SwarmAiState *ai_state = ai_state_raw;

    ai_state->timer_108 = 0;
    ai_state->state_flags_00 |= SWARM_AI_STATE_FLAG_20;
    Ai_Stub_0020(gAiState_0045);
}

void SwarmAi_Update_0020(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * ignores $a0; game_api.h declares a 1-arg signature carrying ai_state.
     */
    const SwarmAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        void *slot_raw = gRenderState_0108;
        const SwarmEntitySlot *slot = slot_raw;

        gAiState_0066 = SWARM_AI_STATE_0066_VAL_2;
        ActorState_Update_0010(
            SwarmEntitySlot_GetFirstEntity(slot),
            SWARM_AI_ACTOR_STATE_ID_C1C,
            2,
            0
        );
    }
}

void SwarmAi_Update_0021(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * ignores $a0; game_api.h declares a 1-arg signature carrying ai_state.
     */
    const SwarmAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        void *slot_raw = gRenderState_0108;
        const SwarmEntitySlot *slot = slot_raw;

        gAiState_0066 = SWARM_AI_STATE_0066_VAL_2;
        ActorState_Update_0010(
            SwarmEntitySlot_GetFirstEntity(slot),
            SWARM_AI_ACTOR_STATE_ID_C1C,
            2,
            0
        );
    }
}

void SwarmAi_Stub_0022(void) {
}

void SwarmAi_Update_0023(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * forwards both to WorldEvt_Update_0016($a0, $a1, 0x17); game_api.h declares
     * a 1-arg signature with no direct callers in the binary.
     */
    const SwarmAiState *ai_state = ai_state_raw;

    if ((ai_state->phase_ready_cf != 0) &&
        ((ai_state->state_flags_00 & SWARM_AI_STATE_FLAG_20) == 0U)) {
        WorldEvt_Update_0016(NULL, ai_state_raw, SWARM_AI_EVT_17);
    }
}

void SwarmAi_Stub_0024(void) {
}

s32 SwarmAi_Update_0025(void) {
    /*
     * Assembly forwards caller ($a0, $a1) to WorldEvt_Update_0016($a0, $a1, 0x12)
     * with no return value; game_api.h declares s32(void) with no direct callers.
     */
    void *scene_raw = gSceneRegistry;
    const SwarmAiIntSlot *scene_mode = scene_raw;
    void *world_raw = gWorldState_0098;
    const SwarmAiIntSlot *world_flag = world_raw;

    if ((scene_mode->value == SWARM_AI_SCENE_MODE_4) && (world_flag->value == 0)) {
        WorldEvt_Update_0016(NULL, NULL, SWARM_AI_EVT_12);
    }
    return 0;
}

void SwarmAi_Update_0026(void *actor_raw) {
    const SwarmAiActor *actor = actor_raw;
    void *nav_table_raw = gMissionState_0727;
    SwarmAiNavTable *nav_table = nav_table_raw;
    void *target_state_raw = gAiState_0058;
    SwarmAiTargetState *target_state = target_state_raw;
    s32 selected_idx;
    const SwarmAiNavTriangle *tri;
    const Vec3f *vertex_a;
    const Vec3f *vertex_b;
    const Vec3f *vertex_c;
    f32 center_x;
    f32 center_z;
    f32 delta_x;
    f32 delta_z;
    f32 dist_xz;
    f32 target_yaw;

    target_state->target_yaw_00 = 0.0f;
    nav_table->best_dist_3ec = SWARM_AI_MAX_DIST_SENTINEL_F;

    selected_idx = Math_Update_0056() % gAiState_0055;
    tri = nav_table->entries[selected_idx];
    vertex_a = tri->vertex_a;
    vertex_b = tri->vertex_b;
    vertex_c = tri->vertex_c;

    center_x = (vertex_a->x + vertex_b->x + vertex_c->x) * SWARM_AI_ONE_THIRD_F;
    center_z = (vertex_a->z + vertex_b->z + vertex_c->z) * SWARM_AI_ONE_THIRD_F;

    delta_x = actor->pos.x - center_x;
    delta_z = actor->pos.z - center_z;
    dist_xz = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    target_yaw = WorldEvt_Update_0039(actor_raw, center_x, 0.0f, center_z);

    gAiState_0056 = selected_idx;
    gAiState_0057 = dist_xz;
    target_state->target_x_04 = center_x;
    gAiState_0060 = center_z;
    target_state->target_yaw_00 = target_yaw;
    gAiState_0059 = 0;
}

void SwarmAi_Update_0027(void *actor_raw, void *ai_state_raw) {
    SwarmAiActor *actor = actor_raw;
    const SwarmAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        Vec3f sample_pos;

        actor->status_flags_e0 |= SWARM_AI_ACTOR_FLAG_10000;
        sample_pos = actor->pos;
        actor->floor_sector_10 = WorldGrid_Update_0018(gSceneRegistry, &sample_pos);

        if ((ai_state->state_flags_00 & SWARM_AI_STATE_FLAG_20) == 0U) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_01);
        }
    }
}

void SwarmAi_Update_0028(void) {
    /*
     * Assembly forwards caller $a0 directly to MissionCore_Update_0104($a0);
     * game_api.h declares (void) with no direct callers in the binary.
     */
    MissionCore_Update_0104(NULL);
}

void SwarmAi_Get_0029(void *actor_raw) {
    SwarmAiActor *actor = actor_raw;

    actor->status_flags_e0 &= ~SWARM_AI_ACTOR_FLAG_10000;
}

void SwarmAi_Update_0030(void *actor_raw, void *ai_state_raw) {
    SwarmAiActor *actor = actor_raw;
    const SwarmAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        Vec3f sample_pos;
        s32 sector_handle;

        actor->status_flags_e0 |= SWARM_AI_ACTOR_FLAG_10000;
        sample_pos = actor->pos;
        sector_handle = WorldGrid_Update_0018(gSceneRegistry, &sample_pos);
        actor->floor_sector_10 = sector_handle;

        if (sector_handle != 0) {
            SwarmAiFloorSector *sector = (SwarmAiFloorSector *)(uintptr_t)(u32)sector_handle;

            sample_pos.y = ActorFx_Update_0027(sector, sample_pos.x, sample_pos.z);
            RenderMesh_Update_0025(actor_raw, &sample_pos);
        }

        if ((ai_state->state_flags_00 & SWARM_AI_STATE_FLAG_20) == 0U) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_01);
        }
    }
}

void SwarmAi_Stub_0031(void) {
}

void SwarmAi_Get_0032(void *actor_raw) {
    SwarmAiActor *actor = actor_raw;

    actor->status_flags_e0 &= ~SWARM_AI_ACTOR_FLAG_10000;
}
