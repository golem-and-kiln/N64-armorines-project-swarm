#ifndef RENDER_RIBBON_TRAIL_DL_BUILDER_H
#define RENDER_RIBBON_TRAIL_DL_BUILDER_H

#include "common.h"

/* Opaque frame render context passed through to vertex buffer allocation. */
typedef struct RenderDlFrameContext {
    u32 pad_00; /* 0x00: unreferenced padding */
} RenderDlFrameContext;

/* N64 RDP 64-bit display list command packet. */
typedef struct RenderDlCommand {
    u32 w0;
    u32 w1;
} RenderDlCommand;

STATIC_ASSERT(sizeof(RenderDlCommand) == 0x08U, "RenderDlCommand size mismatch");

/* 64-byte N64 fixed-point RSP matrix buffer. */
typedef struct RenderDlMtx {
    u32 words[16];
} RenderDlMtx;

STATIC_ASSERT(sizeof(RenderDlMtx) == 0x40U, "RenderDlMtx size mismatch");

/* 16-byte N64 RSP vertex buffer entry. */
typedef struct RenderDlVtx {
    u8 raw[0x10];
} RenderDlVtx;

STATIC_ASSERT(sizeof(RenderDlVtx) == 0x10U, "RenderDlVtx size mismatch");

/* Texture ROM address and byte-size descriptor (also used as texture ID slot). */
typedef struct RenderDlTexAssetDesc {
    s32 rom_addr;
    s32 size;
} RenderDlTexAssetDesc;

STATIC_ASSERT(sizeof(RenderDlTexAssetDesc) == 0x08U, "RenderDlTexAssetDesc size mismatch");

/* Texture header metadata returned via Boot_Update_0060. */
typedef struct RenderDlTexHeader {
    u8 format;
    u8 frame_div;
    u8 width_log2;
    u8 height_log2;
} RenderDlTexHeader;

STATIC_ASSERT(offsetof(RenderDlTexHeader, format) == 0x00U, "RenderDlTexHeader format mismatch");
STATIC_ASSERT(offsetof(RenderDlTexHeader, width_log2) == 0x02U, "RenderDlTexHeader width_log2 mismatch");
STATIC_ASSERT(offsetof(RenderDlTexHeader, height_log2) == 0x03U, "RenderDlTexHeader height_log2 mismatch");

/* Texture animation and header summary populated by Boot_Update_0060. */
typedef struct RenderDlTexInfo {
    s32 divisor0;
    s32 divisor1;
    RenderDlTexHeader *header;
} RenderDlTexInfo;

STATIC_ASSERT(offsetof(RenderDlTexInfo, divisor0) == 0x00U, "RenderDlTexInfo divisor0 mismatch");
STATIC_ASSERT(offsetof(RenderDlTexInfo, divisor1) == 0x04U, "RenderDlTexInfo divisor1 mismatch");
STATIC_ASSERT(offsetof(RenderDlTexInfo, header) == 0x08U, "RenderDlTexInfo header mismatch");

/* Trail ribbon configuration descriptor referenced by RenderDlTrailInstance. */
typedef struct RenderDlTrailConfig {
    u8 pad_00[0x12]; /* 0x00: unreferenced padding */
    u8 close_loop;
    u8 pad_13[3]; /* 0x13: unreferenced padding */
    u8 prim_r;
    u8 prim_g;
    u8 prim_b;
    u8 env_r;
    u8 env_g;
    u8 env_b;
    u8 uv_mode;
    u8 u_repeat;
    u8 pad_1e[3]; /* 0x1E: unreferenced padding */
    u8 radius_scale_a;
    u8 radius_scale_b;
    u8 ring_verts;
    u8 ring_profile[1];
} RenderDlTrailConfig;

STATIC_ASSERT(offsetof(RenderDlTrailConfig, close_loop) == 0x12U, "RenderDlTrailConfig close_loop mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailConfig, prim_r) == 0x16U, "RenderDlTrailConfig prim_r mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailConfig, env_r) == 0x19U, "RenderDlTrailConfig env_r mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailConfig, uv_mode) == 0x1CU, "RenderDlTrailConfig uv_mode mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailConfig, u_repeat) == 0x1DU, "RenderDlTrailConfig u_repeat mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailConfig, radius_scale_a) == 0x21U, "RenderDlTrailConfig radius_scale_a mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailConfig, radius_scale_b) == 0x22U, "RenderDlTrailConfig radius_scale_b mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailConfig, ring_verts) == 0x23U, "RenderDlTrailConfig ring_verts mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailConfig, ring_profile) == 0x24U, "RenderDlTrailConfig ring_profile mismatch");

/* Intrusive ribbon trail node containing double-buffered RSP matrices and arc length. */
typedef struct RenderDlTrailNode {
    struct RenderDlTrailNode *prev;
    struct RenderDlTrailNode *next;
    f32 life;
    u32 pad_0c[7]; /* 0x0C: unreferenced padding */
    RenderDlMtx mtx_buffers[2];
    f32 arc_fraction;
    f32 segment_len;
} RenderDlTrailNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlTrailNode, prev) == 0x00U, "RenderDlTrailNode prev mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, next) == 0x04U, "RenderDlTrailNode next mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, life) == 0x08U, "RenderDlTrailNode life mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, mtx_buffers) == 0x28U, "RenderDlTrailNode mtx_buffers mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, arc_fraction) == 0xA8U, "RenderDlTrailNode arc_fraction mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, segment_len) == 0xACU, "RenderDlTrailNode segment_len mismatch");
#endif

/* Active ribbon/trail effect instance passed to RenderDl_Update_0055. */
typedef struct RenderDlTrailInstance {
    u32 pad_00[2]; /* 0x00: unreferenced padding */
    RenderDlTrailConfig *config;
    u32 color_primary;
    u32 color_secondary;
    RenderDlTexAssetDesc tex_desc;
    u32 pad_1c[3]; /* 0x1C: unreferenced padding */
    f32 uv_scroll;
    u32 pad_2c[4]; /* 0x2C: unreferenced padding */
    u32 flags;
    RenderDlTrailNode *head;
    RenderDlTrailNode *tail;
    s32 node_count;
    f32 total_length;
} RenderDlTrailInstance;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlTrailInstance, config) == 0x08U, "RenderDlTrailInstance config mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, color_primary) == 0x0CU, "RenderDlTrailInstance color_primary mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, color_secondary) == 0x10U, "RenderDlTrailInstance color_secondary mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, tex_desc) == 0x14U, "RenderDlTrailInstance tex_desc mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, uv_scroll) == 0x28U, "RenderDlTrailInstance uv_scroll mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, flags) == 0x3CU, "RenderDlTrailInstance flags mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, head) == 0x40U, "RenderDlTrailInstance head mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, tail) == 0x44U, "RenderDlTrailInstance tail mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, total_length) == 0x4CU, "RenderDlTrailInstance total_length mismatch");
#endif

/* Ring mesh generation parameters passed to RenderDl_Update_0050. */
typedef struct RenderDlMeshParams {
    s32 ring_verts;
    u8 *ring_profile;
    u32 color_a;
    u32 color_b;
    f32 radius_a;
    f32 radius_b;
    f32 tex_u_scale;
    f32 tex_v_scale;
    f32 v_step;
} RenderDlMeshParams;

STATIC_ASSERT(offsetof(RenderDlMeshParams, ring_verts) == 0x00U, "RenderDlMeshParams ring_verts mismatch");

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlMeshParams, ring_profile) == 0x04U, "RenderDlMeshParams ring_profile mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, color_a) == 0x08U, "RenderDlMeshParams color_a mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, color_b) == 0x0CU, "RenderDlMeshParams color_b mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, radius_a) == 0x10U, "RenderDlMeshParams radius_a mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, radius_b) == 0x14U, "RenderDlMeshParams radius_b mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, tex_u_scale) == 0x18U, "RenderDlMeshParams tex_u_scale mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, tex_v_scale) == 0x1CU, "RenderDlMeshParams tex_v_scale mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, v_step) == 0x20U, "RenderDlMeshParams v_step mismatch");
#endif

#endif /* RENDER_RIBBON_TRAIL_DL_BUILDER_H */
