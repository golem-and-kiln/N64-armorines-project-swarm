/* String/ASCII utilities, actor descriptor queries, aim-tracking quaternions, ground elevation, and surface alignment. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/pose_aim_quat_elevation.h"

static u8 AnimPose_ToLowerAscii(u8 ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return (u8)(ch + 0x20U);
    }
    return ch;
}

static f32 AnimPose_GetSubActorGroundY(void *sub_raw, f32 pos_x, f32 pos_z) {
    const AnimPoseActor *sub_actor = sub_raw;

    if (sub_actor->active_type == 1U) {
        const AnimPoseDesc *sub_desc = sub_actor->desc;

        if (sub_desc->kind == 2) {
            u16 mode = sub_desc->payload_18.mode.mode_18;

            if (mode != 0U) {
                if (mode < 3U) {
                    return WorldEvt_Update_0009(sub_raw, pos_x, pos_z);
                }
            } else if (sub_actor->sector != NULL) {
                return ActorFx_Update_0027(sub_actor->sector, pos_x, pos_z);
            }
        }
    }

    return sub_actor->pos.y;
}

static void *AnimPose_ResolveAimContext(
    void *actor_raw,
    f32 target_x,
    f32 target_y,
    f32 target_z,
    Vec3f *ref_dir_out,
    Quat4f *base_quat_out) {
    const AnimPoseActor *actor = actor_raw;
    void *target_raw = NULL;

    if (actor != NULL && actor->active_type == 1U) {
        Matrix4f rot_mtx;
        Vec3f local_fwd;

        target_raw = actor->target_actor_1d4;
        RenderMesh_Update_0028(base_quat_out, actor_raw);
        Math_Calc_0054(base_quat_out, &rot_mtx);
        local_fwd.x = 0.0f;
        local_fwd.y = 0.0f;
        local_fwd.z = 1.0f;
        Math_Calc_0022(&rot_mtx, &local_fwd, ref_dir_out);
    } else {
        ref_dir_out->x = 0.0f;
        ref_dir_out->y = 0.0f;
        ref_dir_out->z = 1.0f;
    }

    if (target_raw == NULL) {
        target_raw = ActorSlot_Calc_0031(gRenderState_0108, target_x, target_y, target_z);
    }

    return target_raw;
}

static void AnimPose_BuildAxisAngleQuat(
    Quat4f *out_quat,
    const Vec3f *axis,
    f32 sin_half_angle,
    f32 cos_half_angle) {
    gMathFloat_0003 = sin_half_angle;
    out_quat->x = axis->x * sin_half_angle;
    out_quat->y = axis->y * sin_half_angle;
    out_quat->z = axis->z * sin_half_angle;
    out_quat->w = cos_half_angle;
}

static void AnimPose_SetIdentityQuat(Quat4f *out_quat) {
    out_quat->x = 0.0f;
    out_quat->y = 0.0f;
    out_quat->z = 0.0f;
    out_quat->w = 1.0f;
}

static f32 AnimPose_ComputeSurfaceTiltAngle(void *sector, Vec3f *axis_out) {
    Vec3f normal;
    Vec3f up_axis;

    ActorFx_Update_0026(&normal, (s32)(uintptr_t)sector);
    up_axis.x = 0.0f;
    up_axis.y = 1.0f;
    up_axis.z = 0.0f;
    Math_Calc_0010(axis_out, &up_axis, &normal);
    Math_Update_0011(axis_out);

    return Math_Calc_0059((up_axis.x * normal.x) + (up_axis.y * normal.y) + (up_axis.z * normal.z));
}

static void AnimPose_FinalizeAimQuat(
    Quat4f *out_quat,
    const AnimPoseActor *actor,
    const Quat4f *base_quat,
    Vec3f *ref_dir,
    Vec3f *aim_pos,
    Vec3f *origin_pos) {
    Vec3f to_aim;
    Vec3f rot_axis;
    f32 dot;
    f32 half_angle;
    Quat4f delta_quat;
    Quat4f base_copy;

    Math_Calc_0007(&to_aim, aim_pos, origin_pos);
    Math_Update_0011(&to_aim);
    Math_Calc_0010(&rot_axis, ref_dir, &to_aim);
    Math_Update_0011(&rot_axis);

    dot = (ref_dir->x * to_aim.x) + (ref_dir->y * to_aim.y) + (ref_dir->z * to_aim.z);
    half_angle = Math_Calc_0059(dot) * ANIM_POSE_HALF_ANGLE_SCALE;
    AnimPose_BuildAxisAngleQuat(&delta_quat, &rot_axis, sinf(half_angle), cosf(half_angle));

    if (actor != NULL && actor->active_type == 1U) {
        base_copy = *base_quat;
        Math_Calc_0052(out_quat, &base_copy, &delta_quat);
    } else {
        *out_quat = delta_quat;
    }
}

/* Note: in the original binary, an unreferenced strcat helper follows this function's return. */
s32 AnimPose_Get_0113(void *str_raw) {
    const u8 *str = str_raw;
    const u8 *cursor = str;

    while (*cursor != 0U) {
        cursor += 1;
    }

    return (s32)(cursor - str);
}

/* Note: in the original binary, unreferenced strncat and strncmp helpers follow this function's return. */
void *AnimPose_Get_0114(void *dst_raw, void *src_raw) {
    u8 *dst = dst_raw;
    const u8 *src = src_raw;
    u8 ch;

    do {
        ch = *src;
        src += 1;
        *dst = ch;
        dst += 1;
    } while (ch != 0U);

    return dst_raw;
}

s32 AnimPose_Get_0115(void *lhs_raw, void *rhs_raw) {
    const u8 *lhs = lhs_raw;
    const u8 *rhs = rhs_raw;

    for (;;) {
        u8 ch_lhs = *lhs;
        u8 ch_rhs = *rhs;

        if (ch_lhs != ch_rhs) {
            return (s32)ch_lhs - (s32)ch_rhs;
        }
        if (ch_lhs == 0U) {
            return 0;
        }
        lhs += 1;
        rhs += 1;
    }
}

/* Note: in the original binary, unreferenced strrchr, strupr, and strlwr helpers follow this function's return. */
s32 AnimPose_Get_0116(void *lhs_raw, void *rhs_raw) {
    const u8 *lhs = lhs_raw;
    const u8 *rhs = rhs_raw;

    for (;;) {
        u8 ch_rhs = AnimPose_ToLowerAscii(*rhs);
        u8 ch_lhs = AnimPose_ToLowerAscii(*lhs);

        rhs += 1;
        lhs += 1;
        if (ch_rhs == 0U || ch_rhs != ch_lhs) {
            return (s32)ch_lhs - (s32)ch_rhs;
        }
    }
}

/* Note: in the original binary, unreferenced tolower and float-power helpers follow this function's return. */
s32 AnimPose_Calc_0117(s32 ch) {
    u8 byte_ch = (u8)ch;

    if ((u32)(u8)(byte_ch - 'a') < 26U) {
        byte_ch = (u8)(byte_ch - 0x20U);
    }

    return (s32)byte_ch;
}

s32 AnimPose_Get_0118(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;

    switch (desc->kind) {
        case 0:
            return (s32)(desc->flags_14 & 0x2U);
        case 1:
            if (actor->active_type != 1U ||
                (actor->status_flags & 0x2000U) == 0U ||
                actor->sub_state == NULL) {
                return 0;
            }
            return ((actor->sub_state->flags_1c & 0x10000U) == 0U) ? 1 : 0;
        case 2:
            if (actor->active_type != 1U) {
                return 0;
            }
            return (s32)(actor->status_flags & 0x10000U);
        case 3:
        case 4:
        case 5:
        case 7:
        case 10:
        case 13:
        case 14:
            if (actor->active_type != 1U || (actor->status_flags & 0x2000U) == 0U) {
                return 0;
            }
            return (s32)(actor->status_flags & 0x10000U);
        case 8:
            return 1;
        case 11:
            if (actor->active_type == 1U &&
                (actor->status_flags & 0x300000U) != 0U &&
                gActorFreezeFlag == 1U &&
                actor->detail->freeze_gate_7f4 != 0) {
                return 0;
            }
            return 1;
        case 12:
            return (s32)(desc->flags_14 & 0x1U);
        case 6:
        case 9:
        default:
            return 0;
    }
}

f32 AnimPose_Dispatch_0119(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc;

    if (actor->active_type == 1U && actor->override_timer_154 <= 0) {
        return AnimPose_Calc_0160(actor_raw);
    }

    desc = actor->desc;
    switch (desc->kind) {
        case 0:
            return desc->float_24;
        case 1:
        case 4:
            return desc->float_30;
        case 5:
        case 10:
            return desc->float_1c;
        case 6:
            return ANIM_POSE_HEIGHT_FALLBACK_102_40;
        case 7:
        case 13:
            return desc->float_48;
        case 8:
            if ((desc->flags_14 & 0x1U) != 0U) {
                return ANIM_POSE_HEIGHT_FALLBACK_122_88;
            }
            return desc->float_1c;
        case 11:
            if (actor->active_type == 1U && (actor->status_flags & 0x300000U) != 0U) {
                return (desc->float_30 - actor->detail->camera_eye_delta_72c) - actor->detail->eye_height_offset_6c8;
            }
            return desc->float_30;
        case 12:
        case 14:
            return desc->float_20;
        case 2:
        case 3:
        case 9:
        default:
            return 0.0f;
    }
}

f32 AnimPose_Dispatch_0120(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;

    switch (desc->kind) {
        case 0:
            if ((desc->flags_14 & 0x2U) == 0U) {
                return 0.0f;
            }
            if (desc->payload_18.mode.mode_18 == 1U) {
                return desc->float_1c;
            }
            if (desc->payload_18.mode.mode_18 == 2U) {
                return AnimPose_Step_0111(desc->float_20, desc->float_28) * ANIM_POSE_STEP_RADIUS_SCALE;
            }
            return 0.0f;
        case 1:
        case 4:
            return desc->float_28;
        case 2:
            if (desc->payload_18.mode.mode_18 == 2U) {
                return AnimPose_Step_0111(desc->float_20, desc->float_28) * ANIM_POSE_STEP_RADIUS_SCALE;
            }
            return desc->float_1c;
        case 5:
        case 8:
        case 10:
            return desc->payload_18.float_18;
        case 7:
        case 13:
            return desc->float_44;
        case 11:
            if (actor->active_type == 1U &&
                (actor->status_flags & 0x300000U) != 0U &&
                actor->detail->mount_target_7c4 != 0) {
                return ANIM_POSE_HEIGHT_FALLBACK_122_88;
            }
            return desc->float_28;
        case 12:
        case 14:
            return desc->float_1c;
        case 3:
        case 6:
        case 9:
        default:
            return 0.0f;
    }
}

void *AnimPose_Update_0121(
    void *out_quat_raw,
    void *actor_raw,
    f32 target_x,
    f32 target_y,
    f32 target_z,
    s32 steps) {
    Quat4f *out_quat = out_quat_raw;
    AnimPoseActor *actor = actor_raw;
    Vec3f ref_dir;
    Quat4f base_quat;
    void *target_raw;
    Quat4f result_quat;

    target_raw = AnimPose_ResolveAimContext(
        actor_raw,
        target_x,
        target_y,
        target_z,
        &ref_dir,
        &base_quat);

    if (target_raw == NULL) {
        AnimPose_SetIdentityQuat(&result_quat);
    } else {
        AnimPoseActor *target_actor = target_raw;
        AnimPoseDetail *target_detail = NULL;
        Vec3f aim_pos = target_actor->pos;
        Vec3f delta;
        Vec3f lead_offset;
        Vec3f origin_pos;
        f32 lead_time;
        void *vel_raw;

        if ((target_actor->status_flags & 0x300000U) != 0U) {
            target_detail = target_actor->detail;
        }
        if ((target_actor->status_flags & 0x100000U) == 0U || target_detail->mount_subtype_7c8 != 0) {
            aim_pos.y += target_actor->aim_height_offset_60;
            aim_pos.y = (f32)((f64)aim_pos.y + ((f64)AnimPose_Dispatch_0119(target_raw) * ANIM_POSE_AIM_HEIGHT_WEIGHT));
        }

        Math_Calc_0007(&delta, &target_actor->pos, &actor->pos);
        lead_time = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z)) / (f32)steps;
        if ((target_actor->status_flags & 0x100000U) != 0U) {
            vel_raw = &target_detail->vel_7cc;
        } else {
            vel_raw = &target_actor->vel_18;
        }
        Math_Calc_0008(&lead_offset, vel_raw, lead_time);
        Math_Calc_0006(&aim_pos, &aim_pos, &lead_offset);

        origin_pos.x = target_x;
        origin_pos.y = target_y;
        origin_pos.z = target_z;
        AnimPose_FinalizeAimQuat(&result_quat, actor, &base_quat, &ref_dir, &aim_pos, &origin_pos);
    }

    *out_quat = result_quat;
    return out_quat_raw;
}

void *AnimPose_Update_0122(
    void *out_quat_raw,
    void *actor_raw,
    f32 target_x,
    f32 target_y,
    f32 target_z) {
    Quat4f *out_quat = out_quat_raw;
    const AnimPoseActor *actor = actor_raw;
    Vec3f ref_dir;
    Quat4f base_quat;
    void *target_raw;
    Quat4f result_quat;

    target_raw = AnimPose_ResolveAimContext(
        actor_raw,
        target_x,
        target_y,
        target_z,
        &ref_dir,
        &base_quat);

    if (target_raw == NULL) {
        AnimPose_SetIdentityQuat(&result_quat);
    } else {
        const AnimPoseActor *target_actor = target_raw;
        Vec3f aim_pos = target_actor->pos;
        Vec3f origin_pos;

        aim_pos.y += target_actor->aim_height_offset_60;
        aim_pos.y = (f32)((f64)aim_pos.y + ((f64)AnimPose_Dispatch_0119(target_raw) * ANIM_POSE_AIM_HEIGHT_WEIGHT));

        origin_pos.x = target_x;
        origin_pos.y = target_y;
        origin_pos.z = target_z;
        AnimPose_FinalizeAimQuat(&result_quat, actor, &base_quat, &ref_dir, &aim_pos, &origin_pos);
    }

    *out_quat = result_quat;
    return out_quat_raw;
}

f32 AnimPose_Update_0123(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    f32 ground_y;
    void *sub_raw;

    if (actor->sector == NULL) {
        return actor->pos.y;
    }

    ground_y = ActorFx_Update_0027(actor->sector, actor->pos.x, actor->pos.z);
    sub_raw = (actor->active_type == 1U) ? actor->sub_actor_3c : NULL;
    if (sub_raw != NULL) {
        f32 sub_ground_y = AnimPose_GetSubActorGroundY(sub_raw, actor->pos.x, actor->pos.z);

        if (ground_y < sub_ground_y) {
            return sub_ground_y;
        }
    }

    return ground_y;
}

void *AnimPose_Update_0124(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    void *sub_raw = (actor->active_type == 1U) ? actor->sub_actor_3c : NULL;
    const AnimPoseActor *sub_actor;
    f32 sub_ground_y;
    Vec3f sub_offset;
    f32 delta_y;

    if (sub_raw == NULL) {
        return NULL;
    }

    sub_actor = sub_raw;
    if (sub_actor->desc->kind != 2) {
        return sub_raw;
    }

    sub_ground_y = AnimPose_GetSubActorGroundY(sub_raw, actor->pos.x, actor->pos.z);
    AnimPose_Update_0168(sub_raw, &sub_offset);
    delta_y = (actor->pos.y - sub_ground_y) + sub_offset.y;
    if (delta_y < 0.0f) {
        delta_y = -delta_y;
    }

    if ((f64)delta_y <= ANIM_POSE_PLATFORM_SNAP_TOL) {
        return sub_raw;
    }

    return NULL;
}

void *AnimPose_Update_0125(void *out_quat_raw, void *actor_raw) {
    Quat4f *out_quat = out_quat_raw;
    const AnimPoseActor *actor = actor_raw;
    u32 ground_check_flag;

    if (actor->sector == NULL) {
        AnimPose_SetIdentityQuat(out_quat);
        return out_quat_raw;
    }

    ground_check_flag = (actor->active_type == 1U) ? (actor->status_flags & 0x1U) : 0U;
    if (ground_check_flag != 0U && actor->desc->kind != 0xE) {
        AnimPose_SetIdentityQuat(out_quat);
        return out_quat_raw;
    }

    if (actor->active_type == 1U) {
        if ((actor->flags_150 & 0xC0000U) != 0U) {
            AnimPose_SetIdentityQuat(out_quat);
            return out_quat_raw;
        }

        if ((actor->status_flags & 0x300000U) != 0U) {
            Vec3f tilt_axis;
            f32 tilt_angle;
            f32 sin_arg;
            f32 cos_arg;
            Quat4f tilt_quat;
            f32 yaw_sin;
            f32 yaw_cos;
            f32 pitch_raw;
            f32 pitch_clamped;
            f32 pitch_half;
            f32 pitch_sin;
            Quat4f pitch_quat;
            Quat4f blended_quat;

            if (ActorFx_Update_0016(actor->sector) != 0) {
                AnimPose_SetIdentityQuat(out_quat);
                return out_quat_raw;
            }

            tilt_angle = AnimPose_ComputeSurfaceTiltAngle(actor->sector, &tilt_axis);
            if (tilt_angle > 1.0f) {
                sin_arg = ANIM_POSE_TILT_MAX_HALF_ANGLE;
            } else {
                sin_arg = (f32)((f64)tilt_angle * ANIM_POSE_TILT_ANGLE_WEIGHT);
            }
            if (tilt_angle > ANIM_POSE_TILT_COS_CLAMP_ANGLE) {
                cos_arg = ANIM_POSE_TILT_MAX_HALF_ANGLE;
            } else {
                cos_arg = (f32)((f64)tilt_angle * ANIM_POSE_TILT_ANGLE_WEIGHT);
            }
            AnimPose_BuildAxisAngleQuat(&tilt_quat, &tilt_axis, sinf(sin_arg), cosf(cos_arg));

            yaw_sin = sinf(actor->yaw);
            yaw_cos = cosf(actor->yaw);
            pitch_raw = ActorFx_Update_0010(
                actor->sector,
                actor->pos.x,
                actor->pos.z,
                actor->pos.x - yaw_sin,
                actor->pos.z - yaw_cos);
            if (pitch_raw > ANIM_POSE_SLOPE_MAX_DEG) {
                pitch_clamped = ANIM_POSE_SLOPE_CLAMPED_VAL;
            } else {
                pitch_clamped = (f32)((f64)pitch_raw * ANIM_POSE_AIM_HEIGHT_WEIGHT);
            }
            pitch_half = pitch_clamped * ANIM_POSE_HALF_ANGLE_SCALE;
            pitch_sin = sinf(pitch_half);
            gMathFloat_0003 = pitch_sin;
            pitch_quat.x = yaw_cos * pitch_sin;
            pitch_quat.y = 0.0f;
            pitch_quat.z = -yaw_sin * pitch_sin;
            pitch_quat.w = cosf(pitch_half);

            CoreCtx_Update_0030(&blended_quat, ANIM_POSE_HALF_ANGLE_SCALE, &pitch_quat, &tilt_quat);
            *out_quat = blended_quat;
            return out_quat_raw;
        }
    }

    {
        Vec3f rot_axis;
        f32 half_angle;
        Quat4f align_quat;

        half_angle = AnimPose_ComputeSurfaceTiltAngle(actor->sector, &rot_axis) * ANIM_POSE_HALF_ANGLE_SCALE;
        AnimPose_BuildAxisAngleQuat(&align_quat, &rot_axis, sinf(half_angle), cosf(half_angle));
        *out_quat = align_quat;
    }

    return out_quat_raw;
}

s32 AnimPose_Get_0126(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;

    if (desc->kind == 1 || desc->kind == 4) {
        return (s32)(desc->flags_14 & 0x800000U);
    }
    return 0;
}

s32 AnimPose_Get_0127(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;

    if (desc->kind == 1 || desc->kind == 4) {
        return (s32)(desc->flags_14 & 0x400000U);
    }
    return 0;
}

s32 AnimPose_Get_0128(void *actor_raw) {
    const AnimPoseActor *actor = actor_raw;
    const AnimPoseDesc *desc = actor->desc;

    if (desc->kind != 1) {
        return 0;
    }
    return (s32)(desc->flags_14 & 0x40000U);
}
