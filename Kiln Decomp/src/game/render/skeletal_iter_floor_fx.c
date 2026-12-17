/* Iterative skeletal animation evaluation, floor clamping, FX attachment dispatch, and lighting update. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/skeletal_iter_floor_fx.h"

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

static void RenderMesh_UpdatePerfStats(void) {
    void *perf_raw = gRenderState_0053;
    RenderMeshPerfStats *perf = perf_raw;
    void *frame_tag_raw = kCoreTable_0017;
    const RenderMeshWordSlot *frame_tag = frame_tag_raw;
    u32 elapsed_counts = (u32)__osGetSR() - perf->start_count;
    u64 elapsed_us;

    if (frame_tag->value != perf->last_frame_tag) {
        f32 prev_accum = perf->accum_us;
        s32 prev_calls = perf->call_count;

        perf->last_frame_tag = frame_tag->value;
        perf->accum_us = 0.0f;
        perf->call_count = 0;
        perf->prev_accum_us = prev_accum;
        perf->prev_call_count = prev_calls;
        perf->smoothed_avg_us =
            (perf->smoothed_avg_us * RENDER_MESH_PROF_EMA_KEEP) + (prev_accum * RENDER_MESH_PROF_EMA_NEW);
    }

    elapsed_us = ((u64)elapsed_counts * RENDER_MESH_COP0_TICKS_NUM) / RENDER_MESH_COP0_TICKS_DEN;
    perf->call_count++;
    perf->accum_us += (f32)elapsed_us;
}

static void RenderMesh_UpdateRootHeight(RenderMeshActor *actor, Matrix4f *root_mtx, s32 actor_kind) {
    switch (actor_kind) {
    case RENDER_MESH_ACTOR_KIND_FIXED_HT:
        actor->height_offset_60 = actor->desc->height_offset_38;
        break;
    case RENDER_MESH_ACTOR_KIND_STANDARD:
    case RENDER_MESH_ACTOR_KIND_PLAYER: {
        f32 actor_height = AnimPose_Dispatch_0119(actor);
        f32 height_offset = (f32)(
            (f64)((root_mtx->m[3][1] * RENDER_MESH_POS_FIXED_TO_WORLD) - actor->pos.y) -
            ((f64)actor_height * 0.5)
        );

        if (height_offset < 0.0f) {
            height_offset = 0.0f;
        }
        actor->height_offset_60 = height_offset;

        if ((actor->status_flags & RENDER_MESH_FLAG_FLOOR_CLAMP) != 0U) {
            RenderMeshTriSurface *surface = actor->tri_10;

            if ((surface != NULL) && ((surface->flags_02 & RENDER_MESH_TRI_FLAG_CLAMP_FLOOR) != 0U)) {
                f32 floor_y = ActorFx_Update_0007(surface, actor->pos.x, actor->pos.z);
                f32 penetration_y = (actor->pos.y + actor->height_offset_60 + actor_height) - floor_y;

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

static void RenderMesh_UpdateActorLighting(RenderMeshActor *actor, s32 actor_kind) {
    void *frame_idx_raw = kBootTable_0027;
    const RenderMeshWordSlot *frame_idx_slot = frame_idx_raw;
    RenderMeshLightSlot *light_slot = &actor->frame_lights[frame_idx_slot->value];
    s32 use_default_light = 0;

    if (gWorldState_0100 != 0) {
        if ((actor_kind == RENDER_MESH_ACTOR_KIND_STANDARD) ||
            ((actor->status_flags & RENDER_MESH_FLAG_FORCE_DEF_LIGHT) != 0U) ||
            (actor_kind == RENDER_MESH_ACTOR_KIND_ALT_LIGHT)) {
            use_default_light = 1;
        }
    }

    if (use_default_light != 0) {
        light_slot->primary_rgb[0] = 0xFFU;
        light_slot->primary_rgb[1] = 0U;
        light_slot->primary_rgb[2] = 0U;
        light_slot->primary_copy_rgb[0] = 0xFFU;
        light_slot->primary_copy_rgb[1] = 0U;
        light_slot->primary_copy_rgb[2] = 0U;
        light_slot->secondary_rgb[0] = 0xFFU;
        light_slot->secondary_rgb[1] = 0U;
        light_slot->secondary_rgb[2] = 0U;
        light_slot->secondary_copy_rgb[0] = 0xFFU;
        light_slot->secondary_copy_rgb[1] = 0U;
        light_slot->secondary_copy_rgb[2] = 0U;
        light_slot->dir_xyz[0] = 0x7F;
        light_slot->dir_xyz[1] = 0;
        light_slot->dir_xyz[2] = 0;
    } else {
        Vec3f light_pos = actor->pos;

        light_pos.y += actor->height_offset_60;
        light_pos.y = (f32)((f64)light_pos.y + ((f64)AnimPose_Dispatch_0119(actor) * 0.5));
        RenderSet_Update_0043(gSceneRegistry, (s32)(uintptr_t)&light_pos, light_slot);
    }
}

s32 RenderMesh_Update_0033(void *actor_raw, void *geom_table_raw, s32 anim_info_raw) {
    RenderMeshActor *actor = actor_raw;
    SwarmOffsetTable *geom_table = geom_table_raw;
    SwarmOffsetTable *bone_table = SwarmOffsetTable_GetEntry(geom_table, 3);
    s32 bone_count = (s32)bone_table->count;
    s32 mtx_addr = Boot_Get_0054(&gRenderState_0100, bone_count);
    s32 updated = 0;
    u32 skip_root_flag;
    s32 is_no_root_xy;
    s32 anim_table_bytes;
    s32 anim_handle_addr;

    actor->mtx_addr = mtx_addr;
    if (mtx_addr == 0) {
        return 0;
    }

    skip_root_flag = actor->status_flags & RENDER_MESH_FLAG_SKIP_TARGET;
    is_no_root_xy = (actor->desc->actor_kind == RENDER_MESH_ACTOR_KIND_NO_ROOT_XY);
    anim_table_bytes = (((s32)actor->anim_key_c6 * 4) + 0xF) & ~7;
    anim_handle_addr = Boot_Update_0003(
        0,
        actor->anim_table_rom_addr,
        anim_table_bytes,
        4,
        0,
        0,
        "animations index",
        0
    );

    if (anim_handle_addr != 0) {
        SwarmOffsetTable **anim_handle = (SwarmOffsetTable **)(uintptr_t)(u32)anim_handle_addr;
        RenderMeshMtxStack mtx_stack;
        RenderMeshAnimCtx anim_ctx;

        RenderMesh_Update_0009(
            &actor->anim_slot_e4,
            (s32)(uintptr_t)(*anim_handle),
            actor->anim_table_rom_addr,
            0,
            NULL,
            NULL
        );

        if (RenderMesh_Update_0014(&actor->anim_slot_e4) != 0) {
            s32 actor_kind;
            s32 row;
            s32 bone_idx;
            void *perf_raw = gRenderState_0053;
            RenderMeshPerfStats *perf = perf_raw;
            RenderMeshFixedMtx *fixed_mtx_out = (RenderMeshFixedMtx *)(uintptr_t)(u32)actor->mtx_addr;

            if ((actor->status_flags & RENDER_MESH_FLAG_LOCK_ANIM) == 0U) {
                anim_ctx.has_blend_channel = 0;
            } else {
                RenderMesh_Update_0009(
                    &actor->blend_slot_f8,
                    (s32)(uintptr_t)(*anim_handle),
                    actor->anim_table_rom_addr,
                    0,
                    NULL,
                    NULL
                );
                anim_ctx.has_blend_channel = RenderMesh_Update_0014(&actor->blend_slot_f8);
            }

            anim_ctx.actor = actor;
            anim_ctx.fixed_mtx_addr = actor->mtx_addr;
            anim_ctx.float_mtx_out = mtx_stack.bone_mtx;
            anim_ctx.bone_table = bone_table;
            anim_ctx.geom_table = geom_table;
            anim_ctx.anim_info_addr = anim_info_raw;
            anim_ctx.anim_slot = &actor->anim_slot_e4;
            anim_ctx.blend_slot = &actor->blend_slot_f8;
            anim_ctx.lock_root_xy = ((skip_root_flag == 0U) || (is_no_root_xy != 0)) ? 1 : 0;

            RenderMesh_Update_0011(&actor->anim_slot_e4, &anim_ctx.primary);
            RenderMesh_Update_0011(&actor->blend_slot_f8, &anim_ctx.blend);

            actor_kind = actor->desc->actor_kind;
            if ((actor->status_flags & RENDER_MESH_FLAG_ORIENT_LOCKED) != 0U) {
                anim_ctx.lock_root_xy = ((actor->status_flags & RENDER_MESH_FLAG_FORCE_DEF_LIGHT) != 0U) ? 1 : 0;
                if (CoreCmd_Calc_0019() != 0) {
                    anim_ctx.lock_root_xy = 0;
                }
            }

            if (CoreCmd_Calc_0019() != 0) {
                anim_ctx.use_slerp = 1;
            } else if (((actor->anim_slot_e4.dirty_flag != 0U) || (actor->blend_slot_f8.dirty_flag != 0U)) &&
                       (actor_kind != RENDER_MESH_ACTOR_KIND_STANDARD)) {
                anim_ctx.use_slerp = 1;
            } else {
                anim_ctx.use_slerp = 0;
            }

            for (row = 0; row < 4; row++) {
                mtx_stack.root_parent_mtx.m[row][0] =
                    actor->transform_mtx.m[row][0] * RENDER_MESH_WORLD_TO_FIXED_POS;
                mtx_stack.root_parent_mtx.m[row][1] =
                    actor->transform_mtx.m[row][1] * RENDER_MESH_WORLD_TO_FIXED_POS;
                mtx_stack.root_parent_mtx.m[row][2] =
                    actor->transform_mtx.m[row][2] * RENDER_MESH_WORLD_TO_FIXED_POS;
                mtx_stack.root_parent_mtx.m[row][3] =
                    (row == 3) ? RENDER_MESH_WORLD_TO_FIXED_POS : 0.0f;
            }

            perf->active = 0U;
            perf->start_count = (u32)__osGetSR();

            for (bone_idx = 0; bone_idx < bone_count; bone_idx++) {
                SwarmOffsetTable *bone_entry = SwarmOffsetTable_GetEntry(bone_table, bone_idx);
                const RenderMeshBoneMeta *bone_meta = SwarmOffsetTable_GetEntry(bone_entry, 1);
                Matrix4f *parent_mtx = (bone_meta->parent_idx_64 < 0)
                    ? &mtx_stack.root_parent_mtx
                    : &mtx_stack.bone_mtx[bone_meta->parent_idx_64];
                Vec3f primary_pos;
                Vec3f blend_pos;
                Vec3f blended_pos;
                Quat4f primary_quat;
                Quat4f blend_quat;
                Quat4f blended_quat;
                Matrix4f local_mtx;
                Matrix4f *bone_mtx = &mtx_stack.bone_mtx[bone_idx];

                RenderMesh_EvalChannelPose(
                    &anim_ctx.primary,
                    bone_idx,
                    anim_ctx.use_slerp,
                    &primary_pos,
                    &primary_quat
                );

                if (anim_ctx.has_blend_channel != 0) {
                    f32 blend_alpha = actor->blend_alpha_110;

                    RenderMesh_EvalChannelPose(
                        &anim_ctx.blend,
                        bone_idx,
                        anim_ctx.use_slerp,
                        &blend_pos,
                        &blend_quat
                    );
                    blended_pos.x = blend_pos.x + (blend_alpha * (primary_pos.x - blend_pos.x));
                    blended_pos.y = blend_pos.y + (blend_alpha * (primary_pos.y - blend_pos.y));
                    blended_pos.z = blend_pos.z + (blend_alpha * (primary_pos.z - blend_pos.z));
                    CoreCtx_Update_0029(&blended_quat, blend_alpha, &blend_quat, &primary_quat);
                } else {
                    blended_pos = primary_pos;
                    blended_quat = primary_quat;
                }

                if (anim_ctx.lock_root_xy != 0) {
                    anim_ctx.lock_root_xy = 0;
                    blended_pos.x = 0.0f;
                    blended_pos.y = 0.0f;
                }

                RenderMesh_QuatPosToMatrix(&blended_quat, &blended_pos, &local_mtx);

                if (actor->bone_mtx_cb != NULL) {
                    actor->bone_mtx_cb(&local_mtx, &anim_ctx);
                }

                CoreCtx_Calc_0023(bone_mtx, &local_mtx, parent_mtx);
                RenderMesh_ApplyChainTwist(actor, bone_idx, bone_mtx);

                if ((actor->status_flags & RENDER_MESH_FLAG_WOBBLE) != 0U) {
                    RenderMesh_Update_0031(
                        (s32)(uintptr_t)actor_raw,
                        (s32)bone_meta->flags_65,
                        (s32)(uintptr_t)bone_mtx
                    );
                }

                RenderMesh_PackAffineFixedMtx(bone_mtx, &fixed_mtx_out[bone_idx]);
            }

            RenderMesh_UpdatePerfStats();

            if (anim_ctx.has_blend_channel != 0) {
                RenderMesh_Update_0013(&actor->blend_slot_f8);
            }
            RenderMesh_Update_0013(&actor->anim_slot_e4);

            RenderMesh_UpdateRootHeight(actor, &mtx_stack.bone_mtx[0], actor_kind);

            if (actor->attach_fx_mask_2a4 != 0) {
                SwarmOffsetTable *anim_info = (SwarmOffsetTable *)(uintptr_t)(u32)anim_info_raw;
                const RenderMeshAnimInfoCount *group_hdr = SwarmOffsetTable_GetEntry(anim_info, 2);
                SwarmOffsetTable *fx_groups = SwarmOffsetTable_GetEntry(anim_info, 4);
                s32 group_count = group_hdr->count;
                s32 group_idx;

                for (group_idx = 0; group_idx < group_count; group_idx++) {
                    if ((actor->chain_state.group_mask_0c & (1U << (u32)group_idx)) != 0U) {
                        RenderMeshFxGroupEntry *fx_entry = SwarmOffsetTable_GetEntry(fx_groups, group_idx);

                        if (fx_entry->fx_count != 0) {
                            ActorFx_Update_0077(
                                fx_entry->fx_data,
                                fx_entry->fx_count,
                                mtx_stack.bone_mtx,
                                actor_raw,
                                SwarmOffsetTable_GetEntry(anim_info, 3)
                            );
                        }
                    }
                }
            }

            if (actor->emit_fx_flag_11b != 0U) {
                RenderFx_Update_0015(
                    &gRenderState_0107,
                    (s32)(uintptr_t)actor_raw,
                    (s32)(uintptr_t)mtx_stack.bone_mtx
                );
            }

            if ((actor->status_flags & RENDER_MESH_FLAG_SHADOW_INIT) == 0U) {
                RenderMesh_UpdateActorLighting(actor, actor_kind);
            }

            updated = 1;
            actor->status_flags |= RENDER_MESH_FLAG_SKIP_CULL;
        }

        Boot_Update_0015(0, anim_handle);
    }

    if (updated == 0) {
        actor->mtx_addr = 0;
    }
    return updated;
}
