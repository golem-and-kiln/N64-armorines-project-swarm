/* Actor mount-exit reset, collision knockback, aiming, and movement integration. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "actor/mount_exit_knockback.h"

static s32 ActorState_FloatBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static f32 ActorState_AbsF32(f32 value) {
    return (value < 0.0f) ? -value : value;
}

void ActorState_Update_0033(void *actor_raw, s32 transition_param) {
    ActorStateEntity *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;
    ActorStatePose *target_pose;
    void *slots_raw;
    const ActorStateControllerSlot *controller_slots;
    ActorStateWarpEntry warp_entry;

    if ((actor->flags_624 & ACTOR_STATE_FLAG_ACTIVE_MOUNT) == 0U) {
        return;
    }

    target_pose = actor->target_7c4;
    AnimPose_Update_0053(target_pose, &target_pose->flags_150);
    if (target_pose->health_154 != 0) {
        actor->mount_health_580 = target_pose->health_154;
    }

    actor->target_7c4 = NULL;
    actor->target_type_7c8 = 0;

    slots_raw = &gActorState_0074;
    controller_slots = slots_raw;
    WorldEvt_Step_0055(actor->event_state_648, (s32)(uintptr_t)&controller_slots[actor->port_index_56c]);

    actor->move_speed_x_680 = 0.0f;
    actor->move_speed_z_684 = 0.0f;
    actor->horiz_speed_688 = 0.0f;
    actor->prev_vel_y_68c = 0.0f;
    actor->slot_690 = 1;
    actor->slot_694 = 0.0f;
    actor->slot_698 = 0.0f;
    actor->slot_69c = 0.0f;
    actor->jump_cooldown_6a4 = 0;
    actor->bob_amp_704 = 0;
    actor->bob_freq_708 = 0;
    actor->slot_c80 = 0;

    actor->cam_pitch_offset_6b8 = 0.0f;
    actor->cam_offset_6bc = 0.0f;
    actor->cam_offset_6c0 = 0.0f;
    actor->cam_offset_6c4 = 0.0f;
    actor->slot_6d0 = 0.0f;
    actor->tilt_angle_6d4 = 0.0f;
    actor->lean_angle_6d8 = 0.0f;
    actor->view_rot_x_6dc = 0.0f;
    actor->view_rot_y_6e0 = 0.0f;
    actor->view_rot_z_6e4 = 0.0f;
    actor->eye_offset_x_6e8 = 0.0f;

    actor->slot_6ec = ActorSlot_Calc_0064(actor_raw);
    actor->eye_offset_z_6f0 = 0.0f;
    actor->slot_vec_6f4.z = 0.0f;
    actor->slot_vec_6f4.y = 0.0f;
    actor->slot_vec_6f4.x = 0.0f;
    actor->eye_height_delta_72c = 0.0f;
    actor->slot_700 = ACTOR_STATE_UNIT_SCALE_F;
    actor->slot_730 = ACTOR_STATE_UNIT_SCALE_F;
    actor->saved_pos_6a8 = actor->pos;
    actor->flags_e0 |= ACTOR_STATE_FLAG_E0_MOUNT;

    SwarmActor_SetState(actor_base, transition_param, ACTOR_STATE_MOUNT_EXIT_STATE);

    if (LevelLoad_Update_0037((s32)(uintptr_t)gSceneRegistry,
                              (s32)(uintptr_t)&actor->pos,
                              gActorState_0076,
                              &warp_entry) != -1) {
        actor->pos = warp_entry.pos;
        if (actor->character_id_578 == 1) {
            actor->pos.x += ACTOR_STATE_WARP_X_OFFSET;
        }
        actor->sector_10 = RenderSet_Update_0014(gSceneRegistry, (s32)warp_entry.sector_id);
    }

    Boot_Step_0029(ACTOR_STATE_MOUNT_BOOT_STEP);
}

s32 ActorState_Update_0034(void *actor_raw, void *pose_raw) {
    const ActorStateEntity *actor = actor_raw;
    const ActorStatePose *pose = pose_raw;
    void *global_slot_raw = gRenderState_0085;
    const ActorStateGlobalSlot *global_slot = global_slot_raw;
    ActorStatePose *hit_actor = global_slot->actor;
    const ActorStatePose *target_pose;
    u8 hit_kind;
    s32 desc_flag;

    if ((actor->flags_624 & ACTOR_STATE_FLAG_ACTIVE_MOUNT) == 0U) {
        return 0;
    }

    if (hit_actor == NULL) {
        return 0;
    }

    target_pose = actor->target_7c4;
    if (hit_actor == target_pose) {
        return 0;
    }

    hit_kind = hit_actor->kind_00;
    if (hit_kind != ACTOR_STATE_POSE_KIND_PLAYER) {
        return 0;
    }

    desc_flag = hit_actor->desc_14->expected_kind_00;
    if (desc_flag != (s32)hit_kind) {
        return 0;
    }

    if (target_pose == NULL) {
        return 0;
    }

    if (hit_actor->health_154 != 0) {
        f32 facing_angle = pose->yaw_5c + ACTOR_STATE_PI_F;

        hit_actor->vel_18.x = actor->move_speed_x_680 * sinf(facing_angle) * ACTOR_STATE_HIT_HORIZ_SPEED;
        hit_actor->vel_18.y = actor->move_speed_x_680 * ACTOR_STATE_HIT_VERT_SPEED;
        hit_actor->vel_18.z = actor->move_speed_x_680 * cosf(facing_angle) * ACTOR_STATE_HIT_HORIZ_SPEED;

        Camera_Calc_0023(
            actor->camera,
            ACTOR_STATE_SHAKE_AMP_HIGH_XZ,
            ACTOR_STATE_SHAKE_AMP_HIGH_Y,
            ACTOR_STATE_SHAKE_AMP_HIGH_XZ,
            ACTOR_STATE_UNIT_SCALE_F,
            desc_flag,
            ActorState_FloatBits(pose->pos.x),
            ActorState_FloatBits(pose->pos.y),
            ActorState_FloatBits(pose->pos.z)
        );

        if (target_pose->subtype_184 == ACTOR_STATE_POSE_HIT_TYPE_2F) {
            hit_actor->flags_150 |= ACTOR_STATE_POSE_FLAG_HIT;
        }

        Hud_Update_0112(
            0,
            ActorState_FloatBits(hit_actor->pos.x),
            ActorState_FloatBits(hit_actor->pos.y),
            ActorState_FloatBits(hit_actor->pos.z),
            0,
            -1
        );

        hit_actor->hit_state_185 = -1;
        WorldEvt_Update_0016(hit_actor, &hit_actor->flags_150, ACTOR_STATE_WORLD_EVT_HIT);
        return 1;
    }

    Camera_Calc_0023(
        actor->camera,
        ACTOR_STATE_SHAKE_AMP_LOW_XZ,
        ACTOR_STATE_SHAKE_AMP_LOW_Y,
        ACTOR_STATE_SHAKE_AMP_LOW_XZ,
        ACTOR_STATE_UNIT_SCALE_F,
        desc_flag,
        ActorState_FloatBits(pose->pos.x),
        ActorState_FloatBits(pose->pos.y),
        ActorState_FloatBits(pose->pos.z)
    );
    return 1;
}

void ActorState_Update_0035(void *actor_raw, void *pose_raw, void *params_raw) {
    ActorStateEntity *actor = actor_raw;
    ActorStatePose *pose = pose_raw;
    const ActorStateMoveParams *params = params_raw;
    const ActorStateDesc *desc;
    f64 yaw_sens_d;
    f64 pitch_sens_d;
    f32 damping;
    f32 yaw_smooth;
    f32 pitch_smooth;
    f32 turn_input;
    f32 pitch_input;
    const ActorStateResource *resource;
    f32 pitch_delta;

    if (actor->slot_c80 != 0) {
        return;
    }

    desc = actor->desc_570;
    yaw_sens_d = (f64)(((f32)desc->turn_sens_2b * ACTOR_STATE_INV_128_F) - ACTOR_STATE_UNIT_SCALE_F) *
                 ACTOR_STATE_SENS_HALF_D;
    pitch_sens_d = (f64)(((f32)desc->pitch_sens_2c * ACTOR_STATE_INV_128_F) - ACTOR_STATE_UNIT_SCALE_F) *
                   ACTOR_STATE_SENS_HALF_D;

    damping = ACTOR_STATE_UNIT_SCALE_F - (actor->slot_7a4 * ACTOR_STATE_DAMPING_FACTOR);
    yaw_smooth = (f32)(yaw_sens_d + ACTOR_STATE_SENS_BASE_D) * (damping * params->slot_04);
    pitch_smooth = (f32)(pitch_sens_d + ACTOR_STATE_SENS_BASE_D) * (damping * params->slot_0c);

    turn_input = actor->slot_65c * ACTOR_STATE_INPUT_SCALE;
    pitch_input = -actor->slot_660 * ACTOR_STATE_INPUT_SCALE;

    resource = SwarmAnimHandle_QueryResource(pose_raw);
    if ((resource == NULL) ||
        ((resource->flags_50 & ACTOR_STATE_RES_MASK_6000) != ACTOR_STATE_RES_LOCK_2000)) {
        if (params->slot_00 != 0.0f) {
            Math_Calc_0063(
                &pose->yaw_5c,
                pose->yaw_5c + (turn_input * params->slot_00 * ACTOR_STATE_DEG_TO_RAD_F),
                yaw_smooth
            );
        }
    }

    if (pitch_input < 0.0f) {
        pitch_delta = (pitch_input * ACTOR_STATE_PITCH_NEG_SCALE) * params->slot_10;
    } else {
        pitch_delta = (pitch_input * ACTOR_STATE_PITCH_POS_SCALE) * params->slot_14;
    }

    Math_Calc_0063(&actor->slot_6d0, pitch_delta * ACTOR_STATE_DEG_TO_RAD_F, pitch_smooth);
}

void ActorState_Update_0036(void *actor_raw, void *pose_raw, void *params_raw) {
    ActorStateEntity *actor = actor_raw;
    const ActorStatePose *pose = pose_raw;
    const ActorStateMoveParams *params = params_raw;
    void *session_raw = gWorldState_0093;
    const ActorStateSessionFlags *session = session_raw;
    f32 move_accel = params->slot_04;
    f32 input_fwd;
    f32 input_strafe;
    f32 abs_fwd;
    f32 abs_strafe;
    f32 clamp_limit;
    f32 fwd_angle;
    f32 strafe_angle;
    Vec3f move_vel;

    if ((session->flags_00 & ACTOR_STATE_WORLD_DOUBLE_ACCEL) != 0U) {
        move_accel = (f32)(2.0 * (f64)move_accel);
    }

    if (SwarmContext_GetActiveMode() != 0U) {
        return;
    }

    input_fwd = actor->slot_668;
    if ((input_fwd != 0.0f) && ((actor->flags_7a0 & ACTOR_STATE_FLAG_LOCK_FWD) == 0U)) {
        f32 step = ActorState_AbsF32(input_fwd) * move_accel;

        actor->move_speed_x_680 = Math_Calc_0060(
            actor->move_speed_x_680,
            input_fwd * params->slot_00,
            step
        );
    } else {
        actor->move_speed_x_680 = Math_Calc_0061(actor->move_speed_x_680, params->slot_08);
    }

    input_strafe = actor->slot_664;
    if (input_strafe != 0.0f) {
        f32 step = ActorState_AbsF32(input_strafe) * params->slot_10;

        actor->move_speed_z_684 = Math_Calc_0060(
            actor->move_speed_z_684,
            input_strafe * params->slot_0c,
            step
        );
    } else {
        actor->move_speed_z_684 = Math_Calc_0061(actor->move_speed_z_684, params->slot_14);
    }

    fwd_angle = pose->yaw_5c + ACTOR_STATE_PI_F;
    strafe_angle = pose->yaw_5c - ACTOR_STATE_HALF_PI_F;

    move_vel.x = (actor->move_speed_x_680 * sinf(fwd_angle)) +
                 (actor->move_speed_z_684 * sinf(strafe_angle)) +
                 (actor->slot_694 * sinf(fwd_angle)) +
                 (actor->slot_698 * sinf(strafe_angle));
    move_vel.y = 0.0f;
    move_vel.z = (actor->move_speed_x_680 * cosf(fwd_angle)) +
                 (actor->move_speed_z_684 * cosf(strafe_angle)) +
                 (actor->slot_694 * cosf(fwd_angle)) +
                 (actor->slot_698 * cosf(strafe_angle));

    abs_strafe = ActorState_AbsF32(actor->move_speed_z_684);
    abs_fwd = ActorState_AbsF32(actor->move_speed_x_680);
    clamp_limit = (abs_fwd < abs_strafe) ? params->slot_10 : move_accel;

    Math_Update_0019(&move_vel, clamp_limit);
    Math_Calc_0008(&move_vel, &move_vel, actor->slot_62c);
    Math_Calc_0006(&actor->saved_pos_6a8, &actor->saved_pos_6a8, &move_vel);

    actor->slot_69c = (f32)((f64)actor->slot_69c + ACTOR_STATE_TIMER_STEP_D);

    Hud_Update_0112(
        params->hud_event_22,
        ActorState_FloatBits(pose->pos.x),
        ActorState_FloatBits(pose->pos.y),
        ActorState_FloatBits(pose->pos.z),
        0,
        -1
    );
}
