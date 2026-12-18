#ifndef CORE_FRAME_LOOP_ZCLEAR_THREADS_H
#define CORE_FRAME_LOOP_ZCLEAR_THREADS_H

#include "common.h"

/* Opaque target struct used when returning integer values through void * API slots. */
typedef struct CoreCmdOpaqueHandle {
    u32 pad_00; /* 0x00: unreferenced padding */
} CoreCmdOpaqueHandle;

/* N64 RDP 64-bit display list command packet. */
typedef struct CoreCmdRdpCommand {
    u32 w0;
    u32 w1;
} CoreCmdRdpCommand;

STATIC_ASSERT(sizeof(CoreCmdRdpCommand) == 0x08U, "CoreCmdRdpCommand size mismatch");

/* Per-frame render context and display-list tracking descriptor. */
typedef struct CoreCmdRenderFrameContext {
    u8 pad_00[0xF0]; /* 0x00: unreferenced padding */
    u32 mesg_payload;
    u32 pad_f4[7]; /* 0xF4: unreferenced padding */
    u32 color_image_addr;
    u32 dl_start;
    s32 aux_buffer_addr; /* 0x118: auxiliary buffer address */
    s32 dl_size;
    u32 pad_120; /* 0x120: unreferenced padding */
    s32 frame_ticks;
    u32 pad_128[4]; /* 0x128: unreferenced padding */
} CoreCmdRenderFrameContext;

STATIC_ASSERT(sizeof(CoreCmdRenderFrameContext) == 0x138U, "CoreCmdRenderFrameContext size mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, mesg_payload) == 0x0F0U,
              "CoreCmdRenderFrameContext mesg_payload offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, color_image_addr) == 0x110U,
              "CoreCmdRenderFrameContext color_image_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, dl_start) == 0x114U,
              "CoreCmdRenderFrameContext dl_start offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, aux_buffer_addr) == 0x118U,
              "CoreCmdRenderFrameContext aux_buffer_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, dl_size) == 0x11CU,
              "CoreCmdRenderFrameContext dl_size offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdRenderFrameContext, frame_ticks) == 0x124U,
              "CoreCmdRenderFrameContext frame_ticks offset mismatch");

/* World execution state passed across main loop, render, and menu dispatch. */
typedef struct CoreCmdWorldState {
    CoreCmdRenderFrameContext render_frames[3];
    u32 active_render_frame_addr;
    u8 pad_3ac[0x12920 - 0x3AC]; /* 0x3AC: unreferenced padding */
    s32 text_overlay_slots[6]; /* 0x12920: 6-entry array reset to 0xFF during text overlay draw */
    u8 pad_12938[0x1C138 - 0x12938]; /* 0x12938: unreferenced padding */
    u8 camera_state[0x1C6CC - 0x1C138]; /* 0x1C138: camera state block passed to Camera_Update_0004 */
    u8 mission_script_state[0x1D574 - 0x1C6CC]; /* 0x1C6CC: mission script state block passed to MissionScript_Get_0031 */
    f32 elapsed_time;
    u32 pad_1d578; /* 0x1D578: unreferenced padding */
    s32 state_id;
    s32 next_state_id;
    u8 pad_1d584; /* 0x1D584: unreferenced padding */
    u8 fade_state; /* 0x1D585: 0=idle, 1=fade in, 2=fade out */
    u8 pad_1d586[2]; /* 0x1D586: unreferenced padding */
    f32 fade_alpha;
    s32 worker_boot_pending; /* 0x1D58C: cleared to 0 after starting worker thread */
    u32 pad_1d590[2]; /* 0x1D590: unreferenced padding */
    s32 clock_pause; /* 0x1D598: nonzero when script active / pauses mission clock tick */
    s32 script_substate; /* 0x1D59C: cleared to 0 in default world states */
} CoreCmdWorldState;

STATIC_ASSERT(offsetof(CoreCmdWorldState, active_render_frame_addr) == 0x3A8U,
              "CoreCmdWorldState active_render_frame_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, text_overlay_slots) == 0x12920U,
              "CoreCmdWorldState text_overlay_slots offset mismatch");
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
STATIC_ASSERT(offsetof(CoreCmdWorldState, fade_state) == 0x1D585U,
              "CoreCmdWorldState fade_state offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, fade_alpha) == 0x1D588U,
              "CoreCmdWorldState fade_alpha offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, worker_boot_pending) == 0x1D58CU,
              "CoreCmdWorldState worker_boot_pending offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, clock_pause) == 0x1D598U,
              "CoreCmdWorldState clock_pause offset mismatch");
STATIC_ASSERT(offsetof(CoreCmdWorldState, script_substate) == 0x1D59CU,
              "CoreCmdWorldState script_substate offset mismatch");

typedef void (*CoreCmdStateHandler)(void *world_ptr);

/* Entry in the world state handler table. */
typedef struct CoreCmdStateDesc {
    u32 update_fn_addr;
    u32 pad_04; /* 0x04: unreferenced padding */
    u32 pad_08; /* 0x08: unreferenced padding */
} CoreCmdStateDesc;

STATIC_ASSERT(sizeof(CoreCmdStateDesc) == 0x0CU, "CoreCmdStateDesc size mismatch");

/* Mission clock, countdown timer, and tracked item-ID slots. */
typedef struct CoreCmdClockState {
    f32 ticks;
    f32 seconds;
    f32 minutes;
    f32 hours;
    u32 pad_10[19]; /* 0x10: unreferenced padding */
    s32 countdown_active;
    f32 countdown_timer;
    s32 item_count;
    s32 items[4]; /* 0x68: active item IDs (0..2); items[3] at 0x74 cleared in CoreCmd_Update_0104 */
    u32 pad_78[5]; /* 0x78: unreferenced padding */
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
    s32 mode_x; /* 0x00: text overlay X display mode */
    s32 mode_y; /* 0x04: text overlay Y display mode */
} CoreCmdAudioState;

/* Frame timing block holding per-frame delta step at offset 0x04. */
typedef struct CoreCmdFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;
} CoreCmdFrameTiming;

STATIC_ASSERT(offsetof(CoreCmdFrameTiming, frame_step) == 0x04U,
              "CoreCmdFrameTiming frame_step offset mismatch");

#endif /* CORE_FRAME_LOOP_ZCLEAR_THREADS_H */
