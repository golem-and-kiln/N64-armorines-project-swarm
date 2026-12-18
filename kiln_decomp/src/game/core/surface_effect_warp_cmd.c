/* Core surface/overlay effect list management and cutscene/warp command dispatch. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "core/surface_effect_warp_cmd.h"

#define CORE_CMD_EFFECT_NODE_CAPACITY 4
#define CORE_CMD_SECTOR_SURFACE_ACTIVE 0x0001U
#define CORE_CMD_SURFACE_DEPTH_CLAMP 20.479999542236328f
#define CORE_CMD_FRAME_TICK_SCALE 0.06666666666666667

#define CORE_CMD_WORLD_ACTIVE_PLAY 0x0C
#define CORE_CMD_BOOT_MODE_EFFECTS 0x0D
#define CORE_CMD_BOOT_STEP_SIGNAL 0x0A
#define CORE_CMD_HUD_RESET_ARG (-1)

#define CORE_CMD_RDP_PIPESYNC 0xE7000000U
#define CORE_CMD_RDP_MTX_SET 0xDA380003U
#define CORE_CMD_RDP_MOVEMEM_BASE 0xDB040004U
#define CORE_CMD_RDP_SETGEOM_CLEAR 0xD9FEFFFFU
#define CORE_CMD_RDP_SETGEOM_BASE 0xD9F9FBFFU
#define CORE_CMD_RDP_SETGEOM_ALL 0xD9FFFFFFU
#define CORE_CMD_RDP_OTHERMODE_H_A 0xE3000A01U
#define CORE_CMD_RDP_OTHERMODE_H_B 0xE3000C00U
#define CORE_CMD_RDP_OTHERMODE_H_C 0xE3001201U

static void CoreCmd_EmitRdp(CoreCmdRdpCommand **cursor, u32 w0, u32 w1) {
    CoreCmdRdpCommand *cmd = *cursor;

    cmd->w0 = w0;
    cmd->w1 = w1;
    *cursor = cmd + 1;
}

static CoreCmdEffectNode *CoreCmd_AllocEffectNode(CoreCmdEffectManager *manager) {
    CoreCmdEffectNode *node = (CoreCmdEffectNode *)(uintptr_t)manager->free_list.head;

    if (node != NULL) {
        ListHead_Remove(&manager->free_list, node);
        CoreList_Get_0002(&manager->active_list, (s32)(uintptr_t)node);
    }
    return node;
}

static void CoreCmd_FreeEffectNode(CoreCmdEffectManager *manager, CoreCmdEffectNode *node) {
    ListHead_Remove(&manager->active_list, node);
    CoreList_Get_0001(&manager->free_list, (s32)(uintptr_t)node);
}

static void CoreCmd_InitEffectNode(CoreCmdEffectNode *node, CoreCmdSurfaceDesc *desc, u16 mask_bit,
                                   f32 anim_speed_scale, f32 tex_scale, f32 y_offset, f32 alpha_scale) {
    node->desc = desc;
    node->mask_bit = mask_bit;
    Boot_Update_0057(node->tex_desc, desc->texture_id);
    node->tex_u = 0.0f;
    node->tex_v = 0.0f;
    node->alpha_timer = 0.0f;
    node->phase = 0.0f;
    node->anim_speed_scale = anim_speed_scale;
    node->tex_scale = tex_scale;
    node->y_offset = y_offset;
    node->alpha_scale = alpha_scale;
}

static void CoreCmd_AdvanceTimeline(CoreCmdEngineConfig *config) {
    if (SwarmContext_GetActiveMode() != 0U) {
        void *world_raw = gWorldState_0098;
        const s32 *world_paused = world_raw;

        if (*world_paused != 0 || CoreCmd_Get_0022() != 0) {
            config->prev_time = config->current_time;
        } else {
            void *timing_raw = kCameraTable_0008;
            const CoreCmdFrameTiming *timing = timing_raw;
            f32 dt = (f32)((f64)timing->frame_step * CORE_CMD_FRAME_TICK_SCALE);
            f32 next_time = config->current_time + dt;

            config->prev_time = config->current_time;
            config->current_time = next_time;
            if (config->range_min <= next_time) {
                CoreCmd_Dispatch_0010();
            }
            if (config->duration_limit <= config->current_time) {
                config->current_time = config->duration_limit;
                if (config->end_trigger_armed != 0) {
                    config->range_reached = 1;
                    config->end_trigger_armed = 0;
                }
            }
        }
    }
    SwarmAi_Update_0083();
}

static void CoreCmd_ResetPlaybackState(CoreCmdEngineConfig *config) {
    if (config->alloc_block != NULL) {
        Boot_Update_0016(0, config->alloc_block);
    }
    config->alloc_block = NULL;
    config->track_table = NULL;
    config->active_mode = 0U;
    config->range_reached = 0;
    config->fade_out_active = 0;
}

static s32 CoreCmd_IsSpecialOverrideMode(s32 mode_code) {
    if (mode_code >= 0x0A && mode_code < 0x0F) {
        return 1;
    }
    if (mode_code == 0x5A) {
        return 1;
    }
    if (mode_code >= 0x64 && mode_code < 0x68) {
        return 1;
    }
    if (mode_code >= 0x6E && mode_code < 0x70) {
        return 1;
    }
    return 0;
}

void CoreCmd_Update_0001(void *manager_ptr, void *ctx_ptr) {
    CoreCmdEffectManager *manager = manager_ptr;
    CoreCmdPlayerContext *ctx = ctx_ptr;
    void *sector_handle = ctx->sector_handle;
    CoreCmdRenderSector *sector;
    f32 surface_y_offset;
    s32 is_submerged;
    f32 floor_y;
    CoreCmdSurfaceDesc *desc;
    u16 active_mask;
    u16 bit_mask;
    s32 remaining;
    CoreCmdEffectNode *node;

    if (sector_handle == NULL) {
        return;
    }
    sector = RenderSet_Update_0012(gSceneRegistry, sector_handle);
    if (sector == NULL) {
        return;
    }

    surface_y_offset = 0.0f;
    is_submerged = 0;
    floor_y = ActorFx_Update_0027(sector_handle, ctx->pos_x, ctx->pos_z);
    if ((sector->surface_flags & CORE_CMD_SECTOR_SURFACE_ACTIVE) != 0U) {
        Vec3f cam_pos;
        f32 clamped_diff;
        f32 half_diff;
        f32 surface_y;

        Camera_Get_0014(&cam_pos, ctx);
        half_diff = (sector->surface_y - cam_pos.y) * 0.5f;
        if (CORE_CMD_SURFACE_DEPTH_CLAMP < half_diff) {
            clamped_diff = CORE_CMD_SURFACE_DEPTH_CLAMP;
        } else {
            Vec3f cam_pos_alt;

            Camera_Get_0014(&cam_pos_alt, ctx);
            clamped_diff = (sector->surface_y - cam_pos_alt.y) * 0.5f;
        }
        Camera_Get_0014(&cam_pos, ctx);
        surface_y = sector->surface_y;
        is_submerged = (cam_pos.y < surface_y) ? 1 : 0;
        surface_y_offset = surface_y - clamped_diff;
    }

    desc = (CoreCmdSurfaceDesc *)(uintptr_t)gCoreState_0113;
    active_mask = sector->active_mask;
    bit_mask = 1U;
    for (remaining = gCoreState_0114 - 1; remaining != -1; remaining--) {
        if ((active_mask & bit_mask) != 0U && desc->texture_id != 0 &&
            (manager->active_mask & bit_mask) == 0U) {
            CoreCmdEffectNode *allocated = CoreCmd_AllocEffectNode(manager);

            if (allocated != NULL) {
                CoreCmd_InitEffectNode(allocated, desc, bit_mask, 1.0f, 1.0f, 0.0f, 1.0f);
                manager->active_mask |= bit_mask;
            }
        }
        desc++;
        bit_mask <<= 1;
    }

    node = (CoreCmdEffectNode *)(uintptr_t)manager->active_list.head;
    while (node != NULL) {
        CoreCmdEffectNode *next_node = node->next;

        if (Camera_Calc_0059(node, (s32)active_mask, floor_y, is_submerged, surface_y_offset, ctx) != 0) {
            manager->active_mask &= (u16)(~node->mask_bit);
            CoreCmd_FreeEffectNode(manager, node);
        }
        node = next_node;
    }
}

void CoreCmd_Update_0002(void *manager_ptr, void *ctx_ptr) {
    CoreCmdEffectManager *manager = manager_ptr;
    CoreCmdPlayerContext *ctx = ctx_ptr;
    CoreCmdEffectNode *far_nodes[CORE_CMD_EFFECT_NODE_CAPACITY];
    CoreCmdEffectNode *near_nodes[CORE_CMD_EFFECT_NODE_CAPACITY];
    CoreCmdRdpCommand *dl_cursor;
    CoreCmdEffectNode *node;
    s32 far_count;
    s32 near_count;
    s32 i;

    if (manager->active_list.count == 0U) {
        return;
    }

    dl_cursor = (CoreCmdRdpCommand *)(uintptr_t)gBootState_0044;
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_PIPESYNC, 0U);
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_MTX_SET, (u32)(uintptr_t)&gCoreState_0131);
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_MOVEMEM_BASE, 2U);
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_MOVEMEM_BASE + 0x08U, 2U);
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_MOVEMEM_BASE + 0x10U, 0xFFFEU);
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_MOVEMEM_BASE + 0x18U, 0xFFFEU);
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_SETGEOM_CLEAR, 0U);
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_OTHERMODE_H_A, 0U);
    gBootState_0044 = (u32)(uintptr_t)dl_cursor;

    Boot_Get_0063(CORE_CMD_BOOT_MODE_EFFECTS);

    dl_cursor = (CoreCmdRdpCommand *)(uintptr_t)gBootState_0044;
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_SETGEOM_BASE, 0U);
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_SETGEOM_ALL, 0x00200004U);
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_OTHERMODE_H_B, 0x00080000U);
    CoreCmd_EmitRdp(&dl_cursor, CORE_CMD_RDP_OTHERMODE_H_C, 0x00002000U);
    gBootState_0044 = (u32)(uintptr_t)dl_cursor;

    far_count = 0;
    near_count = 0;
    node = (CoreCmdEffectNode *)(uintptr_t)manager->active_list.head;
    while (node != NULL) {
        if (ctx->split_depth < node->sort_depth) {
            far_nodes[far_count++] = node;
        } else {
            near_nodes[near_count++] = node;
        }
        node = node->next;
    }

    Anim_Update_0031(far_nodes, far_count, (s32)sizeof(CoreCmdEffectNode *), CoreCmd_Calc_0007, CoreCmd_Get_0006);
    Anim_Update_0031(near_nodes, near_count, (s32)sizeof(CoreCmdEffectNode *), CoreCmd_Calc_0008, CoreCmd_Get_0006);

    for (i = 0; i < far_count; i++) {
        Camera_Update_0060(far_nodes[i], ctx);
    }
    for (i = 0; i < near_count; i++) {
        Camera_Update_0060(near_nodes[i], ctx);
    }
}

void CoreCmd_Update_0003(void *node_ptr, void *desc_ptr, s16 mask_bit, f32 anim_speed_scale, f32 tex_scale,
                         f32 y_offset, f32 alpha_scale) {
    CoreCmdEffectNode *node = node_ptr;
    CoreCmdSurfaceDesc *desc = desc_ptr;

    CoreCmd_InitEffectNode(node, desc, (u16)mask_bit, anim_speed_scale, tex_scale, y_offset, alpha_scale);
}

s32 CoreCmd_Update_0004(void *manager_ptr) {
    CoreCmdEffectManager *manager = manager_ptr;
    CoreCmdEffectNode *node = CoreCmd_AllocEffectNode(manager);

    return (s32)(uintptr_t)node;
}

void CoreCmd_Update_0005(s32 manager_addr, s32 node_addr) {
    CoreCmdEffectManager *manager = (CoreCmdEffectManager *)(uintptr_t)(u32)manager_addr;
    CoreCmdEffectNode *node = (CoreCmdEffectNode *)(uintptr_t)(u32)node_addr;

    ListHead_Remove(&manager->active_list, node);
    CoreList_Get_0001(&manager->free_list, node_addr);
}

void CoreCmd_Get_0006(void *lhs_ptr, void *rhs_ptr) {
    s32 *lhs = lhs_ptr;
    s32 *rhs = rhs_ptr;
    s32 saved = *lhs;

    *lhs = *rhs;
    *rhs = saved;
}

s32 CoreCmd_Calc_0007(void *lhs_ptr, void *rhs_ptr) {
    CoreCmdEffectNode *const *lhs = lhs_ptr;
    CoreCmdEffectNode *const *rhs = rhs_ptr;

    if ((*rhs)->sort_depth < (*lhs)->sort_depth) {
        return -1;
    }
    return 1;
}

s32 CoreCmd_Calc_0008(void *lhs_ptr, void *rhs_ptr) {
    CoreCmdEffectNode *const *lhs = lhs_ptr;
    CoreCmdEffectNode *const *rhs = rhs_ptr;

    if ((*lhs)->sort_depth < (*rhs)->sort_depth) {
        return -1;
    }
    return 1;
}

void CoreCmd_Get_0009(void) {
    void *config_raw = gEngineConfig;
    CoreCmdEngineConfig *config = config_raw;

    config->alloc_block = NULL;
    config->track_table = NULL;
    config->reset_state_a = 0U;
    config->on_shutdown_cb = NULL;
    config->on_cleanup_cb = NULL;
    config->reset_state_b = 0U;
    config->anchor_actor_addr = 0U;
    config->current_time = 0.0f;
    config->prev_time = 0.0f;
    config->target_time_bits = 0U;
    config->timeline_min_bits = 0U;
    config->duration_limit = 0.0f;
    config->range_min = 0.0f;
    config->range_max = 0.0f;
    config->active_mode = 0U;
    config->range_reached = 0;
    config->dispatch_done = 0;
    config->cleanup_done = 0;
    config->shutdown_done = 0;
    config->warp_blocked = 0;
    config->events_enabled = 0;
    config->save_player_state = 0;
    config->cinema_pending = 0;
    config->force_cleanup_flag = 0;
    config->fade_out_active = 0;
    config->fade_timer = 0.0f;

    config->end_trigger_armed = 0;
    config->spawn_override_active = 0;
    config->pending_actor_b = -1;
    config->pending_actor_a = -1;
    config->spawn_pos_x = 0;
    config->spawn_pos_y = 0;
    config->spawn_pos_z = 0;
    config->spawn_yaw = 0.0f;
    config->spawn_sector_idx = 0;
    config->companion_pos_x = 0;
    config->companion_pos_y = 0;
    config->companion_pos_z = 0;
    config->companion_yaw = 0.0f;
    config->companion_sector_idx = 0;
    config->companion_saved = 0;
    config->pending_level = -1;
    config->pending_ai_cmd = -1;
    config->mode_code = -1;
    config->pending_on_config_cb = NULL;
    config->pending_on_finish_cb = NULL;
    config->anchor_reset_flag = 0U;
    config->anchor_origin_x_bits = 0U;
    config->anchor_origin_y_bits = 0U;
    config->anchor_origin_z_bits = 0U;
    config->anchor_yaw_bits = 0U;
}

s32 CoreCmd_Dispatch_0010(void) {
    void *config_raw = gEngineConfig;
    CoreCmdEngineConfig *config = config_raw;
    s32 pending_level;

    if (config->dispatch_done != 0) {
        return config->dispatch_done;
    }

    pending_level = config->pending_level;
    if (config->save_player_state != 0) {
        void *player_slot_raw = gAnimState_0048;
        const u32 *player_slot = player_slot_raw;
        CoreCmdPlayerActor *player = (CoreCmdPlayerActor *)(uintptr_t)(*player_slot);

        if (player != NULL) {
            PlayerMove_Update_0047(player);
            if (config->spawn_override_active != 0 && config->pending_actor_b == -1 &&
                config->pending_actor_a == -1) {
                CoreCmdPlayerActor *companion = player->companion;

                config->pending_actor_b = gActorState_0077;
                config->pending_actor_a = gActorState_0076;
                config->warp_blocked = 0;
                config->spawn_pos_x = player->pos_x;
                config->spawn_pos_y = player->pos_y;
                config->spawn_pos_z = player->pos_z;
                config->spawn_yaw = player->yaw;
                config->spawn_sector_idx =
                    (s32)(uintptr_t)RenderSet_Update_0013(gSceneRegistry, (s32)(uintptr_t)player->sector_ptr);
                if (companion != NULL) {
                    config->companion_pos_x = companion->pos_x;
                    config->companion_pos_y = companion->pos_y;
                    config->companion_pos_z = companion->pos_z;
                    config->companion_yaw = companion->yaw;
                    config->companion_sector_idx = (s32)(uintptr_t)RenderSet_Update_0013(
                        gSceneRegistry, (s32)(uintptr_t)companion->sector_ptr);
                    config->companion_saved = 1;
                }
            }
            player->warp_reset_flag = 0;
        }

        Camera_Update_0040((s32)(uintptr_t)gWorldState_0088);
        ActorFx_Update_0104(&gRenderState_0099);
    }

    if (pending_level != -1 && gActorState_0076 != pending_level) {
        Vec3f warp_pos = {0.0f, 0.0f, 0.0f};
        s32 loaded_warp;
        s32 warp_valid;

        loaded_warp = LevelLoad_Update_0037((s32)(uintptr_t)gSceneRegistry, (s32)(uintptr_t)&warp_pos,
                                            pending_level, &gCoreState_0115);
        warp_valid = (loaded_warp != -1) ? 1 : 0;
        gActorState_0077 = loaded_warp;
        gAudioState_0020 = warp_valid;
        LevelLoad_Update_0026(gSceneRegistry, pending_level, warp_valid);
    }

    switch (config->mode_code) {
    case 0x8C:
        gCoreState_0117 |= 0x08;
        break;
    case 0x8E:
        gCoreState_0117 |= 0x10;
        break;
    case 0x90:
        gCoreState_0117 |= 0x02;
        break;
    case 0x92:
        gCoreState_0117 |= 0x01;
        break;
    case 0x94:
        gCoreState_0117 |= 0x04;
        break;
    case 0xA0:
        gCoreState_0117 |= 0x20;
        break;
    default:
        break;
    }

    config->force_cleanup_flag = SwarmAi_Update_0082();
    config->events_enabled = 1;
    config->pending_level = -1;
    config->dispatch_done = 1;
    return -1;
}

void CoreCmd_Update_0011(void) {
    void *config_raw = gEngineConfig;
    CoreCmdEngineConfig *config = config_raw;
    void *world_raw = gWorldState_0097;
    const s32 *world_mode = world_raw;
    s32 pending_actor_b = config->pending_actor_b;
    s32 pending_actor_a = config->pending_actor_a;

    if (*world_mode != CORE_CMD_WORLD_ACTIVE_PLAY) {
        config->warp_blocked = 1;
        config->spawn_override_active = 0;
        config->pending_actor_b = -1;
        config->pending_actor_a = -1;
        return;
    }

    if (config->warp_blocked == 0 && pending_actor_b != -1 && pending_actor_a != -1 &&
        config->spawn_override_active != 0) {
        s32 spawn_x = config->spawn_pos_x;
        s32 spawn_y = config->spawn_pos_y;
        s32 spawn_z = config->spawn_pos_z;
        f32 spawn_yaw = config->spawn_yaw;
        s32 spawn_sector_idx = config->spawn_sector_idx;
        void *scene_raw = gSceneRegistry;
        CoreCmdSceneRegistry *scene = scene_raw;
        void *player_slot_raw = gAnimState_0048;
        const u32 *player_slot = player_slot_raw;
        CoreCmdPlayerActor *player;

        config->warp_blocked = 1;
        if (gActorState_0076 != pending_actor_a) {
            LevelLoad_Update_0026(gSceneRegistry, pending_actor_a, 1);
        }
        gActorState_0077 = pending_actor_b;

        if (CoreCmd_IsSpecialOverrideMode(config->mode_code) != 0) {
            scene->fade_index = 1;
            scene->fade_mode = 1;
            scene->fade_timer = 15.0f;
        } else {
            scene->fade_index = 0;
            scene->fade_mode = 0;
            scene->fade_timer = 0.0f;
        }

        player = (CoreCmdPlayerActor *)(uintptr_t)(*player_slot);
        if (player != NULL) {
            CoreCmdPlayerActor *companion = player->companion;

            player->pos_x = spawn_x;
            player->pos_y = spawn_y;
            player->pos_z = spawn_z;
            player->yaw = spawn_yaw;
            player->sector_ptr = RenderSet_Update_0014(gSceneRegistry, spawn_sector_idx);
            ActorState_Update_0029(player, player);

            if (companion != NULL && config->companion_saved != 0) {
                companion->pos_x = config->companion_pos_x;
                companion->pos_y = config->companion_pos_y;
                companion->pos_z = config->companion_pos_z;
                companion->yaw = config->companion_yaw;
                companion->sector_ptr = RenderSet_Update_0014(gSceneRegistry, config->companion_sector_idx);
                config->companion_saved = 0;
                ActorState_Update_0029(companion, companion);
            }
        }

        config->spawn_override_active = 0;
        config->pending_actor_b = -1;
        config->pending_actor_a = -1;
    }
}

s32 CoreCmd_Update_0012(void) {
    void *config_raw = gEngineConfig;
    CoreCmdEngineConfig *config = config_raw;
    s32 pending_ai = config->pending_ai_cmd;

    if (pending_ai == -1) {
        return 0;
    }

    SwarmAi_Update_0068(pending_ai);
    config->pending_ai_cmd = -1;
    CoreCmd_AdvanceTimeline(config);
    return 1;
}

void CoreCmd_Update_0013(void) {
    void *tick_prev_raw = kCoreTable_0009;
    s32 *tick_prev = tick_prev_raw;
    void *tick_curr_raw = kCoreTable_0017;
    const s32 *tick_curr = tick_curr_raw;
    void *config_raw = gEngineConfig;
    CoreCmdEngineConfig *config = config_raw;

    if (*tick_prev == *tick_curr) {
        return;
    }
    *tick_prev = *tick_curr;

    if (CoreCmd_Update_0012() == 0) {
        CoreCmd_AdvanceTimeline(config);
    }

    CoreCmd_Update_0012();
    if (config->fade_out_active != 0) {
        void *timing_raw = kCameraTable_0008;
        const CoreCmdFrameTiming *timing = timing_raw;
        f32 dt = (f32)((f64)timing->frame_step * CORE_CMD_FRAME_TICK_SCALE);
        f32 next_fade = config->fade_timer - (dt + dt);

        config->fade_timer = next_fade;
        if ((f64)next_fade < -0.5) {
            config->fade_out_active = 0;
            config->fade_timer = 0.0f;
            if (SwarmContext_GetActiveMode() != 0U) {
                CoreCmd_Update_0038(1);
                CoreCmd_Update_0039();
                CoreCmd_ResetPlaybackState(config);
            }
            return;
        }
    }

    CoreCmd_Update_0012();
    if (SwarmContext_GetActiveMode() != 0U && CoreCmd_Get_0022() == 0) {
        if (gCoreState_0119 == 0) {
            if (config->range_max <= config->current_time && config->cleanup_done == 0) {
                CoreCmdVoidCallback on_cleanup;

                Hud_Update_0122(CORE_CMD_HUD_RESET_ARG);
                if (config->force_cleanup_flag != 0) {
                    CoreCmd_Update_0011();
                }
                on_cleanup = config->on_cleanup_cb;
                if (on_cleanup != NULL) {
                    config->on_cleanup_cb = NULL;
                    on_cleanup();
                }
                config->cleanup_done = 1;
            }
            if (config->duration_limit <= config->current_time && config->shutdown_done == 0) {
                CoreCmdVoidCallback on_shutdown = config->on_shutdown_cb;

                CoreCmd_ResetPlaybackState(config);
                if (on_shutdown != NULL) {
                    config->on_shutdown_cb = NULL;
                    on_shutdown();
                }
                config->shutdown_done = 1;
            }
        } else if (config->duration_limit <= config->current_time) {
            config->range_reached = 1;
        }
    }

    CoreCmd_Update_0012();
    if (config->active_mode != 0U) {
        Boot_Step_0029(CORE_CMD_BOOT_STEP_SIGNAL);
    }
}

s32 CoreCmd_Update_0014(s32 mode_code, s32 on_config_addr, void *on_finish_ptr) {
    void *config_raw = gEngineConfig;
    CoreCmdEngineConfig *config = config_raw;
    CoreCmdConfigCallback on_config = (CoreCmdConfigCallback)(uintptr_t)(u32)on_config_addr;
    CoreCmdVoidCallback on_finish = on_finish_ptr;
    s32 result = (s32)(uintptr_t)SwarmAi_Update_0080(mode_code);

    if (config->mode_code == mode_code) {
        config->pending_on_config_cb = on_config;
        config->pending_on_finish_cb = on_finish_ptr;
    } else {
        if (on_config != NULL) {
            on_config(config);
        }
        if (on_finish != NULL) {
            on_finish();
        }
    }
    return result;
}

void CoreCmd_Update_0015(void) {
    if (SwarmContext_GetActiveMode() != 0U) {
        void *config_raw = gEngineConfig;
        CoreCmdEngineConfig *config = config_raw;

        CoreCmd_Update_0038(1);
        CoreCmd_Update_0039();
        CoreCmd_ResetPlaybackState(config);
    }
}

void CoreCmd_Update_0016(void) {
    if (SwarmContext_GetActiveMode() != 0U && CoreCmd_Stub_0017() != 0) {
        void *config_raw = gEngineConfig;
        CoreCmdEngineConfig *config = config_raw;

        if (config->fade_out_active == 0) {
            config->fade_out_active = 1;
            config->fade_timer = 1.0f;
        }
    }
}
