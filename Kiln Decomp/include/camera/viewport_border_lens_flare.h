#ifndef CAMERA_VIEWPORT_BORDER_LENS_FLARE_H
#define CAMERA_VIEWPORT_BORDER_LENS_FLARE_H

#include "common.h"
#include "types/swarm_structs.h"

#define CAMERA_RDP_PIPESYNC            0xE7000000U
#define CAMERA_RDP_SETOTHERMODE_H      0xE3000A01U
#define CAMERA_RDP_SETOTHERMODE_H_FL   0xE3001201U
#define CAMERA_RDP_SETOTHERMODE_H_VAL  0x00300000U
#define CAMERA_RDP_SETCOMBINE          0xFCFFFFFFU
#define CAMERA_RDP_SETCOMBINE_VAL      0xFFFE793CU
#define CAMERA_RDP_SETOTHERMODE_L      0xE200001CU
#define CAMERA_RDP_SETOTHERMODE_L_FL   0x00002000U
#define CAMERA_RDP_SETFILLCOLOR        0xF7000000U
#define CAMERA_RDP_FILLCOLOR_BLACK     0x00010001U
#define CAMERA_RDP_FILLRECT            0xF6000000U
#define CAMERA_RDP_SETENVCOLOR         0xFB000000U

#define CAMERA_TEXT_MODE_INACTIVE      0
#define CAMERA_TEXT_MODE_QUEUED        1
#define CAMERA_TEXT_MODE_FADEIN        2
#define CAMERA_TEXT_MODE_HOLD          3
#define CAMERA_TEXT_MODE_FADEOUT       4
#define CAMERA_TEXT_ALPHA_OPAQUE       0xFF
#define CAMERA_TEXT_ALPHA_STEP_IN      0x1F
#define CAMERA_TEXT_ALPHA_STEP_OUT     0x1F
#define CAMERA_TEXT_ALPHA_STEP_FAST    0x3F
#define CAMERA_TEXT_DURATION_DEFAULT   15.0f
#define CAMERA_TEXT_Y_BOTTOM_PAD       0x50
#define CAMERA_TEXT_TOP_RATIO          0.8100000023841858f
#define CAMERA_TEXT_LINE_SPACING_PX    9.0f
#define CAMERA_TEXT_FADE_RATE_INV      0.06666666666666667
#define CAMERA_TEXT_HALF_PI            1.5707963267948966
#define CAMERA_TEXT_ALPHA_SCALE_F      255.0f
#define CAMERA_TEXT_UNIT_SCALE         1.0f
#define CAMERA_TEXT_HALF_SCALE         0.5
#define CAMERA_TEXT_SCALE_X_NORM       0.0020833334419876337f
#define CAMERA_TEXT_SCALE_Y_NORM       0.0027777778450399637f
#define CAMERA_TEXT_SPLIT_X_DAMP       0.8
#define CAMERA_TEXT_BOTTOM_MARGIN      60.0
#define CAMERA_TEXT_ALPHA_TO_HALF_PI   0.006159985595274104
#define CAMERA_TEXT_ICON_SHIFT_X       40.0
#define CAMERA_TEXT_LINE_ADVANCE_Y     16.0
#define CAMERA_TEXT_ICON_COLOR         0x64
#define CAMERA_TEXT_EXPIRE_HUD_ARG     0x96

#define CAMERA_FLARE_COUNT             7
#define CAMERA_FLARE_RADIUS_QUARTER    0.25
#define CAMERA_FLARE_STEP_SCALE        0.4
#define CAMERA_FLARE_EDGE_MARGIN       35.20000076293945f
#define CAMERA_FLARE_CENTER_SIZE       2.0f
#define CAMERA_FLARE_SIZE_INV_32       0.03125f
#define CAMERA_FLARE_EXTENT_SCALE      0.550000011920929f
#define CAMERA_FLARE_EXTENT_PX         16.0f
#define CAMERA_FLARE_WHITE_RGB         0xFFFFFF00U

/* Signed 32-bit scalar slot for reading/writing single-word globals declared as byte tables. */
typedef struct CameraWordSlot {
    s32 value;
} CameraWordSlot;

STATIC_ASSERT(sizeof(CameraWordSlot) == 0x04U, "CameraWordSlot size mismatch");

/* Frame timing table exposing the per-tick frame step. */
typedef struct CameraFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;  /* 0x04 */
} CameraFrameTiming;

STATIC_ASSERT(offsetof(CameraFrameTiming, frame_step) == 0x04U, "CameraFrameTiming frame_step mismatch");

/* 64-bit N64 RDP display list command entry. */
typedef struct CameraRdpCommand {
    u32 w0;
    u32 w1;
} CameraRdpCommand;

STATIC_ASSERT(sizeof(CameraRdpCommand) == 0x08U, "CameraRdpCommand size mismatch");

/* Overlay text node allocated from the camera manager pool (0x44 bytes). */
typedef struct CameraTextNode {
    u32 next_addr;    /* 0x00 */
    u32 prev_addr;    /* 0x04 */
    f32 timer;        /* 0x08 */
    f32 duration;     /* 0x0C */
    f32 alpha;        /* 0x10 */
    s32 mode;         /* 0x14 */
    s32 alpha_byte;   /* 0x18 */
    s32 tag;          /* 0x1C */
    s32 is_last_line; /* 0x20 */
    u32 text_addr;    /* 0x24 */
    f32 fade_timer;   /* 0x28 */
    s32 aux_state;    /* 0x2C: cleared to 0 on text node enqueue */
    f32 pos_x;        /* 0x30 */
    f32 pos_y;        /* 0x34 */
    f32 scale_x;      /* 0x38 */
    f32 scale_y;      /* 0x3C */
    s32 alert_msg_id; /* 0x40: HUD alert message/icon ID propagated to kCameraTable_0004 */
} CameraTextNode;

STATIC_ASSERT(sizeof(CameraTextNode) == 0x44U, "CameraTextNode size mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, timer) == 0x08U, "CameraTextNode timer mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, duration) == 0x0CU, "CameraTextNode duration mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, alpha) == 0x10U, "CameraTextNode alpha mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, mode) == 0x14U, "CameraTextNode mode mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, alpha_byte) == 0x18U, "CameraTextNode alpha_byte mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, tag) == 0x1CU, "CameraTextNode tag mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, is_last_line) == 0x20U, "CameraTextNode is_last_line mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, text_addr) == 0x24U, "CameraTextNode text_addr mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, fade_timer) == 0x28U, "CameraTextNode fade_timer mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, pos_x) == 0x30U, "CameraTextNode pos_x mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, pos_y) == 0x34U, "CameraTextNode pos_y mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, scale_x) == 0x38U, "CameraTextNode scale_x mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, scale_y) == 0x3CU, "CameraTextNode scale_y mismatch");
STATIC_ASSERT(offsetof(CameraTextNode, alert_msg_id) == 0x40U, "CameraTextNode alert_msg_id mismatch");

/* Per-camera view state owning viewport bounds and active overlay text list. */
typedef struct CameraViewState {
    u8 pad_00[0x28CU];      /* 0x00: unreferenced padding */
    f32 viewport_w;               /* 0x28C */
    f32 viewport_h;               /* 0x290 */
    f32 viewport_x;               /* 0x294 */
    f32 viewport_y;               /* 0x298 */
    u8 pad_29c[0xC24U];      /* 0x29C: unreferenced padding */
    SwarmListHeader active_texts; /* 0xEC0 */
} CameraViewState;

STATIC_ASSERT(offsetof(CameraViewState, viewport_w) == 0x28CU, "CameraViewState viewport_w mismatch");
STATIC_ASSERT(offsetof(CameraViewState, viewport_y) == 0x298U, "CameraViewState viewport_y mismatch");
STATIC_ASSERT(offsetof(CameraViewState, active_texts) == 0xEC0U, "CameraViewState active_texts mismatch");

/* Top-level camera system manager owning the free overlay text pool. */
typedef struct CameraManager {
    u8 pad_00[0xFA4U];     /* 0x00: unreferenced padding */
    SwarmListHeader free_texts; /* 0xFA4 */
} CameraManager;

STATIC_ASSERT(offsetof(CameraManager, free_texts) == 0xFA4U, "CameraManager free_texts mismatch");

/* Lens flare element size table (7 floats). */
typedef struct CameraFlareSizeTable {
    f32 items[CAMERA_FLARE_COUNT];
} CameraFlareSizeTable;

STATIC_ASSERT(sizeof(CameraFlareSizeTable) == 0x1CU, "CameraFlareSizeTable size mismatch");

/* Lens flare element base alpha table (7 integers). */
typedef struct CameraFlareAlphaTable {
    s32 items[CAMERA_FLARE_COUNT];
} CameraFlareAlphaTable;

STATIC_ASSERT(sizeof(CameraFlareAlphaTable) == 0x1CU, "CameraFlareAlphaTable size mismatch");

/* Lens flare RGB color entry. */
typedef struct CameraFlareColor {
    s32 r;
    s32 g;
    s32 b;
} CameraFlareColor;

/* Lens flare element RGB color table (7 entries). */
typedef struct CameraFlareColorTable {
    CameraFlareColor items[CAMERA_FLARE_COUNT];
} CameraFlareColorTable;

STATIC_ASSERT(sizeof(CameraFlareColorTable) == 0x54U, "CameraFlareColorTable size mismatch");

#endif /* CAMERA_VIEWPORT_BORDER_LENS_FLARE_H */
