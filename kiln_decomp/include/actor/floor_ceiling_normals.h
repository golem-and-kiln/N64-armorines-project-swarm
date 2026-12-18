#ifndef ACTOR_FLOOR_CEILING_NORMALS_H
#define ACTOR_FLOOR_CEILING_NORMALS_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_FX_POLY_EDGE_COUNT       3
#define ACTOR_FX_POLY_FLAG_WALL        0x0001U
#define ACTOR_FX_POLY_FLAG_TRIGGER     0x0002U

#define ACTOR_FX_SCENE_FLAG44_ACTIVE   0x00000001U
#define ACTOR_FX_SCENE_FLAG44_00004000 0x00004000U
#define ACTOR_FX_SCENE_FLAG44_00080000 0x00080000U

#define ACTOR_FX_FALLBACK_FLOOR_Y      (-14336.0f)
#define ACTOR_FX_THIRD                 0.3333333432674408f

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

/* Scene registry entry returned by RenderSet_Update_0012. */
typedef struct ActorFxSceneEntry {
    u32 pad_00[8]; /* 0x00: unreferenced padding */
    f32 plane_y;        /* 0x20: horizontal plane elevation height */
    u32 pad_24[8]; /* 0x24: unreferenced padding */
    u32 flags_44;       /* 0x44: primary scene surface flags */
    u32 pad_48[4]; /* 0x48: unreferenced padding */
    u8 surface_prop_58;  /* 0x58: primary surface property byte (cleared on wall deactivate) */
    u8 alt_surface_prop_59; /* 0x59: secondary surface property byte */
    u16 pad_5a;    /* 0x5A: unreferenced padding */
} ActorFxSceneEntry;

STATIC_ASSERT(offsetof(ActorFxSceneEntry, plane_y) == 0x20U, "ActorFxSceneEntry plane_y mismatch");
STATIC_ASSERT(offsetof(ActorFxSceneEntry, flags_44) == 0x44U, "ActorFxSceneEntry flags_44 mismatch");
STATIC_ASSERT(offsetof(ActorFxSceneEntry, surface_prop_58) == 0x58U, "ActorFxSceneEntry surface_prop_58 mismatch");
STATIC_ASSERT(offsetof(ActorFxSceneEntry, alt_surface_prop_59) == 0x59U, "ActorFxSceneEntry alt_surface_prop_59 mismatch");

/* Cached polygon pointer slot stored in kActorTable_0042 / 0044 / 0045 / 0046. */
typedef struct ActorFxPolyCache {
    const ActorFxSurfacePoly *poly; /* 0x00: last queried polygon */
} ActorFxPolyCache;

/* Cached scene entry pointer slot stored in kActorTable_0047. */
typedef struct ActorFxSceneCache {
    ActorFxSceneEntry *entry; /* 0x00: last resolved scene entry */
} ActorFxSceneCache;

/* Opaque handle type used to return small integer bytes through void * API signatures. */
typedef struct ActorFxFlagResult {
    u32 pad_00; /* 0x00: unreferenced padding */
} ActorFxFlagResult;

#endif /* ACTOR_FLOOR_CEILING_NORMALS_H */
