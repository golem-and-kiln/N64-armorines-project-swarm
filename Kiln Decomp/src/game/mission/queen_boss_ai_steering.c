/*
 * Queen boss AI steering, distance-based state transitions, attack-chance rolls,
 * animation part-mask stepping, and actor initialization callbacks.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/queen_boss_ai_steering.h"

static const char kQueenBossName[] = "Queen";

static MissionBossState *MissionCore_GetBossState(void) {
    void *raw_state = gMissionState_0718;
    return raw_state;
}

static const MissionCoreAnimPartStep *MissionCore_GetAnimPartTable(void) {
    const void *raw_table = kAnimTable_0015;
    return raw_table;
}

static u32 MissionCore_GetWorldMode(void) {
    const void *raw_world = gWorldState_0094;
    const MissionCoreWordSlot *world_slot = raw_world;
    return world_slot->value;
}

static s32 MissionCore_FloatToBits(f32 value) {
    union {
        f32 as_float;
        s32 as_bits;
    } conv;

    conv.as_float = value;
    return conv.as_bits;
}

static s32 MissionCore_ShouldTriggerRangedAttack(const MissionBossState *boss_state,
                                                 const MissionCoreAiState *ai_state) {
    f32 turn_angle = boss_state->turn_angle_180;
    f32 abs_turn_angle = (turn_angle < 0.0f) ? -turn_angle : turn_angle;

    if (abs_turn_angle <= MISSION_CORE_TURN_RATE_5_DEG_F) {
        if ((boss_state->target_dist_24 < MISSION_CORE_MAX_ATTACK_DIST_F) &&
            (MISSION_CORE_MIN_ATTACK_DIST_F < boss_state->target_dist_24)) {
            s32 rand_roll = Math_Update_0056() % MISSION_CORE_CHANCE_MOD;
            s32 chance_threshold = (s32)ai_state->aggression_d0 / MISSION_CORE_CHANCE_DIV;

            if (rand_roll < chance_threshold) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

void MissionCore_Update_0009(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;
    MissionBossState *boss_state = MissionCore_GetBossState();
    const MissionCoreActor *target_actor = boss_state->target_actor_178;
    Vec3f target_pos;
    f32 desired_angle;
    s32 steered_to_target = FALSE;

    if (target_actor == NULL) {
        return;
    }

    target_pos = target_actor->pos_04;

    if (ai_state->state_id_34 != MISSION_CORE_STATE_14) {
        if ((boss_state->phase_mode_194 == 0) &&
            (boss_state->turn_timer_5c < MISSION_CORE_TURN_TIMER_THRESHOLD_F)) {
            desired_angle = MissionCore_Update_0004(
                actor_raw,
                ai_state_raw,
                target_pos.x,
                MissionCore_FloatToBits(target_pos.y),
                target_pos.z
            );
            steered_to_target = TRUE;
        } else if ((boss_state->target_active_174 != 0) &&
                   (boss_state->turn_timer_5c < MISSION_CORE_TURN_TIMER_THRESHOLD_F) &&
                   (boss_state->target_dist_24 < MISSION_CORE_TRACK_MAX_DIST_F)) {
            if (boss_state->range_20 < MISSION_CORE_PURSUIT_RANGE_LIMIT_F) {
                desired_angle = MissionCore_Update_0004(
                    actor_raw,
                    ai_state_raw,
                    target_pos.x,
                    MissionCore_FloatToBits(target_pos.y),
                    target_pos.z
                );
                steered_to_target = TRUE;
            } else {
                boss_state->turn_timer_5c = MISSION_CORE_STUCK_TIMER_RESET_F;
            }
        }
    }

    if (!steered_to_target) {
        desired_angle = MissionCore_Update_0004(
            actor_raw,
            ai_state_raw,
            ai_state->waypoint_pos_b4.x,
            MissionCore_FloatToBits(ai_state->waypoint_pos_b4.y),
            ai_state->waypoint_pos_b4.z
        );
        boss_state->flags_04 |= MISSION_CORE_BOSS_FLAG_WAYPOINT;
    }

    WorldEvt_Update_0031(
        actor_raw,
        ai_state_raw,
        MISSION_CORE_TURN_RATE_10_DEG_F,
        desired_angle
    );
}

void MissionCore_Update_0010(void *actor_raw, void *ai_state_raw) {
    const MissionCoreActor *actor = actor_raw;
    const MissionCoreAiState *ai_state = ai_state_raw;
    MissionBossState *boss_state = MissionCore_GetBossState();

    MissionCore_Update_0009(actor_raw, ai_state_raw);

    if (boss_state->target_dist_24 < MISSION_CORE_MIN_ATTACK_DIST_F) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_13);
        return;
    }

    if (boss_state->target_active_174 != 0) {
        if (boss_state->target_dist_24 < MISSION_CORE_CLOSE_ENGAGE_DIST_F) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_12);
            return;
        }
        if (boss_state->target_dist_24 <= MISSION_CORE_MAX_ATTACK_DIST_F) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_03);
            return;
        }
    }

    MissionCore_Update_0008(actor_raw, ai_state_raw, boss_state->target_actor_178, 0);

    if (ai_state->phase_ready_cf != 0) {
        Vec3f delta;
        f32 move_dist;

        boss_state->prev_pos_4c = boss_state->target_pos_34;
        Math_Calc_0007(&delta, &boss_state->cur_pos_40, &boss_state->prev_pos_4c);
        move_dist = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
        boss_state->move_dist_58 = move_dist;

        if ((move_dist < MISSION_CORE_STUCK_DIST_THRESHOLD_F) &&
            ((ai_state->flags_3c & MISSION_CORE_AI_FLAG_BLOCKED) != 0U)) {
            boss_state->turn_timer_5c = MISSION_CORE_STUCK_TIMER_RESET_F;
        }

        boss_state->cur_pos_40 = actor->pos_04;
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_04);
    }
}

void MissionCore_Update_0011(void *actor_raw, void *ai_state_raw) {
    const MissionCoreActor *actor = actor_raw;
    MissionCoreAiState *ai_state = ai_state_raw;
    MissionBossState *boss_state = MissionCore_GetBossState();
    const MissionCoreAnimPartStep *anim_table = MissionCore_GetAnimPartTable();
    s32 step_index;

    if ((boss_state->target_active_174 != 0) &&
        (boss_state->turn_timer_5c < MISSION_CORE_TURN_TIMER_THRESHOLD_F)) {
        WorldEvt_Update_0031(
            actor_raw,
            ai_state_raw,
            MISSION_CORE_TURN_RATE_5_DEG_F,
            boss_state->turn_angle_180
        );
    }

    step_index = boss_state->anim_step_190;
    if ((f32)anim_table[step_index].end_frame_04 <= actor->anim_frame_e4) {
        boss_state->anim_step_190 = step_index + 1;
    }

    if (ai_state->phase_ready_cf != 0) {
        ai_state->part_mask_0c &= ~MISSION_CORE_ANIM_PART_CLEAR_MASK;
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_03);
    } else {
        u32 step_mask = anim_table[boss_state->anim_step_190].part_mask_08;

        ai_state->part_mask_0c =
            (ai_state->part_mask_0c & ~MISSION_CORE_ANIM_PART_CLEAR_MASK) | step_mask;
    }

    boss_state->anim_part_frame_198 += 1U;
}

void MissionCore_Update_0012(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;
    const MissionBossState *boss_state = MissionCore_GetBossState();

    if (MissionCore_ShouldTriggerRangedAttack(boss_state, ai_state)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_05);
        return;
    }

    if ((boss_state->target_active_174 != 0) &&
        (boss_state->turn_timer_5c < MISSION_CORE_TURN_TIMER_THRESHOLD_F)) {
        WorldEvt_Update_0031(
            actor_raw,
            ai_state_raw,
            MISSION_CORE_TURN_RATE_10_DEG_F,
            boss_state->turn_angle_180
        );
    }

    if ((MissionCore_Update_0008(actor_raw, ai_state_raw, boss_state->target_actor_178, 0) == 0) &&
        (MISSION_CORE_STATE_TIMEOUT_F < ai_state->state_timer_40)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_03);
    }
}

void MissionCore_Update_0013(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;
    const MissionBossState *boss_state = MissionCore_GetBossState();

    if (boss_state->turn_timer_5c > 0.0f) {
        if (MissionCore_ShouldTriggerRangedAttack(boss_state, ai_state)) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_05);
            return;
        }
    } else if (MissionCore_Update_0008(
                   actor_raw,
                   ai_state_raw,
                   boss_state->target_actor_178,
                   0
               ) != 0) {
        return;
    }

    if (((boss_state->target_active_174 == 1) &&
         (MISSION_CORE_RETREAT_DIST_F < boss_state->target_dist_24)) ||
        (ai_state->phase_ready_cf != 0)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_03);
    }
}

void MissionCore_Update_0014(void *actor_raw, void *ai_state_raw) {
    const MissionCoreActor *actor = actor_raw;
    MissionCoreAiState *ai_state = ai_state_raw;
    s32 aggression = MISSION_CORE_AGGRESSION_DEFAULT;
    void *slot_actor;

    gActorState_0077 = MISSION_CORE_ACTOR_TYPE_QUEEN;
    ai_state->state_table_2c = &gMissionState_0548;
    ai_state->callback_100 = MissionCore_Update_0007;
    ai_state->callback_108 = MissionCore_Update_0006;
    ai_state->callback_118 = PlayerWep_Update_0005;

    if (MissionCore_GetWorldMode() == MISSION_CORE_WORLD_MODE_HARD) {
        aggression = MISSION_CORE_AGGRESSION_HARD;
    }
    if (aggression >= MISSION_CORE_AGGRESSION_LIMIT) {
        aggression = MISSION_CORE_AGGRESSION_MAX;
    }
    if (aggression < 0) {
        aggression = 0;
    }

    ai_state->callback_104 = MissionCore_Update_0039;
    ai_state->aggression_d0 = (u8)aggression;
    ai_state->part_mask_0c = MISSION_CORE_INIT_PART_MASK;

    slot_actor = ActorSlot_Calc_0032(
        gRenderState_0108,
        actor->pos_04.x,
        actor->pos_04.y,
        actor->pos_04.z,
        NULL
    );
    if (slot_actor != NULL) {
        ai_state->slot_ptr_8c = slot_actor;
        ai_state->slot_ptr_84 = slot_actor;
        ai_state->state_flags_00 |= MISSION_CORE_STATE_FLAG_SLOT_A;
        ai_state->state_flags_00 |= MISSION_CORE_STATE_FLAG_SLOT_B;
    }

    WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_00);
}

void MissionCore_Update_0015(void *actor_raw, void *ai_state_raw) {
    MissionCore_Update_0005(gMissionState_0718, (s32)(uintptr_t)actor_raw, ai_state_raw);
    WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_01);
}

void MissionCore_Stub_0016(void) {
}

void MissionCore_Update_0017(void *actor_raw, void *ai_state_raw) {
    if (CoreCmd_Update_0021() != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_04);
        Ai_Update_0016(
            gAiState_0045,
            (s32)(uintptr_t)actor_raw,
            (s32)(uintptr_t)kQueenBossName
        );
    }
}

void MissionCore_Update_0018(void) {
    SwarmAi_Update_0080(MISSION_CORE_SWARM_AI_TRIGGER_ID);
}

void MissionCore_Update_0019(void *actor_raw, void *ai_state_raw) {
    if (CoreCmd_Update_0021() != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_02);
    }
}

void MissionCore_Update_0020(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;
    MissionBossState *boss_state = MissionCore_GetBossState();

    if ((boss_state->phase_mode_194 == 1) &&
        (MISSION_CORE_PURSUIT_RANGE_LIMIT_F < boss_state->range_20)) {
        boss_state->turn_timer_5c = MISSION_CORE_STUCK_TIMER_RESET_F;
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_04);
        return;
    }

    if (boss_state->target_dist_24 < MISSION_CORE_MIN_ATTACK_DIST_F) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_13);
        return;
    }

    if ((boss_state->target_active_174 != 0) &&
        (boss_state->turn_timer_5c < MISSION_CORE_TURN_TIMER_THRESHOLD_F)) {
        WorldEvt_Update_0031(
            actor_raw,
            ai_state_raw,
            MISSION_CORE_TURN_RATE_5_DEG_F,
            boss_state->turn_angle_180
        );

        if (boss_state->target_dist_24 < MISSION_CORE_MID_ENGAGE_DIST_F) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_11);
            return;
        }
        if (MISSION_CORE_MAX_ATTACK_DIST_F < boss_state->target_dist_24) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_04);
            return;
        }
        if ((MissionCore_Update_0008(actor_raw, ai_state_raw, boss_state->target_actor_178, 0) == 0) &&
            (ai_state->phase_ready_cf != 0)) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_03);
        }
    } else {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_04);
    }
}

void MissionCore_Get_0021(void *actor_raw) {
    const MissionCoreActor *actor = actor_raw;
    MissionBossState *boss_state = MissionCore_GetBossState();

    boss_state->cur_pos_40 = actor->pos_04;
    boss_state->prev_pos_4c = actor->pos_04;
}

void MissionCore_Stub_0022(void) {
}

void MissionCore_Update_0023(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;
    const MissionBossState *boss_state = MissionCore_GetBossState();

    if (boss_state->target_active_174 != 0) {
        s8 state_id;

        WorldEvt_Update_0031(
            actor_raw,
            ai_state_raw,
            MISSION_CORE_TURN_RATE_5_DEG_F,
            boss_state->turn_angle_180
        );

        state_id = ai_state->state_id_34;
        if ((state_id >= MISSION_CORE_STATE_05) && (state_id < MISSION_CORE_STATE_07)) {
            if ((boss_state->target_dist_24 < MISSION_CORE_MIN_ATTACK_DIST_F) ||
                (MISSION_CORE_MAX_ATTACK_DIST_F < boss_state->target_dist_24)) {
                WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_04);
            }
        }
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_03);
    }
}

void MissionCore_Get_0024(void *ai_state_raw) {
    /*
     * In MIPS asm this state-entry callback receives (actor, ai_state) in
     * ($a0, $a1) and only uses $a1; game_api.h declares a 1-arg signature
     * with no direct callers in the binary.
     */
    MissionCoreAiState *ai_state = ai_state_raw;
    MissionBossState *boss_state = MissionCore_GetBossState();
    const MissionCoreAnimPartStep *anim_table = MissionCore_GetAnimPartTable();

    boss_state->anim_step_190 = 0;
    boss_state->anim_part_frame_198 = 0U;
    ai_state->part_mask_0c =
        (ai_state->part_mask_0c & ~MISSION_CORE_ANIM_PART_CLEAR_MASK) |
        anim_table[0].part_mask_08;
}
