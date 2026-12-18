#ifndef CORE_MISSION_LAUNCH_CLOCK_TICK_H
#define CORE_MISSION_LAUNCH_CLOCK_TICK_H

#include "common.h"

/* N64 RDP 64-bit display list command packet. */
typedef struct CoreRdpCommand {
    u32 w0;
    u32 w1;
} CoreRdpCommand;

STATIC_ASSERT(sizeof(CoreRdpCommand) == 0x08U, "CoreRdpCommand size mismatch");

/* Render target descriptor holding the active color framebuffer address. */
typedef struct CoreRenderTargetState {
    u32 pad_00[0x44]; /* 0x00: unreferenced padding */
    u32 color_image_addr;
} CoreRenderTargetState;

STATIC_ASSERT(offsetof(CoreRenderTargetState, color_image_addr) == 0x110U,
              "CoreRenderTargetState color_image_addr offset mismatch");

/* Mission/level launch parameters passed to CoreCmd_Update_0112. */
typedef struct CoreMissionLaunchParams {
    s32 level_id;
    s32 mode_flag;
    s32 player_mode;
    s32 carryover_count; /* 0x0C: player carryover byte (0..3) */
    s32 carryover_flags; /* 0x10: player carryover bitmask (0..31) */
} CoreMissionLaunchParams;

STATIC_ASSERT(sizeof(CoreMissionLaunchParams) == 0x14U, "CoreMissionLaunchParams size mismatch");

/* Single 20-byte scene lookup entry populated by LevelLoad_Update_0031. */
typedef struct CoreSceneLoadEntry {
    u32 words[5];
} CoreSceneLoadEntry;

STATIC_ASSERT(sizeof(CoreSceneLoadEntry) == 0x14U, "CoreSceneLoadEntry size mismatch");

/* Session configuration state initialized during mission launch. */
typedef struct CoreSessionConfigState {
    u32 pad_00[2]; /* 0x00: unreferenced padding */
    s32 mode_word; /* 0x08: session mode word (0x10 or 0x20) */
    u8 pad_0c[0x0D]; /* 0x0C: unreferenced padding */
    u8 multiplayer_mode; /* 0x19: 0=single-player, 1=multiplayer, 2=co-op */
    u8 player_count; /* 0x1A: configured player count */
    u8 pad_1b[0x57]; /* 0x1B: unreferenced padding */
    u8 primary_character_id; /* 0x72: primary slot character variant */
} CoreSessionConfigState;

STATIC_ASSERT(offsetof(CoreSessionConfigState, mode_word) == 0x08U,
              "CoreSessionConfigState mode_word offset mismatch");
STATIC_ASSERT(offsetof(CoreSessionConfigState, multiplayer_mode) == 0x19U,
              "CoreSessionConfigState multiplayer_mode offset mismatch");
STATIC_ASSERT(offsetof(CoreSessionConfigState, player_count) == 0x1AU,
              "CoreSessionConfigState player_count offset mismatch");
STATIC_ASSERT(offsetof(CoreSessionConfigState, primary_character_id) == 0x72U,
              "CoreSessionConfigState primary_character_id offset mismatch");

/* Mission elapsed/countdown clock and active launch parameter snapshot. */
typedef struct CoreMissionClockState {
    f32 ticks;
    f32 seconds;
    f32 minutes;
    f32 hours;
    u32 pad_10[0x11]; /* 0x10: unreferenced padding */
    s32 mission_reset_flag; /* 0x54: cleared to 0 on mission launch and reset */
    u32 pad_58; /* 0x58: unreferenced padding */
    s32 countdown_active;
    f32 countdown_timer;
    u32 pad_64[5]; /* 0x64: unreferenced padding */
    s32 launch_level_id;
    s32 launch_mode_flag;
    s32 launch_player_mode;
    s32 launch_carryover_count; /* 0x84: launched player carryover count */
    s32 launch_carryover_flags; /* 0x88: launched player carryover bitmask */
    s32 launch_active;
} CoreMissionClockState;

STATIC_ASSERT(offsetof(CoreMissionClockState, mission_reset_flag) == 0x54U,
              "CoreMissionClockState mission_reset_flag offset mismatch");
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
    u8 pad_00[0x1D580]; /* 0x00: unreferenced padding */
    s32 next_state_id; /* 0x1D580: pending target world state index */
    u8 pad_1d584; /* 0x1D584: unreferenced padding */
    u8 fade_state; /* 0x1D585: 0=idle, 1=fade in, 2=fade out */
    u8 pad_1d586[0x1A]; /* 0x1D586: unreferenced padding */
    s32 scene_fx_id;
    s32 mission_launch_flag; /* 0x1D5A4: set to 1 on mission launch */
} CoreWorldLaunchContext;

STATIC_ASSERT(offsetof(CoreWorldLaunchContext, next_state_id) == 0x1D580U,
              "CoreWorldLaunchContext next_state_id offset mismatch");
STATIC_ASSERT(offsetof(CoreWorldLaunchContext, fade_state) == 0x1D585U,
              "CoreWorldLaunchContext fade_state offset mismatch");
STATIC_ASSERT(offsetof(CoreWorldLaunchContext, scene_fx_id) == 0x1D5A0U,
              "CoreWorldLaunchContext scene_fx_id offset mismatch");
STATIC_ASSERT(offsetof(CoreWorldLaunchContext, mission_launch_flag) == 0x1D5A4U,
              "CoreWorldLaunchContext mission_launch_flag offset mismatch");

/* Frame timing table exposing the per-tick delta step. */
typedef struct CoreFrameTimingTable {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;
} CoreFrameTimingTable;

STATIC_ASSERT(offsetof(CoreFrameTimingTable, frame_step) == 0x04U,
              "CoreFrameTimingTable frame_step offset mismatch");

#endif /* CORE_MISSION_LAUNCH_CLOCK_TICK_H */
