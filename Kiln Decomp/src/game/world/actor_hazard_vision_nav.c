/* Actor zone/hazard sensing, pose state machine transitions, vision cone tests, and nav steering. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/actor_hazard_vision_nav.h"

/* Converts an IEEE-754 float value into its raw 32-bit integer bit pattern. */
static s32 WorldEvt_FloatToBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

/* Reinterprets a raw 32-bit integer bit pattern as an IEEE-754 float value. */
static f32 WorldEvt_BitsToFloat(s32 bits) {
    f32 value;

    memcpy(&value, &bits, sizeof(value));
    return value;
}

/* Encodes a boolean status value for WorldEvt_Update_0016's void * ABI signature. */
static void *WorldEvt_BoolToResult(s32 ok) {
    return (WorldEvtStatusTag *)(uintptr_t)(ok != 0 ? 1U : 0U);
}

void WorldEvt_Update_0014(void *actor_raw, void *pose_raw) {
    const WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *pose = pose_raw;
    const WorldEvtSurface *surface;
    const WorldEvtZoneInfo *zone;
    f32 surface_y;

    pose->flags_00 &= ~WORLD_EVT_POSE_FLAG_ENV_CLEAR_MASK;
    surface = actor->surface_10;
    if (surface == NULL) {
        return;
    }

    zone = RenderSet_Update_0012(gSceneRegistry, actor->surface_10);
    if (zone == NULL) {
        return;
    }

    if ((zone->flags_44 & WORLD_EVT_ZONE_FLAG_SPECIAL) != 0U) {
        pose->flags_00 |= WORLD_EVT_POSE_FLAG_ZONE_SPECIAL;
    }

    if ((surface->flags_02 & WORLD_EVT_SURF_FLAG_LIQUID) != 0U) {
        if ((zone->flags_44 & WORLD_EVT_ZONE_FLAG_WATER_ALT) != 0U) {
            pose->flags_00 |= WORLD_EVT_POSE_FLAG_ZONE_WATER_ALT;
        } else {
            f32 actor_y;
            f32 top_y;

            if ((actor->flags_e0 & WORLD_EVT_ACTOR_FLAG_HEIGHT_PROFILE) != 0U) {
                actor_y = actor->pos.y;
                top_y = actor->owner_1bc->profile_574->height_254;
            } else {
                f32 actor_height = AnimPose_Dispatch_0119(actor_raw);

                actor_y = actor->pos.y;
                top_y = actor_height + actor_y;
            }

            if (top_y <= AnimPose_Update_0172(actor_raw)) {
                pose->flags_00 |= WORLD_EVT_POSE_FLAG_SUBMERGED;
            } else if (AnimPose_Update_0172(actor_raw) < actor_y) {
                pose->flags_00 |= WORLD_EVT_POSE_FLAG_ABOVE_WATER;
            } else {
                pose->flags_00 |= WORLD_EVT_POSE_FLAG_WADING;
            }
        }
    }

    if ((ActorFx_Update_0016(actor->surface_10) != 0) &&
        ((surface->flags_02 & WORLD_EVT_SURF_FLAG_FX) != 0U) &&
        (RenderMesh_Update_0058(actor_raw) != 0)) {
        pose->flags_00 |= WORLD_EVT_POSE_FLAG_SURFACE_FX;
    }

    surface_y = ActorFx_Update_0027(actor->surface_10, actor->pos.x, actor->pos.z);
    if ((f64)(surface_y - actor->pos.y) < WORLD_EVT_SURFACE_PROXIMITY) {
        if ((surface->flags_02 & WORLD_EVT_SURF_FLAG_NEAR_A) != 0U) {
            pose->flags_00 |= WORLD_EVT_POSE_FLAG_SURFACE_NEAR_A;
        }
        if ((surface->flags_02 & WORLD_EVT_SURF_FLAG_NEAR_B) != 0U) {
            pose->flags_00 |= WORLD_EVT_POSE_FLAG_SURFACE_NEAR_B;
        }
    }

    if ((zone->flags_44 & WORLD_EVT_ZONE_FLAG_HAZARD) != 0U) {
        s32 can_apply_hazard = 1;

        if (((zone->flags_54 & WORLD_EVT_ZONE_SUBFLAG_PLAYER_SKIP) != 0U) &&
            ((actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) ||
             (actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_ALT))) {
            can_apply_hazard = 0;
        }
        if ((pose->flags_00 & WORLD_EVT_POSE_FLAG_HAZARD_IMMUNE) != 0U) {
            can_apply_hazard = 0;
        }
        if (AnimPose_Update_0165(actor_raw) == 0) {
            can_apply_hazard = 0;
        }
        if (actor->state_3c != 0) {
            can_apply_hazard = 0;
        }

        if (can_apply_hazard != 0) {
            if ((pose->flags_00 & WORLD_EVT_POSE_FLAG_HAZARD_ACTIVE) == 0U) {
                const void *cam_timing_raw = kCameraTable_0008;
                const WorldEvtCameraTiming *cam_timing = cam_timing_raw;
                f32 next_timer;

                pose->flags_00 |= WORLD_EVT_POSE_FLAG_HAZARD_ACTIVE;
                next_timer = (f32)((f64)pose->hazard_timer_d4 +
                                   ((f64)cam_timing->delta_time * WORLD_EVT_HAZARD_TIME_SCALE));
                pose->hazard_timer_d4 = next_timer;

                if (zone->hazard_period_28 <= next_timer) {
                    s32 evt_flags = ((zone->flags_44 & WORLD_EVT_ZONE_FLAG_HAZARD_ALT) != 0U)
                                        ? WORLD_EVT_HAZARD_EVT_FLAG_ALT
                                        : WORLD_EVT_HAZARD_EVT_FLAG_BASE;
                    WorldEvtHazardData evt_data;

                    pose->hazard_timer_d4 = next_timer - zone->hazard_period_28;
                    WorldEvt_Get_0026(&evt_data, 0, (s32)zone->hazard_dmg_50,
                                      WORLD_EVT_HAZARD_PARAM_BITS, evt_flags, 0);
                    WorldEvt_Get_0044(actor_raw, pose_raw, &evt_data);
                }
            }

            if ((pose->flags_00 & WORLD_EVT_POSE_FLAG_HAZARD_ACTIVE) != 0U) {
                pose->hazard_timer_d4 = zone->hazard_period_28;
                pose->flags_00 &= ~WORLD_EVT_POSE_FLAG_HAZARD_ACTIVE;
            }
            return;
        }
    }

    pose->flags_00 &= ~WORLD_EVT_POSE_FLAG_HAZARD_ACTIVE;
}

void WorldEvt_Update_0015(void *actor_raw, void *pose_raw) {
    WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *pose = pose_raw;
    const WorldEvtStateEntry *state_entry = pose->state_entry_30;
    void *cam_timing_raw = kCameraTable_0008;
    WorldEvtCameraTiming *cam_timing = cam_timing_raw;
    f32 speed_scale;

    if (state_entry == NULL) {
        return;
    }

    if (pose->active_state_35 == pose->requested_state_34) {
        if ((pose->anim_slot_ce == -1) || (pose->anim_id_cc == -1)) {
            pose->anim_loop_count_cf = (u8)(pose->anim_loop_count_cf + 1U);
            pose->flags_00 |= WORLD_EVT_POSE_FLAG_CYCLE_DONE;
        } else if ((s32)actor->anim_slot_e8 == (s32)pose->anim_slot_ce) {
            if ((pose->flags_00 & WORLD_EVT_POSE_FLAG_CYCLE_DONE) == 0U) {
                u32 end_frame = (u32)((s32)actor->anim_length_ec - (s32)state_entry->end_margin_18);

                if ((f32)end_frame <= actor->anim_frame_e4) {
                    pose->anim_loop_count_cf = (u8)(pose->anim_loop_count_cf + 1U);
                    pose->flags_00 |= WORLD_EVT_POSE_FLAG_CYCLE_DONE;
                }
            }

            if (actor->anim_done_ee != 0) {
                actor->anim_done_ee = 0;
                if ((pose->flags_00 & WORLD_EVT_POSE_FLAG_CYCLE_DONE) == 0U) {
                    pose->anim_loop_count_cf = (u8)(pose->anim_loop_count_cf + 1U);
                }
                pose->flags_00 &= ~WORLD_EVT_POSE_FLAG_CYCLE_DONE;
            }
        }
    } else {
        if ((f64)state_entry->anim_speed_14 >= 0.0) {
            pose->anim_speed_c8 = state_entry->anim_speed_14;
        }

        pose->prev_state_flags_38 = pose->state_flags_3c;
        pose->state_flags_3c = state_entry->flags_1c;
        actor->anim_done_ee = 0;

        if (state_entry->anim_selector_10 != NULL) {
            u32 selector_bits = (u32)(uintptr_t)state_entry->anim_selector_10;
            s32 selected_anim = (s32)selector_bits;

            if (AnimPose_Get_0102(selector_bits) != 0) {
                WorldEvtAnimSelectFn select_fn =
                    (WorldEvtAnimSelectFn)(uintptr_t)state_entry->anim_selector_10;

                selected_anim = select_fn(actor_raw, pose_raw);
            } else if (AnimPose_Get_0101(selector_bits) != 0) {
                selected_anim = (s32)RenderMesh_Update_0048(
                    (s32)(uintptr_t)actor_raw,
                    state_entry->anim_selector_10,
                    (s32)pose->anim_slot_ce
                );
            }

            if (selected_anim != 0) {
                if (selected_anim != -1) {
                    pose->anim_slot_ce = (s8)RenderMesh_Update_0021(
                        actor_raw,
                        selected_anim,
                        (s32)pose->anim_slot_ce
                    );
                    pose->anim_id_cc = (s16)selected_anim;
                    if ((s32)actor->anim_slot_e8 == (s32)pose->anim_slot_ce) {
                        actor->anim_frame_e4 = 0.0f;
                    }
                }
                pose->anim_loop_count_cf = 0U;
                pose->flags_00 &= ~WORLD_EVT_POSE_FLAG_CYCLE_DONE;
            }
        }

        pose->active_state_35 = pose->requested_state_34;
    }

    if ((pose->state_flags_3c & WORLD_EVT_STATE_FLAG_RAW_SPEED) != 0U) {
        speed_scale = pose->anim_speed_c8;
    } else {
        speed_scale = pose->anim_rate_c4 * pose->anim_speed_c8;
    }

    cam_timing->delta_time *= speed_scale;
    RenderMesh_Update_0047(
        actor_raw,
        (s32)pose->anim_slot_ce,
        (s32)((pose->state_flags_3c >> 5) & 1U)
    );

    if ((pose->anim_slot_ce != -1) &&
        ((s32)actor->anim_target_slot_ea != (s32)pose->anim_slot_ce)) {
        pose->anim_loop_count_cf = 0U;
        pose->flags_00 &= ~WORLD_EVT_POSE_FLAG_CYCLE_DONE;
        actor->anim_done_ee = 0;
    }

    if ((actor->flags_e0 & WORLD_EVT_ACTOR_FLAG_FORCE_CYCLE) != 0U) {
        pose->anim_loop_count_cf = (u8)(pose->anim_loop_count_cf + 1U);
    }
}

void *WorldEvt_Update_0016(void *actor_raw, void *pose_raw, u8 state_id) {
    WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *pose = pose_raw;
    const void *scene_raw = gSceneRegistry;
    const WorldEvtSceneRegistry *scene_reg = scene_raw;
    WorldEvtStateTable *table;
    WorldEvtStateEntry *matched_entry;

    if (scene_reg->mode_00 == WORLD_EVT_SCENE_MODE_LOCKED) {
        return WorldEvt_BoolToResult(1);
    }

    if (scene_reg->mode_00 == WORLD_EVT_SCENE_MODE_MARK_ACTOR) {
        actor->flags_e0 |= WORLD_EVT_ACTOR_FLAG_SCENE_MODE4;
    }

    pose->prev_state_36 = pose->requested_state_34;
    actor->dirty_ef = 1U;
    actor->dirty_103 = 1U;

    if ((pose->state_entry_30 != NULL) && ((s32)pose->requested_state_34 == (s32)state_id)) {
        return WorldEvt_BoolToResult(1);
    }

    table = pose->state_table_2c;
    matched_entry = NULL;
    pose->requested_state_34 = (s8)state_id;
    pose->state_timer_40 = 0;

    while ((table != NULL) && (matched_entry == NULL)) {
        WorldEvtStateEntry *entry = table->entries_20;

        while (entry->state_id_00 != -1) {
            if (entry->state_id_00 == (s32)state_id) {
                matched_entry = entry;
                break;
            }
            entry++;
        }

        if (matched_entry == NULL) {
            table = table->parent_00;
        }
    }

    if (matched_entry == NULL) {
        return WorldEvt_BoolToResult(0);
    }

    pose->state_entry_30 = matched_entry;
    actor->status_2a4 &= WORLD_EVT_ACTOR_STATUS_KEEP_MASK;

    if ((actor->flags_e0 & WORLD_EVT_ACTOR_FLAG_FORCE_CYCLE) == 0U) {
        pose->anim_loop_count_cf = 0U;
        pose->flags_00 &= ~WORLD_EVT_POSE_FLAG_CYCLE_DONE;
    }

    if (pose->sound_handle_fc != NULL) {
        WorldEvt_Update_0050(actor_raw, pose_raw);
    }

    if (matched_entry->on_enter_04 != NULL) {
        matched_entry->on_enter_04(actor_raw, pose_raw);
    }

    pose->state_flags_3c = matched_entry->flags_1c;
    if ((matched_entry->flags_1c & WORLD_EVT_STATE_FLAG_STOP_VEL) != 0U) {
        actor->vel_18.x = 0.0f;
        actor->vel_18.y = 0.0f;
        actor->vel_18.z = 0.0f;
    }

    return WorldEvt_BoolToResult((s32)pose->requested_state_34 == (s32)state_id);
}

s32 WorldEvt_Update_0017(void *actor_raw, void *target_raw, s32 max_dist_bits,
                         f32 horiz_fov, f32 vert_fov) {
    const WorldEvtActor *actor = actor_raw;
    const WorldEvtActor *target = target_raw;
    f32 max_dist = WorldEvt_BitsToFloat(max_dist_bits);
    Vec3f actor_eye;
    Vec3f target_eye;
    Vec3f delta;
    f32 dist;
    Quat4f orient_quat;
    Matrix4f rot_mtx;
    Vec3f local_fwd;
    Vec3f world_fwd;
    Vec3f delta_xz;
    Vec3f fwd_xz;
    Vec3f delta_pitch;
    Vec3f fwd_pitch;
    f32 half_horiz_fov;
    f32 half_vert_fov;
    f32 delta_xz_len;
    f32 fwd_xz_len;
    f32 horiz_angle;
    f32 vert_angle;

    actor_eye = actor->pos;
    actor_eye.y += actor->offset_y_60;
    actor_eye.y = (f32)((f64)actor_eye.y +
                        ((f64)AnimPose_Dispatch_0119(actor_raw) * WORLD_EVT_EYE_HEIGHT_RATIO));

    target_eye = target->pos;
    target_eye.y += target->offset_y_60;
    target_eye.y = (f32)((f64)target_eye.y +
                         ((f64)AnimPose_Dispatch_0119(target_raw) * WORLD_EVT_EYE_HEIGHT_RATIO));

    Math_Calc_0007(&delta, &target_eye, &actor_eye);
    dist = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
    if (max_dist < dist) {
        return 0;
    }

    RenderMesh_Update_0028(&orient_quat, actor_raw);
    Math_Calc_0054(&orient_quat, &rot_mtx);

    local_fwd.x = 0.0f;
    local_fwd.y = 0.0f;
    local_fwd.z = dist;
    Math_Calc_0022(&rot_mtx, &local_fwd, &world_fwd);

    half_horiz_fov = (f32)((f64)horiz_fov * WORLD_EVT_HALF_ANGLE_SCALE);
    half_vert_fov = (f32)((f64)vert_fov * WORLD_EVT_HALF_ANGLE_SCALE);

    delta_xz.x = delta.x;
    delta_xz.y = 0.0f;
    delta_xz.z = delta.z;
    delta_xz_len = sqrtf((delta.x * delta.x) + (delta.z * delta.z));
    if (delta_xz_len != 0.0f) {
        delta_xz.x /= delta_xz_len;
        delta_xz.z /= delta_xz_len;
    }

    fwd_xz.x = world_fwd.x;
    fwd_xz.y = 0.0f;
    fwd_xz.z = world_fwd.z;
    fwd_xz_len = sqrtf((world_fwd.x * world_fwd.x) + (world_fwd.z * world_fwd.z));
    if (fwd_xz_len != 0.0f) {
        fwd_xz.x /= fwd_xz_len;
        fwd_xz.z /= fwd_xz_len;
    }

    horiz_angle = Math_Calc_0059((delta_xz.x * fwd_xz.x) +
                                 (delta_xz.y * fwd_xz.y) +
                                 (delta_xz.z * fwd_xz.z));
    if (horiz_angle < 0.0f) {
        horiz_angle = -horiz_angle;
    }
    if (half_horiz_fov < horiz_angle) {
        return 0;
    }

    delta_pitch.x = 0.0f;
    delta_pitch.y = delta.y;
    delta_pitch.z = delta_xz_len;
    Math_Update_0011(&delta_pitch);

    fwd_pitch.x = 0.0f;
    fwd_pitch.y = world_fwd.y;
    fwd_pitch.z = fwd_xz_len;
    Math_Update_0011(&fwd_pitch);

    vert_angle = Math_Calc_0059((delta_pitch.x * fwd_pitch.x) +
                                (delta_pitch.y * fwd_pitch.y) +
                                (delta_pitch.z * fwd_pitch.z));
    if (vert_angle < 0.0f) {
        vert_angle = -vert_angle;
    }
    if (half_vert_fov < vert_angle) {
        return 0;
    }

    return 1;
}

s32 WorldEvt_Update_0018(void *actor_raw, void *pose_raw, void *target_raw) {
    const WorldEvtActor *actor = actor_raw;
    const WorldEvtPoseState *pose = pose_raw;
    const WorldEvtActor *target = target_raw;

    if (pose->nav_active_04 == 0) {
        return WORLD_EVT_NAV_TARGET_SELF;
    }

    if (pose->locked_surface_e8 != 0) {
        return WORLD_EVT_NAV_TARGET_LOCKED;
    }

    if (actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) {
        s32 slot_idx = (s32)actor->mode_index_293;

        if ((actor->mode_slots_290[slot_idx] == WORLD_EVT_MODE_SLOT_CMD_LOCK) &&
            (pose->requested_state_34 == WORLD_EVT_STATE_ID_CMD_LOCK)) {
            return WORLD_EVT_NAV_TARGET_COMMAND;
        }
    }

    if (target == NULL) {
        if (actor->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_PLAYER) {
            if (pose->fallback_surface_f8 != 0) {
                return WORLD_EVT_NAV_TARGET_FALLBACK;
            }
            if ((AnimPose_Get_0130(actor_raw) != NULL) &&
                ((pose->state_flags_3c & WORLD_EVT_STATE_FLAG_IGNORE_GLOBAL) == 0U)) {
                return WORLD_EVT_NAV_TARGET_GLOBAL;
            }
        }

        if (pose->cmd_98.opcode != 0U) {
            return WORLD_EVT_NAV_TARGET_COMMAND;
        }
        return WORLD_EVT_NAV_TARGET_HOME;
    }

    if (pose->requested_state_34 == WORLD_EVT_STATE_ID_FLEE) {
        return WORLD_EVT_NAV_TARGET_FLEE;
    }

    if (target_raw == pose->primary_target_6c) {
        return WORLD_EVT_NAV_TARGET_PRIMARY;
    }

    if (target->desc_14->kind_00 == WORLD_EVT_ACTOR_KIND_DIRECT) {
        return WORLD_EVT_NAV_TARGET_DIRECT;
    }

    if (target->type_c4 == WORLD_EVT_TARGET_TYPE_STANDOFF) {
        return WORLD_EVT_NAV_TARGET_STANDOFF;
    }

    return WORLD_EVT_NAV_TARGET_DEFAULT;
}

s32 WorldEvt_Dispatch_0019(void *actor_raw, void *pose_raw, void *target_raw) {
    WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *pose = pose_raw;
    WorldEvtActor *target = target_raw;
    Vec3f goal_pos;
    s32 goal_surface = 0;
    s32 nav_mode = WorldEvt_Update_0018(actor_raw, pose_raw, target_raw);

    switch (nav_mode) {
    case WORLD_EVT_NAV_TARGET_SELF:
        goal_pos = actor->pos;
        goal_surface = (s32)(uintptr_t)actor->surface_10;
        break;

    case WORLD_EVT_NAV_TARGET_COMMAND: {
        const WorldEvtCommandWaypoint *waypoint = SwarmCommand_Dispatch(&pose->cmd_98);

        goal_pos = waypoint->pos;
        goal_surface = waypoint->surface_0c;
        break;
    }

    case WORLD_EVT_NAV_TARGET_HOME:
        goal_pos = pose->home_pos_b4;
        goal_surface = pose->home_surface_c0;
        break;

    case WORLD_EVT_NAV_TARGET_STANDOFF: {
        Vec3f offset_dir;
        Vec3f stand_pos;
        f32 stand_dist;

        if (pose->ref_actor_84 != NULL) {
            Math_Calc_0007(&offset_dir, &target->pos, &pose->ref_actor_84->pos);
            offset_dir.y = 0.0f;
            Math_Update_0011(&offset_dir);
        } else {
            offset_dir.x = 0.0f;
            offset_dir.y = 0.0f;
            offset_dir.z = 0.0f;
        }

        stand_dist = AnimPose_Dispatch_0120(target_raw) +
                     AnimPose_Dispatch_0120(actor_raw) +
                     WORLD_EVT_STANDOFF_MARGIN;
        Math_Calc_0008(&offset_dir, &offset_dir, stand_dist);
        Math_Calc_0006(&stand_pos, &target->pos, &offset_dir);
        AnimPose_Update_0171(target_raw, stand_pos.x, stand_pos.y, stand_pos.z,
                             &goal_pos, &goal_surface, 0, 0);
        break;
    }

    case WORLD_EVT_NAV_TARGET_FLEE:
        goal_surface = RenderFx_Update_0076(
            actor_raw,
            pose->excluded_poly_88,
            WorldEvt_FloatToBits(target->pos.x),
            WorldEvt_FloatToBits(target->pos.y),
            WorldEvt_FloatToBits(target->pos.z),
            (s32)(uintptr_t)target->surface_10,
            pose->state_entry_30->nav_config_0c,
            &goal_pos
        );
        if (goal_surface == 0) {
            goal_pos = target->pos;
            goal_surface = (s32)(uintptr_t)target->surface_10;
        }
        break;

    case WORLD_EVT_NAV_TARGET_FALLBACK:
        goal_pos = pose->fallback_pos_ec;
        goal_surface = pose->fallback_surface_f8;
        break;

    case WORLD_EVT_NAV_TARGET_LOCKED:
        goal_pos = pose->locked_pos_dc;
        goal_surface = pose->locked_surface_e8;
        break;

    case WORLD_EVT_NAV_TARGET_GLOBAL: {
        const void *global_pos_raw = &gWorldState_0086;
        const Vec3f *global_pos = global_pos_raw;

        goal_pos = *global_pos;
        goal_surface = (s32)gWorldState_0087;
        break;
    }

    case WORLD_EVT_NAV_TARGET_PRIMARY:
    case WORLD_EVT_NAV_TARGET_DIRECT:
    case WORLD_EVT_NAV_TARGET_DEFAULT:
    default:
        goal_pos = target->pos;
        goal_surface = (s32)(uintptr_t)target->surface_10;
        break;
    }

    if ((pose->state_flags_3c & WORLD_EVT_STATE_FLAG_DIRECT_MOVE) != 0U) {
        if (ActorFx_Calc_0024(actor->surface_10, goal_pos.x, goal_pos.z) != 0) {
            pose->goal_y_94 = goal_pos.y;
        } else {
            pose->goal_y_94 = goal_pos.y + WORLD_EVT_STEP_HEIGHT_OFFSET;
        }

        Math_Calc_0007(&goal_pos, &goal_pos, &actor->pos);
        pose->goal_yaw_90 = Math_Update_0005(&goal_pos) + WORLD_EVT_PI;
        return 1;
    }

    {
        Vec3f step_pos;
        s32 has_path = RenderFx_Update_0075(
            actor_raw,
            WorldEvt_FloatToBits(goal_pos.x),
            WorldEvt_FloatToBits(goal_pos.y),
            WorldEvt_FloatToBits(goal_pos.z),
            goal_surface,
            pose->state_entry_30->nav_config_0c,
            &step_pos
        );

        if (has_path != 0) {
            if (ActorFx_Calc_0024(actor->surface_10, step_pos.x, step_pos.z) != 0) {
                pose->goal_y_94 = step_pos.y;
            } else {
                pose->goal_y_94 = step_pos.y + WORLD_EVT_STEP_HEIGHT_OFFSET;
            }

            Math_Calc_0007(&step_pos, &step_pos, &actor->pos);
            pose->goal_yaw_90 = Math_Update_0005(&step_pos) + WORLD_EVT_PI;
            return 1;
        }
    }

    if (nav_mode == WORLD_EVT_NAV_TARGET_FALLBACK) {
        pose->fallback_surface_f8 = 0;
    }

    if (nav_mode == WORLD_EVT_NAV_TARGET_FLEE) {
        pose->goal_y_94 = goal_pos.y;
        pose->goal_yaw_90 = actor->yaw_5c +
                            WorldEvt_Update_0039(actor_raw, goal_pos.x, goal_pos.y, goal_pos.z);
        return 1;
    }

    return 0;
}
