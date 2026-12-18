/* Particle quad billboard renderer, vertex ring allocator, ribbon trail pools, and timer/overlay updaters. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/particle_quad_billboard.h"

#include <string.h>

#define RENDER_FX_MESH_SCALE_DEFAULT 1.5258788721439487e-07f
#define RENDER_FX_MESH_SCALE_BASE    0.009999999776482582f
#define RENDER_FX_MESH_SCALE_ALT     0.29257142543792725f
#define RENDER_FX_ALPHA_MAX          255.0f
#define RENDER_FX_QUAD_OFFSET_SCALE  2.047999858856201f
#define RENDER_FX_QUAD_SIZE_SCALE    6.144000053405762f
#define RENDER_FX_HALF_PI_BITS       0x3FC90FDC

#define RENDER_FX_GBI_VTX_QUAD       0x01004008U
#define RENDER_FX_GBI_TRI2_QUAD      0x06000204U
#define RENDER_FX_GBI_TRI2_INDICES   0x00040600U
#define RENDER_FX_GBI_MTX_LOAD       0xDA380003U
#define RENDER_FX_GBI_DL             0xDE000000U
#define RENDER_FX_GBI_SETOTHERMODE_H 0xE3000A01U
#define RENDER_FX_GBI_LOADSYNC       0xE6000000U
#define RENDER_FX_GBI_PIPESYNC       0xE7000000U
#define RENDER_FX_GBI_SETTILESIZE    0xF2000000U
#define RENDER_FX_GBI_LOADBLOCK      0xF3000000U
#define RENDER_FX_GBI_SETTILE_LOAD   0xF5900000U
#define RENDER_FX_GBI_SETTILE_DRAW   0xF5880400U
#define RENDER_FX_GBI_SETPRIMCOLOR   0xFA000000U
#define RENDER_FX_GBI_SETTIMG        0xFD900000U

static void RenderFx_EmitGbiCmd(u32 w0, u32 w1) {
    RenderFxGbiCmd *cmd = (RenderFxGbiCmd *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static f32 RenderFx_FloatFromBits(s32 bits) {
    f32 value = 0.0f;

    memcpy(&value, &bits, sizeof(value));
    return value;
}

void RenderFx_Update_0009(void *ctx_raw) {
    RenderFxContext *ctx = ctx_raw;
    void *bounds_raw = gWorldState_0077;
    const BBox3f *world_bounds = bounds_raw;
    s32 list_idx;

    if (ctx->free_quad_list.count == RENDER_FX_QUAD_POOL_CAPACITY) {
        return;
    }

    RenderFx_EmitGbiCmd(RENDER_FX_GBI_PIPESYNC, 0U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_SETOTHERMODE_H, 0x00100000U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_SETTIMG, (u32)(uintptr_t)kBootTable_0009);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_SETTILE_LOAD, 0x07080200U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_LOADSYNC, 0U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_LOADBLOCK, 0x0707F400U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_PIPESYNC, 0U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_SETTILE_DRAW, 0x00080200U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_SETTILESIZE, 0x0003C03CU);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_SETPRIMCOLOR, 0xFFFFFFC8U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_DL, (u32)(uintptr_t)kRenderTable_0007);

    for (list_idx = 0; list_idx < RENDER_FX_QUAD_LIST_COUNT; list_idx++) {
        SwarmListHeader *quad_list = &ctx->quad_lists[list_idx];
        RenderFxQuadNode *node = (RenderFxQuadNode *)(uintptr_t)quad_list->head;

        while (node != NULL) {
            RenderFxQuadNode *next = node->next;
            f32 pos_x = (f32)node->mtx.tx;
            f32 pos_y = (f32)node->mtx.ty;
            f32 pos_z = (f32)node->mtx.tz;
            s32 in_bounds = (pos_x < world_bounds->max.x) &&
                            (pos_y < world_bounds->max.y) &&
                            (pos_z < world_bounds->max.z) &&
                            (world_bounds->min.x <= pos_x) &&
                            (world_bounds->min.y <= pos_y) &&
                            (world_bounds->min.z <= pos_z);

            if (in_bounds != 0) {
                RenderFx_EmitGbiCmd(RENDER_FX_GBI_MTX_LOAD, (u32)(uintptr_t)&node->mtx);
                RenderFx_EmitGbiCmd(RENDER_FX_GBI_VTX_QUAD, (u32)(uintptr_t)gRenderState_0116);
                RenderFx_EmitGbiCmd(RENDER_FX_GBI_TRI2_QUAD, RENDER_FX_GBI_TRI2_INDICES);
            } else {
                ListHead_Remove(quad_list, node);
                CoreList_Get_0002(&ctx->free_quad_list, (s32)(uintptr_t)node);
            }

            node = next;
        }
    }

    SwarmGlobals_ClearIndices();
    Boot_Step_0061();
}

void RenderFx_Update_0010(void *ctx_raw) {
    void *spawn_lock_raw = kRenderTable_0006;
    u32 *quad_spawn_lock = spawn_lock_raw;
    void *world_gate_raw = gWorldState_0098;
    const RenderFxWorldGate *world_gate = world_gate_raw;

    *quad_spawn_lock = 0U;
    if (world_gate->disabled == 0) {
        RenderFx_Update_0023(ctx_raw);
        RenderFx_Update_0024(ctx_raw);
    }
}

s32 RenderFx_Get_0011(void *ctx_raw, s32 vtx_count) {
    RenderFxContext *ctx = ctx_raw;

    if (ctx->vtx_remaining >= vtx_count) {
        s32 alloc_addr = (s32)ctx->vtx_cursor;

        ctx->vtx_remaining -= vtx_count;
        ctx->vtx_cursor += (u32)(vtx_count * (s32)sizeof(RenderFxVtx));
        return alloc_addr;
    }

    return 0;
}

void RenderFx_Get_0012(void *ctx_raw) {
    RenderFxContext *ctx = ctx_raw;
    void *frame_idx_raw = kBootTable_0027;
    const u32 *frame_idx = frame_idx_raw;

    ctx->vtx_remaining = RENDER_FX_VTX_RING_CAPACITY;
    ctx->vtx_cursor = (u32)(uintptr_t)ctx->vtx_buffers[*frame_idx];
}

s32 RenderFx_Update_0013(s32 ctx_addr, s32 trail_addr) {
    RenderFxContext *ctx = (RenderFxContext *)(uintptr_t)(u32)ctx_addr;
    RenderFxTrail *trail = (RenderFxTrail *)(uintptr_t)(u32)trail_addr;
    RenderFxTrailNode *node = ctx->trail_node_pool.head;

    if (node != NULL) {
        ActorFx_Get_0069(&ctx->trail_node_pool, node);
        ActorFx_Get_0068(&trail->nodes, node);
    }

    return (s32)(uintptr_t)node;
}

void RenderFx_Update_0014(s32 ctx_addr, void *trail_raw, void *node_raw) {
    RenderFxContext *ctx = (RenderFxContext *)(uintptr_t)(u32)ctx_addr;
    RenderFxTrail *trail = trail_raw;
    RenderFxTrailNode *node = node_raw;

    trail->total_length -= node->segment_len;
    ActorFx_Get_0069(&trail->nodes, node);
    ActorFx_Get_0068(&ctx->trail_node_pool, node);
}

void RenderFx_Update_0015(void *ctx_raw, s32 owner_addr, s32 mtx_array_addr) {
    RenderFxContext *ctx = ctx_raw;
    Matrix4f *bone_matrices = (Matrix4f *)(uintptr_t)(u32)mtx_array_addr;
    RenderFxTrail *trail = ctx->trail_pool.active_head;

    while (trail != NULL) {
        if (((s32)(uintptr_t)trail->owner == owner_addr) && (trail->life > 0.0f)) {
            Matrix4f world_mtx;

            Math_Calc_0031(&world_mtx, &bone_matrices[trail->config->bone_index]);
            Math_Calc_0037(&world_mtx,
                           RENDER_FX_MESH_SCALE_DEFAULT,
                           RENDER_FX_MESH_SCALE_DEFAULT,
                           RENDER_FX_MESH_SCALE_DEFAULT);
            Math_Calc_0021(&world_mtx);
            RenderDl_Update_0048(ctx, trail, &world_mtx);
        }

        trail = trail->next;
    }
}

void RenderFx_Update_0016(void *ctx_raw, void *owner_raw, s32 fixed_mtx_addr) {
    RenderFxContext *ctx = ctx_raw;
    const RenderFxOwner *owner = owner_raw;
    RenderFxFixedMtx *fixed_mtx = (RenderFxFixedMtx *)(uintptr_t)(u32)fixed_mtx_addr;
    RenderFxTrail *trail = ctx->trail_pool.active_head;

    while (trail != NULL) {
        if ((trail->owner == owner_raw) && (trail->life > 0.0f)) {
            Matrix4f world_mtx;
            f32 scale = (owner->desc_100->use_alt_scale != 0)
                            ? RENDER_FX_MESH_SCALE_ALT
                            : RENDER_FX_MESH_SCALE_BASE;

            CoreCtx_Calc_0028(&world_mtx, fixed_mtx);
            Math_Calc_0037(&world_mtx, scale, scale, scale);
            Math_Calc_0021(&world_mtx);
            RenderDl_Update_0048(ctx, trail, &world_mtx);
        }

        trail = trail->next;
    }
}

void RenderFx_Calc_0017(void *blend_raw, s32 mode) {
    RenderFxScreenBlend *blend = blend_raw;

    blend->mode_00 = mode;
    blend->state = 0;
    blend->value_0c = 0;
    blend->value_10 = 0;
    blend->intensity = 0.0f;
    blend->color.x = 0.0f;
    blend->color.y = 0.0f;
    blend->color.z = 0.0f;
    blend->alpha = RENDER_FX_ALPHA_MAX;
}

void RenderFx_Step_0018(void *blend_raw, s32 step_val) {
    RenderFxScreenBlend *blend = blend_raw;

    blend->state = 0;
    blend->value_0c = step_val;
    blend->value_10 = step_val;
}

void RenderFx_Calc_0019(void *blend_raw) {
    const RenderFxScreenBlend *blend = blend_raw;
    void *fog_color_raw = kBootTable_0018;
    RenderFxFogColorState *fog_color = fog_color_raw;
    void *fog_params_raw = kBootTable_0020;
    RenderFxFogParams *fog_params = fog_params_raw;

    if (blend->intensity != 0.0f) {
        fog_color->color = blend->color;
    } else {
        fog_color->color.x = 0.0f;
        fog_color->color.y = 0.0f;
        fog_color->color.z = 0.0f;
    }

    fog_params->intensity = blend->intensity;
    fog_params->alpha = blend->alpha;
}

void RenderFx_Update_0020(void *ctx_raw, s32 callback_addr, s32 user_data, s32 tick_count, f32 interval) {
    RenderFxContext *ctx = ctx_raw;
    s32 node_addr = ActorFx_Get_0071((s32)(uintptr_t)&ctx->timer_pool);

    if (node_addr != 0) {
        RenderFxTimerNode *node = (RenderFxTimerNode *)(uintptr_t)(u32)node_addr;

        node->callback = (RenderFxTimerFn)(uintptr_t)(u32)callback_addr;
        node->user_data = user_data;
        node->timer = 0.0f;
        node->remaining_ticks = tick_count;
        node->interval = interval;
    }
}

s32 RenderFx_Update_0021(
    void *ctx_raw,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 dir_x_bits,
    s32 dir_y_bits,
    s32 dir_z_bits,
    s32 list_idx,
    s32 tag
) {
    RenderFxContext *ctx = ctx_raw;
    void *spawn_lock_raw = kRenderTable_0006;
    u32 *quad_spawn_lock = spawn_lock_raw;
    Vec3f pos;
    Vec3f dir;
    Quat4f orient_quat;
    Matrix4f quad_mtx;
    RenderFxQuadNode *node = NULL;

    pos.x = RenderFx_FloatFromBits(pos_x_bits);
    pos.y = RenderFx_FloatFromBits(pos_y_bits);
    pos.z = RenderFx_FloatFromBits(pos_z_bits);
    dir.x = RenderFx_FloatFromBits(dir_x_bits);
    dir.y = RenderFx_FloatFromBits(dir_y_bits);
    dir.z = RenderFx_FloatFromBits(dir_z_bits);

    Math_Update_0004(&orient_quat, &dir);

    if (*quad_spawn_lock == 0U) {
        SwarmListHeader *target_list = &ctx->quad_lists[list_idx];
        SwarmListHeader *src_list;

        *quad_spawn_lock = 1U;
        if (ctx->free_quad_list.head != 0U) {
            src_list = &ctx->free_quad_list;
        } else {
            src_list = target_list;
        }

        node = (RenderFxQuadNode *)(uintptr_t)src_list->head;
        if (node != NULL) {
            ListHead_Remove(src_list, node);
            CoreList_Get_0002(target_list, (s32)(uintptr_t)node);

            node->tag = tag;
            Math_Calc_0054(&orient_quat, &quad_mtx);
            Math_Update_0042(&quad_mtx, RENDER_FX_HALF_PI_BITS);
            Math_Update_0011(&dir);
            Math_Calc_0008(&dir, &dir, RENDER_FX_QUAD_OFFSET_SCALE);
            Math_Calc_0006(&pos, &pos, &dir);
            Math_Calc_0036(&quad_mtx, pos.x, pos.y, pos.z);
            Math_Calc_0037(&quad_mtx, RENDER_FX_QUAD_SIZE_SCALE, 1.0f, RENDER_FX_QUAD_SIZE_SCALE);
            CoreCtx_Calc_0026(&quad_mtx, &node->mtx);
        }
    }

    return (s32)(uintptr_t)node;
}

void RenderFx_Update_0022(void *ctx_raw, s32 tag) {
    RenderFxContext *ctx = ctx_raw;
    s32 list_idx;

    if (ctx->free_quad_list.count == RENDER_FX_QUAD_POOL_CAPACITY) {
        return;
    }

    for (list_idx = 0; list_idx < RENDER_FX_QUAD_LIST_COUNT; list_idx++) {
        SwarmListHeader *quad_list = &ctx->quad_lists[list_idx];
        RenderFxQuadNode *node = (RenderFxQuadNode *)(uintptr_t)quad_list->head;

        while (node != NULL) {
            RenderFxQuadNode *next = node->next;

            if (node->tag == tag) {
                ListHead_Remove(quad_list, node);
                CoreList_Get_0002(&ctx->free_quad_list, (s32)(uintptr_t)node);
            }

            node = next;
        }
    }
}

void RenderFx_Update_0023(void *ctx_raw) {
    RenderFxContext *ctx = ctx_raw;
    RenderFxTrail *trail = ctx->trail_pool.active_head;

    while (trail != NULL) {
        RenderFxTrail *next = trail->next;

        if (RenderDl_Update_0051((s32)(uintptr_t)ctx, trail) == 0) {
            RenderFxOwner *owner = trail->owner;

            if (owner != NULL) {
                if (((trail->flags & RENDER_FX_TRAIL_FLAG_REF_A) != 0U) && (owner->ref_count_11b != 0U)) {
                    owner->ref_count_11b--;
                }
                if (((trail->flags & RENDER_FX_TRAIL_FLAG_REF_B) != 0U) && (owner->ref_count_1bd != 0U)) {
                    owner->ref_count_1bd--;
                }
            }

            trail->owner = NULL;
            if (trail->life < trail->config->min_life) {
                trail->life = trail->config->min_life;
            }
            ActorFx_Get_0072(&ctx->trail_pool, trail);
        }

        trail = next;
    }
}

void RenderFx_Update_0024(void *ctx_raw) {
    RenderFxContext *ctx = ctx_raw;
    void *timing_raw = kCameraTable_0008;
    const RenderFxFrameTiming *timing = timing_raw;
    RenderFxTimerNode *node = ctx->timer_pool.active_head;

    while (node != NULL) {
        RenderFxTimerNode *next = node->next;
        f32 remaining_time = node->timer - timing->frame_step;

        node->timer = remaining_time;
        if (remaining_time <= 0.0f) {
            f32 next_time = remaining_time + node->interval;

            node->timer = (next_time < 0.0f) ? 0.0f : next_time;
            node->callback(node);
            node->remaining_ticks--;
            if (node->remaining_ticks <= 0) {
                ActorFx_Get_0072(&ctx->timer_pool, node);
            }
        }

        node = next;
    }
}
