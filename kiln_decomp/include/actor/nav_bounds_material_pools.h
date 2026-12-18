#ifndef ACTOR_NAV_BOUNDS_MATERIAL_POOLS_H
#define ACTOR_NAV_BOUNDS_MATERIAL_POOLS_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_FX_POLY_EDGE_COUNT     3
#define ACTOR_FX_POLY_FLAG_ACTIVE    0x0001U
#define ACTOR_FX_POLY_FLAG_VISITED   0x8000U

#define ACTOR_FX_MAT_FLAG_LOW_SORT   0x00000040U
#define ACTOR_FX_MAT_ATTR_BYTE_COUNT 8

#define ACTOR_FX_RNG_LCG_MULT        0xA84A5B53U
#define ACTOR_FX_RNG_LCG_ADD         0x58348C2DU
#define ACTOR_FX_RNG_INV_MAX_S16     3.051850945e-05f

/* Callback types stored in gActorState_0071 / gActorState_0072 during polygon traversal. */
typedef s32 (*ActorFxPolyFilterFn)(void *poly);
typedef s32 (*ActorFxPolyVisitFn)(void *poly);

/* Axis-aligned 2D XZ bounding box accumulated from 3D vertex arrays. */
typedef struct ActorFxBounds2D {
    f32 min_x; /* 0x00: minimum X bound */
    f32 min_z; /* 0x04: minimum Z bound */
    f32 max_x; /* 0x08: maximum X bound */
    f32 max_z; /* 0x0C: maximum Z bound */
} ActorFxBounds2D;

STATIC_ASSERT(sizeof(ActorFxBounds2D) == 0x10U, "ActorFxBounds2D size mismatch");
STATIC_ASSERT(offsetof(ActorFxBounds2D, min_z) == 0x04U, "ActorFxBounds2D min_z mismatch");
STATIC_ASSERT(offsetof(ActorFxBounds2D, max_x) == 0x08U, "ActorFxBounds2D max_x mismatch");
STATIC_ASSERT(offsetof(ActorFxBounds2D, max_z) == 0x0CU, "ActorFxBounds2D max_z mismatch");

/* Navigation/collision triangle polygon with vertices and edge neighbor links. */
typedef struct ActorFxPolyNode {
    u16 material_id;                                             /* 0x00: surface material identifier */
    u16 flags;                                                   /* 0x02: polygon traversal/state flags */
    Vec3f *verts[ACTOR_FX_POLY_EDGE_COUNT];                      /* 0x04: triangle vertex pointers */
    struct ActorFxPolyNode *neighbors[ACTOR_FX_POLY_EDGE_COUNT]; /* 0x10: adjacent polygon per edge */
} ActorFxPolyNode;

STATIC_ASSERT(offsetof(ActorFxPolyNode, flags) == 0x02U, "ActorFxPolyNode flags mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(ActorFxPolyNode, verts) == 0x04U, "ActorFxPolyNode verts mismatch");
STATIC_ASSERT(offsetof(ActorFxPolyNode, neighbors) == 0x10U, "ActorFxPolyNode neighbors mismatch");
#endif

/* Source submesh material definition unpacked into ActorFxMaterialDesc. */
typedef struct ActorFxMaterialSource {
    s32 scene_entry_id;                          /* 0x00: scene texture entry index (-1 if none) */
    u32 sort_key;                                /* 0x04: base material sort key */
    u32 flags;                                   /* 0x08: material render flags */
    u8 attr_bytes[ACTOR_FX_MAT_ATTR_BYTE_COUNT]; /* 0x0C: material attribute bytes */
    u16 tex_s;                                   /* 0x14: texture S coordinate/size */
    u16 tex_t;                                   /* 0x16: texture T coordinate/size */
} ActorFxMaterialSource;

STATIC_ASSERT(sizeof(ActorFxMaterialSource) == 0x18U, "ActorFxMaterialSource size mismatch");
STATIC_ASSERT(offsetof(ActorFxMaterialSource, sort_key) == 0x04U, "ActorFxMaterialSource sort_key mismatch");
STATIC_ASSERT(offsetof(ActorFxMaterialSource, flags) == 0x08U, "ActorFxMaterialSource flags mismatch");
STATIC_ASSERT(offsetof(ActorFxMaterialSource, attr_bytes) == 0x0CU, "ActorFxMaterialSource attr_bytes mismatch");
STATIC_ASSERT(offsetof(ActorFxMaterialSource, tex_s) == 0x14U, "ActorFxMaterialSource tex_s mismatch");
STATIC_ASSERT(offsetof(ActorFxMaterialSource, tex_t) == 0x16U, "ActorFxMaterialSource tex_t mismatch");

/* Runtime submesh material descriptor populated by ActorFx_Update_0063. */
typedef struct ActorFxMaterialDesc {
    u32 flags;                                   /* 0x00: material render flags */
    u32 sort_id;                                 /* 0x04: shifted sort key with low flag bit */
    u32 tex_data_slot;                           /* 0x08: resolved scene entry data pointer slot */
    u32 tex_size_slot;                           /* 0x0C: resolved scene entry byte size slot */
    u8 attr_bytes[ACTOR_FX_MAT_ATTR_BYTE_COUNT]; /* 0x10: material attribute bytes */
    u16 tex_s;                                   /* 0x18: texture S coordinate/size */
    u16 tex_t;                                   /* 0x1A: texture T coordinate/size */
} ActorFxMaterialDesc;

STATIC_ASSERT(sizeof(ActorFxMaterialDesc) == 0x1CU, "ActorFxMaterialDesc size mismatch");
STATIC_ASSERT(offsetof(ActorFxMaterialDesc, sort_id) == 0x04U, "ActorFxMaterialDesc sort_id mismatch");
STATIC_ASSERT(offsetof(ActorFxMaterialDesc, tex_data_slot) == 0x08U, "ActorFxMaterialDesc tex_data_slot mismatch");
STATIC_ASSERT(offsetof(ActorFxMaterialDesc, attr_bytes) == 0x10U, "ActorFxMaterialDesc attr_bytes mismatch");
STATIC_ASSERT(offsetof(ActorFxMaterialDesc, tex_s) == 0x18U, "ActorFxMaterialDesc tex_s mismatch");
STATIC_ASSERT(offsetof(ActorFxMaterialDesc, tex_t) == 0x1AU, "ActorFxMaterialDesc tex_t mismatch");

/* 32-bit word view over kBootTable_0028 when reading the active PRNG seed. */
typedef struct ActorFxRngSeedSlot {
    u32 value; /* 0x00: 32-bit PRNG seed word */
} ActorFxRngSeedSlot;

STATIC_ASSERT(sizeof(ActorFxRngSeedSlot) == 0x04U, "ActorFxRngSeedSlot size mismatch");

/* Intrusive doubly-linked list node. */
typedef struct ActorFxListNode {
    struct ActorFxListNode *prev; /* 0x00: previous node in list */
    struct ActorFxListNode *next; /* 0x04: next node in list */
} ActorFxListNode;

/* Intrusive doubly-linked list header. */
typedef struct ActorFxList {
    ActorFxListNode *head; /* 0x00: list head */
    ActorFxListNode *tail; /* 0x04: list tail */
    s32 count;             /* 0x08: node count */
} ActorFxList;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorFxListNode) == 0x08U, "ActorFxListNode size mismatch");
STATIC_ASSERT(sizeof(ActorFxList) == 0x0CU, "ActorFxList size mismatch");
#endif

/* Free/active intrusive doubly-linked pool header pair. */
typedef struct ActorFxPool {
    ActorFxList free_list;   /* 0x00: free node list */
    ActorFxList active_list; /* 0x0C: active node list */
} ActorFxPool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorFxPool) == 0x18U, "ActorFxPool size mismatch");
STATIC_ASSERT(offsetof(ActorFxPool, active_list) == 0x0CU, "ActorFxPool active_list mismatch");
#endif

/* Weighted selection table entry terminated by id == -1. */
typedef struct ActorFxWeightedEntry {
    s16 id;     /* 0x00: entry identifier (-1 sentinel) */
    s16 weight; /* 0x02: relative selection weight */
} ActorFxWeightedEntry;

STATIC_ASSERT(sizeof(ActorFxWeightedEntry) == 0x04U, "ActorFxWeightedEntry size mismatch");

#endif /* ACTOR_NAV_BOUNDS_MATERIAL_POOLS_H */
