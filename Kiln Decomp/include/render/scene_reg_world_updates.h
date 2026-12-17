#ifndef RENDER_SCENE_REG_WORLD_UPDATES_H
#define RENDER_SCENE_REG_WORLD_UPDATES_H

#include "common.h"
#include "types/swarm_structs.h"

/* Descriptor header referenced by world entries at offset 0x14. */
typedef struct RenderSetWorldEntryDesc {
    s32 entry_type; /* 0x00: entry type checked by RenderSet_Update_0056 (3 and 0x0D) */
} RenderSetWorldEntryDesc;

/* World entry element (0x2B0 bytes) stored in the scene registry array at 0xE0. */
typedef struct RenderSetWorldEntry {
    u8 pad_00[0x14]; /* 0x00: unreferenced padding */
    const RenderSetWorldEntryDesc *desc;
    u8 pad_18[0x298]; /* 0x18: unreferenced padding */
} RenderSetWorldEntry;

/* Stride-indexed packed data table used at scene registry offsets 0x84 and 0x8C. */
typedef struct RenderSetPackedTable {
    s32 stride;
    s32 count; /* 0x04: number of entries in packed table */
    u8 data[1];
} RenderSetPackedTable;

STATIC_ASSERT(offsetof(RenderSetPackedTable, stride) == 0x00U, "RenderSetPackedTable stride mismatch");
STATIC_ASSERT(offsetof(RenderSetPackedTable, data) == 0x08U, "RenderSetPackedTable data mismatch");

/* Sorted u32 key table used at scene registry offset 0x88. */
typedef struct RenderSetKeyTable {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 count;
    u32 keys[1];
} RenderSetKeyTable;

STATIC_ASSERT(offsetof(RenderSetKeyTable, count) == 0x04U, "RenderSetKeyTable count mismatch");
STATIC_ASSERT(offsetof(RenderSetKeyTable, keys) == 0x08U, "RenderSetKeyTable keys mismatch");

/* Offset-table entry inspected by RenderSet_Update_0061. */
typedef struct RenderSetTableEntry {
    s32 object_id_00; /* 0x00: primary identifier matched against filter_id */
    u32 pad_04[2]; /* 0x04: unreferenced padding */
    s16 variant_id_0c; /* 0x0C: secondary identifier matched against filter_type */
    s16 pad_0e; /* 0x0E: unreferenced padding */
} RenderSetTableEntry;

STATIC_ASSERT(offsetof(RenderSetTableEntry, object_id_00) == 0x00U, "RenderSetTableEntry object_id_00 mismatch");
STATIC_ASSERT(offsetof(RenderSetTableEntry, variant_id_0c) == 0x0CU, "RenderSetTableEntry variant_id_0c mismatch");

/* Subset of gSceneRegistry fields accessed by RenderSet_Update_0056..0061. */
typedef struct RenderSetRegistry {
    u8 pad_00[0x64]; /* 0x00: unreferenced padding */
    SwarmOffsetTable *offset_table_64;
    u8 pad_68[0x1C]; /* 0x68: unreferenced padding */
    RenderSetPackedTable *packed_table_84;
    RenderSetKeyTable *key_table_88;
    RenderSetPackedTable *packed_table_8c;
    u8 pad_90[0x50]; /* 0x90: unreferenced padding */
    RenderSetWorldEntry *world_entries;
    u32 pad_e4; /* 0xE4: unreferenced padding */
    s32 world_entry_count;
    u8 pad_ec[0xE9C]; /* 0xEC: unreferenced padding */
    void *pose_entries[32];
    s32 pose_entry_count;
} RenderSetRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(RenderSetWorldEntry) == 0x2B0U, "RenderSetWorldEntry size mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldEntry, desc) == 0x14U, "RenderSetWorldEntry desc mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, offset_table_64) == 0x64U, "RenderSetRegistry offset_table_64 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, packed_table_84) == 0x84U, "RenderSetRegistry packed_table_84 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, key_table_88) == 0x88U, "RenderSetRegistry key_table_88 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, packed_table_8c) == 0x8CU, "RenderSetRegistry packed_table_8c mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, world_entries) == 0xE0U, "RenderSetRegistry world_entries mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, world_entry_count) == 0xE8U, "RenderSetRegistry world_entry_count mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, pose_entries) == 0xF88U, "RenderSetRegistry pose_entries mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, pose_entry_count) == 0x1008U, "RenderSetRegistry pose_entry_count mismatch");
#endif

#endif /* RENDER_SCENE_REG_WORLD_UPDATES_H */
