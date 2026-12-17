#ifndef RENDER_SCENE_REG_REFCOUNT_ASSETS_H
#define RENDER_SCENE_REG_REFCOUNT_ASSETS_H

#include "common.h"
#include "types/swarm_structs.h"

/* Opaque single-byte handle wrapper for returning integer addresses as void *. */
typedef struct RenderSetResultHandle {
    u8 byte;
} RenderSetResultHandle;

/* Sorted u32 key lookup table used at scene registry offsets 0x78, 0x7C, and 0x90. */
typedef struct RenderSetKeyTable {
    u32 pad_00; /* 0x00: unreferenced padding */
    s32 count;
    u32 keys[1];
} RenderSetKeyTable;

STATIC_ASSERT(offsetof(RenderSetKeyTable, count) == 0x04U, "RenderSetKeyTable count mismatch");
STATIC_ASSERT(offsetof(RenderSetKeyTable, keys) == 0x08U, "RenderSetKeyTable keys mismatch");

/* Per-actor/per-target effect descriptor element (0x18-byte stride). */
typedef struct RenderSetFxEntry {
    u8 pad_00[0x0E]; /* 0x00: unreferenced padding */
    u16 flags_0e;         /* 0x0E: effect status bitflags (0x40 = completed/marked) */
    u8 group_id_10;       /* 0x10: group/slot identifier for batch updates */
    u8 pad_11[6];    /* 0x11: unreferenced padding */
    u8 bit_index_17;      /* 0x17: bit index within scene bitset table */
} RenderSetFxEntry;

STATIC_ASSERT(sizeof(RenderSetFxEntry) == 0x18U, "RenderSetFxEntry size mismatch");
STATIC_ASSERT(offsetof(RenderSetFxEntry, flags_0e) == 0x0EU, "RenderSetFxEntry flags_0e mismatch");
STATIC_ASSERT(offsetof(RenderSetFxEntry, group_id_10) == 0x10U, "RenderSetFxEntry group_id_10 mismatch");
STATIC_ASSERT(offsetof(RenderSetFxEntry, bit_index_17) == 0x17U, "RenderSetFxEntry bit_index_17 mismatch");

/* World actor/entry element (0x2B0-byte stride) stored in scene registry world_entries. */
typedef struct RenderSetWorldActor {
    u8 pad_00[0xE0];   /* 0x00: unreferenced padding */
    u32 status_flags;       /* 0xE0: actor status bitflags (0x00080000 = skip FX lookup) */
    u8 pad_e4[0x1B0];  /* 0xE4: unreferenced padding */
    s32 bit_index_294;      /* 0x294: bit index within scene actor bitset table */
    u8 pad_298[0x18];  /* 0x298: unreferenced padding */
} RenderSetWorldActor;

STATIC_ASSERT(sizeof(RenderSetWorldActor) == 0x2B0U, "RenderSetWorldActor size mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldActor, status_flags) == 0xE0U, "RenderSetWorldActor status_flags mismatch");
STATIC_ASSERT(offsetof(RenderSetWorldActor, bit_index_294) == 0x294U, "RenderSetWorldActor bit_index_294 mismatch");

/* Scene registry fields accessed by RenderSet_Update_0024..0038 and RenderSet_Get_0039. */
typedef struct RenderSetRegistry {
    s32 mode;                               /* 0x0000: active scene mode (2 skips actor bitset updates) */
    u32 pad_04[3];                     /* 0x04: unreferenced padding */
    void *base_data_10;                     /* 0x0010: base data pointer for offset_table_3c */
    void *base_data_14;                     /* 0x0014: base data pointer for offset_table_40 */
    void *base_data_18;                     /* 0x0018: base data pointer for offset_table_44 */
    void *base_data_1c;                     /* 0x001C: base data pointer for offset_table_48 */
    u32 pad_20[7];                     /* 0x20: unreferenced padding */
    SwarmOffsetTable *offset_table_3c;      /* 0x003C: scene data offset table */
    SwarmOffsetTable *offset_table_40;      /* 0x0040: scene entry offset table */
    SwarmOffsetTable *offset_table_44;      /* 0x0044: binary block offset table */
    SwarmOffsetTable *offset_table_48;      /* 0x0048: graphicset offset table */
    u32 pad_4c[8];                     /* 0x4C: unreferenced padding */
    SwarmOffsetTable *offset_table_6c;      /* 0x006C: nested bitset and refcount table */
    u32 pad_70[2];                     /* 0x70: unreferenced padding */
    RenderSetKeyTable *key_table_78;        /* 0x0078: binary block lookup keys */
    RenderSetKeyTable *key_table_7c;        /* 0x007C: graphicset lookup keys */
    u32 pad_80[4];                     /* 0x80: unreferenced padding */
    RenderSetKeyTable *key_table_90;        /* 0x0090: refcount lookup keys */
    u32 pad_94[19];                    /* 0x94: unreferenced padding */
    const RenderSetWorldActor *world_entries; /* 0x00E0: array of world actor entries */
    u32 pad_e4;                        /* 0xE4: unreferenced padding */
    s32 world_entry_count;                  /* 0x00E8: number of world actor entries */
    u8 pad_ec[0x11B4];                 /* 0xEC: unreferenced padding */
    s32 primary_fx_count;                   /* 0x12A0: primary FX entry count */
    s32 secondary_fx_count;                 /* 0x12A4: secondary FX entry count */
    u32 *primary_fx_keys;                   /* 0x12A8: sorted u32 keys for primary FX entries */
    u32 *secondary_fx_keys;                 /* 0x12AC: sorted u32 keys for secondary FX entries */
    RenderSetFxEntry *primary_fx_entries;   /* 0x12B0: primary FX entry array */
    RenderSetFxEntry *secondary_fx_entries; /* 0x12B4: secondary FX entry array */
    u8 pad_12b8[0x11128];              /* 0x12B8: unreferenced padding */
    s32 active_group_123e0;                 /* 0x123E0: active bitset group index */
} RenderSetRegistry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(RenderSetRegistry, base_data_10) == 0x0010U, "RenderSetRegistry base_data_10 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, offset_table_3c) == 0x003CU, "RenderSetRegistry offset_table_3c mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, offset_table_6c) == 0x006CU, "RenderSetRegistry offset_table_6c mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, key_table_78) == 0x0078U, "RenderSetRegistry key_table_78 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, key_table_90) == 0x0090U, "RenderSetRegistry key_table_90 mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, world_entries) == 0x00E0U, "RenderSetRegistry world_entries mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, world_entry_count) == 0x00E8U, "RenderSetRegistry world_entry_count mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, primary_fx_count) == 0x12A0U, "RenderSetRegistry primary_fx_count mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, primary_fx_entries) == 0x12B0U, "RenderSetRegistry primary_fx_entries mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, secondary_fx_entries) == 0x12B4U, "RenderSetRegistry secondary_fx_entries mismatch");
STATIC_ASSERT(offsetof(RenderSetRegistry, active_group_123e0) == 0x123E0U, "RenderSetRegistry active_group_123e0 mismatch");
#endif

#endif /* RENDER_SCENE_REG_REFCOUNT_ASSETS_H */
