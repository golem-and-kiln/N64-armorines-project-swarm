/* Player actor mount updates, active/inactive slot lifecycle, match scoring, and timer HUD. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/mount_lifecycle_scoring.h"

static ActorSlotEntity *ActorSlot_GetListHead(const SwarmListHeader *list) {
    return (ActorSlotEntity *)(uintptr_t)list->head;
}

static void ActorSlot_ResetSubsystemStatus(SwarmSubsystemStatus *status) {
    status->header_word = 0U;
    status->primary_active = 0U;
    status->active_value = ACTOR_SLOT_SUBSYS_NONE;
    status->secondary_active = 0U;
}

static const ActorSlotPlayerDesc *ActorSlot_ResolvePlayerDesc(s32 variant_id) {
    s32 desc_addr = RenderSet_Update_0061(
        gSceneRegistry,
        ACTOR_SLOT_DESC_FILTER_PLAYER,
        variant_id
    );

    if (desc_addr == 0) {
        desc_addr = RenderSet_Update_0061(
            gSceneRegistry,
            ACTOR_SLOT_DESC_FILTER_PLAYER,
            ACTOR_SLOT_DESC_FILTER_ANY
        );
        if (desc_addr == 0) {
            desc_addr = RenderSet_Update_0061(
                gSceneRegistry,
                ACTOR_SLOT_DESC_FILTER_ANY,
                ACTOR_SLOT_DESC_FILTER_ANY
            );
        }
    }

    return (const ActorSlotPlayerDesc *)(uintptr_t)(u32)desc_addr;
}

void ActorSlot_Update_0014(void *actor_raw, s32 pose_addr) {
    ActorSlotEntity *actor = actor_raw;
    ActorSlotMountTarget *mount = actor->target_7c4;
    void *primary_slot_raw = gRenderState_0108;
    const SwarmEntitySlot *primary_slot = primary_slot_raw;
    void *first_actor = SwarmEntitySlot_GetFirstEntity(primary_slot);
    ActorSlotMountTarget *pose_ptr = (ActorSlotMountTarget *)(uintptr_t)(u32)pose_addr;
    void *state_table;
    f32 turn_rate;
    f32 target_angle;

    if (actor->target_type_7c8 == ACTOR_SLOT_MOUNT_TYPE_2) {
        state_table = kActorTable_0027;
        turn_rate = ACTOR_SLOT_TURN_RATE_TYPE2;
    } else {
        state_table = kActorTable_0026;
        turn_rate = ACTOR_SLOT_TURN_RATE_TYPE1;
    }

    ActorState_Update_0035(actor_raw, pose_ptr, state_table);

    target_angle = actor->slot_6d4 + (actor->slot_65c * turn_rate * ACTOR_SLOT_DEG_TO_RAD);
    Math_Calc_0063(&actor->slot_6d4, target_angle, ACTOR_SLOT_ANGLE_SMOOTH_RATE);

    actor->slot_6d8 = mount->slot_274;
    Math_Calc_0007(&actor->vec_7cc, &mount->pos, &actor->main_body.pos);

    actor->main_body.pos = mount->attach_pos_1f4;
    actor->main_body.sector_10 = mount->sector_10;
    actor->main_body.yaw_5c = mount->yaw_5c;
    actor->main_body.quat_4c = mount->quat_4c;

    if (gActorFreezeFlag == ACTOR_SLOT_FREEZE_SPLIT) {
        u8 mount_subtype = mount->desc_14->subtype_18;
        f32 offset_x = 0.0f;
        f32 offset_z = 0.0f;

        if ((mount_subtype == ACTOR_SLOT_MOUNT_SUBTYPE_MIN) ||
            (mount_subtype != gActorFreezeFlag)) {
            if (actor_raw == first_actor) {
                offset_x = ACTOR_SLOT_SEAT_OFFSET_LEFT_X;
            } else {
                offset_x = ACTOR_SLOT_SEAT_OFFSET_RIGHT_X;
            }
        } else if (actor_raw != first_actor) {
            offset_z = ACTOR_SLOT_SEAT_OFFSET_REAR_Z;
            actor->main_body.yaw_5c = mount->yaw_5c + ACTOR_SLOT_YAW_HALF_TURN;
        }

        if ((offset_x != 0.0f) || (offset_z != 0.0f)) {
            Vec3f local_offset;
            Quat4f yaw_quat;
            Quat4f combined_quat;
            Matrix4f rot_mtx;
            f32 half_yaw = mount->yaw_5c * ACTOR_SLOT_HALF_F;
            f32 sin_half = sinf(half_yaw);

            local_offset.x = offset_x;
            local_offset.y = mount->seat_height_60;
            local_offset.z = offset_z;

            yaw_quat.x = 0.0f;
            yaw_quat.y = sin_half;
            yaw_quat.z = 0.0f;
            gMathFloat_0003 = sin_half;
            yaw_quat.w = cosf(half_yaw);

            Math_Calc_0052(&combined_quat, &yaw_quat, &mount->quat_4c);
            Math_Calc_0054(&combined_quat, &rot_mtx);
            Math_Calc_0025(&rot_mtx, &local_offset, &local_offset);
            Math_Calc_0006(&actor->main_body.pos, &actor->main_body.pos, &local_offset);
        }
    }

    if (actor->target_type_7c8 != ACTOR_SLOT_MOUNT_TYPE_2) {
        if (actor->slot_6d4 > ACTOR_SLOT_TURRET_LIMIT_TYPE1_POS) {
            actor->slot_6d4 = ACTOR_SLOT_TURRET_LIMIT_TYPE1_POS;
        } else if (actor->slot_6d4 < ACTOR_SLOT_TURRET_LIMIT_TYPE1_NEG) {
            actor->slot_6d4 = ACTOR_SLOT_TURRET_LIMIT_TYPE1_NEG;
        }
    } else {
        s32 candidate_count = gRenderState_0103;
        void *candidates_raw = gRenderState_0102;
        ActorSlotMountTarget *const *candidates = candidates_raw;
        s32 idx;

        if (gActorFreezeFlag != ACTOR_SLOT_FREEZE_INACTIVE) {
            if (actor->slot_6d4 > ACTOR_SLOT_TURRET_LIMIT_TYPE2_POS) {
                actor->slot_6d4 = ACTOR_SLOT_TURRET_LIMIT_TYPE2_POS;
            } else if (actor->slot_6d4 < ACTOR_SLOT_TURRET_LIMIT_TYPE2_NEG) {
                actor->slot_6d4 = ACTOR_SLOT_TURRET_LIMIT_TYPE2_NEG;
            }
        }

        for (idx = 0; idx < candidate_count; idx++) {
            ActorSlotMountTarget *target = candidates[idx];
            s32 kind = target->desc_14->kind_00;

            if (((kind == ACTOR_SLOT_COLLIDE_KIND_1) || (kind == ACTOR_SLOT_COLLIDE_KIND_4)) &&
                (target->health_154 > 0)) {
                f32 dx = actor->main_body.pos.x - target->pos.x;
                f32 dy = actor->main_body.pos.y - target->pos.y;
                f32 dz = actor->main_body.pos.z - target->pos.z;
                f32 dist_sq = (dx * dx) + (dy * dy) + (dz * dz);

                if (dist_sq < ACTOR_SLOT_MOUNT_COLLIDE_DIST_SQ) {
                    ActorSlotDamageEvent dmg_event;

                    ActorState_Update_0012(
                        actor_raw,
                        actor_raw,
                        ACTOR_SLOT_COLLIDE_DAMAGE_700,
                        ACTOR_SLOT_COLLIDE_FLAGS_400000,
                        ACTOR_SLOT_COLLIDE_TYPE_13
                    );
                    dmg_event.attacker = actor_raw;
                    dmg_event.damage = target->health_154;
                    dmg_event.extra_param_08 = 0;
                    dmg_event.flags = ACTOR_SLOT_COLLIDE_FLAGS_400000;
                    WorldEvt_Get_0044(target, &target->flags_150, &dmg_event);
                }
            }
        }
    }
}

void ActorSlot_Update_0015(void *slot_raw) {
    ActorSlotContainer *slot = slot_raw;
    void *timing_raw = kCameraTable_0008;
    ActorSlotFrameTiming *timing = timing_raw;
    void *gate_raw = gWorldState_0098;
    const ActorSlotS32Word *world_gate = gate_raw;
    void *mission_pair_raw = kMissionTable_0138;
    const ActorSlotMissionPair *mission_pair = mission_pair_raw;
    void *mission_raw = gActorState_0083;
    ActorSlotMissionState *mission = mission_raw;
    void *session_raw = gWorldState_0093;
    const ActorSlotSessionState *session = session_raw;
    void *variants_raw = gActorState_0085;
    const ActorSlotVariantRecord *variants = variants_raw;
    const void *expected_script_target = &gActorState_0005;
    f32 saved_frame_step = timing->frame_step;
    ActorSlotEntity *entity;

    for (entity = ActorSlot_GetListHead(&slot->active_list);
         entity != NULL;
         entity = entity->next) {
        s32 state = entity->slot_568;

        if (state == ACTOR_SLOT_STATE_ACTIVE_4) {
            s32 skip_update = 1;

            if (world_gate->value == 0) {
                const ActorSlotCamera *camera = entity->camera;

                skip_update = 0;
                if ((camera != NULL) && (camera->script_554 != NULL)) {
                    skip_update = (camera->script_554->target_14 != expected_script_target) ? 1 : 0;
                }
            }
            if (skip_update == 0) {
                ActorState_Update_0031(entity);
            }
        } else if ((state == ACTOR_SLOT_STATE_MODE_1) && (SwarmContext_GetActiveMode() == 0U)) {
            Camera_Update_0029(entity->camera, mission_pair->mode_1_arg);
        } else if ((state == ACTOR_SLOT_STATE_MODE_3) && (SwarmContext_GetActiveMode() == 0U)) {
            Camera_Update_0029(entity->camera, mission_pair->mode_3_arg);
        }

        ActorState_Update_0029(entity, entity);
    }

    for (entity = ActorSlot_GetListHead(&slot->active_list);
         entity != NULL;
         entity = entity->next) {
        WorldEvt_Calc_0054(entity->event_state_648, entity);

        if (CoreCmd_Update_0053(entity->substate_658) != 0) {
            if (SwarmContext_GetActiveMode() != 0U) {
                CoreCmd_Update_0016();
            } else if ((MissionScript_Get_0031(gActorState_0083) == 0) &&
                       (entity->slot_568 == ACTOR_SLOT_STATE_ACTIVE_4) &&
                       (entity->health_57c != 0)) {
                const ActorSlotCamera *camera = entity->camera;

                if ((camera != NULL) &&
                    (camera->slot_564 == 0) &&
                    ((mission->world_edc.completion_gate_1c == 0) || (mission->pause_block_d0d != 1U))) {
                    mission->pause_script_active_ecc = 1;
                    Hud_Update_0130();
                    Hud_Update_0122(ACTOR_SLOT_HUD_PAUSE_PARAM);
                    Hud_Update_0132();
                    ActorSlot_ResetSubsystemStatus(&entity->subsystem_status);
                    MissionScript_Update_0025(
                        gActorState_0083,
                        &gActorState_0005,
                        (s32)(uintptr_t)entity,
                        (s32)(uintptr_t)entity->substate_658,
                        0
                    );
                }
            }
        }
    }

    entity = ActorSlot_GetListHead(&slot->inactive_list);
    while (entity != NULL) {
        ActorSlotEntity *next_entity = entity->next;

        WorldEvt_Calc_0054(entity->event_state_648, entity);

        if ((session->mode_19 == 1U) &&
            ((entity->substate_658->flags_b0 & ACTOR_SLOT_RESPAWN_INPUT_MASK) != 0U) &&
            (session->world_1e8.completion_gate_1c == 0) &&
            (((f64)session->world_1e8.timer_14 >= ACTOR_SLOT_RESPAWN_TIMER_MAX_D) ||
             (session->world_1e8.timer_14 < 0.0f))) {
            entity->slot_568 = ACTOR_SLOT_STATE_ACTIVE_4;
            entity->desc_570->active_2a = session->mode_19;
            LevelLoad_Update_0056(entity, (s32)variants[entity->port_index_56c].variant_00, 1);
            WorldEvt_Update_0016(&entity->mirror_2b0, &entity->mirror_2b0.flags_150, 2U);
            ActorState_Update_0010(entity, gActorState_0086, 0, 1);
            ListHead_Remove(&slot->inactive_list, entity);
            CoreList_Get_0001(&slot->active_list, (s32)(uintptr_t)entity);
        }

        entity = next_entity;
    }

    entity = ActorSlot_GetListHead(&slot->active_list);
    while (entity != NULL) {
        ActorSlotEntity *next_entity = entity->next;

        if ((entity->slot_568 == ACTOR_SLOT_STATE_INACTIVE_5) &&
            (slot->active_list.count >= ACTOR_SLOT_ACTIVE_RECLAIM_MIN)) {
            if (entity->camera != NULL) {
                CameraScript_Update_0027(
                    (s32)(uintptr_t)gWorldState_0088,
                    (s32)(uintptr_t)entity->camera
                );
                entity->camera = NULL;
            }
            ListHead_Remove(&slot->active_list, entity);
            CoreList_Get_0001(&slot->inactive_list, (s32)(uintptr_t)entity);
        }

        entity = next_entity;
    }

    ActorSlot_Update_0093(slot_raw);
    ActorSlot_Update_0016(slot_raw);
    timing->frame_step = saved_frame_step;
}

void ActorSlot_Update_0016(void *slot_raw) {
    void *world_raw = gWorldState_0099;
    ActorSlotWorldState *world = world_raw;
    s32 selectable_count;

    if (world->mode_flag_44 == 0) {
        return;
    }

    if ((ActorSlot_Update_0094(slot_raw, 0) != 0) &&
        (world->score_limit_18 > 0) &&
        (world->completion_gate_1c == 0)) {
        ActorSlot_Update_0036(slot_raw);
        return;
    }

    selectable_count = ActorSlot_Get_0098(slot_raw);
    switch (world->phase_50) {
        case ACTOR_SLOT_SPIN_PHASE_WAIT:
            ActorSlot_Update_0097(slot_raw);
            if (selectable_count > 0) {
                s32 start_idx = Math_Update_0056() % selectable_count;

                world->phase_50 = ACTOR_SLOT_SPIN_PHASE_CYCLE;
                world->spin_start_4c = start_idx;
                world->spin_step_48 = start_idx;
            }
            break;

        case ACTOR_SLOT_SPIN_PHASE_CYCLE: {
            s32 target_addr = ActorSlot_Get_0095(
                (s32)(uintptr_t)slot_raw,
                world->spin_step_48 % selectable_count
            );
            ActorSlotEntity *target = (ActorSlotEntity *)(uintptr_t)(u32)target_addr;
            s32 next_step;
            s32 step_limit;

            if ((target->camera != NULL) && (target->camera->slot_564 == 0)) {
                Ai_Update_0006((s32)gActorState_0084[0]);
            }

            next_step = world->spin_step_48 + 1;
            world->spin_step_48 = next_step;
            step_limit = ((ACTOR_SLOT_SPIN_BASE_SLOTS - selectable_count) *
                          ACTOR_SLOT_SPIN_STEP_MULT) -
                         world->spin_start_4c;
            if (next_step >= step_limit) {
                const ActorSlotPlayerDesc *desc;

                ActorSlot_Get_0096(slot_raw);
                world->phase_50 = ACTOR_SLOT_SPIN_PHASE_DONE;
                target->desc_570->roulette_selected_40 = 1U;
                ActorSlot_ResetSubsystemStatus(&target->subsystem_status);
                target->slot_c80 = 0;
                WorldEvt_Update_0016(&target->mirror_2b0, &target->mirror_2b0.flags_150, 1U);

                desc = ActorSlot_ResolvePlayerDesc(target->variant_id_578);
                target->main_body.desc_14 = desc;
                target->main_body.scale_40 = desc->scale_38;
                target->health_57c = desc->base_health_18 << 8;
                target->main_body.slot_161 = -1;
                target->main_body.health_154 = target->main_body.desc_14->base_health_18 << 8;
            }
            break;
        }

        case ACTOR_SLOT_SPIN_PHASE_DONE:
            break;

        default:
            ActorSlot_Get_0096(slot_raw);
            ActorSlot_Update_0097(slot_raw);
            world->phase_50 = ACTOR_SLOT_SPIN_PHASE_WAIT;
            break;
    }
}

s32 ActorSlot_Update_0017(void *slot_raw, s32 unused_param) {
    const ActorSlotContainer *slot = slot_raw;
    void *world_raw = gWorldState_0099;
    const ActorSlotWorldState *world = world_raw;
    ActorSlotEntity *entity;

    (void)unused_param;

    if (world->team_mode_24 != 0) {
        s32 team0_score = 0;
        s32 team1_score = 0;

        for (entity = ActorSlot_GetListHead(&slot->active_list);
             entity != NULL;
             entity = entity->next) {
            s32 self_slot = ActorSlot_Get_0033(slot_raw, entity);
            s32 idx;

            for (idx = 0; idx < ACTOR_SLOT_TEAM_COUNT; idx++) {
                if (idx != self_slot) {
                    if (entity->team_id_7f0 == 0) {
                        team0_score += (s32)entity->desc_570->scores_22[idx];
                    } else if (entity->team_id_7f0 == 1) {
                        team1_score += (s32)entity->desc_570->scores_22[idx];
                    }
                }
            }

            if ((team0_score >= gActorState_0088) || (team1_score >= gActorState_0088)) {
                return 1;
            }
        }

        return 0;
    }

    for (entity = ActorSlot_GetListHead(&slot->active_list);
         entity != NULL;
         entity = entity->next) {
        s32 self_slot = ActorSlot_Get_0033(slot_raw, entity);
        s32 total_score = 0;
        s32 idx;

        for (idx = 0; idx < ACTOR_SLOT_TEAM_COUNT; idx++) {
            if (idx != self_slot) {
                total_score += (s32)entity->desc_570->scores_22[idx];
            }
        }

        if (total_score >= world->score_limit_18) {
            return 1;
        }
    }

    return 0;
}

void ActorSlot_Update_0018(void *slot_raw, void *camera_raw) {
    const ActorSlotContainer *slot = slot_raw;
    const ActorSlotCamera *camera = camera_raw;
    ActorSlotEntity *entity;

    for (entity = ActorSlot_GetListHead(&slot->active_list);
         entity != NULL;
         entity = entity->next) {
        ActorSlotMeshBody *body;

        if ((entity->camera == camera) && (camera->mode_24 == 0)) {
            body = &entity->mirror_2b0;
        } else {
            body = &entity->main_body;
        }

        if ((body->flags_e0 & ACTOR_SLOT_MESH_FLAG_40000) != 0U) {
            s32 handle_addr = Boot_Update_0003(
                0,
                body->rom_addr_b0,
                body->rom_size_bc,
                4,
                0,
                0,
                "player anim object info",
                1
            );
            ActorSlotResourceHandle *handle =
                (ActorSlotResourceHandle *)(uintptr_t)(u32)handle_addr;

            if (handle != NULL) {
                void *entry = SwarmOffsetTable_GetEntry(handle->table, 0);

                RenderMesh_Update_0041(body, entry);
                Boot_Update_0015(0, handle);
            }
        }
    }
}

void ActorSlot_Update_0019(void *view_raw, s32 total_seconds) {
    const ActorSlotView *view = view_raw;
    void *gate_raw = gWorldState_0098;
    const ActorSlotS32Word *world_gate = gate_raw;
    void *width_raw = kAnimTable_0016;
    const ActorSlotS32Word *screen_width = width_raw;
    void *height_raw = kAnimTable_0017;
    const ActorSlotS32Word *screen_height = height_raw;
    void *frame_raw = kBootTable_0028;
    const ActorSlotU32Word *frame_counter = frame_raw;
    void *mode_raw = gRenderState_0111;
    const ActorSlotS32Word *render_mode = mode_raw;
    f64 total_d;
    s32 minutes;
    s32 seconds;
    f32 step_f;
    f32 base_x;
    f32 pos_y;
    f64 center_x;
    f64 step_d;

    if (world_gate->value != 0) {
        return;
    }

    Ai_Update_0006((s32)gActorState_0084[0]);

    total_d = (f64)total_seconds;
    minutes = (s32)(total_d * ACTOR_SLOT_INV_60_D);
    seconds = (s32)(total_d - ((f64)minutes * ACTOR_SLOT_SECONDS_PER_MIN_D));
    step_f = view->scale_28c / (f32)screen_width->value;

    if (((f32)minutes < ACTOR_SLOT_BLINK_MIN_THRESH) &&
        ((f32)seconds < ACTOR_SLOT_BLINK_SEC_THRESH) &&
        ((frame_counter->value % ACTOR_SLOT_BLINK_MOD) < ACTOR_SLOT_BLINK_HIDE_FRAMES)) {
        return;
    }

    if (render_mode->value == 1) {
        base_x = (f32)((f64)screen_width->value * ACTOR_SLOT_HALF_D);
        pos_y = ACTOR_SLOT_TIMER_Y_MODE_1;
    } else {
        base_x = (f32)((f64)screen_width->value * ACTOR_SLOT_HALF_D);
        pos_y = (f32)((f64)(screen_height->value - ACTOR_SLOT_TIMER_Y_OFFSET_25) *
                      ACTOR_SLOT_HALF_D);
    }

    center_x = (f64)base_x;
    step_d = (f64)step_f;

    AudioMix_Update_0038(
        minutes,
        (f32)(center_x - (step_d * ACTOR_SLOT_TIMER_MIN_STEP_MULT_D)),
        pos_y,
        ACTOR_SLOT_TIMER_SCALE_ONE_F,
        ACTOR_SLOT_TIMER_SCALE_ONE_F,
        1,
        1,
        0
    );
    AudioMix_Update_0038(
        seconds,
        (f32)(center_x + (step_d + step_d)),
        pos_y,
        ACTOR_SLOT_TIMER_SCALE_ONE_F,
        ACTOR_SLOT_TIMER_SCALE_ONE_F,
        1,
        0,
        2
    );
}

void ActorSlot_Update_0020(void *slot_raw) {
    ActorSlotContainer *slot = slot_raw;
    ActorSlotEntity *entity;

    for (entity = ActorSlot_GetListHead(&slot->active_list);
         entity != NULL;
         entity = entity->next) {
        if (entity->camera != NULL) {
            CameraScript_Update_0027(
                (s32)(uintptr_t)gWorldState_0088,
                (s32)(uintptr_t)entity->camera
            );
            entity->camera = NULL;
        }
    }

    CameraScript_Update_0023(gWorldState_0088, 2);

    entity = ActorSlot_GetListHead(&slot->inactive_list);
    while (entity != NULL) {
        if (entity->slot_568 == ACTOR_SLOT_STATE_INACTIVE_5) {
            ListHead_Remove(&slot->inactive_list, entity);
            CoreList_Get_0001(&slot->active_list, (s32)(uintptr_t)entity);

            if (gActorFreezeFlag == ACTOR_SLOT_FREEZE_INACTIVE) {
                CoreCmd_Update_0051(entity->substate_658, 1);
            }
            if (gActorFreezeFlag != ACTOR_SLOT_FREEZE_ACTIVE) {
                entity->health_57c = ACTOR_SLOT_HEALTH_FULL;
                entity->main_body.health_154 = ACTOR_SLOT_HEALTH_FULL;
            } else {
                ActorSlot_Update_0078(entity);
            }

            entity->slot_580 = ACTOR_SLOT_HEALTH_FULL;
            ActorState_Update_0006(entity);
            entity->slot_c90 = 0;
            entity->slot_c9c = 0;
            entity->slot_ca0 = -1;
            if (gActorFreezeFlag == ACTOR_SLOT_FREEZE_ACTIVE) {
                ActorState_Update_0009(entity);
            }
            entity = ActorSlot_GetListHead(&slot->inactive_list);
        } else {
            entity = entity->next;
        }
    }

    for (entity = ActorSlot_GetListHead(&slot->active_list);
         entity != NULL;
         entity = entity->next) {
        s32 cam_addr;

        entity->slot_568 = ACTOR_SLOT_STATE_ACTIVE_4;
        cam_addr = CameraScript_Update_0026(gWorldState_0088);
        entity->camera = (ActorSlotCamera *)(uintptr_t)(u32)cam_addr;
    }
}

void ActorSlot_Update_0021(void *slot_raw) {
    const ActorSlotContainer *slot = slot_raw;
    void *mount_slot_raw = kActorTable_0006;
    ActorSlotMountPtrSlot *mount_slot = mount_slot_raw;
    ActorSlotMountTarget *mount_target;
    ActorSlotEntity *entity;
    s32 any_missing_text = 0;

    for (entity = ActorSlot_GetListHead(&slot->active_list);
         entity != NULL;
         entity = entity->next) {
        entity->slot_568 = ACTOR_SLOT_STATE_ACTIVE_4;
        entity->slot_7f4 = 0;
        MissionText_Update_0127((s32)entity->substate_658->text_id_00);
        if (MissionText_Get_0129((s32)entity->substate_658->text_id_00) == 0) {
            any_missing_text = 1;
        }
    }

    if (any_missing_text != 0) {
        s32 script_handle = MissionScript_Update_0025(
            gActorState_0083,
            &gActorState_0004,
            0,
            (s32)(uintptr_t)gActorState_0073,
            0
        );
        void *cb_get = MissionScript_Get_0058;
        void *cb_update = MissionText_Update_0033;

        MissionScript_Get_0057(script_handle, cb_get, cb_update);
    } else {
        void *anim_slot_raw = gAnimState_0048;
        const ActorSlotEntityPtrSlot *anim_slot = anim_slot_raw;
        ActorSlotEntity *anim_entity;

        for (anim_entity = anim_slot->entity;
             anim_entity != NULL;
             anim_entity = anim_entity->next) {
            CoreCmd_Update_0078(anim_entity->substate_658);
            CoreCmd_Update_0051(anim_entity->substate_658, 1);
        }
    }

    mount_target = mount_slot->target;
    if (mount_target != NULL) {
        for (entity = ActorSlot_GetListHead(&slot->active_list);
             entity != NULL;
             entity = entity->next) {
            u8 subtype = mount_target->desc_14->subtype_18;

            if ((subtype >= ACTOR_SLOT_MOUNT_SUBTYPE_MIN) &&
                (subtype <= ACTOR_SLOT_MOUNT_SUBTYPE_MAX)) {
                void *entity_raw = entity;
                u8 refreshed_subtype;

                WorldEvt_Update_0016(
                    mount_target,
                    &mount_target->flags_150,
                    ACTOR_SLOT_MOUNT_EVENT_66
                );
                SwarmActor_SetState(
                    entity_raw,
                    (s32)(uintptr_t)mount_target,
                    ACTOR_SLOT_STATE_MOUNT_1F
                );

                entity->main_body.pos = mount_target->pos;
                entity->main_body.sector_10 = mount_target->sector_10;
                entity->main_body.yaw_5c = mount_target->yaw_5c;
                entity->target_7c4 = mount_target;
                entity->slot_6d8 = mount_target->slot_274;

                refreshed_subtype = mount_target->desc_14->subtype_18;
                entity->target_type_7c8 = (s32)refreshed_subtype;
                entity->main_body.flags_e0 &= ~ACTOR_SLOT_FLAG_MOUNT_CLEAR;

                if (refreshed_subtype == ACTOR_SLOT_MOUNT_SUBTYPE_MAX) {
                    mount_target->health_154 = entity->slot_580;
                }

                Boot_Step_0029(ACTOR_SLOT_MOUNT_BOOT_STEP_8);
            }
        }
        mount_slot->target = NULL;
    }
}

void ActorSlot_Update_0022(void *slot_raw) {
    const ActorSlotContainer *slot = slot_raw;
    void *timing_raw = kCameraTable_0008;
    ActorSlotFrameTiming *timing = timing_raw;
    void *gate_raw = gWorldState_0098;
    const ActorSlotS32Word *world_gate = gate_raw;
    ActorSlotEntity *entity;

    if (ActorSlot_Get_0047(slot_raw) == 0) {
        return;
    }

    for (entity = ActorSlot_GetListHead(&slot->active_list);
         entity != NULL;
         entity = entity->next) {
        if (CoreCmd_Calc_0019() != 0) {
            Hud_Update_0145(SwarmAudio_GetStateBuffer(), entity->sound_handle_a_c84);
            entity->sound_handle_a_c84 = 0;
            Hud_Update_0145(SwarmAudio_GetStateBuffer(), entity->sound_handle_b_c88);
            entity->sound_handle_b_c88 = 0;
        } else {
            f32 saved_frame_step = timing->frame_step;
            u8 next_counter = (u8)(entity->special_ammo_564 + 1U);
            s32 prev_slot_7fc;

            entity->mirror_2b0.flags_e0 |= ACTOR_SLOT_MESH_FLAG_200;
            if ((u32)next_counter >= ACTOR_SLOT_COUNTER_LIMIT) {
                next_counter = ACTOR_SLOT_COUNTER_MAX;
            }
            entity->special_ammo_564 = next_counter;

            prev_slot_7fc = entity->slot_7fc;
            entity->mirror_2b0.flags_e0 &= ~ACTOR_SLOT_MESH_FLAG_20000;
            if (world_gate->value == 0) {
                RenderMesh_Update_0060((s32)(uintptr_t)&entity->mirror_2b0);
            }
            RenderMesh_Update_0023(&entity->mirror_2b0);
            timing->frame_step = saved_frame_step;

            if (prev_slot_7fc != entity->slot_7fc) {
                entity->main_body.slot_ee = 0U;
            }

            entity->mirror_2b0.pos = entity->main_body.pos;
            entity->mirror_2b0.yaw_5c = entity->main_body.yaw_5c;
            entity->mirror_2b0.sector_10 = entity->main_body.sector_10;
            entity->mirror_2b0.quat_4c = entity->main_body.quat_4c;
            entity->mirror_2b0.flags_e0 &= ~ACTOR_SLOT_MESH_FLAG_200;
        }
    }
}

void ActorSlot_Update_0023(void *slot_raw) {
    const ActorSlotContainer *slot = slot_raw;
    void *session_raw = gWorldState_0093;
    const ActorSlotSessionState *session = session_raw;
    ActorSlotEntity *entity;

    if (slot->alloc_handle_00 != NULL) {
        Boot_Update_0020(NULL, slot->alloc_handle_00);
    }

    for (entity = ActorSlot_GetListHead(&slot->active_list);
         entity != NULL;
         entity = entity->next) {
        RenderMesh_Get_0050(entity);
        RenderMesh_Get_0050(&entity->mirror_2b0);
        ActorSlot_Update_0080(entity, 0);
        if (session->mode_19 != 0U) {
            RenderMesh_Update_0049(entity, 1);
        }
    }
}
