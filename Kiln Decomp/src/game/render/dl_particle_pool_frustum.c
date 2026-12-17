/* Display-list particle/effect pool ticking, frustum-culled rendering, attachment predicates, and surface-hit dispatch. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/dl_particle_pool_frustum.h"

#include <math.h>
#include <string.h>

static s32 RenderDl_FloatBits(f32 value) {
    s32 bits = 0;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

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

static void RenderDl_UpdateEntityMatrix(DlParticlePoolFrustumEntity *entity, u32 frame_idx) {
    s32 cam_ctx_addr = 0;
    f32 abs_depth = 0.0f;

    if (RenderDl_ReadWord(gRenderState_0111) == 1U) {
        DlParticlePoolFrustumCamera *world_cam = (DlParticlePoolFrustumCamera *)(uintptr_t)(u32)gWorldState_0089;
        Vec3f view_pos;

        Math_Calc_0022(&world_cam->view_mtx, &entity->header.pos, &view_pos);
        abs_depth = (view_pos.z < 0.0f) ? -view_pos.z : view_pos.z;
        cam_ctx_addr = gWorldState_0089;
    }

    RenderDl_Dispatch_0009(entity, &entity->mtx_slots[frame_idx], cam_ctx_addr, abs_depth);
    entity->flags |= RENDER_DL_PART05_FLAG_RENDERED;
}

static void RenderDl_DispatchSurfaceHit(void *entity_ptr,
                                        s32 instance_arg,
                                        const Vec3f *hit_pos,
                                        s32 hit_surface,
                                        s32 mode_param) {
    DlParticlePoolFrustumEntity *entity = entity_ptr;
    void *hit_raw = gRenderState_0085;
    const DlParticlePoolFrustumHitState *hit_state = hit_raw;
    Vec3f rot;
    Quat4f quat;

    if ((entity->type_desc->flags & RENDER_DL_PART05_TYPE_GLOBAL_DIR) != 0U) {
        rot = hit_state->hit_dir;
    } else {
        rot = entity->header.rot;
    }

    Math_Update_0004(&quat, &rot);
    RenderDl_Dispatch_0014(
        &gAnimState_0040,
        entity,
        (s32)(uintptr_t)entity->parent_actor_114,
        entity->render_arg_118,
        (s32)(uintptr_t)entity->attach_actor_11c,
        instance_arg,
        RenderDl_FloatBits(rot.x),
        RenderDl_FloatBits(rot.y),
        RenderDl_FloatBits(rot.z),
        RenderDl_FloatBits(quat.x),
        RenderDl_FloatBits(quat.y),
        RenderDl_FloatBits(quat.z),
        RenderDl_FloatBits(quat.w),
        RenderDl_FloatBits(hit_pos->x),
        RenderDl_FloatBits(hit_pos->y),
        RenderDl_FloatBits(hit_pos->z),
        hit_surface,
        mode_param,
        (s32)((entity->flags & RENDER_DL_PART05_FLAG_DL_PROP_MASK) | 1U)
    );
}

void RenderDl_Update_0015(void * p1) {
    DlParticlePoolFrustumPool *pool = p1;
    DlParticlePoolFrustumEntity *pending[RENDER_DL_PART05_MAX_PENDING];
    s32 pending_count = 0;
    s32 bucket_idx;

    for (bucket_idx = 0; bucket_idx < RENDER_DL_PART05_BUCKET_UPDATE_CNT; bucket_idx++) {
        DlParticlePoolFrustumEntity *node =
            (DlParticlePoolFrustumEntity *)(uintptr_t)pool->bucket_lists[bucket_idx].head;

        while (node != NULL) {
            node->flags = (node->flags & ~RENDER_DL_PART05_FLAG_RENDERED) |
                          RENDER_DL_PART05_FLAG_PENDING_TICK;
            if (pending_count < RENDER_DL_PART05_MAX_PENDING) {
                pending[pending_count] = node;
                pending_count++;
            }
            node = node->bucket_next_1d0;
        }
    }

    if (RenderDl_ReadWord(gWorldState_0098) == 0U && gRenderState_0106 == 0) {
        void *cam_tick_raw = kCameraTable_0008;
        SwarmCameraTick *cam_tick = cam_tick_raw;
        void *bounds_raw = gWorldState_0077;
        const BBox3f *world_bounds = bounds_raw;
        f32 saved_dt = cam_tick->delta_time;
        s32 idx;

        cam_tick->delta_time = saved_dt * gAnimFloat_0013;

        for (idx = 0; idx < pending_count; idx++) {
            DlParticlePoolFrustumEntity *entity = pending[idx];
            s16 max_life;

            if ((entity->flags & RENDER_DL_PART05_FLAG_TICK_ACTIVE) !=
                RENDER_DL_PART05_FLAG_TICK_ACTIVE) {
                continue;
            }

            entity->flags &= RENDER_DL_PART05_FLAG_TICK_CLR_MASK;
            if (entity->anim_node_120 != NULL) {
                entity->anim_node_120->active = 0;
            }

            max_life = entity->max_life_130;
            if (entity->age_124 < (f32)max_life &&
                max_life != 1 &&
                (entity->flags & RENDER_DL_PART05_FLAG_COLLIDED) == 0U) {
                if (entity->header.pos.x < world_bounds->max.x &&
                    entity->header.pos.y < world_bounds->max.y &&
                    entity->header.pos.z < world_bounds->max.z &&
                    world_bounds->min.x <= entity->header.pos.x &&
                    world_bounds->min.y <= entity->header.pos.y &&
                    world_bounds->min.z <= entity->header.pos.z) {
                    Anim_Update_0067(entity);
                    if (entity->anim_node_120 != NULL) {
                        DlParticlePoolFrustumLightNode *light = entity->anim_node_120;

                        light->active = 1;
                        light->pos_x = (s16)(s32)entity->header.pos.x;
                        light->pos_y = (s16)(s32)entity->header.pos.y;
                        light->pos_z = (s16)(s32)entity->header.pos.z;
                        light->intensity = entity->alpha_f_17c * RENDER_DL_PART05_ALPHA_NORM;
                    }
                    entity->age_124 += cam_tick->delta_time;
                } else {
                    RenderDl_Update_0013(pool, entity);
                }
            } else {
                const DlParticlePoolFrustumEffectTable *fx_table = entity->type_desc->fx_table;
                s32 slot_idx = (RenderDl_Update_0034(entity) != NULL) ?
                               RENDER_DL_PART05_SLOT_SWIM_A :
                               RENDER_DL_PART05_SLOT_WALK_A;
                u16 anim_id = fx_table->anim_ids[slot_idx];
                u16 fx_id = fx_table->fx_ids[slot_idx];
                s32 fx_param0 = fx_table->fx_params[slot_idx].param0;
                s32 fx_param1 = fx_table->fx_params[slot_idx].param1;
                u16 sound_id = fx_table->sound_ids[slot_idx];

                if (fx_id != RENDER_DL_PART05_INVALID_ID) {
                    s32 entity_addr = (s32)(uintptr_t)entity;

                    RenderFx_Get_0031(
                        entity_addr,
                        entity_addr,
                        (s32)fx_id,
                        -1,
                        entity->header.pos.x,
                        entity->header.pos.y,
                        entity->header.pos.z,
                        fx_param0,
                        fx_param1
                    );
                }
                if (anim_id != RENDER_DL_PART05_INVALID_ID) {
                    Anim_Update_0063(entity, (s32)anim_id, (s32)entity->anim_mode, 1);
                }
                if (sound_id != RENDER_DL_PART05_INVALID_ID) {
                    Hud_Update_0112(
                        (s16)sound_id,
                        RenderDl_FloatBits(entity->header.pos.x),
                        RenderDl_FloatBits(entity->header.pos.y),
                        RenderDl_FloatBits(entity->header.pos.z),
                        0,
                        -1
                    );
                }
                if ((entity->flags & RENDER_DL_PART05_FLAG_POOL_ALLOC) != 0U) {
                    RenderDl_Update_0013(pool, entity);
                }
            }
        }

        cam_tick->delta_time = saved_dt;
    }
}

void RenderDl_Update_0016(void * p1, void * p2) {
    DlParticlePoolFrustumPool *pool = p1;
    DlParticlePoolFrustumCamera *camera = p2;
    DlParticlePoolFrustumEntity *entity = (DlParticlePoolFrustumEntity *)(uintptr_t)pool->active_list.head;
    u32 cam_vis_mask;
    u32 frame_idx;

    if (entity == NULL) {
        return;
    }

    RenderDl_EmitRdpCmd(RENDER_DL_PART05_RDP_PIPESYNC, 0U);
    RenderDl_EmitRdpCmd(RENDER_DL_PART05_RDP_SETOTHER_A, 0x00000020U);
    RenderDl_EmitRdpCmd(RENDER_DL_PART05_RDP_SETOTHER_B, 0x00000080U);
    RenderDl_EmitRdpCmd(RENDER_DL_PART05_RDP_SETOTHER_C, 0U);
    RenderDl_EmitRdpCmd(RENDER_DL_PART05_RDP_CLR_GEOMMODE, 0U);

    cam_vis_mask = camera->visibility_mask;
    frame_idx = RenderDl_ReadWord(kBootTable_0027);

    while (entity != NULL) {
        u32 flags = entity->flags;
        const DlParticlePoolFrustumSurface *surface = entity->header.surface;
        u32 already_rendered = flags & RENDER_DL_PART05_FLAG_RENDERED;
        s32 should_draw = 0;

        if (surface == NULL || (cam_vis_mask & surface->vis_mask_1c) != 0U) {
            if ((flags & RENDER_DL_PART05_FLAG_ALWAYS_DRAW) != 0U ||
                entity->type_desc->model_ctx != 0) {
                should_draw = 1;
            } else {
                f32 sz = entity->scale_z_13c;
                f32 sy = entity->scale_y_138 * sz;
                f32 sx = entity->scale_x_134 * sz;
                f32 max_xy = (sx <= sy) ? sy : sx;
                f32 max_scale = (max_xy <= sz) ? sz : max_xy;
                f32 extent = max_scale * RENDER_DL_PART05_BBOX_DIAG_SCALE;
                f32 half_ext = extent * RENDER_DL_PART05_HALF;
                BBox3f bbox;

                bbox.min.x = entity->header.pos.x - half_ext;
                bbox.min.y = entity->header.pos.y - half_ext;
                bbox.min.z = entity->header.pos.z - half_ext;
                bbox.max.x = entity->header.pos.x + half_ext;
                bbox.max.y = entity->header.pos.y + extent;
                bbox.max.z = entity->header.pos.z + half_ext;

                if (bbox.min.x < camera->cull_bounds.max.x &&
                    camera->cull_bounds.min.x < bbox.max.x &&
                    bbox.min.z < camera->cull_bounds.max.z &&
                    camera->cull_bounds.min.z < bbox.max.z &&
                    bbox.min.y < camera->cull_bounds.max.y &&
                    camera->cull_bounds.min.y < bbox.max.y &&
                    Hud_Calc_0005(camera->frustum_planes, &bbox) != 0) {
                    should_draw = 1;
                }
            }
        }

        if (should_draw != 0) {
            if (already_rendered == 0U) {
                RenderDl_UpdateEntityMatrix(entity, frame_idx);
            }

            if (entity->type_desc->model_ctx != 0) {
                RenderSet_Update_0043(
                    gSceneRegistry,
                    (s32)(uintptr_t)&entity->header.pos,
                    &entity->ctx_slots[frame_idx]
                );
                CoreCtx_Update_0017(
                    entity->type_desc->model_ctx,
                    (s32)(uintptr_t)&entity->mtx_slots[frame_idx],
                    (s32)(uintptr_t)&entity->ctx_slots[frame_idx],
                    0,
                    -1
                );
            } else {
                RenderDl_Dispatch_0011(entity, camera);
            }

            if ((entity->type_desc->flags & RENDER_DL_PART05_TYPE_SHADOW_DRAW) != 0U) {
                RenderDl_Update_0010(entity);
            }

            if (entity->fx_active_1bd != 0U &&
                already_rendered == 0U &&
                (entity->type_desc->flags & RENDER_DL_PART05_TYPE_NO_FX_ATTACH) == 0U) {
                RenderFx_Update_0016(
                    &gRenderState_0107,
                    entity,
                    (s32)(uintptr_t)&entity->mtx_slots[frame_idx]
                );
            }
        } else if (entity->fx_active_1bd != 0U && already_rendered == 0U) {
            RenderDl_UpdateEntityMatrix(entity, frame_idx);
            if ((entity->type_desc->flags & RENDER_DL_PART05_TYPE_NO_FX_ATTACH) == 0U) {
                RenderFx_Update_0016(
                    &gRenderState_0107,
                    entity,
                    (s32)(uintptr_t)&entity->mtx_slots[frame_idx]
                );
            }
        }

        entity = entity->active_next;
    }

    RenderDl_EmitRdpCmd(RENDER_DL_PART05_RDP_PIPESYNC, 0U);
    RenderDl_EmitRdpCmd(RENDER_DL_PART05_RDP_SETOTHER_C, 0x00100000U);
    RenderDl_EmitRdpCmd(RENDER_DL_PART05_RDP_SETOTHER_B, 0U);
    RenderDl_EmitRdpCmd(RENDER_DL_PART05_RDP_SETOTHER_A, 0x00000010U);
}

void RenderDl_Get_0017(void * p1, void * p2) {
    const DlParticlePoolFrustumEntity *entity = p1;
    u32 *out_flags = p2;
    u32 swap_mode = 0U;

    if ((entity->type_desc->flags & RENDER_DL_PART05_TYPE_COLOR_SWAP) != 0U) {
        if ((entity->flags & RENDER_DL_PART05_FLAG_ALT_SWAP) != 0U) {
            swap_mode = 2U;
        } else if (gRenderState_0112 == 2U) {
            swap_mode = 1U;
        }
    }

    *out_flags |= swap_mode << 30;
}

void * RenderDl_Get_0018(void * p1, s32 p2) {
    DlParticlePoolFrustumEntity *entity = p1;

    if ((entity->flags & RENDER_DL_PART05_FLAG_ATTACH_MASK) == 0U) {
        void *parent_raw = entity->parent_actor_114;
        DlParticlePoolFrustumEntity *parent = parent_raw;

        if (parent == NULL ||
            parent->header.kind_00 != RENDER_DL_PART05_KIND_ATTACHED ||
            (parent->flags & RENDER_DL_PART05_FLAG_ATTACH_MASK) == 0U) {
            return NULL;
        }
        entity = parent;
    }

    return ((s32)(uintptr_t)entity->attach_actor_11c == p2) ? entity : NULL;
}

void RenderDl_Update_0019(void * p1) {
    DlParticlePoolFrustumPool *pool = p1;
    s32 bucket_idx;

    for (bucket_idx = 0; bucket_idx < RENDER_DL_PART05_BUCKET_UPDATE_CNT; bucket_idx++) {
        DlParticlePoolFrustumEntity *node =
            (DlParticlePoolFrustumEntity *)(uintptr_t)pool->bucket_lists[bucket_idx].head;

        while (node != NULL) {
            DlParticlePoolFrustumEntity *next = node->bucket_next_1d0;

            RenderDl_Update_0013(pool, node);
            node = next;
        }
    }
}

void RenderDl_Update_0020(void * p1) {
    RenderDl_Update_0013(&gAnimState_0040, p1);
    RenderDl_Update_0040(p1);
}

void RenderDl_Update_0021(void * p1) {
    DlParticlePoolFrustumEntity *entity = p1;
    DlParticlePoolFrustumEntity *attached;

    if (entity->header.instance_id == RENDER_DL_PART05_ID_PLAYER_LINK) {
        PlayerMove_Get_0100((s32)(uintptr_t)entity);
    }

    attached = entity->attached_110;
    if (attached != NULL &&
        attached->header.kind_00 == RENDER_DL_PART05_KIND_ATTACHED &&
        (attached->flags & RENDER_DL_PART05_FLAG_POOL_ALLOC) != 0U &&
        (attached->header.instance_id == RENDER_DL_PART05_ID_ATTACH_A ||
         attached->header.instance_id == RENDER_DL_PART05_ID_ATTACH_B)) {
        RenderDl_Update_0013(&gAnimState_0040, attached);
        RenderDl_Update_0040(attached);
    }

    RenderDl_Update_0040(entity);
}

void RenderDl_Update_0022(void * p1, s32 p2) {
    void *hit_raw = gRenderState_0085;
    const DlParticlePoolFrustumHitState *hit_state = hit_raw;

    RenderDl_DispatchSurfaceHit(
        p1,
        p2,
        &hit_state->slot_a_pos,
        hit_state->slot_a_surface,
        hit_state->slot_a_param
    );
}

void RenderDl_Update_0023(void * p1, s32 p2) {
    void *hit_raw = gRenderState_0085;
    const DlParticlePoolFrustumHitState *hit_state = hit_raw;

    RenderDl_DispatchSurfaceHit(p1, p2, &hit_state->slot_b_pos, hit_state->slot_b_surface, -3);
}

void RenderDl_Update_0024(void * p1, s32 p2) {
    void *hit_raw = gRenderState_0085;
    const DlParticlePoolFrustumHitState *hit_state = hit_raw;

    RenderDl_DispatchSurfaceHit(p1, p2, &hit_state->slot_b_pos, hit_state->slot_b_surface, -2);
}

void RenderDl_Update_0025(void * p1, s32 p2) {
    const DlParticlePoolFrustumEntity *entity = p1;
    void *hit_raw = gRenderState_0085;
    const DlParticlePoolFrustumHitState *hit_state = hit_raw;
    s32 hit_surface = ((entity->hit_flags_198 & RENDER_DL_PART05_HIT_SKIP_SURFACE) != 0U) ?
                      0 :
                      hit_state->slot_c_surface;

    RenderDl_DispatchSurfaceHit(p1, p2, &hit_state->slot_c_pos, hit_surface, -5);
}

void RenderDl_Update_0026(void * p1, void * p2) {
    DlParticlePoolFrustumEntity *entity = p1;
    const DlParticlePoolFrustumSpawnDesc *desc = p2;

    RenderDl_Update_0008(entity, NULL, NULL);

    if (desc->fx_id != -1) {
        RenderFx_Update_0004(&gRenderState_0107, entity, (s32)desc->fx_id);
    }

    if (desc->anim_id == -1) {
        entity->anim_node_120 = NULL;
    } else {
        entity->anim_node_120 = Anim_Update_0052(&gAnimState_0046);
    }

    if ((entity->flags & RENDER_DL_PART05_FLAG_NO_SOUND) == 0U && desc->sound_id != 0) {
        Hud_Update_0112(
            desc->sound_id,
            RenderDl_FloatBits(entity->header.pos.x),
            RenderDl_FloatBits(entity->header.pos.y),
            RenderDl_FloatBits(entity->header.pos.z),
            0,
            -1
        );
    }
}

void RenderDl_Update_0027(void * p1) {
    DlParticlePoolFrustumEntity *entity = p1;

    if (entity->fx_active_1bd != 0U) {
        RenderDl_Update_0036(entity);
        RenderFx_Update_0003(&gRenderState_0107, entity);
    }

    if (entity->anim_node_120 != NULL) {
        Anim_Update_0054((s32)(uintptr_t)&gAnimState_0046, entity->anim_node_120);
        entity->anim_node_120 = NULL;
    }
}

void RenderDl_Update_0028(void * p1) {
    DlParticlePoolFrustumEntity *entity = p1;
    f32 accel = ActorFx_Calc_0066((s32)entity->type_desc->accel_cfg->accel_fx_id);

    if (accel != 0.0f) {
        Vec3f dir_copy = entity->dir;
        Vec3f accel_delta;
        f32 speed;
        f32 max_speed;
        s32 exceeds_limit;

        Math_Calc_0008(&accel_delta, &dir_copy, accel);
        Math_Calc_0006(&entity->header.rot, &entity->header.rot, &accel_delta);

        speed = sqrtf((entity->header.rot.x * entity->header.rot.x) +
                      (entity->header.rot.y * entity->header.rot.y) +
                      (entity->header.rot.z * entity->header.rot.z));
        max_speed = ActorFx_Calc_0066((s32)entity->type_desc->accel_cfg->max_speed_fx_id);
        exceeds_limit = (accel > 0.0f) ? (max_speed < speed) : (speed < max_speed);

        if (exceeds_limit != 0) {
            Math_Calc_0008(&entity->header.rot, &dir_copy, max_speed);
        }
    }
}

void RenderDl_Update_0029(void * p1, s32 p2) {
    DlParticlePoolFrustumEntity *entity = p1;
    void *hit_raw = gRenderState_0085;
    const DlParticlePoolFrustumHitState *hit_state = hit_raw;
    Vec3f dir;

    entity->flags |= RENDER_DL_PART05_FLAG_ATTACH_WORLD;
    entity->header.pos = hit_state->primary_pos;
    entity->header.rot = hit_state->hit_dir;
    entity->attach_actor_11c = hit_state->primary_actor;

    dir = hit_state->hit_dir;
    Math_Update_0011(&dir);
    entity->dir = dir;

    Math_Calc_0008(&dir, &dir, Math_Update_0064(RENDER_DL_PART05_REBOUND_SCALE, 0.0f));
    Math_Calc_0006(&entity->header.pos, &entity->header.pos, &dir);

    entity->bone_index_1b5 = 0x7FU;
    if (entity->header.instance_id == RENDER_DL_PART05_ID_BOUNCE_MARKER && p2 == 2) {
        entity->flags |= RENDER_DL_PART05_FLAG_REVERSE_FN;
    }
}

void RenderDl_Update_0030(void * p1, void * p2, s32 p3) {
    DlParticlePoolFrustumEntity *entity = p1;
    void *hit_raw = gRenderState_0085;
    DlParticlePoolFrustumHitState *hit_state = hit_raw;
    DlParticlePoolFrustumActor *target = hit_state->primary_actor;
    Matrix4f local_mtx;
    Matrix4f inv_mtx;
    Vec3f local_dir;

    if (p2 == NULL) {
        CoreCtx_Calc_0028(&local_mtx, &target->bone_mtx_table[hit_state->hit_bone_idx]);
        CoreCtx_Calc_0022(&inv_mtx, &local_mtx);
    } else {
        CoreCtx_Calc_0022(&inv_mtx, p2);
    }

    Math_Calc_0022(&inv_mtx, &hit_state->primary_pos, &entity->attach_offset_40);

    local_dir = hit_state->hit_dir;
    Math_Update_0011(&local_dir);
    Math_Calc_0025(&inv_mtx, &local_dir, &entity->header.rot);

    entity->attach_actor_11c = target;
    entity->flags |= RENDER_DL_PART05_FLAG_ATTACH_BONE;
    entity->bone_index_1b5 = (u8)((u32)hit_state->hit_bone_idx & 0xFFU);

    if (target->desc->kind == RENDER_DL_PART05_ACTOR_KIND_PLAYER) {
        void *aim_pos = &hit_state->primary_pos;

        if (entity->parent_actor_114 != NULL) {
            aim_pos = &entity->parent_actor_114->pos;
        }

        PlayerWep_Update_0006((s32)(uintptr_t)target, &target->mtx_owner_150, aim_pos, 3);
    }

    if (entity->header.instance_id == RENDER_DL_PART05_ID_BOUNCE_MARKER && p3 == 2) {
        entity->flags |= RENDER_DL_PART05_FLAG_REVERSE_FN;
    }
}
