/* Particle ribbon/trail renderer, owner attachment management, screen-blend script interpreter, and axis-to-quat math. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/particle_ribbon_screen_blend.h"

#include <string.h>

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

static f32 RenderFx_ClampChannel(f32 value) {
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > RENDER_FX_ALPHA_MAX) {
        return RENDER_FX_ALPHA_MAX;
    }
    return value;
}

static void RenderFx_RenderTrailNode(RenderFxContext *ctx, RenderFxTrail *trail, s32 pass_arg) {
    if ((trail->flags & RENDER_FX_TRAIL_FLAG_NODE_ATTACH) != 0U) {
        RenderDl_Update_0054(trail);
    }
    if ((trail->flags & RENDER_FX_TRAIL_FLAG_SCALE) != 0U) {
        RenderDl_Update_0053(trail, pass_arg);
    }
    if (trail->nodes.count >= 2) {
        if (trail->tex_index_34 >= 0) {
            RenderDl_Update_0055((s32)(uintptr_t)ctx, trail);
        } else {
            RenderFx_Update_0001((s32)(uintptr_t)ctx, trail);
        }
    }
}

void RenderFx_Update_0001(s32 ctx_addr, void *trail_raw) {
    RenderFxContext *ctx = (RenderFxContext *)(uintptr_t)(u32)ctx_addr;
    RenderFxTrail *trail = trail_raw;
    const RenderFxTrailConfig *config = trail->config;
    void *frame_idx_raw = kBootTable_0027;
    const u32 *frame_buf_idx = frame_idx_raw;
    RenderFxMeshParams mesh_params;
    RenderFxTrailNode *curr_node;
    RenderFxTrailNode *prev_node;
    u8 ring_verts;
    s32 seg_count;
    u32 vtx_count_u;
    u32 vtx_cmd_first;
    u32 vtx_cmd_next;
    u32 close_next_vtx;
    u32 close_next_shifted;

    mesh_params.ring_verts = (s32)config->ring_verts;
    mesh_params.ring_profile = config->ring_profile;
    mesh_params.color_a = trail->color_primary;
    mesh_params.color_b = ((trail->flags & RENDER_FX_TRAIL_FLAG_REF_B) != 0U)
                              ? trail->color_secondary
                              : trail->color_primary;
    mesh_params.radius_a = (f32)config->radius_scale_a * RENDER_FX_MESH_RADIUS_SCALE;
    mesh_params.radius_b = (f32)config->radius_scale_b * RENDER_FX_MESH_RADIUS_SCALE;

    curr_node = trail->nodes.tail;
    prev_node = (curr_node != NULL) ? curr_node->prev : NULL;
    ring_verts = config->ring_verts;
    seg_count = (s32)ring_verts - 1;

    RenderFx_EmitGbiCmd(RENDER_FX_GBI_MTX_LOAD,
                        (curr_node != NULL)
                            ? (u32)(uintptr_t)&curr_node->mtx_buffers[*frame_buf_idx]
                            : 0U);

    vtx_count_u = (u32)ring_verts;
    vtx_cmd_first = RENDER_FX_GBI_VTX | (vtx_count_u << 12) | ((vtx_count_u & 0x7FU) << 1);
    vtx_cmd_next = RENDER_FX_GBI_VTX | (vtx_count_u << 12) | (((vtx_count_u * 2U) & 0x7FU) << 1);
    close_next_vtx = (vtx_count_u * 2U) & 0xFFU;
    close_next_shifted = close_next_vtx << 8;

    while ((curr_node != NULL) && (prev_node != NULL) &&
           (curr_node->life > 0.0f) && (prev_node->life > 0.0f)) {
        s32 vtx_addr_a = RenderFx_Get_0011(ctx, (s32)ring_verts);
        RenderFxVtx *vtx_buf_a;
        s32 vtx_addr_b;
        RenderFxVtx *vtx_buf_b;
        s32 seg_idx;

        if (vtx_addr_a == 0) {
            break;
        }
        vtx_buf_a = (RenderFxVtx *)(uintptr_t)(u32)vtx_addr_a;
        RenderDl_Update_0049(trail, curr_node, vtx_buf_a, &mesh_params);
        RenderFx_EmitGbiCmd(vtx_cmd_first, (u32)vtx_addr_a);

        RenderFx_EmitGbiCmd(RENDER_FX_GBI_MTX_LOAD,
                            (u32)(uintptr_t)&prev_node->mtx_buffers[*frame_buf_idx]);
        vtx_addr_b = RenderFx_Get_0011(ctx, (s32)ring_verts);
        if (vtx_addr_b == 0) {
            break;
        }
        vtx_buf_b = (RenderFxVtx *)(uintptr_t)(u32)vtx_addr_b;
        RenderDl_Update_0049(trail, prev_node, vtx_buf_b, &mesh_params);
        RenderFx_EmitGbiCmd(vtx_cmd_next, (u32)vtx_addr_b);

        for (seg_idx = 0; seg_idx < seg_count; seg_idx++) {
            u32 v_curr0 = ((u32)seg_idx * 2U) & 0xFFU;
            u32 v_next0_hi = ((vtx_count_u + (u32)seg_idx) << 9) & 0xFE00U;
            u32 v_next1 = ((vtx_count_u + (u32)seg_idx + 1U) * 2U) & 0xFFU;
            u32 v_curr1 = (((u32)seg_idx + 1U) * 2U) & 0xFFU;
            u32 tri_w0 = RENDER_FX_GBI_TRI2 | (v_curr0 << 16) | v_next0_hi | v_next1;
            u32 tri_w1 = (v_curr0 << 16) | (v_next1 << 8) | v_curr1;

            RenderFx_EmitGbiCmd(tri_w0, tri_w1);
        }

        if (config->close_loop != 0U) {
            u32 v_last_curr_hi = (((u32)seg_idx * 2U) & 0xFFU) << 16;
            u32 v_last_next_hi = ((vtx_count_u + (u32)seg_idx) << 9) & 0xFE00U;
            u32 tri_w0 = RENDER_FX_GBI_TRI2 | v_last_curr_hi | v_last_next_hi | close_next_vtx;
            u32 tri_w1 = v_last_curr_hi | close_next_shifted;

            RenderFx_EmitGbiCmd(tri_w0, tri_w1);
        }

        curr_node = prev_node;
        prev_node = curr_node->prev;
    }
}

s32 RenderFx_Dispatch_0002(void *trail_raw, void *config_raw, void *tex_info_raw) {
    RenderFxTrail *trail = trail_raw;
    const RenderFxTrailConfig *config = config_raw;
    const RenderFxTexInfo *tex_info = tex_info_raw;
    s32 frame_idx = (s32)trail->anim_frame_30;
    s32 frame_count = tex_info->frame_count;

    switch (config->tex_anim_mode) {
        case 0U:
            if (frame_idx >= (frame_count - 1)) {
                frame_idx = frame_count - 1;
                trail->frame_limit_2c = (f32)frame_count;
            }
            break;

        case 1U:
            if (frame_idx >= frame_count) {
                frame_idx = frame_count - 1;
            }
            break;

        case 2U:
            frame_idx %= frame_count;
            break;

        case 3U: {
            s32 period = (frame_count * 2) - 2;

            if (period <= 0) {
                frame_idx = 0;
            } else {
                frame_idx %= period;
            }
            if (frame_idx >= frame_count) {
                frame_idx = period - frame_idx;
            }
            break;
        }

        case 4U:
            frame_idx = Math_Update_0056() % frame_count;
            break;

        case 5U:
            if (trail->fixed_frame_38 == -1) {
                trail->fixed_frame_38 = Math_Update_0056() % frame_count;
            }
            frame_idx = trail->fixed_frame_38;
            break;

        default:
            break;
    }

    return frame_idx;
}

void RenderFx_Update_0003(void *ctx_raw, void *owner_raw) {
    RenderFxContext *ctx = ctx_raw;
    void *frame_idx_raw = kBootTable_0027;
    const u32 *frame_buf_idx = frame_idx_raw;
    uintptr_t sentinel_owner = (uintptr_t)-1;
    uintptr_t target_owner_addr = (uintptr_t)owner_raw;
    RenderFxTrail *trail = ctx->trail_pool.active_head;

    while (trail != NULL) {
        if ((trail->flags & RENDER_FX_TRAIL_FLAG_NODE_ATTACH) != 0U) {
            RenderFxTrailNode *node = trail->nodes.head;

            while (node != NULL) {
                if (node->owner_b0 == target_owner_addr) {
                    if (owner_raw != NULL) {
                        if (target_owner_addr == sentinel_owner) {
                            node->mtx_buffers[*frame_buf_idx] = node->mtx_buffers[*frame_buf_idx ^ 1U];
                        } else {
                            RenderFxOwner *owner = owner_raw;
                            Matrix4f world_mtx;
                            f32 scale = (owner->desc_100->use_alt_scale != 0)
                                            ? RENDER_FX_MESH_SCALE_ALT
                                            : RENDER_FX_MESH_SCALE_BASE;

                            CoreCtx_Calc_0028(&world_mtx, &owner->mtx_buffers[*frame_buf_idx]);
                            Math_Calc_0037(&world_mtx, scale, scale, scale);
                            Math_Calc_0021(&world_mtx);
                            Math_Calc_0033(&world_mtx, &node->pos);
                            if ((trail->flags & RENDER_FX_TRAIL_FLAG_SCALE) != 0U) {
                                Math_Update_0034(&world_mtx, &node->scale);
                            } else {
                                CoreCtx_Calc_0026(&world_mtx, &node->mtx_buffers[*frame_buf_idx]);
                            }
                        }
                        node->life = trail->config->node_life;
                    }
                    node->owner_b0 = sentinel_owner;
                }
                node = node->next;
            }
        } else if (trail->owner == owner_raw) {
            RenderFxOwner *trail_owner;

            if (((trail->flags & RENDER_FX_TRAIL_FLAG_REF_B) != 0U) && (trail->life > 0.0f)) {
                RenderFxOwner *owner = owner_raw;
                Matrix4f world_mtx;
                f32 scale = (owner->desc_100->use_alt_scale != 0)
                                ? RENDER_FX_MESH_SCALE_ALT
                                : RENDER_FX_MESH_SCALE_BASE;

                CoreCtx_Calc_0028(&world_mtx, &owner->mtx_buffers[*frame_buf_idx]);
                Math_Calc_0037(&world_mtx, scale, scale, scale);
                Math_Calc_0021(&world_mtx);
                RenderDl_Update_0048(&gRenderState_0107, trail, &world_mtx);
            }

            trail_owner = trail->owner;
            if (trail_owner != NULL) {
                if (((trail->flags & RENDER_FX_TRAIL_FLAG_REF_A) != 0U) &&
                    (trail_owner->ref_count_11b != 0U)) {
                    trail_owner->ref_count_11b--;
                }
                if ((trail->flags & RENDER_FX_TRAIL_FLAG_REF_B) != 0U) {
                    RenderFxOwner *detach_owner = trail->owner;

                    if (detach_owner->ref_count_1bd != 0U) {
                        detach_owner->ref_count_1bd--;
                    }
                }
            }

            trail->owner = NULL;
            if (trail->life < trail->config->min_life) {
                trail->life = trail->config->min_life;
            }
        }

        trail = trail->next;
    }
}

void RenderFx_Update_0004(void *ctx_raw, void *owner_raw, s32 trail_def_id) {
    RenderFxContext *ctx = ctx_raw;
    RenderFxOwner *owner = owner_raw;
    u32 shared_mode = owner->desc_100->flags_00 & RENDER_FX_OWNER_FLAG_SHARED;
    RenderFxTrail *trail = NULL;

    if (shared_mode != 0U) {
        RenderFxTrail *cur = ctx->trail_pool.active_head;
        void *parent_owner = owner->parent_114;
        s32 owner_id = (s32)owner->id_02;

        while (cur != NULL) {
            if ((cur->owner == parent_owner) && (cur->owner_sub_id == owner_id)) {
                trail = cur;
                break;
            }
            cur = cur->next;
        }
    }

    if (trail == NULL) {
        s32 trail_addr = ActorFx_Get_0071((s32)(uintptr_t)&ctx->trail_pool);

        trail = (RenderFxTrail *)(uintptr_t)(u32)trail_addr;
        if (trail != NULL) {
            const RenderFxTrailConfig *config = RenderSet_Update_0006(gSceneRegistry, trail_def_id);
            void *color_table_raw = kRenderTable_0005;
            const u32 *color_table = color_table_raw;
            u32 color_primary = color_table[config->color_primary_idx];
            u32 color_secondary = color_table[config->color_secondary_idx];
            s16 tex_id;

            ActorFx_Get_0067(&trail->nodes);
            trail->flags = RENDER_FX_TRAIL_FLAG_REF_B;
            if ((s32)owner->desc_100->flags_00 < 0) {
                trail->flags = RENDER_FX_TRAIL_FLAG_REF_B | RENDER_FX_TRAIL_FLAG_SCALE;
            }
            if ((owner->desc_100->flags_00 & RENDER_FX_OWNER_FLAG_SHARED) != 0U) {
                trail->flags |= RENDER_FX_TRAIL_FLAG_NODE_ATTACH;
                trail->owner = owner->parent_114;
                trail->owner_sub_id = (s32)owner->id_02;
            } else {
                trail->owner = owner;
                trail->owner_sub_id = -1;
            }

            trail->config = config;
            trail->color_primary = color_primary;
            trail->color_secondary = color_secondary;
            trail->uv_scroll = 0.0f;
            trail->life = config->initial_life;
            tex_id = config->tex_id;
            trail->total_length = 0.0f;
            trail->idle_frames = 0;
            trail->frame_limit_2c = 0.0f;
            trail->anim_frame_30 = 0.0f;
            trail->tex_index_34 = (s32)tex_id;
            trail->fixed_frame_38 = -1;

            if (tex_id != -1) {
                Boot_Update_0057(&trail->tex_desc, (s32)tex_id);
                if (owner != NULL) {
                    RenderDl_Get_0017(owner, &trail->tex_desc);
                }
            }
        }
    }

    if (trail != NULL) {
        owner->ref_count_1bd = (u8)(owner->ref_count_1bd + 1U);
        if ((owner->desc_100->flags_00 & RENDER_FX_OWNER_FLAG_SHARED) != 0U) {
            Matrix4f ident_mtx;
            s32 node_addr;

            Math_Calc_0020(&ident_mtx);
            node_addr = RenderDl_Update_0048(ctx, trail, &ident_mtx);
            if (node_addr != 0) {
                RenderFxTrailNode *node = (RenderFxTrailNode *)(uintptr_t)(u32)node_addr;

                node->owner_b0 = (uintptr_t)owner;
            }
        }
    }
}

void RenderFx_Update_0005(void *ctx_raw, s32 pass_arg) {
    RenderFxContext *ctx = ctx_raw;
    RenderFxTrail *trail;

    RenderFx_EmitGbiCmd(RENDER_FX_GBI_PIPESYNC, 0U);
    SwarmGlobals_ClearIndices();
    Boot_Get_0063(0x0E);
    Boot_Get_0062(0x1C);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_GEOMETRY_CLEAR, 0U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_GEOMETRY_SET, 0x00200004U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_SETOTHERMODE_H_A, 0U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_SETOTHERMODE_H_B, 0x00080000U);
    RenderFx_EmitGbiCmd(RENDER_FX_GBI_DL_END_NOOP, 0U);
    Boot_Step_0061();

    for (trail = ctx->trail_pool.active_head; trail != NULL; trail = trail->next) {
        if (trail->tex_index_34 < 0) {
            RenderFx_RenderTrailNode(ctx, trail, pass_arg);
        }
    }

    for (trail = ctx->trail_pool.active_head; trail != NULL; trail = trail->next) {
        if (trail->tex_index_34 > 0) {
            RenderFx_RenderTrailNode(ctx, trail, pass_arg);
        }
    }
}

s32 RenderFx_Dispatch_0006(s32 state_addr) {
    RenderFxScreenBlend *blend = (RenderFxScreenBlend *)(uintptr_t)(u32)state_addr;
    void *timing_raw = kCameraTable_0008;
    const RenderFxFrameTiming *timing = timing_raw;
    f32 frame_step = timing->frame_step;
    s32 advance_script = 0;

    switch (blend->state) {
        case 0:
            if (blend->script_base != NULL) {
                advance_script = 1;
            }
            break;

        case 1:
            blend->timer -= frame_step;
            if (blend->timer < 0.0f) {
                advance_script = 1;
            }
            break;

        case 4: {
            f32 t;
            f32 inv_t;

            blend->timer += frame_step;
            if (blend->alpha_duration <= blend->timer) {
                blend->timer = blend->alpha_duration;
                advance_script = 1;
            }
            t = blend->timer / blend->alpha_duration;
            inv_t = (f32)(1.0 - (f64)t);
            blend->alpha = (inv_t * blend->alpha_start) + (t * blend->alpha_end);
            break;
        }

        case 6: {
            f32 t;
            f32 inv_t;

            blend->timer += frame_step;
            if (blend->lerp_duration <= blend->timer) {
                blend->timer = blend->lerp_duration;
                advance_script = 1;
            }
            t = blend->timer / blend->lerp_duration;
            inv_t = (f32)(1.0 - (f64)t);
            blend->color.x = (inv_t * blend->color_start.x) + (t * blend->color_end.x);
            blend->color.y = (inv_t * blend->color_start.y) + (t * blend->color_end.y);
            blend->color.z = (inv_t * blend->color_start.z) + (t * blend->color_end.z);
            blend->intensity = (inv_t * blend->intensity_start) + (t * blend->intensity_end);
            break;
        }

        default:
            break;
    }

    while (advance_script != 0) {
        s32 opcode = (s32)(*blend->script_cursor++);

        blend->state = opcode;
        advance_script = 0;

        switch (opcode) {
            case 0:
                blend->script_cursor = NULL;
                blend->script_base = NULL;
                break;

            case 1:
                blend->timer = *blend->script_cursor++;
                break;

            case 2: {
                f32 min_time = *blend->script_cursor++;
                f32 max_time = *blend->script_cursor++;

                blend->state = 1;
                blend->timer = Math_Update_0064(min_time, max_time);
                break;
            }

            case 3:
                blend->alpha = *blend->script_cursor++;
                advance_script = 1;
                break;

            case 4:
                blend->alpha_start = blend->alpha;
                blend->alpha_end = *blend->script_cursor++;
                blend->alpha_duration = *blend->script_cursor++;
                blend->timer = 0.0f;
                break;

            case 5:
                blend->color.x = *blend->script_cursor++;
                blend->color.y = *blend->script_cursor++;
                blend->color.z = *blend->script_cursor++;
                blend->intensity = *blend->script_cursor++;
                advance_script = 1;
                break;

            case 6:
                blend->color_start = blend->color;
                blend->intensity_start = blend->intensity;
                blend->color_end.x = *blend->script_cursor++;
                blend->color_end.y = *blend->script_cursor++;
                blend->color_end.z = *blend->script_cursor++;
                blend->intensity_end = *blend->script_cursor++;
                blend->lerp_duration = *blend->script_cursor++;
                blend->timer = 0.0f;
                break;

            case 7:
                blend->script_cursor++;
                advance_script = 1;
                break;

            case 8:
                blend->script_cursor = blend->script_base;
                advance_script = 1;
                break;

            default:
                break;
        }
    }

    return 0;
}

void RenderFx_Calc_0007(void) {
    void *fog_color_raw = kBootTable_0018;
    RenderFxFogColorState *fog_color = fog_color_raw;
    void *fog_gb_raw = gBootFloat_0019;
    RenderFxFogColorGb *fog_gb = fog_gb_raw;
    void *fog_params_raw = kBootTable_0020;
    RenderFxFogParams *fog_params = fog_params_raw;
    f32 intensity;
    f32 alpha;

    fog_color->red = RenderFx_ClampChannel(fog_color->red);
    fog_gb->green = RenderFx_ClampChannel(fog_gb->green);
    fog_gb->blue = RenderFx_ClampChannel(fog_gb->blue);
    fog_params->intensity = RenderFx_ClampChannel(fog_params->intensity);
    fog_params->alpha = RenderFx_ClampChannel(fog_params->alpha);

    intensity = fog_params->intensity;
    alpha = fog_params->alpha;

    if ((alpha == RENDER_FX_ALPHA_MAX) && (intensity == 0.0f)) {
        fog_color->active = 0U;
    } else if ((alpha != RENDER_FX_ALPHA_MAX) && (intensity == 0.0f)) {
        fog_color->active = 1U;
        fog_params->intensity = alpha;
    } else if ((alpha == RENDER_FX_ALPHA_MAX) && (intensity != 0.0f)) {
        fog_color->active = 3U;
    } else {
        fog_color->active = 6U;
    }
}

s32 RenderFx_Update_0008(s32 out_quat_addr, s32 dir_x_bits, s32 dir_y_bits, s32 dir_z_bits) {
    Quat4f *out_quat = (Quat4f *)(uintptr_t)(u32)out_quat_addr;
    Vec3f up = { 0.0f, 1.0f, 0.0f };
    Vec3f dir;
    Vec3f axis;
    Quat4f result;
    f32 axis_len;

    dir.x = RenderFx_FloatFromBits(dir_x_bits);
    dir.y = RenderFx_FloatFromBits(dir_y_bits);
    dir.z = RenderFx_FloatFromBits(dir_z_bits);

    Math_Calc_0010(&axis, &up, &dir);
    axis_len = sqrtf((axis.x * axis.x) + (axis.y * axis.y) + (axis.z * axis.z));

    if (axis_len == 0.0f) {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
        result.w = 1.0f;
    } else {
        f32 dot;
        f32 half_angle;
        f32 sin_half;

        Math_Calc_0008(&axis, &axis, 1.0f / axis_len);
        dot = (up.x * dir.x) + (up.y * dir.y) + (up.z * dir.z);
        half_angle = Math_Calc_0059(dot) * 0.5f;
        sin_half = sinf(half_angle);
        gMathFloat_0003 = sin_half;
        result.x = axis.x * sin_half;
        result.y = axis.y * sin_half;
        result.z = axis.z * sin_half;
        result.w = cosf(half_angle);
    }

    *out_quat = result;
    return (s32)(uintptr_t)out_quat;
}
