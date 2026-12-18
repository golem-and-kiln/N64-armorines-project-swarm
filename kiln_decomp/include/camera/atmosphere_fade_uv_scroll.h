#ifndef CAMERA_ATMOSPHERE_FADE_UV_SCROLL_H
#define CAMERA_ATMOSPHERE_FADE_UV_SCROLL_H

#include "common.h"
#include "types/swarm_structs.h"

#define CAMERA_LAYER_TEX_WRAP_LIMIT    28672.0f
#define CAMERA_LAYER_TEX_SCROLL_U      1.5360000133514404f
#define CAMERA_LAYER_TEX_SCROLL_V      3.072000026702881f
#define CAMERA_LAYER_TEX_SCROLL_SCALE  1.0f

#define CAMERA_LAYER_FLAG_CAM_Y        0x01U
#define CAMERA_LAYER_FLAG_FLOOR_Y      0x02U

#define CAMERA_LAYER_UV_SCALE_BASE     768.0f
#define CAMERA_LAYER_UV_TILE_HALF      7168.0f
#define CAMERA_LAYER_UV_TILE_LIMIT     14336.0f
#define CAMERA_LAYER_UV_FIXED_SPAN     16384.0
#define CAMERA_LAYER_AVG_QUARTER       0.25
#define CAMERA_LAYER_FADE_SPAN         0.75
#define CAMERA_LAYER_CENTER_HALF       0.5

#define CAMERA_LAYER_COMBINE_TINTED    0x20
#define CAMERA_LAYER_COMBINE_STD       0x21
#define CAMERA_LAYER_TEX_FMT_TINT_MIN  2U
#define CAMERA_LAYER_TEX_SHIFT         0xF
#define CAMERA_LAYER_QUAD_CORNER_COUNT 5
#define CAMERA_LAYER_TRI_COUNT         4
#define CAMERA_LAYER_TRI_VERTS         3
#define CAMERA_LAYER_FRAME_VERTS       15
#define CAMERA_LAYER_TC_SHIFT_STEP     0x7FFF

#define CAMERA_RDP_CMD_VTX_3           0x01003006U
#define CAMERA_RDP_CMD_TRI1_012        0x05000204U
#define CAMERA_RDP_CMD_PIPESYNC        0xE7000000U
#define CAMERA_RDP_CMD_SETENVCOLOR     0xFB000000U

/* Unsigned 32-bit scalar view over byte-typed boot global tables. */
typedef struct CameraWordSlot {
    u32 value;
} CameraWordSlot;

STATIC_ASSERT(sizeof(CameraWordSlot) == 0x04U, "CameraWordSlot size mismatch");

/* Frame timing table exposing the per-tick frame step. */
typedef struct CameraFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;  /* 0x04 */
} CameraFrameTiming;

STATIC_ASSERT(offsetof(CameraFrameTiming, frame_step) == 0x04U, "CameraFrameTiming frame_step mismatch");

/* N64 RDP 64-bit display list command packet. */
typedef struct CameraRdpCommand {
    u32 w0;
    u32 w1;
} CameraRdpCommand;

STATIC_ASSERT(sizeof(CameraRdpCommand) == 0x08U, "CameraRdpCommand size mismatch");

/* 16-byte N64 GBI vertex entry used for sky/atmospheric layer triangles. */
typedef struct CameraGbiVtx {
    s16 pos[3]; /* 0x00: XYZ position */
    u16 flag;   /* 0x06 */
    s16 tc[2];  /* 0x08: S10.5 texture coordinates */
    u8 rgba[4]; /* 0x0C: RGBA vertex color */
} CameraGbiVtx;

STATIC_ASSERT(sizeof(CameraGbiVtx) == 0x10U, "CameraGbiVtx size mismatch");
STATIC_ASSERT(offsetof(CameraGbiVtx, flag) == 0x06U, "CameraGbiVtx flag mismatch");
STATIC_ASSERT(offsetof(CameraGbiVtx, tc) == 0x08U, "CameraGbiVtx tc mismatch");
STATIC_ASSERT(offsetof(CameraGbiVtx, rgba) == 0x0CU, "CameraGbiVtx rgba mismatch");

/* Texture ROM address and byte-size descriptor passed to Boot_Update_0059/Boot_Dispatch_0056. */
typedef struct CameraTexAssetDesc {
    s32 rom_addr; /* 0x00 */
    s32 size;     /* 0x04 */
} CameraTexAssetDesc;

STATIC_ASSERT(sizeof(CameraTexAssetDesc) == 0x08U, "CameraTexAssetDesc size mismatch");

/* Texture header metadata populated via Boot_Update_0060. */
typedef struct CameraTexHeader {
    u8 format;      /* 0x00 */
    u8 frame_div;   /* 0x01 */
    u8 width_log2;  /* 0x02 */
    u8 height_log2; /* 0x03 */
    u8 lod_frac;    /* 0x04 */
    u8 sub_format;  /* 0x05 */
} CameraTexHeader;

STATIC_ASSERT(offsetof(CameraTexHeader, frame_div) == 0x01U, "CameraTexHeader frame_div mismatch");
STATIC_ASSERT(offsetof(CameraTexHeader, width_log2) == 0x02U, "CameraTexHeader width_log2 mismatch");
STATIC_ASSERT(offsetof(CameraTexHeader, height_log2) == 0x03U, "CameraTexHeader height_log2 mismatch");

/* Texture animation divisors and header summary returned by Boot_Update_0060. */
typedef struct CameraTexInfo {
    s32 divisor0;            /* 0x00 */
    s32 divisor1;            /* 0x04 */
    CameraTexHeader *header; /* 0x08 */
} CameraTexInfo;

STATIC_ASSERT(offsetof(CameraTexInfo, divisor1) == 0x04U, "CameraTexInfo divisor1 mismatch");
STATIC_ASSERT(offsetof(CameraTexInfo, header) == 0x08U, "CameraTexInfo header mismatch");

/* Atmospheric/surface layer configuration descriptor (0x2C bytes). */
typedef struct CameraLayerDesc {
    s16 texture_id;       /* 0x00 */
    u8 color_r;           /* 0x02 */
    u8 color_g;           /* 0x03 */
    u8 color_b;           /* 0x04 */
    u8 env_r;             /* 0x05 */
    u8 env_g;             /* 0x06 */
    u8 env_b;             /* 0x07 */
    f32 uv_scroll_speed;  /* 0x08 */
    f32 uv_scale;         /* 0x0C */
    f32 anim_speed;       /* 0x10 */
    f32 base_height;      /* 0x14 */
    f32 fade_range;       /* 0x18 */
    f32 cam_height_scale; /* 0x1C */
    f32 fade_rate;        /* 0x20 */
    u32 pad_24;          /* 0x24: unreferenced padding */
    u8 max_alpha;         /* 0x28 */
    u8 flags;             /* 0x29 */
    u8 pad_2a[2];    /* 0x2A: unreferenced padding */
} CameraLayerDesc;

STATIC_ASSERT(sizeof(CameraLayerDesc) == 0x2CU, "CameraLayerDesc size mismatch");
STATIC_ASSERT(offsetof(CameraLayerDesc, uv_scroll_speed) == 0x08U, "CameraLayerDesc uv_scroll_speed mismatch");
STATIC_ASSERT(offsetof(CameraLayerDesc, fade_rate) == 0x20U, "CameraLayerDesc fade_rate mismatch");
STATIC_ASSERT(offsetof(CameraLayerDesc, max_alpha) == 0x28U, "CameraLayerDesc max_alpha mismatch");
STATIC_ASSERT(offsetof(CameraLayerDesc, flags) == 0x29U, "CameraLayerDesc flags mismatch");

/* Active atmospheric/surface layer node with double-buffered triangle vertex pools. */
typedef struct CameraLayerNode {
    struct CameraLayerNode *prev;                             /* 0x00 */
    struct CameraLayerNode *next;                             /* 0x04 */
    u32 pad_08;                                          /* 0x08: unreferenced padding */
    CameraLayerDesc *desc;                                    /* 0x0C */
    u16 mask_bit;                                             /* 0x10 */
    u16 pad_12;                                          /* 0x12: unreferenced padding */
    CameraTexAssetDesc tex_desc;                              /* 0x14 */
    f32 tex_u;                                                /* 0x1C */
    f32 tex_v;                                                /* 0x20 */
    u32 pad_24;                                          /* 0x24: unreferenced padding */
    CameraGbiVtx frame_verts[2][CAMERA_LAYER_FRAME_VERTS];    /* 0x28 */
    f32 alpha_timer;                                          /* 0x208 */
    f32 phase;                                                /* 0x20C */
    f32 sort_depth;                                           /* 0x210 */
    f32 anim_speed_scale;                                     /* 0x214 */
    f32 tex_scale;                                            /* 0x218 */
    f32 y_offset;                                             /* 0x21C */
    f32 alpha_scale;                                          /* 0x220 */
} CameraLayerNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(CameraLayerNode) == 0x224U, "CameraLayerNode size mismatch");
STATIC_ASSERT(offsetof(CameraLayerNode, tex_desc) == 0x14U, "CameraLayerNode tex_desc mismatch");
STATIC_ASSERT(offsetof(CameraLayerNode, frame_verts) == 0x28U, "CameraLayerNode frame_verts mismatch");
STATIC_ASSERT(offsetof(CameraLayerNode, alpha_timer) == 0x208U, "CameraLayerNode alpha_timer mismatch");
STATIC_ASSERT(offsetof(CameraLayerNode, sort_depth) == 0x210U, "CameraLayerNode sort_depth mismatch");
STATIC_ASSERT(offsetof(CameraLayerNode, alpha_scale) == 0x220U, "CameraLayerNode alpha_scale mismatch");
#endif

/* Camera/view context supplying frustum corners, clip plane, and eye height. */
typedef struct CameraLayerContext {
    u8 pad_00[0x24U];                              /* 0x00: unreferenced padding */
    s32 disable_surface_offset;                         /* 0x24 */
    u8 pad_28[0xF4U];                              /* 0x28: unreferenced padding */
    f32 eye_height;                                     /* 0x11C */
    u8 pad_120[0x130U];                            /* 0x120: unreferenced padding */
    Vec3f frustum_pts[CAMERA_LAYER_QUAD_CORNER_COUNT];  /* 0x250 */
    u8 pad_28c[0x74U];                             /* 0x28C: unreferenced padding */
    Vec4f clip_plane;                                   /* 0x300 */
} CameraLayerContext;

STATIC_ASSERT(offsetof(CameraLayerContext, disable_surface_offset) == 0x24U,
              "CameraLayerContext disable_surface_offset mismatch");
STATIC_ASSERT(offsetof(CameraLayerContext, eye_height) == 0x11CU,
              "CameraLayerContext eye_height mismatch");
STATIC_ASSERT(offsetof(CameraLayerContext, frustum_pts) == 0x250U,
              "CameraLayerContext frustum_pts mismatch");
STATIC_ASSERT(offsetof(CameraLayerContext, clip_plane) == 0x300U,
              "CameraLayerContext clip_plane mismatch");

#endif /* CAMERA_ATMOSPHERE_FADE_UV_SCROLL_H */
