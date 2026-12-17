#ifndef RENDER_POLY_PATHFIND_SWEEP_CLEAR_H
#define RENDER_POLY_PATHFIND_SWEEP_CLEAR_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_FX_ACTOR_KIND_ACTIVE      1U
#define RENDER_FX_ACTOR_CLEAR_STATE_MASK 0x00030000U

#define RENDER_FX_POLY_FLOOR_FLAG        0x0001U
#define RENDER_FX_POLY_VISITED_FLAG      0x8000U

#define RENDER_FX_SCENE_CHECK_FLAG       0x00004000U

#define RENDER_FX_CONFIG_SINGLE_STEP     0x00000004U
#define RENDER_FX_CONFIG_USE_PHYSICS     0x00004000U
#define RENDER_FX_CONFIG_TRIPLE_STEP     0x00200000U
#define RENDER_FX_CONFIG_STOP_ON_HIT     0x00800000U
#define RENDER_FX_CONFIG_NO_FLOOR_SNAP   0x01000000U

#define RENDER_FX_RESP_NONE              0
#define RENDER_FX_RESP_ADJUST            1
#define RENDER_FX_RESP_HIT_A             2
#define RENDER_FX_RESP_HIT_B             3

#define RENDER_FX_MAX_PATH_NODES         150
#define RENDER_FX_MIN_PATH_DEPTH         3
#define RENDER_FX_MAX_SWEEP_ITERS        100

typedef void (*RenderFxSweepStepFn)(void *sweep_ctx);

/* World event enable gate rooted at gWorldState_0098. */
typedef struct RenderFxWorldGate {
    s32 disabled; /* 0x00: non-zero disables world-event triggers */
} RenderFxWorldGate;

/* Boot configuration word rooted at kBootTable_0028. */
typedef struct RenderFxBootConfig {
    u32 flags; /* 0x00: global traversal/pathfinding option flags */
} RenderFxBootConfig;

/* Frame timing descriptor rooted at kCameraTable_0008. */
typedef struct RenderFxFrameTiming {
    u32 pad_00; /* 0x00: unreferenced padding */
    f32 frame_step;  /* 0x04: per-frame time scale */
} RenderFxFrameTiming;

STATIC_ASSERT(offsetof(RenderFxFrameTiming, frame_step) == 0x04U, "RenderFxFrameTiming frame_step mismatch");

/* Navigation/collision triangle polygon with vertices and neighbor links. */
typedef struct RenderFxNavPoly {
    u16 material_id;                  /* 0x00: surface material table index */
    u16 flags;                        /* 0x02: polygon surface/traversal flags */
    Vec3f *verts[3];                  /* 0x04: triangle corner vertex pointers */
    struct RenderFxNavPoly *neighbors[3]; /* 0x10: adjacent polygon per edge */
    u32 pad_1c;                  /* 0x1C: unreferenced padding */
} RenderFxNavPoly;

STATIC_ASSERT(offsetof(RenderFxNavPoly, flags) == 0x02U, "RenderFxNavPoly flags mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxNavPoly) == 0x20U, "RenderFxNavPoly size mismatch");
STATIC_ASSERT(offsetof(RenderFxNavPoly, verts) == 0x04U, "RenderFxNavPoly verts mismatch");
STATIC_ASSERT(offsetof(RenderFxNavPoly, neighbors) == 0x10U, "RenderFxNavPoly neighbors mismatch");
#endif

/* Actor state updated during world-event, pathfinding, and sweep collision calls. */
typedef struct RenderFxActor {
    u8 kind;                    /* 0x00: actor kind tag */
    u8 pad_01[3];          /* 0x01: unreferenced padding */
    Vec3f pos;                  /* 0x04: world position */
    RenderFxNavPoly *poly;      /* 0x10: current floor polygon */
    u32 pad_14;            /* 0x14: unreferenced padding */
    Vec3f vel;                  /* 0x18: current linear velocity */
    u32 pad_24[6];         /* 0x24: unreferenced padding */
    s32 state_3c;               /* 0x3C: active state guard cleared on sweep */
    u32 pad_40[68];        /* 0x40: unreferenced padding */
    u32 state_flags_150;        /* 0x150: actor state flags / world-event sub-block */
} RenderFxActor;

STATIC_ASSERT(offsetof(RenderFxActor, pos) == 0x04U, "RenderFxActor pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxActor, poly) == 0x10U, "RenderFxActor poly mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, vel) == 0x18U, "RenderFxActor vel mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, state_3c) == 0x3CU, "RenderFxActor state_3c mismatch");
STATIC_ASSERT(offsetof(RenderFxActor, state_flags_150) == 0x150U, "RenderFxActor state_flags_150 mismatch");
#endif

/* Scene registry entry returned by RenderSet_Update_0012. */
typedef struct RenderFxSceneEntry {
    u32 pad_00[8]; /* 0x00: unreferenced padding */
    f32 height_20;      /* 0x20: height threshold for alternate drag selection */
    u32 pad_24[8]; /* 0x24: unreferenced padding */
    u32 flags_44;       /* 0x44: scene surface flags */
} RenderFxSceneEntry;

STATIC_ASSERT(offsetof(RenderFxSceneEntry, height_20) == 0x20U, "RenderFxSceneEntry height_20 mismatch");
STATIC_ASSERT(offsetof(RenderFxSceneEntry, flags_44) == 0x44U, "RenderFxSceneEntry flags_44 mismatch");

/* Movement/collision configuration passed to RenderFx_Update_0078. */
typedef struct RenderFxMoveConfig {
    u32 flags_00;    /* 0x00: physics and sweep behavior flags */
    s8 slot_04;      /* 0x04: floor clamp mode for primary hit reference */
    s8 slot_05;      /* 0x05: floor snap enable and secondary clamp mode */
    u8 pad_06[2]; /* 0x06: unreferenced padding */
    f32 gravity_08;  /* 0x08: vertical acceleration */
    f32 restitution_0c; /* 0x0C: bounce restitution scale */
    f32 scale_10;    /* 0x10: initial velocity damping factor when active */
    f32 drag_14;     /* 0x14: default linear drag coefficient */
    f32 alt_drag_18; /* 0x18: alternate linear drag below scene height */
} RenderFxMoveConfig;

STATIC_ASSERT(offsetof(RenderFxMoveConfig, flags_00) == 0x00U, "RenderFxMoveConfig flags_00 mismatch");
STATIC_ASSERT(offsetof(RenderFxMoveConfig, slot_04) == 0x04U, "RenderFxMoveConfig slot_04 mismatch");
STATIC_ASSERT(offsetof(RenderFxMoveConfig, slot_05) == 0x05U, "RenderFxMoveConfig slot_05 mismatch");
STATIC_ASSERT(offsetof(RenderFxMoveConfig, gravity_08) == 0x08U, "RenderFxMoveConfig gravity_08 mismatch");
STATIC_ASSERT(offsetof(RenderFxMoveConfig, scale_10) == 0x10U, "RenderFxMoveConfig scale_10 mismatch");
STATIC_ASSERT(offsetof(RenderFxMoveConfig, drag_14) == 0x14U, "RenderFxMoveConfig drag_14 mismatch");
STATIC_ASSERT(offsetof(RenderFxMoveConfig, alt_drag_18) == 0x18U, "RenderFxMoveConfig alt_drag_18 mismatch");

/* Scratch hit/velocity buffer pointed to by gAnimState_0031. */
typedef struct RenderFxAnimScratch {
    u32 pad_00[2];  /* 0x00: unreferenced padding */
    u32 vec_08;          /* 0x08: primary hit output marker */
    u32 pad_0c[36]; /* 0x0C: unreferenced padding */
    u32 stop_on_hit_flag_9c; /* 0x9C: early-exit flag checked when stop-on-hit is set */
    u32 slot_a0;         /* 0xA0: edge hit output marker */
    u32 pad_a4[13]; /* 0xA4: unreferenced padding */
    Vec3f vel_d8;        /* 0xD8: integrated actor velocity copy */
} RenderFxAnimScratch;

STATIC_ASSERT(offsetof(RenderFxAnimScratch, vec_08) == 0x08U, "RenderFxAnimScratch vec_08 mismatch");
STATIC_ASSERT(offsetof(RenderFxAnimScratch, stop_on_hit_flag_9c) == 0x9CU, "RenderFxAnimScratch stop_on_hit_flag_9c mismatch");
STATIC_ASSERT(offsetof(RenderFxAnimScratch, slot_a0) == 0xA0U, "RenderFxAnimScratch slot_a0 mismatch");
STATIC_ASSERT(offsetof(RenderFxAnimScratch, vel_d8) == 0xD8U, "RenderFxAnimScratch vel_d8 mismatch");

/* Axis-aligned 2D bounding box in the XZ plane. */
typedef struct RenderFxBounds2D {
    f32 min_x; /* 0x00: minimum X bound */
    f32 min_z; /* 0x04: minimum Z bound */
    f32 max_x; /* 0x08: maximum X bound */
    f32 max_z; /* 0x0C: maximum Z bound */
} RenderFxBounds2D;

STATIC_ASSERT(sizeof(RenderFxBounds2D) == 0x10U, "RenderFxBounds2D size mismatch");

/* 2D XZ circle query initialized by RenderLight_Calc_0020. */
typedef struct RenderFxCircle2D {
    Vec3f center;  /* 0x00: circle center */
    f32 radius;    /* 0x0C: circle radius */
    f32 radius_sq; /* 0x10: squared radius */
} RenderFxCircle2D;

STATIC_ASSERT(sizeof(RenderFxCircle2D) == 0x14U, "RenderFxCircle2D size mismatch");

/* Active sweep collision query state used by RenderFx_Update_0078 and kRenderTable_0010 steps. */
typedef struct RenderFxSweepContext {
    RenderFxActor *actor;       /* 0x00: moving actor state */
    RenderFxMoveConfig *config; /* 0x04: movement configuration (or traversal flags in path search) */
    f32 best_t;                 /* 0x08: closest normalized hit fraction */
    s32 response_mode;          /* 0x0C: resolved response mode */
    Vec3f out_vel;              /* 0x10: adjusted post-hit velocity */
    Vec3f out_pos;              /* 0x1C: adjusted post-hit position */
    Vec3f hit_pos;              /* 0x28: interpolated contact position */
    void *hit_out_pos;          /* 0x34: auxiliary hit reference A */
    void *hit_out_surface;      /* 0x38: auxiliary hit reference B */
    void *hit_out_flag_34;      /* 0x3C: auxiliary hit reference C */
    s32 hit_flag_38;            /* 0x40: auxiliary hit value A */
    void *hit_out_flag_3c;      /* 0x44: auxiliary hit reference D */
    s32 hit_flag_40;            /* 0x48: auxiliary hit value B */
    Vec3f target_pos;           /* 0x4C: sweep end world position */
    Vec3f delta;                /* 0x58: sweep displacement vector */
    Vec3f cached_source;        /* 0x64: cached previous hit source */
    Vec3f hit_source;           /* 0x70: active hit source */
    f32 cached_radius;          /* 0x7C: cached previous hit radius */
    f32 hit_radius;             /* 0x80: active hit radius */
    s32 cache_mode;             /* 0x84: cached previous hit kind */
    s32 hit_kind;               /* 0x88: active hit kind */
    s32 update_pos;             /* 0x8C: non-zero enables multi-step position updates */
    s32 update_vel;             /* 0x90: non-zero enables velocity integration/updates */
    s32 active_flag;            /* 0x94: output active projection flag from RenderLight_Update_0001 */
    s32 check_scene;            /* 0x98: scene flag mask passed to RenderLight_Update_0001 */
    s32 stop_table_loop;        /* 0x9C: non-zero halts kRenderTable_0010 callbacks */
    s32 reserved_a0;            /* 0xA0: callback state flag */
} RenderFxSweepContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxSweepContext) == 0xA4U, "RenderFxSweepContext size mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, best_t) == 0x08U, "RenderFxSweepContext best_t mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, hit_out_pos) == 0x34U, "RenderFxSweepContext hit_out_pos mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, target_pos) == 0x4CU, "RenderFxSweepContext target_pos mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, active_flag) == 0x94U, "RenderFxSweepContext active_flag mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, stop_table_loop) == 0x9CU, "RenderFxSweepContext stop_table_loop mismatch");
#endif

/* Search tree node allocated during polygon pathfinding in RenderFx_Update_0074/0075. */
typedef struct RenderFxPathNode {
    RenderFxNavPoly *poly;          /* 0x00: polygon reached at this step */
    struct RenderFxPathNode *parent; /* 0x04: predecessor node toward target */
    s32 depth;                      /* 0x08: step count from start polygon */
    f32 cost;                       /* 0x0C: accumulated traversal cost */
} RenderFxPathNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxPathNode) == 0x10U, "RenderFxPathNode size mismatch");
#endif

/* Neighbor candidate entry sorted by squared distance in RenderFx_Update_0074. */
typedef struct RenderFxPathCandidate {
    s32 edge_index; /* 0x00: outgoing polygon edge index (0..2) */
    f32 dist_sq;    /* 0x04: squared distance from neighbor center to start position */
} RenderFxPathCandidate;

STATIC_ASSERT(sizeof(RenderFxPathCandidate) == 0x08U, "RenderFxPathCandidate size mismatch");

/* Stack-allocated polygon path search context referenced via gRenderState_0078. */
typedef struct RenderFxPathContext {
    RenderFxActor *actor;                      /* 0x00: navigating actor */
    RenderFxNavPoly *goal_poly;                /* 0x04: actor polygon to reach */
    Vec3f start_pos;                           /* 0x08: actor starting position */
    RenderFxNavPoly *target_poly;              /* 0x14: destination polygon */
    Vec3f target_pos;                          /* 0x18: destination world position */
    RenderFxBounds2D bounds;                   /* 0x24: search bounding box in XZ */
    RenderFxPathNode nodes[RENDER_FX_MAX_PATH_NODES]; /* 0x34: fixed node pool */
    RenderFxPathNode *next_node;               /* 0x994: next free slot in nodes */
    s32 node_count;                            /* 0x998: number of allocated nodes */
    RenderFxPathNode *best_node;               /* 0x99C: lowest-cost node reaching goal_poly */
    RenderFxSweepContext sweep_ctx;            /* 0x9A0: embedded traversal/sweep context */
} RenderFxPathContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxPathContext, bounds) == 0x24U, "RenderFxPathContext bounds mismatch");
STATIC_ASSERT(offsetof(RenderFxPathContext, nodes) == 0x34U, "RenderFxPathContext nodes mismatch");
STATIC_ASSERT(offsetof(RenderFxPathContext, next_node) == 0x994U, "RenderFxPathContext next_node mismatch");
STATIC_ASSERT(offsetof(RenderFxPathContext, best_node) == 0x99CU, "RenderFxPathContext best_node mismatch");
STATIC_ASSERT(offsetof(RenderFxPathContext, sweep_ctx) == 0x9A0U, "RenderFxPathContext sweep_ctx mismatch");
#endif

#endif /* RENDER_POLY_PATHFIND_SWEEP_CLEAR_H */
