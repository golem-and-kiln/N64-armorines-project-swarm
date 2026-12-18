/*
 * Boss mission state-machine callbacks, turn/movement tracking, secondary actor
 * synchronization, and multi-part mesh rendering for the mission core module.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/boss_state_secondary_sync.h"

static MissionBossState *MissionCore_GetBossState(void) {
    void *raw_state = gMissionState_0718;
    return raw_state;
}

static MissionCoreActor *MissionCore_GetSecondaryActor(void) {
    return (MissionCoreActor *)(uintptr_t)gMissionState_0722;
}

static u32 MissionCore_GetFrameBufIndex(void) {
    const void *raw_slot = kBootTable_0027;
    const MissionCoreWordSlot *slot = raw_slot;
    return slot->value;
}

static void MissionCore_ResetFogMode(void) {
    void *raw_slot = kBootTable_0018;
    MissionCoreWordSlot *slot = raw_slot;
    slot->value = 0U;
}

void MissionCore_Update_0025(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        s32 rand_val = Math_Update_0056();

        gMissionState_0721 = (rand_val % MISSION_CORE_COOLDOWN_MOD) + MISSION_CORE_COOLDOWN_BASE;
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_09);
    }
}

void MissionCore_Update_0026(void *actor_raw, void *ai_state_raw) {
    const MissionCoreActor *actor = actor_raw;
    const MissionCoreAiState *ai_state = ai_state_raw;
    MissionBossState *boss_state = MissionCore_GetBossState();

    MissionCore_Update_0009(actor_raw, ai_state_raw);

    if (boss_state->target_active_174 != 0) {
        if (boss_state->attack_cooldown_19c > 0) {
            boss_state->attack_cooldown_19c -= 1;
        }
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_0A);
    }

    if (ai_state->phase_ready_cf != 0) {
        Vec3f delta;
        f32 move_dist;

        boss_state->prev_pos_4c = boss_state->target_pos_34;
        Math_Calc_0007(&delta, &boss_state->cur_pos_40, &boss_state->prev_pos_4c);
        move_dist = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
        boss_state->move_dist_58 = move_dist;

        if ((move_dist < MISSION_CORE_STUCK_DIST_THRESHOLD) &&
            ((ai_state->flags_3c & MISSION_CORE_AI_FLAG_BLOCKED) != 0U)) {
            boss_state->turn_timer_5c = MISSION_CORE_STUCK_TIMER_RESET;
        }

        boss_state->cur_pos_40 = actor->pos_04;
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_09);
    }
}

void MissionCore_Update_0027(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;
    const MissionBossState *boss_state = MissionCore_GetBossState();

    if ((boss_state->target_active_174 != 0) &&
        (boss_state->turn_timer_5c < MISSION_CORE_TURN_TIMER_THRESHOLD)) {
        WorldEvt_Update_0031(
            actor_raw,
            ai_state_raw,
            MISSION_CORE_TURN_RATE_RAD,
            boss_state->turn_angle_180
        );
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_03);
    }
}

void MissionCore_Update_0028(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * forwards both to WorldEvt_Update_0016($a0, $a1, 3); game_api.h declares
     * a 1-arg signature with no direct callers in the binary.
     */
    const MissionCoreAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(NULL, ai_state_raw, MISSION_CORE_EVT_03);
    }
}

void MissionCore_Update_0029(void *actor_raw, void *ai_state_raw) {
    const MissionCoreActor *actor = actor_raw;
    MissionCoreAiState *ai_state = ai_state_raw;
    MissionBossState *boss_state = MissionCore_GetBossState();
    s16 anim_match = RenderMesh_Update_0021(actor_raw, MISSION_CORE_ANIM_LOOKUP_ID, -1);

    if ((actor->anim_id_e8 == anim_match) &&
        (MISSION_CORE_ANIM_FRAME_THRESHOLD <= actor->anim_frame_e4)) {
        boss_state->phase_mode_194 = 0;
        ai_state->part_mask_0c =
            (ai_state->part_mask_0c & ~MISSION_CORE_PART_MASK_CLEAR_BITS) |
            MISSION_CORE_PART_MASK_ALT_BIT;
    }

    if (ai_state->phase_ready_cf != 0) {
        boss_state->phase_mode_194 = 0;
        ai_state->part_mask_0c =
            (ai_state->part_mask_0c & ~MISSION_CORE_PART_MASK_CLEAR_BITS) |
            MISSION_CORE_PART_MASK_ALT_BIT;
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_03);
    }
}

void MissionCore_Update_0030(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;
    const MissionBossState *boss_state = MissionCore_GetBossState();

    if ((boss_state->target_active_174 != 0) &&
        (boss_state->turn_timer_5c < MISSION_CORE_TURN_TIMER_THRESHOLD)) {
        WorldEvt_Update_0031(
            actor_raw,
            ai_state_raw,
            MISSION_CORE_TURN_RATE_RAD,
            boss_state->turn_angle_180
        );
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_03);
    }
}

void MissionCore_Stub_0031(void) {
}

void MissionCore_Update_0032(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;
    const MissionBossState *boss_state = MissionCore_GetBossState();
    s32 rand_val = Math_Update_0056();

    if ((rand_val % MISSION_CORE_CHANCE_MOD) <
        ((s32)ai_state->aggression_d0 / MISSION_CORE_CHANCE_DIV)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_05);
    }

    if ((boss_state->target_active_174 != 0) &&
        (boss_state->turn_timer_5c < MISSION_CORE_TURN_TIMER_THRESHOLD)) {
        WorldEvt_Update_0031(
            actor_raw,
            ai_state_raw,
            MISSION_CORE_TURN_RATE_RAD,
            boss_state->turn_angle_180
        );
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_03);
    }
}

void MissionCore_Stub_0033(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * ignores $a0; game_api.h declares a 1-arg signature carrying ai_state.
     */
    MissionCoreAiState *ai_state = ai_state_raw;

    ai_state->callback_108 = 0U;
}

void MissionCore_Update_0034(void *actor_raw, void *ai_state_raw) {
    MissionCore_Update_0009(actor_raw, ai_state_raw);

    if (gMissionFloat_0719 < MISSION_CORE_RANGE_THRESHOLD) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_15);
    }
}

s32 MissionCore_Update_0035(void) {
    MissionCoreActor *secondary_actor = MissionCore_GetSecondaryActor();

    secondary_actor->status_flags_e0 |= MISSION_CORE_ACTOR_FLAG_ACTIVE;
    return (s32)(uintptr_t)WorldEvt_Update_0016(
        secondary_actor,
        &secondary_actor->ai_state_150,
        MISSION_CORE_EVT_01
    );
}

s32 MissionCore_Update_0036(void) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * forwards both to WorldEvt_Update_0016($a0, $a1, 0x16) with void return;
     * game_api.h declares s32(void) with no direct callers in the binary.
     */
    const MissionCoreActor *secondary_actor = MissionCore_GetSecondaryActor();

    if (secondary_actor->ai_state_150.state_id_34 == MISSION_CORE_SECONDARY_STATE_READY) {
        WorldEvt_Update_0016(NULL, NULL, MISSION_CORE_EVT_16);
    }
    return 0;
}

void MissionCore_Update_0037(void) {
    MissionBossState *boss_state = MissionCore_GetBossState();

    boss_state->slot_60 = 0;
    gMissionState_0786 = MISSION_CORE_GLOBAL_PHASE_2;
    boss_state->flags_04 |= MISSION_CORE_BOSS_FLAG_PHASE_END;
    SwarmAi_Update_0080(MISSION_CORE_SWARM_AI_TRIGGER_ID);
}

void MissionCore_Update_0038(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1),
     * clears ai_state->callback_100, and calls PlayerWep_Update_0022($a0);
     * game_api.h declares a 1-arg signature with no direct callers in the binary.
     */
    MissionCoreAiState *ai_state = ai_state_raw;

    ai_state->callback_100 = 0U;
    PlayerWep_Update_0022(NULL);
}

void MissionCore_Update_0039(void *actor_raw, s32 pose_addr, void *render_desc_raw) {
    MissionCoreActor *actor = actor_raw;
    MissionCorePoseStub *pose_ptr = (MissionCorePoseStub *)(uintptr_t)(u32)pose_addr;
    MissionCoreRenderDesc *render_desc = render_desc_raw;
    MissionBossState *boss_state = MissionCore_GetBossState();
    u32 part_mask = boss_state->owner_00->ai_state_150.part_mask_0c;
    u32 part_idx;

    for (part_idx = 0U; part_idx < MISSION_CORE_PART_COUNT; part_idx++) {
        if ((part_mask & (1U << part_idx)) != 0U) {
            u32 frame_idx;

            render_desc->group_idx_18 = (s32)part_idx;
            render_desc->shadow_group_idx_1c = (s32)part_idx;
            RenderMesh_Update_0035(actor_raw, pose_ptr, render_desc_raw);
            RenderFx_Calc_0019(boss_state->parts_1a0[part_idx].fx_state_04);
            RenderFx_Calc_0007();

            frame_idx = MissionCore_GetFrameBufIndex();
            CoreCtx_Update_0004(
                render_desc->model_handle_0c,
                actor->mtx_addr_a4,
                1,
                (s32)(uintptr_t)&actor->frame_lights_120[frame_idx],
                NULL,
                (s32)part_idx,
                (s32)actor->ai_state_150.anim_state_11
            );
            MissionCore_ResetFogMode();
        }
    }
}

void MissionCore_Get_0040(void *actor_raw) {
    const MissionCoreActor *actor = actor_raw;
    MissionBossState *boss_state = MissionCore_GetBossState();

    boss_state->cur_pos_40 = actor->pos_04;
    boss_state->prev_pos_4c = actor->pos_04;
}
