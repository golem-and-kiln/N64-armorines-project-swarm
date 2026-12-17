/* Player weapon pose matrix builders, carried-target tracking, launch velocity, and step FX. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "player/weapon_pose_carried_launch.h"

#define PLAYER_WEP_ACTOR_FLAG_0400      0x00000400U
#define PLAYER_WEP_ACTOR_FLAG_2100      0x00002100U
#define PLAYER_WEP_ACTOR_FLAG_2000      0x00002000U
#define PLAYER_WEP_ACTOR_FLAG_10000     0x00010000U
#define PLAYER_WEP_STATE_FLAG_10000000  0x10000000U

#define PLAYER_WEP_HALF_SCALE           0.5
#define PLAYER_WEP_HALF_F32             0.5f
#define PLAYER_WEP_WORLD_POS_CLAMP      20000.0f

#define PLAYER_WEP_ATTACH_STATE_ID      0x15
#define PLAYER_WEP_MESH_RANGE_MAX       0x2710
#define PLAYER_WEP_STEP_THRESH_030      0.3
#define PLAYER_WEP_STEP_THRESH_050      0.5
#define PLAYER_WEP_STEP_FRAME_WEIGHT    0.25
#define PLAYER_WEP_PROGRESS_DONE        1.0f
#define PLAYER_WEP_SPIN_DELTA_RAD       0.0872664749622345f

#define PLAYER_WEP_SPEED_TO_SPIN        0.0017044232226908207f
#define PLAYER_WEP_SPIN_SCALE           0.125

#define PLAYER_WEP_TARGET_STATE_READY   2
#define PLAYER_WEP_ACTOR_KIND_PLAYER    1
#define PLAYER_WEP_EVT_DURATION_1280    0x500
#define PLAYER_WEP_EVT_PARAM_25_6       0x41CCCCCC
#define PLAYER_WEP_EVT_FLAG_100000      0x100000

#define PLAYER_WEP_LAUNCH_HORIZ_BASE    51.19999694824219f
#define PLAYER_WEP_LAUNCH_VERT_BASE     204.79998779296875f
#define PLAYER_WEP_LAUNCH_SCALE_MIN     1.5f
#define PLAYER_WEP_LAUNCH_SCALE_MAX     2.5f
#define PLAYER_WEP_LAUNCH_ARC_DIVISOR   3.8
#define PLAYER_WEP_LAUNCH_HORIZ_NO_SUB  512.0f
#define PLAYER_WEP_LAUNCH_VERT_NO_SUB   358.3999938964844f
#define PLAYER_WEP_LAUNCH_VERT_JITTER   2.559999942779541f
#define PLAYER_WEP_PI_RAD               3.1415927410125732f

#define PLAYER_WEP_FX_STEP_SCALE        0.007874015718698502f
#define PLAYER_WEP_FX_TYPE_PRIMARY      6
#define PLAYER_WEP_FX_TYPE_ALT          7
#define PLAYER_WEP_SUB_FLAG_RELOAD      1U

static s32 PlayerWep_FloatToBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static s32 PlayerWep_ShouldEmitStepFx(
    const PlayerWepActor *actor,
    const PlayerWepState *state,
    s8 step_byte,
    f32 step_scale
) {
    f32 step_time;
    s8 state_ce;
    f32 threshold;
    f32 cur_val;

    if (step_byte == -1) {
        return 0;
    }

    if (actor->force_step_fx_c6 == 1) {
        return 1;
    }

    state_ce = (s8)state->slot_ce;
    if (actor->slot_e8 != state_ce || actor->slot_ea != state_ce) {
        return 0;
    }

    if (state->anim_done_flag != 0 && (actor->status_flags & PLAYER_WEP_ACTOR_FLAG_0400) == 0U) {
        return 0;
    }

    step_time = (f32)step_byte * step_scale;
    if (actor->slot_ec < 3 && (actor->status_flags & PLAYER_WEP_ACTOR_FLAG_0400) != 0U) {
        threshold = (f32)actor->slot_10c * step_time;
        cur_val = actor->slot_114;
    } else {
        threshold = (f32)actor->slot_ec * step_time;
        cur_val = actor->slot_e4;
    }

    return (threshold <= cur_val) ? 1 : 0;
}

static void PlayerWep_EmitStepFx(void *actor_raw, s32 fx_type, u32 grid_flag) {
    const PlayerWepActor *actor = actor_raw;
    s32 actor_addr = (s32)(uintptr_t)actor_raw;

    RenderFx_Get_0034(
        actor_addr,
        actor_addr,
        fx_type,
        PlayerWep_FloatToBits(actor->pos.x),
        PlayerWep_FloatToBits(actor->pos.y),
        PlayerWep_FloatToBits(actor->pos.z),
        0,
        0
    );
    WorldGrid_Update_0013(gSceneRegistry, actor_raw, grid_flag);
}

void PlayerWep_Get_0161(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;

    state->state_flags |= PLAYER_WEP_STATE_FLAG_10000000;
    actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_2100;
}

void PlayerWep_Get_0162(void *actor_raw) {
    PlayerWepActor *actor = actor_raw;

    actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_2000;
}

void PlayerWep_Update_0163(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    const PlayerWepState *state = state_raw;
    Matrix4f orient_mtx;
    Matrix4f body_mtx;
    Quat4f yaw_quat;
    Quat4f combined_quat;
    f32 half_height;
    f32 half_yaw;
    f32 sin_half_yaw;

    half_height = (f32)((f64)(-AnimPose_Dispatch_0119(actor_raw)) * PLAYER_WEP_HALF_SCALE);
    Math_Calc_0027(&body_mtx, 0, PlayerWep_FloatToBits(half_height), 0);
    Math_Update_0045(&body_mtx, PlayerWep_FloatToBits(-state->pitch_124));
    Math_Update_0043(&body_mtx, PlayerWep_FloatToBits(state->angle_120));
    Math_Update_0045(&body_mtx, PlayerWep_FloatToBits(state->pitch_124));

    half_height = (f32)((f64)AnimPose_Dispatch_0119(actor_raw) * PLAYER_WEP_HALF_SCALE);
    Math_Calc_0036(&body_mtx, 0.0f, half_height, 0.0f);

    half_yaw = actor->yaw_5c * PLAYER_WEP_HALF_F32;
    sin_half_yaw = sinf(half_yaw);
    yaw_quat.x = 0.0f;
    yaw_quat.y = sin_half_yaw;
    yaw_quat.z = 0.0f;
    gMathFloat_0003 = sin_half_yaw;
    yaw_quat.w = cosf(half_yaw);

    Math_Calc_0052(&combined_quat, &yaw_quat, &actor->orient_quat_4c);
    Math_Calc_0054(&combined_quat, &orient_mtx);
    CoreCtx_Calc_0023(&actor->world_mtx_64, &body_mtx, &orient_mtx);
    Math_Calc_0037(&actor->world_mtx_64, actor->scale.x, actor->scale.y, actor->scale.z);
    Math_Update_0016(&actor->pos, PLAYER_WEP_WORLD_POS_CLAMP);
    Math_Calc_0036(&actor->world_mtx_64, actor->pos.x, actor->pos.y, actor->pos.z);
    Math_Calc_0048(&actor->world_mtx_64);
}

void PlayerWep_Update_0164(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    PlayerWepActor *target = state->target_11c;
    void *timing_raw = kCameraTable_0008;
    const PlayerWepFrameTiming *timing = timing_raw;

    actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_10000;
    if (target == NULL) {
        return;
    }

    if (target->slot_e8 == RenderMesh_Update_0021(target, PLAYER_WEP_MESH_RANGE_MAX, -1) &&
        ((f64)target->slot_ec * PLAYER_WEP_STEP_THRESH_030) <= (f64)target->slot_e4) {
        f32 next_progress;

        state->pitch_124 = target->yaw_5c - actor->yaw_5c;
        next_progress = (f32)((f64)state->progress_64 + ((f64)timing->frame_step * PLAYER_WEP_STEP_FRAME_WEIGHT));
        if (PLAYER_WEP_PROGRESS_DONE < next_progress) {
            next_progress = PLAYER_WEP_PROGRESS_DONE;
        }
        state->progress_64 = next_progress;

        Math_Calc_0009(&state->interp_pos_54, state->progress_64, &actor->pos, &actor->anchor_pos_22c);
        if ((f64)target->slot_e4 < ((f64)target->slot_ec * PLAYER_WEP_STEP_THRESH_050)) {
            state->angle_120 += PLAYER_WEP_SPIN_DELTA_RAD;
        } else {
            state->angle_120 -= PLAYER_WEP_SPIN_DELTA_RAD;
        }
    }

    if (target->state_184 != PLAYER_WEP_ATTACH_STATE_ID && AnimPose_Get_0133(actor_raw) == NULL) {
        WorldEvt_Update_0016(actor_raw, state_raw, 2U);
    }
}

f32 PlayerWep_Update_0165(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    PlayerWepActor *target = state->target_11c;
    f32 speed;
    f64 spin_step;

    if (target != NULL) {
        f32 dist_xz_sq;
        f32 actor_radius_a;
        f32 target_radius_a;
        f32 actor_radius_b;
        f32 target_radius_b;
        f32 combined_radius;

        actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_10000;
        dist_xz_sq = WorldEvt_Calc_0046(
            actor_raw,
            target->pos.x,
            PlayerWep_FloatToBits(target->pos.y),
            target->pos.z
        );
        actor_radius_a = AnimPose_Dispatch_0120(actor_raw);
        target_radius_a = AnimPose_Dispatch_0120(target);
        actor_radius_b = AnimPose_Dispatch_0120(actor_raw);
        target_radius_b = AnimPose_Dispatch_0120(target);
        combined_radius = (actor_radius_a + target_radius_a) * (actor_radius_b + target_radius_b);
        if (combined_radius < dist_xz_sq) {
            state->target_11c = NULL;
            PlayerWep_Update_0004(target, target->pose_150, 0);
        }
    } else {
        actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_10000;
    }

    if (actor->vel.x == 0.0f && actor->vel.y == 0.0f && actor->vel.z == 0.0f) {
        WorldEvt_Update_0016(actor_raw, state_raw, 0U);
    }

    speed = sqrtf((actor->vel.x * actor->vel.x) + (actor->vel.y * actor->vel.y) + (actor->vel.z * actor->vel.z));
    spin_step = (f64)(speed * PLAYER_WEP_SPEED_TO_SPIN) * PLAYER_WEP_SPIN_SCALE;
    state->angle_120 = (f32)((f64)state->angle_120 + spin_step);
    return state->angle_120;
}

void *PlayerWep_Stub_0166(void *actor_raw, void *state_raw) {
    const PlayerWepState *state = state_raw;

    (void)actor_raw;
    return state->target_11c;
}

void PlayerWep_Stub_0167(void *actor_raw, void *state_raw, void *target_raw) {
    PlayerWepState *state = state_raw;

    (void)actor_raw;
    state->target_11c = target_raw;
}

void PlayerWep_Get_0168(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;

    state->anim_table_2c = kPlayerTable_0099;
    state->on_enter_100 = PlayerWep_Get_0171;
    state->on_event_10c = PlayerWep_Update_0170;
    state->on_post_update_114 = PlayerWep_Update_0163;
    actor->anchor_pos_22c = actor->pos;
}

void PlayerWep_Update_0169(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;

    state->angle_120 = 0.0f;
    state->pitch_124 = 0.0f;
    WorldEvt_Update_0016(actor_raw, state_raw, 0U);
    actor->anchor_pos_22c = actor->pos;
}

void PlayerWep_Update_0170(s32 actor_addr, void *state_raw) {
    const PlayerWepState *state = state_raw;
    void *actor_slot_raw = gRenderState_0085;
    const PlayerWepGlobalActorSlot *actor_slot = actor_slot_raw;
    PlayerWepActor *target_actor = actor_slot->actor;

    if (state->cur_state_34 == PLAYER_WEP_TARGET_STATE_READY &&
        target_actor != NULL &&
        target_actor->kind_00 == PLAYER_WEP_ACTOR_KIND_PLAYER) {
        PlayerWepActor *actor = (PlayerWepActor *)(uintptr_t)(u32)actor_addr;
        PlayerWepWorldEvent event_data;

        WorldEvt_Get_0026(
            &event_data,
            actor_addr,
            PLAYER_WEP_EVT_DURATION_1280,
            PLAYER_WEP_EVT_PARAM_25_6,
            PLAYER_WEP_EVT_FLAG_100000,
            0
        );
        WorldEvt_Get_0044(target_actor, target_actor->pose_150, &event_data);
        WorldEvt_Update_0016(actor, state_raw, 0U);
    }
}

void PlayerWep_Get_0171(void *actor_raw, void *state_raw) {
    const PlayerWepState *state = state_raw;
    const PlayerWepDescEntry *desc = state->cur_desc_30;

    if (desc != NULL && desc->on_enter != NULL) {
        desc->on_enter(actor_raw, state_raw);
    }
}

void PlayerWep_Get_0172(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    const PlayerWepState *state = state_raw;

    if (state->target_11c == NULL) {
        actor->status_flags |= PLAYER_WEP_ACTOR_FLAG_10000;
        return;
    }
    actor->status_flags &= ~PLAYER_WEP_ACTOR_FLAG_10000;
}

void PlayerWep_Step_0173(void *actor_raw, void *state_raw) {
    PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;

    state->progress_64 = 0.0f;
    actor->vel.x = 0.0f;
    actor->vel.z = 0.0f;
}

s32 PlayerWep_Update_0174(s32 actor_addr, s32 state_addr) {
    PlayerWepActor *actor = (PlayerWepActor *)(uintptr_t)(u32)actor_addr;
    const PlayerWepState *state = (const PlayerWepState *)(uintptr_t)(u32)state_addr;
    const PlayerWepActor *target = state->target_11c;
    f32 horiz_speed;
    f32 vert_vel;
    f32 launch_yaw;

    if (target->state_184 != PLAYER_WEP_ATTACH_STATE_ID) {
        horiz_speed = PLAYER_WEP_LAUNCH_HORIZ_BASE;
        vert_vel = PLAYER_WEP_LAUNCH_VERT_BASE;
    } else if (target->sub_target_1d4 != NULL) {
        const PlayerWepActor *sub_target = target->sub_target_1d4;
        const void *physics_raw = &gActorState_0058;
        const PlayerWepGlobalPhysics *physics = physics_raw;
        f32 speed_scale = Math_Update_0064(PLAYER_WEP_LAUNCH_SCALE_MIN, PLAYER_WEP_LAUNCH_SCALE_MAX);
        f32 dist_xz = sqrtf(WorldEvt_Update_0045(
            actor,
            sub_target->pos.x,
            sub_target->pos.y,
            sub_target->pos.z
        ));
        f64 arc_denom = (f64)speed_scale * PLAYER_WEP_LAUNCH_ARC_DIVISOR;

        horiz_speed = speed_scale * dist_xz;
        vert_vel = (f32)((f64)(-physics->gravity_88) / arc_denom);
    } else {
        horiz_speed = PLAYER_WEP_LAUNCH_HORIZ_NO_SUB;
        vert_vel = PLAYER_WEP_LAUNCH_VERT_NO_SUB;
    }

    vert_vel += Math_Update_0064(0.0f, PLAYER_WEP_LAUNCH_VERT_JITTER);
    launch_yaw = target->yaw_5c + PLAYER_WEP_PI_RAD;

    actor->vel.y = vert_vel;
    actor->vel.x = horiz_speed * sinf(launch_yaw);
    actor->vel.z = horiz_speed * cosf(launch_yaw);
    return 0;
}

void PlayerWep_Update_0175(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    PlayerWepState *state = state_raw;
    const PlayerWepDescSub *desc_sub = &actor->desc->sub_14;

    if (PlayerWep_ShouldEmitStepFx(actor, state, desc_sub->step_08, PLAYER_WEP_FX_STEP_SCALE) != 0) {
        PlayerWep_EmitStepFx(actor_raw, PLAYER_WEP_FX_TYPE_PRIMARY, 1U);
    }

    if ((desc_sub->flags_00 & PLAYER_WEP_SUB_FLAG_RELOAD) != 0U &&
        state->anim_done_flag != 0 &&
        ((f64)desc_sub->timer_04 == 0.0 || state->progress_64 < desc_sub->timer_04)) {
        if ((f64)state->progress_64 == 0.0) {
            state->timer_40 = 0.0f;
        }
        state->progress_64 = desc_sub->timer_04;
    }

    if ((f64)state->progress_64 != 0.0 && state->progress_64 <= state->timer_40) {
        WorldEvt_Update_0016(actor_raw, state_raw, 1U);
    }
}

void PlayerWep_Update_0176(void *actor_raw, void *state_raw) {
    const PlayerWepActor *actor = actor_raw;
    const PlayerWepState *state = state_raw;
    const PlayerWepDescSub *desc_sub = &actor->desc->sub_14;

    if (PlayerWep_ShouldEmitStepFx(actor, state, desc_sub->step_09, PLAYER_WEP_FX_STEP_SCALE) != 0) {
        PlayerWep_EmitStepFx(actor_raw, PLAYER_WEP_FX_TYPE_ALT, 0U);
    }
}
