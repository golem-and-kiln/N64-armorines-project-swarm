/*
 * Volcano Queen boss AI dispatcher, phase transitions, target tracking,
 * attack selection, limb-break handlers, and encounter state callbacks.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/volcano_queen_boss.h"

static SwarmQueenBossState *SwarmQueen_GetBossState(void) {
    void *raw_state = gAiState_0062;
    return raw_state;
}

static s32 SwarmQueen_GetFrameCounter(void) {
    const void *raw_counter = kBootTable_0028;
    const SwarmQueenIntSlot *slot = raw_counter;
    return slot->value;
}

static s32 SwarmQueen_GetWorldMode(void) {
    const void *raw_mode = gWorldState_0094;
    const SwarmQueenIntSlot *slot = raw_mode;
    return slot->value;
}

static f32 SwarmQueen_GetFrameDeltaTime(void) {
    const void *raw_timing = kCameraTable_0008;
    const SwarmQueenFrameTiming *timing = raw_timing;
    return timing->frame_dt_04;
}

static s32 SwarmQueen_ReadIndirectWord(const void *table_raw) {
    const SwarmQueenIndirectWordSlot *slot = table_raw;
    return slot->target->value;
}

static void *SwarmQueen_GetCameraTarget(void) {
    if (gActorFreezeFlag == 0U) {
        SwarmQueenOpaque *alt_target =
            (SwarmQueenOpaque *)(uintptr_t)(u32)gWorldState_0089;

        if (alt_target != NULL) {
            return alt_target;
        }
    }
    return gAiState_0051;
}

static s32 SwarmQueen_CountActiveActorsByType(u16 actor_type) {
    void *raw_table = gRenderState_0102;
    const SwarmQueenActorTable *actor_table = raw_table;
    s32 actor_count = gRenderState_0103;
    s32 match_count = 0;
    s32 idx;

    for (idx = 0; idx < actor_count; idx++) {
        const SwarmQueenActor *entry = actor_table->entries[idx];

        if ((entry->type_desc_14->category_00 == SWARM_QUEEN_ACTOR_CATEGORY_ACTIVE) &&
            (entry->actor_type_c4 == actor_type)) {
            match_count++;
        }
    }
    return match_count;
}

static s32 SwarmQueen_CalcAnchorTargetDist(
    const SwarmQueenActor *actor,
    SwarmQueenBossState *boss_state,
    s32 anchor_idx
) {
    SwarmQueenActor *target = ActorSlot_Calc_0032(
        gRenderState_0108,
        actor->pos.x,
        actor->pos.y,
        actor->pos.z,
        NULL
    );

    if (target != NULL) {
        Vec3f delta;

        Math_Calc_0007(&delta, &boss_state->anchors_fc[anchor_idx].pos, &target->pos);
        return (s32)sqrtf(
            (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z)
        );
    }
    return 0;
}

static f32 SwarmQueen_RollRelocateTimer(void) {
    s32 ticks =
        ((Math_Update_0056() % SWARM_QUEEN_RELOCATE_MOD) + SWARM_QUEEN_RELOCATE_BASE) *
        SWARM_QUEEN_RELOCATE_TICK_SCALE;
    return (f32)ticks;
}

static u8 SwarmQueen_SelectRangedOrDiveEvent(const SwarmQueenBossState *boss_state) {
    if ((Math_Update_0056() % SWARM_QUEEN_SUB_ROLL_MOD) > SWARM_QUEEN_SUB_ROLL_HALF) {
        if (boss_state->target_dist_bc < SWARM_QUEEN_SHORT_ATTACK_DIST_F) {
            return SWARM_QUEEN_EVT_07;
        }
        return SWARM_QUEEN_EVT_08;
    }
    return SWARM_QUEEN_EVT_09;
}

s32 SwarmAi_Dispatch_0042(s32 actor_addr, s32 ai_state_addr) {
    SwarmQueenActor *actor = (SwarmQueenActor *)(uintptr_t)(u32)actor_addr;
    SwarmQueenAiState *ai_state = (SwarmQueenAiState *)(uintptr_t)(u32)ai_state_addr;
    SwarmQueenBossState *boss_state = SwarmQueen_GetBossState();
    s32 minion_count_f1 = SwarmQueen_CountActiveActorsByType(SWARM_QUEEN_MINION_TYPE_F1);
    s32 minion_count_f0 = SwarmQueen_CountActiveActorsByType(SWARM_QUEEN_MINION_TYPE_F0);
    u32 part_idx;

    boss_state->active_minion_count_e0 = minion_count_f1 + minion_count_f0;

    if ((ai_state->state_desc_30 != NULL) && (ai_state->state_desc_30->on_update_08 != NULL)) {
        ai_state->state_desc_30->on_update_08(actor, ai_state);
    }

    switch (boss_state->phase_08) {
        case SWARM_QUEEN_PHASE_1:
            if (boss_state->parts_170[SWARM_QUEEN_PART_CORE].health_00 <=
                (boss_state->core_max_health_dc / 2)) {
                boss_state->phase_08 = SWARM_QUEEN_PHASE_2;
                WorldEvt_Update_0016(actor, ai_state, SWARM_QUEEN_EVT_0C);
            }
            break;

        case SWARM_QUEEN_PHASE_3:
            if ((boss_state->left_limb_alive_0c == 0) &&
                (boss_state->right_limb_alive_10 == 0)) {
                boss_state->phase_08 = SWARM_QUEEN_PHASE_4;
                WorldEvt_Update_0016(actor, ai_state, SWARM_QUEEN_EVT_0C);
            }
            break;

        case SWARM_QUEEN_PHASE_0:
        case SWARM_QUEEN_PHASE_2:
        case SWARM_QUEEN_PHASE_4:
            if ((boss_state->active_minion_count_e0 == 0) &&
                (boss_state->spawned_minion_total_e4 == SWARM_QUEEN_WAVE_SPAWN_TOTAL)) {
                if (boss_state->phase_08 == SWARM_QUEEN_PHASE_0) {
                    boss_state->phase_08 = SWARM_QUEEN_PHASE_1;
                } else {
                    void *cam_target;
                    s32 banner_text;
                    s32 cam_banner_addr;

                    if (boss_state->phase_08 == SWARM_QUEEN_PHASE_2) {
                        boss_state->phase_08 = SWARM_QUEEN_PHASE_3;
                        cam_target = SwarmQueen_GetCameraTarget();
                        banner_text = SwarmQueen_ReadIndirectWord(kAiTable_0012);
                    } else {
                        boss_state->phase_08 = SWARM_QUEEN_PHASE_5;
                        cam_target = SwarmQueen_GetCameraTarget();
                        banner_text = SwarmQueen_ReadIndirectWord(kAiTable_0013);
                    }

                    cam_banner_addr = Camera_Update_0038(
                        gWorldState_0088,
                        cam_target,
                        banner_text,
                        SwarmQueen_GetFrameCounter(),
                        SWARM_QUEEN_BANNER_DURATION_F
                    );
                    if (cam_banner_addr != 0) {
                        SwarmQueenCamBanner *banner =
                            (SwarmQueenCamBanner *)(uintptr_t)(u32)cam_banner_addr;

                        banner->duration_40 = SWARM_QUEEN_BANNER_WORD_4B0;
                    }
                }

                boss_state->spawned_minion_total_e4 = 0;
                boss_state->active_anchor_idx_f8 = SwarmAi_Update_0038(actor);
                WorldEvt_Update_0016(actor, ai_state, SWARM_QUEEN_EVT_02);
            }
            break;

        case SWARM_QUEEN_PHASE_5:
        default:
            break;
    }

    if ((boss_state->phase_08 == SWARM_QUEEN_PHASE_0) ||
        (boss_state->phase_08 == SWARM_QUEEN_PHASE_2) ||
        (boss_state->phase_08 == SWARM_QUEEN_PHASE_4)) {
        return 0;
    }

    if (((actor->status_flags_e0 & SWARM_QUEEN_ACTOR_FLAG_10000) != 0U) &&
        ((boss_state->phase_08 == SWARM_QUEEN_PHASE_1) ||
         (boss_state->phase_08 == SWARM_QUEEN_PHASE_3) ||
         (boss_state->phase_08 == SWARM_QUEEN_PHASE_5))) {
        Vec3f delta;
        Vec3f forward;
        Vec3f lookahead_pos;
        f32 clamped_yaw;

        ai_state->nav_target_8c = 0;
        ai_state->state_flags_00 |= SWARM_QUEEN_AI_FLAG_20000000;
        ai_state->anchor_pos_a4 = boss_state->anchors_fc[boss_state->active_anchor_idx_f8].pos;
        ai_state->target_pos_b4 = boss_state->anchors_fc[boss_state->active_anchor_idx_f8].pos;
        ai_state->floor_sector_c0 = actor->floor_sector_10;

        WorldEvt_Update_0037(
            actor,
            ai_state,
            &boss_state->sensor_14,
            1,
            1,
            SWARM_QUEEN_SENSOR_RANGE_F
        );

        boss_state->actor_pos_c0 = actor->pos;
        Math_Calc_0007(&delta, &ai_state->target_pos_b4, &actor->pos);
        boss_state->anchor_dist_b8 = sqrtf(
            (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z)
        );

        if (boss_state->sensor_14.has_target_04 != 0) {
            boss_state->target_dist_bc = boss_state->sensor_14.target_dist_24;
        } else {
            SwarmQueenActor *target;

            boss_state->target_dist_bc = SWARM_QUEEN_DIST_UNSET_F;
            target = ActorSlot_Calc_0032(
                gRenderState_0108,
                actor->pos.x,
                actor->pos.y,
                actor->pos.z,
                NULL
            );
            if (target != NULL) {
                Math_Calc_0007(&delta, &actor->pos, &target->pos);
                boss_state->target_dist_bc = sqrtf(
                    (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z)
                );
            }
        }

        clamped_yaw = actor->yaw_5c;
        Math_Calc_0051(&clamped_yaw);
        forward.x = sinf(clamped_yaw + SWARM_QUEEN_PI_F);
        forward.y = 0.0f;
        forward.z = cosf(clamped_yaw + SWARM_QUEEN_PI_F);
        Math_Update_0011(&forward);

        lookahead_pos.x = (f32)((f64)actor->pos.x + ((f64)forward.x * SWARM_QUEEN_LOOKAHEAD_DIST_D));
        lookahead_pos.y = (f32)((f64)actor->pos.y + ((f64)forward.y * SWARM_QUEEN_LOOKAHEAD_DIST_D));
        lookahead_pos.z = (f32)((f64)actor->pos.z + ((f64)forward.z * SWARM_QUEEN_LOOKAHEAD_DIST_D));
        Math_Calc_0007(&delta, &ai_state->target_pos_b4, &lookahead_pos);
        boss_state->lookahead_anchor_dist_b4 = sqrtf(
            (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z)
        );

        if ((ai_state->state_id_34 >= SWARM_QUEEN_ACTIVE_STATE_MIN) &&
            (ai_state->state_id_34 < SWARM_QUEEN_ACTIVE_STATE_END)) {
            if (SWARM_QUEEN_RELOCATE_DIST_F < boss_state->target_dist_bc) {
                s32 cur_anchor_dist;
                s32 best_anchor_idx;
                s32 best_anchor_dist;

                boss_state->relocate_timer_ac -= SwarmQueen_GetFrameDeltaTime();
                cur_anchor_dist = SwarmQueen_CalcAnchorTargetDist(
                    actor,
                    boss_state,
                    boss_state->active_anchor_idx_f8
                );
                best_anchor_idx = SwarmAi_Update_0038(actor);
                best_anchor_dist = SwarmQueen_CalcAnchorTargetDist(
                    actor,
                    boss_state,
                    best_anchor_idx
                );

                if ((f64)boss_state->relocate_timer_ac <= SWARM_QUEEN_ZERO_D) {
                    s32 dist_diff = cur_anchor_dist - best_anchor_dist;

                    if ((boss_state->active_anchor_idx_f8 != SwarmAi_Update_0038(actor)) &&
                        (ABS(dist_diff) > SWARM_QUEEN_RELOCATE_DIST_DIFF)) {
                        boss_state->relocate_timer_ac = 0.0f;
                        WorldEvt_Update_0016(actor, ai_state, SWARM_QUEEN_EVT_0C);
                    } else {
                        boss_state->relocate_timer_ac = SwarmQueen_RollRelocateTimer();
                    }
                }
            } else {
                boss_state->relocate_timer_ac = SwarmQueen_RollRelocateTimer();
            }
        }
    }

    for (part_idx = 0U; part_idx < SWARM_QUEEN_PART_COUNT; part_idx++) {
        RenderFx_Dispatch_0006((s32)(uintptr_t)boss_state->parts_170[part_idx].fx_state_04);
    }

    if ((ai_state->state_id_34 >= SWARM_QUEEN_ACTIVE_STATE_MIN) &&
        (ai_state->state_id_34 < SWARM_QUEEN_ACTIVE_STATE_END)) {
        if (boss_state->sensor_14.has_target_04 != 0) {
            boss_state->no_target_timer_a0 = 0.0f;
            boss_state->hit_count_a4 = 0;
        } else {
            boss_state->no_target_timer_a0 += SwarmQueen_GetFrameDeltaTime();
            if ((boss_state->no_target_timer_a0 > 0.0f) &&
                (boss_state->hit_count_a4 >= SWARM_QUEEN_IDLE_HIT_THRESHOLD) &&
                (boss_state->idle_trigger_flag_9c == 0)) {
                boss_state->idle_trigger_flag_9c = 1;
                boss_state->no_target_timer_a0 = 0.0f;
                boss_state->hit_count_a4 = 0;
                WorldEvt_Update_0016(actor, ai_state, SWARM_QUEEN_EVT_0C);
            }
        }
    }

    return 0;
}

s32 SwarmAi_Update_0043(s32 actor_addr, void *ai_state_raw, void *sensor_raw) {
    SwarmQueenActor *actor = (SwarmQueenActor *)(uintptr_t)(u32)actor_addr;
    const SwarmQueenAiState *ai_state = ai_state_raw;
    const SwarmQueenSensor *sensor = sensor_raw;
    const SwarmQueenBossState *boss_state = SwarmQueen_GetBossState();
    s32 attack_roll;
    s32 attack_threshold;
    f32 abs_angle;
    u8 event_id;

    if (sensor->has_target_04 == 0) {
        return 0;
    }

    attack_roll = Math_Update_0056() % SWARM_QUEEN_ATTACK_ROLL_MOD;
    attack_threshold =
        ((s32)ai_state->aggression_d0 * SWARM_QUEEN_ATTACK_CHANCE_NUM) /
        SWARM_QUEEN_ATTACK_CHANCE_DEN;
    if (attack_roll >= attack_threshold) {
        return 0;
    }

    abs_angle = (sensor->angle_delta_08 < 0.0f) ? -sensor->angle_delta_08 : sensor->angle_delta_08;

    switch (boss_state->phase_08) {
        case SWARM_QUEEN_PHASE_1:
        case SWARM_QUEEN_PHASE_3:
            if ((Math_Update_0056() % SWARM_QUEEN_SUB_ROLL_MOD) > SWARM_QUEEN_SUB_ROLL_HALF) {
                if (!(abs_angle <= SWARM_QUEEN_ANGLE_25DEG_F)) {
                    return 0;
                }
                event_id = SwarmQueen_SelectRangedOrDiveEvent(boss_state);
            } else {
                if (!(abs_angle <= SWARM_QUEEN_ANGLE_40DEG_F)) {
                    return 0;
                }
                if (boss_state->left_limb_alive_0c != 0) {
                    if ((boss_state->right_limb_alive_10 != 0) &&
                        ((Math_Update_0056() % SWARM_QUEEN_SUB_ROLL_MOD) <=
                         SWARM_QUEEN_SUB_ROLL_HALF)) {
                        event_id = SWARM_QUEEN_EVT_06;
                    } else {
                        event_id = SWARM_QUEEN_EVT_05;
                    }
                } else {
                    event_id = SWARM_QUEEN_EVT_06;
                }
            }
            WorldEvt_Update_0016(actor, ai_state_raw, event_id);
            return 1;

        case SWARM_QUEEN_PHASE_5:
            if (!(abs_angle <= SWARM_QUEEN_ANGLE_25DEG_F)) {
                return 0;
            }
            event_id = SwarmQueen_SelectRangedOrDiveEvent(boss_state);
            WorldEvt_Update_0016(actor, ai_state_raw, event_id);
            return 1;

        default:
            return 0;
    }
}

void SwarmAi_Update_0044(void *actor_raw, void *ai_state_raw) {
    SwarmQueenActor *actor = actor_raw;
    SwarmQueenAiState *ai_state = ai_state_raw;

    gActorState_0077 = SWARM_QUEEN_ACTOR_STATE_INIT;
    ai_state->state_table_2c = &gAiState_0003;
    ai_state->update_fn_100 = SwarmAi_Dispatch_0042;
    ai_state->damage_fn_108 = SwarmAi_Update_0040;
    ai_state->cleanup_fn_118 = PlayerWep_Update_0005;
    ai_state->max_health_08 = SWARM_QUEEN_INIT_HEALTH;
    ai_state->cur_health_04 = SWARM_QUEEN_INIT_HEALTH;
    ai_state->aggression_d0 = SWARM_QUEEN_AGGRESSION_DEFAULT;

    if (SwarmQueen_GetWorldMode() == SWARM_QUEEN_WORLD_MODE_ALT) {
        ai_state->aggression_d0 = SWARM_QUEEN_AGGRESSION_ALT;
    }

    ai_state->render_fn_104 = SwarmAi_Update_0064;
    ai_state->part_mask_0c = SWARM_QUEEN_INIT_PART_MASK;
    actor->status_flags_e0 &= ~SWARM_QUEEN_ACTOR_FLAG_10000000;
    WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_QUEEN_EVT_00);
}

void SwarmAi_Update_0045(void *actor_raw, s32 ai_state_addr) {
    SwarmQueenActor *actor = actor_raw;
    void *ai_state_raw = (SwarmQueenAiState *)(uintptr_t)(u32)ai_state_addr;

    SwarmAi_Update_0039(gAiState_0062, actor_raw, ai_state_raw);
    actor->status_flags_e0 &= ~(SWARM_QUEEN_ACTOR_FLAG_10000 | SWARM_QUEEN_ACTOR_FLAG_2000);
    Ai_Update_0016(
        gAiState_0045,
        (s32)(uintptr_t)actor_raw,
        (s32)(uintptr_t)"Volcano Queen"
    );
    WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_QUEEN_EVT_01);
}

void SwarmAi_Stub_0046(void) {
}

void SwarmAi_Update_0047(void *actor_raw, void *ai_state_raw) {
    WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_QUEEN_EVT_0D);
}

void SwarmAi_Update_0048(void *actor_raw, void *ai_state_raw) {
    SwarmQueenActor *actor = actor_raw;
    SwarmQueenAiState *ai_state = ai_state_raw;
    SwarmQueenBossState *boss_state = SwarmQueen_GetBossState();
    Vec3f *anchor_pos = &boss_state->anchors_fc[boss_state->active_anchor_idx_f8].pos;
    SwarmQueenActor *target;

    actor->pos = *anchor_pos;
    ai_state->target_pos_b4 = *anchor_pos;
    ai_state->home_pos_54 = *anchor_pos;
    actor->floor_sector_10 = WorldGrid_Update_0018(gSceneRegistry, anchor_pos);

    target = ActorSlot_Calc_0032(
        gRenderState_0108,
        actor->pos.x,
        actor->pos.y,
        actor->pos.z,
        NULL
    );
    if (target != NULL) {
        Vec3f aim_delta;

        Math_Calc_0007(&aim_delta, &actor->pos, &target->pos);
        actor->yaw_5c = Math_Update_0005(&aim_delta) + SWARM_QUEEN_PI_F;
    }

    actor->status_flags_e0 =
        (actor->status_flags_e0 & ~SWARM_QUEEN_ACTOR_FLAG_10000) |
        SWARM_QUEEN_ACTOR_FLAG_2000;
}

void SwarmAi_Update_0049(void *actor_raw, void *ai_state_raw) {
    SwarmQueenActor *actor = actor_raw;
    const SwarmQueenAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        actor->status_flags_e0 |= SWARM_QUEEN_ACTOR_FLAG_10000;
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_QUEEN_EVT_03);
    }
}

void SwarmAi_Update_0050(s32 actor_addr, void *ai_state_raw) {
    SwarmQueenActor *actor = (SwarmQueenActor *)(uintptr_t)(u32)actor_addr;
    const SwarmQueenAiState *ai_state = ai_state_raw;
    SwarmQueenBossState *boss_state = SwarmQueen_GetBossState();

    if (SwarmAi_Update_0043(actor_addr, ai_state_raw, &boss_state->sensor_14) != 0) {
        return;
    }

    if (boss_state->sensor_14.has_target_04 != 0) {
        if (boss_state->lookahead_anchor_dist_b4 < SWARM_QUEEN_ANCHOR_RADIUS_F) {
            WorldEvt_Update_0016(actor, ai_state_raw, SWARM_QUEEN_EVT_04);
            return;
        }
        WorldEvt_Update_0031(
            actor,
            ai_state_raw,
            SWARM_QUEEN_TURN_RATE_3DEG_F,
            boss_state->sensor_14.angle_delta_08
        );
    } else if (SWARM_QUEEN_NO_TARGET_TIMEOUT_F < boss_state->no_target_timer_a0) {
        WorldEvt_Update_0016(actor, ai_state_raw, SWARM_QUEEN_EVT_04);
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor, ai_state_raw, SWARM_QUEEN_EVT_03);
    }
}

void SwarmAi_Update_0051(s32 actor_addr, void *ai_state_raw) {
    SwarmQueenActor *actor = (SwarmQueenActor *)(uintptr_t)(u32)actor_addr;
    const SwarmQueenAiState *ai_state = ai_state_raw;
    SwarmQueenBossState *boss_state = SwarmQueen_GetBossState();

    if (boss_state->sensor_14.has_target_04 != 0) {
        if ((SWARM_QUEEN_ANCHOR_RADIUS_F < boss_state->lookahead_anchor_dist_b4) &&
            (boss_state->anchor_dist_b8 < SWARM_QUEEN_ANCHOR_RADIUS_F)) {
            WorldEvt_Update_0016(actor, ai_state_raw, SWARM_QUEEN_EVT_03);
            return;
        }

        if (boss_state->lookahead_anchor_dist_b4 < SWARM_QUEEN_ANCHOR_RADIUS_F) {
            WorldEvt_Update_0031(
                actor,
                ai_state_raw,
                SWARM_QUEEN_TURN_RATE_2DEG_F,
                boss_state->sensor_14.angle_delta_08
            );
        } else {
            WorldEvt_Update_0016(actor, ai_state_raw, SWARM_QUEEN_EVT_03);
        }
    } else {
        WorldEvt_Update_0031(
            actor,
            ai_state_raw,
            SWARM_QUEEN_TURN_RATE_2DEG_F,
            boss_state->sensor_14.fallback_angle_4c
        );
    }

    if ((SwarmAi_Update_0043(actor_addr, ai_state_raw, &boss_state->sensor_14) == 0) &&
        (ai_state->phase_ready_cf != 0)) {
        WorldEvt_Update_0016(actor, ai_state_raw, SWARM_QUEEN_EVT_03);
    }
}

void SwarmAi_Update_0052(s32 actor_addr, void *ai_state_raw) {
    SwarmQueenActor *actor = (SwarmQueenActor *)(uintptr_t)(u32)actor_addr;
    const SwarmQueenAiState *ai_state = ai_state_raw;
    const SwarmQueenBossState *boss_state = SwarmQueen_GetBossState();

    if (boss_state->sensor_14.has_target_04 != 0) {
        WorldEvt_Update_0031(
            actor,
            ai_state_raw,
            SWARM_QUEEN_TURN_RATE_3DEG_F,
            boss_state->sensor_14.angle_delta_08
        );
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor, ai_state_raw, SWARM_QUEEN_EVT_03);
    }
}

void SwarmAi_Update_0053(s32 actor_addr, void *ai_state_raw) {
    SwarmQueenActor *actor = (SwarmQueenActor *)(uintptr_t)(u32)actor_addr;
    const SwarmQueenAiState *ai_state = ai_state_raw;
    const SwarmQueenBossState *boss_state = SwarmQueen_GetBossState();

    if ((boss_state->sensor_14.has_target_04 != 0) &&
        (SwarmQueen_GetWorldMode() == SWARM_QUEEN_WORLD_MODE_ALT)) {
        WorldEvt_Update_0031(
            actor,
            ai_state_raw,
            SWARM_QUEEN_TURN_RATE_3DEG_F,
            boss_state->sensor_14.angle_delta_08
        );
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor, ai_state_raw, SWARM_QUEEN_EVT_03);
    }
}

void SwarmAi_Update_0054(s32 actor_addr, void *ai_state_raw) {
    SwarmQueenActor *actor = (SwarmQueenActor *)(uintptr_t)(u32)actor_addr;
    const SwarmQueenAiState *ai_state = ai_state_raw;
    const SwarmQueenBossState *boss_state = SwarmQueen_GetBossState();

    if (boss_state->sensor_14.has_target_04 != 0) {
        WorldEvt_Update_0031(
            actor,
            ai_state_raw,
            SWARM_QUEEN_TURN_RATE_3DEG_F,
            boss_state->sensor_14.angle_delta_08
        );
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor, ai_state_raw, SWARM_QUEEN_EVT_03);
    }
}

void SwarmAi_Update_0055(void *actor_raw, void *ai_state_raw) {
    const SwarmQueenActor *actor = actor_raw;
    SwarmQueenAiState *ai_state = ai_state_raw;
    SwarmQueenBossState *boss_state = SwarmQueen_GetBossState();
    s16 break_anim_id = RenderMesh_Update_0021(
        actor_raw,
        SWARM_QUEEN_ANIM_LEFT_LIMB_BREAK,
        SWARM_QUEEN_INVALID_ANIM_PARAM
    );

    if ((actor->anim_id_e8 == break_anim_id) &&
        (SWARM_QUEEN_LEFT_LIMB_BREAK_FRAME_F <= actor->anim_frame_e4)) {
        boss_state->left_limb_alive_0c = 0;
        ai_state->part_mask_0c &= ~SWARM_QUEEN_LEFT_LIMB_MASK;
    }

    if (ai_state->phase_ready_cf != 0) {
        boss_state->left_limb_alive_0c = 0;
        ai_state->part_mask_0c &= ~SWARM_QUEEN_LEFT_LIMB_MASK;
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_QUEEN_EVT_03);
    }
}

void SwarmAi_Update_0056(void *actor_raw, void *ai_state_raw) {
    const SwarmQueenActor *actor = actor_raw;
    SwarmQueenAiState *ai_state = ai_state_raw;
    SwarmQueenBossState *boss_state = SwarmQueen_GetBossState();
    s16 break_anim_id = RenderMesh_Update_0021(
        actor_raw,
        SWARM_QUEEN_ANIM_RIGHT_LIMB_BREAK,
        SWARM_QUEEN_INVALID_ANIM_PARAM
    );

    if ((actor->anim_id_e8 == break_anim_id) &&
        (SWARM_QUEEN_RIGHT_LIMB_BREAK_FRAME_F <= actor->anim_frame_e4)) {
        boss_state->right_limb_alive_10 = 0;
        ai_state->part_mask_0c &= ~SWARM_QUEEN_RIGHT_LIMB_MASK;
    }

    if (ai_state->phase_ready_cf != 0) {
        boss_state->right_limb_alive_10 = 0;
        ai_state->part_mask_0c &= ~SWARM_QUEEN_RIGHT_LIMB_MASK;
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_QUEEN_EVT_03);
    }
}

s32 SwarmAi_Update_0057(s32 actor_addr, s32 ai_state_addr) {
    SwarmQueenActor *actor = (SwarmQueenActor *)(uintptr_t)(u32)actor_addr;
    SwarmQueenAiState *ai_state = (SwarmQueenAiState *)(uintptr_t)(u32)ai_state_addr;
    const SwarmQueenBossState *boss_state = SwarmQueen_GetBossState();

    if (ai_state->phase_ready_cf != 0) {
        actor->status_flags_e0 &=
            ~(SWARM_QUEEN_ACTOR_FLAG_10000 | SWARM_QUEEN_ACTOR_FLAG_2000);

        if (boss_state->phase_08 == SWARM_QUEEN_PHASE_4) {
            s32 aux_idx;

            for (aux_idx = 0; aux_idx < SWARM_QUEEN_AUX_NODE_COUNT; aux_idx++) {
                SwarmQueenActor *aux_actor = boss_state->aux_nodes_160[aux_idx];

                if ((aux_actor->status_flags_e0 & SWARM_QUEEN_ACTOR_FLAG_0100) != 0U) {
                    u8 evt_id =
                        ((aux_actor->type_desc_14->flags_3c & SWARM_QUEEN_TYPE_FLAG_40) != 0U)
                            ? SWARM_QUEEN_EVT_CB
                            : SWARM_QUEEN_EVT_CA;

                    WorldEvt_Update_0016(aux_actor, &aux_actor->ai_state_150, evt_id);
                }
            }
        }

        WorldEvt_Update_0016(actor, ai_state, SWARM_QUEEN_EVT_0D);
    }

    return 0;
}
