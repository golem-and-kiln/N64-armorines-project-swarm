#ifndef CAMERA_VIEWPORT_OVERLAY_SHAKE_ALLOC_H
#define CAMERA_VIEWPORT_OVERLAY_SHAKE_ALLOC_H

#include "common.h"
#include "types/swarm_structs.h"

#define CAMERA_OVERLAY_ALPHA_FULL   0xFF
#define CAMERA_OVERLAY_FLAG_MASK    0x20U
#define CAMERA_OVERLAY_SCALE_X      0.6000000238418579f
#define CAMERA_OVERLAY_SCALE_Y      1.0f
#define CAMERA_CENTER_HALF_SCALE    0.5f

#define CAMERA_RSP_MTX_CMD          0xDA380007U
#define CAMERA_OSC_SPEED_SCALE      0.1
#define CAMERA_CULL_RADIUS          20000.0f
#define CAMERA_FLT_MAX              3.4028234663852886e+38f

#define CAMERA_TEXT_MODE_REPLACE    1
#define CAMERA_TEXT_MODE_DEFAULT    2
#define CAMERA_TEXT_MODE_FADEOUT    4
#define CAMERA_TEXT_TICKS_PER_SEC   15.0f
#define CAMERA_TEXT_Y_BOTTOM_PAD    0x50

/* Signed 32-bit scalar slot for reading single-word globals declared as byte tables. */
typedef struct CameraWordSlot {
    s32 value;
} CameraWordSlot;

/* Unsigned 32-bit scalar slot for reading/writing single-word globals declared as byte tables. */
typedef struct CameraU32Slot {
    u32 value;
} CameraU32Slot;

/* 64-bit N64 RDP/RSP display list command entry. */
typedef struct CameraRdpCommand {
    u32 w0;
    u32 w1;
} CameraRdpCommand;

STATIC_ASSERT(sizeof(CameraRdpCommand) == 0x08U, "CameraRdpCommand size mismatch");

/* Single axis channel inside a camera shake / oscillator block (0x14 bytes). */
typedef struct CameraOscChannel {
    s32 mode;      /* 0x00 */
    f32 speed;     /* 0x04 */
    f32 rate;      /* 0x08 */
    f32 amplitude; /* 0x0C */
    f32 phase;     /* 0x10 */
} CameraOscChannel;

STATIC_ASSERT(sizeof(CameraOscChannel) == 0x14U, "CameraOscChannel size mismatch");
STATIC_ASSERT(offsetof(CameraOscChannel, speed) == 0x04U, "CameraOscChannel speed mismatch");
STATIC_ASSERT(offsetof(CameraOscChannel, amplitude) == 0x0CU, "CameraOscChannel amplitude mismatch");
STATIC_ASSERT(offsetof(CameraOscChannel, phase) == 0x10U, "CameraOscChannel phase mismatch");

/* Three-axis camera shake / oscillator node linked in manager shake lists (0x54 bytes). */
typedef struct CameraShakeState {
    u32 next_addr;            /* 0x00 */
    u32 prev_addr;            /* 0x04 */
    s32 origin_x_bits;        /* 0x08: 32-bit float bit pattern of shake origin X */
    s32 origin_y_bits;        /* 0x0C: 32-bit float bit pattern of shake origin Y */
    s32 origin_z_bits;        /* 0x10: 32-bit float bit pattern of shake origin Z */
    f32 scale;                /* 0x14 */
    CameraOscChannel axis_x;  /* 0x18 */
    CameraOscChannel axis_y;  /* 0x2C */
    CameraOscChannel axis_z;  /* 0x40 */
} CameraShakeState;

STATIC_ASSERT(sizeof(CameraShakeState) == 0x54U, "CameraShakeState size mismatch");
STATIC_ASSERT(offsetof(CameraShakeState, origin_x_bits) == 0x08U, "CameraShakeState origin_x_bits mismatch");
STATIC_ASSERT(offsetof(CameraShakeState, scale) == 0x14U, "CameraShakeState scale mismatch");
STATIC_ASSERT(offsetof(CameraShakeState, axis_x) == 0x18U, "CameraShakeState axis_x mismatch");
STATIC_ASSERT(offsetof(CameraShakeState, axis_y) == 0x2CU, "CameraShakeState axis_y mismatch");
STATIC_ASSERT(offsetof(CameraShakeState, axis_z) == 0x40U, "CameraShakeState axis_z mismatch");

/* Overlay text node allocated from the camera manager pool (0x44 bytes). */
typedef struct CameraTextNode {
    u32 next_addr;      /* 0x00 */
    u32 prev_addr;      /* 0x04 */
    u32 pad_08;    /* 0x08: unreferenced padding */
    f32 duration;       /* 0x0C */
    f32 alpha;          /* 0x10 */
    s32 mode;           /* 0x14 */
    s32 alpha_byte;     /* 0x18: current quantized text alpha [0..255] */
    s32 tag;            /* 0x1C */
    s32 is_last_line;   /* 0x20: non-zero on final line of a multi-line message */
    u32 text_addr;      /* 0x24 */
    s32 fade_timer;     /* 0x28: fade progress timer cleared on enqueue */
    s32 aux_state;      /* 0x2C: cleared to 0 on text node enqueue */
    f32 pos_x;          /* 0x30 */
    f32 pos_y;          /* 0x34 */
    f32 scale_x;        /* 0x38 */
    f32 scale_y;        /* 0x3C */
    s32 alert_msg_id;   /* 0x40: HUD alert message/icon ID propagated to kCameraTable_0004 */
} CameraTextNode;

STATIC_ASSERT(sizeof(CameraTextNode) == 0x44U, "CameraTextNode size mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, duration) == 0x0CU, "CameraTextNode duration mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, alpha) == 0x10U, "CameraTextNode alpha mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, mode) == 0x14U, "CameraTextNode mode mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, tag) == 0x1CU, "CameraTextNode tag mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, text_addr) == 0x24U, "CameraTextNode text_addr mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, pos_x) == 0x30U, "CameraTextNode pos_x mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, pos_y) == 0x34U, "CameraTextNode pos_y mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, scale_x) == 0x38U, "CameraTextNode scale_x mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, scale_y) == 0x3CU, "CameraTextNode scale_y mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, alert_msg_id) == 0x40U, "CameraTextNode alert_msg_id mismatch");

/* Per-camera view state (0xF58 bytes) owning viewport, matrices, script state, and active texts. */
typedef struct CameraViewState {
    u32 pad_00;              /* 0x00: unreferenced padding */
    u32 next_addr;                /* 0x04 */
    u8 pad_08[0xECU];        /* 0x08: unreferenced padding */
    s32 cam_param_f4;             /* 0xF4: set to 1 in Camera_Get_0027, 2 in Camera_Get_0028 */
    s32 cam_param_f8;             /* 0xF8: cleared to 0 in Camera_Get_0027 and Camera_Get_0028 */
    u8 pad_fc[0x1CU];        /* 0xFC: unreferenced padding */
    Vec3f world_pos_118;          /* 0x118 */
    u8 pad_124[0x168U];      /* 0x124: unreferenced padding */
    f32 viewport_w;               /* 0x28C */
    f32 viewport_h;               /* 0x290 */
    f32 viewport_x;               /* 0x294 */
    f32 viewport_y;               /* 0x298 */
    u8 pad_29c[0x1ACU];      /* 0x29C: unreferenced padding */
    Matrix4f view_mtx[2];         /* 0x448 */
    u8 pad_4c8[0x128U];      /* 0x4C8: unreferenced padding */
    u8 script_state[0x8D0U];      /* 0x5F0: camera script block */
    SwarmListHeader active_texts; /* 0xEC0 */
    u8 pad_ed4[0x84U];       /* 0xED4: unreferenced padding */
} CameraViewState;

STATIC_ASSERT(sizeof(CameraViewState) == 0xF58U, "CameraViewState size mismatch");
STATIC_ASSERT(offsetof(CameraViewState, next_addr) == 0x04U, "CameraViewState next_addr mismatch");
STATIC_ASSERT(offsetof(CameraViewState, cam_param_f4) == 0xF4U, "CameraViewState cam_param_f4 mismatch");
STATIC_ASSERT(offsetof(CameraViewState, cam_param_f8) == 0xF8U, "CameraViewState cam_param_f8 mismatch");
STATIC_ASSERT(offsetof(CameraViewState, world_pos_118) == 0x118U, "CameraViewState world_pos_118 mismatch");
STATIC_ASSERT(offsetof(CameraViewState, viewport_w) == 0x28CU, "CameraViewState viewport_w mismatch");
STATIC_ASSERT(offsetof(CameraViewState, viewport_y) == 0x298U, "CameraViewState viewport_y mismatch");
STATIC_ASSERT(offsetof(CameraViewState, view_mtx) == 0x448U, "CameraViewState view_mtx mismatch");
STATIC_ASSERT(offsetof(CameraViewState, script_state) == 0x5F0U, "CameraViewState script_state mismatch");
STATIC_ASSERT(offsetof(CameraViewState, active_texts) == 0xEC0U, "CameraViewState active_texts mismatch");

/* Top-level camera system manager owning active views, primary view, text pool, and shake pools. */
typedef struct CameraManager {
    u8 pad_00[0x20U];         /* 0x00: unreferenced padding */
    SwarmListHeader active_views;  /* 0x0020 */
    u8 pad_34[0x0CU];         /* 0x34: unreferenced padding */
    CameraViewState primary_view;  /* 0x0040 */
    u8 pad_f98[0x0CU];        /* 0xF98: unreferenced padding */
    SwarmListHeader free_texts;    /* 0x0FA4 */
    u8 pad_fb8[0x2A0U];       /* 0xFB8: unreferenced padding */
    SwarmListHeader free_shakes;   /* 0x1258 */
    SwarmListHeader active_shakes; /* 0x126C */
    s32 shutdown_flag;             /* 0x1280 */
} CameraManager;

STATIC_ASSERT(offsetof(CameraManager, active_views) == 0x20U, "CameraManager active_views mismatch");
STATIC_ASSERT(offsetof(CameraManager, primary_view) == 0x40U, "CameraManager primary_view mismatch");
STATIC_ASSERT(offsetof(CameraManager, free_texts) == 0xFA4U, "CameraManager free_texts mismatch");
STATIC_ASSERT(offsetof(CameraManager, free_shakes) == 0x1258U, "CameraManager free_shakes mismatch");
STATIC_ASSERT(offsetof(CameraManager, active_shakes) == 0x126CU, "CameraManager active_shakes mismatch");
STATIC_ASSERT(offsetof(CameraManager, shutdown_flag) == 0x1280U, "CameraManager shutdown_flag mismatch");

#endif /* CAMERA_VIEWPORT_OVERLAY_SHAKE_ALLOC_H */
