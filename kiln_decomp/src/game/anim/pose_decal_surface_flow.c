/* Actor pose surface queries, decal projection, alignment quaternion, and flow velocity updates. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_decal_surface_flow.h"

#define ANIM_POSE_ACTIVE_TYPE 1U
#define ANIM_POSE_SCRATCH_BUF_SIZE 0xF0
#define ANIM_POSE_DECAL_ALPHA 0.25f
#define ANIM_POSE_DECAL_SCALE 409.5999755859375f

#define ANIM_POSE_SURFACE_INVALID 0xFFU
#define ANIM_POSE_SURFACE_TYPE_7 7U
#define ANIM_POSE_SURFACE_TYPE_8 8U
#define ANIM_POSE_SURFACE_TYPE_1 1U

#define ANIM_RES_FLAG_4000 0x00004000U
#define ANIM_RES_FLAG_400000 0x00400000U
#define ANIM_RES_FLAG_80 0x0080U
#define ANIM_RES_PUSH_ACTIVE_FLAG 0x0100U
#define ANIM_RES_SPIN_NEG_FLAG 0x0400U
#define ANIM_RES_SPIN_MASK 0x0600U
#define ANIM_RES_ALIGN_YAW_FLAG 0x2000U
#define ANIM_RES_AIR_PUSH_FLAG 0x8000U

#define ANIM_POSE_GROUND_CHECK_MASK 0x00000280U
#define ANIM_POSE_GROUND_QUERY_FLAG 0x00000400U
#define ANIM_POSE_FLAG_40000 0x00040000U
#define ANIM_POSE_BLOCK_FLAGS_MASK 0x000C0000U

#define ANIM_POSE_PUSH_DIR_SCALE 0.007874015748031496
#define ANIM_POSE_PUSH_SPEED_MULT 3.0
#define ANIM_POSE_PUSH_YAW_SCALE 0.00872664712369442
#define ANIM_POSE_TWO_PI 6.2831854820251465f
#define ANIM_POSE_DEG_TO_RAD 0.01745329424738884f
#define ANIM_POSE_TURN_SPEED_MULT 3.0f
#define ANIM_POSE_VEL_BLEND_MULT 0.30000001192092896f
#define ANIM_POSE_VERT_DAMP 0.2
#define ANIM_POSE_BUOYANCY_SCALE 10.239999771118164f
#define ANIM_POSE_BUOYANCY_BIAS 4.0

u16 AnimPose_Update_0176(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;

    if (actor->active_type != ANIM_POSE_ACTIVE_TYPE) {
        void *registry_raw = gSceneRegistry;
        return (u16)SwarmMeshContainer_GetSpanValue(registry_raw, actor->span_index);
    }
    return actor->type_id_c4;
}

void AnimPose_Update_0177(void *actor_raw, s32 pos_x_bits, s32 pos_y_bits, s32 pos_z_bits, s32 decal_id, f32 scale) {
    AnimPoseActor *actor = actor_raw;
    AnimPoseFloatBits target_x;
    AnimPoseFloatBits target_y;
    AnimPoseFloatBits target_z;
    u8 scratch_buf[ANIM_POSE_SCRATCH_BUF_SIZE];
    u8 saved_active_type = actor->active_type;
    u8 saved_b1 = actor->sub_tag_01;
    u16 saved_span = actor->span_index;
    AnimPoseVecBits saved_pos = actor->pos;
    void *saved_sector = actor->sector;
    void *saved_desc = actor->desc;
    s32 saved_anim_state = gAnimState_0031;
    s8 saved_state_33 = (s8)gAnimState_0033[0];
    s8 saved_state_32 = gAnimState_0032;
    AnimPoseVecBits result_pos;
    void *result_sector;
    Vec3f up_vec;
    Vec3f normal_vec;
    AnimPoseVecBits scaled_vec;

    target_x.bits = pos_x_bits;
    target_y.bits = pos_y_bits;
    target_z.bits = pos_z_bits;

    gAnimState_0033[0] = 0;
    gAnimState_0032 = 0;
    gAnimState_0031 = (s32)(uintptr_t)scratch_buf;

    RenderFx_Update_0078(actor_raw, target_x.val, target_y.val, target_z.val, &gRenderState_0084);

    actor->pos.vec.y = target_y.val;
    result_pos.vec.x = actor->pos.vec.x;
    result_pos.vec.y = target_y.val;
    result_pos.vec.z = actor->pos.vec.z;
    result_sector = actor->sector;

    gAnimState_0031 = saved_anim_state;
    actor->active_type = saved_active_type;
    actor->sub_tag_01 = saved_b1;
    actor->span_index = saved_span;
    actor->pos = saved_pos;
    actor->sector = saved_sector;
    actor->desc = saved_desc;
    gAnimState_0033[0] = (u8)saved_state_33;
    gAnimState_0032 = saved_state_32;

    up_vec.x = 0.0f;
    up_vec.y = 1.0f;
    up_vec.z = 0.0f;

    CoreCtx_Update_0031(&normal_vec, &up_vec, ANIM_POSE_DECAL_ALPHA);
    Math_Update_0011(&normal_vec);
    Math_Calc_0008(&scaled_vec, &normal_vec, ANIM_POSE_DECAL_SCALE);

    Anim_Update_0033(
        &gPlayerState_0106,
        0,
        decal_id,
        scaled_vec.vec.x,
        scaled_vec.bits[1],
        scaled_vec.bits[2],
        result_pos.bits[0],
        result_pos.bits[1],
        result_pos.bits[2],
        (s32)(uintptr_t)result_sector,
        scale
    );
}

u8 AnimPose_Update_0178(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    u8 surface_type = 0U;

    if (actor->sector != NULL) {
        void *res_raw = RenderSet_Update_0012(gSceneRegistry, actor->sector);
        if (res_raw != NULL) {
            const AnimPoseSectorResource *res = res_raw;
            if ((res->flags_44 & ANIM_RES_FLAG_4000) != 0U) {
                surface_type = ANIM_POSE_SURFACE_INVALID;
            } else if ((res->flags_44 & ANIM_RES_FLAG_400000) != 0U) {
                surface_type = ANIM_POSE_SURFACE_TYPE_7;
            } else if ((res->flags_52 & ANIM_RES_FLAG_80) != 0U) {
                surface_type = ANIM_POSE_SURFACE_TYPE_8;
            } else {
                surface_type = res->surface_type_58;
            }
        }
    }

    if (actor->active_type == ANIM_POSE_ACTIVE_TYPE) {
        if ((actor->flags_150 & ANIM_POSE_GROUND_QUERY_FLAG) != 0U) {
            surface_type = ANIM_POSE_SURFACE_TYPE_1;
        }
        if ((actor->flags_150 & ANIM_POSE_FLAG_40000) != 0U && actor->sub_mesh_3c != NULL) {
            if (actor->sub_mesh_3c->active_type == actor->active_type) {
                surface_type = RenderMesh_Update_0061(actor->sub_mesh_3c);
            }
        }
    }

    return surface_type;
}

void *AnimPose_Update_0179(void *out_quat_raw, void *actor_raw) {
    Quat4f *out_quat = out_quat_raw;
    const AnimPoseActor *actor = actor_raw;
    Vec3f normal_vec;
    Vec3f up_vec;
    Vec3f axis_vec;
    f32 dot;
    f32 half_angle;
    f32 sin_half;

    ActorFx_Update_0026(&normal_vec, (s32)(uintptr_t)actor->sector);

    up_vec.x = 0.0f;
    up_vec.y = 1.0f;
    up_vec.z = 0.0f;

    Math_Calc_0010(&axis_vec, &up_vec, &normal_vec);
    Math_Update_0011(&axis_vec);

    dot = (up_vec.x * normal_vec.x) + (up_vec.y * normal_vec.y) + (up_vec.z * normal_vec.z);
    half_angle = Math_Calc_0059(dot) * 0.5f;
    sin_half = sinf(half_angle);

    gMathFloat_0003 = sin_half;
    out_quat->x = axis_vec.x * sin_half;
    out_quat->y = axis_vec.y * sin_half;
    out_quat->z = axis_vec.z * sin_half;
    out_quat->w = cosf(half_angle);

    return out_quat_raw;
}

void AnimPose_Update_0180(void *actor_raw, void *res_raw, void *out_offset_raw, s32 apply_push) {
    AnimPoseActor *actor = actor_raw;
    const AnimPoseSectorResource *res = res_raw;
    Vec3f *out_offset = out_offset_raw;
    void *timing_raw = kCameraTable_0008;
    const AnimPoseFrameTiming *timing = timing_raw;
    s32 on_ground;
    u32 blocked_flags;
    Vec3f push_vec;
    f32 blend;

    if (actor->active_type == ANIM_POSE_ACTIVE_TYPE) {
        if ((actor->flags_150 & ANIM_POSE_GROUND_CHECK_MASK) != 0U) {
            on_ground = 1;
        } else if ((actor->flags_150 & ANIM_POSE_GROUND_QUERY_FLAG) != 0U) {
            on_ground = AnimPose_Update_0165(actor_raw);
        } else {
            on_ground = 0;
        }
        blocked_flags = actor->flags_150 & ANIM_POSE_BLOCK_FLAGS_MASK;
    } else {
        on_ground = 0;
        blocked_flags = 0U;
    }

    if (blocked_flags != 0U || (on_ground == 0 && (res->flags_52 & ANIM_RES_AIR_PUSH_FLAG) == 0U)) {
        actor->vel.x = 0.0f;
        actor->vel.y = 0.0f;
        actor->vel.z = 0.0f;
        return;
    }

    if ((res->flags_52 & ANIM_RES_PUSH_ACTIVE_FLAG) != 0U && apply_push != 0) {
        f32 speed = (f32)res->push_speed_5b;
        f32 yaw_step = (f32)(((f64)speed + 1.0) * ANIM_POSE_PUSH_YAW_SCALE);

        push_vec.x = (f32)((f64)(f32)res->push_dir_x * ANIM_POSE_PUSH_DIR_SCALE);
        push_vec.y = (f32)((f64)(f32)res->push_dir_y * ANIM_POSE_PUSH_DIR_SCALE);
        push_vec.z = (f32)((f64)(f32)res->push_dir_z * ANIM_POSE_PUSH_DIR_SCALE);
        Math_Calc_0008(&push_vec, &push_vec, (f32)((f64)speed * ANIM_POSE_PUSH_SPEED_MULT));

        if ((res->flags_52 & ANIM_RES_SPIN_MASK) != 0U) {
            if ((res->flags_52 & ANIM_RES_SPIN_NEG_FLAG) != 0U) {
                yaw_step = -yaw_step;
            }
            if (actor->active_type == ANIM_POSE_ACTIVE_TYPE) {
                actor->yaw += yaw_step;
            }
        }

        if ((res->flags_52 & ANIM_RES_ALIGN_YAW_FLAG) != 0U && actor->active_type == ANIM_POSE_ACTIVE_TYPE) {
            Vec3f horiz_dir = push_vec;
            f32 target_yaw;
            f32 cur_yaw;

            horiz_dir.y = 0.0f;
            target_yaw = Math_Update_0005(&horiz_dir);
            cur_yaw = actor->yaw;

            if (target_yaw != cur_yaw) {
                f32 wrapped_target;
                f32 direct_diff;
                f32 wrap_diff;
                f32 max_step;

                Math_Calc_0051(&cur_yaw);
                Math_Calc_0051(&target_yaw);

                if (target_yaw < cur_yaw) {
                    wrapped_target = target_yaw + ANIM_POSE_TWO_PI;
                    direct_diff = cur_yaw - target_yaw;
                    wrap_diff = wrapped_target - cur_yaw;
                } else {
                    wrapped_target = target_yaw - ANIM_POSE_TWO_PI;
                    direct_diff = target_yaw - cur_yaw;
                    wrap_diff = cur_yaw - wrapped_target;
                }
                if (wrap_diff < direct_diff) {
                    target_yaw = wrapped_target;
                }

                max_step = (f32)res->push_speed_5b * ANIM_POSE_TURN_SPEED_MULT * timing->frame_step * ANIM_POSE_DEG_TO_RAD;
                if (cur_yaw < target_yaw) {
                    f32 next_yaw = cur_yaw + max_step;
                    if (target_yaw < next_yaw) {
                        next_yaw = target_yaw;
                    }
                    cur_yaw = next_yaw;
                } else {
                    f32 next_yaw = cur_yaw - max_step;
                    if (next_yaw < target_yaw) {
                        next_yaw = target_yaw;
                    }
                    cur_yaw = next_yaw;
                }
                Math_Calc_0051(&cur_yaw);
            }
            actor->yaw = cur_yaw;
        }
    } else {
        push_vec.x = 0.0f;
        push_vec.y = 0.0f;
        push_vec.z = 0.0f;
    }

    blend = (f32)res->push_speed_5b * ANIM_POSE_VEL_BLEND_MULT * timing->frame_step;
    if ((f64)blend < 0.0) {
        blend = 0.0f;
    } else if (1.0 < (f64)blend) {
        blend = 1.0f;
    }

    Math_Calc_0009(&actor->vel, blend, &actor->vel, &push_vec);
    out_offset->x += actor->vel.x;
    out_offset->z += actor->vel.z;

    if ((res->flags_52 & ANIM_RES_PUSH_ACTIVE_FLAG) != 0U) {
        if (push_vec.y == 0.0f) {
            actor->vel.y = (f32)((f64)actor->vel.y + (f64)(push_vec.y - actor->vel.y) * ANIM_POSE_VERT_DAMP);
        } else {
            actor->buoyancy_accum_1c = 0.0f;
        }
        actor->buoyancy_accum_1c = (f32)((f64)actor->buoyancy_accum_1c + (((f64)(actor->vel.y * ANIM_POSE_BUOYANCY_SCALE) * 2.0) + ANIM_POSE_BUOYANCY_BIAS));
    } else {
        actor->vel.y = (f32)((f64)actor->vel.y + (f64)(push_vec.y - actor->vel.y) * ANIM_POSE_VERT_DAMP);
    }
}
