/*
 * Secondary boss mission controller: part/limb initialization, hit damage routing,
 * AI callback setup, per-frame sensor/phase/slot updates, and attack/steering checks.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/secondary_boss_limbs.h"

static MissionCoreBossState *MissionCore_GetBossState(void) {
    void *raw_state = gMissionState_0725;
    return raw_state;
}

static s32 MissionCore_GetWorldMode(void) {
    const void *raw_mode = gWorldState_0094;
    const MissionCoreIntSlot *mode_slot = raw_mode;
    return mode_slot->value;
}

static f32 MissionCore_GetFrameStep(void) {
    const void *raw_timing = kCameraTable_0008;
    const MissionCoreFrameTiming *timing = raw_timing;
    return timing->frame_step_04;
}

static f32 MissionCore_AbsF(f32 value) {
    return (value < 0.0f) ? -value : value;
}

static f32 MissionCore_Vec3Len(const Vec3f *vec) {
    return sqrtf((vec->x * vec->x) + (vec->y * vec->y) + (vec->z * vec->z));
}

static s32 MissionCore_CountActiveMinions(u16 target_tag) {
    const void *list_raw = gRenderState_0102;
    const MissionCoreRenderList *render_list = list_raw;
    s32 actor_count = gRenderState_0103;
    s32 match_count = 0;
    s32 idx;

    for (idx = 0; idx < actor_count; idx++) {
        const MissionCoreActor *entry = render_list->entries[idx];

        if ((entry->desc_14->kind_00 == MISSION_CORE_ACTOR_KIND_1) &&
            (entry->group_tag_c4 == target_tag)) {
            match_count++;
        }
    }

    return match_count;
}

static void MissionCore_UpdateDestroyedSlotFx(
    MissionCoreActor *actor,
    MissionCoreAttackSlot *slot,
    u32 part_flag,
    f32 frame_step
) {
    if (slot->destroyed_fx_timer_08 < MISSION_CORE_SLOT_FX_TIMER_MIN_F) {
        actor->part_flags_2a4 &= ~part_flag;
    } else {
        actor->part_flags_2a4 |= part_flag;
        slot->destroyed_fx_timer_08 -= frame_step;
    }
}

void MissionCore_Update_0057(void *boss_raw, s32 owner_actor_addr) {
    MissionCoreBossState *boss_state = boss_raw;
    f32 hp_scale = MISSION_CORE_HP_SCALE_STD_F;
    s32 limb_hp;
    s32 total_hp = 0;
    u32 part_idx;
    s32 slot_idx;

    boss_state->owner_actor_00 = (MissionCoreActor *)(uintptr_t)(u32)owner_actor_addr;
    for (part_idx = 0U; part_idx < MISSION_CORE_PART_GROUP_COUNT; part_idx++) {
        boss_state->part_slots_120[part_idx].hp_00 = 0;
        RenderFx_Calc_0017(
            boss_state->part_slots_120[part_idx].fx_state_04,
            owner_actor_addr
        );
    }

    if (MissionCore_GetWorldMode() == MISSION_CORE_WORLD_MODE_ALT) {
        hp_scale = MISSION_CORE_HP_SCALE_ALT_F;
    }

    for (part_idx = 1U; part_idx < MISSION_CORE_PART_SLOT_LIMB_BASE; part_idx++) {
        boss_state->part_slots_120[part_idx].hp_00 = 0;
    }

    boss_state->max_hp_f8 = 0;
    boss_state->part_slots_120[0].hp_00 = (s32)(hp_scale * MISSION_CORE_CORE_BASE_HP_F);

    limb_hp = (s32)(hp_scale * MISSION_CORE_LIMB_BASE_HP_F);
    boss_state->part_slots_120[10].hp_00 = limb_hp;
    boss_state->part_slots_120[11].hp_00 = limb_hp;
    boss_state->part_slots_120[12].hp_00 = limb_hp;

    for (part_idx = 0U; part_idx < MISSION_CORE_PART_GROUP_COUNT; part_idx++) {
        total_hp = boss_state->max_hp_f8 + boss_state->part_slots_120[part_idx].hp_00;
        boss_state->max_hp_f8 = total_hp;
    }

    boss_state->cur_hp_f4 = total_hp;
    boss_state->spawn_timer_ec = MISSION_CORE_INIT_SPAWN_TIMER;
    boss_state->phase_8c = MISSION_CORE_PHASE_LIMBS;
    boss_state->core_max_hp_fc = boss_state->part_slots_120[0].hp_00;

    if (MissionCore_GetWorldMode() == MISSION_CORE_WORLD_MODE_ALT) {
        boss_state->spawn_base_delay_f0 = MISSION_CORE_SPAWN_DELAY_ALT;
        boss_state->max_minions_d8 = MISSION_CORE_MAX_MINIONS_ALT;
    } else {
        boss_state->spawn_base_delay_f0 = MISSION_CORE_SPAWN_DELAY_STD;
        boss_state->max_minions_d8 = MISSION_CORE_MAX_MINIONS_STD;
    }

    boss_state->spawn_set_670 = RenderSet_Update_0061(
        gSceneRegistry,
        1,
        MISSION_CORE_SPAWN_RSET_ID
    );
    Anim_Get_0001(
        gSceneRegistry,
        5,
        0,
        MISSION_CORE_AUX_ACTOR_A_ID,
        &boss_state->aux_actor_a_668,
        1
    );
    Anim_Get_0001(
        gSceneRegistry,
        5,
        0,
        MISSION_CORE_AUX_ACTOR_B_ID,
        &boss_state->aux_actor_b_66c,
        1
    );

    for (slot_idx = 0; slot_idx < MISSION_CORE_ATTACK_SLOT_COUNT; slot_idx++) {
        MissionCoreAttackSlot *slot = &boss_state->attack_slots_90[slot_idx];

        slot->charge_04 = MISSION_CORE_SLOT_CHARGE_MAX_F;
        slot->hit_cooldown_0c = 0.0f;
        slot->destroyed_fx_timer_08 = MISSION_CORE_SLOT_FX_TIMER_INIT_F;
        slot->flags_00 |= MISSION_CORE_SLOT_FLAG_ACTIVE;
    }

    boss_state->attack_slots_90[0].recover_event_10 = MISSION_CORE_EVT_SLOT0_RECOVER;
    boss_state->attack_slots_90[1].recover_event_10 = MISSION_CORE_EVT_SLOT1_RECOVER;
    boss_state->attack_slots_90[2].recover_event_10 = MISSION_CORE_EVT_SLOT2_RECOVER;
    boss_state->attack_slots_90[0].event_id_14 = MISSION_CORE_EVT_SLOT0_ATTACK;
    boss_state->attack_slots_90[1].event_id_14 = MISSION_CORE_EVT_SLOT1_ATTACK;
    boss_state->attack_slots_90[2].event_id_14 = MISSION_CORE_EVT_SLOT2_ATTACK;
}

void MissionCore_Update_0058(s32 actor_addr, void *ai_state_raw, void *hit_info_raw) {
    MissionCoreActor *actor = (MissionCoreActor *)(uintptr_t)(u32)actor_addr;
    MissionCoreAiState *ai_state = ai_state_raw;
    const MissionCoreHitInfo *hit_info = hit_info_raw;
    MissionCoreBossState *boss_state = MissionCore_GetBossState();
    u8 progress;
    s32 total_hp = 0;
    s32 health_pct;
    u32 part_idx;

    if (hit_info->target_10 != NULL) {
        for (part_idx = 0U; part_idx < MISSION_CORE_PART_GROUP_COUNT; part_idx++) {
            if ((hit_info->target_10->part_mask_6c & (1U << part_idx)) != 0U) {
                s32 fx_param = 0;
                s32 apply_damage = 0;

                if (boss_state->phase_8c == MISSION_CORE_PHASE_LIMBS) {
                    if (part_idx >= MISSION_CORE_PART_SLOT_LIMB_BASE) {
                        MissionCoreAttackSlot *slot =
                            &boss_state->attack_slots_90[part_idx - MISSION_CORE_PART_SLOT_LIMB_BASE];

                        if (((slot->flags_00 & MISSION_CORE_SLOT_FLAG_ACTIVE) != 0U) &&
                            (slot->hit_cooldown_0c < MISSION_CORE_SLOT_COOLDOWN_READY_F)) {
                            fx_param = (s32)(uintptr_t)&gMissionState_0551;
                            if (slot->charge_04 > 0.0f) {
                                slot->charge_04 -= MISSION_CORE_SLOT_CHARGE_STEP_F;
                            }
                            if (slot->charge_04 <= MISSION_CORE_SLOT_CHARGE_STEP_F) {
                                apply_damage = 1;
                            }
                            slot->hit_cooldown_0c = MISSION_CORE_SLOT_COOLDOWN_SET_F;
                        }
                    }
                } else if (boss_state->phase_8c == MISSION_CORE_PHASE_CORE) {
                    if (part_idx == 0U) {
                        apply_damage = 1;
                    }
                }

                if (apply_damage == 1) {
                    s32 cur_part_hp = boss_state->part_slots_120[part_idx].hp_00;
                    s32 applied_dmg = hit_info->damage_04;

                    fx_param = (s32)(uintptr_t)&gMissionState_0551;
                    if (cur_part_hp < applied_dmg) {
                        applied_dmg = cur_part_hp;
                    }
                    boss_state->part_slots_120[part_idx].hp_00 = cur_part_hp - applied_dmg;
                }

                if (fx_param != 0) {
                    RenderFx_Step_0018(
                        boss_state->part_slots_120[part_idx].fx_state_04,
                        fx_param
                    );
                }
            }
        }
    }

    /* Assembly checks (progress + 5) < 0x100, then writes (progress + 1) or clamps to 0xFF. */
    progress = ai_state->progress_d0;
    if (((s32)progress + MISSION_CORE_PROGRESS_CHECK_OFFSET) < MISSION_CORE_PROGRESS_LIMIT) {
        ai_state->progress_d0 = (u8)(progress + 1U);
    } else {
        ai_state->progress_d0 = MISSION_CORE_PROGRESS_MAX;
    }

    boss_state->cur_hp_f4 = 0;
    for (part_idx = 0U; part_idx < MISSION_CORE_PART_GROUP_COUNT; part_idx++) {
        total_hp = boss_state->cur_hp_f4 + boss_state->part_slots_120[part_idx].hp_00;
        boss_state->cur_hp_f4 = total_hp;
    }

    health_pct = ((total_hp >> MISSION_CORE_HP_SHIFT) * MISSION_CORE_HP_PCT_MAX) /
                 (boss_state->max_hp_f8 >> MISSION_CORE_HP_SHIFT);
    if (health_pct < 0) {
        health_pct = 0;
    } else if (health_pct > MISSION_CORE_HP_PCT_MAX) {
        health_pct = MISSION_CORE_HP_PCT_MAX;
    }

    Ai_Stub_0018(gAiState_0045, health_pct);

    if (boss_state->cur_hp_f4 <= 0) {
        WorldEvt_Update_0016(actor, ai_state_raw, MISSION_CORE_EVT_DEATH_HIT);
    }
}

void MissionCore_Update_0059(void *actor_raw, void *ai_state_raw) {
    MissionCoreActor *actor = actor_raw;
    MissionCoreAiState *ai_state = ai_state_raw;
    MissionCoreBossState *boss_state = MissionCore_GetBossState();

    gActorState_0077 = MISSION_CORE_ACTOR_MODEL_TAG;
    boss_state->owner_actor_00 = actor;

    ai_state->state_table_2c = &gMissionState_0552;
    ai_state->on_update_100 = MissionCore_Update_0060;
    ai_state->on_damage_108 = MissionCore_Update_0058;
    ai_state->on_cleanup_118 = PlayerWep_Update_0005;
    ai_state->max_hp_08 = MISSION_CORE_INIT_AI_HP;
    ai_state->cur_hp_04 = MISSION_CORE_INIT_AI_HP;
    ai_state->progress_d0 = MISSION_CORE_PROGRESS_INIT_STD;
    if (MissionCore_GetWorldMode() == MISSION_CORE_WORLD_MODE_ALT) {
        ai_state->progress_d0 = MISSION_CORE_PROGRESS_INIT_ALT;
    }

    ai_state->on_render_104 = MissionCore_Update_0095;
    ai_state->action_flags_0c = MISSION_CORE_INIT_ACTION_FLAGS;

    actor->part_flags_2a4 &= ~(MISSION_CORE_PART_FLAG_SLOT0 |
                               MISSION_CORE_PART_FLAG_SLOT2 |
                               MISSION_CORE_PART_FLAG_SLOT1);
    actor->flags_e0 &= ~(MISSION_CORE_ACTOR_FLAG_10000000 |
                         MISSION_CORE_ACTOR_FLAG_2000 |
                         MISSION_CORE_ACTOR_FLAG_10000);
    actor->desc_14->flags_14 |= MISSION_CORE_DESC_FLAG_400000;

    WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_INIT);
}

s32 MissionCore_Update_0060(s32 actor_addr, s32 ai_state_addr) {
    /*
     * Assembly receives (actor, ai_state) and has no meaningful return value;
     * game_api.h declares (s32, s32) -> s32. The limb charge-regeneration and
     * recovery tail originally split into MissionCore_Calc_0061 is inlined here.
     */
    MissionCoreActor *actor = (MissionCoreActor *)(uintptr_t)(u32)actor_addr;
    MissionCoreAiState *ai_state = (MissionCoreAiState *)(uintptr_t)(u32)ai_state_addr;
    MissionCoreBossState *boss_state = MissionCore_GetBossState();
    f32 frame_step;
    u32 part_idx;
    s32 slot_idx;

    if ((ai_state->state_desc_30 != NULL) && (ai_state->state_desc_30->on_tick_08 != NULL)) {
        ai_state->state_desc_30->on_tick_08(actor, ai_state);
    }

    if ((actor->flags_e0 & MISSION_CORE_ACTOR_FLAG_2000) == 0U) {
        return 0;
    }

    for (part_idx = 0U; part_idx < MISSION_CORE_PART_GROUP_COUNT; part_idx++) {
        RenderFx_Dispatch_0006((s32)(uintptr_t)boss_state->part_slots_120[part_idx].fx_state_04);
    }

    if ((actor->flags_e0 & MISSION_CORE_ACTOR_FLAG_10000) != 0U) {
        Vec3f delta_vec;
        Vec3f forward_dir;
        Vec3f probe_pos;
        f32 facing_yaw;

        if (boss_state->sensor_04.target_actor_04 != NULL) {
            ai_state->flags_00 &= ~MISSION_CORE_AI_FLAG_NO_TARGET;
        } else {
            ai_state->timer_8c = 0;
            ai_state->flags_00 |= MISSION_CORE_AI_FLAG_NO_TARGET;
        }

        ai_state->prev_goal_b4 = ai_state->goal_a4;
        WorldEvt_Update_0036(actor, ai_state, &boss_state->sensor_04, 1, 1);
        boss_state->target_visible_10c = (boss_state->sensor_04.target_actor_04 != NULL) ? 1 : 0;

        boss_state->cached_pos_100 = actor->pos;
        Math_Calc_0007(&delta_vec, &ai_state->prev_goal_b4.pos, &actor->pos);
        boss_state->target_dist_110 = MissionCore_Vec3Len(&delta_vec);

        facing_yaw = actor->yaw_5c;
        Math_Calc_0051(&facing_yaw);
        forward_dir.x = sinf(facing_yaw + MISSION_CORE_PI_F);
        forward_dir.y = 0.0f;
        forward_dir.z = cosf(facing_yaw + MISSION_CORE_PI_F);
        Math_Update_0011(&forward_dir);

        probe_pos.x = (f32)((f64)actor->pos.x + ((f64)forward_dir.x * MISSION_CORE_PROBE_OFFSET_D));
        probe_pos.y = (f32)((f64)actor->pos.y + ((f64)forward_dir.y * MISSION_CORE_PROBE_OFFSET_D));
        probe_pos.z = (f32)((f64)actor->pos.z + ((f64)forward_dir.z * MISSION_CORE_PROBE_OFFSET_D));
        Math_Calc_0007(&delta_vec, &ai_state->prev_goal_b4.pos, &probe_pos);
        boss_state->ref_dist_118 = MissionCore_Vec3Len(&delta_vec);

        if (boss_state->sensor_04.target_actor_04 != NULL) {
            boss_state->target_visible_10c = 1;
            boss_state->target_range_114 = boss_state->sensor_04.target_dist_24;
        } else {
            void *nearest_raw;

            boss_state->target_visible_10c = 0;
            boss_state->target_range_114 = MISSION_CORE_NO_TARGET_RANGE_F;
            nearest_raw = ActorSlot_Calc_0032(
                gRenderState_0108,
                actor->pos.x,
                actor->pos.y,
                actor->pos.z,
                NULL
            );
            if (nearest_raw != NULL) {
                MissionCoreActor *nearest_actor = nearest_raw;

                Math_Calc_0007(&delta_vec, &actor->pos, &nearest_actor->pos);
                boss_state->target_range_114 = MissionCore_Vec3Len(&delta_vec);
            }
        }
    }

    if (boss_state->phase_8c == MISSION_CORE_PHASE_LIMBS) {
        if ((boss_state->part_slots_120[10].hp_00 <= 0) &&
            (boss_state->part_slots_120[11].hp_00 <= 0) &&
            (boss_state->part_slots_120[12].hp_00 <= 0) &&
            ((boss_state->attack_slots_90[0].flags_00 & MISSION_CORE_SLOT_FLAG_ACTIVE) == 0U) &&
            ((boss_state->attack_slots_90[1].flags_00 & MISSION_CORE_SLOT_FLAG_ACTIVE) == 0U) &&
            ((boss_state->attack_slots_90[2].flags_00 & MISSION_CORE_SLOT_FLAG_ACTIVE) == 0U)) {
            boss_state->phase_8c = MISSION_CORE_PHASE_CORE;
        }
    } else if (boss_state->phase_8c == MISSION_CORE_PHASE_CORE) {
        boss_state->part_slots_120[10].hp_00 = 0;
        boss_state->part_slots_120[11].hp_00 = 0;
        boss_state->part_slots_120[12].hp_00 = 0;
    }

    if ((boss_state->phase_8c == MISSION_CORE_PHASE_CORE) &&
        (boss_state->active_minions_dc < boss_state->max_minions_d8) &&
        (boss_state->cur_hp_f4 > 0)) {
        if (boss_state->spawn_timer_ec < 0) {
            s32 hp_delay = (boss_state->part_slots_120[0].hp_00 * MISSION_CORE_SPAWN_HP_BONUS_TICKS) /
                           boss_state->core_max_hp_fc;

            boss_state->spawn_timer_ec =
                (boss_state->spawn_base_delay_f0 * MISSION_CORE_SPAWN_TICKS_PER_UNIT) + hp_delay;
            WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_SPAWN_MINION);
        } else {
            boss_state->spawn_timer_ec =
                (s32)((f32)boss_state->spawn_timer_ec - MissionCore_GetFrameStep());
        }
    }

    boss_state->active_minions_dc = MissionCore_CountActiveMinions(MISSION_CORE_MINION_TAG_D9);

    frame_step = MissionCore_GetFrameStep();
    if ((boss_state->attack_slots_90[0].flags_00 & MISSION_CORE_SLOT_FLAG_ACTIVE) == 0U) {
        MissionCore_UpdateDestroyedSlotFx(
            actor,
            &boss_state->attack_slots_90[0],
            MISSION_CORE_PART_FLAG_SLOT0,
            frame_step
        );
    } else if (boss_state->attack_slots_90[0].hit_cooldown_0c > 0.0f) {
        boss_state->attack_slots_90[0].hit_cooldown_0c -= frame_step;
    }

    if ((boss_state->attack_slots_90[1].flags_00 & MISSION_CORE_SLOT_FLAG_ACTIVE) == 0U) {
        MissionCore_UpdateDestroyedSlotFx(
            actor,
            &boss_state->attack_slots_90[1],
            MISSION_CORE_PART_FLAG_SLOT1,
            frame_step
        );
    }
    if (boss_state->attack_slots_90[1].hit_cooldown_0c > 0.0f) {
        boss_state->attack_slots_90[1].hit_cooldown_0c -= frame_step;
    }

    if ((boss_state->attack_slots_90[2].flags_00 & MISSION_CORE_SLOT_FLAG_ACTIVE) == 0U) {
        MissionCore_UpdateDestroyedSlotFx(
            actor,
            &boss_state->attack_slots_90[2],
            MISSION_CORE_PART_FLAG_SLOT2,
            frame_step
        );
    } else if (boss_state->attack_slots_90[2].hit_cooldown_0c > 0.0f) {
        boss_state->attack_slots_90[2].hit_cooldown_0c -= frame_step;
    }

    if (boss_state->phase_8c != MISSION_CORE_PHASE_LIMBS) {
        return 0;
    }

    if (((u32)ai_state->state_id_34 - MISSION_CORE_BUSY_STATE_MIN) >= MISSION_CORE_BUSY_STATE_SPAN) {
        if ((boss_state->attack_slots_90[0].charge_04 <= MISSION_CORE_SLOT_CHARGE_STEP_F) &&
            ((boss_state->attack_slots_90[0].flags_00 & MISSION_CORE_SLOT_FLAG_MASK) ==
             MISSION_CORE_SLOT_FLAG_ACTIVE)) {
            WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_SLOT0_EXPOSE);
        }

        if ((boss_state->attack_slots_90[1].charge_04 <= MISSION_CORE_SLOT_CHARGE_STEP_F) &&
            ((boss_state->attack_slots_90[1].flags_00 & MISSION_CORE_SLOT_FLAG_MASK) ==
             MISSION_CORE_SLOT_FLAG_ACTIVE)) {
            WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_SLOT1_EXPOSE);
        }

        if ((boss_state->attack_slots_90[2].charge_04 <= MISSION_CORE_SLOT_CHARGE_STEP_F) &&
            ((boss_state->attack_slots_90[2].flags_00 & MISSION_CORE_SLOT_FLAG_MASK) ==
             MISSION_CORE_SLOT_FLAG_ACTIVE)) {
            WorldEvt_Update_0016(actor, ai_state, MISSION_CORE_EVT_SLOT2_EXPOSE);
        }
    }

    if (boss_state->phase_8c != MISSION_CORE_PHASE_LIMBS) {
        return 0;
    }

    {
        f32 regen_step = MissionCore_GetFrameStep() * MISSION_CORE_SLOT_REGEN_RATE_F;

        for (slot_idx = 0; slot_idx < MISSION_CORE_ATTACK_SLOT_COUNT; slot_idx++) {
            f32 next_charge = boss_state->attack_slots_90[slot_idx].charge_04 + regen_step;

            if (next_charge > MISSION_CORE_SLOT_CHARGE_MAX_F) {
                next_charge = MISSION_CORE_SLOT_CHARGE_MAX_F;
            }
            boss_state->attack_slots_90[slot_idx].charge_04 = next_charge;
        }
    }

    if ((boss_state->phase_8c == MISSION_CORE_PHASE_LIMBS) &&
        (((u32)ai_state->state_id_34 - MISSION_CORE_BUSY_STATE_MIN) >= MISSION_CORE_BUSY_STATE_SPAN)) {
        for (slot_idx = 0; slot_idx < MISSION_CORE_ATTACK_SLOT_COUNT; slot_idx++) {
            const MissionCoreAttackSlot *slot = &boss_state->attack_slots_90[slot_idx];

            if (((slot->flags_00 & MISSION_CORE_SLOT_FLAG_ACTIVE) != 0U) &&
                ((slot->flags_00 & MISSION_CORE_SLOT_FLAG_BUSY) != 0U) &&
                (slot->charge_04 >= MISSION_CORE_SLOT_CHARGE_MAX_F)) {
                WorldEvt_Update_0016(actor, ai_state, (u8)slot->recover_event_10);
                break;
            }
        }
    }

    return 0;
}

/* Note: In the original binary, MissionCore_Calc_0061 is the tail/epilogue block of MissionCore_Update_0060 with no direct callers. */
s32 MissionCore_Calc_0061(void) {
    return 0;
}

s32 MissionCore_Update_0062(s32 actor_addr, void *ai_state_raw, s32 unused_p3, s32 unused_p4) {
    /*
     * MIPS assembly only consumes (actor, ai_state) in ($a0, $a1); unused_p3
     * and unused_p4 exist only to match game_api.h's 4-argument signature.
     */
    MissionCoreActor *actor = (MissionCoreActor *)(uintptr_t)(u32)actor_addr;
    const MissionCoreAiState *ai_state = ai_state_raw;
    const MissionCoreBossState *boss_state = MissionCore_GetBossState();

    (void)unused_p3;
    (void)unused_p4;

    if ((boss_state->phase_8c == MISSION_CORE_PHASE_LIMBS) &&
        (((boss_state->attack_slots_90[0].flags_00 & MISSION_CORE_SLOT_FLAG_BUSY) == 0U) ||
         ((boss_state->attack_slots_90[1].flags_00 & MISSION_CORE_SLOT_FLAG_BUSY) == 0U) ||
         ((boss_state->attack_slots_90[2].flags_00 & MISSION_CORE_SLOT_FLAG_BUSY) == 0U)) &&
        (boss_state->target_range_114 > MISSION_CORE_MELEE_RANGE_F)) {
        s32 roll = Math_Update_0056() % MISSION_CORE_RAND_MOD;
        s32 threshold = ((s32)ai_state->progress_d0 * MISSION_CORE_CHANCE_NUM_RANGED) /
                        MISSION_CORE_RAND_PCT_DIV;

        if ((roll < threshold) &&
            (MissionCore_AbsF(boss_state->sensor_04.target_yaw_08) <
             MISSION_CORE_ALIGN_TOL_5_DEG_F)) {
            s32 attack_evt;

            MissionCore_Get_0092(ai_state_raw);
            attack_evt = MissionCore_Update_0093();
            WorldEvt_Update_0016(actor, ai_state_raw, (u8)attack_evt);
            return 1;
        }
    }

    if (boss_state->target_range_114 <= MISSION_CORE_MELEE_RANGE_F) {
        s32 roll = Math_Update_0056() % MISSION_CORE_RAND_MOD;
        s32 threshold = ((s32)ai_state->progress_d0 * MISSION_CORE_CHANCE_NUM_MELEE) /
                        MISSION_CORE_RAND_PCT_DIV;

        if ((roll < threshold) &&
            (MissionCore_AbsF(boss_state->sensor_04.target_yaw_08) <
             MISSION_CORE_ALIGN_TOL_5_DEG_F)) {
            WorldEvt_Update_0016(actor, ai_state_raw, MISSION_CORE_EVT_MELEE_ATTACK);
            return 1;
        }
    }

    if (boss_state->target_visible_10c == 1) {
        s32 roll = Math_Update_0056() % MISSION_CORE_RAND_MOD;
        s32 threshold = ((s32)ai_state->progress_d0 * MISSION_CORE_CHANCE_NUM_RANGED) /
                        MISSION_CORE_RAND_PCT_DIV;

        if ((roll < threshold) &&
            (boss_state->target_range_114 > MISSION_CORE_MELEE_RANGE_F) &&
            (MissionCore_AbsF(boss_state->sensor_04.target_yaw_08) <
             MISSION_CORE_ALIGN_TOL_5_DEG_F)) {
            WorldEvt_Update_0016(actor, ai_state_raw, MISSION_CORE_EVT_RANGED_ATTACK);
            return 1;
        }
    }

    return 0;
}

void MissionCore_Update_0063(void *actor_raw, void *ai_state_raw) {
    const MissionCoreActor *actor = actor_raw;
    const MissionCoreAiState *ai_state = ai_state_raw;
    const MissionCoreBossState *boss_state = MissionCore_GetBossState();

    if (boss_state->cur_hp_f4 <= 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_DEATH_TICK);
        return;
    }

    if (MissionCore_Update_0062((s32)(uintptr_t)actor_raw, ai_state_raw, 0, 0) != 0) {
        return;
    }

    if ((boss_state->target_visible_10c == 1) &&
        (MissionCore_AbsF(boss_state->sensor_04.target_yaw_08) > MISSION_CORE_ALIGN_TOL_3_DEG_F)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_TURN);
    }

    if ((boss_state->target_visible_10c == 0) &&
        (ActorSlot_Calc_0032(
             gRenderState_0108,
             actor->pos.x,
             actor->pos.y,
             actor->pos.z,
             NULL
         ) != NULL)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_TURN);
    }

    if ((boss_state->target_visible_10c == 1) &&
        (MissionCore_AbsF(boss_state->sensor_04.target_yaw_08) < MISSION_CORE_ALIGN_TOL_3_DEG_F) &&
        (boss_state->target_range_114 > MISSION_CORE_CHARGE_MIN_RANGE_F) &&
        ((boss_state->target_dist_110 > boss_state->ref_dist_118) ||
         (boss_state->target_dist_110 < MISSION_CORE_CHARGE_CLOSE_DIST_F))) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_ADVANCE);
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_IDLE);
    }
}
