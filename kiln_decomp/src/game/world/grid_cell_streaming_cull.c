/* World grid graphicset intensity scaling, streamed section unpacking, actor visibility culling, and active cell streaming. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/grid_cell_streaming_cull.h"

static void WorldGrid_ScaleGraphicsetNibbles(void *handle_slot_raw, f32 scale_factor) {
    if (CoreList_Update_0015(handle_slot_raw, 0) != 0) {
        void **handle_slot = handle_slot_raw;
        void *graphicset_table = *handle_slot;
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < WORLD_GRID_NIBBLE_SLOT_COUNT; slot_idx++) {
            void *block_raw = NULL;
            u8 slot_flag = 0U;
            WorldGridNibbleBlock *block;
            void *sub_raw;
            u16 group_idx;

            Ai_Get_0024(graphicset_table, slot_idx, &block_raw, &slot_flag);
            if (block_raw == NULL) {
                continue;
            }

            block = block_raw;
            sub_raw = block->first_sub;
            for (group_idx = 0U; group_idx < block->group_count; group_idx++) {
                u16 sub_idx;

                for (sub_idx = 0U; sub_idx < block->sub_count; sub_idx++) {
                    WorldGridNibbleSubBlock *sub = sub_raw;
                    u32 nibble_bytes = ((u32)(sub->width * sub->height)) >> 1;
                    u32 byte_idx;

                    for (byte_idx = 0U; byte_idx < nibble_bytes; byte_idx++) {
                        u8 packed = sub->packed_nibbles[byte_idx];
                        s32 hi = (s32)((f32)(packed >> 4) * scale_factor);
                        s32 lo = (s32)((f32)(packed & WORLD_GRID_NIBBLE_MAX) * scale_factor);

                        if (hi >= WORLD_GRID_NIBBLE_LIMIT) {
                            hi = WORLD_GRID_NIBBLE_MAX;
                        }
                        if (lo >= WORLD_GRID_NIBBLE_LIMIT) {
                            lo = WORLD_GRID_NIBBLE_MAX;
                        }
                        sub->packed_nibbles[byte_idx] = (u8)((hi << 4) | lo);
                    }

                    sub_raw = &sub->packed_nibbles[nibble_bytes];
                }
            }
        }
    }
}

static s32 WorldGrid_BBoxOverlaps(const BBox3f *a, const BBox3f *b) {
    return (a->min.x < b->max.x) &&
           (b->min.x < a->max.x) &&
           (a->min.z < b->max.z) &&
           (b->min.z < a->max.z) &&
           (a->min.y < b->max.y) &&
           (b->min.y < a->max.y);
}

void WorldGrid_Update_0020(void *handle_slot_raw) {
    /*
     * NOTE: In MIPS asm, this Boot_Update_0003 graphicset callback receives
     * (context, handle_slot) in ($a0, $a1) and ignores $a0; game_api.h
     * currently declares a 1-arg signature.
     */
    WorldGrid_ScaleGraphicsetNibbles(handle_slot_raw, WORLD_GRID_NIBBLE_SCALE_MEDIUM);
}

void WorldGrid_Update_0021(void *handle_slot_raw) {
    /*
     * NOTE: In MIPS asm, this Boot_Update_0003 graphicset callback receives
     * (context, handle_slot) in ($a0, $a1) and ignores $a0; game_api.h
     * currently declares a 1-arg signature.
     */
    WorldGrid_ScaleGraphicsetNibbles(handle_slot_raw, WORLD_GRID_NIBBLE_SCALE_HIGH);
}

void WorldGrid_Update_0022(void *grid_ctx_raw, void *section_slot_raw) {
    WorldGridContext *grid_ctx = grid_ctx_raw;
    WorldGridHandleSlot *section_slot = section_slot_raw;

    if (CoreList_Update_0015(section_slot, 1) == 0) {
        return;
    }

    {
        SwarmOffsetTable *src_table = section_slot->handle->table;
        WorldGridRawStaticAList *src_static_a = SwarmOffsetTable_GetEntry(src_table, 0);
        WorldGridRawStaticBList *src_static_b = SwarmOffsetTable_GetEntry(src_table, 1);
        WorldGridRawPropList *src_props = SwarmOffsetTable_GetEntry(src_table, 2);
        WorldGridRawLightList *src_lights = SwarmOffsetTable_GetEntry(src_table, 3);
        SwarmOffsetTable *src_extra = SwarmOffsetTable_GetEntry(src_table, 4);
        s32 static_a_count = src_static_a->count;
        s32 static_b_count = src_static_b->count;
        s32 total_static_count = static_a_count + static_b_count;
        s32 prop_count = src_props->count;
        s32 light_count = src_lights->count;
        s32 static_section_bytes =
            (total_static_count * WORLD_GRID_STATIC_OBJ_BYTES) + WORLD_GRID_SECTION_LIST_HDR_BYTES;
        s32 prop_section_bytes =
            (prop_count * WORLD_GRID_PROP_OBJ_BYTES) + WORLD_GRID_SECTION_LIST_HDR_BYTES;
        s32 light_section_bytes =
            (light_count * WORLD_GRID_LIGHT_ENTRY_BYTES) + WORLD_GRID_SECTION_LIST_HDR_BYTES;
        s32 extra_header_bytes = (s32)(((src_extra->count * 4U) + 0x0FU) & ~7U);
        s32 extra_section_bytes = CoreTable_Update_0002(src_extra) + extra_header_bytes;
        s32 total_alloc_bytes =
            WORLD_GRID_SECTION_HEADER_BYTES +
            static_section_bytes +
            prop_section_bytes +
            light_section_bytes +
            extra_section_bytes;
        void **dst_handle = Boot_Update_0027(NULL, section_slot, total_alloc_bytes);

        if (dst_handle != NULL) {
            void *dst_base_raw = *dst_handle;
            WorldGridSectionTable *dst_table = dst_base_raw;
            u8 *dst_bytes = dst_base_raw;
            WorldGridSharedSection *shared_section =
                SwarmOffsetTable_GetEntry(grid_ctx->shared_table_58, 2);
            s32 shared_data_addr = (s32)(uintptr_t)shared_section->data;
            s32 obj_table_addr = (s32)(uintptr_t)grid_ctx->obj_table_40;
            s32 obj_base_addr = (s32)(uintptr_t)grid_ctx->obj_base_14;
            s32 write_offset = WORLD_GRID_SECTION_HEADER_BYTES;
            void *static_out_raw = &dst_bytes[write_offset];
            WorldGridStaticObjList *static_out = static_out_raw;
            void *prop_out_raw;
            WorldGridPropObjList *prop_out;
            void *light_out_raw;
            WorldGridLightList *light_out;
            void *light_ptrs[WORLD_GRID_MAX_SECTION_LIGHTS];
            s32 idx;

            /* Section 0: merged static objects (raw sections 0 and 1). */
            dst_table->count = 0U;
            dst_table->offsets[0] = (u32)write_offset;
            CoreTable_Update_0010(src_static_a, static_out, 1);
            CoreTable_Update_0010(src_static_b, static_out, 1);
            static_out->entry_size = WORLD_GRID_STATIC_OBJ_BYTES;
            static_out->count = total_static_count;

            for (idx = 0; idx < static_a_count; idx++) {
                WorldGridRawStaticA *raw_obj = &src_static_a->entries[idx];
                void *rom_entry = CoreTable_Get_0004(
                    obj_table_addr,
                    obj_base_addr,
                    (s32)raw_obj->model_id_08);

                WorldObj_Update_0009(
                    &static_out->entries[idx],
                    raw_obj,
                    (s32)(uintptr_t)rom_entry,
                    shared_data_addr,
                    *grid_ctx->static_scale_ptr_12288);
            }

            for (idx = 0; idx < static_b_count; idx++) {
                WorldGridRawStaticB *raw_obj = &src_static_b->entries[idx];
                WorldGridStaticObj *dst_obj = &static_out->entries[static_a_count + idx];
                void *rom_entry = CoreTable_Get_0004(
                    obj_table_addr,
                    obj_base_addr,
                    (s32)raw_obj->model_id_28);

                WorldObj_Update_0010(
                    dst_obj,
                    raw_obj,
                    (s32)(uintptr_t)rom_entry,
                    shared_data_addr);
                dst_obj->source_index_8c = idx;
            }

            /* Section 1: dynamic props with persisted stage hidden-state bitset. */
            write_offset += static_section_bytes;
            dst_table->count = 1U;
            dst_table->offsets[1] = (u32)write_offset;
            prop_out_raw = &dst_bytes[write_offset];
            prop_out = prop_out_raw;
            CoreTable_Update_0010(src_props, prop_out, 1);
            prop_out->entry_size = WORLD_GRID_PROP_OBJ_BYTES;
            prop_out->count = prop_count;

            for (idx = 0; idx < prop_count; idx++) {
                WorldGridRawProp *raw_prop = &src_props->entries[idx];
                WorldGridPropObj *dst_prop = &prop_out->entries[idx];
                void *rom_entry = CoreTable_Get_0004(
                    obj_table_addr,
                    obj_base_addr,
                    (s32)raw_prop->model_id_14);
                SwarmOffsetTable *root_state;
                SwarmOffsetTable *stage_state;
                SwarmOffsetTable *prop_state_tbl;
                const u8 *hidden_bitset;
                u16 state_bit;

                WorldObj_Update_0019(
                    dst_prop,
                    raw_prop,
                    (s32)(uintptr_t)rom_entry,
                    shared_data_addr);

                state_bit = dst_prop->state_bit_17e;
                root_state = SwarmOffsetTable_GetEntry(grid_ctx->state_table_6c, 0);
                stage_state = SwarmOffsetTable_GetEntry(root_state, grid_ctx->stage_index_123e0);
                prop_state_tbl = SwarmOffsetTable_GetEntry(stage_state, 1);
                (void)SwarmOffsetTable_GetEntry(prop_state_tbl, 0);
                (void)SwarmOffsetTable_GetEntrySize(prop_state_tbl, 1);
                hidden_bitset = SwarmOffsetTable_GetEntry(prop_state_tbl, 1);
                if ((hidden_bitset[state_bit >> 3] & (u8)(1U << (state_bit & 7U))) != 0U) {
                    dst_prop->flags_17c |= WORLD_GRID_PROP_FLAG_HIDDEN;
                }
            }

            /* Section 2: unpacked light volumes. */
            write_offset += prop_section_bytes;
            dst_table->count = 2U;
            dst_table->offsets[2] = (u32)write_offset;
            light_out_raw = &dst_bytes[write_offset];
            light_out = light_out_raw;
            CoreTable_Update_0010(src_lights, light_out, 1);
            light_out->entry_size = WORLD_GRID_LIGHT_ENTRY_BYTES;
            light_out->count = light_count;

            for (idx = 0; idx < light_count; idx++) {
                Math_Update_0070(&light_out->entries[idx], &src_lights->entries[idx]);
            }

            /* Section 3: copied auxiliary offset table. */
            write_offset += light_section_bytes;
            dst_table->count = 3U;
            dst_table->offsets[3] = (u32)write_offset;
            memcpy(&dst_bytes[write_offset], src_extra, (size_t)extra_section_bytes);

            dst_table->count = WORLD_GRID_SECTION_COUNT;
            dst_table->offsets[4] = (u32)(write_offset + extra_section_bytes);

            /* Bake initial prop lighting from the section's light volume list. */
            for (idx = 0; idx < light_count; idx++) {
                light_ptrs[idx] = &light_out->entries[idx];
            }

            for (idx = 0; idx < prop_count; idx++) {
                WorldGridPropObj *prop = &prop_out->entries[idx];
                Vec3f sample_pos;
                f32 prop_height;

                sample_pos.x = prop->pos_04.x;
                prop_height = AnimPose_Dispatch_0119(prop);
                sample_pos.y =
                    (f32)((f64)prop->pos_04.y + ((f64)prop_height * WORLD_GRID_PROP_HEIGHT_HALF));
                sample_pos.z = prop->pos_04.z;
                RenderSet_Update_0002(
                    light_ptrs,
                    light_count,
                    (s32)(uintptr_t)&sample_pos,
                    prop->light_state_188);
            }
        }

        Boot_Update_0022(NULL, section_slot, dst_handle);
    }
}

void WorldGrid_Update_0023(void *grid_ctx_raw) {
    WorldGridContext *grid_ctx = grid_ctx_raw;
    void *render_cfg_raw = gWorldState_0094;
    const WorldGridRenderConfig *render_cfg = render_cfg_raw;
    void *render_state_raw = gRenderState_0108;
    const WorldGridRenderState *render_state = render_state_raw;
    void *cam_bounds_raw = gCameraState_0027;
    const BBox3f *cam_bounds = cam_bounds_raw;
    void *world_bounds_raw = gWorldState_0077;
    const BBox3f *world_bounds = world_bounds_raw;
    void *world_mode_raw = kWorldTable_0011;
    const WorldGridIntSlot *world_mode_slot = world_mode_raw;
    u32 render_layer_mask = render_cfg->render_layer_mask;
    u32 viewport_mask;
    WorldGridCameraNode *active_camera = NULL;
    s32 use_camera_cull = 0;
    s32 actor_idx;
    s32 actor_end;

    if (render_cfg->viewport_mode == WORLD_GRID_VIEWPORT_MODE_COMPACT) {
        viewport_mask = WORLD_GRID_VIEWPORT_MASK_COMPACT;
    } else if (render_cfg->viewport_mode == WORLD_GRID_VIEWPORT_MODE_ALT) {
        viewport_mask = WORLD_GRID_VIEWPORT_MASK_ALT;
    } else {
        viewport_mask = WORLD_GRID_VIEWPORT_MASK_DEFAULT;
    }

    grid_ctx->visible_actor_count_df8 = 0;
    grid_ctx->type1_actor_count_efc = 0;
    grid_ctx->flagged_actor_count_f84 = 0;
    grid_ctx->type15_actor_count_1008 = 0;
    grid_ctx->special_type3_count_104c = 0;

    ActorSlot_Update_0024(gRenderState_0108, grid_ctx);

    if (render_state->disable_frustum_12d9 == 0U) {
        active_camera = render_state->active_camera_58;
    }

    if (CoreCmd_Calc_0019() == 0) {
        use_camera_cull = (grid_ctx->disable_cull_123dc == 0);
    }

    actor_end = grid_ctx->actor_range_end_e8;
    for (actor_idx = grid_ctx->actor_range_start_e4; actor_idx < actor_end; actor_idx++) {
        WorldGridActor *actor = &grid_ctx->actor_pool_e0[actor_idx];
        const WorldGridActorDesc *actor_desc;
        s32 skip_actor = 0;
        s32 is_visible = 0;

        if ((actor->flags_e0 & WORLD_GRID_ACTOR_FLAG_ACTIVE) == 0U) {
            continue;
        }

        actor_desc = actor->desc_14;
        if (gActorFreezeFlag == WORLD_GRID_FREEZE_ACTIVE) {
            if ((gWorldState_0096 != WORLD_GRID_FREEZE_MODE_A &&
                 actor->type_id_c4 == WORLD_GRID_FREEZE_TYPE_A) ||
                (gWorldState_0096 != WORLD_GRID_FREEZE_MODE_B &&
                 actor->type_id_c4 == WORLD_GRID_FREEZE_TYPE_B)) {
                skip_actor = 1;
            }
        }

        if (skip_actor == 0 &&
            (actor_desc->layer_mask_04 & render_layer_mask) != 0U &&
            (actor_desc->layer_mask_04 & viewport_mask) != 0U) {
            if (use_camera_cull != 0 &&
                (actor->flags_e0 & WORLD_GRID_ACTOR_FLAG_SPECIAL) == 0U &&
                actor->anim_dirty_ef == 0 &&
                (actor->flags_e0 & WORLD_GRID_ACTOR_FLAG_NO_CULL) == 0U &&
                actor_desc->category_00 != WORLD_GRID_CAT_TYPE3 &&
                AnimPose_Get_0118(actor) == 0) {
                if (WorldGrid_BBoxOverlaps(&actor->bounds_c8, cam_bounds) != 0) {
                    if (active_camera != NULL) {
                        is_visible =
                            Hud_Calc_0005(&active_camera->frustum_planes_2e0, &actor->bounds_c8);
                    } else {
                        is_visible = 1;
                    }
                }
            } else if (WorldGrid_BBoxOverlaps(&actor->bounds_c8, world_bounds) != 0) {
                is_visible = 1;
            }
        }

        if (CoreCmd_Calc_0019() != 0 && world_mode_slot->value != 0) {
            if ((actor_desc->layer_mask_04 & WORLD_GRID_LAYER_FLAG_ALT_MODE) == 0U) {
                is_visible = 0;
            }
        } else if ((actor_desc->layer_mask_04 & WORLD_GRID_LAYER_FLAG_NORMAL) == 0U &&
                   actor_desc->category_00 != WORLD_GRID_CAT_TYPE11) {
            is_visible = 0;
        }

        if (grid_ctx->type15_actor_count_1008 < WORLD_GRID_TYPE15_ACTOR_CAP &&
            actor->desc_14->category_00 == WORLD_GRID_CAT_TYPE15) {
            grid_ctx->type15_actors_f88[grid_ctx->type15_actor_count_1008] = actor;
            grid_ctx->type15_actor_count_1008++;
        }

        if (grid_ctx->special_type3_count_104c < WORLD_GRID_SPECIAL_TYPE3_CAP) {
            const WorldGridActorDesc *desc = actor->desc_14;

            if (desc->category_00 == WORLD_GRID_CAT_TYPE3 && desc->subtype_18 == 0) {
                const WorldGridModelTable *model_table =
                    (const WorldGridModelTable *)(uintptr_t)(u32)gWorldState_0084;
                u32 model_id = (u32)model_table->ids[desc->model_index_28];

                if ((model_id - WORLD_GRID_MODEL_RANGE_BASE) < WORLD_GRID_MODEL_RANGE_COUNT) {
                    grid_ctx->special_type3_actors_100c[grid_ctx->special_type3_count_104c] = actor;
                    grid_ctx->special_type3_count_104c++;
                }
            }
        }

        if (is_visible != 0) {
            RenderMesh_Get_0050(actor);

            if (AnimPose_Get_0118(actor) != 0 &&
                grid_ctx->pose_list_a_count_8ec != WORLD_GRID_POSE_LIST_A_CAP) {
                grid_ctx->pose_list_a_ec[grid_ctx->pose_list_a_count_8ec] = actor;
                grid_ctx->pose_list_a_count_8ec++;
            }

            if (AnimPose_Get_0155(actor) != 0 &&
                grid_ctx->pose_list_b_count_af0 != WORLD_GRID_POSE_LIST_B_CAP) {
                grid_ctx->pose_list_b_8f0[grid_ctx->pose_list_b_count_af0] = actor;
                grid_ctx->pose_list_b_count_af0++;
            }

            if (grid_ctx->visible_actor_count_df8 < WORLD_GRID_VISIBLE_ACTOR_CAP) {
                grid_ctx->visible_actors_bf8[grid_ctx->visible_actor_count_df8] = actor;
                grid_ctx->visible_actor_count_df8++;
            }

            if (grid_ctx->type1_actor_count_efc < WORLD_GRID_TYPE1_ACTOR_CAP &&
                actor->desc_14->category_00 == WORLD_GRID_CAT_TYPE1) {
                grid_ctx->type1_actors_dfc[grid_ctx->type1_actor_count_efc] = actor;
                actor->type1_slot_222 = (s8)grid_ctx->type1_actor_count_efc;
                grid_ctx->type1_actor_count_efc++;
            }

            if (grid_ctx->flagged_actor_count_f84 < WORLD_GRID_FLAGGED_ACTOR_CAP &&
                (actor->flags_e0 & WORLD_GRID_ACTOR_FLAG_SPECIAL) != 0U) {
                grid_ctx->flagged_actors_f04[grid_ctx->flagged_actor_count_f84] = actor;
                grid_ctx->flagged_actor_count_f84++;
            }

            if (grid_ctx->type5_actor_count_1090 < WORLD_GRID_TYPE5_ACTOR_CAP &&
                actor->desc_14->category_00 == WORLD_GRID_CAT_TYPE5) {
                grid_ctx->type5_actors_1050[grid_ctx->type5_actor_count_1090] = actor;
                grid_ctx->type5_actor_count_1090++;
            }

            if (grid_ctx->id_64f_actor_count_1114 < WORLD_GRID_ID_64F_ACTOR_CAP &&
                actor->type_id_c4 == WORLD_GRID_ACTOR_TYPE_SPECIAL_ID) {
                grid_ctx->id_64f_actors_1094[grid_ctx->id_64f_actor_count_1114] = actor;
                grid_ctx->id_64f_actor_count_1114++;
            }

            if (grid_ctx->flagged_cat_count_1198 < WORLD_GRID_FLAGGED_CAT_CAP) {
                const WorldGridActorDesc *desc = actor->desc_14;

                if ((desc->category_00 == WORLD_GRID_CAT_TYPE7 ||
                     desc->category_00 == WORLD_GRID_CAT_TYPE13) &&
                    (desc->flags_3c & WORLD_GRID_DESC_FLAG_TRACKED) != 0U) {
                    grid_ctx->flagged_cat_actors_1118[grid_ctx->flagged_cat_count_1198] = actor;
                    grid_ctx->flagged_cat_count_1198++;
                }
            }
        } else {
            actor->flags_e0 &= ~WORLD_GRID_ACTOR_FLAG_VISIBLE;
        }
    }

    Anim_Update_0046(grid_ctx->anim_pool_ca60, (s32)(uintptr_t)grid_ctx);

    grid_ctx->type1_cursor_f00++;
    if (grid_ctx->type1_cursor_f00 >= grid_ctx->type1_actor_count_efc) {
        grid_ctx->type1_cursor_f00 = 0;
    }
}

void WorldGrid_Update_0024(void *grid_ctx_raw) {
    WorldGridContext *grid_ctx = grid_ctx_raw;
    const WorldGridCameraNode *camera_head =
        (const WorldGridCameraNode *)(uintptr_t)(u32)gWorldState_0089;
    void *world_bounds_raw = gWorldState_0077;
    const BBox3f *world_bounds = world_bounds_raw;
    const WorldGridFloatArray *col_min_x;
    const WorldGridFloatArray *col_max_x;
    const WorldGridFloatArray *row_min_z;
    const WorldGridFloatArray *row_max_z;
    const WorldGridCellDescList *cell_list;
    s32 grid_cols;
    s32 grid_rows;
    s32 col_start = 0;
    s32 col_end;
    s32 row_start = 0;
    s32 row_end;
    s32 active_count = 0;
    s32 row;

    if (camera_head == NULL) {
        return;
    }

    col_min_x = SwarmOffsetTable_GetEntry(grid_ctx->grid_header_table_54, 0);
    col_max_x = SwarmOffsetTable_GetEntry(grid_ctx->grid_header_table_54, 1);
    row_min_z = SwarmOffsetTable_GetEntry(grid_ctx->grid_header_table_54, 2);
    row_max_z = SwarmOffsetTable_GetEntry(grid_ctx->grid_header_table_54, 3);
    cell_list = SwarmOffsetTable_GetEntry(grid_ctx->grid_header_table_54, 4);

    grid_cols = col_min_x->count;
    grid_rows = row_min_z->count;
    col_end = grid_cols - 1;
    row_end = grid_rows - 1;

    while (col_start < grid_cols && col_max_x->values[col_start] < world_bounds->min.x) {
        col_start++;
    }
    while (col_end >= 0 && world_bounds->max.x < col_min_x->values[col_end]) {
        col_end--;
    }
    while (row_start < grid_rows && row_max_z->values[row_start] < world_bounds->min.z) {
        row_start++;
    }
    while (row_end >= 0 && world_bounds->max.z < row_min_z->values[row_end]) {
        row_end--;
    }

    for (row = row_start; row <= row_end && active_count < WORLD_GRID_ACTIVE_CELL_CAP; row++) {
        s32 row_base = row * grid_cols;
        s32 col;

        for (col = col_start; col <= col_end; col++) {
            s32 cell_index = row_base + col;
            const WorldGridCellDesc *cell = &cell_list->entries[cell_index];
            const WorldGridCameraNode *cam = camera_head;
            s32 cam_overlap = 0;

            if (cell->skip_flag_10 != 0) {
                continue;
            }

            while (cam != NULL) {
                if (cam->stream_bounds_358.min.x < cell->max_x &&
                    cell->min_x < cam->stream_bounds_358.max.x &&
                    cam->stream_bounds_358.min.z < cell->max_z &&
                    cell->min_z < cam->stream_bounds_358.max.z) {
                    cam_overlap = 1;
                    break;
                }
                cam = cam->next_04;
            }

            if (cam_overlap != 0) {
                u32 section_size = 0U;
                void *section_rom = SwarmOffsetTable_GetEntryWithSize(
                    grid_ctx->grid_section_table_50,
                    grid_ctx->grid_base_20,
                    cell_index,
                    &section_size);
                s32 handle_addr = Boot_Update_0003(
                    0,
                    (s32)(uintptr_t)section_rom,
                    (s32)section_size,
                    WORLD_GRID_SECTION_ALLOC_ALIGN,
                    (s32)(uintptr_t)grid_ctx,
                    (s32)(uintptr_t)&WorldGrid_Update_0022,
                    "grid section",
                    0);
                WorldGridSectionHandle *section_handle =
                    (WorldGridSectionHandle *)(uintptr_t)(u32)handle_addr;

                if (section_handle != NULL) {
                    if (section_handle->table->count != 0U) {
                        grid_ctx->active_cells_15e4[active_count].chunk_handle = section_handle;
                        grid_ctx->active_cells_15e4[active_count].cell_desc = cell;
                        active_count++;
                        if (active_count == WORLD_GRID_ACTIVE_CELL_CAP) {
                            break;
                        }
                    } else {
                        Boot_Update_0015(0, section_handle);
                    }
                }
            }
        }
    }

    grid_ctx->active_cell_count_15e0 = active_count;
}
