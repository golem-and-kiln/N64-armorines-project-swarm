#ifndef WORLD_LEVEL_LOADER_PART04_H
#define WORLD_LEVEL_LOADER_PART04_H

#include "common.h"
#include "types/swarm_structs.h"

#define LEVEL_LOAD_WARP_NODE_CAPACITY 64
#define LEVEL_LOAD_WARP_DIST_MAX      3.4028234663852886e+38f
#define LEVEL_LOAD_SCALE_IDENTITY     1.0f

#define LEVEL_LOAD_GRID_ALLOC_ALIGN   4
#define LEVEL_LOAD_WARP_CHUNK_INDEX   8
#define LEVEL_LOAD_STATE_0D           0x0D
#define LEVEL_LOAD_HUD_CLEANUP_FLAGS  0x1000

#define LEVEL_LOAD_GRID_ITEM_KIND_1   1U
#define LEVEL_LOAD_GRID_ITEM_KIND_2   2U
#define LEVEL_LOAD_GRID_ITEM_KIND_4   4U
#define LEVEL_LOAD_GRID_ITEM_KIND_10  0x0AU

#define LEVEL_LOAD_SCALE_TYPE_FULL    1U
#define LEVEL_LOAD_SCALE_TYPE_PAIR    0x0BU

/* Generic unsigned 32-bit scalar slot view for global word buffers. */
typedef struct LevelLoadU32Slot {
    u32 value; /* 0x00: unsigned 32-bit flag or scalar */
} LevelLoadU32Slot;

/* Resource handle dereferenced once to reach a loaded SwarmOffsetTable payload. */
typedef struct LevelLoadResourceHandle {
    SwarmOffsetTable *table; /* 0x00: loaded offset table payload */
} LevelLoadResourceHandle;

/* Double-indirect resource handle slot passed to Boot_Update_0026 fixup callbacks. */
typedef struct LevelLoadHandleSlot {
    LevelLoadResourceHandle *handle; /* 0x00: loaded resource handle */
} LevelLoadHandleSlot;

/* Generic counted section header returned by SwarmOffsetTable_GetEntry. */
typedef struct LevelLoadCountedHeader {
    u32 header_00; /* 0x00: section header word */
    s32 count;     /* 0x04: entry count or grid dimension */
} LevelLoadCountedHeader;

STATIC_ASSERT(offsetof(LevelLoadCountedHeader, count) == 0x04U,
              "LevelLoadCountedHeader count mismatch");

/* Stride-0x14 grid cell status descriptor in subtable 4 of level->grid_header_table_54. */
typedef struct LevelLoadGridCell {
    u32 reserved_00[4]; /* TODO: identify grid cell fields 0x00-0x0F */
    s32 loaded_flag_10; /* 0x10: zero triggers grid section load in LevelLoad_Update_0030 */
} LevelLoadGridCell;

STATIC_ASSERT(sizeof(LevelLoadGridCell) == 0x14U, "LevelLoadGridCell size mismatch");
STATIC_ASSERT(offsetof(LevelLoadGridCell, loaded_flag_10) == 0x10U,
              "LevelLoadGridCell loaded_flag_10 mismatch");

typedef struct LevelLoadGridCellSection {
    u32 header_00;                /* 0x00: section header word */
    s32 count;                    /* 0x04: number of grid cells */
    LevelLoadGridCell entries[1]; /* 0x08: grid cell descriptor array */
} LevelLoadGridCellSection;

STATIC_ASSERT(offsetof(LevelLoadGridCellSection, entries) == 0x08U,
              "LevelLoadGridCellSection entries mismatch");

/* Stride-0x90 world object descriptor in subtable 0 of a loaded grid section. */
typedef struct LevelLoadSectionObjEntry {
    u8 reserved_00[0x24U];                   /* TODO: identify object fields 0x00-0x23 */
    LevelLoadResourceHandle *section_handle; /* 0x24: owning grid section handle */
    u8 reserved_28[0x68U];                   /* TODO: identify object fields 0x28-0x8F */
} LevelLoadSectionObjEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(LevelLoadSectionObjEntry) == 0x90U,
              "LevelLoadSectionObjEntry size mismatch");
STATIC_ASSERT(offsetof(LevelLoadSectionObjEntry, section_handle) == 0x24U,
              "LevelLoadSectionObjEntry section_handle mismatch");
#endif

typedef struct LevelLoadSectionObjTable {
    u32 header_00;                       /* 0x00: section header word */
    s32 count;                           /* 0x04: object entry count */
    LevelLoadSectionObjEntry entries[1]; /* 0x08: stride-0x90 object entries */
} LevelLoadSectionObjTable;

STATIC_ASSERT(offsetof(LevelLoadSectionObjTable, entries) == 0x08U,
              "LevelLoadSectionObjTable entries mismatch");

/* Stride-0x1A8 prop descriptor in subtable 1 of a loaded grid section. */
typedef struct LevelLoadSectionPropEntry {
    u8 reserved_00[0x1A8U]; /* TODO: identify prop fields 0x00-0x1A7 */
} LevelLoadSectionPropEntry;

STATIC_ASSERT(sizeof(LevelLoadSectionPropEntry) == 0x1A8U,
              "LevelLoadSectionPropEntry size mismatch");

typedef struct LevelLoadSectionPropTable {
    u32 header_00;                        /* 0x00: section header word */
    s32 count;                            /* 0x04: prop entry count */
    LevelLoadSectionPropEntry entries[1]; /* 0x08: stride-0x1A8 prop entries */
} LevelLoadSectionPropTable;

STATIC_ASSERT(offsetof(LevelLoadSectionPropTable, entries) == 0x08U,
              "LevelLoadSectionPropTable entries mismatch");

/* Subtable 0 of the "warp dests" chunk: sorted destination ID keys. */
typedef struct LevelLoadWarpIdTable {
    u32 header_00; /* 0x00: section header word */
    s32 count;     /* 0x04: number of warp destination entries */
    s32 ids[1];    /* 0x08: warp destination ID keys */
} LevelLoadWarpIdTable;

STATIC_ASSERT(offsetof(LevelLoadWarpIdTable, ids) == 0x08U,
              "LevelLoadWarpIdTable ids mismatch");

/* Stride-0x14 warp destination record in subtable 1 of the "warp dests" chunk. */
typedef struct LevelLoadWarpDest {
    Vec3f pos;   /* 0x00: warp destination world position */
    u32 word_0c; /* 0x0C: orientation or auxiliary warp parameter */
    s16 tag_10;  /* 0x10: warp category/filter tag */
    s16 slot_12; /* 0x12: trailing halfword copied with record */
} LevelLoadWarpDest;

STATIC_ASSERT(sizeof(LevelLoadWarpDest) == 0x14U, "LevelLoadWarpDest size mismatch");
STATIC_ASSERT(offsetof(LevelLoadWarpDest, tag_10) == 0x10U,
              "LevelLoadWarpDest tag_10 mismatch");

typedef struct LevelLoadWarpDestTable {
    u32 header_00;                /* 0x00: section header word */
    s32 count;                    /* 0x04: number of warp destination entries */
    LevelLoadWarpDest entries[1]; /* 0x08: stride-0x14 warp destination entries */
} LevelLoadWarpDestTable;

STATIC_ASSERT(offsetof(LevelLoadWarpDestTable, entries) == 0x08U,
              "LevelLoadWarpDestTable entries mismatch");

/* Stack-allocated intrusive list node holding a matching warp destination index. */
typedef struct LevelLoadIndexNode {
    s32 index;                       /* 0x00: matching warp table index */
    struct LevelLoadIndexNode *next; /* 0x04: intrusive list next pointer */
    struct LevelLoadIndexNode *prev; /* 0x08: intrusive list prev pointer */
} LevelLoadIndexNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(LevelLoadIndexNode) == 0x0CU, "LevelLoadIndexNode size mismatch");
STATIC_ASSERT(offsetof(LevelLoadIndexNode, next) == 0x04U,
              "LevelLoadIndexNode next mismatch");
STATIC_ASSERT(offsetof(LevelLoadIndexNode, prev) == 0x08U,
              "LevelLoadIndexNode prev mismatch");
#endif

/* Stride-0x18 grid item processed by WorldGrid_Update_0019 in LevelLoad_Update_0040/0041. */
typedef struct LevelLoadGridItem {
    u8 reserved_00[0x15U]; /* TODO: identify grid item fields 0x00-0x14 */
    u8 kind_15;            /* 0x15: item kind filtered in LevelLoad_Update_0041 (1, 2, 4, 10) */
    u8 reserved_16[0x02U]; /* TODO: identify trailing bytes 0x16-0x17 */
} LevelLoadGridItem;

STATIC_ASSERT(sizeof(LevelLoadGridItem) == 0x18U, "LevelLoadGridItem size mismatch");
STATIC_ASSERT(offsetof(LevelLoadGridItem, kind_15) == 0x15U,
              "LevelLoadGridItem kind_15 mismatch");

/* Intrusive list node for active actor effects drained in LevelLoad_Update_0042. */
typedef struct LevelLoadFxListNode {
    struct LevelLoadFxListNode *prev; /* 0x00: intrusive list prev pointer */
    struct LevelLoadFxListNode *next; /* 0x04: intrusive list next pointer */
    void *fx_obj;                     /* 0x08: active actor effect instance */
} LevelLoadFxListNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(LevelLoadFxListNode, next) == 0x04U,
              "LevelLoadFxListNode next mismatch");
STATIC_ASSERT(offsetof(LevelLoadFxListNode, fx_obj) == 0x08U,
              "LevelLoadFxListNode fx_obj mismatch");
#endif

/* Level configuration block referenced by LevelLoadContext::config_12288. */
typedef struct LevelLoadConfigBlock {
    u8 reserved_00[0x10U]; /* TODO: identify config fields 0x00-0x0F */
    u8 flags_10;           /* 0x10: bit 2 mirrored into kCoreTable_0008 */
} LevelLoadConfigBlock;

STATIC_ASSERT(offsetof(LevelLoadConfigBlock, flags_10) == 0x10U,
              "LevelLoadConfigBlock flags_10 mismatch");

/* Main level context passed across level loading, grid, warp, and teardown routines. */
typedef struct LevelLoadContext {
    u32 reserved_00;                          /* TODO: identify header word at 0x0000 */
    s32 slot_04;                              /* 0x0004: set to 1 by LevelLoad_Update_0033 */
    u8 reserved_08[0x18U];                    /* TODO: identify fields 0x0008-0x001F */
    void *grid_base_20;                       /* 0x0020: base ROM/data pointer for grid sections */
    u32 reserved_24;                          /* TODO: identify word at 0x0024 */
    s32 slot_28;                              /* 0x0028: primary CoreTable_Update_0019 arg */
    s32 slot_2c;                              /* 0x002C: secondary CoreTable_Update_0019 arg */
    u32 slot_30;                              /* 0x0030: primary CoreTable_Update_0019 size/mask */
    u32 slot_34;                              /* 0x0034: secondary CoreTable_Update_0019 size/mask */
    u8 reserved_38[0x18U];                    /* TODO: identify fields 0x0038-0x004F */
    SwarmOffsetTable *grid_section_table_50;  /* 0x0050: offset table of grid section ROM chunks */
    SwarmOffsetTable *grid_header_table_54;   /* 0x0054: offset table of grid dimensions and cells */
    u8 reserved_58[0x40U];                    /* TODO: identify fields 0x0058-0x0097 */
    void *res_handle_98;                      /* 0x0098: level resource handle released on cleanup */
    void *res_handle_9c;                      /* 0x009C: level resource handle released on cleanup */
    void *res_handle_a0;                      /* 0x00A0: level resource handle released on cleanup */
    void *res_handle_a4;                      /* 0x00A4: level resource handle released on cleanup */
    void *res_handle_a8;                      /* 0x00A8: level resource handle released on cleanup */
    void *res_handle_ac;                      /* 0x00AC: level resource handle released on cleanup */
    void *res_handle_b0;                      /* 0x00B0: level resource handle released on cleanup */
    void *res_handle_b4;                      /* 0x00B4: level resource handle released on cleanup */
    u8 reserved_b8[0x10U];                    /* TODO: identify fields 0x00B8-0x00C7 */
    void *res_handle_c8;                      /* 0x00C8: level resource handle released on cleanup */
    void *res_handle_cc;                      /* 0x00CC: level resource handle released on cleanup */
    u8 reserved_d0[0x11D0U];                  /* TODO: identify fields 0x00D0-0x129F */
    s32 grid_count_a;                         /* 0x12A0: count of primary grid items */
    s32 grid_count_b;                         /* 0x12A4: count of secondary grid items */
    u8 reserved_12a8[0x08U];                  /* TODO: identify fields 0x12A8-0x12AF */
    LevelLoadGridItem *grid_items_a;          /* 0x12B0: primary stride-0x18 grid item array */
    LevelLoadGridItem *grid_items_b;          /* 0x12B4: secondary stride-0x18 grid item array */
    SwarmListHeader active_fx_list;           /* 0x12B8: active actor effect list */
    SwarmListHeader free_fx_list;             /* 0x12CC: free actor effect node pool */
    u8 reserved_12e0[0x10FA8U];               /* TODO: identify fields 0x12E0-0x12287 */
    const LevelLoadConfigBlock *config_12288; /* 0x12288: active level config flags block */
    u8 reserved_1228c[0x154U];                /* TODO: identify fields 0x1228C-0x123DF */
    s32 current_area_id_123e0;                /* 0x123E0: active area/warp group ID */
    s32 transition_mode_123e4;                /* 0x123E4: area transition mode (2=idle, 0=reset) */
    s32 transition_pending_123e8;             /* 0x123E8: non-zero when a transition is queued */
    s32 slot_123ec;                           /* 0x123EC: cleared to 0 by LevelLoad_Get_0036 */
    s32 warp_valid_123f0;                     /* 0x123F0: cleared on warp change or reset */
    LevelLoadWarpDest warp_dest_123f4;        /* 0x123F4: cached warp destination record */
    s32 warp_id_12408;                        /* 0x12408: resolved warp destination ID */
    s32 next_area_id_1240c;                   /* 0x1240C: queued area/warp target ID */
    s32 slot_12410;                           /* 0x12410: cleared to 0 by LevelLoad_Get_0036 */
    s32 slot_12414;                           /* 0x12414: cleared to 0 by LevelLoad_Get_0036 */
    s32 slot_12418;                           /* 0x12418: cleared when transition mode == 0 */
    u32 reserved_1241c;                       /* TODO: identify word at 0x1241C */
    s32 slot_12420;                           /* 0x12420: cleared to 0 by LevelLoad_Update_0032 */
    s32 slot_12424;                           /* 0x12424: set to 0x0D by LevelLoad_Update_0032 */
    s32 mission_state_12428;                  /* 0x12428: snapshot of gMissionState_0695 */
} LevelLoadContext;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(LevelLoadContext, grid_base_20) == 0x0020U,
              "LevelLoadContext grid_base_20 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, grid_header_table_54) == 0x0054U,
              "LevelLoadContext grid_header_table_54 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, res_handle_98) == 0x0098U,
              "LevelLoadContext res_handle_98 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, res_handle_cc) == 0x00CCU,
              "LevelLoadContext res_handle_cc mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, grid_count_a) == 0x12A0U,
              "LevelLoadContext grid_count_a mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, active_fx_list) == 0x12B8U,
              "LevelLoadContext active_fx_list mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, free_fx_list) == 0x12CCU,
              "LevelLoadContext free_fx_list mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, config_12288) == 0x12288U,
              "LevelLoadContext config_12288 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, current_area_id_123e0) == 0x123E0U,
              "LevelLoadContext current_area_id_123e0 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, warp_id_12408) == 0x12408U,
              "LevelLoadContext warp_id_12408 mismatch");
STATIC_ASSERT(offsetof(LevelLoadContext, mission_state_12428) == 0x12428U,
              "LevelLoadContext mission_state_12428 mismatch");
#endif

/* Stride-0x3C resource table entry relocated in place by LevelLoad_Update_0044. */
typedef struct LevelLoadRelocEntry {
    u8 reserved_00[0x14U]; /* TODO: identify reloc header fields 0x00-0x13 */
    s32 texture_id_14;     /* 0x14: render texture index (-1 -> 0) resolved via RenderSet_Update_0035 */
    u32 offset_18;         /* 0x18: base-relative offset relocated in place */
    u32 offset_1c;         /* 0x1C: base-relative offset relocated in place */
    u32 offset_20;         /* 0x20: base-relative offset relocated in place */
    u32 offset_24;         /* 0x24: base-relative offset relocated in place */
    u32 offset_28;         /* 0x28: base-relative offset relocated in place */
    u32 offset_2c;         /* 0x2C: base-relative offset relocated in place */
    u32 offset_30;         /* 0x30: base-relative offset relocated in place */
    u32 offset_34;         /* 0x34: base-relative offset relocated in place */
    u32 offset_38;         /* 0x38: base-relative offset relocated in place */
} LevelLoadRelocEntry;

STATIC_ASSERT(sizeof(LevelLoadRelocEntry) == 0x3CU, "LevelLoadRelocEntry size mismatch");
STATIC_ASSERT(offsetof(LevelLoadRelocEntry, texture_id_14) == 0x14U,
              "LevelLoadRelocEntry texture_id_14 mismatch");
STATIC_ASSERT(offsetof(LevelLoadRelocEntry, offset_38) == 0x38U,
              "LevelLoadRelocEntry offset_38 mismatch");

typedef struct LevelLoadRelocSection {
    u32 header_00;                  /* 0x00: section header word */
    s32 count;                      /* 0x04: number of relocation entries */
    LevelLoadRelocEntry entries[1]; /* 0x08: stride-0x3C relocation entries */
} LevelLoadRelocSection;

STATIC_ASSERT(offsetof(LevelLoadRelocSection, entries) == 0x08U,
              "LevelLoadRelocSection entries mismatch");

/* Entry processed by the scale fixup callback LevelLoad_Dispatch_0045. */
typedef struct LevelLoadScaleEntry {
    u32 entry_type;        /* 0x00: entry kind dispatched in LevelLoad_Dispatch_0045 */
    u8 reserved_04[0x24U]; /* TODO: identify entry fields 0x04-0x27 */
    f32 param_28;          /* 0x28: scalar scaled by 1.0f for types 1 and 11 */
    f32 param_2c;          /* 0x2C: scalar scaled by 1.0f for type 11 */
    f32 param_30;          /* 0x30: scalar scaled by 1.0f for type 1 */
    f32 param_34;          /* 0x34: scalar scaled by 1.0f for type 1 */
    u8 reserved_38[0x20U]; /* TODO: identify entry fields 0x38-0x57 */
    f32 param_58;          /* 0x58: scalar scaled by 1.0f for type 1 */
    f32 param_5c;          /* 0x5C: scalar scaled by 1.0f for type 1 */
    f32 param_60;          /* 0x60: scalar scaled by 1.0f for type 1 */
} LevelLoadScaleEntry;

STATIC_ASSERT(offsetof(LevelLoadScaleEntry, param_28) == 0x28U,
              "LevelLoadScaleEntry param_28 mismatch");
STATIC_ASSERT(offsetof(LevelLoadScaleEntry, param_34) == 0x34U,
              "LevelLoadScaleEntry param_34 mismatch");
STATIC_ASSERT(offsetof(LevelLoadScaleEntry, param_58) == 0x58U,
              "LevelLoadScaleEntry param_58 mismatch");
STATIC_ASSERT(offsetof(LevelLoadScaleEntry, param_60) == 0x60U,
              "LevelLoadScaleEntry param_60 mismatch");

#endif /* WORLD_LEVEL_LOADER_PART04_H */
