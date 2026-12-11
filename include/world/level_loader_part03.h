#ifndef WORLD_LEVEL_LOADER_PART03_H
#define WORLD_LEVEL_LOADER_PART03_H

#include "common.h"
#include "types/swarm_structs.h"

#define LEVEL_LOAD_HUD_CLEANUP_FLAGS      0x1000
#define LEVEL_LOAD_BOOT_STEP_COUNT        8
#define LEVEL_LOAD_HUD_RESET_COUNT        0x0F
#define LEVEL_LOAD_ANIM_NAME_LIMIT        0x3F

#define LEVEL_LOAD_MTX_COUNT_LARGE        0x0C80
#define LEVEL_LOAD_MTX_COUNT_SMALL        0x0320
#define LEVEL_LOAD_MTX_COUNT_FREEZE_ADD   0x0100
#define LEVEL_LOAD_MTX_ALLOC_FLAGS        3

#define LEVEL_LOAD_CHUNK_LEVEL_INFO       0
#define LEVEL_LOAD_CHUNK_COLLISION        1
#define LEVEL_LOAD_CHUNK_PATHS            2
#define LEVEL_LOAD_CHUNK_ANIM_INSTANCES   3
#define LEVEL_LOAD_CHUNK_GRID_BOUNDS      4
#define LEVEL_LOAD_CHUNK_GRID_SECTIONS    5
#define LEVEL_LOAD_CHUNK_SKY_LAYERS       6
#define LEVEL_LOAD_CHUNK_LINKS            7

#define LEVEL_LOAD_LINK_NODE_COUNT        0x30
#define LEVEL_LOAD_LINK_FLAG_BIT0         0x0001U
#define LEVEL_LOAD_LINK_FLAG_ACTIVE_MASK  0x00F0U

#define LEVEL_LOAD_COLLISION_HEADER_SIZE  0x18
#define LEVEL_LOAD_COLLISION_TRI_SIZE     0x20
#define LEVEL_LOAD_COLLISION_FLAG_BIT10   0x0400U
#define LEVEL_LOAD_COLLISION_FLAG_BIT13   0x2000U
#define LEVEL_LOAD_COLLISION_EDGE_COUNT   3

#define LEVEL_LOAD_ANIM_ACTOR_STRIDE      0x02B0
#define LEVEL_LOAD_WARP_SLOT_COUNT        4
#define LEVEL_LOAD_ACTOR_KIND_7           7
#define LEVEL_LOAD_ACTOR_KIND_PLAYER      0x0B
#define LEVEL_LOAD_ACTOR_KIND_13          0x0D

#define LEVEL_LOAD_DIST_MAX               3.4028234663852886e+38f
#define LEVEL_LOAD_PI                     3.1415927410125732f
#define LEVEL_LOAD_SPAWN_Y_OFFSET         204.79998779296875f
#define LEVEL_LOAD_RAD_TO_SHORT_ANGLE     10430.0595703125f
#define LEVEL_LOAD_SHORT_ANGLE_MAX        0x7FFF

/* Generic 32-bit signed scalar slot view for global word buffers. */
typedef struct LevelLoadS32Slot {
    s32 value; /* 0x00: signed 32-bit scalar */
} LevelLoadS32Slot;

/* Generic 32-bit unsigned scalar slot view for global word buffers. */
typedef struct LevelLoadU32Slot {
    u32 value; /* 0x00: unsigned 32-bit bitmask or flag */
} LevelLoadU32Slot;

/* Generic handle whose first word points to an allocated or loaded payload. */
typedef struct LevelLoadDataHandle {
    void *data; /* 0x00: payload pointer */
} LevelLoadDataHandle;

/* Resource handle dereferenced once to reach a loaded SwarmOffsetTable payload. */
typedef struct LevelLoadResourceHandle {
    SwarmOffsetTable *table; /* 0x00: loaded offset table payload */
} LevelLoadResourceHandle;

/* Double-indirect resource handle slot passed to Boot_Update_0026 fixup callbacks. */
typedef struct LevelLoadHandleSlot {
    LevelLoadResourceHandle *handle; /* 0x00: loaded resource handle */
} LevelLoadHandleSlot;

/* Double-indirect raw-data handle slot passed to animated instance fixup callbacks. */
typedef struct LevelLoadDataHandleSlot {
    LevelLoadDataHandle *handle; /* 0x00: loaded raw-data resource handle */
} LevelLoadDataHandleSlot;

/* Generic counted section header (8-byte header followed by payload bytes). */
typedef struct LevelLoadCountedSection {
    u32 stride_00; /* 0x00: element stride or section header word */
    s32 count;     /* 0x04: element count */
    u8 data[1];    /* 0x08: start of section element array */
} LevelLoadCountedSection;

STATIC_ASSERT(offsetof(LevelLoadCountedSection, count) == 0x04U,
              "LevelLoadCountedSection count mismatch");
STATIC_ASSERT(offsetof(LevelLoadCountedSection, data) == 0x08U,
              "LevelLoadCountedSection data mismatch");

/* Level configuration block referenced by LevelLoadContext::config_12288. */
typedef struct LevelLoadConfigBlock {
    u8 reserved_00[0x10U]; /* TODO: identify config fields 0x00-0x0F */
    u8 flags_10;           /* 0x10: bit 2 mirrored into kCoreTable_0008 */
} LevelLoadConfigBlock;

STATIC_ASSERT(offsetof(LevelLoadConfigBlock, flags_10) == 0x10U,
              "LevelLoadConfigBlock flags_10 mismatch");

/* Stride-0x10 link list node pre-populated into LevelLoadContext::free_fx_list. */
typedef struct LevelLoadLinkNode {
    u8 reserved_00[0x10U]; /* TODO: identify link node fields 0x00-0x0F */
} LevelLoadLinkNode;

STATIC_ASSERT(sizeof(LevelLoadLinkNode) == 0x10U, "LevelLoadLinkNode size mismatch");

/* Stride-0x18 link item descriptor stored in subtables 1 and 3 of the "links" chunk. */
typedef struct LevelLoadLinkItem {
    u8 reserved_00[0x0EU]; /* TODO: identify link item fields 0x00-0x0D */
    u16 flags_0e;          /* 0x0E: status flags updated from bitset and slot_10 */
    u8 slot_10;            /* 0x10: non-zero clears bit 0 of flags_0e */
    u8 reserved_11[0x06U]; /* TODO: identify link item fields 0x11-0x16 */
    u8 bit_index_17;       /* 0x17: bit index into area link state bitset */
} LevelLoadLinkItem;

STATIC_ASSERT(sizeof(LevelLoadLinkItem) == 0x18U, "LevelLoadLinkItem size mismatch");
STATIC_ASSERT(offsetof(LevelLoadLinkItem, flags_0e) == 0x0EU,
              "LevelLoadLinkItem flags_0e mismatch");
STATIC_ASSERT(offsetof(LevelLoadLinkItem, slot_10) == 0x10U,
              "LevelLoadLinkItem slot_10 mismatch");
STATIC_ASSERT(offsetof(LevelLoadLinkItem, bit_index_17) == 0x17U,
              "LevelLoadLinkItem bit_index_17 mismatch");

typedef struct LevelLoadLinkItemSection {
    u32 header_00;                /* 0x00: section header word */
    s32 count;                    /* 0x04: number of link items */
    LevelLoadLinkItem entries[1]; /* 0x08: stride-0x18 link item array */
} LevelLoadLinkItemSection;

STATIC_ASSERT(offsetof(LevelLoadLinkItemSection, entries) == 0x08U,
              "LevelLoadLinkItemSection entries mismatch");

/* Stride-0x10 collision vertex record fixed up by ActorFx_Calc_0022. */
typedef struct LevelLoadCollisionVert {
    u8 reserved_00[0x10U]; /* TODO: identify collision vertex fields 0x00-0x0F */
} LevelLoadCollisionVert;

STATIC_ASSERT(sizeof(LevelLoadCollisionVert) == 0x10U,
              "LevelLoadCollisionVert size mismatch");

typedef struct LevelLoadCollisionVertSection {
    u32 header_00;                  /* 0x00: section header word */
    s32 count;                      /* 0x04: vertex count */
    LevelLoadCollisionVert verts[1]; /* 0x08: stride-0x10 vertex array */
} LevelLoadCollisionVertSection;

STATIC_ASSERT(offsetof(LevelLoadCollisionVertSection, verts) == 0x08U,
              "LevelLoadCollisionVertSection verts mismatch");

/* Stride-0x14 packed collision triangle read from subtable 2 of "collision". */
typedef struct LevelLoadPackedCollisionTri {
    u16 slot_00;                /* 0x00: copied to unpacked triangle slot_00 */
    u16 flags_02;               /* 0x02: triangle flags */
    u16 vert_indices_04[3];     /* 0x04: vertex indices resolved into pointers */
    u16 neighbor_indices_0a[3]; /* 0x0A: neighbor triangle indices (0xFFFF = none) */
    u32 mask_10;                /* 0x10: copied to unpacked triangle mask_1c */
} LevelLoadPackedCollisionTri;

STATIC_ASSERT(sizeof(LevelLoadPackedCollisionTri) == 0x14U,
              "LevelLoadPackedCollisionTri size mismatch");
STATIC_ASSERT(offsetof(LevelLoadPackedCollisionTri, mask_10) == 0x10U,
              "LevelLoadPackedCollisionTri mask_10 mismatch");

typedef struct LevelLoadPackedTriSection {
    u32 header_00;                        /* 0x00: section header word */
    s32 count;                            /* 0x04: triangle count */
    LevelLoadPackedCollisionTri tris[1];  /* 0x08: stride-0x14 packed triangles */
} LevelLoadPackedTriSection;

STATIC_ASSERT(offsetof(LevelLoadPackedTriSection, tris) == 0x08U,
              "LevelLoadPackedTriSection tris mismatch");

/* Stride-0x20 unpacked collision triangle produced by LevelLoad_Update_0028. */
typedef struct LevelLoadCollisionTri {
    u16 slot_00;                                /* 0x00: triangle type/surface word */
    u16 flags_02;                               /* 0x02: collision flags (bit 10, bit 13) */
    LevelLoadCollisionVert *verts_04[3];        /* 0x04: resolved vertex pointers */
    struct LevelLoadCollisionTri *neighbors_10[3]; /* 0x10: adjacent triangle pointers */
    u32 mask_1c;                                /* 0x1C: collision layer mask */
} LevelLoadCollisionTri;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(LevelLoadCollisionTri) == 0x20U,
              "LevelLoadCollisionTri size mismatch");
STATIC_ASSERT(offsetof(LevelLoadCollisionTri, neighbors_10) == 0x10U,
              "LevelLoadCollisionTri neighbors_10 mismatch");
STATIC_ASSERT(offsetof(LevelLoadCollisionTri, mask_1c) == 0x1CU,
              "LevelLoadCollisionTri mask_1c mismatch");
#endif

typedef struct LevelLoadCollisionTriSection {
    u32 stride_00;                 /* 0x00: set to 0x20 */
    s32 count;                     /* 0x04: triangle count */
    LevelLoadCollisionTri tris[1]; /* 0x08: stride-0x20 unpacked triangles */
} LevelLoadCollisionTriSection;

STATIC_ASSERT(offsetof(LevelLoadCollisionTriSection, tris) == 0x08U,
              "LevelLoadCollisionTriSection tris mismatch");

/* Unpacked 4-subtable collision buffer built by LevelLoad_Update_0028. */
typedef struct LevelLoadCollisionBuffer {
    u32 count;      /* 0x00: number of populated subtables (0..4) */
    u32 offsets[5]; /* 0x04..0x17: byte offsets of subtables 0..3 and end */
    u8 payload[1];  /* 0x18: packed subtable payload region */
} LevelLoadCollisionBuffer;

STATIC_ASSERT(offsetof(LevelLoadCollisionBuffer, offsets) == 0x04U,
              "LevelLoadCollisionBuffer offsets mismatch");
STATIC_ASSERT(offsetof(LevelLoadCollisionBuffer, payload) == 0x18U,
              "LevelLoadCollisionBuffer payload mismatch");

/* Stride-0x14 warp destination record queried by LevelLoad_Update_0031/0037. */
typedef struct LevelLoadWarpDest {
    Vec3f pos;   /* 0x00: warp destination world position */
    f32 yaw_0c;  /* 0x0C: orientation angle in radians normalized by Math_Calc_0051 */
    s16 tag_10;  /* 0x10: warp category/filter tag */
    u16 slot_12; /* 0x12: sector index copied to spawn desc sector_id_20 */
} LevelLoadWarpDest;

STATIC_ASSERT(sizeof(LevelLoadWarpDest) == 0x14U, "LevelLoadWarpDest size mismatch");
STATIC_ASSERT(offsetof(LevelLoadWarpDest, yaw_0c) == 0x0CU,
              "LevelLoadWarpDest yaw_0c mismatch");
STATIC_ASSERT(offsetof(LevelLoadWarpDest, slot_12) == 0x12U,
              "LevelLoadWarpDest slot_12 mismatch");

/* Stride-0x28 animated instance spawn descriptor from the "animated instances" chunk. */
typedef struct LevelLoadSpawnDesc {
    u32 model_data_addr_00; /* 0x00: model data address */
    Vec3f pos;              /* 0x04: initial world position */
    Vec3f scale;            /* 0x10: initial world scale */
    s16 type_id_1c;         /* 0x1C: actor type ID */
    s16 alt_id_1e;          /* 0x1E: secondary actor ID */
    u16 sector_id_20;       /* 0x20: world grid sector ID */
    u16 table_id_22;        /* 0x22: RenderSet_Update_0060 descriptor index */
    s16 yaw_raw_24;         /* 0x24: fixed-point yaw angle */
    u8 actor_flags_26;      /* 0x26: spawn flags */
    u8 life_param_27;       /* 0x27: lifetime/state parameter */
} LevelLoadSpawnDesc;

STATIC_ASSERT(sizeof(LevelLoadSpawnDesc) == 0x28U, "LevelLoadSpawnDesc size mismatch");
STATIC_ASSERT(offsetof(LevelLoadSpawnDesc, pos) == 0x04U,
              "LevelLoadSpawnDesc pos mismatch");
STATIC_ASSERT(offsetof(LevelLoadSpawnDesc, sector_id_20) == 0x20U,
              "LevelLoadSpawnDesc sector_id_20 mismatch");
STATIC_ASSERT(offsetof(LevelLoadSpawnDesc, table_id_22) == 0x22U,
              "LevelLoadSpawnDesc table_id_22 mismatch");
STATIC_ASSERT(offsetof(LevelLoadSpawnDesc, yaw_raw_24) == 0x24U,
              "LevelLoadSpawnDesc yaw_raw_24 mismatch");

typedef struct LevelLoadSpawnDescSection {
    u32 header_00;                 /* 0x00: section header word */
    s32 count;                     /* 0x04: number of animated instance descriptors */
    LevelLoadSpawnDesc entries[1]; /* 0x08: stride-0x28 spawn descriptor array */
} LevelLoadSpawnDescSection;

STATIC_ASSERT(offsetof(LevelLoadSpawnDescSection, entries) == 0x08U,
              "LevelLoadSpawnDescSection entries mismatch");

/* Actor descriptor returned by RenderSet_Update_0060. */
typedef struct LevelLoadActorDesc {
    s32 actor_kind; /* 0x00: actor kind ID (7, 0x0B=player, 0x0D) */
} LevelLoadActorDesc;

/* Stride-0x2B0 animated actor instance allocated by LevelLoad_Update_0029. */
typedef struct LevelLoadAnimActor {
    u32 reserved_00;                          /* TODO: identify header word at 0x000 */
    Vec3f pos;                                /* 0x004: world position */
    u32 reserved_10;                          /* TODO: identify word at 0x010 */
    const LevelLoadActorDesc *desc_14;        /* 0x014: actor descriptor from RenderSet_Update_0060 */
    u8 reserved_18[0x1A4U];                   /* TODO: identify fields 0x018-0x1BB */
    struct LevelLoadAnimActor *linked_actor_1bc; /* 0x1BC: nearest paired actor of matching kind */
    u8 reserved_1c0[0xD4U];                   /* TODO: identify fields 0x1C0-0x293 */
    s32 slot_294;                             /* 0x294: sequential index for actor kinds 7 and 0x0D */
    u8 reserved_298[0x18U];                   /* TODO: identify trailing bytes 0x298-0x2AF */
} LevelLoadAnimActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(LevelLoadAnimActor) == 0x2B0U, "LevelLoadAnimActor size mismatch");
STATIC_ASSERT(offsetof(LevelLoadAnimActor, pos) == 0x004U,
              "LevelLoadAnimActor pos mismatch");
STATIC_ASSERT(offsetof(LevelLoadAnimActor, desc_14) == 0x014U,
              "LevelLoadAnimActor desc_14 mismatch");
STATIC_ASSERT(offsetof(LevelLoadAnimActor, linked_actor_1bc) == 0x1BCU,
              "LevelLoadAnimActor linked_actor_1bc mismatch");
STATIC_ASSERT(offsetof(LevelLoadAnimActor, slot_294) == 0x294U,
              "LevelLoadAnimActor slot_294 mismatch");
#endif

typedef struct LevelLoadAnimActorSection {
    u32 stride_00;                /* 0x00: set to 0x2B0 */
    s32 count;                    /* 0x04: actor instance count */
    LevelLoadAnimActor actors[1]; /* 0x08: stride-0x2B0 actor instances */
} LevelLoadAnimActorSection;

STATIC_ASSERT(offsetof(LevelLoadAnimActorSection, actors) == 0x08U,
              "LevelLoadAnimActorSection actors mismatch");

/* Per-player configuration record referenced by LevelLoadPlayerActor::sub_info (0x570). */
typedef struct LevelLoadPlayerConfig {
    u8 reserved_00[0x32U]; /* TODO: identify player config fields 0x00-0x31 */
    s8 variant_32;         /* 0x32: character/armor variant copied to variant_id_578 */
} LevelLoadPlayerConfig;

STATIC_ASSERT(offsetof(LevelLoadPlayerConfig, variant_32) == 0x32U,
              "LevelLoadPlayerConfig variant_32 mismatch");

/* 0xD18-byte player actor instance walked via gAnimState_0048 and gRenderState_0109. */
typedef struct LevelLoadPlayerActor {
    u8 reserved_00[0x2B0U];               /* TODO: identify primary actor body 0x000-0x2AF */
    u8 mirror_2b0[0x2C0U];                /* 0x2B0: secondary actor/mirror block */
    const LevelLoadPlayerConfig *sub_info; /* 0x570: player configuration descriptor */
    u32 reserved_574;                     /* TODO: identify word at 0x574 */
    s32 variant_id_578;                   /* 0x578: character/armor variant ID */
    u8 reserved_57c[0x794U];              /* TODO: identify fields 0x57C-0xD0F */
    struct LevelLoadPlayerActor *next_d10; /* 0xD10: intrusive active list next pointer */
    u32 reserved_d14;                     /* TODO: identify trailing word at 0xD14 */
} LevelLoadPlayerActor;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(LevelLoadPlayerActor) == 0xD18U,
              "LevelLoadPlayerActor size mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, mirror_2b0) == 0x2B0U,
              "LevelLoadPlayerActor mirror_2b0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, sub_info) == 0x570U,
              "LevelLoadPlayerActor sub_info mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, variant_id_578) == 0x578U,
              "LevelLoadPlayerActor variant_id_578 mismatch");
STATIC_ASSERT(offsetof(LevelLoadPlayerActor, next_d10) == 0xD10U,
              "LevelLoadPlayerActor next_d10 mismatch");
#endif

/* Active player list head pointer view overlaid at gAnimState_0048. */
typedef struct LevelLoadPlayerPtrSlot {
    LevelLoadPlayerActor *actor; /* 0x00: head of active player actor list */
} LevelLoadPlayerPtrSlot;

/* Main level context passed across level load, link/collision/actor fixups, and teardown. */
typedef struct LevelLoadContext {
    s32 load_phase_00;                                      /* 0x0000: level load phase (0..4) */
    u8 reserved_04[0x08U];                                  /* TODO: identify fields 0x0004-0x000B */
    s32 level_rom_base_0c;                                  /* 0x000C: base ROM offset for level table */
    u8 reserved_10[0x10U];                                  /* TODO: identify fields 0x0010-0x001F */
    void *grid_base_20;                                     /* 0x0020: base ROM address for grid sections */
    u8 reserved_24[0x14U];                                  /* TODO: identify fields 0x0024-0x0037 */
    SwarmOffsetTable *level_index_table_38;                 /* 0x0038: master level offset table */
    u8 reserved_3c[0x10U];                                  /* TODO: identify fields 0x003C-0x004B */
    SwarmOffsetTable *level_chunk_table_4c;                 /* 0x004C: current level chunk offset table */
    SwarmOffsetTable *grid_section_table_50;                /* 0x0050: grid section ROM offset table */
    SwarmOffsetTable *grid_header_table_54;                 /* 0x0054: grid bounds/cells offset table */
    SwarmOffsetTable *collision_table_58;                   /* 0x0058: unpacked collision offset table */
    u8 reserved_5c[0x10U];                                  /* TODO: identify fields 0x005C-0x006B */
    SwarmOffsetTable *link_state_table_6c;                  /* 0x006C: persistent link bitset table */
    SwarmOffsetTable *collision_state_table_70;             /* 0x0070: persistent collision bitset table */
    u8 reserved_74[0x20U];                                  /* TODO: identify fields 0x0074-0x0093 */
    s32 *slot_94;                                           /* 0x0094: pointer to parameter for LevelLoad_Update_0052 */
    void *res_handle_98;                                    /* 0x0098: "level index" cache handle */
    void *res_handle_9c;                                    /* 0x009C: "collision" cache handle */
    void *res_handle_a0;                                    /* 0x00A0: "grid bounds" cache handle */
    void *res_handle_a4;                                    /* 0x00A4: "grid sections index" cache handle */
    void *res_handle_a8;                                    /* 0x00A8: "level info" cache handle */
    void *res_handle_ac;                                    /* 0x00AC: "sky layers" cache handle */
    void *res_handle_b0;                                    /* 0x00B0: "animated instances" cache handle */
    void *res_handle_b4;                                    /* 0x00B4: "links" cache handle */
    u8 reserved_b8[0x10U];                                  /* TODO: identify fields 0x00B8-0x00C7 */
    void *res_handle_c8;                                    /* 0x00C8: "Matrices" cache handle */
    void *res_handle_cc;                                    /* 0x00CC: "level paths" cache handle */
    u8 matrix_pool_d0[0x10U];                               /* 0x00D0: matrix pool state */
    LevelLoadAnimActor *anim_actors_e0;                     /* 0x00E0: animated actor instance array */
    s32 anim_actor_start_e4;                                /* 0x00E4: first non-player animated actor index */
    s32 anim_actor_count_e8;                                /* 0x00E8: total animated actor instance count */
    u8 reserved_ec[0xE14U];                                 /* TODO: identify fields 0x00EC-0x0EFF */
    s32 slot_f00;                                           /* 0x0F00: cleared to 0 after animated instance fixup */
    u8 reserved_f04[0x39CU];                                /* TODO: identify fields 0x0F04-0x129F */
    s32 grid_count_a;                                       /* 0x12A0: primary link item count */
    s32 grid_count_b;                                       /* 0x12A4: secondary link item count */
    void *link_data_a_12a8;                                 /* 0x12A8: primary link subtable 0 data */
    void *link_data_b_12ac;                                 /* 0x12AC: secondary link subtable 2 data */
    LevelLoadLinkItem *grid_items_a;                        /* 0x12B0: primary stride-0x18 link items */
    LevelLoadLinkItem *grid_items_b;                        /* 0x12B4: secondary stride-0x18 link items */
    SwarmListHeader active_fx_list;                         /* 0x12B8: active link/effect list */
    SwarmListHeader free_fx_list;                           /* 0x12CC: free link/effect node pool */
    LevelLoadLinkNode link_nodes_12e0[LEVEL_LOAD_LINK_NODE_COUNT]; /* 0x12E0: 48 stride-0x10 pool nodes */
    u8 reserved_15e0[0x408U];                               /* TODO: identify fields 0x15E0-0x19E7 */
    u8 subsys_19e8[0x7868U];                                /* 0x19E8: subsystem reset by LevelLoad_Update_0052 */
    u8 subsys_9250[0x3810U];                                /* 0x9250: subsystem reset by LevelLoad_Update_0048 */
    u8 subsys_ca60[0x5828U];                                /* 0xCA60: subsystem reset by LevelLoad_Update_0049 */
    const LevelLoadConfigBlock *config_12288;               /* 0x12288: "level info" config flags block */
    u8 reserved_1228c[0x08U];                               /* TODO: identify fields 0x1228C-0x12293 */
    u8 anim_buf_12294[0x40U];                               /* 0x12294: 0x40-byte buffer passed to Anim_Update_0006 */
    void *sky_layers_122d4;                                 /* 0x122D4: "sky layers" payload array */
    s32 sky_layer_count_122d8;                              /* 0x122D8: "sky layers" entry count */
    u8 reserved_122dc[0x18U];                               /* TODO: identify fields 0x122DC-0x122F3 */
    u8 subsys_122f4[0xE8U];                                 /* 0x122F4: subsystem reset by LevelLoad_Update_0050 */
    s32 preload_all_grid_123dc;                             /* 0x123DC: non-zero forces full grid preload */
    s32 current_area_id_123e0;                              /* 0x123E0: active area index (-1 before first load) */
    u8 reserved_123e4[0x0CU];                               /* TODO: identify fields 0x123E4-0x123EF */
    s32 warp_valid_123f0;                                   /* 0x123F0: non-zero when warp_id_12408 is valid */
    LevelLoadWarpDest warp_dest_123f4;                      /* 0x123F4: cached warp destination record */
    s32 warp_id_12408;                                      /* 0x12408: active/resolved warp destination ID */
} LevelLoadContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(LevelLoadContext, level_rom_base_0c) == 0x000CU,
              "LevelLoadContext level_rom_base_0c mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, grid_base_20) == 0x0020U,
              "LevelLoadContext grid_base_20 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, level_index_table_38) == 0x0038U,
              "LevelLoadContext level_index_table_38 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, level_chunk_table_4c) == 0x004CU,
              "LevelLoadContext level_chunk_table_4c mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, link_state_table_6c) == 0x006CU,
              "LevelLoadContext link_state_table_6c mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, slot_94) == 0x0094U,
              "LevelLoadContext slot_94 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, res_handle_98) == 0x0098U,
              "LevelLoadContext res_handle_98 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, res_handle_cc) == 0x00CCU,
              "LevelLoadContext res_handle_cc mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, matrix_pool_d0) == 0x00D0U,
              "LevelLoadContext matrix_pool_d0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, anim_actors_e0) == 0x00E0U,
              "LevelLoadContext anim_actors_e0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, slot_f00) == 0x0F00U,
              "LevelLoadContext slot_f00 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, grid_count_a) == 0x12A0U,
              "LevelLoadContext grid_count_a mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, active_fx_list) == 0x12B8U,
              "LevelLoadContext active_fx_list mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, free_fx_list) == 0x12CCU,
              "LevelLoadContext free_fx_list mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, link_nodes_12e0) == 0x12E0U,
              "LevelLoadContext link_nodes_12e0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, subsys_19e8) == 0x19E8U,
              "LevelLoadContext subsys_19e8 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, subsys_9250) == 0x9250U,
              "LevelLoadContext subsys_9250 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, subsys_ca60) == 0xCA60U,
              "LevelLoadContext subsys_ca60 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, config_12288) == 0x12288U,
              "LevelLoadContext config_12288 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, anim_buf_12294) == 0x12294U,
              "LevelLoadContext anim_buf_12294 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, sky_layers_122d4) == 0x122D4U,
              "LevelLoadContext sky_layers_122d4 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, subsys_122f4) == 0x122F4U,
              "LevelLoadContext subsys_122f4 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, preload_all_grid_123dc) == 0x123DCU,
              "LevelLoadContext preload_all_grid_123dc mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, current_area_id_123e0) == 0x123E0U,
              "LevelLoadContext current_area_id_123e0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, warp_valid_123f0) == 0x123F0U,
              "LevelLoadContext warp_valid_123f0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, warp_id_12408) == 0x12408U,
              "LevelLoadContext warp_id_12408 mismatch");
#endif

#endif /* WORLD_LEVEL_LOADER_PART03_H */
