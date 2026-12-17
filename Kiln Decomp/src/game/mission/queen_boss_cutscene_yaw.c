/*
 * Queen boss cutscene part rendering, obstacle-avoiding yaw steering,
 * boss initialization, multi-part damage handling, per-frame AI update, and attack selection.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/queen_boss_cutscene_yaw.h"

static MissionP1AnimRenderState *MissionCoreP1_GetAnimRenderState(void) {
    void *raw_state = gAnimState_0049;
    return raw_state;
}

static MissionP1BossState *MissionCoreP1_GetBossState(void) {
    void *raw_state = gMissionState_0718;
    return raw_state;
}

static f32 MissionCoreP1_GetFrameDeltaTime(void) {
    const void *raw_timing = kCameraTable_0008;
    const MissionP1FrameTiming *timing = raw_timing;
    return timing->delta_time_04;
}

static u32 MissionCoreP1_GetFrameBufIndex(void) {
    const void *raw_index = kBootTable_0027;
    const MissionP1WordSlot *slot = raw_index;
    return slot->value;
}

static void MissionCoreP1_ResetFogMode(void) {
    void *raw_fog = kBootTable_0018;
    MissionP1WordSlot *slot = raw_fog;
    slot->value = 0U;
}

static u32 MissionCoreP1_GetWorldMode(void) {
    const void *raw_world = gWorldState_0094;
    const MissionP1WordSlot *slot = raw_world;
    return slot->value;
}

static f32 MissionCoreP1_BitsToFloat(s32 raw_bits) {
    union {
        s32 as_bits;
        f32 as_float;
    } conv;

    conv.as_bits = raw_bits;
    return conv.as_float;
}

static f32 MissionCoreP1_CalcYawDelta(const MissionP1Actor *actor, f32 target_x, f32 target_z) {
    f32 dx = target_x - actor->pos_04.x;
    f32 dz = target_z - actor->pos_04.z;
    f32 planar_dist = sqrtf((dx * dx) + (dz * dz));
    f32 sin_yaw;
    f32 neg_cos_yaw;
    f32 cos_dot;
    f32 yaw_delta;

    if (planar_dist == 0.0f) {
        return 0.0f;
    }

    sin_yaw = sinf(actor->yaw_5c);
    neg_cos_yaw = -cosf(actor->yaw_5c);
    cos_dot = ((dx * -sin_yaw) + (dz * neg_cos_yaw)) / planar_dist;
    if (cos_dot > 1.0f) {
        cos_dot = 1.0f;
    } else if (cos_dot < -1.0f) {
        cos_dot = -1.0f;
    }

    yaw_delta = Math_Calc_0059(cos_dot);
    if (!(((dx * neg_cos_yaw) + (dz * sin_yaw)) > 0.0f)) {
        yaw_delta = -yaw_delta;
    }

    return yaw_delta;
}

void MissionCore_Update_0001(void *actor_raw, void *ai_state_raw, void *render_desc_raw) {
    MissionP1Actor *actor = actor_raw;
    MissionP1AiState *ai_state = ai_state_raw;
    MissionP1RenderDesc *render_desc = render_desc_raw;
    MissionP1AnimRenderState *anim_state = MissionCoreP1_GetAnimRenderState();
    u32 part_mask = anim_state->owner_00->part_mask_15c;
    u32 part_idx;

    if (SwarmContext_GetActiveMode() != 0U) {
        f64 scaled_time;

        anim_state->anim_time_04 += MissionCoreP1_GetFrameDeltaTime();
        ai_state->part_mask_0c = MISSION_CORE_P1_RENDER_PART_MASK;
        scaled_time = (f64)anim_state->anim_time_04 * MISSION_CORE_P1_TIME_SCALE_D;

        if (scaled_time > MISSION_CORE_P1_CUTOFF_BIT_09_D) {
            part_mask &= ~MISSION_CORE_P1_PART_BIT_09;
        }
        if (scaled_time > MISSION_CORE_P1_CUTOFF_BIT_08_D) {
            part_mask &= ~MISSION_CORE_P1_PART_BIT_08;
        }
        if (scaled_time > MISSION_CORE_P1_CUTOFF_BIT_07_D) {
            part_mask &= ~MISSION_CORE_P1_PART_BIT_07;
        }
        if (scaled_time > MISSION_CORE_P1_CUTOFF_BIT_05_06_D) {
            part_mask &= ~MISSION_CORE_P1_PART_BIT_06;
            part_mask &= ~MISSION_CORE_P1_PART_BIT_05;
        }
    }

    for (part_idx = 0U; part_idx < MISSION_CORE_P1_PART_COUNT; part_idx++) {
        if ((part_mask & (1U << part_idx)) != 0U) {
            u32 frame_idx;

            render_desc->group_idx_18 = (s32)part_idx;
            render_desc->shadow_group_idx_1c = (s32)part_idx;
            RenderMesh_Update_0035(actor_raw, ai_state_raw, render_desc_raw);
            RenderFx_Calc_0019(anim_state->parts_08[part_idx].fx_state_04);
            RenderFx_Calc_0007();

            frame_idx = MissionCoreP1_GetFrameBufIndex();
            CoreCtx_Update_0004(
                render_desc->model_handle_0c,
                actor->mtx_addr_a4,
                1,
                (s32)(uintptr_t)&actor->frame_lights_120[frame_idx],
                NULL,
                (s32)part_idx,
                (s32)actor->anim_state_161
            );
            MissionCoreP1_ResetFogMode();
        }
    }
}

void MissionCore_Update_0002(s32 owner_addr, void *ai_state_raw) {
    MissionP1AiState *ai_state = ai_state_raw;
    MissionP1AnimRenderState *anim_state = MissionCoreP1_GetAnimRenderState();
    u32 part_idx;

    anim_state->owner_00 = (MissionP1Actor *)(uintptr_t)(u32)owner_addr;

    for (part_idx = 0U; part_idx < MISSION_CORE_P1_PART_COUNT; part_idx++) {
        anim_state->parts_08[part_idx].health_00 = 0;
        RenderFx_Calc_0017(anim_state->parts_08[part_idx].fx_state_04, owner_addr);
    }

    ai_state->callback_104 = MissionCore_Update_0001;
    ai_state->part_mask_0c = MISSION_CORE_P1_RENDER_PART_MASK;
    anim_state->anim_time_04 = 0.0f;
}

f32 MissionCore_Update_0003(void *actor_raw, f32 target_x, s32 target_y_bits, f32 target_z, f32 probe_scale) {
    const MissionP1Actor *actor = actor_raw;
    f32 target_y = MissionCoreP1_BitsToFloat(target_y_bits);
    f32 base_angle = MissionCoreP1_CalcYawDelta(actor, target_x, target_z);
    u32 hit_info = 0U;
    s32 preferred_side;
    s32 step_idx;

    if (ActorFx_Update_0002(actor_raw, target_x, target_y, target_z, &hit_info) == 0) {
        return base_angle;
    }

    preferred_side = (s32)(((uintptr_t)actor_raw % MISSION_CORE_P1_ACTOR_STRIDE) & 1U);

    for (step_idx = 1; step_idx < MISSION_CORE_P1_PROBE_STEPS; step_idx++) {
        f32 step_offset = (f32)step_idx * MISSION_CORE_P1_STEP_ANGLE_30_DEG_F;
        s32 side_idx;

        for (side_idx = 0; side_idx < MISSION_CORE_P1_PROBE_SIDES; side_idx++) {
            f32 candidate_angle;
            f32 bias_angle;
            f32 probe_yaw;
            f32 probe_x;
            f32 probe_z;

            if (side_idx != preferred_side) {
                candidate_angle = base_angle + step_offset;
                bias_angle = MISSION_CORE_P1_BIAS_ANGLE_15_DEG_F;
            } else {
                candidate_angle = base_angle - step_offset;
                bias_angle = -MISSION_CORE_P1_BIAS_ANGLE_15_DEG_F;
            }

            probe_yaw = actor->yaw_5c + MISSION_CORE_P1_HALF_TURN_RAD_F + candidate_angle;
            probe_x = actor->pos_04.x + (sinf(probe_yaw) * (probe_scale * AnimPose_Dispatch_0120(actor_raw)));
            probe_z = actor->pos_04.z + (cosf(probe_yaw) * (probe_scale * AnimPose_Dispatch_0120(actor_raw)));

            if (ActorFx_Update_0002(actor_raw, probe_x, actor->pos_04.y, probe_z, NULL) == 0) {
                candidate_angle += bias_angle;
                Math_Calc_0051(&candidate_angle);
                return candidate_angle;
            }
        }
    }

    return base_angle;
}

f32 MissionCore_Update_0004(void *actor_raw, void *ai_state_raw, f32 target_x, s32 target_y_bits, f32 target_z) {
    const MissionP1Actor *actor = actor_raw;
    const MissionP1AiState *ai_state = ai_state_raw;
    const MissionP1BossState *boss_state = MissionCoreP1_GetBossState();
    s32 use_direct = FALSE;

    if ((ai_state->flags_3c & MISSION_CORE_P1_AI_FLAG_BLOCKED) != 0U) {
        if (boss_state->range_20 > MISSION_CORE_P1_DIRECT_RANGE_F) {
            use_direct = TRUE;
        }
    } else if ((boss_state->target_active_174 == 1) &&
               (boss_state->range_20 < MISSION_CORE_P1_DIRECT_RANGE_F)) {
        use_direct = TRUE;
    }

    if (use_direct) {
        return MissionCoreP1_CalcYawDelta(actor, target_x, target_z);
    }

    return 2.0f * MissionCore_Update_0003(
        actor_raw,
        target_x,
        target_y_bits,
        target_z,
        MISSION_CORE_P1_AVOID_PROBE_SCALE_F
    );
}

void MissionCore_Update_0005(void *boss_state_raw, s32 owner_addr, void *ai_state_raw) {
    MissionP1BossState *boss_state = boss_state_raw;
    const MissionP1AiState *ai_state = ai_state_raw;
    f32 health_scale = MISSION_CORE_P1_HEALTH_SCALE_NORM_F;
    s32 limb_health;
    u32 part_idx;
    s32 clear_idx;

    boss_state->owner_00 = (MissionP1Actor *)(uintptr_t)(u32)owner_addr;

    for (part_idx = 0U; part_idx < MISSION_CORE_P1_PART_COUNT; part_idx++) {
        boss_state->parts_1a0[part_idx].health_00 = 0;
        RenderFx_Calc_0017(boss_state->parts_1a0[part_idx].fx_state_04, owner_addr);
    }

    if (MissionCoreP1_GetWorldMode() == MISSION_CORE_P1_WORLD_MODE_HARD) {
        health_scale = MISSION_CORE_P1_HEALTH_SCALE_HARD_F;
    }

    boss_state->parts_1a0[1].health_00 = 0;
    boss_state->parts_1a0[3].health_00 = 0;
    boss_state->parts_1a0[4].health_00 = 0;
    boss_state->parts_1a0[5].health_00 = 0;
    boss_state->parts_1a0[6].health_00 = 0;
    boss_state->parts_1a0[7].health_00 = 0;
    boss_state->parts_1a0[8].health_00 = 0;
    boss_state->max_health_188 = 0;

    boss_state->parts_1a0[MISSION_CORE_P1_PART_CORE].health_00 =
        (s32)(health_scale * MISSION_CORE_P1_CORE_PART_HP_F);
    boss_state->parts_1a0[MISSION_CORE_P1_PART_TAIL].health_00 =
        (s32)(health_scale * MISSION_CORE_P1_TAIL_PART_HP_F);
    limb_health = (s32)(health_scale * MISSION_CORE_P1_LIMB_PART_HP_F);
    boss_state->parts_1a0[MISSION_CORE_P1_PART_LIMB_A].health_00 = limb_health;
    boss_state->parts_1a0[MISSION_CORE_P1_PART_LIMB_B].health_00 = limb_health;

    for (part_idx = 0U; part_idx < MISSION_CORE_P1_PART_COUNT; part_idx++) {
        boss_state->max_health_188 += boss_state->parts_1a0[part_idx].health_00;
    }

    boss_state->flags_04 = 0U;
    boss_state->phase_mode_194 = 1;
    boss_state->health_fifth_18c = boss_state->max_health_188 / MISSION_CORE_P1_CHANCE_DIV_5;
    boss_state->home_pos_28 = ai_state->waypoint_pos_b4;
    boss_state->home_pos_28.y = MISSION_CORE_P1_HOME_HEIGHT_F;
    boss_state->saved_slot_17c = NULL;
    boss_state->cur_health_184 = boss_state->max_health_188;

    Anim_Get_0001(
        gSceneRegistry,
        MISSION_CORE_P1_ANIM_SCENE_ID,
        MISSION_CORE_P1_ANIM_SLOT_TYPE,
        MISSION_CORE_P1_ANIM_ASSET_ID,
        boss_state->anim_handle_88c,
        1
    );

    for (clear_idx = MISSION_CORE_P1_TAIL_SLOT_COUNT - 1; clear_idx >= 0; clear_idx--) {
        boss_state->tail_slots_894[clear_idx] = 0U;
    }
}

void MissionCore_Update_0006(void *actor_raw, void *ai_state_raw, void *hit_info_raw) {
    const MissionP1Actor *actor = actor_raw;
    MissionP1AiState *ai_state = ai_state_raw;
    const MissionP1HitInfo *hit_info = hit_info_raw;
    MissionP1BossState *boss_state = MissionCoreP1_GetBossState();
    u8 cur_state_u8 = (u8)ai_state->state_id_34;
    s8 cur_state_s8;
    s32 health_pct;
    u32 part_idx;

    if ((u32)(cur_state_u8 - (u8)MISSION_CORE_P1_STATE_0E) < 3U) {
        return;
    }

    if (hit_info->target_10 != NULL) {
        for (part_idx = 0U; part_idx < MISSION_CORE_P1_PART_COUNT; part_idx++) {
            s32 skip_part = ((boss_state->phase_mode_194 == 0) &&
                             (part_idx == MISSION_CORE_P1_PART_CORE)) ||
                            ((boss_state->phase_mode_194 == 1) &&
                             (part_idx == MISSION_CORE_P1_PART_TAIL));

            if (!skip_part && ((hit_info->target_10->part_mask_6c & (1U << part_idx)) != 0U)) {
                s32 cur_part_hp = boss_state->parts_1a0[part_idx].health_00;
                s32 applied_dmg = hit_info->damage_04;
                void *fx_param = NULL;

                if (cur_part_hp < applied_dmg) {
                    applied_dmg = cur_part_hp;
                }
                boss_state->parts_1a0[part_idx].health_00 = cur_part_hp - applied_dmg;

                if (boss_state->phase_mode_194 == 0) {
                    if ((part_idx == MISSION_CORE_P1_PART_LIMB_A) ||
                        (part_idx == MISSION_CORE_P1_PART_LIMB_B) ||
                        (part_idx == MISSION_CORE_P1_PART_TAIL)) {
                        fx_param = &gMissionState_0547;
                    }
                } else if (part_idx == MISSION_CORE_P1_PART_CORE) {
                    fx_param = &gMissionState_0547;
                }

                if (fx_param != NULL) {
                    RenderFx_Step_0018(
                        boss_state->parts_1a0[part_idx].fx_state_04,
                        (s32)(uintptr_t)fx_param
                    );
                }
            }
        }
    }

    boss_state->cur_health_184 = 0;
    for (part_idx = 0U; part_idx < MISSION_CORE_P1_PART_COUNT; part_idx++) {
        boss_state->cur_health_184 += boss_state->parts_1a0[part_idx].health_00;
    }

    if (ai_state->aggression_d0 < MISSION_CORE_P1_AGGRESSION_MAX) {
        ai_state->aggression_d0++;
    }

    health_pct = ((boss_state->cur_health_184 >> MISSION_CORE_P1_HP_SHIFT) *
                  MISSION_CORE_P1_HP_PCT_SCALE) /
                 (boss_state->max_health_188 >> MISSION_CORE_P1_HP_SHIFT);
    if (health_pct > MISSION_CORE_P1_HP_PCT_SCALE) {
        health_pct = MISSION_CORE_P1_HP_PCT_SCALE;
    } else if (health_pct < 0) {
        health_pct = 0;
    }
    Ai_Stub_0018(gAiState_0045, health_pct);

    if ((boss_state->cur_health_184 >> MISSION_CORE_P1_HP_SHIFT) <= 0) {
        ai_state->part_mask_0c &= ~MISSION_CORE_P1_ANIM_PART_CLEAR_MASK;
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_P1_EVT_14);
        return;
    }

    if ((boss_state->phase_mode_194 != 0) &&
        (boss_state->parts_1a0[MISSION_CORE_P1_PART_CORE].health_00 == 0)) {
        s32 next_aggression = (s32)ai_state->aggression_d0 + MISSION_CORE_P1_AGGRESSION_BOOST;

        ai_state->part_mask_0c &= ~MISSION_CORE_P1_ANIM_PART_CLEAR_MASK;
        if (next_aggression < MISSION_CORE_P1_AGGRESSION_LIMIT) {
            ai_state->aggression_d0 = (u8)next_aggression;
        } else {
            ai_state->aggression_d0 = MISSION_CORE_P1_AGGRESSION_MAX;
        }
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_P1_EVT_0E);
        return;
    }

    cur_state_u8 = (u8)ai_state->state_id_34;
    cur_state_s8 = ai_state->state_id_34;
    if (((u32)(cur_state_u8 - (u8)MISSION_CORE_P1_STATE_11) >= 2U) &&
        (cur_state_s8 != MISSION_CORE_P1_STATE_0E) &&
        (cur_state_s8 != MISSION_CORE_P1_STATE_07) &&
        (boss_state->target_dist_24 > MISSION_CORE_P1_REACT_DIST_F) &&
        ((Math_Update_0056() % MISSION_CORE_P1_ROLL_MOD_1000) < MISSION_CORE_P1_REACT_ROLL_LIMIT)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_P1_EVT_0D);
        return;
    }

    if (boss_state->phase_mode_194 != 0) {
        cur_state_s8 = ai_state->state_id_34;
        if ((cur_state_s8 != MISSION_CORE_P1_STATE_07) &&
            (cur_state_s8 != MISSION_CORE_P1_STATE_11) &&
            (cur_state_s8 != MISSION_CORE_P1_STATE_12) &&
            ((Math_Update_0056() % MISSION_CORE_P1_ROLL_MOD_255) < MISSION_CORE_P1_COUNTER_ROLL_LIMIT) &&
            (boss_state->target_dist_24 > MISSION_CORE_P1_REACT_DIST_F)) {
            const MissionP1Actor *nearest_target = ActorSlot_Calc_0032(
                gRenderState_0108,
                actor->pos_04.x,
                actor->pos_04.y,
                actor->pos_04.z,
                NULL
            );

            if (nearest_target != NULL) {
                if ((nearest_target->pos_04.y - actor->pos_04.y) > MISSION_CORE_P1_ELEVATION_DELTA_F) {
                    WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_P1_EVT_10);
                } else {
                    WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_P1_EVT_0F);
                }
            }
        }
    }
}

void MissionCore_Update_0007(void *actor_raw, void *ai_state_raw) {
    MissionP1Actor *actor = actor_raw;
    MissionP1AiState *ai_state = ai_state_raw;
    MissionP1BossState *boss_state = MissionCoreP1_GetBossState();
    f32 delta_time = MissionCoreP1_GetFrameDeltaTime();
    Vec3f delta_vec;
    u32 part_idx;

    ai_state->blocked_timer_68 += delta_time;
    if ((f64)ai_state->blocked_timer_68 > MISSION_CORE_P1_BLOCKED_TIMEOUT_D) {
        boss_state->flags_04 |= MISSION_CORE_P1_BOSS_FLAG_TIMEOUT;
    }

    if ((ai_state->flags_3c & MISSION_CORE_P1_AI_FLAG_BLOCKED) != 0U) {
        ai_state->blocked_timer_68 = 0.0f;
        boss_state->flags_04 &= ~MISSION_CORE_P1_BOSS_FLAG_TIMEOUT;
    }

    boss_state->target_actor_178 = ActorSlot_Calc_0032(
        gRenderState_0108,
        actor->pos_04.x,
        actor->pos_04.y,
        actor->pos_04.z,
        NULL
    );

    ai_state->waypoint_pos_b4 = ai_state->prev_waypoint_pos_a4;
    ai_state->slot_ptr_8c = NULL;
    ai_state->slot_ptr_84 = NULL;
    ai_state->state_flags_00 &= ~MISSION_CORE_P1_STATE_FLAG_SLOT_A;
    ai_state->state_flags_00 &= ~MISSION_CORE_P1_STATE_FLAG_SLOT_B;
    ai_state->waypoint_extra_c0 = ai_state->prev_waypoint_extra_b0;
    ai_state->engagement_slot_f8 = 0U;
    ai_state->slot_ptr_84 = boss_state->saved_slot_17c;

    WorldEvt_Update_0036(actor_raw, ai_state_raw, &boss_state->sensor_ec, 1, 1);

    boss_state->saved_slot_17c = ai_state->slot_ptr_84;
    boss_state->target_active_174 = (boss_state->sensor_ec.target_visible_04 != 0) ? 1 : 0;
    boss_state->turn_angle_180 = boss_state->sensor_ec.yaw_delta_08;
    boss_state->target_pos_34 = actor->pos_04;

    Math_Calc_0007(&delta_vec, &boss_state->home_pos_28, &actor->pos_04);
    boss_state->range_20 = sqrtf(
        (delta_vec.x * delta_vec.x) +
        (delta_vec.y * delta_vec.y) +
        (delta_vec.z * delta_vec.z)
    );

    boss_state->target_dist_24 = -1.0f;
    if (boss_state->target_actor_178 != NULL) {
        Math_Calc_0007(&delta_vec, &actor->pos_04, &boss_state->target_actor_178->pos_04);
        boss_state->target_dist_24 = sqrtf(
            (delta_vec.x * delta_vec.x) +
            (delta_vec.y * delta_vec.y) +
            (delta_vec.z * delta_vec.z)
        );
    }

    if ((ai_state->state_entry_30 != NULL) && (ai_state->state_entry_30->on_update_08 != NULL)) {
        ai_state->state_entry_30->on_update_08(actor_raw, ai_state_raw);
    }

    if (boss_state->turn_timer_5c > 0.0f) {
        boss_state->turn_timer_5c -= MissionCoreP1_GetFrameDeltaTime();
        if (boss_state->turn_timer_5c <= 0.0f) {
            boss_state->turn_timer_5c = 0.0f;
        }
    }

    for (part_idx = 0U; part_idx < MISSION_CORE_P1_PART_COUNT; part_idx++) {
        RenderFx_Dispatch_0006((s32)(uintptr_t)boss_state->parts_1a0[part_idx].fx_state_04);
    }
}

s32 MissionCore_Update_0008(void *actor_raw, void *ai_state_raw, void *target_raw, s32 unused_param) {
    const MissionP1Actor *actor = actor_raw;
    const MissionP1AiState *ai_state = ai_state_raw;
    const MissionP1Actor *target = target_raw;
    const MissionP1BossState *boss_state = MissionCoreP1_GetBossState();
    f32 turn_angle;
    f32 abs_turn;

    (void)unused_param;

    if ((target == NULL) ||
        (boss_state->turn_timer_5c > 0.0f) ||
        (boss_state->target_active_174 == 0)) {
        return FALSE;
    }

    if ((target->pos_04.y - actor->pos_04.y) > MISSION_CORE_P1_ELEVATION_DELTA_F) {
        if ((Math_Update_0056() % MISSION_CORE_P1_ROLL_MOD_255) <
            ((s32)ai_state->aggression_d0 / MISSION_CORE_P1_CHANCE_DIV_10)) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_P1_EVT_0B);
            return TRUE;
        }
        return FALSE;
    }

    turn_angle = boss_state->turn_angle_180;
    abs_turn = (turn_angle < 0.0f) ? -turn_angle : turn_angle;

    if ((abs_turn <= MISSION_CORE_P1_ALIGN_TOL_5_DEG_F) &&
        (boss_state->target_dist_24 < MISSION_CORE_P1_MAX_ATTACK_DIST_F) &&
        (boss_state->target_dist_24 > MISSION_CORE_P1_MIN_ATTACK_DIST_F)) {
        if ((Math_Update_0056() % MISSION_CORE_P1_ROLL_MOD_255) <
            ((s32)ai_state->aggression_d0 / MISSION_CORE_P1_CHANCE_DIV_5)) {
            u8 event_id = MISSION_CORE_P1_EVT_06;

            if (((Math_Update_0056() % MISSION_CORE_P1_ROLL_MOD_1000) < MISSION_CORE_P1_ATTACK_SPLIT_ROLL) &&
                (boss_state->phase_mode_194 != 0)) {
                event_id = MISSION_CORE_P1_EVT_05;
            }
            WorldEvt_Update_0016(actor_raw, ai_state_raw, event_id);
            return TRUE;
        }
    }

    if ((abs_turn <= MISSION_CORE_P1_ALIGN_TOL_5_DEG_F) &&
        (boss_state->target_dist_24 > MISSION_CORE_P1_MAX_ATTACK_DIST_F)) {
        if ((Math_Update_0056() % MISSION_CORE_P1_ROLL_MOD_255) <
            ((s32)ai_state->aggression_d0 / MISSION_CORE_P1_CHANCE_DIV_10)) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_P1_EVT_08);
            return TRUE;
        }
    }

    if ((boss_state->phase_mode_194 == 1) &&
        (abs_turn <= MISSION_CORE_P1_ALIGN_TOL_5_DEG_F) &&
        (boss_state->target_dist_24 < MISSION_CORE_P1_PHASE1_MAX_DIST_F) &&
        (boss_state->target_dist_24 > MISSION_CORE_P1_MIN_ATTACK_DIST_F)) {
        if ((Math_Update_0056() % MISSION_CORE_P1_ROLL_MOD_255) <
            ((s32)ai_state->aggression_d0 / MISSION_CORE_P1_CHANCE_DIV_5)) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_P1_EVT_07);
            return TRUE;
        }
    }

    if ((abs_turn <= MISSION_CORE_P1_ALIGN_TOL_5_DEG_F) &&
        (boss_state->target_dist_24 > MISSION_CORE_P1_MIN_ATTACK_DIST_F)) {
        if ((Math_Update_0056() % MISSION_CORE_P1_ROLL_MOD_255) <
            ((s32)ai_state->aggression_d0 / MISSION_CORE_P1_CHANCE_DIV_10)) {
            WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_P1_EVT_0C);
            return TRUE;
        }
    }

    return FALSE;
}
