/* Player movement state updates: swim/impulse integration, idle/walk head bob,
 * free-fly steering, idle/walk state transitions, and jump takeoff. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/swim_bob_locomotion.h"

static s32 ActorSlot_FloatBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static f32 ActorSlot_AbsF32(f32 value) {
    return (value < 0.0f) ? -value : value;
}

static s32 ActorSlot_TryEnterJumpState(ActorSlotEntity *actor, const ActorSlotPose *pose, void *actor_raw, void *pose_raw) {
    SwarmActorInstance *actor_base = actor_raw;

    if ((actor->flags_7a0 & ACTOR_SLOT_FLAG_7A0_NO_JUMP) != 0U) {
        return 0;
    }
    if ((f64)actor->jump_cooldown_6a4 > ACTOR_SLOT_JUMP_COOLDOWN_MAX_D) {
        return 0;
    }
    if ((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_LOCK_JUMP) != 0U) {
        return 0;
    }
    if ((pose->desc_14->flags_14 & ACTOR_SLOT_DESC_FLAG_CAN_JUMP) == 0U) {
        return 0;
    }
    if (actor->stance_mode_6cc != ACTOR_SLOT_STANCE_STAND) {
        return 0;
    }
    if ((actor->input_pressed_670 & ACTOR_SLOT_INPUT_JUMP_ASCEND) == 0U) {
        return 0;
    }

    SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_JUMP);
    return 1;
}

void ActorSlot_Update_0001(void *actor_raw, void *pose_raw, void *params_raw) {
    ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;
    const ActorSlotSwimParams *params = params_raw;
    const void *timing_raw = kCameraTable_0008;
    const ActorSlotFrameTiming *frame_timing = timing_raw;
    s32 triggered_impulse = 0;
    s32 can_impulse = 1;
    f32 cur_fwd;
    f32 cur_strafe;
    f32 input_fwd;
    f32 input_strafe;
    Vec3f local_fwd;
    Vec3f local_strafe;
    Vec3f world_fwd;
    Vec3f world_strafe;
    Vec3f world_total;
    Quat4f pose_quat;
    Matrix4f rot_mtx;
    f32 lean_target;

    if (actor->impulse_cooldown_69c > 0.0f) {
        can_impulse = 0;
        actor->impulse_cooldown_69c -= frame_timing->delta_time;
    }

    cur_fwd = actor->move_speed_fwd_680;
    if (ActorSlot_AbsF32(cur_fwd) > params->max_speed_04) {
        actor->move_speed_fwd_680 = Math_Calc_0061(
            cur_fwd,
            (f32)((f64)params->decel_08 * ACTOR_SLOT_HALF_D)
        );
    } else {
        input_fwd = actor->input_fwd_668;
        if (input_fwd != 0.0f) {
            f32 fwd_limit = ActorSlot_AbsF32(input_fwd) * params->max_speed_04;

            actor->move_speed_fwd_680 = Math_Calc_0060(
                cur_fwd,
                input_fwd * params->accel_00,
                fwd_limit
            );
        } else {
            actor->move_speed_fwd_680 = Math_Calc_0061(cur_fwd, params->decel_08);
        }
    }

    cur_strafe = actor->move_speed_strafe_684;
    if (ActorSlot_AbsF32(cur_strafe) > params->max_speed_04) {
        actor->move_speed_strafe_684 = Math_Calc_0061(
            cur_strafe,
            (f32)((f64)params->decel_08 * ACTOR_SLOT_HALF_D)
        );
    } else {
        input_strafe = actor->input_strafe_664;
        if (input_strafe != 0.0f) {
            f32 strafe_limit = (f32)((f64)(ActorSlot_AbsF32(input_strafe) * params->max_speed_04) *
                                     ACTOR_SLOT_THREE_QUARTERS_D);

            actor->move_speed_strafe_684 = Math_Calc_0060(
                cur_strafe,
                input_strafe * params->accel_00,
                strafe_limit
            );
        } else {
            actor->move_speed_strafe_684 = Math_Calc_0061(cur_strafe, params->decel_08);
        }
    }

    if ((can_impulse != 0) && ((actor->input_pressed_670 & ACTOR_SLOT_INPUT_BOOST_FWD) != 0U)) {
        actor->boost_fwd_694 = params->boost_speed_0c;
        triggered_impulse = 1;
    } else if ((can_impulse != 0) && ((actor->input_pressed_670 & ACTOR_SLOT_INPUT_BOOST_BACK) != 0U)) {
        actor->boost_fwd_694 = (f32)((f64)(-params->boost_speed_0c) * ACTOR_SLOT_HALF_D);
        triggered_impulse = 1;
    } else {
        actor->boost_fwd_694 = Math_Calc_0061(actor->boost_fwd_694, params->boost_decel_10);
    }

    if ((can_impulse != 0) && ((actor->input_alt_678 & ACTOR_SLOT_INPUT_ALT_STRAFE_POS) != 0U)) {
        actor->boost_strafe_698 = (f32)((f64)params->boost_speed_0c * ACTOR_SLOT_THREE_QUARTERS_D);
        triggered_impulse = 1;
    } else if ((can_impulse != 0) && ((actor->input_alt_678 & ACTOR_SLOT_INPUT_ALT_STRAFE_NEG) != 0U)) {
        actor->boost_strafe_698 = (f32)((f64)(-params->boost_speed_0c) * ACTOR_SLOT_THREE_QUARTERS_D);
        triggered_impulse = 1;
    } else {
        actor->boost_strafe_698 = Math_Calc_0061(
            actor->boost_strafe_698,
            (f32)((f64)params->boost_decel_10 * ACTOR_SLOT_THREE_QUARTERS_D)
        );
    }

    if ((can_impulse != 0) && ((actor->input_pressed_670 & ACTOR_SLOT_INPUT_JUMP_ASCEND) != 0U)) {
        triggered_impulse = 1;
        pose->vel_18.y += params->vert_impulse_1c;
    }

    if (((actor->input_held_66c & ACTOR_SLOT_INPUT_JUMP_ASCEND) != 0U) &&
        (pose->vel_18.y < params->vert_max_18)) {
        pose->vel_18.y = Math_Calc_0060(pose->vel_18.y, params->vert_accel_14, params->vert_max_18);
    }

    local_fwd.x = 0.0f;
    local_fwd.y = 0.0f;
    local_fwd.z = actor->move_speed_fwd_680 + actor->boost_fwd_694;

    local_strafe.x = actor->move_speed_strafe_684 + actor->boost_strafe_698;
    local_strafe.y = 0.0f;
    local_strafe.z = 0.0f;

    RenderMesh_Update_0028(&pose_quat, pose_raw);
    Math_Calc_0054(&pose_quat, &rot_mtx);
    Math_Calc_0022(&rot_mtx, &local_fwd, &world_fwd);
    Math_Calc_0022(&rot_mtx, &local_strafe, &world_strafe);

    actor->saved_pos_6a8.x += (world_fwd.x + world_strafe.x) * actor->frame_scale_62c;
    actor->saved_pos_6a8.y += (world_fwd.y + world_strafe.y) * actor->frame_scale_62c;
    actor->saved_pos_6a8.z += (world_fwd.z + world_strafe.z) * actor->frame_scale_62c;

    if (pose->vel_18.y < 0.0f) {
        const void *col_table_raw = kWorldTable_0022;
        const ActorSlotCollisionEntry *col_table = col_table_raw;
        f32 move_speed;
        f32 drag_scale;

        Math_Calc_0006(&world_total, &world_fwd, &world_strafe);
        move_speed = sqrtf(
            (world_total.x * world_total.x) +
            (world_total.y * world_total.y) +
            (world_total.z * world_total.z)
        );
        drag_scale = col_table[actor->state_id_610].profile->drag_scale_08;
        pose->vel_18.y -= (drag_scale * (move_speed / (params->max_speed_04 * ACTOR_SLOT_DRAG_SPEED_SCALE_F))) *
                          actor->frame_scale_62c;
    }

    lean_target = (f32)((((f64)actor->move_speed_strafe_684 * ACTOR_SLOT_LEAN_STRAFE_WEIGHT_D) +
                         ((f64)(actor->input_turn_65c * ACTOR_SLOT_INPUT_SCALE_F) * ACTOR_SLOT_LEAN_TURN_WEIGHT_D)) *
                        ACTOR_SLOT_DEG_TO_RAD_D);
    Math_Calc_0063(&actor->lean_angle_6d8, lean_target, ACTOR_SLOT_LEAN_SMOOTH_F);

    if (triggered_impulse != 0) {
        actor->impulse_cooldown_69c = (f32)((f64)actor->impulse_cooldown_69c + ACTOR_SLOT_IMPULSE_COOLDOWN_D);
        Hud_Update_0112(
            params->hud_event_22,
            ActorSlot_FloatBits(pose->pos.x),
            ActorSlot_FloatBits(pose->pos.y),
            ActorSlot_FloatBits(pose->pos.z),
            0,
            -1
        );
    }
}

void ActorSlot_Update_0002(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    const ActorSlotPose *pose = pose_raw;
    f32 bob_phase;
    f32 base_height;
    f32 sway;
    f32 facing_angle;

    Math_Calc_0063(&actor->lean_angle_6d8, 0.0f, ACTOR_SLOT_LEAN_RESET_SMOOTH_F);
    Math_Calc_0063(&actor->tilt_angle_6d4, 0.0f, ACTOR_SLOT_EYE_SMOOTH_F);

    actor->view_rot_6dc = Math_Calc_0061(actor->view_rot_6dc, ACTOR_SLOT_VIEW_DECAY_RAD_F);
    actor->view_rot_6e0 = Math_Calc_0061(actor->view_rot_6e0, ACTOR_SLOT_VIEW_DECAY_RAD_F);
    actor->view_rot_6e4 = Math_Calc_0061(actor->view_rot_6e4, ACTOR_SLOT_VIEW_DECAY_RAD_F);

    if ((f64)actor->bob_freq_708 > ACTOR_SLOT_BOB_FREQ_MAX_D) {
        actor->bob_freq_708 = ACTOR_SLOT_BOB_FREQ_MAX_F;
    }
    if ((f64)actor->bob_amp_704 > ACTOR_SLOT_BOB_AMP_MAX_D) {
        actor->bob_amp_704 = ACTOR_SLOT_BOB_AMP_MAX_F;
    }

    actor->bob_freq_708 = Math_Calc_0061(actor->bob_freq_708, ACTOR_SLOT_BOB_FREQ_DECAY_F);
    actor->bob_amp_704 = Math_Calc_0061(actor->bob_amp_704, ACTOR_SLOT_BOB_AMP_DECAY_F);
    if ((f64)actor->bob_amp_704 < ACTOR_SLOT_BOB_AMP_MIN_D) {
        actor->bob_amp_704 = 0.0f;
        actor->bob_freq_708 = 0.0f;
    }

    bob_phase = actor->state_time_618 * actor->bob_freq_708 * ACTOR_SLOT_DEG_TO_RAD_F;
    if (actor->desc_14 != NULL) {
        base_height = (f32)((f64)actor->desc_14->eye_height_30 * ACTOR_SLOT_EYE_HEIGHT_RATIO_D);
    } else {
        base_height = ACTOR_SLOT_EYE_HEIGHT_DEFAULT_F;
    }

    Math_Calc_0063(
        &actor->eye_offset_y_6ec,
        base_height + (actor->bob_amp_704 * (sinf(bob_phase) * ACTOR_SLOT_IDLE_BOB_Y_AMP_F)),
        ACTOR_SLOT_EYE_SMOOTH_F
    );

    sway = (f32)((f64)actor->bob_amp_704 * ((f64)cosf(bob_phase) * ACTOR_SLOT_IDLE_BOB_XZ_AMP_D));
    facing_angle = pose->yaw_5c + ACTOR_SLOT_PI_F;
    Math_Calc_0063(&actor->eye_offset_x_6e8, -sinf(facing_angle) * sway, ACTOR_SLOT_EYE_SMOOTH_F);
    Math_Calc_0063(&actor->eye_offset_z_6f0, -cosf(facing_angle) * sway, ACTOR_SLOT_EYE_SMOOTH_F);
}

void ActorSlot_Update_0003(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    const ActorSlotPose *pose = pose_raw;
    f32 abs_fwd_speed;
    f32 speed_ratio;
    f32 bob_phase;
    f32 base_height;
    f64 sin_wave;
    f64 target_y;
    f32 sway;
    f32 side_angle;
    f32 roll_target;

    Math_Calc_0063(&actor->lean_angle_6d8, 0.0f, ACTOR_SLOT_LEAN_RESET_SMOOTH_F);
    Math_Calc_0063(&actor->tilt_angle_6d4, 0.0f, ACTOR_SLOT_EYE_SMOOTH_F);

    actor->view_rot_6dc = Math_Calc_0061(actor->view_rot_6dc, ACTOR_SLOT_VIEW_DECAY_RAD_F);
    actor->view_rot_6e0 = Math_Calc_0061(actor->view_rot_6e0, ACTOR_SLOT_VIEW_DECAY_RAD_F);

    abs_fwd_speed = ActorSlot_AbsF32(actor->move_speed_fwd_680);
    speed_ratio = (f32)((f64)abs_fwd_speed * ACTOR_SLOT_SPEED_NORM_INV_D);
    if (speed_ratio < 0.0f) {
        speed_ratio = 0.0f;
    } else if (speed_ratio > ACTOR_SLOT_UNIT_F) {
        speed_ratio = ACTOR_SLOT_UNIT_F;
    }

    bob_phase = -(actor->state_time_618 * actor->bob_rate_730 * ACTOR_SLOT_FULL_CIRCLE_DEG_F) *
                ACTOR_SLOT_WALK_PHASE_SCALE_F;
    if (actor->desc_14 != NULL) {
        base_height = (f32)((f64)actor->desc_14->eye_height_30 * ACTOR_SLOT_EYE_HEIGHT_RATIO_D);
    } else {
        base_height = ACTOR_SLOT_EYE_HEIGHT_DEFAULT_F;
    }

    sin_wave = (f64)sinf(bob_phase) * ACTOR_SLOT_WALK_BOB_Y_AMP_D;
    if (sin_wave < 0.0) {
        sin_wave = -sin_wave;
    }
    target_y = (f64)base_height - ((f64)speed_ratio * sin_wave);
    Math_Calc_0063(&actor->eye_offset_y_6ec, (f32)target_y, ACTOR_SLOT_EYE_SMOOTH_F);

    sway = (f32)((f64)speed_ratio * ((f64)cosf(bob_phase) * ACTOR_SLOT_WALK_BOB_XZ_AMP_D));
    side_angle = pose->yaw_5c - ACTOR_SLOT_HALF_PI_F;
    Math_Calc_0063(&actor->eye_offset_x_6e8, -sinf(side_angle) * sway, ACTOR_SLOT_EYE_SMOOTH_F);
    Math_Calc_0063(&actor->eye_offset_z_6f0, -cosf(side_angle) * sway, ACTOR_SLOT_EYE_SMOOTH_F);

    roll_target = (f32)(-((f64)(sway * ACTOR_SLOT_WALK_ROLL_SCALE_F) * ACTOR_SLOT_DEG_TO_RAD_D));
    Math_Calc_0063(&actor->view_rot_6e4, roll_target, ACTOR_SLOT_LEAN_RESET_SMOOTH_F);
}

void ActorSlot_Update_0004(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;
    const void *timing_raw = kCameraTable_0008;
    const ActorSlotFrameTiming *frame_timing = timing_raw;
    f32 yaw_target;
    f32 pitch_target;
    f32 input_fwd;
    f32 input_strafe;
    f32 fwd_angle;
    f32 strafe_angle;
    Vec3f move_vel;
    s32 sector_id;

    actor->lean_angle_6d8 = 0.0f;

    yaw_target = (f32)((f64)pose->yaw_5c +
                       ((f64)actor->controller_658->stick_x_c2 * ACTOR_SLOT_FLY_YAW_STEP_D));
    Math_Calc_0063(&pose->yaw_5c, yaw_target, ACTOR_SLOT_FLY_LOOK_SMOOTH_F);

    pitch_target = (f32)((f64)actor->pitch_angle_6d0 +
                         ((f64)(-(s32)actor->controller_658->stick_y_c3) * ACTOR_SLOT_FLY_PITCH_STEP_D));
    Math_Calc_0063(&actor->pitch_angle_6d0, pitch_target, ACTOR_SLOT_FLY_LOOK_SMOOTH_F);

    input_fwd = actor->input_fwd_668;
    if (input_fwd != 0.0f) {
        f32 fwd_limit = ActorSlot_AbsF32(input_fwd) * ACTOR_SLOT_FLY_MAX_SPEED_F;

        actor->move_speed_fwd_680 = Math_Calc_0060(
            actor->move_speed_fwd_680,
            input_fwd * ACTOR_SLOT_FLY_ACCEL_F,
            fwd_limit
        );
    } else {
        actor->move_speed_fwd_680 = Math_Calc_0061(actor->move_speed_fwd_680, ACTOR_SLOT_FLY_DECEL_F);
    }

    input_strafe = actor->input_strafe_664;
    if (input_strafe != 0.0f) {
        f32 strafe_limit = ActorSlot_AbsF32(input_strafe) * ACTOR_SLOT_FLY_MAX_SPEED_F;

        actor->move_speed_strafe_684 = Math_Calc_0060(
            actor->move_speed_strafe_684,
            input_strafe * ACTOR_SLOT_FLY_ACCEL_F,
            strafe_limit
        );
    } else {
        actor->move_speed_strafe_684 = Math_Calc_0061(actor->move_speed_strafe_684, ACTOR_SLOT_FLY_DECEL_F);
    }

    if ((actor->input_held_66c & ACTOR_SLOT_INPUT_JUMP_ASCEND) != 0U) {
        pose->vel_18.y = Math_Calc_0060(pose->vel_18.y, ACTOR_SLOT_FLY_VERT_ACCEL_F, ACTOR_SLOT_FLY_VERT_MAX_F);
    } else if ((actor->input_held_66c & ACTOR_SLOT_INPUT_DESCEND_MASK) != 0U) {
        pose->vel_18.y = Math_Calc_0060(pose->vel_18.y, -ACTOR_SLOT_FLY_VERT_ACCEL_F, ACTOR_SLOT_FLY_VERT_MAX_F);
    } else {
        pose->vel_18.y = Math_Calc_0061(pose->vel_18.y, ACTOR_SLOT_FLY_VERT_DECEL_F);
    }

    fwd_angle = pose->yaw_5c + ACTOR_SLOT_PI_F;
    strafe_angle = pose->yaw_5c - ACTOR_SLOT_HALF_PI_F;

    move_vel.x = (actor->move_speed_fwd_680 * sinf(fwd_angle)) +
                 (actor->move_speed_strafe_684 * sinf(strafe_angle));
    move_vel.y = pose->vel_18.y;
    move_vel.z = (actor->move_speed_fwd_680 * cosf(fwd_angle)) +
                 (actor->move_speed_strafe_684 * cosf(strafe_angle));

    Math_Calc_0008(&move_vel, &move_vel, frame_timing->delta_time);
    Math_Calc_0006(&actor->saved_pos_6a8, &actor->saved_pos_6a8, &move_vel);

    sector_id = WorldGrid_Update_0018(gSceneRegistry, &pose->pos);
    if (sector_id != 0) {
        pose->sector_10 = sector_id;
    }
}

void ActorSlot_Update_0005(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    const ActorSlotPose *pose = pose_raw;
    s32 cur_anim;
    s32 can_set_anim;
    s32 next_anim;

    ActorSlot_Update_0002(actor_raw, pose_raw);

    switch (actor->stance_mode_6cc) {
    case ACTOR_SLOT_STANCE_PRONE:
        ActorState_Update_0035(actor_raw, pose_raw, kActorTable_0024);
        break;
    case ACTOR_SLOT_STANCE_CROUCH: {
        f32 input_strafe;
        f32 peek_offset;
        f32 peek_angle;

        ActorState_Update_0035(actor_raw, pose_raw, kActorTable_0023);
        input_strafe = actor->input_strafe_664;
        if (input_strafe > ACTOR_SLOT_PEEK_DEADZONE_F) {
            peek_offset = -ACTOR_SLOT_PEEK_OFFSET_F;
        } else if (input_strafe < -ACTOR_SLOT_PEEK_DEADZONE_F) {
            peek_offset = ACTOR_SLOT_PEEK_OFFSET_F;
        } else {
            peek_offset = 0.0f;
        }

        peek_angle = actor->yaw_5c + ACTOR_SLOT_PEEK_HALF_PI_F;
        Math_Calc_0063(&actor->eye_offset_x_6e8, sinf(peek_angle) * peek_offset, ACTOR_SLOT_PEEK_SMOOTH_F);
        Math_Calc_0063(&actor->eye_offset_z_6f0, cosf(peek_angle) * peek_offset, ACTOR_SLOT_PEEK_SMOOTH_F);
        break;
    }
    default:
        ActorState_Update_0035(actor_raw, pose_raw, kActorTable_0022);
        break;
    }

    if (ActorSlot_TryEnterJumpState(actor, pose, actor_raw, pose_raw) != 0) {
        return;
    }

    if (((actor->input_strafe_664 != 0.0f) && (actor->stance_mode_6cc != ACTOR_SLOT_STANCE_CROUCH)) ||
        ((actor->input_fwd_668 != 0.0f) && ((actor->flags_7a0 & ACTOR_SLOT_FLAG_7A0_LOCK_FWD) == 0U))) {
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_MOVE);
    }

    cur_anim = actor->anim_id_7fc;
    can_set_anim = 1;
    if (((cur_anim == ACTOR_SLOT_ANIM_HOLD_1130) ||
         (cur_anim == ACTOR_SLOT_ANIM_HOLD_1135) ||
         (cur_anim == ACTOR_SLOT_ANIM_HOLD_113F)) &&
        (actor->anim_done_ee == 0)) {
        can_set_anim = 0;
    }

    if (can_set_anim != 0) {
        switch (actor->stance_mode_6cc) {
        case ACTOR_SLOT_STANCE_CROUCH:
            if (actor->input_strafe_664 > ACTOR_SLOT_PEEK_DEADZONE_F) {
                next_anim = ACTOR_SLOT_ANIM_CROUCH_PEEK_POS;
            } else if (actor->input_strafe_664 < -ACTOR_SLOT_PEEK_DEADZONE_F) {
                next_anim = ACTOR_SLOT_ANIM_CROUCH_PEEK_NEG;
            } else {
                next_anim = ACTOR_SLOT_ANIM_IDLE_CROUCH;
            }
            break;
        case ACTOR_SLOT_STANCE_PRONE:
            next_anim = ACTOR_SLOT_ANIM_IDLE_PRONE;
            break;
        default:
            next_anim = ACTOR_SLOT_ANIM_IDLE_STAND;
            break;
        }
        actor->anim_id_7fc = next_anim;
    }
}

void ActorSlot_Update_0006(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    const ActorSlotPose *pose = pose_raw;
    const void *timing_raw = kCameraTable_0008;
    const ActorSlotFrameTiming *frame_timing = timing_raw;
    void *aim_params;
    void *move_params;
    s32 next_anim;

    ActorSlot_Update_0003(actor_raw, pose_raw);
    Math_Calc_0063(&actor->lean_angle_6d8, 0.0f, ACTOR_SLOT_LEAN_RESET_SMOOTH_F);

    switch (actor->stance_mode_6cc) {
    case ACTOR_SLOT_STANCE_PRONE:
        aim_params = kActorTable_0024;
        break;
    case ACTOR_SLOT_STANCE_CROUCH:
        aim_params = kActorTable_0023;
        break;
    default:
        aim_params = kActorTable_0022;
        break;
    }
    ActorState_Update_0035(actor_raw, pose_raw, aim_params);

    switch (actor->stance_mode_6cc) {
    case ACTOR_SLOT_STANCE_PRONE:
        move_params = kActorTable_0021;
        break;
    case ACTOR_SLOT_STANCE_CROUCH:
        move_params = kActorTable_0020;
        break;
    default:
        move_params = kActorTable_0016;
        break;
    }
    ActorState_Update_0036(actor_raw, pose_raw, move_params);

    if (ActorSlot_TryEnterJumpState(actor, pose, actor_raw, pose_raw) != 0) {
        return;
    }

    if ((actor->move_speed_fwd_680 == 0.0f) && (actor->move_speed_strafe_684 == 0.0f)) {
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)pose_raw, ACTOR_SLOT_STATE_IDLE);
    }

    if (actor->footstep_enabled_690 != 0) {
        f32 next_timer = actor->footstep_timer_c8c + frame_timing->delta_time;

        actor->footstep_timer_c8c = next_timer;
        if (((f64)actor->horiz_speed_688 > ACTOR_SLOT_FOOTSTEP_MIN_SPEED_D) &&
            ((f64)next_timer >= ACTOR_SLOT_FOOTSTEP_PERIOD_D)) {
            s16 step_event = ((pose->flags_150 & ACTOR_SLOT_POSE_FLAG_WATER_STEP) != 0U)
                                 ? ACTOR_SLOT_HUD_EVT_STEP_ALT
                                 : ACTOR_SLOT_HUD_EVT_STEP_DEFAULT;

            actor->footstep_timer_c8c = (f32)((f64)next_timer - ACTOR_SLOT_FOOTSTEP_PERIOD_D);
            Hud_Update_0112(
                step_event,
                ActorSlot_FloatBits(pose->pos.x),
                ActorSlot_FloatBits(pose->pos.y),
                ActorSlot_FloatBits(pose->pos.z),
                0,
                -1
            );
        }
    }

    switch (actor->stance_mode_6cc) {
    case ACTOR_SLOT_STANCE_PRONE:
        next_anim = (actor->move_speed_fwd_680 >= 0.0f)
                        ? ACTOR_SLOT_ANIM_PRONE_FWD
                        : ACTOR_SLOT_ANIM_PRONE_BACK;
        break;
    case ACTOR_SLOT_STANCE_CROUCH:
        next_anim = (actor->move_speed_fwd_680 >= 0.0f)
                        ? ACTOR_SLOT_ANIM_CROUCH_FWD
                        : ACTOR_SLOT_ANIM_CROUCH_BACK;
        break;
    default: {
        f32 abs_fwd = ActorSlot_AbsF32(actor->move_speed_fwd_680);
        f32 abs_strafe = ActorSlot_AbsF32(actor->move_speed_strafe_684);

        if (abs_fwd < abs_strafe) {
            next_anim = (actor->move_speed_strafe_684 < 0.0f)
                            ? ACTOR_SLOT_ANIM_STRAFE_NEG
                            : ACTOR_SLOT_ANIM_STRAFE_POS;
        } else {
            next_anim = (actor->move_speed_fwd_680 >= 0.0f)
                            ? ACTOR_SLOT_ANIM_MOVE_FWD
                            : ACTOR_SLOT_ANIM_MOVE_BACK;
        }
        break;
    }
    }

    actor->anim_id_7fc = next_anim;
}

void ActorSlot_Update_0007(void *actor_raw, void *pose_raw) {
    ActorSlotEntity *actor = actor_raw;
    ActorSlotPose *pose = pose_raw;
    f32 input_fwd;
    f32 input_strafe;
    void *platform_handle;

    pose->vel_18.y = pose->desc_14->jump_scale_20 * ACTOR_SLOT_JUMP_VEL_BASE_F;

    input_fwd = actor->input_fwd_668;
    if (input_fwd > 0.0f) {
        actor->move_speed_fwd_680 = AnimPose_Step_0111(
            actor->move_speed_fwd_680,
            (f32)((f64)(input_fwd * ACTOR_SLOT_JUMP_HORIZ_SPEED_F) * ACTOR_SLOT_HALF_D)
        );
    } else if (input_fwd < 0.0f) {
        actor->move_speed_fwd_680 = AnimPose_Get_0112(
            actor->move_speed_fwd_680,
            (f32)((f64)(input_fwd * ACTOR_SLOT_JUMP_HORIZ_SPEED_F) * ACTOR_SLOT_HALF_D)
        );
    }

    input_strafe = actor->input_strafe_664;
    if (input_strafe > 0.0f) {
        actor->move_speed_strafe_684 = AnimPose_Step_0111(
            actor->move_speed_strafe_684,
            (f32)((f64)(input_strafe * ACTOR_SLOT_JUMP_HORIZ_SPEED_F) * ACTOR_SLOT_HALF_D)
        );
    } else if (input_strafe < 0.0f) {
        actor->move_speed_strafe_684 = AnimPose_Get_0112(
            actor->move_speed_strafe_684,
            (f32)((f64)(input_strafe * ACTOR_SLOT_JUMP_HORIZ_SPEED_F) * ACTOR_SLOT_HALF_D)
        );
    }

    platform_handle = AnimPose_Update_0124(pose_raw);
    if (platform_handle != NULL) {
        Vec3f platform_vel;

        AnimPose_Update_0168(platform_handle, &platform_vel);
        Math_Calc_0006(&pose->vel_18, &pose->vel_18, &platform_vel);
    }

    if (gActorFreezeFlag != 1U) {
        Hud_Update_0112(
            ACTOR_SLOT_HUD_EVT_JUMP,
            ActorSlot_FloatBits(pose->pos.x),
            ActorSlot_FloatBits(pose->pos.y),
            ActorSlot_FloatBits(pose->pos.z),
            0,
            -1
        );
    }
}
