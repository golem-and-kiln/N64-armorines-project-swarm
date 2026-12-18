#ifndef ACTOR_NAV_POLY_FLOOD_FILL_H
#define ACTOR_NAV_POLY_FLOOD_FILL_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_FX_POLY_EDGE_COUNT       3

#define ACTOR_FX_POLY_FLAG_0004        0x0004U
#define ACTOR_FX_POLY_FLAG_4000        0x4000U
#define ACTOR_FX_POLY_FLAG_VISITED     0x8000U

#define ACTOR_FX_SCENE_FLAG44_00040000 0x00040000U
#define ACTOR_FX_SCENE_FLAG44_00080000 0x00080000U
#define ACTOR_FX_SCENE_FLAG44_00400000 0x00400000U

#define ACTOR_FX_SCENE_FLAG54_0080     0x0080U
#define ACTOR_FX_SCENE_FLAG54_0200     0x0200U
#define ACTOR_FX_SCENE_FLAG54_0400     0x0400U
#define ACTOR_FX_SCENE_FLAG54_0800     0x0800U
#define ACTOR_FX_SCENE_FLAG54_1000     0x1000U

/* Index handle passed to RenderSet_Update_0012. */
typedef struct ActorFxIndexRef {
    u16 index; /* 0x00: scene table entry index */
} ActorFxIndexRef;

/* Scene registry entry returned by RenderSet_Update_0012. */
typedef struct ActorFxSceneEntry {
    u32 pad_00[17]; /* 0x00: unreferenced padding */
    u32 flags_44;        /* 0x44: primary scene surface flags */
    u32 pad_48[3];  /* 0x48: unreferenced padding */
    u16 flags_54;        /* 0x54: secondary scene surface flags */
    u16 pad_56;     /* 0x56: unreferenced padding */
} ActorFxSceneEntry;

STATIC_ASSERT(offsetof(ActorFxSceneEntry, flags_44) == 0x44U, "ActorFxSceneEntry flags_44 mismatch");
STATIC_ASSERT(offsetof(ActorFxSceneEntry, flags_54) == 0x54U, "ActorFxSceneEntry flags_54 mismatch");

/* Opaque handle type used to return masked integer flags through void * API signatures. */
typedef struct ActorFxFlagResult {
    u32 pad_00; /* 0x00: unreferenced padding */
} ActorFxFlagResult;

/* Navigation/collision triangle polygon with vertices and edge neighbor links. */
typedef struct ActorFxNavPoly {
    u16 material_id;                   /* 0x00: surface material identifier */
    u16 flags;                         /* 0x02: polygon traversal/state flags */
    Vec3f *verts[ACTOR_FX_POLY_EDGE_COUNT];              /* 0x04: triangle vertex pointers */
    struct ActorFxNavPoly *neighbors[ACTOR_FX_POLY_EDGE_COUNT]; /* 0x10: adjacent polygon per edge */
} ActorFxNavPoly;

STATIC_ASSERT(offsetof(ActorFxNavPoly, flags) == 0x02U, "ActorFxNavPoly flags mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorFxNavPoly, verts) == 0x04U, "ActorFxNavPoly verts mismatch");
STATIC_ASSERT(offsetof(ActorFxNavPoly, neighbors) == 0x10U, "ActorFxNavPoly neighbors mismatch");
#endif

#endif /* ACTOR_NAV_POLY_FLOOD_FILL_H */
