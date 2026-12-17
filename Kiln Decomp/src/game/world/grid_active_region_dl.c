/* World collision/render grid active-region object updates and cached multi-camera display list pass. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/grid_active_region_dl.h"

/* Resolves the active layer visibility bit mask from the global viewport mode. */
static u32 WorldGrid_SelectViewportMask(u8 viewport_mode) {
    if (viewport_mode == WORLD_GRID_VIEWPORT_MODE_COMPACT) {
        return WORLD_GRID_VIEWPORT_MASK_COMPACT;
    }
    if (viewport_mode == WORLD_GRID_VIEWPORT_MODE_ALT) {
        return WORLD_GRID_VIEWPORT_MASK_ALT;
    }
    return WORLD_GRID_VIEWPORT_MASK_DEFAULT;
}

/* Records the start COP0 Count timestamp for a profiled world grid pass. */
static void WorldGrid_BeginProfile(void *timer_raw) {
    WorldGridProfileTimer *timer = timer_raw;

    timer->active = 0;
    timer->start_count = (u32)__osGetSR();
}

/* Accumulates elapsed microseconds and updates the per-frame EMA on a profiler timer. */
static void WorldGrid_EndProfile(void *timer_raw) {
    WorldGridProfileTimer *timer = timer_raw;
    const void *frame_tag_raw = kCoreTable_0017;
    const WorldGridIntSlot *frame_tag = frame_tag_raw;
    u32 elapsed_counts = (u32)__osGetSR() - timer->start_count;
    u64 elapsed_us;

    if (frame_tag->value != timer->last_frame_tag) {
        f32 prev_accum = timer->accum_us;
        s32 prev_calls = timer->call_count;

        timer->last_frame_tag = frame_tag->value;
        timer->accum_us = 0.0f;
        timer->call_count = 0;
        timer->prev_accum_us = prev_accum;
        timer->prev_call_count = prev_calls;
        timer->smoothed_avg_us =
            (timer->smoothed_avg_us * WORLD_GRID_PROF_EMA_KEEP) +
            (prev_accum * WORLD_GRID_PROF_EMA_NEW);
    }

    elapsed_us = ((u64)elapsed_counts * WORLD_GRID_COP0_TICKS_NUM) / WORLD_GRID_COP0_TICKS_DEN;
    timer->call_count++;
    timer->accum_us += (f32)elapsed_us;
}

/* Appends one 64-bit RDP/RSP command to the active display list cursor in gBootState_0044. */
static void WorldGrid_EmitRdpCmd(u32 w0, u32 w1) {
    WorldGridRdpCommand *cmd = (WorldGridRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

/* Emits the 4-command RSP clip-ratio moveword sequence for FRUSTRATIO_2. */
static void WorldGrid_EmitClipRatio2(void) {
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RNX, WORLD_GRID_CLIP_RATIO_2_POS);
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RNY, WORLD_GRID_CLIP_RATIO_2_POS);
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RPX, WORLD_GRID_CLIP_RATIO_2_NEG);
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RPY, WORLD_GRID_CLIP_RATIO_2_NEG);
}

/* Tests whether an object's 3D AABB strictly overlaps a query/frustum AABB (X, Z, Y order). */
static s32 WorldGrid_BBoxOverlaps(const BBox3f *obj_bounds, const BBox3f *query_bounds) {
    return (obj_bounds->min.x < query_bounds->max.x) &&
           (query_bounds->min.x < obj_bounds->max.x) &&
           (obj_bounds->min.z < query_bounds->max.z) &&
           (query_bounds->min.z < obj_bounds->max.z) &&
           (obj_bounds->min.y < query_bounds->max.y) &&
           (query_bounds->min.y < obj_bounds->max.y);
}

/* Checks whether any camera node's XZ bounds overlap a world grid cell's XZ bounds. */
static s32 WorldGrid_AnyCameraOverlapsCellXZ(const WorldGridCameraNode *cam_head,
                                             const WorldGridCellBounds2D *cell_bounds) {
    const WorldGridCameraNode *cam;

    for (cam = cam_head; cam != NULL; cam = cam->next_04) {
        if ((cam->frustum_bounds_340.min.x < cell_bounds->max_x) &&
            (cell_bounds->min_x < cam->frustum_bounds_340.max.x) &&
            (cam->frustum_bounds_340.min.z < cell_bounds->max_z) &&
            (cell_bounds->min_z < cam->frustum_bounds_340.max.z)) {
            return TRUE;
        }
    }

    return FALSE;
}

/* Checks whether any camera node's frustum AABB and 6 planes intersect an object's 3D AABB. */
static s32 WorldGrid_AnyCameraSeesBBox(WorldGridCameraNode *cam_head, BBox3f *obj_bounds) {
    WorldGridCameraNode *cam;

    for (cam = cam_head; cam != NULL; cam = cam->next_04) {
        if (WorldGrid_BBoxOverlaps(obj_bounds, &cam->frustum_bounds_340) &&
            (Hud_Calc_0005(&cam->frustum_planes_2e0, obj_bounds) != 0)) {
            return TRUE;
        }
    }

    return FALSE;
}

/* Checks whether a dynamic prop should be suppressed based on its pose ID and player profile mode. */
static s32 WorldGrid_ShouldSuppressProp(WorldGridPropObj *prop) {
    u16 pose_id;
    void *entity_slot_raw = gRenderState_0108;
    const SwarmEntitySlot *entity_slot = entity_slot_raw;
    const void *first_entity_raw;
    const WorldGridPlayerEntity *first_entity;

    if (gActorFreezeFlag != 0U) {
        return FALSE;
    }

    pose_id = AnimPose_Update_0176(prop);
    first_entity_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);
    first_entity = first_entity_raw;

    if (first_entity->profile_570->mode_flag_32 != 0) {
        return ((u32)((s32)pose_id - (s32)WORLD_GRID_POSE_FILTER_ALT_BASE) <
                WORLD_GRID_POSE_FILTER_ALT_COUNT);
    }

    return (pose_id == WORLD_GRID_POSE_FILTER_DEFAULT_A) ||
           (pose_id == WORLD_GRID_POSE_FILTER_DEFAULT_B);
}

/* Checks whether a static object is filtered out by its tag ID while actor freeze mode is active. */
static s32 WorldGrid_ShouldSkipFrozenStaticObj(const WorldGridContext *grid,
                                               const WorldGridStaticObj *obj) {
    u16 tag_id;

    if (gActorFreezeFlag != WORLD_GRID_FREEZE_MODE_ACTIVE) {
        return FALSE;
    }

    tag_id = grid->tag_table_74->ids[obj->tag_index_02];
    if ((gWorldState_0096 != WORLD_GRID_FREEZE_SKIP_MODE_A) &&
        (tag_id == WORLD_GRID_FREEZE_TAG_A)) {
        return TRUE;
    }
    if ((gWorldState_0096 != WORLD_GRID_FREEZE_SKIP_MODE_B) &&
        (tag_id == WORLD_GRID_FREEZE_TAG_B)) {
        return TRUE;
    }

    return FALSE;
}

void WorldGrid_Update_0025(void *grid_raw) {
    WorldGridContext *grid = grid_raw;
    const void *render_cfg_raw = gWorldState_0094;
    const WorldGridRenderConfig *render_cfg = render_cfg_raw;
    const void *query_bounds_raw = gWorldState_0077;
    const BBox3f *query_bounds = query_bounds_raw;
    const void *light_flag_raw = kWorldTable_0006;
    const WorldGridIntSlot *light_flag = light_flag_raw;
    u32 render_layer_mask = render_cfg->render_layer_mask;
    u32 viewport_mask = WorldGrid_SelectViewportMask(render_cfg->viewport_mode);
    s32 cell_count = grid->cell_count_15e0;
    s32 cell_index;

    for (cell_index = 0; cell_index < cell_count; cell_index++) {
        SwarmOffsetTable *chunk_table = *grid->cells_15e4[cell_index].chunk_handle;
        void *static_list_raw = SwarmOffsetTable_GetEntry(chunk_table, 0);
        WorldGridStaticList *static_list = static_list_raw;
        void *prop_list_raw;
        WorldGridPropList *prop_list;
        s32 obj_index;

        for (obj_index = 0; obj_index < static_list->count; obj_index++) {
            WorldGridStaticObj *obj = &static_list->entries[obj_index];
            u32 layer_mask = obj->layer_info_14->layer_mask_04;

            if (((layer_mask & render_layer_mask) != 0U) &&
                ((layer_mask & viewport_mask) != 0U) &&
                WorldGrid_BBoxOverlaps(&obj->bounds_68, query_bounds)) {
                WorldObj_Update_0016(obj);
                if (AnimPose_Get_0118(obj) != 0) {
                    if (grid->active_count_8ec != WORLD_GRID_ACTIVE_QUEUE_CAPACITY) {
                        grid->active_queue_ec[grid->active_count_8ec] = obj;
                        grid->active_count_8ec++;
                    }
                }
            }
        }

        prop_list_raw = SwarmOffsetTable_GetEntry(chunk_table, 1);
        prop_list = prop_list_raw;

        for (obj_index = 0; obj_index < prop_list->count; obj_index++) {
            WorldGridPropObj *prop = &prop_list->entries[obj_index];
            u32 layer_mask = prop->layer_info_14->layer_mask_04;
            s32 suppress_prop;

            if (((layer_mask & render_layer_mask) == 0U) ||
                ((layer_mask & viewport_mask) == 0U)) {
                continue;
            }

            suppress_prop = WorldGrid_ShouldSuppressProp(prop);
            if (((prop->flags_17c & WORLD_GRID_PROP_FLAG_SKIP_UPDATE) != 0U) ||
                (suppress_prop != FALSE)) {
                continue;
            }

            if (light_flag->value != 0) {
                Vec3f sample_pos;
                f32 pose_height;

                sample_pos.x = prop->pos_04.x;
                pose_height = AnimPose_Dispatch_0119(prop);
                sample_pos.y = (f32)((f64)prop->pos_04.y +
                                     ((f64)pose_height * WORLD_GRID_PROP_HALF_HEIGHT_SCALE));
                sample_pos.z = prop->pos_04.z;
                RenderSet_Update_0043(grid, (s32)(uintptr_t)&sample_pos, prop->light_result_188);
            }

            if (WorldGrid_BBoxOverlaps(&prop->bounds_15c, query_bounds)) {
                WorldObj_Calc_0023(prop);
                if (grid->active_count_8ec != WORLD_GRID_ACTIVE_QUEUE_CAPACITY) {
                    grid->active_queue_ec[grid->active_count_8ec] = prop;
                    grid->active_count_8ec++;
                }
            }
        }
    }

    Anim_Update_0039(&grid->anim_ctx_9250, grid);
}

void WorldGrid_Update_0026(void *grid_raw) {
    WorldGridContext *grid = grid_raw;
    const void *render_cfg_raw = gWorldState_0094;
    const WorldGridRenderConfig *render_cfg = render_cfg_raw;
    void *cached_dl_raw = kWorldTable_0010;
    WorldGridU32Slot *cached_dl_slot = cached_dl_raw;
    u32 render_layer_mask = render_cfg->render_layer_mask;
    u32 world_vis_mask = (u32)gWorldState_0080;
    u32 viewport_mask = WorldGrid_SelectViewportMask(render_cfg->viewport_mode);

    if (cached_dl_slot->value == 0U) {
        WorldGridCameraNode *cam_list_head = (WorldGridCameraNode *)(uintptr_t)(u32)gWorldState_0089;
        WorldGridRdpCommand *branch_cmd;
        s32 cell_count;
        s32 cell_index;

        if (cam_list_head == NULL) {
            return;
        }

        /* Reserve a branch slot to jump over the cached display list body once finalized. */
        cached_dl_slot->value = gBootState_0044;
        WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_DL_BRANCH, 0U);

        WorldGrid_BeginProfile(gWorldState_0070);
        WorldGrid_EmitRdpCmd(WORLD_GRID_RDP_PIPESYNC, 0U);
        WorldGrid_EmitRdpCmd(WORLD_GRID_RDP_SETOTHERMODE_H, WORLD_GRID_RDP_CYCLE_MODE_DATA);

        WorldGrid_BeginProfile(gWorldState_0059);
        SwarmGlobals_ResetState();
        WorldGrid_BeginProfile(gWorldState_0059);

        grid->deferred_count_119c = 0;
        WorldGrid_EmitClipRatio2();
        WorldGrid_EndProfile(gWorldState_0070);

        cell_count = grid->cell_count_15e0;
        for (cell_index = 0; cell_index < cell_count; cell_index++) {
            WorldGridCellEntry *cell = &grid->cells_15e4[cell_index];
            SwarmOffsetTable *chunk_table;
            void *static_list_raw;
            WorldGridStaticList *static_list;
            void *prop_list_raw;
            WorldGridPropList *prop_list;
            s32 obj_index;

            if (WorldGrid_AnyCameraOverlapsCellXZ(cam_list_head, cell->bounds_xz) == FALSE) {
                continue;
            }

            Boot_Update_0020(NULL, cell->chunk_handle);
            chunk_table = *cell->chunk_handle;

            WorldGrid_BeginProfile(gWorldState_0041);
            static_list_raw = SwarmOffsetTable_GetEntry(chunk_table, 0);
            static_list = static_list_raw;

            for (obj_index = 0; obj_index < static_list->count; obj_index++) {
                WorldGridStaticObj *obj = &static_list->entries[obj_index];
                u32 layer_mask;

                if (WorldGrid_ShouldSkipFrozenStaticObj(grid, obj) != FALSE) {
                    continue;
                }

                layer_mask = obj->layer_info_14->layer_mask_04;
                if (((layer_mask & render_layer_mask) == 0U) ||
                    ((layer_mask & viewport_mask) == 0U) ||
                    ((world_vis_mask & obj->visibility_mask_84) == 0U)) {
                    continue;
                }

                if (WorldGrid_AnyCameraSeesBBox(cam_list_head, &obj->bounds_68) != FALSE) {
                    obj->chunk_handle_24 = cell->chunk_handle;
                    if ((obj->flags_88 & WORLD_GRID_STATIC_FLAG_DEFERRED) != 0U) {
                        if (grid->deferred_count_119c != WORLD_GRID_QUEUE_CAPACITY) {
                            grid->deferred_queue_11a0[grid->deferred_count_119c] = obj;
                            grid->deferred_count_119c++;
                        }
                    } else {
                        WorldObj_Update_0011(obj);
                    }
                }
            }

            WorldGrid_EndProfile(gWorldState_0041);

            WorldGrid_BeginProfile(gWorldState_0045);
            prop_list_raw = SwarmOffsetTable_GetEntry(chunk_table, 1);
            prop_list = prop_list_raw;

            for (obj_index = 0; obj_index < prop_list->count; obj_index++) {
                WorldGridPropObj *prop = &prop_list->entries[obj_index];
                u32 layer_mask = prop->layer_info_14->layer_mask_04;

                if (((layer_mask & render_layer_mask) != 0U) &&
                    ((layer_mask & viewport_mask) != 0U)) {
                    u16 prop_flags = prop->flags_17c;

                    if (((prop_flags & WORLD_GRID_PROP_FLAG_HIDDEN) == 0U) &&
                        ((prop_flags & WORLD_GRID_PROP_FLAG_VISIBLE) != 0U) &&
                        ((world_vis_mask & prop->visibility_mask_1a0) != 0U) &&
                        (WorldGrid_AnyCameraSeesBBox(cam_list_head, &prop->bounds_15c) != FALSE)) {
                        if ((prop->flags_17c & WORLD_GRID_PROP_FLAG_DEFERRED) != 0U) {
                            if (grid->deferred_count_119c != WORLD_GRID_QUEUE_CAPACITY) {
                                grid->deferred_queue_11a0[grid->deferred_count_119c] = prop;
                                grid->deferred_count_119c++;
                            }
                        } else {
                            WorldObj_Update_0021(prop);
                        }
                    }
                }

                WorldGrid_EndProfile(gWorldState_0045);
            }
        }

        WorldGrid_BeginProfile(gWorldState_0051);
        CoreCtx_Update_0014();
        WorldGrid_EndProfile(gWorldState_0051);

        /* Close the cached display list and patch the leading branch past it. */
        WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_ENDDL, 0U);
        branch_cmd = (WorldGridRdpCommand *)(uintptr_t)cached_dl_slot->value;
        cached_dl_slot->value = (u32)(uintptr_t)(branch_cmd + 1);
        branch_cmd->w0 = WORLD_GRID_RSP_DL_BRANCH;
        branch_cmd->w1 = gBootState_0044;
    }

    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_DL_CALL, cached_dl_slot->value);
}
