/*
 * Jungle Queen boss state initialization, per-frame targeting/phase dispatch,
 * scene actor elevation, multi-part damage handling, and attack-cone selection.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/jungle_queen_boss_phases.h"

static MissionCoreJungleQueenState *MissionCore_GetJungleQueenState(void) {
    void *state_raw = gMissionState_0727;
    return state_raw;
}

static f32 MissionCore_GetFrameStep(void) {
    const void *timing_raw = kCameraTable_0008;
    const MissionCoreFrameTiming *timing = timing_raw;
    return timing->frame_step_04;
}

static u32 MissionCore_GetFrameCounter(void) {
    const void *counter_raw = kBootTable_0028;
    const MissionCoreWordSlot *counter = counter_raw;
    return counter->value;
}

static f32 MissionCore_CalcSignedYawToPoint(
    const MissionCoreQueenActor *actor,
    f32 target_x,
    f32 target_z
) {
    f32 delta_x = target_x - actor->pos_04.x;
    f32 delta_z = target_z - actor->pos_04.z;
    f32 dist = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    f32 sin_yaw;
    f32 neg_cos_yaw;
    f32 cos_angle;
    f32 angle;

    if (dist == 0.0f) {
        return 0.0f;
    }

    sin_yaw = sinf(actor->yaw_5c);
    neg_cos_yaw = -cosf(actor->yaw_5c);
    cos_angle = ((delta_x * -sin_yaw) + (delta_z * neg_cos_yaw)) / dist;

    if (cos_angle > MISSION_CORE_COS_MAX_F) {
        cos_angle = MISSION_CORE_COS_MAX_F;
    } else if (cos_angle < MISSION_CORE_COS_MIN_F) {
        cos_angle = MISSION_CORE_COS_MIN_F;
    }

    angle = Math_Calc_0059(cos_angle);
    if (((delta_x * neg_cos_yaw) + (delta_z * sin_yaw)) <= 0.0f) {
        angle = -angle;
    }

    return angle;
}

static s32 MissionCore_TryRearAttackOrSteer(
    MissionCoreQueenActor *actor,
    MissionCoreQueenAiState *ai_state,
    MissionCoreJungleQueenState *queen,
    s32 fallback_move_mode
) {
    f32 rear_yaw_err = queen->attack_yaw_err_464[2];
    f32 rear_dist_err = queen->attack_dist_err_474[2];

    if ((rear_yaw_err == 0.0f) && (rear_dist_err == 0.0f)) {
        if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
            WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_06);
        }
        return 1;
    }

    if ((queen->cooldown_state_48c == MISSION_CORE_COOLDOWN_ACTIVE) &&
        (queen->cooldown_end_488 < MissionCore_GetFrameCounter())) {
        queen->cooldown_state_48c = MISSION_CORE_COOLDOWN_CLEAR;
        return 0;
    }

    if (((rear_yaw_err == 0.0f) &&
         ((f64)rear_dist_err < MISSION_CORE_STEER_DIST_FAR_D)) ||
        ((rear_dist_err == 0.0f) &&
         ((rear_yaw_err < MISSION_CORE_STEER_YAW_WIDE_NEG_F) ||
          (rear_yaw_err > MISSION_CORE_STEER_YAW_WIDE_POS_F))) ||
        (((f64)rear_dist_err < MISSION_CORE_STEER_DIST_NEAR_D) &&
         ((rear_yaw_err < MISSION_CORE_STEER_YAW_MID_NEG_F) ||
          (rear_yaw_err > MISSION_CORE_STEER_YAW_MID_POS_F)))) {
        queen->move_mode_484 = MISSION_CORE_MOVE_MODE_2;
    } else {
        queen->move_mode_484 = fallback_move_mode;
    }

    return 0;
}

void MissionCore_Update_0096(void *queen_raw, s32 owner_addr) {
    MissionCoreJungleQueenState *queen = queen_raw;
    u32 part_idx;
    s32 table_idx;

    queen->owner_00 = owner_addr;
    for (part_idx = 0U; part_idx < MISSION_CORE_QUEEN_PART_COUNT; part_idx++) {
        queen->parts_3c[part_idx].health_00 = 0;
        RenderFx_Calc_0017(queen->parts_3c[part_idx].fx_state_04, owner_addr);
    }

    queen->parts_3c[1].health_00 = MISSION_CORE_QUEEN_CORE_HP;
    queen->parts_3c[4].health_00 = MISSION_CORE_QUEEN_CORE_HP;
    queen->parts_3c[7].health_00 = MISSION_CORE_QUEEN_CORE_HP;
    queen->parts_3c[2].health_00 = MISSION_CORE_QUEEN_WEAKPOINT_HP;
    queen->parts_3c[5].health_00 = MISSION_CORE_QUEEN_WEAKPOINT_HP;
    queen->parts_3c[3].health_00 = MISSION_CORE_QUEEN_CORE_HP;
    queen->parts_3c[6].health_00 = MISSION_CORE_QUEEN_CORE_HP;
    queen->parts_3c[8].health_00 = MISSION_CORE_QUEEN_WEAKPOINT_HP;
    queen->parts_3c[0].health_00 = MISSION_CORE_QUEEN_CORE_HP;
    queen->max_health_34 = MISSION_CORE_QUEEN_CORE_HP;
    queen->cur_health_30 = MISSION_CORE_QUEEN_CORE_HP;

    queen->sector_count_3e4 = 0;
    queen->target_yaw_3f0 = 0.0f;
    queen->nearest_sector_dist_3ec = 0.0f;

    for (table_idx = MISSION_CORE_MAX_SECTORS - 1; table_idx >= 0; table_idx--) {
        queen->sector_polys_400[table_idx] = 0U;
    }

    queen->move_mode_484 = MISSION_CORE_MOVE_MODE_4;
    queen->cooldown_state_48c = MISSION_CORE_COOLDOWN_ACTIVE;
    queen->phase_health_threshold_38 = 0;
    queen->combat_phase_504 = MISSION_CORE_PHASE_1;
    queen->active_sector_idx_3e8 = MISSION_CORE_INVALID_INDEX;
    queen->timer_508 = 0.0f;
    AnimPose_Get_0096(&queen->anchor_pos_50c, 0, (s32)sizeof(Vec3f));
    queen->phase_transition_ready_51c = 1;

    for (table_idx = MISSION_CORE_MAX_SECTORS - 1; table_idx >= 0; table_idx--) {
        queen->spawn_entries_49c[table_idx] = 0;
    }

    queen->sentinel_idx_a_490 = MISSION_CORE_INVALID_INDEX;
    queen->sentinel_idx_b_494 = MISSION_CORE_INVALID_INDEX;
    queen->sentinel_idx_c_498 = MISSION_CORE_INVALID_INDEX;
}

s32 MissionCore_Dispatch_0097(s32 actor_addr, s32 ai_state_addr) {
    /*
     * MIPS assembly returns no value (void); game_api.h declares an s32
     * return type with s32 pointer-handle arguments.
     */
    MissionCoreQueenActor *actor = (MissionCoreQueenActor *)(uintptr_t)(u32)actor_addr;
    MissionCoreQueenAiState *ai_state = (MissionCoreQueenAiState *)(uintptr_t)(u32)ai_state_addr;
    MissionCoreJungleQueenState *queen = MissionCore_GetJungleQueenState();
    Vec3f delta;
    u32 part_idx;
    s8 state_id;

    if ((ai_state->state_desc_30 != NULL) && (ai_state->state_desc_30->on_tick_08 != NULL)) {
        ai_state->state_desc_30->on_tick_08(actor, ai_state);
    }

    for (part_idx = 0U; part_idx < MISSION_CORE_QUEEN_PART_COUNT; part_idx++) {
        RenderFx_Dispatch_0006((s32)(uintptr_t)queen->parts_3c[part_idx].fx_state_04);
    }

    state_id = ai_state->state_id_34;
    if ((state_id == MISSION_CORE_AI_STATE_10) || (state_id == MISSION_CORE_AI_STATE_INACTIVE)) {
        return 0;
    }

    queen->origin_pos_18 = actor->pos_04;
    Math_Calc_0007(&delta, &ai_state->target_pos_b4, &actor->pos_04);
    queen->target_dist_04 = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));

    ai_state->slot_8c = 0U;
    ai_state->slot_84 = 0U;
    ai_state->flags_00 |= MISSION_CORE_AI_FLAG_ACTIVE_TARGET;

    WorldEvt_Update_0037(
        actor,
        ai_state,
        &queen->probe_520,
        1,
        1,
        MISSION_CORE_PROBE_RADIUS_F
    );
    AnimPose_Get_0096(&queen->anchor_pos_50c, 0, (s32)sizeof(Vec3f));

    if (queen->probe_520.target_04 != NULL) {
        queen->alt_dist_08 = queen->probe_520.dist_24;
        queen->anchor_pos_50c = queen->probe_520.target_04->pos_04;
    } else {
        void *nearest_raw;

        queen->alt_dist_08 = MISSION_CORE_DIST_NONE_F;
        nearest_raw = ActorSlot_Calc_0032(
            gRenderState_0108,
            actor->pos_04.x,
            actor->pos_04.y,
            actor->pos_04.z,
            NULL
        );
        if (nearest_raw != NULL) {
            MissionCoreQueenActor *nearest_actor = nearest_raw;

            Math_Calc_0007(&delta, &actor->pos_04, &nearest_actor->pos_04);
            queen->alt_dist_08 = sqrtf(
                (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z)
            );
            queen->anchor_pos_50c = nearest_actor->pos_04;
        }
    }

    queen->base_turn_angle_518 = MissionCore_CalcSignedYawToPoint(
        actor,
        queen->anchor_pos_50c.x,
        queen->anchor_pos_50c.z
    );

    if (((actor->flags_18c & MISSION_CORE_ACTOR_FLAG_80000) != 0U) &&
        (MISSION_CORE_FAST_TURN_DIST_F < queen->target_dist_04)) {
        queen->timer_508 = MISSION_CORE_TIMER_RESET_F;
    } else {
        f32 next_timer = queen->timer_508 - MissionCore_GetFrameStep();

        if (next_timer < MISSION_CORE_TIMER_MIN_F) {
            queen->timer_508 = 0.0f;
        } else {
            queen->timer_508 = next_timer;
        }
    }

    MissionCore_Update_0101(actor_addr, ai_state);

    switch (queen->combat_phase_504) {
        case MISSION_CORE_PHASE_1:
            if ((queen->phase_transition_ready_51c == 1) &&
                ((ai_state->part_mask_0c & MISSION_CORE_PART_MASK_TAIL_ARMOR) == 0U)) {
                queen->combat_phase_504 = MISSION_CORE_PHASE_2;
                queen->phase_health_threshold_38 =
                    (queen->max_health_34 * MISSION_CORE_PHASE2_HP_NUM) /
                    MISSION_CORE_PHASE_HP_DEN;
                WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_17);
            }
            break;

        case MISSION_CORE_PHASE_3:
            if ((ai_state->part_mask_0c & MISSION_CORE_PART_MASK_WINGS) == 0U) {
                queen->combat_phase_504 = MISSION_CORE_PHASE_4;
                queen->phase_health_threshold_38 =
                    (queen->max_health_34 * MISSION_CORE_PHASE4_HP_NUM) /
                    MISSION_CORE_PHASE_HP_DEN;
                WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_11);
            }
            break;

        case MISSION_CORE_PHASE_2:
        case MISSION_CORE_PHASE_4:
        case MISSION_CORE_PHASE_5:
        default:
            break;
    }

    return 0;
}

f32 MissionCore_Calc_0098(void) {
    /*
     * MIPS assembly returns no value (void); game_api.h declares an f32
     * return type because the loop computes the elevated Y coordinate in $f0.
     */
    void *registry_raw = gSceneRegistry;
    const MissionCoreSceneRegistry *registry = registry_raw;
    s32 actor_count = registry->actor_count_e8;
    MissionCoreQueenActor *entries = registry->actors_e0;
    s32 idx;

    for (idx = 0; idx < actor_count; idx++) {
        MissionCoreQueenActor *entry = &entries[idx];

        if ((entry->desc_14->kind_00 == MISSION_CORE_ACTOR_KIND_1) &&
            (entry->group_tag_c4 == MISSION_CORE_ELEVATE_ACTOR_TAG)) {
            entry->status_flags_e0 |= MISSION_CORE_ELEVATE_STATUS_FLAGS;
            entry->pos_04.y += MISSION_CORE_ELEVATE_DELTA_Y_F;
        }
    }

    return 0.0f;
}

void MissionCore_Update_0099(s32 actor_addr, void *ai_state_raw, void *hit_info_raw) {
    MissionCoreQueenActor *actor = (MissionCoreQueenActor *)(uintptr_t)(u32)actor_addr;
    MissionCoreQueenAiState *ai_state = ai_state_raw;
    MissionCoreHitInfo *hit_info = hit_info_raw;
    MissionCoreJungleQueenState *queen = MissionCore_GetJungleQueenState();
    s8 state_id = ai_state->state_id_34;
    s32 head_hit = 0;
    s32 health_pct;

    if ((state_id <= 0) || !((state_id < 3) || ((state_id >= 4) && (state_id < 8)))) {
        return;
    }

    if ((hit_info != NULL) && (hit_info->target_10 != NULL)) {
        u32 part_idx;

        for (part_idx = 0U; part_idx < MISSION_CORE_QUEEN_PART_COUNT; part_idx++) {
            u32 part_bit = 1U << part_idx;

            switch (queen->combat_phase_504) {
                case MISSION_CORE_PHASE_1:
                    if (((hit_info->target_10->part_mask_6c & part_bit) != 0U) &&
                        ((ai_state->part_mask_0c & MISSION_CORE_PART_MASK_TAIL_ARMOR) != 0U) &&
                        ((part_bit & MISSION_CORE_PART_MASK_PHASE1_HITS) != 0U)) {
                        s32 applied_dmg = hit_info->damage_04;

                        if (queen->parts_3c[8].health_00 < applied_dmg) {
                            applied_dmg = queen->parts_3c[8].health_00;
                        }
                        queen->parts_3c[8].health_00 -= applied_dmg;
                        queen->parts_3c[0].health_00 -= applied_dmg;

                        if (queen->parts_3c[8].health_00 <= 0) {
                            if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
                                WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_08);
                            }
                        } else {
                            RenderFx_Step_0018(
                                queen->parts_3c[part_idx].fx_state_04,
                                (s32)(uintptr_t)&gMissionState_0553
                            );
                        }
                    }
                    break;

                case MISSION_CORE_PHASE_3:
                    if (((hit_info->target_10->part_mask_6c & part_bit) != 0U) &&
                        ((ai_state->part_mask_0c & MISSION_CORE_PART_MASK_WINGS) != 0U) &&
                        ((part_bit & MISSION_CORE_PART_MASK_WINGS) != 0U)) {
                        s32 cur_part_hp = queen->parts_3c[part_idx].health_00;
                        s32 applied_dmg = hit_info->damage_04;

                        if (cur_part_hp < applied_dmg) {
                            applied_dmg = cur_part_hp;
                        }
                        queen->parts_3c[part_idx].health_00 = cur_part_hp - applied_dmg;
                        queen->parts_3c[0].health_00 -= applied_dmg;

                        if (((ai_state->part_mask_0c & MISSION_CORE_PART_MASK_WING_A) != 0U) &&
                            (queen->parts_3c[2].health_00 == 0)) {
                            if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
                                WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_09);
                            }
                        } else if (((ai_state->part_mask_0c & MISSION_CORE_PART_MASK_WING_B) != 0U) &&
                                   (queen->parts_3c[5].health_00 == 0)) {
                            if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
                                WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_0A);
                            }
                        } else {
                            RenderFx_Step_0018(
                                queen->parts_3c[part_idx].fx_state_04,
                                (s32)(uintptr_t)&gMissionState_0553
                            );
                        }
                    }
                    break;

                case MISSION_CORE_PHASE_5: {
                    u32 hit_mask = hit_info->target_10->part_mask_6c;

                    if ((hit_mask & MISSION_CORE_PART_MASK_PHASE5_BODY) != 0U) {
                        s32 applied_dmg = hit_info->damage_04;
                        s32 head_fx_param;
                        s32 body_fx_param;

                        if ((hit_mask & MISSION_CORE_PART_MASK_HEAD) != 0U) {
                            head_hit = 1;
                        }

                        if (queen->parts_3c[0].health_00 < applied_dmg) {
                            applied_dmg = queen->parts_3c[0].health_00;
                        }
                        queen->parts_3c[0].health_00 -= applied_dmg;
                        hit_info->damage_04 = 0;

                        if (head_hit == 0) {
                            head_fx_param = (s32)(uintptr_t)&gMissionState_0554;
                            body_fx_param = (s32)(uintptr_t)&gMissionState_0553;
                        } else {
                            head_fx_param = (s32)(uintptr_t)&gMissionState_0553;
                            body_fx_param = (s32)(uintptr_t)&gMissionState_0554;
                        }

                        RenderFx_Step_0018(queen->parts_3c[1].fx_state_04, head_fx_param);
                        RenderFx_Step_0018(queen->parts_3c[0].fx_state_04, body_fx_param);
                        RenderFx_Step_0018(queen->parts_3c[4].fx_state_04, body_fx_param);
                        RenderFx_Step_0018(queen->parts_3c[7].fx_state_04, body_fx_param);
                        RenderFx_Step_0018(queen->parts_3c[3].fx_state_04, body_fx_param);
                        RenderFx_Step_0018(queen->parts_3c[6].fx_state_04, body_fx_param);

                        part_idx = MISSION_CORE_QUEEN_PART_COUNT;
                    }
                    break;
                }

                default:
                    break;
            }
        }

        if (queen->combat_phase_504 != MISSION_CORE_PHASE_5) {
            queen->cur_health_30 = queen->parts_3c[0].health_00;
        } else {
            s32 core_hp = queen->parts_3c[0].health_00;

            queen->cur_health_30 = core_hp;
            queen->parts_3c[1].health_00 = core_hp;
            queen->parts_3c[3].health_00 = core_hp;
            queen->parts_3c[6].health_00 = core_hp;
            queen->parts_3c[4].health_00 = core_hp;
            queen->parts_3c[7].health_00 = core_hp;
        }

        if (queen->cur_health_30 < MISSION_CORE_QUEEN_DEATH_HP_THRESH) {
            u8 death_evt = (head_hit != 0) ? MISSION_CORE_EVT_0E : MISSION_CORE_EVT_0D;

            if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
                WorldEvt_Update_0016(actor, ai_state, death_evt);
            }
        }
    }

    health_pct = ((gMissionState_0728 >> MISSION_CORE_HP_SHIFT) * MISSION_CORE_HP_PCT_MAX) /
                 (gMissionState_0729 >> MISSION_CORE_HP_SHIFT);
    if (health_pct < 0) {
        health_pct = 0;
    } else if (health_pct > MISSION_CORE_HP_PCT_MAX) {
        health_pct = MISSION_CORE_HP_PCT_MAX;
    }

    Ai_Stub_0018(gAiState_0045, health_pct);
}

f32 MissionCore_Update_0100(void) {
    /*
     * MIPS assembly returns no value (void); game_api.h declares an f32
     * return type because the final range comparison leaves a float in $f0.
     */
    MissionCoreJungleQueenState *queen = MissionCore_GetJungleQueenState();
    f32 yaw = queen->base_turn_angle_518;
    f32 dist = queen->alt_dist_08;

    queen->attack_yaw_err_464[0] = 0.0f;
    queen->attack_yaw_err_464[1] = 0.0f;
    queen->attack_yaw_err_464[2] = 0.0f;
    queen->attack_yaw_err_464[3] = 0.0f;
    queen->attack_dist_err_474[0] = 0.0f;
    queen->attack_dist_err_474[1] = 0.0f;
    queen->attack_dist_err_474[2] = 0.0f;
    queen->attack_dist_err_474[3] = 0.0f;

    if (yaw > MISSION_CORE_PHASE1_YAW_POS_F) {
        queen->attack_yaw_err_464[0] = yaw - MISSION_CORE_PHASE1_YAW_POS_F;
    } else if (yaw < MISSION_CORE_PHASE1_YAW_NEG_F) {
        queen->attack_yaw_err_464[0] = yaw - MISSION_CORE_PHASE1_YAW_NEG_F;
    }
    if (dist > MISSION_CORE_PHASE1_DIST_MAX_F) {
        queen->attack_dist_err_474[0] = dist - MISSION_CORE_PHASE1_DIST_MAX_F;
    }

    if (yaw > MISSION_CORE_PHASE3_YAW_POS_F) {
        queen->attack_yaw_err_464[1] = yaw - MISSION_CORE_PHASE3_YAW_POS_F;
        if (((Math_Update_0056() % MISSION_CORE_RNG_MOD) & 1) != 0) {
            queen->attack_yaw_err_464[1] += MISSION_CORE_PHASE3_YAW_POS_F;
        }
    } else if (yaw < MISSION_CORE_PHASE3_YAW_NEG_F) {
        queen->attack_yaw_err_464[1] = yaw - MISSION_CORE_PHASE3_YAW_NEG_F;
    }
    if (dist > MISSION_CORE_PHASE3_DIST_MAX_F) {
        queen->attack_dist_err_474[1] = dist - MISSION_CORE_PHASE3_DIST_MAX_F;
    }

    if (yaw >= 0.0f) {
        if (yaw < MISSION_CORE_REAR_YAW_POS_F) {
            queen->attack_yaw_err_464[2] = MISSION_CORE_REAR_YAW_POS_F - yaw;
        }
    } else if (yaw > MISSION_CORE_REAR_YAW_NEG_F) {
        queen->attack_yaw_err_464[2] = yaw - MISSION_CORE_REAR_YAW_NEG_F;
    }
    if (dist > MISSION_CORE_REAR_DIST_MAX_F) {
        queen->attack_dist_err_474[2] = dist - MISSION_CORE_REAR_DIST_MAX_F;
    }

    if (yaw > MISSION_CORE_RANGED_YAW_POS_F) {
        queen->attack_yaw_err_464[3] = yaw - MISSION_CORE_RANGED_YAW_POS_F;
    } else if (yaw < MISSION_CORE_RANGED_YAW_NEG_F) {
        queen->attack_yaw_err_464[3] = yaw - MISSION_CORE_RANGED_YAW_NEG_F;
    }
    if (dist <= MISSION_CORE_RANGED_DIST_MIN_F) {
        queen->attack_dist_err_474[3] = dist - MISSION_CORE_RANGED_DIST_MIN_F;
    }

    return 0.0f;
}

s32 MissionCore_Update_0101(s32 actor_addr, void *ai_state_raw) {
    MissionCoreQueenActor *actor = (MissionCoreQueenActor *)(uintptr_t)(u32)actor_addr;
    MissionCoreQueenAiState *ai_state = ai_state_raw;
    MissionCoreJungleQueenState *queen = MissionCore_GetJungleQueenState();
    s8 state_id = ai_state->state_id_34;
    s32 roll;

    if ((state_id <= 0) || !((state_id < 3) || ((state_id >= 0xB) && (state_id < 0xD)))) {
        return 0;
    }

    (void)MissionCore_Update_0100();
    queen->move_mode_484 = MISSION_CORE_MOVE_MODE_4;

    switch (queen->combat_phase_504) {
        case MISSION_CORE_PHASE_1:
            roll = Math_Update_0056() % MISSION_CORE_RNG_MOD;
            if (((roll % MISSION_CORE_PHASE1_RANGED_DIV) == 0) &&
                (queen->attack_yaw_err_464[3] == 0.0f) &&
                (queen->attack_dist_err_474[3] == 0.0f)) {
                if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
                    WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_07);
                }
                return 1;
            }

            if ((queen->attack_yaw_err_464[0] == 0.0f) &&
                (queen->attack_dist_err_474[0] == 0.0f)) {
                if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
                    WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_04);
                }
                return 1;
            }

            return MissionCore_TryRearAttackOrSteer(
                actor,
                ai_state,
                queen,
                MISSION_CORE_MOVE_MODE_0
            );

        case MISSION_CORE_PHASE_3:
            roll = Math_Update_0056() % MISSION_CORE_RNG_MOD;
            if (((roll & MISSION_CORE_PHASE3_RANGED_MASK) == 0) &&
                (queen->attack_yaw_err_464[3] == 0.0f) &&
                (queen->attack_dist_err_474[3] == 0.0f)) {
                if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
                    WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_07);
                }
                return 1;
            }

            if ((queen->attack_yaw_err_464[1] == 0.0f) &&
                (queen->attack_dist_err_474[1] == 0.0f)) {
                if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
                    WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_05);
                }
                return 1;
            }

            return MissionCore_TryRearAttackOrSteer(
                actor,
                ai_state,
                queen,
                MISSION_CORE_MOVE_MODE_0
            );

        case MISSION_CORE_PHASE_5:
            roll = Math_Update_0056() % MISSION_CORE_RNG_MOD;
            if (((roll % MISSION_CORE_PHASE5_RANGED_DIV) == 0) &&
                (queen->attack_yaw_err_464[3] == 0.0f) &&
                (queen->attack_dist_err_474[3] == 0.0f)) {
                if ((ai_state->flags_00 & MISSION_CORE_AI_FLAG_BUSY) == 0U) {
                    WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_07);
                }
                return 1;
            }

            return MissionCore_TryRearAttackOrSteer(
                actor,
                ai_state,
                queen,
                MISSION_CORE_MOVE_MODE_4
            );

        default:
            return 0;
    }
}
