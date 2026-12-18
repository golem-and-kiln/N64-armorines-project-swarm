/* Hierarchical skeletal bone evaluation, pose blending, floor clamping, and RSP matrix packing. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/skeletal_bone_hierarchy.h"

static void RenderMesh_EvalChannelPose(
    const RenderMeshAnimChannel *channel,
    s32 bone_idx,
    s32 use_slerp,
    Vec3f *out_pos,
    Quat4f *out_quat
) {
    const RenderMeshBoneTrackRef *track_ref = &channel->track_refs[bone_idx];
    const RenderMeshRestPose *rest_pose = &channel->rest_poses[bone_idx];
    f32 alpha = channel->interp_alpha;

    if (track_ref->pos_track_idx == -1) {
        *out_pos = rest_pose->pos;
    } else {
        const f32 *pos_frames =
            SwarmOffsetTable_GetEntry(channel->pos_track_table, (s32)track_ref->pos_track_idx);
        const f32 *frame_a = &pos_frames[channel->pos_frame_a];
        const f32 *frame_b = &pos_frames[channel->pos_frame_b];

        out_pos->x = frame_a[0] + (alpha * (frame_b[0] - frame_a[0]));
        out_pos->y = frame_a[1] + (alpha * (frame_b[1] - frame_a[1]));
        out_pos->z = frame_a[2] + (alpha * (frame_b[2] - frame_a[2]));
    }

    if (track_ref->rot_track_idx == -1) {
        out_quat->x = (f32)rest_pose->quat_raw[0] * RENDER_MESH_QUAT_FIXED_SCALE;
        out_quat->y = (f32)rest_pose->quat_raw[1] * RENDER_MESH_QUAT_FIXED_SCALE;
        out_quat->z = (f32)rest_pose->quat_raw[2] * RENDER_MESH_QUAT_FIXED_SCALE;
        out_quat->w = (f32)rest_pose->quat_raw[3] * RENDER_MESH_QUAT_FIXED_SCALE;
    } else {
        f32 *rot_frames =
            SwarmOffsetTable_GetEntry(channel->rot_track_table, (s32)track_ref->rot_track_idx);
        f32 *frame_a = &rot_frames[channel->rot_frame_a];
        f32 *frame_b = &rot_frames[channel->rot_frame_b];

        if (use_slerp != 0) {
            CoreCtx_Update_0029(out_quat, alpha, frame_a, frame_b);
        } else {
            out_quat->x = frame_a[0] + (alpha * (frame_b[0] - frame_a[0]));
            out_quat->y = frame_a[1] + (alpha * (frame_b[1] - frame_a[1]));
            out_quat->z = frame_a[2] + (alpha * (frame_b[2] - frame_a[2]));
            out_quat->w = frame_a[3] + (alpha * (frame_b[3] - frame_a[3]));
        }
    }
}

static void RenderMesh_QuatPosToMatrix(const Quat4f *quat, const Vec3f *pos, Matrix4f *out_mtx) {
    f32 xx = quat->x * quat->x;
    f32 yy = quat->y * quat->y;
    f32 zz = quat->z * quat->z;
    f32 ww = quat->w * quat->w;
    f32 two_x = 2.0f * quat->x;
    f32 two_w = 2.0f * quat->w;
    f32 two_xy = two_x * quat->y;
    f32 two_wz = two_w * quat->z;
    f32 two_xz = two_x * quat->z;
    f32 two_wy = two_w * quat->y;
    f32 two_wx = two_w * quat->x;
    f32 two_yz = (2.0f * quat->y) * quat->z;

    out_mtx->m[0][0] = ((ww + xx) - yy) - zz;
    out_mtx->m[0][1] = two_xy + two_wz;
    out_mtx->m[0][2] = two_xz - two_wy;
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = two_xy - two_wz;
    out_mtx->m[1][1] = ((ww - xx) + yy) - zz;
    out_mtx->m[1][2] = two_yz + two_wx;
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = two_xz + two_wy;
    out_mtx->m[2][1] = two_yz - two_wx;
    out_mtx->m[2][2] = ((ww - xx) - yy) + zz;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] = pos->x;
    out_mtx->m[3][1] = pos->y;
    out_mtx->m[3][2] = pos->z;
    out_mtx->m[3][3] = 1.0f;
}

static u32 RenderMesh_FloatToU32(f32 value) {
    if (value >= RENDER_MESH_FIXED16_SIGN_MAX) {
        return (u32)(s32)(value - RENDER_MESH_FIXED16_SIGN_MAX) | 0x80000000U;
    }
    return (u32)(s32)value;
}

static void RenderMesh_PackAffineFixedMtx(const Matrix4f *src, RenderMeshFixedMtx *dst) {
    s32 row;

    for (row = 0; row < 4; row++) {
        u32 col0 = RenderMesh_FloatToU32(src->m[row][0]);
        u32 col1 = RenderMesh_FloatToU32(src->m[row][1]);
        u32 col2 = RenderMesh_FloatToU32(src->m[row][2]);

        dst->int_part[row * 2] = (col0 & 0xFFFF0000U) | (col1 >> 16);
        dst->frac_part[row * 2] = (col0 << 16) | (col1 & 0xFFFFU);
        dst->int_part[(row * 2) + 1] = (col2 & 0xFFFF0000U) | ((row == 3) ? 1U : 0U);
        dst->frac_part[(row * 2) + 1] = col2 << 16;
    }
}

static void RenderMesh_UpdateRootHeight(RenderMeshActor *actor, Matrix4f *root_mtx) {
    s32 actor_kind = actor->desc->actor_kind;

    gRenderState_0046 = actor_kind;

    switch (actor_kind) {
    case 4:
        actor->height_offset_60 = actor->desc->height_offset_38;
        break;
    case 1:
    case 0xB: {
        f32 actor_height = AnimPose_Dispatch_0119(actor);
        f32 height_offset = (f32)(
            (f64)((root_mtx->m[3][1] * RENDER_MESH_POS_FIXED_TO_WORLD) - actor->pos.y) -
            ((f64)actor_height * 0.5)
        );

        gRenderFloat_0051 = actor_height;
        if (height_offset < 0.0f) {
            height_offset = 0.0f;
        }
        actor->height_offset_60 = height_offset;

        if ((actor->status_flags & RENDER_MESH_FLAG_FLOOR_CLAMP) != 0U) {
            RenderMeshTriSurface *surface = actor->tri_10;

            gRenderState_0049 = (u32)(uintptr_t)surface;
            if ((surface != NULL) && ((surface->flags_02 & RENDER_MESH_TRI_FLAG_CLAMP_FLOOR) != 0U)) {
                f32 floor_y = ActorFx_Update_0007(surface, actor->pos.x, actor->pos.z);
                f32 penetration_y = (actor->pos.y + actor->height_offset_60 + actor_height) - floor_y;

                gRenderState_0050 = floor_y;
                gRenderState_0052 = penetration_y;
                if (penetration_y > 0.0f) {
                    root_mtx->m[3][1] -= penetration_y * RENDER_MESH_WORLD_TO_FIXED_POS;
                    actor->height_offset_60 -= penetration_y;
                }
            }
        }
        break;
    }
    default:
        actor->height_offset_60 = 0.0f;
        break;
    }
}

static void RenderMesh_ApplyChainTwist(RenderMeshActor *actor, s32 bone_idx, Matrix4f *bone_mtx) {
    s32 weight;
    void *fx_globals_raw = kRenderTable_0002;
    const RenderMeshFxGlobalsBlock *fx_globals = fx_globals_raw;
    Vec3f bone_pos;
    Vec3f chain_dir;
    Matrix4f base_mtx;
    Matrix4f rot_mtx;
    f32 base_angle;
    f32 rot_angle;
    s32 angle_bits;

    if (actor->chain_state.count_12 == 0) {
        return;
    }

    weight = ((s32)actor->chain_state.chain_ids_14[0] == bone_idx) ? 4 : 0;
    if ((s32)actor->chain_state.chain_ids_14[1] == bone_idx) {
        weight = 3;
    }
    if ((s32)actor->chain_state.chain_ids_14[2] == bone_idx) {
        weight = 2;
    }
    if ((s32)actor->chain_state.chain_ids_14[3] == bone_idx) {
        weight = 1;
    }

    if ((weight == 0) || (actor->bone_mtx_cb == NULL) || (bone_idx == 0)) {
        return;
    }

    bone_pos.x = bone_mtx->m[3][0];
    bone_pos.y = bone_mtx->m[3][1];
    bone_pos.z = bone_mtx->m[3][2];
    chain_dir = actor->chain_state.dir_18;

    base_angle = (f32)(
        (f64)fx_globals->chain_twist_weights[RENDER_MESH_CHAIN_TWIST_BASE_LEN - (s32)actor->chain_state.count_12] *
        RENDER_MESH_CHAIN_TWIST_SCALE
    );
    if (weight == 5) {
        rot_angle = (f32)((f64)base_angle * RENDER_MESH_CHAIN_TWIST_ALT);
    } else {
        rot_angle = base_angle * (f32)weight;
    }

    Math_Calc_0031(&base_mtx, bone_mtx);
    Math_Calc_0008(&bone_pos, &bone_pos, -1.0f);
    Math_Calc_0036(&base_mtx, bone_pos.x, bone_pos.y, bone_pos.z);

    memcpy(&angle_bits, &rot_angle, sizeof(angle_bits));
    Math_Update_0029(&rot_mtx, angle_bits, chain_dir.x, chain_dir.y, chain_dir.z);
    CoreCtx_Calc_0023(bone_mtx, &base_mtx, &rot_mtx);

    Math_Calc_0008(&bone_pos, &bone_pos, -1.0f);
    Math_Calc_0036(bone_mtx, bone_pos.x, bone_pos.y, bone_pos.z);

    if ((s32)actor->chain_state.chain_ids_14[0] == bone_idx) {
        actor->chain_state.count_12 = (s8)((u8)actor->chain_state.count_12 - 1U);
    }
}

static void RenderMesh_ApplyFlaggedBoneScale(RenderMeshAnimCtx *anim_ctx, u8 bone_flags, Matrix4f *bone_mtx) {
    u32 masked_flags = (u32)bone_flags & RENDER_MESH_BONE_MASK_ALL;
    f32 scale = 0.0f;

    if ((anim_ctx->scale_mode_c3 != 0) && (masked_flags == RENDER_MESH_BONE_TAG_C3)) {
        scale = 2.0f;
        anim_ctx->scale_mode_c3 = 0;
    } else if ((anim_ctx->scale_mode_c7 != 0) && (masked_flags == RENDER_MESH_BONE_TAG_C7)) {
        scale = 2.0f;
        anim_ctx->scale_mode_c7 = 0;
    } else if ((anim_ctx->scale_mode_c2 != 0) && (masked_flags == RENDER_MESH_BONE_TAG_C2)) {
        scale = 2.0f;
        anim_ctx->scale_mode_c2 = 0;
    } else if ((anim_ctx->scale_mode_c6 != 0) && (masked_flags == RENDER_MESH_BONE_TAG_C6)) {
        scale = 2.0f;
        anim_ctx->scale_mode_c6 = 0;
    } else if ((anim_ctx->scale_mode_01 != 0) && (((u32)bone_flags & RENDER_MESH_BONE_MASK_LOW) == RENDER_MESH_BONE_TAG_01)) {
        scale = 3.0f;
        anim_ctx->scale_mode_01 = 0;
    } else {
        return;
    }

    Math_Calc_0037(bone_mtx, scale, scale, scale);
}

void RenderMesh_Update_0032(void *actor_raw, void *anim_ctx_raw, s32 bone_idx, void *parent_mtx_raw) {
    RenderMeshActor *actor = actor_raw;
    RenderMeshAnimCtx *anim_ctx = anim_ctx_raw;
    void *local_mtx_raw = gRenderState_0022;
    Matrix4f *local_mtx = local_mtx_raw;
    void *blended_pos_raw = gRenderState_0034;
    Vec3f *blended_pos = blended_pos_raw;
    void *primary_pos_raw = gRenderState_0036;
    Vec3f *primary_pos = primary_pos_raw;
    void *blend_pos_raw = gRenderState_0038;
    Vec3f *blend_pos = blend_pos_raw;
    void *blended_quat_raw = gRenderState_0040;
    Quat4f *blended_quat = blended_quat_raw;
    void *primary_quat_raw = gRenderState_0042;
    Quat4f *primary_quat = primary_quat_raw;
    void *blend_quat_raw = gRenderState_0044;
    Quat4f *blend_quat = blend_quat_raw;
    SwarmOffsetTable *bone_entry;
    RenderMeshBoneMeta *bone_meta;
    Matrix4f *bone_mtx;
    Matrix4f *fixed_src_mtx;
    RenderMeshBoneChildList *child_list;
    u32 child_idx;

    bone_entry = SwarmOffsetTable_GetEntry(anim_ctx->bone_table, bone_idx);
    bone_meta = SwarmOffsetTable_GetEntry(bone_entry, 1);
    gRenderState_0047 = (u32)(uintptr_t)bone_meta;
    anim_ctx->curr_bone_meta = bone_meta;
    anim_ctx->curr_bone_idx = bone_idx;
    gRenderState_0048 = bone_meta->flags_65;

    RenderMesh_EvalChannelPose(
        &anim_ctx->primary,
        bone_idx,
        anim_ctx->use_slerp,
        primary_pos,
        primary_quat
    );

    if (anim_ctx->has_blend_channel != 0) {
        f32 blend_alpha = actor->blend_alpha_110;

        RenderMesh_EvalChannelPose(
            &anim_ctx->blend,
            bone_idx,
            anim_ctx->use_slerp,
            blend_pos,
            blend_quat
        );
        blended_pos->x = blend_pos->x + (blend_alpha * (primary_pos->x - blend_pos->x));
        blended_pos->y = blend_pos->y + (blend_alpha * (primary_pos->y - blend_pos->y));
        blended_pos->z = blend_pos->z + (blend_alpha * (primary_pos->z - blend_pos->z));
        CoreCtx_Update_0029(blended_quat, blend_alpha, blend_quat, primary_quat);
    } else {
        *blended_pos = *primary_pos;
        *blended_quat = *primary_quat;
    }

    if ((bone_idx == 0) && (anim_ctx->lock_root_xy != 0)) {
        blended_pos->x = 0.0f;
        blended_pos->y = 0.0f;
    }

    RenderMesh_QuatPosToMatrix(blended_quat, blended_pos, local_mtx);

    if (actor->bone_mtx_cb != NULL) {
        actor->bone_mtx_cb(local_mtx, anim_ctx_raw);
    }

    bone_mtx = &anim_ctx->float_mtx_out[bone_idx];
    CoreCtx_Calc_0023(bone_mtx, local_mtx, parent_mtx_raw);

    if (bone_idx == 0) {
        RenderMesh_UpdateRootHeight(actor, bone_mtx);
    }

    RenderMesh_ApplyChainTwist(actor, bone_idx, bone_mtx);

    if ((actor->status_flags & RENDER_MESH_FLAG_WOBBLE) != 0U) {
        RenderMesh_Update_0031((s32)(uintptr_t)actor_raw, (s32)gRenderState_0048, (s32)(uintptr_t)bone_mtx);
    }

    RenderMesh_ApplyFlaggedBoneScale(anim_ctx, gRenderState_0048, bone_mtx);

    fixed_src_mtx = bone_mtx;
    if (anim_ctx->half_scale_fixed != 0) {
        Math_Calc_0031(local_mtx, bone_mtx);
        Math_Calc_0037(local_mtx, 0.5f, 0.5f, 0.5f);
        fixed_src_mtx = local_mtx;
    }
    RenderMesh_PackAffineFixedMtx(fixed_src_mtx, &anim_ctx->fixed_mtx_out[bone_idx]);

    child_list = SwarmOffsetTable_GetEntry(bone_entry, 0);
    gRenderState_0021 = (u32)(uintptr_t)child_list;
    for (child_idx = 0; child_idx < child_list->child_count; child_idx++) {
        RenderMesh_Update_0032(actor_raw, anim_ctx_raw, child_list->child_indices[child_idx], bone_mtx);
    }
}
