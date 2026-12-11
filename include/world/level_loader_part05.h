#ifndef WORLD_LEVEL_LOADER_PART05_H
#define WORLD_LEVEL_LOADER_PART05_H

#include "common.h"
#include "types/swarm_structs.h"

#define LEVEL_LOAD_DEG_TO_RAD                0.01745329424738884f
#define LEVEL_LOAD_ANIM_MAT_SCALE            122.87999725341797f
#define LEVEL_LOAD_LIGHT_SCALE_ONE           1.0f
#define LEVEL_LOAD_SUB_ACTOR_SCALE_HALF      0.5f

#define LEVEL_LOAD_LIGHT_DIR_X               (-0.6674240231513977f)
#define LEVEL_LOAD_LIGHT_DIR_Y               0.9534620046615601f
#define LEVEL_LOAD_LIGHT_DIR_Z               (-0.5720779895782471f)

#define LEVEL_LOAD_AIM_PARAM_90              0.25f
#define LEVEL_LOAD_AIM_PARAM_94              0.1875f
#define LEVEL_LOAD_AIM_PARAM_98              0.25f
#define LEVEL_LOAD_AIM_PARAM_A0              1.5707964897155762f
#define LEVEL_LOAD_AIM_PARAM_AC              437.5f
#define LEVEL_LOAD_AIM_PARAM_B0              (-675.0f)

#define LEVEL_LOAD_OBJ_INDEX_HEADER_SIZE     0x18
#define LEVEL_LOAD_ANIM_POOL_COUNT           0x20
#define LEVEL_LOAD_ANIM_MAT_MODE_8           8
#define LEVEL_LOAD_ANIM_MAT_FLAG_4           4U

#define LEVEL_LOAD_FX_POOL_COUNT             0x20
#define LEVEL_LOAD_FX_NEXT_OFFSET            0x02B0U
#define LEVEL_LOAD_FX_PREV_OFFSET            0x02B4U

#define LEVEL_LOAD_LIGHT_POOL_COUNT          8

#define LEVEL_LOAD_SPRITE_POOL_COUNT         0x40
#define LEVEL_LOAD_SPRITE_KIND_2             2U
#define LEVEL_LOAD_SPRITE_PRIMARY_NEXT_OFF   0x01CCU
#define LEVEL_LOAD_SPRITE_PRIMARY_PREV_OFF   0x01D0U
#define LEVEL_LOAD_SPRITE_ACTIVE_NEXT_OFF    0x01D4U
#define LEVEL_LOAD_SPRITE_ACTIVE_PREV_OFF    0x01D8U
#define LEVEL_LOAD_SPRITE_BUCKET_COUNT       3
#define LEVEL_LOAD_QUAD_VTX_COUNT            4
#define LEVEL_LOAD_QUAD_TC_MIN               (-0x8000)
#define LEVEL_LOAD_ANGLE_HALF_PI_BITS        0x3FC90FDB
#define LEVEL_LOAD_ANGLE_TWO_PI_BITS         0x40C90FDB

#define LEVEL_LOAD_PARTICLE_BLOCK_A_STRIDE   0x54
#define LEVEL_LOAD_PARTICLE_BLOCK_A_COUNT    0x20
#define LEVEL_LOAD_PARTICLE_BLOCK_B_STRIDE   0x1C
#define LEVEL_LOAD_PARTICLE_BLOCK_B_COUNT    3
#define LEVEL_LOAD_PARTICLE_NODE_B_COUNT     0x60
#define LEVEL_LOAD_PARTICLE_ACTIVE_LISTS     0x0A
#define LEVEL_LOAD_PARTICLE_SLOT_COUNT       0x64

#define LEVEL_LOAD_ACTOR_MAIN_FLAGS          0x03110000U
#define LEVEL_LOAD_ACTOR_UNFROZEN_FLAG       0x10000000U
#define LEVEL_LOAD_ACTOR_SUB_SET_FLAG        0x00200000U
#define LEVEL_LOAD_ACTOR_SUB_CLEAR_MASK      0xFFFEFFFFU
#define LEVEL_LOAD_SUB_EVT_MODE_2            2U
#define LEVEL_LOAD_FREEZE_ACTIVE             1U

#define LEVEL_LOAD_WORLD_MODE_GAMEPLAY       0x0C
#define LEVEL_LOAD_PLAYER_STATE_4            4
#define LEVEL_LOAD_PLAYER_STAT_GROUP_COUNT   4
#define LEVEL_LOAD_MISSION_TEXT_CATEGORY     0x2710

#define LEVEL_LOAD_HUD_Y_OFFSET_96           0x60U
#define LEVEL_LOAD_DESC_FILTER_PLAYER        0x0B
#define LEVEL_LOAD_DESC_FILTER_ANY           (-1)
#define LEVEL_LOAD_MODEL_SINGLE_LOW          0x0066
#define LEVEL_LOAD_MODEL_SINGLE_HIGH         0x0067
#define LEVEL_LOAD_MODEL_MULTI_LOW           0x03E8
#define LEVEL_LOAD_MODEL_MULTI_HIGH          0x03E9

/* Generic scalar and pointer slot views over byte-array globals. */
typedef struct LevelLoadS32Slot {
    s32 value; /* 0x00: signed 32-bit global scalar */
} LevelLoadS32Slot;

typedef struct LevelLoadU16Slot {
    u16 value; /* 0x00: unsigned 16-bit global scalar */
} LevelLoadU16Slot;

typedef struct LevelLoadPtrSlot {
    void *ptr; /* 0x00: pointer stored in a global table slot */
} LevelLoadPtrSlot;

typedef struct LevelLoadByteSlot {
    u8 byte_00; /* 0x00: byte-addressed ROM/resource base */
} LevelLoadByteSlot;

/* Resource handle wrapping a SwarmOffsetTable pointer at offset 0x00. */
typedef struct LevelLoadResourceHandle {
    SwarmOffsetTable *table; /* 0x00: root offset table for loaded chunk */
} LevelLoadResourceHandle;

/* Handle slot passed to LevelLoad_Update_0046 fixup callback. */
typedef struct LevelLoadHandleSlot {
    LevelLoadResourceHandle *handle; /* 0x00: pointer to loaded resource handle */
} LevelLoadHandleSlot;

/* 0x20-byte entry inside the secondary reference table (sub-table 2 of level->ref_table_58). */
typedef struct LevelLoadRefItem {
    u8 reserved_00[0x20U]; /* TODO: identify reference item fields */
} LevelLoadRefItem;

STATIC_ASSERT(sizeof(LevelLoadRefItem) == 0x20U, "LevelLoadRefItem size mismatch");

/* Reference table header (0x08-byte prefix followed by stride-0x20 items). */
typedef struct LevelLoadRefTable {
    u32 reserved_00[2];        /* TODO: identify 8-byte table header */
    LevelLoadRefItem items[1]; /* 0x08: stride-0x20 item array */
} LevelLoadRefTable;

STATIC_ASSERT(offsetof(LevelLoadRefTable, items) == 0x08U, "LevelLoadRefTable items mismatch");

/* 0x30-byte entry in path/trigger section patched by LevelLoad_Update_0046. */
typedef struct LevelLoadPathEntry {
    s32 ref_00;            /* 0x00: initially item index (-1=none), patched to LevelLoadRefItem address */
    f32 angle_04;          /* 0x04: angle converted from degrees to wrapped radians */
    u8 reserved_08[0x28U]; /* TODO: identify remaining path entry fields 0x08-0x2F */
} LevelLoadPathEntry;

STATIC_ASSERT(sizeof(LevelLoadPathEntry) == 0x30U, "LevelLoadPathEntry size mismatch");
STATIC_ASSERT(offsetof(LevelLoadPathEntry, angle_04) == 0x04U, "LevelLoadPathEntry angle_04 mismatch");

/* Section header containing stride-0x30 path entries starting at offset 0x14. */
typedef struct LevelLoadPathSection {
    u32 reserved_00;              /* TODO: identify header word at 0x00 */
    s32 count_04;                 /* 0x04: number of path entries */
    u8 reserved_08[0x0CU];        /* TODO: identify header fields 0x08-0x13 */
    LevelLoadPathEntry entries[1]; /* 0x14: stride-0x30 path entries */
} LevelLoadPathSection;

STATIC_ASSERT(offsetof(LevelLoadPathSection, count_04) == 0x04U, "LevelLoadPathSection count_04 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPathSection, entries) == 0x14U, "LevelLoadPathSection entries mismatch");

/* Level loader context subset accessed by LevelLoad_Update_0046. */
typedef struct LevelLoadContext {
    u8 reserved_00[0x58U];         /* TODO: identify fields 0x00-0x57 */
    SwarmOffsetTable *ref_table_58; /* 0x58: offset table providing reference sub-table 2 */
    u8 reserved_5c[0x0CU];         /* TODO: identify fields 0x5C-0x67 */
    SwarmOffsetTable *path_table_68; /* 0x68: stored root path table after fixup */
} LevelLoadContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(LevelLoadContext, ref_table_58) == 0x58U, "LevelLoadContext ref_table_58 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, path_table_68) == 0x68U, "LevelLoadContext path_table_68 mismatch");
#endif

/* 0x1C-byte geometry metadata record populated by LevelLoad_Update_0047. */
typedef struct LevelLoadGeomInfo {
    u32 words[7]; /* 0x00-0x1B: 7-word geometry descriptor; word[2] cleared when lookup fails */
} LevelLoadGeomInfo;

STATIC_ASSERT(sizeof(LevelLoadGeomInfo) == 0x1CU, "LevelLoadGeomInfo size mismatch");

/* 0x1C0-byte doubly-linked animation pool entry initialized by LevelLoad_Update_0048. */
typedef struct LevelLoadAnimEntry {
    u8 reserved_00[0x1B8U];          /* TODO: identify anim entry fields 0x000-0x1B7 */
    struct LevelLoadAnimEntry *prev_1b8; /* 0x1B8: intrusive doubly-linked prev pointer */
    struct LevelLoadAnimEntry *next_1bc; /* 0x1BC: intrusive doubly-linked next pointer */
} LevelLoadAnimEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(LevelLoadAnimEntry) == 0x1C0U, "LevelLoadAnimEntry size mismatch");
STATIC_ASSERT(offsetof(LevelLoadAnimEntry, prev_1b8) == 0x1B8U, "LevelLoadAnimEntry prev_1b8 mismatch");
STATIC_ASSERT(offsetof(LevelLoadAnimEntry, next_1bc) == 0x1BCU, "LevelLoadAnimEntry next_1bc mismatch");
#endif

/* Animation pool (32 entries + free/active heads) initialized by LevelLoad_Update_0048. */
typedef struct LevelLoadAnimPool {
    LevelLoadAnimEntry entries[LEVEL_LOAD_ANIM_POOL_COUNT]; /* 0x0000: 32 stride-0x1C0 entries */
    LevelLoadAnimEntry *free_head_3800;                     /* 0x3800: free list head */
    LevelLoadAnimEntry *active_head_3804;                   /* 0x3804: active list head */
    s32 active_count_3808;                                  /* 0x3808: active entry count */
} LevelLoadAnimPool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(LevelLoadAnimPool, free_head_3800) == 0x3800U,
              "LevelLoadAnimPool free_head_3800 mismatch");
STATIC_ASSERT(offsetof(LevelLoadAnimPool, active_head_3804) == 0x3804U,
              "LevelLoadAnimPool active_head_3804 mismatch");
STATIC_ASSERT(offsetof(LevelLoadAnimPool, active_count_3808) == 0x3808U,
              "LevelLoadAnimPool active_count_3808 mismatch");
#endif

/* Global material/effect state initialized in gWorldState_0076 and gAnimState_0019. */
typedef struct LevelLoadMaterialState {
    s32 mode_00;           /* 0x00: mode code (set to 8) */
    u32 flags_04;          /* 0x04: bitflags (bit 2 set) */
    u8 reserved_08[0x0AU]; /* TODO: identify fields 0x08-0x11 */
    u8 byte_12;            /* 0x12: cleared to 0 */
    u8 reserved_13;        /* TODO: identify byte at 0x13 */
    s32 flag_14;           /* 0x14: enable/variant flag */
    f32 scale_18;          /* 0x18: scale parameter X (122.88f for anim state) */
    f32 scale_1c;          /* 0x1C: scale parameter Y (122.88f for anim state) */
} LevelLoadMaterialState;

STATIC_ASSERT(offsetof(LevelLoadMaterialState, flags_04) == 0x04U, "LevelLoadMaterialState flags_04 mismatch");
STATIC_ASSERT(offsetof(LevelLoadMaterialState, byte_12) == 0x12U, "LevelLoadMaterialState byte_12 mismatch");
STATIC_ASSERT(offsetof(LevelLoadMaterialState, flag_14) == 0x14U, "LevelLoadMaterialState flag_14 mismatch");
STATIC_ASSERT(offsetof(LevelLoadMaterialState, scale_18) == 0x18U, "LevelLoadMaterialState scale_18 mismatch");
STATIC_ASSERT(offsetof(LevelLoadMaterialState, scale_1c) == 0x1CU, "LevelLoadMaterialState scale_1c mismatch");

/* 0x2C0-byte entry in the pool initialized by LevelLoad_Update_0049. */
typedef struct LevelLoadFxPoolEntry {
    u8 reserved_00[0x2C0U]; /* TODO: identify entry fields (list links at 0x2B0/0x2B4) */
} LevelLoadFxPoolEntry;

STATIC_ASSERT(sizeof(LevelLoadFxPoolEntry) == 0x2C0U, "LevelLoadFxPoolEntry size mismatch");

/* Pool of 32 stride-0x2C0 entries + free/active lists initialized by LevelLoad_Update_0049. */
typedef struct LevelLoadFxPool {
    LevelLoadFxPoolEntry entries[LEVEL_LOAD_FX_POOL_COUNT]; /* 0x0000: 32 entries */
    SwarmListHeader free_list_5800;                         /* 0x5800: free list header */
    SwarmListHeader active_list_5814;                       /* 0x5814: active list header */
} LevelLoadFxPool;

STATIC_ASSERT(offsetof(LevelLoadFxPool, free_list_5800) == 0x5800U, "LevelLoadFxPool free_list_5800 mismatch");
STATIC_ASSERT(offsetof(LevelLoadFxPool, active_list_5814) == 0x5814U, "LevelLoadFxPool active_list_5814 mismatch");

/* 0x18-byte light/channel entry initialized by LevelLoad_Update_0050. */
typedef struct LevelLoadLightEntry {
    u32 next_00;           /* 0x00: intrusive list next link */
    u32 prev_04;           /* 0x04: intrusive list prev link */
    s32 state_08;          /* 0x08: cleared to 0 */
    f32 scale_0c;          /* 0x0C: initialized to 1.0f */
    u8 reserved_10[0x06U]; /* TODO: identify bytes 0x10-0x15 */
    s16 flag_16;           /* 0x16: cleared to 0 */
} LevelLoadLightEntry;

STATIC_ASSERT(sizeof(LevelLoadLightEntry) == 0x18U, "LevelLoadLightEntry size mismatch");
STATIC_ASSERT(offsetof(LevelLoadLightEntry, state_08) == 0x08U, "LevelLoadLightEntry state_08 mismatch");
STATIC_ASSERT(offsetof(LevelLoadLightEntry, scale_0c) == 0x0CU, "LevelLoadLightEntry scale_0c mismatch");
STATIC_ASSERT(offsetof(LevelLoadLightEntry, flag_16) == 0x16U, "LevelLoadLightEntry flag_16 mismatch");

/* Pool of 8 light entries initialized by LevelLoad_Update_0050. */
typedef struct LevelLoadLightPool {
    SwarmListHeader active_list_00;                        /* 0x00: active list header */
    SwarmListHeader free_list_14;                          /* 0x14: free list header */
    LevelLoadLightEntry entries_28[LEVEL_LOAD_LIGHT_POOL_COUNT]; /* 0x28: 8 stride-0x18 entries */
} LevelLoadLightPool;

STATIC_ASSERT(offsetof(LevelLoadLightPool, free_list_14) == 0x14U, "LevelLoadLightPool free_list_14 mismatch");
STATIC_ASSERT(offsetof(LevelLoadLightPool, entries_28) == 0x28U, "LevelLoadLightPool entries_28 mismatch");

/* Directional light record initialized by LevelLoad_Update_0051. */
typedef struct LevelLoadDirLight {
    u8 reserved_00[0x14U]; /* TODO: identify fields 0x00-0x13 */
    Vec3f dir_14;          /* 0x14: light direction vector normalized by Math_Update_0011 */
    s32 active_20;         /* 0x20: set to 1 when initialized */
} LevelLoadDirLight;

STATIC_ASSERT(offsetof(LevelLoadDirLight, dir_14) == 0x14U, "LevelLoadDirLight dir_14 mismatch");
STATIC_ASSERT(offsetof(LevelLoadDirLight, active_20) == 0x20U, "LevelLoadDirLight active_20 mismatch");

/* 0x1E0-byte sprite/effect entry initialized by LevelLoad_Update_0052. */
typedef struct LevelLoadSpriteEntry {
    u8 kind_00;             /* 0x00: entry kind (set to 2) */
    u8 reserved_01[0x13U];  /* TODO: identify fields 0x01-0x13 */
    void *render_state_14;  /* 0x14: points to gRenderState_0058 */
    u8 reserved_18[0x34U];  /* TODO: identify fields 0x18-0x4B */
    s32 slot_4c;            /* 0x4C: cleared to 0 */
    u8 reserved_50[0x170U]; /* TODO: identify fields 0x50-0x1BF */
    s32 slot_1c0;           /* 0x1C0: cleared to 0 */
    u32 reserved_1c4;       /* TODO: identify word at 0x1C4 */
    s32 slot_1c8;           /* 0x1C8: cleared to 0 */
    u8 reserved_1cc[0x14U]; /* TODO: intrusive links at 0x1CC/0x1D0 and 0x1D4/0x1D8 */
} LevelLoadSpriteEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(LevelLoadSpriteEntry) == 0x1E0U, "LevelLoadSpriteEntry size mismatch");
STATIC_ASSERT(offsetof(LevelLoadSpriteEntry, render_state_14) == 0x14U,
              "LevelLoadSpriteEntry render_state_14 mismatch");
STATIC_ASSERT(offsetof(LevelLoadSpriteEntry, slot_4c) == 0x4CU, "LevelLoadSpriteEntry slot_4c mismatch");
STATIC_ASSERT(offsetof(LevelLoadSpriteEntry, slot_1c0) == 0x1C0U, "LevelLoadSpriteEntry slot_1c0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadSpriteEntry, slot_1c8) == 0x1C8U, "LevelLoadSpriteEntry slot_1c8 mismatch");
#endif

/* Pool of 64 sprite entries + list headers initialized by LevelLoad_Update_0052. */
typedef struct LevelLoadSpritePool {
    LevelLoadSpriteEntry entries[LEVEL_LOAD_SPRITE_POOL_COUNT]; /* 0x0000: 64 entries */
    SwarmListHeader free_list_7800;                             /* 0x7800: free list header */
    SwarmListHeader active_list_7814;                           /* 0x7814: active list header */
    SwarmListHeader bucket_lists_7828[LEVEL_LOAD_SPRITE_BUCKET_COUNT]; /* 0x7828: 3 bucket lists */
    s32 owner_7864;                                             /* 0x7864: owner/context parameter */
} LevelLoadSpritePool;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(LevelLoadSpritePool, free_list_7800) == 0x7800U,
              "LevelLoadSpritePool free_list_7800 mismatch");
STATIC_ASSERT(offsetof(LevelLoadSpritePool, active_list_7814) == 0x7814U,
              "LevelLoadSpritePool active_list_7814 mismatch");
STATIC_ASSERT(offsetof(LevelLoadSpritePool, bucket_lists_7828) == 0x7828U,
              "LevelLoadSpritePool bucket_lists_7828 mismatch");
STATIC_ASSERT(offsetof(LevelLoadSpritePool, owner_7864) == 0x7864U,
              "LevelLoadSpritePool owner_7864 mismatch");
#endif

/* 0x10-byte N64 Vtx_t quad vertex initialized at gRenderState_0060. */
typedef struct LevelLoadQuadVtx {
    s16 x;    /* 0x00: vertex X position */
    s16 y;    /* 0x02: vertex Y position */
    s16 z;    /* 0x04: vertex Z position */
    u16 flag; /* 0x06: vertex flags */
    s16 tc_s; /* 0x08: texture S coordinate */
    s16 tc_t; /* 0x0A: texture T coordinate */
    u8 r;     /* 0x0C: vertex red */
    u8 g;     /* 0x0D: vertex green */
    u8 b;     /* 0x0E: vertex blue */
    u8 a;     /* 0x0F: vertex alpha */
} LevelLoadQuadVtx;

STATIC_ASSERT(sizeof(LevelLoadQuadVtx) == 0x10U, "LevelLoadQuadVtx size mismatch");

/* 0xB8-byte secondary node registered via ActorFx_Get_0068 in LevelLoad_Update_0053. */
typedef struct LevelLoadFxNodeB {
    u8 reserved_00[0xB8U]; /* TODO: identify secondary FX node fields */
} LevelLoadFxNodeB;

STATIC_ASSERT(sizeof(LevelLoadFxNodeB) == 0xB8U, "LevelLoadFxNodeB size mismatch");

/* 0x50-byte particle slot queued into free_list_95a0 by LevelLoad_Update_0053. */
typedef struct LevelLoadParticleSlot {
    u8 reserved_00[0x50U]; /* TODO: identify particle slot fields */
} LevelLoadParticleSlot;

STATIC_ASSERT(sizeof(LevelLoadParticleSlot) == 0x50U, "LevelLoadParticleSlot size mismatch");

/* Composite particle/FX subsystem pool initialized by LevelLoad_Update_0053. */
typedef struct LevelLoadParticlePool {
    u8 reserved_00[0x2580U];                                            /* TODO: identify fields 0x0000-0x257F */
    s32 slot_2580;                                                      /* 0x2580: cleared to 0 */
    u32 reserved_2584;                                                  /* TODO: identify word at 0x2584 */
    LevelLoadFxNodeB nodes_b_2588[LEVEL_LOAD_PARTICLE_NODE_B_COUNT];    /* 0x2588: 96 stride-0xB8 nodes */
    u8 group_6a88[0x0CU];                                               /* 0x6A88: group header for ActorFx_Get_0067/68 */
    u8 block_a_6a94[LEVEL_LOAD_PARTICLE_BLOCK_A_COUNT * LEVEL_LOAD_PARTICLE_BLOCK_A_STRIDE]; /* 0x6A94: 32 x 0x54 pool */
    u8 ctrl_a_7514[0x18U];                                              /* 0x7514: allocator header for block_a */
    u8 block_b_752c[LEVEL_LOAD_PARTICLE_BLOCK_B_COUNT * LEVEL_LOAD_PARTICLE_BLOCK_B_STRIDE]; /* 0x752C: 3 x 0x1C pool */
    u8 ctrl_b_7580[0x18U];                                              /* 0x7580: allocator header for block_b */
    LevelLoadParticleSlot particles_7598[LEVEL_LOAD_PARTICLE_SLOT_COUNT]; /* 0x7598: 100 stride-0x50 slots */
    SwarmListHeader active_lists_94d8[LEVEL_LOAD_PARTICLE_ACTIVE_LISTS]; /* 0x94D8: 10 active list headers */
    SwarmListHeader free_list_95a0;                                     /* 0x95A0: particle free list header */
} LevelLoadParticlePool;

STATIC_ASSERT(offsetof(LevelLoadParticlePool, slot_2580) == 0x2580U,
              "LevelLoadParticlePool slot_2580 mismatch");
STATIC_ASSERT(offsetof(LevelLoadParticlePool, nodes_b_2588) == 0x2588U,
              "LevelLoadParticlePool nodes_b_2588 mismatch");
STATIC_ASSERT(offsetof(LevelLoadParticlePool, group_6a88) == 0x6A88U,
              "LevelLoadParticlePool group_6a88 mismatch");
STATIC_ASSERT(offsetof(LevelLoadParticlePool, block_a_6a94) == 0x6A94U,
              "LevelLoadParticlePool block_a_6a94 mismatch");
STATIC_ASSERT(offsetof(LevelLoadParticlePool, ctrl_a_7514) == 0x7514U,
              "LevelLoadParticlePool ctrl_a_7514 mismatch");
STATIC_ASSERT(offsetof(LevelLoadParticlePool, block_b_752c) == 0x752CU,
              "LevelLoadParticlePool block_b_752c mismatch");
STATIC_ASSERT(offsetof(LevelLoadParticlePool, ctrl_b_7580) == 0x7580U,
              "LevelLoadParticlePool ctrl_b_7580 mismatch");
STATIC_ASSERT(offsetof(LevelLoadParticlePool, particles_7598) == 0x7598U,
              "LevelLoadParticlePool particles_7598 mismatch");
STATIC_ASSERT(offsetof(LevelLoadParticlePool, active_lists_94d8) == 0x94D8U,
              "LevelLoadParticlePool active_lists_94d8 mismatch");
STATIC_ASSERT(offsetof(LevelLoadParticlePool, free_list_95a0) == 0x95A0U,
              "LevelLoadParticlePool free_list_95a0 mismatch");

/* Opaque spawn descriptor pointer target passed to RenderMesh_Update_0040. */
typedef struct LevelLoadSpawnDesc {
    u8 reserved_00[0x28U]; /* TODO: mirrors RenderMeshSpawnDesc */
} LevelLoadSpawnDesc;

/* Static actor descriptor returned by RenderSet_Update_0061. */
typedef struct LevelLoadActorDesc {
    u8 reserved_00[0x0CU];  /* TODO: identify fields 0x00-0x0B */
    s16 model_table_idx_0c; /* 0x0C: index into kActorTable_0009 model table */
    u8 reserved_0e[0x0AU];  /* TODO: identify fields 0x0E-0x17 */
    s32 base_health_18;     /* 0x18: base health shifted left by 8 */
    u8 reserved_1c[0x1CU];  /* TODO: identify fields 0x1C-0x37 */
    Vec3f scale_38;         /* 0x38: actor scale copied to body->scale_40 */
} LevelLoadActorDesc;

STATIC_ASSERT(offsetof(LevelLoadActorDesc, model_table_idx_0c) == 0x0CU,
              "LevelLoadActorDesc model_table_idx_0c mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorDesc, base_health_18) == 0x18U,
              "LevelLoadActorDesc base_health_18 mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorDesc, scale_38) == 0x38U,
              "LevelLoadActorDesc scale_38 mismatch");

/* Stride-0x42 per-player configuration block pointed to by actor->sub_info (0x570). */
typedef struct LevelLoadPlayerConfig {
    s16 stat_00;                                      /* 0x00: cleared to 0 on level spawn */
    s16 stat_02;                                      /* 0x02: cleared to 0 on level spawn */
    s16 stat_04;                                      /* 0x04: cleared to 0 on level spawn */
    s16 stat_06;                                      /* 0x06: cleared to 0 on level spawn */
    s16 stat_08;                                      /* 0x08: cleared to 0 on level spawn */
    s16 stats_0a[LEVEL_LOAD_PLAYER_STAT_GROUP_COUNT]; /* 0x0A: 4-slot stat group */
    s16 stats_12[LEVEL_LOAD_PLAYER_STAT_GROUP_COUNT]; /* 0x12: 4-slot stat group */
    s16 stats_1a[LEVEL_LOAD_PLAYER_STAT_GROUP_COUNT]; /* 0x1A: 4-slot stat group */
    s16 stats_22[LEVEL_LOAD_PLAYER_STAT_GROUP_COUNT]; /* 0x22: 4-slot stat group */
    u8 reserved_2a[0x08U];                            /* TODO: identify fields 0x2A-0x31 */
    s8 variant_32;                                    /* 0x32: character/armor variant selector */
    u8 reserved_33[0x0BU];                            /* TODO: identify fields 0x33-0x3D */
    u8 byte_3e;                                       /* 0x3E: cleared to 0 on level spawn */
    u8 byte_3f;                                       /* 0x3F: cleared to 0 on level spawn */
    u8 flag_40;                                       /* 0x40: alternate model flag when frozen */
    u8 byte_41;                                       /* 0x41: cleared to 0 on level spawn */
} LevelLoadPlayerConfig;

STATIC_ASSERT(sizeof(LevelLoadPlayerConfig) == 0x42U, "LevelLoadPlayerConfig size mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, stats_0a) == 0x0AU, "LevelLoadPlayerConfig stats_0a mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, stats_12) == 0x12U, "LevelLoadPlayerConfig stats_12 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, stats_1a) == 0x1AU, "LevelLoadPlayerConfig stats_1a mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, stats_22) == 0x22U, "LevelLoadPlayerConfig stats_22 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, variant_32) == 0x32U, "LevelLoadPlayerConfig variant_32 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, byte_3e) == 0x3EU, "LevelLoadPlayerConfig byte_3e mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, flag_40) == 0x40U, "LevelLoadPlayerConfig flag_40 mismatch");

/* Session configuration state overlaid at gWorldState_0093. */
typedef struct LevelLoadSessionState {
    u8 reserved_00[0x19U];   /* TODO: identify fields 0x00-0x18 */
    u8 mode_19;              /* 0x19: session mode flag (1 = mission-script/alt mode) */
    u8 reserved_1a[0x1C6U];  /* TODO: identify fields 0x1A-0x1DF */
    s32 text_id_1e0;         /* 0x1E0: default intro mission text ID */
    u8 reserved_1e4[0x28U];  /* TODO: identify fields 0x1E4-0x20B */
    s32 flag_20c;            /* 0x20C: non-zero selects gWorldState_0001 over gMissionState_0559 */
    u8 reserved_210[0x50U];  /* TODO: identify fields 0x210-0x25F */
    s32 override_level_260;  /* 0x260 (0x1E8+0x78): level index for ActorFx_Get_0108; low byte at +0x7B */
    u8 reserved_264[0x10U];  /* TODO: identify fields 0x264-0x273 */
    s32 override_flag_274;   /* 0x274 (0x1E8+0x8C): non-zero overrides intro text via ActorFx_Get_0108 */
} LevelLoadSessionState;

STATIC_ASSERT(offsetof(LevelLoadSessionState, mode_19) == 0x19U, "LevelLoadSessionState mode_19 mismatch");
STATIC_ASSERT(offsetof(LevelLoadSessionState, text_id_1e0) == 0x1E0U,
              "LevelLoadSessionState text_id_1e0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadSessionState, flag_20c) == 0x20CU, "LevelLoadSessionState flag_20c mismatch");
STATIC_ASSERT(offsetof(LevelLoadSessionState, override_level_260) == 0x260U,
              "LevelLoadSessionState override_level_260 mismatch");
STATIC_ASSERT(offsetof(LevelLoadSessionState, override_flag_274) == 0x274U,
              "LevelLoadSessionState override_flag_274 mismatch");

/* 16-byte parameter block copied from camera_574->block_130 to actor->copy_70c. */
typedef struct LevelLoadCameraBlock {
    u32 words[4]; /* 0x00-0x0F: 4-word camera state block */
} LevelLoadCameraBlock;

STATIC_ASSERT(sizeof(LevelLoadCameraBlock) == 0x10U, "LevelLoadCameraBlock size mismatch");

/* Camera view object returned by CameraScript_Update_0026 and stored at actor->camera_574. */
typedef struct LevelLoadCameraView {
    u8 reserved_00[0x130U];         /* TODO: identify fields 0x000-0x12F */
    LevelLoadCameraBlock block_130; /* 0x130: 4-word block copied to actor->copy_70c */
    u8 reserved_140[0x414U];        /* TODO: identify fields 0x140-0x553 */
    u8 script_554[0x04U];           /* 0x554: mission script target passed to MissionScript_Update_0025 */
} LevelLoadCameraView;

STATIC_ASSERT(offsetof(LevelLoadCameraView, block_130) == 0x130U, "LevelLoadCameraView block_130 mismatch");
STATIC_ASSERT(offsetof(LevelLoadCameraView, script_554) == 0x554U, "LevelLoadCameraView script_554 mismatch");

/* 0xBC-byte aim/camera tuning sub-block embedded at actor + 0x808. */
typedef struct LevelLoadAimBlock {
    s32 slot_00;           /* 0x00: initialized to -1 */
    s32 slot_04;           /* 0x04: initialized to -1 */
    s32 slot_08;           /* 0x08: cleared to 0 */
    u8 reserved_0c[0x84U]; /* TODO: identify fields 0x0C-0x8F */
    f32 param_90;          /* 0x90: initialized to 0.25f */
    f32 param_94;          /* 0x94: initialized to 0.1875f */
    f32 param_98;          /* 0x98: initialized to 0.25f */
    s32 slot_9c;           /* 0x9C: cleared to 0 */
    f32 param_a0;          /* 0xA0: initialized to half-pi (1.5707965f) */
    s32 slot_a4;           /* 0xA4: cleared to 0 */
    s32 slot_a8;           /* 0xA8: cleared to 0 */
    f32 param_ac;          /* 0xAC: initialized to 437.5f */
    f32 param_b0;          /* 0xB0: initialized to -675.0f */
    s32 slot_b4;           /* 0xB4: cleared to 0 */
    s32 slot_b8;           /* 0xB8: cleared to 0 */
} LevelLoadAimBlock;

STATIC_ASSERT(sizeof(LevelLoadAimBlock) == 0xBCU, "LevelLoadAimBlock size mismatch");
STATIC_ASSERT(offsetof(LevelLoadAimBlock, param_90) == 0x90U, "LevelLoadAimBlock param_90 mismatch");
STATIC_ASSERT(offsetof(LevelLoadAimBlock, param_a0) == 0xA0U, "LevelLoadAimBlock param_a0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadAimBlock, param_ac) == 0xACU, "LevelLoadAimBlock param_ac mismatch");
STATIC_ASSERT(offsetof(LevelLoadAimBlock, slot_b8) == 0xB8U, "LevelLoadAimBlock slot_b8 mismatch");

/* 0x3C-byte HUD/reticle widget slot configured by Ai_Get_0014 / Ai_Update_0015. */
typedef struct LevelLoadHudSlot {
    u8 reserved_00[0x3CU]; /* TODO: identify HUD widget slot fields */
} LevelLoadHudSlot;

STATIC_ASSERT(sizeof(LevelLoadHudSlot) == 0x3CU, "LevelLoadHudSlot size mismatch");

/* 0x2B0-byte actor render/collision body embedded twice (0x000 main body, 0x2B0 sub/viewmodel body). */
typedef struct LevelLoadActorBody {
    u8 reserved_00[0x10U];          /* TODO: identify fields 0x000-0x00F */
    void *sector_10;                /* 0x010: active sector/effect target */
    const LevelLoadActorDesc *desc_14; /* 0x014: static actor descriptor */
    u8 reserved_18[0x28U];          /* TODO: identify fields 0x018-0x03F */
    Vec3f scale_40;                 /* 0x040: actor scale vector */
    u8 reserved_4c[0x94U];          /* TODO: identify fields 0x04C-0x0DF */
    u32 status_flags;               /* 0x0E0: actor status bitflags */
    u8 reserved_e4[0x6CU];          /* TODO: identify fields 0x0E4-0x14F */
    s32 flags_block_150;            /* 0x150: start of actor event/flags block (0x400 on sub_body) */
    s32 slot_154;                   /* 0x154: secondary health value (base_health << 8) */
    u8 reserved_158[0x09U];         /* TODO: identify fields 0x158-0x160 */
    s8 byte_161;                    /* 0x161: set to -1 on descriptor reload */
    u8 reserved_162[0x22U];         /* TODO: identify fields 0x162-0x183 */
    s8 byte_184;                    /* 0x184: set to -1 on sub_body (0x434 on player actor) */
    u8 reserved_185[0x37U];         /* TODO: identify fields 0x185-0x1BB */
    void *owner_actor_1bc;          /* 0x1BC: owning player actor pointer (0x46C on sub_body) */
    u8 reserved_1c0[0x94U];         /* TODO: identify fields 0x1C0-0x253 */
    void *cb_254;                   /* 0x254: frozen-mode callback (ActorState_Update_0005) */
    void *cb_258;                   /* 0x258: callback (ActorState_Update_0004) */
    u32 reserved_25c;               /* TODO: identify word at 0x25C */
    void *cb_260;                   /* 0x260: callback (PlayerMove_Update_0046) */
    void *cb_264;                   /* 0x264: update callback (RenderMesh_Update_0042 / PlayerMove_Update_0091) */
    void *cb_268;                   /* 0x268: callback (PlayerMove_Update_0044) */
    u8 reserved_26c[0x44U];         /* TODO: identify trailing body fields 0x26C-0x2AF */
} LevelLoadActorBody;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(LevelLoadActorBody) == 0x2B0U, "LevelLoadActorBody size mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorBody, desc_14) == 0x14U, "LevelLoadActorBody desc_14 mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorBody, scale_40) == 0x40U, "LevelLoadActorBody scale_40 mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorBody, status_flags) == 0xE0U, "LevelLoadActorBody status_flags mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorBody, flags_block_150) == 0x150U,
              "LevelLoadActorBody flags_block_150 mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorBody, slot_154) == 0x154U, "LevelLoadActorBody slot_154 mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorBody, byte_161) == 0x161U, "LevelLoadActorBody byte_161 mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorBody, byte_184) == 0x184U, "LevelLoadActorBody byte_184 mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorBody, owner_actor_1bc) == 0x1BCU,
              "LevelLoadActorBody owner_actor_1bc mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorBody, cb_254) == 0x254U, "LevelLoadActorBody cb_254 mismatch");
STATIC_ASSERT(offsetof(LevelLoadActorBody, cb_264) == 0x264U, "LevelLoadActorBody cb_264 mismatch");
#endif

/* Player actor instance initialized by LevelLoad_Update_0055 through LevelLoad_Update_0058. */
typedef struct LevelLoadPlayerActor {
    LevelLoadActorBody main_body;          /* 0x000: primary actor body */
    LevelLoadActorBody sub_body;           /* 0x2B0: secondary/viewmodel actor body */
    u8 reserved_560[0x08U];                /* TODO: identify fields 0x560-0x567 */
    s32 slot_568;                          /* 0x568: player state/spawn mode (set to 4) */
    s32 port_index_56c;                    /* 0x56C: controller port index */
    LevelLoadPlayerConfig *sub_info;       /* 0x570: player configuration descriptor */
    LevelLoadCameraView *camera_574;       /* 0x574: assigned camera view handle */
    s32 variant_id_578;                    /* 0x578: character/armor variant ID */
    s32 health_57c;                        /* 0x57C: fixed-point health (base_health << 8) */
    u8 reserved_580[0x07U];                /* TODO: identify fields 0x580-0x586 */
    u8 slot_587;                           /* 0x587: level/rank byte */
    s32 slot_588;                          /* 0x588: active level/spawn state ID */
    u8 reserved_58c[0x34U];                /* TODO: identify fields 0x58C-0x5BF */
    s16 weapon_slot_5c0;                   /* 0x5C0: active weapon slot (-1=none) */
    u8 reserved_5c2[0x06U];                /* TODO: identify fields 0x5C2-0x5C7 */
    s32 slot_5c8;                          /* 0x5C8: initialized to 1 */
    u8 reserved_5cc[0x64U];                /* TODO: identify fields 0x5CC-0x62F */
    s32 slot_630;                          /* 0x630: cleared to 0 */
    s32 slot_634;                          /* 0x634: cleared to 0 */
    s32 slot_638;                          /* 0x638: cleared to 0 */
    s32 slot_63c;                          /* 0x63C: cleared to 0 */
    s32 slot_640;                          /* 0x640: cleared to 0 */
    s32 slot_644;                          /* 0x644: cleared to 0 */
    u8 reserved_648[0x10U];                /* TODO: identify fields 0x648-0x657 */
    void *slot_658;                        /* 0x658: handle passed to CoreCmd_Update_0051 / MissionScript */
    u8 reserved_65c[0xB0U];                /* TODO: identify fields 0x65C-0x70B */
    LevelLoadCameraBlock copy_70c;         /* 0x70C: copied from camera_574->block_130 */
    u8 reserved_71c[0x4CU];                /* TODO: identify fields 0x71C-0x767 */
    s32 slot_768;                          /* 0x768: cleared to 0 */
    u8 reserved_76c[0x88U];                /* TODO: identify fields 0x76C-0x7F3 */
    s32 slot_7f4;                          /* 0x7F4: intro/script active flag */
    u8 reserved_7f8[0x04U];                /* TODO: identify word at 0x7F8 */
    s32 slot_7fc;                          /* 0x7FC: initialized to -1 */
    s32 slot_800;                          /* 0x800: initialized to -1 */
    u32 reserved_804;                      /* TODO: identify word at 0x804 */
    LevelLoadAimBlock aim_808;             /* 0x808: aim/camera tuning block */
    u32 reserved_8c4;                      /* TODO: identify word at 0x8C4 */
    u8 slot_8c8[0x1CCU];                   /* 0x8C8: sub-block initialized by ActorSlot_Calc_0100 */
    LevelLoadHudSlot hud_slots_a94[8];     /* 0xA94: 8 stride-0x3C HUD widget slots */
    u8 reserved_c74[0x08U];                /* TODO: identify fields 0xC74-0xC7B */
    s32 slot_c7c;                          /* 0xC7C: cleared to 0 */
    u8 reserved_c80[0x0CU];                /* TODO: identify fields 0xC80-0xC8B */
    s32 slot_c8c;                          /* 0xC8C: cleared to 0 */
    u8 reserved_c90[0x14U];                /* TODO: identify fields 0xC90-0xCA3 */
    s32 slot_ca4;                          /* 0xCA4: cleared to 0 in session mode 1 */
} LevelLoadPlayerActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, sub_body) == 0x2B0U,
              "LevelLoadPlayerActor sub_body mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_568) == 0x568U,
              "LevelLoadPlayerActor slot_568 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, sub_info) == 0x570U,
              "LevelLoadPlayerActor sub_info mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, camera_574) == 0x574U,
              "LevelLoadPlayerActor camera_574 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, variant_id_578) == 0x578U,
              "LevelLoadPlayerActor variant_id_578 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, health_57c) == 0x57CU,
              "LevelLoadPlayerActor health_57c mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_587) == 0x587U,
              "LevelLoadPlayerActor slot_587 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_588) == 0x588U,
              "LevelLoadPlayerActor slot_588 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, weapon_slot_5c0) == 0x5C0U,
              "LevelLoadPlayerActor weapon_slot_5c0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_5c8) == 0x5C8U,
              "LevelLoadPlayerActor slot_5c8 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_630) == 0x630U,
              "LevelLoadPlayerActor slot_630 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_658) == 0x658U,
              "LevelLoadPlayerActor slot_658 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, copy_70c) == 0x70CU,
              "LevelLoadPlayerActor copy_70c mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_768) == 0x768U,
              "LevelLoadPlayerActor slot_768 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_7f4) == 0x7F4U,
              "LevelLoadPlayerActor slot_7f4 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_7fc) == 0x7FCU,
              "LevelLoadPlayerActor slot_7fc mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, aim_808) == 0x808U,
              "LevelLoadPlayerActor aim_808 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_8c8) == 0x8C8U,
              "LevelLoadPlayerActor slot_8c8 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, hud_slots_a94) == 0xA94U,
              "LevelLoadPlayerActor hud_slots_a94 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_c7c) == 0xC7CU,
              "LevelLoadPlayerActor slot_c7c mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_c8c) == 0xC8CU,
              "LevelLoadPlayerActor slot_c8c mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, slot_ca4) == 0xCA4U,
              "LevelLoadPlayerActor slot_ca4 mismatch");
#endif

#endif /* WORLD_LEVEL_LOADER_PART05_H */
