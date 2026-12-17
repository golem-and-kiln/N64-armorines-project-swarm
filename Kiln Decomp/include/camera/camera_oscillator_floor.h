#ifndef CAMERA_CAMERA_OSCILLATOR_FLOOR_H
#define CAMERA_CAMERA_OSCILLATOR_FLOOR_H

#include "common.h"
#include "types/swarm_structs.h"

#define CAMERA_ALLOC_FLAGS         0x23
#define CAMERA_VIEW_STRIDE         0xF58
#define CAMERA_TEXT_Y_BOTTOM_PAD   0x50

#define CAMERA_OSC_MODE_RANDOM     0
#define CAMERA_OSC_MODE_SINE       1

#define CAMERA_OSC_SPEED_SCALE     0.1
#define CAMERA_DEG_TO_RAD          0.01745329424738884f
#define CAMERA_HEIGHT_TO_UNITS     0.09765625f
#define CAMERA_SURFACE_MIN_DIST    5.0f
#define CAMERA_SURFACE_MAX_DIST    11.0f
#define CAMERA_STEP_BLEND_RATE     30.0f
#define CAMERA_TEXT_TICKS_PER_SEC  15.0f

/* Signed 32-bit scalar slot for reading single-word globals declared as byte tables. */
typedef struct CameraWordSlot {
    s32 value;
} CameraWordSlot;

/* Minimal ROM/heap cache handle exposing the payload pointer at offset 0x00. */
typedef struct CameraCacheHandle {
    u32 data_addr;
} CameraCacheHandle;

STATIC_ASSERT(sizeof(CameraCacheHandle) == 0x04U, "CameraCacheHandle size mismatch");

/* Single axis channel inside a camera shake / oscillator block (0x14 bytes). */
typedef struct CameraOscChannel {
    s32 mode;      /* 0x00: 0 = random jitter, 1 = sine wave */
    f32 speed;     /* 0x04: target angular/step speed scaled by 0.1 */
    f32 rate;      /* 0x08: current smoothed rate */
    f32 amplitude; /* 0x0C: peak output amplitude */
    f32 phase;     /* 0x10: current phase angle in degrees */
} CameraOscChannel;

STATIC_ASSERT(sizeof(CameraOscChannel) == 0x14U, "CameraOscChannel size mismatch");
STATIC_ASSERT(offsetof(CameraOscChannel, speed) == 0x04U, "CameraOscChannel speed mismatch");
STATIC_ASSERT(offsetof(CameraOscChannel, amplitude) == 0x0CU, "CameraOscChannel amplitude mismatch");
STATIC_ASSERT(offsetof(CameraOscChannel, phase) == 0x10U, "CameraOscChannel phase mismatch");

/* Three-axis camera shake / oscillator state (0x54 bytes). */
typedef struct CameraShakeState {
    u8 pad_00[0x08U];    /* 0x00: unreferenced padding */
    s32 origin_x_bits;        /* 0x08: 32-bit float bit pattern of shake origin X */
    s32 origin_y_bits;        /* 0x0C: 32-bit float bit pattern of shake origin Y */
    s32 origin_z_bits;        /* 0x10: 32-bit float bit pattern of shake origin Z */
    f32 scale;                /* 0x14: overall shake multiplier, default 1.0f */
    CameraOscChannel axis_x;  /* 0x18 */
    CameraOscChannel axis_y;  /* 0x2C */
    CameraOscChannel axis_z;  /* 0x40 */
} CameraShakeState;

STATIC_ASSERT(sizeof(CameraShakeState) == 0x54U, "CameraShakeState size mismatch");
STATIC_ASSERT(offsetof(CameraShakeState, scale) == 0x14U, "CameraShakeState scale mismatch");
STATIC_ASSERT(offsetof(CameraShakeState, axis_x) == 0x18U, "CameraShakeState axis_x mismatch");
STATIC_ASSERT(offsetof(CameraShakeState, axis_y) == 0x2CU, "CameraShakeState axis_y mismatch");
STATIC_ASSERT(offsetof(CameraShakeState, axis_z) == 0x40U, "CameraShakeState axis_z mismatch");

/* Sector descriptor returned by WorldGrid_Update_0018. */
typedef struct CameraWorldSector {
    u8 pad_00[0x1CU]; /* 0x00: unreferenced padding */
    s32 surface_id;        /* 0x1C */
} CameraWorldSector;

STATIC_ASSERT(offsetof(CameraWorldSector, surface_id) == 0x1CU, "CameraWorldSector surface_id mismatch");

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
    u32 text_addr;      /* 0x24: start of line slice in caller text string */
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
STATIC_ASSERT(offsetof(CameraTextNode, mode) == 0x14U, "CameraTextNode mode mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, tag) == 0x1CU, "CameraTextNode tag mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, text_addr) == 0x24U, "CameraTextNode text_addr mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, pos_x) == 0x30U, "CameraTextNode pos_x mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, pos_y) == 0x34U, "CameraTextNode pos_y mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, scale_x) == 0x38U, "CameraTextNode scale_x mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, alert_msg_id) == 0x40U, "CameraTextNode alert_msg_id mismatch");

/* Per-camera view state (0xF58 bytes) owning position, sector, and active text list. */
typedef struct CameraViewState {
    u8 pad_00[0x38U];        /* 0x00: unreferenced padding */
    Vec3f pos;                    /* 0x38 */
    f32 height_offset;            /* 0x44 */
    u8 pad_48[0x10U];        /* 0x48: unreferenced padding */
    u32 sector_addr;              /* 0x58 */
    f32 zoom_blend;               /* 0x5C: zoom/underwater blend factor (resets floor_surface_id when > 0) */
    u32 pad_60;              /* 0x60: unreferenced padding */
    s32 floor_surface_id;         /* 0x64 */
    u8 pad_68[0xE58U];       /* 0x68: unreferenced padding */
    SwarmListHeader active_texts; /* 0xEC0 */
    u8 pad_ed4[0x84U];       /* 0xED4: unreferenced padding */
} CameraViewState;

STATIC_ASSERT(sizeof(CameraViewState) == 0xF58U, "CameraViewState size mismatch");
STATIC_ASSERT(offsetof(CameraViewState, pos) == 0x38U, "CameraViewState pos mismatch");
STATIC_ASSERT(offsetof(CameraViewState, height_offset) == 0x44U, "CameraViewState height_offset mismatch");
STATIC_ASSERT(offsetof(CameraViewState, sector_addr) == 0x58U, "CameraViewState sector_addr mismatch");
STATIC_ASSERT(offsetof(CameraViewState, floor_surface_id) == 0x64U, "CameraViewState floor_surface_id mismatch");
STATIC_ASSERT(offsetof(CameraViewState, active_texts) == 0xEC0U, "CameraViewState active_texts mismatch");

/* Top-level camera system manager owning camera pool, primary view, and text pool. */
typedef struct CameraManager {
    u32 cameras_alloc_addr;       /* 0x0000 */
    u32 cameras_data_addr;        /* 0x0004 */
    s32 camera_count;             /* 0x0008 */
    u8 pad_0c[0x34U];        /* 0x0C: unreferenced padding */
    CameraViewState primary_view; /* 0x0040 */
    u32 texts_alloc_addr;         /* 0x0F98 */
    u32 texts_data_addr;          /* 0x0F9C */
    s32 text_count;               /* 0x0FA0 */
    SwarmListHeader free_texts;   /* 0x0FA4 */
    u8 pad_fb8[0x2C8U];      /* 0xFB8: unreferenced padding */
    s32 shutdown_flag;            /* 0x1280 */
} CameraManager;

STATIC_ASSERT(offsetof(CameraManager, primary_view) == 0x40U, "CameraManager primary_view mismatch");
STATIC_ASSERT(offsetof(CameraManager, texts_alloc_addr) == 0xF98U, "CameraManager texts_alloc_addr mismatch");
STATIC_ASSERT(offsetof(CameraManager, texts_data_addr) == 0xF9CU, "CameraManager texts_data_addr mismatch");
STATIC_ASSERT(offsetof(CameraManager, text_count) == 0xFA0U, "CameraManager text_count mismatch");
STATIC_ASSERT(offsetof(CameraManager, free_texts) == 0xFA4U, "CameraManager free_texts mismatch");
STATIC_ASSERT(offsetof(CameraManager, shutdown_flag) == 0x1280U, "CameraManager shutdown_flag mismatch");

#endif /* CAMERA_CAMERA_OSCILLATOR_FLOOR_H */
