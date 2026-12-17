/* Grid section preloading, warp destination queries, transition state, and level resource fixup/cleanup. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/grid_preload_warp_cleanup.h"

void LevelLoad_Update_0030(void *level_raw) {
    LevelLoadContext *level = level_raw;
    const LevelLoadCountedHeader *width_hdr =
        SwarmOffsetTable_GetEntry(level->grid_header_table_54, 0);
    const LevelLoadCountedHeader *height_hdr =
        SwarmOffsetTable_GetEntry(level->grid_header_table_54, 2);
    const LevelLoadGridCellSection *cell_section =
        SwarmOffsetTable_GetEntry(level->grid_header_table_54, 4);
    s32 grid_width = width_hdr->count;
    s32 grid_height = height_hdr->count;
    s32 row;

    for (row = 0; row < grid_height; row++) {
        s32 row_base = row * grid_width;
        s32 col;

        for (col = 0; col < grid_width; col++) {
            s32 cell_index = row_base + col;

            if (cell_section->entries[cell_index].loaded_flag_10 == 0) {
                u32 section_size = 0U;
                void *section_rom = SwarmOffsetTable_GetEntryWithSize(
                    level->grid_section_table_50,
                    level->grid_base_20,
                    cell_index,
                    &section_size);
                s32 handle_addr = Boot_Update_0003(
                    0,
                    (s32)(uintptr_t)section_rom,
                    (s32)section_size,
                    LEVEL_LOAD_GRID_ALLOC_ALIGN,
                    (s32)(uintptr_t)level,
                    (s32)(uintptr_t)WorldGrid_Update_0022,
                    "grid section",
                    1);
                LevelLoadResourceHandle *section_handle =
                    (LevelLoadResourceHandle *)(uintptr_t)(u32)handle_addr;

                if (section_handle != NULL) {
                    SwarmOffsetTable *section_table = section_handle->table;

                    if (section_table->count != 0U) {
                        LevelLoadSectionObjTable *obj_section =
                            SwarmOffsetTable_GetEntry(section_table, 0);
                        LevelLoadSectionPropTable *prop_section;
                        s32 obj_count = obj_section->count;
                        s32 prop_count;
                        s32 obj_idx;
                        s32 prop_idx;

                        for (obj_idx = 0; obj_idx < obj_count; obj_idx++) {
                            LevelLoadSectionObjEntry *obj_entry = &obj_section->entries[obj_idx];
                            void *obj_handle;

                            obj_entry->section_handle = section_handle;
                            WorldObj_Update_0014(obj_entry);
                            obj_handle = WorldObj_Update_0015(obj_entry);
                            if (obj_handle != NULL) {
                                CoreCtx_Update_0019(obj_handle);
                                Boot_Update_0015(0, obj_handle);
                            }
                        }

                        prop_section = SwarmOffsetTable_GetEntry(section_table, 1);
                        prop_count = prop_section->count;
                        for (prop_idx = 0; prop_idx < prop_count; prop_idx++) {
                            void *prop_handle =
                                WorldObj_Update_0025(&prop_section->entries[prop_idx]);

                            if (prop_handle != NULL) {
                                CoreCtx_Update_0019(prop_handle);
                                Boot_Update_0015(0, prop_handle);
                            }
                        }
                    }

                    Boot_Update_0015(0, section_handle);
                }
            }
        }
    }
}

s32 LevelLoad_Update_0031(void *level_raw, s32 filter_tag, s32 warp_id,
                          void *out_entries_raw, s32 max_count) {
    LevelLoadWarpDest *out_entries = out_entries_raw;
    SwarmListHeader candidate_list;
    LevelLoadIndexNode candidate_nodes[LEVEL_LOAD_WARP_NODE_CAPACITY];
    void *cart_index = NULL;
    s32 range_start = 0;
    s32 range_end = 0;
    s32 result_count = 0;
    s32 cart_id = gWorldState_0082;
    s32 handle_addr;
    LevelLoadResourceHandle *warp_handle;
    SwarmOffsetTable *warp_table;
    LevelLoadWarpIdTable *id_table;
    LevelLoadWarpDestTable *dest_table;

    Boot_Update_0025(0, &cart_index, cart_id, "cartridge index");
    handle_addr = Boot_Update_0026(
        0,
        cart_index,
        LEVEL_LOAD_WARP_CHUNK_INDEX,
        cart_id,
        (s32)(uintptr_t)level_raw,
        0,
        "warp dests");
    warp_handle = (LevelLoadResourceHandle *)(uintptr_t)(u32)handle_addr;
    warp_table = warp_handle->table;
    id_table = SwarmOffsetTable_GetEntry(warp_table, 0);
    dest_table = SwarmOffsetTable_GetEntry(warp_table, 1);

    if (AnimPose_Get_0099(
            (s32)(uintptr_t)id_table->ids,
            id_table->count,
            (u32)warp_id,
            &range_start,
            &range_end) != 0) {
        s32 node_count = 0;
        s32 entry_idx;
        s32 slot_idx;

        ListHead_Init(
            &candidate_list,
            (u32)offsetof(LevelLoadIndexNode, next),
            (u32)offsetof(LevelLoadIndexNode, prev));

        for (entry_idx = range_start; entry_idx <= range_end; entry_idx++) {
            s32 matches = 1;

            if (filter_tag != -1) {
                matches = (dest_table->entries[entry_idx].tag_10 == filter_tag);
            }
            if (matches != 0) {
                LevelLoadIndexNode *node = &candidate_nodes[node_count];

                node->index = entry_idx;
                CoreList_Get_0001(&candidate_list, (s32)(uintptr_t)node);
                node_count++;
            }
        }

        for (slot_idx = 0; slot_idx < max_count && candidate_list.count != 0U; slot_idx++) {
            s32 selected_addr = CoreList_Update_0010(&candidate_list);
            LevelLoadIndexNode *selected =
                (LevelLoadIndexNode *)(uintptr_t)(u32)selected_addr;

            out_entries[result_count] = dest_table->entries[selected->index];
            result_count++;
            ListHead_Remove(&candidate_list, selected);
        }
    }

    Boot_Update_0016(0, warp_handle);
    return result_count;
}

void LevelLoad_Update_0032(void *level_raw) {
    LevelLoadContext *level = level_raw;

    LevelLoad_Update_0033(level);
    LevelLoad_Update_0034(level);
    level->slot_12420 = 0;
    level->slot_12424 = LEVEL_LOAD_STATE_0D;
    level->mission_state_12428 = gMissionState_0695;
}

void LevelLoad_Update_0033(void *level_raw) {
    LevelLoadContext *level = level_raw;

    if (SysInit_Get_0013() == 0) {
        CoreTable_Update_0019(
            &gCoreState_0039,
            level->slot_28,
            level->slot_30,
            (s32)(uintptr_t)gBootState_0046);
        level->slot_04 = 1;
    }
}

void LevelLoad_Update_0034(void *level_raw) {
    LevelLoadContext *level = level_raw;

    if (SysInit_Get_0013() == 0) {
        CoreTable_Update_0019(
            &gCoreState_0039,
            level->slot_2c,
            level->slot_34,
            (s32)(uintptr_t)gBootState_0045);
    }
}

void LevelLoad_Update_0035(void *level_raw, s32 target_area_id) {
    LevelLoadContext *level = level_raw;

    if (target_area_id != level->current_area_id_123e0) {
        level->warp_valid_123f0 = 0;
        LevelLoad_Get_0038(level, ~target_area_id, 0);
    }
}

void LevelLoad_Get_0036(void *level_raw) {
    LevelLoadContext *level = level_raw;

    level->transition_mode_123e4 = 2;
    level->transition_pending_123e8 = 0;
    level->slot_123ec = 0;
    level->warp_valid_123f0 = 0;
    level->warp_id_12408 = 0;
    level->next_area_id_1240c = 0;
    level->slot_12410 = 0;
    level->slot_12414 = 0;
}

s32 LevelLoad_Update_0037(s32 level_addr, s32 ref_pos_addr, s32 filter_tag, void *out_dest_raw) {
    LevelLoadWarpDest *out_dest = out_dest_raw;
    Vec3f *ref_pos = (Vec3f *)(uintptr_t)(u32)ref_pos_addr;
    void *cart_index = NULL;
    s32 cart_id = gWorldState_0082;
    s32 handle_addr;
    LevelLoadResourceHandle *warp_handle;
    SwarmOffsetTable *warp_table;
    LevelLoadWarpIdTable *id_table;
    LevelLoadWarpDestTable *dest_table;
    f32 best_dist = LEVEL_LOAD_WARP_DIST_MAX;
    s32 best_idx = -1;
    s32 result_id = -1;
    s32 count;
    s32 entry_idx;

    Boot_Update_0025(0, &cart_index, cart_id, "cartridge index");
    handle_addr = Boot_Update_0026(
        0,
        cart_index,
        LEVEL_LOAD_WARP_CHUNK_INDEX,
        cart_id,
        level_addr,
        0,
        "warp dests");
    warp_handle = (LevelLoadResourceHandle *)(uintptr_t)(u32)handle_addr;
    warp_table = warp_handle->table;
    id_table = SwarmOffsetTable_GetEntry(warp_table, 0);
    dest_table = SwarmOffsetTable_GetEntry(warp_table, 1);
    count = id_table->count;

    for (entry_idx = 0; entry_idx < count; entry_idx++) {
        LevelLoadWarpDest *entry = &dest_table->entries[entry_idx];

        if (entry->tag_10 == filter_tag) {
            f32 dist = Math_Update_0018(entry, ref_pos);

            if (dist < best_dist) {
                best_dist = dist;
                best_idx = entry_idx;
            }
        }
    }

    if (best_idx != -1) {
        *out_dest = dest_table->entries[best_idx];
        result_id = id_table->ids[best_idx];
    }

    Boot_Update_0016(0, warp_handle);
    return result_id;
}

void LevelLoad_Get_0038(void *level_raw, s32 next_area_id, s32 transition_mode) {
    LevelLoadContext *level = level_raw;

    level->transition_mode_123e4 = transition_mode;
    level->transition_pending_123e8 = 1;
    level->next_area_id_1240c = next_area_id;
    if (transition_mode == 0) {
        level->slot_12418 = 0;
    }
}

void LevelLoad_Update_0039(void *level_raw) {
    LevelLoadContext *level = level_raw;
    void *core_flag_raw = kCoreTable_0008;
    LevelLoadU32Slot *core_flag = core_flag_raw;

    LevelLoad_Update_0025(level);
    core_flag->value = (u32)((level->config_12288->flags_10 >> 2) & 1U);
}

void LevelLoad_Update_0040(void *level_raw) {
    LevelLoadContext *level = level_raw;
    s32 idx;

    CoreCmd_Step_0026();
    for (idx = 0; idx < level->grid_count_a; idx++) {
        WorldGrid_Update_0019(level, &level->grid_items_a[idx]);
    }
    for (idx = 0; idx < level->grid_count_b; idx++) {
        WorldGrid_Update_0019(level, &level->grid_items_b[idx]);
    }
    CoreCmd_Get_0025();
}

void LevelLoad_Update_0041(void *level_raw) {
    LevelLoadContext *level = level_raw;
    s32 idx;

    CoreCmd_Step_0026();
    for (idx = 0; idx < level->grid_count_a; idx++) {
        LevelLoadGridItem *item = &level->grid_items_a[idx];
        u8 kind = item->kind_15;

        if ((kind == LEVEL_LOAD_GRID_ITEM_KIND_1) ||
            (kind == LEVEL_LOAD_GRID_ITEM_KIND_4) ||
            (kind == LEVEL_LOAD_GRID_ITEM_KIND_2) ||
            (kind == LEVEL_LOAD_GRID_ITEM_KIND_10)) {
            WorldGrid_Update_0019(level, item);
        }
    }
    for (idx = 0; idx < level->grid_count_b; idx++) {
        LevelLoadGridItem *item = &level->grid_items_b[idx];
        u8 kind = item->kind_15;

        if ((kind == LEVEL_LOAD_GRID_ITEM_KIND_1) ||
            (kind == LEVEL_LOAD_GRID_ITEM_KIND_4) ||
            (kind == LEVEL_LOAD_GRID_ITEM_KIND_2) ||
            (kind == LEVEL_LOAD_GRID_ITEM_KIND_10)) {
            WorldGrid_Update_0019(level, item);
        }
    }
    CoreCmd_Get_0025();
}

void LevelLoad_Update_0042(void *level_raw) {
    LevelLoadContext *level = level_raw;
    LevelLoadFxListNode *node =
        (LevelLoadFxListNode *)(uintptr_t)level->active_fx_list.head;

    while (node != NULL) {
        LevelLoadFxListNode *next_node = node->next;

        ActorFx_Update_0078(node->fx_obj);
        ListHead_Remove(&level->active_fx_list, node);
        CoreList_Get_0001(&level->free_fx_list, (s32)(uintptr_t)node);
        node = next_node;
    }
}

void LevelLoad_Update_0043(void *level_raw) {
    LevelLoadContext *level = level_raw;
    void *render_slot_raw = gRenderState_0108;
    const SwarmEntitySlot *render_slot = render_slot_raw;
    void *first_entity = SwarmEntitySlot_GetFirstEntity(render_slot);

    if (first_entity != NULL) {
        LevelLoad_Update_0067(first_entity);
    }
    AudioMix_Update_0001(SwarmAudio_GetStateBuffer());
    Hud_Update_0137();
    Hud_Update_0121(LEVEL_LOAD_HUD_CLEANUP_FLAGS);
    Boot_Update_0016(0, level->res_handle_98);
    Boot_Update_0016(0, level->res_handle_9c);
    Boot_Update_0016(0, level->res_handle_a0);
    Boot_Update_0016(0, level->res_handle_a4);
    Boot_Update_0016(0, level->res_handle_a8);
    Boot_Update_0016(0, level->res_handle_b0);
    Boot_Update_0016(0, level->res_handle_b4);
    Boot_Update_0016(0, level->res_handle_cc);
    Boot_Update_0016(0, level->res_handle_ac);
    Boot_Update_0016(0, level->res_handle_c8);
}

void LevelLoad_Update_0044(s32 level_addr, void *handle_slot_raw) {
    LevelLoadContext *level = (LevelLoadContext *)(uintptr_t)(u32)level_addr;
    LevelLoadHandleSlot *handle_slot = handle_slot_raw;

    if (CoreList_Update_0015(handle_slot_raw, 0) != 0) {
        SwarmOffsetTable *root_table = handle_slot->handle->table;
        LevelLoadRelocSection *reloc_section = SwarmOffsetTable_GetEntry(root_table, 2);
        u32 base_addr = (u32)(uintptr_t)SwarmOffsetTable_GetEntry(root_table, 0);
        s32 entry_count = reloc_section->count;
        s32 idx;

        for (idx = 0; idx < entry_count; idx++) {
            LevelLoadRelocEntry *entry = &reloc_section->entries[idx];

            if (entry->texture_id_14 == -1) {
                entry->texture_id_14 = 0;
            } else {
                entry->texture_id_14 = RenderSet_Update_0035(level, entry->texture_id_14);
            }

            entry->offset_18 += base_addr;
            entry->offset_20 += base_addr;
            entry->offset_1c += base_addr;
            entry->offset_28 += base_addr;
            entry->offset_24 += base_addr;
            entry->offset_30 += base_addr;
            entry->offset_2c += base_addr;
            entry->offset_38 += base_addr;
            entry->offset_34 += base_addr;
        }
    }
}

s32 LevelLoad_Dispatch_0045(s32 handle_slot_addr) {
    /*
     * NOTE: In MIPS asm, this Boot_Update_0026 fixup callback takes (context, handle_slot)
     * in ($a0, $a1), ignores $a0, and returns void; game_api.h currently declares s32 (s32).
     */
    LevelLoadHandleSlot *handle_slot =
        (LevelLoadHandleSlot *)(uintptr_t)(u32)handle_slot_addr;

    if (CoreList_Update_0015(handle_slot, 0) != 0) {
        SwarmOffsetTable *table = handle_slot->handle->table;
        s32 entry_count = (s32)table->count;
        s32 idx;

        for (idx = 0; idx < entry_count; idx++) {
            LevelLoadScaleEntry *entry = SwarmOffsetTable_GetEntry(table, idx);

            switch (entry->entry_type) {
                case LEVEL_LOAD_SCALE_TYPE_FULL:
                    entry->param_28 *= LEVEL_LOAD_SCALE_IDENTITY;
                    entry->param_30 *= LEVEL_LOAD_SCALE_IDENTITY;
                    entry->param_34 *= LEVEL_LOAD_SCALE_IDENTITY;
                    entry->param_58 *= LEVEL_LOAD_SCALE_IDENTITY;
                    entry->param_5c *= LEVEL_LOAD_SCALE_IDENTITY;
                    entry->param_60 *= LEVEL_LOAD_SCALE_IDENTITY;
                    break;
                case LEVEL_LOAD_SCALE_TYPE_PAIR:
                    entry->param_28 *= LEVEL_LOAD_SCALE_IDENTITY;
                    entry->param_2c *= LEVEL_LOAD_SCALE_IDENTITY;
                    break;
                default:
                    break;
            }
        }
    }

    return 0;
}
