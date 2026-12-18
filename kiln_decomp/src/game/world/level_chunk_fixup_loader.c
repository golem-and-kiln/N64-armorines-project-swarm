/* Primary level loader orchestration plus link, collision, and animated instance chunk fixup callbacks. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/level_chunk_fixup_loader.h"

static void LevelLoad_InitLinkItems(LevelLoadContext *level, LevelLoadLinkItem *items, s32 count) {
    s32 idx;

    for (idx = 0; idx < count; idx++) {
        LevelLoadLinkItem *item = &items[idx];
        u32 bit_index = (u32)item->bit_index_17;
        SwarmOffsetTable *root_table;
        SwarmOffsetTable *area_table;
        SwarmOffsetTable *bitset_table;
        const u8 *bit_flags;

        if (item->slot_10 != 0U) {
            item->flags_0e &= (u16)~LEVEL_LOAD_LINK_FLAG_BIT0;
        }

        root_table = SwarmOffsetTable_GetEntry(level->link_state_table_6c, 0);
        area_table = SwarmOffsetTable_GetEntry(root_table, level->current_area_id_123e0);
        bitset_table = SwarmOffsetTable_GetEntry(area_table, 2);
        (void)SwarmOffsetTable_GetEntry(bitset_table, 0);
        (void)SwarmOffsetTable_GetEntrySize(bitset_table, 1);
        bit_flags = SwarmOffsetTable_GetEntry(bitset_table, 1);

        if ((bit_flags[bit_index >> 3] & (1U << (bit_index & 7U))) != 0U) {
            item->flags_0e |= LEVEL_LOAD_LINK_FLAG_ACTIVE_MASK;
        }
    }
}

void LevelLoad_Update_0026(void *level_raw, s32 area_index, s32 keep_warp) {
    LevelLoadContext *level = level_raw;
    void *boot_flag_raw = kBootTable_0028;
    LevelLoadS32Slot *boot_flag = boot_flag_raw;
    void *core_flag_raw = kCoreTable_0008;
    LevelLoadU32Slot *core_flag = core_flag_raw;
    void *active_head_raw = gAnimState_0048;
    LevelLoadPlayerPtrSlot *active_head = active_head_raw;
    LevelLoadPlayerActor *player;
    s32 max_areas;
    s32 matrix_count;
    s32 mtx_handle_addr;
    LevelLoadDataHandle *mtx_handle;
    void *level_rom_ptr;
    s32 level_rom_addr;
    s32 collision_handle_addr;
    LevelLoadResourceHandle *collision_handle;
    s32 grid_bounds_addr;
    LevelLoadResourceHandle *grid_bounds_handle;
    void *grid_base_ptr;
    s32 links_addr;
    s32 paths_addr;
    s32 info_addr;
    LevelLoadDataHandle *info_handle;
    s32 sky_addr;
    LevelLoadDataHandle *sky_handle;
    LevelLoadCountedSection *sky_section;
    s32 anim_addr;
    s32 actor_idx;
    s32 actor_count;

    if (level->current_area_id_123e0 != -1) {
        LevelLoad_Update_0042(level);
    }

    if ((SwarmContext_GetActiveMode() == 0U) &&
        (SwarmSubsystem_GetActiveValue() == 0U) &&
        (keep_warp != 0) &&
        (level->warp_valid_123f0 != 0)) {
        s32 briefing_id = -1;

        switch (level->warp_id_12408) {
        case 0x1F40:
            briefing_id = 0x8F;
            break;
        case 0x044C:
            if ((gCoreState_0117 & 0x01) == 0) {
                briefing_id = 0x92;
            }
            break;
        case 0x0834:
            if ((gCoreState_0117 & 0x02) == 0) {
                briefing_id = 0x90;
            }
            break;
        case 0x0C1C:
            if ((gCoreState_0117 & 0x04) == 0) {
                briefing_id = 0x94;
            }
            break;
        case 0x0D48:
            if ((gCoreState_0117 & 0x20) == 0) {
                briefing_id = 0xA0;
            }
            break;
        case 0x1004:
            if ((gCoreState_0117 & 0x01) == 0) {
                briefing_id = 0x8C;
            }
            break;
        case 0x13EC:
            if ((gCoreState_0117 & 0x10) == 0) {
                briefing_id = 0x8E;
            }
            break;
        default:
            break;
        }

        if (briefing_id != -1) {
            SwarmAi_Update_0086(briefing_id);
        }
    }

    Anim_Update_0011(level);
    level->load_phase_00 = 0;
    CoreTable_Update_0016(&gCoreState_0040);
    Boot_Update_0017();

    if (level->current_area_id_123e0 != -1) {
        void *entity_slot_raw = gRenderState_0108;
        void *first_entity = SwarmEntitySlot_GetFirstEntity(entity_slot_raw);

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

    Boot_Update_0017();
    boot_flag->value = 0;
    Boot_Step_0029(LEVEL_LOAD_BOOT_STEP_COUNT);
    Anim_Step_0007(level);
    LevelLoad_Update_0052(level->subsys_19e8, *level->slot_94);
    LevelLoad_Update_0048(level->subsys_9250);
    LevelLoad_Update_0049((s32)(uintptr_t)level->subsys_ca60);
    LevelLoad_Update_0053(&gRenderState_0107);
    WorldEvt_Update_0001();
    LevelLoad_Update_0050(level->subsys_122f4);
    Hud_Update_0142(gAudioStateBuffer, &gWorldState_0050, LEVEL_LOAD_HUD_RESET_COUNT);
    LevelLoad_Update_0070(gAiState_0045);

    max_areas = (s32)level->level_index_table_38->count;
    if (max_areas < area_index) {
        area_index = max_areas - 1;
        keep_warp = 0;
    }

    level->current_area_id_123e0 = area_index;
    if (keep_warp == 0) {
        level->warp_valid_123f0 = 0;
    }

    Anim_Update_0006(
        level,
        area_index,
        (s32)(uintptr_t)level->anim_buf_12294,
        LEVEL_LOAD_ANIM_NAME_LIMIT);

    switch (level->warp_id_12408) {
    case 0x08FD:
    case 0x0D48:
    case 0x1136:
    case 0x1590:
        level->preload_all_grid_123dc = 1;
        matrix_count = LEVEL_LOAD_MTX_COUNT_LARGE;
        break;
    default:
        level->preload_all_grid_123dc = 0;
        matrix_count = LEVEL_LOAD_MTX_COUNT_SMALL;
        break;
    }

    if (gActorFreezeFlag != 0U) {
        matrix_count += LEVEL_LOAD_MTX_COUNT_FREEZE_ADD;
    }

    mtx_handle_addr = Boot_Update_0012(
        matrix_count << 6,
        LEVEL_LOAD_MTX_ALLOC_FLAGS,
        (s32)(uintptr_t)"Matrices");
    mtx_handle = (LevelLoadDataHandle *)(uintptr_t)(u32)mtx_handle_addr;
    level->res_handle_c8 = mtx_handle;
    LevelLoad_Update_0023(
        level->matrix_pool_d0,
        (s32)(uintptr_t)mtx_handle->data,
        matrix_count);

    level_rom_ptr = CoreTable_Get_0004(
        (s32)(uintptr_t)level->level_index_table_38,
        level->level_rom_base_0c,
        area_index);
    level_rom_addr = (s32)(uintptr_t)level_rom_ptr;
    level->res_handle_98 = Boot_Update_0025(
        0,
        &level->level_chunk_table_4c,
        level_rom_addr,
        "level index");

    collision_handle_addr = Boot_Update_0026(
        0,
        level->level_chunk_table_4c,
        LEVEL_LOAD_CHUNK_COLLISION,
        level_rom_addr,
        (s32)(uintptr_t)level,
        (s32)(uintptr_t)LevelLoad_Update_0028,
        "collision");
    collision_handle = (LevelLoadResourceHandle *)(uintptr_t)(u32)collision_handle_addr;
    level->res_handle_9c = collision_handle;
    level->collision_table_58 = collision_handle->table;

    grid_bounds_addr = Boot_Update_0026(
        0,
        level->level_chunk_table_4c,
        LEVEL_LOAD_CHUNK_GRID_BOUNDS,
        level_rom_addr,
        (s32)(uintptr_t)level,
        (s32)(uintptr_t)CoreList_Update_0014,
        "grid bounds");
    grid_bounds_handle = (LevelLoadResourceHandle *)(uintptr_t)(u32)grid_bounds_addr;
    level->res_handle_a0 = grid_bounds_handle;
    level->grid_header_table_54 = grid_bounds_handle->table;

    grid_base_ptr = CoreTable_Get_0004(
        (s32)(uintptr_t)level->level_chunk_table_4c,
        level_rom_addr,
        LEVEL_LOAD_CHUNK_GRID_SECTIONS);
    level->grid_base_20 = grid_base_ptr;
    level->res_handle_a4 = Boot_Update_0025(
        0,
        &level->grid_section_table_50,
        (s32)(uintptr_t)grid_base_ptr,
        "grid sections index");

    links_addr = Boot_Update_0026(
        0,
        level->level_chunk_table_4c,
        LEVEL_LOAD_CHUNK_LINKS,
        level_rom_addr,
        (s32)(uintptr_t)level,
        (s32)(uintptr_t)LevelLoad_Update_0027,
        "links");
    level->res_handle_b4 = (LevelLoadDataHandle *)(uintptr_t)(u32)links_addr;

    paths_addr = Boot_Update_0026(
        0,
        level->level_chunk_table_4c,
        LEVEL_LOAD_CHUNK_PATHS,
        level_rom_addr,
        (s32)(uintptr_t)level,
        (s32)(uintptr_t)LevelLoad_Update_0046,
        "level paths");
    level->res_handle_cc = (LevelLoadDataHandle *)(uintptr_t)(u32)paths_addr;

    info_addr = Boot_Update_0026(
        0,
        level->level_chunk_table_4c,
        LEVEL_LOAD_CHUNK_LEVEL_INFO,
        level_rom_addr,
        (s32)(uintptr_t)level,
        0,
        "level info");
    info_handle = (LevelLoadDataHandle *)(uintptr_t)(u32)info_addr;
    level->res_handle_a8 = info_handle;
    level->config_12288 = info_handle->data;
    LevelLoad_Update_0025(level);
    core_flag->value = ((u32)level->config_12288->flags_10 >> 2) & 1U;

    sky_addr = Boot_Update_0026(
        0,
        level->level_chunk_table_4c,
        LEVEL_LOAD_CHUNK_SKY_LAYERS,
        level_rom_addr,
        (s32)(uintptr_t)level,
        (s32)(uintptr_t)CoreList_Update_0014,
        "sky layers");
    sky_handle = (LevelLoadDataHandle *)(uintptr_t)(u32)sky_addr;
    sky_section = sky_handle->data;
    level->res_handle_ac = sky_handle;
    level->sky_layers_122d4 = sky_section->data;
    level->sky_layer_count_122d8 = sky_section->count;

    level->load_phase_00 = 1;
    level->anim_actors_e0 = NULL;
    level->anim_actor_count_e8 = 0;

    anim_addr = Boot_Update_0026(
        0,
        level->level_chunk_table_4c,
        LEVEL_LOAD_CHUNK_ANIM_INSTANCES,
        level_rom_addr,
        (s32)(uintptr_t)level,
        (s32)(uintptr_t)LevelLoad_Update_0029,
        "animated instances");
    level->res_handle_b0 = (LevelLoadDataHandle *)(uintptr_t)(u32)anim_addr;

    level->load_phase_00 = 2;
    LevelLoad_Update_0040(level);

    level->load_phase_00 = 3;
    actor_count = level->anim_actor_count_e8;
    for (actor_idx = level->anim_actor_start_e4; actor_idx < actor_count; actor_idx++) {
        RenderMesh_Get_0039(&level->anim_actors_e0[actor_idx], 0);
    }

    player = active_head->actor;
    while (player != NULL) {
        player->variant_id_578 = (s32)player->sub_info->variant_32;
        ActorSlot_Update_0072(player);
        ActorSlot_Update_0073(player);
        RenderMesh_Get_0039(player, 0);
        RenderMesh_Get_0039(player->mirror_2b0, 0);
        player = player->next_d10;
    }

    LevelLoad_Update_0041(level);

    actor_count = level->anim_actor_count_e8;
    for (actor_idx = level->anim_actor_start_e4; actor_idx < actor_count; actor_idx++) {
        LevelLoadAnimActor *actor = &level->anim_actors_e0[actor_idx];

        RenderMesh_Update_0060((s32)(uintptr_t)actor);
        RenderMesh_Update_0023(actor);
    }

    level->load_phase_00 = 4;
    LevelLoad_Update_0060(gRenderState_0108);
    CameraScript_Update_0025(gWorldState_0088);

    if ((gActorFreezeFlag == 1U) || (level->preload_all_grid_123dc != 0)) {
        LevelLoad_Update_0030(level);
    }
}

void LevelLoad_Update_0027(void *level_raw, void *slot_raw) {
    LevelLoadContext *level = level_raw;
    LevelLoadHandleSlot *slot = slot_raw;

    if (CoreList_Update_0015(slot_raw, 0) != 0) {
        SwarmOffsetTable *links_table = slot->handle->table;
        LevelLoadCountedSection *sec0 = SwarmOffsetTable_GetEntry(links_table, 0);
        LevelLoadLinkItemSection *sec1 = SwarmOffsetTable_GetEntry(links_table, 1);
        LevelLoadCountedSection *sec2 = SwarmOffsetTable_GetEntry(links_table, 2);
        LevelLoadLinkItemSection *sec3 = SwarmOffsetTable_GetEntry(links_table, 3);
        s32 node_idx;

        level->link_data_a_12a8 = sec0->data;
        level->grid_items_a = sec1->entries;
        level->grid_count_a = sec0->count;
        level->link_data_b_12ac = sec2->data;
        level->grid_items_b = sec3->entries;
        level->grid_count_b = sec2->count;

        ListHead_Init(&level->active_fx_list, 0U, 4U);
        ListHead_Init(&level->free_fx_list, 0U, 4U);

        for (node_idx = 0; node_idx < LEVEL_LOAD_LINK_NODE_COUNT; node_idx++) {
            CoreList_Get_0002(
                &level->free_fx_list,
                (s32)(uintptr_t)&level->link_nodes_12e0[node_idx]);
        }

        LevelLoad_InitLinkItems(level, level->grid_items_a, level->grid_count_a);
        LevelLoad_InitLinkItems(level, level->grid_items_b, level->grid_count_b);
    }
}

void LevelLoad_Update_0028(void *level_raw, void *slot_raw) {
    LevelLoadContext *level = level_raw;
    LevelLoadHandleSlot *slot = slot_raw;

    if (CoreList_Update_0015(slot_raw, 1) != 0) {
        SwarmOffsetTable *src_table = slot->handle->table;
        s32 sec0_size = 0;
        s32 sec1_size = 0;
        s32 sec3_size = 0;
        void *sec0_src = CoreTable_Get_0003((s32)(uintptr_t)src_table, 0, &sec0_size);
        LevelLoadCountedSection *sec1_src = CoreTable_Get_0003((s32)(uintptr_t)src_table, 1, &sec1_size);
        LevelLoadPackedTriSection *sec2_src = SwarmOffsetTable_GetEntry(src_table, 2);
        s32 tri_count = sec2_src->count;
        void *sec3_src = CoreTable_Get_0003((s32)(uintptr_t)src_table, 3, &sec3_size);
        s32 sec2_unpacked_size = (tri_count * LEVEL_LOAD_COLLISION_TRI_SIZE) + 8;
        s32 total_size =
            sec0_size + (sec1_size + LEVEL_LOAD_COLLISION_HEADER_SIZE) + sec2_unpacked_size + sec3_size;
        LevelLoadDataHandle *dst_handle = Boot_Update_0027(NULL, slot_raw, total_size);

        if (dst_handle != NULL) {
            LevelLoadCollisionBuffer *dst_buf = dst_handle->data;
            void *world_mask_raw = kWorldTable_0028;
            const LevelLoadU32Slot *world_mask_slot = world_mask_raw;
            s32 sec1_offset = LEVEL_LOAD_COLLISION_HEADER_SIZE + sec0_size;
            s32 sec2_offset = sec1_offset + sec1_size;
            s32 sec3_offset = sec2_offset + sec2_unpacked_size;
            void *sec1_dst_raw = &dst_buf->payload[sec0_size];
            void *sec2_dst_raw = &dst_buf->payload[sec0_size + sec1_size];
            LevelLoadCollisionVertSection *sec1_dst = sec1_dst_raw;
            LevelLoadCollisionTriSection *sec2_dst = sec2_dst_raw;
            s32 vert_count = sec1_src->count;
            s32 vert_idx;
            s32 tri_idx;

            dst_buf->count = 0U;
            dst_buf->offsets[0] = (u32)LEVEL_LOAD_COLLISION_HEADER_SIZE;
            CoreTable_Update_0010(sec0_src, &dst_buf->payload[0], 0);

            dst_buf->count = 1U;
            dst_buf->offsets[1] = (u32)sec1_offset;
            CoreTable_Update_0010(sec1_src, sec1_dst_raw, 0);

            dst_buf->count = 2U;
            dst_buf->offsets[2] = (u32)sec2_offset;
            CoreTable_Update_0010(sec2_src, sec2_dst_raw, 1);

            sec2_dst->stride_00 = (u32)LEVEL_LOAD_COLLISION_TRI_SIZE;
            sec2_dst->count = tri_count;

            for (vert_idx = 0; vert_idx < vert_count; vert_idx++) {
                ActorFx_Calc_0022(&sec1_dst->verts[vert_idx]);
            }

            for (tri_idx = 0; tri_idx < tri_count; tri_idx++) {
                LevelLoadCollisionTri *dst_tri = &sec2_dst->tris[tri_idx];
                LevelLoadPackedCollisionTri *src_tri = &sec2_src->tris[tri_idx];
                SwarmOffsetTable *root_table;
                SwarmOffsetTable *area_table;
                SwarmOffsetTable *bitset_table;
                const u8 *bit_flags;

                ActorFx_Get_0023(
                    dst_tri,
                    src_tri,
                    sec1_dst->verts,
                    vert_count,
                    sec2_dst->tris,
                    tri_count);

                root_table = SwarmOffsetTable_GetEntry(level->collision_state_table_70, 0);
                area_table = SwarmOffsetTable_GetEntry(root_table, level->current_area_id_123e0);
                bitset_table = SwarmOffsetTable_GetEntry(area_table, 0);
                (void)SwarmOffsetTable_GetEntry(bitset_table, 0);
                (void)SwarmOffsetTable_GetEntrySize(bitset_table, 1);
                bit_flags = SwarmOffsetTable_GetEntry(bitset_table, 1);

                if ((bit_flags[tri_idx >> 3] & (1U << (tri_idx & 7))) != 0U) {
                    dst_tri->flags_02 |= LEVEL_LOAD_COLLISION_FLAG_BIT10;
                }
                if ((dst_tri->mask_1c & world_mask_slot->value) == 0U) {
                    dst_tri->mask_1c = world_mask_slot->value;
                }
                if (CoreCmd_Calc_0019() != 0) {
                    dst_tri->mask_1c = world_mask_slot->value;
                }
                if ((dst_tri->flags_02 & LEVEL_LOAD_COLLISION_FLAG_BIT13) != 0U) {
                    dst_tri->mask_1c = world_mask_slot->value;
                }
            }

            for (tri_idx = 0; tri_idx < tri_count; tri_idx++) {
                LevelLoadCollisionTri *tri = &sec2_dst->tris[tri_idx];
                s32 edge_idx;

                for (edge_idx = 0; edge_idx < LEVEL_LOAD_COLLISION_EDGE_COUNT; edge_idx++) {
                    const LevelLoadCollisionTri *neighbor = tri->neighbors_10[edge_idx];

                    if ((neighbor != NULL) &&
                        ((neighbor->flags_02 & LEVEL_LOAD_COLLISION_FLAG_BIT13) != 0U)) {
                        tri->mask_1c = world_mask_slot->value;
                    }
                }
            }

            dst_buf->count = 3U;
            dst_buf->offsets[3] = (u32)sec3_offset;
            CoreTable_Update_0010(
                sec3_src,
                &dst_buf->payload[sec3_offset - LEVEL_LOAD_COLLISION_HEADER_SIZE],
                0);

            dst_buf->count = 4U;
            dst_buf->offsets[4] = (u32)(sec3_offset + sec3_size);
        }

        Boot_Update_0022(NULL, slot_raw, dst_handle);
    }
}

void LevelLoad_Update_0029(void *level_raw, void *slot_raw) {
    LevelLoadContext *level = level_raw;
    LevelLoadDataHandleSlot *slot = slot_raw;

    if (CoreList_Update_0015(slot_raw, 1) != 0) {
        void *default_sector = RenderSet_Update_0014(level, 0);
        LevelLoadSpawnDescSection *src_sec = slot->handle->data;
        s32 instance_count = src_sec->count;
        s32 alloc_bytes = (instance_count * LEVEL_LOAD_ANIM_ACTOR_STRIDE) + 8;
        LevelLoadDataHandle *dst_handle = Boot_Update_0027(NULL, slot_raw, alloc_bytes);

        if (dst_handle != NULL) {
            LevelLoadWarpDest warp_dests[LEVEL_LOAD_WARP_SLOT_COUNT];
            LevelLoadAnimActorSection *dst_sec = dst_handle->data;
            LevelLoadSpawnDesc *spawn_descs = src_sec->entries;
            LevelLoadAnimActor *actors = dst_sec->actors;
            s32 warp_idx = 0;
            s32 warp_count = 0;
            s32 special_index = 0;
            s32 inst_idx;

            CoreTable_Update_0010(src_sec, dst_sec, 1);
            dst_sec->stride_00 = (u32)LEVEL_LOAD_ANIM_ACTOR_STRIDE;
            dst_sec->count = instance_count;

            if (level->warp_valid_123f0 == 0) {
                s32 resolved_warp = LevelLoad_Update_0037(
                    (s32)(uintptr_t)level,
                    (s32)(uintptr_t)&spawn_descs[0].pos,
                    level->current_area_id_123e0,
                    &level->warp_dest_123f4);

                level->warp_id_12408 = resolved_warp;
                if (resolved_warp != -1) {
                    level->warp_valid_123f0 = 1;
                }
            }

            if (level->warp_valid_123f0 != 0) {
                warp_count = LevelLoad_Update_0031(
                    level,
                    level->current_area_id_123e0,
                    level->warp_id_12408,
                    warp_dests,
                    LEVEL_LOAD_WARP_SLOT_COUNT);
            }

            level->anim_actors_e0 = actors;
            level->anim_actor_count_e8 = instance_count;

            for (inst_idx = 0; inst_idx < instance_count; inst_idx++) {
                s32 desc_addr = RenderSet_Update_0060(level, spawn_descs[inst_idx].table_id_22);

                actors[inst_idx].desc_14 = (const LevelLoadActorDesc *)(uintptr_t)(u32)desc_addr;
            }

            level->anim_actor_start_e4 = 0;
            for (inst_idx = 0; inst_idx < instance_count; inst_idx++) {
                LevelLoadSpawnDesc *desc = &spawn_descs[inst_idx];
                LevelLoadAnimActor *actor = &actors[inst_idx];
                s32 entry_addr;
                const LevelLoadActorDesc *entry_desc;

                /*
                 * NOTE: In MIPS asm, RenderMesh_Update_0040 receives default_sector in $a2
                 * and inst_idx in $a3, though RenderMesh_Update_0040 ignores both registers.
                 */
                RenderMesh_Update_0040((s32)(uintptr_t)actor, desc);

                entry_addr = RenderSet_Update_0060(level, desc->table_id_22);
                entry_desc = (const LevelLoadActorDesc *)(uintptr_t)(u32)entry_addr;
                if ((entry_desc->actor_kind == LEVEL_LOAD_ACTOR_KIND_PLAYER) || (inst_idx == 0)) {
                    void *spawn_pos_raw = gWorldState_0090;
                    Vec3f *spawn_pos = spawn_pos_raw;
                    s32 player_idx;

                    level->anim_actor_start_e4++;
                    *spawn_pos = desc->pos;
                    gWorldFloat_0091 += LEVEL_LOAD_SPAWN_Y_OFFSET;
                    gWorldState_0092 = WorldGrid_Update_0018(level, &desc->pos);

                    for (player_idx = 0; player_idx < gRenderState_0110; player_idx++) {
                        LevelLoadPlayerActor *players =
                            (LevelLoadPlayerActor *)(uintptr_t)(u32)gRenderState_0109;
                        LevelLoadPlayerActor *player = &players[player_idx];

                        if (warp_count != 0) {
                            LevelLoadWarpDest *warp = &warp_dests[warp_idx];
                            f32 yaw_rad;
                            s16 yaw_short;

                            desc->sector_id_20 = warp->slot_12;
                            Math_Calc_0051(&warp->yaw_0c);
                            yaw_rad = warp->yaw_0c;
                            if (yaw_rad > LEVEL_LOAD_PI) {
                                yaw_short = LEVEL_LOAD_SHORT_ANGLE_MAX;
                            } else if (yaw_rad < -LEVEL_LOAD_PI) {
                                yaw_short = -LEVEL_LOAD_SHORT_ANGLE_MAX;
                            } else {
                                yaw_short = (s16)(s32)(yaw_rad * LEVEL_LOAD_RAD_TO_SHORT_ANGLE);
                            }

                            desc->yaw_raw_24 = yaw_short;
                            desc->pos = warp->pos;

                            warp_idx++;
                            if (warp_idx >= warp_count) {
                                warp_idx = 0;
                            }
                        }

                        /*
                         * NOTE: In MIPS asm, LevelLoad_Update_0055 receives inst_idx in $a3,
                         * which LevelLoad_Update_0055 immediately clears to 0.
                         */
                        LevelLoad_Update_0055(
                            player,
                            (s32)(uintptr_t)desc,
                            (s32)(uintptr_t)default_sector);
                    }
                }

                if ((actor->desc_14->actor_kind == LEVEL_LOAD_ACTOR_KIND_7) ||
                    (actor->desc_14->actor_kind == LEVEL_LOAD_ACTOR_KIND_13)) {
                    actor->slot_294 = special_index;
                    special_index++;
                }
            }

            for (inst_idx = level->anim_actor_start_e4; inst_idx < instance_count; inst_idx++) {
                LevelLoadAnimActor *actor = &actors[inst_idx];
                f32 best_dist = LEVEL_LOAD_DIST_MAX;

                actor->linked_actor_1bc = NULL;
                if (AnimPose_Get_0138(actor) != NULL) {
                    s32 other_idx;

                    for (other_idx = level->anim_actor_start_e4; other_idx < instance_count; other_idx++) {
                        LevelLoadAnimActor *other = &actors[other_idx];

                        if ((actor->desc_14->actor_kind == other->desc_14->actor_kind) &&
                            (AnimPose_Get_0137(other) != NULL) &&
                            (actor != other)) {
                            f32 dist = WorldEvt_Update_0045(
                                actor,
                                other->pos.x,
                                other->pos.y,
                                other->pos.z);

                            if ((actor->linked_actor_1bc == NULL) || (dist < best_dist)) {
                                actor->linked_actor_1bc = other;
                                best_dist = dist;
                            }
                        }
                    }
                }
            }
        }

        Boot_Update_0022(NULL, slot_raw, dst_handle);
        level->slot_f00 = 0;
    }
}
