#ifndef ANIM_SYSTEM_PART03_H
#define ANIM_SYSTEM_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

#define ANIM_DECAL_HALF_EXTENT        81.91999816894531f
#define ANIM_DECAL_LIGHT_HEIGHT_SCALE 0.5
#define ANIM_DECAL_DEFAULT_SCALE      1.0f
#define ANIM_DECAL_ACTIVE_TYPE        3U
#define ANIM_DECAL_INIT_FLAGS         0x001AU
#define ANIM_DECAL_FLAG_KIND_MASK     0x0003U
#define ANIM_DECAL_FLAG_KIND_VISIBLE  0x0002U
#define ANIM_DECAL_LINK_ACTIVE        0x00000001U

#define ANIM_SPAN_EXEMPT_A            0x06BAU
#define ANIM_SPAN_EXEMPT_B            0x06BBU
#define ANIM_NEAR_FADE_MAX_LIFE       7.5
#define ANIM_NEAR_FADE_RATE           34.0

#define ANIM_VISIBLE_DECAL_LIMIT      0x200
#define ANIM_MESH_POOL_LIMIT          0x0AU
#define ANIM_MESH_SPAWN_FLAGS         0x00080000U
#define ANIM_MESH_INIT_EXTRA_FLAGS    0x00000300U
#define ANIM_MESH_ACTIVE_VIS_FLAG     0x00000200U

/* 32-bit scalar word view for byte-array globals in swarm_globals.h. */
typedef struct AnimGlobalWord {
    s32 value; /* 0x00: scalar 32-bit value */
} AnimGlobalWord;

STATIC_ASSERT(sizeof(AnimGlobalWord) == 0x04U, "AnimGlobalWord size mismatch");

/* 32-bit float view for byte-array globals in swarm_globals.h. */
typedef struct AnimGlobalFloat {
    f32 value; /* 0x00: scalar 32-bit float value */
} AnimGlobalFloat;

STATIC_ASSERT(sizeof(AnimGlobalFloat) == 0x04U, "AnimGlobalFloat size mismatch");

/* Frame timing block overlaid on kCameraTable_0008. */
typedef struct AnimCameraStep {
    u32 reserved_00; /* TODO: identify word at 0x00 */
    f32 delta_time;  /* 0x04: per-frame step delta */
} AnimCameraStep;

STATIC_ASSERT(offsetof(AnimCameraStep, delta_time) == 0x04U, "AnimCameraStep delta_time mismatch");

/* Animation object info header retrieved from offset table in Anim_Update_0042. */
typedef struct AnimObjectInfoHeader {
    u8 reserved_00[0x1C];   /* TODO: identify fields 0x00-0x1B */
    u16 render_set_id_1c;   /* 0x1C: render-set lookup index */
    u16 speed_scale_id_1e;  /* 0x1E: scale lookup index passed to ActorFx_Calc_0066 */
} AnimObjectInfoHeader;

STATIC_ASSERT(offsetof(AnimObjectInfoHeader, render_set_id_1c) == 0x1CU,
              "AnimObjectInfoHeader render_set_id_1c mismatch");
STATIC_ASSERT(offsetof(AnimObjectInfoHeader, speed_scale_id_1e) == 0x1EU,
              "AnimObjectInfoHeader speed_scale_id_1e mismatch");

/* 0x1C0-byte dynamic decal/world-object node managed by Anim_Update_0033..0041. */
typedef struct AnimDecalNode {
    u8 active_type;               /* 0x000: active state tag (3 = decal/world object) */
    u8 reserved_01;               /* TODO: identify byte at 0x01 */
    s16 slot_id;                  /* 0x002: render-set slot identifier */
    Vec3f pos;                    /* 0x004: world position */
    void *sector;                 /* 0x010: current ground sector pointer */
    void *desc;                   /* 0x014: descriptor block (gAnimState_0019 / gWorldState_0076) */
    Vec3f vel;                    /* 0x018: linear velocity vector */
    Vec3f accel_24;               /* 0x024: secondary vector cleared on allocation */
    u32 reserved_30[3];           /* TODO: identify fields 0x30-0x3B */
    u32 sub_mesh_3c;              /* 0x03C: optional sub-mesh pointer cleared on allocation */
    s32 res_handle_40;            /* 0x040: resource handle returned by RenderSet_Update_0035 */
    u8 reserved_44[0x104];        /* TODO: identify fields 0x44-0x147 */
    s32 slot_148;                 /* 0x148: cleared on spawn */
    f32 scale_14c;                /* 0x14C: initial scale factor (1.0f) */
    s32 slot_150;                 /* 0x150: cleared on spawn */
    s32 slot_154;                 /* 0x154: cleared on spawn */
    s32 slot_158;                 /* 0x158: cleared on spawn */
    BBox3f bounds;                /* 0x15C: world-space culling bounding box */
    s32 slot_174;                 /* 0x174: cleared on spawn */
    u32 reserved_178;             /* TODO: identify word at 0x178 */
    u16 flags_17c;                /* 0x17C: decal visibility/state flags */
    u16 reserved_17e;             /* TODO: identify halfword at 0x17E */
    u32 reserved_180[2];          /* TODO: identify words at 0x180-0x187 */
    u8 light_result_188[0x1C];    /* 0x188: zone light sample output buffer */
    u8 alpha_a_1a4;               /* 0x1A4: initialized from kWorldTable_0029 */
    u8 alpha_b_1a5;               /* 0x1A5: initialized from kWorldTable_0029 */
    u16 reserved_1a6;             /* TODO: identify halfword at 0x1A6 */
    f32 lifetime;                 /* 0x1A8: remaining lifetime timer */
    f32 timer_1ac;                /* 0x1AC: secondary countdown timer */
    u32 link_flags;               /* 0x1B0: bit 0 indicates active list membership */
    s32 *ref_count;               /* 0x1B4: optional external reference counter */
    struct AnimDecalNode *prev;   /* 0x1B8: intrusive doubly-linked list previous node */
    struct AnimDecalNode *next;   /* 0x1BC: intrusive doubly-linked list next node */
} AnimDecalNode;

STATIC_ASSERT(offsetof(AnimDecalNode, slot_id) == 0x002U, "AnimDecalNode slot_id mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, pos) == 0x004U, "AnimDecalNode pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(AnimDecalNode) == 0x1C0U, "AnimDecalNode size mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, vel) == 0x018U, "AnimDecalNode vel mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, sub_mesh_3c) == 0x03CU, "AnimDecalNode sub_mesh_3c mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, res_handle_40) == 0x040U, "AnimDecalNode res_handle_40 mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, scale_14c) == 0x14CU, "AnimDecalNode scale_14c mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, bounds) == 0x15CU, "AnimDecalNode bounds mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, flags_17c) == 0x17CU, "AnimDecalNode flags_17c mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, light_result_188) == 0x188U, "AnimDecalNode light_result_188 mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, alpha_a_1a4) == 0x1A4U, "AnimDecalNode alpha_a_1a4 mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, lifetime) == 0x1A8U, "AnimDecalNode lifetime mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, timer_1ac) == 0x1ACU, "AnimDecalNode timer_1ac mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, link_flags) == 0x1B0U, "AnimDecalNode link_flags mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, ref_count) == 0x1B4U, "AnimDecalNode ref_count mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, prev) == 0x1B8U, "AnimDecalNode prev mismatch");
STATIC_ASSERT(offsetof(AnimDecalNode, next) == 0x1BCU, "AnimDecalNode next mismatch");
#endif

/* Decal/world-object pool overlaid on gPlayerState_0106. */
typedef struct AnimDecalPool {
    u8 reserved_00[0x3800];       /* TODO: identify preceding player state fields */
    AnimDecalNode *free_head;     /* 0x3800: singly/doubly-linked free list head */
    AnimDecalNode *active_head;   /* 0x3804: active list head */
    AnimDecalNode *active_tail;   /* 0x3808: active list tail */
} AnimDecalPool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimDecalPool, free_head) == 0x3800U, "AnimDecalPool free_head mismatch");
STATIC_ASSERT(offsetof(AnimDecalPool, active_head) == 0x3804U, "AnimDecalPool active_head mismatch");
STATIC_ASSERT(offsetof(AnimDecalPool, active_tail) == 0x3808U, "AnimDecalPool active_tail mismatch");
#endif

/* View/camera culling context passed to Anim_Update_0038. */
typedef struct AnimViewCullCtx {
    u8 reserved_00[0x2E0]; /* TODO: identify fields 0x000-0x2DF */
    u8 cull_ctx_2e0[0x60]; /* 0x2E0: frustum/culling context passed to Hud_Calc_0005 */
    BBox3f cull_bounds_340; /* 0x340: world-space view culling bounding box */
} AnimViewCullCtx;

STATIC_ASSERT(offsetof(AnimViewCullCtx, cull_ctx_2e0) == 0x2E0U, "AnimViewCullCtx cull_ctx_2e0 mismatch");
STATIC_ASSERT(offsetof(AnimViewCullCtx, cull_bounds_340) == 0x340U, "AnimViewCullCtx cull_bounds_340 mismatch");

/* Subset of gSceneRegistry fields accessed by anim_system_part03. */
typedef struct AnimSceneRegistryView {
    u8 reserved_00[0x14];            /* TODO: identify fields 0x00-0x13 */
    void *base_data_14;              /* 0x014: base data pointer for offset_table_40 */
    u8 reserved_18[0x28];            /* TODO: identify fields 0x18-0x3F */
    SwarmOffsetTable *offset_table_40; /* 0x040: scene object offset table */
    u8 reserved_44[0xA8];            /* TODO: identify fields 0x44-0xEB */
    AnimDecalNode *visible_list[ANIM_VISIBLE_DECAL_LIMIT]; /* 0x0EC: visible decal/world list */
    s32 visible_count;               /* 0x8EC: count of entries in visible_list */
} AnimSceneRegistryView;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimSceneRegistryView, base_data_14) == 0x014U, "AnimSceneRegistryView base_data_14 mismatch");
STATIC_ASSERT(offsetof(AnimSceneRegistryView, offset_table_40) == 0x040U,
              "AnimSceneRegistryView offset_table_40 mismatch");
STATIC_ASSERT(offsetof(AnimSceneRegistryView, visible_list) == 0x0ECU, "AnimSceneRegistryView visible_list mismatch");
STATIC_ASSERT(offsetof(AnimSceneRegistryView, visible_count) == 0x8ECU,
              "AnimSceneRegistryView visible_count mismatch");
#endif

/* Mesh actor node stored in AnimMeshPool / gAnimState_0044..0045. */
typedef struct AnimMeshNode {
    u8 reserved_00[0xC8];       /* TODO: identify fields 0x000-0x0C7 */
    BBox3f bounds_c8;           /* 0x0C8: world-space bounding box */
    u32 status_flags;           /* 0x0E0: mesh status bitflags */
    u8 reserved_e4[0x70];       /* TODO: identify fields 0x0E4-0x153 */
    s32 active_timer_154;       /* 0x154: non-zero while ref_count stays held across frames */
    u8 reserved_158[0x15C];     /* TODO: identify fields 0x158-0x2B3 */
    struct AnimMeshNode *next;  /* 0x2B4: active list next pointer */
    s32 *ref_count;             /* 0x2B8: optional external reference counter */
} AnimMeshNode;

STATIC_ASSERT(offsetof(AnimMeshNode, bounds_c8) == 0x0C8U, "AnimMeshNode bounds_c8 mismatch");
STATIC_ASSERT(offsetof(AnimMeshNode, status_flags) == 0x0E0U, "AnimMeshNode status_flags mismatch");
STATIC_ASSERT(offsetof(AnimMeshNode, active_timer_154) == 0x154U, "AnimMeshNode active_timer_154 mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimMeshNode, next) == 0x2B4U, "AnimMeshNode next mismatch");
STATIC_ASSERT(offsetof(AnimMeshNode, ref_count) == 0x2B8U, "AnimMeshNode ref_count mismatch");
#endif

/* Source descriptor copied into RenderMesh_Update_0020 by Anim_Update_0043. */
typedef struct AnimMeshSpawnSource {
    u8 slot_id_00;         /* 0x000: render-set slot byte (0xFF triggers lookup) */
    u8 reserved_01[3];     /* TODO: identify bytes 0x01-0x03 */
    Vec3f pos;             /* 0x004: spawn world position */
    void *sector_10;       /* 0x010: sector pointer */
    s32 table_entry_14;    /* 0x014: render-set table entry */
    Vec3f vel;             /* 0x018: spawn velocity */
    u8 reserved_24[0x1C];  /* TODO: identify fields 0x024-0x03F */
    Vec3f scale;           /* 0x040: spawn scale */
    u8 reserved_4c[0x10];  /* TODO: identify fields 0x04C-0x05B */
    f32 yaw_5c;            /* 0x05C: spawn yaw angle */
    u8 reserved_60[0x64];  /* TODO: identify fields 0x060-0x0C3 */
    u16 subtype_c4;        /* 0x0C4: subtype/span identifier */
    u8 reserved_c6[0x123]; /* TODO: identify fields 0x0C6-0x1E8 */
    u8 life_param_1e9;     /* 0x1E9: lifetime parameter byte */
} AnimMeshSpawnSource;

STATIC_ASSERT(offsetof(AnimMeshSpawnSource, pos) == 0x004U, "AnimMeshSpawnSource pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimMeshSpawnSource, sector_10) == 0x010U, "AnimMeshSpawnSource sector_10 mismatch");
STATIC_ASSERT(offsetof(AnimMeshSpawnSource, table_entry_14) == 0x014U, "AnimMeshSpawnSource table_entry_14 mismatch");
STATIC_ASSERT(offsetof(AnimMeshSpawnSource, vel) == 0x018U, "AnimMeshSpawnSource vel mismatch");
STATIC_ASSERT(offsetof(AnimMeshSpawnSource, scale) == 0x040U, "AnimMeshSpawnSource scale mismatch");
STATIC_ASSERT(offsetof(AnimMeshSpawnSource, yaw_5c) == 0x05CU, "AnimMeshSpawnSource yaw_5c mismatch");
STATIC_ASSERT(offsetof(AnimMeshSpawnSource, subtype_c4) == 0x0C4U, "AnimMeshSpawnSource subtype_c4 mismatch");
STATIC_ASSERT(offsetof(AnimMeshSpawnSource, life_param_1e9) == 0x1E9U, "AnimMeshSpawnSource life_param_1e9 mismatch");
#endif

/* Mesh actor pool overlaid on gRenderState_0105. */
typedef struct AnimMeshPool {
    u8 reserved_00[0x5800];      /* TODO: identify preceding render state fields */
    SwarmListHeader free_list;   /* 0x5800: free mesh node list */
    SwarmListHeader active_list; /* 0x5814: active mesh node list (count at 0x5824) */
} AnimMeshPool;

STATIC_ASSERT(offsetof(AnimMeshPool, free_list) == 0x5800U, "AnimMeshPool free_list mismatch");
STATIC_ASSERT(offsetof(AnimMeshPool, active_list) == 0x5814U, "AnimMeshPool active_list mismatch");

#endif /* ANIM_SYSTEM_PART03_H */
