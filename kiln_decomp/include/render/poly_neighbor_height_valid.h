#ifndef RENDER_POLY_NEIGHBOR_HEIGHT_VALID_H
#define RENDER_POLY_NEIGHBOR_HEIGHT_VALID_H

#include "common.h"
#include "types/swarm_structs.h"

/* Actor pose and transform state accessed during floor/collision polygon transitions. */
typedef struct RenderFxActorState {
    u8 kind;            /* 0x00: actor kind tag (1 checked for climb/ledge state) */
    u8 pad_01[3];  /* 0x01: unreferenced padding */
    Vec3f pos;          /* 0x04: world position (x, y, z) */
    u32 pad_10[19]; /* 0x10: unreferenced padding */
    f32 yaw;            /* 0x5C: facing yaw angle in radians */
    u32 pad_60[60]; /* 0x60: unreferenced padding */
    u32 state_flags;    /* 0x150: actor state flags (0xC0000 checked for kind 1) */
} RenderFxActorState;

STATIC_ASSERT(offsetof(RenderFxActorState, pos) == 0x04, "RenderFxActorState pos offset mismatch");
STATIC_ASSERT(offsetof(RenderFxActorState, yaw) == 0x5C, "RenderFxActorState yaw offset mismatch");
STATIC_ASSERT(offsetof(RenderFxActorState, state_flags) == 0x150, "RenderFxActorState state_flags offset mismatch");

/* Query context passed to RenderFx_Update_0083 containing the actor and traversal flags. */
typedef struct RenderFxTraversalContext {
    RenderFxActorState *actor; /* 0x00: active actor state */
    u32 *flags;                /* 0x04: traversal capability override bitmask */
} RenderFxTraversalContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderFxTraversalContext, flags) == 0x04, "RenderFxTraversalContext flags offset mismatch");
#endif

/* Navigation/collision triangle polygon with 3 vertex pointers and 3 edge-neighbor links. */
typedef struct RenderFxPoly {
    u16 material_id;                /* 0x00: surface material table index */
    u16 flags;                      /* 0x02: polygon traversal/surface flags */
    Vec3f *verts[3];                /* 0x04: triangle vertex positions */
    struct RenderFxPoly *neighbors[3]; /* 0x10: adjacent polygon per edge (0..2) */
    u32 pad_1c;                /* 0x1C: unreferenced padding */
} RenderFxPoly;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderFxPoly) == 0x20, "RenderFxPoly size mismatch");
STATIC_ASSERT(offsetof(RenderFxPoly, verts) == 0x04, "RenderFxPoly verts offset mismatch");
STATIC_ASSERT(offsetof(RenderFxPoly, neighbors) == 0x10, "RenderFxPoly neighbors offset mismatch");
#endif
STATIC_ASSERT(offsetof(RenderFxPoly, flags) == 0x02, "RenderFxPoly flags offset mismatch");

/* Surface material descriptor returned by RenderSet_Update_0012. */
typedef struct RenderFxMaterial {
    u32 pad_00[17]; /* 0x00: unreferenced padding */
    u32 flags_44;        /* 0x44: surface capability flags (0x400000, 0x20000000) */
    u32 pad_48[2];  /* 0x48: unreferenced padding */
    u16 pad_50;         /* 0x50: unreferenced padding */
    u16 flags_52;        /* 0x52: surface material flags (bit 0x80) */
    u16 flags_54;        /* 0x54: surface material flags (bit 0x02) */
} RenderFxMaterial;

STATIC_ASSERT(offsetof(RenderFxMaterial, flags_44) == 0x44, "RenderFxMaterial flags_44 offset mismatch");
STATIC_ASSERT(offsetof(RenderFxMaterial, flags_52) == 0x52, "RenderFxMaterial flags_52 offset mismatch");
STATIC_ASSERT(offsetof(RenderFxMaterial, flags_54) == 0x54, "RenderFxMaterial flags_54 offset mismatch");

#endif /* RENDER_POLY_NEIGHBOR_HEIGHT_VALID_H */
