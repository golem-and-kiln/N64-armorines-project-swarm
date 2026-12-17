/*
 * Swarm AI mission and boss encounter callbacks for floor-snapping transitions,
 * multi-part boss rendering, anchor selection, damage routing, and minion spawning.
 */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "ai/boss_floor_snap_render.h"

static SwarmAiMissionBossState *SwarmAi_GetMissionBossState(void) {
    void *raw_state = gMissionState_0727;
    return raw_state;
}

static SwarmAiBossState *SwarmAi_GetBossState(void) {
    void *raw_state = gAiState_0062;
    return raw_state;
}

static s32 SwarmAi_GetFrameCounter(void) {
    const void *raw_counter = kBootTable_0028;
    const SwarmAiIntSlot *slot = raw_counter;
    return slot->value;
}

static s32 SwarmAi_GetFrameBufIndex(void) {
    const void *raw_index = kBootTable_0027;
    const SwarmAiIntSlot *slot = raw_index;
    return slot->value;
}

static void SwarmAi_ResetFogMode(void) {
    void *raw_fog = kBootTable_0018;
    SwarmAiWordSlot *slot = raw_fog;
    slot->value = 0U;
}

static s32 SwarmAi_GetWorldMode(void) {
    const void *raw_mode = gWorldState_0094;
    const SwarmAiIntSlot *slot = raw_mode;
    return slot->value;
}

static s32 SwarmAi_FloatToBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

void SwarmAi_Update_0033(void *actor_raw, void *ai_state_raw) {
    SwarmAiActor *actor = actor_raw;
    const SwarmAiState *ai_state = ai_state_raw;

    if (ai_state->phase_ready_cf != 0) {
        const SwarmAiMissionBossState *mission_state = SwarmAi_GetMissionBossState();
        Vec3f sample_pos;
        s32 sector_handle;
        u8 event_id;

        actor->status_flags_e0 |= SWARM_AI_ACTOR_FLAG_10000;
        sample_pos = actor->pos;
        sector_handle = WorldGrid_Update_0018(gSceneRegistry, &sample_pos);
        actor->floor_sector_10 = sector_handle;

        if (sector_handle != 0) {
            SwarmAiFloorSector *sector = (SwarmAiFloorSector *)(uintptr_t)(u32)sector_handle;

            sample_pos.y = ActorFx_Update_0027(sector, sample_pos.x, sample_pos.z);
            RenderMesh_Update_0025(actor_raw, &sample_pos);
        }

        switch (mission_state->state_mode_504) {
            case SWARM_AI_MISSION_MODE_2:
                event_id = SWARM_AI_EVT_19;
                break;
            case SWARM_AI_MISSION_MODE_4:
                event_id = SWARM_AI_EVT_1A;
                break;
            default:
                event_id = SWARM_AI_EVT_12;
                break;
        }
        WorldEvt_Update_0016(actor_raw, ai_state_raw, event_id);
    }
}

void SwarmAi_Update_0034(s32 actor_addr) {
    SwarmAiActor *actor = (SwarmAiActor *)(uintptr_t)(u32)actor_addr;
    SwarmAiMissionBossState *mission_state = SwarmAi_GetMissionBossState();
    s32 actor_idx;

    mission_state->timer_deadline_488 = SwarmAi_GetFrameCounter() + SWARM_AI_DEADLINE_OFFSET;
    for (actor_idx = 0; actor_idx < mission_state->linked_actor_count_500; actor_idx++) {
        SwarmAiActor *linked_actor = mission_state->linked_actors_49c[actor_idx];

        WorldEvt_Update_0016(linked_actor, &linked_actor->ai_state_150, SWARM_AI_EVT_66);
    }
    RenderMesh_Get_0045(actor);
}

void SwarmAi_Update_0035(s32 actor_addr) {
    SwarmAiActor *actor = (SwarmAiActor *)(uintptr_t)(u32)actor_addr;

    MissionCore_Calc_0098();
    RenderMesh_Get_0045(actor);
}

void SwarmAi_Update_0036(s32 boss_state_addr) {
    SwarmAiMissionBossState *mission_state =
        (SwarmAiMissionBossState *)(uintptr_t)(u32)boss_state_addr;
    u32 part_idx;

    for (part_idx = 0U; part_idx < SWARM_AI_MISSION_PART_COUNT; part_idx++) {
        RenderFx_Dispatch_0006((s32)(uintptr_t)mission_state->parts_3c[part_idx].fx_state_04);
    }
}

void SwarmAi_Update_0037(void *actor_raw, s32 pose_addr, void *render_desc_raw) {
    SwarmAiActor *actor = actor_raw;
    SwarmAiPoseStub *pose = (SwarmAiPoseStub *)(uintptr_t)(u32)pose_addr;
    SwarmAiRenderDesc *render_desc = render_desc_raw;
    SwarmAiMissionBossState *mission_state = SwarmAi_GetMissionBossState();
    u32 part_mask = mission_state->owner_00->ai_state_150.part_mask_0c;
    u32 part_idx;

    for (part_idx = 0U; part_idx < SWARM_AI_MISSION_PART_COUNT; part_idx++) {
        if ((part_mask & (1U << part_idx)) != 0U) {
            s32 frame_idx;

            render_desc->group_idx_18 = (s32)part_idx;
            render_desc->shadow_group_idx_1c = (s32)part_idx;
            RenderMesh_Update_0035(actor_raw, pose, render_desc_raw);
            RenderFx_Calc_0019(mission_state->parts_3c[part_idx].fx_state_04);
            RenderFx_Calc_0007();

            frame_idx = SwarmAi_GetFrameBufIndex();
            CoreCtx_Update_0004(
                render_desc->model_handle_0c,
                actor->mtx_addr_a4,
                1,
                (s32)(uintptr_t)&actor->frame_lights_120[frame_idx],
                NULL,
                (s32)part_idx,
                (s32)actor->ai_state_150.anim_state_11
            );
            SwarmAi_ResetFogMode();
        }
    }
}

s32 SwarmAi_Update_0038(void *actor_raw) {
    const SwarmAiActor *actor = actor_raw;
    SwarmAiBossState *boss_state = SwarmAi_GetBossState();
    s32 best_anchor_idx = boss_state->active_anchor_idx_f8;
    SwarmAiActor *target;
    s32 anchor_idx;

    for (anchor_idx = SWARM_AI_ANCHOR_COUNT - 1; anchor_idx >= 0; anchor_idx--) {
        boss_state->anchors_fc[anchor_idx].dist_0c = SWARM_AI_DIST_UNSET_F;
    }

    target = ActorSlot_Calc_0032(
        gRenderState_0108,
        actor->pos.x,
        actor->pos.y,
        actor->pos.z,
        NULL
    );
    if (target != NULL) {
        s32 best_dist = SWARM_AI_MAX_DIST_INT;

        for (anchor_idx = 0; anchor_idx < SWARM_AI_ANCHOR_COUNT; anchor_idx++) {
            Vec3f delta;

            Math_Calc_0007(&delta, &boss_state->anchors_fc[anchor_idx].pos, &target->pos);
            boss_state->anchors_fc[anchor_idx].dist_0c = sqrtf(
                (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z)
            );
        }

        best_anchor_idx = boss_state->active_anchor_idx_f8;
        for (anchor_idx = 0; anchor_idx < SWARM_AI_ANCHOR_COUNT; anchor_idx++) {
            f32 dist = boss_state->anchors_fc[anchor_idx].dist_0c;

            if ((dist != SWARM_AI_DIST_UNSET_F) && (dist < (f32)best_dist)) {
                best_anchor_idx = anchor_idx;
                best_dist = (s32)dist;
            }
        }
    }

    return best_anchor_idx;
}

void SwarmAi_Update_0039(void *boss_state_raw, void *actor_raw, void *ai_state_raw) {
    SwarmAiBossState *boss_state = boss_state_raw;
    SwarmAiActor *actor = actor_raw;
    SwarmAiState *ai_state = ai_state_raw;
    f32 health_scale = SWARM_AI_HP_SCALE_DEFAULT_F;
    s32 limb_hp;
    s32 core_hp;
    s32 total_health = 0;
    s32 selected_anchor;
    Vec3f *anchor_pos;
    SwarmAiActor *target;
    u32 part_idx;
    s32 idx;

    boss_state->owner_00 = actor;
    boss_state->ai_state_04 = ai_state;

    for (part_idx = 0U; part_idx < SWARM_AI_BOSS_PART_COUNT; part_idx++) {
        boss_state->parts_170[part_idx].health_00 = 0;
        RenderFx_Calc_0017(
            boss_state->parts_170[part_idx].fx_state_04,
            (s32)(uintptr_t)actor_raw
        );
    }

    if (SwarmAi_GetWorldMode() == SWARM_AI_WORLD_MODE_ALT) {
        health_scale = SWARM_AI_HP_SCALE_ALT_F;
    }

    boss_state->parts_170[3].health_00 = 0;
    boss_state->parts_170[4].health_00 = 0;
    boss_state->parts_170[5].health_00 = 0;
    boss_state->parts_170[6].health_00 = 0;
    boss_state->parts_170[7].health_00 = 0;
    boss_state->parts_170[8].health_00 = 0;
    boss_state->parts_170[10].health_00 = 0;
    boss_state->max_health_d4 = 0;

    limb_hp = (s32)(health_scale * SWARM_AI_LIMB_BASE_HP_F) << SWARM_AI_HP_SHIFT;
    core_hp = (s32)(health_scale * SWARM_AI_CORE_BASE_HP_F) << SWARM_AI_HP_SHIFT;
    boss_state->limb_max_health_d8 = limb_hp;
    boss_state->core_max_health_dc = core_hp;
    boss_state->parts_170[SWARM_AI_BOSS_PART_CORE].health_00 = core_hp;
    boss_state->parts_170[SWARM_AI_BOSS_PART_LIMB_A].health_00 = limb_hp;
    boss_state->parts_170[SWARM_AI_BOSS_PART_LIMB_B].health_00 = limb_hp;
    boss_state->parts_170[SWARM_AI_BOSS_PART_FINAL].health_00 =
        (s32)(health_scale * SWARM_AI_FINAL_BASE_HP_F) << SWARM_AI_HP_SHIFT;

    for (part_idx = 0U; part_idx < SWARM_AI_BOSS_PART_COUNT; part_idx++) {
        total_health = boss_state->max_health_d4 + boss_state->parts_170[part_idx].health_00;
        boss_state->max_health_d4 = total_health;
    }

    boss_state->phase_08 = SWARM_AI_BOSS_PHASE_0;
    boss_state->active_minion_count_e0 = 0;
    boss_state->spawned_minion_total_e4 = 0;
    boss_state->idle_trigger_flag_9c = 0;
    boss_state->no_target_timer_a0 = 0;
    boss_state->hit_count_a4 = 0;
    boss_state->left_limb_alive_0c = 1;
    boss_state->right_limb_alive_10 = 1;
    boss_state->spawn_cycle_idx_13c = 0;
    boss_state->cur_health_d0 = total_health;
    boss_state->spawn_timer_ec = SWARM_AI_INIT_SPAWN_TIMER_F;

    boss_state->spawn_set_a_f0 = RenderSet_Update_0061(gSceneRegistry, 1, SWARM_AI_RSET_SPAWN_A);
    boss_state->spawn_set_b_f4 = RenderSet_Update_0061(gSceneRegistry, 1, SWARM_AI_RSET_SPAWN_B);

    for (idx = SWARM_AI_ANCHOR_COUNT - 1; idx >= 0; idx--) {
        boss_state->anchor_nodes_130[idx] = NULL;
    }
    boss_state->anchor_node_count_12c = Anim_Get_0001(
        gSceneRegistry,
        SWARM_AI_NODE_TAG_ANCHOR,
        SWARM_AI_NODE_GROUP_9,
        SWARM_AI_INVALID_ID,
        boss_state->anchor_nodes_130,
        SWARM_AI_ANCHOR_COUNT
    );

    for (idx = 0; idx < SWARM_AI_ANCHOR_COUNT; idx++) {
        boss_state->anchors_fc[idx].pos = boss_state->anchor_nodes_130[idx]->pos;
    }

    boss_state->center_pos_140.x =
        (boss_state->anchors_fc[0].pos.x + boss_state->anchors_fc[1].pos.x +
         boss_state->anchors_fc[2].pos.x) * SWARM_AI_ONE_THIRD_F;
    boss_state->center_pos_140.y =
        (boss_state->anchors_fc[0].pos.y + boss_state->anchors_fc[1].pos.y +
         boss_state->anchors_fc[2].pos.y) * SWARM_AI_ONE_THIRD_F;
    boss_state->center_pos_140.z =
        (boss_state->anchors_fc[0].pos.z + boss_state->anchors_fc[1].pos.z +
         boss_state->anchors_fc[2].pos.z) * SWARM_AI_ONE_THIRD_F;

    for (idx = SWARM_AI_SPAWN_NODE_COUNT - 1; idx >= 0; idx--) {
        boss_state->spawn_nodes_150[idx] = NULL;
    }
    boss_state->spawn_node_count_14c = Anim_Get_0001(
        gSceneRegistry,
        SWARM_AI_NODE_TAG_SPAWN,
        SWARM_AI_NODE_GROUP_9,
        SWARM_AI_INVALID_ID,
        boss_state->spawn_nodes_150,
        SWARM_AI_SPAWN_NODE_COUNT
    );

    selected_anchor = Math_Update_0056() % SWARM_AI_ANCHOR_COUNT;
    boss_state->active_anchor_idx_f8 = selected_anchor;
    anchor_pos = &boss_state->anchors_fc[selected_anchor].pos;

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
        actor->yaw_5c = Math_Update_0005(&aim_delta) + SWARM_AI_PI_F;
    }

    for (idx = SWARM_AI_AUX_NODE_COUNT - 1; idx >= 0; idx--) {
        boss_state->aux_nodes_160[idx] = NULL;
    }
    boss_state->aux_node_count_15c = Anim_Get_0001(
        gSceneRegistry,
        SWARM_AI_NODE_TAG_AUX,
        SWARM_AI_NODE_GROUP_7,
        SWARM_AI_INVALID_ID,
        boss_state->aux_nodes_160,
        SWARM_AI_AUX_NODE_COUNT
    );
}

void SwarmAi_Update_0040(void *actor_raw, void *ai_state_raw, void *hit_info_raw) {
    const SwarmAiState *ai_state = ai_state_raw;
    const SwarmAiHitInfo *hit_info = hit_info_raw;
    SwarmAiBossState *boss_state = SwarmAi_GetBossState();
    void *fx_step_arg = NULL;
    s32 health_pct;
    s8 state_id;
    u32 part_idx;

    if ((boss_state->phase_08 == SWARM_AI_BOSS_PHASE_0) ||
        (boss_state->phase_08 == SWARM_AI_BOSS_PHASE_2) ||
        (boss_state->phase_08 == SWARM_AI_BOSS_PHASE_4)) {
        return;
    }

    if (hit_info->target_10 != NULL) {
        u32 hit_mask = hit_info->target_10->part_mask_6c;

        for (part_idx = 0U; part_idx < SWARM_AI_BOSS_PART_COUNT; part_idx++) {
            if ((hit_mask & (1U << part_idx)) != 0U) {
                s32 can_damage = 0;
                s32 applied_damage = 0;

                switch (boss_state->phase_08) {
                    case SWARM_AI_BOSS_PHASE_1:
                        if ((part_idx == SWARM_AI_BOSS_PART_CORE) &&
                            ((boss_state->core_max_health_dc / 2) <
                             boss_state->parts_170[SWARM_AI_BOSS_PART_CORE].health_00)) {
                            can_damage = 1;
                        }
                        break;
                    case SWARM_AI_BOSS_PHASE_3:
                        if (part_idx != SWARM_AI_BOSS_PART_FINAL) {
                            can_damage = 1;
                        }
                        break;
                    case SWARM_AI_BOSS_PHASE_5:
                        if (part_idx == SWARM_AI_BOSS_PART_FINAL) {
                            can_damage = 1;
                        }
                        break;
                    default:
                        can_damage = 1;
                        break;
                }

                if (can_damage != 0) {
                    s32 cur_part_hp = boss_state->parts_170[part_idx].health_00;

                    applied_damage = hit_info->damage_04;
                    if (cur_part_hp < applied_damage) {
                        applied_damage = cur_part_hp;
                    }
                }
                boss_state->parts_170[part_idx].health_00 -= applied_damage;

                switch (boss_state->phase_08) {
                    case SWARM_AI_BOSS_PHASE_1:
                        if (part_idx == SWARM_AI_BOSS_PART_CORE) {
                            fx_step_arg = &gAiState_0002;
                        }
                        break;
                    case SWARM_AI_BOSS_PHASE_3:
                        if ((part_idx == SWARM_AI_BOSS_PART_LIMB_A) ||
                            (part_idx == SWARM_AI_BOSS_PART_LIMB_B)) {
                            fx_step_arg = &gAiState_0002;
                        }
                        break;
                    case SWARM_AI_BOSS_PHASE_5:
                        if (part_idx == SWARM_AI_BOSS_PART_FINAL) {
                            fx_step_arg = &gAiState_0002;
                        }
                        break;
                    default:
                        break;
                }

                if (boss_state->hit_counter_reset_flag_18 != 0) {
                    boss_state->hit_count_a4 = 0;
                } else {
                    boss_state->hit_count_a4 += 1;
                }

                if (fx_step_arg != NULL) {
                    RenderFx_Step_0018(
                        boss_state->parts_170[part_idx].fx_state_04,
                        (s32)(uintptr_t)fx_step_arg
                    );
                }
            }
        }
    }

    boss_state->cur_health_d0 = 0;
    for (part_idx = 0U; part_idx < SWARM_AI_BOSS_PART_COUNT; part_idx++) {
        boss_state->cur_health_d0 += boss_state->parts_170[part_idx].health_00;
    }

    health_pct = ((boss_state->cur_health_d0 >> SWARM_AI_HP_SHIFT) * SWARM_AI_HEALTH_PCT_MAX) /
                 (boss_state->max_health_d4 >> SWARM_AI_HP_SHIFT);
    if (health_pct > SWARM_AI_HEALTH_PCT_MAX) {
        health_pct = SWARM_AI_HEALTH_PCT_MAX;
    } else if (health_pct < 0) {
        health_pct = 0;
    }
    Ai_Stub_0018(gAiState_0045, health_pct);

    if ((boss_state->phase_08 == SWARM_AI_BOSS_PHASE_3) &&
        (boss_state->left_limb_alive_0c == 1) &&
        (boss_state->parts_170[SWARM_AI_BOSS_PART_LIMB_A].health_00 == 0) &&
        (ai_state->state_id_34 != SWARM_AI_STATE_ID_0B)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_0A);
    }

    if ((boss_state->phase_08 == SWARM_AI_BOSS_PHASE_3) &&
        (boss_state->right_limb_alive_10 == 1) &&
        (boss_state->parts_170[SWARM_AI_BOSS_PART_LIMB_B].health_00 == 0) &&
        (ai_state->state_id_34 != SWARM_AI_STATE_ID_0A)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_0B);
    }

    state_id = ai_state->state_id_34;
    if (!(((state_id >= SWARM_AI_STATE_LOCK_A_MIN) && (state_id < SWARM_AI_STATE_LOCK_A_END)) ||
          ((state_id >= SWARM_AI_STATE_LOCK_B_MIN) && (state_id < SWARM_AI_STATE_LOCK_B_END))) &&
        (boss_state->phase_08 == SWARM_AI_BOSS_PHASE_5) &&
        (boss_state->parts_170[SWARM_AI_BOSS_PART_FINAL].health_00 <= 0)) {
        WorldEvt_Update_0016(actor_raw, ai_state_raw, SWARM_AI_EVT_0E);
    }
}

void SwarmAi_Update_0041(s32 spawn_count) {
    /*
     * In MIPS asm this helper receives (actor, unused, spawn_count) in ($a0, $a1, $a2)
     * and uses only $a2; game_api.h declares a 1-arg signature carrying spawn_count.
     */
    void *slot_raw = gRenderState_0108;
    const SwarmEntitySlot *slot = slot_raw;
    SwarmAiBossState *boss_state = SwarmAi_GetBossState();
    SwarmAiActor *target;
    Vec3f spawn_vel;
    Vec3f spawn_scale;
    s32 closest_spawn_idx = 0;
    s32 closest_dist = SWARM_AI_MAX_DIST_INT;
    s32 idx;

    spawn_vel.x = 0.0f;
    spawn_vel.y = 0.0f;
    spawn_vel.z = 0.0f;
    spawn_scale.x = SWARM_AI_MINION_SCALE_F;
    spawn_scale.y = SWARM_AI_MINION_SCALE_F;
    spawn_scale.z = SWARM_AI_MINION_SCALE_F;

    target = SwarmEntitySlot_GetFirstEntity(slot);
    if (target != NULL) {
        f32 spawn_dists[SWARM_AI_SPAWN_NODE_COUNT];

        for (idx = 0; idx < SWARM_AI_SPAWN_NODE_COUNT; idx++) {
            Vec3f delta;

            Math_Calc_0007(&delta, &boss_state->spawn_nodes_150[idx]->pos, &target->pos);
            spawn_dists[idx] = sqrtf(
                (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z)
            );
        }

        for (idx = 0; idx < SWARM_AI_SPAWN_NODE_COUNT; idx++) {
            f32 dist = spawn_dists[idx];

            if (dist < (f32)closest_dist) {
                closest_spawn_idx = idx;
                closest_dist = (s32)dist;
            }
        }
    }

    boss_state->spawn_cycle_idx_13c += 1;
    if (boss_state->spawn_cycle_idx_13c >= SWARM_AI_SPAWN_NODE_COUNT) {
        boss_state->spawn_cycle_idx_13c = 0;
    }

    for (idx = 0; idx < spawn_count; idx++) {
        const SwarmAiNodeRef *spawn_node = boss_state->spawn_nodes_150[closest_spawn_idx];
        Vec3f spawn_pos;
        Vec3f aim_delta;
        f32 spawn_yaw;
        s32 sector_handle;
        s32 actor_type_id;
        s32 render_set_id;

        spawn_pos.x = spawn_node->pos.x;
        spawn_pos.y = 0.0f;
        spawn_pos.z = spawn_node->pos.z;

        Math_Calc_0007(&aim_delta, &spawn_pos, &boss_state->center_pos_140);
        spawn_yaw = Math_Update_0005(&aim_delta) + SWARM_AI_PI_F;

        AnimPose_Update_0171(
            boss_state->owner_00,
            spawn_pos.x,
            spawn_pos.y,
            spawn_pos.z,
            &spawn_pos,
            &sector_handle,
            0,
            0
        );

        if ((Math_Update_0056() % SWARM_AI_SPAWN_ROLL_MOD) < SWARM_AI_SPAWN_ROLL_THRESHOLD) {
            actor_type_id = SWARM_AI_MINION_TYPE_F1;
            render_set_id = boss_state->spawn_set_a_f0;
        } else {
            actor_type_id = SWARM_AI_MINION_TYPE_F0;
            render_set_id = boss_state->spawn_set_b_f4;
        }

        if (Anim_Update_0045(
                &gRenderState_0105,
                SWARM_AI_INVALID_ID,
                actor_type_id,
                render_set_id,
                SWARM_AI_INVALID_ID,
                sector_handle,
                SwarmAi_FloatToBits(spawn_pos.x),
                SwarmAi_FloatToBits(spawn_pos.y),
                SwarmAi_FloatToBits(spawn_pos.z),
                spawn_yaw,
                SwarmAi_FloatToBits(spawn_vel.x),
                SwarmAi_FloatToBits(spawn_vel.y),
                SwarmAi_FloatToBits(spawn_vel.z),
                SwarmAi_FloatToBits(spawn_scale.x),
                SwarmAi_FloatToBits(spawn_scale.y),
                SwarmAi_FloatToBits(spawn_scale.z),
                &boss_state->spawn_slot_counter_e8
            ) != 0) {
            boss_state->spawned_minion_total_e4 += 1;
        }
    }
}
