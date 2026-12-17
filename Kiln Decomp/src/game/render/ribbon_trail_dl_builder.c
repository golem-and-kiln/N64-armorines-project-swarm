/* Textured ribbon/trail display-list builder emitting RDP state, vertices, matrices, and quad strips. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/ribbon_trail_dl_builder.h"

#define RENDER_DL_UV_MODE_ARC_LENGTH 2U
#define RENDER_DL_TRAIL_FLAG_ALT_COLOR 0x02U

#define RENDER_DL_RADIUS_SCALE 3.125f
#define RENDER_DL_TEX_U_BIAS 32.0f

#define RENDER_DL_TEX_FMT_TINT 3U
#define RENDER_DL_COMBINE_STD 0x28
#define RENDER_DL_COMBINE_TINT 0x29
#define RENDER_DL_OTHERMODE_PRESET 0x0D

#define RENDER_DL_RDP_CMD_VTX 0x01000000U
#define RENDER_DL_RDP_CMD_TRI2 0x06000000U
#define RENDER_DL_RDP_CMD_MTX_LOAD 0xDA380003U
#define RENDER_DL_RDP_CMD_PIPESYNC 0xE7000000U
#define RENDER_DL_RDP_CMD_SETPRIMCOLOR 0xFA000000U
#define RENDER_DL_RDP_CMD_SETENVCOLOR 0xFB000000U

static void RenderDl_EmitRdpCmd(u32 w0, u32 w1) {
    RenderDlCommand *cmd = (RenderDlCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static u32 RenderDl_PackRgba(u8 r, u8 g, u8 b, u8 a) {
    return ((u32)r << 24) | ((u32)g << 16) | ((u32)b << 8) | (u32)a;
}

static void RenderDl_UpdateArcFractions(RenderDlTrailInstance *trail, const RenderDlTrailConfig *config) {
    if (config->uv_mode == RENDER_DL_UV_MODE_ARC_LENGTH && trail->total_length > 0.0f) {
        f32 accum_len = 0.0f;
        RenderDlTrailNode *node = trail->head;

        while (node != NULL) {
            node->arc_fraction = accum_len / trail->total_length;
            accum_len += node->segment_len;
            node = node->next;
        }
    }
}

static void RenderDl_InitMeshParams(RenderDlMeshParams *mesh_params,
                                    const RenderDlTrailInstance *trail,
                                    RenderDlTrailConfig *config,
                                    const RenderDlTexInfo *tex_info) {
    mesh_params->ring_profile = config->ring_profile;
    mesh_params->ring_verts = (s32)config->ring_verts;
    mesh_params->color_a = trail->color_primary;
    mesh_params->color_b = ((trail->flags & RENDER_DL_TRAIL_FLAG_ALT_COLOR) != 0U)
                               ? trail->color_secondary
                               : trail->color_primary;
    mesh_params->radius_a = (f32)config->radius_scale_a * RENDER_DL_RADIUS_SCALE;
    mesh_params->radius_b = (f32)config->radius_scale_b * RENDER_DL_RADIUS_SCALE;
    mesh_params->tex_u_scale = ((f32)(1 << (tex_info->header->width_log2 + 5)) * (f32)config->u_repeat) -
                               RENDER_DL_TEX_U_BIAS;
    mesh_params->tex_v_scale = (f32)(1 << (tex_info->header->height_log2 + 5));
    mesh_params->v_step = 1.0f / ((f32)mesh_params->ring_verts - 1.0f);
}

static void RenderDl_SetupCombinerState(const RenderDlTrailConfig *config,
                                        const RenderDlTexHeader *tex_header) {
    RenderDl_EmitRdpCmd(RENDER_DL_RDP_CMD_PIPESYNC, 0U);
    if (tex_header->format < 2U) {
        Boot_Get_0062(RENDER_DL_COMBINE_STD);
    } else if (tex_header->format == RENDER_DL_TEX_FMT_TINT) {
        Boot_Get_0062(RENDER_DL_COMBINE_TINT);
        RenderDl_EmitRdpCmd(RENDER_DL_RDP_CMD_SETENVCOLOR,
                            RenderDl_PackRgba(config->env_r, config->env_g, config->env_b, 0xFFU));
        RenderDl_EmitRdpCmd(RENDER_DL_RDP_CMD_SETPRIMCOLOR,
                            RenderDl_PackRgba(config->prim_r, config->prim_g, config->prim_b, 0xFFU));
    }
    Boot_Get_0063(RENDER_DL_OTHERMODE_PRESET);
}

static void RenderDl_EmitSegmentQuads(u8 ring_verts, u8 close_loop) {
    s32 seg_count = (s32)ring_verts - 1;
    u32 vtx_count_u = (u32)ring_verts;
    s32 seg_idx;

    for (seg_idx = 0; seg_idx < seg_count; seg_idx++) {
        u32 v_curr0 = ((u32)seg_idx * 2U) & 0xFFU;
        u32 v_next0_hi = ((vtx_count_u + (u32)seg_idx) << 9) & 0xFE00U;
        u32 v_next1 = ((vtx_count_u + (u32)seg_idx + 1U) * 2U) & 0xFFU;
        u32 v_curr1 = (((u32)seg_idx + 1U) * 2U) & 0xFFU;
        u32 tri_w0 = RENDER_DL_RDP_CMD_TRI2 | (v_curr0 << 16) | v_next0_hi | v_next1;
        u32 tri_w1 = (v_curr0 << 16) | (v_next1 << 8) | v_curr1;

        RenderDl_EmitRdpCmd(tri_w0, tri_w1);
    }

    if (close_loop != 0U) {
        u32 close_next_vtx = (vtx_count_u * 2U) & 0xFFU;
        u32 v_last_curr_hi = (((u32)seg_idx * 2U) & 0xFFU) << 16;
        u32 v_last_next_hi = ((vtx_count_u + (u32)seg_idx) << 9) & 0xFE00U;
        u32 tri_w0 = RENDER_DL_RDP_CMD_TRI2 | v_last_curr_hi | v_last_next_hi | close_next_vtx;
        u32 tri_w1 = v_last_curr_hi | (close_next_vtx << 8);

        RenderDl_EmitRdpCmd(tri_w0, tri_w1);
    }
}

void RenderDl_Update_0055(s32 render_ctx_addr, void *trail_ptr) {
    RenderDlFrameContext *render_ctx = (RenderDlFrameContext *)(uintptr_t)(u32)render_ctx_addr;
    RenderDlTrailInstance *trail = trail_ptr;
    RenderDlTrailConfig *config = trail->config;
    void *tex_handle;
    RenderDlTexInfo tex_info;
    RenderDlMeshParams mesh_params;
    void *frame_idx_raw = kBootTable_0027;
    const u32 *frame_buf_idx = frame_idx_raw;
    RenderDlTrailNode *curr_node;
    RenderDlTrailNode *prev_node;
    u8 ring_verts;
    s32 frame_idx;
    u32 vtx_count_u;
    u32 vtx_cmd_first;
    u32 vtx_cmd_next;

    RenderDl_UpdateArcFractions(trail, config);

    tex_handle = Boot_Update_0059(&trail->tex_desc);
    if (tex_handle == NULL) {
        return;
    }

    Boot_Update_0060(tex_handle, &tex_info);
    RenderDl_InitMeshParams(&mesh_params, trail, config, &tex_info);

    while (trail->uv_scroll >= 1.0f) {
        trail->uv_scroll -= 1.0f;
    }

    RenderDl_SetupCombinerState(config, tex_info.header);

    curr_node = trail->tail;
    ring_verts = config->ring_verts;
    prev_node = (curr_node != NULL) ? curr_node->prev : NULL;

    frame_idx = RenderFx_Dispatch_0002(trail, config, &tex_info);
    Boot_Dispatch_0056((s32)(uintptr_t)&trail->tex_desc,
                       (s32)(uintptr_t)tex_handle,
                       frame_idx,
                       0,
                       0xFFFF,
                       0xFFFF,
                       0,
                       0,
                       0);

    RenderDl_EmitRdpCmd(RENDER_DL_RDP_CMD_MTX_LOAD,
                        (curr_node != NULL)
                            ? (u32)(uintptr_t)&curr_node->mtx_buffers[*frame_buf_idx]
                            : 0U);

    vtx_count_u = (u32)ring_verts;
    vtx_cmd_first = RENDER_DL_RDP_CMD_VTX | (vtx_count_u << 12) | ((vtx_count_u & 0x7FU) << 1);
    vtx_cmd_next = RENDER_DL_RDP_CMD_VTX | (vtx_count_u << 12) | (((vtx_count_u * 2U) & 0x7FU) << 1);

    while ((curr_node != NULL) && (prev_node != NULL) &&
           (curr_node->life > 0.0f) && (prev_node->life > 0.0f)) {
        s32 vtx_addr_a = RenderFx_Get_0011(render_ctx, (s32)ring_verts);
        RenderDlVtx *vtx_buf_a;
        s32 vtx_addr_b;
        RenderDlVtx *vtx_buf_b;
        f32 prev_u;

        if (vtx_addr_a == 0) {
            break;
        }
        vtx_buf_a = (RenderDlVtx *)(uintptr_t)(u32)vtx_addr_a;
        RenderDl_Update_0050(trail, curr_node, vtx_buf_a, curr_node->arc_fraction, &mesh_params);
        RenderDl_EmitRdpCmd(vtx_cmd_first, (u32)vtx_addr_a);

        RenderDl_EmitRdpCmd(RENDER_DL_RDP_CMD_MTX_LOAD,
                            (u32)(uintptr_t)&prev_node->mtx_buffers[*frame_buf_idx]);
        vtx_addr_b = RenderFx_Get_0011(render_ctx, (s32)ring_verts);
        if (vtx_addr_b == 0) {
            break;
        }
        vtx_buf_b = (RenderDlVtx *)(uintptr_t)(u32)vtx_addr_b;

        prev_u = prev_node->arc_fraction;
        while (prev_u > curr_node->arc_fraction) {
            prev_u -= 1.0f;
        }
        RenderDl_Update_0050(trail, prev_node, vtx_buf_b, prev_u, &mesh_params);
        RenderDl_EmitRdpCmd(vtx_cmd_next, (u32)vtx_addr_b);

        RenderDl_EmitSegmentQuads(ring_verts, trail->config->close_loop);

        curr_node = prev_node;
        prev_node = curr_node->prev;
    }

    Boot_Update_0015(0, tex_handle);
}
