#ifndef COMMAND_DISPATCH_PART07_H
#define COMMAND_DISPATCH_PART07_H

#include "common.h"

/* Opaque target struct used when returning integer values through void * API slots. */
typedef struct CoreCmdOpaqueHandle {
    u32 word_00; /* TODO */
} CoreCmdOpaqueHandle;

/* N64 RDP 64-bit display list command packet. */
typedef struct CoreCmdRdpCommand {
    u32 w0;
    u32 w1;
} CoreCmdRdpCommand;

STATIC_ASSERT(sizeof(CoreCmdRdpCommand) == 0x08U, "CoreCmdRdpCommand size mismatch");

/* Per-frame render context and display-list tracking descriptor. */
typedef struct CoreCmdRenderFrameContext {
    u8 reserved_00[0xF0]; /* TODO */
    u32 mesg_payload;
    u32 reserved_f4[7]; /* TODO */
    u32 color_image_addr;
    u32 dl_start;
    s32 slot_118; /* TODO */
    s32 dl_size;
    u32 reserved_120; /* TODO */
    s32 frame_ticks;
    u32 reserved_128[4]; /* TODO */
} CoreCmdRenderFrameContext;

STATIC_ASSERT(sizeof(CoreCmdRenderFrameContext) == 0x138U, "CoreCmdRenderFrameContext size mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, mesg_payload) == 0x0F0U,
              "CoreCmdRenderFrameContext mesg_payload offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, color_image_addr) == 0x110U,
              "CoreCmdRenderFrameContext color_image_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, dl_start) == 0x114U,
              "CoreCmdRenderFrameContext dl_start offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, slot_118) == 0x118U,
              "CoreCmdRenderFrameContext slot_118 offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, dl_size) == 0x11CU,
              "CoreCmdRenderFrameContext dl_size offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, frame_ticks) == 0x124U,
              "CoreCmdRenderFrameContext frame_ticks offset mismatch");

/* World execution state passed across main loop, render, and menu dispatch. */
typedef struct CoreCmdWorldState {
    CoreCmdRenderFrameContext render_frames[3];
    u32 active_render_frame_addr;
    u8 reserved_3ac[0x12920 - 0x3AC]; /* TODO */
    s32 slot_12920[6]; /* TODO */
    u8 reserved_12938[0x1C138 - 0x12938]; /* TODO */
    u8 camera_state[0x1C6CC - 0x1C138]; /* TODO */
    u8 mission_script_state[0x1D574 - 0x1C6CC]; /* TODO */
    f32 elapsed_time;
    u32 reserved_1d578; /* TODO */
    s32 state_id;
    s32 next_state_id;
    u8 reserved_1d584; /* TODO */
    u8 slot_1d585; /* TODO */
    u8 reserved_1d586[2]; /* TODO */
    f32 fade_alpha;
    s32 slot_1d58c; /* TODO */
    u32 reserved_1d590[2]; /* TODO */
    s32 slot_1d598; /* TODO */
    s32 slot_1d59c; /* TODO */
} CoreCmdWorldState;

STATIC_ASSERT(offsetof(CoreCmdWorldState, active_render_frame_addr) == 0x3A8U,
              "CoreCmdWorldState active_render_frame_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, slot_12920) == 0x12920U,
              "CoreCmdWorldState slot_12920 offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, camera_state) == 0x1C138U,
              "CoreCmdWorldState camera_state offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, mission_script_state) == 0x1C6CCU,
              "CoreCmdWorldState mission_script_state offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, elapsed_time) == 0x1D574U,
              "CoreCmdWorldState elapsed_time offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, state_id) == 0x1D57CU,
              "CoreCmdWorldState state_id offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, next_state_id) == 0x1D580U,
              "CoreCmdWorldState next_state_id offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, slot_1d585) == 0x1D585U,
              "CoreCmdWorldState slot_1d585 offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, fade_alpha) == 0x1D588U,
              "CoreCmdWorldState fade_alpha offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, slot_1d58c) == 0x1D58CU,
              "CoreCmdWorldState slot_1d58c offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, slot_1d598) == 0x1D598U,
              "CoreCmdWorldState slot_1d598 offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, slot_1d59c) == 0x1D59CU,
              "CoreCmdWorldState slot_1d59c offset mismatch");

typedef void (*CoreCmdStateHandler)(void *world_ptr);

/* Entry in the world state handler table. */
typedef struct CoreCmdStateDesc {
    u32 update_fn_addr;
    u32 slot_04; /* TODO */
    u32 slot_08; /* TODO */
} CoreCmdStateDesc;

STATIC_ASSERT(sizeof(CoreCmdStateDesc) == 0x0CU, "CoreCmdStateDesc size mismatch");

/* Mission clock, countdown timer, and tracked item-ID slots. */
typedef struct CoreCmdClockState {
    f32 ticks;
    f32 seconds;
    f32 minutes;
    f32 hours;
    u32 reserved_10[19]; /* TODO */
    s32 countdown_active;
    f32 countdown_timer;
    s32 item_count;
    s32 items[4]; /* TODO: items[3] at 0x74 cleared in CoreCmd_Update_0104 */
    u32 reserved_78[5]; /* TODO */
    s32 launch_active;
} CoreCmdClockState;

STATIC_ASSERT(offsetof(CoreCmdClockState, countdown_active) == 0x5CU,
              "CoreCmdClockState countdown_active offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdClockState, countdown_timer) == 0x60U,
              "CoreCmdClockState countdown_timer offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdClockState, item_count) == 0x64U,
              "CoreCmdClockState item_count offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdClockState, items) == 0x68U,
              "CoreCmdClockState items offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdClockState, launch_active) == 0x8CU,
              "CoreCmdClockState launch_active offset mismatch");

/* Audio overlay flags updated during text/render setup. */
typedef struct CoreCmdAudioState {
    s32 slot_00; /* TODO */
    s32 slot_04; /* TODO */
} CoreCmdAudioState;

/* Frame timing block holding per-frame delta step at offset 0x04. */
typedef struct CoreCmdFrameTiming {
    u32 slot_00; /* TODO */
    f32 frame_step;
} CoreCmdFrameTiming;

STATIC_ASSERT(offsetof(CoreCmdFrameTiming, frame_step) == 0x04U,
              "CoreCmdFrameTiming frame_step offset mismatch");

#endif /* COMMAND_DISPATCH_PART07_H */
