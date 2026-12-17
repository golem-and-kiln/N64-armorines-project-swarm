/* World collision/render grid frustum culling, static/dynamic cell object dispatch, and RDP setup. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/grid_frustum_cell_dispatch.h"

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

/* Emits the 4-command RSP clip-ratio moveword sequence (FRUSTRATIO_1 or FRUSTRATIO_2). */
static void WorldGrid_EmitClipRatio(u32 pos_ratio, u32 neg_ratio) {
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RNX, pos_ratio);
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RNY, pos_ratio);
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RPX, neg_ratio);
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RPY, neg_ratio);
}

/* Tests whether an object's 3D AABB strictly overlaps the camera frustum bounds (X, Z, Y order). */
static s32 WorldGrid_BBoxOverlaps(const BBox3f *obj_bounds, const BBox3f *cam_bounds) {
    return (obj_bounds->min.x < cam_bounds->max.x) &&
           (cam_bounds->min.x < obj_bounds->max.x) &&
           (obj_bounds->min.z < cam_bounds->max.z) &&
           (cam_bounds->min.z < obj_bounds->max.z) &&
           (obj_bounds->min.y < cam_bounds->max.y) &&
           (cam_bounds->min.y < obj_bounds->max.y);
}

/* Scans the grid's tag table for the special tag ID (0x33) and returns its index, or -1 if absent. */
static s32 WorldGrid_FindSpecialTagIndex(const WorldGridTagTable *tag_table) {
    s32 i;

    for (i = 0; i < tag_table->count; i++) {
        if (tag_table->ids[i] == WORLD_GRID_SPECIAL_TAG_ID) {
            return i;
        }
    }

    return -1;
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

void WorldGrid_Update_0027(void *grid_raw, void *camera_raw) {
    WorldGridContext *grid = grid_raw;
    WorldGridCamera *camera = camera_raw;
    const void *render_cfg_raw = gWorldState_0094;
    const WorldGridRenderConfig *render_cfg = render_cfg_raw;
    const void *boot_flag_raw = kBootTable_0028;
    const WorldGridIntSlot *boot_flag = boot_flag_raw;
    u32 render_layer_mask = render_cfg->render_layer_mask;
    u32 camera_vis_mask = camera->visibility_mask_64;
    u32 viewport_mask;
    const WorldGridCameraActor *cam_actor;
    s32 special_tag_index;
    s32 allow_special_queue = FALSE;
    s32 cell_index;

    if (render_cfg->viewport_mode == WORLD_GRID_VIEWPORT_MODE_COMPACT) {
        viewport_mask = WORLD_GRID_VIEWPORT_MASK_COMPACT;
    } else if (render_cfg->viewport_mode == WORLD_GRID_VIEWPORT_MODE_ALT) {
        viewport_mask = WORLD_GRID_VIEWPORT_MASK_ALT;
    } else {
        viewport_mask = WORLD_GRID_VIEWPORT_MASK_DEFAULT;
    }

    if (gActorFreezeFlag != 0U) {
        WorldGrid_Update_0026(grid_raw);
        return;
    }

    cam_actor = (const WorldGridCameraActor *)(uintptr_t)(u32)Camera_Get_0022(
        (s32)(uintptr_t)camera_raw);
    special_tag_index = WorldGrid_FindSpecialTagIndex(grid->tag_table_74);

    if ((cam_actor != NULL) && (special_tag_index != -1)) {
        allow_special_queue = (gActorFreezeFlag == 0U);
    }

    WorldGrid_BeginProfile(gWorldState_0070);
    WorldGrid_EmitRdpCmd(WORLD_GRID_RDP_PIPESYNC, 0U);
    WorldGrid_EmitRdpCmd(WORLD_GRID_RDP_SETOTHERMODE_H, WORLD_GRID_RDP_CYCLE_MODE_DATA);

    WorldGrid_BeginProfile(gWorldState_0059);
    SwarmGlobals_ResetState();
    WorldGrid_BeginProfile(gWorldState_0059);

    grid->deferred_count_119c = 0;

    if ((cam_actor != NULL) && ((cam_actor->flags_624 & WORLD_GRID_CAM_ACTOR_FLAG_TIGHT_CLIP) != 0U)) {
        WorldGrid_EmitClipRatio(WORLD_GRID_CLIP_RATIO_1_POS, WORLD_GRID_CLIP_RATIO_1_NEG);
    } else {
        WorldGrid_EmitClipRatio(WORLD_GRID_CLIP_RATIO_2_POS, WORLD_GRID_CLIP_RATIO_2_NEG);
    }

    WorldGrid_EndProfile(gWorldState_0070);

    for (cell_index = 0; cell_index < grid->cell_count_15e0; cell_index++) {
        WorldGridCellEntry *cell = &grid->cells_15e4[cell_index];
        const WorldGridCellBounds2D *cell_bounds = cell->bounds_xz;
        SwarmOffsetTable *chunk_table;
        void *static_list_raw;
        WorldGridStaticList *static_list;
        void *prop_list_raw;
        WorldGridPropList *prop_list;
        s32 obj_index;

        if (!((camera->frustum_bounds_340.min.x < cell_bounds->max_x) &&
              (cell_bounds->min_x < camera->frustum_bounds_340.max.x) &&
              (camera->frustum_bounds_340.min.z < cell_bounds->max_z) &&
              (cell_bounds->min_z < camera->frustum_bounds_340.max.z))) {
            continue;
        }

        Boot_Update_0020(NULL, cell->chunk_handle);
        chunk_table = *cell->chunk_handle;

        WorldGrid_BeginProfile(gWorldState_0041);
        static_list_raw = SwarmOffsetTable_GetEntry(chunk_table, 0);
        static_list = static_list_raw;

        for (obj_index = 0; obj_index < static_list->count; obj_index++) {
            WorldGridStaticObj *obj = &static_list->entries[obj_index];
            u32 layer_mask = obj->layer_info_14->layer_mask_04;

            if (((layer_mask & render_layer_mask) == 0U) ||
                ((layer_mask & viewport_mask) == 0U)) {
                continue;
            }

            obj->chunk_handle_24 = cell->chunk_handle;
            if (boot_flag->value == 0) {
                WorldObj_Update_0014(obj);
            }

            if (((camera_vis_mask & obj->visibility_mask_84) != 0U) &&
                WorldGrid_BBoxOverlaps(&obj->bounds_68, &camera->frustum_bounds_340) &&
                (Hud_Calc_0005(&camera->frustum_planes_2e0, &obj->bounds_68) != 0)) {
                if ((obj->flags_88 & WORLD_GRID_STATIC_FLAG_SPECIAL_QUEUE) != 0U) {
                    if (((s32)obj->tag_index_02 != special_tag_index) ||
                        (allow_special_queue != FALSE)) {
                        if (grid->special_count_bf4 != WORLD_GRID_QUEUE_CAPACITY) {
                            grid->special_queue_af4[grid->special_count_bf4] = obj;
                            grid->special_count_bf4++;
                        }
                    }
                }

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
                s32 suppress_prop = WorldGrid_ShouldSuppressProp(prop);
                u16 prop_flags = prop->flags_17c;

                if (((prop_flags & WORLD_GRID_PROP_FLAG_HIDDEN) == 0U) &&
                    ((camera_vis_mask & prop->visibility_mask_1a0) != 0U) &&
                    (suppress_prop == FALSE) &&
                    WorldGrid_BBoxOverlaps(&prop->bounds_15c, &camera->frustum_bounds_340) &&
                    ((prop_flags & WORLD_GRID_PROP_FLAG_VISIBLE) != 0U) &&
                    (Hud_Calc_0005(&camera->frustum_planes_2e0, &prop->bounds_15c) != 0)) {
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
}
