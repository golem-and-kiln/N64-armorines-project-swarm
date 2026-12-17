/*
 * Boss mission AI state callbacks, phase-tier and attack-slot selectors,
 * active actor tag counting, and multi-group boss mesh rendering.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/boss_phase_tier_selectors.h"

static void MissionCore_UpdateTimedAction(
    void *actor_raw,
    void *ai_state_raw,
    u32 action_flag,
    s32 anim_tag
) {
    const MissionCoreActor *actor = actor_raw;
    MissionCoreAiState *ai_state = ai_state_raw;

    if (((ai_state->action_flags_0c & action_flag) == 0U) &&
        (actor->anim_id_e8 == RenderMesh_Update_0021(actor_raw, anim_tag, -1)) &&
        (MISSION_CORE_ANIM_FRAME_5 <= actor->anim_frame_e4)) {
        ai_state->action_flags_0c |= action_flag;
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
    }
}

void MissionCore_Update_0080(void *actor_raw, void *ai_state_raw) {
    MissionCore_UpdateTimedAction(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_ACTION_FLAG_400,
        MISSION_CORE_ANIM_TAG_560D
    );
}

s32 MissionCore_Get_0081(void) {
    /*
     * Assembly returns no value (void); game_api.h declares an s32 return
     * type because the function holds &gMissionState_0725 in $v0.
     */
    void *boss_raw = gMissionState_0725;
    MissionCoreBossState *boss_state = boss_raw;

    boss_state->attack_slots_90[1].flags_00 &= ~MISSION_CORE_SLOT_FLAG_BUSY;
    return 0;
}

void MissionCore_Update_0082(void *actor_raw, void *ai_state_raw) {
    MissionCore_UpdateTimedAction(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_ACTION_FLAG_800,
        MISSION_CORE_ANIM_TAG_560E
    );
}

s32 MissionCore_Get_0083(void) {
    /*
     * Assembly returns no value (void); game_api.h declares an s32 return
     * type because the function holds &gMissionState_0725 in $v0.
     */
    void *boss_raw = gMissionState_0725;
    MissionCoreBossState *boss_state = boss_raw;

    boss_state->attack_slots_90[2].flags_00 &= ~MISSION_CORE_SLOT_FLAG_BUSY;
    return 0;
}

void MissionCore_Update_0084(void *actor_raw, void *ai_state_raw) {
    MissionCore_UpdateTimedAction(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_ACTION_FLAG_1000,
        MISSION_CORE_ANIM_TAG_560F
    );
}

void MissionCore_Update_0085(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * forwards both to WorldEvt_Update_0016($a0, $a1, 3); game_api.h declares
     * a 1-arg signature carrying ai_state with no direct callers in the binary.
     */
    const MissionCoreAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(NULL, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
    }
}

void MissionCore_Update_0086(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * forwards both to WorldEvt_Update_0016($a0, $a1, 3); game_api.h declares
     * a 1-arg signature carrying ai_state with no direct callers in the binary.
     */
    const MissionCoreAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(NULL, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
    }
}

void MissionCore_Step_0087(void) {
    gMissionState_0726 = 0;
}

void MissionCore_Update_0088(void *actor_raw, void *ai_state_raw) {
    const MissionCoreActor *actor = actor_raw;
    const MissionCoreAiState *ai_state = ai_state_raw;
    void *boss_raw = gMissionState_0725;
    MissionCoreBossState *boss_state = boss_raw;
    s16 expected_anim = RenderMesh_Update_0021(actor_raw, MISSION_CORE_ANIM_TAG_5612, -1);

    if ((actor->anim_id_e8 == expected_anim) &&
        (MISSION_CORE_ANIM_FRAME_8 <= actor->anim_frame_e4) &&
        (boss_state->spawn_triggered_e8 == 0)) {
        /*
         * MIPS asm also loads boss_state->spawn_arg_d8 into $a1 before calling
         * MissionCore_Update_0056, which ignores $a1 and consumes $a0 and $a2
         * (spawn_param_670), matching game_api.h's 2-arg declaration.
         */
        boss_state->spawn_triggered_e8 = 1;
        MissionCore_Update_0056(actor_raw, boss_state->spawn_param_670);
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
    }
}

void MissionCore_Update_0089(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;
    const void *boss_raw = gMissionState_0725;
    const MissionCoreBossState *boss_state = boss_raw;

    WorldEvt_Update_0031(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_TURN_ANGLE_STEP_F,
        boss_state->turn_rate_50
    );

    if (boss_state->target_dist_110 < MISSION_CORE_CLOSE_DIST_F) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_14);
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_13);
    }
}

void MissionCore_Update_0090(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * ignores $a0; game_api.h declares a 1-arg signature carrying ai_state.
     */
    MissionCoreAiState *ai_state = ai_state_raw;

    ai_state->timer_108 = 0;
    gMissionState_0787 = MISSION_CORE_ALERT_STATE_2;
    SwarmAi_Update_0080(MISSION_CORE_SWARM_AI_ID_99);
}

void MissionCore_Update_0091(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1),
     * clears ai_state->slot_100, and forwards actor ($a0) to
     * PlayerWep_Update_0022; game_api.h declares a 1-arg signature with no
     * direct callers in the binary.
     */
    MissionCoreAiState *ai_state = ai_state_raw;

    ai_state->slot_100 = 0;
    PlayerWep_Update_0022(NULL);
}

void MissionCore_Get_0092(void *ai_state_raw) {
    /*
     * In MIPS asm this function receives (actor, ai_state) in ($a0, $a1) and
     * ignores $a0; game_api.h declares a 1-arg signature carrying ai_state.
     */
    const MissionCoreAiState *ai_state = ai_state_raw;
    void *boss_raw = gMissionState_0725;
    MissionCoreBossState *boss_state = boss_raw;
    u8 progress = ai_state->progress_d0;

    boss_state->phase_tier_11c = MISSION_CORE_PHASE_TIER_1;
    if (progress >= MISSION_CORE_TIER_THRESHOLD_3) {
        boss_state->phase_tier_11c = MISSION_CORE_PHASE_TIER_3;
        return;
    }

    if (progress >= MISSION_CORE_TIER_THRESHOLD_2) {
        boss_state->phase_tier_11c = MISSION_CORE_PHASE_TIER_2;
    }
}

s32 MissionCore_Update_0093(void) {
    const void *boss_raw = gMissionState_0725;
    const MissionCoreBossState *boss_state = boss_raw;
    s32 candidates[MISSION_CORE_ATTACK_SLOT_COUNT];
    s32 count = 0;
    s32 selected = MISSION_CORE_EVT_RETURN_IDLE;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < MISSION_CORE_ATTACK_SLOT_COUNT; slot_idx++) {
        u32 slot_flags = boss_state->attack_slots_90[slot_idx].flags_00;

        candidates[count] = -1;
        if (((slot_flags & MISSION_CORE_SLOT_FLAG_ACTIVE) != 0U) &&
            ((slot_flags & MISSION_CORE_SLOT_FLAG_BUSY) == 0U)) {
            candidates[count] = boss_state->attack_slots_90[slot_idx].event_id_14;
            count++;
        }
    }

    if (count != 0) {
        selected = candidates[Math_Update_0056() % count];
    }
    return selected;
}

s32 MissionCore_Get_0094(s32 target_tag) {
    const void *list_raw = gRenderState_0102;
    const MissionCoreRenderList *render_list = list_raw;
    s32 count = render_list->count;
    s32 match_count = 0;
    s32 idx;

    for (idx = 0; idx < count; idx++) {
        const MissionCoreActor *entry = render_list->entries[idx];

        if ((entry->desc_14->kind_00 == MISSION_CORE_ACTOR_KIND_1) &&
            ((s32)entry->group_tag_c4 == target_tag)) {
            match_count++;
        }
    }

    return match_count;
}

void MissionCore_Update_0095(void *actor_raw, s32 pose_param, void *render_desc_raw) {
    MissionCoreActor *actor = actor_raw;
    MissionCoreRenderDesc *render_desc = render_desc_raw;
    void *boss_raw = gMissionState_0725;
    MissionCoreBossState *boss_state = boss_raw;
    void *frame_idx_raw = kBootTable_0027;
    const MissionCoreIntSlot *frame_buf_idx = frame_idx_raw;
    void *fog_mode_raw = kBootTable_0018;
    MissionCoreWordSlot *fog_mode = fog_mode_raw;
    u32 group_mask = boss_state->root_actor_00->group_mask_15c;
    s32 group_idx;

    (void)pose_param;

    for (group_idx = 0; group_idx < MISSION_CORE_PART_GROUP_COUNT; group_idx++) {
        if ((group_mask & (1U << (u32)group_idx)) != 0U) {
            render_desc->group_idx_18 = group_idx;
            render_desc->shadow_group_idx_1c = group_idx;

            RenderMesh_Update_0035(actor_raw, NULL, render_desc_raw);
            RenderFx_Calc_0019(boss_state->part_blends_120[group_idx].blend_params_04);
            RenderFx_Calc_0007();

            CoreCtx_Update_0004(
                render_desc->model_handle_0c,
                actor->mtx_addr_a4,
                1,
                (s32)(uintptr_t)&actor->frame_lights_120[frame_buf_idx->value],
                NULL,
                group_idx,
                (s32)actor->anim_state_161
            );

            fog_mode->value = 0U;
        }
    }
}
