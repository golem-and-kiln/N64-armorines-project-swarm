#ifndef RENDER_LIGHT_SHADOW_PLANAR_QUADS_H
#define RENDER_LIGHT_SHADOW_PLANAR_QUADS_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_LIGHT_FLAG_HIDDEN        0x01000000U
#define RENDER_LIGHT_FLAG_ENABLED       0x00008000U
#define RENDER_LIGHT_FLAG_SURFACE_ALLOW 0x00010000U
#define RENDER_LIGHT_SCENE_NO_SHADOW    0x00004000U
#define RENDER_LIGHT_SURFACE_PROJECT    0x0010U
#define RENDER_LIGHT_ACTOR_KIND_BIPED   1U

/* Scene entry metadata returned by RenderSet_Update_0012. */
typedef struct RenderLightSceneEntry {
    u32 pad_00[17]; /* 0x00: unreferenced padding */
    u32 flags_44;        /* 0x44: scene surface flags */
} RenderLightSceneEntry;

STATIC_ASSERT(offsetof(RenderLightSceneEntry, flags_44) == 0x44U, "RenderLightSceneEntry flags_44 mismatch");

/* Floor/collision triangle surface referenced by an actor at offset 0x10. */
typedef struct RenderLightSurface {
    u16 scene_index; /* 0x00: scene entry index */
    u16 flags_02;    /* 0x02: surface flags */
    Vec3f *v0;       /* 0x04: first vertex */
    Vec3f *v1;       /* 0x08: second vertex */
    Vec3f *v2;       /* 0x0C: third vertex */
} RenderLightSurface;

STATIC_ASSERT(offsetof(RenderLightSurface, flags_02) == 0x02U, "RenderLightSurface flags_02 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightSurface, v0) == 0x04U, "RenderLightSurface v0 mismatch");
STATIC_ASSERT(offsetof(RenderLightSurface, v1) == 0x08U, "RenderLightSurface v1 mismatch");
STATIC_ASSERT(offsetof(RenderLightSurface, v2) == 0x0CU, "RenderLightSurface v2 mismatch");
#endif

/* Actor state view for shadow/light projection updates. */
typedef struct RenderLightActor {
    u8 kind_00;                  /* 0x00: actor kind tag */
    u8 pad_01[3];           /* 0x01: unreferenced padding */
    Vec3f pos;                   /* 0x04: world position */
    RenderLightSurface *surface; /* 0x10: active floor triangle */
    u32 pad_14[18];         /* 0x14: unreferenced padding */
    f32 yaw;                     /* 0x5C: facing yaw angle in radians */
} RenderLightActor;

STATIC_ASSERT(offsetof(RenderLightActor, pos) == 0x04U, "RenderLightActor pos mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, surface) == 0x10U, "RenderLightActor surface mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightActor, yaw) == 0x5CU, "RenderLightActor yaw mismatch");
#endif

/* Light/shadow configuration descriptor referenced at offset 0x04 of RenderLightQuery. */
typedef struct RenderLightParams {
    u32 flags_00;    /* 0x00: light/projection capability bitmask */
    s8 pad_04;      /* 0x04: unreferenced padding */
    s8 pad_05;      /* 0x05: unreferenced padding */
    s8 active_06;    /* 0x06: non-zero when projection is active */
    u8 pad_07;  /* 0x07: unreferenced padding */
} RenderLightParams;

STATIC_ASSERT(offsetof(RenderLightParams, flags_00) == 0x00U, "RenderLightParams flags_00 mismatch");
STATIC_ASSERT(offsetof(RenderLightParams, active_06) == 0x06U, "RenderLightParams active_06 mismatch");

/* Projection query context passed to RenderLight_Update_0001 and RenderLight_Update_0004. */
typedef struct RenderLightQuery {
    RenderLightActor *actor;   /* 0x00: target actor */
    RenderLightParams *params; /* 0x04: light configuration */
    u32 pad_08[17];       /* 0x08: unreferenced padding */
    Vec3f target_pos;          /* 0x4C: projected light/shadow position */
    u32 pad_58[15];       /* 0x58: unreferenced padding */
    s32 active_flag;           /* 0x94: output active/valid projection flag */
    s32 check_scene;           /* 0x98: non-zero to query scene entry flags */
} RenderLightQuery;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightQuery, params) == 0x04U, "RenderLightQuery params mismatch");
STATIC_ASSERT(offsetof(RenderLightQuery, target_pos) == 0x4CU, "RenderLightQuery target_pos mismatch");
STATIC_ASSERT(offsetof(RenderLightQuery, active_flag) == 0x94U, "RenderLightQuery active_flag mismatch");
STATIC_ASSERT(offsetof(RenderLightQuery, check_scene) == 0x98U, "RenderLightQuery check_scene mismatch");
#endif

/* Raycast hit accumulator initialized by RenderLight_Calc_0002 and read by RenderLight_Get_0003. */
typedef struct RenderLightHitResult {
    f32 hit_t;          /* 0x00: closest hit fraction (initialized to 1.0f) */
    s32 hit_count;      /* 0x04: hit state/count (initialized to 0) */
    u8 pad_08[36]; /* 0x08: unreferenced padding */
    Vec3f *out_pos;     /* 0x2C: optional destination for hit position */
    s32 *out_surface;   /* 0x30: optional destination for hit surface word */
    s32 *out_flag_34;      /* 0x34: optional destination for aux_hit_val_a_38 */
    s32 aux_hit_val_a_38;  /* 0x38: auxiliary hit value copied to *out_flag_34 */
    s32 *out_flag_3c;      /* 0x3C: optional destination for aux_hit_val_b_40 */
    s32 aux_hit_val_b_40;  /* 0x40: auxiliary hit value copied to *out_flag_3c */
} RenderLightHitResult;

STATIC_ASSERT(offsetof(RenderLightHitResult, hit_count) == 0x04U, "RenderLightHitResult hit_count mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightHitResult, out_pos) == 0x2CU, "RenderLightHitResult out_pos mismatch");
STATIC_ASSERT(offsetof(RenderLightHitResult, out_surface) == 0x30U, "RenderLightHitResult out_surface mismatch");
STATIC_ASSERT(offsetof(RenderLightHitResult, out_flag_34) == 0x34U, "RenderLightHitResult out_flag_34 mismatch");
STATIC_ASSERT(offsetof(RenderLightHitResult, aux_hit_val_a_38) == 0x38U, "RenderLightHitResult aux_hit_val_a_38 mismatch");
STATIC_ASSERT(offsetof(RenderLightHitResult, out_flag_3c) == 0x3CU, "RenderLightHitResult out_flag_3c mismatch");
STATIC_ASSERT(offsetof(RenderLightHitResult, aux_hit_val_b_40) == 0x40U, "RenderLightHitResult aux_hit_val_b_40 mismatch");
#endif

/* Hit source record passed as the second parameter to RenderLight_Get_0003. */
typedef struct RenderLightHitSource {
    u32 pad_00;  /* 0x00: unreferenced padding */
    Vec3f pos;        /* 0x04: hit position */
    s32 surface_word; /* 0x10: hit surface reference word */
} RenderLightHitSource;

STATIC_ASSERT(offsetof(RenderLightHitSource, pos) == 0x04U, "RenderLightHitSource pos mismatch");
STATIC_ASSERT(offsetof(RenderLightHitSource, surface_word) == 0x10U, "RenderLightHitSource surface_word mismatch");

/* Planar quadrilateral with 4 vertices and an unnormalized face normal. */
typedef struct RenderLightQuad {
    Vec3f verts[4]; /* 0x00: quad corners in winding order */
    Vec3f normal;   /* 0x30: face normal (v1 - v0) x (v2 - v1) */
} RenderLightQuad;

STATIC_ASSERT(sizeof(RenderLightQuad) == 0x3CU, "RenderLightQuad size mismatch");
STATIC_ASSERT(offsetof(RenderLightQuad, normal) == 0x30U, "RenderLightQuad normal mismatch");

/* Eight 3D corner points of a bounding box used to construct quad faces. */
typedef struct RenderLightBoxCorners {
    Vec3f corners[8]; /* 0x00: box vertices */
} RenderLightBoxCorners;

STATIC_ASSERT(sizeof(RenderLightBoxCorners) == 0x60U, "RenderLightBoxCorners size mismatch");

#endif /* RENDER_LIGHT_SHADOW_PLANAR_QUADS_H */
