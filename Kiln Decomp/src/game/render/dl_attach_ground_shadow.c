/* Display-list entity attachment transforms, matrix/billboard dispatch, and ground shadow rendering. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/dl_attach_ground_shadow.h"

#define RENDER_DL_DEPTH_START          16.0f
#define RENDER_DL_DEPTH_INV_RANGE      0.0004921259824186563f
#define RENDER_DL_FOV_BASE             47.5f
#define RENDER_DL_FOV_BLEND            0.25f
#define RENDER_DL_FOV_INV_BASE         0.021052632480859756f
#define RENDER_DL_HALF_PI              1.5707964897155762f
#define RENDER_DL_PI                   3.1415929794311523f
#define RENDER_DL_SURFACE_BIAS         5.119999885559082f
#define RENDER_DL_FLOOR_SNAP_BIAS      1.0240000486373901f
#define RENDER_DL_INV_255              0.003921568859368563f
#define RENDER_DL_MODEL_SCALE          0.0341796875f
#define RENDER_DL_SPRITE_SCALE_Z       10.239999771118164f
#define RENDER_DL_WORLD_LIMIT          20000.0f
#define RENDER_DL_WOBBLE_INV_127       0.007874015718698502f
#define RENDER_DL_WOBBLE_MAX_RAD       0.0872664749622345f
#define RENDER_DL_WOBBLE_FREQ_X        18.849557876586914f
#define RENDER_DL_WOBBLE_FREQ_Y        43.9822998046875f
#define RENDER_DL_SHADOW_PROBE_LIFT    10.239999771118164f
#define RENDER_DL_SHADOW_PROBE_DEPTH   102400.0f
#define RENDER_DL_SHADOW_TILT_RAD      0.7853982448577881f
#define RENDER_DL_SHADOW_FADE_RATE     0.30517578125f
#define RENDER_DL_SHADOW_ALPHA_BASE    200.0f
#define RENDER_DL_SHADOW_ALPHA_MAX     255.0f
#define RENDER_DL_SHADOW_BASE_SCALE    7.679999828338623f
#define RENDER_DL_SHADOW_MODEL_MULT    8.0f
#define RENDER_DL_SHADOW_SHRINK_RATE   0.10000000149011612f

static s32 RenderDl_FloatBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void RenderDl_EmitRdpCmd(u32 w0, u32 w1) {
    SwarmRdpCommand *cmd = (SwarmRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static f32 RenderDl_ComputeDepthScale(const DlAttachGroundShadowObjectType *type_desc,
                                      s32 cam_ctx_addr,
                                      f32 abs_depth) {
    DlAttachGroundShadowCamCtx *cam_ctx;
    f32 depth_scale;
    f32 cam_fov;
    f32 fov_adj;

    if (cam_ctx_addr == 0) {
        return 1.0f;
    }

    cam_ctx = (DlAttachGroundShadowCamCtx *)(uintptr_t)(u32)cam_ctx_addr;
    if ((type_desc->flags & RENDER_DL_PART02_TYPE_FLAG_DEPTH_SCALE) != 0U) {
        f32 t = (abs_depth - RENDER_DL_DEPTH_START) * RENDER_DL_DEPTH_INV_RANGE;
        f32 min_scale = type_desc->scale_cfg_24->min_depth_scale_1c;
        f32 max_scale = type_desc->scale_cfg_24->max_depth_scale_20;

        if (t < 0.0f) {
            t = 0.0f;
        } else if (t > 1.0f) {
            t = 1.0f;
        }
        depth_scale = abs_depth * (min_scale + ((max_scale - min_scale) * t));
    } else {
        depth_scale = 1.0f;
    }

    cam_fov = cam_ctx->fov_6c;
    fov_adj = (RENDER_DL_FOV_BASE - cam_fov) * RENDER_DL_FOV_BLEND;
    return (depth_scale * RENDER_DL_FOV_INV_BASE) * (cam_fov + fov_adj);
}

static void RenderDl_ApplyOscillation(const DlAttachGroundShadowEntity *entity,
                                      const DlAttachGroundShadowObjectType *type_desc,
                                      Vec3f *world_pos) {
    s8 ramp_frames = type_desc->osc_cfg_2c->ramp_frames_18;
    f32 ramp_scale = 1.0f;
    f32 ramp_den = (f32)ramp_frames;
    Vec3f dir_copy = entity->dir_158;
    Vec3f up_axis = { 0.0f, 1.0f, 0.0f };
    Vec3f lateral_axis;
    Vec3f ortho_axis;
    Vec3f offset;

    if (entity->age_124 < ramp_den) {
        ramp_scale = entity->age_124 / ramp_den;
    }

    if (entity->osc_amp_x_190 < 0.0f) {
        f32 amp = sinf(entity->osc_phase_x_180) * (-entity->osc_amp_x_190) * ramp_scale;

        Math_Calc_0010(&lateral_axis, &up_axis, &dir_copy);
        Math_Calc_0008(&offset, &lateral_axis, amp);
        Math_Calc_0006(world_pos, world_pos, &offset);
    }

    if (entity->osc_amp_y_194 < 0.0f) {
        f32 amp = sinf(entity->osc_phase_y_184) * (-entity->osc_amp_y_194) * ramp_scale;

        Math_Calc_0010(&ortho_axis, &up_axis, &dir_copy);
        Math_Calc_0010(&lateral_axis, &ortho_axis, &dir_copy);
        Math_Calc_0008(&offset, &lateral_axis, amp);
        Math_Calc_0006(world_pos, world_pos, &offset);
    }
}

static void RenderDl_BuildLocalMatrix(const DlAttachGroundShadowEntity *entity,
                                      const DlAttachGroundShadowObjectType *type_desc,
                                      const Vec3f *world_rot,
                                      f32 height_offset,
                                      Matrix4f *model_mtx) {
    if (type_desc->model_ctx != 0) {
        if (entity->anim_mode == -7) {
            Matrix4f orient_mtx;
            Matrix4f basis_mtx;
            Vec3f basis_x;
            Vec3f basis_y;
            Vec3f basis_z;
            Vec3f up_axis = { 0.0f, 1.0f, 0.0f };

            Math_Update_0030(
                &orient_mtx,
                RenderDl_FloatBits(entity->orient_164.x + RENDER_DL_HALF_PI),
                RenderDl_FloatBits(entity->orient_164.y),
                RenderDl_FloatBits(entity->orient_164.z)
            );
            if ((world_rot->x == 0.0f) && (world_rot->y == 0.0f) && (world_rot->z == 0.0f)) {
                basis_z = entity->dir_158;
            } else {
                basis_z = *world_rot;
            }
            Math_Update_0011(&basis_z);
            Math_Calc_0010(&basis_x, &up_axis, &basis_z);
            Math_Calc_0010(&basis_y, &basis_x, &basis_z);
            Math_Calc_0020(&basis_mtx);
            Math_Update_0011(&basis_x);
            Math_Update_0011(&basis_y);
            Math_Update_0011(&basis_z);
            basis_mtx.m[0][0] = basis_x.x;
            basis_mtx.m[0][1] = basis_x.y;
            basis_mtx.m[0][2] = basis_x.z;
            basis_mtx.m[1][0] = basis_y.x;
            basis_mtx.m[1][1] = basis_y.y;
            basis_mtx.m[1][2] = basis_y.z;
            basis_mtx.m[2][0] = basis_z.x;
            basis_mtx.m[2][1] = basis_z.y;
            basis_mtx.m[2][2] = basis_z.z;
            CoreCtx_Calc_0023(model_mtx, &orient_mtx, &basis_mtx);
        } else {
            Math_Update_0030(
                model_mtx,
                RenderDl_FloatBits(entity->orient_164.x),
                RenderDl_FloatBits(entity->orient_164.y + RENDER_DL_PI),
                RenderDl_FloatBits(entity->orient_164.z)
            );
        }
    } else {
        Math_Update_0041(model_mtx, RenderDl_FloatBits(entity->orient_164.z));
        if ((entity->orient_164.x != 0.0f) || (entity->orient_164.y != 0.0f)) {
            f32 tx = (type_desc->model_ctx == 0) ? -entity->orient_164.x : 0.0f;
            f32 ty = (type_desc->model_ctx == 0) ? -entity->orient_164.y : 0.0f;

            Math_Calc_0035(model_mtx, tx, ty, 0.0f);
        }
    }

    if (height_offset != 0.0f) {
        Math_Calc_0035(model_mtx, 0.0f, height_offset, 0.0f);
        Math_Calc_0036(model_mtx, 0.0f, -height_offset, 0.0f);
    }
}

void RenderDl_Update_0008(void * p1, void * p2, void * p3) {
    DlAttachGroundShadowEntity *entity = p1;
    Vec3f *out_pos = p2;
    Vec3f *out_rot = p3;
    Vec3f world_pos = entity->header.pos;
    Vec3f world_rot = entity->header.rot;

    if ((entity->flags & RENDER_DL_PART02_ENTITY_FLAG_ATTACH_BONE) != 0U) {
        u16 instance_id = entity->header.instance_id;
        DlAttachGroundShadowActor *attach_actor = entity->attach_actor_11c;

        if ((instance_id == 0x00A0U) ||
            (instance_id == 0x00A4U) ||
            ((instance_id >= 0x000CU) && (instance_id < 0x000EU)) ||
            ((instance_id >= 0x0190U) && (instance_id < 0x0192U))) {
            if (attach_actor->bone_mtx_table != NULL) {
                Matrix4f bone_mtx;

                CoreCtx_Calc_0028(&bone_mtx, &attach_actor->bone_mtx_table[entity->bone_index_1b5]);
                Math_Calc_0022(&bone_mtx, &entity->attach_offset_40, &world_pos);
                Math_Calc_0025(&bone_mtx, &entity->header.rot, &world_rot);
                entity->header.pos = world_pos;
                entity->dir_158 = world_rot;
            } else {
                world_pos = attach_actor->pos;
                entity->header.pos = world_pos;
            }
        }
        entity->header.surface = attach_actor->surface;
    }

    if ((entity->flags & RENDER_DL_PART02_ENTITY_FLAG_ATTACH_MTX) != 0U) {
        DlAttachGroundShadowActor *parent_actor = entity->parent_actor_114;
        Matrix4f *parent_mtx = ((parent_actor->status_flags & RENDER_DL_PART02_ACTOR_FLAG_OWNER_MTX) != 0U)
                                   ? &parent_actor->sub_obj_1bc->mtx_owner->mtx_150
                                   : &parent_actor->transform_mtx;

        Math_Calc_0022(parent_mtx, &entity->attach_offset_40, &world_pos);
        entity->header.pos = world_pos;
    }

    if (out_pos != NULL) {
        *out_pos = world_pos;
    }
    if (out_rot != NULL) {
        *out_rot = world_rot;
    }
}

s32 RenderDl_Dispatch_0009(void * p1, void * p2, s32 p3, f32 p4) {
    DlAttachGroundShadowEntity *entity = p1;
    void *out_fixed_mtx = p2;
    s32 cam_ctx_addr = p3;
    f32 abs_depth = p4;
    DlAttachGroundShadowObjectType *type_desc = entity->type_desc;
    f32 dist_scale = RenderDl_ComputeDepthScale(type_desc, cam_ctx_addr, abs_depth);
    f32 height_offset = 0.0f;
    Vec3f world_pos;
    Vec3f world_rot;
    Matrix4f model_mtx;
    Matrix4f view_model_mtx;
    Matrix4f final_mtx;
    void *attach_mtx;
    void *submit_mtx = &view_model_mtx;

    if ((type_desc->flags & RENDER_DL_PART02_TYPE_FLAG_HEIGHT_OFFSET) != 0U) {
        height_offset = (entity->scale_y_138 * entity->scale_factor_13c) * dist_scale;
    }

    RenderDl_Update_0008(entity, &world_pos, &world_rot);

    if (((entity->flags & RENDER_DL_PART02_ENTITY_FLAG_NO_OSC_MASK) == 0U) && (entity->age_124 > 0.0f)) {
        RenderDl_ApplyOscillation(entity, type_desc, &world_pos);
    }

    RenderDl_BuildLocalMatrix(entity, type_desc, &world_rot, height_offset, &model_mtx);

    entity->flags &= ~RENDER_DL_PART02_ENTITY_FLAG_CLAMPED_Y;
    switch (entity->anim_mode) {
        case -8:
            world_pos.x += entity->dir_158.x * RENDER_DL_SURFACE_BIAS;
            world_pos.y += entity->dir_158.y * RENDER_DL_SURFACE_BIAS;
            world_pos.z += entity->dir_158.z * RENDER_DL_SURFACE_BIAS;
            break;
        case -6:
        case -4:
        case -1:
            world_pos.y += height_offset;
            break;
        case -5:
            if (type_desc->surface_clamp_0a != 0) {
                f32 min_y = ActorFx_Update_0027(entity->header.surface, world_pos.x, world_pos.z) +
                            RENDER_DL_SURFACE_BIAS;
                if (world_pos.y <= min_y) {
                    world_pos.y = min_y;
                }
            }
            break;
        case -3:
            if (entity->header.surface != NULL) {
                f32 floor_y = ActorFx_Update_0027(entity->header.surface, world_pos.x, world_pos.z);

                if ((type_desc->flags & RENDER_DL_PART02_TYPE_FLAG_FLOOR_SNAP) != 0U) {
                    if (world_pos.y < (floor_y + RENDER_DL_FLOOR_SNAP_BIAS)) {
                        world_pos.y = floor_y;
                        entity->flags |= RENDER_DL_PART02_ENTITY_FLAG_CLAMPED_Y;
                    }
                } else {
                    f32 min_y = floor_y + RENDER_DL_SURFACE_BIAS;
                    if (world_pos.y <= min_y) {
                        world_pos.y = min_y;
                    }
                }
            }
            break;
        case -2:
            if (type_desc->surface_clamp_0a != 0) {
                f32 max_y = ActorFx_Update_0007(entity->header.surface, world_pos.x, world_pos.z) -
                            RENDER_DL_SURFACE_BIAS;
                if (max_y <= world_pos.y) {
                    world_pos.y = max_y;
                }
            }
            break;
        default:
            break;
    }

    Math_Update_0016(&world_pos, RENDER_DL_WORLD_LIMIT);

    if (((type_desc->flags & RENDER_DL_PART02_TYPE_FLAG_ALPHA_SCALE) != 0U) && (type_desc->alpha_scale_mode_08 == 1)) {
        dist_scale = (dist_scale * RENDER_DL_INV_255) * (f32)entity->alpha_1bc;
    }

    if (type_desc->model_ctx != 0) {
        f32 scale = (dist_scale * entity->scale_factor_13c) * RENDER_DL_MODEL_SCALE;

        Math_Calc_0037(
            &model_mtx,
            entity->scale_x_134 * scale,
            entity->scale_y_138 * scale,
            scale * RENDER_DL_SURFACE_BIAS
        );
        Math_Calc_0048(&model_mtx);
    } else {
        f32 scale = dist_scale * entity->scale_factor_13c;

        Math_Calc_0037(
            &model_mtx,
            entity->scale_x_134 * scale,
            entity->scale_y_138 * scale,
            scale * RENDER_DL_SPRITE_SCALE_Z
        );
    }

    attach_mtx = RenderDl_Dispatch_0007(entity, cam_ctx_addr);
    if (attach_mtx != NULL) {
        CoreCtx_Calc_0023(&view_model_mtx, &model_mtx, attach_mtx);
    } else {
        Math_Calc_0031(&view_model_mtx, &model_mtx);
    }

    Math_Calc_0036(&view_model_mtx, world_pos.x, world_pos.y, world_pos.z);

    if (((entity->flags & RENDER_DL_PART02_ENTITY_FLAG_WOBBLE) != 0U) &&
        (entity->bone_index_1b5 != 0) &&
        (entity->header.instance_id == 0x000CU)) {
        Matrix4f wobble_mtx;
        f32 norm = (f32)entity->bone_index_1b5 * RENDER_DL_WOBBLE_INV_127;
        f32 norm_sq = norm * norm;
        f32 wobble_amp = norm_sq * RENDER_DL_WOBBLE_MAX_RAD;
        f32 pitch_ang = wobble_amp * (sinf(norm_sq * RENDER_DL_WOBBLE_FREQ_X) * RENDER_DL_FOV_BLEND);
        f32 yaw_ang = wobble_amp * sinf(norm_sq * RENDER_DL_WOBBLE_FREQ_Y);

        Math_Calc_0027(&wobble_mtx, 0, 0, RenderDl_FloatBits(-RENDER_DL_SURFACE_BIAS));
        Math_Update_0045(&wobble_mtx, RenderDl_FloatBits(pitch_ang));
        Math_Update_0043(&wobble_mtx, RenderDl_FloatBits(yaw_ang));
        Math_Calc_0036(&wobble_mtx, 0.0f, 0.0f, RENDER_DL_SURFACE_BIAS);
        CoreCtx_Calc_0023(&final_mtx, &wobble_mtx, &view_model_mtx);
        submit_mtx = &final_mtx;
    }

    CoreCtx_Calc_0026(submit_mtx, out_fixed_mtx);
    return 0;
}

void RenderDl_Update_0010(void * p1) {
    DlAttachGroundShadowEntity *entity = p1;
    s32 shadow_mtx_addr = Boot_Get_0054(&gRenderState_0100, 1);
    DlAttachGroundShadowObjectType *type_desc;
    SwarmFixedMtxParts *shadow_mtx_ptr;
    Quat4f orient_quat;
    f32 ground_y;
    f32 height_above;
    f32 alpha;
    f32 shadow_scale;
    f32 clamped_scale;
    Vec3f shadow_pos;
    Matrix4f shadow_mtx;

    if (shadow_mtx_addr == 0) {
        return;
    }

    if (entity->header.surface != NULL) {
        ActorFx_Update_0013(&orient_quat, (s32)(uintptr_t)entity->header.surface);
        ground_y = AnimPose_Update_0123(entity);
    } else {
        DlAttachGroundShadowHeader probe = entity->header;
        void *hit_raw = gRenderState_0085;
        DlAttachGroundShadowShadowHit *hit = hit_raw;
        Quat4f cam_quat;
        Quat4f tilt_quat;
        f32 sin_tilt;

        probe.rot.x = 0.0f;
        probe.rot.y = 0.0f;
        probe.rot.z = 0.0f;
        probe.pos.y += RENDER_DL_SHADOW_PROBE_LIFT;
        RenderFx_Update_0078(
            &probe,
            probe.pos.x,
            probe.pos.y - RENDER_DL_SHADOW_PROBE_DEPTH,
            probe.pos.z,
            &gRenderState_0081
        );
        if (hit->active == 0) {
            return;
        }

        Math_Update_0004(&cam_quat, &hit->rot_e4);
        sin_tilt = sinf(RENDER_DL_SHADOW_TILT_RAD);
        gMathFloat_0003 = sin_tilt;
        tilt_quat.x = sin_tilt;
        tilt_quat.y = 0.0f;
        tilt_quat.z = 0.0f;
        tilt_quat.w = cosf(RENDER_DL_SHADOW_TILT_RAD);
        Math_Calc_0052(&orient_quat, &tilt_quat, &cam_quat);
        ground_y = hit->hit_y;
    }

    height_above = entity->header.pos.y - ground_y;
    alpha = RENDER_DL_SHADOW_ALPHA_BASE - (height_above * RENDER_DL_SHADOW_FADE_RATE);
    if (alpha < 0.0f) {
        alpha = 0.0f;
    } else if (alpha > RENDER_DL_SHADOW_ALPHA_MAX) {
        alpha = RENDER_DL_SHADOW_ALPHA_MAX;
    }

    type_desc = entity->type_desc;
    shadow_scale = entity->scale_factor_13c * RENDER_DL_SHADOW_BASE_SCALE;
    if (type_desc->model_ctx != 0) {
        shadow_scale *= RENDER_DL_SHADOW_MODEL_MULT;
    }
    shadow_scale *= type_desc->scale_cfg_24->shadow_scale_18;

    clamped_scale = shadow_scale - (height_above * RENDER_DL_SHADOW_SHRINK_RATE);
    if (clamped_scale > shadow_scale) {
        clamped_scale = shadow_scale;
    }
    if (clamped_scale < 0.0f) {
        clamped_scale = 0.0f;
    }

    if ((type_desc->flags & RENDER_DL_PART02_TYPE_FLAG_SHADOW_FADE) != 0U) {
        f32 max_life = (f32)entity->max_life_130;

        if (max_life > 0.0f) {
            alpha *= (max_life - entity->age_124) / max_life;
        }
    }

    shadow_pos.x = entity->header.pos.x;
    shadow_pos.y = ground_y;
    shadow_pos.z = entity->header.pos.z;
    Math_Update_0016(&shadow_pos, RENDER_DL_WORLD_LIMIT);

    Math_Calc_0054(&orient_quat, &shadow_mtx);
    Math_Calc_0037(&shadow_mtx, clamped_scale, 1.0f, clamped_scale);
    Math_Calc_0036(&shadow_mtx, shadow_pos.x, shadow_pos.y, shadow_pos.z);

    shadow_mtx_ptr = (SwarmFixedMtxParts *)(uintptr_t)(u32)shadow_mtx_addr;
    CoreCtx_Calc_0026(&shadow_mtx, shadow_mtx_ptr);

    RenderDl_EmitRdpCmd(RENDER_DL_PART02_RDP_CMD_PIPESYNC, 0U);
    RenderDl_EmitRdpCmd(
        RENDER_DL_PART02_RDP_CMD_SETOTHERMODE_H,
        RENDER_DL_PART02_RDP_SHADOW_OTHERMODE_LO
    );
    Boot_Update_0064(shadow_mtx_addr, 1, (s32)((u32)alpha & 0xFFU));
    RenderDl_EmitRdpCmd(RENDER_DL_PART02_RDP_CMD_PIPESYNC, 0U);
    RenderDl_EmitRdpCmd(RENDER_DL_PART02_RDP_CMD_SETOTHERMODE_H, 0U);
}
