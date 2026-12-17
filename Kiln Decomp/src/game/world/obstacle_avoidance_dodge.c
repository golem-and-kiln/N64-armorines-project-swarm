/* World event obstacle-avoidance steering, aim-cone dodge detection, LOS checks, and pose state updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/obstacle_avoidance_dodge.h"

/* Converts an IEEE-754 float value into its raw 32-bit integer representation. */
static s32 WorldEvt_FloatToBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

/* Converts a raw 32-bit integer bit pattern into its IEEE-754 float value. */
static f32 WorldEvt_BitsToFloat(s32 bits) {
    f32 value = 0.0f;

    memcpy(&value, &bits, sizeof(value));
    return value;
}

/* Computes the signed horizontal yaw delta from an actor's heading to (target_x, target_z). */
static f32 WorldEvt_ComputeYawDelta(const WorldEvtActor *actor, f32 target_x, f32 target_z) {
    f32 dx = target_x - actor->pos.x;
    f32 dz = target_z - actor->pos.z;
    f32 dist = sqrtf((dx * dx) + (dz * dz));
    f32 angle = 0.0f;

    if (dist != 0.0f) {
        f32 sin_yaw = sinf(actor->yaw_5c);
        f32 neg_cos_yaw = -cosf(actor->yaw_5c);
        f32 clamped_dot = ((dx * (-sin_yaw)) + (dz * neg_cos_yaw)) / dist;

        if (clamped_dot > 1.0f) {
            clamped_dot = 1.0f;
        } else if (clamped_dot < -1.0f) {
            clamped_dot = -1.0f;
        }

        angle = Math_Calc_0059(clamped_dot);
        if (((dx * neg_cos_yaw) + (dz * sin_yaw)) <= 0.0f) {
            angle = -angle;
        }
    }

    return angle;
}

/* Clamps and integrates a yaw step by frame delta time without overshooting target_yaw_delta. */
static void WorldEvt_StepYawToward(void *actor_raw, f32 max_turn_rate, f32 target_yaw_delta) {
    const void *cam_timing_raw = kCameraTable_0008;
    const WorldEvtCameraTiming *cam_timing = cam_timing_raw;
    f32 yaw_delta = target_yaw_delta;
    f32 turn_speed;
    f32 step_delta;
    f32 abs_step;
    f32 abs_target;

    if (AnimPose_Calc_0107(yaw_delta) != 0) {
        yaw_delta = 0.0f;
    }

    turn_speed = yaw_delta;
    if (max_turn_rate < turn_speed) {
        turn_speed = max_turn_rate;
    } else if (turn_speed < -max_turn_rate) {
        turn_speed = -max_turn_rate;
    }

    step_delta = turn_speed * cam_timing->delta_time;
    abs_step = (step_delta < 0.0f) ? -step_delta : step_delta;
    abs_target = (yaw_delta < 0.0f) ? -yaw_delta : yaw_delta;

    if (abs_target < abs_step) {
        step_delta = yaw_delta;
    }

    WorldEvt_Update_0040(actor_raw, step_delta);
}

/* Initializes a default 0x44-byte target info record centered at the actor's position. */
static void WorldEvt_InitTargetInfo(WorldEvtTargetInfo *info, const WorldEvtActor *actor) {
    info->nav_mode_00 = WORLD_EVT_TARGET_INFO_KIND_DEFAULT;
    info->target_04 = 0;
    info->yaw_delta_08 = 0.0f;
    info->goal_pos_0c = actor->pos;
    info->delta_3d_18.x = 0.0f;
    info->delta_3d_18.y = 0.0f;
    info->delta_3d_18.z = 0.0f;
    info->dist_3d_24 = 0.0f;
    info->flat_pos_28.x = actor->pos.x;
    info->flat_pos_28.y = 0.0f;
    info->flat_pos_28.z = actor->pos.z;
    info->delta_xz_34.x = 0.0f;
    info->delta_xz_34.y = 0.0f;
    info->delta_xz_34.z = 0.0f;
    info->dist_xz_40 = 0.0f;
}

f32 WorldEvt_Update_0023(void *actor_raw, f32 target_x, s32 target_y_bits,
                         f32 target_z, s32 ignore_actor_addr, f32 probe_dist_scale) {
    const WorldEvtActor *actor = actor_raw;
    f32 base_yaw = WorldEvt_ComputeYawDelta(actor, target_x, target_z);

    if ((actor->flags_e0 & WORLD_EVT_ACTOR_FLAG_AVOID_OBSTACLES) != 0U) {
        void *probe_cfg = NULL;
        f32 target_y = WorldEvt_BitsToFloat(target_y_bits);

        if (ActorFx_Update_0002(actor_raw, target_x, target_y, target_z, &probe_cfg) != 0) {
            const void *ray_hit_raw = gRenderState_0085;
            const WorldEvtRaycastHit *ray_hit = ray_hit_raw;
            u32 prefer_side;
            s32 step;

            if ((ignore_actor_addr != 0) &&
                ((s32)(uintptr_t)ray_hit->hit_actor_00 == ignore_actor_addr)) {
                return base_yaw;
            }

            prefer_side = ((u32)(uintptr_t)actor_raw % WORLD_EVT_ACTOR_STRIDE) & 1U;

            for (step = 1; step < WORLD_EVT_AVOID_MAX_STEPS; step++) {
                f32 offset_angle = (f32)step * WORLD_EVT_AVOID_STEP_RAD;
                s32 side;

                for (side = 0; side < 2; side++) {
                    f32 cand_yaw;
                    f32 extra_margin;
                    f32 probe_angle;
                    f32 probe_x;
                    f32 probe_z;

                    if ((u32)side != prefer_side) {
                        cand_yaw = base_yaw + offset_angle;
                        extra_margin = WORLD_EVT_AVOID_MARGIN_RAD;
                    } else {
                        cand_yaw = base_yaw - offset_angle;
                        extra_margin = -WORLD_EVT_AVOID_MARGIN_RAD;
                    }

                    probe_angle = actor->yaw_5c + WORLD_EVT_PI_RAD + cand_yaw;
                    probe_x = actor->pos.x +
                              (sinf(probe_angle) * (probe_dist_scale * AnimPose_Dispatch_0120(actor_raw)));
                    probe_z = actor->pos.z +
                              (cosf(probe_angle) * (probe_dist_scale * AnimPose_Dispatch_0120(actor_raw)));

                    if (ActorFx_Update_0002(actor_raw, probe_x, actor->pos.y, probe_z, NULL) == 0) {
                        cand_yaw += extra_margin;
                        Math_Calc_0051(&cand_yaw);
                        return cand_yaw;
                    }
                }
            }
        }
    }

    return base_yaw;
}

s32 WorldEvt_Update_0024(void *actor_raw, void *pose_raw, void *target_raw, f32 cone_angle) {
    const WorldEvtActor *actor = actor_raw;
    const WorldEvtActor *target = target_raw;
    f32 actor_base_y;
    f32 actor_top_y;
    Vec3f actor_aim;
    Vec3f target_aim;
    f32 yaw_delta;
    f32 abs_yaw;
    Vec3f to_actor;
    Vec3f target_fwd;
    f32 dot;
    f32 aim_angle;

    (void)pose_raw;

    if (target == NULL) {
        return 0;
    }

    if ((target->flags_e0 & WORLD_EVT_ACTOR_FLAG_SLOT_OWNER) != 0U) {
        WorldEvtOwnerProxy *owner = target->owner_1bc;

        if (ActorSlot_Update_0058(owner, (s32)owner->slot_id_5c0) <= 0) {
            return 0;
        }
        if ((owner->flags_66c & WORLD_EVT_OWNER_FLAG_AIM_ACTIVE) == 0U) {
            return 0;
        }
    } else {
        switch (target->desc_14->kind_00) {
        case WORLD_EVT_KIND_PRIMARY:
            if (target->sub_state_21c < WORLD_EVT_SUBSTATE_AIM_MIN) {
                return 0;
            }
            break;

        case WORLD_EVT_KIND_ALT:
            if (target->ai_state_184 != WORLD_EVT_AISTATE_AIM_ACTIVE) {
                return 0;
            }
            break;

        default:
            return 0;
        }
    }

    actor_base_y = actor->pos.y + actor->offset_y_60;
    actor_top_y = actor_base_y + AnimPose_Dispatch_0119(actor_raw);

    target_aim.x = target->pos.x;
    target_aim.y = (f32)((f64)(target->pos.y + target->offset_y_60) +
                         ((f64)AnimPose_Dispatch_0119(target_raw) * WORLD_EVT_EYE_HEIGHT_RATIO_AIM));
    target_aim.z = target->pos.z;

    actor_aim.x = actor->pos.x;
    actor_aim.z = actor->pos.z;
    if (actor_top_y < target_aim.y) {
        actor_aim.y = actor_top_y;
    } else if (target_aim.y < actor_base_y) {
        actor_aim.y = actor_base_y;
    } else {
        actor_aim.y = target_aim.y;
    }

    yaw_delta = WorldEvt_ComputeYawDelta(actor, target_aim.x, target_aim.z);
    abs_yaw = (yaw_delta < 0.0f) ? -yaw_delta : yaw_delta;

    if ((abs_yaw > WORLD_EVT_SIDE_ANGLE_MIN_RAD) && (abs_yaw < WORLD_EVT_SIDE_ANGLE_MAX_RAD)) {
        return 0;
    }

    Math_Calc_0007(&to_actor, &actor_aim, &target_aim);
    Math_Update_0011(&to_actor);
    RenderMesh_Update_0057(&target_fwd, target_raw, 0, 0, WorldEvt_FloatToBits(1.0f));

    dot = (to_actor.x * target_fwd.x) + (to_actor.y * target_fwd.y) + (to_actor.z * target_fwd.z);
    aim_angle = Math_Calc_0059(dot);

    if ((f64)aim_angle < ((f64)cone_angle * WORLD_EVT_HALF_CONE_SCALE)) {
        f32 cross_y = (to_actor.x * (-target_fwd.z)) + (to_actor.z * target_fwd.x);

        return (cross_y < 0.0f) ? -1 : 1;
    }

    return 0;
}

s32 WorldEvt_Update_0025(void *actor_raw) {
    s32 type_id = (s32)AnimPose_Update_0176(actor_raw);

    switch (type_id) {
    case 1:
    case 2:
        return 0;

    case 3:
    case 4:
        return 1;

    case 5:
    case 6:
        return 2;

    case 9:
    case 10:
    case 100:
    case 102:
    case 1000:
    case 1001:
        return 4;

    case 11:
    case 12:
        return 5;

    case 13:
    case 14:
        return 6;

    case 15:
    case 16:
        return 7;

    case 17:
    case 18:
        return 8;

    case 19:
    case 20:
        return 9;

    case 7:
    case 8:
    default:
        return 3;
    }
}

void WorldEvt_Get_0026(void *packet_raw, s32 kind_00, s32 param0_04,
                       s32 param1_08, s32 param2_0c, s32 param3_10) {
    WorldEvtPacket *packet = packet_raw;

    packet->kind_00 = kind_00;
    packet->param0_04 = param0_04;
    packet->param1_08 = param1_08;
    packet->param2_0c = param2_0c;
    packet->param3_10 = param3_10;
}

void WorldEvt_Calc_0027(void *state_raw, void *spawn_desc_raw,
                        s32 unused_p3, s32 unused_p4, void *actor_raw) {
    WorldEvtPoseState *state = state_raw;
    const WorldEvtSpawnDesc *spawn_desc = spawn_desc_raw;
    const WorldEvtActor *actor = actor_raw;
    const void *world_mode_raw = gWorldState_0094;
    const WorldEvtWorldMode *world_mode = world_mode_raw;
    s8 sub_byte = 0;
    f32 stat_b = WORLD_EVT_DEFAULT_STAT_B;
    f32 stat_c = WORLD_EVT_DEFAULT_STAT_C;
    f32 health_val = stat_b;
    s32 scaled_health;

    (void)unused_p3;
    (void)unused_p4;

    state->slot_0c = -1;

    if (spawn_desc != NULL) {
        s32 kind = spawn_desc->kind_00;

        sub_byte = spawn_desc->sub_byte_12;
        switch (kind) {
        case WORLD_EVT_KIND_PRIMARY:
            health_val = (f32)spawn_desc->health_18;
            stat_b = (f32)spawn_desc->stat_4d;
            stat_c = (f32)spawn_desc->stat_4c;
            break;

        case WORLD_EVT_KIND_ALT:
            health_val = (f32)spawn_desc->health_18;
            break;

        case WORLD_EVT_KIND_DESC_HP_A:
        case WORLD_EVT_KIND_DESC_HP_B:
            health_val = (f32)actor->desc_14->base_health_40;
            break;

        default:
            break;
        }

        if (((spawn_desc->kind_00 == WORLD_EVT_KIND_PRIMARY) ||
             (spawn_desc->kind_00 == WORLD_EVT_KIND_ALT)) &&
            (world_mode->mode_00 == WORLD_EVT_WORLD_MODE_HARD)) {
            health_val = (f32)((f64)health_val * WORLD_EVT_HARD_HEALTH_SCALE);
            stat_c = WORLD_EVT_HARD_STAT_C;
        }
    }

    scaled_health = ((s32)health_val) << 8;
    state->stat_10 = (s8)(s32)stat_b;
    state->sub_byte_11 = sub_byte;
    state->stat_d0 = (s8)(s32)stat_c;
    state->health_04 = scaled_health;
    state->max_health_08 = scaled_health;
}

void WorldEvt_Update_0028(void *actor_raw, void *state_raw) {
    WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *state = state_raw;
    void *cam_timing_raw = kCameraTable_0008;
    WorldEvtCameraTiming *cam_timing = cam_timing_raw;
    WorldEvtSoundHandle *sound_handle = state->sound_handle_fc;

    if ((sound_handle != NULL) && (sound_handle->sound_id_0c == -1)) {
        WorldEvt_Update_0050(actor_raw, state_raw);
    }

    if (state->skip_frames_d1 != 0U) {
        state->skip_frames_d1 = (u8)(state->skip_frames_d1 - 1U);
        cam_timing->delta_time = 0.0f;
        return;
    }

    if (actor->active_17c != 0) {
        if (actor->desc_14->kind_00 == WORLD_EVT_KIND_PRE_SYNC) {
            state->prev_pos_48 = actor->pos;
            state->prev_yaw_60 = actor->yaw_5c;
        }

        state->curr_pos_54 = actor->pos;
        state->elapsed_time_40 += cam_timing->delta_time;

        WorldEvt_Update_0014(actor_raw, state_raw);

        if ((actor->flags_e0 & WORLD_EVT_ACTOR_FLAG_EXTRA_UPDATE) != 0U) {
            WorldEvt_Update_0013(actor_raw, state_raw);
        }

        if (state->update_cb_100 != NULL) {
            state->update_cb_100(actor_raw, state_raw);
        }

        WorldEvt_Update_0015(actor_raw, state_raw);

        if (actor->desc_14->kind_00 != WORLD_EVT_KIND_PRE_SYNC) {
            state->prev_pos_48 = actor->pos;
            state->prev_yaw_60 = actor->yaw_5c;
        }
    }
}

void WorldEvt_Update_0029(void *actor_raw, void *state_raw, void *out_delta_raw) {
    WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *state = state_raw;
    WorldEvtMotionDelta *out_delta = out_delta_raw;

    Math_Calc_0007(&out_delta->delta_3d, &actor->pos, &state->prev_pos_48);
    out_delta->dir_3d = out_delta->delta_3d;
    Math_Update_0011(&out_delta->dir_3d);
    out_delta->dist_3d = sqrtf((out_delta->delta_3d.x * out_delta->delta_3d.x) +
                               (out_delta->delta_3d.y * out_delta->delta_3d.y) +
                               (out_delta->delta_3d.z * out_delta->delta_3d.z));

    out_delta->delta_xz.x = out_delta->delta_3d.x;
    out_delta->delta_xz.y = 0.0f;
    out_delta->delta_xz.z = out_delta->delta_3d.z;
    out_delta->dir_xz = out_delta->delta_xz;
    Math_Update_0011(&out_delta->dir_xz);
    out_delta->dist_xz = sqrtf((out_delta->delta_xz.x * out_delta->delta_xz.x) +
                               (out_delta->delta_xz.y * out_delta->delta_xz.y) +
                               (out_delta->delta_xz.z * out_delta->delta_xz.z));

    out_delta->yaw_delta = actor->yaw_5c - state->prev_yaw_60;
}

s16 WorldEvt_Update_0030(void *actor_raw, void *pose_raw, void *table_raw, s32 event_mask) {
    const WorldEvtAnimEntry *entry = table_raw;
    WorldEvtWeightedPool pool;
    s32 default_anim_id;
    s16 chosen_anim_id;
    s32 result_anim_id;

    (void)pose_raw;

    ActorFx_Stub_0074(&pool);
    default_anim_id = entry->anim_id;

    while (entry->mask != -1) {
        if ((entry->mask == 0) && (pool.count != 0)) {
            break;
        }
        if (((entry->mask & event_mask) != 0) &&
            (RenderMesh_Update_0021(actor_raw, entry->anim_id, -1) != -1)) {
            ActorFx_Get_0075(&pool, (s16)entry->anim_id, WORLD_EVT_ANIM_POOL_WEIGHT);
        }
        entry++;
    }

    if (pool.count == 0) {
        ActorFx_Get_0075(&pool, (s16)default_anim_id, WORLD_EVT_ANIM_POOL_WEIGHT);
    }

    chosen_anim_id = ActorFx_Update_0076(&pool);
    result_anim_id = default_anim_id;
    if (RenderMesh_Update_0021(actor_raw, (s32)chosen_anim_id, -1) != -1) {
        result_anim_id = (s32)chosen_anim_id;
    }

    return (s16)result_anim_id;
}

void WorldEvt_Update_0031(void *actor_raw, void *pose_raw,
                          f32 max_turn_rate, f32 target_yaw_delta) {
    (void)pose_raw;
    WorldEvt_StepYawToward(actor_raw, max_turn_rate, target_yaw_delta);
}

void WorldEvt_Update_0032(s32 actor_addr, void *target_raw, f32 max_turn_rate) {
    const WorldEvtActor *target = target_raw;

    if (target != NULL) {
        WorldEvtActor *actor = (WorldEvtActor *)(uintptr_t)(u32)actor_addr;
        void *actor_raw = actor;
        f32 yaw_delta = WorldEvt_Update_0023(
            actor_raw,
            target->pos.x,
            WorldEvt_FloatToBits(target->pos.y),
            target->pos.z,
            (s32)(uintptr_t)target_raw,
            WORLD_EVT_STEER_LOOKAHEAD_SCALE
        );

        WorldEvt_StepYawToward(actor_raw, max_turn_rate, yaw_delta);
    }
}

s32 WorldEvt_Update_0033(void *actor_raw, void *target_raw) {
    WorldEvtActor *actor = actor_raw;
    const WorldEvtActor *target = target_raw;
    WorldEvtActorHeader saved_header;
    Vec3f target_eye;
    f32 actor_eye_y;

    memcpy(&saved_header, actor, sizeof(saved_header));

    actor_eye_y = (f32)((f64)actor->pos.y +
                        ((f64)AnimPose_Dispatch_0119(actor_raw) * WORLD_EVT_EYE_HEIGHT_RATIO_LOS));
    actor->pos.y = actor_eye_y + actor->offset_y_60;

    target_eye = target->pos;
    target_eye.y = (f32)((f64)target_eye.y +
                         ((f64)AnimPose_Dispatch_0119(target_raw) * WORLD_EVT_EYE_HEIGHT_RATIO_LOS));
    target_eye.y += target->offset_y_60;

    RenderFx_Update_0078(actor_raw, target_eye.x, target_eye.y, target_eye.z, &gRenderState_0080);

    memcpy(actor, &saved_header, sizeof(saved_header));

    if (gAnimState_0034 != 0) {
        const WorldEvtSurfaceHit *hit_a =
            (const WorldEvtSurfaceHit *)(uintptr_t)(u32)gAnimState_0034;

        if ((hit_a->flags_02 & WORLD_EVT_SURFACE_FLAG_BLOCK) != 0U) {
            return 1;
        }
    }

    if (gAnimState_0036 != 0) {
        const WorldEvtSurfaceHit *hit_b =
            (const WorldEvtSurfaceHit *)(uintptr_t)(u32)gAnimState_0036;

        if ((hit_b->flags_02 & WORLD_EVT_SURFACE_FLAG_BLOCK) != 0U) {
            return 1;
        }
    }

    return 0;
}

s32 WorldEvt_Update_0034(void *actor_raw, void *target_raw) {
    const WorldEvtActor *actor = actor_raw;
    WorldEvtActor *target = target_raw;
    const void *ray_hit_raw = gRenderState_0085;
    const WorldEvtRaycastHit *ray_hit = ray_hit_raw;
    WorldEvtActorHeader saved_header;
    Vec3f actor_eye;
    f32 target_eye_y;
    s32 blocked;

    memcpy(&saved_header, target, sizeof(saved_header));

    target_eye_y = target->pos.y +
                   (AnimPose_Dispatch_0119(target_raw) * WORLD_EVT_EYE_HEIGHT_RATIO_SIGHT);
    target->pos.y = target_eye_y + target->offset_y_60;

    actor_eye = actor->pos;
    actor_eye.y = (actor_eye.y +
                   (AnimPose_Dispatch_0119(actor_raw) * WORLD_EVT_EYE_HEIGHT_RATIO_SIGHT)) +
                  actor->offset_y_60;

    blocked = RenderFx_Update_0078(target_raw, actor_eye.x, actor_eye.y, actor_eye.z,
                                   &gRenderState_0081);
    if (ray_hit->hit_actor_00 == actor_raw) {
        blocked = 0;
    }

    memcpy(target, &saved_header, sizeof(saved_header));
    return blocked;
}

void WorldEvt_Stub_0035(void *state_raw, s32 forced_target, s32 timer_bits) {
    WorldEvtPoseState *state = state_raw;

    state->forced_target_7c = forced_target;
    state->forced_timer_80 = WorldEvt_BitsToFloat(timer_bits);
}

void WorldEvt_Update_0036(void *actor_raw, void *state_raw, void *info_pair_raw,
                          s32 dispatch_secondary, s32 dispatch_primary) {
    const WorldEvtActor *actor = actor_raw;
    WorldEvtPoseState *state = state_raw;
    WorldEvtTargetPair *info_pair = info_pair_raw;
    const void *cam_timing_raw = kCameraTable_0008;
    const WorldEvtCameraTiming *cam_timing = cam_timing_raw;

    if (state->forced_timer_80 > 0.0f) {
        f32 next_timer = state->forced_timer_80 - cam_timing->delta_time;

        state->forced_timer_80 = next_timer;
        if (next_timer <= 0.0f) {
            state->forced_target_7c = 0;
            state->forced_timer_80 = 0.0f;
        }
    }

    if (dispatch_secondary != 0) {
        WorldEvt_Dispatch_0021(actor_raw, state_raw, state->nav_target_8c,
                               (s32)(uintptr_t)&info_pair->secondary);
    } else {
        WorldEvt_InitTargetInfo(&info_pair->secondary, actor);
    }

    if (dispatch_primary != 0) {
        WorldEvt_Dispatch_0022(actor_raw, state_raw, state->ref_actor_84, &info_pair->primary);
        return;
    }

    WorldEvt_InitTargetInfo(&info_pair->primary, actor);
}
