/* Display-list surface/actor impact responses, effect dispatch, and billboard/orientation matrix selection. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/dl_impact_billboard_mtx.h"

static s32 RenderDl_FloatBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void RenderDl_CleanupSoundAndList(DlImpactBillboardMtxEntity *entity) {
    RenderDl_Update_0013(&gAnimState_0040, entity);
    RenderDl_Update_0040(entity);
}

static void RenderDl_TriggerHitSlots(
    DlImpactBillboardMtxEntity *entity,
    s32 slot_idx,
    const Vec3f *hit_pos,
    s32 dl_param_a,
    s32 dl_param_b
) {
    const DlImpactBillboardMtxObjectType *type_desc = entity->type_desc;
    const DlImpactBillboardMtxEffectTable *fx_table = type_desc->fx_table;
    u16 anim_id = fx_table->anim_ids[slot_idx];
    u16 fx_id = fx_table->fx_ids[slot_idx];
    s32 fx_param0 = fx_table->fx_params[slot_idx].param0;
    s32 fx_param1 = fx_table->fx_params[slot_idx].param1;
    u16 sound_id = fx_table->sound_ids[slot_idx];

    if (fx_id != RENDER_DL_PART01_INVALID_ID) {
        s32 entity_addr = (s32)(uintptr_t)entity;

        RenderFx_Get_0031(
            entity_addr,
            entity_addr,
            (s32)fx_id,
            -1,
            hit_pos->x,
            hit_pos->y,
            hit_pos->z,
            fx_param0,
            fx_param1
        );
    }

    if (anim_id != RENDER_DL_PART01_INVALID_ID) {
        void *global_rot_raw = gAnimState_0038;
        const Vec3f *global_rot = global_rot_raw;
        Vec3f rot = ((type_desc->flags & RENDER_DL_PART01_TYPE_FLAG_GLOBAL_ROT) != 0U)
                        ? *global_rot
                        : entity->rot;
        Quat4f quat;

        Math_Update_0004(&quat, &rot);
        RenderDl_Dispatch_0014(
            &gAnimState_0040,
            entity,
            (s32)(uintptr_t)entity->parent_actor_114,
            entity->render_arg_118,
            (s32)(uintptr_t)entity->attach_actor_11c,
            (s32)anim_id,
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
            dl_param_a,
            dl_param_b,
            (s32)((entity->flags & RENDER_DL_PART01_ENTITY_FLAG_DISPATCH_MASK) | 1U)
        );
    }

    if (sound_id != RENDER_DL_PART01_INVALID_ID) {
        Hud_Update_0112(
            (s16)sound_id,
            RenderDl_FloatBits(hit_pos->x),
            RenderDl_FloatBits(hit_pos->y),
            RenderDl_FloatBits(hit_pos->z),
            0,
            -1
        );
    }
}

static void RenderDl_HandleStickyAttach(DlImpactBillboardMtxEntity *entity, s32 slot_idx, u8 bone_index) {
    entity->bone_index_1b5 = bone_index;
    if ((entity->instance_id == RENDER_DL_PART01_ID_STICKY_A) && (slot_idx == 2)) {
        entity->flags |= RENDER_DL_PART01_ENTITY_FLAG_SPECIAL_HIT;
    }

    if (entity->fx_active_1bd != 0U) {
        RenderDl_Update_0036(entity);
        RenderFx_Update_0003(&gRenderState_0107, entity);
    }

    if (entity->anim_node_120 != NULL) {
        Anim_Update_0054((s32)(uintptr_t)&gAnimState_0046, entity->anim_node_120);
        entity->anim_node_120 = NULL;
    }
}

void RenderDl_Update_0001(void * p1) {
    DlImpactBillboardMtxEntity *entity = p1;

    if (((entity->flags & RENDER_DL_PART01_ENTITY_FLAG_SURFACE_INIT) == 0U) ||
        ((entity->type_desc->flags & RENDER_DL_PART01_TYPE_FLAG_SKIP_UPDATE) == 0U)) {
        s32 slot_idx = (s32)(uintptr_t)ActorFx_Update_0030(entity->surface);
        void *hit_pos_raw = gRenderState_0091;
        const Vec3f *hit_pos = hit_pos_raw;

        if (slot_idx == RENDER_DL_PART01_SLOT_FALLBACK) {
            slot_idx = 0;
        }
        RenderDl_TriggerHitSlots(entity, slot_idx, hit_pos, gAnimState_0034, gRenderState_0092);
    }

    Math_Calc_0008(&entity->ang_vel_170, &entity->ang_vel_170, entity->scale_rate_1a8);
    entity->flags |= RENDER_DL_PART01_ENTITY_FLAG_SURFACE_INIT;
    if (entity->hit_flag_19d == 1) {
        RenderDl_CleanupSoundAndList(entity);
    }
}

void RenderDl_Update_0002(void * p1) {
    DlImpactBillboardMtxEntity *entity = p1;
    void *hit_pos_raw = gRenderState_0094;
    const Vec3f *hit_pos = hit_pos_raw;
    void *flag37_raw = gAnimState_0037;
    const DlImpactBillboardMtxScalarS32 *flag37 = flag37_raw;
    s32 slot_idx;
    s32 dl_param_a;

    if (gRenderState_0095 == 7) {
        slot_idx = 7;
    } else if (gRenderState_0095 == 8) {
        slot_idx = 8;
    } else {
        slot_idx = 1;
    }

    entity->flags ^= RENDER_DL_PART01_ENTITY_FLAG_FLIP;
    dl_param_a = ((entity->hit_flags_198 & RENDER_DL_PART01_HIT_FLAG_PRIMARY_ALT_DL) != 0U)
                     ? 0
                     : flag37->value;

    RenderDl_TriggerHitSlots(entity, slot_idx, hit_pos, dl_param_a, -5);

    entity->flags |= RENDER_DL_PART01_ENTITY_FLAG_ACTIVE_DL;
    if ((entity->type_desc->flags & RENDER_DL_PART01_TYPE_FLAG_CLEANUP_ALT) != 0U) {
        RenderDl_CleanupSoundAndList(entity);
    }
}

static void RenderDl_UpdateAltSurface(DlImpactBillboardMtxEntity *entity, s32 slot_idx, s32 dl_param_b) {
    void *hit_pos_raw = gRenderState_0093;
    const Vec3f *hit_pos = hit_pos_raw;

    if (slot_idx == RENDER_DL_PART01_SLOT_FALLBACK) {
        slot_idx = 0;
    }

    RenderDl_TriggerHitSlots(entity, slot_idx, hit_pos, gAnimState_0036, dl_param_b);

    Math_Calc_0008(&entity->ang_vel_170, &entity->ang_vel_170, entity->scale_rate_1a8);
    entity->flags |= RENDER_DL_PART01_ENTITY_FLAG_ACTIVE_DL;
    if (entity->hit_flag_19e == 1) {
        RenderDl_CleanupSoundAndList(entity);
    }
}

void RenderDl_Update_0003(void * p1) {
    DlImpactBillboardMtxEntity *entity = p1;
    s32 slot_idx;

    if (ActorFx_Update_0016(entity->surface) != 0) {
        slot_idx = (s32)(uintptr_t)ActorFx_Update_0030(entity->surface);
    } else {
        slot_idx = (s32)(uintptr_t)ActorFx_Update_0029(entity->surface);
    }

    RenderDl_UpdateAltSurface(entity, slot_idx, -3);
}

void RenderDl_Update_0004(void * p1) {
    DlImpactBillboardMtxEntity *entity = p1;
    s32 slot_idx = (s32)(uintptr_t)ActorFx_Update_0030(entity->surface);

    RenderDl_UpdateAltSurface(entity, slot_idx, -2);
}

void RenderDl_Update_0005(void * p1) {
    DlImpactBillboardMtxEntity *entity = p1;
    void *actor_slot_raw = gRenderState_0085;
    const DlImpactBillboardMtxActorSlot *actor_slot = actor_slot_raw;
    DlImpactBillboardMtxActor *hit_actor = actor_slot->actor;
    const DlImpactBillboardMtxObjectType *type_desc = entity->type_desc;
    void *hit_pos_raw = gRenderState_0086;
    const Vec3f *hit_pos = hit_pos_raw;
    void *hit_info_raw = gRenderState_0087;
    const DlImpactBillboardMtxHitInfo87 *hit_info = hit_info_raw;
    void *hit_dir_raw = gAnimState_0038;
    const Vec3f *hit_dir = hit_dir_raw;
    void *fx_flags_raw = kRenderTable_0009;
    const DlImpactBillboardMtxFxTableEntry *fx_flags = fx_flags_raw;
    const DlImpactBillboardMtxEffectTable *fx_table;
    s32 notify_anim = 1;
    s32 hit_mode;
    s32 slot_idx;
    u16 anim_id;
    u16 fx_id;
    u16 sound_id;
    s32 fx_param0;
    s32 fx_param1;

    if (AnimPose_Get_0158(hit_actor) != 0) {
        hit_mode = (s32)entity->hit_flag_19d;
    } else {
        hit_mode = (s32)entity->hit_flag_19c;
    }

    if (entity->surface == NULL) {
        entity->surface = hit_actor->surface;
    }

    if (hit_info->hit_node_idx != -1) {
        DlImpactBillboardMtxActor *source_actor = actor_slot->actor;

        slot_idx = (s32)hit_info->surface_kind_6a;
        if ((source_actor->status_flags & RENDER_DL_PART01_ACTOR_FLAG_ANY_HIT) != 0U) {
            Matrix4f bone_mtx;

            CoreCtx_Calc_0028(&bone_mtx, &source_actor->bone_mtx_table[hit_info->hit_node_idx]);
            if ((source_actor->status_flags & RENDER_DL_PART01_ACTOR_FLAG_MESH_CHAIN) != 0U) {
                RenderMesh_Update_0030(
                    source_actor,
                    &source_actor->flags_150,
                    &bone_mtx,
                    *hit_pos,
                    *hit_dir,
                    hit_info->hit_node_idx
                );
            }

            if (((source_actor->status_flags & RENDER_DL_PART01_ACTOR_FLAG_ATTACH_HIT) != 0U) &&
                ((entity->instance_id == RENDER_DL_PART01_ID_STICKY_A) ||
                 (entity->instance_id == RENDER_DL_PART01_ID_STICKY_C) ||
                 (entity->instance_id == RENDER_DL_PART01_ID_STICKY_B))) {
                DlImpactBillboardMtxActor *target_actor = actor_slot->actor;
                Matrix4f inv_mtx;
                Vec3f rot_dir = *hit_dir;

                CoreCtx_Calc_0022(&inv_mtx, &bone_mtx);
                Math_Calc_0022(&inv_mtx, hit_pos_raw, &entity->attach_offset_40);
                Math_Update_0011(&rot_dir);
                Math_Calc_0025(&inv_mtx, &rot_dir, &entity->rot);

                entity->flags |= RENDER_DL_PART01_ENTITY_FLAG_ATTACH_BONE;
                entity->attach_actor_11c = target_actor;
                entity->bone_index_1b5 = gRenderState_0088;

                if (target_actor->desc->kind == 1) {
                    void *wep_pos = hit_pos_raw;

                    if (entity->parent_actor_114 != NULL) {
                        wep_pos = &entity->parent_actor_114->pos;
                    }

                    PlayerWep_Update_0006(
                        (s32)(uintptr_t)target_actor,
                        &target_actor->flags_150,
                        wep_pos,
                        3
                    );
                }

                RenderDl_HandleStickyAttach(entity, slot_idx, gRenderState_0088);
            }
        }
    } else {
        slot_idx = WorldEvt_Update_0025(hit_actor);
    }

    if ((RenderDl_Update_0034(entity) != NULL) && (slot_idx >= 4) && (slot_idx < 6)) {
        slot_idx = 6;
    }

    fx_table = type_desc->fx_table;
    anim_id = fx_table->anim_ids[slot_idx];
    fx_id = fx_table->fx_ids[slot_idx];
    fx_param0 = fx_table->fx_params[slot_idx].param0;
    fx_param1 = fx_table->fx_params[slot_idx].param1;
    sound_id = fx_table->sound_ids[slot_idx];

    if (hit_actor->active_type == 1U) {
        if (hit_actor->callback_260 != NULL) {
            hit_actor->callback_260(hit_actor, &hit_actor->flags_150, entity);
        }
        if (AnimPose_Get_0153() != 0) {
            notify_anim = 0;
        }
        if ((hit_actor->flags_150 & 2U) != 0U) {
            notify_anim = 0;
        }
    }

    if (fx_id != RENDER_DL_PART01_INVALID_ID) {
        void *fx_target = hit_actor;

        if ((fx_flags[fx_id].flags & RENDER_DL_PART01_FX_FLAG_USE_ENTITY) != 0U) {
            fx_target = entity;
        }

        if ((fx_flags[fx_id].flags & RENDER_DL_PART01_FX_FLAG_SCALE_PARAM) != 0U) {
            s16 scaled_lo = (s16)((f32)(s16)(fx_param0 & 0xFFFF) * entity->fx_scale_1c4);

            fx_param0 = (fx_param0 & (s32)0xFFFF0000U) | (s32)(u16)scaled_lo;
        }

        RenderFx_Get_0031(
            (s32)(uintptr_t)fx_target,
            (s32)(uintptr_t)entity,
            (s32)fx_id,
            -1,
            hit_pos->x,
            hit_pos->y,
            hit_pos->z,
            fx_param0,
            fx_param1
        );
    }

    if (anim_id != RENDER_DL_PART01_INVALID_ID) {
        Anim_Update_0063(entity, (s32)anim_id, -8, notify_anim);
    }

    if (sound_id != RENDER_DL_PART01_INVALID_ID) {
        Hud_Update_0112(
            (s16)sound_id,
            RenderDl_FloatBits(hit_pos->x),
            RenderDl_FloatBits(hit_pos->y),
            RenderDl_FloatBits(hit_pos->z),
            0,
            -1
        );
    }

    if (((entity->flags & RENDER_DL_PART01_ENTITY_FLAG_NO_CLEANUP) == 0U) &&
        ((hit_mode == 1) ||
         ((fx_id != RENDER_DL_PART01_INVALID_ID) &&
          ((fx_flags[fx_id].flags & RENDER_DL_PART01_FX_FLAG_CLEANUP) != 0U)))) {
        RenderDl_CleanupSoundAndList(entity);
    }
}

void RenderDl_Update_0006(void * p1) {
    DlImpactBillboardMtxEntity *entity = p1;
    const DlImpactBillboardMtxObjectType *type_desc = entity->type_desc;
    void *actor_slot_raw = gRenderState_0085;
    const DlImpactBillboardMtxActorSlot *actor_slot = actor_slot_raw;
    void *hit_pos_raw = gRenderState_0086;
    const Vec3f *hit_pos = hit_pos_raw;
    void *hit_normal_raw = gRenderState_0096;
    const Vec3f *hit_normal = hit_normal_raw;
    void *anim_dir_raw = gAnimState_0038;
    const Vec3f *anim_dir = anim_dir_raw;
    const DlImpactBillboardMtxEffectTable *fx_table;
    Vec3f surface_normal;
    s32 slot_idx = WorldEvt_Update_0025(actor_slot->actor);
    u16 anim_id;
    u16 fx_id;
    u16 sound_id;
    s32 fx_param0;
    s32 fx_param1;

    if (slot_idx == 5) {
        slot_idx = 4;
        entity->flags |= RENDER_DL_PART01_ENTITY_FLAG_SUBMERGED;
    }

    if ((gActorFreezeFlag == 1U) && (RenderDl_Update_0034(entity) != NULL)) {
        s32 frozen_slot = (RenderDl_Update_0034(entity) != NULL)
                              ? RENDER_DL_PART01_SLOT_FREEZE_WET
                              : RENDER_DL_PART01_SLOT_FREEZE_DRY;
        s32 entity_addr = (s32)(uintptr_t)entity;

        fx_table = entity->type_desc->fx_table;
        anim_id = fx_table->anim_ids[frozen_slot];
        fx_id = fx_table->fx_ids[frozen_slot];
        fx_param0 = fx_table->fx_params[frozen_slot].param0;
        fx_param1 = fx_table->fx_params[frozen_slot].param1;
        sound_id = fx_table->sound_ids[frozen_slot];

        if (fx_id != RENDER_DL_PART01_INVALID_ID) {
            RenderFx_Get_0031(
                entity_addr,
                entity_addr,
                (s32)fx_id,
                -1,
                entity->pos.x,
                entity->pos.y,
                entity->pos.z,
                fx_param0,
                fx_param1
            );
        }

        if (anim_id != RENDER_DL_PART01_INVALID_ID) {
            Anim_Update_0063(entity, (s32)anim_id, (s32)entity->anim_mode, 1);
        }

        if (sound_id != RENDER_DL_PART01_INVALID_ID) {
            Hud_Update_0112(
                (s16)sound_id,
                RenderDl_FloatBits(entity->pos.x),
                RenderDl_FloatBits(entity->pos.y),
                RenderDl_FloatBits(entity->pos.z),
                0,
                -1
            );
        }

        RenderDl_CleanupSoundAndList(entity);
        return;
    }

    if (((slot_idx == 0) || (slot_idx == 2) || (slot_idx == 3)) &&
        ((type_desc->flags & RENDER_DL_PART01_TYPE_FLAG_HIT_FX) != 0U)) {
        RenderFx_Update_0021(
            &gRenderState_0107,
            RenderDl_FloatBits(hit_pos->x),
            RenderDl_FloatBits(hit_pos->y),
            RenderDl_FloatBits(hit_pos->z),
            RenderDl_FloatBits(hit_normal->x),
            RenderDl_FloatBits(hit_normal->y),
            RenderDl_FloatBits(hit_normal->z),
            slot_idx,
            0
        );
    }

    if ((entity->instance_id == RENDER_DL_PART01_ID_STICKY_A) ||
        (entity->instance_id == RENDER_DL_PART01_ID_STICKY_C) ||
        (entity->instance_id == RENDER_DL_PART01_ID_STICKY_B)) {
        Vec3f backoff_dir = *anim_dir;

        entity->flags |= RENDER_DL_PART01_ENTITY_FLAG_SURFACE_HIT;
        entity->pos = *hit_pos;
        entity->rot = *anim_dir;
        entity->attach_actor_11c = actor_slot->actor;

        Math_Update_0011(&backoff_dir);
        entity->dir_158 = backoff_dir;
        Math_Calc_0008(
            &backoff_dir,
            &backoff_dir,
            Math_Update_0064(RENDER_DL_PART01_IMPACT_BACKOFF, 0.0f)
        );
        Math_Calc_0006(&entity->pos, &entity->pos, &backoff_dir);

        RenderDl_HandleStickyAttach(entity, slot_idx, 0x7FU);
    }

    surface_normal = *hit_normal;
    Math_Update_0011(&surface_normal);
    Math_Calc_0008(&surface_normal, &surface_normal, RENDER_DL_PART01_SURFACE_OFFSET);
    Math_Calc_0006(&entity->pos, &entity->pos, &surface_normal);

    fx_table = type_desc->fx_table;
    anim_id = fx_table->anim_ids[slot_idx];
    fx_id = fx_table->fx_ids[slot_idx];
    fx_param0 = fx_table->fx_params[slot_idx].param0;
    fx_param1 = fx_table->fx_params[slot_idx].param1;
    sound_id = fx_table->sound_ids[slot_idx];

    if (fx_id != RENDER_DL_PART01_INVALID_ID) {
        s32 entity_addr = (s32)(uintptr_t)entity;

        RenderFx_Get_0031(
            entity_addr,
            entity_addr,
            (s32)fx_id,
            -1,
            hit_pos->x,
            hit_pos->y,
            hit_pos->z,
            fx_param0,
            fx_param1
        );
    }

    if (anim_id != RENDER_DL_PART01_INVALID_ID) {
        Anim_Update_0063(entity, (s32)anim_id, -8, 1);
    }

    if (sound_id != RENDER_DL_PART01_INVALID_ID) {
        Hud_Update_0112(
            (s16)sound_id,
            RenderDl_FloatBits(hit_pos->x),
            RenderDl_FloatBits(hit_pos->y),
            RenderDl_FloatBits(hit_pos->z),
            0,
            -1
        );
    }

    if (((entity->flags & RENDER_DL_PART01_ENTITY_FLAG_NO_CLEANUP) == 0U) &&
        (entity->hit_flag_19d == 1)) {
        RenderDl_CleanupSoundAndList(entity);
    }
}

void * RenderDl_Dispatch_0007(void * p1, s32 p2) {
    DlImpactBillboardMtxEntity *entity = p1;
    DlImpactBillboardMtxCamCtx *cam_ctx = (DlImpactBillboardMtxCamCtx *)(uintptr_t)(u32)p2;
    Quat4f surface_quat;
    Matrix4f surface_mtx;
    void *base_mtx;
    f32 floor_y;
    f32 angle;

    switch ((s32)entity->anim_mode) {
        case -8:
            Math_Update_0032(&gRenderState_0056, &entity->dir_158);
            return &gRenderState_0056;

        case -6:
            if (cam_ctx == NULL) {
                return NULL;
            }
            return &cam_ctx->mtx_f14;

        case -5:
            return (entity->type_desc->model_ctx != 0) ? &gRenderState_0057 : &gRenderState_0059;

        case -4:
        case -1:
            if (cam_ctx == NULL) {
                return NULL;
            }
            return &cam_ctx->mtx_ed4;

        case -3:
            base_mtx = &gRenderState_0059;
            if (entity->type_desc->model_ctx != 0) {
                base_mtx = &gRenderState_0057;
            }
            if (entity->surface == NULL) {
                return base_mtx;
            }

            floor_y = ActorFx_Update_0027(entity->surface, entity->pos.x, entity->pos.z);
            if ((entity->pos.y - floor_y) <= RENDER_DL_PART01_FLOOR_SNAP_EPS) {
                ActorFx_Update_0013(&surface_quat, (s32)(uintptr_t)entity->surface);
                Math_Calc_0054(&surface_quat, &surface_mtx);
                CoreCtx_Calc_0023(&gRenderState_0056, base_mtx, &surface_mtx);
                return &gRenderState_0056;
            }
            return base_mtx;

        case -2:
            ActorFx_Update_0014(&surface_quat, (s32)(uintptr_t)entity->surface);
            Math_Calc_0054(&surface_quat, &surface_mtx);
            CoreCtx_Calc_0023(&gRenderState_0056, &gRenderState_0059, &surface_mtx);
            return &gRenderState_0056;

        case 0:
        case 1:
        case 2:
            angle = ActorFx_Update_0032(entity->surface, (s32)entity->anim_mode);
            Math_Update_0040(&gRenderState_0056, RenderDl_FloatBits(angle));
            return &gRenderState_0056;

        default:
            return NULL;
    }
}
