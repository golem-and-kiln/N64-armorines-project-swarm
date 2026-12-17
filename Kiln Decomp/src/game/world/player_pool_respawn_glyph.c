/* Player actor pool lifecycle, respawn/mount handling, glyph LUT setup, and channel init. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "world/player_pool_respawn_glyph.h"

/* Character-code to font-glyph index pairs (113 entries) for the primary and secondary LUTs. */
static const u8 kLevelLoadGlyphPairsPrimary[LEVEL_LOAD_GLYPH_TABLE_BYTES] = {
    0x41U, 0x00U, 0x42U, 0x01U, 0x43U, 0x02U, 0x44U, 0x03U, 0x45U, 0x04U, 0x46U, 0x05U,
    0x47U, 0x06U, 0x48U, 0x07U, 0x49U, 0x08U, 0x4AU, 0x09U, 0x4BU, 0x0AU, 0x4CU, 0x0BU,
    0x4DU, 0x0CU, 0x4EU, 0x0DU, 0x4FU, 0x0EU, 0x50U, 0x0FU, 0x51U, 0x10U, 0x52U, 0x11U,
    0x53U, 0x12U, 0x54U, 0x13U, 0x55U, 0x14U, 0x56U, 0x15U, 0x57U, 0x16U, 0x58U, 0x17U,
    0x59U, 0x18U, 0x5AU, 0x19U, 0x61U, 0x00U, 0x62U, 0x01U, 0x63U, 0x02U, 0x64U, 0x03U,
    0x65U, 0x04U, 0x66U, 0x05U, 0x67U, 0x06U, 0x68U, 0x07U, 0x69U, 0x08U, 0x6AU, 0x09U,
    0x6BU, 0x0AU, 0x6CU, 0x0BU, 0x6DU, 0x0CU, 0x6EU, 0x0DU, 0x6FU, 0x0EU, 0x70U, 0x0FU,
    0x71U, 0x10U, 0x72U, 0x11U, 0x73U, 0x12U, 0x74U, 0x13U, 0x75U, 0x14U, 0x76U, 0x15U,
    0x77U, 0x16U, 0x78U, 0x17U, 0x79U, 0x18U, 0x7AU, 0x19U, 0x30U, 0x1AU, 0x31U, 0x1BU,
    0x32U, 0x1CU, 0x33U, 0x1DU, 0x34U, 0x1EU, 0x35U, 0x1FU, 0x36U, 0x20U, 0x37U, 0x21U,
    0x38U, 0x22U, 0x39U, 0x23U, 0x2CU, 0x24U, 0x7EU, 0x25U, 0x5EU, 0x26U, 0x2EU, 0x27U,
    0x22U, 0x28U, 0x22U, 0x29U, 0x5FU, 0x2AU, 0x24U, 0x2BU, 0xE4U, 0x2CU, 0xF6U, 0x2DU,
    0xFCU, 0x2EU, 0x21U, 0x2FU, 0x40U, 0x30U, 0x28U, 0x31U, 0x29U, 0x32U, 0x3AU, 0x33U,
    0x3DU, 0x34U, 0x23U, 0x35U, 0x2DU, 0x36U, 0x2BU, 0x37U, 0x3FU, 0x38U, 0x27U, 0x39U,
    0x3BU, 0x3AU, 0x2FU, 0x3BU, 0x2AU, 0x3CU, 0x26U, 0x3DU, 0x02U, 0x3EU, 0x03U, 0x3FU,
    0x04U, 0x40U, 0xE0U, 0x41U, 0xE8U, 0x42U, 0xE9U, 0x43U, 0xECU, 0x44U, 0xF2U, 0x45U,
    0xF9U, 0x46U, 0xE1U, 0x47U, 0xA1U, 0x48U, 0xEDU, 0x49U, 0xF1U, 0x4AU, 0xF3U, 0x4BU,
    0xBFU, 0x4CU, 0xFAU, 0x4DU, 0xE2U, 0x4EU, 0xE7U, 0x4FU, 0x9CU, 0x50U, 0xEAU, 0x51U,
    0xEBU, 0x52U, 0xEEU, 0x53U, 0xF4U, 0x54U, 0xFBU, 0x55U, 0xEFU, 0x56U
};

static const u8 kLevelLoadGlyphPairsSecondary[LEVEL_LOAD_GLYPH_TABLE_BYTES] = {
    0x41U, 0x00U, 0x42U, 0x01U, 0x43U, 0x02U, 0x44U, 0x03U, 0x45U, 0x04U, 0x46U, 0x05U,
    0x47U, 0x06U, 0x48U, 0x07U, 0x49U, 0x08U, 0x4AU, 0x09U, 0x4BU, 0x0AU, 0x4CU, 0x0BU,
    0x4DU, 0x0CU, 0x4EU, 0x0DU, 0x4FU, 0x0EU, 0x50U, 0x0FU, 0x51U, 0x10U, 0x52U, 0x11U,
    0x53U, 0x12U, 0x54U, 0x13U, 0x55U, 0x14U, 0x56U, 0x15U, 0x57U, 0x16U, 0x58U, 0x17U,
    0x59U, 0x18U, 0x5AU, 0x19U, 0x61U, 0x00U, 0x62U, 0x01U, 0x63U, 0x02U, 0x64U, 0x03U,
    0x65U, 0x04U, 0x66U, 0x05U, 0x67U, 0x06U, 0x68U, 0x07U, 0x69U, 0x08U, 0x6AU, 0x09U,
    0x6BU, 0x0AU, 0x6CU, 0x0BU, 0x6DU, 0x0CU, 0x6EU, 0x0DU, 0x6FU, 0x0EU, 0x70U, 0x0FU,
    0x71U, 0x10U, 0x72U, 0x11U, 0x73U, 0x12U, 0x74U, 0x13U, 0x75U, 0x14U, 0x76U, 0x15U,
    0x77U, 0x16U, 0x78U, 0x17U, 0x79U, 0x18U, 0x7AU, 0x19U, 0x30U, 0x1AU, 0x31U, 0x1BU,
    0x32U, 0x1CU, 0x33U, 0x1DU, 0x34U, 0x1EU, 0x35U, 0x1FU, 0x36U, 0x20U, 0x37U, 0x21U,
    0x38U, 0x22U, 0x39U, 0x23U, 0x2CU, 0x24U, 0x7EU, 0x25U, 0x5EU, 0x26U, 0x2EU, 0x27U,
    0x5BU, 0x28U, 0x5DU, 0x29U, 0x5FU, 0x2AU, 0x24U, 0x2BU, 0xE4U, 0x2CU, 0xF6U, 0x2DU,
    0xFCU, 0x2EU, 0x21U, 0x2FU, 0x40U, 0x30U, 0x28U, 0x31U, 0x29U, 0x32U, 0x3AU, 0x33U,
    0x3DU, 0x34U, 0x23U, 0x35U, 0x2DU, 0x36U, 0x2BU, 0x37U, 0x3FU, 0x38U, 0x27U, 0x39U,
    0x3BU, 0x3AU, 0x2FU, 0x3BU, 0x2AU, 0x3CU, 0x26U, 0x3DU, 0x02U, 0x3EU, 0x03U, 0x3FU,
    0x04U, 0x40U, 0xE0U, 0x41U, 0xE8U, 0x42U, 0xE9U, 0x43U, 0xECU, 0x44U, 0xF2U, 0x45U,
    0xF9U, 0x46U, 0xE1U, 0x47U, 0xA1U, 0x48U, 0xEDU, 0x49U, 0xF1U, 0x4AU, 0xF3U, 0x4BU,
    0xBFU, 0x4CU, 0xFAU, 0x4DU, 0xE2U, 0x4EU, 0xE7U, 0x4FU, 0x9CU, 0x50U, 0xEAU, 0x51U,
    0xEBU, 0x52U, 0xEEU, 0x53U, 0xF4U, 0x54U, 0xFBU, 0x55U, 0xEFU, 0x56U
};

/* Shared actor health/stat reset tail invoked by LevelLoad_Update_0064 and LevelLoad_Update_0065. */
static void LevelLoad_ResetActorHealthState(LevelLoadPlayerActor *actor) {
    actor->slot_580 = LEVEL_LOAD_HEALTH_FULL;
    ActorState_Update_0006(actor);
    actor->slot_c90 = 0;
    actor->slot_c9c = 0;
    actor->slot_ca0 = -1;
    if (gActorFreezeFlag == LEVEL_LOAD_FREEZE_ACTIVE) {
        ActorState_Update_0009(actor);
    }
}

void LevelLoad_Update_0059(void *pool_raw, s32 player_count, s32 spawn_flag) {
    LevelLoadActorPool *pool = pool_raw;

    ListHead_Init(&pool->free_list, LEVEL_LOAD_ACTOR_PREV_OFFSET, LEVEL_LOAD_ACTOR_NEXT_OFFSET);
    ListHead_Init(&pool->active_list, LEVEL_LOAD_ACTOR_PREV_OFFSET, LEVEL_LOAD_ACTOR_NEXT_OFFSET);
    CoreCmd_Update_0079(0);
    Boot_Update_0017();

    if (pool->alloc_handle != NULL) {
        Boot_Update_0016(0, pool->alloc_handle);
        pool->alloc_handle = NULL;
        pool->actors = NULL;
        pool->count = 0;
    }

    if (player_count != 0) {
        s32 alloc_bytes = player_count * LEVEL_LOAD_ACTOR_STRIDE;
        s32 handle_addr;
        LevelLoadAllocHandle *handle;
        LevelLoadPlayerActor *actors;
        void *session_raw = gWorldState_0093;
        LevelLoadSessionState *session = session_raw;
        s32 idx;

        pool->count = player_count;
        /*
         * NOTE: In MIPS asm, Boot_Update_0012 receives (0, alloc_bytes, 0x23, "Players").
         * game_api.h declares a 3-arg signature omitting the unused first zero argument.
         */
        handle_addr = Boot_Update_0012(alloc_bytes, LEVEL_LOAD_ALLOC_FLAGS, (s32)(uintptr_t)"Players");
        handle = (LevelLoadAllocHandle *)(uintptr_t)(u32)handle_addr;
        pool->alloc_handle = handle;
        actors = handle->actors;
        pool->actors = actors;
        AnimPose_Get_0096(actors, 0, alloc_bytes);

        for (idx = 0; idx < pool->count; idx++) {
            CoreList_Get_0002(&pool->free_list, (s32)(uintptr_t)&pool->actors[idx]);
        }

        if (gActorFreezeFlag != LEVEL_LOAD_FREEZE_INACTIVE) {
            for (idx = 0; idx < pool->count; idx++) {
                LevelLoadPlayerConfig *cfg = &session->multi_configs[idx];
                LevelLoadPlayerActor *actor = &pool->actors[idx];

                LevelLoad_Update_0062(actor, idx, (s32)(uintptr_t)cfg);
                if (gActorFreezeFlag == LEVEL_LOAD_FREEZE_OVERRIDE) {
                    s32 is_primary = 0;

                    ListHead_Remove(&pool->free_list, actor);
                    CoreList_Get_0002(&pool->active_list, (s32)(uintptr_t)actor);
                    if (idx == 0) {
                        void *mission_slot_raw = kMissionTable_0629;
                        const LevelLoadS32Slot *mission_slot = mission_slot_raw;

                        LevelLoad_Update_0062(actor, mission_slot->value, (s32)(uintptr_t)cfg);
                        is_primary = 1;
                    }
                    LevelLoad_Update_0056(actor, (s32)cfg->variant_32, is_primary);
                    actor->slot_568 = 1;
                } else if (cfg->active_2a != 0U) {
                    ListHead_Remove(&pool->free_list, actor);
                    CoreList_Get_0001(&pool->active_list, (s32)(uintptr_t)actor);
                    LevelLoad_Update_0056(actor, (s32)cfg->variant_32, 1);
                }
            }
        } else {
            LevelLoadPlayerConfig *cfg = &session->single_config;
            LevelLoadPlayerActor *actor = &pool->actors[0];

            LevelLoad_Update_0062(actor, (s32)cfg->port_31, (s32)(uintptr_t)cfg);
            ListHead_Remove(&pool->free_list, actor);
            CoreList_Get_0001(&pool->active_list, (s32)(uintptr_t)actor);
            LevelLoad_Update_0056(actor, (s32)cfg->variant_32, spawn_flag);
        }

        gMissionState_0717 = 1;
    }
}

void LevelLoad_Update_0060(void *pool_raw) {
    LevelLoadActorPool *pool = pool_raw;
    LevelLoadMountTarget *mount_target = NULL;
    LevelLoadPlayerActor *active_head = (LevelLoadPlayerActor *)(uintptr_t)pool->active_list.head;
    void *mount_slot_raw = kActorTable_0006;
    LevelLoadU32Slot *mount_slot = mount_slot_raw;
    void *world_mode_raw = gWorldState_0097;
    const LevelLoadS32Slot *world_mode = world_mode_raw;
    LevelLoadPlayerActor *actor;

    if ((gActorState_0082 & 1) != 0) {
        void *found_raw;

        gActorState_0082 &= ~1;
        found_raw = RenderSet_Calc_0047(
            gSceneRegistry,
            active_head,
            LEVEL_LOAD_MOUNT_SEARCH_TYPE,
            LEVEL_LOAD_MOUNT_SEARCH_LIMIT,
            0
        );
        mount_target = found_raw;
        if (mount_target != NULL) {
            WorldEvt_Update_0016(mount_target, &mount_target->flags_150, LEVEL_LOAD_MOUNT_EVENT_FOUND);
        }
    }

    mount_slot->value = (u32)(uintptr_t)mount_target;

    if ((world_mode->value == LEVEL_LOAD_WORLD_MODE_GAMEPLAY) && (SysInit_Get_0013() != 0)) {
        SysInit_Update_0015();
        SysInit_Step_0014();
    }

    actor = (LevelLoadPlayerActor *)(uintptr_t)pool->active_list.head;
    while (actor != NULL) {
        LevelLoad_Update_0057(actor);

        if (mount_target != NULL) {
            u8 subtype = mount_target->desc->subtype_18;

            if ((subtype >= LEVEL_LOAD_MOUNT_SUBTYPE_MIN) &&
                (subtype <= LEVEL_LOAD_MOUNT_SUBTYPE_MAX)) {
                void *actor_raw = actor;
                SwarmActorInstance *actor_base = actor_raw;
                u8 updated_subtype;

                WorldEvt_Update_0016(
                    mount_target,
                    &mount_target->flags_150,
                    LEVEL_LOAD_MOUNT_EVENT_ATTACH
                );
                SwarmActor_SetState(actor_base, (s32)(uintptr_t)mount_target, LEVEL_LOAD_MOUNT_STATE_1F);

                actor->pos = mount_target->pos;
                actor->sector_10 = mount_target->sector_10;
                actor->yaw_5c = mount_target->yaw_5c;
                actor->target_7c4 = mount_target;
                actor->slot_6d8 = mount_target->slot_274;

                updated_subtype = mount_target->desc->subtype_18;
                actor->target_type_7c8 = (s32)updated_subtype;
                actor->status_flags &= ~LEVEL_LOAD_MOUNT_CLEAR_FLAGS;
                if (updated_subtype == LEVEL_LOAD_MOUNT_SUBTYPE_STORE) {
                    mount_target->slot_154 = actor->slot_580;
                }
                Boot_Step_0029(LEVEL_LOAD_MOUNT_BOOT_STEP);
            }
        }

        ActorState_Update_0029(actor, actor);
        CoreCmd_Update_0023(actor->slot_574);
        actor = actor->next_d10;
    }
}

void LevelLoad_Update_0061(void *pool_raw) {
    LevelLoadActorPool *pool = pool_raw;

    AnimPose_Get_0096(pool, 0, (s32)sizeof(LevelLoadActorPool));
    ListHead_Init(&pool->free_list, LEVEL_LOAD_ACTOR_PREV_OFFSET, LEVEL_LOAD_ACTOR_NEXT_OFFSET);
    ListHead_Init(&pool->active_list, LEVEL_LOAD_ACTOR_PREV_OFFSET, LEVEL_LOAD_ACTOR_NEXT_OFFSET);
    pool->alloc_handle = NULL;
    pool->actors = NULL;
    pool->count = 0;
}

void LevelLoad_Update_0062(void *actor_raw, s32 port_index, s32 sub_info_addr) {
    LevelLoadPlayerActor *actor = actor_raw;
    void *controller_slots_raw = &gActorState_0074;
    const LevelLoadControllerSlot *controller_slots = controller_slots_raw;

    actor->slot_568 = 0;
    WorldEvt_Step_0055(actor->input_state_648, (s32)(uintptr_t)&controller_slots[port_index]);
    actor->port_index_56c = port_index;
    actor->sub_info = (LevelLoadPlayerConfig *)(uintptr_t)(u32)sub_info_addr;
    actor->slot_c84 = 0;
    actor->slot_c88 = 0;
    actor->slot_588 = 0;
    actor->slot_58c = 0;
    actor->slot_586 = 0;
    actor->slot_ca0 = -1;
    actor->slot_c74 = 0;
    actor->slot_c78 = 0;
    ActorState_Update_0006(actor);
    actor->slot_564 = LEVEL_LOAD_ACTOR_STAT_INIT;
    actor->slot_560 = 0;
    actor->slot_565 = 1U;
}

void LevelLoad_Update_0063(void *actor_raw) {
    LevelLoadPlayerActor *actor = actor_raw;

    actor->sub_info->active_2a = 1U;
    /*
     * NOTE: In MIPS asm, $a1 is forwarded untouched from the caller to
     * LevelLoad_Update_0056(actor, $a1, 1); game_api.h declares 1 parameter here.
     */
    LevelLoad_Update_0056(actor, 0, 1);
    WorldEvt_Update_0016(actor->mirror_2b0, actor->flags_block_400, LEVEL_LOAD_HUD_RESPAWN_EVENT);
    ActorState_Update_0010(actor, gActorState_0086, 0, 1);
}

void LevelLoad_Update_0064(void *actor_raw) {
    LevelLoadPlayerActor *actor = actor_raw;
    void *session_raw = gWorldState_0093;
    const LevelLoadSessionState *session = session_raw;

    if (session->mode_19 == 0U) {
        CoreCmd_Update_0051(actor->slot_658, 1);
    }

    if (session->mode_19 == 1U) {
        ActorSlot_Update_0078(actor);
    } else {
        actor->health_57c = LEVEL_LOAD_HEALTH_FULL;
        actor->slot_154 = LEVEL_LOAD_HEALTH_FULL;
    }

    LevelLoad_ResetActorHealthState(actor);
}

void LevelLoad_Update_0065(void *actor_raw) {
    LevelLoadPlayerActor *actor = actor_raw;
    s32 mode_param = (gRenderState_0110 >= 2) ? 2 : 0;

    if (gActorFreezeFlag == LEVEL_LOAD_FREEZE_INACTIVE) {
        CoreCmd_Update_0051(actor->slot_658, 1);
    }

    if (gActorFreezeFlag == LEVEL_LOAD_FREEZE_ACTIVE) {
        ActorSlot_Update_0078(actor);
    } else {
        actor->health_57c = LEVEL_LOAD_HEALTH_FULL;
        actor->slot_154 = LEVEL_LOAD_HEALTH_FULL;
    }

    LevelLoad_ResetActorHealthState(actor);
    actor->slot_7f4 = 0;
    ActorState_Update_0010(actor, actor->slot_588, mode_param, 1);
}

void LevelLoad_Update_0066(void *actor_raw) {
    LevelLoadPlayerActor *actor = actor_raw;
    SwarmActorInstance *actor_base = actor_raw;

    if ((gActorFreezeFlag != LEVEL_LOAD_FREEZE_ACTIVE) ||
        (actor->slot_ee != 0) ||
        (actor->sub_info->special_role_40 != 0U)) {
        SwarmActor_SetState(actor_base, (s32)(uintptr_t)actor_raw, LEVEL_LOAD_STATE_0F);
    }
}

void LevelLoad_Update_0067(void *actor_raw) {
    LevelLoadPlayerActor *actor = actor_raw;

    Hud_Update_0145(SwarmAudio_GetStateBuffer(), actor->slot_c84);
    actor->slot_c84 = 0;
    Hud_Update_0145(SwarmAudio_GetStateBuffer(), actor->slot_c88);
    actor->slot_c88 = 0;
}

void LevelLoad_Update_0068(void *mapper_raw) {
    LevelLoadFontMapper *mapper = mapper_raw;

    mapper->slot_90 = 0;
    mapper->slot_94 = 0;
    mapper->slot_98 = 0;
    mapper->slot_9c = 0;
    LevelLoad_Stub_0069();
    Ai_Update_0035();
    Ai_Get_0041(
        mapper,
        kLevelLoadGlyphPairsPrimary,
        LEVEL_LOAD_GLYPH_PAIR_COUNT,
        mapper->glyph_lut_primary
    );
    Ai_Get_0041(
        mapper,
        kLevelLoadGlyphPairsSecondary,
        LEVEL_LOAD_GLYPH_PAIR_COUNT,
        mapper->glyph_lut_secondary
    );
}

void LevelLoad_Stub_0069(void) {
}

void LevelLoad_Update_0070(void *pair_raw) {
    LevelLoadAimPair *pair = pair_raw;
    void *tables[2];
    s32 idx;

    tables[0] = kWorldTable_0023;
    tables[1] = kWorldTable_0024;
    for (idx = 0; idx < 2; idx++) {
        LevelLoadAimChannel *channel = &pair->channels[idx];

        channel->slot_40 = 0;
        Ai_Get_0014(channel, 0, LEVEL_LOAD_AIM_RANGE_40);
        Ai_Update_0015(channel, tables[idx]);
    }
}
