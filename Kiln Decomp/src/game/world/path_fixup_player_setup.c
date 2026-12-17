/* Path fixup, geometry metadata queries, subsystem pool initialization, and player actor setup. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/path_fixup_player_setup.h"

void LevelLoad_Update_0046(void *level_raw, void *handle_slot_raw) {
    LevelLoadContext *level = level_raw;
    LevelLoadHandleSlot *handle_slot = handle_slot_raw;

    if (CoreList_Update_0015(handle_slot_raw, 0) != 0) {
        SwarmOffsetTable *root_table = handle_slot->handle->table;
        s32 group_count = (s32)root_table->count;
        s32 group_idx;

        for (group_idx = 0; group_idx < group_count; group_idx++) {
            SwarmOffsetTable *group_table = SwarmOffsetTable_GetEntry(root_table, group_idx);
            LevelLoadPathSection *section = SwarmOffsetTable_GetEntry(group_table, 1);
            s32 entry_count = section->count_04;
            s32 entry_idx;

            for (entry_idx = 0; entry_idx < entry_count; entry_idx++) {
                LevelLoadPathEntry *entry = &section->entries[entry_idx];
                s32 ref_idx = entry->ref_00;

                if (ref_idx == -1) {
                    entry->ref_00 = 0;
                } else {
                    LevelLoadRefTable *ref_table = SwarmOffsetTable_GetEntry(level->ref_table_58, 2);

                    entry->ref_00 = (s32)(uintptr_t)&ref_table->items[ref_idx];
                }

                entry->angle_04 *= LEVEL_LOAD_DEG_TO_RAD;
                Math_Calc_0051(&entry->angle_04);
            }
        }

        level->path_table_68 = root_table;
    }
}

s32 LevelLoad_Update_0047(s32 level_addr, s32 out_info_addr, s32 object_id) {
    LevelLoadContext *level = (LevelLoadContext *)(uintptr_t)(u32)level_addr;
    LevelLoadGeomInfo *out_info = (LevelLoadGeomInfo *)(uintptr_t)(u32)out_info_addr;
    s32 entry_idx = RenderSet_Get_0010(level, object_id);

    if (entry_idx == -1) {
        out_info->words[2] = 0U;
        return -1;
    }

    {
        s32 rom_offset = RenderSet_Update_0035(level, entry_idx);
        s32 index_handle_addr = Boot_Update_0003(
            0,
            rom_offset,
            LEVEL_LOAD_OBJ_INDEX_HEADER_SIZE,
            0,
            0,
            0,
            "object index",
            1
        );
        LevelLoadResourceHandle *index_handle =
            (LevelLoadResourceHandle *)(uintptr_t)(u32)index_handle_addr;

        if (index_handle != NULL) {
            u32 geom_size = 0U;
            LevelLoadByteSlot *rom_base = (LevelLoadByteSlot *)(uintptr_t)(u32)rom_offset;
            void *geom_rom = SwarmOffsetTable_GetEntryWithSize(
                index_handle->table,
                rom_base,
                1,
                &geom_size
            );
            s32 geom_handle_addr = Boot_Update_0003(
                0,
                (s32)(uintptr_t)geom_rom,
                (s32)geom_size,
                0,
                0,
                (s32)(uintptr_t)CoreCtx_Update_0009,
                "geometry",
                1
            );
            LevelLoadResourceHandle *geom_handle =
                (LevelLoadResourceHandle *)(uintptr_t)(u32)geom_handle_addr;

            if (geom_handle != NULL) {
                SwarmOffsetTable *sub_table = SwarmOffsetTable_GetEntry(geom_handle->table, 2);
                const LevelLoadGeomInfo *src_info;

                sub_table = SwarmOffsetTable_GetEntry(sub_table, 0);
                sub_table = SwarmOffsetTable_GetEntry(sub_table, 0);
                src_info = SwarmOffsetTable_GetEntry(sub_table, 0);
                *out_info = *src_info;
                Boot_Update_0016(0, geom_handle);
            }

            Boot_Update_0016(0, index_handle);
        }
    }

    return 0;
}

void LevelLoad_Update_0048(void *pool_raw) {
    LevelLoadAnimPool *pool = pool_raw;
    void *world_mat_raw = gWorldState_0076;
    LevelLoadMaterialState *world_mat = world_mat_raw;
    void *anim_mat_raw = gAnimState_0019;
    LevelLoadMaterialState *anim_mat = anim_mat_raw;
    s32 idx;

    pool->free_head_3800 = &pool->entries[0];
    pool->active_count_3808 = 0;
    pool->active_head_3804 = NULL;

    for (idx = 0; idx < LEVEL_LOAD_ANIM_POOL_COUNT - 1; idx++) {
        pool->entries[idx].next_1bc = &pool->entries[idx + 1];
        pool->entries[idx].prev_1b8 = (idx > 0) ? &pool->entries[idx - 1] : NULL;
    }

    pool->entries[0].prev_1b8 = NULL;
    pool->entries[LEVEL_LOAD_ANIM_POOL_COUNT - 1].next_1bc = NULL;

    Ai_Get_0049(world_mat);
    world_mat->mode_00 = LEVEL_LOAD_ANIM_MAT_MODE_8;
    world_mat->is_world_mat_14 = 1;
    world_mat->mat_mode_12 = 0U;
    world_mat->flags_04 |= LEVEL_LOAD_ANIM_MAT_FLAG_4;

    Ai_Get_0049(anim_mat);
    anim_mat->mode_00 = LEVEL_LOAD_ANIM_MAT_MODE_8;
    anim_mat->is_world_mat_14 = 0;
    anim_mat->mat_mode_12 = 0U;
    anim_mat->flags_04 |= LEVEL_LOAD_ANIM_MAT_FLAG_4;
    anim_mat->scale_18 = LEVEL_LOAD_ANIM_MAT_SCALE;
    anim_mat->scale_1c = LEVEL_LOAD_ANIM_MAT_SCALE;

    for (idx = 0; idx < LEVEL_LOAD_ANIM_POOL_COUNT; idx++) {
        Anim_Get_0035(&pool->entries[idx]);
    }
}

void LevelLoad_Update_0049(s32 pool_addr) {
    LevelLoadFxPool *pool = (LevelLoadFxPool *)(uintptr_t)(u32)pool_addr;
    s32 idx;

    ListHead_Init(&pool->free_list_5800, LEVEL_LOAD_FX_NEXT_OFFSET, LEVEL_LOAD_FX_PREV_OFFSET);
    ListHead_Init(&pool->active_list_5814, LEVEL_LOAD_FX_NEXT_OFFSET, LEVEL_LOAD_FX_PREV_OFFSET);

    for (idx = 0; idx < LEVEL_LOAD_FX_POOL_COUNT; idx++) {
        CoreList_Get_0002(&pool->free_list_5800, (s32)(uintptr_t)&pool->entries[idx]);
    }
}

s32 LevelLoad_Update_0050(void *pool_raw) {
    LevelLoadLightPool *pool = pool_raw;
    s32 idx;

    ListHead_Init(&pool->active_list_00, 0U, 4U);
    ListHead_Init(&pool->free_list_14, 0U, 4U);

    for (idx = 0; idx < LEVEL_LOAD_LIGHT_POOL_COUNT; idx++) {
        LevelLoadLightEntry *entry = &pool->entries_28[idx];

        CoreList_Get_0002(&pool->free_list_14, (s32)(uintptr_t)entry);
        entry->state_08 = 0;
        entry->scale_0c = LEVEL_LOAD_LIGHT_SCALE_ONE;
        entry->active_16 = 0;
    }

    return 0;
}

void LevelLoad_Update_0051(void *light_raw) {
    LevelLoadDirLight *light = light_raw;

    light->dir_14.x = LEVEL_LOAD_LIGHT_DIR_X;
    light->dir_14.y = LEVEL_LOAD_LIGHT_DIR_Y;
    light->dir_14.z = LEVEL_LOAD_LIGHT_DIR_Z;
    Math_Update_0011(&light->dir_14);
    light->active_20 = 1;
}

void LevelLoad_Update_0052(void *pool_raw, s32 owner_param) {
    LevelLoadSpritePool *pool = pool_raw;
    void *quad_raw = &gRenderState_0060;
    LevelLoadQuadVtx *quad_verts = quad_raw;
    s32 idx;

    for (idx = 0; idx < LEVEL_LOAD_SPRITE_POOL_COUNT; idx++) {
        LevelLoadSpriteEntry *entry = &pool->entries[idx];

        entry->render_state_14 = &gRenderState_0058;
        entry->kind_00 = LEVEL_LOAD_SPRITE_KIND_2;
        entry->slot_4c = 0;
        entry->slot_1c0 = 0;
        entry->slot_1c8 = 0;
    }

    ListHead_Init(
        &pool->free_list_7800,
        LEVEL_LOAD_SPRITE_PRIMARY_NEXT_OFF,
        LEVEL_LOAD_SPRITE_PRIMARY_PREV_OFF
    );
    for (idx = 0; idx < LEVEL_LOAD_SPRITE_POOL_COUNT; idx++) {
        CoreList_Get_0002(&pool->free_list_7800, (s32)(uintptr_t)&pool->entries[idx]);
    }

    ListHead_Init(
        &pool->active_list_7814,
        LEVEL_LOAD_SPRITE_ACTIVE_NEXT_OFF,
        LEVEL_LOAD_SPRITE_ACTIVE_PREV_OFF
    );
    for (idx = 0; idx < LEVEL_LOAD_SPRITE_BUCKET_COUNT; idx++) {
        ListHead_Init(
            &pool->bucket_lists_7828[idx],
            LEVEL_LOAD_SPRITE_PRIMARY_NEXT_OFF,
            LEVEL_LOAD_SPRITE_PRIMARY_PREV_OFF
        );
    }

    Ai_Get_0049(&gRenderState_0058);

    for (idx = 0; idx < LEVEL_LOAD_QUAD_VTX_COUNT; idx++) {
        LevelLoadQuadVtx *vtx = &quad_verts[idx];

        switch (idx) {
            case 0:
                vtx->x = -1;
                vtx->y = 1;
                vtx->tc_s = LEVEL_LOAD_QUAD_TC_MIN;
                vtx->tc_t = LEVEL_LOAD_QUAD_TC_MIN;
                break;
            case 1:
                vtx->x = 1;
                vtx->y = 1;
                vtx->tc_s = 0;
                vtx->tc_t = LEVEL_LOAD_QUAD_TC_MIN;
                break;
            case 2:
                vtx->x = 1;
                vtx->y = -1;
                vtx->tc_s = 0;
                vtx->tc_t = 0;
                break;
            case 3:
                vtx->x = -1;
                vtx->y = -1;
                vtx->tc_s = LEVEL_LOAD_QUAD_TC_MIN;
                vtx->tc_t = 0;
                break;
            default:
                break;
        }

        vtx->z = 0;
        vtx->flag = 0U;
        vtx->r = 0xFFU;
        vtx->g = 0xFFU;
        vtx->b = 0xFFU;
        vtx->a = 0xFFU;
    }

    Math_Update_0039(&gRenderState_0059, LEVEL_LOAD_ANGLE_HALF_PI_BITS);
    Math_Update_0039(&gRenderState_0057, LEVEL_LOAD_ANGLE_TWO_PI_BITS);
    pool->owner_7864 = owner_param;
    PlayerMove_Get_0101();
}

s32 LevelLoad_Update_0053(void *pool_raw) {
    LevelLoadParticlePool *pool = pool_raw;
    s32 idx;

    ActorFx_Get_0070(
        pool->ctrl_a_7514,
        pool->block_a_6a94,
        LEVEL_LOAD_PARTICLE_BLOCK_A_STRIDE,
        LEVEL_LOAD_PARTICLE_BLOCK_A_COUNT
    );
    ActorFx_Get_0070(
        pool->ctrl_b_7580,
        pool->block_b_752c,
        LEVEL_LOAD_PARTICLE_BLOCK_B_STRIDE,
        LEVEL_LOAD_PARTICLE_BLOCK_B_COUNT
    );
    ActorFx_Get_0067(pool->group_6a88);

    for (idx = 0; idx < LEVEL_LOAD_PARTICLE_NODE_B_COUNT; idx++) {
        ActorFx_Get_0068(pool->group_6a88, &pool->nodes_b_2588[idx]);
    }

    ListHead_Init(&pool->free_list_95a0, 0U, 4U);
    for (idx = 0; idx < LEVEL_LOAD_PARTICLE_ACTIVE_LISTS; idx++) {
        ListHead_Init(&pool->active_lists_94d8[idx], 0U, 4U);
    }

    for (idx = 0; idx < LEVEL_LOAD_PARTICLE_SLOT_COUNT; idx++) {
        CoreList_Get_0002(&pool->free_list_95a0, (s32)(uintptr_t)&pool->particles_7598[idx]);
    }

    pool->slot_2580 = 0;
    RenderFx_Update_0010(pool);

    return 0;
}

void LevelLoad_Calc_0054(s32 unused_a, s32 unused_b, s32 unused_c) {
    /*
     * In the retail binary this symbol is a 34-entry NULL-terminated 0x28-byte
     * physics/effect parameter preset table passed by address to WorldEvt_Calc_0003
     * from WorldEvt_Update_0001, not executable MIPS code.
     */
    (void)unused_a;
    (void)unused_b;
    (void)unused_c;
}

void LevelLoad_Update_0055(void *actor_raw, s32 spawn_desc_addr, s32 unused_extra) {
    LevelLoadPlayerActor *actor = actor_raw;
    LevelLoadSpawnDesc *spawn_desc = (LevelLoadSpawnDesc *)(uintptr_t)(u32)spawn_desc_addr;
    LevelLoadActorBody *main_body = &actor->main_body;
    LevelLoadActorBody *sub_body = &actor->sub_body;

    /* Original assembly also forwards unused_extra and 0 in $a2/$a3, which RenderMesh_Update_0040 ignores. */
    (void)unused_extra;

    main_body->owner_actor_1bc = actor;
    RenderMesh_Update_0040((s32)(uintptr_t)main_body, spawn_desc);
    main_body->owner_actor_1bc = actor;

    main_body->status_flags |= LEVEL_LOAD_ACTOR_MAIN_FLAGS;
    if (gActorFreezeFlag != LEVEL_LOAD_FREEZE_ACTIVE) {
        main_body->status_flags |= LEVEL_LOAD_ACTOR_UNFROZEN_FLAG;
    }

    main_body->cb_264 = RenderMesh_Update_0042;
    main_body->cb_268 = PlayerMove_Update_0044;
    main_body->cb_258 = ActorState_Update_0004;
    main_body->cb_260 = PlayerMove_Update_0046;
    if (gActorFreezeFlag != 0U) {
        main_body->cb_254 = ActorState_Update_0005;
    }

    sub_body->owner_actor_1bc = actor;
    RenderMesh_Update_0040((s32)(uintptr_t)sub_body, spawn_desc);
    sub_body->cb_264 = PlayerMove_Update_0091;
    sub_body->pose_state_184 = -1;
    sub_body->owner_actor_1bc = actor;
    sub_body->cb_258 = ActorState_Update_0004;
    sub_body->cb_260 = PlayerMove_Update_0046;
    sub_body->status_flags |= LEVEL_LOAD_ACTOR_SUB_SET_FLAG;
    actor->weapon_slot_5c0 = -1;
    sub_body->scale_40.x = LEVEL_LOAD_SUB_ACTOR_SCALE_HALF;
    sub_body->scale_40.y = LEVEL_LOAD_SUB_ACTOR_SCALE_HALF;
    sub_body->scale_40.z = LEVEL_LOAD_SUB_ACTOR_SCALE_HALF;
    sub_body->status_flags &= LEVEL_LOAD_ACTOR_SUB_CLEAR_MASK;

    WorldEvt_Update_0016(sub_body, &sub_body->flags_block_150, LEVEL_LOAD_SUB_EVT_MODE_2);
    PlayerMove_Update_0090(sub_body, &sub_body->flags_block_150);
    ActorState_Update_0029(actor, actor);
    CoreCmd_Update_0023(actor->camera_574);
    main_body->scale_40 = main_body->desc_14->scale_38;
}

void LevelLoad_Update_0056(void *actor_raw, s32 variant_id, s32 run_intro) {
    LevelLoadPlayerActor *actor = actor_raw;
    LevelLoadPlayerConfig *sub_info;
    void *world_mode_raw = gWorldState_0097;
    const LevelLoadS32Slot *world_mode = world_mode_raw;
    void *session_raw = gWorldState_0093;
    const LevelLoadSessionState *session = session_raw;
    void *table_slot_raw = kActorTable_0049;
    LevelLoadPtrSlot *table_slot = table_slot_raw;
    s32 should_trigger = run_intro;
    s32 camera_addr;
    s32 idx;

    if (SwarmSubsystem_GetActiveValue() != 0U) {
        should_trigger = 0;
    }
    if (SysInit_Get_0013() != 0) {
        should_trigger = 0;
    }
    if (world_mode->value != LEVEL_LOAD_WORLD_MODE_GAMEPLAY) {
        should_trigger = 0;
    }

    actor->slot_568 = LEVEL_LOAD_PLAYER_STATE_4;
    actor->variant_id_578 = variant_id;
    actor->slot_587 = 1U;
    camera_addr = CameraScript_Update_0026(gWorldState_0088);
    actor->camera_574 = (LevelLoadCameraView *)(uintptr_t)(u32)camera_addr;

    ActorSlot_Calc_0100(actor->slot_8c8);
    ActorState_Update_0009(actor);

    actor->slot_630 = 0;
    actor->slot_634 = 0;
    actor->slot_7fc = -1;
    actor->slot_800 = -1;

    sub_info = actor->sub_info;
    for (idx = 0; idx < LEVEL_LOAD_PLAYER_STAT_GROUP_COUNT; idx++) {
        sub_info->stats_1a[idx] = 0;
        sub_info->stats_22[idx] = 0;
        sub_info->stats_0a[idx] = 0;
        sub_info->stats_12[idx] = 0;
    }

    sub_info->stat_00 = 0;
    sub_info->stat_02 = 0;
    sub_info->stat_04 = 0;
    sub_info->stat_06 = 0;
    sub_info->stat_08 = 0;
    sub_info->death_recorded_3e = 0U;
    sub_info->spawn_state_3f = 0U;
    sub_info->special_role_40 = 0U;
    sub_info->spawn_aux_41 = 0U;

    actor->slot_5c8 = 1;
    LevelLoad_Update_0064(actor);

    if (session->mode_19 == 1U) {
        actor->slot_ca4 = 0;
    }

    if (should_trigger != 0) {
        if (session->mode_19 == 1U) {
            void *script_arg = &gMissionState_0559;

            actor->sub_info->variant_32 = 0;
            actor->variant_id_578 = 0;
            actor->slot_7f4 = (s32)session->mode_19;
            if (session->use_world_script_20c != 0) {
                script_arg = &gWorldState_0001;
            }
            MissionScript_Update_0025(
                actor->camera_574->script_554,
                script_arg,
                (s32)(uintptr_t)actor,
                (s32)(uintptr_t)actor->slot_658,
                actor->port_index_56c
            );
        } else {
            s32 text_id = session->text_id_1e0;

            if (session->override_flag_274 != 0) {
                text_id = ActorFx_Get_0108(session->override_level_260);
                actor->slot_587 = (u8)session->override_level_260;
            }
            MissionText_Dispatch_0034(LEVEL_LOAD_MISSION_TEXT_CATEGORY, text_id, 1);
        }
    }

    table_slot->ptr = kActorTable_0003;
}

void LevelLoad_Update_0057(void *actor_raw) {
    LevelLoadPlayerActor *actor = actor_raw;
    LevelLoadAimBlock *aim = &actor->aim_808;
    void *session_raw = gWorldState_0093;
    const LevelLoadSessionState *session = session_raw;
    void *hud_height_raw = kAiTable_0029;
    const LevelLoadU16Slot *hud_height = hud_height_raw;
    s16 hud_bottom_y;
    s32 set_spawn_state;
    s32 min_rank;

    if (session->mode_19 == 1U) {
        ActorSlot_Update_0072(actor);
        ActorSlot_Update_0073(actor);
    }

    aim->slot_b4 = 0;
    aim->slot_08 = 0;
    aim->slot_b8 = 0;
    aim->slot_04 = -1;
    aim->slot_00 = -1;
    aim->slot_a8 = 0;
    aim->slot_9c = 0;
    aim->slot_a4 = 0;
    aim->param_ac = LEVEL_LOAD_AIM_PARAM_AC;
    aim->param_b0 = LEVEL_LOAD_AIM_PARAM_B0;
    aim->param_90 = LEVEL_LOAD_AIM_PARAM_90;
    aim->param_94 = LEVEL_LOAD_AIM_PARAM_94;
    aim->param_98 = LEVEL_LOAD_AIM_PARAM_98;
    aim->param_a0 = LEVEL_LOAD_AIM_PARAM_A0;

    actor->slot_c7c = 0;
    if (session->mode_19 != 1U) {
        CoreCmd_Update_0051(actor->slot_658, 1);
    }

    actor->slot_638 = 0;
    actor->slot_63c = 0;
    actor->slot_640 = 0;
    actor->slot_644 = 0;

    Ai_Get_0014(&actor->hud_slots_a94[0], -128, -60);
    Ai_Update_0015(&actor->hud_slots_a94[0], kWorldTable_0018);

    Ai_Get_0014(&actor->hud_slots_a94[1], 0, -60);
    Ai_Update_0015(&actor->hud_slots_a94[1], kWorldTable_0017);

    Ai_Get_0014(&actor->hud_slots_a94[2], 0, 60);
    Ai_Update_0015(&actor->hud_slots_a94[2], kWorldTable_0019);

    Ai_Get_0014(&actor->hud_slots_a94[6], 40, 42);
    Ai_Update_0015(&actor->hud_slots_a94[6], kWorldTable_0020);

    Ai_Get_0014(&actor->hud_slots_a94[7], 40, 68);
    Ai_Update_0015(&actor->hud_slots_a94[7], kWorldTable_0021);

    hud_bottom_y = (s16)(hud_height->value + LEVEL_LOAD_HUD_Y_OFFSET_96);
    Ai_Get_0014(&actor->hud_slots_a94[4], 24, hud_bottom_y);
    Ai_Get_0014(&actor->hud_slots_a94[5], 24, hud_bottom_y);

    actor->slot_c8c = 0;
    actor->slot_768 = 0;
    actor->copy_70c = actor->camera_574->block_130;

    ActorState_Update_0006(actor);

    set_spawn_state = (SwarmContext_GetActiveMode() == 0U) ? 1 : 0;
    if (gAnimState_0047 != 0) {
        set_spawn_state = 1;
    }

    min_rank = ActorFx_Dispatch_0109(gActorState_0077);
    if ((s32)actor->slot_587 < min_rank) {
        actor->slot_587 = (u8)min_rank;
    }
    if (set_spawn_state != 0) {
        actor->slot_588 = gActorState_0077;
    }

    CoreCmd_Step_0026();
    if (actor->main_body.sector_10 != NULL) {
        SwarmActor_DispatchEffectSecondary(
            actor->main_body.sector_10,
            1U,
            (u32)(uintptr_t)actor
        );
    }
    CoreCmd_Get_0025();
}

void LevelLoad_Update_0058(void *actor_raw, s32 variant_id) {
    LevelLoadPlayerActor *actor = actor_raw;
    const LevelLoadActorDesc *desc;
    void *model_table_raw = kActorTable_0009;
    const s32 *model_table = model_table_raw;
    s32 desc_addr;
    s32 model_id;

    actor->variant_id_578 = variant_id;
    desc_addr = RenderSet_Update_0061(gSceneRegistry, LEVEL_LOAD_DESC_FILTER_PLAYER, variant_id);
    if (desc_addr == 0) {
        desc_addr = RenderSet_Update_0061(
            gSceneRegistry,
            LEVEL_LOAD_DESC_FILTER_PLAYER,
            LEVEL_LOAD_DESC_FILTER_ANY
        );
        if (desc_addr == 0) {
            desc_addr = RenderSet_Update_0061(
                gSceneRegistry,
                LEVEL_LOAD_DESC_FILTER_ANY,
                LEVEL_LOAD_DESC_FILTER_ANY
            );
        }
    }

    desc = (const LevelLoadActorDesc *)(uintptr_t)(u32)desc_addr;
    actor->main_body.desc_14 = desc;
    actor->main_body.scale_40 = desc->scale_38;
    actor->health_57c = desc->base_health_18 << 8;
    actor->main_body.anim_state_161 = -1;
    actor->main_body.slot_154 = actor->main_body.desc_14->base_health_18 << 8;

    ActorState_Update_0009(actor);

    if (gActorFreezeFlag != LEVEL_LOAD_FREEZE_ACTIVE) {
        if (actor->sub_info->variant_32 == 0) {
            model_id = (SwarmContext_GetActiveMode() != 0U)
                ? LEVEL_LOAD_MODEL_SINGLE_LOW
                : LEVEL_LOAD_MODEL_MULTI_LOW;
        } else {
            model_id = (SwarmContext_GetActiveMode() != 0U)
                ? LEVEL_LOAD_MODEL_SINGLE_HIGH
                : LEVEL_LOAD_MODEL_MULTI_HIGH;
        }
    } else if ((gActorState_0089 != 0) && (actor->sub_info->special_role_40 != 0U)) {
        model_id = model_table[0];
    } else {
        model_id = model_table[actor->main_body.desc_14->model_table_idx_0c];
    }

    /* Original assembly also loads actor->slot_7fc into $a3, which RenderSet_Update_0011 omits. */
    RenderSet_Update_0011(gSceneRegistry, actor, (u16)model_id);
}
