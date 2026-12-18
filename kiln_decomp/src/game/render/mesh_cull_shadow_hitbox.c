/* Mesh actor visibility culling, shadow projection, hit-box queries, transform, and animation state helpers. */

#include <string.h>

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/mesh_cull_shadow_hitbox.h"

void RenderMesh_Update_0034(void *actor_raw, void *view_raw) {
    RenderMeshActor *actor = actor_raw;
    RenderMeshViewCtx *view = view_raw;
    u32 status_flags = actor->status_flags;
    s32 info_handle_addr;
    SwarmOffsetTable **info_handle;
    void *info_entry;
    void *world_state_raw = gWorldState_0098;
    const RenderMeshWordSlot *world_state = world_state_raw;
    s32 draw_primary;
    s32 draw_secondary;

    if (((status_flags & RENDER_MESH_FLAG_ANIM_INFO) == 0U) || (actor->render_cb == NULL)) {
        return;
    }

    if ((status_flags & RENDER_MESH_FLAG_ACTIVE) == 0U) {
        actor->status_flags = status_flags & ~RENDER_MESH_FLAG_SKIP_CULL;
        return;
    }

    if ((actor->flags_18c & RENDER_MESH_EXT_FLAG_SKIP_UPDATE) != 0U) {
        return;
    }

    info_handle_addr = Boot_Update_0003(
        0,
        actor->anim_info_rom_addr,
        actor->anim_info_rom_size,
        0,
        0,
        0,
        "anim object info",
        1
    );
    info_handle = (SwarmOffsetTable **)(uintptr_t)(u32)info_handle_addr;
    if (info_handle == NULL) {
        return;
    }

    info_entry = SwarmOffsetTable_GetEntry(*info_handle, 0);
    if (world_state->value != 0U) {
        actor->pre_transform_cb(actor_raw, actor->world_evt_150);
        CoreCtx_Calc_0021(&actor->transform_mtx, info_entry, &actor->bounds_c8);
    }

    draw_primary = 1;
    if ((actor->status_flags & RENDER_MESH_FLAG_FORCE_VIS) != 0U) {
        draw_secondary = 1;
    } else {
        draw_primary = 0;
        draw_secondary = 0;

        if (((actor->tri_10 == NULL) || ((view->layer_mask_64 & actor->tri_10->layer_mask_1c) != 0U)) &&
            (actor->bounds_c8.min.x < view->cull_bounds_340.max.x) &&
            (view->cull_bounds_340.min.x < actor->bounds_c8.max.x) &&
            (actor->bounds_c8.min.z < view->cull_bounds_340.max.z) &&
            (view->cull_bounds_340.min.z < actor->bounds_c8.max.z) &&
            (actor->bounds_c8.min.y < view->cull_bounds_340.max.y) &&
            (view->cull_bounds_340.min.y < actor->bounds_c8.max.y) &&
            (Hud_Calc_0005(view->cull_ctx_2e0, &actor->bounds_c8) != 0) &&
            (actor->tri_10 != NULL)) {
            draw_primary = 1;
            draw_secondary = 1;
        }
    }

    if (((actor->status_flags & RENDER_MESH_FLAG_SUBOBJ_HIDE) != 0U) &&
        (actor->sub_obj_1bc->hide_flag_7c8 != 0)) {
        draw_primary = 0;
        draw_secondary = 0;
    }

    if ((draw_primary != 0) || (draw_secondary != 0)) {
        s32 geom_handle_addr = RenderMesh_Update_0064(actor_raw);
        SwarmOffsetTable **geom_handle = (SwarmOffsetTable **)(uintptr_t)(u32)geom_handle_addr;

        if (geom_handle != NULL) {
            if (((actor->status_flags & RENDER_MESH_FLAG_SKIP_CULL) != 0U) ||
                (RenderMesh_Update_0033(actor_raw, *geom_handle, (s32)(uintptr_t)info_entry) != 0)) {
                Vec3f zero_offset = { 0.0f, 0.0f, 0.0f };
                RenderMeshDrawPacket draw_pkt;
                s32 bit23_flag = (s32)((actor->flags_18c >> 23) & 1U);

                draw_pkt.draw_primary = draw_primary;
                draw_pkt.draw_secondary = draw_secondary;
                draw_pkt.view = view_raw;
                draw_pkt.geom_handle = geom_handle;
                draw_pkt.offset_vec = &zero_offset;
                draw_pkt.aux_param_14 = 0;
                draw_pkt.flag_a = bit23_flag;
                draw_pkt.flag_b = bit23_flag;
                actor->render_cb(actor_raw, actor->world_evt_150, &draw_pkt);
            }
            Boot_Update_0015(0, geom_handle);
        }
    }

    Boot_Update_0015(0, info_handle);
}

void RenderMesh_Update_0035(void *actor_raw, void *pose_raw, void *event_desc_raw) {
    const RenderMeshActor *actor = actor_raw;
    const RenderMeshEventDesc *event_desc = event_desc_raw;

    (void)pose_raw;
    if ((actor->tri_10 != NULL) &&
        (AnimPose_Get_0154(actor_raw) != 0) &&
        ((actor->status_flags & RENDER_MESH_FLAG_FORCE_VIS) == 0U)) {
        RenderMesh_Update_0036(actor_raw, event_desc->shadow_offset_10, 0);
    }
}

void RenderMesh_Update_0036(void *actor_raw, void *offset_vec_raw, s32 shadow_mode) {
    RenderMeshActor *actor = actor_raw;
    const Vec3f *offset_vec = offset_vec_raw;
    RenderMeshTriSurface *tri = actor->tri_10;
    s32 should_draw = (ActorFx_Update_0016(tri) == 0);
    s32 shadow_mtx_addr;
    f32 ground_y;
    f32 height_above_ground;
    f32 base_radius;
    f64 shrunk_radius;
    f64 clamped_radius;
    f32 shadow_radius;
    f32 shadow_scale;
    f32 y_lift;
    Vec3f shadow_pos;
    Matrix4f shadow_mtx;
    f64 raw_alpha;
    u32 target_alpha;
    u32 prev_alpha;
    f64 blended_alpha;
    u32 new_alpha;

    if ((tri != NULL) && ((tri->flags_02 & RENDER_MESH_TRI_FLAG_NO_SHADOW) != 0U)) {
        should_draw = 0;
    }

    if (((actor->status_flags & RENDER_MESH_FLAG_ORIENT_LOCKED) != 0U) || (shadow_mode != 0)) {
        void *slot_raw = gRenderState_0108;
        const SwarmEntitySlot *entity_slot = slot_raw;
        const RenderMeshSubObject *first_entity = SwarmEntitySlot_GetFirstEntity(entity_slot);

        if (first_entity->hide_flag_7c8 != 0) {
            should_draw = 0;
        }
    }

    if (should_draw == 0) {
        return;
    }

    shadow_mtx_addr = Boot_Get_0054(&gRenderState_0100, 1);
    if (shadow_mtx_addr == 0) {
        return;
    }

    ground_y = AnimPose_Update_0123(actor_raw);
    height_above_ground = (actor->pos.y + actor->height_offset_60) - ground_y;

    base_radius = AnimPose_Calc_0159(actor_raw);
    shrunk_radius = (f64)base_radius - ((f64)height_above_ground * RENDER_MESH_SHADOW_SCALE_SHIFT);
    clamped_radius = ((f64)base_radius < shrunk_radius) ? (f64)base_radius : shrunk_radius;
    shadow_radius = (clamped_radius >= 0.0) ? (f32)clamped_radius : 0.0f;

    if (shadow_mode != 0) {
        y_lift = RENDER_MESH_SHADOW_ALT_Y_OFFSET;
        shadow_scale = (f32)((f64)shadow_radius * RENDER_MESH_SHADOW_ALT_SCALE);
    } else {
        y_lift = 0.0f;
        shadow_scale = (f32)((f64)shadow_radius * RENDER_MESH_SHADOW_STD_SCALE);
    }

    shadow_pos.x = actor->pos.x + offset_vec->x;
    shadow_pos.y = ground_y + y_lift + offset_vec->y;
    shadow_pos.z = actor->pos.z + offset_vec->z;

    Math_Update_0016(&shadow_pos, RENDER_MESH_POS_CLAMP_MAX);
    Math_Calc_0054(&actor->orient_quat_4c, &shadow_mtx);
    Math_Calc_0037(&shadow_mtx, shadow_scale, 1.0f, shadow_scale);
    Math_Calc_0036(&shadow_mtx, shadow_pos.x, shadow_pos.y, shadow_pos.z);
    {
        Matrix4f *shadow_mtx_ptr = (Matrix4f *)(uintptr_t)(u32)shadow_mtx_addr;

        CoreCtx_Calc_0026(&shadow_mtx, shadow_mtx_ptr);
    }

    raw_alpha = RENDER_MESH_SHADOW_ALPHA_BASE - ((f64)height_above_ground * RENDER_MESH_SHADOW_ALPHA_SLOPE);
    if (raw_alpha > RENDER_MESH_SHADOW_ALPHA_MAX) {
        target_alpha = 0xFFU;
    } else if (raw_alpha < 0.0) {
        target_alpha = 0U;
    } else {
        target_alpha = (u32)raw_alpha & 0xFFU;
    }

    prev_alpha = (u32)actor->shadow_alpha_11a;
    blended_alpha = (f64)prev_alpha + ((f64)((s32)target_alpha - (s32)prev_alpha) * RENDER_MESH_SHADOW_ALPHA_BLEND);
    new_alpha = (u32)blended_alpha;
    actor->shadow_alpha_11a = (u8)new_alpha;

    Boot_Update_0064(shadow_mtx_addr, (shadow_mode == 0) ? 1 : 0, (s32)(new_alpha & 0xFFU));
}

s32 RenderMesh_Update_0037(void *actor_raw, s32 pos_x_bits, s32 pos_y_bits, s32 pos_z_bits, void *out_hit_raw) {
    const RenderMeshActor *actor = actor_raw;
    RenderMeshHitRegion *out_hit = out_hit_raw;
    Vec3f query_pos;
    s32 mtx_addr = actor->mtx_addr;
    s32 geom_handle_addr;
    SwarmOffsetTable **geom_handle;
    SwarmOffsetTable *parts_table;
    s32 part_count;
    f32 best_dist_sq;
    RenderMeshHitRegion *best_part;
    RenderMeshFixedMtx *bone_mtx_table;
    s32 part_idx;

    if (mtx_addr == 0) {
        mtx_addr = actor->prev_mtx_addr;
        if (mtx_addr == 0) {
            return 0;
        }
    }

    geom_handle_addr = RenderMesh_Update_0064(actor_raw);
    geom_handle = (SwarmOffsetTable **)(uintptr_t)(u32)geom_handle_addr;
    if (geom_handle == NULL) {
        return 0;
    }

    memcpy(&query_pos.x, &pos_x_bits, sizeof(query_pos.x));
    memcpy(&query_pos.y, &pos_y_bits, sizeof(query_pos.y));
    memcpy(&query_pos.z, &pos_z_bits, sizeof(query_pos.z));

    parts_table = SwarmOffsetTable_GetEntry(*geom_handle, 3);
    part_count = (s32)parts_table->count;
    best_dist_sq = RENDER_MESH_FLOAT_MAX;
    best_part = NULL;
    bone_mtx_table = (RenderMeshFixedMtx *)(uintptr_t)(u32)mtx_addr;

    for (part_idx = 0; part_idx < part_count; part_idx++) {
        SwarmOffsetTable *part_entry = SwarmOffsetTable_GetEntry(parts_table, part_idx);
        RenderMeshHitRegion *part_bounds = SwarmOffsetTable_GetEntry(part_entry, 1);

        if ((part_bounds->group_mask_6c & actor->group_mask_15c) != 0U) {
            Vec3f local_center = part_bounds->corners[0];
            Matrix4f bone_mtx;
            Vec3f delta;
            f32 dist_sq;
            s32 corner_idx;

            for (corner_idx = 1; corner_idx < 8; corner_idx++) {
                Math_Calc_0006(&local_center, &local_center, &part_bounds->corners[corner_idx]);
            }
            Math_Calc_0008(&local_center, &local_center, RENDER_MESH_HIT_BOX_INV_EIGHT);
            CoreCtx_Calc_0028(&bone_mtx, &bone_mtx_table[part_idx]);
            Math_Calc_0022(&bone_mtx, &local_center, &delta);
            Math_Calc_0007(&delta, &delta, &query_pos);

            dist_sq = (delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z);
            if (dist_sq < best_dist_sq) {
                best_part = part_bounds;
                best_dist_sq = dist_sq;
            }
        }
    }

    if (best_part != NULL) {
        *out_hit = *best_part;
        if (((actor->status_flags & RENDER_MESH_FLAG_ORIENT_LOCKED) != 0U) &&
            (gActorFreezeFlag != 1U)) {
            out_hit->scale_68 = 1.0f;
        }
    }

    Boot_Update_0015(0, geom_handle);
    return (best_part != NULL) ? 1 : 0;
}

void RenderMesh_Update_0038(void *actor_raw, void *table_slot_raw) {
    RenderMeshActor *actor = actor_raw;
    const s32 * const *table_slot = table_slot_raw;
    s32 new_entry_addr = WorldObj_Update_0003(
        **table_slot,
        0,
        &actor->bounds_c8,
        actor->mtx_addr,
        1
    );

    RenderMeshWordSlot *new_entry_ptr = (RenderMeshWordSlot *)(uintptr_t)(u32)new_entry_addr;

    Boot_Update_0023(table_slot_raw, new_entry_ptr);
}

void RenderMesh_Get_0039(void *actor_raw, s32 unused_param) {
    RenderMeshActor *actor = actor_raw;
    u32 actor_kind = (u32)actor->desc->actor_kind;
    void *table_raw = kRenderTable_0001;
    const RenderMeshActorInitEntry * const *init_table = table_raw;
    const RenderMeshActorInitEntry *entry = NULL;

    (void)unused_param;
    if (actor_kind < RENDER_MESH_ACTOR_KIND_LIMIT) {
        if (actor_kind == RENDER_MESH_ACTOR_KIND_PLAYER) {
            s32 matched_player_slot = FALSE;
            RenderMeshPlayerSlot *slots = (RenderMeshPlayerSlot *)(uintptr_t)(u32)gRenderState_0109;
            s32 slot_idx;

            for (slot_idx = 0; slot_idx < gRenderState_0110; slot_idx++) {
                void *primary_ptr = &slots[slot_idx];
                void *secondary_ptr = slots[slot_idx].secondary_actor;

                if (primary_ptr == actor_raw) {
                    entry = NULL;
                    matched_player_slot = TRUE;
                    break;
                }
                if (secondary_ptr == actor_raw) {
                    void *alt_entry_raw = kRenderTable_0016;

                    entry = alt_entry_raw;
                    matched_player_slot = TRUE;
                    break;
                }
            }

            if (matched_player_slot == FALSE) {
                entry = init_table[actor_kind];
            }
        } else {
            entry = init_table[actor_kind];
        }
    }

    if ((entry != NULL) && (entry->on_init != NULL)) {
        entry->on_init(actor_raw, actor->world_evt_150);
    }

    if ((actor->status_flags & RENDER_MESH_FLAG_TICK_COUNT) != 0U) {
        actor->counter_21f = (u8)(actor->counter_21f + 1U);
    }
}

void RenderMesh_Update_0040(s32 actor_addr, void *spawn_desc_raw) {
    const RenderMeshSpawnDesc *desc = spawn_desc_raw;
    RenderMeshActor *actor_ptr = (RenderMeshActor *)(uintptr_t)(u32)actor_addr;
    s32 table_entry = RenderSet_Update_0060(gSceneRegistry, desc->table_id_22);
    void *sector_ptr = (desc->sector_id_20 == RENDER_MESH_SECTOR_NONE)
                           ? NULL
                           : RenderSet_Update_0014(gSceneRegistry, (s32)desc->sector_id_20);
    f32 yaw = (f32)desc->yaw_raw_24 * RENDER_MESH_SHORT_ANGLE_TO_RAD;
    s32 grid_result = WorldGrid_Update_0014(gSceneRegistry, actor_ptr);
    s32 life_param = (desc->life_param_27 == 0xFFU) ? -1 : (s32)desc->life_param_27;
    Vec3f zero_vel = { 0.0f, 0.0f, 0.0f };
    RenderMeshWordSlot *model_data_ptr = (RenderMeshWordSlot *)(uintptr_t)(u32)desc->model_data_addr_00;

    RenderMesh_Update_0020(
        actor_ptr,
        (s16)desc->type_id_1c,
        (s16)desc->alt_id_1e,
        model_data_ptr,
        table_entry,
        life_param,
        sector_ptr,
        yaw,
        desc->pos.x,
        desc->pos.y,
        desc->pos.z,
        (u32)desc->actor_flags_26,
        desc->scale.x,
        desc->scale.y,
        desc->scale.z,
        zero_vel.x,
        zero_vel.y,
        zero_vel.z,
        grid_result
    );
}

void RenderMesh_Update_0041(void *actor_raw, void *anim_info_entry_raw) {
    RenderMeshActor *actor = actor_raw;

    actor->pre_transform_cb(actor_raw, actor->world_evt_150);
    CoreCtx_Calc_0021(&actor->transform_mtx, anim_info_entry_raw, &actor->bounds_c8);
}

void RenderMesh_Update_0042(void *actor_raw) {
    RenderMeshActor *actor = actor_raw;
    Quat4f orient_quat = actor->orient_quat_4c;
    Quat4f yaw_quat;
    Quat4f combined_quat;
    f32 half_yaw;
    f32 sin_half_yaw;

    if (CoreCmd_Calc_0019() != 0) {
        AnimPose_Update_0179(&orient_quat, actor_raw);
    }

    half_yaw = actor->yaw * RENDER_MESH_HALF_ANGLE_SCALE;
    sin_half_yaw = sinf(half_yaw);
    yaw_quat.x = 0.0f;
    yaw_quat.y = sin_half_yaw;
    yaw_quat.z = 0.0f;
    gMathFloat_0003 = sin_half_yaw;
    yaw_quat.w = cosf(half_yaw);

    Math_Calc_0052(&combined_quat, &yaw_quat, &orient_quat);
    Math_Calc_0054(&combined_quat, &actor->transform_mtx);
    Math_Calc_0037(&actor->transform_mtx, actor->scale.x, actor->scale.y, actor->scale.z);
    Math_Update_0016(&actor->pos, RENDER_MESH_POS_CLAMP_MAX);
    Math_Calc_0036(&actor->transform_mtx, actor->pos.x, actor->pos.y, actor->pos.z);
    Math_Calc_0048(&actor->transform_mtx);
}

void RenderMesh_Stub_0043(void) {
}

void RenderMesh_Get_0044(void *actor_raw, s16 target_anim) {
    RenderMeshActor *actor = actor_raw;

    actor->target_anim_ea = target_anim;
    actor->anim_step_ee = 0U;
    if (actor->curr_anim_e8 != target_anim) {
        actor->anim_dirty_ef = 1U;
    }
}

void RenderMesh_Get_0045(void *actor_raw) {
    RenderMeshActor *actor = actor_raw;

    actor->anim_dirty_ef = 1U;
    actor->anim_time_e4 = 0;
    actor->anim_step_ee = 0U;
    actor->status_flags &= ~RENDER_MESH_FLAG_LOCK_ANIM;
}

s32 RenderMesh_Update_0046(void *actor_raw, s32 anim_id, s32 force_flag) {
    s32 slot_idx = (s32)RenderMesh_Update_0021(actor_raw, anim_id, -1);

    if (slot_idx == -1) {
        return 0;
    }
    return RenderMesh_Update_0047(actor_raw, slot_idx, force_flag);
}

s32 RenderMesh_Update_0047(void *actor_raw, s32 slot_idx, s32 force_flag) {
    const RenderMeshActor *actor = actor_raw;

    if ((slot_idx < 0) || ((force_flag == 0) && ((actor->status_flags & RENDER_MESH_FLAG_LOCK_ANIM) != 0U))) {
        return 0;
    }
    RenderMesh_Get_0044(actor_raw, (s16)slot_idx);
    return 1;
}

s16 RenderMesh_Update_0048(s32 actor_addr, void *weighted_anims_raw, s32 anim_param) {
    RenderMeshActor *actor_ptr = (RenderMeshActor *)(uintptr_t)(u32)actor_addr;
    const RenderMeshWeightedAnim *entry = weighted_anims_raw;
    RenderMeshWeightedPool fx_pool;

    ActorFx_Stub_0074(&fx_pool);
    while (entry->anim_id != -1) {
        if (RenderMesh_Update_0021(actor_ptr, (s32)entry->anim_id, anim_param) != -1) {
            ActorFx_Get_0075(&fx_pool, entry->anim_id, entry->weight);
        }
        entry++;
    }

    return ActorFx_Update_0076(&fx_pool);
}

s32 RenderMesh_Update_0049(void *actor_raw, s32 cache_flag) {
    const RenderMeshActor *actor = actor_raw;
    s32 result = 0;

    if ((actor->status_flags & RENDER_MESH_FLAG_ANIM_INFO) != 0U) {
        s32 info_handle_addr = Boot_Update_0003(
            0,
            actor->anim_info_rom_addr,
            actor->anim_info_rom_size,
            0,
            0,
            0,
            "anim object info",
            cache_flag
        );
        SwarmOffsetTable **info_handle = (SwarmOffsetTable **)(uintptr_t)(u32)info_handle_addr;

        if (info_handle != NULL) {
            s32 geom_handle_addr = RenderMesh_Update_0064(actor_raw);
            SwarmOffsetTable **geom_handle = (SwarmOffsetTable **)(uintptr_t)(u32)geom_handle_addr;

            if (geom_handle != NULL) {
                void *info_entry = SwarmOffsetTable_GetEntry(*info_handle, 0);

                result = RenderMesh_Update_0033(
                    actor_raw,
                    *geom_handle,
                    (s32)(uintptr_t)info_entry
                );
                Boot_Update_0015(0, geom_handle);
            }
            Boot_Update_0015(0, info_handle);
        }
    }

    return result;
}
