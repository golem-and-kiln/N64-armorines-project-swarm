#ifndef CORE_SURFACE_EFFECT_WARP_CMD_H
#define CORE_SURFACE_EFFECT_WARP_CMD_H

#include "common.h"
#include "types/swarm_structs.h"

typedef void (*CoreCmdVoidCallback)(void);
typedef void (*CoreCmdConfigCallback)(void *config);

/* N64 RDP 64-bit display list command packet. */
typedef struct CoreCmdRdpCommand {
    u32 w0;
    u32 w1;
} CoreCmdRdpCommand;

STATIC_ASSERT(sizeof(CoreCmdRdpCommand) == 0x08U, "CoreCmdRdpCommand size mismatch");

/* Frame timing table exposing the per-tick frame step. */
typedef struct CoreCmdFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;
} CoreCmdFrameTiming;

STATIC_ASSERT(offsetof(CoreCmdFrameTiming, frame_step) == 0x04U, "frame_step offset mismatch");

/* Surface effect descriptor entry (0x2C bytes) stored in gCoreState_0113. */
typedef struct CoreCmdSurfaceDesc {
    s16 texture_id;
    u8 pad_02[0x2AU]; /* 0x02: unreferenced padding */
} CoreCmdSurfaceDesc;

STATIC_ASSERT(sizeof(CoreCmdSurfaceDesc) == 0x2CU, "CoreCmdSurfaceDesc size mismatch");

/* Active surface/weather effect node managed by CoreCmd_Update_0001..0008. */
typedef struct CoreCmdEffectNode {
    struct CoreCmdEffectNode *prev;
    struct CoreCmdEffectNode *next;
    u32 pad_08; /* 0x08: unreferenced padding */
    CoreCmdSurfaceDesc *desc;
    u16 mask_bit;
    u16 pad_12; /* 0x12: unreferenced padding */
    u32 tex_desc[2]; /* 0x14: texture ROM address and byte-size descriptor */
    f32 tex_u; /* 0x1C: current U texture scroll offset */
    f32 tex_v; /* 0x20: current V texture scroll offset */
    u8 pad_24[0x1E4U]; /* 0x24: unreferenced padding */
    f32 alpha_timer; /* 0x208: normalized fade alpha timer */
    f32 phase; /* 0x20C: animation phase accumulator */
    f32 sort_depth;
    f32 anim_speed_scale; /* 0x214: animation speed multiplier */
    f32 tex_scale; /* 0x218: texture scale multiplier */
    f32 y_offset; /* 0x21C: vertical layer height offset */
    f32 alpha_scale; /* 0x220: layer alpha scale multiplier */
} CoreCmdEffectNode;

/* Effect list manager containing free/active intrusive lists and active bitmask. */
typedef struct CoreCmdEffectManager {
    u8 pad_00[0x8A0U]; /* 0x00: unreferenced padding */
    SwarmListHeader free_list;
    SwarmListHeader active_list;
    u16 active_mask;
} CoreCmdEffectManager;

STATIC_ASSERT(offsetof(CoreCmdEffectManager, free_list) == 0x8A0U, "free_list offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectManager, active_list) == 0x8B4U, "active_list offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectManager, active_mask) == 0x8C8U, "active_mask offset mismatch");

/* Sector/surface descriptor returned by RenderSet_Update_0012. */
typedef struct CoreCmdRenderSector {
    u32 pad_00[8]; /* 0x00: unreferenced padding */
    f32 surface_y;
    u32 pad_24[8]; /* 0x24: unreferenced padding */
    u32 surface_flags; /* 0x44: sector surface feature flags (bit 0 = active) */
    u8 pad_48[0x0EU]; /* 0x48: unreferenced padding */
    u16 active_mask;
} CoreCmdRenderSector;

STATIC_ASSERT(offsetof(CoreCmdRenderSector, surface_y) == 0x20U, "surface_y offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderSector, surface_flags) == 0x44U, "surface_flags offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderSector, active_mask) == 0x56U, "active_mask offset mismatch");

/* Camera/player view context passed into CoreCmd_Update_0001 and CoreCmd_Update_0002. */
typedef struct CoreCmdPlayerContext {
    u8 pad_00[0x38U]; /* 0x00: unreferenced padding */
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_44[0x14U]; /* 0x44: unreferenced padding */
    void *sector_handle;
    u8 pad_5c[0xC0U]; /* 0x5C: unreferenced padding */
    f32 split_depth;
} CoreCmdPlayerContext;

/* Player/companion actor transform and sector attachment at gAnimState_0048. */
typedef struct CoreCmdPlayerActor {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    void *sector_ptr;
    u32 pad_14[0x12U]; /* 0x14: unreferenced padding */
    f32 yaw;
    u8 pad_60[0x4D0U]; /* 0x60: unreferenced padding */
    s32 warp_reset_flag; /* 0x530: cleared to 0 on player warp/cutscene state save */
    u8 pad_534[0x7DCU]; /* 0x534: unreferenced padding */
    struct CoreCmdPlayerActor *companion;
} CoreCmdPlayerActor;

/* Scene registry fields patched when entering special level modes. */
typedef struct CoreCmdSceneRegistry {
    u8 pad_00[0x123E4U]; /* 0x00: unreferenced padding */
    s32 fade_index; /* 0x123E4: fade entry index in kRenderTable_0003 */
    s32 fade_mode; /* 0x123E8: fade mode (1 when active) */
    f32 fade_timer; /* 0x123EC: fade timer/alpha (set to 15.0f on special cinema mode) */
} CoreCmdSceneRegistry;

STATIC_ASSERT(offsetof(CoreCmdSceneRegistry, fade_index) == 0x123E4U, "fade_index offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdSceneRegistry, fade_mode) == 0x123E8U, "fade_mode offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdSceneRegistry, fade_timer) == 0x123ECU, "fade_timer offset mismatch");

/* Full engine command/cutscene/warp configuration block at gEngineConfig. */
typedef struct CoreCmdEngineConfig {
    void *alloc_block;
    void *track_table;
    u32 reset_state_a; /* 0x08: cleared to 0 on engine config init */
    CoreCmdVoidCallback on_shutdown_cb;
    CoreCmdVoidCallback on_cleanup_cb;
    u32 reset_state_b; /* 0x14: cleared to 0 on engine config init */
    u32 anchor_actor_addr; /* 0x18: 32-bit guest pointer to optional anchor actor (cleared on init) */
    f32 current_time;
    f32 prev_time;
    u32 target_time_bits; /* 0x24: target cinema timestamp bits (cleared on init) */
    u32 timeline_min_bits; /* 0x28: minimum timeline timestamp bits (cleared on init) */
    f32 duration_limit;
    f32 range_min;
    f32 range_max;
    u32 active_mode;
    s32 range_reached;
    s32 dispatch_done;
    s32 cleanup_done;
    s32 shutdown_done;
    s32 warp_blocked;
    s32 events_enabled; /* 0x50: timed cinema event dispatch flag */
    s32 save_player_state;
    s32 cinema_pending; /* 0x58: non-zero when a queued cinema transition is armed */
    s32 force_cleanup_flag;
    s32 fade_out_active;
    f32 fade_timer;
    u32 pad_68[0x13U]; /* 0x68: unreferenced padding */
    s32 end_trigger_armed;
    s32 spawn_override_active;
    s32 pending_actor_b;
    s32 pending_actor_a;
    s32 spawn_pos_x;
    s32 spawn_pos_y;
    s32 spawn_pos_z;
    f32 spawn_yaw;
    s32 spawn_sector_idx;
    s32 companion_pos_x;
    s32 companion_pos_y;
    s32 companion_pos_z;
    f32 companion_yaw;
    s32 companion_sector_idx;
    s32 companion_saved;
    s32 pending_level;
    s32 pending_ai_cmd;
    s32 mode_code;
    CoreCmdConfigCallback pending_on_config_cb; /* 0xFC: deferred config callback when mode_code matches */
    void *pending_on_finish_cb; /* 0x100: deferred finish callback when mode_code matches */
    u32 anchor_reset_flag; /* 0x104: cleared to 0 on engine config init */
    u32 anchor_origin_x_bits; /* 0x108: cached world anchor X bits (cleared on init) */
    u32 anchor_origin_y_bits; /* 0x10C: cached world anchor Y bits (cleared on init) */
    u32 anchor_origin_z_bits; /* 0x110: cached world anchor Z bits (cleared on init) */
    u32 anchor_yaw_bits; /* 0x114: cached world anchor yaw bits (cleared on init) */
} CoreCmdEngineConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(CoreCmdEffectNode, desc) == 0x0CU, "desc offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectNode, mask_bit) == 0x10U, "mask_bit offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectNode, tex_desc) == 0x14U, "tex_desc offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectNode, sort_depth) == 0x210U, "sort_depth offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectNode, alpha_scale) == 0x220U, "alpha_scale offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerContext, pos_x) == 0x38U, "pos_x offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerContext, sector_handle) == 0x58U, "sector_handle offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerContext, split_depth) == 0x11CU, "split_depth offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerActor, sector_ptr) == 0x10U, "sector_ptr offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerActor, yaw) == 0x5CU, "yaw offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerActor, warp_reset_flag) == 0x530U, "warp_reset_flag offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerActor, companion) == 0xD10U, "companion offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineConfig, on_shutdown_cb) == 0x0CU, "on_shutdown_cb offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineConfig, on_cleanup_cb) == 0x10U, "on_cleanup_cb offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineConfig, current_time) == 0x1CU, "current_time offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineConfig, duration_limit) == 0x2CU, "duration_limit offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineConfig, active_mode) == 0x38U, "active_mode offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineConfig, fade_out_active) == 0x60U, "fade_out_active offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineConfig, end_trigger_armed) == 0xB4U, "end_trigger_armed offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineConfig, pending_level) == 0xF0U, "pending_level offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineConfig, mode_code) == 0xF8U, "mode_code offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEngineConfig, anchor_yaw_bits) == 0x114U, "anchor_yaw_bits offset mismatch");
#endif

#endif /* CORE_SURFACE_EFFECT_WARP_CMD_H */
