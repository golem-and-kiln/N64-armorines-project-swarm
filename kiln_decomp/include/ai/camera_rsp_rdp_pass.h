#ifndef AI_CAMERA_RSP_RDP_PASS_H
#define AI_CAMERA_RSP_RDP_PASS_H

#include "common.h"
#include "types/swarm_structs.h"

#define AI_BEHAVIOR_RSP_DL                      0xDE000000U
#define AI_BEHAVIOR_RSP_MTX_PROJ_LOAD           0xDA380007U
#define AI_BEHAVIOR_RSP_MW_PERSPNORM            0xDB0E0000U
#define AI_BEHAVIOR_RSP_MW_FOG                  0xDB080000U
#define AI_BEHAVIOR_RSP_MOVEMEM_VP              0xDC080008U
#define AI_BEHAVIOR_RSP_MOVEMEM_LOOKATX         0xDC08000AU
#define AI_BEHAVIOR_RSP_MOVEMEM_LOOKATY         0xDC08030AU
#define AI_BEHAVIOR_RSP_GEOM_SET_ALL            0xD9FFFFFFU
#define AI_BEHAVIOR_RSP_GEOM_FOG                0x00010000U

#define AI_BEHAVIOR_RDP_PIPESYNC                0xE7000000U
#define AI_BEHAVIOR_RDP_SETSCISSOR              0xED000000U
#define AI_BEHAVIOR_RDP_SETCIMG_RGBA16          0xFF100000U
#define AI_BEHAVIOR_RDP_SETFILLCOLOR            0xF7000000U
#define AI_BEHAVIOR_RDP_SETFOGCOLOR             0xF8000000U
#define AI_BEHAVIOR_RDP_FILLRECT                0xF6000000U
#define AI_BEHAVIOR_RDP_SETOTHERMODE_TEXTFILT   0xE3001201U
#define AI_BEHAVIOR_RDP_TEXTFILT_BILERP         0x00002000U
#define AI_BEHAVIOR_RDP_SETOTHERMODE_CYC        0xE3000A01U
#define AI_BEHAVIOR_RDP_CYC_FILL                0x00300000U
#define AI_BEHAVIOR_RDP_CYC_2CYCLE              0x00100000U
#define AI_BEHAVIOR_RDP_SETOTHERMODE_RGBDITHER  0xE3001801U
#define AI_BEHAVIOR_RDP_SETOTHERMODE_ADITHER    0xE3001A01U
#define AI_BEHAVIOR_RDP_ADITHER_NOTPATTERN      0x00000010U
#define AI_BEHAVIOR_RDP_FILL_MAX_DEPTH          0xFFFCFFFCU

#define AI_BEHAVIOR_FOG_COLOR_NO_OVERRIDE       0x0000FF00U
#define AI_BEHAVIOR_FOG_MAX_DEPTH               1000
#define AI_BEHAVIOR_FOG_HALF_RANGE              500
#define AI_BEHAVIOR_FOG_MUL_NUMERATOR           0x1F400
#define AI_BEHAVIOR_CLEAR_PASS_TOKEN            0x14

#define AI_BEHAVIOR_SUBPIXEL_SCALE_F            4.0f
#define AI_BEHAVIOR_SUBPIXEL_SCALE_D            4.0
#define AI_BEHAVIOR_VP_QUARTER_SCALE_D          0.25

/* Signed 32-bit scalar slot for reading word globals declared as byte arrays. */
typedef struct AiBehaviorIntSlot {
    s32 value;
} AiBehaviorIntSlot;

STATIC_ASSERT(sizeof(AiBehaviorIntSlot) == 0x04U, "AiBehaviorIntSlot size mismatch");

/* Unsigned 16-bit scalar slot for reading halfword globals declared as byte arrays. */
typedef struct AiBehaviorU16Slot {
    u16 value;
} AiBehaviorU16Slot;

STATIC_ASSERT(sizeof(AiBehaviorU16Slot) == 0x02U, "AiBehaviorU16Slot size mismatch");

/* N64 RSP/RDP 64-bit display list command entry. */
typedef struct AiBehaviorRdpCommand {
    u32 w0;
    u32 w1;
} AiBehaviorRdpCommand;

STATIC_ASSERT(sizeof(AiBehaviorRdpCommand) == 0x08U, "AiBehaviorRdpCommand size mismatch");

/* Active render target state holding the framebuffer address at offset 0x110. */
typedef struct AiBehaviorRenderTarget {
    u8 pad_00[0x110U]; /* 0x00: unreferenced padding */
    u32 color_image_addr;   /* 0x110 */
} AiBehaviorRenderTarget;

STATIC_ASSERT(offsetof(AiBehaviorRenderTarget, color_image_addr) == 0x110U,
              "AiBehaviorRenderTarget color_image_addr mismatch");

/* N64 RSP viewport scale/translate entry (16 bytes). */
typedef struct AiBehaviorViewport {
    s16 scale_x;     /* 0x00 */
    s16 scale_y;     /* 0x02 */
    s16 depth_scale; /* 0x04 */
    s16 pad_06;     /* 0x06: unreferenced padding */
    s16 trans_x;     /* 0x08 */
    s16 trans_y;     /* 0x0A */
    s16 trans_z;     /* 0x0C */
    s16 pad_0e;     /* 0x0E: unreferenced padding */
} AiBehaviorViewport;

STATIC_ASSERT(sizeof(AiBehaviorViewport) == 0x10U, "AiBehaviorViewport size mismatch");
STATIC_ASSERT(offsetof(AiBehaviorViewport, trans_x) == 0x08U,
              "AiBehaviorViewport trans_x mismatch");
STATIC_ASSERT(offsetof(AiBehaviorViewport, trans_y) == 0x0AU,
              "AiBehaviorViewport trans_y mismatch");

/* N64 RSP 4x4 fixed-point matrix storage (64 bytes). */
typedef struct AiBehaviorFixedMtx {
    u32 words[16];
} AiBehaviorFixedMtx;

STATIC_ASSERT(sizeof(AiBehaviorFixedMtx) == 0x40U, "AiBehaviorFixedMtx size mismatch");

/* N64 RSP 16-byte Light structure used as half of a LookAt pair. */
typedef struct AiBehaviorLight {
    u8 bytes[0x10U];
} AiBehaviorLight;

STATIC_ASSERT(sizeof(AiBehaviorLight) == 0x10U, "AiBehaviorLight size mismatch");

/* N64 RSP LookAt structure containing X and Y look-at directional light entries. */
typedef struct AiBehaviorLookAt {
    AiBehaviorLight light_x; /* 0x00 */
    AiBehaviorLight light_y; /* 0x10 */
} AiBehaviorLookAt;

STATIC_ASSERT(sizeof(AiBehaviorLookAt) == 0x20U, "AiBehaviorLookAt size mismatch");
STATIC_ASSERT(offsetof(AiBehaviorLookAt, light_y) == 0x10U,
              "AiBehaviorLookAt light_y mismatch");

/* Per-camera viewport, projection, look-at, and fog state passed to Ai_Update_0057. */
typedef struct AiBehaviorCameraView {
    u8 pad_00[0x0CU];          /* 0x00: unreferenced padding */
    f32 active_scale_x;             /* 0x00C */
    f32 active_scale_y;             /* 0x010 */
    u8 pad_14[0x54U];          /* 0x14: unreferenced padding */
    u16 persp_norm;                 /* 0x068 */
    u8 pad_6a[0x9EU];          /* 0x6A: unreferenced padding */
    f32 vp_scale_x;                 /* 0x108 */
    f32 vp_scale_y;                 /* 0x10C */
    u8 pad_110[0x17CU];        /* 0x110: unreferenced padding */
    f32 viewport_w;                 /* 0x28C */
    f32 viewport_h;                 /* 0x290 */
    f32 viewport_x;                 /* 0x294 */
    f32 viewport_y;                 /* 0x298 */
    u32 pad_29c;               /* 0x29C: unreferenced padding */
    AiBehaviorViewport viewports[2]; /* 0x2A0 */
    u8 pad_2c0[0xC0U];         /* 0x2C0: unreferenced padding */
    AiBehaviorFixedMtx proj_mtx[2]; /* 0x380 */
    AiBehaviorLookAt lookat[2];     /* 0x400 */
    u8 pad_440[0xE0U];         /* 0x440: unreferenced padding */
    u8 fog_color_r;                 /* 0x520 */
    u8 fog_color_g;                 /* 0x521 */
    u8 fog_color_b;                 /* 0x522 */
    u8 fog_color_a;                 /* 0x523 */
    u8 pad_524[0x1AU];         /* 0x524: unreferenced padding */
    u16 fog_near;                   /* 0x53E */
} AiBehaviorCameraView;

STATIC_ASSERT(offsetof(AiBehaviorCameraView, active_scale_x) == 0x00CU,
              "AiBehaviorCameraView active_scale_x mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, active_scale_y) == 0x010U,
              "AiBehaviorCameraView active_scale_y mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, persp_norm) == 0x068U,
              "AiBehaviorCameraView persp_norm mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, vp_scale_x) == 0x108U,
              "AiBehaviorCameraView vp_scale_x mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, vp_scale_y) == 0x10CU,
              "AiBehaviorCameraView vp_scale_y mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, viewport_w) == 0x28CU,
              "AiBehaviorCameraView viewport_w mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, viewport_h) == 0x290U,
              "AiBehaviorCameraView viewport_h mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, viewport_x) == 0x294U,
              "AiBehaviorCameraView viewport_x mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, viewport_y) == 0x298U,
              "AiBehaviorCameraView viewport_y mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, viewports) == 0x2A0U,
              "AiBehaviorCameraView viewports mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, proj_mtx) == 0x380U,
              "AiBehaviorCameraView proj_mtx mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, lookat) == 0x400U,
              "AiBehaviorCameraView lookat mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, fog_color_r) == 0x520U,
              "AiBehaviorCameraView fog_color_r mismatch");
STATIC_ASSERT(offsetof(AiBehaviorCameraView, fog_near) == 0x53EU,
              "AiBehaviorCameraView fog_near mismatch");

#endif /* AI_CAMERA_RSP_RDP_PASS_H */
