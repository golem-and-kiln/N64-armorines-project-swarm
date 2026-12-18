#ifndef RENDER_BOX_QUAD_WORLD_RAYCAST_H
#define RENDER_BOX_QUAD_WORLD_RAYCAST_H

#include "common.h"
#include "types/swarm_structs.h"

#define RENDER_LIGHT_FLAG_HIDDEN         0x01000000U
#define RENDER_LIGHT_FLAG_SPECIAL_MESH   0x00000008U
#define RENDER_LIGHT_FLAG_STOP_ON_HIT    0x20000000U

#define RENDER_LIGHT_WORLD_MODE_ALT      1U
#define RENDER_LIGHT_WORLD_MODE_DIRECT   2U
#define RENDER_LIGHT_WORLD_MASK_DIRECT   0x0008U
#define RENDER_LIGHT_WORLD_MASK_ALT      0x0400U
#define RENDER_LIGHT_WORLD_MASK_DEFAULT  0x0800U

#define RENDER_LIGHT_WORLD_OBJ_SKIP_FLAG 0x0010U
#define RENDER_LIGHT_MAX_WORLD_CANDS     0x80
#define RENDER_LIGHT_WORLD_KIND_FORCE    9

#define RENDER_LIGHT_POSE_HALF_MASK      0x00300000U
#define RENDER_LIGHT_POSE_HALF_SCALE     0.5f
#define RENDER_LIGHT_BOX_XY_SCALE        1.4249999523162842f
#define RENDER_LIGHT_BOX_Z_SCALE         2.8499999046325684f
#define RENDER_LIGHT_BOX_CORNER_COUNT    8

#define RENDER_LIGHT_DL_SKIP_GROUP_MASK  0x0280U
#define RENDER_LIGHT_DL_DOUBLE_SIDED     0x0004U
#define RENDER_LIGHT_DL_VTX_CACHE_SIZE   32

#define RENDER_LIGHT_GBI_VTX             0x01U
#define RENDER_LIGHT_GBI_TRI1            0x05U
#define RENDER_LIGHT_GBI_TRI2            0x06U
#define RENDER_LIGHT_GBI_ENDDL           0xDFU

#define RENDER_LIGHT_OUTCODE_X_NEG       0x01U
#define RENDER_LIGHT_OUTCODE_X_POS       0x02U
#define RENDER_LIGHT_OUTCODE_Y_POS       0x04U
#define RENDER_LIGHT_OUTCODE_Y_NEG       0x08U
#define RENDER_LIGHT_OUTCODE_Z_FRONT     0x10U
#define RENDER_LIGHT_OUTCODE_Z_FAR       0x20U

/* Planar quadrilateral with 4 vertices and an unnormalized face normal. */
typedef struct RenderLightQuad {
    Vec3f verts[4]; /* 0x00: quad corners in winding order */
    Vec3f normal;   /* 0x30: face normal */
} RenderLightQuad;

STATIC_ASSERT(sizeof(RenderLightQuad) == 0x3CU, "RenderLightQuad size mismatch");
STATIC_ASSERT(offsetof(RenderLightQuad, normal) == 0x30U, "RenderLightQuad normal mismatch");

/* Eight 3D corner points of a bounding box. */
typedef struct RenderLightBoxCorners {
    Vec3f corners[RENDER_LIGHT_BOX_CORNER_COUNT]; /* 0x00: box vertices */
} RenderLightBoxCorners;

STATIC_ASSERT(sizeof(RenderLightBoxCorners) == 0x60U, "RenderLightBoxCorners size mismatch");

/* 2D XZ circle / vertical cylinder volume for proximity and segment checks. */
typedef struct RenderLightCircle2D {
    Vec3f center;  /* 0x00: volume center */
    f32 radius;    /* 0x0C: radius */
    f32 radius_sq; /* 0x10: squared radius */
} RenderLightCircle2D;

STATIC_ASSERT(sizeof(RenderLightCircle2D) == 0x14U, "RenderLightCircle2D size mismatch");
STATIC_ASSERT(offsetof(RenderLightCircle2D, radius) == 0x0CU, "RenderLightCircle2D radius mismatch");
STATIC_ASSERT(offsetof(RenderLightCircle2D, radius_sq) == 0x10U, "RenderLightCircle2D radius_sq mismatch");

/* Global world state subset at gWorldState_0094 controlling layer visibility masks. */
typedef struct RenderLightWorldState94 {
    u32 active_mask;      /* 0x00: active layer bitmask */
    u8 pad_04[0x0D]; /* 0x04: unreferenced padding */
    u8 mode_11;           /* 0x11: query visibility mode (1 or 2) */
} RenderLightWorldState94;

STATIC_ASSERT(offsetof(RenderLightWorldState94, mode_11) == 0x11U, "RenderLightWorldState94 mode_11 mismatch");

/* Global scratch hit-record referenced via gAnimState_0031. */
typedef struct RenderLightAnimScratch {
    u32 pad_00[2];  /* 0x00: unreferenced padding */
    u32 primary_hit_ref_a_08; /* 0x08: primary hit reference slot A */
    u32 pad_0c[2];  /* 0x0C: unreferenced padding */
    u32 primary_hit_ref_b_14; /* 0x14: primary hit reference slot B */
    u32 pad_18[43]; /* 0x18: unreferenced padding */
    u32 special_hit_guard_c4; /* 0xC4: special-mesh hit guard / reference slot B */
    u32 special_hit_ref_a_c8; /* 0xC8: special-mesh hit reference slot A */
    u32 pad_cc[2];  /* 0xCC: unreferenced padding */
    u32 special_hit_ref_c_d4; /* 0xD4: special-mesh hit reference slot C */
} RenderLightAnimScratch;

STATIC_ASSERT(offsetof(RenderLightAnimScratch, primary_hit_ref_a_08) == 0x08U, "RenderLightAnimScratch primary_hit_ref_a_08 mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, primary_hit_ref_b_14) == 0x14U, "RenderLightAnimScratch primary_hit_ref_b_14 mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, special_hit_guard_c4) == 0xC4U, "RenderLightAnimScratch special_hit_guard_c4 mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, special_hit_ref_a_c8) == 0xC8U, "RenderLightAnimScratch special_hit_ref_a_c8 mismatch");
STATIC_ASSERT(offsetof(RenderLightAnimScratch, special_hit_ref_c_d4) == 0xD4U, "RenderLightAnimScratch special_hit_ref_c_d4 mismatch");

/* Actor spatial state used as ray origin and pose height/radius source. */
typedef struct RenderLightActor {
    u32 pad_00;    /* 0x00: unreferenced padding */
    Vec3f pos;          /* 0x04: world position */
    u32 pad_10;    /* 0x10: unreferenced padding */
    void *desc;         /* 0x14: object/actor descriptor */
    u8 pad_18[0x10]; /* 0x18: unreferenced padding */
    u8 mtx_data_28[0x40]; /* 0x28: transform pose source data */
    u8 pad_68[0x78]; /* 0x68: unreferenced padding */
    u32 status_flags;   /* 0xE0: actor status flags */
} RenderLightActor;

STATIC_ASSERT(offsetof(RenderLightActor, pos) == 0x04U, "RenderLightActor pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightActor, desc) == 0x14U, "RenderLightActor desc mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, mtx_data_28) == 0x28U, "RenderLightActor mtx_data_28 mismatch");
STATIC_ASSERT(offsetof(RenderLightActor, status_flags) == 0xE0U, "RenderLightActor status_flags mismatch");
#endif

/* Local oriented-box bounds block starting at offset 0x14 inside RenderLightActor::desc. */
typedef struct RenderLightActorBoxDesc {
    u8 pad_00[0x14]; /* 0x00: unreferenced padding */
    u8 pad_14[0x0C]; /* 0x14: unreferenced padding */
    f32 half_x;           /* 0x20: local X half-extent before scaling */
    f32 height_scale;     /* 0x24: local height extent before scaling */
    f32 half_z;           /* 0x28: local Z half-extent before scaling */
    Vec3f center;         /* 0x2C: local box center offset */
} RenderLightActorBoxDesc;

STATIC_ASSERT(offsetof(RenderLightActorBoxDesc, half_x) == 0x20U, "RenderLightActorBoxDesc half_x mismatch");
STATIC_ASSERT(offsetof(RenderLightActorBoxDesc, height_scale) == 0x24U,
              "RenderLightActorBoxDesc height_scale mismatch");
STATIC_ASSERT(offsetof(RenderLightActorBoxDesc, half_z) == 0x28U, "RenderLightActorBoxDesc half_z mismatch");
STATIC_ASSERT(offsetof(RenderLightActorBoxDesc, center) == 0x2CU, "RenderLightActorBoxDesc center mismatch");

/* Query configuration descriptor referenced by RenderLightRayQuery::config. */
typedef struct RenderLightQueryConfig {
    u32 flags_00;     /* 0x00: query filter and behavior flags */
    u8 pad_04;   /* 0x04: unreferenced padding */
    s8 mode_05;       /* 0x05: primary collision hit mode */
    u16 pad_06;  /* 0x06: unreferenced padding */
    u32 pad_08[2]; /* 0x08: unreferenced padding */
    f32 float_10;     /* 0x10: parameter forwarded to RenderFx_Dispatch_0081 */
    u32 pad_14;  /* 0x14: unreferenced padding */
    f32 float_18;     /* 0x18: alternate parameter for special meshes */
} RenderLightQueryConfig;

STATIC_ASSERT(offsetof(RenderLightQueryConfig, mode_05) == 0x05U, "RenderLightQueryConfig mode_05 mismatch");
STATIC_ASSERT(offsetof(RenderLightQueryConfig, float_10) == 0x10U, "RenderLightQueryConfig float_10 mismatch");
STATIC_ASSERT(offsetof(RenderLightQueryConfig, float_18) == 0x18U, "RenderLightQueryConfig float_18 mismatch");

/* Raycast query context passed to RenderLight_Update_0023 and its helpers. */
typedef struct RenderLightRayQuery {
    RenderLightActor *origin_obj;         /* 0x00: ray origin actor */
    const RenderLightQueryConfig *config; /* 0x04: query configuration */
    f32 min_t;                            /* 0x08: closest normalized hit distance */
    u8 pad_0c[0x28];                 /* 0x0C: unreferenced padding */
    void *hit_sub_34;                     /* 0x34: auxiliary hit ref A */
    s32 hit_flag_38;                      /* 0x38: auxiliary hit flag */
    void *hit_sub_3c;                     /* 0x3C: auxiliary hit ref B */
    s32 hit_part_40;                      /* 0x40: hit category / part index */
    void *hit_state_44;                   /* 0x44: hit state reference */
    void *hit_obj_48;                     /* 0x48: hit world object or owner */
    Vec3f end_pos;                        /* 0x4C: ray end position */
    Vec3f dir;                            /* 0x58: ray direction delta */
    u8 pad_64[0x38];                 /* 0x64: unreferenced padding */
    s32 stop_on_hit;                      /* 0x9C: nonzero stops traversal on first hit */
} RenderLightRayQuery;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightRayQuery, min_t) == 0x08U, "RenderLightRayQuery min_t mismatch");
STATIC_ASSERT(offsetof(RenderLightRayQuery, hit_sub_34) == 0x34U, "RenderLightRayQuery hit_sub_34 mismatch");
STATIC_ASSERT(offsetof(RenderLightRayQuery, hit_obj_48) == 0x48U, "RenderLightRayQuery hit_obj_48 mismatch");
STATIC_ASSERT(offsetof(RenderLightRayQuery, end_pos) == 0x4CU, "RenderLightRayQuery end_pos mismatch");
STATIC_ASSERT(offsetof(RenderLightRayQuery, dir) == 0x58U, "RenderLightRayQuery dir mismatch");
STATIC_ASSERT(offsetof(RenderLightRayQuery, stop_on_hit) == 0x9CU, "RenderLightRayQuery stop_on_hit mismatch");
#endif

/* 2D XZ bounding rectangle for a world region in gRenderState_0104. */
typedef struct RenderLightRegionBounds {
    f32 min_x; /* 0x00: region min X */
    f32 min_z; /* 0x04: region min Z */
    f32 max_x; /* 0x08: region max X */
    f32 max_z; /* 0x0C: region max Z */
} RenderLightRegionBounds;

STATIC_ASSERT(sizeof(RenderLightRegionBounds) == 0x10U, "RenderLightRegionBounds size mismatch");

/* Region entry in gRenderState_0104 linking an offset table handle and 2D bounds. */
typedef struct RenderLightRegionEntry {
    SwarmOffsetTable **table_handle; /* 0x00: region offset table handle */
    RenderLightRegionBounds *bounds; /* 0x04: 2D region bounds */
} RenderLightRegionEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderLightRegionEntry) == 0x08U, "RenderLightRegionEntry size mismatch");
#endif

/* Static descriptor referenced by RenderLightWorldObj::desc. */
typedef struct RenderLightWorldObjDesc {
    u32 pad_00;      /* 0x00: unreferenced padding */
    u32 flags_04;         /* 0x04: visibility and query flags */
    u8 pad_08[0x06]; /* 0x08: unreferenced padding */
    s8 table_idx_0e;      /* 0x0E: display-list group table index */
    u8 pad_0f;       /* 0x0F: unreferenced padding */
} RenderLightWorldObjDesc;

STATIC_ASSERT(offsetof(RenderLightWorldObjDesc, flags_04) == 0x04U,
              "RenderLightWorldObjDesc flags_04 mismatch");
STATIC_ASSERT(offsetof(RenderLightWorldObjDesc, table_idx_0e) == 0x0EU,
              "RenderLightWorldObjDesc table_idx_0e mismatch");

/* World object instance stored in region object tables (0x90 bytes per entry). */
typedef struct RenderLightWorldObj {
    u8 pad_00[0x10];                 /* 0x00: unreferenced padding */
    void *owner_10;                       /* 0x10: parent/owner object */
    const RenderLightWorldObjDesc *desc;  /* 0x14: static object descriptor */
    u8 pad_18[0x10];                 /* 0x18: unreferenced padding */
    u8 mtx_data_28[0x40];                 /* 0x28: transform pose data */
    BBox3f bbox;                          /* 0x68: world-space bounding box */
    u8 pad_80[0x08];                 /* 0x80: unreferenced padding */
    u16 flags_88;                         /* 0x88: object state flags */
    u8 pad_8a[0x06];                 /* 0x8A: unreferenced padding */
} RenderLightWorldObj;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderLightWorldObj) == 0x90U, "RenderLightWorldObj size mismatch");
STATIC_ASSERT(offsetof(RenderLightWorldObj, owner_10) == 0x10U, "RenderLightWorldObj owner_10 mismatch");
STATIC_ASSERT(offsetof(RenderLightWorldObj, desc) == 0x14U, "RenderLightWorldObj desc mismatch");
STATIC_ASSERT(offsetof(RenderLightWorldObj, mtx_data_28) == 0x28U, "RenderLightWorldObj mtx_data_28 mismatch");
STATIC_ASSERT(offsetof(RenderLightWorldObj, bbox) == 0x68U, "RenderLightWorldObj bbox mismatch");
STATIC_ASSERT(offsetof(RenderLightWorldObj, flags_88) == 0x88U, "RenderLightWorldObj flags_88 mismatch");
#endif

/* Region object table header preceding the array of RenderLightWorldObj entries. */
typedef struct RenderLightWorldObjTable {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 count;       /* 0x04: number of entries */
    RenderLightWorldObj entries[1]; /* 0x08: object entries */
} RenderLightWorldObjTable;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderLightWorldObjTable, count) == 0x04U, "RenderLightWorldObjTable count mismatch");
STATIC_ASSERT(offsetof(RenderLightWorldObjTable, entries) == 0x08U, "RenderLightWorldObjTable entries mismatch");
#endif

/* Candidate world object entry sorted by hit distance in RenderLight_Update_0023. */
typedef struct RenderLightWorldCandidate {
    RenderLightWorldObj *obj; /* 0x00: candidate world object */
    f32 dist;                 /* 0x04: ray hit distance */
} RenderLightWorldCandidate;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderLightWorldCandidate) == 0x08U, "RenderLightWorldCandidate size mismatch");
STATIC_ASSERT(offsetof(RenderLightWorldCandidate, dist) == 0x04U, "RenderLightWorldCandidate dist mismatch");
#endif

/* N64 Vtx record (16 bytes) stored in world object vertex buffers. */
typedef struct RenderLightN64Vtx {
    Vec3s pos;           /* 0x00: integer model-space coordinates */
    u16 flag;            /* 0x06: vertex flag */
    s16 tc[2];           /* 0x08: texture coordinates */
    u8 color[4];         /* 0x0C: RGBA vertex color or normal */
} RenderLightN64Vtx;

STATIC_ASSERT(sizeof(RenderLightN64Vtx) == 0x10U, "RenderLightN64Vtx size mismatch");

/* Cached view-space vertex entry populated by G_VTX and tested by G_TRI1/G_TRI2. */
typedef struct RenderLightClipVert {
    Vec3f view_pos;                 /* 0x00: ray-view-space position */
    u32 outcode;                    /* 0x0C: frustum/depth clip outcode */
    const RenderLightN64Vtx *src_vtx; /* 0x10: source model-space vertex */
} RenderLightClipVert;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderLightClipVert) == 0x14U, "RenderLightClipVert size mismatch");
STATIC_ASSERT(offsetof(RenderLightClipVert, outcode) == 0x0CU, "RenderLightClipVert outcode mismatch");
STATIC_ASSERT(offsetof(RenderLightClipVert, src_vtx) == 0x10U, "RenderLightClipVert src_vtx mismatch");
#endif

/* F3DEX2 64-bit display-list command pair. */
typedef struct RenderLightGbiCmd {
    u32 w0; /* 0x00: opcode and packed indices/counts */
    u32 w1; /* 0x04: address offset or secondary triangle indices */
} RenderLightGbiCmd;

STATIC_ASSERT(sizeof(RenderLightGbiCmd) == 0x08U, "RenderLightGbiCmd size mismatch");

/* Mesh raycast context passed from RenderLight_Update_0023 through 0028, 0025, and 0024. */
typedef struct RenderLightMeshQuery {
    RenderLightRayQuery *ray_query; /* 0x00: active raycast query */
    Matrix4f view_mtx;              /* 0x04: ray-aligned view matrix */
    f32 ray_neg_len;                /* 0x44: negative ray length */
    f32 clip_min_z;                 /* 0x48: current closest negative Z clip bound */
    RenderLightWorldObj *world_obj; /* 0x4C: current world object being tested */
    s32 obj_kind;                   /* 0x50: WorldEvt_Update_0025 object kind */
    Matrix4f obj_mtx;               /* 0x54: world object transform matrix */
    Matrix4f view_obj_mtx;          /* 0x94: combined object-to-ray-view matrix */
    u8 *vtx_data;                   /* 0xD4: vertex buffer base pointer */
    s32 allow_all_groups;           /* 0xD8: bypasses 0x280 group filter when nonzero */
    u32 pad_dc;                /* 0xDC: unreferenced padding */
} RenderLightMeshQuery;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderLightMeshQuery) == 0xE0U, "RenderLightMeshQuery size mismatch");
STATIC_ASSERT(offsetof(RenderLightMeshQuery, view_mtx) == 0x04U, "RenderLightMeshQuery view_mtx mismatch");
STATIC_ASSERT(offsetof(RenderLightMeshQuery, ray_neg_len) == 0x44U,
              "RenderLightMeshQuery ray_neg_len mismatch");
STATIC_ASSERT(offsetof(RenderLightMeshQuery, clip_min_z) == 0x48U,
              "RenderLightMeshQuery clip_min_z mismatch");
STATIC_ASSERT(offsetof(RenderLightMeshQuery, world_obj) == 0x4CU, "RenderLightMeshQuery world_obj mismatch");
STATIC_ASSERT(offsetof(RenderLightMeshQuery, obj_kind) == 0x50U, "RenderLightMeshQuery obj_kind mismatch");
STATIC_ASSERT(offsetof(RenderLightMeshQuery, obj_mtx) == 0x54U, "RenderLightMeshQuery obj_mtx mismatch");
STATIC_ASSERT(offsetof(RenderLightMeshQuery, view_obj_mtx) == 0x94U,
              "RenderLightMeshQuery view_obj_mtx mismatch");
STATIC_ASSERT(offsetof(RenderLightMeshQuery, vtx_data) == 0xD4U, "RenderLightMeshQuery vtx_data mismatch");
STATIC_ASSERT(offsetof(RenderLightMeshQuery, allow_all_groups) == 0xD8U,
              "RenderLightMeshQuery allow_all_groups mismatch");
#endif

#endif /* RENDER_BOX_QUAD_WORLD_RAYCAST_H */
