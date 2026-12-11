#ifndef RENDER_LIGHTING_SKY_PART05_H
#define RENDER_LIGHTING_SKY_PART05_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_LIGHT_POLY_WALL_FLAG      0x0001U
#define RENDER_LIGHT_POLY_PORTAL_FLAG    0x0008U
#define RENDER_LIGHT_POLY_MUTUAL_FLAG    0x0020U
#define RENDER_LIGHT_POLY_CEIL_FLAG      0x0040U
#define RENDER_LIGHT_POLY_VISITED_FLAG   0x8000U

#define RENDER_LIGHT_MAT_FLOOR_ACTIVE    0x00000002U
#define RENDER_LIGHT_MAT_STEP_CHECK      0x00000008U
#define RENDER_LIGHT_MAT_CEIL_ADJUST     0x00000080U
#define RENDER_LIGHT_MAT_SKIP_TRACE      0x00000100U
#define RENDER_LIGHT_MAT_BLOCK_PORTAL    0x00008000U
#define RENDER_LIGHT_MAT_CEIL_HEIGHT     0x00400000U
#define RENDER_LIGHT_MAT_STOP_ON_HIT     0x20000000U

#define RENDER_LIGHT_MAT52_HIT_TYPE_8    0x0080U
#define RENDER_LIGHT_MAT54_FALLBACK_POLY 0x0020U

#define RENDER_LIGHT_ACTOR_KIND_PLAYER   1U
#define RENDER_LIGHT_ACTOR_POSE_MASK     0x00300200U

#define RENDER_LIGHT_TRACE_NEG_LIMIT     (-10000.0f)
#define RENDER_LIGHT_CEIL_HEIGHT_BIAS    44.0320015f
#define RENDER_LIGHT_MAX_STEPS           100

/* Navigation/collision triangle polygon with vertex pointers and neighbor links. */
typedef struct RenderLightPoly {
    u16 material_id;                    /* 0x00: surface material index */
    u16 flags;                          /* 0x02: polygon surface/traversal flags */
    Vec3f *verts[3];                    /* 0x04: triangle vertices */
    struct RenderLightPoly *neighbors[3]; /* 0x10: adjacent polygon per edge */
    u32 reserved_1c;                    /* 0x1C: TODO */
} RenderLightPoly;

STATIC_ASSERT(offsetof(RenderLightPoly, flags) == 0x02, "RenderLightPoly flags mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderLightPoly) == 0x20, "RenderLightPoly size mismatch");
STATIC_ASSERT(offsetof(RenderLightPoly, verts) == 0x04, "RenderLightPoly verts mismatch");
STATIC_ASSERT(offsetof(RenderLightPoly, neighbors) == 0x10, "RenderLightPoly neighbors mismatch");
#endif

/* Surface material descriptor returned by RenderSet_Update_0012. */
typedef struct RenderLightMaterial {
    u32 flags_00;       /* 0x00: surface behavior flags */
    u8 reserved_04;     /* 0x04: TODO */
    s8 edge_mode_05;    /* 0x05: wall/edge collision mode */
    s8 face_mode_06;    /* 0x06: floor/ceiling collision mode */
    u8 reserved_07;     /* 0x07: TODO */
    u32 reserved_08[2]; /* 0x08: TODO */
    f32 param_10;       /* 0x10: slope/floor dispatch parameter */
    u32 reserved_14[3]; /* 0x14: TODO */
    f32 height_20;      /* 0x20: step/plane elevation height */
    u32 reserved_24[8]; /* 0x24: TODO */
    u32 flags_44;       /* 0x44: extended surface flags */
    u32 reserved_48[2]; /* 0x48: TODO */
    u16 reserved_50;    /* 0x50: TODO */
    u16 flags_52;       /* 0x52: extended hit-type flags */
    u16 flags_54;       /* 0x54: fallback polygon query flags */
} RenderLightMaterial;

STATIC_ASSERT(offsetof(RenderLightMaterial, flags_00) == 0x00, "RenderLightMaterial flags_00 mismatch");
STATIC_ASSERT(offsetof(RenderLightMaterial, edge_mode_05) == 0x05, "RenderLightMaterial edge_mode_05 mismatch");
STATIC_ASSERT(offsetof(RenderLightMaterial, face_mode_06) == 0x06, "RenderLightMaterial face_mode_06 mismatch");
STATIC_ASSERT(offsetof(RenderLightMaterial, param_10) == 0x10, "RenderLightMaterial param_10 mismatch");
STATIC_ASSERT(offsetof(RenderLightMaterial, height_20) == 0x20, "RenderLightMaterial height_20 mismatch");
STATIC_ASSERT(offsetof(RenderLightMaterial, flags_44) == 0x44, "RenderLightMaterial flags_44 mismatch");
STATIC_ASSERT(offsetof(RenderLightMaterial, flags_52) == 0x52, "RenderLightMaterial flags_52 mismatch");
STATIC_ASSERT(offsetof(RenderLightMaterial, flags_54) == 0x54, "RenderLightMaterial flags_54 mismatch");

/* Actor spatial state tracked during polygon collision tracing. */
typedef struct RenderLightActor {
    u8 actor_kind;       /* 0x00: actor kind tag */
    u8 reserved_01[3];   /* 0x01: TODO */
    Vec3f pos;           /* 0x04: actor world position */
    RenderLightPoly *poly; /* 0x10: current floor polygon */
    u32 reserved_14[51]; /* 0x14: TODO */
    u32 status_flags;    /* 0xE0: actor status flags */
} RenderLightActor;

STATIC_ASSERT(offsetof(RenderLightActor, pos) == 0x04, "RenderLightActor pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightActor, poly) == 0x10, "RenderLightActor poly mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, status_flags) == 0xE0, "RenderLightActor status_flags mismatch");
#endif

/* Scratch hit-record structure referenced via gAnimState_0031. */
typedef struct RenderLightAnimScratch {
    u32 reserved_00[39]; /* 0x00: TODO */
    u32 slot_9c;         /* 0x9C: edge hit ref slot B TODO */
    u32 slot_a0;         /* 0xA0: edge hit ref slot A TODO */
    u32 reserved_a4[2];  /* 0xA4: TODO */
    s32 hit_edge_idx;    /* 0xAC: hit polygon edge index */
    u32 slot_b0;         /* 0xB0: floor/ceil hit ref slot C TODO */
    u32 slot_b4;         /* 0xB4: floor/ceil hit ref slot B TODO */
    u32 slot_b8;         /* 0xB8: floor/ceil hit ref slot A TODO */
    u32 reserved_bc[2];  /* 0xBC: TODO */
    u32 slot_c4;         /* 0xC4: step-height guard / hit ref slot B TODO */
    u32 slot_c8;         /* 0xC8: step hit ref slot A TODO */
    u32 reserved_cc[2];  /* 0xCC: TODO */
    u32 slot_d4;         /* 0xD4: step hit ref slot C TODO */
} RenderLightAnimScratch;

STATIC_ASSERT(offsetof(RenderLightAnimScratch, slot_9c) == 0x9C, "RenderLightAnimScratch slot_9c mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, slot_a0) == 0xA0, "RenderLightAnimScratch slot_a0 mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, hit_edge_idx) == 0xAC, "RenderLightAnimScratch hit_edge_idx mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, slot_b0) == 0xB0, "RenderLightAnimScratch slot_b0 mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, slot_b4) == 0xB4, "RenderLightAnimScratch slot_b4 mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, slot_b8) == 0xB8, "RenderLightAnimScratch slot_b8 mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, slot_c4) == 0xC4, "RenderLightAnimScratch slot_c4 mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, slot_c8) == 0xC8, "RenderLightAnimScratch slot_c8 mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, slot_d4) == 0xD4, "RenderLightAnimScratch slot_d4 mismatch");

/* Collision sweep / ray-trace query context passed to RenderLight_Update_0053 and 0054. */
typedef struct RenderLightCtx {
    RenderLightActor *actor;        /* 0x00: active actor */
    RenderLightMaterial *sector_mat; /* 0x04: active sector material */
    f32 step_radius;                /* 0x08: sweep ray parameter limit */
    u32 reserved_0c[10];            /* 0x0C: TODO */
    void *hit_ref_34;               /* 0x34: hit output reference A */
    void *hit_ref_38;               /* 0x38: hit output reference B */
    void *hit_ref_3c;               /* 0x3C: hit output reference C */
    s32 hit_type_40;                /* 0x40: hit category code */
    s32 hit_flag_44;                /* 0x44: hit auxiliary flag A */
    s32 hit_flag_48;                /* 0x48: hit auxiliary flag B */
    Vec3f target_pos;               /* 0x4C: sweep target position */
    Vec3f move_dir;                 /* 0x58: movement delta / direction */
    Vec3f hit_normal;               /* 0x64: previously matched surface normal */
    u32 reserved_70[3];             /* 0x70: TODO */
    f32 hit_radius;                 /* 0x7C: previously matched sweep radius */
    u32 reserved_80;                /* 0x80: TODO */
    s32 prev_hit_mode;              /* 0x84: previous hit match mode (1 or 2) */
    u32 reserved_88[3];             /* 0x88: TODO */
    s32 skip_wall_step;             /* 0x94: suppresses floor/portal checks when non-zero */
    s32 check_floor_flag;           /* 0x98: enables RenderLight_Update_0004 floor query */
} RenderLightCtx;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightCtx, hit_ref_34) == 0x34, "RenderLightCtx hit_ref_34 mismatch");
STATIC_ASSERT(offsetof(RenderLightCtx, hit_type_40) == 0x40, "RenderLightCtx hit_type_40 mismatch");
STATIC_ASSERT(offsetof(RenderLightCtx, target_pos) == 0x4C, "RenderLightCtx target_pos mismatch");
STATIC_ASSERT(offsetof(RenderLightCtx, move_dir) == 0x58, "RenderLightCtx move_dir mismatch");
STATIC_ASSERT(offsetof(RenderLightCtx, hit_normal) == 0x64, "RenderLightCtx hit_normal mismatch");
STATIC_ASSERT(offsetof(RenderLightCtx, hit_radius) == 0x7C, "RenderLightCtx hit_radius mismatch");
STATIC_ASSERT(offsetof(RenderLightCtx, prev_hit_mode) == 0x84, "RenderLightCtx prev_hit_mode mismatch");
STATIC_ASSERT(offsetof(RenderLightCtx, skip_wall_step) == 0x94, "RenderLightCtx skip_wall_step mismatch");
STATIC_ASSERT(offsetof(RenderLightCtx, check_floor_flag) == 0x98, "RenderLightCtx check_floor_flag mismatch");
#endif

/* Stack-allocated 2D flood-fill traversal state pointed to by gRenderState_0079. */
typedef struct RenderLightTraversalCtx {
    RenderLightCtx *owner;      /* 0x00: owning collision query context */
    Vec3f *edge_v0;             /* 0x04: current edge start vertex */
    Vec3f *edge_v1;             /* 0x08: current edge end vertex */
    f32 dir_perp_x;             /* 0x0C: -move_dir.z */
    f32 dir_perp_y;             /* 0x10: TODO */
    f32 dir_perp_z;             /* 0x14: move_dir.x */
    f32 edge_dx;                /* 0x18: edge_v1->x - edge_v0->x */
    f32 edge_dy;                /* 0x1C: TODO */
    f32 edge_dz;                /* 0x20: edge_v1->z - edge_v0->z */
    f32 proj_to_target_x;       /* 0x24: target_pos.x - proj_point.x */
    f32 proj_to_target_y;       /* 0x28: TODO */
    f32 proj_to_target_z;       /* 0x2C: target_pos.z - proj_point.z */
    Vec3f proj_point;           /* 0x30: offset edge start along outward normal */
    Vec3f edge_normal_2d;       /* 0x3C: 2D outward edge normal (dz, 0, -dx) */
    f32 to_actor_x;             /* 0x48: actor->pos.x - edge_v0->x */
    f32 to_actor_y;             /* 0x4C: TODO */
    f32 to_actor_z;             /* 0x50: actor->pos.z - edge_v0->z */
    f32 radius;                 /* 0x54: actor collision radius */
    f32 edge_len_or_inv;        /* 0x58: edge length, then radius / edge_length */
    f32 edge_side_dot;          /* 0x5C: signed distance from edge to actor */
    f32 dir_edge_dot;           /* 0x60: dot(dir_perp, edge_delta) */
    f32 ray_numer;              /* 0x64: dot(dir_perp, proj_to_target) */
    f32 ray_t;                  /* 0x68: normalized edge intersection parameter */
    RenderLightPoly *neighbor;  /* 0x6C: traversed neighbor polygon */
    s32 hit_mask;               /* 0x70: bitmask of collision dispatch hits */
    f32 min_x;                  /* 0x74: swept AABB min X */
    f32 min_z;                  /* 0x78: swept AABB min Z */
    f32 max_x;                  /* 0x7C: swept AABB max X */
    f32 max_z;                  /* 0x80: swept AABB max Z */
    u32 reserved_84;            /* 0x84: TODO */
} RenderLightTraversalCtx;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderLightTraversalCtx) == 0x88, "RenderLightTraversalCtx size mismatch");
STATIC_ASSERT(offsetof(RenderLightTraversalCtx, proj_point) == 0x30, "RenderLightTraversalCtx proj_point mismatch");
STATIC_ASSERT(offsetof(RenderLightTraversalCtx, edge_normal_2d) == 0x3C, "RenderLightTraversalCtx edge_normal_2d mismatch");
STATIC_ASSERT(offsetof(RenderLightTraversalCtx, radius) == 0x54, "RenderLightTraversalCtx radius mismatch");
STATIC_ASSERT(offsetof(RenderLightTraversalCtx, neighbor) == 0x6C, "RenderLightTraversalCtx neighbor mismatch");
STATIC_ASSERT(offsetof(RenderLightTraversalCtx, hit_mask) == 0x70, "RenderLightTraversalCtx hit_mask mismatch");
STATIC_ASSERT(offsetof(RenderLightTraversalCtx, min_x) == 0x74, "RenderLightTraversalCtx min_x mismatch");
STATIC_ASSERT(offsetof(RenderLightTraversalCtx, max_z) == 0x80, "RenderLightTraversalCtx max_z mismatch");
#endif

#endif /* RENDER_LIGHTING_SKY_PART05_H */
