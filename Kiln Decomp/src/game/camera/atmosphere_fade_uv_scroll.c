/* Atmospheric camera layer fading, UV scrolling, frustum clipping, and GBI rendering. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "camera/atmosphere_fade_uv_scroll.h"

static void Camera_EmitRdpCmd(u32 w0, u32 w1) {
    CameraRdpCommand *cmd = (CameraRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static u32 Camera_PackEnvRgba(u8 r, u8 g, u8 b, u8 a) {
    return ((u32)r << 24) | ((u32)g << 16) | ((u32)b << 8) | (u32)a;
}

static f32 Camera_WrapUvOffset(f32 min_coord, f32 max_coord, f32 tile_limit) {
    if (tile_limit <= max_coord) {
        return (f32)(s32)(max_coord / tile_limit) * -tile_limit;
    }
    if (min_coord <= -tile_limit) {
        return (f32)(s32)(min_coord / tile_limit) * tile_limit;
    }
    return 0.0f;
}

s32 Camera_Calc_0059(void *node_ptr, s32 active_mask, f32 floor_y, s32 is_submerged, f32 surface_y_offset,
                     void *ctx_ptr) {
    CameraLayerNode *node = node_ptr;
    CameraLayerDesc *desc = node->desc;
    const CameraLayerContext *layer_ctx = ctx_ptr;
    void *timing_raw = kCameraTable_0008;
    const CameraFrameTiming *timing = timing_raw;
    f32 uv_step;
    f32 next_u;
    f32 next_v;
    f32 layer_y;

    if (((u32)node->mask_bit & (u32)active_mask) != 0U) {
        f32 next_alpha = node->alpha_timer + (desc->fade_rate * timing->frame_step);

        if (1.0 < (f64)next_alpha) {
            node->alpha_timer = 1.0f;
        } else {
            node->alpha_timer = next_alpha;
        }
    } else {
        f32 prev_alpha = node->alpha_timer;
        f32 next_alpha;

        if (prev_alpha == 0.0f) {
            return 1;
        }
        next_alpha = prev_alpha - (desc->fade_rate * timing->frame_step);
        if ((f64)next_alpha < 0.0) {
            next_alpha = 0.0f;
        }
        node->alpha_timer = next_alpha;
    }

    node->phase += timing->frame_step * desc->anim_speed * node->anim_speed_scale;

    uv_step = timing->frame_step * CAMERA_LAYER_TEX_SCROLL_SCALE * desc->uv_scroll_speed;
    next_u = node->tex_u + (uv_step * CAMERA_LAYER_TEX_SCROLL_U);
    if (CAMERA_LAYER_TEX_WRAP_LIMIT < next_u) {
        next_u -= CAMERA_LAYER_TEX_WRAP_LIMIT;
    }
    node->tex_u = next_u;

    next_v = node->tex_v + (uv_step * CAMERA_LAYER_TEX_SCROLL_V);
    if (CAMERA_LAYER_TEX_WRAP_LIMIT < next_v) {
        next_v -= CAMERA_LAYER_TEX_WRAP_LIMIT;
    }
    node->tex_v = next_v;

    layer_y = desc->base_height + node->y_offset;
    if (is_submerged != 0 && layer_ctx->disable_surface_offset == 0) {
        layer_y += surface_y_offset;
    } else if ((desc->flags & CAMERA_LAYER_FLAG_CAM_Y) != 0U) {
        layer_y += layer_ctx->eye_height * desc->cam_height_scale;
    } else if ((desc->flags & CAMERA_LAYER_FLAG_FLOOR_Y) != 0U) {
        layer_y += floor_y;
    }

    node->sort_depth = layer_y;
    return 0;
}

void Camera_Update_0060(void *node_ptr, void *ctx_ptr) {
    static const s32 kTriCornerA[CAMERA_LAYER_TRI_COUNT] = { 1, 3, 4, 2 };
    static const s32 kTriCornerB[CAMERA_LAYER_TRI_COUNT] = { 3, 4, 2, 1 };
    CameraLayerNode *node = node_ptr;
    const CameraLayerContext *layer_ctx = ctx_ptr;
    void *frame_idx_raw = kBootTable_0027;
    const CameraWordSlot *frame_buf_idx = frame_idx_raw;
    void *tex_handle = Boot_Update_0059(&node->tex_desc);
    CameraTexInfo tex_info;
    CameraLayerDesc *desc;
    f32 tex_scale_base;
    f32 uv_tile_half;
    f32 uv_tile_limit;
    f64 uv_to_s10_5;
    u8 center_r;
    u8 center_g;
    u8 center_b;
    u8 edge_r;
    u8 edge_g;
    u8 edge_b;
    f32 eye_y;
    f32 layer_y;
    f64 avg_frustum_y;
    s32 looking_up;
    f32 abs_dy;
    f32 fade_range;
    f32 alpha;
    Vec3f verts[CAMERA_LAYER_QUAD_CORNER_COUNT];
    f32 vert_r[CAMERA_LAYER_QUAD_CORNER_COUNT];
    f32 vert_g[CAMERA_LAYER_QUAD_CORNER_COUNT];
    f32 vert_b[CAMERA_LAYER_QUAD_CORNER_COUNT];
    f32 vert_a[CAMERA_LAYER_QUAD_CORNER_COUNT];
    s32 tri_visible[CAMERA_LAYER_TRI_COUNT];
    s32 i;
    s32 tri_idx;
    s16 min_abs_s = 0;
    s16 min_abs_t = 0;
    s32 visible_count = 0;
    s32 need_ref_uv = 1;

    if (tex_handle == NULL) {
        return;
    }

    Boot_Update_0060(tex_handle, &tex_info);
    if (tex_info.divisor0 == 0) {
        Boot_Update_0015(0, tex_handle);
        return;
    }

    desc = node->desc;
    Camera_EmitRdpCmd(CAMERA_RDP_CMD_PIPESYNC, 0U);
    tex_scale_base = desc->uv_scale * (node->tex_scale * CAMERA_LAYER_UV_SCALE_BASE);
    Boot_Dispatch_0056((s32)(uintptr_t)&node->tex_desc,
                       (s32)(uintptr_t)tex_handle,
                       (s32)(node->phase / (f32)tex_info.header->frame_div) % tex_info.divisor0,
                       0,
                       (s32)((f32)(1 << tex_info.header->width_log2) * tex_scale_base),
                       (s32)((f32)(1 << tex_info.header->height_log2) * tex_scale_base),
                       0,
                       0,
                       CAMERA_LAYER_TEX_SHIFT);

    uv_tile_half = CAMERA_LAYER_UV_TILE_HALF;
    uv_tile_limit = CAMERA_LAYER_UV_TILE_LIMIT;
    if (tex_info.header->format >= CAMERA_LAYER_TEX_FMT_TINT_MIN) {
        Boot_Get_0062(CAMERA_LAYER_COMBINE_TINTED);
        Camera_EmitRdpCmd(CAMERA_RDP_CMD_SETENVCOLOR,
                          Camera_PackEnvRgba(desc->env_r, desc->env_g, desc->env_b, 0xFFU));
        center_r = desc->color_r;
        center_g = desc->color_g;
        center_b = desc->color_b;
        edge_r = desc->color_r;
        edge_g = desc->color_g;
        edge_b = desc->color_b;
    } else {
        Boot_Get_0062(CAMERA_LAYER_COMBINE_STD);
        center_r = 0xFFU;
        center_g = 0xFFU;
        center_b = 0xFFU;
        edge_r = 0xFFU;
        edge_g = 0xFFU;
        edge_b = 0xFFU;
    }

    avg_frustum_y = (f64)(layer_ctx->frustum_pts[1].y + layer_ctx->frustum_pts[2].y +
                          layer_ctx->frustum_pts[3].y + layer_ctx->frustum_pts[4].y) *
                    CAMERA_LAYER_AVG_QUARTER;
    eye_y = layer_ctx->frustum_pts[0].y;
    layer_y = node->sort_depth;
    looking_up = ((f64)eye_y < avg_frustum_y) ? 1 : 0;

    abs_dy = eye_y - layer_y;
    if (abs_dy < 0.0f) {
        abs_dy = -abs_dy;
    }

    alpha = (f32)desc->max_alpha;
    fade_range = desc->fade_range;
    if (abs_dy < fade_range) {
        f64 fade_start = (f64)fade_range * CAMERA_LAYER_AVG_QUARTER;
        f64 excess = (f64)abs_dy - fade_start;
        f64 fade_span = (f64)fade_range * CAMERA_LAYER_FADE_SPAN;
        f64 faded = 0.0;

        if (!(excess < 0.0)) {
            faded = (excess * (f64)alpha) / fade_span;
        }
        alpha = (f32)faded;
    }
    alpha *= node->alpha_timer * node->alpha_scale;

    for (i = 0; i < CAMERA_LAYER_QUAD_CORNER_COUNT; i++) {
        verts[i].x = layer_ctx->frustum_pts[i].x;
        verts[i].y = layer_y;
        verts[i].z = layer_ctx->frustum_pts[i].z;
        vert_r[i] = (f32)((i == 0) ? center_r : edge_r);
        vert_g[i] = (f32)((i == 0) ? center_g : edge_g);
        vert_b[i] = (f32)((i == 0) ? center_b : edge_b);
        vert_a[i] = (i == 0) ? alpha : 0.0f;
    }

    Vec4f clip_plane = layer_ctx->clip_plane;

    for (i = 1; i < CAMERA_LAYER_QUAD_CORNER_COUNT; i++) {
        f32 ray_t = Hud_Calc_0003(&clip_plane, &verts[0], &verts[i]);

        if (0.0 <= (f64)ray_t && (f64)ray_t < 1.0) {
            verts[i].x = verts[0].x + (ray_t * (verts[i].x - verts[0].x));
            verts[i].z = verts[0].z + (ray_t * (verts[i].z - verts[0].z));
        }
    }

    uv_to_s10_5 = CAMERA_LAYER_UV_FIXED_SPAN / (f64)uv_tile_half;

    for (tri_idx = 0; tri_idx < CAMERA_LAYER_TRI_COUNT; tri_idx++) {
        s32 idx_a = kTriCornerA[tri_idx];
        s32 idx_b = kTriCornerB[tri_idx];
        Vec3f tri_pos[CAMERA_LAYER_TRI_VERTS];
        Vec3f uv_pos[CAMERA_LAYER_TRI_VERTS];
        Vec3f edge1;
        Vec3f edge2;
        Vec3f tri_normal;
        f32 tri_r[CAMERA_LAYER_TRI_VERTS];
        f32 tri_g[CAMERA_LAYER_TRI_VERTS];
        f32 tri_b[CAMERA_LAYER_TRI_VERTS];
        f32 tri_a[CAMERA_LAYER_TRI_VERTS];
        f32 min_u;
        f32 max_u;
        f32 min_v;
        f32 max_v;
        f32 wrap_u;
        f32 wrap_v;
        CameraGbiVtx *tri_verts;
        s32 v;

        tri_pos[0] = verts[0];
        tri_pos[1] = verts[idx_a];
        tri_pos[2] = verts[idx_b];

        Math_Calc_0007(&edge1, &tri_pos[1], &tri_pos[0]);
        Math_Calc_0007(&edge2, &tri_pos[2], &tri_pos[1]);
        Math_Calc_0010(&tri_normal, &edge1, &edge2);

        if ((tri_normal.y > 0.0f) != (looking_up != 0)) {
            tri_visible[tri_idx] = 0;
            continue;
        }

        tri_visible[tri_idx] = 1;

        tri_r[0] = vert_r[0];
        tri_r[1] = vert_r[idx_a];
        tri_r[2] = vert_r[idx_b];
        tri_g[0] = vert_g[0];
        tri_g[1] = vert_g[idx_a];
        tri_g[2] = vert_g[idx_b];
        tri_b[0] = vert_b[0];
        tri_b[1] = vert_b[idx_a];
        tri_b[2] = vert_b[idx_b];
        tri_a[0] = vert_a[0];
        tri_a[1] = vert_a[idx_a];
        tri_a[2] = vert_a[idx_b];

        uv_pos[0] = tri_pos[0];
        uv_pos[1] = tri_pos[1];
        uv_pos[2] = tri_pos[2];
        for (v = 0; v < CAMERA_LAYER_TRI_VERTS; v++) {
            uv_pos[v].x = (f32)((f64)uv_pos[v].x - ((f64)tri_pos[0].x * CAMERA_LAYER_CENTER_HALF));
            uv_pos[v].z = (f32)((f64)uv_pos[v].z - ((f64)tri_pos[0].z * CAMERA_LAYER_CENTER_HALF));
            uv_pos[v].x += node->tex_u;
            uv_pos[v].z += node->tex_v;
        }

        max_u = uv_pos[2].x;
        if (uv_pos[1].x > max_u) {
            max_u = uv_pos[1].x;
        }
        if (uv_pos[0].x > max_u) {
            max_u = uv_pos[0].x;
        }

        min_u = uv_pos[2].x;
        if (uv_pos[1].x < min_u) {
            min_u = uv_pos[1].x;
        }
        if (uv_pos[0].x < min_u) {
            min_u = uv_pos[0].x;
        }

        max_v = uv_pos[2].z;
        if (uv_pos[1].z > max_v) {
            max_v = uv_pos[1].z;
        }
        if (uv_pos[0].z > max_v) {
            max_v = uv_pos[0].z;
        }

        min_v = uv_pos[2].z;
        if (uv_pos[1].z < min_v) {
            min_v = uv_pos[1].z;
        }
        if (uv_pos[0].z < min_v) {
            min_v = uv_pos[0].z;
        }

        wrap_u = Camera_WrapUvOffset(min_u, max_u, uv_tile_limit);
        wrap_v = Camera_WrapUvOffset(min_v, max_v, uv_tile_limit);

        tri_verts = &node->frame_verts[frame_buf_idx->value][tri_idx * CAMERA_LAYER_TRI_VERTS];
        for (v = 0; v < CAMERA_LAYER_TRI_VERTS; v++) {
            tri_verts[v].flag = 0U;
            tri_verts[v].pos[0] = (s16)(s32)tri_pos[v].x;
            tri_verts[v].pos[1] = (s16)(s32)tri_pos[v].y;
            tri_verts[v].pos[2] = (s16)(s32)tri_pos[v].z;
            tri_verts[v].tc[0] = (s16)(s32)((f64)(uv_pos[v].x + wrap_u) * uv_to_s10_5);
            tri_verts[v].tc[1] = (s16)(s32)((f64)(uv_pos[v].z + wrap_v) * uv_to_s10_5);
            tri_verts[v].rgba[0] = (u8)tri_r[v];
            tri_verts[v].rgba[1] = (u8)tri_g[v];
            tri_verts[v].rgba[2] = (u8)tri_b[v];
            tri_verts[v].rgba[3] = (u8)tri_a[v];
        }
    }

    for (tri_idx = 0; tri_idx < CAMERA_LAYER_TRI_COUNT; tri_idx++) {
        CameraGbiVtx *tri_verts;

        if (tri_visible[tri_idx] == 0) {
            continue;
        }
        visible_count++;
        tri_verts = &node->frame_verts[frame_buf_idx->value][tri_idx * CAMERA_LAYER_TRI_VERTS];
        if (need_ref_uv != 0) {
            min_abs_s = tri_verts[0].tc[0];
            min_abs_t = tri_verts[0].tc[1];
            need_ref_uv = 0;
        } else {
            if (AnimPose_Get_0110(tri_verts[0].tc[0]) < AnimPose_Get_0110(min_abs_s)) {
                min_abs_s = tri_verts[0].tc[0];
            }
            if (AnimPose_Get_0110(tri_verts[0].tc[1]) < AnimPose_Get_0110(min_abs_t)) {
                min_abs_t = tri_verts[0].tc[1];
            }
        }
    }

    for (tri_idx = 0; tri_idx < CAMERA_LAYER_TRI_COUNT; tri_idx++) {
        CameraGbiVtx *tri_verts;

        if (tri_visible[tri_idx] == 0) {
            continue;
        }
        tri_verts = &node->frame_verts[frame_buf_idx->value][tri_idx * CAMERA_LAYER_TRI_VERTS];
        if (need_ref_uv == 0 && visible_count >= 2) {
            s32 shift_s = 0;
            s32 shift_t = 0;
            s16 base_s = tri_verts[0].tc[0];
            s16 base_t = tri_verts[0].tc[1];
            s32 v;

            if (min_abs_s < base_s) {
                shift_s = -CAMERA_LAYER_TC_SHIFT_STEP;
            }
            if (base_s < min_abs_s) {
                shift_s = CAMERA_LAYER_TC_SHIFT_STEP;
            }
            if (min_abs_t < base_t) {
                shift_t = -CAMERA_LAYER_TC_SHIFT_STEP;
            }
            if (base_t < min_abs_t) {
                shift_t = CAMERA_LAYER_TC_SHIFT_STEP;
            }
            for (v = 0; v < CAMERA_LAYER_TRI_VERTS; v++) {
                tri_verts[v].tc[0] = (s16)((u16)tri_verts[v].tc[0] + (u16)shift_s);
                tri_verts[v].tc[1] = (s16)((u16)tri_verts[v].tc[1] + (u16)shift_t);
            }
        }
        Camera_EmitRdpCmd(CAMERA_RDP_CMD_VTX_3, (u32)(uintptr_t)tri_verts);
        Camera_EmitRdpCmd(CAMERA_RDP_CMD_TRI1_012, 0U);
    }

    Boot_Update_0015(0, tex_handle);
}
