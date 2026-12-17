#ifndef CAMERA_SCRIPT_BITSTREAM_MANAGER_H
#define CAMERA_SCRIPT_BITSTREAM_MANAGER_H

#include "common.h"
#include "types/swarm_structs.h"

#define CAMERA_SCRIPT_ALLOC_FLAGS      0x23
#define CAMERA_SCRIPT_TEXT_POOL_COUNT  0x10
#define CAMERA_SCRIPT_TEXT_STRIDE      0x44
#define CAMERA_SCRIPT_SHAKE_POOL_COUNT 8
#define CAMERA_SCRIPT_OVERLAY_SLOTS    4
#define CAMERA_SCRIPT_PORT_COUNT       4
#define CAMERA_SCRIPT_BUTTON_SLOTS     0x20
#define CAMERA_SCRIPT_QUAD_VERTICES    4

#define CAMERA_SCRIPT_CTRL_CONNECTED   0x0001U
#define CAMERA_SCRIPT_CONT_NO_RESP     0x08U
#define CAMERA_SCRIPT_REPEAT_DELAY     0x30U

#define CAMERA_SCRIPT_EVENT_SI         5U
#define CAMERA_SCRIPT_MESG_NOBLOCK     0

#define CAMERA_SCRIPT_SCALE_ONE        1.0f
#define CAMERA_SCRIPT_DEFAULT_1024     1024.0f
#define CAMERA_SCRIPT_DEFAULT_FOV_REF  47.5f

#define CAMERA_SCRIPT_HASH_MUL_A       0x12345678U
#define CAMERA_SCRIPT_HASH_MUL_B       0x87654321U
#define CAMERA_SCRIPT_HASH_MUL_C       0x12348765U
#define CAMERA_SCRIPT_HASH_MUL_MASTER  0x87651234U

/* Callback signature invoked when a camera-script bitstream timer expires. */
typedef void (*CameraBitstreamCallback)(void *stream);

/* Byte-array view over a packed camera-script bitstream buffer. */
typedef struct CameraBitstreamBytes {
    u8 bytes[1];
} CameraBitstreamBytes;

/* Scalar 32-bit slot for reading single-word globals declared as byte tables. */
typedef struct CameraScriptWordSlot {
    s32 value;
} CameraScriptWordSlot;

/* Minimal heap allocation handle exposing the payload address at offset 0x00. */
typedef struct CameraScriptAllocHandle {
    u32 data_addr;
} CameraScriptAllocHandle;

STATIC_ASSERT(sizeof(CameraScriptAllocHandle) == 0x04U, "CameraScriptAllocHandle size mismatch");

/* Opaque marker type used to pass integer event tokens to osSetEventMesg. */
typedef struct CameraScriptEventToken {
    u8 unused;
} CameraScriptEventToken;

/* Bitstream reader and scheduled callback channel (0x20 bytes). */
typedef struct CameraBitstream {
    s32 value;         /* 0x00: last decoded value */
    u32 data_addr;     /* 0x04: bitstream byte buffer address */
    u32 bit_offset;    /* 0x08: current bit cursor */
    s32 timer;         /* 0x0C: ticks remaining until callback */
    s32 channel_id;    /* 0x10: channel index */
    u32 callback_addr; /* 0x14: function pointer called on timer expiry */
    s32 pad_18;       /* 0x18: unreferenced padding */
    s32 pad_1c;       /* 0x1C: unreferenced padding */
} CameraBitstream;

STATIC_ASSERT(sizeof(CameraBitstream) == 0x20U, "CameraBitstream size mismatch");
STATIC_ASSERT(offsetof(CameraBitstream, data_addr) == 0x04U, "CameraBitstream data_addr mismatch");
STATIC_ASSERT(offsetof(CameraBitstream, bit_offset) == 0x08U, "CameraBitstream bit_offset mismatch");
STATIC_ASSERT(offsetof(CameraBitstream, timer) == 0x0CU, "CameraBitstream timer mismatch");
STATIC_ASSERT(offsetof(CameraBitstream, callback_addr) == 0x14U, "CameraBitstream callback_addr mismatch");

/* Global subsystem status and camera-script channel array rooted at gSubsystemStatus. */
typedef struct CameraSubsystemState {
    u32 header_word;               /* 0x000 */
    u32 primary_active;            /* 0x004 */
    u32 secondary_active;          /* 0x008 */
    s32 force_step;                /* 0x00C */
    s32 done_flag;                 /* 0x010 */
    CameraBitstream ch_a[4];       /* 0x014 */
    CameraBitstream ch_b[4];       /* 0x094 */
    CameraBitstream ch_c[4];       /* 0x114 */
    CameraBitstream master_ch;     /* 0x194 */
    s32 channel_count;             /* 0x1B4 */
    s32 pad_1b8;                  /* 0x1B8: unreferenced padding */
    s32 countdown;                 /* 0x1BC */
    f32 elapsed;                   /* 0x1C0 */
    u32 checksum;                  /* 0x1C4 */
} CameraSubsystemState;

STATIC_ASSERT(sizeof(CameraSubsystemState) == 0x1C8U, "CameraSubsystemState size mismatch");
STATIC_ASSERT(offsetof(CameraSubsystemState, force_step) == 0x00CU, "CameraSubsystemState force_step mismatch");
STATIC_ASSERT(offsetof(CameraSubsystemState, ch_a) == 0x014U, "CameraSubsystemState ch_a mismatch");
STATIC_ASSERT(offsetof(CameraSubsystemState, ch_b) == 0x094U, "CameraSubsystemState ch_b mismatch");
STATIC_ASSERT(offsetof(CameraSubsystemState, ch_c) == 0x114U, "CameraSubsystemState ch_c mismatch");
STATIC_ASSERT(offsetof(CameraSubsystemState, master_ch) == 0x194U, "CameraSubsystemState master_ch mismatch");
STATIC_ASSERT(offsetof(CameraSubsystemState, channel_count) == 0x1B4U, "CameraSubsystemState channel_count mismatch");
STATIC_ASSERT(offsetof(CameraSubsystemState, checksum) == 0x1C4U, "CameraSubsystemState checksum mismatch");

/* Single oscillator axis block inside a camera shake state (0x14 bytes). */
typedef struct CameraScriptOscAxis {
    s32 mode;      /* 0x00 */
    f32 speed;     /* 0x04 */
    f32 rate;      /* 0x08 */
    f32 amplitude; /* 0x0C */
    f32 phase;     /* 0x10 */
} CameraScriptOscAxis;

STATIC_ASSERT(sizeof(CameraScriptOscAxis) == 0x14U, "CameraScriptOscAxis size mismatch");

/* Three-axis camera shake block embedded in CameraViewState and CameraManager pool (0x54 bytes). */
typedef struct CameraScriptShakeBlock {
    u32 next_addr;                /* 0x00 */
    u32 prev_addr;                /* 0x04 */
    s32 origin_x_bits;            /* 0x08: 32-bit float bit pattern of shake origin X */
    s32 origin_y_bits;            /* 0x0C: 32-bit float bit pattern of shake origin Y */
    s32 origin_z_bits;            /* 0x10: 32-bit float bit pattern of shake origin Z */
    f32 scale;                    /* 0x14 */
    CameraScriptOscAxis axis_x;   /* 0x18 */
    CameraScriptOscAxis axis_y;   /* 0x2C */
    CameraScriptOscAxis axis_z;   /* 0x40 */
} CameraScriptShakeBlock;

STATIC_ASSERT(sizeof(CameraScriptShakeBlock) == 0x54U, "CameraScriptShakeBlock size mismatch");
STATIC_ASSERT(offsetof(CameraScriptShakeBlock, scale) == 0x14U, "CameraScriptShakeBlock scale mismatch");
STATIC_ASSERT(offsetof(CameraScriptShakeBlock, axis_x) == 0x18U, "CameraScriptShakeBlock axis_x mismatch");
STATIC_ASSERT(offsetof(CameraScriptShakeBlock, axis_y) == 0x2CU, "CameraScriptShakeBlock axis_y mismatch");
STATIC_ASSERT(offsetof(CameraScriptShakeBlock, axis_z) == 0x40U, "CameraScriptShakeBlock axis_z mismatch");

/* Paired viewport scale/translate entry initialized per camera view (0x10 bytes). */
typedef struct CameraViewportPair {
    s16 scale_x;     /* 0x00 */
    s16 scale_y;     /* 0x02 */
    s16 depth_scale; /* 0x04 */
    s16 scale_pad;   /* 0x06: N64 Vp_t vscale[3] alignment halfword, cleared to 0 */
    s16 trans_x;     /* 0x08 */
    s16 trans_y;     /* 0x0A */
    s16 trans_z;     /* 0x0C */
    s16 trans_pad;   /* 0x0E: N64 Vp_t vtrans[3] alignment halfword, cleared to 0 */
} CameraViewportPair;

STATIC_ASSERT(sizeof(CameraViewportPair) == 0x10U, "CameraViewportPair size mismatch");

/* Single camera overlay slot entry (0x228 bytes). */
typedef struct CameraOverlaySlot {
    u8 pad_00[0x228U]; /* 0x00: unreferenced padding */
} CameraOverlaySlot;

STATIC_ASSERT(sizeof(CameraOverlaySlot) == 0x228U, "CameraOverlaySlot size mismatch");

/* Pool of 4 camera overlay slots plus free/active list headers (0x8D0 bytes). */
typedef struct CameraOverlayPool {
    CameraOverlaySlot slots[CAMERA_SCRIPT_OVERLAY_SLOTS]; /* 0x000 */
    SwarmListHeader free_list;                             /* 0x8A0 */
    SwarmListHeader active_list;                           /* 0x8B4 */
    s16 active_count;                                      /* 0x8C8 */
    u8 pad_8ca[6];                                    /* 0x8CA: unreferenced padding */
} CameraOverlayPool;

STATIC_ASSERT(sizeof(CameraOverlayPool) == 0x8D0U, "CameraOverlayPool size mismatch");
STATIC_ASSERT(offsetof(CameraOverlayPool, free_list) == 0x8A0U, "CameraOverlayPool free_list mismatch");
STATIC_ASSERT(offsetof(CameraOverlayPool, active_list) == 0x8B4U, "CameraOverlayPool active_list mismatch");
STATIC_ASSERT(offsetof(CameraOverlayPool, active_count) == 0x8C8U, "CameraOverlayPool active_count mismatch");

/* Per-camera view state (0xF58 bytes). */
typedef struct CameraScriptView {
    u8 pad_00[0x08U];          /* 0x00: unreferenced padding */
    s32 player_index;               /* 0x008 */
    f32 view_scale_a;               /* 0x00C: initialized to 1.0f in CameraScript_Update_0022 */
    f32 view_scale_b;               /* 0x010: initialized to 1.0f in CameraScript_Update_0022 */
    u8 pad_14[0x10U];          /* 0x14: unreferenced padding */
    u8 init_state[0x70U];           /* 0x024: initialized by Camera_Calc_0012 */
    CameraScriptShakeBlock shake;   /* 0x094 */
    f32 shake_rot_amp;              /* 0x0E8: water-tremor/level rotational shake amplitude */
    f32 shake_y_amp;                /* 0x0EC: water-tremor/level vertical shake amplitude */
    s32 shake_level;                /* 0x0F0: scripted camera shake intensity level */
    u8 pad_f4[0x3CU];          /* 0xF4: unreferenced padding */
    Vec3f offset_vec;               /* 0x130 */
    f32 offset_w;                   /* 0x13C */
    u8 pad_140[0x10U];         /* 0x140: unreferenced padding */
    Matrix4f mtx_150;               /* 0x150 */
    Matrix4f mtx_190;               /* 0x190 */
    Matrix4f view_proj_mtx;         /* 0x1D0 */
    u8 pad_210[0x7CU];         /* 0x210: unreferenced padding */
    f32 viewport_w;                 /* 0x28C */
    f32 viewport_h;                 /* 0x290 */
    f32 viewport_x;                 /* 0x294 */
    f32 viewport_y;                 /* 0x298 */
    u32 pad_29c;               /* 0x29C: unreferenced padding */
    CameraViewportPair viewports[2];/* 0x2A0 */
    u8 pad_2c0[0xB0U];         /* 0x2C0: unreferenced padding */
    s32 half_width;                 /* 0x370 */
    s32 half_height;                /* 0x374 */
    s32 view_param_378;             /* 0x378: cleared to 0 in CameraScript_Update_0022 */
    s32 view_param_37c;             /* 0x37C: cleared to 0 in CameraScript_Update_0022 */
    u8 pad_380[0x198U];        /* 0x380: unreferenced padding */
    s32 prev_env_id;                /* 0x518: previous sector environment ID (-1 = uninitialized) */
    f32 env_blend_t;                /* 0x51C: environment transition interpolation factor [0..1] */
    u8 tint_rgba[4];                /* 0x520 */
    u8 target_tint_rgba[4];         /* 0x524 */
    f32 far_clip;                   /* 0x528: active far clip distance */
    f32 prev_far_clip;              /* 0x52C: previous sector far clip distance for blending */
    f32 base_fov;                   /* 0x530: active base vertical FOV in degrees */
    f32 prev_base_fov;              /* 0x534: previous sector base FOV for blending */
    u32 pad_538;               /* 0x538: unreferenced padding */
    s32 fog_near;                   /* 0x53C: active fog near distance (default 0x3E3 / 995) */
    s32 prev_fog_near;              /* 0x540: previous sector fog near distance for blending */
    s32 tint_phase;                 /* 0x544: screen tint envelope phase (0 = idle) */
    s8 flash_alpha;                 /* 0x548: flash overlay alpha intensity */
    u8 pad_549[0x0BU];         /* 0x549: unreferenced padding */
    u8 mission_script[0x9CU];       /* 0x554: initialized by MissionScript_Update_0024 */
    CameraOverlayPool overlay_pool; /* 0x5F0 */
    SwarmListHeader active_texts;   /* 0xEC0 */
    Matrix4f mtx_ed4;               /* 0xED4 */
    Matrix4f mtx_f14;               /* 0xF14 */
    u32 pad_f54;               /* 0xF54: unreferenced padding */
} CameraScriptView;

STATIC_ASSERT(sizeof(CameraScriptView) == 0xF58U, "CameraScriptView size mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, shake) == 0x094U, "CameraScriptView shake mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, offset_vec) == 0x130U, "CameraScriptView offset_vec mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, mtx_150) == 0x150U, "CameraScriptView mtx_150 mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, mtx_190) == 0x190U, "CameraScriptView mtx_190 mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, view_proj_mtx) == 0x1D0U, "CameraScriptView view_proj_mtx mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, viewport_w) == 0x28CU, "CameraScriptView viewport_w mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, viewports) == 0x2A0U, "CameraScriptView viewports mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, half_width) == 0x370U, "CameraScriptView half_width mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, prev_env_id) == 0x518U, "CameraScriptView prev_env_id mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, mission_script) == 0x554U, "CameraScriptView mission_script mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, overlay_pool) == 0x5F0U, "CameraScriptView overlay_pool mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, active_texts) == 0xEC0U, "CameraScriptView active_texts mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, mtx_ed4) == 0xED4U, "CameraScriptView mtx_ed4 mismatch");
STATIC_ASSERT(offsetof(CameraScriptView, mtx_f14) == 0xF14U, "CameraScriptView mtx_f14 mismatch");

/* Camera overlay text entry allocated by CameraScript_Update_0023 (0x44 bytes). */
typedef struct CameraScriptTextNode {
    u8 pad_00[0x44U]; /* 0x00: unreferenced padding */
} CameraScriptTextNode;

STATIC_ASSERT(sizeof(CameraScriptTextNode) == 0x44U, "CameraScriptTextNode size mismatch");

/* Top-level camera system manager (0x1288 bytes). */
typedef struct CameraScriptManager {
    u32 cameras_alloc_addr;                                      /* 0x0000 */
    u32 cameras_data_addr;                                       /* 0x0004 */
    s32 camera_count;                                            /* 0x0008 */
    SwarmListHeader free_cameras;                                /* 0x000C */
    SwarmListHeader active_cameras;                              /* 0x0020 */
    s32 prev_view_count;                                         /* 0x0034: previous active view count */
    s32 layout_change_timer;                                     /* 0x0038: splitscreen layout change countdown (reset to 2) */
    u32 pad_3c;                                             /* 0x3C: unreferenced padding */
    CameraScriptView primary_view;                               /* 0x0040 */
    u32 texts_alloc_addr;                                        /* 0x0F98 */
    u32 texts_data_addr;                                         /* 0x0F9C */
    s32 text_count;                                              /* 0x0FA0 */
    SwarmListHeader free_texts;                                  /* 0x0FA4 */
    CameraScriptShakeBlock shake_nodes[CAMERA_SCRIPT_SHAKE_POOL_COUNT]; /* 0x0FB8 */
    SwarmListHeader free_shakes;                                 /* 0x1258 */
    SwarmListHeader active_shakes;                               /* 0x126C */
    s32 shutdown_flag;                                           /* 0x1280 */
    u32 pad_1284;                                           /* 0x1284: unreferenced padding */
} CameraScriptManager;

STATIC_ASSERT(sizeof(CameraScriptManager) == 0x1288U, "CameraScriptManager size mismatch");
STATIC_ASSERT(offsetof(CameraScriptManager, free_cameras) == 0x000CU, "CameraScriptManager free_cameras mismatch");
STATIC_ASSERT(offsetof(CameraScriptManager, active_cameras) == 0x0020U, "CameraScriptManager active_cameras mismatch");
STATIC_ASSERT(offsetof(CameraScriptManager, primary_view) == 0x0040U, "CameraScriptManager primary_view mismatch");
STATIC_ASSERT(offsetof(CameraScriptManager, texts_alloc_addr) == 0x0F98U, "CameraScriptManager texts_alloc_addr mismatch");
STATIC_ASSERT(offsetof(CameraScriptManager, free_texts) == 0x0FA4U, "CameraScriptManager free_texts mismatch");
STATIC_ASSERT(offsetof(CameraScriptManager, shake_nodes) == 0x0FB8U, "CameraScriptManager shake_nodes mismatch");
STATIC_ASSERT(offsetof(CameraScriptManager, free_shakes) == 0x1258U, "CameraScriptManager free_shakes mismatch");
STATIC_ASSERT(offsetof(CameraScriptManager, active_shakes) == 0x126CU, "CameraScriptManager active_shakes mismatch");
STATIC_ASSERT(offsetof(CameraScriptManager, shutdown_flag) == 0x1280U, "CameraScriptManager shutdown_flag mismatch");

/* Per-button repeat/double-tap timing state inside CameraScriptController (4 bytes). */
typedef struct CameraScriptButtonTiming {
    u8 tap_count;
    s8 idle_timer;
    u8 repeat_timer;
    u8 hold_timer;
} CameraScriptButtonTiming;

STATIC_ASSERT(sizeof(CameraScriptButtonTiming) == 0x04U, "CameraScriptButtonTiming size mismatch");

/* Per-port controller input and rumble/fx control block (0x218 bytes). */
typedef struct CameraScriptController {
    s8 port;                                                            /* 0x000 */
    u8 pad_01[3];                                                  /* 0x01: unreferenced padding */
    Vec3f pos;                                                          /* 0x004 */
    u32 prev_buttons;                                                   /* 0x010 */
    u32 buttons_held;                                                   /* 0x014 */
    u32 buttons_pressed;                                                /* 0x018 */
    u32 buttons_released;                                               /* 0x01C */
    u32 buttons_double_tap;                                             /* 0x020 */
    u32 buttons_repeat;                                                 /* 0x024 */
    CameraScriptButtonTiming button_timings[CAMERA_SCRIPT_BUTTON_SLOTS];/* 0x028 */
    u8 pad_a8[0x18U];                                              /* 0xA8: unreferenced padding */
    s8 stick_x;                                                         /* 0x0C0 */
    s8 stick_y;                                                         /* 0x0C1 */
    s8 latched_stick_x;                                                 /* 0x0C2 */
    s8 latched_stick_y;                                                 /* 0x0C3 */
    u16 flags;                                                          /* 0x0C4 */
    u16 pad_c6;                                                    /* 0xC6: unreferenced padding */
    f32 rumble_intensity;                                               /* 0x0C8 */
    f32 rumble_accum;                                                   /* 0x0CC */
    u8 pfs_state[0x68U];                                                /* 0x0D0 */
    u8 fx_primary[0x2CU];                                               /* 0x138 */
    u8 fx_secondary[0xB4U];                                             /* 0x164 */
} CameraScriptController;

STATIC_ASSERT(sizeof(CameraScriptController) == 0x218U, "CameraScriptController size mismatch");
STATIC_ASSERT(offsetof(CameraScriptController, button_timings) == 0x028U, "CameraScriptController button_timings mismatch");
STATIC_ASSERT(offsetof(CameraScriptController, stick_x) == 0x0C0U, "CameraScriptController stick_x mismatch");
STATIC_ASSERT(offsetof(CameraScriptController, flags) == 0x0C4U, "CameraScriptController flags mismatch");
STATIC_ASSERT(offsetof(CameraScriptController, fx_primary) == 0x138U, "CameraScriptController fx_primary mismatch");
STATIC_ASSERT(offsetof(CameraScriptController, fx_secondary) == 0x164U, "CameraScriptController fx_secondary mismatch");

/* N64 RSP vertex entry (Vtx_t layout, 0x10 bytes) stored in gRenderState_0116. */
typedef struct CameraScriptQuadVertex {
    s16 x;       /* 0x00 */
    s16 y;       /* 0x02 */
    s16 z;       /* 0x04 */
    u16 flag;    /* 0x06 */
    s16 tex_s;   /* 0x08 */
    s16 tex_t;   /* 0x0A */
    u8 rgba[4];  /* 0x0C */
} CameraScriptQuadVertex;

STATIC_ASSERT(sizeof(CameraScriptQuadVertex) == 0x10U, "CameraScriptQuadVertex size mismatch");

/* World clock state reset during CameraScript_Update_0032. */
typedef struct CameraScriptClockState {
    u8 pad_00[0x24U]; /* 0x00: unreferenced padding */
    s32 team_mode;         /* 0x24: gMissionState_0713; multiplayer team mode flag, cleared on reset */
    u8 pad_28[0x1CU]; /* 0x28: unreferenced padding */
    s32 alt_model_enabled; /* 0x44: gActorState_0089; enables special actor model variant, cleared on reset */
    u8 pad_48[0x0CU]; /* 0x48: unreferenced padding */
    s32 pause_latch;       /* 0x54: gCoreState_0119; pause/menu entry latch cleared on reset */
} CameraScriptClockState;

STATIC_ASSERT(offsetof(CameraScriptClockState, team_mode) == 0x24U, "CameraScriptClockState team_mode mismatch");
STATIC_ASSERT(offsetof(CameraScriptClockState, alt_model_enabled) == 0x44U, "CameraScriptClockState alt_model_enabled mismatch");
STATIC_ASSERT(offsetof(CameraScriptClockState, pause_latch) == 0x54U, "CameraScriptClockState pause_latch mismatch");

/* World state fields updated during CameraScript_Update_0032. */
typedef struct CameraScriptWorldState {
    u8 pad_00[0x1D580U]; /* 0x00: unreferenced padding */
    s32 next_world_mode;      /* 0x1D580: gAiState_0052; requested world mode (set to 3 on camera-script reset) */
    u8 pad_1d584;             /* 0x1D584: unreferenced padding */
    u8 fade_state;            /* 0x1D585: set to 2 on camera-script reset */
} CameraScriptWorldState;

STATIC_ASSERT(offsetof(CameraScriptWorldState, next_world_mode) == 0x1D580U,
              "CameraScriptWorldState next_world_mode offset mismatch");
STATIC_ASSERT(offsetof(CameraScriptWorldState, fade_state) == 0x1D585U,
              "CameraScriptWorldState fade_state offset mismatch");

#endif /* CAMERA_SCRIPT_BITSTREAM_MANAGER_H */
