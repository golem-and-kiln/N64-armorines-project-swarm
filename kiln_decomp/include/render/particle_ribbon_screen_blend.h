#ifndef RENDER_PARTICLE_RIBBON_SCREEN_BLEND_H
#define RENDER_PARTICLE_RIBBON_SCREEN_BLEND_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_FX_MESH_RADIUS_SCALE      3.125f
#define RENDER_FX_MESH_SCALE_BASE        0.009999999776482582f
#define RENDER_FX_MESH_SCALE_ALT         0.29257142543792725f
#define RENDER_FX_ALPHA_MAX              255.0f

#define RENDER_FX_TRAIL_FLAG_REF_A       0x01U
#define RENDER_FX_TRAIL_FLAG_REF_B       0x02U
#define RENDER_FX_TRAIL_FLAG_SCALE       0x04U
#define RENDER_FX_TRAIL_FLAG_NODE_ATTACH 0x08U

#define RENDER_FX_OWNER_FLAG_SHARED      0x00010000U

#define RENDER_FX_GBI_VTX                0x01000000U
#define RENDER_FX_GBI_TRI2               0x06000000U
#define RENDER_FX_GBI_DL_END_NOOP        0xD7000000U
#define RENDER_FX_GBI_GEOMETRY_CLEAR     0xD9F8FB7FU
#define RENDER_FX_GBI_GEOMETRY_SET       0xD9FFFFFFU
#define RENDER_FX_GBI_MTX_LOAD           0xDA380003U
#define RENDER_FX_GBI_SETOTHERMODE_H_A   0xE3000A01U
#define RENDER_FX_GBI_SETOTHERMODE_H_B   0xE3000C00U
#define RENDER_FX_GBI_PIPESYNC           0xE7000000U

/* 64-bit N64 RSP/RDP display-list command packet. */
typedef struct RenderFxGbiCmd {
    u32 w0;
    u32 w1;
} RenderFxGbiCmd;

STATIC_ASSERT(sizeof(RenderFxGbiCmd) == 0x08U, "RenderFxGbiCmd size mismatch");

/* 64-byte N64 fixed-point RSP matrix buffer. */
typedef struct RenderFxFixedMtx {
    u32 words[16];
} RenderFxFixedMtx;

STATIC_ASSERT(sizeof(RenderFxFixedMtx) == 0x40U, "RenderFxFixedMtx size mismatch");

/* 16-byte N64 RSP vertex buffer entry. */
typedef struct RenderFxVtx {
    u8 raw[0x10];
} RenderFxVtx;

STATIC_ASSERT(sizeof(RenderFxVtx) == 0x10U, "RenderFxVtx size mismatch");

/* Untextured trail ring mesh parameters passed to RenderDl_Update_0049. */
typedef struct RenderFxMeshParams {
    s32 ring_verts;         /* 0x00: vertex count per cross-section ring */
    const u8 *ring_profile; /* 0x04: profile byte array from RenderFxTrailConfig */
    u32 color_a;            /* 0x08: primary RGBA color */
    u32 color_b;            /* 0x0C: secondary RGBA color */
    f32 radius_a;           /* 0x10: primary ring radius */
    f32 radius_b;           /* 0x14: secondary ring radius */
} RenderFxMeshParams;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxMeshParams, ring_verts) == 0x00U, "RenderFxMeshParams ring_verts mismatch");
STATIC_ASSERT(offsetof(RenderFxMeshParams, ring_profile) == 0x04U, "RenderFxMeshParams ring_profile mismatch");
STATIC_ASSERT(offsetof(RenderFxMeshParams, color_a) == 0x08U, "RenderFxMeshParams color_a mismatch");
STATIC_ASSERT(offsetof(RenderFxMeshParams, color_b) == 0x0CU, "RenderFxMeshParams color_b mismatch");
STATIC_ASSERT(offsetof(RenderFxMeshParams, radius_a) == 0x10U, "RenderFxMeshParams radius_a mismatch");
STATIC_ASSERT(offsetof(RenderFxMeshParams, radius_b) == 0x14U, "RenderFxMeshParams radius_b mismatch");
#endif

/* Texture animation summary passed to RenderFx_Dispatch_0002. */
typedef struct RenderFxTexInfo {
    s32 frame_count; /* 0x00: number of texture animation frames */
} RenderFxTexInfo;

/* Descriptor block referenced at offset 0x100 of a trail owner actor. */
typedef struct RenderFxOwnerDesc {
    u32 flags_00;       /* 0x00: owner capability flags */
    u32 pad_04[4]; /* 0x04: unreferenced padding */
    s32 use_alt_scale;  /* 0x14: nonzero selects alternate trail matrix scale */
} RenderFxOwnerDesc;

STATIC_ASSERT(offsetof(RenderFxOwnerDesc, flags_00) == 0x00U, "RenderFxOwnerDesc flags_00 mismatch");
STATIC_ASSERT(offsetof(RenderFxOwnerDesc, use_alt_scale) == 0x14U, "RenderFxOwnerDesc use_alt_scale mismatch");

/* Actor/object owning active particle trails. */
typedef struct RenderFxOwner {
    u16 pad_00;                   /* 0x00: unreferenced padding */
    u16 id_02;                         /* 0x02: sub-owner identifier */
    u8 pad_04[0x4C];              /* 0x04: unreferenced padding */
    RenderFxFixedMtx mtx_buffers[2];   /* 0x50: double-buffered RSP matrices */
    u8 pad_d0[0x30];              /* 0xD0: unreferenced padding */
    const RenderFxOwnerDesc *desc_100; /* 0x100: trail descriptor */
    u8 pad_104[0x10];             /* 0x104: unreferenced padding */
    void *parent_114;                  /* 0x114: parent owner for shared trails */
    u8 pad_118[0x03];             /* 0x118: unreferenced padding */
    u8 ref_count_11b;                  /* 0x11B: primary attachment refcount */
    u8 pad_11c[0xA1];             /* 0x11C: unreferenced padding */
    u8 ref_count_1bd;                  /* 0x1BD: secondary attachment refcount */
} RenderFxOwner;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxOwner, id_02) == 0x02U, "RenderFxOwner id_02 mismatch");
STATIC_ASSERT(offsetof(RenderFxOwner, mtx_buffers) == 0x50U, "RenderFxOwner mtx_buffers mismatch");
STATIC_ASSERT(offsetof(RenderFxOwner, desc_100) == 0x100U, "RenderFxOwner desc_100 mismatch");
STATIC_ASSERT(offsetof(RenderFxOwner, parent_114) == 0x114U, "RenderFxOwner parent_114 mismatch");
STATIC_ASSERT(offsetof(RenderFxOwner, ref_count_11b) == 0x11BU, "RenderFxOwner ref_count_11b mismatch");
STATIC_ASSERT(offsetof(RenderFxOwner, ref_count_1bd) == 0x1BDU, "RenderFxOwner ref_count_1bd mismatch");
#endif

/* Trail effect configuration descriptor. */
typedef struct RenderFxTrailConfig {
    f32 initial_life;       /* 0x00: initial trail lifetime */
    f32 min_life;           /* 0x04: minimum remaining life on owner detach */
    f32 node_life;          /* 0x08: node lifetime */
    s32 bone_index;         /* 0x0C: bone matrix index */
    s16 tex_id;             /* 0x10: texture asset index (-1 for untextured) */
    u8 close_loop;          /* 0x12: nonzero closes the ring quad strip */
    u8 pad_13[0x0B];   /* 0x13: unreferenced padding */
    u8 tex_anim_mode;       /* 0x1E: texture frame selection mode (0..5) */
    u8 color_primary_idx;   /* 0x1F: index into kRenderTable_0005 */
    u8 color_secondary_idx; /* 0x20: index into kRenderTable_0005 */
    u8 radius_scale_a;      /* 0x21: primary radius scale */
    u8 radius_scale_b;      /* 0x22: secondary radius scale */
    u8 ring_verts;          /* 0x23: vertices per cross-section ring */
    u8 ring_profile[1];     /* 0x24: cross-section profile table */
} RenderFxTrailConfig;

STATIC_ASSERT(offsetof(RenderFxTrailConfig, initial_life) == 0x00U, "RenderFxTrailConfig initial_life mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, min_life) == 0x04U, "RenderFxTrailConfig min_life mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, node_life) == 0x08U, "RenderFxTrailConfig node_life mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, tex_id) == 0x10U, "RenderFxTrailConfig tex_id mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, close_loop) == 0x12U, "RenderFxTrailConfig close_loop mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, tex_anim_mode) == 0x1EU, "RenderFxTrailConfig tex_anim_mode mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, color_primary_idx) == 0x1FU, "RenderFxTrailConfig color_primary_idx mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, color_secondary_idx) == 0x20U, "RenderFxTrailConfig color_secondary_idx mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, radius_scale_a) == 0x21U, "RenderFxTrailConfig radius_scale_a mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, radius_scale_b) == 0x22U, "RenderFxTrailConfig radius_scale_b mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, ring_verts) == 0x23U, "RenderFxTrailConfig ring_verts mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, ring_profile) == 0x24U, "RenderFxTrailConfig ring_profile mismatch");

/* Intrusive trail node storing transform, double-buffered matrices, and arc length. */
typedef struct RenderFxTrailNode {
    struct RenderFxTrailNode *prev;  /* 0x00: previous node */
    struct RenderFxTrailNode *next;  /* 0x04: next node */
    f32 life;                        /* 0x08: remaining node lifetime */
    u32 pad_0c;                 /* 0x0C: unreferenced padding */
    Vec3f pos;                       /* 0x10: node world position */
    Vec3f scale;                     /* 0x1C: node scale vector */
    RenderFxFixedMtx mtx_buffers[2]; /* 0x28: double-buffered RSP matrices */
    f32 arc_fraction;                /* 0xA8: normalized arc length */
    f32 segment_len;                 /* 0xAC: segment length contribution */
    uintptr_t owner_b0;              /* 0xB0: attached sub-owner pointer or -1 sentinel */
} RenderFxTrailNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxTrailNode, life) == 0x08U, "RenderFxTrailNode life mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailNode, pos) == 0x10U, "RenderFxTrailNode pos mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailNode, scale) == 0x1CU, "RenderFxTrailNode scale mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailNode, mtx_buffers) == 0x28U, "RenderFxTrailNode mtx_buffers mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailNode, segment_len) == 0xACU, "RenderFxTrailNode segment_len mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailNode, owner_b0) == 0xB0U, "RenderFxTrailNode owner_b0 mismatch");
#endif

/* Intrusive doubly-linked list header for trail nodes. */
typedef struct RenderFxTrailNodeList {
    RenderFxTrailNode *head; /* 0x00: list head */
    RenderFxTrailNode *tail; /* 0x04: list tail */
    s32 count;               /* 0x08: node count */
} RenderFxTrailNodeList;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxTrailNodeList) == 0x0CU, "RenderFxTrailNodeList size mismatch");
#endif

/* Texture asset descriptor embedded in RenderFxTrail. */
typedef struct RenderFxTexAssetDesc {
    s32 rom_addr;
    s32 size;
} RenderFxTexAssetDesc;

/* Active ribbon/trail instance managed in RenderFxContext::trail_pool. */
typedef struct RenderFxTrail {
    struct RenderFxTrail *prev;        /* 0x00: previous trail */
    struct RenderFxTrail *next;        /* 0x04: next trail */
    const RenderFxTrailConfig *config; /* 0x08: trail config descriptor */
    u32 color_primary;                 /* 0x0C: primary RGBA color */
    u32 color_secondary;               /* 0x10: secondary RGBA color */
    RenderFxTexAssetDesc tex_desc;     /* 0x14: texture asset descriptor */
    void *owner;                       /* 0x1C: owning actor/object */
    s32 owner_sub_id;                  /* 0x20: sub-owner identifier or -1 */
    f32 life;                          /* 0x24: remaining active lifetime */
    f32 uv_scroll;                     /* 0x28: texture UV scroll offset */
    f32 frame_limit_2c;                /* 0x2C: clamped frame count limit */
    f32 anim_frame_30;                 /* 0x30: texture animation frame time */
    s32 tex_index_34;                  /* 0x34: texture ID (-1 if untextured) */
    s32 fixed_frame_38;                /* 0x38: cached random texture frame (-1 unset) */
    u32 flags;                         /* 0x3C: trail attachment flags */
    RenderFxTrailNodeList nodes;       /* 0x40: active trail nodes */
    f32 total_length;                  /* 0x4C: total ribbon arc length */
    s32 idle_frames;                   /* 0x50: consecutive idle frame count, cleared on trail init */
} RenderFxTrail;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxTrail, config) == 0x08U, "RenderFxTrail config mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, tex_desc) == 0x14U, "RenderFxTrail tex_desc mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, owner) == 0x1CU, "RenderFxTrail owner mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, owner_sub_id) == 0x20U, "RenderFxTrail owner_sub_id mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, life) == 0x24U, "RenderFxTrail life mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, frame_limit_2c) == 0x2CU, "RenderFxTrail frame_limit_2c mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, anim_frame_30) == 0x30U, "RenderFxTrail anim_frame_30 mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, tex_index_34) == 0x34U, "RenderFxTrail tex_index_34 mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, fixed_frame_38) == 0x38U, "RenderFxTrail fixed_frame_38 mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, flags) == 0x3CU, "RenderFxTrail flags mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, nodes) == 0x40U, "RenderFxTrail nodes mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, total_length) == 0x4CU, "RenderFxTrail total_length mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, idle_frames) == 0x50U, "RenderFxTrail idle_frames mismatch");
#endif

/* Free/active pool header pair for trail instances. */
typedef struct RenderFxTrailPool {
    RenderFxTrail *free_head;   /* 0x00: free list head */
    RenderFxTrail *free_tail;   /* 0x04: free list tail */
    s32 free_count;             /* 0x08: free list count */
    RenderFxTrail *active_head; /* 0x0C: active list head */
    RenderFxTrail *active_tail; /* 0x10: active list tail */
    s32 active_count;           /* 0x14: active list count */
} RenderFxTrailPool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxTrailPool) == 0x18U, "RenderFxTrailPool size mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailPool, active_head) == 0x0CU, "RenderFxTrailPool active_head mismatch");
#endif

/* Subset of global particle/ribbon render context (gRenderState_0107). */
typedef struct RenderFxContext {
    u8 pad_0000[0x7514];     /* 0x0000: unreferenced padding */
    RenderFxTrailPool trail_pool; /* 0x7514: trail instance pool */
} RenderFxContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxContext, trail_pool) == 0x7514U, "RenderFxContext trail_pool mismatch");
#endif

/* Screen blend/tint script state updated by RenderFx_Dispatch_0006. */
typedef struct RenderFxScreenBlend {
    s32 mode_00;         /* 0x00: blend mode / owner parameter */
    s32 state;           /* 0x04: active interpreter/interpolation state */
    f32 timer;           /* 0x08: countdown or elapsed interpolation timer */
    f32 *script_base;    /* 0x0C: start of float opcode stream */
    f32 *script_cursor;  /* 0x10: current instruction pointer */
    f32 alpha;           /* 0x14: overlay alpha (0..255) */
    f32 alpha_start;     /* 0x18: alpha lerp start */
    f32 alpha_end;       /* 0x1C: alpha lerp end */
    f32 alpha_duration;  /* 0x20: alpha lerp duration */
    f32 intensity;       /* 0x24: blend intensity (0..255) */
    f32 intensity_start; /* 0x28: intensity lerp start */
    f32 intensity_end;   /* 0x2C: intensity lerp end */
    f32 lerp_duration;   /* 0x30: color/intensity lerp duration */
    Vec3f color;         /* 0x34: RGB blend color (0..255) */
    u32 pad_40;     /* 0x40: unreferenced padding */
    Vec3f color_start;   /* 0x44: RGB lerp start */
    u32 pad_50;     /* 0x50: unreferenced padding */
    Vec3f color_end;     /* 0x54: RGB lerp end */
} RenderFxScreenBlend;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxScreenBlend, state) == 0x04U, "RenderFxScreenBlend state mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, timer) == 0x08U, "RenderFxScreenBlend timer mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, script_base) == 0x0CU, "RenderFxScreenBlend script_base mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, script_cursor) == 0x10U, "RenderFxScreenBlend script_cursor mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, alpha) == 0x14U, "RenderFxScreenBlend alpha mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, alpha_duration) == 0x20U, "RenderFxScreenBlend alpha_duration mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, intensity) == 0x24U, "RenderFxScreenBlend intensity mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, lerp_duration) == 0x30U, "RenderFxScreenBlend lerp_duration mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, color) == 0x34U, "RenderFxScreenBlend color mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, color_start) == 0x44U, "RenderFxScreenBlend color_start mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, color_end) == 0x54U, "RenderFxScreenBlend color_end mismatch");
#endif

/* Fog/tint color state rooted at kBootTable_0018. */
typedef struct RenderFxFogColorState {
    u32 active; /* 0x00: fog/tint mode flags */
    f32 red;    /* 0x04: red tint component */
} RenderFxFogColorState;

STATIC_ASSERT(offsetof(RenderFxFogColorState, red) == 0x04U, "RenderFxFogColorState red mismatch");

/* Fog/tint green/blue channels rooted at gBootFloat_0019. */
typedef struct RenderFxFogColorGb {
    f32 green; /* 0x00: green tint component */
    f32 blue;  /* 0x04: blue tint component */
} RenderFxFogColorGb;

STATIC_ASSERT(offsetof(RenderFxFogColorGb, blue) == 0x04U, "RenderFxFogColorGb blue mismatch");

/* Fog/tint scalar parameters rooted at kBootTable_0020. */
typedef struct RenderFxFogParams {
    f32 intensity; /* 0x00: tint intensity */
    f32 alpha;     /* 0x04: tint alpha */
} RenderFxFogParams;

STATIC_ASSERT(offsetof(RenderFxFogParams, alpha) == 0x04U, "RenderFxFogParams alpha mismatch");

/* Frame step timing view rooted at kCameraTable_0008. */
typedef struct RenderFxFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;  /* 0x04: delta seconds for current tick */
} RenderFxFrameTiming;

STATIC_ASSERT(offsetof(RenderFxFrameTiming, frame_step) == 0x04U, "RenderFxFrameTiming frame_step mismatch");

#endif /* RENDER_PARTICLE_RIBBON_SCREEN_BLEND_H */
