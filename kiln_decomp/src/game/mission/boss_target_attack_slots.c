/*
 * Boss mission AI state callbacks for target facing, attack-slot selection,
 * part-attack hit checks, goal steering, trigger handoff, and cooldown reset.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/boss_target_attack_slots.h"

static void MissionCore_UpdatePartAttack(
    void *actor_raw,
    void *ai_state_raw,
    s32 slot_idx,
    u32 primary_flag,
    u32 secondary_flag,
    u32 action_flag
) {
    MissionCoreActor *actor = actor_raw;
    MissionCoreAiState *ai_state = ai_state_raw;
    void *boss_raw = gMissionState_0725;
    MissionCoreBossState *boss_state = boss_raw;
    MissionCoreAttackSlot *slot = &boss_state->attack_slots_90[slot_idx];
    const MissionCorePartSlot *part_slot =
        &boss_state->part_slots_120[MISSION_CORE_PART_SLOT_BASE_IDX + slot_idx];
    s16 expected_anim = RenderMesh_Update_0021(actor_raw, MISSION_CORE_ANIM_TAG_560C, -1);

    if ((actor->anim_id_e8 == expected_anim) &&
        (actor->anim_frame_e4 < MISSION_CORE_ANIM_FRAME_8) &&
        ((slot->flags_00 & MISSION_CORE_SLOT_FLAG_ACTIVE) != 0U)) {
        actor->part_flags_2a4 |= primary_flag | secondary_flag;
    } else {
        actor->part_flags_2a4 &= ~primary_flag;
    }

    if (actor->anim_id_e8 == expected_anim) {
        if ((MISSION_CORE_ANIM_FRAME_8 <= actor->anim_frame_e4) &&
            ((slot->flags_00 & MISSION_CORE_SLOT_FLAG_ACTIVE) != 0U)) {
            if (part_slot->hp_00 <= 0) {
                s32 next_progress = (s32)ai_state->progress_d0 + MISSION_CORE_PROGRESS_STEP;

                actor->part_flags_2a4 |= secondary_flag;
                slot->flags_00 &= ~MISSION_CORE_SLOT_FLAG_ACTIVE;
                if (next_progress < MISSION_CORE_PROGRESS_LIMIT) {
                    ai_state->progress_d0 = (u8)next_progress;
                } else {
                    ai_state->progress_d0 = MISSION_CORE_PROGRESS_MAX;
                }
            }
            slot->flags_00 |= MISSION_CORE_SLOT_FLAG_BUSY;
            ai_state->action_flags_0c &= ~action_flag;
        }

        if (MISSION_CORE_ANIM_FRAME_18 < actor->anim_frame_e4) {
            actor->part_flags_2a4 &= ~secondary_flag;
        }
    }

    if (ai_state->phase_ready_cf != 0) {
        actor->part_flags_2a4 &= ~(primary_flag | secondary_flag);
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
    }
}

static void MissionCore_TransitionToNextAttack(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, (u8)MissionCore_Update_0065());
    }
}

void MissionCore_Update_0064(void *actor_raw, void *ai_state_raw) {
    MissionCoreActor *actor = actor_raw;
    const MissionCoreAiState *ai_state = ai_state_raw;
    const void *boss_raw = gMissionState_0725;
    const MissionCoreBossState *boss_state = boss_raw;
    f32 turn_angle;

    if (boss_state->target_visible_10c == 1) {
        turn_angle = boss_state->target_yaw_0c;
    } else {
        void *target_raw = ActorSlot_Calc_0032(
            gRenderState_0108,
            actor->pos.x,
            actor->pos.y,
            actor->pos.z,
            NULL
        );

        if (target_raw == NULL) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
            return;
        }
        {
            MissionCoreActor *target = target_raw;
            Vec3f delta;

            Math_Calc_0007(&delta, &actor->pos, &target->pos);
            turn_angle = Math_Update_0005(&delta) + MISSION_CORE_PI_F;
        }
    }

    if (boss_state->target_visible_10c == 0) {
        f32 abs_angle = (turn_angle < 0.0f) ? -turn_angle : turn_angle;

        if (abs_angle <= MISSION_CORE_ALIGN_TOL_3_DEG_F) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
            return;
        }
    }

    if (boss_state->target_visible_10c == 1) {
        f32 locked_yaw = boss_state->target_yaw_0c;
        f32 abs_locked = (locked_yaw < 0.0f) ? -locked_yaw : locked_yaw;

        if (abs_locked <= MISSION_CORE_ALIGN_TOL_3_DEG_F) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
            return;
        }
    }

    WorldEvt_Update_0031(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_TURN_RATE_4_DEG_F,
        turn_angle
    );

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_5);
    }
}

s32 MissionCore_Update_0065(void) {
    void *boss_raw = gMissionState_0725;
    MissionCoreBossState *boss_state = boss_raw;
    s32 candidates[MISSION_CORE_ATTACK_SLOT_COUNT];
    s32 count = 0;
    s32 selected = MISSION_CORE_EVT_RETURN_IDLE;
    s32 slot_idx;

    if (boss_state->phase_tier_11c < 2) {
        boss_state->phase_tier_11c = 0;
        return MISSION_CORE_EVT_RETURN_IDLE;
    }

    boss_state->phase_tier_11c -= 1;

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

void MissionCore_Update_0066(void *actor_raw, void *ai_state_raw) {
    MissionCore_UpdatePartAttack(
        actor_raw,
        ai_state_raw,
        0,
        MISSION_CORE_PART_FLAG_200000,
        MISSION_CORE_PART_FLAG_20000,
        MISSION_CORE_ACTION_FLAG_400
    );
}

void MissionCore_Update_0067(void *actor_raw, void *ai_state_raw) {
    MissionCore_UpdatePartAttack(
        actor_raw,
        ai_state_raw,
        1,
        MISSION_CORE_PART_FLAG_100000,
        MISSION_CORE_PART_FLAG_80000,
        MISSION_CORE_ACTION_FLAG_800
    );
}

void MissionCore_Update_0068(void *actor_raw, void *ai_state_raw) {
    MissionCore_UpdatePartAttack(
        actor_raw,
        ai_state_raw,
        2,
        MISSION_CORE_PART_FLAG_400000,
        MISSION_CORE_PART_FLAG_40000,
        MISSION_CORE_ACTION_FLAG_1000
    );
}

void MissionCore_Update_0069(void *actor_raw, void *ai_state_raw) {
    const MissionCoreActor *actor = actor_raw;
    const MissionCoreAiState *ai_state = ai_state_raw;
    const void *boss_raw = gMissionState_0725;
    const MissionCoreBossState *boss_state = boss_raw;
    Vec3f goal_pos = ai_state->goal_pos_a4;
    f32 delta_x = goal_pos.x - actor->pos.x;
    f32 delta_z = goal_pos.z - actor->pos.z;
    f32 horiz_dist = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    f32 turn_angle = 0.0f;

    if (horiz_dist != 0.0f) {
        f32 sin_yaw = sinf(actor->yaw_5c);
        f32 neg_cos_yaw = -cosf(actor->yaw_5c);
        f32 dot = ((delta_x * -sin_yaw) + (delta_z * neg_cos_yaw)) / horiz_dist;
        f32 angle;

        if (dot > 1.0f) {
            dot = 1.0f;
        } else if (dot < -1.0f) {
            dot = -1.0f;
        }

        angle = Math_Calc_0059(dot);
        if (!(((delta_x * neg_cos_yaw) + (delta_z * sin_yaw)) > 0.0f)) {
            angle = -angle;
        }
        turn_angle = angle;
    }

    WorldEvt_Update_0031(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_TURN_RATE_2_DEG_F,
        turn_angle
    );

    if (turn_angle <= MISSION_CORE_ALIGN_TOL_6_DEG_F) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_13);
    }

    if (boss_state->target_dist_110 < MISSION_CORE_CLOSE_DIST_F) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_14);
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_12);
    }
}

void MissionCore_Update_0070(s32 root_actor_ref, s32 unused_param) {
    /*
     * MIPS asm forwards unused_param into $a2 before calling
     * MissionCore_Update_0057, which ignores $a2 and consumes only
     * (&gMissionState_0725, root_actor_ref), matching game_api.h.
     */
    (void)unused_param;
    MissionCore_Update_0057(gMissionState_0725, root_actor_ref);
}

void MissionCore_Update_0071(void) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1) and
     * forwards both untouched to WorldEvt_Update_0016($a0, $a1, 1); game_api.h
     * declares a 0-arg signature with no direct callers in the binary.
     */
    WorldEvt_Update_0016(NULL, NULL, MISSION_CORE_EVT_1);
}

void MissionCore_Stub_0072(void) {
}

void MissionCore_Update_0073(void) {
    SwarmAi_Update_0080(MISSION_CORE_SWARM_AI_ID_98);
}

void MissionCore_Update_0074(void *actor_raw, void *ai_state_raw) {
    MissionCoreActor *actor = actor_raw;
    void *boss_raw = gMissionState_0725;
    MissionCoreBossState *boss_state = boss_raw;

    if (CoreCmd_Update_0021() != 0) {
        boss_state->aux_actor_a_668->flags_e0 &= ~MISSION_CORE_ACTOR_FLAG_2000;
        boss_state->aux_actor_b_66c->flags_e0 |= MISSION_CORE_ACTOR_FLAG_2000;
        actor->flags_e0 |= MISSION_CORE_ACTOR_FLAG_10002000 | MISSION_CORE_ACTOR_FLAG_10000;
        /*
         * MIPS asm retains 0x10002000 in $a2 as a scratch value; Ai_Stub_0018
         * consumes only ($a0, $a1), matching game_api.h.
         */
        Ai_Stub_0018(gAiState_0045, MISSION_CORE_AI_VALUE_64);
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
    }
}

void MissionCore_Update_0075(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;
    const void *boss_raw = gMissionState_0725;
    const MissionCoreBossState *boss_state = boss_raw;

    if (boss_state->target_visible_10c != 0) {
        WorldEvt_Update_0031(
            actor_raw,
            ai_state_raw,
            MISSION_CORE_TURN_RATE_4_DEG_F,
            boss_state->target_yaw_0c
        );
    } else {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
    }

    if (!(boss_state->ref_dist_118 < boss_state->target_dist_110) &&
        !(boss_state->target_dist_110 < MISSION_CORE_FAR_DIST_F)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_RETURN_IDLE);
    }
}

void MissionCore_Update_0076(void *actor_raw, void *ai_state_raw) {
    MissionCore_TransitionToNextAttack(actor_raw, ai_state_raw);
}

void MissionCore_Update_0077(void *actor_raw, void *ai_state_raw) {
    MissionCore_TransitionToNextAttack(actor_raw, ai_state_raw);
}

void MissionCore_Update_0078(void *actor_raw, void *ai_state_raw) {
    MissionCore_TransitionToNextAttack(actor_raw, ai_state_raw);
}

s32 MissionCore_Get_0079(void) {
    /*
     * Assembly returns no value (void); game_api.h declares an s32 return
     * type because the function holds &gMissionState_0725 in $v0.
     */
    void *boss_raw = gMissionState_0725;
    MissionCoreBossState *boss_state = boss_raw;

    boss_state->attack_slots_90[0].flags_00 &= ~MISSION_CORE_SLOT_FLAG_BUSY;
    return 0;
}
