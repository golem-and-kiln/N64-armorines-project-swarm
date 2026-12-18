/* World actor animation root motion, lit-vertex render callback, bone track sampling, matrix packing, and actor persistence bitfields. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/grid_actor_anim_bitfields.h"

/* Converts an S15.16 float entry to its packed 32-bit fixed-point bit representation. */
static u32 WorldGrid_FloatToFixedBits(f32 val) {
    if (val >= WORLD_GRID_U32_HIGH_BIT_F32) {
        return (u32)(s32)(val - WORLD_GRID_U32_HIGH_BIT_F32) | 0x80000000U;
    }
    return (u32)(s32)val;
}

/* Resolves an actor pointer's index within the static scene actor array, or -1 if dynamic/out of range. */
static s32 WorldGrid_FindSceneActorIndex(const WorldGridScene *scene, const WorldGridActor *actor) {
    if ((actor->status_flags & WORLD_GRID_ACTOR_FLAG_DYNAMIC) == 0U) {
        const WorldGridActor *base = scene->actors;

        if ((scene->actor_count > 0) &&
            (actor >= base) &&
            (actor <= &base[scene->actor_count - 1])) {
            return (s32)(actor - base);
        }
    }
    return -1;
}

/* Looks up the current level's actor persistence bitfield in the scene save offset table. */
static u8 *WorldGrid_GetSceneBitfield(const WorldGridScene *scene) {
    SwarmOffsetTable *level_list = SwarmOffsetTable_GetEntry(scene->save_data_root, 0);
    SwarmOffsetTable *level_entry = SwarmOffsetTable_GetEntry(level_list, scene->level_slot_idx);
    SwarmOffsetTable *state_block = SwarmOffsetTable_GetEntry(level_entry, 0);

    (void)SwarmOffsetTable_GetEntry(state_block, 0);
    (void)SwarmOffsetTable_GetEntrySize(state_block, 1);
    return SwarmOffsetTable_GetEntry(state_block, 1);
}

/* Stub callback returning zero. */
s32 WorldGrid_Stub_0001(void) {
    return 0;
}

/* Applies horizontal root-motion displacement between frame 0 and current anim time to an actor. */
void WorldGrid_Update_0002(void *actor_raw, void *anim_param_raw) {
    WorldGridActor *actor = actor_raw;
    const WorldGridAnimParam *anim_param = anim_param_raw;
    Vec3f start_pos;
    Vec3f end_pos;
    Vec3f local_delta;
    Vec3f rotated_delta;
    Vec3f target_pos;
    Matrix4f rot_mtx;
    s32 yaw_bits;

    WorldObj_Update_0027(anim_param_raw, 0, 0.0f, &start_pos);
    WorldObj_Update_0027(anim_param_raw, 0, anim_param->time, &end_pos);

    local_delta.x = end_pos.x - start_pos.x;
    local_delta.y = 0.0f;
    local_delta.z = end_pos.y - start_pos.y;

    memcpy(&yaw_bits, &actor->yaw, sizeof(yaw_bits));
    Math_Update_0040(&rot_mtx, yaw_bits);
    Math_Calc_0022(&rot_mtx, &local_delta, &rotated_delta);

    target_pos.x = actor->pos.x + (rotated_delta.x * actor->scale.x);
    target_pos.y = actor->pos.y;
    target_pos.z = actor->pos.z + (rotated_delta.z * actor->scale.z);

    AnimPose_Update_0171(
        actor_raw,
        target_pos.x,
        target_pos.y,
        target_pos.z,
        &actor->pos,
        &actor->tri_10,
        0,
        0
    );
}

/* Submits an actor with cached lit vertices and optional shadow pass during pose rendering. */
void WorldGrid_Update_0003(void *actor_raw, void *pose_raw, void *event_desc_raw) {
    WorldGridActor *actor = actor_raw;
    WorldGridEventDesc *event_desc = event_desc_raw;

    event_desc->group_idx = (s32)actor->desc->primary_group;
    event_desc->shadow_group_idx = (s32)actor->desc->primary_frame;
    actor->group_mask_15c = 1U << (u32)event_desc->group_idx;

    if (event_desc->render_flag != 0) {
        RenderMesh_Update_0035(actor_raw, pose_raw, event_desc_raw);
    }

    if (event_desc->ctx_flag != 0) {
        void *key_base_raw = kWorldTable_0005;
        const WorldGridWordSlot *key_base = key_base_raw;
        void *build_cb_raw = RenderMesh_Update_0038;
        s32 handle_addr = Boot_Update_0004(
            0,
            (s32)(actor->tick_id_2a8 | key_base->value),
            (s32)(uintptr_t)event_desc->model_handle,
            0,
            0,
            actor_raw,
            build_cb_raw,
            "lit vertices",
            1
        );
        WorldGridLitVtxHandle *lit_handle = (WorldGridLitVtxHandle *)(uintptr_t)(u32)handle_addr;

        if (lit_handle != NULL) {
            WorldGridLitVtxBlock *block;
            void *vtx_override_ptr;

            Boot_Update_0020(NULL, lit_handle);
            block = lit_handle->block;
            if (block->mode == WORLD_GRID_LIT_VTX_MODE_SPLIT) {
                void *block_raw = block;
                u8 *block_bytes = block_raw;
                void *light_data_ptr = &block_bytes[block->light_offset];

                vtx_override_ptr = &block_bytes[block->vtx_table_offset];
                WorldObj_Update_0018(vtx_override_ptr, light_data_ptr);
            } else {
                vtx_override_ptr = &block->light_offset;
            }

            CoreCtx_Update_0015(
                event_desc->model_handle,
                actor->mtx_addr,
                1,
                0,
                (s32)(uintptr_t)vtx_override_ptr,
                event_desc->group_idx,
                (s32)actor->anim_state_161
            );
            Boot_Update_0015(0, lit_handle);
        }
    }
}

/* Resolves an actor's handler table entry by actor kind, special-casing primary/secondary player slots. */
s32 WorldGrid_Get_0004(s32 actor_addr) {
    WorldGridActor *actor = (WorldGridActor *)(uintptr_t)(u32)actor_addr;
    void *actor_raw = actor;
    u32 actor_kind = (u32)actor->desc->actor_kind;
    void *table_raw = kRenderTable_0001;
    const WorldGridPtrTable *handler_table = table_raw;

    if (actor_kind >= WORLD_GRID_ACTOR_KIND_LIMIT) {
        return 0;
    }

    if (actor_kind == WORLD_GRID_ACTOR_KIND_PLAYER) {
        void *render_state_raw = gRenderState_0108;
        const WorldGridRenderState *render_state = render_state_raw;
        s32 slot_count = render_state->player_slot_count;

        if (slot_count > 0) {
            WorldGridPlayerSlot *slots =
                (WorldGridPlayerSlot *)(uintptr_t)render_state->player_slots_addr;
            s32 slot_idx;

            for (slot_idx = 0; slot_idx < slot_count; slot_idx++) {
                void *primary_ptr = &slots[slot_idx];
                void *secondary_ptr = slots[slot_idx].secondary_actor;

                if (primary_ptr == actor_raw) {
                    return 0;
                }
                if (secondary_ptr == actor_raw) {
                    return (s32)(uintptr_t)kRenderTable_0016;
                }
            }
        }
    }

    return handler_table->entries[actor_kind];
}

/* Rotates a transform matrix around its translation pivot using a curve-weighted bend angle. */
void WorldGrid_Update_0005(
    void *unused_ctx,
    void *bend_state_raw,
    void *mtx_raw,
    s32 part_id,
    s32 bend_mode
) {
    WorldGridBendState *bend_state = bend_state_raw;
    Matrix4f *mtx = mtx_raw;

    (void)unused_ctx;
    if (part_id != 0) {
        Vec3f pivot_pos;
        Vec3f rot_axis;
        Matrix4f work_mtx;
        Matrix4f rot_mtx;
        void *curve_raw = kRenderTable_0002;
        const WorldGridCurveTable *curve_table = curve_raw;
        s32 curve_idx = WORLD_GRID_BEND_CURVE_MAX_STEP - (s32)bend_state->step_index;
        f32 base_angle;
        f32 bend_angle;
        s32 angle_bits;

        pivot_pos.x = mtx->m[3][0];
        pivot_pos.y = mtx->m[3][1];
        pivot_pos.z = mtx->m[3][2];
        rot_axis = bend_state->rot_axis;

        base_angle = (f32)((f64)curve_table->values[curve_idx] * WORLD_GRID_BEND_BASE_SCALE);
        if (bend_mode == WORLD_GRID_BEND_MODE_REVERSE) {
            bend_angle = (f32)((f64)base_angle * WORLD_GRID_BEND_REVERSE_SCALE);
        } else {
            bend_angle = base_angle * (f32)bend_mode;
        }

        Math_Calc_0031(&work_mtx, mtx);
        Math_Calc_0008(&pivot_pos, &pivot_pos, -1.0f);
        Math_Calc_0036(&work_mtx, pivot_pos.x, pivot_pos.y, pivot_pos.z);

        memcpy(&angle_bits, &bend_angle, sizeof(angle_bits));
        Math_Update_0029(&rot_mtx, angle_bits, rot_axis.x, rot_axis.y, rot_axis.z);
        CoreCtx_Calc_0023(mtx, &work_mtx, &rot_mtx);

        Math_Calc_0008(&pivot_pos, &pivot_pos, -1.0f);
        Math_Calc_0036(mtx, pivot_pos.x, pivot_pos.y, pivot_pos.z);

        if ((s32)bend_state->target_part == part_id) {
            bend_state->step_index = (s8)((u8)bend_state->step_index - 1U);
        }
    }
}

/* Linearly interpolates two 3D vectors: out = from + factor * (to - from). */
void WorldGrid_Calc_0006(void *out_raw, f32 factor, void *from_raw, void *to_raw) {
    Vec3f *out = out_raw;
    const Vec3f *from = from_raw;
    const Vec3f *to = to_raw;

    out->x = from->x + (factor * (to->x - from->x));
    out->y = from->y + (factor * (to->y - from->y));
    out->z = from->z + (factor * (to->z - from->z));
}

/* Linearly interpolates two 4D vectors/quaternions: out = from + factor * (to - from). */
void WorldGrid_Calc_0007(void *out_raw, f32 factor, void *from_raw, void *to_raw) {
    Quat4f *out = out_raw;
    const Quat4f *from = from_raw;
    const Quat4f *to = to_raw;

    out->x = from->x + (factor * (to->x - from->x));
    out->y = from->y + (factor * (to->y - from->y));
    out->z = from->z + (factor * (to->z - from->z));
    out->w = from->w + (factor * (to->w - from->w));
}

/* Samples and linearly interpolates a bone's translation vector (or copies its rest pose). */
void WorldGrid_Update_0008(void *sampler_raw, s32 bone_idx, void *out_pos_raw) {
    const WorldGridAnimSampler *sampler = sampler_raw;
    Vec3f *out_pos = out_pos_raw;
    s16 track_idx = sampler->track_map[bone_idx].pos_track_idx;

    if (track_idx == WORLD_GRID_TRACK_NONE) {
        *out_pos = sampler->rest_poses[bone_idx].pos;
        return;
    }

    {
        const f32 *track_floats = SwarmOffsetTable_GetEntry(sampler->pos_tracks, (s32)track_idx);
        const f32 *frame_a = &track_floats[sampler->pos_frame_a_word];
        const f32 *frame_b = &track_floats[sampler->pos_frame_b_word];
        f32 blend = sampler->blend_factor;

        out_pos->x = frame_a[0] + (blend * (frame_b[0] - frame_a[0]));
        out_pos->y = frame_a[1] + (blend * (frame_b[1] - frame_a[1]));
        out_pos->z = frame_a[2] + (blend * (frame_b[2] - frame_a[2]));
    }
}

/* Samples and linearly interpolates a bone's rotation quaternion (or dequantizes its rest pose). */
void WorldGrid_Update_0009(void *sampler_raw, s32 bone_idx, void *out_rot_raw) {
    const WorldGridAnimSampler *sampler = sampler_raw;
    Quat4f *out_rot = out_rot_raw;
    s16 track_idx = sampler->track_map[bone_idx].rot_track_idx;

    if (track_idx == WORLD_GRID_TRACK_NONE) {
        const WorldGridRestPose *rest = &sampler->rest_poses[bone_idx];

        out_rot->x = (f32)rest->rot_x * WORLD_GRID_S16_NORM_SCALE;
        out_rot->y = (f32)rest->rot_y * WORLD_GRID_S16_NORM_SCALE;
        out_rot->z = (f32)rest->rot_z * WORLD_GRID_S16_NORM_SCALE;
        out_rot->w = (f32)rest->rot_w * WORLD_GRID_S16_NORM_SCALE;
        return;
    }

    {
        const f32 *track_floats = SwarmOffsetTable_GetEntry(sampler->rot_tracks, (s32)track_idx);
        const f32 *frame_a = &track_floats[sampler->rot_frame_a_word];
        const f32 *frame_b = &track_floats[sampler->rot_frame_b_word];
        f32 blend = sampler->blend_factor;

        out_rot->x = frame_a[0] + (blend * (frame_b[0] - frame_a[0]));
        out_rot->y = frame_a[1] + (blend * (frame_b[1] - frame_a[1]));
        out_rot->z = frame_a[2] + (blend * (frame_b[2] - frame_a[2]));
        out_rot->w = frame_a[3] + (blend * (frame_b[3] - frame_a[3]));
    }
}

/* Samples and spherically interpolates a bone's rotation quaternion (or dequantizes its rest pose). */
void WorldGrid_Update_0010(void *sampler_raw, s32 bone_idx, void *out_rot_raw) {
    const WorldGridAnimSampler *sampler = sampler_raw;
    Quat4f *out_rot = out_rot_raw;
    s16 track_idx = sampler->track_map[bone_idx].rot_track_idx;

    if (track_idx == WORLD_GRID_TRACK_NONE) {
        const WorldGridRestPose *rest = &sampler->rest_poses[bone_idx];

        out_rot->x = (f32)rest->rot_x * WORLD_GRID_S16_NORM_SCALE;
        out_rot->y = (f32)rest->rot_y * WORLD_GRID_S16_NORM_SCALE;
        out_rot->z = (f32)rest->rot_z * WORLD_GRID_S16_NORM_SCALE;
        out_rot->w = (f32)rest->rot_w * WORLD_GRID_S16_NORM_SCALE;
        return;
    }

    {
        f32 *track_floats = SwarmOffsetTable_GetEntry(sampler->rot_tracks, (s32)track_idx);

        CoreCtx_Update_0029(
            out_rot_raw,
            sampler->blend_factor,
            &track_floats[sampler->rot_frame_a_word],
            &track_floats[sampler->rot_frame_b_word]
        );
    }
}

/* Packs a pre-scaled affine 4x4 float matrix into an N64 RSP S15.16 fixed-point matrix. */
void WorldGrid_Calc_0011(void *src_mtx_raw, void *dst_mtx_raw) {
    const Matrix4f *src_mtx = src_mtx_raw;
    WorldGridFixedMtx *dst_mtx = dst_mtx_raw;
    s32 row;

    for (row = 0; row < 4; row++) {
        u32 col0 = WorldGrid_FloatToFixedBits(src_mtx->m[row][0]);
        u32 col1 = WorldGrid_FloatToFixedBits(src_mtx->m[row][1]);
        u32 col2 = WorldGrid_FloatToFixedBits(src_mtx->m[row][2]);
        u32 col3_int = (row == 3) ? 1U : 0U;
        s32 pair_idx = row * 2;

        dst_mtx->int_part[pair_idx] = (col0 & 0xFFFF0000U) | (col1 >> 16);
        dst_mtx->frac_part[pair_idx] = (col0 << 16) | (col1 & 0xFFFFU);
        dst_mtx->int_part[pair_idx + 1] = (col2 & 0xFFFF0000U) | col3_int;
        dst_mtx->frac_part[pair_idx + 1] = col2 << 16;
    }
}

/* Builds a 4x4 rotation-and-translation matrix from a quaternion and position vector. */
void WorldGrid_Calc_0012(void *out_mtx_raw, void *quat_raw, void *pos_raw) {
    Matrix4f *out_mtx = out_mtx_raw;
    const Quat4f *quat = quat_raw;
    const Vec3f *pos = pos_raw;
    f32 qx = quat->x;
    f32 qy = quat->y;
    f32 qz = quat->z;
    f32 qw = quat->w;
    f32 xx = qx * qx;
    f32 yy = qy * qy;
    f32 zz = qz * qz;
    f32 ww = qw * qw;
    f32 two_x = 2.0f * qx;
    f32 two_y = 2.0f * qy;
    f32 two_w = 2.0f * qw;
    f32 xy2 = two_x * qy;
    f32 xz2 = two_x * qz;
    f32 yz2 = two_y * qz;
    f32 wx2 = two_w * qx;
    f32 wy2 = two_w * qy;
    f32 wz2 = two_w * qz;
    f32 ww_minus_xx = ww - xx;

    out_mtx->m[0][0] = ((ww + xx) - yy) - zz;
    out_mtx->m[0][1] = xy2 + wz2;
    out_mtx->m[0][2] = xz2 - wy2;
    out_mtx->m[0][3] = 0.0f;

    out_mtx->m[1][0] = xy2 - wz2;
    out_mtx->m[1][1] = (ww_minus_xx + yy) - zz;
    out_mtx->m[1][2] = yz2 + wx2;
    out_mtx->m[1][3] = 0.0f;

    out_mtx->m[2][0] = xz2 + wy2;
    out_mtx->m[2][1] = yz2 - wx2;
    out_mtx->m[2][2] = (ww_minus_xx - yy) + zz;
    out_mtx->m[2][3] = 0.0f;

    out_mtx->m[3][0] = pos->x;
    out_mtx->m[3][1] = pos->y;
    out_mtx->m[3][2] = pos->z;
    out_mtx->m[3][3] = 1.0f;
}

/* Sets or clears an actor's persistent state bit in the current level's save bitfield. */
void WorldGrid_Update_0013(void *scene_raw, void *actor_raw, u32 flag_value) {
    const WorldGridScene *scene = scene_raw;
    const WorldGridActor *actor = actor_raw;
    s32 actor_idx = WorldGrid_FindSceneActorIndex(scene, actor);

    if ((actor_idx != -1) && (scene->mode != WORLD_GRID_SCENE_MODE_SKIP)) {
        const WorldGridActorDesc *desc = scene->actors[actor_idx].desc;
        u32 filtered_kind = (u32)(desc->actor_kind - WORLD_GRID_DESC_KIND_FILTER_MIN);

        if ((filtered_kind >= WORLD_GRID_DESC_KIND_FILTER_LEN) ||
            ((desc->desc_flags & WORLD_GRID_DESC_FLAG_SKIP_SAVE) == 0U)) {
            u8 *bitfield = WorldGrid_GetSceneBitfield(scene);
            u8 bit_mask = (u8)(1U << (u32)(actor_idx & 7));

            if (flag_value != 0U) {
                bitfield[actor_idx / 8] |= bit_mask;
            } else {
                bitfield[actor_idx / 8] &= (u8)(~bit_mask);
            }
        }
    }
}

/* Queries whether an actor's persistent state bit is set in the current level's save bitfield. */
s32 WorldGrid_Update_0014(void *scene_raw, void *actor_raw) {
    const WorldGridScene *scene = scene_raw;
    const WorldGridActor *actor = actor_raw;
    s32 actor_idx = WorldGrid_FindSceneActorIndex(scene, actor);

    if (actor_idx == -1) {
        return 0;
    }

    {
        const u8 *bitfield = WorldGrid_GetSceneBitfield(scene);
        u8 bit_mask = (u8)(1U << (u32)(actor_idx & 7));

        return ((bitfield[actor_idx / 8] & bit_mask) != 0U) ? 1 : 0;
    }
}
