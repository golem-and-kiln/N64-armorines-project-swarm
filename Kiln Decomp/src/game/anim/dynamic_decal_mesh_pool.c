/* Dynamic decal/world-object and mesh-pool allocation, culling, and update routines. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "anim/dynamic_decal_mesh_pool.h"

static f32 Anim_BitsToF32(s32 bits) {
    f32 value;

    memcpy(&value, &bits, sizeof(value));
    return value;
}

static void *Anim_AddrToPtr(u32 addr) {
    union {
        uintptr_t raw;
        void *ptr;
    } cvt;

    cvt.raw = (uintptr_t)addr;
    return cvt.ptr;
}

static u32 Anim_PtrToAddr(const void *ptr) {
    union {
        uintptr_t raw;
        const void *ptr;
    } cvt;

    cvt.ptr = ptr;
    return (u32)cvt.raw;
}

static s32 Anim_BoundsOverlap(const BBox3f *a, const BBox3f *b) {
    return (a->min.x < b->max.x) &&
           (b->min.x < a->max.x) &&
           (a->min.z < b->max.z) &&
           (b->min.z < a->max.z) &&
           (a->min.y < b->max.y) &&
           (b->min.y < a->max.y);
}

static void Anim_UnlinkDecalNode(AnimDecalPool *pool, AnimDecalNode *node) {
    if ((node->link_flags & ANIM_DECAL_LINK_ACTIVE) == 0U) {
        return;
    }

    node->link_flags &= ~ANIM_DECAL_LINK_ACTIVE;
    if (node->ref_count != NULL) {
        *(node->ref_count) -= 1;
    }
    if (node->prev != NULL) {
        node->prev->next = node->next;
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    }
    if (pool->active_head == node) {
        pool->active_head = node->next;
    }
    if (pool->active_tail == node) {
        pool->active_tail = node->prev;
    }

    node->prev = NULL;
    node->next = pool->free_head;
    pool->free_head = node;
}

static AnimDecalNode *Anim_AllocDecalNode(AnimDecalPool *pool) {
    AnimDecalNode *node;

    if (pool->free_head == NULL) {
        Anim_Get_0041(pool, pool->active_tail);
    }

    node = pool->free_head;
    pool->free_head = node->next;
    if (pool->active_head != NULL) {
        pool->active_head->prev = node;
    }
    node->prev = NULL;
    node->next = pool->active_head;
    pool->active_head = node;
    if (pool->active_tail == NULL) {
        pool->active_tail = node;
    }

    node->vel.x = 0.0f;
    node->vel.y = 0.0f;
    node->vel.z = 0.0f;
    node->accel_24.x = 0.0f;
    node->accel_24.y = 0.0f;
    node->accel_24.z = 0.0f;
    node->sub_mesh_3c = 0U;
    node->lifetime = 0.0f;
    node->link_flags |= ANIM_DECAL_LINK_ACTIVE;
    return node;
}

static AnimMeshNode *Anim_AllocMeshNode(AnimMeshPool *pool, s32 *ref_count) {
    AnimMeshNode *node = NULL;

    if ((gAnimState_0047 != 0) || (pool->active_list.count < ANIM_MESH_POOL_LIMIT)) {
        node = Anim_AddrToPtr(pool->free_list.head);
        if (node != NULL) {
            ListHead_Remove(&pool->free_list, node);
            CoreList_Get_0001(&pool->active_list, (s32)(uintptr_t)node);
            node->ref_count = ref_count;
            if (ref_count != NULL) {
                *ref_count += 1;
            }
        }
    }
    return node;
}

static void Anim_FreeMeshNode(SwarmListHeader *active_list, SwarmListHeader *free_list, AnimMeshNode *node) {
    s32 *ref_count = node->ref_count;

    node->active_timer_154 = 0;
    if (ref_count != NULL) {
        *ref_count -= 1;
    }
    ListHead_Remove(active_list, node);
    CoreList_Get_0002(free_list, (s32)(uintptr_t)node);
}

s32 Anim_Update_0033(
    void *pool_raw,
    s32 ref_count_addr,
    s32 anim_id,
    f32 vel_x,
    s32 vel_y_bits,
    s32 vel_z_bits,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 sector_addr,
    f32 lifetime
) {
    AnimDecalPool *pool = pool_raw;
    void *world_gate_raw = kWorldTable_0030;
    const AnimGlobalWord *world_gate = world_gate_raw;
    s32 slot_id;
    AnimDecalNode *node;
    s32 res_handle;
    s32 *ref_count;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 init_alpha;
    Vec3f sample_pos;

    if (world_gate->value == 0) {
        return 0;
    }

    slot_id = RenderSet_Get_0010(gSceneRegistry, anim_id);
    if (slot_id == -1) {
        return 0;
    }

    node = Anim_AllocDecalNode(pool);
    res_handle = RenderSet_Update_0035(gSceneRegistry, slot_id);
    ref_count = Anim_AddrToPtr((u32)ref_count_addr);
    node->ref_count = ref_count;
    if (ref_count != NULL) {
        *ref_count += 1;
    }

    if (gActorFreezeFlag == 1U) {
        void *freeze_desc = gAnimState_0019;
        node->desc = freeze_desc;
    } else {
        void *world_desc = gWorldState_0076;
        node->desc = world_desc;
    }

    pos_x = Anim_BitsToF32(pos_x_bits);
    pos_y = Anim_BitsToF32(pos_y_bits);
    pos_z = Anim_BitsToF32(pos_z_bits);

    node->timer_1ac = 0.0f;
    node->slot_id = (s16)slot_id;
    node->lifetime = lifetime;
    node->pos.x = pos_x;
    node->pos.y = pos_y;
    node->pos.z = pos_z;
    node->slot_154 = 0;
    node->slot_158 = 0;
    node->slot_148 = 0;
    node->slot_150 = 0;
    node->scale_14c = ANIM_DECAL_DEFAULT_SCALE;

    node->bounds.min.x = pos_x - ANIM_DECAL_HALF_EXTENT;
    node->bounds.min.y = pos_y - ANIM_DECAL_HALF_EXTENT;
    node->bounds.min.z = pos_z - ANIM_DECAL_HALF_EXTENT;
    node->bounds.max.x = pos_x + ANIM_DECAL_HALF_EXTENT;
    node->bounds.max.y = pos_y + ANIM_DECAL_HALF_EXTENT;
    node->bounds.max.z = pos_z + ANIM_DECAL_HALF_EXTENT;

    node->res_handle_40 = res_handle;
    node->sector = Anim_AddrToPtr((u32)sector_addr);
    node->flags_17c = ANIM_DECAL_INIT_FLAGS;
    node->slot_174 = 0;
    node->vel.x = vel_x;
    node->vel.y = Anim_BitsToF32(vel_y_bits);
    node->vel.z = Anim_BitsToF32(vel_z_bits);

    init_alpha = (u8)(kWorldTable_0029[0] - 1U);
    node->alpha_b_1a5 = init_alpha;
    node->alpha_a_1a4 = init_alpha;

    sample_pos.x = node->pos.x;
    sample_pos.y = (f32)((f64)node->pos.y + ((f64)AnimPose_Dispatch_0119(node) * ANIM_DECAL_LIGHT_HEIGHT_SCALE));
    sample_pos.z = node->pos.z;
    RenderSet_Update_0043(gSceneRegistry, (s32)(uintptr_t)&sample_pos, node->light_result_188);

    return (s32)(uintptr_t)node;
}

void Anim_Update_0034(void *pool_raw) {
    AnimDecalPool *pool = pool_raw;
    AnimDecalNode *node = pool->active_head;
    void *bounds_raw = gWorldState_0077;
    const BBox3f *world_bounds = bounds_raw;
    void *cam_raw = kCameraTable_0008;
    const AnimCameraStep *cam_step = cam_raw;
    void *scene_raw = gSceneRegistry;
    const SwarmMeshContainer *scene_mc = scene_raw;

    while (node != NULL) {
        AnimDecalNode *next = node->next;
        s32 should_remove = 0;

        if ((f64)node->lifetime > 0.0) {
            node->lifetime -= cam_step->delta_time;
            if ((f64)node->lifetime <= 0.0) {
                should_remove = 1;
            }
        }

        if (Anim_BoundsOverlap(&node->bounds, world_bounds) == 0) {
            u32 span_val = SwarmMeshContainer_GetSpanValue(scene_mc, (s32)(u16)node->slot_id);

            if ((span_val != ANIM_SPAN_EXEMPT_A) && (span_val != ANIM_SPAN_EXEMPT_B)) {
                should_remove = 1;
            }
        }

        if (should_remove != 0) {
            Anim_UnlinkDecalNode(pool, node);
        } else {
            Anim_Update_0036(node);
        }

        node = next;
    }
}

void Anim_Get_0035(void *node_raw) {
    AnimDecalNode *node = node_raw;
    void *world_desc = gWorldState_0076;

    node->desc = world_desc;
    node->active_type = ANIM_DECAL_ACTIVE_TYPE;
    node->link_flags = 0U;
}

void Anim_Update_0036(void *node_raw) {
    AnimDecalNode *node = node_raw;
    void *cam_raw = kCameraTable_0008;
    const AnimCameraStep *cam_step = cam_raw;
    void *world_desc = gWorldState_0076;

    if (node->timer_1ac > 0.0f) {
        node->timer_1ac -= cam_step->delta_time;
    }

    WorldObj_Calc_0023(node);
    if (node->desc != world_desc) {
        node->vel.x = 0.0f;
        node->vel.y = 0.0f;
        node->vel.z = 0.0f;
    }

    RenderFx_Update_0078(node, node->pos.x, node->pos.y, node->pos.z, &gAnimState_0039);
    node->bounds.min.x = node->pos.x - ANIM_DECAL_HALF_EXTENT;
    node->bounds.min.y = node->pos.y - ANIM_DECAL_HALF_EXTENT;
    node->bounds.min.z = node->pos.z - ANIM_DECAL_HALF_EXTENT;
    node->bounds.max.x = node->pos.x + ANIM_DECAL_HALF_EXTENT;
    node->bounds.max.y = node->pos.y + ANIM_DECAL_HALF_EXTENT;
    node->bounds.max.z = node->pos.z + ANIM_DECAL_HALF_EXTENT;
}

void Anim_Get_0037(void *node_raw) {
    AnimDecalNode *node = node_raw;
    u32 node_addr;

    if ((node->link_flags & ANIM_DECAL_LINK_ACTIVE) == 0U) {
        return;
    }

    node->link_flags &= ~ANIM_DECAL_LINK_ACTIVE;
    if (node->ref_count != NULL) {
        *(node->ref_count) -= 1;
    }
    if (node->prev != NULL) {
        node->prev->next = node->next;
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    }

    node_addr = Anim_PtrToAddr(node);
    if (gAnimState_0042 == node_addr) {
        gAnimState_0042 = Anim_PtrToAddr(node->next);
    }
    if (gAnimState_0043 == node_addr) {
        gAnimState_0043 = Anim_PtrToAddr(node->prev);
    }

    node->prev = NULL;
    node->next = Anim_AddrToPtr(gAnimState_0041);
    gAnimState_0041 = node_addr;
}

void Anim_Update_0038(void *pool_raw, void *view_raw) {
    const AnimDecalPool *pool = pool_raw;
    AnimViewCullCtx *view = view_raw;
    AnimDecalNode *node;
    void *fade_flag_raw = kBootTable_0018;
    AnimGlobalWord *fade_flag = fade_flag_raw;
    void *fade_rate_raw = kBootTable_0020;
    AnimGlobalFloat *fade_rate = fade_rate_raw;

    SwarmGlobals_ResetState();

    node = pool->active_head;
    while (node != NULL) {
        if ((Anim_BoundsOverlap(&node->bounds, &view->cull_bounds_340) != 0) &&
            (Hud_Calc_0005(view->cull_ctx_2e0, &node->bounds) != 0)) {
            f32 lifetime = node->lifetime;

            fade_flag->value = 0;
            if ((lifetime > 0.0f) && ((f64)lifetime <= ANIM_NEAR_FADE_MAX_LIFE)) {
                fade_flag->value = 1;
                fade_rate->value = (f32)((f64)lifetime * ANIM_NEAR_FADE_RATE);
            }
            WorldObj_Update_0021(node);
            fade_flag->value = 0;
        }
        node = node->next;
    }

    CoreCtx_Update_0014();
}

void Anim_Update_0039(void *pool_raw, void *scene_raw) {
    const AnimDecalPool *pool = pool_raw;
    AnimSceneRegistryView *scene = scene_raw;
    const AnimDecalNode *node = pool->active_head;
    void *bounds_raw = gWorldState_0077;
    const BBox3f *world_bounds = bounds_raw;

    while (node != NULL) {
        if (((node->flags_17c & ANIM_DECAL_FLAG_KIND_MASK) == ANIM_DECAL_FLAG_KIND_VISIBLE) &&
            (AnimPose_Get_0118(Anim_AddrToPtr(Anim_PtrToAddr(node))) != 0) &&
            (Anim_BoundsOverlap(&node->bounds, world_bounds) != 0) &&
            (scene->visible_count != ANIM_VISIBLE_DECAL_LIMIT)) {
            scene->visible_list[scene->visible_count] = Anim_AddrToPtr(Anim_PtrToAddr(node));
            scene->visible_count++;
        }
        node = node->next;
    }
}

s32 Anim_Update_0040(s32 pool_addr) {
    AnimDecalPool *pool = Anim_AddrToPtr((u32)pool_addr);
    AnimDecalNode *node = Anim_AllocDecalNode(pool);

    return (s32)(uintptr_t)node;
}

s32 Anim_Get_0041(void *pool_raw, void *node_raw) {
    AnimDecalPool *pool = pool_raw;
    AnimDecalNode *node = node_raw;

    Anim_UnlinkDecalNode(pool, node);
    return 0;
}

s32 Anim_Update_0042(
    void *pool_raw,
    s32 subtype_id,
    s32 sector_addr,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    s32 yaw_bits,
    s32 vel_x_bits,
    s32 vel_y_bits,
    s32 vel_z_bits,
    f32 scale_x,
    f32 scale_y,
    f32 scale_z,
    void *ref_count_raw
) {
    AnimMeshPool *pool = pool_raw;
    void *scene_raw = gSceneRegistry;
    const AnimSceneRegistryView *scene = scene_raw;
    const SwarmMeshContainer *scene_mc = scene_raw;
    void *world_gate_raw = kWorldTable_0030;
    const AnimGlobalWord *world_gate = world_gate_raw;
    void *default_model_raw = kWorldTable_0028;
    const AnimGlobalWord *default_model = default_model_raw;
    s32 *ref_count = ref_count_raw;
    AnimMeshNode *result = NULL;
    s32 slot_idx;
    s32 rom_addr;
    s32 idx_handle_addr;
    SwarmOffsetTable **idx_handle;
    u32 info_size;
    void *info_rom;
    s32 info_handle_addr;

    slot_idx = RenderSet_Get_0010(gSceneRegistry, subtype_id);
    if (slot_idx == -1) {
        return 0;
    }

    rom_addr = (s32)(uintptr_t)CoreTable_Get_0004(
        (s32)(uintptr_t)scene->offset_table_40,
        (s32)(uintptr_t)scene->base_data_14,
        slot_idx
    );
    idx_handle_addr = Boot_Update_0003(0, rom_addr, 0x18, 0, 0, 0, "anim object index", 1);
    idx_handle = Anim_AddrToPtr((u32)idx_handle_addr);
    if (idx_handle == NULL) {
        return 0;
    }

    info_rom = SwarmOffsetTable_GetEntryWithSize(*idx_handle, Anim_AddrToPtr((u32)rom_addr), 0, &info_size);
    info_handle_addr = Boot_Update_0003(
        0,
        (s32)(uintptr_t)info_rom,
        (s32)info_size,
        0,
        0,
        0,
        "anim object info",
        1
    );
    if (info_handle_addr != 0) {
        SwarmOffsetTable **info_handle = Anim_AddrToPtr((u32)info_handle_addr);
        const AnimObjectInfoHeader *info_entry = SwarmOffsetTable_GetEntry(*info_handle, 0);
        s32 table_entry = RenderSet_Update_0060(gSceneRegistry, info_entry->render_set_id_1c);
        Vec3f scale_vec;

        scale_vec.x = scale_x;
        scale_vec.y = scale_y;
        scale_vec.z = scale_z;
        Math_Calc_0008(&scale_vec, &scale_vec, ActorFx_Calc_0066((s32)info_entry->speed_scale_id_1e));

        if ((world_gate->value != 0) && (table_entry != 0)) {
            s32 resolved_subtype = subtype_id;
            AnimMeshNode *node;

            if ((u32)(resolved_subtype + 1) < 2U) {
                resolved_subtype = (s32)SwarmMeshContainer_GetSpanValue(scene_mc, slot_idx);
            }

            node = Anim_AllocMeshNode(pool, ref_count);
            if (node != NULL) {
                result = node;
                RenderMesh_Update_0020(
                    node,
                    slot_idx,
                    resolved_subtype,
                    Anim_AddrToPtr((u32)default_model->value),
                    table_entry,
                    -1,
                    Anim_AddrToPtr((u32)sector_addr),
                    Anim_BitsToF32(yaw_bits),
                    Anim_BitsToF32(pos_x_bits),
                    Anim_BitsToF32(pos_y_bits),
                    Anim_BitsToF32(pos_z_bits),
                    ANIM_MESH_SPAWN_FLAGS,
                    scale_vec.x,
                    scale_vec.y,
                    scale_vec.z,
                    Anim_BitsToF32(vel_x_bits),
                    Anim_BitsToF32(vel_y_bits),
                    Anim_BitsToF32(vel_z_bits),
                    0
                );
                RenderMesh_Get_0039(result, 0);
            }
        }

        if (result != NULL) {
            result->status_flags |= ANIM_MESH_INIT_EXTRA_FLAGS;
        }
        Boot_Update_0015(0, info_handle);
    }

    Boot_Update_0015(0, idx_handle);
    return (s32)(uintptr_t)result;
}

s32 Anim_Update_0043(s32 pool_addr, s32 src_addr) {
    AnimMeshPool *pool = Anim_AddrToPtr((u32)pool_addr);
    const AnimMeshSpawnSource *src = Anim_AddrToPtr((u32)src_addr);
    void *scene_raw = gSceneRegistry;
    const SwarmMeshContainer *scene_mc = scene_raw;
    void *world_gate_raw = kWorldTable_0030;
    const AnimGlobalWord *world_gate = world_gate_raw;
    void *default_model_raw = kWorldTable_0028;
    const AnimGlobalWord *default_model = default_model_raw;
    u16 subtype = src->subtype_c4;
    u8 orig_slot = src->slot_id_00;
    s32 table_entry = src->table_entry_14;
    u8 life_param = src->life_param_1e9;
    void *sector = src->sector_10;
    f32 yaw = src->yaw_5c;
    Vec3f pos = src->pos;
    Vec3f vel = src->vel;
    Vec3f scale = src->scale;
    u8 slot = orig_slot;
    AnimMeshNode *node;

    if ((world_gate->value == 0) || (table_entry == 0)) {
        return 0;
    }

    if (slot == 0xFFU) {
        slot = (u8)RenderSet_Get_0010(gSceneRegistry, (s32)subtype);
        if (slot == orig_slot) {
            return 0;
        }
    }

    if ((u32)(subtype + 1U) < 2U) {
        subtype = (u16)SwarmMeshContainer_GetSpanValue(scene_mc, (s32)slot);
    }

    node = Anim_AllocMeshNode(pool, NULL);
    if (node == NULL) {
        return 0;
    }

    RenderMesh_Update_0020(
        node,
        (s32)slot,
        (s32)subtype,
        Anim_AddrToPtr((u32)default_model->value),
        table_entry,
        (s32)life_param,
        sector,
        yaw,
        pos.x,
        pos.y,
        pos.z,
        ANIM_MESH_SPAWN_FLAGS,
        scale.x,
        scale.y,
        scale.z,
        vel.x,
        vel.y,
        vel.z,
        0
    );
    RenderMesh_Get_0039(node, 0);
    return (s32)(uintptr_t)node;
}

void Anim_Update_0044(void *node_raw) {
    AnimMeshNode *node = node_raw;
    void *free_list_raw = &gAnimState_0044;
    SwarmListHeader *free_list = free_list_raw;
    void *active_list_raw = &gAnimState_0045;
    SwarmListHeader *active_list = active_list_raw;

    Anim_FreeMeshNode(active_list, free_list, node);
}

s32 Anim_Update_0045(
    void *pool_raw,
    s32 slot_idx,
    s32 subtype_id,
    s32 table_entry,
    s32 life_param,
    s32 sector_addr,
    s32 pos_x_bits,
    s32 pos_y_bits,
    s32 pos_z_bits,
    f32 yaw,
    s32 vel_x_bits,
    s32 vel_y_bits,
    s32 vel_z_bits,
    s32 scale_x_bits,
    s32 scale_y_bits,
    s32 scale_z_bits,
    void *ref_count_raw
) {
    AnimMeshPool *pool = pool_raw;
    void *scene_raw = gSceneRegistry;
    const SwarmMeshContainer *scene_mc = scene_raw;
    void *world_gate_raw = kWorldTable_0030;
    const AnimGlobalWord *world_gate = world_gate_raw;
    void *default_model_raw = kWorldTable_0028;
    const AnimGlobalWord *default_model = default_model_raw;
    s32 *ref_count = ref_count_raw;
    s32 resolved_slot = slot_idx;
    s32 resolved_subtype = subtype_id;
    AnimMeshNode *node;

    if ((world_gate->value == 0) || (table_entry == 0)) {
        return 0;
    }

    if (resolved_slot == -1) {
        resolved_slot = RenderSet_Get_0010(gSceneRegistry, resolved_subtype);
        if (resolved_slot == -1) {
            return 0;
        }
    }

    if ((u32)(resolved_subtype + 1) < 2U) {
        resolved_subtype = (s32)SwarmMeshContainer_GetSpanValue(scene_mc, resolved_slot);
    }

    node = Anim_AllocMeshNode(pool, ref_count);
    if (node == NULL) {
        return 0;
    }

    RenderMesh_Update_0020(
        node,
        resolved_slot,
        resolved_subtype,
        Anim_AddrToPtr((u32)default_model->value),
        table_entry,
        life_param,
        Anim_AddrToPtr((u32)sector_addr),
        yaw,
        Anim_BitsToF32(pos_x_bits),
        Anim_BitsToF32(pos_y_bits),
        Anim_BitsToF32(pos_z_bits),
        ANIM_MESH_SPAWN_FLAGS,
        Anim_BitsToF32(scale_x_bits),
        Anim_BitsToF32(scale_y_bits),
        Anim_BitsToF32(scale_z_bits),
        Anim_BitsToF32(vel_x_bits),
        Anim_BitsToF32(vel_y_bits),
        Anim_BitsToF32(vel_z_bits),
        0
    );
    RenderMesh_Get_0039(node, 0);
    return (s32)(uintptr_t)node;
}

void Anim_Update_0046(void *pool_raw, s32 reg_ctx_addr) {
    AnimMeshPool *pool = pool_raw;
    void *reg_ctx = Anim_AddrToPtr((u32)reg_ctx_addr);
    AnimMeshNode *node = Anim_AddrToPtr(pool->active_list.head);
    void *bounds_raw = gWorldState_0077;
    const BBox3f *world_bounds = bounds_raw;

    while (node != NULL) {
        AnimMeshNode *next = node->next;

        if (Anim_BoundsOverlap(&node->bounds_c8, world_bounds) != 0) {
            RenderSet_Update_0046(reg_ctx, node);
            if ((node->ref_count != NULL) && (node->active_timer_154 == 0)) {
                *(node->ref_count) -= 1;
                node->ref_count = NULL;
            }
        } else {
            node->status_flags &= ~ANIM_MESH_ACTIVE_VIS_FLAG;
            Anim_FreeMeshNode(&pool->active_list, &pool->free_list, node);
        }

        node = next;
    }
}

s32 Anim_Update_0047(s32 pool_addr, s32 ref_count_addr) {
    AnimMeshPool *pool = Anim_AddrToPtr((u32)pool_addr);
    s32 *ref_count = Anim_AddrToPtr((u32)ref_count_addr);
    AnimMeshNode *node = Anim_AllocMeshNode(pool, ref_count);

    return (s32)(uintptr_t)node;
}

void Anim_Update_0048(s32 pool_addr, void *node_raw) {
    AnimMeshPool *pool = Anim_AddrToPtr((u32)pool_addr);
    AnimMeshNode *node = node_raw;

    Anim_FreeMeshNode(&pool->active_list, &pool->free_list, node);
}
