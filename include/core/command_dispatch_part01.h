#ifndef COMMAND_DISPATCH_PART01_H
#define COMMAND_DISPATCH_PART01_H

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
    u32 reserved_00; /* TODO */
    f32 frame_step;
} CoreCmdFrameTiming;

STATIC_ASSERT(offsetof(CoreCmdFrameTiming, frame_step) == 0x04U, "frame_step offset mismatch");

/* Surface effect descriptor entry (0x2C bytes) stored in gCoreState_0113. */
typedef struct CoreCmdSurfaceDesc {
    s16 texture_id;
    u8 reserved_02[0x2AU]; /* TODO */
} CoreCmdSurfaceDesc;

STATIC_ASSERT(sizeof(CoreCmdSurfaceDesc) == 0x2CU, "CoreCmdSurfaceDesc size mismatch");

/* Active surface/weather effect node managed by CoreCmd_Update_0001..0008. */
typedef struct CoreCmdEffectNode {
    struct CoreCmdEffectNode *prev;
    struct CoreCmdEffectNode *next;
    u32 reserved_08; /* TODO */
    CoreCmdSurfaceDesc *desc;
    u16 mask_bit;
    u16 reserved_12; /* TODO */
    u32 anim_slot[2]; /* TODO */
    f32 tex_u; /* TODO */
    f32 tex_v; /* TODO */
    u8 reserved_24[0x1E4U]; /* TODO */
    f32 alpha_timer; /* TODO */
    f32 phase; /* TODO */
    f32 sort_depth;
    f32 slot_214; /* TODO */
    f32 slot_218; /* TODO */
    f32 slot_21c; /* TODO */
    f32 slot_220; /* TODO */
} CoreCmdEffectNode;

/* Effect list manager containing free/active intrusive lists and active bitmask. */
typedef struct CoreCmdEffectManager {
    u8 reserved_00[0x8A0U]; /* TODO */
    SwarmListHeader free_list;
    SwarmListHeader active_list;
    u16 active_mask;
} CoreCmdEffectManager;

STATIC_ASSERT(offsetof(CoreCmdEffectManager, free_list) == 0x8A0U, "free_list offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectManager, active_list) == 0x8B4U, "active_list offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectManager, active_mask) == 0x8C8U, "active_mask offset mismatch");

/* Sector/surface descriptor returned by RenderSet_Update_0012. */
typedef struct CoreCmdRenderSector {
    u32 reserved_00[8]; /* TODO */
    f32 surface_y;
    u32 reserved_24[8]; /* TODO */
    u32 flags_44; /* TODO */
    u8 reserved_48[0x0EU]; /* TODO */
    u16 active_mask;
} CoreCmdRenderSector;

STATIC_ASSERT(offsetof(CoreCmdRenderSector, surface_y) == 0x20U, "surface_y offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderSector, flags_44) == 0x44U, "flags_44 offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderSector, active_mask) == 0x56U, "active_mask offset mismatch");

/* Camera/player view context passed into CoreCmd_Update_0001 and CoreCmd_Update_0002. */
typedef struct CoreCmdPlayerContext {
    u8 reserved_00[0x38U]; /* TODO */
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 reserved_44[0x14U]; /* TODO */
    void *sector_handle;
    u8 reserved_5c[0xC0U]; /* TODO */
    f32 split_depth;
} CoreCmdPlayerContext;

/* Player/companion actor transform and sector attachment at gAnimState_0048. */
typedef struct CoreCmdPlayerActor {
    u32 reserved_00; /* TODO */
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    void *sector_ptr;
    u32 reserved_14[0x12U]; /* TODO */
    f32 yaw;
    u8 reserved_60[0x4D0U]; /* TODO */
    s32 slot_530; /* TODO */
    u8 reserved_534[0x7DCU]; /* TODO */
    struct CoreCmdPlayerActor *companion;
} CoreCmdPlayerActor;

/* Scene registry fields patched when entering special level modes. */
typedef struct CoreCmdSceneRegistry {
    u8 reserved_00[0x123E4U]; /* TODO */
    s32 override_flag_a; /* TODO */
    s32 override_flag_b; /* TODO */
    f32 override_scale; /* TODO */
} CoreCmdSceneRegistry;

STATIC_ASSERT(offsetof(CoreCmdSceneRegistry, override_flag_a) == 0x123E4U, "override_flag_a offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdSceneRegistry, override_flag_b) == 0x123E8U, "override_flag_b offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdSceneRegistry, override_scale) == 0x123ECU, "override_scale offset mismatch");

/* Full engine command/cutscene/warp configuration block at gEngineConfig. */
typedef struct CoreCmdEngineConfig {
    void *alloc_block;
    void *track_table;
    u32 reserved_08; /* TODO */
    CoreCmdVoidCallback on_shutdown_cb;
    CoreCmdVoidCallback on_cleanup_cb;
    u32 reserved_14; /* TODO */
    u32 reserved_18; /* TODO */
    f32 current_time;
    f32 prev_time;
    u32 reserved_24; /* TODO */
    u32 reserved_28; /* TODO */
    f32 duration_limit;
    f32 range_min;
    f32 range_max;
    u32 active_mode;
    s32 range_reached;
    s32 dispatch_done;
    s32 cleanup_done;
    s32 shutdown_done;
    s32 warp_blocked;
    s32 slot_50; /* TODO */
    s32 save_player_state;
    s32 slot_58; /* TODO */
    s32 force_cleanup_flag;
    s32 fade_out_active;
    f32 fade_timer;
    u32 reserved_68[0x13U]; /* TODO */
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
    CoreCmdConfigCallback slot_fc; /* TODO */
    void *slot_100; /* TODO */
    u32 slot_104; /* TODO */
    u32 slot_108; /* TODO */
    u32 slot_10c; /* TODO */
    u32 slot_110; /* TODO */
    u32 slot_114; /* TODO */
} CoreCmdEngineConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(CoreCmdEffectNode, desc) == 0x0CU, "desc offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectNode, mask_bit) == 0x10U, "mask_bit offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectNode, anim_slot) == 0x14U, "anim_slot offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectNode, sort_depth) == 0x210U, "sort_depth offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdEffectNode, slot_220) == 0x220U, "slot_220 offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerContext, pos_x) == 0x38U, "pos_x offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerContext, sector_handle) == 0x58U, "sector_handle offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerContext, split_depth) == 0x11CU, "split_depth offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerActor, sector_ptr) == 0x10U, "sector_ptr offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerActor, yaw) == 0x5CU, "yaw offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdPlayerActor, slot_530) == 0x530U, "slot_530 offset mismatch");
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
STATIC_ASSERT(offsetof(CoreCmdEngineConfig, slot_114) == 0x114U, "slot_114 offset mismatch");
#endif

#endif /* COMMAND_DISPATCH_PART01_H */
