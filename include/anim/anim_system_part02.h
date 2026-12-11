#ifndef ANIM_SYSTEM_PART02_H
#define ANIM_SYSTEM_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

typedef s32 (*AnimSortCompareFn)(void *lhs, void *rhs);
typedef void (*AnimSortSwapFn)(void *lhs, void *rhs);

/* 8-byte sort entry pairing a 32-bit item handle with a floating-point sort key. */
typedef struct AnimSortEntry {
    u32 item_word; /* 0x00: item pointer/handle word */
    f32 key;       /* 0x04: floating-point sort key */
} AnimSortEntry;

STATIC_ASSERT(sizeof(AnimSortEntry) == 0x08, "AnimSortEntry size mismatch");
STATIC_ASSERT(offsetof(AnimSortEntry, key) == 0x04, "AnimSortEntry key mismatch");

/* Sub-block of 4-bit packed nibble data scaled in Anim_Update_0024. */
typedef struct AnimNibbleImageSubBlock {
    s32 width;              /* 0x00: pixel width */
    s32 height;             /* 0x04: pixel height */
    u8 packed_nibbles[1];   /* 0x08: (width * height) / 2 packed 4-bit pixel pairs */
} AnimNibbleImageSubBlock;

STATIC_ASSERT(offsetof(AnimNibbleImageSubBlock, height) == 0x04, "AnimNibbleImageSubBlock height mismatch");
STATIC_ASSERT(offsetof(AnimNibbleImageSubBlock, packed_nibbles) == 0x08, "AnimNibbleImageSubBlock packed_nibbles mismatch");

/* Container block returned by Ai_Get_0024 holding nested nibble sub-blocks. */
typedef struct AnimNibbleImageBlock {
    u16 sub_count;    /* 0x00: inner sub-block count */
    u16 group_count;  /* 0x02: outer group count */
    u32 reserved_04;  /* TODO: identify header word at 0x04 */
    u8 first_sub[1];  /* 0x08: first AnimNibbleImageSubBlock */
} AnimNibbleImageBlock;

STATIC_ASSERT(offsetof(AnimNibbleImageBlock, group_count) == 0x02, "AnimNibbleImageBlock group_count mismatch");
STATIC_ASSERT(offsetof(AnimNibbleImageBlock, first_sub) == 0x08, "AnimNibbleImageBlock first_sub mismatch");

/* Stride-indexed packed data table referenced at AnimSceneRegistry+0x8C. */
typedef struct AnimPackedTable {
    s32 stride; /* 0x00: byte stride per entry */
    s32 count;  /* 0x04: entry count */
    u8 data[1]; /* 0x08: packed entry array */
} AnimPackedTable;

STATIC_ASSERT(offsetof(AnimPackedTable, stride) == 0x00, "AnimPackedTable stride mismatch");
STATIC_ASSERT(offsetof(AnimPackedTable, data) == 0x08, "AnimPackedTable data mismatch");

/* Spatial sub-entry table returned at offset-table index 2 for a scene region. */
typedef struct AnimSceneSpatialTable {
    u32 reserved_00; /* TODO: identify header word at 0x00 */
    s32 entry_count; /* 0x04: number of spatial entries in region */
} AnimSceneSpatialTable;

STATIC_ASSERT(offsetof(AnimSceneSpatialTable, entry_count) == 0x04, "AnimSceneSpatialTable entry_count mismatch");

/* Scene region entry pairing an offset-table handle with bounds pointer. */
typedef struct AnimSceneRegionSlot {
    SwarmOffsetTable **table_handle; /* 0x00: region offset-table handle */
    void *bounds;                    /* 0x04: region bounds descriptor */
} AnimSceneRegionSlot;

/* Subset of gSceneRegistry fields accessed by bitset, region, and packed-table helpers. */
typedef struct AnimSceneRegistry {
    u8 reserved_00[0x6C];          /* TODO: identify fields 0x00-0x6B */
    SwarmOffsetTable *table_6c;    /* 0x6C: nested bitset/data offset table */
    u8 reserved_70[0x1C];          /* TODO: identify fields 0x70-0x8B */
    AnimPackedTable *packed_table_8c; /* 0x8C: stride-indexed packed table */
    u8 reserved_90[0x1550];        /* TODO: identify fields 0x90-0x15DF */
    s32 region_count;              /* 0x15E0: active scene region count */
    AnimSceneRegionSlot regions[1]; /* 0x15E4: scene region slot array */
} AnimSceneRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimSceneRegistry, table_6c) == 0x6C, "AnimSceneRegistry table_6c mismatch");
STATIC_ASSERT(offsetof(AnimSceneRegistry, packed_table_8c) == 0x8C, "AnimSceneRegistry packed_table_8c mismatch");
STATIC_ASSERT(offsetof(AnimSceneRegistry, region_count) == 0x15E0, "AnimSceneRegistry region_count mismatch");
STATIC_ASSERT(offsetof(AnimSceneRegistry, regions) == 0x15E4, "AnimSceneRegistry regions mismatch");
#endif

/* 20-byte level load entry populated by LevelLoad_Update_0031. */
typedef struct AnimSceneLoadEntry {
    u32 reserved_00[4]; /* TODO: identify words 0x00-0x0F */
    s16 entry_id_10;    /* 0x10: resolved level/warp identifier */
    s16 reserved_12;    /* TODO: identify halfword at 0x12 */
} AnimSceneLoadEntry;

STATIC_ASSERT(sizeof(AnimSceneLoadEntry) == 0x14, "AnimSceneLoadEntry size mismatch");
STATIC_ASSERT(offsetof(AnimSceneLoadEntry, entry_id_10) == 0x10, "AnimSceneLoadEntry entry_id_10 mismatch");

/* Tail level-transition state fields inside gSceneRegistry (offsets 0x123F0-0x1240F). */
typedef struct AnimSceneLevelState {
    u8 reserved_00[0x123F0];          /* TODO: identify earlier scene registry fields */
    s32 load_active_123f0;            /* 0x123F0: non-zero when LevelLoad_Update_0031 succeeded */
    AnimSceneLoadEntry load_entry;    /* 0x123F4: level load descriptor */
    s32 prev_level_id_12408;          /* 0x12408: committed level id snapshot */
    s32 pending_level_id_1240c;       /* 0x1240C: pending level id (negative forces direct id) */
} AnimSceneLevelState;

STATIC_ASSERT(offsetof(AnimSceneLevelState, load_active_123f0) == 0x123F0,
              "AnimSceneLevelState load_active_123f0 mismatch");
STATIC_ASSERT(offsetof(AnimSceneLevelState, load_entry) == 0x123F4,
              "AnimSceneLevelState load_entry mismatch");
STATIC_ASSERT(offsetof(AnimSceneLevelState, prev_level_id_12408) == 0x12408,
              "AnimSceneLevelState prev_level_id_12408 mismatch");
STATIC_ASSERT(offsetof(AnimSceneLevelState, pending_level_id_1240c) == 0x1240C,
              "AnimSceneLevelState pending_level_id_1240c mismatch");

/* Descriptor header referenced at AnimActorInstance+0x14. */
typedef struct AnimActorDesc {
    s32 kind; /* 0x00: descriptor kind tag (1, 7, 0x0D) */
} AnimActorDesc;

STATIC_ASSERT(offsetof(AnimActorDesc, kind) == 0x00, "AnimActorDesc kind mismatch");

/* Actor/object instance fields inspected by Anim_Update_0029 and Anim_Update_0030. */
typedef struct AnimActorInstance {
    u8 active_type;            /* 0x00: active type tag (1 = active) */
    u8 reserved_01[3];         /* TODO: identify bytes 0x01-0x03 */
    Vec3f pos;                 /* 0x04: world position */
    u32 reserved_10;           /* TODO: identify word at 0x10 */
    const AnimActorDesc *desc; /* 0x14: actor descriptor */
    u8 reserved_18[0xAC];      /* TODO: identify fields 0x18-0xC3 */
    u16 subtype_c4;            /* 0xC4: actor subtype/variant id */
    u8 reserved_c6[0x8E];      /* TODO: identify fields 0xC6-0x153 */
    s32 timer_154;             /* 0x154: non-zero gating timer/counter */
    u8 reserved_158[0x2C];     /* TODO: identify fields 0x158-0x183 */
    s8 state_184;              /* 0x184: signed state byte (0x3E suppresses distance check) */
} AnimActorInstance;

STATIC_ASSERT(offsetof(AnimActorInstance, active_type) == 0x00, "AnimActorInstance active_type mismatch");
STATIC_ASSERT(offsetof(AnimActorInstance, pos) == 0x04, "AnimActorInstance pos mismatch");
#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(AnimActorInstance, desc) == 0x14, "AnimActorInstance desc mismatch");
STATIC_ASSERT(offsetof(AnimActorInstance, subtype_c4) == 0xC4, "AnimActorInstance subtype_c4 mismatch");
STATIC_ASSERT(offsetof(AnimActorInstance, timer_154) == 0x154, "AnimActorInstance timer_154 mismatch");
STATIC_ASSERT(offsetof(AnimActorInstance, state_184) == 0x184, "AnimActorInstance state_184 mismatch");
#endif

#endif /* ANIM_SYSTEM_PART02_H */
