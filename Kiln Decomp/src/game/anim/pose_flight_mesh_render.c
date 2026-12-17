/* Flight/pose state updates, multi-group mesh rendering, and low-level memory helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_flight_mesh_render.h"

#define ANIM_POSE_THRESH_15 15.0f
#define ANIM_POSE_VEL_ACCEL_SCALE 8.0f
#define ANIM_POSE_VEL_Y_LIMIT 81.91999816894531f
#define ANIM_POSE_PITCH_SCALE 0.03054326493293047
#define ANIM_POSE_ROLL_SCALE 0.75
#define ANIM_POSE_ANGLE_CLAMP_RAD 0.4363323450088501f
#define ANIM_POSE_PITCH_RATE_RAD 0.0872664749622345f
#define ANIM_POSE_ROLL_RATE_RAD 0.174532949924469f
#define ANIM_POSE_TURN_RATE_RAD 0.13962635397911072f
#define ANIM_POSE_TURN_THRESHOLD_RAD 0.349065899848938f
#define ANIM_POSE_STEP_SPEED 204.79998779296875f
#define ANIM_POSE_DAMP_XZ 0.5
#define ANIM_POSE_DAMP_Y 0.1
#define ANIM_POSE_JITTER_MIN (-40.959999084472656f)
#define ANIM_POSE_JITTER_MAX 40.959999084472656f
#define ANIM_POSE_DECEL_RATE_RAD 0.174532949924469f

#define ANIM_POSE_WEP_MIN_60 60.0f
#define ANIM_POSE_WEP_MAX_30 30.0f
#define ANIM_POSE_WEP_MIN_90 90.0f
#define ANIM_POSE_WEP_MAX_120 120.0f

#define ANIM_POSE_STATE_04 0x04U
#define ANIM_POSE_STATE_0A 0x0AU
#define ANIM_POSE_STATE_42 0x42U

#define ANIM_POSE_MODE_FLIGHT 1
#define ANIM_POSE_MODE_ATTACK 4
#define ANIM_POSE_SENSE_ACTIVE 2

#define ANIM_ACTOR_FLAG_BIT_16 0x00010000U
#define ANIM_ACTOR_FLAG_BIT_24 0x01000000U

#define ANIM_POSE_MESH_GROUP_COUNT 3
#define ANIM_POSE_LIGHT_GROUP_COUNT 6

static f32 AnimPose_ClampF32(f32 val, f32 min_val, f32 max_val) {
    if (val > max_val) {
        return max_val;
    }
    if (val < min_val) {
        return min_val;
    }
    return val;
}

static void AnimPose_SteerOrDampVelocity(
    AnimPoseActor *actor,
    AnimPoseState *pose,
    void *target_entity,
    f32 step_speed
) {
    s32 turn_dir = WorldEvt_Update_0024(actor, pose, target_entity, ANIM_POSE_TURN_THRESHOLD_RAD);

    if (turn_dir != 0) {
        Vec3f local_vel;
        Vec3f world_vel;
        Matrix4f rot_mtx;

        local_vel.x = -(f32)turn_dir * step_speed;
        local_vel.y = 0.0f;
        local_vel.z = 0.0f;
        Math_Update_0040(&rot_mtx, actor->yaw_5c);
        Math_Calc_0022(&rot_mtx, &local_vel, &world_vel);
        Math_Calc_0006(&actor->vel, &actor->vel, &world_vel);
        return;
    }

    actor->vel.x = (f32)((f64)actor->vel.x * ANIM_POSE_DAMP_XZ);
    actor->vel.y = (f32)((f64)actor->vel.y * ANIM_POSE_DAMP_Y);
    actor->vel.z = (f32)((f64)actor->vel.z * ANIM_POSE_DAMP_XZ);
}

static void AnimPose_SubmitMeshGroup(
    const AnimPoseActor *actor,
    const AnimPoseEventDesc *event_desc
) {
    void *fog_mode_raw = kBootTable_0018;
    u32 *fog_mode = fog_mode_raw;
    void *buf_idx_raw = kBootTable_0027;
    const s32 *frame_buf_idx = buf_idx_raw;

    *fog_mode = 0U;
    CoreCtx_Update_0004(
        event_desc->model_handle,
        actor->mtx_addr,
        1,
        (s32)(uintptr_t)&actor->frame_lights[*frame_buf_idx],
        NULL,
        event_desc->group_idx,
        (s32)actor->anim_frame_161
    );
}

void AnimPose_Update_0081(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;

    pose->post_update_fn = PlayerWep_Update_0094;
    actor->counter_2a4 = 0U;
    actor->status_flags &= ~(ANIM_ACTOR_FLAG_BIT_24 | ANIM_ACTOR_FLAG_BIT_16);
    WorldEvt_Update_0050(actor_raw, pose_raw);
}

void AnimPose_Update_0082(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;

    if (ANIM_POSE_THRESH_15 < actor->attack_threshold_190) {
        PlayerWep_Update_0022(actor_raw);
    }
}

void AnimPose_Update_0083(void *actor_raw, void *pose_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseState *pose = pose_raw;

    if (actor->desc->mode_state_1c == 0U || pose->dirty_flag_cf != 0) {
        WorldEvt_Update_0016(actor_raw, pose_raw, ANIM_POSE_STATE_42);
    }
}

void AnimPose_Update_0084(void *actor_raw, void *pose_raw) {
    const AnimPoseState *pose = pose_raw;
    void *render_gate_raw = gRenderState_0085;
    const s32 *render_gate = render_gate_raw;

    if (pose->active_flag_04 != 0 && *render_gate != 0) {
        WorldEvt_Update_0016(actor_raw, pose_raw, ANIM_POSE_STATE_42);
    }
}

void AnimPose_Update_0085(void *actor_raw, void *pose_raw, void *sense_raw, void *target_info_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;
    const AnimPoseSensePair *sense_info = sense_raw;
    const AnimPoseTargetInfo *target_info = target_info_raw;
    const AnimPoseActor *target_actor = sense_info->secondary.entity;

    if (pose->flight_mode_143 == ANIM_POSE_MODE_FLIGHT) {
        f32 next_vel_y = Math_Calc_0060(
            actor->vel.y,
            sense_info->secondary.climb_rate_1c,
            target_info->distance * ANIM_POSE_VEL_ACCEL_SCALE
        );
        f32 target_pitch;
        f32 target_roll;

        actor->vel.y = AnimPose_ClampF32(next_vel_y, -ANIM_POSE_VEL_Y_LIMIT, ANIM_POSE_VEL_Y_LIMIT);

        target_pitch = (f32)((f64)(-actor->vel.y) * ANIM_POSE_PITCH_SCALE);
        target_pitch = AnimPose_ClampF32(target_pitch, -ANIM_POSE_ANGLE_CLAMP_RAD, ANIM_POSE_ANGLE_CLAMP_RAD);
        pose->pitch_11c = Math_Calc_0062(pose->pitch_11c, target_pitch, ANIM_POSE_PITCH_RATE_RAD);

        target_roll = (f32)((f64)sense_info->secondary.angle * ANIM_POSE_ROLL_SCALE);
        target_roll = AnimPose_ClampF32(target_roll, -ANIM_POSE_ANGLE_CLAMP_RAD, ANIM_POSE_ANGLE_CLAMP_RAD);
        pose->roll_120 = Math_Calc_0062(pose->roll_120, target_roll, ANIM_POSE_ROLL_RATE_RAD);
    }

    WorldEvt_Update_0031(actor_raw, pose_raw, ANIM_POSE_TURN_RATE_RAD, sense_info->secondary.angle);

    if (sense_info->secondary.mode == ANIM_POSE_SENSE_ACTIVE &&
        target_actor != NULL &&
        ANIM_POSE_THRESH_15 < pose->timer_13c &&
        pose->flight_mode_143 != target_actor->inline_mode_293) {
        pose->timer_13c = Math_Update_0064(0.0f, ANIM_POSE_THRESH_15);
    }
}

void AnimPose_Update_0086(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;
    AnimPoseSensePair sense_info;

    WorldEvt_Update_0036(actor_raw, pose_raw, &sense_info, 1, 1);
    WorldEvt_Update_0031(actor_raw, pose_raw, ANIM_POSE_TURN_RATE_RAD, sense_info.primary.angle);

    if (PlayerWep_Calc_0021(actor_raw, pose_raw, ANIM_POSE_WEP_MIN_60, ANIM_POSE_WEP_MAX_30) < pose->timer_40) {
        WorldEvt_Update_0016(actor_raw, pose_raw, ANIM_POSE_STATE_04);
    }

    if (pose->target_entity_84 != NULL) {
        AnimPose_SteerOrDampVelocity(actor, pose, pose->target_entity_84, ANIM_POSE_STEP_SPEED);
    }
}

void AnimPose_Update_0087(void *actor_raw, s32 pose_addr, void *event_desc_raw) {
    const AnimPoseActor *actor = actor_raw;
    void *pose_raw = (AnimPoseState *)(uintptr_t)(u32)pose_addr;
    AnimPoseEventDesc *event_desc = event_desc_raw;
    u32 group_mask = actor->group_mask_15c;
    s32 group_idx;

    for (group_idx = 0; group_idx < ANIM_POSE_MESH_GROUP_COUNT; group_idx++) {
        if ((group_mask & (1U << (u32)group_idx)) == 0U) {
            continue;
        }

        if (group_idx != 0) {
            event_desc->group_idx = group_idx;
            event_desc->shadow_group_idx = group_idx;
        } else {
            event_desc->group_idx = (s32)actor->desc->group_0e;
            event_desc->shadow_group_idx = (s32)actor->desc->shadow_group_10;
        }

        RenderMesh_Update_0035(actor_raw, pose_raw, event_desc_raw);
        AnimPose_SubmitMeshGroup(actor, event_desc);
    }
}

void AnimPose_Update_0088(void *actor_raw, void *pose_raw) {
    AnimPoseState *pose = pose_raw;

    (void)actor_raw;
    pose->jitter_vec_70.x = Math_Update_0064(ANIM_POSE_JITTER_MIN, ANIM_POSE_JITTER_MAX);
    pose->jitter_vec_70.y = Math_Update_0064(ANIM_POSE_JITTER_MIN, ANIM_POSE_JITTER_MAX);
    pose->jitter_vec_70.z = Math_Update_0064(ANIM_POSE_JITTER_MIN, ANIM_POSE_JITTER_MAX);
    pose->phase_bits_0c = 3U;
}

void AnimPose_Update_0089(void *actor_raw, void *pose_raw) {
    AnimPoseState *pose = pose_raw;
    void *timing_raw = kCameraTable_0008;
    const AnimPoseFrameTiming *timing = timing_raw;

    (void)actor_raw;
    if (pose->flight_mode_143 != ANIM_POSE_MODE_FLIGHT || pose->mode_34 != ANIM_POSE_MODE_ATTACK) {
        pose->roll_120 = Math_Calc_0061(pose->roll_120, ANIM_POSE_DECEL_RATE_RAD);
        pose->pitch_11c = Math_Calc_0061(pose->pitch_11c, ANIM_POSE_DECEL_RATE_RAD);
    }

    if (pose->sub_state_37 == 0) {
        pose->timer_44 -= timing->frame_step;
        if (pose->timer_44 < 0.0f) {
            pose->sub_state_37 = 1;
        }
    }

    pose->phase_bits_0c ^= 6U;
}

void AnimPose_Update_0090(s32 actor_addr, void *pose_raw) {
    AnimPoseActor *actor = (AnimPoseActor *)(uintptr_t)(u32)actor_addr;
    void *actor_raw = actor;
    AnimPoseState *pose = pose_raw;
    void *timing_raw = kCameraTable_0008;
    const AnimPoseFrameTiming *timing = timing_raw;
    AnimPoseSensePair sense_info;
    AnimPoseTargetInfo target_info;
    s16 next_state;

    WorldEvt_Update_0036(actor_raw, pose_raw, &sense_info, 1, 1);
    WorldEvt_Update_0029(actor_raw, pose_raw, &target_info);
    AnimPose_Update_0085(actor_raw, pose_raw, &sense_info, &target_info);

    next_state = PlayerMove_Update_0205(actor_raw, pose_raw, &sense_info);
    if (next_state != 0) {
        pose->blend_flag_35 = -1;
        WorldEvt_Update_0016(actor_raw, pose_raw, (u8)next_state);
        pose->sub_state_37 = 0;
        pose->timer_44 = PlayerWep_Calc_0021(actor_raw, pose_raw, ANIM_POSE_WEP_MIN_90, ANIM_POSE_WEP_MAX_30);
    }

    pose->timer_64 += timing->frame_step;
    if (PlayerWep_Calc_0021(actor_raw, pose_raw, ANIM_POSE_WEP_MIN_60, ANIM_POSE_WEP_MAX_120) < pose->timer_64) {
        pose->timer_64 = 0.0f;
        WorldEvt_Update_0016(actor_raw, pose_raw, ANIM_POSE_STATE_0A);
    }
}

void AnimPose_Stub_0091(void) {
}

void AnimPose_Update_0092(void *actor_raw, void *pose_raw) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseState *pose = pose_raw;

    if (pose->target_entity_84 != NULL) {
        AnimPose_SteerOrDampVelocity(actor, pose, pose->target_entity_84, ANIM_POSE_STEP_SPEED);
    }
}

void AnimPose_Update_0093(void *actor_raw, void *pose_raw, void *event_desc_raw) {
    const AnimPoseActor *actor = actor_raw;
    AnimPoseEventDesc *event_desc = event_desc_raw;
    s32 group_idx;

    (void)pose_raw;
    for (group_idx = 0; group_idx < ANIM_POSE_LIGHT_GROUP_COUNT; group_idx++) {
        event_desc->group_idx = group_idx;
        event_desc->shadow_group_idx = group_idx;
        AnimPose_SubmitMeshGroup(actor, event_desc);
    }
}

s32 AnimPose_Get_0094(void) {
    void *anim_val_raw = kAnimTable_0014;
    const s32 *anim_val = anim_val_raw;

    return *anim_val;
}

void AnimPose_Get_0095(u32 dst_addr, u32 src_addr, s32 size) {
    s32 i;

    if (size == 0) {
        return;
    }

    if (((src_addr | dst_addr | (u32)size) & 3U) != 0U) {
        AnimPoseByteBuf *dst_buf = (AnimPoseByteBuf *)(uintptr_t)dst_addr;
        const AnimPoseByteBuf *src_buf = (const AnimPoseByteBuf *)(uintptr_t)src_addr;

        if (dst_addr < src_addr) {
            for (i = 0; i < size; i++) {
                dst_buf->bytes[i] = src_buf->bytes[i];
            }
        } else {
            for (i = size - 1; i >= 0; i--) {
                dst_buf->bytes[i] = src_buf->bytes[i];
            }
        }
        return;
    }

    {
        AnimPoseWordBuf *dst_wbuf = (AnimPoseWordBuf *)(uintptr_t)dst_addr;
        const AnimPoseWordBuf *src_wbuf = (const AnimPoseWordBuf *)(uintptr_t)src_addr;
        s32 word_count = size >> 2;

        if (dst_addr < src_addr) {
            for (i = 0; i < word_count; i++) {
                dst_wbuf->words[i] = src_wbuf->words[i];
            }
        } else {
            for (i = word_count - 1; i >= 0; i--) {
                dst_wbuf->words[i] = src_wbuf->words[i];
            }
        }
    }
}

void AnimPose_Get_0096(void *dst_raw, s8 fill_byte, s32 size) {
    s8 *dst = dst_raw;
    s32 i;

    for (i = 0; i < size; i++) {
        dst[i] = fill_byte;
    }
}
