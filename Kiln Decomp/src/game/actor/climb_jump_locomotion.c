/* Actor entity slot locomotion updates for swimming, climbing, command dispatch, arc jumps, and mounts. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/climb_jump_locomotion.h"

static s32 ActorSlot_FloatBits(f32 value) {
    union {
        f32 f;
        s32 bits;
    } conv;

    conv.f = value;
    return conv.bits;
}

static f32 ActorSlot_AbsF32(f32 value) {
    return (value < 0.0f) ? -value : value;
}

static void ActorSlot_ResetSubsystemStatus(SwarmSubsystemStatus *status) {
    status->header_word = 0U;
    status->primary_active = 0U;
    status->active_value = 0xFFFFFFFFU;
    status->secondary_active = 0U;
}

static s32 ActorSlot_TryTriggerJumpState(ActorSlotEntity *actor,
                                         SwarmActorInstance *actor_base,
                                         const ActorSlotPose *pose,
                                         void *pose_raw) {
    if (((actor->flags_7a0 & ACTOR_SLOT_FLAG_7A0_LOCK_JUMP) == 0U)
        && ((f64)actor->jump_timer_6a4 <= ACTOR_SLOT_JUMP_TIMER_MAX_D)
        && ((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_NO_JUMP) == 0U)
        && ((pose->desc_14->flags_14 & ACTOR_SLOT_DESC_FLAG_CAN_JUMP) != 0U)
        && (actor->stance_mode_6cc == 0)
        && ((actor->buttons_670 & ACTOR_SLOT_BTN_JUMP) != 0U)) {
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_JUMP);
        return 1;
    }

    return 0;
}

static void ActorSlot_UpdateSwimActionCode(ActorSlotEntity *actor) {
    if ((actor->action_code_7fc == ACTOR_SLOT_ACTION_LOCKED) && (actor->action_lock_ee == 0)) {
        return;
    }

    if ((f64)actor->move_speed_x_680 >= ACTOR_SLOT_SWIM_SPEED_THRESH_D) {
        actor->action_code_7fc = ACTOR_SLOT_ACTION_SWIM_FWD;
    } else if ((f64)actor->move_speed_x_680 <= -ACTOR_SLOT_SWIM_SPEED_THRESH_D) {
        actor->action_code_7fc = ACTOR_SLOT_ACTION_SWIM_BACK;
    } else {
        actor->action_code_7fc = ACTOR_SLOT_ACTION_SWIM_IDLE;
    }
}

void ActorSlot_Update_0008(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    ActorSlotPose *pose = pose_raw;
    const void *timing_raw = kCameraTable_0008;
    const ActorSlotFrameTiming *timing = timing_raw;
    f32 sfx_timer;

    if (actor->stance_mode_6cc != 0) {
        actor->stance_mode_6cc = 0;
    }

    actor->mode_610 = (actor->swim_speed_688 != 0.0f)
        ? ACTOR_SLOT_MODE_SWIM_MOVE
        : ACTOR_SLOT_MODE_SWIM_IDLE;

    Math_Calc_0063(&actor->roll_6d8, 0.0f, ACTOR_SLOT_SMOOTH_QUARTER_F);
    ActorState_Update_0035(actor_raw, pose_raw, kActorTable_0022);
    ActorState_Update_0036(actor_raw, pose_raw, kActorTable_0028);

    if ((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_IN_WATER) == 0U) {
        ActorSlot_ResetSubsystemStatus(&actor->sub_status_8c8);
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_FALL);
        return;
    }

    if (((f64)(actor->pitch_6d0 * ACTOR_SLOT_RAD_TO_DEG_F) < ACTOR_SLOT_DIVE_PITCH_DEG_D)
        && (actor->fwd_input_668 > 0.0f)) {
        actor->saved_pos_6a8.y = (AnimPose_Update_0172(pose_raw) - actor->offset_6e8.y)
            - ACTOR_SLOT_DIVE_HEIGHT_OFFSET_F;
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_SUBMERGE);
        return;
    }

    if ((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_GROUNDED) == 0U) {
        f32 surface_height;
        f32 target_height;

        pose->vel_18.y = 0.0f;
        surface_height = AnimPose_Update_0172(pose_raw);
        target_height = (f32)((f64)surface_height
                              - ((f64)actor->offset_6e8.y * ACTOR_SLOT_SURFACE_HEIGHT_SCALE));
        Math_Calc_0063(&actor->saved_pos_6a8.y, target_height, ACTOR_SLOT_SMOOTH_HALF_F);
    }

    actor->bob_rot_6dc.x = (f32)((f64)sinf(actor->phase_618 * ACTOR_SLOT_BOB_FREQ_X_F)
                                 * ACTOR_SLOT_BOB_AMP_SURFACE_D);
    actor->bob_rot_6dc.y = (f32)((f64)sinf(actor->phase_618 * ACTOR_SLOT_BOB_FREQ_Y_F)
                                 * ACTOR_SLOT_BOB_AMP_SURFACE_D);
    actor->bob_rot_6dc.z = (f32)((f64)sinf(actor->phase_618 * ACTOR_SLOT_BOB_FREQ_Z_F)
                                 * ACTOR_SLOT_BOB_AMP_SURFACE_D);

    if (ActorSlot_TryTriggerJumpState(actor, actor_base, pose, pose_raw) != 0) {
        return;
    }

    ActorSlot_UpdateSwimActionCode(actor);

    sfx_timer = actor->sfx_timer_c8c + timing->frame_delta;
    actor->sfx_timer_c8c = sfx_timer;
    if (((f64)actor->swim_speed_688 > ACTOR_SLOT_SFX_SPEED_THRESH_D)
        && ((f64)sfx_timer > ACTOR_SLOT_SFX_TIMER_LIMIT_D)) {
        const void *sfx_raw = kActorTable_0029;
        const ActorSlotSfxId *sfx_table = sfx_raw;

        actor->sfx_timer_c8c = 0.0f;
        Hud_Update_0112(
            sfx_table->sfx_id,
            ActorSlot_FloatBits(pose->pos.x),
            ActorSlot_FloatBits(pose->pos.y),
            ActorSlot_FloatBits(pose->pos.z),
            0,
            -1
        );
    }
}

void ActorSlot_Update_0009(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    ActorSlotPose *pose = pose_raw;
    const void *timing_raw = kCameraTable_0008;
    const ActorSlotFrameTiming *timing = timing_raw;
    f32 sfx_timer;

    if (actor->stance_mode_6cc != 0) {
        actor->stance_mode_6cc = 0;
    }

    actor->mode_610 = (actor->swim_speed_688 != 0.0f)
        ? ACTOR_SLOT_MODE_DIVE_MOVE
        : ACTOR_SLOT_MODE_DIVE_IDLE;

    ActorState_Update_0035(actor_raw, pose_raw, kActorTable_0032);

    actor->bob_rot_6dc.x = (f32)((2.0 * (f64)sinf(actor->phase_618 * ACTOR_SLOT_BOB_FREQ_X_F))
                                 * ACTOR_SLOT_DEG_TO_RAD_D);
    actor->bob_rot_6dc.y = (f32)((2.0 * (f64)sinf(actor->phase_618 * ACTOR_SLOT_BOB_FREQ_Y_F))
                                 * ACTOR_SLOT_DEG_TO_RAD_D);
    actor->bob_rot_6dc.z = (f32)((2.0 * (f64)sinf(actor->phase_618 * ACTOR_SLOT_BOB_FREQ_Z_F))
                                 * ACTOR_SLOT_DEG_TO_RAD_D);

    ActorSlot_Update_0001(actor_raw, pose_raw, kActorTable_0030);

    if (((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_SUBMERGED) == 0U)
        && (actor->phase_618 > ACTOR_SLOT_SUBMERGE_EXIT_PHASE_F)) {
        s32 next_state;

        ActorSlot_ResetSubsystemStatus(&actor->sub_status_8c8);
        pose->vel_18.y = 0.0f;

        if (gActorFreezeFlag != 1U) {
            if (actor->exit_alert_use_pos_7e8 != 0) {
                Hud_Update_0112(
                    0,
                    ActorSlot_FloatBits(actor->pos.x),
                    ActorSlot_FloatBits(actor->pos.y),
                    ActorSlot_FloatBits(actor->pos.z),
                    (s32)(uintptr_t)&actor->pos,
                    -1
                );
            } else if (actor->timer_7e0 > ACTOR_SLOT_CAMERA_ALERT_TIME_F) {
                ActorSlotCamera *camera = actor->camera;

                Hud_Update_0112(
                    0,
                    ActorSlot_FloatBits(camera->pos_118.x),
                    ActorSlot_FloatBits(camera->pos_118.y),
                    ActorSlot_FloatBits(camera->pos_118.z),
                    (s32)(uintptr_t)&camera->pos_118,
                    -1
                );
            }
        }

        if ((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_GROUNDED) != 0U) {
            next_state = ACTOR_SLOT_STATE_GROUND;
        } else if ((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_IN_WATER) != 0U) {
            next_state = ACTOR_SLOT_STATE_SURFACE;
        } else {
            next_state = ACTOR_SLOT_STATE_FALL;
        }

        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, next_state);
    }

    ActorSlot_UpdateSwimActionCode(actor);

    sfx_timer = actor->sfx_timer_c8c + timing->frame_delta;
    actor->sfx_timer_c8c = sfx_timer;
    if (((f64)actor->swim_speed_688 > ACTOR_SLOT_SFX_SPEED_THRESH_D)
        && (sfx_timer > ACTOR_SLOT_SUBMERGE_SFX_LIMIT_F)) {
        const void *sfx_raw = kActorTable_0031;
        const ActorSlotSfxId *sfx_table = sfx_raw;

        actor->sfx_timer_c8c = Math_Update_0058(ACTOR_SLOT_SUBMERGE_SFX_RAND_F);
        Hud_Update_0112(
            sfx_table->sfx_id,
            ActorSlot_FloatBits(pose->pos.x),
            ActorSlot_FloatBits(pose->pos.y),
            ActorSlot_FloatBits(pose->pos.z),
            0,
            -1
        );
    }
}

void ActorSlot_Update_0010(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    ActorSlotPose *pose = pose_raw;
    f32 target_yaw;
    f32 pitch_deg;
    f64 turn_scaled;
    f32 upper_dist;
    f32 lower_dist;
    s32 use_upper;
    s32 use_lower;
    f32 fwd_input;
    s32 move_fwd;
    s32 move_back;
    f32 prev_speed_x;
    f32 strafe_input;
    f32 strafe_angle;
    f32 sin_strafe;
    f32 cos_strafe;

    if ((ActorFx_Update_0016(pose->resource_10) == 0)
        || ((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_CLIMBING) == 0U)) {
        actor->pitch_6d0 = 0.0f;
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_GROUND);
        return;
    }

    RenderSet_Update_0012(gSceneRegistry, pose->resource_10);

    target_yaw = pose->yaw_5c
        - Math_Update_0050(pose->yaw_5c, ActorFx_Update_0034(pose->resource_10));
    Math_Calc_0063(&pose->yaw_5c, target_yaw, ACTOR_SLOT_SMOOTH_HIGH_F);
    Math_Calc_0063(
        &actor->yaw_offset_6d4,
        (f32)((f64)actor->turn_input_65c * ACTOR_SLOT_CLIMB_YAW_SCALE_D),
        ACTOR_SLOT_SMOOTH_QUARTER_F
    );

    pitch_deg = (f32)((f64)(-actor->look_input_660) * ACTOR_SLOT_CLIMB_INPUT_SCALE_D);
    if (pitch_deg > 0.0f) {
        pitch_deg = (f32)((f64)pitch_deg * ACTOR_SLOT_CLIMB_PITCH_POS_D);
    } else {
        pitch_deg = (f32)((f64)pitch_deg * ACTOR_SLOT_CLIMB_PITCH_NEG_D);
    }

    turn_scaled = (f64)actor->turn_input_65c * ACTOR_SLOT_CLIMB_INPUT_SCALE_D;
    if (turn_scaled < 0.0) {
        pitch_deg = (f32)((f64)pitch_deg - (ACTOR_SLOT_CLIMB_TURN_NEG_D * (-turn_scaled)));
    } else {
        pitch_deg = (f32)((f64)pitch_deg
                          - ((f64)actor->turn_input_65c * ACTOR_SLOT_CLIMB_TURN_POS_D));
    }
    pitch_deg += ACTOR_SLOT_CLIMB_PITCH_BASE_F;

    upper_dist = AnimPose_Calc_0174(pose_raw);
    if (upper_dist < 0.0f) {
        upper_dist = 0.0f;
    }
    use_upper = (upper_dist <= ACTOR_SLOT_CLIMB_UPPER_DIST_F) ? 1 : 0;

    lower_dist = AnimPose_Calc_0175(pose_raw);
    if (lower_dist < 0.0f) {
        lower_dist = 0.0f;
    }
    use_lower = (lower_dist <= ACTOR_SLOT_CLIMB_LOWER_DIST_F) ? 1 : 0;

    if ((use_upper != 0) && (use_lower != 0)) {
        if (upper_dist < lower_dist) {
            use_lower = 0;
        } else {
            use_upper = 0;
        }
    }

    if (use_upper != 0) {
        f32 factor = (1.0f - (upper_dist * ACTOR_SLOT_CLIMB_UPPER_INV_F)) * ACTOR_SLOT_PI_F;

        pitch_deg -= (0.5f - (cosf(factor) * 0.5f)) * ACTOR_SLOT_CLIMB_PITCH_BASE_F;
    }
    if (use_lower != 0) {
        f32 factor = (1.0f - (lower_dist * ACTOR_SLOT_CLIMB_LOWER_INV_F)) * ACTOR_SLOT_PI_F;

        pitch_deg -= (0.5f - (cosf(factor) * 0.5f)) * ACTOR_SLOT_CLIMB_PITCH_BASE_F;
    }

    if (pitch_deg < ACTOR_SLOT_CLIMB_PITCH_MIN_F) {
        pitch_deg = ACTOR_SLOT_CLIMB_PITCH_MIN_F;
    }
    Math_Calc_0063(&actor->pitch_6d0, pitch_deg * ACTOR_SLOT_DEG_TO_RAD_F, ACTOR_SLOT_SMOOTH_HALF_F);

    if (ActorSlot_TryTriggerJumpState(actor, actor_base, pose, pose_raw) != 0) {
        f32 leap_angle = pose->yaw_5c + ACTOR_SLOT_TWO_PI_F;
        f32 leap_sin = sinf(leap_angle);
        f32 leap_cos = cosf(leap_angle);

        pose->vel_18.x = (f32)((f64)pose->vel_18.x
                               + ((f64)leap_sin * ACTOR_SLOT_CLIMB_LEAP_SPEED_D));
        pose->vel_18.z = (f32)((f64)pose->vel_18.z
                               + ((f64)leap_cos * ACTOR_SLOT_CLIMB_LEAP_SPEED_D));
        pose->yaw_5c += actor->yaw_offset_6d4;
        actor->yaw_offset_6d4 = 0.0f;
        return;
    }

    fwd_input = actor->fwd_input_668;
    move_fwd = (fwd_input > 0.0f) ? 1 : 0;
    move_back = ((gActorFreezeFlag != 1U) && (fwd_input < 0.0f)) ? 1 : 0;
    prev_speed_x = actor->move_speed_x_680;

    if ((move_fwd != 0) || (move_back != 0)) {
        f32 input_val = actor->fwd_input_668;
        f32 target_speed = (f32)((f64)input_val * ACTOR_SLOT_CLIMB_SPEED_SCALE_D);
        f32 accel_step = (f32)((f64)ActorSlot_AbsF32(input_val) * ACTOR_SLOT_CLIMB_ACCEL_SCALE_D);

        actor->move_speed_x_680 = Math_Calc_0060(prev_speed_x, target_speed, accel_step);
    } else {
        actor->move_speed_x_680 = Math_Calc_0061(prev_speed_x, ACTOR_SLOT_CLIMB_DECEL_STEP_F);
    }

    strafe_input = actor->strafe_input_664;
    if (strafe_input != 0.0f) {
        f32 target_strafe = (f32)((f64)strafe_input * ACTOR_SLOT_CLIMB_SPEED_SCALE_D);
        f32 strafe_accel = (f32)((f64)ActorSlot_AbsF32(strafe_input)
                                 * ACTOR_SLOT_CLIMB_ACCEL_SCALE_D);

        actor->move_speed_z_684 = Math_Calc_0060(
            actor->move_speed_z_684,
            target_strafe,
            strafe_accel
        );
    } else {
        actor->move_speed_z_684 = Math_Calc_0061(
            actor->move_speed_z_684,
            ACTOR_SLOT_CLIMB_DECEL_STEP_F
        );
    }

    if ((actor->move_speed_x_680 == 0.0f) && (actor->move_speed_z_684 == 0.0f)) {
        actor->phase_618 = 0.0f;
        if (prev_speed_x != 0.0f) {
            actor->stride_sign_6a0 = -actor->stride_sign_6a0;
        }
        ActorSlot_Update_0002(actor_raw, pose_raw);
    } else if ((f64)actor->phase_618 > ACTOR_SLOT_CLIMB_PHASE_WRAP_D) {
        actor->stride_sign_6a0 = -actor->stride_sign_6a0;
        actor->phase_618 = (f32)((f64)actor->phase_618 - ACTOR_SLOT_CLIMB_PHASE_WRAP_D);
        actor->move_speed_x_680 = (f32)((f64)actor->move_speed_x_680
                                        * ACTOR_SLOT_CLIMB_PHASE_DAMP_D);
        actor->move_speed_z_684 = (f32)((f64)actor->move_speed_z_684
                                        * ACTOR_SLOT_CLIMB_PHASE_DAMP_D);
    }

    strafe_angle = pose->yaw_5c - ACTOR_SLOT_HALF_PI_F;
    sin_strafe = sinf(strafe_angle);
    cos_strafe = cosf(strafe_angle);
    actor->saved_pos_6a8.x += (sin_strafe * actor->move_speed_z_684) * actor->frame_scale_62c;
    actor->saved_pos_6a8.z += (cos_strafe * actor->move_speed_z_684) * actor->frame_scale_62c;

    if (actor->move_speed_x_680 >= 0.0f) {
        f32 fwd_angle = pose->yaw_5c + ACTOR_SLOT_PI_F;
        f32 sin_fwd = sinf(fwd_angle);
        f32 cos_fwd = cosf(fwd_angle);

        actor->saved_pos_6a8.x += (sin_fwd * actor->move_speed_x_680) * actor->frame_scale_62c;
        actor->saved_pos_6a8.z += (cos_fwd * actor->move_speed_x_680) * actor->frame_scale_62c;
    } else {
        actor->saved_pos_6a8.y = (f32)((f64)actor->saved_pos_6a8.y
                                       + ((f64)actor->move_speed_x_680
                                          * ACTOR_SLOT_CLIMB_DESCEND_SCALE_D));
    }

    actor->action_code_7fc = (actor->move_speed_x_680 > 0.0f)
        ? ACTOR_SLOT_ACTION_CLIMB_UP
        : ACTOR_SLOT_ACTION_CLIMB_IDLE;
}

void ActorSlot_Update_0011(void *actor_raw, s32 command_id) {
    ActorSlotEntity *actor = actor_raw;
    s32 allow_command = 1;
    u32 sector_flags = 0U;
    s32 desc_addr;

    if (actor->sector_10 != NULL) {
        const ActorSlotSectorInfo *sector = RenderSet_Update_0012(gSceneRegistry, actor->sector_10);

        if (sector != NULL) {
            sector_flags = sector->flags_44;
        }
    }

    if (gAnimState_0047 != 0) {
        allow_command = 0;
    }
    if (((actor->flags_624 & ACTOR_SLOT_FLAG_624_MOUNTED) != 0U) || (actor->target_type_7c8 != 0)) {
        allow_command = 0;
    }
    if (gRenderState_0110 >= 2) {
        allow_command = 0;
    }
    if ((sector_flags & ACTOR_SLOT_SECTOR_BLOCK_ALL) != 0U) {
        allow_command = 0;
    }
    if (((sector_flags & ACTOR_SLOT_SECTOR_RESTRICT_CMD) != 0U)
        && (command_id != ACTOR_SLOT_CMD_SPECIAL_0E)
        && (command_id != ACTOR_SLOT_CMD_SPECIAL_0C)) {
        allow_command = 0;
    }

    actor->command_allowed_7ec = allow_command;
    if (allow_command != 0) {
        void *world_slot_raw = kWorldTable_0011;
        ActorSlotS32Word *world_slot = world_slot_raw;

        if (command_id == ACTOR_SLOT_CMD_SAVE_STATE_0D) {
            void *actor_slot_raw = kActorTable_0040;
            ActorSlotTable40 *actor_slot = actor_slot_raw;
            s32 idx;

            actor_slot->cmd_0d_latch_00 = 1;
            for (idx = 0; idx < 4; idx++) {
                gActorState_0060[idx] = actor->camera->state_bytes_520[idx];
            }
        }

        world_slot->value = 0;
        gActorState_0059 = (u32)(uintptr_t)actor_raw;
        if (command_id == ACTOR_SLOT_CMD_SPECIAL_0C) {
            world_slot->value = 1;
        }

        CoreCmd_Update_0014(command_id, 0, &PlayerMove_Update_0075);
    }

    desc_addr = RenderSet_Update_0061(gSceneRegistry, -1, ACTOR_SLOT_DESC_FILTER_SCALE);
    if (desc_addr != 0) {
        const ActorSlotDescVec *desc = (const ActorSlotDescVec *)(uintptr_t)(u32)desc_addr;

        actor->scale_40 = desc->scale_38;
    }
}

void ActorSlot_Update_0012(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    const void *timing_raw = kCameraTable_0008;
    const ActorSlotFrameTiming *timing = timing_raw;
    const ActorSlotPathNode *path_node;
    f32 cur_yaw;
    f32 target_yaw;
    f32 duration;
    f32 progress;
    Vec3f arc_pos;

    ActorState_Update_0035(actor_raw, pose_raw, kActorTable_0022);

    cur_yaw = actor->yaw_5c;
    target_yaw = actor->target_yaw_7b0;
    actor->interp_time_7ac += timing->frame_delta;

    if (target_yaw != cur_yaw) {
        f32 wrapped_target;
        f32 direct_dist;
        f32 wrapped_dist;

        Math_Calc_0051(&cur_yaw);
        Math_Calc_0051(&target_yaw);

        if (target_yaw < cur_yaw) {
            wrapped_target = target_yaw + ACTOR_SLOT_TWO_PI_F;
            direct_dist = cur_yaw - target_yaw;
            wrapped_dist = wrapped_target - cur_yaw;
        } else {
            wrapped_target = target_yaw - ACTOR_SLOT_TWO_PI_F;
            direct_dist = target_yaw - cur_yaw;
            wrapped_dist = cur_yaw - wrapped_target;
        }

        if (wrapped_dist < direct_dist) {
            target_yaw = wrapped_target;
        }

        if (cur_yaw < target_yaw) {
            cur_yaw = (f32)((f64)cur_yaw + ((f64)(target_yaw - cur_yaw) * ACTOR_SLOT_YAW_BLEND_D));
            if (cur_yaw > target_yaw) {
                cur_yaw = target_yaw;
            }
        } else {
            cur_yaw = (f32)((f64)cur_yaw - ((f64)(cur_yaw - target_yaw) * ACTOR_SLOT_YAW_BLEND_D));
            if (cur_yaw < target_yaw) {
                cur_yaw = target_yaw;
            }
        }

        Math_Calc_0051(&cur_yaw);
    }

    actor->yaw_30c = cur_yaw;
    actor->yaw_5c = cur_yaw;

    path_node = actor->path_node_7b4;
    duration = (f32)((s32)path_node->duration_steps_5c * ACTOR_SLOT_ARC_DURATION_MULT);
    if (actor->interp_time_7ac >= duration) {
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_GROUND);
        return;
    }

    progress = actor->interp_time_7ac / duration;
    arc_pos.x = actor->arc_start_7b8.x
        + ((path_node->target_pos_34.x - actor->arc_start_7b8.x) * progress);
    arc_pos.z = actor->arc_start_7b8.z
        + ((path_node->target_pos_34.z - actor->arc_start_7b8.z) * progress);
    arc_pos.y = actor->arc_start_7b8.y
        + ((path_node->target_pos_34.y - actor->arc_start_7b8.y) * progress)
        + (path_node->arc_height_40 * ((progress - (progress * progress))
                                       * ACTOR_SLOT_ARC_HEIGHT_SCALE_F));
    actor->saved_pos_6a8 = arc_pos;
}

void ActorSlot_Update_0013(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;
    ActorSlotPose *mount_pose = actor->target_7c4;
    const void *timing_raw = kCameraTable_0008;
    const ActorSlotFrameTiming *timing = timing_raw;
    const void *table40_raw = kActorTable_0040;
    const ActorSlotTable40 *table40 = table40_raw;
    Vec3f *impulse_vec = NULL;
    f32 wave;
    f32 turn_rate;
    f64 yaw_delta;
    f32 prev_yaw;
    f32 lean_target;
    f32 abs_speed_x;
    f32 double_speed_z;
    f32 abs_double_z;
    f32 step_accum;
    void *move_params;

    wave = cosf(actor->mount_phase_7d8 * ACTOR_SLOT_MOUNT_WAVE_FREQ_F);
    turn_rate = (f32)((((f64)(wave + 1.0f)) * ACTOR_SLOT_MOUNT_WAVE_AMP_D)
                      + ACTOR_SLOT_MOUNT_WAVE_BASE_D);
    yaw_delta = (((f64)actor->turn_input_65c) * (((f64)turn_rate) * ACTOR_SLOT_MOUNT_TURN_SCALE_D))
        * ACTOR_SLOT_DEG_TO_RAD_D;

    actor->mount_phase_7d8 += timing->frame_delta;
    prev_yaw = pose->yaw_5c;
    Math_Calc_0063(&pose->yaw_5c, (f32)((f64)prev_yaw + yaw_delta), ACTOR_SLOT_SMOOTH_HIGH_F);

    lean_target = (f32)((((f64)(prev_yaw - pose->yaw_5c))
                         + ((f64)actor->turn_input_65c * ACTOR_SLOT_MOUNT_LEAN_SCALE_D))
                        * ACTOR_SLOT_DEG_TO_RAD_D);
    Math_Calc_0063(&actor->roll_6d8, lean_target, ACTOR_SLOT_SMOOTH_LOW_F);

    ActorState_Update_0035(actor_raw, pose_raw, kActorTable_0025);

    if ((actor->buttons_678 & ACTOR_SLOT_BTN_MOUNT_BOOST) != 0U) {
        WorldEvt_Update_0016(mount_pose, &mount_pose->flags_150, ACTOR_SLOT_MOUNT_EVT_BOOST);
        actor->mount_angle_6b4 = ACTOR_SLOT_MOUNT_BOOST_ANGLE_F;
        actor->move_speed_x_680 = ACTOR_SLOT_MOUNT_BOOST_BASE_F + ACTOR_SLOT_MOUNT_BOOST_BASE_F;
    }

    abs_speed_x = ActorSlot_AbsF32(actor->move_speed_x_680);
    double_speed_z = actor->move_speed_z_684 + actor->move_speed_z_684;
    abs_double_z = ActorSlot_AbsF32(double_speed_z);
    step_accum = actor->step_accum_7dc + ((abs_double_z < abs_speed_x) ? abs_speed_x : abs_double_z);
    actor->step_accum_7dc = step_accum;

    if (step_accum > table40->step_threshold_04) {
        f32 shake_amp;

        actor->step_accum_7dc = step_accum - table40->step_threshold_04;
        if (mount_pose->subtype_184 != ACTOR_SLOT_MOUNT_SUBTYPE_BOOST) {
            actor->move_speed_x_680 = (f32)((f64)actor->move_speed_x_680
                                            * ACTOR_SLOT_MOUNT_STEP_DAMP_D);
            actor->move_speed_z_684 = (f32)((f64)actor->move_speed_z_684
                                            * ACTOR_SLOT_MOUNT_STEP_DAMP_D);
        }

        shake_amp = (f32)((f64)ActorSlot_AbsF32(actor->move_speed_x_680)
                          * ACTOR_SLOT_MOUNT_SHAKE_SCALE_D);
        if (shake_amp > ACTOR_SLOT_MOUNT_SHAKE_MAX_F) {
            shake_amp = ACTOR_SLOT_MOUNT_SHAKE_MAX_F;
        }

        Camera_Calc_0023(
            actor->camera,
            0.0f,
            shake_amp,
            0.0f,
            1.0f,
            1,
            ActorSlot_FloatBits(pose->pos.x),
            ActorSlot_FloatBits(pose->pos.y),
            ActorSlot_FloatBits(pose->pos.z)
        );
    }

    move_params = (actor->move_speed_x_680 > 0.0f) ? kActorTable_0017 : kActorTable_0018;
    ActorState_Update_0036(actor_raw, pose_raw, move_params);

    if (ActorSlot_AbsF32(actor->move_speed_x_680) > ACTOR_SLOT_MOUNT_SPEED_THRESH_F) {
        actor->mount_angle_6b4 = ACTOR_SLOT_MOUNT_RUN_ANGLE_F;
    }

    if (impulse_vec != NULL) {
        Matrix4f rot_mtx;

        Math_Update_0040(&rot_mtx, ActorSlot_FloatBits(pose->yaw_5c));
        Math_Calc_0022(&rot_mtx, impulse_vec, &actor->offset_6e8);
        Math_Calc_0008(&actor->offset_6e8, &actor->offset_6e8, ACTOR_SLOT_MOUNT_SPEED_THRESH_F);
    }
}
