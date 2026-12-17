/* Display-list entity slot effects, water-submersion checks, pool/list management, and trail dispatch. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/dl_entity_water_trail_dispatch.h"

static s32 RenderDl_FloatBits(f32 value) {
    s32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void RenderDl_TriggerSlotEffects(void *entity_ptr, s32 default_slot, s32 submerged_slot) {
    RenderDlEntity *entity = entity_ptr;
    RenderDlEffectTable *fx_table = entity->type_desc->fx_table;
    s32 slot_idx = default_slot;
    u16 anim_id;
    u16 fx_id;
    u16 sound_id;
    s32 fx_param0;
    s32 fx_param1;

    if (RenderDl_Update_0034(entity) != NULL) {
        slot_idx = submerged_slot;
    }

    anim_id = fx_table->anim_ids[slot_idx];
    fx_id = fx_table->fx_ids[slot_idx];
    fx_param0 = fx_table->fx_params[slot_idx].param0;
    fx_param1 = fx_table->fx_params[slot_idx].param1;
    sound_id = fx_table->sound_ids[slot_idx];

    if (fx_id != RENDER_DL_INVALID_ID) {
        s32 entity_addr = (s32)(uintptr_t)entity;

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

    if (anim_id != RENDER_DL_INVALID_ID) {
        Anim_Update_0063(entity, (s32)anim_id, (s32)entity->anim_mode, 1);
    }

    if (sound_id != RENDER_DL_INVALID_ID) {
        Hud_Update_0112(
            (s16)sound_id,
            RenderDl_FloatBits(entity->pos.x),
            RenderDl_FloatBits(entity->pos.y),
            RenderDl_FloatBits(entity->pos.z),
            0,
            -1
        );
    }
}

void RenderDl_Update_0031(void * p1) {
    RenderDl_TriggerSlotEffects(p1, RENDER_DL_SLOT_WALK_A, RENDER_DL_SLOT_SWIM_A);
}

void RenderDl_Update_0032(void * p1) {
    RenderDl_TriggerSlotEffects(p1, RENDER_DL_SLOT_WALK_B, RENDER_DL_SLOT_SWIM_B);
}

void RenderDl_Update_0033(void * p1) {
    RenderDl_TriggerSlotEffects(p1, RENDER_DL_SLOT_WALK_A, RENDER_DL_SLOT_SWIM_A);
}

void * RenderDl_Update_0034(void * p1) {
    RenderDlEntity *entity = p1;
    RenderDlSurfaceDesc *surface = entity->surface;

    if (surface != NULL) {
        if ((surface->flags & RENDER_DL_SURFACE_WATER_CHECK) != 0U) {
            RenderDlZoneInfo *zone = RenderSet_Update_0012(gSceneRegistry, surface);

            if (zone != NULL) {
                if ((zone->flags & RENDER_DL_ZONE_NO_WATER) == 0U && entity->pos.y < zone->water_height) {
                    return entity;
                }
                return NULL;
            }
        } else {
            return NULL;
        }
    }

    if ((entity->flags & RENDER_DL_FLAG_SUBMERGED) != 0U) {
        return entity;
    }
    return NULL;
}

s32 RenderDl_Update_0035(void * p1) {
    RenderDlEntity *entity = p1;
    RenderDlSurfaceDesc *surface = entity->surface;

    if (surface == NULL) {
        return 0;
    }

    if ((surface->flags & RENDER_DL_SURFACE_WATER_CHECK) != 0U) {
        RenderDlZoneInfo *zone = RenderSet_Update_0012(gSceneRegistry, surface);

        if (zone == NULL || (zone->flags & RENDER_DL_ZONE_NO_WATER) == 0U || entity->pos.y <= zone->water_height) {
            return 0;
        }
    }

    return 1;
}

void RenderDl_Update_0036(void * p1) {
    RenderDlEntity *entity = p1;
    void *render_state_raw = gRenderState_0111;
    const u32 *render_state = render_state_raw;
    void *frame_index_raw = kBootTable_0027;
    const u32 *frame_index_ptr = frame_index_raw;
    u32 frame_idx = *frame_index_ptr;
    s32 cam_ctx_addr = 0;
    f32 abs_depth = 0.0f;

    if (render_state[0] == 1U) {
        RenderDlCameraCtx *cam_ctx = (RenderDlCameraCtx *)(uintptr_t)(u32)gWorldState_0089;
        Vec3f view_pos;

        Math_Calc_0022(&cam_ctx->view_mtx, &entity->pos, &view_pos);
        abs_depth = (view_pos.z < 0.0f) ? -view_pos.z : view_pos.z;
        cam_ctx_addr = gWorldState_0089;
    }

    RenderDl_Dispatch_0009(entity, &entity->mtx_slots[frame_idx], cam_ctx_addr, abs_depth);
    entity->flags |= RENDER_DL_FLAG_RENDERED;
}

void RenderDl_Update_0037(void * p1) {
    RenderDlEntity *entity = p1;
    void *frame_index_raw = kBootTable_0027;
    const u32 *frame_index_ptr = frame_index_raw;
    u32 frame_idx = *frame_index_ptr;

    RenderSet_Update_0043(
        gSceneRegistry,
        (s32)(uintptr_t)&entity->pos,
        &entity->ctx_slots[frame_idx]
    );
    CoreCtx_Update_0017(
        entity->type_desc->model_ctx,
        (s32)(uintptr_t)&entity->mtx_slots[frame_idx],
        (s32)(uintptr_t)&entity->ctx_slots[frame_idx],
        0,
        -1
    );
}

void RenderDl_Update_0038(void * p1) {
    RenderDlEntity *entity = p1;
    s8 trail_steps = entity->type_desc->sub_cfg->trail_steps;
    Vec3f rot;
    Quat4f quat;
    Vec3f delta;
    f32 denom;
    s32 step;

    if (trail_steps <= 0) {
        return;
    }

    rot = entity->rot;
    Math_Update_0004(&quat, &rot);
    Math_Calc_0007(&delta, &entity->pos, &entity->prev_pos);

    denom = (f32)trail_steps + 1.0f;
    for (step = 1; step <= (s32)trail_steps; step++) {
        Vec3f step_pos;

        Math_Calc_0008(&step_pos, &delta, (f32)step / denom);
        Math_Calc_0006(&step_pos, &step_pos, &entity->prev_pos);

        RenderDl_Dispatch_0014(
            &gAnimState_0040,
            entity,
            entity->render_arg_114,
            entity->render_arg_118,
            entity->render_arg_11C,
            (s32)entity->instance_id,
            RenderDl_FloatBits(rot.x),
            RenderDl_FloatBits(rot.y),
            RenderDl_FloatBits(rot.z),
            RenderDl_FloatBits(quat.x),
            RenderDl_FloatBits(quat.y),
            RenderDl_FloatBits(quat.z),
            RenderDl_FloatBits(quat.w),
            RenderDl_FloatBits(step_pos.x),
            RenderDl_FloatBits(step_pos.y),
            RenderDl_FloatBits(step_pos.z),
            (s32)(uintptr_t)entity->surface,
            -1,
            RENDER_DL_TRAIL_DISPATCH_FLAGS
        );
    }
}

void RenderDl_Update_0039(void * p1, s32 p2) {
    RenderDlEntity *entity = p1;
    RenderDlSoundHandle *handle = entity->sound_handle;

    if (handle != NULL) {
        if (handle->sound_id == p2 && handle->active_id != -1) {
            return;
        }
        RenderDl_Update_0040(entity);
    }

    entity->sound_handle = Hud_Update_0143(
        SwarmAudio_GetStateBuffer(),
        p2,
        &entity->pos,
        &entity->pos,
        -1
    );
}

void RenderDl_Update_0040(void * p1) {
    RenderDlEntity *entity = p1;

    if (entity->sound_handle != NULL) {
        Hud_Update_0145(SwarmAudio_GetStateBuffer(), (s32)(uintptr_t)entity->sound_handle);
        entity->sound_handle = NULL;
    }
}

s32 RenderDl_Update_0041(s32 p1, s32 p2) {
    RenderDlPool *pool = (RenderDlPool *)(uintptr_t)(u32)p1;
    u32 bucket_idx = (u32)p2 & 0xFFU;
    RenderDlEntity *node;

    if (pool->free_list.head == 0U) {
        u32 i;

        for (i = 0U; i <= bucket_idx; i++) {
            if (pool->bucket_lists[i].tail != 0U) {
                RenderDlEntity *evict_node = (RenderDlEntity *)(uintptr_t)pool->bucket_lists[i].tail;

                RenderDl_Update_0013(pool, evict_node);
                break;
            }
        }
    }

    node = (RenderDlEntity *)(uintptr_t)pool->free_list.head;
    if (node != NULL) {
        SwarmListHeader *bucket = &pool->bucket_lists[bucket_idx];

        ListHead_Remove(&pool->free_list, node);
        CoreList_Get_0001(bucket, (s32)(uintptr_t)node);
        node->owner_list = bucket;
        node->active_next = NULL;
        node->active_prev = NULL;
        node->flags = RENDER_DL_FLAG_POOL_ALLOC;
        return (s32)(uintptr_t)node;
    }

    return 0;
}

void RenderDl_Update_0042(void * p1, s32 p2) {
    RenderDlPool *pool = p1;
    u32 max_bucket = (u32)p2 & 0xFFU;
    u32 i;

    for (i = 0U; i <= max_bucket; i++) {
        if (pool->bucket_lists[i].tail != 0U) {
            RenderDlEntity *evict_node = (RenderDlEntity *)(uintptr_t)pool->bucket_lists[i].tail;

            RenderDl_Update_0013(pool, evict_node);
            return;
        }
    }
}

void RenderDl_Update_0043(void * p1, void * p2) {
    RenderDlPool *pool = p1;
    RenderDlEntity *entity = p2;
    RenderDlEntity *match = (RenderDlEntity *)(uintptr_t)pool->active_list.head;

    while (match != NULL && match->type_desc != entity->type_desc) {
        match = match->active_next;
    }

    if (match != NULL) {
        CoreList_Get_0003(&pool->active_list, (s32)(uintptr_t)match, (s32)(uintptr_t)entity);
    } else if ((entity->type_desc->flags & RENDER_DL_TYPE_FLAG_HEAD_INSERT) != 0U) {
        CoreList_Get_0001(&pool->active_list, (s32)(uintptr_t)entity);
    } else {
        CoreList_Get_0002(&pool->active_list, (s32)(uintptr_t)entity);
    }

    entity->flags |= RENDER_DL_FLAG_ACTIVE_LIST;
}

s32 RenderDl_Update_0044(s32 p1) {
    if (p1 == 0) {
        return 0;
    }
    return Math_Update_0056() % (p1 + 1);
}

void RenderDl_Update_0045(f32 p1) {
    if (p1 != 0.0f) {
        Math_Update_0058(p1);
    }
}

s32 RenderDl_Update_0046(void * p1, void * p2) {
    const RenderDlEntity *obj = p1;
    const RenderDlMatrixBlock *obj_mtx = p1;
    const RenderDlEntity *actor = p2;
    s32 cam_mtx_addr = Camera_Get_0022((s32)(uintptr_t)actor);
    RenderDlMatrixBlock *cam_mtx = (RenderDlMatrixBlock *)(uintptr_t)(u32)cam_mtx_addr;
    s32 status;

    if (cam_mtx != NULL && actor->camera_override == 0U) {
        RenderDlMatrixBlock saved_mtx = *cam_mtx;

        cam_mtx->words[1] = (u32)actor->render_arg_118;
        cam_mtx->words[2] = (u32)actor->render_arg_11C;
        cam_mtx->words[3] = (u32)actor->render_arg_120;
        status = RenderFx_Update_0078(cam_mtx, obj->pos.x, obj->pos.y, obj->pos.z, &gRenderState_0081);
        *cam_mtx = saved_mtx;
    } else {
        RenderDlMatrixBlock local_mtx = *obj_mtx;

        local_mtx.words[1] = (u32)actor->render_arg_118;
        local_mtx.words[2] = (u32)actor->render_arg_11C;
        local_mtx.words[3] = (u32)actor->render_arg_120;
        status = RenderFx_Update_0078(&local_mtx, obj->pos.x, obj->pos.y, obj->pos.z, &gRenderState_0081);
    }

    return (status == 0) ? 1 : 0;
}
