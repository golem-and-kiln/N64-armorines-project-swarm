/* Scene light pool management, color hue/brightness utilities, and entity display-list/oscillation updates. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/scene_light_pool_color.h"

static s32 Anim_FloatToBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static u8 Anim_ScaleLightByte(u8 channel, f32 intensity) {
    f32 scaled = (f32)channel * intensity;

    if (scaled >= ANIM_U32_HIGH_BIT_F32) {
        return (u8)((u32)(s32)(scaled - ANIM_U32_HIGH_BIT_F32) | 0x80000000U);
    }
    return (u8)(s32)scaled;
}

static u32 Anim_MaxRgbChannel(u32 r, u32 g, u32 b) {
    u32 max_val = r;

    if (max_val < g) {
        max_val = g;
    }
    if (max_val < b) {
        max_val = b;
    }
    return max_val;
}

static void Anim_IntegrateOscAxis(
    Vec3f *vel,
    Vec3f *axis,
    f32 *phase,
    f32 freq,
    f32 amp,
    f32 dt_scale,
    f32 frame_dt
) {
    f32 phase_step = freq * dt_scale * frame_dt;

    if (amp > 0.0f) {
        Vec3f prev_offset;
        Vec3f next_offset;
        f32 next_phase;

        Math_Calc_0008(&prev_offset, axis, sinf(*phase) * amp * dt_scale);
        next_phase = *phase + phase_step;
        *phase = next_phase;
        Math_Calc_0008(&next_offset, axis, sinf(next_phase) * amp * dt_scale);
        Math_Calc_0007(vel, vel, &prev_offset);
        Math_Calc_0006(vel, vel, &next_offset);
    } else {
        *phase += phase_step;
    }
}

void Anim_Update_0049(s32 cam_ctx_addr) {
    const AnimCameraViewCtx *cam_ctx = (const AnimCameraViewCtx *)(uintptr_t)(u32)cam_ctx_addr;
    AnimLightNode *node = (AnimLightNode *)(uintptr_t)(u32)Anim_Stub_0055(&gAnimState_0046);
    AnimRdpCommand *dl_cmd;
    void *light_slots_raw = gAnimState_0020;
    AnimLightSlot *light_slots = light_slots_raw;
    s32 slot_idx;

    if (node == NULL) {
        dl_cmd = (AnimRdpCommand *)(uintptr_t)gBootState_0044;
        gBootState_0044 += sizeof(AnimRdpCommand);
        dl_cmd->w0 = ANIM_RDP_CMD_GEOM_DISABLE_LIGHTS;
        dl_cmd->w1 = 0U;
        gAnimState_0030 += ANIM_LIGHT_TABLE_STEP;
        return;
    }

    dl_cmd = (AnimRdpCommand *)(uintptr_t)gBootState_0044;
    gBootState_0044 += sizeof(AnimRdpCommand);
    dl_cmd->w0 = ANIM_RDP_CMD_GEOM_ENABLE_LIGHTS;
    dl_cmd->w1 = ANIM_RDP_GEOM_LIGHT_MODE_BIT;

    for (slot_idx = 0; slot_idx < ANIM_LIGHT_SLOT_COUNT; slot_idx++) {
        s32 table_idx = slot_idx + gAnimState_0030;
        AnimLightSlot *dst = &light_slots[table_idx];

        if (node != NULL && node->active != 0) {
            const AnimLightDesc *desc = node->desc;
            Vec3f local_pos;
            Vec3f view_pos;
            Matrix4f view_mtx_copy = cam_ctx->view_mtx;

            local_pos.x = (f32)node->pos_x;
            local_pos.y = (f32)node->pos_y;
            local_pos.z = (f32)node->pos_z;
            Math_Calc_0022(&view_mtx_copy, &local_pos, &view_pos);

            dst->dir_x = (s16)(-(s32)view_pos.x);
            dst->dir_y = (s16)((s32)view_pos.y);
            dst->dir_z = (s16)(-(s32)view_pos.z);

            dst->color_a = Anim_ScaleLightByte(desc->color_a, node->intensity);
            dst->color_r = Anim_ScaleLightByte(desc->color_r, node->intensity);
            dst->color_g = Anim_ScaleLightByte(desc->color_g, node->intensity);
            dst->color_b = Anim_ScaleLightByte(desc->color_b, node->intensity);

            dst->range_or_flag = (s16)desc->radius;
            dst->param_0e = ANIM_LIGHT_SLOT_DEFAULT_WEIGHT;
            dst->param_0c = (s16)desc->param_02;
        } else {
            dst->range_or_flag = ANIM_LIGHT_SLOT_INACTIVE;
        }

        if (node != NULL) {
            node = Anim_Get_0056(&gAnimState_0046, node);
        }

        dl_cmd = (AnimRdpCommand *)(uintptr_t)gBootState_0044;
        gBootState_0044 += sizeof(AnimRdpCommand);
        dl_cmd->w0 = (((((u32)(slot_idx + 1) * 2U) + 0x0AU) & 0xFFU) << 8) | ANIM_RDP_CMD_MOVEMEM_LIGHT_BASE;
        dl_cmd->w1 = (u32)(uintptr_t)dst;
    }

    gAnimState_0030 += ANIM_LIGHT_TABLE_STEP;
}

s32 Anim_Get_0050(void) {
    void *table_raw = kAnimTable_0005;
    s32 *slot_base = table_raw;
    s32 prev = *slot_base;

    gAnimState_0030 = prev;
    if (prev == 0) {
        *slot_base = 0x20;
    } else {
        *slot_base = 0;
    }
    return 0x20;
}

void Anim_Update_0051(void *light_list_ptr, f32 pos_x, f32 pos_y, f32 pos_z, s32 accum_vec_addr, void *out_weight_ptr) {
    AnimLightNode *const *head_ptr = light_list_ptr;
    AnimLightNode *node = *head_ptr;
    Vec3f *accum_vec = (Vec3f *)(uintptr_t)(u32)accum_vec_addr;
    f32 *out_weight = out_weight_ptr;

    while (node != NULL) {
        if (node->active != 0) {
            f32 dx = pos_x - (f32)node->pos_x;
            f32 dy = pos_y - (f32)node->pos_y;
            f32 dz = pos_z - (f32)node->pos_z;
            f32 manhattan_dist = ABS(dx) + ABS(dy) + ABS(dz);
            f32 radius = (f32)node->desc->radius;

            if (manhattan_dist < radius) {
                Vec3f push_dir;
                f32 ratio = (f32)(ANIM_UNIT_F64 - (f64)(manhattan_dist / radius));
                f64 weight_delta = (f64)ratio * ANIM_LIGHT_FORCE_SCALE;

                push_dir.x = (f32)node->pos_x - pos_x;
                push_dir.y = (f32)node->pos_y - pos_y;
                push_dir.z = (f32)node->pos_z - pos_z;
                Math_Update_0011(&push_dir);
                Math_Calc_0008(&push_dir, &push_dir, (f32)weight_delta);
                Math_Calc_0006(accum_vec, accum_vec, &push_dir);
                *out_weight = (f32)((f64)*out_weight - weight_delta);
            }
        }
        node = node->next;
    }
}

void *Anim_Update_0052(void *pool_ptr) {
    /* NOTE: In MIPS asm, $a1 is forwarded untouched from callers to RenderSet_Get_0007;
     * game_api.h and lifted callers currently expose a 1-arg signature. */
    s32 node_addr = Anim_Update_0053((s32)(uintptr_t)pool_ptr, RenderSet_Get_0007(gSceneRegistry, 0));
    AnimLightNode *node = (AnimLightNode *)(uintptr_t)(u32)node_addr;

    return node;
}

s32 Anim_Update_0053(s32 pool_addr, s32 light_desc_addr) {
    AnimLightPool *pool = (AnimLightPool *)(uintptr_t)(u32)pool_addr;
    AnimLightNode *node = (AnimLightNode *)(uintptr_t)(u32)pool->free_list.head;

    if (node != NULL) {
        ListHead_Remove(&pool->free_list, node);
        CoreList_Get_0001(&pool->active_list, (s32)(uintptr_t)node);
        node->desc = (AnimLightDesc *)(uintptr_t)(u32)light_desc_addr;
        node->active = 0;
    }
    return (s32)(uintptr_t)node;
}

void Anim_Update_0054(s32 pool_addr, void *node_ptr) {
    AnimLightPool *pool = (AnimLightPool *)(uintptr_t)(u32)pool_addr;
    AnimLightNode *node = node_ptr;

    node->active = 0;
    ListHead_Remove(&pool->active_list, node);
    CoreList_Get_0001(&pool->free_list, (s32)(uintptr_t)node);
}

s32 Anim_Stub_0055(void *pool_ptr) {
    const AnimLightPool *pool = pool_ptr;

    return (s32)pool->active_list.head;
}

void *Anim_Get_0056(void *pool_ptr, void *node_ptr) {
    const AnimLightNode *node = node_ptr;

    (void)pool_ptr;
    return node->next;
}

void Anim_Stub_0057(void *slot_ptr) {
    AnimUnitVecSlot *slot = slot_ptr;

    slot->vec.x = 0.0f;
    slot->vec.y = 0.0f;
}

void Anim_Stub_0058(void) {
}

void Anim_Update_0059(void *slot_ptr, void *dir_ptr) {
    AnimUnitVecSlot *slot = slot_ptr;
    const Vec3f *src_dir = dir_ptr;

    slot->vec = *src_dir;
    Math_Update_0011(&slot->vec);
}

void Anim_Get_0060(
    s8 hue_shift,
    s8 red_in,
    s8 green_in,
    s8 blue_in,
    void *out_red_ptr,
    void *out_green_ptr,
    void *out_blue_ptr
) {
    u8 *out_r = out_red_ptr;
    u8 *out_g = out_green_ptr;
    u8 *out_b = out_blue_ptr;
    u32 r_in = (u32)(u8)red_in;
    u32 g_in = (u32)(u8)green_in;
    u32 b_in = (u32)(u8)blue_in;

    if (hue_shift != 0) {
        s32 shift = (s32)hue_shift;
        s32 primary_span;
        s32 weight_keep;
        s32 weight_prev;
        s32 weight_next;
        s32 prev_span;
        s32 mix_r;
        s32 mix_g;
        s32 mix_b;
        u32 in_max;
        s32 mix_max;

        if (shift < 0) {
            primary_span = shift + ANIM_HUE_SECTOR_SPAN;
        } else {
            primary_span = ANIM_HUE_SECTOR_SPAN - shift;
        }
        weight_keep = (primary_span >= 0) ? (primary_span * ANIM_HUE_WEIGHT_SCALE) : 0;

        prev_span = (shift < -ANIM_HUE_SECTOR_SPAN) ? (shift + ANIM_HUE_DOUBLE_SPAN) : (-shift);
        weight_prev = (prev_span >= 0) ? (prev_span * ANIM_HUE_WEIGHT_SCALE) : 0;

        if (shift >= (ANIM_HUE_SECTOR_SPAN + 1)) {
            weight_next = (ANIM_HUE_DOUBLE_SPAN - shift) * ANIM_HUE_WEIGHT_SCALE;
        } else if (shift >= 0) {
            weight_next = shift * ANIM_HUE_WEIGHT_SCALE;
        } else {
            weight_next = 0;
        }

        mix_r = (weight_prev * (s32)b_in) + (weight_keep * (s32)r_in) + (weight_next * (s32)g_in);
        mix_g = (weight_prev * (s32)r_in) + (weight_keep * (s32)g_in) + (weight_next * (s32)b_in);
        mix_b = (weight_prev * (s32)g_in) + (weight_keep * (s32)b_in) + (weight_next * (s32)r_in);

        in_max = Anim_MaxRgbChannel(r_in, g_in, b_in);

        mix_max = mix_b;
        if (mix_max < mix_g) {
            mix_max = mix_g;
        }
        if (mix_max < mix_r) {
            mix_max = mix_r;
        }

        if (mix_max != 0) {
            *out_r = (u8)((mix_r * (s32)in_max) / mix_max);
            *out_g = (u8)((mix_g * (s32)in_max) / mix_max);
            *out_b = (u8)((mix_b * (s32)in_max) / mix_max);
            return;
        }
    }

    *out_r = (u8)r_in;
    *out_g = (u8)g_in;
    *out_b = (u8)b_in;
}

void Anim_Get_0061(
    s32 blend_amount,
    s8 red_in,
    s8 green_in,
    s8 blue_in,
    void *out_red_ptr,
    void *out_green_ptr,
    void *out_blue_ptr
) {
    u8 *out_r = out_red_ptr;
    u8 *out_g = out_green_ptr;
    u8 *out_b = out_blue_ptr;
    u32 r_in = (u32)(u8)red_in;
    u32 g_in = (u32)(u8)green_in;
    u32 b_in = (u32)(u8)blue_in;
    u32 blend = (u32)blend_amount & ANIM_COLOR_MAX_BYTE;

    if (blend != 0U) {
        u32 inv_blend = ANIM_COLOR_MAX_BYTE - blend;
        u32 max_ch = Anim_MaxRgbChannel(r_in, g_in, b_in);
        s32 white_term = (s32)(max_ch * blend);

        *out_r = (u8)(((s32)(r_in * inv_blend) + white_term) / ANIM_COLOR_MAX_BYTE);
        *out_g = (u8)(((s32)(g_in * inv_blend) + white_term) / ANIM_COLOR_MAX_BYTE);
        *out_b = (u8)(((s32)(b_in * inv_blend) + white_term) / ANIM_COLOR_MAX_BYTE);
        return;
    }

    *out_r = (u8)r_in;
    *out_g = (u8)g_in;
    *out_b = (u8)b_in;
}

void Anim_Get_0062(
    s32 fade_amount,
    s32 red_in,
    s32 green_in,
    s32 blue_in,
    void *out_red_ptr,
    void *out_green_ptr,
    void *out_blue_ptr
) {
    u8 *out_r = out_red_ptr;
    u8 *out_g = out_green_ptr;
    u8 *out_b = out_blue_ptr;
    u32 r_in = (u32)red_in & ANIM_COLOR_MAX_BYTE;
    u32 g_in = (u32)green_in & ANIM_COLOR_MAX_BYTE;
    u32 b_in = (u32)blue_in & ANIM_COLOR_MAX_BYTE;
    u32 fade = (u32)fade_amount & ANIM_COLOR_MAX_BYTE;

    if (fade != 0U) {
        s32 inv_fade = (s32)(ANIM_COLOR_MAX_BYTE - fade);

        *out_r = (u8)(((s32)r_in * inv_fade) / ANIM_COLOR_MAX_BYTE);
        *out_g = (u8)(((s32)g_in * inv_fade) / ANIM_COLOR_MAX_BYTE);
        *out_b = (u8)(((s32)b_in * inv_fade) / ANIM_COLOR_MAX_BYTE);
        return;
    }

    *out_r = (u8)r_in;
    *out_g = (u8)g_in;
    *out_b = (u8)b_in;
}

void Anim_Update_0063(void *entity_ptr, s32 model_arg, s32 render_param, s32 dl_flags) {
    SceneLightPoolColorEntity *entity = entity_ptr;
    const SceneLightPoolColorObjectType *type_desc = entity->type_desc;
    Vec3f dir_vec;
    Quat4f orient_quat;
    Vec3f out_pos;
    s32 out_sector;
    f32 offset_x;
    f32 offset_y;

    if ((type_desc->flags & ANIM_TYPE_FLAG_GLOBAL_DIR) != 0U) {
        void *global_dir_raw = gAnimState_0038;
        const Vec3f *global_dir = global_dir_raw;

        dir_vec = *global_dir;
    } else {
        dir_vec = entity->vel;
    }

    Math_Update_0004(&orient_quat, &dir_vec);

    offset_x = (type_desc->model_ctx == 0) ? entity->ang_rot.x : 0.0f;
    offset_y = (type_desc->model_ctx == 0) ? entity->ang_rot.y : 0.0f;

    if (offset_x == 0.0f && offset_y == 0.0f) {
        out_pos = entity->pos;
        out_sector = (s32)(uintptr_t)entity->surface;
    } else {
        Vec3f local_offset;
        Vec3f rotated_offset;
        Vec3f world_offset;
        Vec3f target_pos;
        Matrix4f roll_mtx;
        void *attach_mtx;
        AnimPoseScratchBuffer pose_scratch;

        local_offset.x = -offset_x;
        local_offset.y = -offset_y;
        local_offset.z = 0.0f;

        Math_Update_0041(&roll_mtx, Anim_FloatToBits(entity->ang_rot.z));
        Math_Calc_0022(&roll_mtx, &local_offset, &rotated_offset);

        attach_mtx = RenderDl_Dispatch_0007(entity, 0);
        if (attach_mtx != NULL) {
            Math_Calc_0022(attach_mtx, &rotated_offset, &world_offset);
        } else {
            world_offset = rotated_offset;
        }

        Math_Calc_0006(&target_pos, &world_offset, &entity->pos);
        gAnimState_0031 = (s32)(uintptr_t)&pose_scratch;
        if (entity->surface != NULL) {
            AnimPose_Update_0171(
                entity,
                target_pos.x,
                target_pos.y,
                target_pos.z,
                &out_pos,
                &out_sector,
                0,
                0
            );
        } else {
            out_pos = target_pos;
            out_sector = 0;
        }
        gAnimState_0031 = (s32)(uintptr_t)gRenderState_0085;
    }

    RenderDl_Dispatch_0014(
        &gAnimState_0040,
        entity,
        entity->owner_114,
        entity->ref_count_ptr_118,
        entity->target_11c,
        model_arg,
        Anim_FloatToBits(dir_vec.x),
        Anim_FloatToBits(dir_vec.y),
        Anim_FloatToBits(dir_vec.z),
        Anim_FloatToBits(orient_quat.x),
        Anim_FloatToBits(orient_quat.y),
        Anim_FloatToBits(orient_quat.z),
        Anim_FloatToBits(orient_quat.w),
        Anim_FloatToBits(out_pos.x),
        Anim_FloatToBits(out_pos.y),
        Anim_FloatToBits(out_pos.z),
        out_sector,
        render_param,
        dl_flags | (s32)(entity->flags & ANIM_ENTITY_DL_FLAG_MASK)
    );
}

void Anim_Update_0064(void *entity_ptr, f32 frame_scale) {
    SceneLightPoolColorEntity *entity = entity_ptr;
    void *cam_raw = kCameraTable_0008;
    const SwarmCameraTick *cam_tick = cam_raw;
    f32 ramp_frames = (f32)entity->type_desc->osc_cfg->ramp_frames;
    f32 ramp_scale = ANIM_UNIT_F32;
    f32 dt_scale;
    Vec3f dir_copy;
    Vec3f up_vec;

    if (entity->lifetime_124 < ramp_frames) {
        ramp_scale = entity->lifetime_124 / ramp_frames;
    }
    dt_scale = ramp_scale * frame_scale;
    dir_copy = entity->dir;

    if (entity->osc_amp_x > 0.0f) {
        Vec3f lateral_axis;

        up_vec.x = 0.0f;
        up_vec.y = ANIM_UNIT_F32;
        up_vec.z = 0.0f;
        Math_Calc_0010(&lateral_axis, &up_vec, &dir_copy);
        Anim_IntegrateOscAxis(
            &entity->vel,
            &lateral_axis,
            &entity->osc_phase_x,
            entity->osc_freq_x,
            entity->osc_amp_x,
            dt_scale,
            cam_tick->delta_time
        );
    } else {
        entity->osc_phase_x += entity->osc_freq_x * dt_scale * cam_tick->delta_time;
    }

    if (entity->osc_amp_y > 0.0f) {
        Vec3f right_axis;
        Vec3f vert_axis;

        up_vec.x = 0.0f;
        up_vec.y = ANIM_UNIT_F32;
        up_vec.z = 0.0f;
        Math_Calc_0010(&right_axis, &up_vec, &dir_copy);
        Math_Calc_0010(&vert_axis, &right_axis, &dir_copy);
        Anim_IntegrateOscAxis(
            &entity->vel,
            &vert_axis,
            &entity->osc_phase_y,
            entity->osc_freq_y,
            entity->osc_amp_y,
            dt_scale,
            cam_tick->delta_time
        );
    } else {
        entity->osc_phase_y += entity->osc_freq_y * dt_scale * cam_tick->delta_time;
    }
}
