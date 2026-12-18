/* Display-list sprite/billboard emission, color/alpha interpolation, and entity pool teardown. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/dl_sprite_color_teardown.h"

#define RENDER_DL_PART03_LOS_ALPHA_RATE    128.0f
#define RENDER_DL_PART03_ALPHA_MAX         255.0f
#define RENDER_DL_PART03_UNIT_SCALE        1.0f
#define RENDER_DL_PART03_FADE_NEAR_MULT    5.0f
#define RENDER_DL_PART03_FADE_FAR_MULT     10.0f
#define RENDER_DL_PART03_HALF_SCALE        0.5f

static u32 RenderDl_ReadWord(const void *buf) {
    const SwarmU32Slot *slot = buf;

    return slot->value;
}

static void RenderDl_EmitRdpCmd(u32 w0, u32 w1) {
    SwarmRdpCommand *cmd = (SwarmRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static u8 RenderDl_LerpByte(u8 from, u8 to, f32 t) {
    s32 val = (s32)(((f32)((s32)to - (s32)from) * t) + (f32)from);

    if (val < 0) {
        return 0U;
    }
    if (val >= 0x100) {
        return 0xFFU;
    }
    return (u8)val;
}

static u32 RenderDl_PackSwappedRgba(const u8 rgb[3], s32 swap_mode, u8 alpha_byte) {
    u32 r;
    u32 g;
    u32 b = rgb[2];

    if (swap_mode == 1) {
        r = rgb[1];
        g = rgb[0];
    } else if (swap_mode == 2) {
        r = rgb[0];
        g = rgb[0];
    } else {
        r = rgb[0];
        g = rgb[1];
    }

    return (r << 24) | (g << 16) | (b << 8) | (u32)alpha_byte;
}

static s32 RenderDl_CheckVisibilityAlpha(DlSpriteColorTeardownEntity *entity,
                                        const DlSpriteColorTeardownCamera *camera) {
    s32 cam_hdr_addr = Camera_Get_0022((s32)(uintptr_t)camera);
    DlSpriteColorTeardownHeader *cam_hdr = (DlSpriteColorTeardownHeader *)(uintptr_t)(u32)cam_hdr_addr;
    void *cam_tick_raw = kCameraTable_0008;
    const SwarmCameraTick *cam_tick = cam_tick_raw;
    f32 delta_alpha = cam_tick->delta_time * RENDER_DL_PART03_LOS_ALPHA_RATE;
    s32 los_blocked;
    s32 next_alpha;

    if (cam_hdr != NULL && camera->camera_override == 0U) {
        DlSpriteColorTeardownHeader saved_hdr = *cam_hdr;

        cam_hdr->pos = camera->eye_pos;
        los_blocked = RenderFx_Update_0078(
            cam_hdr,
            entity->header.pos.x,
            entity->header.pos.y,
            entity->header.pos.z,
            &gRenderState_0081
        );
        *cam_hdr = saved_hdr;
    } else {
        DlSpriteColorTeardownHeader local_hdr = entity->header;

        local_hdr.pos = camera->eye_pos;
        los_blocked = RenderFx_Update_0078(
            &local_hdr,
            entity->header.pos.x,
            entity->header.pos.y,
            entity->header.pos.z,
            &gRenderState_0081
        );
    }

    if (los_blocked == 0) {
        next_alpha = (s32)((f32)entity->alpha_1bc + delta_alpha);
        if (RENDER_DL_PART03_ALPHA_MAX < (f32)next_alpha) {
            next_alpha = 0xFF;
        }
    } else {
        next_alpha = (s32)((f32)entity->alpha_1bc - delta_alpha);
        if ((f32)next_alpha < 0.0f) {
            next_alpha = 0;
        }
    }

    entity->alpha_1bc = (u8)next_alpha;
    return ((f32)next_alpha != 0.0f) ? 1 : 0;
}

static s32 RenderDl_SelectTextureFrame(DlSpriteColorTeardownEntity *entity,
                                       const DlSpriteColorTeardownObjectType *type_desc,
                                       const DlSpriteColorTeardownTexInfo *tex_info,
                                       s32 *age_frames_out) {
    s32 frame_idx = (s32)entity->frame_pos_128;
    s32 age_frames = (s32)entity->age_124;

    switch (type_desc->anim_type_08) {
        case 0: {
            s32 last_frame = tex_info->divisor0 - 1;

            if (frame_idx >= last_frame) {
                age_frames = (s32)entity->max_life_130;
                frame_idx = last_frame;
                entity->age_124 = (f32)age_frames;
            }
            break;
        }
        case 1:
            if (frame_idx >= tex_info->divisor0) {
                frame_idx = tex_info->divisor0 - 1;
            }
            break;
        case 2:
            frame_idx %= tex_info->divisor0;
            break;
        case 3: {
            s32 period = (tex_info->divisor0 * 2) - 2;

            frame_idx = (period <= 0) ? 0 : (frame_idx % period);
            if (frame_idx >= tex_info->divisor0) {
                frame_idx = period - frame_idx;
            }
            break;
        }
        case 4:
            frame_idx = Math_Update_0056() % tex_info->divisor0;
            break;
        case 5:
            if (entity->cached_frame_133 == -1) {
                entity->cached_frame_133 = (s8)(Math_Update_0056() % tex_info->divisor0);
            }
            frame_idx = (s32)entity->cached_frame_133;
            break;
        default:
            break;
    }

    *age_frames_out = age_frames;
    return frame_idx;
}

static s32 RenderDl_ComputeAlpha(const DlSpriteColorTeardownEntity *entity,
                                 const DlSpriteColorTeardownObjectType *type_desc,
                                 const DlSpriteColorTeardownCamera *camera,
                                 s32 age_frames,
                                 f32 cam_abs_depth) {
    const DlSpriteColorTeardownSubCfg *sub_cfg = type_desc->sub_cfg_38;
    s32 alpha = 0xFF;
    s32 rem_frames;
    f32 far_dist;

    if ((type_desc->flags & RENDER_DL_PART03_TYPE_FLAG_LIFE_FADE) != 0U &&
        entity->max_life_130 > 0) {
        s32 max_life = (s32)entity->max_life_130;

        alpha = (s32)(((f32)(max_life - age_frames) * RENDER_DL_PART03_ALPHA_MAX) / (f32)max_life);
    }

    if (age_frames < (s32)sub_cfg->fade_in_09) {
        alpha = (s32)(((f32)alpha * ((f32)age_frames + RENDER_DL_PART03_UNIT_SCALE)) /
                      ((f32)sub_cfg->fade_in_09 + RENDER_DL_PART03_UNIT_SCALE));
    }

    rem_frames = (s32)entity->max_life_130 - age_frames;
    if (((f32)rem_frames < 0.0f && 0.0f < (f32)sub_cfg->fade_out_0a) ||
        ((f32)rem_frames >= 0.0f && (f32)rem_frames < (f32)sub_cfg->fade_out_0a)) {
        s32 prod = alpha * rem_frames;

        if ((f32)prod < 0.0f) {
            alpha = 0;
        } else {
            alpha = (s32)((f32)prod / ((f32)sub_cfg->fade_out_0a + RENDER_DL_PART03_UNIT_SCALE));
        }
    }

    far_dist = camera->far_dist_528;
    switch (sub_cfg->dist_fade_mode_05) {
        case 0: {
            f32 factor = ((far_dist - cam_abs_depth) * RENDER_DL_PART03_FADE_NEAR_MULT) / far_dist;

            if (factor <= RENDER_DL_PART03_UNIT_SCALE) {
                alpha = (s32)((f32)alpha * factor);
            }
            break;
        }
        case 1: {
            f32 half_far = far_dist * RENDER_DL_PART03_HALF_SCALE;
            f32 diff = half_far - cam_abs_depth;
            f32 factor = (diff < 0.0f) ? (half_far + diff) : (half_far - diff);

            alpha = (s32)(((f32)alpha * factor) / half_far);
            break;
        }
        case 2: {
            f32 factor = ((far_dist - cam_abs_depth) * RENDER_DL_PART03_FADE_FAR_MULT) / far_dist;

            if (factor <= RENDER_DL_PART03_UNIT_SCALE) {
                alpha = (s32)((f32)alpha * factor);
            }
            break;
        }
        default:
            break;
    }

    if (alpha < 0) {
        return 0;
    }
    if (alpha >= 0x100) {
        return 0xFF;
    }
    return alpha;
}

s32 RenderDl_Dispatch_0011(void * p1, void * p2) {
    DlSpriteColorTeardownEntity *entity = p1;
    DlSpriteColorTeardownCamera *camera = p2;
    const DlSpriteColorTeardownRenderTarget *render_target = (const DlSpriteColorTeardownRenderTarget *)(uintptr_t)gCoreState_0112;
    u32 used_cmds = (gBootState_0044 - render_target->dl_base_addr) >> 3;
    u32 max_cmds = RenderDl_ReadWord(kCoreTable_0034);
    void *tex_handle;
    DlSpriteColorTeardownObjectType *type_desc;
    const DlSpriteColorTeardownColorCfg *color_cfg;
    f32 life_t;
    u8 env_rgb[3];
    u8 prim_rgb[3];
    s32 swap_mode = 0;
    DlSpriteColorTeardownTexInfo tex_info;
    s32 age_frames;
    s32 frame_idx;
    u32 frame_buf_idx;
    Vec3f cam_view_pos;
    f32 cam_abs_depth;
    u32 clamped_y_flag;
    s32 tex_w;
    s32 tex_h;
    s32 alpha;
    u32 tex_scale_arg;
    u32 i;

    if ((u32)(max_cmds - used_cmds) < RENDER_DL_PART03_MIN_DL_HEADROOM) {
        return 0;
    }

    if (entity->age_124 < 0.0f) {
        return 0;
    }

    tex_handle = Boot_Update_0059(&entity->tex_desc_104);
    if (tex_handle == NULL) {
        return 0;
    }

    type_desc = entity->type_desc;
    if ((type_desc->flags & RENDER_DL_PART03_TYPE_FLAG_LOS_ALPHA) != 0U &&
        type_desc->anim_type_08 == 1 &&
        RenderDl_CheckVisibilityAlpha(entity, camera) == 0) {
        Boot_Update_0015(0, tex_handle);
        return 0;
    }

    life_t = entity->age_124 / (f32)entity->max_life_130;
    if (RENDER_DL_PART03_UNIT_SCALE < life_t) {
        life_t = RENDER_DL_PART03_UNIT_SCALE;
    }
    entity->alpha_f_17c = RENDER_DL_PART03_ALPHA_MAX;
    entity->flags |= (8U << camera->viewport_idx);

    color_cfg = type_desc->color_cfg_34;
    for (i = 0U; i < 3U; i++) {
        env_rgb[i] = RenderDl_LerpByte(entity->env_rgb[i], color_cfg->target_env_rgb[i], life_t);
    }
    for (i = 0U; i < 3U; i++) {
        prim_rgb[i] = RenderDl_LerpByte(entity->prim_rgb[i], color_cfg->target_prim_rgb[i], life_t);
    }

    if ((type_desc->flags & RENDER_DL_PART03_TYPE_FLAG_COLOR_SWAP) != 0U) {
        if ((entity->flags & RENDER_DL_PART03_ENTITY_FLAG_ALT_SWAP) != 0U) {
            swap_mode = 2;
        } else if (gRenderState_0112 == 2U) {
            swap_mode = 1;
        }
    }

    Boot_Update_0060(tex_handle, &tex_info);
    frame_idx = RenderDl_SelectTextureFrame(entity, type_desc, &tex_info, &age_frames);

    frame_buf_idx = RenderDl_ReadWord(kBootTable_0027);
    if ((entity->flags & RENDER_DL_PART03_ENTITY_FLAG_RENDERED) == 0U) {
        s32 cam_ctx_addr = 0;
        f32 view_abs_depth = 0.0f;

        if (RenderDl_ReadWord(gRenderState_0111) == 1U) {
            DlSpriteColorTeardownCamera *world_cam = (DlSpriteColorTeardownCamera *)(uintptr_t)gWorldState_0089;
            Vec3f world_view_pos;

            Math_Calc_0022(&world_cam->view_mtx, &entity->header.pos, &world_view_pos);
            view_abs_depth = (world_view_pos.z < 0.0f) ? -world_view_pos.z : world_view_pos.z;
            cam_ctx_addr = gWorldState_0089;
        }

        RenderDl_Dispatch_0009(entity, &entity->mtx_slots[frame_buf_idx], cam_ctx_addr, view_abs_depth);
        entity->frame_idx_132 = (s8)frame_idx;
        entity->flags |= RENDER_DL_PART03_ENTITY_FLAG_RENDERED;
    }

    Math_Calc_0022(&camera->view_mtx, &entity->header.pos, &cam_view_pos);
    cam_abs_depth = (cam_view_pos.z < 0.0f) ? -cam_view_pos.z : cam_view_pos.z;

    if (RenderDl_ReadWord(gRenderState_0111) == 1U) {
        RenderDl_EmitRdpCmd(
            RENDER_DL_PART03_RDP_CMD_MTX_LOAD,
            (u32)(uintptr_t)&entity->mtx_slots[frame_buf_idx]
        );
    } else {
        s32 mtx_addr = Boot_Get_0054(&gRenderState_0100, 1);
        void *mtx_ptr;

        if (mtx_addr == 0) {
            Boot_Update_0015(0, tex_handle);
            return 0;
        }
        mtx_ptr = (SwarmFixedMtxWords *)(uintptr_t)(u32)mtx_addr;
        RenderDl_Dispatch_0009(entity, mtx_ptr, (s32)(uintptr_t)camera, cam_abs_depth);
        RenderDl_EmitRdpCmd(RENDER_DL_PART03_RDP_CMD_MTX_LOAD, (u32)mtx_addr);
    }

    clamped_y_flag = entity->flags & RENDER_DL_PART03_ENTITY_FLAG_CLAMPED_Y;
    tex_w = 1 << ((u32)tex_info.header->width_log2 +
                  (((type_desc->flags & RENDER_DL_PART03_TYPE_FLAG_TEX_W_DOUBLE) != 0U) ? 7U : 6U));
    tex_h = 1 << ((u32)tex_info.header->height_log2 +
                  (((type_desc->flags & RENDER_DL_PART03_TYPE_FLAG_TEX_H_DOUBLE) != 0U) ? 7U : 6U));

    Boot_Dispatch_0056(
        (s32)(uintptr_t)&entity->tex_desc_104,
        (s32)(uintptr_t)tex_handle,
        frame_idx,
        0,
        tex_w,
        tex_h,
        1,
        1,
        0
    );

    if (tex_info.header->format < 2U) {
        Boot_Get_0062(0x18);
    } else if (tex_info.header->format == 3U) {
        Boot_Get_0062(0x1D);
    }

    tex_scale_arg = ((u32)tex_w << 16) | ((u32)tex_h & 0xFFFFU);
    if (clamped_y_flag != 0U) {
        Boot_Get_0063(0x0F);
        RenderDl_EmitRdpCmd(RENDER_DL_PART03_RDP_CMD_TEXTURE_ON, tex_scale_arg);
    } else {
        u32 world_flags = RenderDl_ReadWord(gWorldState_0093);
        s32 other_mode;

        if ((type_desc->flags & RENDER_DL_PART03_TYPE_FLAG_SUB_MODE) != 0U &&
            type_desc->sub_cfg_38->mode_0e != 4) {
            other_mode = 0x0F;
        } else if ((type_desc->flags & RENDER_DL_PART03_TYPE_FLAG_WORLD_MODE) != 0U) {
            other_mode = ((world_flags & RENDER_DL_PART03_WORLD_FLAG_ALT_MODE) != 0U) ? 0x11 : 0x0D;
        } else {
            other_mode = ((world_flags & RENDER_DL_PART03_WORLD_FLAG_ALT_MODE) != 0U) ? 0x12 : 0x13;
        }
        Boot_Get_0063(other_mode);
    }

    alpha = RenderDl_ComputeAlpha(entity, type_desc, camera, age_frames, cam_abs_depth);

    if (tex_info.header->format == 3U) {
        RenderDl_EmitRdpCmd(
            RENDER_DL_PART03_RDP_CMD_SETENVCOLOR,
            RenderDl_PackSwappedRgba(env_rgb, swap_mode, 0xFFU)
        );
    }

    RenderDl_EmitRdpCmd(RENDER_DL_PART03_RDP_CMD_VTX_QUAD, (u32)(uintptr_t)&gRenderState_0060);
    if (clamped_y_flag != 0U) {
        RenderDl_EmitRdpCmd(RENDER_DL_PART03_RDP_CMD_TEXTURE_ON, tex_scale_arg);
    }

    entity->alpha_f_17c = (f32)((alpha * (s32)entity->alpha_1bc) >> 8);
    RenderDl_EmitRdpCmd(
        RENDER_DL_PART03_RDP_CMD_SETPRIMCOLOR,
        RenderDl_PackSwappedRgba(prim_rgb, swap_mode, (u8)((u32)entity->alpha_f_17c & 0xFFU))
    );

    RenderDl_EmitRdpCmd(RENDER_DL_PART03_RDP_CMD_TRI_QUAD, RENDER_DL_PART03_RDP_TRI_QUAD_PARAM);
    Boot_Update_0015(0, tex_handle);
    return 0;
}

void RenderDl_Update_0012(s32 p1,
                          void * p2,
                          u8 p3,
                          u8 p4,
                          s32 p5,
                          s32 p6,
                          s32 p7,
                          s32 p8,
                          s32 p9,
                          s32 p10,
                          s32 p11,
                          s32 p12,
                          s32 p13,
                          s32 p14,
                          s32 p15,
                          f64 p16) {
    /* Mid-function tail of RenderDl_Dispatch_0011 split at a branch delay slot; has no direct callers. */
    (void)p1;
    (void)p2;
    (void)p3;
    (void)p4;
    (void)p5;
    (void)p6;
    (void)p7;
    (void)p8;
    (void)p9;
    (void)p10;
    (void)p11;
    (void)p12;
    (void)p13;
    (void)p14;
    (void)p15;
    (void)p16;
}

void RenderDl_Update_0013(void * p1, void * p2) {
    DlSpriteColorTeardownPool *pool = p1;
    DlSpriteColorTeardownEntity *entity = p2;
    DlSpriteColorTeardownEntity *attached;

    if ((entity->flags & RENDER_DL_PART03_ENTITY_FLAG_POOL_ALLOC) == 0U ||
        (entity->flags & RENDER_DL_PART03_ENTITY_FLAG_NO_REMOVE) != 0U) {
        return;
    }

    if (entity->header.instance_id == RENDER_DL_PART03_ID_PLAYER_LINK) {
        PlayerMove_Get_0100((s32)(uintptr_t)entity);
    }

    attached = entity->attached_110;
    if (attached != NULL &&
        attached->header.kind_00 == RENDER_DL_PART03_ENTITY_KIND_ATTACHED &&
        (attached->flags & RENDER_DL_PART03_ENTITY_FLAG_POOL_ALLOC) != 0U &&
        (attached->header.instance_id == RENDER_DL_PART03_ID_ATTACH_A ||
         attached->header.instance_id == RENDER_DL_PART03_ID_ATTACH_B)) {
        RenderDl_Update_0013(&gAnimState_0040, attached);
        RenderDl_Update_0040(attached);
    }

    RenderDl_Update_0040(entity);

    if (entity->fx_active_1bd != 0U) {
        RenderDl_Update_0036(entity);
        RenderFx_Update_0003(&gRenderState_0107, entity);
    }

    if (entity->anim_node_120 != NULL) {
        Anim_Update_0054((s32)(uintptr_t)&gAnimState_0046, entity->anim_node_120);
        entity->anim_node_120 = NULL;
    }

    if (entity->ref_count_118 != NULL) {
        *entity->ref_count_118 -= 1;
    }

    entity->flags &= RENDER_DL_PART03_ENTITY_FLAG_CLEAR_MASK;
    ListHead_Remove(entity->owner_list, entity);
    entity->owner_list = NULL;
    CoreList_Get_0001(&pool->free_list, (s32)(uintptr_t)entity);

    if ((entity->flags & RENDER_DL_PART03_ENTITY_FLAG_ACTIVE_LIST) != 0U) {
        ListHead_Remove(&pool->active_list, entity);
    }
}
