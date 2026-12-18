#ifndef ACTOR_SURFACE_POLY_ORIENTATION_H
#define ACTOR_SURFACE_POLY_ORIENTATION_H

#include "common.h"
#include "types/swarm_structs.h"

#define ACTOR_FX_POLY_VERT_COUNT       3
#define ACTOR_FX_POLY_NEIGHBOR_NONE    0xFFFFU
#define ACTOR_FX_POLY_FLAG_STEEP_BASE  0x0008U
#define ACTOR_FX_POLY_FLAG_SLOPE_CHECK 0x2000U
#define ACTOR_FX_POLY_FLAG_VISITED     0x8000U

#define ACTOR_FX_SLOPE_DOT_THRESHOLD   0.5f
#define ACTOR_FX_EDGE_HALF_ANGLE_X     (-0.7853982448577881f)
#define ACTOR_FX_NEIGHBOR_BOUNDS_PAD   5.119999885559082
#define ACTOR_FX_FALLBACK_FLOOR_Y      (-14336.0f)
#define ACTOR_FX_THIRD                 0.3333333432674408f
#define ACTOR_FX_WORLD_UNIT_SCALE      0.029296875f

#define ACTOR_FX_COLLISION_POLYS_IDX   2
#define ACTOR_FX_COLLISION_CELLS_IDX   3

/* Polygon traversal predicate/visitor callback signature. */
typedef s32 (*ActorFxPolyCallback)(void *poly);

/* Surface polygon vertex storing world X, floor Y, world Z, and ceiling Y. */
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

/* Single vertex coordinate slot converted in place from s32 to f32. */
typedef union ActorFxVertexCoord {
    s32 raw_int;
    f32 coord;
} ActorFxVertexCoord;

/* Raw 4-component vertex record before world-unit float scaling. */
typedef struct ActorFxRawSurfaceVertex {
    ActorFxVertexCoord coords[4]; /* 0x00: x, floor y, z, ceiling y */
} ActorFxRawSurfaceVertex;

STATIC_ASSERT(sizeof(ActorFxRawSurfaceVertex) == 0x10U, "ActorFxRawSurfaceVertex size mismatch");

/* Runtime collision/navigation triangle polygon with vertex and neighbor links. */
typedef struct ActorFxSurfacePoly {
    u16 material_id;                                                 /* 0x00: surface material identifier */
    u16 flags;                                                       /* 0x02: polygon collision/traversal flags */
    ActorFxSurfaceVertex *verts[ACTOR_FX_POLY_VERT_COUNT];           /* 0x04: triangle vertex pointers */
    struct ActorFxSurfacePoly *neighbors[ACTOR_FX_POLY_VERT_COUNT];  /* 0x10: adjacent polygon per edge */
    u32 mask_1c;                                                     /* 0x1C: polygon visibility/area bitmask */
} ActorFxSurfacePoly;

STATIC_ASSERT(offsetof(ActorFxSurfacePoly, flags) == 0x02U, "ActorFxSurfacePoly flags mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(ActorFxSurfacePoly) == 0x20U, "ActorFxSurfacePoly size mismatch");
STATIC_ASSERT(offsetof(ActorFxSurfacePoly, verts) == 0x04U, "ActorFxSurfacePoly verts mismatch");
STATIC_ASSERT(offsetof(ActorFxSurfacePoly, neighbors) == 0x10U, "ActorFxSurfacePoly neighbors mismatch");
STATIC_ASSERT(offsetof(ActorFxSurfacePoly, mask_1c) == 0x1CU, "ActorFxSurfacePoly mask_1c mismatch");
#endif

/* Serialized packed triangle polygon expanded by ActorFx_Get_0023. */
typedef struct ActorFxPackedPoly {
    u16 material_id;                                      /* 0x00: surface material identifier */
    u16 flags;                                            /* 0x02: polygon collision flags */
    u16 vert_indices[ACTOR_FX_POLY_VERT_COUNT];           /* 0x04: vertex array indices */
    u16 neighbor_indices[ACTOR_FX_POLY_VERT_COUNT];       /* 0x0A: neighbor polygon indices (0xFFFF = none) */
    u32 mask_10;                                          /* 0x10: polygon visibility/area bitmask */
} ActorFxPackedPoly;

STATIC_ASSERT(sizeof(ActorFxPackedPoly) == 0x14U, "ActorFxPackedPoly size mismatch");
STATIC_ASSERT(offsetof(ActorFxPackedPoly, vert_indices) == 0x04U, "ActorFxPackedPoly vert_indices mismatch");
STATIC_ASSERT(offsetof(ActorFxPackedPoly, neighbor_indices) == 0x0AU, "ActorFxPackedPoly neighbor_indices mismatch");
STATIC_ASSERT(offsetof(ActorFxPackedPoly, mask_10) == 0x10U, "ActorFxPackedPoly mask_10 mismatch");

/* 2D XZ bounding box used for polygon neighborhood containment tests. */
typedef struct ActorFxBounds2D {
    f32 min_x; /* 0x00: minimum world X */
    f32 min_z; /* 0x04: minimum world Z */
    f32 max_x; /* 0x08: maximum world X */
    f32 max_z; /* 0x0C: maximum world Z */
} ActorFxBounds2D;

STATIC_ASSERT(sizeof(ActorFxBounds2D) == 0x10U, "ActorFxBounds2D size mismatch");

/* Spatial grid cell descriptor storing XZ bounds and polygon run count. */
typedef struct ActorFxSectorCell {
    f32 min_x;      /* 0x00: minimum cell X bound */
    f32 min_z;      /* 0x04: minimum cell Z bound */
    f32 max_x;      /* 0x08: maximum cell X bound */
    f32 max_z;      /* 0x0C: maximum cell Z bound */
    u32 poly_count; /* 0x10: number of polygons in this cell */
} ActorFxSectorCell;

STATIC_ASSERT(sizeof(ActorFxSectorCell) == 0x14U, "ActorFxSectorCell size mismatch");
STATIC_ASSERT(offsetof(ActorFxSectorCell, poly_count) == 0x10U, "ActorFxSectorCell poly_count mismatch");

/* Collision polygon array section returned by SwarmOffsetTable_GetEntry(table, 2). */
typedef struct ActorFxPolySection {
    u32 stride;                 /* 0x00: per-polygon byte stride */
    s32 count;                  /* 0x04: total polygon count */
    ActorFxSurfacePoly polys[1];/* 0x08: contiguous polygon array */
} ActorFxPolySection;

STATIC_ASSERT(offsetof(ActorFxPolySection, count) == 0x04U, "ActorFxPolySection count mismatch");
STATIC_ASSERT(offsetof(ActorFxPolySection, polys) == 0x08U, "ActorFxPolySection polys mismatch");

/* Spatial cell array section returned by SwarmOffsetTable_GetEntry(table, 3). */
typedef struct ActorFxCellSection {
    u32 stride;                 /* 0x00: per-cell byte stride */
    s32 count;                  /* 0x04: number of spatial cells */
    ActorFxSectorCell cells[1]; /* 0x08: contiguous spatial cell array */
} ActorFxCellSection;

STATIC_ASSERT(offsetof(ActorFxCellSection, count) == 0x04U, "ActorFxCellSection count mismatch");
STATIC_ASSERT(offsetof(ActorFxCellSection, cells) == 0x08U, "ActorFxCellSection cells mismatch");

/* Scene registry prefix exposing the active collision offset table pointer. */
typedef struct ActorFxSceneRegistry {
    u32 pad_00[22];               /* 0x00: unreferenced padding */
    SwarmOffsetTable *collision_table; /* 0x58: collision geometry offset table */
} ActorFxSceneRegistry;

STATIC_ASSERT(offsetof(ActorFxSceneRegistry, collision_table) == 0x58U, "ActorFxSceneRegistry collision_table mismatch");

/* Cached polygon pointer slot stored in kActorTable_0044 and kActorTable_0045. */
typedef struct ActorFxPolyCache {
    const ActorFxSurfacePoly *poly; /* 0x00: most recently cached surface polygon */
} ActorFxPolyCache;

/* Active world flag word stored at the head of kWorldTable_0030. */
typedef struct ActorFxWorldFlag {
    s32 active; /* 0x00: non-zero when world collision mesh is loaded */
} ActorFxWorldFlag;

#endif /* ACTOR_SURFACE_POLY_ORIENTATION_H */
