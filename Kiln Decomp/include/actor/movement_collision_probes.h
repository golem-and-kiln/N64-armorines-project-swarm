#ifndef ACTOR_MOVEMENT_COLLISION_PROBES_H
#define ACTOR_MOVEMENT_COLLISION_PROBES_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_FX_POLY_EDGE_COUNT       3
#define ACTOR_FX_ACTIVE_TYPE           1U
#define ACTOR_FX_SURFACE_INVALID       0xFFU

#define ACTOR_FX_MOVE_FLAG_BIT_18      0x00040000U
#define ACTOR_FX_MOVE_FLAG_MASK_30000  0x00030000U
#define ACTOR_FX_STATUS_MASK_300000    0x00300000U

#define ACTOR_FX_EYE_HEIGHT_SCALE      0.8
#define ACTOR_FX_THIRD                 0.3333333432674408f
#define ACTOR_FX_SLOPE_SLIDE_SCALE     10.239999771118164f

/* Surface polygon vertex carrying floor Y and secondary ceiling Y coordinates. */
typedef struct ActorFxSurfaceVertex {
    f32 x;      /* 0x00: world X coordinate */
    f32 y;      /* 0x04: floor surface Y coordinate */
    f32 z;      /* 0x08: world Z coordinate */
    f32 ceil_y; /* 0x0C: ceiling surface Y coordinate */
} ActorFxSurfaceVertex;

STATIC_ASSERT(sizeof(ActorFxSurfaceVertex) == 0x10U, "ActorFxSurfaceVertex size mismatch");
STATIC_ASSERT(offsetof(ActorFxSurfaceVertex, y) == 0x04U, "ActorFxSurfaceVertex y mismatch");
STATIC_ASSERT(offsetof(ActorFxSurfaceVertex, z) == 0x08U, "ActorFxSurfaceVertex z mismatch");
STATIC_ASSERT(offsetof(ActorFxSurfaceVertex, ceil_y) == 0x0CU, "ActorFxSurfaceVertex ceil_y mismatch");

/* Navigation/collision triangle polygon with vertex pointers and neighbor links. */
typedef struct ActorFxSurfacePoly {
    u16 material_id;                                                /* 0x00: surface material identifier */
    u16 flags;                                                      /* 0x02: polygon collision/state flags */
    ActorFxSurfaceVertex *verts[ACTOR_FX_POLY_EDGE_COUNT];          /* 0x04: triangle vertex pointers */
    struct ActorFxSurfacePoly *neighbors[ACTOR_FX_POLY_EDGE_COUNT]; /* 0x10: adjacent polygon per edge */
} ActorFxSurfacePoly;

STATIC_ASSERT(offsetof(ActorFxSurfacePoly, flags) == 0x02U, "ActorFxSurfacePoly flags mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorFxSurfacePoly, verts) == 0x04U, "ActorFxSurfacePoly verts mismatch");
STATIC_ASSERT(offsetof(ActorFxSurfacePoly, neighbors) == 0x10U, "ActorFxSurfacePoly neighbors mismatch");
#endif

/* Cached polygon pointer slot stored in kActorTable_0042 / 0043 / 0044. */
typedef struct ActorFxPolyCache {
    const ActorFxSurfacePoly *poly; /* 0x00: last queried polygon */
} ActorFxPolyCache;

/* Initial 0x40-byte actor movement header saved and restored around probe sweeps. */
typedef struct ActorFxMoveHeader {
    u8 active_type;         /* 0x00: active entity type tag (1 = active actor) */
    u8 pad_01;         /* 0x01: unreferenced padding */
    u16 span_index;         /* 0x02: span/slot index */
    Vec3f pos;              /* 0x04: world position */
    void *surface;          /* 0x10: current ground surface polygon */
    void *desc;             /* 0x14: actor descriptor pointer */
    Vec3f vel;              /* 0x18: velocity/offset vector cleared during step probe */
    u32 pad_24[7];     /* 0x24: unreferenced padding */
} ActorFxMoveHeader;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorFxMoveHeader) == 0x40U, "ActorFxMoveHeader size mismatch");
STATIC_ASSERT(offsetof(ActorFxMoveHeader, pos) == 0x04U, "ActorFxMoveHeader pos mismatch");
STATIC_ASSERT(offsetof(ActorFxMoveHeader, surface) == 0x10U, "ActorFxMoveHeader surface mismatch");
STATIC_ASSERT(offsetof(ActorFxMoveHeader, vel) == 0x18U, "ActorFxMoveHeader vel mismatch");
#endif

/* Actor instance fields accessed by movement/probe helpers. */
typedef struct ActorFxActor {
    ActorFxMoveHeader header; /* 0x00: movable entity header */
    u32 pad_40[40];      /* 0x40: unreferenced padding */
    u32 status_flags;         /* 0xE0: actor movement/status bitflags */
} ActorFxActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorFxActor, status_flags) == 0xE0U, "ActorFxActor status_flags mismatch");
#endif

/* 0x1C-byte collision sweep configuration passed to RenderFx_Update_0078. */
typedef struct ActorFxMoveConfig {
    u32 flags;          /* 0x00: movement collision mask flags */
    u8 allow_step;      /* 0x04: byte flag cleared before probe sweep */
    u8 probe_mode;      /* 0x05: byte flag set to 1 before probe sweep */
    u8 pad_06;         /* 0x06: unreferenced padding */
    u8 pad_07;         /* 0x07: unreferenced padding */
    u32 pad_08[5];    /* 0x08: unreferenced padding */
} ActorFxMoveConfig;

STATIC_ASSERT(sizeof(ActorFxMoveConfig) == 0x1CU, "ActorFxMoveConfig size mismatch");
STATIC_ASSERT(offsetof(ActorFxMoveConfig, allow_step) == 0x04U, "ActorFxMoveConfig allow_step mismatch");
STATIC_ASSERT(offsetof(ActorFxMoveConfig, probe_mode) == 0x05U, "ActorFxMoveConfig probe_mode mismatch");

/* Collision probe result summary stored in gRenderState_0085. */
typedef struct ActorFxMoveHitState {
    s32 wall_hit;        /* 0x00: primary collision hit flag */
    u32 pad_04[38]; /* 0x04: unreferenced padding */
    s32 aux_hit_9c;      /* 0x9C: secondary collision hit flag */
} ActorFxMoveHitState;

STATIC_ASSERT(offsetof(ActorFxMoveHitState, wall_hit) == 0x00U, "ActorFxMoveHitState wall_hit mismatch");
STATIC_ASSERT(offsetof(ActorFxMoveHitState, aux_hit_9c) == 0x9CU, "ActorFxMoveHitState aux_hit_9c mismatch");

#endif /* ACTOR_MOVEMENT_COLLISION_PROBES_H */
