/* Animation slot lifecycle, mesh actor spawning, root motion blending, and movement callbacks. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "render/anim_slot_root_motion.h"

#include <string.h>

static const RenderMeshLightSlot s_default_light_slot = {
    { 0x38383800U, 0x38383800U, 0xFFFFFF00U, 0xFFFFFF00U, 0x00007F00U, 0x00000000U }
};

void RenderMesh_Get_0012(void *anim_slot_raw) {
    RenderMeshAnimSlot *slot = anim_slot_raw;

    slot->anim_id = -1;
    slot->target_id = 0;
    slot->frame = 0.0f;
    slot->frame_count = 0;
    slot->loop_flag = 0U;
    slot->dirty_flag = 1U;
    slot->cache_handle = NULL;
}

void RenderMesh_Update_0013(void *anim_slot_raw) {
    RenderMeshAnimSlot *slot = anim_slot_raw;

    Boot_Update_0015(0, slot->cache_handle);
    slot->cache_handle = NULL;
}

s32 RenderMesh_Update_0014(void *anim_slot_raw) {
    const RenderMeshAnimSlot *slot = anim_slot_raw;

    if (slot->cache_handle == NULL) {
        return 0;
    }
    return Boot_Stub_0008(slot->cache_handle) != 0;
}

void *RenderMesh_Update_0015(void *anim_slot_raw) {
    SwarmOffsetTable *anim_table = WorldObj_Get_0036(anim_slot_raw);
    SwarmOffsetTable *group_table = SwarmOffsetTable_GetEntry(anim_table, 3);

    return SwarmOffsetTable_GetEntry(group_table, 0);
}

void *RenderMesh_Update_0016(void *anim_slot_raw) {
    SwarmOffsetTable *anim_table = WorldObj_Get_0036(anim_slot_raw);
    RenderMeshFxGroupEntry *fx_group = SwarmOffsetTable_GetEntry(anim_table, 4);

    return fx_group->fx_data;
}

s32 RenderMesh_Update_0017(void *anim_slot_raw) {
    SwarmOffsetTable *anim_table = WorldObj_Get_0036(anim_slot_raw);
    const RenderMeshFxGroupEntry *fx_group = SwarmOffsetTable_GetEntry(anim_table, 4);

    return fx_group->fx_count;
}

void RenderMesh_Update_0018(void *anim_slot_raw, f32 frame) {
    const RenderMeshAnimSlot *slot = anim_slot_raw;
    SwarmOffsetTable *anim_table = WorldObj_Get_0036(anim_slot_raw);
    const RenderMeshAnimAngleHeader *angle_hdr = SwarmOffsetTable_GetEntry(anim_table, 0);
    s32 max_frame_idx = (s32)slot->frame_count - 1;
    s32 frame_idx = (s32)frame;
    s32 next_frame_idx = frame_idx + 1;
    f32 from_angle;
    f32 to_angle;

    if (next_frame_idx < max_frame_idx) {
        max_frame_idx = next_frame_idx;
    }

    from_angle = (f32)angle_hdr->angles[frame_idx] * RENDER_MESH_SHORT_ANGLE_TO_RAD;
    to_angle = (f32)angle_hdr->angles[max_frame_idx] * RENDER_MESH_SHORT_ANGLE_TO_RAD;
    /* Tail-calls Math_Update_0049 (returns f32). */
    (void)Math_Update_0049(frame - (f32)frame_idx, from_angle, to_angle);
}

s32 RenderMesh_Update_0019(s32 slot_addr, s32 table_addr, s32 base_addr, s32 anim_index) {
    RenderMeshAnimSlot *slot = (RenderMeshAnimSlot *)(uintptr_t)(u32)slot_addr;
    const SwarmOffsetTable *table = (const SwarmOffsetTable *)(uintptr_t)(u32)table_addr;
    SwarmOffsetTable *base_view = (SwarmOffsetTable *)(uintptr_t)(u32)base_addr;
    void *base_data = base_view;
    u32 entry_size = 0U;
    void *rom_addr;
    s32 cache_handle_addr;
    SwarmOffsetTable **cache_handle_view;
    SwarmOffsetTable *anim_table;
    const RenderMeshAnimAngleHeader *angle_hdr;
    SwarmOffsetTable *group_table;
    const RenderMeshAnimHeader *anim_hdr;

    if (anim_index == -1) {
        slot->cache_handle = NULL;
        return 0;
    }

    rom_addr = SwarmOffsetTable_GetEntryWithSize(table, base_data, anim_index, &entry_size);
    cache_handle_addr = Boot_Update_0003(
        0,
        (s32)(uintptr_t)rom_addr,
        (s32)entry_size,
        RENDER_MESH_ANIM_CACHE_TAG,
        slot_addr,
        (s32)(uintptr_t)WorldObj_Update_0031,
        "animation",
        0
    );
    cache_handle_view = (SwarmOffsetTable **)(uintptr_t)(u32)cache_handle_addr;
    slot->cache_handle = cache_handle_view;

    if (RenderMesh_Update_0014(slot) == 0) {
        return 0;
    }

    anim_table = WorldObj_Get_0036(slot);
    angle_hdr = SwarmOffsetTable_GetEntry(anim_table, 0);
    slot->anim_id = (s16)anim_index;
    slot->frame_count = (s16)angle_hdr->frame_count;

    group_table = SwarmOffsetTable_GetEntry(anim_table, 3);
    anim_hdr = SwarmOffsetTable_GetEntry(group_table, 0);
    slot->loop_start_frame = (s32)anim_hdr->slot_02;
    return 1;
}

void RenderMesh_Update_0020(
    void *actor_raw,
    s32 type_id_param,
    s32 alt_id_param,
    void *unused_model_data,
    s32 desc_addr,
    s32 life_param,
    void *sector_ptr,
    f32 yaw,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    u32 status_flags,
    f32 scale_x,
    f32 scale_y,
    f32 scale_z,
    f32 vel_x,
    f32 vel_y,
    f32 vel_z,
    s32 unused_grid_result
) {
    RenderMeshActor *actor = actor_raw;
    s16 type_id = (s16)type_id_param;
    s16 alt_id = (s16)alt_id_param;
    Quat4f pose_quat;
    u32 actor_kind;
    void *init_entry = NULL;
    s32 anim_arg = 0;
    void *scene_raw = gSceneRegistry;
    const RenderMeshSceneRegistry *scene = scene_raw;

    (void)unused_model_data;
    (void)unused_grid_result;

    actor->status_flags &= ~RENDER_MESH_FLAG_ANIM_INFO;
    if (type_id == -1) {
        type_id = (s16)RenderSet_Get_0010(gSceneRegistry, (s32)alt_id);
        if (type_id == -1) {
            return;
        }
    }

    actor->vel.x = 0.0f;
    actor->vel.y = 0.0f;
    actor->vel.z = 0.0f;
    actor->accel_24.x = 0.0f;
    actor->accel_24.y = 0.0f;
    actor->accel_24.z = 0.0f;
    actor->standing_actor_3c = 0;

    actor->active_type = 1U;
    actor->type_id_02 = type_id;
    actor->desc = (RenderMeshActorDesc *)(uintptr_t)(u32)desc_addr;
    actor->tri_10 = sector_ptr;
    actor->yaw = yaw;
    actor->pos.x = pos_x;
    actor->pos.y = pos_y;
    actor->pos.z = pos_z;
    actor->status_flags = status_flags;
    actor->scale.x = scale_x;
    actor->scale.y = scale_y;
    actor->scale.z = scale_z;
    actor->vel.x = vel_x;
    actor->vel.y = vel_y;
    actor->vel.z = vel_z;
    actor->actor_type_c4 = (u16)alt_id;

    AnimPose_Update_0125(&pose_quat, actor_raw);
    actor->orient_quat_4c = pose_quat;
    actor->height_offset_60 = 0.0f;
    actor->anim_key_c6 = 0U;
    actor->blend_ease_out_119 = 0U;
    actor->blend_ease_in_118 = 0U;
    actor->ang_vel_30.x = 0.0f;
    actor->ang_vel_30.y = 0.0f;
    actor->ang_vel_30.z = 0.0f;
    actor->attach_fx_mask_2a4 = 2;

    RenderMesh_Get_0012(&actor->anim_slot_e4);
    RenderMesh_Get_0012(&actor->blend_slot_f8);
    RenderMesh_Get_0044(actor_raw, 0);

    actor->status_flags = (actor->status_flags & ~RENDER_MESH_FLAG_LOCK_ANIM) |
                          RENDER_MESH_FLAG_ACTIVE |
                          RENDER_MESH_FLAG_SCENE_INIT;
    Math_Calc_0020(&actor->transform_mtx);
    actor->mtx_addr = 0;
    actor->prev_mtx_addr = 0;
    actor->bone_mtx_state_ac = 0;
    actor->emit_fx_flag_11b = 0U;

    if (((actor->status_flags & RENDER_MESH_FLAG_SKIP_TARGET) == 0U) && (actor->tri_10 != NULL)) {
        f32 ground_y = AnimPose_Update_0167(actor_raw, NULL);

        if ((actor->pos.y - ground_y) < RENDER_MESH_GROUND_SNAP_MAX_DELTA) {
            actor->pos.y = ground_y;
        }
    }

    actor->status_flags |= RENDER_MESH_FLAG_HIT_TEST | RENDER_MESH_FLAG_ROOT_MOTION;
    if ((actor->desc->actor_kind == 0) || ((actor->status_flags & RENDER_MESH_FLAG_SKIP_TARGET) != 0U)) {
        actor->status_flags &= ~RENDER_MESH_FLAG_ROOT_MOTION;
    }

    actor_kind = (u32)actor->desc->actor_kind;
    if (actor_kind < RENDER_MESH_ACTOR_KIND_LIMIT) {
        void *table_raw = kRenderTable_0001;
        void * const *init_table = table_raw;

        if (actor_kind == RENDER_MESH_ACTOR_KIND_PLAYER) {
            s32 matched_player_slot = FALSE;
            RenderMeshPlayerSlot *slots = (RenderMeshPlayerSlot *)(uintptr_t)(u32)gRenderState_0109;
            s32 slot_idx;

            for (slot_idx = 0; slot_idx < gRenderState_0110; slot_idx++) {
                void *primary_ptr = &slots[slot_idx];
                void *secondary_ptr = slots[slot_idx].secondary_actor;

                if (primary_ptr == actor_raw) {
                    init_entry = NULL;
                    matched_player_slot = TRUE;
                    break;
                }
                if (secondary_ptr == actor_raw) {
                    void *alt_entry_raw = kRenderTable_0016;

                    init_entry = alt_entry_raw;
                    matched_player_slot = TRUE;
                    break;
                }
            }

            if (matched_player_slot == FALSE) {
                init_entry = init_table[actor_kind];
            }
        } else {
            init_entry = init_table[actor_kind];
        }
    }

    WorldEvt_Update_0012(actor_raw, actor->world_evt_150, init_entry);
    if (actor->sub_obj_180 != NULL) {
        anim_arg = -(s32)actor->anim_index_21e;
    }

    actor->sub_obj_1bc = NULL;
    if (life_param != -1) {
        CoreCmd_Update_0043(actor->cmd_state_1e8, (s8)life_param, &actor->pos);
    }

    RenderMesh_Update_0022(
        actor_raw,
        (s32)(uintptr_t)scene->offset_table_40,
        (s32)(uintptr_t)scene->base_data_14,
        (s16)anim_arg
    );

    actor->tick_id_2a8 = WorldObj_Get_0017() << 10;
    if ((actor->status_flags & RENDER_MESH_FLAG_SHADOW_INIT) != 0U) {
        void *render_cb_raw = WorldGrid_Update_0003;

        actor->render_cb = render_cb_raw;
        actor->frame_lights[0] = s_default_light_slot;
        actor->frame_lights[1] = s_default_light_slot;
    }
}

s16 RenderMesh_Update_0021(void *actor_raw, s32 anim_id, s32 exclude_slot) {
    const RenderMeshActor *actor = actor_raw;
    s32 info_handle_addr;
    SwarmOffsetTable **info_handle;
    const RenderMeshAnimInfoList *info_list;
    s16 match_idx;
    s16 first_match;
    RenderMeshWeightedPool pool;

    if ((actor->status_flags & RENDER_MESH_FLAG_ANIM_INFO) == 0U) {
        return -1;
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
        return -1;
    }

    info_list = SwarmOffsetTable_GetEntry(*info_handle, 1);
    match_idx = (s16)AnimPose_Get_0098((s32)(uintptr_t)info_list->entries, (s32)actor->anim_key_c6, (u32)anim_id);
    if (match_idx != -1) {
        first_match = match_idx;
        while ((match_idx > 0) && (info_list->entries[match_idx - 1] == anim_id)) {
            match_idx--;
        }

        ActorFx_Stub_0074(&pool);
        while ((match_idx < info_list->count) && (info_list->entries[match_idx] == anim_id)) {
            if ((exclude_slot == -1) || (exclude_slot != (s32)match_idx)) {
                ActorFx_Get_0075(&pool, match_idx, RENDER_MESH_ANIM_WEIGHT_DEFAULT);
            }
            match_idx++;
        }

        if (pool.count == 0) {
            ActorFx_Get_0075(&pool, first_match, RENDER_MESH_ANIM_WEIGHT_DEFAULT);
        }
        match_idx = ActorFx_Update_0076(&pool);
    }

    Boot_Update_0015(0, info_handle);
    return match_idx;
}

void RenderMesh_Update_0022(void *actor_raw, s32 table_addr, s32 base_addr, s16 anim_arg) {
    RenderMeshActor *actor = actor_raw;
    void *anim_obj_ptr;
    s32 idx_handle_addr;
    SwarmOffsetTable **idx_handle;
    SwarmOffsetTable *idx_table;
    u32 anim_info_size = 0U;
    s32 info_handle_addr;
    SwarmOffsetTable **info_handle;
    SwarmOffsetTable *info_table;
    void *info_entry;
    const RenderMeshAnimInfoList *info_list;
    s16 selected_slot;

    actor->status_flags &= ~RENDER_MESH_FLAG_ANIM_INFO;
    anim_obj_ptr = CoreTable_Get_0004(table_addr, base_addr, (s32)(u16)actor->type_id_02);
    idx_handle_addr = Boot_Update_0003(
        0,
        (s32)(uintptr_t)anim_obj_ptr,
        RENDER_MESH_ANIM_INDEX_BYTES,
        0,
        0,
        0,
        "anim object index",
        1
    );
    idx_handle = (SwarmOffsetTable **)(uintptr_t)(u32)idx_handle_addr;
    if (idx_handle == NULL) {
        return;
    }

    idx_table = *idx_handle;
    actor->geom_rom_addr = (s32)(uintptr_t)SwarmOffsetTable_GetEntryWithSize(
        idx_table,
        anim_obj_ptr,
        1,
        &actor->geom_rom_size
    );
    actor->anim_info_rom_addr = (s32)(uintptr_t)SwarmOffsetTable_GetEntryWithSize(
        idx_table,
        anim_obj_ptr,
        0,
        &anim_info_size
    );
    actor->anim_info_rom_size = (s32)anim_info_size;
    actor->anim_table_rom_addr = (s32)(uintptr_t)CoreTable_Get_0004(
        (s32)(uintptr_t)idx_table,
        (s32)(uintptr_t)anim_obj_ptr,
        2
    );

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
    if (info_handle != NULL) {
        info_table = *info_handle;
        info_entry = SwarmOffsetTable_GetEntry(info_table, 0);
        actor->pre_transform_cb(actor_raw, actor->world_evt_150);
        CoreCtx_Calc_0021(&actor->transform_mtx, info_entry, &actor->bounds_c8);
        RenderMesh_Get_0012(&actor->anim_slot_e4);
        RenderMesh_Get_0012(&actor->blend_slot_f8);

        info_list = SwarmOffsetTable_GetEntry(info_table, 1);
        actor->anim_key_c6 = (u16)info_list->count;
        actor->status_flags |= RENDER_MESH_FLAG_ANIM_INFO;

        if (anim_arg > 0) {
            selected_slot = RenderMesh_Update_0021(actor_raw, (s32)anim_arg, -1);
        } else {
            selected_slot = (s16)(-anim_arg);
        }
        if (selected_slot == -1) {
            selected_slot = 0;
        }

        actor->anim_slot_e4.target_id = selected_slot;
        actor->anim_slot_e4.loop_flag = 0U;
        if (actor->anim_slot_e4.anim_id != selected_slot) {
            actor->anim_slot_e4.dirty_flag = 1U;
        }
        actor->cached_mesh_slot_185 = -1;
        actor->anim_index_21e = (s8)selected_slot;
        Boot_Update_0015(0, info_handle);
    }

    Boot_Update_0015(0, idx_handle);
}

void RenderMesh_Update_0023(void *actor_raw) {
    RenderMeshActor *actor = actor_raw;
    u32 status_flags = actor->status_flags;
    void *scene_raw = gSceneRegistry;
    const RenderMeshSceneRegistry *scene = scene_raw;
    Vec3f saved_pos;
    Vec3f step_pos;
    u32 orient_locked;
    s32 info_handle_addr;
    SwarmOffsetTable **info_handle;

    if (((status_flags & RENDER_MESH_FLAG_ANIM_INFO) == 0U) ||
        ((scene->mode == RENDER_MESH_SCENE_MODE_CUTSCENE) && ((status_flags & RENDER_MESH_FLAG_ACTIVE) == 0U))) {
        return;
    }

    orient_locked = status_flags & RENDER_MESH_FLAG_ORIENT_LOCKED;
    saved_pos = actor->pos;
    RenderMesh_Update_0026(actor_raw);
    step_pos = actor->pos;
    actor->pos = saved_pos;

    if ((orient_locked == 0U) && (actor->desc->actor_kind != 0)) {
        s32 actor_kind = actor->desc->actor_kind;

        if (actor_kind != RENDER_MESH_ACTOR_KIND_SPECIAL_C) {
            Math_Calc_0007(&step_pos, &step_pos, &saved_pos);
            Math_Calc_0006(&step_pos, &step_pos, &actor->vel_scale_1a4);
            RenderMesh_Update_0025(actor_raw, &step_pos);

            if (actor->desc->actor_kind == RENDER_MESH_ACTOR_KIND_STANDARD) {
                RenderSet_Update_0004(gSceneRegistry, actor_raw, &saved_pos, &actor->pos);
            }
            if (actor->desc->actor_kind == RENDER_MESH_ACTOR_KIND_SPECIAL_E) {
                AnimPose_Get_0054(actor_raw);
            }
        } else {
            AnimPose_Calc_0067(actor_raw);
        }
    } else if (actor->desc->actor_kind == RENDER_MESH_ACTOR_KIND_SPECIAL_C) {
        AnimPose_Calc_0067(actor_raw);
    }

    RenderMesh_Update_0024(actor_raw);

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
    if (info_handle != NULL) {
        void *info_entry = SwarmOffsetTable_GetEntry(*info_handle, 0);

        actor->pre_transform_cb(actor_raw, actor->world_evt_150);
        CoreCtx_Calc_0021(&actor->transform_mtx, info_entry, &actor->bounds_c8);
        Boot_Update_0015(0, info_handle);
    }
}

void RenderMesh_Update_0024(void *actor_raw) {
    RenderMeshActor *actor = actor_raw;
    u32 status_flags = actor->status_flags;
    u32 orient_locked = status_flags & RENDER_MESH_FLAG_ORIENT_LOCKED;
    s32 pose_changed;
    Quat4f target_quat;
    u32 tri_lock_up;

    if (((status_flags & RENDER_MESH_FLAG_SKIP_TARGET) != 0U) &&
        (actor->desc->actor_kind != RENDER_MESH_ACTOR_KIND_SPECIAL_E)) {
        return;
    }

    pose_changed = AnimPose_Update_0165(actor_raw);
    if (actor->tri_10 == NULL) {
        return;
    }

    AnimPose_Update_0125(&target_quat, actor_raw);
    tri_lock_up = (u32)actor->tri_10->flags_02 & RENDER_MESH_TRI_FLAG_LOCK_UP;
    if (AnimPose_Get_0157(actor_raw) == 0) {
        return;
    }

    if (tri_lock_up != 0U) {
        target_quat.x = 0.0f;
        target_quat.y = 0.0f;
        target_quat.z = 0.0f;
        target_quat.w = 1.0f;
    }

    if (orient_locked != 0U) {
        if ((((actor->status_flags & RENDER_MESH_FLAG_FREEZE_ORIENT) == 0U) && (pose_changed != 0)) ||
            (tri_lock_up != 0U)) {
            Math_Update_0055(&actor->orient_quat_4c, &target_quat);
        }
    } else {
        void *cam_raw = kCameraTable_0008;
        const RenderMeshTiming *timing = cam_raw;
        f32 blend;

        if ((pose_changed != 0) && ((actor->status_flags & RENDER_MESH_FLAG_FREEZE_ORIENT) == 0U)) {
            blend = timing->frame_step * RENDER_MESH_ORIENT_FAST_SCALE;
            if (1.0f < blend) {
                blend = 1.0f;
            }
        } else {
            f64 scaled_step = (f64)timing->frame_step * RENDER_MESH_ORIENT_SLOW_SCALE;

            blend = (1.0 < scaled_step) ? 1.0f : (f32)scaled_step;
        }

        CoreCtx_Update_0030(&actor->orient_quat_4c, blend, &actor->orient_quat_4c, &target_quat);
    }
}

void RenderMesh_Update_0025(void *actor_raw, void *delta_raw) {
    RenderMeshActor *actor = actor_raw;
    const Vec3f *delta = delta_raw;

    if (((actor->status_flags & RENDER_MESH_FLAG_HIT_TEST) != 0U) && (actor->sub_obj_180 != NULL)) {
        RenderMeshHitCtx *hit_ctx = actor->sub_obj_180->hit_ctx;
        f32 saved_slot_08;
        RenderMeshTriSurface *prev_tri;
        s32 hit_result;

        if (hit_ctx == NULL) {
            void *default_hit_raw = &gRenderState_0098;

            hit_ctx = default_hit_raw;
        }

        saved_slot_08 = hit_ctx->slot_08;
        if ((u32)((u32)actor->type_21c - RENDER_MESH_VEHICLE_TYPE_BASE) < RENDER_MESH_VEHICLE_TYPE_COUNT) {
            hit_ctx->slot_08 = 0.0f;
        }

        prev_tri = actor->tri_10;
        hit_result = RenderFx_Update_0078(actor_raw, delta->x, delta->y, delta->z, hit_ctx);
        if (prev_tri != actor->tri_10) {
            actor->prev_tri_1d8 = prev_tri;
        }
        hit_ctx->slot_08 = saved_slot_08;

        if ((prev_tri != NULL) &&
            (actor->tri_10 != NULL) &&
            (prev_tri->surface_id_00 != actor->tri_10->surface_id_00) &&
            (actor->desc->actor_kind == RENDER_MESH_ACTOR_KIND_STANDARD)) {
            const RenderMeshTriMeta *new_meta;
            const RenderMeshTriMeta *old_meta;

            SwarmActor_DispatchEffectSecondary(prev_tri, RENDER_MESH_FX_SEC_LEAVE, (u32)(uintptr_t)actor_raw);
            SwarmActor_DispatchEffectSecondary(actor->tri_10, RENDER_MESH_FX_SEC_ENTER, (u32)(uintptr_t)actor_raw);
            new_meta = RenderSet_Update_0012(gSceneRegistry, actor->tri_10);
            old_meta = RenderSet_Update_0012(gSceneRegistry, prev_tri);
            if (((new_meta->flags_54 & RENDER_MESH_META_FLAG_TRIGGER) != 0U) &&
                ((old_meta->flags_54 & RENDER_MESH_META_FLAG_TRIGGER) == 0U)) {
                SwarmActor_DispatchEffectPrimary(actor_raw, RENDER_MESH_FX_PRIM_SURFACE, (u32)(uintptr_t)actor_raw);
            }
        }

        if (hit_result != 0) {
            if (((actor->status_flags & RENDER_MESH_FLAG_ORIENT_LOCKED) == 0U) &&
                (actor->desc->actor_kind == RENDER_MESH_ACTOR_KIND_STANDARD)) {
                void *render_state_raw = gRenderState_0085;
                const RenderMeshActorPtrSlot *state_slot = render_state_raw;
                const SwarmActorInstance *primary_actor = state_slot->actor;
                void *primary_raw = state_slot->actor;
                const u8 *primary_tag = primary_raw;

                if ((primary_actor != NULL) && ((s32)*primary_tag == RENDER_MESH_ACTOR_KIND_STANDARD)) {
                    SwarmActor_DispatchEffectPrimary(primary_actor, RENDER_MESH_FX_PRIM_HIT, (u32)(uintptr_t)actor_raw);
                }
                actor->flags_18c |= RENDER_MESH_EXT_FLAG_HIT_ACTIVE;
            }
        } else if (actor->desc->actor_kind == RENDER_MESH_ACTOR_KIND_STANDARD) {
            actor->flags_18c &= ~RENDER_MESH_EXT_FLAG_HIT_ACTIVE;
        }

        if (actor->post_move_cb != NULL) {
            actor->post_move_cb(actor_raw, actor->world_evt_150, hit_ctx);
        }
    } else {
        actor->pos = *delta;
    }
}

void RenderMesh_Update_0026(void *actor_raw) {
    RenderMeshActor *actor = actor_raw;
    void *scene_raw = gSceneRegistry;
    const RenderMeshSceneRegistry *scene = scene_raw;
    s32 anim_table_addr;
    SwarmOffsetTable **anim_table_handle;
    RenderMeshAnimSlot *curr_slot;
    RenderMeshAnimSlot *prev_slot;
    s32 transitioned = 0;

    if (scene->mode == RENDER_MESH_SCENE_MODE_CUTSCENE) {
        if (actor->anim_slot_e4.dirty_flag == 0U) {
            actor->anim_slot_e4.loop_flag = 1U;
        }
        if (actor->blend_slot_f8.dirty_flag == 0U) {
            actor->blend_slot_f8.loop_flag = 1U;
        }
        if (((actor->anim_slot_e4.dirty_flag == 0U) &&
             ((actor->status_flags & RENDER_MESH_FLAG_LOCK_ANIM) == 0U)) ||
            ((actor->status_flags & RENDER_MESH_FLAG_ACTIVE) == 0U)) {
            return;
        }
    }

    anim_table_addr = Boot_Update_0003(
        0,
        actor->anim_table_rom_addr,
        (((s32)actor->anim_key_c6 * 4) + 0xF) & ~7,
        RENDER_MESH_ANIM_CACHE_TAG,
        0,
        0,
        "animations index",
        0
    );
    anim_table_handle = (SwarmOffsetTable **)(uintptr_t)(u32)anim_table_addr;
    if (anim_table_handle == NULL) {
        return;
    }

    curr_slot = &actor->anim_slot_e4;
    prev_slot = &actor->blend_slot_f8;
    RenderMesh_Update_0009(
        curr_slot,
        (s32)(uintptr_t)(*anim_table_handle),
        actor->anim_table_rom_addr,
        1,
        &transitioned,
        prev_slot
    );

    if (RenderMesh_Update_0014(curr_slot) != 0) {
        Vec3f curr_delta;
        f32 curr_yaw_delta = 0.0f;
        Vec3f final_delta;
        f32 final_yaw_delta;

        RenderMesh_Update_0010(curr_slot, &curr_delta, &curr_yaw_delta, actor_raw);
        final_delta = curr_delta;
        final_yaw_delta = curr_yaw_delta;

        if ((transitioned != 0) && (prev_slot->anim_id != -1)) {
            const RenderMeshAnimHeader *anim_hdr = RenderMesh_Update_0015(curr_slot);

            if (((anim_hdr->blend_frames != 0U) && ((actor->status_flags & RENDER_MESH_FLAG_SKIP_CULL) != 0U)) ||
                ((actor->flags_18c & RENDER_MESH_EXT_FLAG_BLEND_FORCE) != 0U)) {
                actor->status_flags |= RENDER_MESH_FLAG_LOCK_ANIM;
                actor->blend_elapsed_114 = 0.0f;
                actor->blend_duration_10c = anim_hdr->blend_frames;
                actor->blend_ease_in_118 = anim_hdr->blend_ease_in;
                actor->blend_ease_out_119 = anim_hdr->blend_ease_out;
            } else {
                actor->status_flags &= ~RENDER_MESH_FLAG_LOCK_ANIM;
            }
        }

        if ((actor->status_flags & RENDER_MESH_FLAG_LOCK_ANIM) != 0U) {
            RenderMesh_Update_0009(
                prev_slot,
                (s32)(uintptr_t)(*anim_table_handle),
                actor->anim_table_rom_addr,
                0,
                NULL,
                NULL
            );
            if (RenderMesh_Update_0014(prev_slot) != 0) {
                void *cam_raw = kCameraTable_0008;
                const RenderMeshTiming *timing = cam_raw;
                f32 elapsed = actor->blend_elapsed_114 + timing->frame_step;
                f32 duration = (f32)(s16)actor->blend_duration_10c;

                if (duration < elapsed) {
                    actor->status_flags &= ~RENDER_MESH_FLAG_LOCK_ANIM;
                } else {
                    f64 ease_out = (f64)actor->blend_ease_out_119;
                    f64 ease_in = (f64)actor->blend_ease_in_118;
                    f32 t = elapsed / (duration + timing->frame_step);
                    f64 td = (f64)t;
                    f64 cubic = (ease_out + RENDER_MESH_HERMITE_C3_BIAS + ease_in) * td * td * td;
                    f64 quad = ((RENDER_MESH_HERMITE_C2_BASE - ease_out) - (ease_in + ease_in)) * td * td;
                    f64 linear = (f64)((f32)actor->blend_ease_in_118 * t);
                    Vec3f prev_delta;
                    f32 prev_yaw_delta = 0.0f;

                    actor->blend_elapsed_114 = elapsed;
                    actor->blend_weight_110 = (f32)(cubic + quad + linear);
                    RenderMesh_Update_0010(prev_slot, &prev_delta, &prev_yaw_delta, actor_raw);
                    Math_Calc_0009(&final_delta, actor->blend_weight_110, &prev_delta, &curr_delta);
                    final_yaw_delta = Math_Update_0049(actor->blend_weight_110, prev_yaw_delta, curr_yaw_delta);
                }
                RenderMesh_Update_0013(prev_slot);
            } else {
                actor->status_flags &= ~RENDER_MESH_FLAG_LOCK_ANIM;
            }
        }

        RenderMesh_Update_0013(curr_slot);

        if ((actor->status_flags & RENDER_MESH_FLAG_ROOT_MOTION) != 0U) {
            f32 forward_step;
            s32 yaw_bits;
            Matrix4f rot_mtx;
            Vec3f world_delta;

            actor->yaw -= final_yaw_delta;
            Math_Calc_0051(&actor->yaw);

            forward_step = final_delta.y;
            final_delta.y = 0.0f;
            final_delta.z = forward_step;

            memcpy(&yaw_bits, &actor->yaw, sizeof(yaw_bits));
            Math_Update_0040(&rot_mtx, yaw_bits);
            Math_Calc_0022(&rot_mtx, &final_delta, &world_delta);

            actor->pos.x += world_delta.x * actor->scale.x;
            actor->pos.z += world_delta.z * actor->scale.z;
        }
    }

    Boot_Update_0015(0, anim_table_handle);
}
