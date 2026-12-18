#ifndef RENDER_PARTICLE_QUAD_BILLBOARD_H
#define RENDER_PARTICLE_QUAD_BILLBOARD_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_FX_QUAD_LIST_COUNT     10
#define RENDER_FX_QUAD_POOL_CAPACITY  100U
#define RENDER_FX_VTX_RING_CAPACITY   300

#define RENDER_FX_TRAIL_FLAG_REF_A    0x01U
#define RENDER_FX_TRAIL_FLAG_REF_B    0x02U

/* 64-bit N64 RSP/RDP display list command packet. */
typedef struct RenderFxGbiCmd {
    u32 w0;
    u32 w1;
} RenderFxGbiCmd;

STATIC_ASSERT(sizeof(RenderFxGbiCmd) == 0x08U, "RenderFxGbiCmd size mismatch");

/* 16-byte N64 RSP vertex buffer entry. */
typedef struct RenderFxVtx {
    u8 raw[0x10];
} RenderFxVtx;

STATIC_ASSERT(sizeof(RenderFxVtx) == 0x10U, "RenderFxVtx size mismatch");

/* N64 RSP 16.16 fixed-point matrix with direct access to integer translation components. */
typedef struct RenderFxFixedMtx {
    u32 int_part[6];  /* 0x00: integer parts of rotation/scale rows 0..2 */
    s16 tx;           /* 0x18: integer translation X */
    s16 ty;           /* 0x1A: integer translation Y */
    s16 tz;           /* 0x1C: integer translation Z */
    s16 tw;           /* 0x1E: integer homogeneous W */
    u32 frac_part[8]; /* 0x20: fractional parts of rows 0..3 */
} RenderFxFixedMtx;

STATIC_ASSERT(sizeof(RenderFxFixedMtx) == 0x40U, "RenderFxFixedMtx size mismatch");
STATIC_ASSERT(offsetof(RenderFxFixedMtx, tx) == 0x18U, "RenderFxFixedMtx tx mismatch");
STATIC_ASSERT(offsetof(RenderFxFixedMtx, ty) == 0x1AU, "RenderFxFixedMtx ty mismatch");
STATIC_ASSERT(offsetof(RenderFxFixedMtx, tz) == 0x1CU, "RenderFxFixedMtx tz mismatch");
STATIC_ASSERT(offsetof(RenderFxFixedMtx, frac_part) == 0x20U, "RenderFxFixedMtx frac_part mismatch");

/* Intrusive doubly-linked billboard/quad particle node. */
typedef struct RenderFxQuadNode {
    struct RenderFxQuadNode *prev; /* 0x00: previous node in list */
    struct RenderFxQuadNode *next; /* 0x04: next node in list */
    RenderFxFixedMtx mtx;          /* 0x08: RSP modelview matrix */
    s32 tag;                       /* 0x48: owner/group identifier tag */
} RenderFxQuadNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxQuadNode) == 0x4CU, "RenderFxQuadNode size mismatch");
STATIC_ASSERT(offsetof(RenderFxQuadNode, mtx) == 0x08U, "RenderFxQuadNode mtx mismatch");
STATIC_ASSERT(offsetof(RenderFxQuadNode, tag) == 0x48U, "RenderFxQuadNode tag mismatch");
#endif

/* Descriptor block referenced at offset 0x100 of a trail owner actor. */
typedef struct RenderFxOwnerDesc {
    u8 pad_00[0x14]; /* 0x00: unreferenced padding */
    s32 use_alt_scale;    /* 0x14: nonzero selects alternate trail matrix scale */
} RenderFxOwnerDesc;

STATIC_ASSERT(offsetof(RenderFxOwnerDesc, use_alt_scale) == 0x14U, "RenderFxOwnerDesc use_alt_scale mismatch");

/* Actor/object owning active particle trails. */
typedef struct RenderFxOwner {
    u8 pad_00[0x100];           /* 0x00: unreferenced padding */
    const RenderFxOwnerDesc *desc_100; /* 0x100: trail scale descriptor */
    u8 pad_104[0x17];           /* 0x104: unreferenced padding */
    u8 ref_count_11b;                /* 0x11B: primary attachment refcount */
    u8 pad_11c[0xA1];           /* 0x11C: unreferenced padding */
    u8 ref_count_1bd;                /* 0x1BD: secondary attachment refcount */
} RenderFxOwner;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxOwner, desc_100) == 0x100U, "RenderFxOwner desc_100 mismatch");
STATIC_ASSERT(offsetof(RenderFxOwner, ref_count_11b) == 0x11BU, "RenderFxOwner ref_count_11b mismatch");
STATIC_ASSERT(offsetof(RenderFxOwner, ref_count_1bd) == 0x1BDU, "RenderFxOwner ref_count_1bd mismatch");
#endif

/* Trail effect configuration descriptor. */
typedef struct RenderFxTrailConfig {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 min_life;    /* 0x04: minimum remaining life on owner detach */
    u32 pad_08; /* 0x08: unreferenced padding */
    s32 bone_index;  /* 0x0C: bone matrix index in skeleton array */
} RenderFxTrailConfig;

STATIC_ASSERT(offsetof(RenderFxTrailConfig, min_life) == 0x04U, "RenderFxTrailConfig min_life mismatch");
STATIC_ASSERT(offsetof(RenderFxTrailConfig, bone_index) == 0x0CU, "RenderFxTrailConfig bone_index mismatch");

/* Intrusive trail node storing segment arc length. */
typedef struct RenderFxTrailNode {
    struct RenderFxTrailNode *prev; /* 0x00: previous node */
    struct RenderFxTrailNode *next; /* 0x04: next node */
    u8 pad_08[0xA4];           /* 0x08: unreferenced padding */
    f32 segment_len;                /* 0xAC: segment length contribution */
} RenderFxTrailNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxTrailNode, segment_len) == 0xACU, "RenderFxTrailNode segment_len mismatch");
#endif

/* Intrusive doubly-linked list header managed by ActorFx_Get_0068/0069. */
typedef struct RenderFxTrailNodeList {
    RenderFxTrailNode *head; /* 0x00: list head */
    RenderFxTrailNode *tail; /* 0x04: list tail */
    s32 count;               /* 0x08: node count */
} RenderFxTrailNodeList;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxTrailNodeList) == 0x0CU, "RenderFxTrailNodeList size mismatch");
#endif

/* Active ribbon/trail instance managed in RenderFxContext::trail_pool. */
typedef struct RenderFxTrail {
    struct RenderFxTrail *prev;        /* 0x00: previous trail */
    struct RenderFxTrail *next;        /* 0x04: next trail */
    const RenderFxTrailConfig *config; /* 0x08: trail config descriptor */
    u8 pad_0c[0x10];              /* 0x0C: unreferenced padding */
    RenderFxOwner *owner;              /* 0x1C: owning actor/object */
    u32 pad_20;                   /* 0x20: unreferenced padding */
    f32 life;                          /* 0x24: remaining active lifetime */
    u8 pad_28[0x14];              /* 0x28: unreferenced padding */
    u32 flags;                         /* 0x3C: trail attachment flags */
    RenderFxTrailNodeList nodes;       /* 0x40: active trail nodes */
    f32 total_length;                  /* 0x4C: total ribbon arc length */
} RenderFxTrail;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxTrail, config) == 0x08U, "RenderFxTrail config mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, owner) == 0x1CU, "RenderFxTrail owner mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, life) == 0x24U, "RenderFxTrail life mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, flags) == 0x3CU, "RenderFxTrail flags mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, nodes) == 0x40U, "RenderFxTrail nodes mismatch");
STATIC_ASSERT(offsetof(RenderFxTrail, total_length) == 0x4CU, "RenderFxTrail total_length mismatch");
#endif

/* Free/active pool header pair for trail instances (managed by ActorFx_Get_0071/0072). */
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

typedef void (*RenderFxTimerFn)(void *node);

/* Scheduled particle/effect callback node. */
typedef struct RenderFxTimerNode {
    struct RenderFxTimerNode *prev; /* 0x00: previous timer node */
    struct RenderFxTimerNode *next; /* 0x04: next timer node */
    f32 timer;                      /* 0x08: countdown seconds until next firing */
    f32 interval;                   /* 0x0C: reload interval between firings */
    s32 remaining_ticks;            /* 0x10: remaining firings before retirement */
    s32 user_data;                  /* 0x14: caller-supplied callback payload */
    RenderFxTimerFn callback;       /* 0x18: callback invoked on tick expiration */
} RenderFxTimerNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxTimerNode) == 0x1CU, "RenderFxTimerNode size mismatch");
STATIC_ASSERT(offsetof(RenderFxTimerNode, timer) == 0x08U, "RenderFxTimerNode timer mismatch");
STATIC_ASSERT(offsetof(RenderFxTimerNode, callback) == 0x18U, "RenderFxTimerNode callback mismatch");
#endif

/* Free/active pool header pair for scheduled effect timers. */
typedef struct RenderFxTimerPool {
    RenderFxTimerNode *free_head;   /* 0x00: free list head */
    RenderFxTimerNode *free_tail;   /* 0x04: free list tail */
    s32 free_count;                 /* 0x08: free list count */
    RenderFxTimerNode *active_head; /* 0x0C: active list head */
    RenderFxTimerNode *active_tail; /* 0x10: active list tail */
    s32 active_count;               /* 0x14: active list count */
} RenderFxTimerPool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxTimerPool) == 0x18U, "RenderFxTimerPool size mismatch");
STATIC_ASSERT(offsetof(RenderFxTimerPool, active_head) == 0x0CU, "RenderFxTimerPool active_head mismatch");
#endif

/* Global particle/ribbon render context (gRenderState_0107). */
typedef struct RenderFxContext {
    RenderFxVtx vtx_buffers[2][RENDER_FX_VTX_RING_CAPACITY]; /* 0x0000: double-buffered vertex ring */
    s32 vtx_remaining;                                       /* 0x2580: remaining vertex slots */
    u32 vtx_cursor;                                          /* 0x2584: current vertex write pointer */
    u8 pad_2588[0x4500];                                /* 0x2588: unreferenced padding */
    RenderFxTrailNodeList trail_node_pool;                   /* 0x6A88: free trail node pool */
    u8 pad_6a94[0xA80];                                 /* 0x6A94: unreferenced padding */
    RenderFxTrailPool trail_pool;                            /* 0x7514: trail instance pool */
    u8 pad_752c[0x54];                                  /* 0x752C: unreferenced padding */
    RenderFxTimerPool timer_pool;                            /* 0x7580: timer callback pool */
    u8 pad_7598[0x1F40];                                /* 0x7598: unreferenced padding */
    SwarmListHeader quad_lists[RENDER_FX_QUAD_LIST_COUNT];   /* 0x94D8: active quad buckets */
    SwarmListHeader free_quad_list;                          /* 0x95A0: free quad node list */
} RenderFxContext;

STATIC_ASSERT(offsetof(RenderFxContext, vtx_remaining) == 0x2580U, "RenderFxContext vtx_remaining mismatch");
STATIC_ASSERT(offsetof(RenderFxContext, vtx_cursor) == 0x2584U, "RenderFxContext vtx_cursor mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxContext, trail_node_pool) == 0x6A88U, "RenderFxContext trail_node_pool mismatch");
STATIC_ASSERT(offsetof(RenderFxContext, trail_pool) == 0x7514U, "RenderFxContext trail_pool mismatch");
STATIC_ASSERT(offsetof(RenderFxContext, timer_pool) == 0x7580U, "RenderFxContext timer_pool mismatch");
STATIC_ASSERT(offsetof(RenderFxContext, quad_lists) == 0x94D8U, "RenderFxContext quad_lists mismatch");
STATIC_ASSERT(offsetof(RenderFxContext, free_quad_list) == 0x95A0U, "RenderFxContext free_quad_list mismatch");
#endif

/* Screen blend/tint overlay state manipulated by RenderFx_Calc_0017..0019. */
typedef struct RenderFxScreenBlend {
    s32 mode_00;       /* 0x00: blend mode / owner parameter */
    s32 state;         /* 0x04: active blend state (0 = inactive) */
    u32 pad_08;   /* 0x08: unreferenced padding */
    s32 value_0c;      /* 0x0C: step parameter A */
    s32 value_10;      /* 0x10: step parameter B */
    f32 alpha;         /* 0x14: overlay alpha (0..255) */
    u32 pad_18[3]; /* 0x18: unreferenced padding */
    f32 intensity;     /* 0x24: blend intensity */
    u32 pad_28[3]; /* 0x28: unreferenced padding */
    Vec3f color;       /* 0x34: RGB blend color */
} RenderFxScreenBlend;

STATIC_ASSERT(offsetof(RenderFxScreenBlend, state) == 0x04U, "RenderFxScreenBlend state mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, value_0c) == 0x0CU, "RenderFxScreenBlend value_0c mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, value_10) == 0x10U, "RenderFxScreenBlend value_10 mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, alpha) == 0x14U, "RenderFxScreenBlend alpha mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, intensity) == 0x24U, "RenderFxScreenBlend intensity mismatch");
STATIC_ASSERT(offsetof(RenderFxScreenBlend, color) == 0x34U, "RenderFxScreenBlend color mismatch");

/* Fog/tint color table view rooted at kBootTable_0018. */
typedef struct RenderFxFogColorState {
    u32 active;  /* 0x00: fog/tint enable flag */
    Vec3f color; /* 0x04: RGB tint color components */
} RenderFxFogColorState;

STATIC_ASSERT(offsetof(RenderFxFogColorState, color) == 0x04U, "RenderFxFogColorState color mismatch");

/* Fog/tint scalar parameters view rooted at kBootTable_0020. */
typedef struct RenderFxFogParams {
    f32 intensity; /* 0x00: tint intensity */
    f32 alpha;     /* 0x04: tint alpha */
} RenderFxFogParams;

STATIC_ASSERT(offsetof(RenderFxFogParams, alpha) == 0x04U, "RenderFxFogParams alpha mismatch");

/* Pause/world gate word at the base of gWorldState_0098. */
typedef struct RenderFxWorldGate {
    s32 disabled;
} RenderFxWorldGate;

/* Frame step timing view rooted at kCameraTable_0008. */
typedef struct RenderFxFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;  /* 0x04: delta seconds for current tick */
} RenderFxFrameTiming;

STATIC_ASSERT(offsetof(RenderFxFrameTiming, frame_step) == 0x04U, "RenderFxFrameTiming frame_step mismatch");

#endif /* RENDER_PARTICLE_QUAD_BILLBOARD_H */
