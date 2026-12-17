#ifndef RENDER_RAY_AABB_CYLINDER_RESPONSE_H
#define RENDER_RAY_AABB_CYLINDER_RESPONSE_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_FX_SWEEP_CACHE_NONE     0
#define RENDER_FX_SWEEP_CACHE_PLANE    1
#define RENDER_FX_SWEEP_CACHE_CYLINDER 2

#define RENDER_FX_HIT_KIND_SURFACE     0
#define RENDER_FX_HIT_KIND_PLANE       1
#define RENDER_FX_HIT_KIND_CYLINDER    2

#define RENDER_FX_RESP_STOP            1
#define RENDER_FX_RESP_SLIDE           2
#define RENDER_FX_RESP_BOUNCE          3
#define RENDER_FX_RESP_SLIDE_CONST     4
#define RENDER_FX_RESP_SLIDE_BLEND     5
#define RENDER_FX_RESP_AUTO_STOP_SLIDE 6
#define RENDER_FX_RESP_PASSTHROUGH     7

/* Moving actor state referenced by a collision sweep query. */
typedef struct RenderFxMoveActor {
    u32 pad_00;    /* 0x00: unreferenced padding */
    Vec3f pos;          /* 0x04: starting world position */
    u32 pad_10[2]; /* 0x10: unreferenced padding */
    Vec3f vel;          /* 0x18: current linear velocity */
} RenderFxMoveActor;

STATIC_ASSERT(offsetof(RenderFxMoveActor, pos) == 0x04U, "RenderFxMoveActor pos mismatch");
STATIC_ASSERT(offsetof(RenderFxMoveActor, vel) == 0x18U, "RenderFxMoveActor vel mismatch");

/* Movement/collision response configuration attached to a sweep query. */
typedef struct RenderFxMoveConfig {
    u32 pad_00[3]; /* 0x00: unreferenced padding */
    f32 restitution;    /* 0x0C: bounce restitution scale */
} RenderFxMoveConfig;

STATIC_ASSERT(offsetof(RenderFxMoveConfig, restitution) == 0x0CU, "RenderFxMoveConfig restitution mismatch");

/* Axis-aligned 2D bounding box in the XZ plane. */
typedef struct RenderFxBounds2D {
    f32 min_x; /* 0x00: minimum X bound */
    f32 min_z; /* 0x04: minimum Z bound */
    f32 max_x; /* 0x08: maximum X bound */
    f32 max_z; /* 0x0C: maximum Z bound */
} RenderFxBounds2D;

STATIC_ASSERT(sizeof(RenderFxBounds2D) == 0x10U, "RenderFxBounds2D size mismatch");
STATIC_ASSERT(offsetof(RenderFxBounds2D, max_x) == 0x08U, "RenderFxBounds2D max_x mismatch");
STATIC_ASSERT(offsetof(RenderFxBounds2D, max_z) == 0x0CU, "RenderFxBounds2D max_z mismatch");

/* Scratch collision buffer referenced through gAnimState_0031. */
typedef struct RenderFxAnimScratch {
    u32 pad_00[57]; /* 0x00: unreferenced padding */
    Vec3f hit_normal;    /* 0xE4..0xEF: active hit surface normal */
} RenderFxAnimScratch;

STATIC_ASSERT(offsetof(RenderFxAnimScratch, hit_normal) == 0xE4U, "RenderFxAnimScratch hit_normal mismatch");

/* Active ray/sweep collision query and response state. */
typedef struct RenderFxSweepContext {
    RenderFxMoveActor *actor;        /* 0x00: moving actor state */
    const RenderFxMoveConfig *config; /* 0x04: movement response parameters */
    f32 best_t;                      /* 0x08: closest normalized hit fraction */
    s32 response_mode;               /* 0x0C: resolved response mode (1..3) */
    Vec3f out_vel;                   /* 0x10: adjusted post-hit velocity */
    Vec3f out_pos;                   /* 0x1C: adjusted post-hit position */
    Vec3f hit_pos;                   /* 0x28: interpolated contact position */
    u32 pad_34[6];              /* 0x34: unreferenced padding */
    Vec3f target_pos;                /* 0x4C: sweep end world position */
    Vec3f delta;                     /* 0x58: sweep displacement vector */
    Vec3f cached_source;             /* 0x64: cached normal or cylinder center */
    Vec3f hit_source;                /* 0x70: recorded normal or cylinder center */
    f32 cached_radius;               /* 0x7C: cached cylinder radius */
    f32 hit_radius;                  /* 0x80: recorded cylinder radius */
    s32 cache_mode;                  /* 0x84: active skip-cache mode */
    s32 hit_kind;                    /* 0x88: hit shape/response kind */
    s32 update_pos;                  /* 0x8C: nonzero updates out_pos */
    s32 update_vel;                  /* 0x90: nonzero updates out_vel */
    s32 slide_on_stop;               /* 0x94: selects stop vs bounce for mode 6 */
} RenderFxSweepContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxSweepContext) == 0x98U, "RenderFxSweepContext size mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, best_t) == 0x08U, "RenderFxSweepContext best_t mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, response_mode) == 0x0CU, "RenderFxSweepContext response_mode mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, out_vel) == 0x10U, "RenderFxSweepContext out_vel mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, out_pos) == 0x1CU, "RenderFxSweepContext out_pos mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, hit_pos) == 0x28U, "RenderFxSweepContext hit_pos mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, target_pos) == 0x4CU, "RenderFxSweepContext target_pos mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, delta) == 0x58U, "RenderFxSweepContext delta mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, cached_source) == 0x64U, "RenderFxSweepContext cached_source mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, hit_source) == 0x70U, "RenderFxSweepContext hit_source mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, cached_radius) == 0x7CU, "RenderFxSweepContext cached_radius mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, hit_radius) == 0x80U, "RenderFxSweepContext hit_radius mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, cache_mode) == 0x84U, "RenderFxSweepContext cache_mode mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, hit_kind) == 0x88U, "RenderFxSweepContext hit_kind mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, update_pos) == 0x8CU, "RenderFxSweepContext update_pos mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, update_vel) == 0x90U, "RenderFxSweepContext update_vel mismatch");
STATIC_ASSERT(offsetof(RenderFxSweepContext, slide_on_stop) == 0x94U, "RenderFxSweepContext slide_on_stop mismatch");
#endif

#endif /* RENDER_RAY_AABB_CYLINDER_RESPONSE_H */
