/* World grid per-frame simulation orchestration, actor update passes, depth-sorted deferred rendering, floor polygon queries, and trigger bitfield dispatch. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/grid_sim_deferred_pass.h"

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

/* Begins a re-entrant nested profiler timing scope. */
static void WorldGrid_BeginNestedProfile(void *timer_raw) {
    WorldGridNestedTimer *timer = timer_raw;

    timer->depth++;
    if (timer->depth == 1) {
        timer->start_count = (u64)(u32)__osGetSR();
    }
}

/* Ends a re-entrant nested profiler timing scope and accumulates elapsed ticks. */
static void WorldGrid_EndNestedProfile(void *timer_raw) {
    WorldGridNestedTimer *timer = timer_raw;

    if (timer->depth == 1) {
        u64 now = (u64)(u32)__osGetSR();

        timer->accum_count += now - timer->start_count;
    }
    timer->depth--;
}

/* Appends one 64-bit RDP/RSP command to the active display list cursor in gBootState_0044. */
static void WorldGrid_EmitRdpCmd(u32 w0, u32 w1) {
    WorldGridRdpCommand *cmd = (WorldGridRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

/* Emits the 4-command RSP clip-ratio moveword sequence for FRUSTRATIO_1. */
static void WorldGrid_EmitClipRatio1(void) {
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RNX, WORLD_GRID_CLIP_RATIO_1_POS);
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RNY, WORLD_GRID_CLIP_RATIO_1_POS);
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RPX, WORLD_GRID_CLIP_RATIO_1_NEG);
    WorldGrid_EmitRdpCmd(WORLD_GRID_RSP_MOVEWORD_CLIP_RPY, WORLD_GRID_CLIP_RATIO_1_NEG);
}

/* Runs the main per-frame world update: lighting cache key sync, grid streaming, camera, FX, actors, and animations. */
void WorldGrid_Update_0015(void *grid_raw) {
    WorldGridContext *grid = grid_raw;
    const void *session_raw = gWorldState_0093;
    const WorldGridSessionState *session = session_raw;
    void *light_key_raw = kWorldTable_0005;
    WorldGridU32Slot *light_key = light_key_raw;
    void *light_dirty_raw = kWorldTable_0006;
    WorldGridIntSlot *light_dirty = light_dirty_raw;
    void *reset_flag_raw = kWorldTable_0010;
    WorldGridIntSlot *reset_flag = reset_flag_raw;
    const void *world_paused_raw = gWorldState_0098;
    const WorldGridIntSlot *world_paused = world_paused_raw;
    const void *sim_enabled_raw = gAiState_0053;
    const WorldGridIntSlot *sim_enabled = sim_enabled_raw;
    u32 prev_light_key;
    u32 next_light_key;

    WorldGrid_BeginProfile(gWorldState_0056);

    prev_light_key = light_key->value;
    reset_flag->value = 0;

    next_light_key = session->blend_alpha_0c;
    if (session->override_light_25c != 0) {
        next_light_key |= WORLD_GRID_LIGHT_KEY_OVERRIDE_BIT;
    }
    light_key->value = next_light_key;

    if (prev_light_key != next_light_key) {
        light_dirty->value = 1;
        Boot_Step_0029(WORLD_GRID_CACHE_FLUSH_TAG);
    } else {
        light_dirty->value = 0;
    }

    RenderSet_Update_0005(grid);
    Anim_Step_0007(grid);
    Boot_Get_0053(&grid->boot_state_d0);
    Boot_Update_0020(NULL, grid->cache_handle_c8);
    RenderFx_Get_0012(&gRenderState_0107);
    ActorSlot_Update_0023(gRenderState_0108);
    WorldGrid_Update_0023(grid);
    WorldGrid_Update_0024(grid);
    WorldGrid_Update_0025(grid);

    if ((grid->pause_mode_123e8 != WORLD_GRID_PAUSE_MODE_FROZEN) &&
        (world_paused->value == 0)) {
        ActorSlot_Update_0022(gRenderState_0108);
    }

    WorldGrid_EndProfile(gWorldState_0056);

    WorldGrid_BeginProfile(gWorldState_0063);
    Camera_Update_0005(gWorldState_0088, (s32)(uintptr_t)grid);
    WorldGrid_EndProfile(gWorldState_0063);

    WorldGrid_BeginProfile(gWorldState_0074);
    RenderDl_Update_0015(&grid->render_dl_19e8);
    WorldGrid_EndProfile(gWorldState_0074);

    if ((grid->pause_mode_123e8 != WORLD_GRID_PAUSE_MODE_FROZEN) &&
        (world_paused->value == 0) &&
        (sim_enabled->value != 0)) {
        const void *timing_raw = kCameraTable_0008;
        const WorldGridFrameTiming *frame_timing = timing_raw;
        f32 sin_half;

        WorldGrid_BeginProfile(gWorldState_0066);
        RenderFx_Update_0010(&gRenderState_0107);
        WorldGrid_EndProfile(gWorldState_0066);

        WorldGrid_BeginProfile(gWorldState_0053);
        WorldGrid_Update_0016(grid, 0U);
        WorldGrid_EndProfile(gWorldState_0053);

        Anim_Update_0008(grid);

        WorldGrid_BeginProfile(gWorldState_0060);
        Anim_Update_0034(&grid->anim_ctx_9250);
        WorldGrid_EndProfile(gWorldState_0060);

        grid->spin_angle_122dc += frame_timing->frame_step * WORLD_GRID_SPIN_ANGLE_RATE;
        sin_half = sinf(grid->spin_angle_122dc * WORLD_GRID_HALF_SCALE);
        gMathFloat_0003 = sin_half;
        grid->spin_quat_122e0.x = 0.0f;
        grid->spin_quat_122e0.y = sin_half;
        grid->spin_quat_122e0.z = 0.0f;
        grid->spin_quat_122e0.w = cosf(grid->spin_angle_122dc * WORLD_GRID_HALF_SCALE);

        RenderSet_Update_0042(grid);
    }

    Anim_Update_0011(grid);
    Anim_Update_0002(grid);
}

/* Executes the profiled actor, player, camera-script, and HUD update passes for the active world grid. */
void WorldGrid_Update_0016(void *grid_raw, u32 unused_param) {
    WorldGridContext *grid = grid_raw;
    const void *world_mode_raw = gWorldState_0097;
    const WorldGridIntSlot *world_mode = world_mode_raw;
    void *timing_raw = kCameraTable_0008;
    WorldGridFrameTiming *frame_timing = timing_raw;
    s32 update_count;
    WorldGridActor **update_list;

    (void)unused_param;

    WorldGrid_BeginNestedProfile(gWorldState_0068);

    update_count = grid->actor_update_count_df8;
    update_list = grid->actor_update_list_bf8;

    if ((gActorFreezeFlag == WORLD_GRID_FREEZE_MODE_COOP) &&
        (ActorSlot_Get_0047(gRenderState_0108) == 0)) {
        WorldGrid_BeginNestedProfile(gWorldState_0062);
        if (world_mode->value == WORLD_GRID_WORLD_MODE_GAMEPLAY) {
            ActorSlot_Update_0015(gRenderState_0108);
        }
        WorldGrid_EndNestedProfile(gWorldState_0062);
    } else {
        s32 actor_idx = 0;

        PlayerMove_Update_0102();
        Anim_Update_0012(grid);

        WorldGrid_BeginNestedProfile(gWorldState_0049);
        while (actor_idx < update_count) {
            WorldGridActor *actor = update_list[actor_idx];
            f32 saved_frame_step;

            if (actor->desc->actor_kind != WORLD_GRID_ACTOR_KIND_PRIORITY) {
                break;
            }

            saved_frame_step = frame_timing->frame_step;
            RenderMesh_Update_0060((s32)(uintptr_t)actor);
            if ((actor->status_flags & WORLD_GRID_ACTOR_FLAG_POST_UPDATE) != 0U) {
                RenderMesh_Update_0023(actor);
            }
            frame_timing->frame_step = saved_frame_step;
            actor_idx++;
        }
        WorldGrid_EndNestedProfile(gWorldState_0049);

        WorldGrid_BeginNestedProfile(gWorldState_0062);
        if (world_mode->value == WORLD_GRID_WORLD_MODE_GAMEPLAY) {
            ActorSlot_Update_0015(gRenderState_0108);
        }
        WorldGrid_EndNestedProfile(gWorldState_0062);

        WorldGrid_BeginNestedProfile(gWorldState_0055);
        if (ActorSlot_Get_0035(gRenderState_0108) != 0) {
            CameraScript_Update_0032(gWorldState_0081);
        }
        WorldGrid_EndNestedProfile(gWorldState_0055);

        WorldGrid_BeginNestedProfile(gWorldState_0073);
        while (actor_idx < update_count) {
            WorldGridActor *actor = update_list[actor_idx];
            f32 saved_frame_step = frame_timing->frame_step;

            WorldGrid_BeginNestedProfile(gWorldState_0065);
            RenderMesh_Update_0060((s32)(uintptr_t)actor);
            WorldGrid_EndNestedProfile(gWorldState_0065);

            WorldGrid_BeginNestedProfile(gWorldState_0069);
            if ((actor->status_flags & WORLD_GRID_ACTOR_FLAG_POST_UPDATE) != 0U) {
                RenderMesh_Update_0023(actor);
            }
            WorldGrid_EndNestedProfile(gWorldState_0069);

            frame_timing->frame_step = saved_frame_step;
            actor_idx++;
        }
        WorldGrid_EndNestedProfile(gWorldState_0073);

        Hud_Update_0148(SwarmAudio_GetStateBuffer());
    }

    WorldGrid_EndNestedProfile(gWorldState_0068);
}

/* Sorts queued deferred/transparent objects back-to-front by camera distance and dispatches their renderers. */
void WorldGrid_Update_0017(void *grid_raw, void *camera_raw) {
    WorldGridContext *grid = grid_raw;
    s32 deferred_count = grid->deferred_count_119c;
    WorldGridSortEntry sort_entries[WORLD_GRID_DEFERRED_SORT_CAP];
    Vec3f cam_pos;
    f32 neg_two_cam_x;
    f32 neg_two_cam_y;
    f32 neg_two_cam_z;
    void *cmp_cb_raw = Anim_Calc_0023;
    void *swap_cb_raw = Anim_Get_0021;
    s32 entry_idx;

    if (deferred_count == 0) {
        return;
    }

    WorldGrid_EmitClipRatio1();

    Camera_Get_0014(&cam_pos, camera_raw);
    neg_two_cam_x = cam_pos.x * WORLD_GRID_NEG_TWO_SCALE;
    neg_two_cam_y = cam_pos.y * WORLD_GRID_NEG_TWO_SCALE;
    neg_two_cam_z = cam_pos.z * WORLD_GRID_NEG_TWO_SCALE;

    for (entry_idx = 0; entry_idx < deferred_count; entry_idx++) {
        WorldGridDeferredObj *obj = grid->deferred_queue_11a0[entry_idx];
        f32 dx;
        f32 dy;
        f32 dz;

        if (obj->kind_00 == WORLD_GRID_DEFERRED_KIND_STATIC) {
            dx = (obj->bounds_68.min.x + obj->bounds_68.max.x) + neg_two_cam_x;
            dy = (obj->bounds_68.min.y + obj->bounds_68.max.y) + neg_two_cam_y;
            dz = (obj->bounds_68.min.z + obj->bounds_68.max.z) + neg_two_cam_z;
        } else {
            dx = (obj->pos_04.x + obj->pos_04.x) + neg_two_cam_x;
            dy = (obj->pos_04.y + obj->pos_04.y) + neg_two_cam_y;
            dz = (obj->pos_04.z + obj->pos_04.z) + neg_two_cam_z;
        }

        sort_entries[entry_idx].obj_addr = (u32)(uintptr_t)obj;
        sort_entries[entry_idx].dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
    }

    Anim_Update_0031(
        sort_entries,
        deferred_count,
        (s32)sizeof(WorldGridSortEntry),
        cmp_cb_raw,
        swap_cb_raw
    );
    SwarmGlobals_ResetState();

    for (entry_idx = 0; entry_idx < deferred_count; entry_idx++) {
        WorldGridDeferredObj *obj =
            (WorldGridDeferredObj *)(uintptr_t)sort_entries[entry_idx].obj_addr;

        switch (obj->kind_00) {
        case WORLD_GRID_DEFERRED_KIND_STATIC:
            WorldObj_Update_0011(obj);
            break;
        case WORLD_GRID_DEFERRED_KIND_MESH:
            RenderMesh_Update_0034(obj, camera_raw);
            break;
        case WORLD_GRID_DEFERRED_KIND_SIMPLE_PROP:
            WorldObj_Update_0021(obj);
            break;
        default:
            break;
        }
    }

    CoreCtx_Update_0014();
}

/* Finds the floor collision polygon containing (pos->x, pos->z) whose surface Y is closest to pos->y. */
s32 WorldGrid_Update_0018(void *grid_raw, void *pos_raw) {
    const WorldGridContext *grid = grid_raw;
    const Vec3f *pos = pos_raw;
    const void *enabled_raw = kWorldTable_0030;
    const WorldGridIntSlot *collision_enabled = enabled_raw;
    WorldGridFloorPolyTable *poly_table;
    WorldGridFloorRegionTable *region_table;
    WorldGridFloorPoly *best_poly = NULL;
    f32 best_dy = 0.0f;
    s32 poly_base_idx = 0;
    s32 region_count;
    s32 region_idx;

    if (collision_enabled->value == 0) {
        return 0;
    }

    poly_table = SwarmOffsetTable_GetEntry(grid->collision_table_58, WORLD_GRID_COLLISION_POLYS_IDX);
    region_table =
        SwarmOffsetTable_GetEntry(grid->collision_table_58, WORLD_GRID_COLLISION_REGIONS_IDX);
    region_count = region_table->count;

    for (region_idx = 0; region_idx < region_count; region_idx++) {
        const WorldGridFloorRegion *region = &region_table->regions[region_idx];

        if ((region->min_x <= pos->x) &&
            (pos->x <= region->max_x) &&
            (region->min_z <= pos->z) &&
            (pos->z <= region->max_z)) {
            u32 local_idx;

            for (local_idx = 0U; local_idx < region->poly_count; local_idx++) {
                WorldGridFloorPoly *poly = &poly_table->polys[poly_base_idx];

                if (ActorFx_Calc_0024(poly, pos->x, pos->z) != 0) {
                    f32 dy = pos->y - ActorFx_Update_0027(poly, pos->x, pos->z);

                    if (dy < 0.0f) {
                        dy = -dy;
                    }
                    if ((best_poly == NULL) || (dy < best_dy)) {
                        best_poly = poly;
                        best_dy = dy;
                    }
                }
                poly_base_idx++;
            }
        } else {
            poly_base_idx += (s32)region->poly_count;
        }
    }

    return (s32)(uintptr_t)best_poly;
}

/* Dispatches ActorFx_Update_0078 when the trigger's level save bit is set and its optional global flag byte is clear. */
void WorldGrid_Update_0019(void *grid_raw, void *trigger_raw) {
    const WorldGridContext *grid = grid_raw;
    const WorldGridFxTriggerDesc *trigger = trigger_raw;
    u8 bit_index = trigger->bit_index_17;
    SwarmOffsetTable *level_list = SwarmOffsetTable_GetEntry(grid->save_data_root_6c, 0);
    SwarmOffsetTable *level_entry =
        SwarmOffsetTable_GetEntry(level_list, grid->level_slot_idx_123e0);
    SwarmOffsetTable *bitfield_block = SwarmOffsetTable_GetEntry(level_entry, 2);
    const u8 *bitfield;
    u32 bit_mask;
    u32 byte_index;

    (void)SwarmOffsetTable_GetEntry(bitfield_block, 0);
    (void)SwarmOffsetTable_GetEntrySize(bitfield_block, 1);
    bitfield = SwarmOffsetTable_GetEntry(bitfield_block, 1);

    bit_mask = 1U << (u32)(bit_index & 7U);
    byte_index = (u32)bit_index >> 3;
    if ((bitfield[byte_index] & bit_mask) == 0U) {
        return;
    }

    if (trigger->flag_index_10 != 0U) {
        SwarmOffsetTable *global_table = (SwarmOffsetTable *)(uintptr_t)gWorldState_0083;
        SwarmOffsetTable *flag_block = SwarmOffsetTable_GetEntry(global_table, 1);
        const u8 *flag_bytes;

        (void)SwarmOffsetTable_GetEntry(flag_block, 0);
        flag_bytes = SwarmOffsetTable_GetEntry(flag_block, 1);
        if (flag_bytes[trigger->flag_index_10] != 0U) {
            return;
        }
    }

    ActorFx_Update_0078(trigger_raw);
}
