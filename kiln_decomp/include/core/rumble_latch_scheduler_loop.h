#ifndef CORE_RUMBLE_LATCH_SCHEDULER_LOOP_H
#define CORE_RUMBLE_LATCH_SCHEDULER_LOOP_H

#include "common.h"

#define CORE_OVERLAY_TEXT_PTR_ADDR   0x0042FDA4U
#define CORE_CREDITS_LINES_PTR_ADDR  0x0043041CU

/* Controller entry block (0x218 bytes per port) exposing the status flags field. */
typedef struct CoreControllerEntry {
    u8 pad_00[0xC4]; /* 0x00: unreferenced padding */
    u16 flags;
    u8 pad_c6[0x152]; /* 0xC6: unreferenced padding */
} CoreControllerEntry;

STATIC_ASSERT(sizeof(CoreControllerEntry) == 0x218U, "CoreControllerEntry size mismatch");
STATIC_ASSERT(offsetof(CoreControllerEntry, flags) == 0xC4U, "CoreControllerEntry flags offset mismatch");

/* Strided view over the per-port flags array (0x218 bytes per port). */
typedef struct CorePortFlagsSlot {
    u16 flags;
    u8 pad_02[0x216]; /* 0x02: unreferenced padding */
} CorePortFlagsSlot;

STATIC_ASSERT(sizeof(CorePortFlagsSlot) == 0x218U, "CorePortFlagsSlot size mismatch");

/* N64 RDP 64-bit display list command packet. */
typedef struct CoreRdpCommand {
    u32 w0;
    u32 w1;
} CoreRdpCommand;

STATIC_ASSERT(sizeof(CoreRdpCommand) == 0x08U, "CoreRdpCommand size mismatch");

/* N64 RSP Vp_t viewport transform descriptor (16 bytes). */
typedef struct CoreViewport {
    s16 vscale[4];
    s16 vtrans[4];
} CoreViewport;

STATIC_ASSERT(sizeof(CoreViewport) == 0x10U, "CoreViewport size mismatch");

/* Fixed-point 4x4 RSP matrix buffer (64 bytes). */
typedef struct CoreFixedMtx {
    u32 int_part[8];
    u32 frac_part[8];
} CoreFixedMtx;

STATIC_ASSERT(sizeof(CoreFixedMtx) == 0x40U, "CoreFixedMtx size mismatch");

/* Active render target and display-list buffer descriptor. */
typedef struct CoreRenderTargetDesc {
    u32 pad_00[0x44]; /* 0x00: unreferenced padding */
    u32 color_image_addr;
    u32 dl_buffer_addr;
    u32 aux_buffer_addr;
    u32 dl_buffer_size;
} CoreRenderTargetDesc;

STATIC_ASSERT(offsetof(CoreRenderTargetDesc, color_image_addr) == 0x110U,
              "CoreRenderTargetDesc color_image_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreRenderTargetDesc, dl_buffer_addr) == 0x114U,
              "CoreRenderTargetDesc dl_buffer_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreRenderTargetDesc, aux_buffer_addr) == 0x118U,
              "CoreRenderTargetDesc aux_buffer_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreRenderTargetDesc, dl_buffer_size) == 0x11CU,
              "CoreRenderTargetDesc dl_buffer_size offset mismatch");

/* Scheduler graphics task descriptor (OSScTask-compatible layout). */
typedef struct CoreScTask {
    u32 next_addr;
    u32 pad_04; /* 0x04: unreferenced padding */
    u32 state;
    u32 flags;
    u32 type;
    u32 task_flags;
    u32 ucode_boot;
    u32 ucode_boot_size;
    u32 ucode;
    u32 ucode_size;
    u32 ucode_data;
    u32 ucode_data_size;
    u32 dram_stack;
    u32 dram_stack_size;
    u32 output_buff;
    u32 output_buff_size;
    u32 data_ptr;
    u32 data_size;
    u32 yield_data_ptr;
    u32 yield_data_size;
    u32 msg_queue_addr;
    u32 msg_addr;
} CoreScTask;

STATIC_ASSERT(offsetof(CoreScTask, state) == 0x08U, "CoreScTask state offset mismatch");
STATIC_ASSERT(offsetof(CoreScTask, flags) == 0x0CU, "CoreScTask flags offset mismatch");
STATIC_ASSERT(offsetof(CoreScTask, type) == 0x10U, "CoreScTask type offset mismatch");
STATIC_ASSERT(offsetof(CoreScTask, ucode_boot) == 0x18U, "CoreScTask ucode_boot offset mismatch");
STATIC_ASSERT(offsetof(CoreScTask, data_ptr) == 0x40U, "CoreScTask data_ptr offset mismatch");
STATIC_ASSERT(offsetof(CoreScTask, msg_queue_addr) == 0x50U, "CoreScTask msg_queue_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreScTask, msg_addr) == 0x54U, "CoreScTask msg_addr offset mismatch");

/* Per-frame graphics task ring slot (0x138 bytes). */
typedef struct CoreFrameTask {
    u8 pad_00[0x20]; /* 0x00: unreferenced padding */
    CoreScTask sc_task;
    u8 pad_78[0x78]; /* 0x78: unreferenced padding */
    s16 msg_type;
    u8 pad_f2[0x1E]; /* 0xF2: unreferenced padding */
    u32 framebuffer_addr;
    u32 dl_buffer_addr;
    u32 aux_buffer_addr;
    u32 dl_buffer_size;
    u32 pad_120[2]; /* 0x120: unreferenced padding */
    u32 prev_addr;
    u32 next_addr;
    u32 pad_130[2]; /* 0x130: unreferenced padding */
} CoreFrameTask;

STATIC_ASSERT(sizeof(CoreFrameTask) == 0x138U, "CoreFrameTask size mismatch");
STATIC_ASSERT(offsetof(CoreFrameTask, sc_task) == 0x20U, "CoreFrameTask sc_task offset mismatch");
STATIC_ASSERT(offsetof(CoreFrameTask, msg_type) == 0xF0U, "CoreFrameTask msg_type offset mismatch");
STATIC_ASSERT(offsetof(CoreFrameTask, framebuffer_addr) == 0x110U,
              "CoreFrameTask framebuffer_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreFrameTask, dl_buffer_addr) == 0x114U,
              "CoreFrameTask dl_buffer_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreFrameTask, aux_buffer_addr) == 0x118U,
              "CoreFrameTask aux_buffer_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreFrameTask, dl_buffer_size) == 0x11CU,
              "CoreFrameTask dl_buffer_size offset mismatch");
STATIC_ASSERT(offsetof(CoreFrameTask, prev_addr) == 0x128U, "CoreFrameTask prev_addr offset mismatch");
STATIC_ASSERT(offsetof(CoreFrameTask, next_addr) == 0x12CU, "CoreFrameTask next_addr offset mismatch");

/* Top-level engine world and frame scheduler state block. */
typedef struct CoreWorldState {
    CoreFrameTask frame_tasks[3];
    u32 active_task_addr;
    s32 scene_script_id;
    u8 pad_3b0[0x12880U - 0x3B0U]; /* 0x3B0: unreferenced padding */
    u8 glyph_mapper[0x1C100U - 0x12880U]; /* 0x12880: mapper state passed to LevelLoad_Update_0068 */
    u8 glyph_pool[0x38]; /* 0x1C100: pool state passed to LevelLoad_Update_0061/0059 */
    u8 camera_script_state[0x1D550U - 0x1C138U]; /* 0x1C138: camera script state passed to CameraScript_Update_0024/0023 */
    u8 light_state[0x24]; /* 0x1D550: scene lighting state passed to LevelLoad_Update_0051 */
    f32 logo_angle;
    s32 prev_state_id; /* 0x1D578: previous world state index (-1 on init) */
    s32 state_id; /* 0x1D57C: active world state index */
    s32 pad_1d580; /* 0x1D580: unreferenced padding */
    u8 fade_fast;
    u8 fade_state;
    u16 pad_1d586; /* 0x1D586: unreferenced padding */
    f32 fade_alpha;
    s32 worker_boot_pending; /* 0x1D58C: set to 1 on world init (cleared when worker thread starts) */
    s32 init_clear_flag; /* 0x1D590: cleared to 0 on world init */
    s32 transition_locked; /* 0x1D594: nonzero suppresses state transitions (set on PRE_NMI) */
    s32 clock_pause; /* 0x1D598: cleared to 0 on world init */
    s32 script_substate; /* 0x1D59C: cleared to 0 on world init */
} CoreWorldState;

STATIC_ASSERT(offsetof(CoreWorldState, active_task_addr) == 0x3A8U, "CoreWorldState active_task_addr mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, scene_script_id) == 0x3ACU, "CoreWorldState scene_script_id mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, glyph_mapper) == 0x12880U, "CoreWorldState glyph_mapper mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, glyph_pool) == 0x1C100U, "CoreWorldState glyph_pool mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, camera_script_state) == 0x1C138U, "CoreWorldState camera_script_state mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, light_state) == 0x1D550U, "CoreWorldState light_state mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, logo_angle) == 0x1D574U, "CoreWorldState logo_angle mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, prev_state_id) == 0x1D578U, "CoreWorldState prev_state_id mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, state_id) == 0x1D57CU, "CoreWorldState state_id mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, fade_fast) == 0x1D584U, "CoreWorldState fade_fast mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, fade_state) == 0x1D585U, "CoreWorldState fade_state mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, fade_alpha) == 0x1D588U, "CoreWorldState fade_alpha mismatch");
STATIC_ASSERT(offsetof(CoreWorldState, transition_locked) == 0x1D594U, "CoreWorldState transition_locked mismatch");

/* Mission clock state fields reset during frame scheduler initialization. */
typedef struct CoreClockState {
    u8 pad_00[0x54]; /* 0x00: unreferenced padding */
    s32 mission_reset_flag; /* 0x54: cleared to 0 on scheduler init */
    s32 schedule_reset_flag; /* 0x58: cleared to 0 on scheduler init */
} CoreClockState;

STATIC_ASSERT(offsetof(CoreClockState, mission_reset_flag) == 0x54U, "CoreClockState mission_reset_flag mismatch");
STATIC_ASSERT(offsetof(CoreClockState, schedule_reset_flag) == 0x58U, "CoreClockState schedule_reset_flag mismatch");

/* Display refresh rate and timing state block. */
typedef struct CoreTimingConfig {
    s32 displayed_fb_addr; /* 0x00: currently displayed framebuffer address (cleared on VI init) */
    f32 frame_rate;
} CoreTimingConfig;

STATIC_ASSERT(offsetof(CoreTimingConfig, frame_rate) == 0x04U, "CoreTimingConfig frame_rate mismatch");

/* Frame timing table exposing the per-tick delta step. */
typedef struct CoreFrameTimingTable {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;
} CoreFrameTimingTable;

STATIC_ASSERT(offsetof(CoreFrameTimingTable, frame_step) == 0x04U, "CoreFrameTimingTable frame_step mismatch");

/* Overlay pointer slot holding a 32-bit target address. */
typedef struct CoreOverlayPtrSlot {
    u32 addr;
} CoreOverlayPtrSlot;

/* Opaque byte-addressable view used for integer-to-pointer conversion. */
typedef struct CoreByteView {
    u8 byte;
} CoreByteView;

/* Null-terminated table of 32-bit string addresses in overlay memory. */
typedef struct CoreOverlayLineTable {
    u32 lines[1];
} CoreOverlayLineTable;

#endif /* CORE_RUMBLE_LATCH_SCHEDULER_LOOP_H */
