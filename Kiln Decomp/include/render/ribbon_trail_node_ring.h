#ifndef RENDER_RIBBON_TRAIL_NODE_RING_H
#define RENDER_RIBBON_TRAIL_NODE_RING_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_DL_PROXIMITY_SQ_THRESHOLD 65536.0f
#define RENDER_DL_MESH_SCALE_BASE        0.009999999776482582f
#define RENDER_DL_MESH_SCALE_ALT         0.29257142543792725f
#define RENDER_DL_ARC_SCROLL_STEP        0.004999999888241291f
#define RENDER_DL_PI                     3.1415927410125732f
#define RENDER_DL_HALF                   0.5f
#define RENDER_DL_NODE_RETIRE_LIFE       (-3.0f)

#define RENDER_DL_TRAIL_FLAG_USE_OWNER_ALPHA 0x00000001U
#define RENDER_DL_TRAIL_FLAG_ANIM_TIMESCALE  0x00000002U
#define RENDER_DL_TRAIL_FLAG_STORE_SCALES    0x00000004U
#define RENDER_DL_TRAIL_FLAG_DETACH_TIMEOUT  0x00000008U

#define RENDER_DL_OWNER_FLAG_SKIP_DETACH     0x00000200U
#define RENDER_DL_DETACH_TIMEOUT_FRAMES      3
#define RENDER_DL_UV_MODE_NORMALIZED         0U
#define RENDER_DL_DETACH_COPY_SENTINEL       ((uintptr_t)-1)

/* Entity tested for proximity against scene entries and active player actors. */
typedef struct RenderDlAlertEntity {
    u32 pad_00; /* 0x00: unreferenced padding */
    Vec3f pos;
    u8 pad_10[0x104]; /* 0x10: unreferenced padding */
    void *owner;
    u8 pad_118[0x18]; /* 0x118: unreferenced padding */
    s16 proximity_flag;
} RenderDlAlertEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlAlertEntity, pos) == 0x04U, "RenderDlAlertEntity pos mismatch");
STATIC_ASSERT(offsetof(RenderDlAlertEntity, owner) == 0x114U, "RenderDlAlertEntity owner mismatch");
STATIC_ASSERT(offsetof(RenderDlAlertEntity, proximity_flag) == 0x130U, "RenderDlAlertEntity proximity_flag mismatch");
#endif

/* Scene registry world entry referenced by gSceneRegistry::entries_dfc. */
typedef struct RenderDlWorldEntry {
    u32 pad_00; /* 0x00: unreferenced padding */
    Vec3f pos;
    u8 pad_10[0x144]; /* 0x10: unreferenced padding */
    s32 active;
} RenderDlWorldEntry;

STATIC_ASSERT(offsetof(RenderDlWorldEntry, pos) == 0x04U, "RenderDlWorldEntry pos mismatch");
STATIC_ASSERT(offsetof(RenderDlWorldEntry, active) == 0x154U, "RenderDlWorldEntry active mismatch");

/* Subset of gSceneRegistry storing proximity-checkable world entries. */
typedef struct RenderDlSceneRegistry {
    u8 pad_00[0xDFC]; /* 0x00: unreferenced padding */
    RenderDlWorldEntry *entries_dfc[0x40];
    s32 entry_count_efc;
} RenderDlSceneRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlSceneRegistry, entries_dfc) == 0xDFCU, "RenderDlSceneRegistry entries_dfc mismatch");
STATIC_ASSERT(offsetof(RenderDlSceneRegistry, entry_count_efc) == 0xEFCU, "RenderDlSceneRegistry entry_count_efc mismatch");
#endif

/* Intrusive player/actor record linked from gAnimState_0048. */
typedef struct RenderDlPlayerActor {
    u32 pad_00; /* 0x00: unreferenced padding */
    Vec3f pos;
    u8 pad_10[0x56C]; /* 0x10: unreferenced padding */
    s32 active;
    u8 pad_580[0x790]; /* 0x580: unreferenced padding */
    struct RenderDlPlayerActor *next;
} RenderDlPlayerActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlPlayerActor, pos) == 0x04U, "RenderDlPlayerActor pos mismatch");
STATIC_ASSERT(offsetof(RenderDlPlayerActor, active) == 0x57CU, "RenderDlPlayerActor active mismatch");
STATIC_ASSERT(offsetof(RenderDlPlayerActor, next) == 0xD10U, "RenderDlPlayerActor next mismatch");
#endif

/* Frame timing block stored at the start of kCameraTable_0008. */
typedef struct RenderDlFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;
} RenderDlFrameTiming;

STATIC_ASSERT(offsetof(RenderDlFrameTiming, frame_step) == 0x04U, "RenderDlFrameTiming frame_step mismatch");

/* Camera/view context carrying the orientation matrix at offset 0x190. */
typedef struct RenderDlCameraView {
    u8 pad_00[0x190]; /* 0x00: unreferenced padding */
    Matrix4f view_mtx;
} RenderDlCameraView;

STATIC_ASSERT(offsetof(RenderDlCameraView, view_mtx) == 0x190U, "RenderDlCameraView view_mtx mismatch");

/* 64-byte N64 fixed-point RSP matrix buffer. */
typedef struct RenderDlFixedMtx {
    u32 words[16];
} RenderDlFixedMtx;

STATIC_ASSERT(sizeof(RenderDlFixedMtx) == 0x40U, "RenderDlFixedMtx size mismatch");

/* Type descriptor referenced at offset 0x100 of an attached emitter entity. */
typedef struct RenderDlAttachTypeDesc {
    u8 pad_00[0x14]; /* 0x00: unreferenced padding */
    s32 use_alt_scale;
} RenderDlAttachTypeDesc;

STATIC_ASSERT(offsetof(RenderDlAttachTypeDesc, use_alt_scale) == 0x14U, "RenderDlAttachTypeDesc use_alt_scale mismatch");

/* Emitter entity attached to a trail node via RenderDlTrailNode::attach_entity. */
typedef struct RenderDlAttachEntity {
    u8 pad_00[0x50]; /* 0x00: unreferenced padding */
    RenderDlFixedMtx mtx_slots[2];
    u8 pad_d0[0x30]; /* 0xD0: unreferenced padding */
    const RenderDlAttachTypeDesc *type_desc;
} RenderDlAttachEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlAttachEntity, mtx_slots) == 0x50U, "RenderDlAttachEntity mtx_slots mismatch");
STATIC_ASSERT(offsetof(RenderDlAttachEntity, type_desc) == 0x100U, "RenderDlAttachEntity type_desc mismatch");
#endif

/* Owning actor referenced by RenderDlTrailInstance::owner. */
typedef struct RenderDlTrailOwner {
    u8 pad_00[0xE0]; /* 0x00: unreferenced padding */
    u32 flags;
} RenderDlTrailOwner;

STATIC_ASSERT(offsetof(RenderDlTrailOwner, flags) == 0xE0U, "RenderDlTrailOwner flags mismatch");

/* Ribbon/trail configuration descriptor referenced by RenderDlTrailInstance. */
typedef struct RenderDlTrailConfig {
    f32 init_life;
    f32 min_life;
    f32 node_life;
    u8 pad_0c[0x10]; /* 0x0C: unreferenced padding */
    u8 uv_mode;
} RenderDlTrailConfig;

STATIC_ASSERT(offsetof(RenderDlTrailConfig, init_life) == 0x00U, "RenderDlTrailConfig init_life mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailConfig, min_life) == 0x04U, "RenderDlTrailConfig min_life mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailConfig, node_life) == 0x08U, "RenderDlTrailConfig node_life mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailConfig, uv_mode) == 0x1CU, "RenderDlTrailConfig uv_mode mismatch");

/* Intrusive ribbon trail node with position, scale, double-buffered matrices, and arc length. */
typedef struct RenderDlTrailNode {
    struct RenderDlTrailNode *prev;
    struct RenderDlTrailNode *next;
    f32 life;
    u32 pad_0c; /* 0x0C: unreferenced padding */
    Vec3f pos;
    Vec3f scales;
    RenderDlFixedMtx mtx_buffers[2];
    f32 arc_fraction;
    f32 segment_len;
    RenderDlAttachEntity *attach_entity;
} RenderDlTrailNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlTrailNode, prev) == 0x00U, "RenderDlTrailNode prev mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, next) == 0x04U, "RenderDlTrailNode next mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, life) == 0x08U, "RenderDlTrailNode life mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, pos) == 0x10U, "RenderDlTrailNode pos mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, scales) == 0x1CU, "RenderDlTrailNode scales mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, mtx_buffers) == 0x28U, "RenderDlTrailNode mtx_buffers mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, arc_fraction) == 0xA8U, "RenderDlTrailNode arc_fraction mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, segment_len) == 0xACU, "RenderDlTrailNode segment_len mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailNode, attach_entity) == 0xB0U, "RenderDlTrailNode attach_entity mismatch");
#endif

/* Active ribbon/trail effect instance. */
typedef struct RenderDlTrailInstance {
    u32 pad_00[2]; /* 0x00: unreferenced padding */
    const RenderDlTrailConfig *config;
    u32 pad_0c[4]; /* 0x0C: unreferenced padding */
    RenderDlTrailOwner *owner;
    u32 pad_20; /* 0x20: unreferenced padding */
    f32 life;
    f32 uv_scroll;
    f32 frame_limit_2c; /* 0x2C: texture animation frame limit (enabled when >= 0) */
    f32 timer_30;       /* 0x30: texture animation frame timer */
    u32 pad_34[2]; /* 0x34: unreferenced padding */
    u32 flags;
    RenderDlTrailNode *head;
    RenderDlTrailNode *tail;
    s32 node_count;
    f32 total_length;
    s32 idle_frames;
} RenderDlTrailInstance;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlTrailInstance, config) == 0x08U, "RenderDlTrailInstance config mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, owner) == 0x1CU, "RenderDlTrailInstance owner mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, life) == 0x24U, "RenderDlTrailInstance life mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, uv_scroll) == 0x28U, "RenderDlTrailInstance uv_scroll mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, frame_limit_2c) == 0x2CU, "RenderDlTrailInstance frame_limit_2c mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, timer_30) == 0x30U, "RenderDlTrailInstance timer_30 mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, flags) == 0x3CU, "RenderDlTrailInstance flags mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, head) == 0x40U, "RenderDlTrailInstance head mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, tail) == 0x44U, "RenderDlTrailInstance tail mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, node_count) == 0x48U, "RenderDlTrailInstance node_count mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, total_length) == 0x4CU, "RenderDlTrailInstance total_length mismatch");
STATIC_ASSERT(offsetof(RenderDlTrailInstance, idle_frames) == 0x50U, "RenderDlTrailInstance idle_frames mismatch");
#endif

/* 20-byte ring basis vector entry indexed by RenderDlRingVertexDesc. */
typedef struct RenderDlRingVec {
    Vec3f pos;
    u32 pad_0c[2]; /* 0x0C: unreferenced padding */
} RenderDlRingVec;

STATIC_ASSERT(sizeof(RenderDlRingVec) == 0x14U, "RenderDlRingVec size mismatch");

/* 12-byte ring vertex interpolation entry (ABGR colors + basis indices). */
typedef struct RenderDlRingVertexDesc {
    u8 color_a[4];
    u8 color_b[4];
    u16 idx_a;
    u16 idx_b;
} RenderDlRingVertexDesc;

STATIC_ASSERT(sizeof(RenderDlRingVertexDesc) == 0x0CU, "RenderDlRingVertexDesc size mismatch");
STATIC_ASSERT(offsetof(RenderDlRingVertexDesc, idx_a) == 0x08U, "RenderDlRingVertexDesc idx_a mismatch");
STATIC_ASSERT(offsetof(RenderDlRingVertexDesc, idx_b) == 0x0AU, "RenderDlRingVertexDesc idx_b mismatch");

/* Ring mesh generation parameters passed to RenderDl_Update_0049 and RenderDl_Update_0050. */
typedef struct RenderDlMeshParams {
    s32 ring_verts;
    const RenderDlRingVertexDesc *ring_profile;
    const RenderDlRingVec *ring_vecs_a;
    const RenderDlRingVec *ring_vecs_b;
    f32 radius_a;
    f32 radius_b;
    f32 tex_u_scale;
    f32 tex_v_scale;
    f32 v_step;
} RenderDlMeshParams;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderDlMeshParams, ring_verts) == 0x00U, "RenderDlMeshParams ring_verts mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, ring_profile) == 0x04U, "RenderDlMeshParams ring_profile mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, ring_vecs_a) == 0x08U, "RenderDlMeshParams ring_vecs_a mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, ring_vecs_b) == 0x0CU, "RenderDlMeshParams ring_vecs_b mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, radius_a) == 0x10U, "RenderDlMeshParams radius_a mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, radius_b) == 0x14U, "RenderDlMeshParams radius_b mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, tex_u_scale) == 0x18U, "RenderDlMeshParams tex_u_scale mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, tex_v_scale) == 0x1CU, "RenderDlMeshParams tex_v_scale mismatch");
STATIC_ASSERT(offsetof(RenderDlMeshParams, v_step) == 0x20U, "RenderDlMeshParams v_step mismatch");
#endif

/* 16-byte N64 RSP Vtx_t vertex output entry. */
typedef struct RenderDlVtx {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} RenderDlVtx;

STATIC_ASSERT(sizeof(RenderDlVtx) == 0x10U, "RenderDlVtx size mismatch");
STATIC_ASSERT(offsetof(RenderDlVtx, tc) == 0x08U, "RenderDlVtx tc mismatch");
STATIC_ASSERT(offsetof(RenderDlVtx, cn) == 0x0CU, "RenderDlVtx cn mismatch");

#endif /* RENDER_RIBBON_TRAIL_NODE_RING_H */
