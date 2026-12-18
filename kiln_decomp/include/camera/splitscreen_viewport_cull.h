#ifndef CAMERA_SPLITSCREEN_VIEWPORT_CULL_H
#define CAMERA_SPLITSCREEN_VIEWPORT_CULL_H

#include "common.h"
#include "types/swarm_structs.h"

#define CAMERA_SPLIT_MARGIN_TOP        0.0f
#define CAMERA_SPLIT_MARGIN_BOTTOM     3.0f
#define CAMERA_SPLIT_MARGIN_LEFT       0.0f
#define CAMERA_SPLIT_MARGIN_RIGHT      0.0f
#define CAMERA_HALF_SCALE              0.5f

#define CAMERA_CLEAR_TIMER_RESET       30.0f
#define CAMERA_SUBPIXEL_SCALE          4.0f
#define CAMERA_PROF_EMA_KEEP           0.9700000286102295f
#define CAMERA_PROF_EMA_NEW            0.029999999329447746f
#define CAMERA_COP0_TICKS_NUM          64ULL
#define CAMERA_COP0_TICKS_DEN          3000ULL

#define CAMERA_BANNER_INV_REF_W        0.0020833334419876337f
#define CAMERA_BANNER_INV_REF_H        0.0027777778450399637f
#define CAMERA_BANNER_Y_OFFSET         68.0f
#define CAMERA_BANNER_X_POS            0x1E

#define CAMERA_RSP_DL                  0xDE000000U
#define CAMERA_RSP_MOVEMEM_VP          0xDC080008U
#define CAMERA_RDP_PIPESYNC            0xE7000000U
#define CAMERA_RDP_SETSCISSOR          0xED000000U
#define CAMERA_RDP_SETCIMG_RGBA16      0xFF100000U
#define CAMERA_RDP_SETOTHERMODE_H      0xE3000A01U
#define CAMERA_RDP_CYC_FILL            0x00300000U
#define CAMERA_RDP_SETCOMBINE          0xFCFFFFFFU
#define CAMERA_RDP_COMBINE_SOLID_LO    0xFFFE793CU
#define CAMERA_RDP_SETOTHERMODE_L      0xE200001CU
#define CAMERA_RDP_SETFILLCOLOR        0xF7000000U
#define CAMERA_RDP_FILL_BLACK_RGBA5551 0x00010001U
#define CAMERA_RDP_FILLRECT            0xF6000000U

#define CAMERA_LAYOUT_TIMER_RESET      2

/* Signed 32-bit scalar slot for reading/writing word globals declared as byte arrays. */
typedef struct CameraIntSlot {
    s32 value;
} CameraIntSlot;

STATIC_ASSERT(sizeof(CameraIntSlot) == 0x04U, "CameraIntSlot size mismatch");

/* Unsigned 16-bit scalar slot for reading halfword globals declared as byte arrays. */
typedef struct CameraU16Slot {
    u16 value;
} CameraU16Slot;

STATIC_ASSERT(sizeof(CameraU16Slot) == 0x02U, "CameraU16Slot size mismatch");

/* Single-byte slot for converting byte-array globals to opaque pointers. */
typedef struct CameraAllocHandle {
    u32 data_addr; /* 0x00 */
} CameraAllocHandle;

STATIC_ASSERT(sizeof(CameraAllocHandle) == 0x04U, "CameraAllocHandle size mismatch");

/* Frame timing table exposing the per-tick frame delta at offset 0x04. */
typedef struct CameraFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;  /* 0x04 */
} CameraFrameTiming;

STATIC_ASSERT(offsetof(CameraFrameTiming, frame_step) == 0x04U,
              "CameraFrameTiming frame_step mismatch");

/* N64 RDP/RSP 64-bit display list command entry. */
typedef struct CameraRdpCommand {
    u32 w0;
    u32 w1;
} CameraRdpCommand;

STATIC_ASSERT(sizeof(CameraRdpCommand) == 0x08U, "CameraRdpCommand size mismatch");

/* Active render target state holding the framebuffer address at offset 0x110. */
typedef struct CameraRenderTarget {
    u8 pad_00[0x110U]; /* 0x00: unreferenced padding */
    u32 color_image_addr;   /* 0x110 */
} CameraRenderTarget;

STATIC_ASSERT(offsetof(CameraRenderTarget, color_image_addr) == 0x110U,
              "CameraRenderTarget color_image_addr mismatch");

/* Per-pass COP0 Count profiling accumulator (0x30 bytes). */
typedef struct CameraProfileTimer {
    s32 active;          /* 0x00 */
    s32 start_count;     /* 0x04 */
    u32 pad_08[2];  /* 0x08: unreferenced padding */
    s32 last_frame_tag;  /* 0x10 */
    s32 prev_call_count; /* 0x14 */
    s32 call_count;      /* 0x18 */
    u32 pad_1c;     /* 0x1C: unreferenced padding */
    f32 prev_accum_us;   /* 0x20 */
    f32 accum_us;        /* 0x24 */
    f32 smoothed_avg_us; /* 0x28 */
    u32 pad_2c;     /* 0x2C: unreferenced padding */
} CameraProfileTimer;

STATIC_ASSERT(sizeof(CameraProfileTimer) == 0x30U, "CameraProfileTimer size mismatch");
STATIC_ASSERT(offsetof(CameraProfileTimer, start_count) == 0x04U,
              "CameraProfileTimer start_count mismatch");
STATIC_ASSERT(offsetof(CameraProfileTimer, last_frame_tag) == 0x10U,
              "CameraProfileTimer last_frame_tag mismatch");
STATIC_ASSERT(offsetof(CameraProfileTimer, call_count) == 0x18U,
              "CameraProfileTimer call_count mismatch");
STATIC_ASSERT(offsetof(CameraProfileTimer, accum_us) == 0x24U,
              "CameraProfileTimer accum_us mismatch");
STATIC_ASSERT(offsetof(CameraProfileTimer, smoothed_avg_us) == 0x28U,
              "CameraProfileTimer smoothed_avg_us mismatch");

/* Single oscillator axis block inside a camera shake node (0x14 bytes). */
typedef struct CameraOscAxis {
    s32 mode;      /* 0x00 */
    f32 speed;     /* 0x04 */
    f32 rate;      /* 0x08 */
    f32 amplitude; /* 0x0C */
    f32 phase;     /* 0x10 */
} CameraOscAxis;

STATIC_ASSERT(sizeof(CameraOscAxis) == 0x14U, "CameraOscAxis size mismatch");

/* Three-axis camera shake node linked in manager shake lists (0x54 bytes). */
typedef struct CameraShakeNode {
    u32 next_addr;       /* 0x00 */
    u32 prev_addr;       /* 0x04 */
    s32 pad_08;         /* 0x08: unreferenced padding */
    s32 pad_0c;         /* 0x0C: unreferenced padding */
    s32 pad_10;         /* 0x10: unreferenced padding */
    f32 scale;           /* 0x14 */
    CameraOscAxis axis_x;/* 0x18 */
    CameraOscAxis axis_y;/* 0x2C */
    CameraOscAxis axis_z;/* 0x40 */
} CameraShakeNode;

STATIC_ASSERT(sizeof(CameraShakeNode) == 0x54U, "CameraShakeNode size mismatch");
STATIC_ASSERT(offsetof(CameraShakeNode, prev_addr) == 0x04U,
              "CameraShakeNode prev_addr mismatch");
STATIC_ASSERT(offsetof(CameraShakeNode, axis_x) == 0x18U,
              "CameraShakeNode axis_x mismatch");
STATIC_ASSERT(offsetof(CameraOscAxis, phase) == 0x10U, "CameraOscAxis phase mismatch");
STATIC_ASSERT(offsetof(CameraShakeNode, axis_y) == 0x2CU,
              "CameraShakeNode axis_y mismatch");
STATIC_ASSERT(offsetof(CameraShakeNode, axis_z) == 0x40U,
              "CameraShakeNode axis_z mismatch");

/* N64 RSP viewport scale/translate entry (16 bytes). */
typedef struct CameraViewportPair {
    u16 scale_x;     /* 0x00 */
    u16 scale_y;     /* 0x02 */
    u16 depth_scale; /* 0x04 */
    u16 pad_06;     /* 0x06: unreferenced padding */
    u16 trans_x;     /* 0x08 */
    u16 trans_y;     /* 0x0A */
    u16 trans_z;     /* 0x0C */
    u16 pad_0e;     /* 0x0E: unreferenced padding */
} CameraViewportPair;

STATIC_ASSERT(sizeof(CameraViewportPair) == 0x10U, "CameraViewportPair size mismatch");
STATIC_ASSERT(offsetof(CameraViewportPair, trans_x) == 0x08U,
              "CameraViewportPair trans_x mismatch");

/* Per-camera view state (0xF58 bytes). */
typedef struct CameraViewState {
    u32 pad_00;               /* 0x00: unreferenced padding */
    u32 next_addr;                 /* 0x004: link toward tail in active_views list */
    u8 pad_08[0x5CU];         /* 0x08: unreferenced padding */
    s32 floor_surface_id;          /* 0x064 */
    u8 pad_68[0x224U];        /* 0x68: unreferenced padding */
    f32 viewport_w;                /* 0x28C */
    f32 viewport_h;                /* 0x290 */
    f32 viewport_x;                /* 0x294 */
    f32 viewport_y;                /* 0x298 */
    u32 pad_29c;              /* 0x29C: unreferenced padding */
    CameraViewportPair viewports[2]; /* 0x2A0 */
    u8 pad_2c0[0x80U];        /* 0x2C0: unreferenced padding */
    BBox3f primary_bounds;         /* 0x340 */
    BBox3f secondary_bounds;       /* 0x358 */
    u8 pad_370[0x1B0U];       /* 0x370: unreferenced padding */
    u8 tint_rgba[4];               /* 0x520 */
    u8 pad_524[0x30U];        /* 0x524: unreferenced padding */
    u8 mission_script[0x9CU];      /* 0x554 */
    u8 pad_5f0[0x968U];       /* 0x5F0: unreferenced padding */
} CameraViewState;

STATIC_ASSERT(sizeof(CameraViewState) == 0xF58U, "CameraViewState size mismatch");
STATIC_ASSERT(offsetof(CameraViewState, next_addr) == 0x04U,
              "CameraViewState next_addr mismatch");
STATIC_ASSERT(offsetof(CameraViewState, floor_surface_id) == 0x64U,
              "CameraViewState floor_surface_id mismatch");
STATIC_ASSERT(offsetof(CameraViewState, viewport_w) == 0x28CU,
              "CameraViewState viewport_w mismatch");
STATIC_ASSERT(offsetof(CameraViewState, viewport_y) == 0x298U,
              "CameraViewState viewport_y mismatch");
STATIC_ASSERT(offsetof(CameraViewState, viewports) == 0x2A0U,
              "CameraViewState viewports mismatch");
STATIC_ASSERT(offsetof(CameraViewState, primary_bounds) == 0x340U,
              "CameraViewState primary_bounds mismatch");
STATIC_ASSERT(offsetof(CameraViewState, secondary_bounds) == 0x358U,
              "CameraViewState secondary_bounds mismatch");
STATIC_ASSERT(offsetof(CameraViewState, tint_rgba) == 0x520U,
              "CameraViewState tint_rgba mismatch");
STATIC_ASSERT(offsetof(CameraViewState, mission_script) == 0x554U,
              "CameraViewState mission_script mismatch");

/* Top-level camera system manager owning active views, primary view, and shake pools. */
typedef struct CameraManager {
    u32 cameras_alloc_addr;        /* 0x0000 */
    u32 cameras_data_addr;         /* 0x0004 */
    s32 camera_count;              /* 0x0008 */
    SwarmListHeader free_views;    /* 0x000C */
    SwarmListHeader active_views;  /* 0x0020 */
    u32 prev_view_count;           /* 0x0034 */
    s32 layout_change_timer;       /* 0x0038 */
    u32 pad_3c;               /* 0x3C: unreferenced padding */
    CameraViewState primary_view;  /* 0x0040 */
    u8 pad_f98[0x2C0U];       /* 0xF98: unreferenced padding */
    SwarmListHeader free_shakes;   /* 0x1258 */
    SwarmListHeader active_shakes; /* 0x126C */
    s32 shutdown_flag;             /* 0x1280 */
} CameraManager;

STATIC_ASSERT(offsetof(CameraManager, active_views) == 0x20U,
              "CameraManager active_views mismatch");
STATIC_ASSERT(offsetof(CameraManager, prev_view_count) == 0x34U,
              "CameraManager prev_view_count mismatch");
STATIC_ASSERT(offsetof(CameraManager, layout_change_timer) == 0x38U,
              "CameraManager layout_change_timer mismatch");
STATIC_ASSERT(offsetof(CameraManager, primary_view) == 0x40U,
              "CameraManager primary_view mismatch");
STATIC_ASSERT(offsetof(CameraManager, free_shakes) == 0x1258U,
              "CameraManager free_shakes mismatch");
STATIC_ASSERT(offsetof(CameraManager, active_shakes) == 0x126CU,
              "CameraManager active_shakes mismatch");
STATIC_ASSERT(offsetof(CameraManager, shutdown_flag) == 0x1280U,
              "CameraManager shutdown_flag mismatch");

#endif /* CAMERA_SPLITSCREEN_VIEWPORT_CULL_H */
