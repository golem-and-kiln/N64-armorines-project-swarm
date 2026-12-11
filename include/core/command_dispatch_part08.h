#ifndef COMMAND_DISPATCH_PART08_H
#define COMMAND_DISPATCH_PART08_H

#include "common.h"

/* N64 RDP 64-bit display list command packet. */
typedef struct CoreRdpCommand {
    u32 w0;
    u32 w1;
} CoreRdpCommand;

STATIC_ASSERT(sizeof(CoreRdpCommand) == 0x08U, "CoreRdpCommand size mismatch");

/* Render target descriptor holding the active color framebuffer address. */
typedef struct CoreRenderTargetState {
    u32 reserved_00[0x44]; /* TODO */
    u32 color_image_addr;
} CoreRenderTargetState;

STATIC_ASSERT(offsetof(CoreRenderTargetState, color_image_addr) == 0x110U,
              "CoreRenderTargetState color_image_addr offset mismatch");

/* Mission/level launch parameters passed to CoreCmd_Update_0112. */
typedef struct CoreMissionLaunchParams {
    s32 level_id;
    s32 mode_flag;
    s32 player_mode;
    s32 slot_0c; /* TODO */
    s32 slot_10; /* TODO */
} CoreMissionLaunchParams;

STATIC_ASSERT(sizeof(CoreMissionLaunchParams) == 0x14U, "CoreMissionLaunchParams size mismatch");

/* Single 20-byte scene lookup entry populated by LevelLoad_Update_0031. */
typedef struct CoreSceneLoadEntry {
    u32 words[5];
} CoreSceneLoadEntry;

STATIC_ASSERT(sizeof(CoreSceneLoadEntry) == 0x14U, "CoreSceneLoadEntry size mismatch");

/* Session configuration state initialized during mission launch. */
typedef struct CoreSessionConfigState {
    u32 reserved_00[2]; /* TODO */
    s32 slot_08; /* TODO */
    u8 reserved_0c[0x0D]; /* TODO */
    u8 slot_19; /* TODO */
    u8 slot_1a; /* TODO */
    u8 reserved_1b[0x57]; /* TODO */
    u8 slot_72; /* TODO */
} CoreSessionConfigState;

STATIC_ASSERT(offsetof(CoreSessionConfigState, slot_08) == 0x08U,
              "CoreSessionConfigState slot_08 offset mismatch");
STATIC_ASSERT(offsetof(CoreSessionConfigState, slot_19) == 0x19U,
              "CoreSessionConfigState slot_19 offset mismatch");
STATIC_ASSERT(offsetof(CoreSessionConfigState, slot_1a) == 0x1AU,
              "CoreSessionConfigState slot_1a offset mismatch");
STATIC_ASSERT(offsetof(CoreSessionConfigState, slot_72) == 0x72U,
              "CoreSessionConfigState slot_72 offset mismatch");

/* Mission elapsed/countdown clock and active launch parameter snapshot. */
typedef struct CoreMissionClockState {
    f32 ticks;
    f32 seconds;
    f32 minutes;
    f32 hours;
    u32 reserved_10[0x11]; /* TODO */
    s32 slot_54; /* TODO */
    u32 reserved_58; /* TODO */
    s32 countdown_active;
    f32 countdown_timer;
    u32 reserved_64[5]; /* TODO */
    s32 launch_level_id;
    s32 launch_mode_flag;
    s32 launch_player_mode;
    s32 launch_slot_0c; /* TODO */
    s32 launch_slot_10; /* TODO */
    s32 launch_active;
} CoreMissionClockState;

STATIC_ASSERT(offsetof(CoreMissionClockState, slot_54) == 0x54U,
              "CoreMissionClockState slot_54 offset mismatch");
STATIC_ASSERT(offsetof(CoreMissionClockState, countdown_active) == 0x5CU,
              "CoreMissionClockState countdown_active offset mismatch");
STATIC_ASSERT(offsetof(CoreMissionClockState, countdown_timer) == 0x60U,
              "CoreMissionClockState countdown_timer offset mismatch");
STATIC_ASSERT(offsetof(CoreMissionClockState, launch_level_id) == 0x78U,
              "CoreMissionClockState launch_level_id offset mismatch");
STATIC_ASSERT(offsetof(CoreMissionClockState, launch_active) == 0x8CU,
              "CoreMissionClockState launch_active offset mismatch");

/* World context fields updated when staging a mission load. */
typedef struct CoreWorldLaunchContext {
    u8 reserved_00[0x1D580]; /* TODO */
    s32 slot_1d580; /* TODO */
    u8 reserved_1d584; /* TODO */
    u8 slot_1d585; /* TODO */
    u8 reserved_1d586[0x1A]; /* TODO */
    s32 scene_fx_id;
    s32 slot_1d5a4; /* TODO */
} CoreWorldLaunchContext;

STATIC_ASSERT(offsetof(CoreWorldLaunchContext, slot_1d580) == 0x1D580U,
              "CoreWorldLaunchContext slot_1d580 offset mismatch");
STATIC_ASSERT(offsetof(CoreWorldLaunchContext, slot_1d585) == 0x1D585U,
              "CoreWorldLaunchContext slot_1d585 offset mismatch");
STATIC_ASSERT(offsetof(CoreWorldLaunchContext, scene_fx_id) == 0x1D5A0U,
              "CoreWorldLaunchContext scene_fx_id offset mismatch");
STATIC_ASSERT(offsetof(CoreWorldLaunchContext, slot_1d5a4) == 0x1D5A4U,
              "CoreWorldLaunchContext slot_1d5a4 offset mismatch");

/* Frame timing table exposing the per-tick delta step. */
typedef struct CoreFrameTimingTable {
    u32 reserved_00; /* TODO */
    f32 frame_step;
} CoreFrameTimingTable;

STATIC_ASSERT(offsetof(CoreFrameTimingTable, frame_step) == 0x04U,
              "CoreFrameTimingTable frame_step offset mismatch");

#endif /* COMMAND_DISPATCH_PART08_H */
