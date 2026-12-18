/*
 * Hive Queen boss controller, per-part health/damage tracking, minion spawning,
 * state callbacks, multi-part mesh rendering, and secondary boss projectile spawning.
 */
#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "mission/hive_queen_boss_controller.h"

static MissionHiveQueenState *MissionCore_GetQueenState(void) {
    void *raw_state = gMissionState_0723;
    return raw_state;
}

static MissionSecondaryBossState *MissionCore_GetSecondaryBossState(void) {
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

static s32 MissionCore_GetFrameBufIndex(void) {
    const void *raw_slot = kBootTable_0027;
    const MissionCoreIntSlot *slot = raw_slot;
    return slot->value;
}

static void MissionCore_ResetFogMode(void) {
    void *raw_slot = kBootTable_0018;
    MissionCoreWordSlot *slot = raw_slot;
    slot->value = 0U;
}

static s32 MissionCore_FloatToBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static s32 MissionCore_CountActiveActorsByTag(u16 target_tag) {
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

void MissionCore_Update_0041(void *actor_raw, s32 render_set_id, s32 actor_type_id) {
    const MissionCoreActor *actor = actor_raw;
    MissionHiveQueenState *queen = MissionCore_GetQueenState();
    f32 spawn_yaw = Math_Update_0064(MISSION_CORE_YAW_MIN_F, MISSION_CORE_YAW_MAX_F);
    Vec3f spawn_vel = { 0.0f, 0.0f, 0.0f };
    Vec3f spawn_scale = {
        MISSION_CORE_SCALE_DEFAULT_F,
        MISSION_CORE_SCALE_DEFAULT_F,
        MISSION_CORE_SCALE_DEFAULT_F
    };
    Vec3f spawn_pos;
    void *nearest_raw;
    s32 sector_handle = 0;
    s32 spawned;

    if (actor_type_id == MISSION_CORE_MINION_TAG_D3) {
        spawn_scale.x = MISSION_CORE_SCALE_D3_F;
        spawn_scale.y = MISSION_CORE_SCALE_D3_F;
        spawn_scale.z = MISSION_CORE_SCALE_D3_F;
    }
    if (actor_type_id == MISSION_CORE_MINION_TAG_D2) {
        spawn_scale.x = MISSION_CORE_SCALE_D2_F;
        spawn_scale.y = MISSION_CORE_SCALE_D2_F;
        spawn_scale.z = MISSION_CORE_SCALE_D2_F;
    }

    spawn_pos = actor->pos_04;
    nearest_raw = ActorSlot_Calc_0032(
        gRenderState_0108,
        actor->pos_04.x,
        actor->pos_04.y,
        actor->pos_04.z,
        NULL
    );
    if (nearest_raw != NULL) {
        MissionCoreActor *nearest_actor = nearest_raw;
        Vec3f dir_vec;

        Math_Calc_0007(&dir_vec, &spawn_pos, &nearest_actor->pos_04);
        spawn_yaw = Math_Update_0005(&dir_vec) + MISSION_CORE_PI_F;
    }

    AnimPose_Update_0171(
        queen->owner_00,
        spawn_pos.x,
        spawn_pos.y,
        spawn_pos.z,
        &spawn_pos,
        &sector_handle,
        0,
        0
    );

    spawn_pos.y = MISSION_CORE_SPAWN_HEIGHT_F;
    spawned = Anim_Update_0045(
        &gRenderState_0105,
        MISSION_CORE_INVALID_ID,
        actor_type_id,
        render_set_id,
        MISSION_CORE_INVALID_ID,
        sector_handle,
        MissionCore_FloatToBits(spawn_pos.x),
        MissionCore_FloatToBits(spawn_pos.y),
        MissionCore_FloatToBits(spawn_pos.z),
        spawn_yaw,
        MissionCore_FloatToBits(spawn_vel.x),
        MissionCore_FloatToBits(spawn_vel.y),
        MissionCore_FloatToBits(spawn_vel.z),
        MissionCore_FloatToBits(spawn_scale.x),
        MissionCore_FloatToBits(spawn_scale.y),
        MissionCore_FloatToBits(spawn_scale.z),
        &queen->spawn_active_count_0c
    );
    if (spawned != 0) {
        queen->spawn_total_count_10 += 1;
    }
}

void MissionCore_Update_0042(void *queen_raw, void *owner_raw) {
    MissionHiveQueenState *queen = queen_raw;
    MissionCoreActor *owner = owner_raw;
    f32 health_scale = MISSION_CORE_HP_SCALE_DEFAULT_F;
    s32 total_health = 0;
    u32 part_idx;

    queen->owner_00 = owner;
    for (part_idx = 0U; part_idx < MISSION_CORE_QUEEN_PART_COUNT; part_idx++) {
        queen->parts_28[part_idx].health_00 = 0;
        RenderFx_Calc_0017(
            queen->parts_28[part_idx].fx_state_04,
            (s32)(uintptr_t)owner_raw
        );
    }

    if (MissionCore_GetWorldMode() == MISSION_CORE_WORLD_MODE_ALT) {
        health_scale = MISSION_CORE_HP_SCALE_ALT_F;
    }

    for (part_idx = 0U; part_idx < MISSION_CORE_QUEEN_PART_COUNT; part_idx++) {
        queen->parts_28[part_idx].health_00 = 0;
    }
    queen->parts_28[MISSION_CORE_QUEEN_CORE_PART_IDX].health_00 =
        (s32)(health_scale * MISSION_CORE_QUEEN_BASE_HP_F);

    queen->max_health_24 = 0;
    for (part_idx = 0U; part_idx < MISSION_CORE_QUEEN_PART_COUNT; part_idx++) {
        total_health = queen->max_health_24 + queen->parts_28[part_idx].health_00;
        queen->max_health_24 = total_health;
    }

    queen->cur_health_20 = total_health;
    queen->max_active_minions_08 = MISSION_CORE_QUEEN_MAX_MINIONS;
    queen->spawn_timer_18 = MISSION_CORE_INIT_SPAWN_TIMER_F;
    if (MissionCore_GetWorldMode() == MISSION_CORE_WORLD_MODE_ALT) {
        queen->spawn_interval_scale_1c = MISSION_CORE_INTERVAL_SCALE_ALT_F;
    } else {
        queen->spawn_interval_scale_1c = MISSION_CORE_INTERVAL_SCALE_STD_F;
    }

    queen->spawn_set_a_4a8 = RenderSet_Update_0061(gSceneRegistry, 1, MISSION_CORE_RSET_SPAWN_A);
    queen->spawn_set_b_4ac = RenderSet_Update_0061(gSceneRegistry, 1, MISSION_CORE_RSET_SPAWN_B);
    queen->spawn_set_c_4b0 = RenderSet_Update_0061(gSceneRegistry, 1, MISSION_CORE_RSET_SPAWN_C);
    Anim_Get_0001(gSceneRegistry, 5, 0, MISSION_CORE_LINKED_ID_A, &queen->linked_actor_a_4a0, 1);
    Anim_Get_0001(gSceneRegistry, 5, 0, MISSION_CORE_LINKED_ID_B, &queen->linked_actor_b_4a4, 1);
}

void MissionCore_Update_0043(void *actor_raw, void *ai_state_raw, void *hit_info_raw) {
    const MissionCoreHitInfo *hit_info = hit_info_raw;
    MissionHiveQueenState *queen = MissionCore_GetQueenState();
    s32 health_pct;
    u32 part_idx;

    if (hit_info->target_10 != NULL) {
        for (part_idx = 0U; part_idx < MISSION_CORE_QUEEN_PART_COUNT; part_idx++) {
            if ((hit_info->target_10->part_mask_6c & (1U << part_idx)) != 0U) {
                s32 cur_part_hp = queen->parts_28[part_idx].health_00;
                s32 applied_dmg = hit_info->damage_04;

                if (cur_part_hp < applied_dmg) {
                    applied_dmg = cur_part_hp;
                }
                queen->parts_28[part_idx].health_00 = cur_part_hp - applied_dmg;
                if (part_idx == MISSION_CORE_QUEEN_CORE_PART_IDX) {
                    RenderFx_Step_0018(
                        queen->parts_28[MISSION_CORE_QUEEN_CORE_PART_IDX].fx_state_04,
                        (s32)(uintptr_t)&gMissionState_0549
                    );
                }
            }
        }
    }

    queen->cur_health_20 = 0;
    for (part_idx = 0U; part_idx < MISSION_CORE_QUEEN_PART_COUNT; part_idx++) {
        queen->cur_health_20 += queen->parts_28[part_idx].health_00;
    }

    if (queen->parts_28[MISSION_CORE_QUEEN_CORE_PART_IDX].health_00 <= 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_03);
    }

    health_pct = ((queen->cur_health_20 >> MISSION_CORE_HP_SHIFT) * MISSION_CORE_HP_PCT_MAX) /
                 (queen->max_health_24 >> MISSION_CORE_HP_SHIFT);
    if (health_pct < 0) {
        health_pct = 0;
    } else if (health_pct > MISSION_CORE_HP_PCT_MAX) {
        health_pct = MISSION_CORE_HP_PCT_MAX;
    }

    Ai_Stub_0018(gAiState_0045, health_pct);
}

void MissionCore_Update_0044(void *actor_raw, void *ai_state_raw) {
    const MissionCoreAiState *ai_state = ai_state_raw;
    MissionHiveQueenState *queen = MissionCore_GetQueenState();
    s32 active_count;
    u32 part_idx;

    if ((ai_state->state_desc_30 != NULL) && (ai_state->state_desc_30->on_tick_08 != NULL)) {
        ai_state->state_desc_30->on_tick_08(actor_raw, ai_state_raw);
    }

    for (part_idx = 0U; part_idx < MISSION_CORE_QUEEN_PART_COUNT; part_idx++) {
        RenderFx_Dispatch_0006((s32)(uintptr_t)queen->parts_28[part_idx].fx_state_04);
    }

    active_count =
        MissionCore_CountActiveActorsByTag(MISSION_CORE_MINION_TAG_D7) +
        MissionCore_CountActiveActorsByTag(MISSION_CORE_MINION_TAG_D3) +
        MissionCore_CountActiveActorsByTag(MISSION_CORE_MINION_TAG_D2);
    queen->active_minion_count_04 = active_count;

    if (queen->spawn_timer_18 < 0.0f) {
        if (active_count < queen->max_active_minions_08) {
            s8 state_id = ai_state->state_id_34;

            if ((state_id > MISSION_CORE_STATE_ACTIVE_MIN) &&
                (state_id < MISSION_CORE_STATE_ACTIVE_MAX)) {
                s32 rand_val = Math_Update_0056();

                queen->spawn_timer_18 =
                    (queen->spawn_interval_scale_1c * MISSION_CORE_SPAWN_INTERVAL_BASE_F) +
                    (f32)(rand_val % MISSION_CORE_SPAWN_JITTER_MOD);
                WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_04);
            }
        }
    } else {
        queen->spawn_timer_18 -= MissionCore_GetFrameStep();
    }
}

void MissionCore_Update_0045(void *actor_raw, void *ai_state_raw) {
    const MissionCoreActor *actor = actor_raw;
    const MissionCoreAiState *ai_state = ai_state_raw;
    MissionHiveQueenState *queen = MissionCore_GetQueenState();
    s16 expected_anim = RenderMesh_Update_0021(
        actor_raw,
        MISSION_CORE_ANIM_TAG_5605,
        MISSION_CORE_INVALID_ID
    );

    if ((actor->anim_id_e8 == expected_anim) &&
        (MISSION_CORE_ANIM_TRIGGER_FRAME_F <= actor->anim_frame_e4) &&
        (queen->spawn_triggered_14 == 0)) {
        s32 render_set_id;
        s32 minion_tag;
        s32 roll;

        queen->spawn_triggered_14 = 1;
        if (MissionCore_GetWorldMode() == MISSION_CORE_WORLD_MODE_ALT) {
            roll = Math_Update_0056() % MISSION_CORE_SPAWN_ROLL_MOD;
            if (roll < MISSION_CORE_SPAWN_ROLL_HALF) {
                render_set_id = queen->spawn_set_a_4a8;
                minion_tag = MISSION_CORE_MINION_TAG_D3;
            } else {
                render_set_id = queen->spawn_set_b_4ac;
                minion_tag = MISSION_CORE_MINION_TAG_D2;
            }
        } else {
            roll = Math_Update_0056() % MISSION_CORE_SPAWN_ROLL_MOD;
            if (roll < MISSION_CORE_SPAWN_ROLL_HALF) {
                render_set_id = queen->spawn_set_a_4a8;
                minion_tag = MISSION_CORE_MINION_TAG_D7;
            } else {
                render_set_id = queen->spawn_set_c_4b0;
                minion_tag = MISSION_CORE_MINION_TAG_D2;
            }
        }
        MissionCore_Update_0041(actor_raw, render_set_id, minion_tag);
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_01);
    }
}

void MissionCore_Update_0046(void *actor_raw, void *ai_state_raw) {
    MissionCoreActor *actor = actor_raw;
    MissionCoreAiState *ai_state = ai_state_raw;
    MissionHiveQueenState *queen = MissionCore_GetQueenState();

    gActorState_0077 = MISSION_CORE_QUEEN_ACTOR_ID;
    queen->owner_00 = actor;
    ai_state->state_table_2c = &gMissionState_0550;
    ai_state->update_cb_100 = MissionCore_Update_0044;
    ai_state->damage_cb_108 = MissionCore_Update_0043;
    ai_state->weapon_cb_118 = PlayerWep_Update_0005;
    ai_state->health_max_08 = MISSION_CORE_QUEEN_INIT_HP_MASK;
    ai_state->health_cur_04 = MISSION_CORE_QUEEN_INIT_HP_MASK;
    ai_state->aggression_d0 = MISSION_CORE_QUEEN_AGGRO_DEFAULT;
    if (MissionCore_GetWorldMode() == MISSION_CORE_WORLD_MODE_ALT) {
        ai_state->aggression_d0 = MISSION_CORE_QUEEN_AGGRO_ALT;
    }

    ai_state->render_cb_104 = MissionCore_Update_0055;
    ai_state->part_mask_0c = MISSION_CORE_QUEEN_INIT_PART_MASK;
    actor->status_flags_e0 =
        (actor->status_flags_e0 & ~MISSION_CORE_ACTOR_FLAG_10000000) |
        MISSION_CORE_ACTOR_FLAG_01000000;
    WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_00);
}

void MissionCore_Update_0047(void *actor_raw, s32 unused_param) {
    MissionHiveQueenState *queen = MissionCore_GetQueenState();

    (void)unused_param;

    MissionCore_Update_0042(gMissionState_0723, actor_raw);
    queen->linked_actor_a_4a0->status_flags_e0 |= MISSION_CORE_ACTOR_FLAG_2000;
    queen->linked_actor_b_4a4->status_flags_e0 &= ~MISSION_CORE_ACTOR_FLAG_2000;
    Ai_Update_0016(
        gAiState_0045,
        (s32)(uintptr_t)actor_raw,
        (s32)(uintptr_t)MISSION_CORE_HIVE_QUEEN_LABEL
    );
}

void MissionCore_Update_0048(void) {
    /*
     * In MIPS asm this state callback receives (actor, ai_state) in ($a0, $a1)
     * and forwards both to WorldEvt_Update_0016($a0, $a1, 1); game_api.h
     * declares a void(void) signature with no direct callers in the binary.
     */
    WorldEvt_Update_0016(NULL, NULL, MISSION_CORE_EVT_01);
}

void MissionCore_Update_0049(void *ai_state_raw) {
    /*
     * In MIPS asm this state callback receives (actor, ai_state) in ($a0, $a1)
     * and forwards both to WorldEvt_Update_0016($a0, $a1, 1); game_api.h
     * declares a 1-arg signature carrying ai_state with no direct callers.
     */
    const MissionCoreAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(NULL, ai_state_raw, MISSION_CORE_EVT_01);
    }
}

void MissionCore_Update_0050(void *ai_state_raw) {
    /*
     * In MIPS asm this state callback receives (actor, ai_state) in ($a0, $a1)
     * and forwards both to WorldEvt_Update_0016($a0, $a1, 1); game_api.h
     * declares a 1-arg signature carrying ai_state with no direct callers.
     */
    const MissionCoreAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(NULL, ai_state_raw, MISSION_CORE_EVT_01);
    }
}

void MissionCore_Update_0051(void *actor_raw, void *ai_state_raw) {
    const MissionCoreActor *actor = actor_raw;
    MissionCoreAiState *ai_state = ai_state_raw;
    s16 expected_anim = RenderMesh_Update_0021(
        actor_raw,
        MISSION_CORE_ANIM_TAG_5603,
        MISSION_CORE_INVALID_ID
    );

    if ((actor->anim_id_e8 == expected_anim) &&
        (MISSION_CORE_ANIM_TRIGGER_FRAME_F <= actor->anim_frame_e4)) {
        ai_state->part_mask_0c =
            (ai_state->part_mask_0c & ~MISSION_CORE_PART_MASK_BIT_1) |
            MISSION_CORE_PART_MASK_BIT_2;
    }

    if (ai_state->phase_ready_cf != 0) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, MISSION_CORE_EVT_05);
    }
}

void MissionCore_Step_0052(void) {
    /* Clears MissionHiveQueenState::spawn_triggered_14 (aliased by gMissionState_0724). */
    gMissionState_0724 = 0;
}

void MissionCore_Update_0053(void *ai_state_raw) {
    /*
     * In MIPS asm this state callback receives (actor, ai_state) in ($a0, $a1)
     * and ignores $a0; game_api.h declares a 1-arg signature carrying ai_state.
     */
    MissionCoreAiState *ai_state = ai_state_raw;
    void *linked_actor_raw = NULL;
    MissionCoreActor *linked_actor;

    Anim_Get_0001(
        gSceneRegistry,
        MISSION_CORE_LINKED_ACTOR_TAG_D6,
        1,
        MISSION_CORE_INVALID_ID,
        &linked_actor_raw,
        1
    );
    linked_actor = linked_actor_raw;
    WorldEvt_Update_0016(linked_actor, &linked_actor->ai_state_150, MISSION_CORE_EVT_02);
    ai_state->damage_cb_108 = NULL;
}

void MissionCore_Update_0054(void *ai_state_raw) {
    /*
     * In MIPS asm this callback receives (actor, ai_state) in ($a0, $a1),
     * clears ai_state->update_cb_100, and calls PlayerWep_Update_0022($a0);
     * game_api.h declares a 1-arg signature with no direct callers in the binary.
     */
    MissionCoreAiState *ai_state = ai_state_raw;

    ai_state->update_cb_100 = NULL;
    PlayerWep_Update_0022(NULL);
}

void MissionCore_Update_0055(void *actor_raw, void *render_desc_raw) {
    /*
     * In MIPS asm this render callback receives (actor, unused_pose, render_desc)
     * in ($a0, $a1, $a2) and ignores $a1, matching game_api.h's 2-arg declaration.
     */
    MissionCoreActor *actor = actor_raw;
    const MissionCoreRenderDesc *render_desc = render_desc_raw;
    MissionHiveQueenState *queen = MissionCore_GetQueenState();
    u32 part_mask = queen->owner_00->ai_state_150.part_mask_0c;
    u32 part_idx;

    for (part_idx = 0U; part_idx < MISSION_CORE_QUEEN_PART_COUNT; part_idx++) {
        if ((part_mask & (1U << part_idx)) != 0U) {
            s32 frame_idx;

            RenderFx_Calc_0019(queen->parts_28[part_idx].fx_state_04);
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

void MissionCore_Update_0056(void *actor_raw, s32 render_set_id) {
    /*
     * In MIPS asm this spawner receives (actor, unused_arg, render_set_id) in
     * ($a0, $a1, $a2) and ignores $a1, matching game_api.h's 2-arg declaration.
     */
    const MissionCoreActor *actor = actor_raw;
    MissionSecondaryBossState *boss = MissionCore_GetSecondaryBossState();
    f32 spawn_yaw = Math_Update_0064(MISSION_CORE_YAW_MIN_F, MISSION_CORE_YAW_MAX_F);
    Vec3f spawn_vel = { 0.0f, 0.0f, 0.0f };
    Vec3f spawn_scale = {
        MISSION_CORE_SCALE_DEFAULT_F,
        MISSION_CORE_SCALE_DEFAULT_F,
        MISSION_CORE_SCALE_DEFAULT_F
    };
    Vec3f spawn_pos = actor->pos_04;
    Vec3f offset_vec;
    s32 sector_handle = 0;
    f32 yaw_angle;
    f32 facing_angle;

    AnimPose_Update_0171(
        boss->root_actor_00,
        spawn_pos.x,
        spawn_pos.y,
        spawn_pos.z,
        &spawn_pos,
        &sector_handle,
        0,
        0
    );

    yaw_angle = actor->yaw_5c;
    Math_Calc_0051(&yaw_angle);
    facing_angle = yaw_angle + MISSION_CORE_PI_F;

    offset_vec.x = -(sinf(facing_angle) * MISSION_CORE_SECONDARY_OFFSET_Z_F);
    offset_vec.y = 0.0f;
    offset_vec.z = -(cosf(facing_angle) * MISSION_CORE_SECONDARY_OFFSET_Z_F);

    spawn_pos.x += offset_vec.x;
    spawn_pos.y += offset_vec.y;
    spawn_pos.z += offset_vec.z;

    Anim_Update_0045(
        &gRenderState_0105,
        MISSION_CORE_INVALID_ID,
        MISSION_CORE_SPAWN_TAG_D9,
        render_set_id,
        MISSION_CORE_INVALID_ID,
        sector_handle,
        MissionCore_FloatToBits(spawn_pos.x),
        MissionCore_FloatToBits(spawn_pos.y),
        MissionCore_FloatToBits(spawn_pos.z),
        spawn_yaw,
        MissionCore_FloatToBits(spawn_vel.x),
        MissionCore_FloatToBits(spawn_vel.y),
        MissionCore_FloatToBits(spawn_vel.z),
        MissionCore_FloatToBits(spawn_scale.x),
        MissionCore_FloatToBits(spawn_scale.y),
        MissionCore_FloatToBits(spawn_scale.z),
        &boss->spawn_active_count_e4
    );
}
